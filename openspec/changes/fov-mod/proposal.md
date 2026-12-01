## Why

Breakdown's first-person camera has a narrow field of view: 65 degrees
across a 4:3 picture, about 75 across a 16:10 one under the toolkit's hor+.
Narrow early-2000s FOVs make some players dizzy, and the user asked for a
wider one, 90 degrees as the target. Widening the picture on the
host side (a zoom-out in the renderer) would leave the game culling at its
own narrower frustum, so objects would vanish at the edges. The change has
to go through the game's own FOV.

## What changes

- **The `fov` mod** (`src/fov_mod.c`, mod API v4, default off). It hooks the
  camera slot setter `sub_00021D80` and, on the call from the player's
  first-person camera only (`sub_00064220`, matched by return address),
  replaces the stock FOV 0x2E38 with the angle that shows the chosen
  horizontal FOV on screen. The game's projection and culling both read the
  slot, so culling follows.
- **Settings:** `mods."fov.enable"` (`RECOMP_FOV`, off|on) and
  `mods."fov.fov"` (`RECOMP_FOV_DEG`), a slider in degrees of horizontal FOV
  on screen at the display's aspect, 65 to 110 in steps of 1, default 90.
  At or below the stock FOV on screen the game's value is kept.
- **A hook slot** for `sub_00021D80` (`game.toml [mods]`,
  `config/hook_functions.json`).
- **The mod frame:** `src/recomp_manual.c` wraps the XDK's D3DDevice_Swap
  (`sub_001C3EF0`) to call `xbox_mod_frame()` once per frame, so the Mods
  page can switch the mod on and off live.
- **The game's own env keys** (`src/env/recomp_env_game.h`, first ones for
  this game) and their rows in `docs/env.md`.

## What stays

- Off, the game is stock: the hook's pre is not called, and the generated
  code is the same apart from the hook slot and the Swap wrapper.
- Other cameras keep their own FOVs: the setter's other call sites
  (`sub_0001E5C0`, `sub_00134F10`, `sub_00134FC0`, ...) are never
  rewritten. The level's scripted first-person views use the player's
  camera, so they widen with play; the FMV movies are not 3D.
