/**
 *    Name:        tables.c
 *    Description: the tables the sound program reads by name, which the board sets
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

const void *fm_global_init_data;
const void *fm_operator_init_data;
const void *pcm_register_init_data;
const void *pcm_channel_bits_data;
const void *fm_patch_registers_data;
const void *fm_level_registers_data;
const void *fm_fnum_tables_data;
const void *part_templates_data;
const void *instruments_data;
const void *note_codes_data;
const void *velocity_levels_data;
const void *pcm_pitch_tables_data;
const void *pitch_bend_steps_data;
const void *fm_patches_data;
const void *drum_kits_data;
const void *vibrato_presets_data;
const void *sound_groups_data;
const void *songs_data;
const void *pcm_sample_headers_data;

/* the tables the game loads from its assets: their names, addresses and pointers */
const sound_table sound_tables[] =
{
	{ "fm_global_init", 0x0273u, &fm_global_init_data },
	{ "fm_operator_init", 0x0289u, &fm_operator_init_data },
	{ "pcm_register_init", 0x031Bu, &pcm_register_init_data },
	{ "pcm_channel_bits", 0x06F1u, &pcm_channel_bits_data },
	{ "fm_patch_registers", 0x134Bu, &fm_patch_registers_data },
	{ "fm_level_registers", 0x1360u, &fm_level_registers_data },
	{ "fm_fnum_tables", 0x137Cu, &fm_fnum_tables_data },
	{ "part_templates", 0x1594u, &part_templates_data },
	{ "instruments", 0x193Bu, &instruments_data },
	{ "note_codes", 0x1A3Eu, &note_codes_data },
	{ "velocity_levels", 0x1BFEu, &velocity_levels_data },
	{ "pcm_pitch_tables", 0x1E96u, &pcm_pitch_tables_data },
	{ "pitch_bend_steps", 0x232Eu, &pitch_bend_steps_data },
	{ "fm_patches", 0x242Eu, &fm_patches_data },
	{ "drum_kits", 0x3F2Eu, &drum_kits_data },
	{ "vibrato_presets", 0x45E2u, &vibrato_presets_data },
	{ "sound_groups", 0x4A78u, &sound_groups_data },
	{ "songs", 0x4C66u, &songs_data },
	{ "pcm_sample_headers", 0x6429u, &pcm_sample_headers_data },
};

const size_t sound_table_count = 19;

/* those of them that hold links into the program's data, which the loader makes arrays of
   pointers of (memory.ROM_LINK_TABLES) */
const void **const sound_link_tables[] =
{
	&part_templates_data,
	&instruments_data,
	&fm_patches_data,
	&drum_kits_data,
	&vibrato_presets_data,
	&sound_groups_data,
	&songs_data,
	&pcm_sample_headers_data,
};

const size_t sound_link_table_count = 8;

/* how many links each of them holds (sound_symbols.txt: NAME[COUNT]), or as many entries as the code's
   index reaches past them (SOUND_LINK_REACH) */
const size_t sound_link_table_counts[] =
{
	256,    /* part_templates: its 13 links and past them */
	256,    /* instruments: its 37 links and past them */
	256,    /* fm_patches */
	256,    /* drum_kits: its 3 links and past them */
	256,    /* vibrato_presets: its 11 links and past them */
	256,    /* sound_groups: its 128 links and past them */
	256,    /* songs: its 128 links and past them */
	256,    /* pcm_sample_headers: its 175 links and past them */
};
