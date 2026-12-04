## Why

After the hor+ side cull (horplus-cull) the user still saw objects
pop near the screen edges on the Deck (16:10, fov mod 90): in the
infirmary at the "Who are you?" dialogue, the green exit sign over the door
and the lock panel beside it vanish as the camera turns, and the medical
equipment at the left edge is missing. Some of them sit inside the old 4:3
band, so this is a second cull that the side planes don't cover.

The cause is the game's general view test, `sub_00024900`: a sphere checked
against four planes at `0x2A8D60`. The portals and cells, the event objects
(signs, panels, props) and most actors use it. `sub_00024880` builds those
planes, and `sub_00021F90` calls it for every camera slot with fixed values:
65 degrees across the frame, aspect 4/3, far 2000. The test ignores the
slot's own FOV (the fov mod's wider angle) and hor+. So with the fov mod,
objects are dropped inside the 4:3 band. Under hor+, they are dropped past
its edges even at the stock FOV.

## What changes

- **The view test at the drawn width** (`src/wide_cull.c`,
  `wide_cull_cells`): a wrapper for `sub_00024880` (in
  `src/recomp_manual.c`; the generated body becomes `sub_00024880_gen`)
  replaces the fixed angle and aspect with ones that cover what is drawn:
  - the side half-angle is atan(tan(f/2) x A/(4/3)), from the slot's FOV f
    (`0x29C5D8`) and the hor+ width;
  - the top half-angle is atan(tan(f/2)/a), from the slot's aspect a
    (`0x29C5D4`).

  Each replaces the game's angle only where it is wider, so the test is
  never narrowed.
- **Only under an enhancement.** It acts only under hor+ (`display.aspect`
  wider than 4:3) or while the fov mod widens the camera. Otherwise the
  call is the generated one, even for the game's own cameras wider than
  65 degrees.
- **No setting, automatic**, like the side cull. The same debug key,
  `RECOMP_DEBUG=wide_fix=0`, now keeps both culls as the game's.

## What stays

- Without hor+ and the fov mod the test gets the game's own arguments,
  whatever the slot's FOV. The goldens run stock, so they are unchanged.
- The view test also drives game logic: an actor's on-screen flag that its
  AI reads (`sub_00167340` into `actor+0x6E0`, read by `sub_00167D80`) and
  an off-screen spawner (`sub_001524E0`). Under hor+ or the fov mod they
  follow what is drawn (see design.md, "Gameplay"). That is the intended
  behaviour of those opt-in modes, and it never applies at stock.
- The view test itself, the projection and the picture are untouched. Only
  the planes' angles change, so fewer objects are dropped at the edges.
