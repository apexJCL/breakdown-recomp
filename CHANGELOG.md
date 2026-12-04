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
