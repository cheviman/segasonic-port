/**
 *    Name:        extract.h
 *    Description: the first run: the player's ROM set into the game's assets pack, and the ROM set for the
 *                 reference (rom_set.c, extract.c)
 *    Version:     0.1.0
 *    Created:     20-10-2026
 *    Modified:    20-10-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The ROM set is MAME's 'sonic' (SegaSonic The Hedgehog, Japan, rev. C), each of its 18 files known by
 *    its CRC32: in a .zip (stored or deflated) or a folder of its files (by MAME's names or the older
 *    epr-c-NN ones). The game reads it once, to write its assets pack: the pieces pack_layout.c lists,
 *    taken from where the board's memory has them, as tools/make_pack.py writes them from the assets. The
 *    original code is in none of them.
 */
#ifndef GAME_EXTRACT_H
#define GAME_EXTRACT_H

#include <stdbool.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* A piece of the assets pack, without its bytes (pack_layout.c, tools/make_pack.py --layout) */
typedef struct
{
	uint8_t kind;      /* 0 the bytes of the board's memory there, 1 a fill */
	uint8_t region;    /* 0 program, 1 tiles, 2 sprites, 3 sound, 4 synth */
	uint8_t fill;
	uint32_t source;    /* where the ROM set has it, in its region */
	uint32_t offset;    /* its place in the pack's region */
	uint32_t size;
	const char *name;
} pack_piece;

extern const pack_piece pack_pieces[];
extern const uint32_t pack_piece_count;

/* What the pack says of the program's data by name (game/data.h) */
typedef struct
{
	uint32_t place;
	const char *name;
} pack_name;

typedef struct
{
	uint32_t place, target;
} pack_link;

extern const pack_name pack_names[], pack_functions[];
extern const uint32_t pack_name_count, pack_function_count;
extern const pack_link pack_links[];
extern const uint32_t pack_link_count;
extern const uint32_t pack_program_size;

/* The V60's program space as the board maps it, for what reads the ROM set (rom_set.c): NULL before it */
#define GAME_ROM_PROGRAM_SIZE 0x200000u
extern uint8_t *game_rom_program;

/* A synthesizer patch's sample by pitch (synth_designs.c, from tools/fm_designs.json) */
typedef struct
{
	uint8_t patch;
	uint8_t period_log;       /* values a period of the sample */
	uint16_t chip_samples;    /* the reference note: samples of the arcade's synthesizer a period */
	uint32_t hold;            /* ... for which the modulators' envelopes move */
	uint32_t highest;         /* the highest frequency it plays, in the pitch's units */
} synth_design;

extern const synth_design synth_designs[];
extern const uint32_t synth_design_count;

/* The synthesizer's samples from the sound program's ROM into game_synth (extract_synth.c) */
bool synth_render(const uint8_t *sound);

/* The ROM set at 'source' into game/data.h's regions, laid out as the board has them, the code too (for
   the reference, which runs it, and for extract): NULL, or what is wrong with it */
const char *game_rom_set_load(const char *source);

/* The ROM set at 'source' into the assets pack at 'pack': NULL, or what failed. The regions hold the ROM
   set after it: game_data_load(pack) puts the assets alone in them */
const char *game_data_extract(const char *source, const char *pack);

#ifdef __cplusplus
}
#endif

#endif
