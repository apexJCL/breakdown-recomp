# wide-view-cull Specification

## Purpose
Under hor+ or the FOV mod, the game's general view test (sub_00024880 planes for sub_00024900) follows the drawn view; stock passes through bit-exact.

## Requirements

### Requirement: Stock without the enhancements
The view test SHALL get the game's own arguments (65 degrees, 4/3) when
`display.aspect` is not wider than 4:3 and the fov mod does not widen the
camera, whatever FOV the camera slot has.

#### Scenario: Golden
- **WHEN** a golden runs (no `display.aspect`, fov mod off)
- **THEN** `sub_00024880` builds the planes from 65.0 and 4/3, as the generated code does

### Requirement: View test at the drawn width
The game SHALL build the view-test planes (`0x2A8D60`) wide enough for what
the camera slot's FOV and hor+ show, and never narrower than the game's.

#### Scenario: fov 90 at 16:10
- **WHEN** the fov mod is on with `fov` 90 at 16:10
- **THEN** the side planes span 90 degrees, the top and bottom ones the drawn vertical, and objects up to the screen edges (the exit sign and lock panel in the infirmary) are kept

#### Scenario: Stock FOV at 16:10
- **WHEN** `display.aspect` is 16:10 and the fov mod is off
- **THEN** the side planes span the hor+ width

#### Scenario: A/B off
- **WHEN** `RECOMP_DEBUG` holds `wide_fix=0`
- **THEN** the view test gets the game's own arguments

### Requirement: No player setting
The fix SHALL have no config key, menu entry or Mods page toggle.

#### Scenario: Menu
- **WHEN** the in-game menu is open
- **THEN** no item switches the view test
