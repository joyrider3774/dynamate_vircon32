# Dynamate Vircon32 Version
![DownloadCountTotal](https://img.shields.io/github/downloads/joyrider3774/dynamate_vircon32/total?label=total%20downloads&style=plastic) ![DownloadCountLatest](https://img.shields.io/github/downloads/joyrider3774/dynamate_vircon32/latest/total?style=plastic) ![LatestVersion](https://img.shields.io/github/v/tag/joyrider3774/dynamate_vircon32?label=Latest%20version&style=plastic) ![License](https://img.shields.io/github/license/joyrider3774/dynamate_vircon32?style=plastic)

Dynamate is a puzzle game invented by Björn Kalzen and Jonas Norberg, a couple of years ago i contacted them to make a port for the gp2x handheld.
This version is a port of my Playdate (and GP2X) version made to work with the [Vircon32](https://www.vircon32.com/) console.

## Screenshots
![screenshot 1](screenshots/screenshot1.png)
![screenshot 2](screenshots/screenshot2.png)
![screenshot 3](screenshots/screenshot3.png)
![screenshot 4](screenshots/screenshot4.png)
![screenshot 5](screenshots/screenshot5.png)
![screenshot 6](screenshots/screenshot6.png)

## History
In 1995 Jonas Norberg and his friend Björn Kalzen developed the game initially for the Amiga.
Björn programmed and made levels, Jonas did the graphics, music and levels.
The game was released as licenceware by F1 in U.K. but only eleven persons discovered the game (according to F1).
Since then Jonas has ported it to a few platforms himself and some other guys have ported it to other platforms including me for the gp2x, the Playdate and this Vircon32 version.

## Vircon32 Game Features:
- Code adapted to work with the Vircon32 console (its C dialect, a single translation unit)
- 30 default levels with increasing difficulty
- Saves the levels unlocked and the best (fewest) moves of every level on the memory card (if inserted)
- The Playdate version's colour graphics and menu fonts scaled to 360 pixels high, with bars on the sides
- No level editor (and so no user levels)

## Playing the Game:
The aim of the game, in any level, is to clear the level of the coloured pieces.
Pieces can be removed in a predefined way by moving another piece into them.
There are also pieces affecting the currently moving piece. The panel on the right of the level shows which colours remove which, and what the other pieces do.

## Controls
| Button | Action |
| ------ | ------ |
| Dpad | Select menus. During the game move the cursor (diagonally too, with two directions) |
| A | Confirm in menus. During the game hold A and press a direction to move the piece under the cursor |
| B | Back in menus. During the game open the game menu |
| Start | Skip the intro and the credits |

## Building
The game is built with the Vircon32 development tools (compile, assemble, png2vircon, wav2vircon and packrom on your PATH): run `Make.bat` on Windows or `Make.sh` on Linux / macOS. The cartridge is written to `bin/Dynamate.v32`; `Run.bat` / `Run.sh` start it in the emulator.

The textures in `assets/graphics`, `src/images.h` and the menu fonts in `src/fonts` (FontDark, FontLight) are made by `python tools/make_assets.py` (needs Pillow) from the original graphics in `assets/.original`. `src/fonts/Roboto_Black_17` is made with [ttftovircon32](https://github.com/joyrider3774/ttftovircon32): `ttftovircon assets/fonts/Roboto-Black.ttf 17` (then its texture number set to 4 and its include to `../libs/TextFonts/textfont.h`).

## Credits
- Dynamate for Vircon32 (and Playdate and GP2X) is created by Willems Davy.
- Dynamate Engine and game idea created by Björn Kalzen and Jonas Nordberg - [https://www.audjoo.com/old/software/dynamate/](https://www.audjoo.com/old/software/dynamate/)
- Graphics are a modified version of graphics made by Flavor for the gp32 version of the game.
- Some Sounds also come from the gp32 version made by Flavor
- Music was made by Don Skeeto for the gp2x version and is reused in this version of the game.
- The level information and credits use Roboto Black by Google, licensed under the Apache License 2.0 (assets/fonts/Roboto-LICENSE.txt), converted with [ttftovircon32](https://github.com/joyrider3774/ttftovircon32)

### Libs
Game makes use of the DrawPrimitives and TextFonts libraries from [@vircon32](https://www.github.com/vircon32) provided under 3-Clause BSD License.
