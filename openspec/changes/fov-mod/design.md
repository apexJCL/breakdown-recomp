## Context

The game's cameras live in an array of slots at `0x29BD50` (0x1B0 bytes
each, the count at `[0x29BD48]`). `sub_00021D80(slot, matrix, arg, fov)`
(cdecl) fills a slot; the FOV goes to `+0x184`. Each frame
`sub_00021F90` copies the selected slot into the frame's camera globals
(`[0x29C5D8]` the FOV, `[0x29C5D4]` the aspect, `[0x29C5FC]` the far
plane), and `sub_000220E0`/`sub_000222C0` call the projection builder
`sub_00191E00(fov, aspect, 0.1, far)`.

Angles are 16-bit binary angles: 0x10000 is 360 degrees (the
radians-per-unit double at `0x20C630` is 2 pi / 65536). `sub_00191E00`
halves the angle and takes `width = 2 tan(fov / 2) near`, `height = width /
aspect`: the FOV is the horizontal one at the game's aspect.

## Decisions

### D1: Hook the slot setter, match the caller

The setter is the one place every camera passes through, and most of its
callers push the FOV as an immediate, so there is no single guest constant
to write. Its callers and what they pass:

| Caller | Call | FOV |
|---|---|---|
| `sub_0001E5C0` | `0x1EA03` | 0x2E38 (not reached on the play route) |
| `sub_0001DC10` | `0x1DE24` | 0x2E38 |
| `sub_00173150` | `0x1731CD` | 0x2E38 |
| `sub_0015F5E0` | `0x15F615` | 0x2000 (45 degrees) |
| `sub_00064220` | `0x642D6` | the player object's `+0x450` (the player's first-person camera) |
| `sub_00134F10`, `sub_00134FC0` | `0x134FA1`, `0x1350EA` | `sub_00025100(0x29BE10, ...)`, computed |

The runtime map (`RECOMP_TRACE=fov`, one line per distinct call site and
FOV) over the golden play route, from boot through the lab level's
scripted opening to free first-person control, saw one call site only:
`sub_00064220` (return `0x642DB`, called from `sub_0003E710`), passing
0x2E38 from the player object's `+0x450`, with a frame aspect of 1.2987.
That camera is the player's eyes in play and in the level's scripted
first-person views alike (the door and the cabinet of the opening). The
pre reads its return address (`[esp]`) and rewrites the FOV argument only
for that call and only while it is the stock 0x2E38: a different value
(the setter's other callers, which this route never reached, or a game
zoom) passes through.

### D2: The setting is the horizontal FOV on screen

"90" most naturally means 90 degrees across the picture the player sees.
With a wide `display.aspect` the toolkit's hor+ keeps the game's vertical
FOV and shows more at the sides, so the game angle for a wanted on-screen
FOV `h` at display aspect `D` is

    tan(g / 2) = tan(h / 2) x (4/3) / D

At 4:3 the stock is 65.0 degrees; at 16:10, 74.8; at 16:9, 80.7. 90 degrees
at 16:10 is a game angle of 79.6 degrees (0x389D). The game's own
projection aspect is 1.2987, not 4/3, so the vertical FOV is
2 atan(tan(game / 2) / 1.2987): 52.2 at stock, 65.4 at 90 on 16:10. Hor+
maps the game's horizontal extent to the 4:3 middle of the picture, so the
formula holds whatever that aspect.
A value at or below stock on the current display keeps 0x2E38: the mod only
widens. The range is 65 to 110 (110 at 16:10 is a game angle of 100.0
degrees); the default slider value is 90, the user's target, while the
mod's switch defaults to off, so the game is stock by default.

### D3: Live, through a mod frame

Breakdown had no `xbox_mod_frame` call. The XDK's D3DDevice_Swap,
`sub_001C3EF0` (the same body as Auto Modellista's `sub_002077A0`), closes
each frame; a wrapper in `src/recomp_manual.c` (excluded from gen through
`exclude_manual`) calls the mod frame after it. The slider is read in the
pre on every call (an atomic load), so a change applies on the next
camera update.

### D4: Culling

The game derives its view frustum from the same slot, so objects are kept
at the wider sides. No cull scale is needed (unlike BLiNX 1's hor+ cull
mod, where only the host widened the picture).

That holds across the game's 4:3 width only: hor+ shows more at the sides
than the projection's frustum, so the side planes there are widened by the
hor+ side cull (`src/wide_cull.c`, openspec change horplus-cull),
at 16:10 with or without this mod.

## Risks

- A wider FOV stretches the picture's edges (rectilinear projection); at
  110 on 16:10 the corners are visibly stretched. That is the player's
  choice.
- The first-person arms or weapon, if drawn with the same projection, widen
  with it; see tasks.md for what the screenshots showed.
