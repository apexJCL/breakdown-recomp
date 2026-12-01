## Why

On the Deck (16:10, render scale 3, glow mod on) the user sees the door
arrow signs with a faint glow close up and, further away, the sign repeated
several times in a ring, semi-transparent and offset. That is the
game's light glow, which the glow mod (change `glow-filter-mod`) leaves as
stock: `sub_00182950` scales the frame (640x448) down to 256x128 at
`0x16D2000`, and `sub_00182B00` blurs it into `0x16B2000` with five
additive passes of four taps each (`sub_001821D0`, offsets of about 1 to 6
texels), then composites the result over the frame (`sub_001826A0`). The
glow is about twenty offset copies of the downsample.

At render scale 1 the 256x128 surface holds 2.5x less detail than the
frame, so the copies blend into a soft halo. At render scale 3 the toolkit
renders the 256x128 surface at 768x384 and the frame at 1920x1440, so each
copy keeps the sign's crisp edges, and the offsets show as separate echoes:
the ring. The ring is a render-scale artefact (design D1); the light glow
itself is stock. Some players do not want the halo either way, so the glow
mod gets a second setting that removes it.

## What changes

- **Setting `mods."glow.light"`** (`RECOMP_GLOW_MOD_LIGHT`, off|on,
  default off, "Also remove the light glow"), on the Mods page. With the
  glow mod on and this on, the mod skips the light glow's composite
  `sub_001826A0`.
- **A hook slot** for `sub_001826A0` (`game.toml [mods]`, `no_st0`,
  `config/hook_functions.json`; ret_pop 8, a thiscall with two pushed
  arguments).
- Game env key, a `docs/env.md` row, a commented line in
  `packaging/config.default.toml`, test cases in `scripts/test_glow_mod.py`.

## What stays

- Off (the default), the light glow is drawn as stock, as before.
- The downsample and blur passes still run into their own surfaces; only
  the composite onto the frame is gone (design D2).
- The render-scale ring with the light glow kept is a toolkit follow-up
  (design D1), not fixed here.
