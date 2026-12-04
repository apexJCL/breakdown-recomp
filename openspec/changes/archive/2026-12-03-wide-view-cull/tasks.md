## 1. Spec

- [x] 1.1 proposal, design, spec

## 2. Code (breakdown `fix/ITEM-cull2`)

- [x] 2.1 `src/wide_cull.c/.h`: `wide_cull_cells`, `wide_view_args`; `wide_fix=0` covers both culls
- [x] 2.2 `src/recomp_manual.c`: the `sub_00024880` wrapper over `sub_00024880_gen`; recomp
- [x] 2.3 `docs/env.md`: the `wide_fix` row names both culls
- [x] 2.4 `scripts/test_wide_cull.py`: the angles per aspect and FOV, stock exact

## 3. Checks

- [x] 3.1 Mac build (ENHANCE on)
- [x] 3.2 Metal frames at 16:10, infirmary (`runs/ITEM/`): the exit sign and panel are drawn at fov 90 and stock with the fix, and missing with `wide_fix=0`
- [x] 3.3 PC D3D11 goldens (title, menu, play), stock aspect

## 4. Review (2026-12-01)

- [x] 4.1 rebase on main df463f1 (the `GLOW_MOD_LIGHT` row kept), regenerate gen
- [x] 4.2 gate: hor+ or `fov_mod_widened()`, else the generated call
- [x] 4.3 the top follows the drawn vertical, never narrower
- [x] 4.4 design: the gameplay readers; the spec's stock requirement
- [x] 4.5 log each widened slot FOV (up to six); tests check the geometry and the 1.2987 slot
- [x] 4.6 Mac build, Metal infirmary A/B (fov 90 at 16:10; stock 4:3 equal to `wide_fix=0`), PC D3D11 goldens
