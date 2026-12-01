## 1. Spec

- [x] 1.1 proposal, design, spec

## 2. Code (breakdown `feat/ITEM-fov`)

- [x] 2.1 hook slot for `sub_00021D80` (`game.toml [mods]`, `no_st0`), `config/hook_functions.json`
- [x] 2.2 `src/recomp_manual.c`: the Swap wrapper calls the mod frame
- [x] 2.3 `src/fov_mod.c/.h`: the mod (API v4), off by default
- [x] 2.4 `src/main.c`: mod table before `xbox_enhance_init`
- [x] 2.5 CMake sources and game env keys, `src/env/recomp_env_game.h`, `docs/env.md`, `packaging/config.default.toml`

## 3. Checks

- [x] 3.1 Mac build (ENHANCE on), rc 0, no warnings in the game's files
- [x] 3.2 `RECOMP_TRACE=fov` map of the call sites in play and in cutscenes:
  over the golden play route (boot, the lab opening with its scripted door
  view, free control to f14100) one site only, `0x642DB` in
  `sub_00064220`, FOV 0x2E38, frame aspect 1.2987. The scripted views of
  the opening are that same camera, so they widen too; no other camera
  was reached. The FMV movies are not 3D.
- [x] 3.3 Metal screenshots at stock, 90 and 110 (16:10), private in
  `runs/ITEM/` (`cmp/cmp_*.png`). The route shows no first-person
  arms or weapon; the player's body (legs on the bed in the opening) is
  drawn through the same camera and comes into view at 110, so it is
  world geometry, not a view model with a projection of its own.
- [x] 3.4 PC D3D11 goldens (title, menu, play) with the mod off, natively on
  the Windows PC (exe run b8ec3be78879): title pass (20261129-211423), menu
  pass (-211507), play pass on the rerun (-212532; door 0.377, cabinet
  0.654, paused 0.210; 15019 flips, 35.8/s). Run 1 of play stopped at
  6258 flips, the known walk stop also seen on main the same day.
