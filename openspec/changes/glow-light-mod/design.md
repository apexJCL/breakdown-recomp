## Context

The glow manager's draw callback `sub_00012A00` calls, in one straight-line
block, `sub_00182950` (downsample of the frame to 256x128 at `0x16D2000`,
the BEGIN before the blur in flip 5500's MLOG) then `sub_00182B00`. Neither has another caller.
`sub_00182B00` sets the blur target `0x16B2000`, calls `sub_001821D0` (five
additive passes of four taps, the five BEGINs into `0x16B2000`), restores the frame as the
render target, and calls `sub_001826A0` (the composite onto the frame, the
318th BEGIN of flip 5500 in `runs/ITEM/s1-on`; `ecx` = the glow object, two pushed arguments, `ret 8`). It then
restores again and clears `[0x430EC8]`.

## D1: The ring at render scale 3 is ours, the glow is stock

The tap passes sample the 256x128 surface at offsets of about 1 to 6 guest
texels (2.5 to 15 frame pixels). The toolkit scales every render target by
the render scale (`nv2a_host_size`), the small glow surfaces included, and
the unity tap blits are snapped to guest pixel centres (`nv2a_snap_uv`). At
scale 1 the bilinear downsample and the fractional tap offsets low-pass each
copy into a haze. At scale 3 the downsample keeps three times the detail,
and each copy keeps the sign's edges, so the copies read as discrete echoes
around a bright sign: the ring in the user's near and far crops. The light
glow layer (glow mod on, light on minus light off, flip 5500) shows soft
smears at scale 1 and crisp offset lines at scale 3 around the exit sign.

A toolkit fix renders such small glow surfaces at guest resolution, so the
taps see what the Xbox saw. That touches the render-target cache, its depth
pairing, viewport and texture scale on both backends (D3D11 and Metal), and
needs the Windows and Deck goldens. It is filed as a follow-up rather than
folded into this mod change.

## D2: Skip the composite, not the pair

Skipping `sub_00182950` and `sub_00182B00` together leaves every later draw
going to `0x16D2000`, which `sub_00182950`'s callees set as the target and
only `sub_00182B00` restores: a black screen from the first frame with the
light glow (mean luma 0 from flip 2000 at scale 1 and 3). Skipping
`sub_001821D0` too would remove the blur but not the composite. Skipping
`sub_001826A0` alone removes the only draw that lands on the frame. The
downsample and blur still run into surfaces nothing reads, and
`sub_00182B00` still restores the frame as the target.

The composite ends, when it draws (its object's `+0x38` set), with
`sub_00190270`: pixel shader 0, and the game's state caches (`0x43BB40`,
`0x43BB3C`, `0x439818`, `0x4398F0`) marked stale, so the next draws send
their state again. A bare skip would drop that and leave the blur's shader,
blend and texture state believed current. It held only because the draws
after the composite re-send their state anyway, which was checked in one
scene (MLOG at flip 5500: the 13 draws after it emit the same state with and
without the skip). So the mod does not rely on that: before the skip it runs
`sub_00190270` through `guest_call` under the same `+0x38` test, and the
game's caches end the composite as stock leaves them. The cost is the
five small 256x128 passes.

## D3: A setting of the glow mod

The halo is part of the same "glow" the user dislikes and has the same
switch on the Mods page. `glow.light` only acts while `glow.enable` is on,
so the default and the stock game are unchanged.
