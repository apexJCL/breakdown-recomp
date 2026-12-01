/*
 * recomp_env_game.h - this game's own environment keys, added to the
 * toolkit's table (xboxrecomp src/platform/recomp_env.h, which includes this
 * file when RECOMP_ENV_HAVE_GAME_KEYS is defined; CMakeLists.txt sets it on
 * the recomp_env target). Same row format: X(ID, TIER, NAME, LEGACY, HELP).
 * Inventory with meanings: docs/env.md.
 */
#ifndef RECOMP_ENV_GAME_H
#define RECOMP_ENV_GAME_H

/* The fov mod (src/fov_mod.c), the glow mod (src/glow_mod.c) and the hor+
 * side cull (src/wide_cull.c). */
#define RECOMP_ENV_GAME_KEYS(X) \
    X(FOV,               CONFIG, "RECOMP_FOV",               NULL, "enhancements: mods.fov.enable, off|on (a wider first-person camera FOV)") \
    X(FOV_DEG,           CONFIG, "RECOMP_FOV_DEG",           NULL, "enhancements: mods.fov.fov, 65..110 step 1, the horizontal FOV on screen in degrees (90)") \
    X(FOV_TRACE,         TRACE,  "fov",                      NULL, "fov mod: each camera call site and the FOV it passes, once") \
    X(GLOW_MOD,          CONFIG, "RECOMP_GLOW_MOD",          NULL, "enhancements: mods.glow.enable, off|on (removes the glow filter's ghost copy)") \
    X(GLOW_MOD_LIGHT,    CONFIG, "RECOMP_GLOW_MOD_LIGHT",    NULL, "enhancements: mods.glow.light, off|on (with the glow mod on, also removes the light glow)") \
    X(WIDE_FIX,          DEBUG,  "wide_fix",                 NULL, "=0: keep the game's side cull and view test (A/B runs); default on, a no-op without hor+ or the fov mod")

#endif
