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
