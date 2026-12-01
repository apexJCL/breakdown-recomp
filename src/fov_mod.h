/*
 * fov_mod.h - the fov mod: a wider first-person camera (openspec change
 * fov-mod). Off by default.
 *
 * Without the enhancements layer, or with a toolkit before mod API v4 (the
 * hooks), fov_mod is NULL and the game's FOV is never touched.
 */
#ifndef BREAKDOWN_FOV_MOD_H
#define BREAKDOWN_FOV_MOD_H

/* The table entry main.c registers before xbox_enhance_init; NULL when the
 * mod API v4 is not built. */
const void *fov_mod(void);

/* 1 while the mod sets a first-person FOV wider than the game's, so the
 * view test (wide_cull.c) follows it; 0 off, at stock, or without the
 * mod API. Guest thread. */
int fov_mod_widened(void);

#endif
