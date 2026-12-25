/**
 *    Name:        sound_program_data.c
 *    Description: how the sound program goes over its data (sound/program_data.h): songs and playlists, the pitch
 *                 tables, the walks over the voices
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A player's position is a pointer into the sound's data. The data names a place by 16 bits: from BANKS_AT on it is
 *    one of the 8 KB of the bank the player's 'bank' says (position_banked; the bank's high bits 0 for songs).
 */
#include "sound.h"
#include "game/data.h"

#define BANK_SIZE  0x2000u
#define BANKS_AT   0xA000u      /* a sequence's place from here on is one of its player's bank */

static struct sound program_state;
struct sound *sound = &program_state;

static uint16_t data_word(const uint8_t *bytes)
{
	return (uint16_t)(bytes[0] | bytes[1] << 8);
}

/* the 8 KB of a player's bank, by its low 6 bits */
static const uint8_t *bank_window(uint8_t bank)
{
	return &game_sound[((bank & 0x3Fu) * BANK_SIZE) % GAME_SOUND_SIZE];
}

/* a place within its 8 KB */
static size_t window_offset(const uint8_t *at)
{
	return (size_t)(at - game_sound) % BANK_SIZE;
}

/* the player's position at the place the data names so */
static void set_position(struct sequence_player *player, uint16_t place)
{
	player->position_banked = place >= BANKS_AT;
	player->position = player->position_banked ? bank_window(player->bank) + (place - BANKS_AT)
		: &game_sound[place];
}

const uint8_t *song_open(struct sequence_player *player)
{
	if (!player->position_banked)
		return player->position;
	return bank_window(player->bank) + window_offset(player->position);
}

/* cursor + 1; past the bank window it maps the player's next bank and goes on from the
   window's start */
const uint8_t *next_sequence_byte(const uint8_t *cursor, struct sequence_player *player)
{
	cursor++;
	if (player->position_banked && cursor == bank_window(player->bank) + BANK_SIZE)
	{
		player->bank++;
		cursor = bank_window(player->bank);
	}
	return cursor;
}

void set_song_position(struct sequence_player *player, const uint8_t *position)
{
	player->position = position;    /* of the same kind as the one it was opened from */
}

void set_song_start(struct sequence_player *player, const uint8_t *sequence)
{
	set_position(player, (uint16_t)(sequence - game_sound));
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
	return &game_sound[data_word(at)];
}

const struct sound_header *sound_list_header(const struct sound_list *list, uint8_t number)
{
	/* the entries follow the list's last number */
	const uint8_t *const entry = (const uint8_t *)list + 1 + 2 * number;
	return (const struct sound_header *)&game_sound[data_word(entry)];
}

/* a table by semitone of where its runs start, each indexed by the bend (two bytes a step, in 16 bits) */
static uint16_t run_value(const void *table, uint8_t semitone, uint16_t bend)
{
	const uint16_t run = data_word((const uint8_t *)table + 2 * semitone);
	return data_word(&game_sound[(uint16_t)(run + 2u * bend)]);
}

uint16_t fm_fnumber(uint8_t semitone, uint16_t bend)
{
	return run_value(fm_fnum_tables_data, semitone, bend);
}

uint16_t pcm_pitch_step(uint8_t semitone, uint16_t bend)
{
	return run_value(pcm_pitch_tables_data, semitone, bend);
}

/* ---- the walks over the voices ---- */

/* the original's places of the channels' variables, which a walk that leaves the voices goes on over: the pitch bends,
   the controls, the vibrato presets and, after a gap, the MIDI queue */
#define BENDS_AT    0x040u
#define CONTROLS_AT 0x060u
#define PRESETS_AT  0x070u
#define QUEUE_AT    0x100u

/* a voice's byte in the original's record */
static uint8_t voice_byte(const struct voice *voice, unsigned at)
{
	switch (at)
	{
	case 0: return voice->flags;
	case 1: return voice_chip_code(voice->number);
	case 2: return voice->note;
	case 3: return voice->midi_channel;
	case 5: return voice->level;
	case 6: return voice->allocation_order;
	case 7: return voice->vibrato_delay;
	case 8: return voice->vibrato_wait;
	case 9: return voice->vibrato_range;
	case 10: return voice->vibrato_depth;
	case 11: return voice->vibrato_rise;
	case 12: return voice->vibrato_fall;
	case 13: return voice->vibrato_phase;
	case 14: return voice->vibrato_rate;
	case 15: return (uint8_t)voice->vibrato_offset;
	case 16: return (uint8_t)(voice->vibrato_offset >> 8);
	case 17: return voice->vibrato_block;
	default: return 0u;
	}
}

