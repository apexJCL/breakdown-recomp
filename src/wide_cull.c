/*
 * wide_cull.c - the side cull at the hor+ width (wide_cull.h; openspec
 * change horplus-cull). Automatic: it acts whenever display.aspect is wider
 * than 4:3, and is a no-op at stock.
 *
 * The toolkit's hor+ pads the 4:3 frame out to display.aspect: the guest's
 * projection is kept, and the screen shows NDC x out to +-A/(4/3). The
 * game still culls against the 4:3 frustum, so geometry past the old 4:3
 * edge is dropped and pops in as it crosses it.
 *
 * Where the game culls: each projection it builds (sub_00191E00 and its
 * siblings, through sub_00191D30 to sub_00191BF0) is turned into four
 * view-space side planes by sub_0018BD20, a thiscall on the projection
 * (ecx, the global 0x4355B0) writing to its argument (0x435460): it
 * inverts the matrix, unprojects the NDC corners (+-1, +-1, 0) and builds
 * a plane through the eye and each pair of corners. The bounding-sphere
 * tests (sub_0018D870, sub_0018D950) check the modelview-transformed
 * centre against those planes. Nothing else reads the frame's FOV.
 *
 * The fix: for the call, scale the projection's x column (_11, _21, _31,
 * _41) by s = (4/3)/A, so the corners unproject to x = +-A/(4/3) of the
 * real projection: the side planes then bound what hor+ shows, and the top
 * and bottom planes stay. The column is put back before sub_00191BF0 goes
 * on to give the matrix to the device and multiply it into the
 * view-projection, so the GPU and every other reader see the game's
 * projection, and hor+'s own squeeze is the only widening of the picture.
 * A perspective projection only (_34 set, _44 zero): an ortho one is not a
 * view the sides of which hor+ widens.
 *
 * The fov mod (fov_mod.c) changes the angle the projection is built from,
 * so it composes: its game angle shows the wanted FOV through hor+, and
 * this widens that projection's planes to the same on-screen width.
 *
 * It is part of hor+ itself, not a choice: hor+ shows the sides, so they
 * must be drawn. So there is no setting or menu entry (the user,
 * 2026-11-29); RECOMP_DEBUG=wide_fix=0 keeps the game's 4:3 cull for A/B
 * runs. At 4:3 the factor is 0 and the call is the generated one, so the
 * goldens (stock aspect) are unchanged.
 *
 * The second cull (openspec change wide-view-cull): the game's
 * general view test, sub_00024900 (a sphere against four planes at
 * 0x2A8D60), used by the portals and cells, the event objects (signs,
 * panels, props) and most actors, is built by sub_00024880(view, fov,
 * aspect, far), which sub_00021F90 calls for each camera slot with fixed
 * values: 65 degrees across the 4:3 frame, aspect 4/3, far 2000. It
 * rotates the side planes by half the angle and the top and bottom ones by
 * half over the aspect, linearly. So it ignores both the slot's own FOV
 * (the fov mod's wider angle) and hor+, and drops what is drawn past it.
 * wide_cull_cells() passes it the angles that are drawn instead: the side
 * half-angle atan(tan(f / 2) x A / (4/3)) from the slot's FOV f and hor+'s
 * A, the top one atan(tan(f / 2) / a) from the slot's aspect a, each only
 * where wider than the game's. It acts only under hor+ or while the fov
 * mod widens the camera: otherwise the call is the generated one, so a
 * stock run keeps the game's test even for its own wider cameras.
 *
 * The test also feeds game logic (the openspec design names the two
 * known readers: an actor's on-screen flag its AI reads, and an off-screen
 * spawner), so under hor+ or the fov mod they follow what is drawn.
 *
 * The game thread that sets the camera is the only caller of
 * sub_0018BD20, which does not call itself, so plain statics do.
 *
 * The column is scaled in place, in the live projection at 0x4355B0, so
 * the wider matrix is what guest memory holds for the call's length.
 * Under RECOMP_GUEST_LOCK another guest thread can be scheduled in that
 * window; none of them reads 0x4355B0 (its only readers are this call and
 * sub_00191BF0's own path, as found), so none can see it.
 */
#include <math.h>
#include <stdio.h>
#include <stdint.h>
#include "fov_mod.h"
#include "recomp_env.h"
#include "nv2a_backend_common.h"
#include "wide_cull.h"
#include "gen/recomp_types.h"   /* last: it maps eax, ecx, ... to the globals */

#define PROJ_34 0x2Cu   /* row 3, column 4: -1 (RH) in a perspective */
#define PROJ_44 0x3Cu

/* The x column of a row-major D3DX matrix: _11, _21, _31, _41. */
static const uint32_t k_xcol[4] = { 0x00u, 0x10u, 0x20u, 0x30u };

/* The cull's factor for the projection's x column: (4/3)/A when the
 * display is wider than 4:3, else 0 (nothing to do). enhance.c's own wide
 * test. (scripts/test_wide_cull.py checks the values.) */
static float wide_cull_scale(unsigned aw, unsigned ah)
{
    if (!aw || !ah || aw * 3u <= ah * 4u)
        return 0.0f;
    return (float)(4.0 * ah / (3.0 * aw));
}

/* RECOMP_DEBUG=wide_fix=0: both culls stay the game's, for A/B runs. */
static int wide_fix_off(void)
{
    const char *off = recomp_env(RENV_WIDE_FIX);
    return off && off[0] == '0';
}

/* Read once, at the first projection: display.aspect is a restart setting,
 * fixed by the time the game sets a camera. */
