# SegaSonic The Hedgehog — decompilation

**100% decompiled.** Sega's 1993 arcade game *SegaSonic The Hedgehog* (System 32: V60 + Z80) as native, portable C,
verified frame by frame against the original in state, picture and sound.

![Every function of the game and its sound program, by file, sized by its lines of C](docs/treemap.png)

<p align="center">
  <img src="docs/screenshots/title.png" width="32%" alt="Title screen">
  <img src="docs/screenshots/intro.png" width="32%" alt="The intro: Mighty, Ray and Sonic in front of Eggman's machine">
  <img src="docs/screenshots/three_players.png" width="32%" alt="Three players on the ice stage">
  <img src="docs/screenshots/island_map.png" width="32%" alt="The island map between stages">
  <img src="docs/screenshots/lava_cage.png" width="32%" alt="A cage over the lava">
  <img src="docs/screenshots/ending.png" width="32%" alt="The ending">
</p>

It is not an emulator: the program is decompiled one function at a time into C that reads as if written by hand. The
method and the decompiler are shared with [outrunners-decomp](https://github.com/cheviman/outrunners-decomp) through
[arcade-decomp](https://github.com/cheviman/arcade-decomp). No game data is in the repository apart from the screenshots
on this page: you bring your own ROM set (MAME's `sonic`, Japan rev. C), as with
[n64decomp/sm64](https://github.com/n64decomp/sm64).

This repository stays the faithful reference: the game to play, built on it, goes on in
[segasonic-port](https://github.com/cheviman/segasonic-port).

## Status

| | |
|---|---|
| Functions decompiled, named and commented | 2,437 of 2,451; the other 14 are the board's memory tests, kept as the original |
| Functions with something of the CPU, the board or the ROM's layout left ([what is counted](docs/details.md#reading-the-c)) | none |
| Bytes of the program ROMs accounted for | 786,432 of 786,432 |
| Scenarios identical to the original (state, picture, sound) | 98 of 98, 1.5 million frames ([how it is checked](docs/details.md#how-it-is-verified)) |
| The same scenarios on a big-endian processor (PowerPC) | 98 of 98 (state, picture, sound) |

The arcade's own logic (`src/arcade/`: coins, the memory tests, the operator's menu) is kept as the original: it is the
cabinet's, and a port does not have one. Video and sound go through layers (`runtime/include/video/layer.h`,
`runtime/include/sound/layer.h`), so each port writes its own back-end.

How it is verified, the assets, the tools and how the C reads: [docs/details.md](docs/details.md). How it got here:
[docs/history.md](docs/history.md).

## Building

You need Python 3.10+, CMake 3.20+, a C11 compiler and SDL2 2.30+ (on Windows, `SDL2-devel-2.32.10-VC.zip` unpacked
in `build/downloads/sdl2/`).

```bash
git clone --recursive https://github.com/cheviman/segasonic-decomp
```

Put your `sonic.zip` in `rom/`, then:

```bash
python tools/verify_rom.py
```

```bash
cmake -S . -B build/cmake
```

```bash
cmake --build build/cmake --config Release
```

```bash
build/bin/sonic
```

The build takes the assets out of your ROM set into `assets/` and packs them into `build/bin/segasonic.assets`, which
the game loads when it starts; no executable holds any of it. Change an asset, build again, and the change is in the
game. The executable can be copied anywhere with SDL2's library and the pack beside it. With no pack, the first run
makes it from your ROM set: `sonic.zip` beside the game, or the one you drop on the window it opens.

## Playing

It is the arcade game: put a coin in (5), then start (1). Player 1's controls:

| Control | Keys |
|---|---|
| Trackball | the mouse, or the arrow keys |
| Button | left mouse button, Z or space |
| Coins 1-3, starts 1-3 | 5, 6, 7 and 1, 2, 3 |
| Service, test | 9 and F2 (in the operator's menu, 9 moves the cursor and F2 picks) |
| Full screen | F11 or Alt+Enter |
| Smooth or sharp pixels | F3 |
| The mouse's ball rolls on, or stops with the mouse | F4 |
| The mouse slower, faster | F5, F6 |
| Quit | Escape |

The mouse turns a trackball as the arcade's does: the ball turns with the mouse and, when the mouse stops
or is lifted, rolls on and slows down; the right button holds it. Each game controller is a player: the
left stick is the trackball, A the button, Start the start and Back a coin.

The game keeps what it writes beside the executable on Windows, and elsewhere in the user's folder for it
(`~/.local/share/SegaSonic` on Linux, `~/Library/Application Support/SegaSonic` on macOS). The window's
settings are in `sonic.ini` there, written with every setting and what it
does the first time the game runs: the mouse's speed and how the ball rolls on, the keys' and the
stick's speed, the window's scale, full screen, smooth pixels and the volume. The game reads the file again
whenever it is saved while the game runs, and the keys above write what they change into it. The game's own
settings, bookkeeping and ranking are kept in `sonic.eeprom`, there too.

## Legal

BSD 3-Clause (`LICENSE`). The C in `src/` is the game's program in a new form: logic only, with names and comments
written for this project. No ROM contents and no extracted assets are distributed; the screenshots show the game running
from this code. `tools/board/`, `tools/reference/` and the disassemblers of `tools/core/` follow or hold MAME's System
32 sources and ymfm's YM3438, both BSD 3-Clause (terms in `tools/reference/mame/LICENSE` and
`tools/reference/ymfm/LICENSE`). The window port links SDL2 (zlib); its first run's letters are Kenney Mini (CC0).
SegaSonic The Hedgehog is a trademark of SEGA; this project is not affiliated with or endorsed by SEGA.
