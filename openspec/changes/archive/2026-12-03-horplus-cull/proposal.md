## Why

The toolkit's hor+ pads the game's 4:3 frame out to `display.aspect`: the
guest's projection is kept and the screen shows NDC x out to +-A/(4/3). The
game still culls against its own 4:3 frustum, so at 16:10 geometry past the
old 4:3 edge is missing and pops in as it crosses it (the user on
the Deck). The fov mod (fov-mod) maps the on-screen FOV back to the game's
angle through the same hor+ ratio, so it has the same gap.

## What changes

- **The hor+ side cull** (`src/wide_cull.c`), automatic: whenever
  `display.aspect` is wider than 4:3, `sub_0018BD20`, the function that
  turns each perspective projection into the four view-space side cull
  planes, runs with the projection's x column scaled by (4/3)/A, so the
  side planes bound the width hor+ shows. The column is put back before the
  device gets the matrix.
- **A wrapper** for `sub_0018BD20` in `src/recomp_manual.c` (the
  `exclude_manual` file: the generated body becomes `sub_0018BD20_gen`),
  like the Swap wrapper there.
- **No setting, menu entry or config key** (the user, 2026-11-29): it is
  part of hor+, not a choice. A debug key, `RECOMP_DEBUG=wide_fix=0`, keeps
  the game's 4:3 cull for A/B runs (`docs/env.md`, Debug).
- The fov mod's docs say culling follows its angle only across the 4:3
  width; the sides are this fix's.

## What stays

- At 4:3 (no `display.aspect`, or one not wider) the wrapper calls the
  generated function and nothing else. The goldens run stock, so they are
  unchanged.
- The projection the GPU gets, and hor+'s squeeze, are untouched: the
  picture is the same, only fewer objects are culled at its sides.
- Ortho projections are left alone.
