## 1. Spec

- [x] 1.1 proposal, design, spec
- [x] 1.2 automatic, no setting or menu entry (the user, 2026-11-29): the first cut was a `wide` mod with a Mods page toggle

## 2. Code (breakdown `fix/ITEM-horplus-cull`)

- [x] 2.1 `src/wide_cull.c/.h`: the scale, the aspect read once, the `wide_fix` debug key
- [x] 2.2 `src/recomp_manual.c`: the `sub_0018BD20` wrapper over `sub_0018BD20_gen`; analyze + recomp
- [x] 2.3 CMake source, the debug env row, `docs/env.md` (Debug); fov docs point the sides here
- [x] 2.4 `scripts/test_wide_cull.py`: the factor per aspect

## 3. Checks

- [x] 3.1 Mac build (ENHANCE on), rc 0, no warnings in the game's files
- [x] 3.2 Metal frames at 16:10 (stock FOV and fov 90), `wide_fix=0` vs default, private in `runs/ITEM/`: objects in the side bands are drawn only with the widened planes (stock flips 8550-11850, fov 90 likewise); the centre matches up to animation noise
- [x] 3.3 PC D3D11 goldens (title, menu, play), stock aspect: pass on f84cbca
