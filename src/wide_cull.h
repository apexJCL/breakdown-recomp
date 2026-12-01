/*
 * wide_cull.h - the side cull at the hor+ width (wide_cull.c; openspec
 * change horplus-cull).
 */
#ifndef BREAKDOWN_WIDE_CULL_H
#define BREAKDOWN_WIDE_CULL_H

/* Runs gen, the generated sub_0018BD20, with the side planes widened to
 * display.aspect when it is wider than 4:3 (recomp_manual.c's wrapper). */
void wide_cull_planes(void (*gen)(void));

/* Runs gen, the generated sub_00024880, with the game's fixed view-test
 * angles (65 degrees, 4/3) widened to what the camera slot and hor+ draw
 * (recomp_manual.c's wrapper). */
void wide_cull_cells(void (*gen)(void));

#endif
