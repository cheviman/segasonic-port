/**
 *    Name:        data.h
 *    Description: the game's data, loaded from its assets pack
 *    Version:     0.2.0
 *    Created:     13-10-2026
 *    Modified:    26-12-2026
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

extern uint8_t game_tiles[GAME_TILES_SIZE];
extern uint8_t game_sprites[GAME_SPRITES_SIZE];
extern uint8_t game_sound[GAME_SOUND_SIZE];
extern uint8_t game_synth[GAME_SYNTH_SIZE];

/* The piece of the sound's data of that name; without it, the start of them all */
const uint8_t *game_sound_named(const char *name);

typedef enum
{
	GAME_DATA_LOADED,
	GAME_DATA_MISSING,    /* no pack at the path */
	GAME_DATA_DAMAGED     /* a pack the game cannot read: another version, cut short, or out of bounds */
} game_data_result;

game_data_result game_data_load(const char *path);

/* The first 256 KB of the sound's data again up to the first bank of samples, where some of its links lead */
void game_data_mirror(void);

#ifdef __cplusplus
}
#endif

#endif
