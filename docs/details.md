# SegaSonic The Hedgehog — the details

How the decompilation is verified, how its C reads, the assets and the tools. The overview is in the
[README](../README.md).

## How it is verified

**Scenarios.** `tests/controls/` holds 99 control scripts: every stage walked, the players one by one and together, the
attract mode, the ending, the ranking, every page of the operator's menu, and the states and objects the game's own data
never reaches (`docs/unreachable.txt` says what no script runs, and why). A script presses, rolls and, where a rare
situation has to be made, sets a variable by its name (`3300 set game_mode = 0x8`).

**Against the original.** `s32ref` runs the original program on MAME's V60 and Z80 cores against a model of the board
(`tools/board/`), with MAME's System 32 video. While the C was the board's, every frame of the 98 scripts there were was compared
with it: the work RAM, the picture and the sound chips' writes. When the state became the host's own structures, each
step of the C ran frame by frame beside the step before, both saying their state by its members' names.

The original still plays the same scripts (by address, in `tools/reference/controls/`), and its picture can be compared
again at any time; no frame differs:

```bash
python tools/check_scenarios.py --original
```

**From now on.** `tests/reference.txt` holds the result of the last of those steps: for each script, a hash of its
frames' state, picture and sound. This plays them all and compares:

```bash
python tools/check_scenarios.py
```

`--save` writes the reference again, only for a change of the game that is meant; with the lists it leaves in
`build/reference/`, a later difference is told by its first frame. `sonic_game_headless --state-send` and
`--state-compare` put two builds in step and say the first member that differs, and `--state-dump FRAME FILE` writes the
whole state of a frame as text.

**A big-endian processor.** The same C runs on PowerPC under `qemu-ppc` (`cmake/powerpc-linux-gnu.cmake`): the state of
the 98 scripts there were in step with the PC's, and the same picture and sound.

```bash
python tools/check_scenarios.py --bin build/ppc/bin --runner qemu-ppc --no-state
```

The data files are little-endian. The loader reads them by value, member by member (`src/records.c` says what each one
is), and makes the C's own structures, so nothing of the files' layout is left in the game on any processor.

