## 1. Spec

- [x] 1.1 proposal, design, spec

## 2. Code (breakdown `feat/ITEM-ghost`)

- [x] 2.1 hook slot for `sub_00180680` (`game.toml [mods]`, `no_st0`), `config/hook_functions.json`
- [x] 2.2 `src/glow_mod.c/.h`: the mod (API v4), off by default
- [x] 2.3 `src/main.c`: mod table entry
- [x] 2.4 CMake source, game env keys, `docs/env.md`, `packaging/config.default.toml`
- [x] 2.5 `scripts/test_glow_mod.py`: the hook VAs and env keys agree across the source, game.toml, the hook slot file and docs

## 3. Checks

- [x] 3.1 Mac build (ENHANCE on, toolkit pin b1af3720), rc 0, no warnings in the game's files
- [x] 3.2 Metal frames with the mod off and on, 4:3 scale 1 and the Deck setup (16:10, scale 3), private in
  `runs/ITEM/` (`ab-*`, `ab-cmp-*.png`). The log shows `mods=glow` once the mod skips a pass. At flip
  5500 the frame has 224 draws instead of 226: draws 195 and 196 (the 256x256 copy and the soft-light
  redraw) are gone, and the light glow (188-194) stays. The haze and the soft halo of bright edges go
  (RMSE off vs on 0.11 at 4:3, 0.08 on the Deck setup). With the mod off the frames match the base exe
  (26baa52) to within run noise (RMSE 0.0005).
- [x] 3.3 PC D3D11 goldens (title, menu, play) with the mod off, natively on the Windows PC at ca1dfd0
  (exe run 0d01bd7fe966): title pass (20261129-225513), menu pass (-225555), play pass
  (-225643; door 0.377, cabinet 0.656, paused 0.243; 14992 flips, 35.7/s), 0 present mismatches

## 4. Review fixes (the review)

- [x] 4.1 H1: the `glow.bloom` setting pointed at `sub_00180140`, which is not the light glow. Retargets tried
  at flip 5500: `sub_00181560` (`runs/ITEM/ab3-43-bloom`) left 224 draws with 188-194 in place;
  `sub_00182B00` (`ab4-43-bloom`) removed the blur and composite but left the target on `0x16D2000`, a black
  screen (D2). No clean skip point within the time box, so the setting is dropped; the light glow stays stock.
- [x] 4.2 L1-L2: the filter strengths are floats ("above 0"); `sub_00180140` runs while `[+0x4C]` is below 1.0
- [x] 4.3 L3: `mods=` lists the mod only for frames where it skipped the filter (`on_frame`); the mod-on run
  shows `mods=glow` and `mods=none` alternating with the scene
- [x] 4.4 L4: `test_glow_mod.py` checks the hooked VA is in both `no_st0` lists with ret_pop 0 and no x87
- [x] 4.5 N1: `src/main.c` comments name the mods
