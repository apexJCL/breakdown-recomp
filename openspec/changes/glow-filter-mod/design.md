## Context

`sub_000141D0` builds the glow manager (pointer at `0x29CC20`) with the
callbacks `0x124A0` (update), `0x12A00` (draw) and `0x12DE0` (release).
The per-scene parameter block is `manager + 0xA20 + idx * 0x2C`, with idx
the byte at `0x29C5F6`. The draw callback `sub_00012A00`, in order:

1. walks the glow objects at `manager + 0x210` (count `[manager + 0x60]`,
   stride 0x20), then calls `sub_00182950` and `sub_00182B00([manager +
   0x74], [manager + 0x70])`. The two are the light glow (draws
   188-194 below): `sub_00182950` sets the 256x128 target and draws the
   downsample, `sub_00182B00` draws the blur taps (`sub_001821D0`) and the
   composite (`sub_001826A0(.., 0.5)`) and puts the frame back as the
   target.
   Then, for each live glow object, `sub_00181560` (none drew in the
   traced flip);
2. when the filter flag `[manager + 0xA10]` is 1 and one of the block's
   two filter strengths (floats at `+0x18` and `+0x1C`) is above 0, calls
   `sub_00180680([manager + 0x38], [block + 0x18], [block + 0x1C])`: the
   glow filter;
3. when `[manager + 0x4C]` is below 1.0, calls `sub_00180140([manager +
   0x4C], [manager + 0x50])`: one alpha-blended copy of frame texture -16,
   scaled about the centre (an overlay the game uses for some effect; it
   did not run in any traced flip, and the mod leaves it alone);
4. when `[manager + 0x54]` is not 0, tail-jumps to `sub_0017FFF0`.

The debug strings "Glow Filter :" and "Glow Filter Min :" name the
manager's fields.

### What the passes draw (Metal MLOG, flip 5501, 4:3 scale 1)

| Draw | What |
|---|---|
| 188 | the frame window `0x722000` (640x448) downsampled into `0x16D2000`, 256x128 linear, blend ONE,ONE |
| 189-193 | four blur taps into `0x16B2000`, 256x128 |
| 194 | `0x16B2000` added onto the frame (the light glow) |
| 195 | the frame copied into `0x16B2000` as a swizzled 256x256, blend off |
| 196 | the frame redrawn, blend off, from t0 = the frame and t1 = the 256x256 square |

Draw 196's six combiner stages: L = dot(t1, luma 0x3A/0x95/0x1D); r0 =
softlight(t0, L); t0 = lerp(t0, r0, 0.898); t0 = lerp(t0, screen(t0, L),
0.6). Both texture reads cover the frame with the guest's own offsets
(0.53 texels on t0, 0.001 on t1), so the square lines up with the frame as
well as a 2.5x smaller picture can: the ghost is the stock look.

## Decisions

### D1: Skip the calls, not the draws

The glow manager's draw callback calls each pass as one function with no
result. Skipping the call (`XBOX_MOD_HOOK_MAY_SKIP`) means nothing of the
pass is drawn and no render target is touched, which is the frame the game
itself shows in a scene where the flag is 0. Clearing the flag instead
would write game state that the game's own scene setup rewrites; filtering
the draws in the renderer would need game knowledge in the toolkit.

### D2: One setting; the light glow stays

The filter is what makes the ghost. A second setting to remove the light
glow too was tried and dropped. Skipping `sub_00182B00` alone (A/B at
flip 5500, `runs/ITEM/ab4-*`) leaves the game drawing into the glow
surface: `sub_00182950`, called just before it, is what sets the 256x128
target and draws the downsample (draw 188), and `sub_00182B00` is what
blurs, composites and puts the frame back. With only the second skipped
the render target stays `0x16D2000` and the screen is black. Skipping both
would need a check that they always run as a pair and that nothing in
between reads the target; that is a follow-up, not part of this change.

An earlier version of this change pointed the setting at `sub_00180140`.
That function is not the light glow: it runs after the filter, only while
`[manager + 0x4C]` is below 1.0, and it never ran in the traced flips
(the review, H1). A
retarget to `sub_00181560` (the per-object pass) changed nothing: its
draws are not 188-194.

### D3: Stock, not a toolkit bug

The doubled edges show at 4:3 and scale 1 with no hor+ (`runs/ITEM/`),
at 16:10 scale 3 on the Deck setup, and in the Xbox One captures. The
toolkit's hor+ rules for this chain (1265, 1266) map both reads
the same way. So no toolkit change.
