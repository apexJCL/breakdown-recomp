# fov-mod Specification

## Purpose
An opt-in mod that widens the camera's field of view (slider 65-110 degrees) by hooking the game's angle in sub_00021D80; off by default, stock unchanged.

## Requirements

### Requirement: The fov mod is opt-in
The `fov` mod SHALL default to off. While it is off, no camera's FOV SHALL
change.

#### Scenario: Default
- **WHEN** neither `RECOMP_FOV` nor `mods."fov.enable"` is set
- **THEN** every camera slot gets the FOV its caller passes and the game is stock

### Requirement: On, the first-person camera widens
Switched on, the mod SHALL replace the stock FOV 0x2E38 that
`sub_00064220` passes to `sub_00021D80` with the game angle that shows
`mods."fov.fov"` degrees across the display under hor+.

#### Scenario: 90 degrees at 16:10
- **WHEN** the mod is on with `fov` 90 and `display.aspect` 16:10
- **THEN** the first-person camera's slot holds 0x389D (79.6 degrees at 4:3)

#### Scenario: Not wider than stock
- **WHEN** `fov` is at or below the stock FOV on screen (74.8 at 16:10)
- **THEN** the slot keeps 0x2E38

### Requirement: Other cameras keep their FOV
The mod SHALL leave every call to `sub_00021D80` from another call site, or
with another FOV, unchanged.

#### Scenario: Cutscene
- **WHEN** a cutscene or event camera sets its slot
- **THEN** its FOV is the caller's
