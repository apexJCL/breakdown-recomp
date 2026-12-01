/*
 * glow_mod.c - the glow mod (glow_mod.h; openspec change glow-filter-mod).
 *
 * The game's GLOW_MANAGER (task at [0x29CC20], built by sub_000141D0) draws
 * its post passes at the end of each frame from sub_00012A00. Two of them
 * work on the whole picture:
 *
 * - the light glow: sub_00182950 draws the frame into a 256x128 surface,
 *   then sub_00182B00 blurs that with five passes of four offset taps
 *   (sub_001821D0), adds the result over the frame (sub_001826A0, the
 *   composite) and makes the frame the render target again.
 * - sub_00180680(texture, s0, s1), called while the scene's filter flag
 *   ([manager + 0xA10]) is 1 and one of the scene's two filter strengths
 *   (floats) is above 0: it scales the frame's 640x448 window into the
 *   manager's 256x256 square, then redraws the frame through a two-texture
 *   combiner that soft-lights it with the square's luminance and screens
 *   that luminance over it (0.9 and 0.6 in the traced scene). The square
 *   is a 2.5x smaller copy of the same picture, so its bright shapes come
 *   back as a blurred, see-through copy laid over the sharp one: the
 *   "ghost".
 *
 * Each pass is a call the game makes or skips per frame, so the mod skips
 * the call: nothing of it is drawn, and the frame is what the game shows
 * without that pass. The filter is skipped whenever the mod is on. The
 * light glow, only with its own setting, loses its composite: the one draw
 * of it that lands on the frame. Skipping sub_00182950 and sub_00182B00
 * instead leaves the game drawing every later frame into the glow surface
 * (a black screen), since sub_00182B00 is what makes the frame the target
 * again; the downsample and blur still run, into surfaces nothing reads.
 * Neither skipped call returns anything the caller reads. The filter pass
 * is cdecl; the composite is a thiscall with two pushed arguments (ret 8),
 * which its hook slot pops on a skip.
 */
#include <stddef.h>
#include <stdint.h>
#include "glow_mod.h"
#include "recomp_env.h"

#if defined(RECOMP_ENV_HAVE_ENHANCE_KEYS) && defined(__has_include)
#  if __has_include("mod.h")
#    include "mod.h"
#    if XBOX_MOD_API_VERSION >= 4
#      define GLOW_MOD 1
#    endif
#  endif
#endif

#ifdef GLOW_MOD

#include "enhance_menu.h"

#define FILTER_VA 0x00180680u   /* sub_00180680: the soft copy pass */
#define LIGHT_VA  0x001826A0u   /* sub_001826A0: the light glow's composite */
#define RESET_FN  0x00190270u   /* sub_00190270: pixel shader 0, state caches reset */

enum { SET_ENABLE, SET_LIGHT, SET_N };

static const char *const k_offon[] = { "off", "on", NULL };

static const struct xbox_mod_setting k_set[SET_N] = {
    /* name, key, env, aliases, label, help, unit, kind, live, flags,
     * def, lo, hi, step, choices */
    [SET_ENABLE] = { "enable", NULL, "RECOMP_GLOW_MOD", NULL,
      "Remove the ghost image",
      "The game's glow filter lays a blurred, see-through copy of the"
      " picture over many scenes, a soft ghost of bright edges. This"
      " removes it.",
      NULL, XBOX_SET_ENUM, ENHANCE_LIVE, XBOX_SET_ENABLE, 0, 0, 0, 0, k_offon },
    [SET_LIGHT] = { "light", NULL, "RECOMP_GLOW_MOD_LIGHT", NULL,
      "Also remove the light glow",
      "Also removes the soft glow the game adds around lights and bright"
      " signs.",
      NULL, XBOX_SET_ENUM, ENHANCE_LIVE, 0, 0, 0, 0, 0, k_offon },
};

static const struct xbox_mod_desc k_desc = {
    XBOX_MOD_DESC_VERSION, sizeof k_desc, "Glow filter",
    "Remove the game's ghost image filter", NULL, "1", k_set, SET_N, NULL, 0
};

static const struct xbox_mod s_mod;
static const struct xbox_mod_api *s_api;

/* Passes skipped since the last frame. The hooks and the frame callback
 * all run on the guest thread. */
static unsigned s_skipped;

static void skip(struct xbox_mod_call *c)
{
    c->skip = 1;
    c->eax = 0;
    s_skipped++;
}

static void pre_filter(struct xbox_mod_call *c, void *user)
{
    (void)user;
    skip(c);
}

/* Whether the API has guest_call (version 6), for the composite's reset. */
static int s_can_call;

static void pre_light(struct xbox_mod_call *c, void *user)
{
    static const struct xbox_guest_args none = { 0, 0, 0, NULL, 0 };

    (void)user;
    if (s_api->setting(&k_desc, SET_LIGHT) < 0.5)
        return;
    /* The composite ends with sub_00190270 when it draws (its object's
     * +0x38 set): pixel shader 0 and the game's state caches marked stale,
     * so the next draws re-send their state. Run it as the composite would,
     * so the blur's shader and blend state are not left believed current. */
    if (s_can_call && XBOX_MOD_MEM32(s_api, c->ecx + 0x38) != 0)
        s_api->guest_call(RESET_FN, &none, NULL);
    skip(c);
}

/* mods= lists the mod only for frames where it skipped a pass: a scene
 * without the filter, with the light glow kept, drops it again. */
static void frame(void *user)
{
    (void)user;
    s_api->active(&s_mod, s_skipped != 0);
    s_skipped = 0;
}

static void on_enable(int on, void *user)
{
    (void)user;
    s_api->log(&s_mod, "%s", on ? "on" : "off");
    if (!on)
        s_api->active(&s_mod, 0);
}

static int init(const struct xbox_mod_api *api)
{
    if (api->size < offsetof(struct xbox_mod_api, active) + sizeof api->active)
        return 1;   /* no hooks: leave the game's passes alone */
    s_api = api;
    s_can_call = api->size >= offsetof(struct xbox_mod_api, guest_call) + sizeof api->guest_call;
    /* A failed hook fails init, and the layer then drops whatever this init
     * registered (the other hook included), so a half-hooked mod never runs.
     * Hooked whether the mod starts on or not: the hooks follow the mod's
     * state, so the menu can turn it on live. */
    if (!api->hook(FILTER_VA, pre_filter, NULL, XBOX_MOD_HOOK_MAY_SKIP, NULL))
        return 1;
    if (!api->hook(LIGHT_VA, pre_light, NULL, XBOX_MOD_HOOK_MAY_SKIP, NULL))
        return 1;
    api->on_enable(on_enable, NULL);
    api->on_frame(frame, NULL);
    api->active(&s_mod, 0);   /* listed in mods= while it skips a pass */
    return 0;
}

static const struct xbox_mod s_mod = {
    "glow", init, NULL, &k_desc, XBOX_MOD_NEED_HOOK, NULL
};

const void *glow_mod(void)
{
    return &s_mod;
}

#else /* no mod API v4: stock */

const void *glow_mod(void)
{
    return NULL;
}

#endif
