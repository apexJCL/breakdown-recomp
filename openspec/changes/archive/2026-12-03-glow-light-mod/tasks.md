## 1. Spec

- [x] 1.1 proposal, design, spec

## 2. Code (breakdown `feat/ITEM-light-glow`)

- [x] 2.1 hook slot for `sub_001826A0` (`game.toml [mods]`, `no_st0`), `config/hook_functions.json` (ret_pop 8)
- [x] 2.2 `src/glow_mod.c`: the `light` setting; its pre runs `sub_00190270` (guest_call) when the
  composite would draw, then skips (design D2)
- [x] 2.3 game env key, `docs/env.md`, `packaging/config.default.toml`
- [x] 2.4 `scripts/test_glow_mod.py`: VAs, ret_pop per function, env keys

## 3. Checks

- [x] 3.1 Mac build (ENHANCE on, toolkit pin b1af3720), rc 0
- [x] 3.2 Metal A/B, private in `runs/ITEM/`. Base: `s1-on`, `s3-on` (glow mod on, light glow kept).
  Evidence for the composite skip: `c1-light` (scale 1, MLOG at flip 5500) and `c3-light` (scale 3), exe
  `breakdown_recomp.light2` (sha256 9622c0b6ec61…), and `d1-light` with the reset call (exe `.light3`).
  Counting BEGINs in flip 5500's MLOG, the frame has 330 instead of 331: the composite (the 318th BEGIN
  in `s1-on`, colour offset `0x718000`, texture `0x16B2000`) is gone, the downsample and the five blur
  passes still go to `0x16D2000` and `0x16B2000`, the frame stays the target (`0x718000`) after them, and
  the picture is not black. `s1-light` and `s3-light` are the rejected pair skip (exe `.light1`, black
  frames; design D2), not evidence for this change. `d1-light` (reset call, exe `.light3`, sha256 45bb3d886d9c…) caught a
  different scene at flip 5500 (375 BEGINs): again no draw onto the frame samples `0x16B2000` (one in
  `s1-on`), the frame stays the target after the blur, the picture is not black
- [x] 3.3 scale 1 vs 3 glow layer around the exit and arrow signs (design D1)
- [x] 3.4 D3D11 goldens with the mod off, PC native (exe sha256 28892e8744ca…, toolkit b1af3720):
  title pass, menu pass (all CLOSE), play FAIL-RUN at flip 6250 with 0/6250 presents mismatched. That
  is the known intermittent stop on this toolkit pin (hon_under_A_out.evd not-found loop, vblank alive),
  which bd-platforms hit on main as well; not caused by this change

## 4. Follow-up

- [x] 4.1 (moved to follow-up the tracker item) toolkit: render small offscreen glow surfaces at guest resolution so the light glow's taps do
  not ring at render scale > 1 (design D1; option A in notes/breakdown-boot/review-ITEM-20261130.md)
