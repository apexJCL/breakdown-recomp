/*
 * fov_mod.c - the fov mod (fov_mod.h; openspec change fov-mod).
 *
 * The game's cameras live in slots (0x29BD50, 0x1B0 bytes each); the slot
 * setter sub_00021D80(slot, matrix, arg, fov) stores the FOV at +0x184, and
 * the frame's projection, sub_00191E00(fov, aspect, near, far), reads it
 * from there. The FOV is a 16-bit binary angle (0x10000 = 360 degrees) and
 * the horizontal one at the game's 4:3 aspect: sub_00191E00 takes
 * width = 2 tan(fov / 2) near and height = width / aspect.
 *
 * The player's first-person camera is set each frame by sub_00064220 (from
 * sub_0003E710), which passes the FOV its object holds at +0x450: 0x2E38,
 * 65 degrees, in play and in the level's scripted first-person views
 * (RECOMP_TRACE=fov over the play route saw no other call). The mod hooks
 * the setter and rewrites the argument only on that call (matched by
 * return address) and only while it is the stock 0x2E38, so a camera that
 * passes an FOV of its own (the setter's other callers, a game zoom) keeps
 * it. The side planes the game culls with come from the slot's projection,
 * so they follow the wider view across the game's 4:3 width; the sides hor+
 * adds past it, and the game's view test, built from a fixed 65 degrees, are
 * widened on their own (wide_cull.c). Nothing on the host side is zoomed.
 *
 * The setting is the horizontal FOV on screen in degrees. With the
 * toolkit's hor+ (display.aspect wider than 4:3) the vertical FOV is the
 * game's and the sides widen, so 90 degrees at 16:10 is a narrower game
 * FOV than 90 at 4:3: tan(game / 2) = tan(want / 2) x (4/3) / aspect. A
 * value at or below the stock FOV on screen leaves the game's 0x2E38.
 */
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include "fov_mod.h"
#include "recomp_env.h"

#if defined(RECOMP_ENV_HAVE_ENHANCE_KEYS) && defined(__has_include)
#  if __has_include("mod.h")
#    include "mod.h"
#    if XBOX_MOD_API_VERSION >= 4
#      define FOV_MOD 1
#    endif
#  endif
#endif

#ifdef FOV_MOD

#include "enhance_menu.h"
#include "nv2a_backend_common.h"

#define CAM_SET_VA      0x00021D80u   /* sub_00021D80: camera slot setter */
#define CAM_FP_RET      0x000642DBu   /* after its call in sub_00064220 */
#define CAM_FOV_ARG     3u            /* cdecl (slot, matrix, arg, fov) */
#define CAM_FOV_STOCK   0x2E38u       /* 65 degrees at 4:3 */
#define CAM_ASPECT_VA   0x0029C5D4u   /* the frame's camera aspect (float) */

#define FOV_DEG_MIN 65.0
#define FOV_DEG_MAX 110.0
#define FOV_DEG_DEF 90.0
#define ANGLE_UNITS 65536.0
#define PI 3.14159265358979323846

enum { SET_ENABLE, SET_FOV, SET_N };

static const char *const k_offon[] = { "off", "on", NULL };

static const struct xbox_mod_setting k_set[SET_N] = {
    /* name, key, env, aliases, label, help, unit, kind, live, flags,
     * def, lo, hi, step, choices */
    [SET_ENABLE] = { "enable", NULL, "RECOMP_FOV", NULL, "Wider field of view",
      "A wider first-person view than the game's 65 degrees, culled to"
      " match. Other camera angles the game sets stay as they are.",
      NULL, XBOX_SET_ENUM, ENHANCE_LIVE, XBOX_SET_ENABLE, 0, 0, 0, 0, k_offon },
    [SET_FOV] = { "fov", NULL, "RECOMP_FOV_DEG", NULL, "Field of view",
      "The horizontal field of view on screen, in degrees, at the display's"
      " aspect. Stock is 65 at 4:3 and about 75 at 16:10; a value at or"
      " below stock leaves the game's.",
      "deg", XBOX_SET_FLOAT, ENHANCE_LIVE, 0, FOV_DEG_DEF, FOV_DEG_MIN,
      FOV_DEG_MAX, 1, NULL },
};

static const struct xbox_mod_desc k_desc = {
    XBOX_MOD_DESC_VERSION, sizeof k_desc, "Field of view",
    "A wider first-person camera", NULL, "1", k_set, SET_N, NULL, 0
};

static const struct xbox_mod s_mod;
static const struct xbox_mod_api *s_api;
static int s_trace;
static int s_widened;   /* see fov_mod_widened() */

/* The display's width over height under hor+, 4:3 when display.aspect is
 * stock (0:0) or not wider. */
