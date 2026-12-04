# horplus-cull Specification

## Purpose
Under hor+, the game's side cull planes (sub_0018BD20) widen to the drawn width, so objects at the wide edges stay drawn; automatic, a no-op at 4:3.

## Requirements

### Requirement: Stock at 4:3
The hor+ side cull SHALL change nothing while `display.aspect` is unset or
not wider than 4:3.

#### Scenario: Golden
- **WHEN** a golden runs (no `display.aspect`)
- **THEN** `sub_0018BD20` builds its planes from the game's projection, as the generated code does

### Requirement: Side planes at the hor+ width
With a `display.aspect` A wider than 4:3, the game SHALL build the side
cull planes of each perspective projection from that projection with its x
column scaled by (4/3)/A, and SHALL leave the projection as the game set it
once `sub_0018BD20` returns.

#### Scenario: 16:10
- **WHEN** `display.aspect` is 16:10
- **THEN** objects up to the hor+ edges (NDC x +-1.2) are kept, and the device gets the game's projection

#### Scenario: A/B off
- **WHEN** `RECOMP_DEBUG` holds `wide_fix=0`
- **THEN** the game culls at its own 4:3 planes

### Requirement: No player setting
The fix SHALL have no config key, menu entry or Mods page toggle.

#### Scenario: Menu
- **WHEN** the in-game menu is open at 16:10
- **THEN** no item switches the side cull

### Requirement: Composes with the fov mod
The cull SHALL cover the on-screen width with the fov mod on or off.

#### Scenario: FOV 90 at 16:10
- **WHEN** the fov mod is on with `fov` 90 at 16:10
- **THEN** the side planes bound the 90-degree view on screen
