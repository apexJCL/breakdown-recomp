# BREAKDOWN

<!-- xbr:badges -->
[![Release](https://img.shields.io/github/v/release/apexJCL/breakdown-recomp)](https://github.com/apexJCL/breakdown-recomp/releases/latest) ![Windows](https://img.shields.io/badge/Windows-x64-0078D6) ![macOS](https://img.shields.io/badge/macOS-Apple%20silicon-000000?logo=apple) ![Linux](https://img.shields.io/badge/Linux-x64-FCC624?logo=linux&logoColor=black) ![Steam Deck](https://img.shields.io/badge/Steam%20Deck-native-1A9FFF?logo=steamdeck)
<!-- /xbr:badges -->

![Alex in the lab at the start of the first level, at render scale 3 on Windows (D3D11)](docs/images/hero.png)

*BREAKDOWN* is Namco's 2004 first-person action game for the Xbox: you
wake up as Derrick Cole with no memory, and fight your way out with your
fists, seen through his own eyes. This is a static recompilation of it:
your own copy of the Xbox disc becomes a native game for Windows, an Apple
silicon Mac, or a Steam Deck or Linux PC, with no disc in a drive once it
is built. It is early: the opening and the first level play today, sharper
and wider than the Xbox could show them.

## Highlights

- **A wider first-person view:** an optional mod widens Derrick's view
  from the game's 65 degrees to 90, or anywhere from 65 to 110, and the
  game culls to the wider view so nothing goes missing at the edges.
- **Remove the ghost image:** an optional mod turns off the blurred,
  see-through copy the game lays over many scenes, and can also drop the
  light glow round lamps and signs that doubles up at high render scales.
- **Widescreen without pop-in:** 16:9, 16:10 or 21:9 keep the height of
  view and show more at the sides (Hor+), and the game draws what lies
  beyond the old 4:3 edge instead of dropping it. Still being tested (see
  [Status](#status)).
- **Render scale with no fixed top:** the 3D drawn at any multiple of the
  Xbox's 640x480 your GPU can draw, picked in the wizard or changed while
  you play.
- **A sharper, cleaner picture:** anisotropic filtering up to 16x, a
  choice of scaling filter (nearest, linear or integer), and 2D art kept
  on the Xbox's pixel grid so tiled menus and the HUD show no seams.
- **CRT and FSR shaders:** an old TV's scanlines and shadow mask, or AMD's
  upscaler, tuned and saved as profiles of your own.
- **Movies your way:** with a wide aspect ratio, the 4:3 movies keep black
  bars, stretch to fit or crop to fill.
- **An in-game menu:** F10, or Guide+A or Back+L3 held on a pad, opens it
  over the running game; it is driven from the pad, with a help pane
  beside each section, and most settings apply at once.
- **Native on every system:** Direct3D 11 on Windows, Metal on the Mac,
  and a native Linux build with DXVK for the Steam Deck and Linux PCs (no
  Proton).
- **Your controller:** Xbox pads on Windows (others through Steam Input),
  and Xbox, PlayStation or any pad SDL knows on the Mac and Linux.

![The lab door at render scale 1, as on the Xbox, and at render scale 3: sharper edges on the door frame, the lamps and the exit sign](docs/images/pair-scale.png)

![The title screen](docs/images/title.png)

![The lab's double door open onto the corridor, in first person](docs/images/stage.png)

## Get started

You need your own copy of the game: there is no game data or game code in
this repository or its releases.

<!-- xbr:readme:download -->
> [!TIP]
> **Get the builder:** download the wizard for your computer from the
> [latest release](https://github.com/apexJCL/breakdown-recomp/releases/latest),
> point it at your own disc image, and it builds and installs the game for you.
>
> | Your computer | Download |
> |---|---|
> | Windows 10 or 11 (x86-64) | `breakdown-wizard-<version>-windows-x64.zip` |
> | Mac (Apple silicon) | `breakdown-wizard-<version>-macos-arm64.zip` |
<!-- /xbr:readme:download -->

Everything the builder makes from your copy stays on your machines. The
Steam Deck and Linux build is made by hand for now ([below](#by-hand)).

<!-- xbr:readme:release -->
> [!IMPORTANT]
> **Supported game version.** This port is built for one release of
> BREAKDOWN only:
>
> | | |
> |---|---|
> | Title | BREAKDOWN |
> | Title ID | `0x4E4D0009` |
> | Region | NTSC-U |
> | Version | 3 |
> | `default.xbe` sha256 | `704cc911efa0e88dcfff08a10f693810372743f58f3edddc4e8107247b1c8b63` |
>
> The wizard checks your copy on its Dump page before it builds; by hand,
> `./breakdown fingerprint /path/to/your/disc.iso` says the same. Another
> region or version is **not supported**: it warns "another release", and
> the game may crash or misbehave. A modded copy warns too.
<!-- /xbr:readme:release -->

## How the builder works

<!-- xbr:readme:wizard -->
- Checks your computer and fetches the build tools it needs, each download
  checked against a known checksum. It sends nothing of yours.
- Checks your disc image or game folder, and says before building when it
  is another release or a modded copy.
- Builds an installer for this computer, or for another one: a Windows setup
  program or a Mac app (`.dmg`).
- Lets you pick the basic options before building:
  - Render scale
  - Start fullscreen
- Makes small updates for a device that already has a build, and reuses
  most of the work when you build again.
<!-- /xbr:readme:wizard -->

The Steam Deck and Linux build is not in the wizard yet: make it by hand
(below) with `./breakdown package linux`, on a Linux PC or a Mac, and copy
the `.tar` it writes to the Deck.

### By hand

The wizard runs the same commands you can run yourself in a clone of this
repository, with your disc image beside it:

```sh
./breakdown import /path/to/your/disc.iso
./breakdown setup                    # the build tools, once
./breakdown package windows          # or macos, or linux for the Deck
```

On Windows the commands are `breakdown.cmd ...`. Each one prints what it
needs when something is missing; `./breakdown doctor` checks the whole
setup.

## Status

**Early days.** The intro movies, the title, the menus and the first level
play, under control, on all three systems below. Nobody has played the
whole game through on the port yet: expect crashes further in, and report
them.

| You play on | Graphics | State |
|---|---|---|
| Windows 10 or 11 | Direct3D 11 | The title, the menus and the first level. The reference the other two are checked against. |
| Steam Deck, Linux PC (native) | Direct3D 11 (DXVK, Vulkan) | The title, the menus and the first level. A Linux program: no Proton. |
| Mac (Apple silicon) | Metal | The title, the menus and the first level; some scenes draw differently from Windows (below). |

Top known issues:

- **macOS:** some scenes render differently from Windows: the smoke at the
  start of the first level, and the camera's timing in places.
- **Widescreen** (Render > Aspect ratio wider than 4:3) is still being
  tested: on the Steam Deck a thin strip of 2 or 3 pixels at the bottom of
  the picture can show the wrong thing, and the first level has stopped
  responding now and then at 16:9. 4:3, the default, has neither problem.
- The sound has not been checked through the game yet.
- Play with a controller: the keyboard is not set up for play.

## Features in detail

### The in-game menu

F10 on the keyboard (Guide+A, or Back+L3 held on a pad) opens a menu over
the game while it keeps running. Its pages: Render (scale, aspect,
filtering, movies), Shaders, Audio (volume), Mods, Stats, Controls, Saves
and Files. Most settings apply at once; Save keeps what you changed.

<!-- TODO(screenshot): the menu's Render page over the game -->
> *Screenshot to come: the in-game menu.*

### Mods and enhancements

Every mod is off, or at the Xbox's setting, unless the table says
otherwise. Open the in-game menu, go to the page in the table and change
the option; most apply at once, and Save keeps them for the next start.
The wizard also asks for the render scale before it builds.

| Mod | Menu page | What it does | Default |
|---|---|---|---|
| **Render scale** | Render | Draws the 3D at a whole multiple of the Xbox's resolution, with no fixed top: sharper, slower. | 1 |
| **Aspect ratio** | Render | Widescreen: 16:9, 16:10 or 21:9 show more at the sides instead of stretching the picture (from the next start). | 4:3 |
| **Movies** | Render | With a wide aspect ratio, what the full-screen movies do: black bars at the sides, stretched to fit, or cropped to fill. | black |
| **Anisotropic filtering** | Render | Sharper floors and walls seen at a slant: 2, 4, 8 or 16. | 0 |
| **Overscan crop** | Render | Crops the border an old TV hid, and zooms the rest (4:3 only). | 0 |
| **2D on guest grid** | Render | Keeps 2D art on the Xbox's pixel grid at render scale 2 and up, so tiled menus and HUD show no seams. | off |
| **Scaling filter** | Render | How the picture is stretched to the window: nearest is crisp, linear smooth, integer whole multiples only. | nearest |
| **Profile** | Shaders | A shader over the picture: a CRT look for an old TV's scanlines, or FSR to upscale. | Off |
| **Wider field of view** | Mods | A wider first-person view than the game's 65 degrees; Field of view sets it, from 65 to 110 degrees. Other camera angles the game sets stay as they are. | off (90 once on) |
| **Remove the ghost image** | Mods | Removes the game's glow filter, which lays a blurred, see-through copy of the picture over many scenes. | off |

#### Render scale

The Xbox drew the game at 640x480. Render scale 3 draws the 3D at three
times that; the wizard asks for it, and Render > Render scale changes it
while you play. The comparison is under [Highlights](#highlights).

#### Aspect ratio

Render > Aspect ratio > 16:9 keeps the game's height of view and shows
more at the sides (Hor+). The game also stops dropping what lies beyond
the old 4:3 edge, so nothing pops in at the sides of the wider picture.
It takes effect at the next start; see the known issues above.

<!-- TODO(screenshot): Render > Aspect ratio, 4:3 and 16:9, the same moment -->
> *Screenshot to come: 4:3 and 16:9 at the same moment.*

#### Movies

No picture of its own. The game's movies are 4:3; with a wide aspect
ratio they keep black bars at the sides, or fit stretches them and fill
crops their top and bottom to fill the screen.

#### Anisotropic filtering

Render > Anisotropic filtering > 16 keeps a texture sharp where it runs
away from the camera, as a corridor's floor does.

<!-- TODO(screenshot): Render > Anisotropic filtering, 0 and 16 -->
> *Screenshot to come: anisotropic filtering 0 and 16.*

#### Overscan crop

A still shows only a zoom. Its origin: a TV of the time hid a band around
the picture, so console games kept their HUD away from the border.
Overscan crop cuts that band and fills the window with the rest. It works
at 4:3 only.

#### 2D on guest grid

Above render scale 1 the 3D gets sharper, but 2D art made of tiles (menus,
the HUD, fonts) can show thin seams where the tiles meet. This keeps 2D on
the Xbox's own pixel grid, as at scale 1: no seams, blockier 2D art.

#### Scaling filter

The Xbox drew for a TV; a window is larger, so the picture is stretched to
fit. Nearest keeps every pixel sharp, linear blends them for a softer
picture, and integer scales by whole multiples only, with a border.

#### Profile

Shaders > Profile > crt-lottes draws the picture like an old TV, with
scanlines and a shadow mask; fsr is AMD's upscaler instead. The Shaders
page tunes each one, and saves a chain of them as a profile of your own.

<!-- TODO(screenshot): Shaders > Profile, Off and crt-lottes -->
> *Screenshot to come: no shader and crt-lottes.*

#### Wider field of view

BREAKDOWN shows the world through Derrick's eyes at 65 degrees across, a
TV's view of 2004. On a monitor up close that feels narrow. Mods > Wider
field of view widens it, to 90 degrees by default and 65 to 110 with
Field of view, and the game culls to the wider view so nothing goes
missing at the edges. The game's own camera moves (cutscenes, the scripted
looks) keep their angles.

<!-- TODO(screenshot): Mods > Wider field of view, off and on, the first level -->
> *Screenshot to come: the first level at 65 and 90 degrees.*

#### Remove the ghost image

The game lays a blurred, see-through copy of the picture over many scenes,
a soft ghost around bright edges, which on a CRT of the time read as a
glow. On a sharp screen, and above render scale 1, it reads as a double
image. Mods > Remove the ghost image turns that pass off.

<!-- TODO(screenshot): Mods > Remove the ghost image, off and on -->
> *Screenshot to come: the ghost image off and on.*

## Build requirements and common gotchas

- About 15 GB free for the build, plus room for the installer.
- To build: a Windows 10 or 11 PC or an Apple silicon Mac, or a Linux PC
  for the Linux build.
- The Steam Deck and Linux build (`./breakdown package linux`) needs Docker
  on its first build, which makes the Linux libraries it builds against.
  Build it on a Linux PC or a Mac and copy the `.tar` to the Deck: stock
  SteamOS has no Docker.
- To play: Windows 10 or 11, an Apple silicon Mac, or a Steam Deck or
  Linux PC with Vulkan.
- An internet connection for the first build (the tools download once).
- Your copy is the supported version (the box above).
- A controller: an Xbox pad on Windows (others through Steam Input); Xbox,
  PlayStation or any pad SDL knows on Mac and Linux.

The failures players hit most:

- **"Another release":** your disc is another region or revision than the
  NTSC-U, version 3 one. The build may stop at the very end, or the game
  misbehave; only the supported release is.
- **Windows: SmartScreen says it protected your PC:** the wizard and the
  setup program are not signed. Click More info, then Run anyway.
- **Mac: "the app is damaged" or cannot be opened:** that is Gatekeeper.
  Right-click the app and pick Open, once.
- **Steam Deck: the game does not show in the library:** Steam was not open
  during the install. Run `./install.sh --steam` in the unpacked bundle
  again with Steam open, or add `~/Games/Breakdown-linux/Breakdown` as a
  non-Steam game.
- **The game starts but nothing moves:** plug in or pair a controller
  before starting the game; the first one is player 1.

## Report a bug

[Open a bug report](https://github.com/apexJCL/breakdown-recomp/issues/new?template=bug_report.yml):
the form asks for what I need (your game version, the build version, where
you play, your settings and the logs). Never attach game files, a disc
image, a save or a built bundle. Problems with the wizard or the
`./breakdown` commands themselves go to
[xboxrecomp-cli's issues](https://github.com/apexJCL/xboxrecomp-cli/issues).

## More documentation

| Document | For |
|---|---|
| [CHANGELOG.md](CHANGELOG.md) | what each release changed |
| [docs/env.md](docs/env.md) | the launcher settings (`config/launch.env`) for testing and bug hunts |
| [xboxrecomp-cli](https://github.com/apexJCL/xboxrecomp-cli) | the `./breakdown` commands, the wizard, and how the recompiler works |

## Legal

This repository contains **no game data and no game code**: no game files,
assets or saves, and no lifted (recompiled) game code. `src/recomp/gen/` is
generated on your machine by the pipeline and is never committed.

To build it you need your own legally obtained copy of BREAKDOWN. The game
and its assets belong to their respective owners; this project is not
affiliated with them. A bundle made by `breakdown package` contains your
copy of the game and code generated from it: it is for your own machines
only, and is not yours to redistribute.

### License and credits

MIT, see [LICENSE](LICENSE). Parts of `src/main.c`, `src/recomp_manual.c`
and `CMakeLists.txt` started from xboxrecomp's MIT-licensed new-game
templates; the license file carries that notice too. The toolkit that the
build links in statically carries LGPL-2.1 APU code extracted from xemu: if
you distribute a built binary, read [NOTICE](NOTICE) first.

Built on [xboxrecomp](https://github.com/sp00nznet/xboxrecomp) by sp00nz.
