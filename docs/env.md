# Environment variables

The runtime reads every variable through one table, `RECOMP_ENV_KEYS` in the
toolkit's `src/platform/recomp_env.h`, once at startup; the toolkit's own keys
are documented there (`RECOMP_TRACE=help` or `RECOMP_DEBUG=help` prints the
whole table). This page lists only this game's own keys, defined in
`src/env/recomp_env_game.h`, which the toolkit table pulls in through its
`RECOMP_ENV_GAME_KEYS` hook (CMakeLists.txt sets `RECOMP_ENV_HAVE_GAME_KEYS`
on the `recomp_env` target).

Tiers as in the toolkit: config keys are their own variables, trace keys go
in `RECOMP_TRACE=...`, debug keys in `RECOMP_DEBUG=...`.

## Config

| Name | Meaning | Read at |
|---|---|---|
| `RECOMP_FOV` | `mods."fov.enable"`: `off` (stock) or `on`; enhancements layer only. `on` turns on the `fov` mod (`src/fov_mod.c`, openspec change fov-mod): the FOV the player's first-person camera passes to the camera slot setter `sub_00021D80` (0x2E38, 65 degrees horizontal across the frame, the player object's `+0x450`, from `sub_00064220`) becomes the angle that shows `RECOMP_FOV_DEG` degrees across the display. The game's projection and side cull planes read the slot, so they follow across the game's 4:3 width; the hor+ sides past it, and the game's view test (built from a fixed 65 degrees), are widened on their own (`src/wide_cull.c`, debug key `wide_fix`). Only that call and only the stock value are rewritten: the setter's other callers and any other FOV pass through. The level's scripted first-person views are the player's camera and widen with play. Also on the menu's Mods page, as "Wider field of view", live; set by env, the setting is read-only there | `src/fov_mod.c:68` |
| `RECOMP_FOV_DEG` | `mods."fov.fov"`: `65` to `110` in steps of `1` (default `90`), the horizontal field of view on screen in degrees at the `display.aspect`. Under hor+ the vertical FOV is the game's, so the game angle is 2 atan(tan(deg / 2) x (4/3) / aspect): 90 at 16:10 is a game angle of 79.6 degrees (0x389D). Stock on screen is 65.0 at 4:3, 74.8 at 16:10, 80.7 at 16:9; a value at or below it keeps the game's 0x2E38. Out of range is clamped and snapped with one `[MOD]` line | `src/fov_mod.c:72` |
| `RECOMP_GLOW_MOD` | `mods."glow.enable"`: `off` (stock) or `on`; enhancements layer only. `on` turns on the `glow` mod (`src/glow_mod.c`, openspec change glow-filter-mod): it skips the glow manager's filter pass `sub_00180680`, which scales the frame into a 256x256 copy and redraws the frame soft-lit (0.9) and screened (0.6) with that copy's luminance, the blurred see-through ghost of bright edges laid over the picture. Nothing of that pass is drawn; the frame is what the game shows in a scene without the filter. Also on the menu's Mods page, as "Remove the ghost image", live; set by env, the setting is read-only there | `src/glow_mod.c:63` |
| `RECOMP_GLOW_MOD_LIGHT` | `mods."glow.light"`: `off` (stock) or `on`; read only while `RECOMP_GLOW_MOD` is on. `on` also removes the glow manager's light glow, the soft glow around lights and bright signs, by skipping its composite `sub_001826A0`, the one draw of it that lands on the frame (the frame downsampled to the 256x128 surface `0x16D2000` by `sub_00182950`, blurred by five passes of four offset taps in `sub_00182B00`, added back at 0.5). The downsample and blur still run, into surfaces nothing then reads, and the mod runs the composite's closing state reset `sub_00190270` itself; `sub_00182B00` still makes the frame the render target again. Also on the menu's Mods page, as "Also remove the light glow", live; set by env, the setting is read-only there | `src/glow_mod.c:69` |

## Trace

| Old name | Key | Meaning | Read at |
|---|---|---|---|
| - | `fov` | with the `fov` mod on: one `[MOD fov] camera set from <return address>: fov ...` line per distinct call site and FOV passed to `sub_00021D80`, with the frame camera's aspect (`[0x29C5D4]`), to map the game's cameras | `src/fov_mod.c:179` |

## Debug

| Old name | Key | Meaning | Read at |
|---|---|---|---|
| - | `wide_fix` | `=0` keeps the game's side cull and view test, for A/B runs. By default two culls are widened. (1) With a `display.aspect` wider than 4:3, the side cull planes the game builds from each perspective projection (`sub_0018BD20`, into `0x435460`) come from the projection with its x column scaled by (4/3)/aspect, so what hor+ shows past the old 4:3 edge is drawn instead of popping in there; the projection the device gets is unchanged (openspec change horplus-cull). (2) The game's view test (`sub_00024900`, planes at `0x2A8D60`: portals, cells, signs and props, most actors) is built by `sub_00024880` from a fixed 65 degrees at 4/3; it gets the side and top angles the camera slot's FOV (the fov mod) and hor+ show instead, never narrower (openspec change wide-view-cull). No setting or menu entry. Without hor+ or the fov mod nothing changes, whatever FOV a camera passes; the view test also feeds game logic (an actor AI on-screen flag, an off-screen spawner), which then follows what is drawn. `[WIDE]` lines say which applies | `src/wide_cull.c:97` |
