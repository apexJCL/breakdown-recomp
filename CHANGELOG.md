# Changelog

What changed for players in each release of the BREAKDOWN static
recompilation, newest first, in the style of
[Keep a Changelog](https://keepachangelog.com/en/1.1.0/). Releases are
tagged `vYEAR.MONTH.N`, with `-rc.N` for release candidates, and each
release's section (`## [YEAR.MONTH.N] - YYYY-MM-DD`, the tag without its
v) is its notes on the
[releases page](https://github.com/apexJCL/breakdown-recomp/releases);
.github/workflows/release-wizard.yml stops when the tag has none.
No release contains game data: you build the game from your own disc.

## [Unreleased]

## [2026.12.5] - 2026-12-28

**A fix for the freeze at the first area change, and sharper pictures
above your screen's resolution.**

- **No more freeze at the first area change:** the first time you played,
  the game could stop for good when you left the opening area, while
  your graphics driver was still preparing the new area's shaders. It now
  waits for the picture to catch up instead.
- **Sharper above your screen's resolution:** a render scale larger than
  the screen (4x and up on a 1440p monitor) used to sample the frame once
  a pixel, so every scale past the screen's size showed the same jaggies,
  only slower. The frame is now averaged down on Windows, macOS and Linux,
  so the extra scale smooths the edges.

### For developers

- **Run-ahead at one segment:** the game sets the toolkit's walker
  run-ahead to depth 1 (was the default 64). The title rewrites the
  pushbuffers it jumps to while the previous frame may still run them,
  which a slow walk lost at depth 64. `RECOMP_DEBUG=run_ahead`
  still overrides it.
- **Pins:** xboxrecomp-cli v0.31.0 and toolkit blinx2-v0.18.2, up from
  v0.30.0 and blinx2-v0.18.1 (2026.12.4). gen/ regenerates on the next
  build (the CLI's generation key now covers middleware ranges; this game
  declares none).
- **Toolkit blinx2-v0.18.2:** netplay LAN discovery and the session mod
  hold-off; time-stretched session audio (WSOLA, bit-exact at tempo 1);
  occlusion counts at guest resolution above 1x (`occ_grid`); the
  occlusion settle budget follows `render.scale` (8 ms a 1x step, at most
  32 ms); the present averages a shrunk frame (D3D11, Metal); `det.pipe`
  and deterministic scheduling (direct wakes, one APU grant a step, the
  deterministic threads on one CPU on Linux and Windows); Android asks
  for a 60 Hz display mode and caps `render.scale` by memory.
- **CLI v0.31.0:** `[[pipeline.middleware]]`, third-party ranges whose
  functions read as the library's in gen; the new-game
  `config.default.toml` carries `det.pipe`.

## [2026.12.4] - 2026-12-25

**A toolkit and CLI update: a D3D11 renderer fix for one-frame glitches, and
cleaner analysis.**

- **No more one-frame slabs on Windows and the Steam Deck:** the D3D11
  renderer could hand a big batch of models a half-written vertex buffer
  when its ring wrapped mid-batch, so a skinned model could flash as a
  screen-wide slab for a frame (seen on BLiNX 1's ice stages). A batch
  now always gets one unbroken piece of the ring.

### For developers

- **Pins:** xboxrecomp-cli v0.30.0 and toolkit blinx2-v0.18.1, up from
  v0.29.0 and blinx2-v0.18.0 (2026.12.3). gen/ regenerates on the next
  build: the analysis no longer lifts switch-table runs as code (12 such
  starts in this game; no real function changes).
- **Toolkit blinx2-v0.18.1:** the D3D11 vertex ring never wraps inside a
  batch (one map per batch for all its streams and indices, grown for a
  batch larger than the ring; Metal waits for its last command buffer
  before resetting its rings; `RECOMP_PB_RING_STRESS=N` forces wraps);
  switch-table runs and `not_function` seeds stay out of the function
  list; `div`/`idiv` are defined for a zero divisor and `INT_MIN / -1`;
  `tools/translation_coverage` and `tools/ghidra_naming`; mod API v18.
- **CLI v0.30.0:** `derive` (tiered names from the names a game already
  has, and from a peer game of the same engine), `xdklib` and `xbsdb`
  (XDK library names), `gen_diff` (a regeneration changed names only)
  and `cross_match`; `[pipeline] names` may be the symbol map itself.

## [2026.12.3] - 2026-12-24

**A toolkit and CLI update: upstream xboxrecomp v0.19.0, saves from ordinary
zips, and Windows and macOS wizard fixes.**

- **Your console saves import from an ordinary zip:** the menu's saves
  import refused zips made with Windows' or macOS' own "Compress", since
  those compress their files. It now reads them, with the same size and
  integrity checks as before.
- **Windows builds get past certificate errors:** when setup's download
  failed Python's certificate check (an expired cross-signed certificate,
  or antivirus HTTPS scanning) the build stopped at NSIS or llvm-mingw.
  It now retries through Windows' own downloader, and every file is still
  checked against its pinned sha256.
- **The macOS wizard finds Homebrew when opened from Finder:** it read
  sdl3, openssl and libepoxy as missing even when they were installed, so
  macOS stayed greyed out. It now finds Homebrew, and runs one install at
  a time.

### For developers

- **Pins:** xboxrecomp-cli v0.29.0 and toolkit blinx2-v0.18.0, up from
  v0.28.0 and blinx2-v0.17.5 (2026.12.2). gen/ regenerates on the next
  build: upstream's narrow `div`/`idiv` replace this fork's lift (same
  code, other text), and every build now compiles with
  `-ffp-contract=off`.
- **Toolkit blinx2-v0.18.0:** upstream xboxrecomp v0.19.0 merged (where
  both sides fixed the same thing, upstream's fix is taken; this fork
  keeps its own pushbuffer executor); cross-host determinism for online
  co-op (vendored musl x87 transcendentals, exact `rcpss`/`rsqrtss`, x86
  default NaNs on arm64, occlusion results always waited for in the
  deterministic mode, `tools/det/compare.py`); wheel force feedback with
  a Wheel page and mod API v17; the touch layout editor
  (`touch.active_layout`); deflated entries in the saves import;
  `ARRAY_ELEMENT16` index runs in the walker (about 14% less walker time
  in heavy scenes); and the `rol`/`ror` by `cl` carry fix.
- **CLI v0.29.0:** `det replay` and `det compare`, the cross-host
  determinism gate for online co-op; `report` reads deflated save zips;
  Windows downloads retry a failed certificate check through
  `curl.exe` (Schannel); the macOS wizard finds Homebrew from a Finder
  launch.
- I took upstream's fixes wherever both sides had fixed the same bug, and
  left upstream's software rasteriser and fixed-function work out: they
  are written for upstream's own pushbuffer executor, which this fork
  does not use.

## [2026.12.2] - 2026-12-09

**A toolkit and CLI update: wheels and joysticks, render scale past 4x,
fewer draw calls, recompiler fixes that bring the game closer to the
console, and a wizard that builds on exFAT and FAT32 drives.**

- **Wheels and joysticks:** a wheel, pedal set or flight stick that is
  not a gamepad can now drive the game. On the menu's "Wheels and
  joysticks" page, turn the wheel or press a pedal to bind it, then set
  its range, dead zone and direction. On macOS and Linux (the Steam Deck
  included) for now; Windows comes later. A device you never bind is
  left alone.
- **Render scale past 4x:** the menu's Render scale is no longer capped
  at 4x; the factor is yours to pick. Only your GPU's limits lower it
  (its largest texture size), and each step costs more video memory and
  speed.
- **The wizard builds on exFAT and FAT32 drives:** a build folder on
  such a drive (a USB stick or an SD card, say) made the wizard stop and
  say the release had moved. It now builds there.
- **Fewer draw calls in busy scenes:** batches of triangles stay merged
  when the game sets the same state again, on every renderer.
- **Closer to the console:** when the game tests for zero right after
  two code paths meet, the recompiler now reads the result instead of a
  register the game has just overwritten, so the choices made that way
  come out as on the Xbox. It also locks `xchg` on memory as the console
  does, leaves the flags alone after a shift by zero, and fills memory
  in checked blocks. The game regenerates with these fixes when it
  builds.
- **A missing GPU backend** (D3D11 on a Mac without DXVK-native, for
  instance) now falls back to the CPU renderer with one log line instead
  of failing to start.

### For developers

- **Pins:** xboxrecomp-cli v0.28.0 and toolkit blinx2-v0.17.5, up from
  v0.25.0 and blinx2-v0.17.2 (2026.12.1). The lifter changes the
  generated code, so gen/ regenerates on the next build.
- **Toolkit blinx2-v0.17.3 to v0.17.5:** mod API v13 to v16 (host images
  and file-read filters, origins and `xboxrecomp_mods()` for drop-in mod
  packages, the tilt steering hooks, hidden mods); run-time text redrawn
  at the render scale (`textures.glyphs`, opt-in); an OpenGL ES 3
  backend and the Android APK with its launch page, touch layer and tilt
  steering (this game has no Android target); texture packs matched by
  level 0 after an exact miss; wheels and joysticks on the SDL hosts
  (`input.joysticks`); the overlay inside the window's safe area; and
  the lifter fixes: the zero-flag join, atomic `xchg` on memory, shifts
  by `cl` at a zero count, single reads for memory read-modify-write and
  `div`, and bounded `rep stos` fills; and `render.scale` with no fixed
  top (only the GPU's limits lower it).
- **CLI v0.26.0 to v0.28.0:** drop-in mod packages (`mods`), `--ccache`
  and per-stage generation keys, `enhance textures` AFS and TIM2
  sources, `sharpen`, level-0 keys and the ASTC stock cache, `golden run
  --backend gles`, the Android target in the wizard for games that list
  it, the wizard's headless `--prepare` and `--play` for RecompLauncher,
  and the wizard on drives that record no owner.

## [2026.12.1] - 2026-12-03

**A toolkit and CLI update: a reworked in-game menu, the Mac wizard's
new download name and steadier code discovery when the game builds.**

- **A reworked in-game menu:** sections sit on an icon rail with a help
  pane beside them, and the pad drives it all (LT and RT page between
  sections, the right stick scrolls the help, Start closes). Resetting
  settings on the Files page asks first, and the stock theme is clearer,
  with the Atkinson Hyperlegible face.
- **Windows builds get past a broken download mirror:** the wizard's
  setup fetched NSIS from whichever SourceForge mirror it was sent to,
  and one with an expired certificate stopped Windows builds in France.
  It now tries four named mirrors, each checked against the same
  sha256.
- **The Mac wizard has a new file name:**
  `breakdown-wizard-<version>-macos-arm64.zip` (it was `-macos.zip`), the
  name game launchers look for. A wizard you already have still finds
  new releases.
- **The README names the menu's Audio page**, where the master volume
  lives.
- **Steadier code discovery when the game builds:** the toolkit now
  finds by itself the functions the game's hand-made lists supply, and
  no longer mistakes jump tables or padding for code.

### For developers

- **Pins:** xboxrecomp-cli v0.25.0 and toolkit blinx2-v0.17.2, up from
  v0.24.0 and blinx2-v0.17.0 (2026.12.0).
- **Toolkit blinx2-v0.17.1:** shadow volumes that count into destination
  alpha skip the Hor+ 2D layer test on both backends; function discovery
  finds the starts the seed lists carried (EH unwind funclets,
  field-store dispatch, `call; int3` ends, tail jumps) and no longer
  starts functions on switch tables or padding; the recompiler removes a
  stale `recomp_stubs_unresolved.c` once nothing is left unresolved.
- **Toolkit blinx2-v0.17.2:** the menu rework (icon rail, help pane,
  pad-first focus, reset dialog, Atkinson Hyperlegible Bold, an opt-in
  game colour theme from `[overlay.theme]`), on-screen touch controls
  for iOS and Android, iPadOS and iPhone builds, `textures.edits` edit
  packs, mod API v12 (entry registers for hooks),
  `XBOX_SET_FOLLOWS_ASPECT`, the HUD table's `[[projection]]` and
  `[[split]]` rows, fixed-function lit colours under vertex programs,
  and a POSIX contiguous-RAM mapping leak fixed.
- **CLI v0.25.0:** launcher listings (`.decompbuddy.json` at every public
  export, `recomplauncher.json` from `[wizard.launcher]`), `enhance
  textures unpack` and `repack`, doctor notes for missing
  `config.default.toml` rows, a WARNING naming unresolved indirect calls
  in golden and bench runs, and goldens must pin the menu and the stats
  overlay off; `setup` falls back to four named SourceForge mirrors when
  the NSIS download fails, `hud-map` knows `[[projection]]` and
  `[[split]]`, and `enhance overlay` makes the menu's game colour
  theme from the owner's dump.

## [2026.12.0] - 2026-12-01

**BREAKDOWN on PC, Mac and Steam Deck: the first release.** Build it from
your own disc with the wizard, and play the opening and the first level on
Windows, the Steam Deck (a native Linux build, no Proton) or an Apple
silicon Mac.

- **Plays on Windows, the Steam Deck and macOS.** The intro movies, the
  title, the menus and the first level run under control, with Direct3D 11
  on Windows, DXVK on the Deck and Linux, and Metal on the Mac.
- **Wider field of view (optional).** A new mod on the menu's Mods page,
  off by default: widens the first-person view from the game's 65 degrees
  to 90, or anything from 65 to 110.
- **Remove the ghost image (optional).** The glow mod on the menu's Mods
  page, off by default: turns off the blurred, see-through copy the game
  lays over many scenes. A second setting also removes the light glow
  round lamps and signs, which shows offset copies at high render scales.
- **Widescreen without pop-in at the sides.** With Render > Aspect ratio
  wider than 4:3, the game now draws what the wider picture shows instead
  of dropping it at the old 4:3 edge.
- **The toolkit's menu and enhancements:** render scale up to 4x,
  widescreen, anisotropic filtering, CRT and FSR shaders, and the movie
  fit and fill choices, all from the in-game menu (F10).

Known issues: on the Mac some scenes draw differently from Windows (the
smoke at the start of the first level, the camera's timing in places); at
a wide aspect ratio the Deck can show a thin wrong strip at the bottom;
play near the first level stops responding now and then. Nobody has
played the whole game through yet.

### For developers

- **Pins:** xboxrecomp-cli v0.24.0 and toolkit blinx2-v0.17.0, the first
  public tags with everything the game needs (D3D InsertCallback delivery,
  CRYCB_TO_RGB movies, packed INLINE_ARRAY captions, Hor+ post passes).
