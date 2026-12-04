# glow-filter-mod Specification

## Purpose
An opt-in glow mod that removes the game's ghost-image frame filter (sub_00180680); off by default, stock unchanged.

## Requirements

### Requirement: The glow mod is opt-in
The `glow` mod SHALL default to off. While it is off, the game's glow
filter SHALL be drawn as stock.

#### Scenario: Default
- **WHEN** neither `RECOMP_GLOW_MOD` nor `mods."glow.enable"` is set
- **THEN** `sub_00180680` runs as the game calls it

### Requirement: On, the ghost image is gone
Switched on, the mod SHALL skip every call to `sub_00180680`.

#### Scenario: A scene with the filter
- **WHEN** the mod is on and the glow manager's filter flag is 1
- **THEN** the frame has no 256x256 copy pass and no soft-light redraw

### Requirement: The rest of the glow manager is untouched
The mod SHALL NOT skip the light glow (`sub_00182950`, `sub_00182B00`),
the per-object passes or `sub_00180140`.

#### Scenario: Mod on
- **WHEN** the mod is on
- **THEN** the light glow's downsample, four blur taps and composite are
  drawn as stock, and only the filter's two draws are gone
