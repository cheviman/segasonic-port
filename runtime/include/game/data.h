/**
 *    Name:        data.h
 *    Description: the game's data, loaded from its assets pack
 *    Version:     0.2.0
 *    Created:     13-10-2026
 *    Modified:    20-10-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    No executable carries the ROM or anything from it. game_data_load fills the regions from the assets
 *    pack (tools/make_pack.py writes it from the assets extract_assets.py takes out of the player's ROM
 *    set). The original code is in no region: the C replaces it. The reference (tools/reference) fills them from
 *    the ROM set, which it runs, when it starts.
 */
#ifndef GAME_DATA_H
#define GAME_DATA_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define GAME_TILES_SIZE     0x200000     /* 16x16 tiles at 4 bits a pixel */
#define GAME_SPRITES_SIZE   0x1000000    /* sprite pixels, every 32-bit word big endian */
#define GAME_SOUND_SIZE     0x400000     /* the sound program's data, then three banks of 1 MB of
                                            sampled sounds */
#define GAME_SYNTH_SIZE     0x80000      /* the synthesizer's patches as samples (tools/fm_samples.py's bank) */

/* the program's data: its pieces one after another, as the pack has them. A link of the data to a place of it is that
   place + GAME_DATA_LINK, a number nothing else in the data is */
#define GAME_DATA_LINK      0x10000000u
extern uint8_t *game_program;
extern uint32_t game_program_size;

extern uint8_t game_tiles[GAME_TILES_SIZE];
extern uint8_t game_sprites[GAME_SPRITES_SIZE];
extern uint8_t game_sound[GAME_SOUND_SIZE];
extern uint8_t game_synth[GAME_SYNTH_SIZE];

typedef enum
{
	GAME_DATA_LOADED,
	GAME_DATA_MISSING,    /* no pack at the path */
	GAME_DATA_DAMAGED     /* a pack the game cannot read: another version, cut short, or out of bounds */
} game_data_result;

game_data_result game_data_load(const char *path);

/* a table of the program's data by its name (symbols.txt's), NULL when the pack has none; what the places that link to
   others hold, and what function each that holds one names: the loader's (tables.c) */
typedef struct
{
	uint32_t place;
	const char *name;
} game_data_name;

typedef struct
{
	uint32_t place, target;
} game_data_link;

const void *game_data_named(const char *name);
const game_data_link *game_data_links(uint32_t *count);
const game_data_name *game_data_functions(uint32_t *count);

/* The first 256 KB of the sound's data again up to the first bank of samples, where some of its links lead */
void game_data_mirror(void);

#ifdef __cplusplus
}
#endif

#endif
