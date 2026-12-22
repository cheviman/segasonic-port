/**
 *    Name:        sound_program_data.c
 *    Description: the sound program's data and the original's bytes of its state (sound/program_data.h): songs and
 *                 playlists in the sound ROM, the pitch tables, the walks over the voices
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A player's position is a pointer into the sound ROM; where the Z80's is from 0xA000 on, it is in the 8 KB window
 *    on the bank its 'bank' says (position_banked; the bank's high bits 0 for songs). The pointers' original values,
 *    for the projection, are at the end.
 */
#include "sound.h"
#include "sound/board_ports.h"

#define BANK_SIZE 0x2000u

static uint16_t data_word(const uint8_t *bytes)
{
	return (uint16_t)(bytes[0] | bytes[1] << 8);    /* the Z80's order */
}

/* the window on a player's bank: port A0 takes its low 6 bits */
static const uint8_t *bank_window(uint8_t bank)
{
	return &s32_board.sound_rom[((bank & 0x3Fu) * BANK_SIZE) % S32_SOUND_ROM_SIZE];
}

/* a place of the ROM's within its 8 KB: the banks' windows start at whole ones */
static size_t window_offset(const uint8_t *at)
{
	return (size_t)(at - s32_board.sound_rom) % BANK_SIZE;
}

/* the player's position at the Z80's address 'place' */
static void set_position(struct sequence_player *player, uint16_t place)
{
	player->position_banked = place >= ROM_BANK_WINDOW;
	player->position = player->position_banked ? bank_window(player->bank) + (place - ROM_BANK_WINDOW)
		: &s32_board.sound_rom[place];
}

const uint8_t *song_open(struct sequence_player *player)
{
	sound_data_bank(ROM_BANK_HIGH, 0u);
	sound_data_bank(ROM_BANK_LOW, player->bank);
	if (!player->position_banked)
		return player->position;
	return bank_window(player->bank) + window_offset(player->position);
}

/* cursor + 1; past the bank window it maps the player's next bank (bank + 1, out to port A0) and goes on from the
   window's start */
const uint8_t *next_sequence_byte(const uint8_t *cursor, struct sequence_player *player)
{
	sound_data_block(38);
	cursor++;
	if (player->position_banked && cursor == bank_window(player->bank) + BANK_SIZE)
	{
		sound_data_block(60);
		player->bank++;
		sound_data_bank(ROM_BANK_LOW, player->bank);
		cursor = bank_window(player->bank);
	}
	sound_data_block(20);
	return cursor;
}

void set_song_position(struct sequence_player *player, const uint8_t *position)
{
	player->position = position;    /* of the same kind as the one it was opened from */
}

void set_song_start(struct sequence_player *player, const uint8_t *sequence)
{
	set_position(player, (uint16_t)(sequence - s32_board.sound_rom));
}

void set_song_record(struct sequence_player *player, const struct song_record *header)
{
	set_position(player, data_word((const uint8_t *)header + 2));    /* after flags and bank */
}

const uint8_t *playlist_position(const struct sequence_player *player)
{
	return player->playlist;
}

void set_playlist_position(struct sequence_player *player, const uint8_t *position)
{
	player->playlist = position;
}

const uint8_t *playlist_target(const uint8_t *at)
{
	return &s32_board.sound_rom[data_word(at)];
}

const struct sound_header *sound_list_header(const struct sound_list *list, uint8_t number)
{
	sound_data_block(88);
	/* the entries follow the list's last number */
	const uint8_t *const entry = (const uint8_t *)list + 1 + 2 * number;
	return (const struct sound_header *)&s32_board.sound_rom[data_word(entry)];
}

/* a table by semitone of where its runs start, each indexed by the bend (two bytes a step, in 16 bits) */
static uint16_t run_value(const void *table, uint8_t semitone, uint16_t bend)
{
	const uint16_t run = data_word((const uint8_t *)table + 2 * semitone);
	return data_word(&s32_board.sound_rom[(uint16_t)(run + 2u * bend)]);
}

uint16_t fm_fnumber(uint8_t semitone, uint16_t bend)
{
	return run_value(fm_fnum_tables_data, semitone, bend);
}

uint16_t pcm_pitch_step(uint8_t semitone, uint16_t bend)
{
	return run_value(pcm_pitch_tables_data, semitone, bend);
}

/* ---- the walks' bytes ---- */

/* the original's places, counted from the start of the RAM shared with the game */
#define VOICES_AT   0x400u
#define BENDS_AT    0x040u    /* the channels' pitch bends, two bytes each */
#define CONTROLS_AT 0x060u    /* the channels' controls, the vibrato presets after them */

static uint16_t walk_place(const struct voice_walk *walk, unsigned ahead)
{
	return (uint16_t)((walk->in_variables ? 0u : VOICES_AT) + walk->at + ahead);
}

uint8_t walk_read(const struct voice_walk *walk, unsigned ahead)
{
	return sound_image_read(walk_place(walk, ahead));
}

void walk_write(const struct voice_walk *walk, uint8_t value)
{
	sound_image_write(walk_place(walk, 0u), value);
}

void walk_to_channel(struct voice_walk *walk, uint8_t channel)
{
	if (walk == NULL)
		return;
	walk->at = (uint16_t)((walk->at >= 0x100u ? 0x100u : 0u) + channel);
}

void walk_to_controls(struct voice_walk *walk, uint8_t channel)
{
	if (walk == NULL)
		return;
	walk->in_variables = 1u;
	walk->at = (uint16_t)(CONTROLS_AT + channel);
}

void clear_channel(uint8_t index)
{
	const uint8_t bend = (uint8_t)(index * 2u);

	sound_image_write((uint16_t)(CONTROLS_AT + index), 0u);
	sound_image_write((uint16_t)(BENDS_AT + bend), 0u);
	sound_image_write((uint16_t)(BENDS_AT + bend + 1u), 0u);
}

uint8_t voice_number(const struct voice *voice)
{
	return (uint8_t)(voice - sound->voices);
}

uint8_t walk_channel_of(uint8_t number)
{
	return voice_chip_code(number) & 7u;
}

/* ---- the original's values of the state's pointers (sound_projection.c), 0 for none ---- */

uint16_t voice_address(const void *member)
{
	const struct voice *const voice = *(struct voice *const *)member;

	if (voice == NULL)
		return 0;
	return (uint16_t)(0xE000u + VOICES_AT + (size_t)(voice - sound->voices) * VOICE_IMAGE_BYTES);
}

uint16_t song_address(const void *member)
{
	const struct sequence_player *const player =
		(const struct sequence_player *)((const char *)member - offsetof(struct sequence_player, position));

	if (player->position == NULL)
		return 0;
	if (player->position_banked)
		return (uint16_t)(ROM_BANK_WINDOW + window_offset(player->position));
	return (uint16_t)(player->position - s32_board.sound_rom);
}

uint16_t playlist_address(const void *member)
{
	const uint8_t *const playlist = *(const uint8_t *const *)member;

	return playlist == NULL ? 0 : (uint16_t)(playlist - s32_board.sound_rom);
}
