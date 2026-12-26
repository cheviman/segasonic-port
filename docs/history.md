# SegaSonic The Hedgehog — history of the decompilation

How the decompilation got where it is, condensed from the journal the README kept. The measures of today are in the
[README](../README.md#status); each step's detail is in the repository's commits.

## Phase 1: the decompilation (October to December 2026)

- **The ground.** The ROM set verified file by file; a V60 disassembler identical to MAME's at all 786,432 byte offsets; a
  recursive disassembly that follows branch tables, pointer tables and stored code pointers, checked against real
  execution; a model of the System 32 board in C; and `s32ref`, the original program on MAME's V60 and Z80 cores against
  that model.
- **The scaffold.** The program translated one instruction at a time into C that runs natively: the first build with no
  CPU, and the first compared frame by frame.
- **The decompiler.** One C function for each of the program's, with parameters, results, structures, loops and `switch`,
  written from the ROM and `symbols.txt`. It became [arcade-decomp](https://github.com/cheviman/arcade-decomp), shared with
  OutRunners. The last `goto` went out, and every name made from an address or a register.
- **The scenarios.** From 1 to 98 scripts, until all the code the game can reach had run and the rest was explained
  (`docs/unreachable.txt`).
- **Picture and sound.** The game's own System 32 video, pixel for pixel MAME's; the Z80 sound program decompiled the same
  way, and its chips' writes the original's.
- **The assets.** Sprites, tiles, palettes, texts, maps, spawn lists, music and samples as plain files that build back into
  the ROM byte for byte. The ROM out of every executable: the C and the assets are the game.

## Phase 2: the board out of the C (December 2026)

- **Layers.** Video and sound through layers of their own: what the game draws and plays, not the chips' registers. The
  game's own picture and mixer behind them.
- **Links.** Objects, records, tables and functions reached by pointers instead of the original's addresses.
- **The state.** `struct object`, `struct player` and `struct game` with no fixed places, no gaps and no bytes read as
  something else. The reference became the state by its members' names, told frame by frame by the step before.
- **The last registers.** What the original leaves in registers and nobody reads went out. What it does read without
  setting was looked at one by one, and has a value and a comment.
- **The runtime.** The board's clock, interrupts, memory map and chips moved to `tools/board/`, where the original's side
  uses them; the game keeps a clock, its controls, its lamps and what it saves.
- **The data by name.** The pack holds only the pieces the game comes to, each by its name. The proof that no table reads
  the one beside it: the 98 scenarios are identical with the pieces in a random order. It found one real dependence, the
  players' animations compared by their address, now told by their table.
- **By hand (23 and 24 December).** Several rounds over every file: merged copies of the same code, loops and conditions as
  a person writes them, names, constants, comments. From here on `src/` is kept by hand.
- **Big-endian.** The same C on PowerPC: members and records in the host's order, with no memory layout in common with the
  original.
- **The structures (25 and 26 December).** What the tables and records still had of the ROM's shape went out: every one is
  a structure of the C's own, made by the loader from the assets, and the sound program's data the same. The last functions
  with something of the CPU were cleaned by hand. The 98 scenarios are identical again, on PC and on PowerPC, in state,
  picture and sound.
