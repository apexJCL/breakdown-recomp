## Context

The projections the game builds (`sub_00191E00` perspective from FOV and
aspect, the frame camera's through `sub_000220E0`/`sub_000222C0`;
`sub_00191DC0`; `sub_00191E70` ortho) are stored at `0x4355B0` and go
through `sub_00191D30`, which tail-calls `sub_00191BF0`. That calls
`sub_0018BD20` first, a thiscall with `ecx` = `0x4355B0` and one argument,
the planes out (`0x435460`, 4 x 16 bytes); then `sub_001BD8D0` gives the
matrix to the device and it is multiplied into the view-projection
(`0x435370`, `0x435410`).

`sub_0018BD20` inverts the projection (D3DXMatrixInverse), unprojects the
NDC corners (1, 1), (-1, 1), (-1, -1), (1, -1) at z 0, and builds a plane
through the eye and each pair of neighbouring corners (D3DXPlaneFromPoints,
then normalised). An ortho projection (`_44` 1) takes the other branch. The
bounding-sphere tests `sub_0018D870` and `sub_0018D950` transform the
centre by the modelview (`0x435090`) and test it against the four planes.
The frame FOV `[0x29C5D8]` has no reader but the projection, so these
planes are the game's side cull.

## Decisions

### D1: Widen the planes, not the projection

Hor+ shows NDC x in [-k, k], k = A/(4/3). Scaling the projection's x column
(`_11`, `_21`, `_31`, `_41`) by s = 1/k for the call makes the corners
unproject to x = +-k of the real projection, which is exactly the side of
what hor+ shows, for a symmetric or an off-centre projection; `y` is
untouched, so the top and bottom planes stay. The column is put back once
the generated function returns, before `sub_00191BF0` goes on, so the
device's projection, the view-projection and every other reader see the
game's matrix, and hor+'s squeeze stays the only widening of the picture
(no double widening). A value is put back only if it still holds the
scaled one, so a projection rebuilt meanwhile wins.

### D2: Automatic, in the game, no setting

The planes' function and the projection global are this game's addresses,
so the fix lives in the game repo (shared layer first: the toolkit gives
the display aspect, `nv2a_host_opts()`; no toolkit change). It is not a
mod and has no setting or menu entry (the user, 2026-11-29): hor+ shows
the sides, so they must be drawn, and a switch would only offer the pop-in
back. It follows hor+ itself: it acts only when `display.aspect` is wider
than 4:3 (the toolkit's own test), so stock runs and the goldens are the
generated code's. The aspect is read at the first projection, since
`display.aspect` is a restart setting.

A wrapper in the `exclude_manual` file rather than a mod-API hook slot: a
hook needs a registered mod, and every registered mod gets a toggle on the
Mods page. The wrapper costs one call and a branch per projection set at
4:3.

`RECOMP_DEBUG=wide_fix=0` (a debug-tier row, not a config key) keeps the
4:3 cull, for the before/after frames and any A/B run.

### D3: Composes with the fov mod

The fov mod changes the angle the camera slot holds; `sub_00191E00`
builds the projection from it, and this fix widens that projection's
planes by the same k hor+ applies, so the cull bounds the on-screen FOV
with the fov mod on or off. Neither reads the other.

## Risks

- More objects drawn at the sides: the draw cost rises with the width.
  Measured at 16:10 on Metal: +1.1% draws at stock FOV, +0.5% with the fov
  mod at 90 (flips/s not measured). Breakdown is paced at 30, so the margin
  is wide.
- Other culls that do not use these planes (sector or portal visibility, a
  distance or activity cull) would still be 4:3; none was found statically,
  and the frames at 16:10 are the check.

## Open questions

- `sub_001A75F0`, a world-to-screen test, may still clip 2D effects at the
  4:3 line under hor+; a follow-up only if it is seen in play.
