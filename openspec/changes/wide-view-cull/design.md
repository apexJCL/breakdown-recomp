## Finding the cull

- At 16:10 with fov 90 the exit sign is missing even with the
  `sub_0018BD20` side planes opened 60 times, but it is drawn at the stock
  FOV. So the cull depends on the FOV and not on those planes.
- A diagnostic logged every draw entry registered per pass
  (`0x29F71C`/`0x29F738`) around the turn. The lists are the same at fov 90
  and at stock. So the objects are culled inside their draw callbacks, not
  at registration.
- Pass -1 holds `EVENT_PORTAL_HEAP` (draw `sub_000388F0`) and
  `EVENT_CELL_HEAP` (`sub_00024BD0`), and pass 0 holds `EVENT_OBJ_HEAP`
  (`sub_00034570`). Each of them tests a bounding sphere with
  `sub_00024900` (or `sub_00024950`), against the four planes at
  `0x2A8D60`. About 40 actor and effect draw functions use the same test.
- Those planes are written only by `sub_00024720`, from the angles
  `sub_00024880` stores at `0x2A8DB8`/`0x2A8DBC`. Its only caller is the
  per-slot camera copy `sub_00021F90`, which pushes the constants
  `0x42820000` (65.0), `0x3FAAAAAB` (4/3) and `0x44FA0000` (2000).

## The game's frustum

`sub_00024880(view, fov, aspect, far)` takes:

- the side angle as 0x4000 - (fov/720) x 65536, in the 65536-per-turn
  units;
- the top and bottom angle as 0x4000 - (fov/720/aspect) x 65536.

It then rotates the view basis by those angles to get the four side
planes. That is a linear split of the angle (no tan), and fov is the full
horizontal angle. The game's projection (`sub_00191E00`) also takes the
slot FOV as the horizontal angle across the 4:3 frame. So at stock the two
agree on the sides, 65 degrees.

## The fix

For each call, from the slot `sub_00021F90` has just copied:

- f = the slot FOV (`0x29C5D8`, 65536 = 360 degrees); a = the slot aspect
  (`0x29C5D4`); w = A/(4/3) under hor+, else 1;
- the drawn side half-angle is atan(tan(f/2) x w): hor+ widens the sides;
- the drawn top half-angle is atan(tan(f/2)/a): hor+ keeps the vertical;
- the test's own halves are fov/2 at the side and fov/2/aspect at the top
  (linear, 32.5 and 24.375 degrees for the game's arguments);
- each half becomes the drawn one where that is wider, and the call gets
  fov' = 2 x side and aspect' = side/top.

So both edges bound the drawn view, and neither is ever narrower than the
game's. The game's linear top (24.375 degrees) is already a little under
the drawn one at stock (25.5 at a slot aspect of 4/3, 26.1 at the default
1.2987), so the top grows a little under hor+ too. When neither half grows
(a narrower slot) the game's arguments pass through to the bit.

**Gate.** It acts only under hor+ (the factor is set) or while the fov mod
widens the first-person camera (`fov_mod_widened()`). Otherwise the call is
the generated one. The setter's other callers pass FOVs of their own (the
player's `+0x450`, two values from `sub_00025100`), and if any stock camera
goes past 65 degrees, a stock run still gets the game's test.
`scripts/test_wide_cull.py` checks the geometry (both halves against the
drawn ones, the default slot aspect, fov 90 at 16:10) and the exact
pass-through.

The arguments are rewritten in place on the guest stack, where the caller
pushed them. The caller pops them unread.

Each distinct widened slot FOV is logged once (up to six): `[WIDE] view cull
<deg> deg, aspect <a> for slot fov 0x<fov>`, so the fov mod's angle shows
next to the other cameras'.

## Gameplay

The view test is not only a draw cull. Two known readers feed game logic:

- `sub_00167340`, the draw (+0x28) of an actor whose update (+0x20) is
  `sub_00167D80`, stores the test result in `actor+0x6E0`. The update reads
  it to pick a state switch (it writes `+0x544` and state 0x13): AI that
  depends on being on screen. `sub_00176040` also reads it, apparently for
  a debug print.
- `sub_001524E0` is an update callback. When its point fails the test and
  lies beyond a distance, it calls `sub_00152470` and resets its timer: an
  off-screen spawn or act.

With the test widened, these follow what is drawn. Without it, under hor+
or the fov mod, an actor drawn at the edge thinks it is unseen, and the
spawner can act in view. Following the picture is the intended behaviour of
those opt-in modes. At stock nothing changes (the gate). Callers not yet
classified: `sub_0010DC20` (it counts per item), `sub_00014EB0`,
`sub_0006B7B0`, and `sub_00024B50` (the cell and portal recursion).

## Kill switch

`wide_fix=0` keeps both the side planes and this test as the game's. The
key is read through `recomp_env` per call (the view test runs at 4:3 with
the fov mod too, where the hor+ factor is 0).

## Composition

- **fov mod.** It writes the slot FOV, which this reads, so the test
  follows it at 4:3 and wider. `fov_mod_widened()` says when it does.
- **horplus-cull.** It widens the other plane set (`0x435460`,
  `sub_0018D870`/`sub_0018D950`), which a different set of draws uses.
  Both are needed.
- **glow mod.** Not involved. It skips the soft-copy filter
  `sub_00180680` and no cull.
