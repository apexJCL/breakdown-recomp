# glow-light-mod Specification

## Purpose
A second glow-mod setting that removes the light glow by skipping its composite (sub_001826A0) while the glow mod is on; off by default.

## Requirements

### Requirement: The light glow setting is opt-in
The glow mod's `glow.light` setting SHALL default to off. While it is off,
or while the glow mod is off, the light glow SHALL be drawn as stock.

#### Scenario: Default
- **WHEN** neither `RECOMP_GLOW_MOD_LIGHT` nor `mods."glow.light"` is set
- **THEN** `sub_001826A0` runs as the game calls it

### Requirement: On, the light glow is gone
While `glow.enable` and `glow.light` are both on, the mod SHALL skip every
call to `sub_001826A0`, and SHALL run the composite's closing state reset
`sub_00190270` in its place whenever the composite would have drawn.

#### Scenario: A scene with the light glow
- **WHEN** `glow.enable` and `glow.light` are both on
- **THEN** the light glow's composite onto the frame is not drawn, the
  frame stays the render target for the rest of the frame, and the
  picture is not black

### Requirement: The skip is balanced
The hook slot for `sub_001826A0` SHALL pop the two pushed arguments
(ret_pop 8) and push no x87 result.

#### Scenario: Hook file
- **WHEN** `scripts/test_glow_mod.py` runs
- **THEN** `config/hook_functions.json` lists `0x001826A0` with ret_pop 8,
  x87 false, and in `no_st0`