static uint8_t variable_byte(unsigned at)
{
	if (at >= BENDS_AT && at < CONTROLS_AT)
		return (uint8_t)(sound->channel_pitch_bends[(at - BENDS_AT) >> 1] >> (8u * (at & 1u)));
	if (at >= CONTROLS_AT && at < PRESETS_AT)
		return sound->channel_controls[at - CONTROLS_AT];
	if (at >= PRESETS_AT && at < PRESETS_AT + 16u)
		return sound->channel_vibrato_presets[at - PRESETS_AT];
	if (at >= QUEUE_AT && at < QUEUE_AT + sizeof sound->midi_queue)
		return sound->midi_queue[at - QUEUE_AT];
	return 0u;
}

static void set_variable_byte(unsigned at, uint8_t value)
{
	if (at >= BENDS_AT && at < CONTROLS_AT)
	{
		uint16_t *const bend = &sound->channel_pitch_bends[(at - BENDS_AT) >> 1];

		*bend = (uint16_t)(at & 1u ? (*bend & 0x00FFu) | value << 8 : (*bend & 0xFF00u) | value);
	}
	else if (at >= CONTROLS_AT && at < PRESETS_AT)
		sound->channel_controls[at - CONTROLS_AT] = value;
	else if (at >= PRESETS_AT && at < PRESETS_AT + 16u)
		sound->channel_vibrato_presets[at - PRESETS_AT] = value;
	else if (at >= QUEUE_AT && at < QUEUE_AT + sizeof sound->midi_queue)
		sound->midi_queue[at - QUEUE_AT] = value;
}

uint8_t walk_read(const struct voice_walk *walk, unsigned ahead)
{
	const unsigned at = walk->at + ahead;

	if (walk->in_variables)
		return variable_byte(at);
	return at < 20u * VOICE_IMAGE_BYTES ? voice_byte(&sound->voices[at / VOICE_IMAGE_BYTES], at % VOICE_IMAGE_BYTES) : 0u;
}

/* (a voice's number is left as it is: the one write there is clears a bit it never has) */
static void set_voice_byte(struct voice *voice, unsigned at, uint8_t value)
{
	switch (at)
	{
	case 0: voice->flags = value; break;
	case 2: voice->note = value; break;
	case 3: voice->midi_channel = value; break;
	case 5: voice->level = value; break;
	case 6: voice->allocation_order = value; break;
	case 7: voice->vibrato_delay = value; break;
	case 8: voice->vibrato_wait = value; break;
	case 9: voice->vibrato_range = value; break;
	case 10: voice->vibrato_depth = value; break;
	case 11: voice->vibrato_rise = value; break;
	case 12: voice->vibrato_fall = value; break;
	case 13: voice->vibrato_phase = value; break;
	case 14: voice->vibrato_rate = value; break;
	case 15: voice->vibrato_offset = (uint16_t)((voice->vibrato_offset & 0xFF00u) | value); break;
	case 16: voice->vibrato_offset = (uint16_t)((voice->vibrato_offset & 0x00FFu) | value << 8); break;
	case 17: voice->vibrato_block = value; break;
	default: break;
	}
}

void walk_write(const struct voice_walk *walk, uint8_t value)
{
	if (walk->in_variables)
		set_variable_byte(walk->at, value);
	else if (walk->at < 20u * VOICE_IMAGE_BYTES)
		set_voice_byte(&sound->voices[walk->at / VOICE_IMAGE_BYTES], walk->at % VOICE_IMAGE_BYTES, value);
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

	set_variable_byte(CONTROLS_AT + index, 0u);
	set_variable_byte(BENDS_AT + bend, 0u);
	set_variable_byte(BENDS_AT + bend + 1u, 0u);
}

/* the original's channel of a voice: a sampled one's 0-7, a synthesizer one's 80-8E (bit 3 the chip, bit 2 its half) */
uint8_t voice_chip_code(uint8_t number)
{
	if (number < 8u)
		return number;
	const unsigned synth = number - 8u;
	return (uint8_t)(0x80u | synth / 6u << 3 | synth % 6u / 3u << 2 | synth % 3u);
}

uint8_t voice_number(const struct voice *voice)
{
	return (uint8_t)(voice - sound->voices);
}

uint8_t walk_channel_of(uint8_t number)
{
	return voice_chip_code(number) & 7u;
}