**Other checks.** `tools/check_scope.py src` (names used and not declared), `tools/check_comments.py --src src --board`
(comments that name what the C no longer has), `tools/check_float.py` (floating point in the game's objects: MSVC 14.50
makes a wrong loop with it at `/O2`, so the game's C is built with `/O1`), `-DSONIC_ALIGNMENT_CHECK=ON` and
`-DSONIC_ASAN=ON`.

## What differs from the original

The picture, nothing: every frame of the 99 scripts is the original's.

That includes two things the original shows because of a bug, kept here. When Eggman's machine flies off in the ending,
its palette can start past the end of its table, and for 6 frames the colours are what the program has after it. And with
MONITOR FLIP on REVERSE, the top of the operator's menu shows what the memory test left in the video memory below the
screen.

Three scripts forced things only the board has, and no longer do, on either side: `coins_credits_and_interrupts` held the
board's interrupts, `results_and_map` wrote over a byte of an address, and `test_mode_bitmap_and_backup` drew the
crosshatch in a window smaller than the screen, where the original clips the lines with what its registers held before.
Two more give the C what the original finds in its memory, or both sides the same start: `stage_exit_entry_tables` shows a
map with no trail, whose marker the original draws with what another object left there, and `rope_bridges` lays more planks
than its bridges say they have, so both bridges are now made long enough.

One start was chosen: the burning boulders of stage 8 begin not held back. The original starts their count from what the
object's memory held before: the first boulder of each pair may roll slowly there for up to 8 frames. No script shows it.

## Reading the C

The game's C lives in `src/`, in files by subject. It came from the decompiler, was finished by hand, and is kept by
hand:

```
game.h  names.h          the prototypes (file by file); the numbers the code uses, by name
state_game.h             the game's state: struct game, its variables
state_objects.h          struct object and struct player, with what each kind of object keeps
ram.h  table.c           the structures and tables of the game's data; the variables the program shares, and the
                         functions and data the state and the data name
records.h  records.c     where the assets have each member of those structures, for the loader
system/   main.c         power-on, the frame loop, the attract mode, the controls, the frame's events
          settings.c     the settings and the bookkeeping, with their checksums
          sound.c        the sounds the game asks for
video/    video.c        the layers, the palettes, the scripts that build the layers' maps
          text.c         fonts and text, digits, strings drawn with sprites
          bitmap.c       the bitmap layer
          shapes.c       lines, circles, polygons and fills on the bitmap layer
engine/   objects.c      the object list and pools, spawning from the stage lists, what objects share
          contacts.c     contacts between objects and players
          geometry.c     between the map and the screen; square roots, angles
          sprites.c      animation and the sprite list
stage/    game_modes.c   the game modes and what a stage frame runs
          camera.c       the stage view, the scroll, the camera, the fades
          layers.c       the animated palettes and the layers
          events.c       the scripted game modes
player/   player.c       the player's update, movement, checks and contacts
          states.c       the states in play
          scene_states.c the states in scenes
          carried_states.c  the states while the stage carries or holds a player
          effects.c      the HUD and the effects around the players
objects/  stage_03.c ... stage_10.c, stages_0b_0f.c   each stage's objects
          intro.c        the opening and the how to play
          eggman.c       Eggman's booth, speeches and scene
          rings.c        rings
          shared.c       the objects several stages use: signs, scenery, walls, the chasers' zones
scenes/   title.c  map.c  character_select.c  ranking.c  ring_tally.c  ending.c
sound/    the sound program (the Z80's), decompiled the same way
arcade/   the cabinet's own: coins and credits, the memory tests, the operator's menu
```

- **State.** The game's variables are the members of `struct game` (`game->stage`), laid out as the compiler likes. An
  object's own variables are a member named after its kind (`current_object->tornado.path`). A number with 16 bits of
  fraction has its halves by name too (`x`, `x_int`), in the host's order.
- **Links are pointers.** Objects, players, records, tables and functions: `current_object->parent`,
  `object->handler = saw_blade_update`. No address of the original is in the C.
- **Data.** Every table is a structure or an array of the C's own (`ram.h`, `sound/sound.h`), with pointers where the
  program had addresses. `table.c` names them; `records.c` and `runtime/src/sound_data.c` say where the assets have each
  member, and the loader makes the structures from that: nothing in the game knows how the ROM had them.
- **The picture.** What the game draws it says to the video layer: `video_text_place(...)`, `video_planes_hide(...)`. A
  place (a cell, a colour, a sprite of a list) is a cursor only the layer reads.
- **The platform.** The frame's wait, the controls, the lamps and what is saved are `runtime/include/game/platform.h`; what
  a port calls is `runtime/include/game/port.h`.
- **Unused code.** What nothing in the program reaches is in the C beside the rest: its comment starts with "Unused:".
- **The original's bugs** are kept, and said where they are.

`tools/noise_report.py` counts what is left of the CPU, the board and the decompiler, against
`tools/noise_baseline.txt`. There is no `goto`, no name made from an address or a register, no function without a
comment, no memory reached by a computed address, no place of the board's memory, no record reached by a number of bytes
and no number changed by halves: of the 2,352 functions it measures, all of the game's and the sound program's but
`src/arcade/`, none has anything it counts.

## The assets

The ROM set never goes into the repository and no executable holds any of it: the build extracts the assets into
`assets/` and packs them into `build/bin/segasonic.assets` (`tools/make_pack.py`), which the game loads. By hand,
`python extract_assets.py` writes them, and `--check` builds the chips back from them and compares them with the ROM set.

```
sprites/   the 6,138 sprite frames in sheets, a PNG and a JSON each: sonic/, ray/, mighty/ (walking, running, tumble,
           climb...), stage_03/ ... stage_10/, stages_0b_0f/, objects/, effects/, hud/, text/, eggman/, intro/, title/,
           map/, character_select/, ranking/, ring_tally/, ending/
tiles/     the tile sheets, in color, with each tile's palette
data/      the program's data as text, a file a subject, a section a piece: system/, video/, engine/, objects/, player/,
           stages/ (spawn lists, floor blocks, restart points, palettes, maps), scenes/
sound/     data/: the instruments, tuning and commands, and music/, effects/, voices/, a MIDI file each; samples/: the
           PCM samples, a WAV each
```

Edit them and build again: the game takes them. A piece of data keeps its size; the songs may change length. What says
where each asset is, in positions, numbers and names only: `assets.json`, `data_formats.json`, `sound_formats.json`,
`data_links.txt` (what each link of the data leads to), `sprite_sheets.txt`, `sprite_palettes.json`, `tile_palettes.json`.

The pack holds what the game comes to, each piece by its name: the original's code is in no file. With no pack, the
game's first run makes it from the player's ROM set (`runtime/src/extract.c`; `tools/make_pack.py --layout` writes the
list it follows).

## Tools

`tools/core/` is [arcade-decomp](https://github.com/cheviman/arcade-decomp), shared with outrunners-decomp: the V60/V70
and Z80 decoders and lifters, the static analysis, the decompiler and the data and asset formats. `tools/game_profile.py`
tells the core about SegaSonic, and the scripts of the same names in `tools/` run the core's.

| Tool | What it does |
|---|---|
| `verify_rom.py` | Checks the ROM set in `rom/` |
| `disassemble.py` | Recursive disassembly from `symbols.txt`, with no traces |
| `coverage.py` | Accounts for every byte of the program ROMs: code, data, or fill |
| `decompile.py` | The C the game's was made from, out of the ROM and `symbols.txt`, into `build/decompiled`: `src/` was finished by hand since, and it never writes there |
| `decompile_sound.py` | The same for the sound program and `sound_symbols.txt`: `src/sound/` too was finished by hand since |
| `*_rules.py`, `video_*.py`, `sound_rewrites.py`, `number_places.py`, `typed_places.py` | The decompiler's rules that are SegaSonic's |
| `recompile.py` | The translation scaffold: the program one instruction at a time, the first step before the decompiler |
| `check_scenarios.py` | The scenarios against the reference |
| `check_comments.py`, `check_scope.py`, `check_float.py`, `noise_report.py` | The checks and measures of the C |
| `check_structure.py` | Checks that the decompiler's ifs, loops and switches do what the program's jumps do |
| `check_untimed.py`, `check_sound_arithmetic.py`, `compare_sound_events.py`, `sound_samples_report.py` | The sound program's C against the original's timing, arithmetic and events |
| `make_pack.py`, `fm_samples.py`, `palette_census.py`, `sonic_rom.py`, `formats/` | The assets: the pack, the synthesizer's patches as samples, the palettes, the formats |
| `make_walks.py`, `render_state.py`, `make_font.py` | The per-stage scripts; a saved board state's layers as PNG; the first run's letters |
| `reference/`, `board/`, `sound_reference/` | The original's side: MAME's cores and video, ymfm's YM3438, the board's model and the sound chips; never in the game |

## Layout

```
src/                 the decompiled game
runtime/             what the game runs on: the assets' loader, the platform, the video and sound layers and their PC
                     back-ends
ports/sdl2/          the window port (sonic)
ports/headless/      the headless game the scenarios run (sonic_game_headless); state/ says its state by its names
tests/               the scenarios' control scripts and their reference
tools/               the tools; tools/core/ is arcade-decomp (a git submodule)
symbols.txt          every function, table and variable of the original program, with the evidence for each name
sound_symbols.txt    the same for the sound program
```

**Video and sound go through layers, so each port writes its own back-end.** The game says what it draws to
`runtime/include/video/layer.h`, and `runtime/src/video_layer_native.c`, `video_lists.c` and `video_draw.c` keep it and
draw it into a 320 or 416 x 224 picture. What a port can ask of the picture is in `runtime/include/video/port_picture.h`:
the 320 one drawn 416 wide with the planes and the sprites going on at both sides, cells of its own in the place of the
game's, and the rows drawn on several threads (`picture_workers.c`). None of it changes the original's picture: the
scenarios' frames are the same with any number of threads, and are the middle of the wider ones. The sound program says what each voice plays to `runtime/include/sound/layer.h`,
and `runtime/src/sound_layer.c` and `sampler.c` play it with the PCM samples and with the synthesizer's patches, whose four
operators a voice are worked out as the arcade's chip does. That mixer comes close to the chips by design, not bit for bit:
in a song on the original's own chips (`how_to_play_intro`, 15 s), its synthesizer is 1.5 dB from theirs in the mean of
the bands, where the original is 1.0 dB from itself with its sound processor timed another way. (Up to 2.0.0 each patch
was a looped sample, 2.6 dB from them and out of tune to the ear; `fm_samples.py` and the pack's `synth` are from then,
kept so that nobody has to make the pack again.)
