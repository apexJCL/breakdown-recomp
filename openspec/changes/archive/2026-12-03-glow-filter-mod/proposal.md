## Why

On the Deck the user sees a duplicated, semi-transparent, shifted or blurred
copy of the picture laid over it. The frame trace shows where it
comes from: the game's own glow filter. At the end of each frame the glow
manager (`[0x29CC20]`, draw callback `sub_00012A00`) scales the frame into a
256x256 square and redraws the whole frame through a combiner that
soft-lights it with the square's luminance and screens that luminance over
it. The square is 2.5x smaller than the frame, so its bright shapes come back
soft and a little off the sharp ones: a ghost of every bright edge. It is
there at 4:3 and render scale 1, with or without hor+, and in the Xbox One
backward-compatibility captures, so it is stock, not a toolkit bug. Some
players dislike it, so removing it is an opt-in mod, like BLiNX 1's soften
mod.

## What changes

- **The `glow` mod** (`src/glow_mod.c`, mod API v4, default off). It skips
  the glow manager's filter call `sub_00180680` (the 256x256 copy and the
  soft-light and screen redraw), so nothing of that pass is drawn.
- **Setting:** `mods."glow.enable"` (`RECOMP_GLOW_MOD`, off|on, "Remove
  the ghost image"), also on the menu's Mods page.
- **A hook slot** for `sub_00180680` (`game.toml [mods]`,
  `config/hook_functions.json`).
- **Game env keys** in `src/env/recomp_env_game.h`, rows in `docs/env.md`,
  commented lines in `packaging/config.default.toml`.

## What stays

- Off, the game is stock: the hooks' pres are not called. The generated
  code changes only by the hook slot.
- The light glow around bright lights (`sub_00182950` and `sub_00182B00`)
  is drawn as stock: there is no clean point to skip it (design D2). The
  glow manager's per-object passes (its object list at `+0x210`) are untouched. `sub_00180140` (a centre-scaled
  overlay the manager draws while `[manager + 0x4C]` is below 1.0) and the
  rest of the frame are untouched.
