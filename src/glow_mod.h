/*
 * glow_mod.h - the glow mod: removes the game's glow filter passes (openspec
 * change glow-filter-mod). Off by default.
 *
 * Without the enhancements layer, or with a toolkit before mod API v4 (the
 * hooks), glow_mod is NULL and the game's post passes are never touched.
 */
#ifndef BREAKDOWN_GLOW_MOD_H
#define BREAKDOWN_GLOW_MOD_H

/* The table entry main.c registers before xbox_enhance_init; NULL when the
 * mod API v4 is not built. */
const void *glow_mod(void);

#endif