static float wide_scale(void)
{
    static int s_done;
    static float s_scale;
    const struct nv2a_host_opts *o;

    if (s_done)
        return s_scale;
    s_done = 1;
    o = nv2a_host_opts();
    s_scale = o ? wide_cull_scale(o->aspect_w, o->aspect_h) : 0.0f;
    if (!s_scale)
        return 0.0f;
    if (wide_fix_off()) {
        fprintf(stderr, "[WIDE] display.aspect=%u:%u: side cull left at 4:3 (wide_fix=0)\n",
                o->aspect_w, o->aspect_h);
        s_scale = 0.0f;
        return 0.0f;
    }
    fprintf(stderr, "[WIDE] display.aspect=%u:%u: side cull planes x%.4f\n", o->aspect_w,
            o->aspect_h, 1.0 / s_scale);
    return s_scale;
}

void wide_cull_planes(void (*gen)(void))
{
    uint32_t m = g_ecx;
    float s = wide_scale(), orig[4], scaled[4];
    int i;

    if (!s || !m || MEMF(m + PROJ_34) == 0.0f || MEMF(m + PROJ_44) != 0.0f) {
        gen();   /* 4:3, or ortho: no hor+ sides to cover */
        return;
    }
    for (i = 0; i < 4; i++) {
        orig[i] = MEMF(m + k_xcol[i]);
        scaled[i] = orig[i] * s;
        MEMF(m + k_xcol[i]) = scaled[i];
    }
    gen();
    /* Put the column back unless a value no longer holds the scaled one:
     * then something wrote the projection during the call (a rebuild, or a
     * thread that preempted us), and its value wins over our stale copy.
     * No such writer is known; the check keeps us from undoing one. */
    for (i = 0; i < 4; i++)
        if (MEMF(m + k_xcol[i]) == scaled[i])
            MEMF(m + k_xcol[i]) = orig[i];
}

/* The view test's arguments for what is drawn: fov and aspect are the
 * game's (65 degrees across, 4/3; the test reads fov/2 as the side half
 * and fov/2/aspect as the top half, both linear in degrees), half the
 * slot's FOV in radians, the slot's aspect and wide, A/(4/3) under hor+
 * (else 1). Each half becomes the drawn one when that is wider, never
 * narrower: the side atan(tan(half) * wide), the top atan(tan(half) /
 * slot aspect), which hor+ leaves alone. When neither grows the game's
 * values pass through unchanged. (scripts/test_wide_cull.py checks the
 * geometry.) */
static void wide_view_args(double fov, double aspect, double half, double slot_aspect,
                           double wide, float *fov_out, float *aspect_out)
{
    const double deg = 180.0 / 3.14159265358979323846;
    double side = fov / 2.0, top = fov / 2.0 / aspect;
    double drawn_side = atan(tan(half) * wide) * deg;
    double drawn_top = atan(tan(half) / slot_aspect) * deg;

    if (drawn_side <= side && drawn_top <= top) {
        *fov_out = (float)fov;
        *aspect_out = (float)aspect;
        return;
    }
    if (drawn_side > side)
        side = drawn_side;
    if (drawn_top > top)
        top = drawn_top;
    *fov_out = (float)(2.0 * side);
    *aspect_out = (float)(side / top);
}

#define SLOT_FOV    0x0029C5D8u   /* the frame's camera FOV (65536 = 360 degrees) */
#define SLOT_ASPECT 0x0029C5D4u   /* the frame's camera aspect (float) */

/* Each distinct widened test once, up to a few: slots differ (the player's
 * fov mod angle, other cameras), and a log of the first alone can miss the
 * one that matters. Guest thread only. */
static void log_view(uint32_t slot_fov, float f, float a, double fov, double aspect)
{
    enum { LOGS = 6 };
    static uint32_t seen[LOGS];
    static int n;
    int i;

    for (i = 0; i < n; i++)
        if (seen[i] == slot_fov)
            return;
    if (n == LOGS)
        return;
    seen[n++] = slot_fov;
    fprintf(stderr, "[WIDE] view cull %.1f deg, aspect %.4f for slot fov 0x%04X (game %.1f, %.4f)\n",
            f, a, (unsigned)slot_fov, fov, aspect);
}

void wide_cull_cells(void (*gen)(void))
{
    uint32_t args = g_esp + 4u;   /* cdecl (view, fov, aspect, far) */
    uint32_t slot_fov = MEM32(SLOT_FOV);
    double fov = MEMF(args + 4u), aspect = MEMF(args + 8u);
    double half = (double)(int32_t)slot_fov * 3.14159265358979323846 / 65536.0;
    double slot_aspect = MEMF(SLOT_ASPECT);
    float s = wide_scale(), f, a;

    /* Only under an enhancement that draws wider than the game culls: hor+
     * or the fov mod. Without them the game's own wider cameras keep the
     * game's test, so a stock run is the generated call. */
    if ((!s && !fov_mod_widened()) || wide_fix_off() || !(fov > 0.0) || !(aspect > 0.0) ||
        !(slot_aspect > 0.0) || !(half > 0.0) || half >= 1.5) {
        gen();
        return;
    }
    wide_view_args(fov, aspect, half, slot_aspect, s ? 1.0 / s : 1.0, &f, &a);
    if (f != (float)fov || a != (float)aspect)
        log_view(slot_fov, f, a, fov, aspect);
    MEMF(args + 4u) = f;
    MEMF(args + 8u) = a;
    gen();
}