static double display_aspect(void)
{
    const struct nv2a_host_opts *o = nv2a_host_opts();

    if (!o || !o->aspect_w || !o->aspect_h || o->aspect_w * 3u <= o->aspect_h * 4u)
        return 4.0 / 3.0;
    return (double)o->aspect_w / (double)o->aspect_h;
}

/* The game angle that shows `deg` degrees across a display of `aspect`;
 * the stock angle when that is not wider. The game's 0x2E38 is 64.995
 * degrees, so 65 at 4:3 rounds to 0x2E39: within a unit (0.0055 degrees)
 * of stock counts as stock, or the slider's floor would switch the mod on
 * for no visible change. (scripts/test_fov_mod.py checks the values.) */
static uint32_t fov_units(double deg, double aspect)
{
    double t = tan(deg * PI / 360.0) * (4.0 / 3.0) / aspect;
    double u = 2.0 * atan(t) * ANGLE_UNITS / (2.0 * PI);
    uint32_t r;

    if (!(u > 0.0))   /* NaN too */
        return CAM_FOV_STOCK;
    if (u > ANGLE_UNITS / 2.0 - 1.0)   /* under 180 degrees, always */
        u = ANGLE_UNITS / 2.0 - 1.0;
    r = (uint32_t)(u + 0.5);
    return r <= CAM_FOV_STOCK + 1u ? CAM_FOV_STOCK : r;
}

/* RECOMP_TRACE=fov: each distinct (call site, FOV) once, and the aspect the
 * frame's camera uses, to map the game's cameras. Guest thread only. */
static void trace_call(uint32_t ret, uint32_t fov)
{
    enum { SLOTS = 32 };
    static uint32_t seen_ret[SLOTS], seen_fov[SLOTS];
    static int n;
    int i;

    for (i = 0; i < n; i++)
        if (seen_ret[i] == ret && seen_fov[i] == fov)
            return;
    if (n == SLOTS)
        return;
    seen_ret[n] = ret;
    seen_fov[n] = fov;
    n++;
    s_api->log(&s_mod, "camera set from 0x%08X: fov 0x%04X (%.1f deg), frame aspect %.4f",
               (unsigned)ret, (unsigned)fov, fov * 360.0 / ANGLE_UNITS,
               (double)XBOX_MOD_MEMF(s_api, CAM_ASPECT_VA));
}

static void pre_set(struct xbox_mod_call *c, void *user)
{
    uint32_t ret, fov, want;
    static uint32_t s_last;

    (void)user;
    ret = XBOX_MOD_MEM32(s_api, c->esp);
    fov = XBOX_MOD_ARG32(s_api, c, CAM_FOV_ARG);
    if (s_trace)
        trace_call(ret, fov);
    if (ret != CAM_FP_RET || fov != CAM_FOV_STOCK)
        return;
    want = fov_units(s_api->setting(&k_desc, SET_FOV), display_aspect());
    XBOX_MOD_ARG32(s_api, c, CAM_FOV_ARG) = want;
    s_widened = want != CAM_FOV_STOCK;
    s_api->active(&s_mod, s_widened);
    if (want != s_last) {
        s_last = want;
        s_api->log(&s_mod, "first-person fov 0x%04X (%.1f deg at 4:3, %.0f on screen at %.3f)",
                   (unsigned)want, want * 360.0 / ANGLE_UNITS,
                   s_api->setting(&k_desc, SET_FOV), display_aspect());
    }
}

static void on_enable(int on, void *user)
{
    (void)user;
    s_api->log(&s_mod, "%s", on ? "on" : "off");
    if (!on) {
        s_widened = 0;
        s_api->active(&s_mod, 0);
    }
}

static int init(const struct xbox_mod_api *api)
{
    const char *t;

    if (api->size < offsetof(struct xbox_mod_api, active) + sizeof api->active)
        return 1;   /* no hooks: leave the game's FOV alone */
    s_api = api;
    t = recomp_env(RENV_FOV_TRACE);
    s_trace = t && *t && *t != '0';
    /* The setter is hooked whether the mod starts on or not: the hooks
     * follow the mod's state, so the menu can turn it on live. */
    if (!api->hook(CAM_SET_VA, pre_set, NULL, 0, NULL))
        return 1;
    api->on_enable(on_enable, NULL);
    api->active(&s_mod, 0);   /* listed in mods= once it changes a camera */
    return 0;
}

static const struct xbox_mod s_mod = {
    "fov", init, NULL, &k_desc, XBOX_MOD_NEED_HOOK | XBOX_MOD_NEED_ASPECT, NULL
};

const void *fov_mod(void)
{
    return &s_mod;
}

int fov_mod_widened(void)
{
    return s_widened;
}

#else /* no mod API v4: stock */

const void *fov_mod(void)
{
    return NULL;
}

int fov_mod_widened(void)
{
    return 0;
}

#endif
