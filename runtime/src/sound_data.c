/**
 *    Name:        sound_data.c
 *    Description: the sound's data as the program's C has it, made of the assets, and the game's requests
 *    Version:     0.2.0
 *    Created:     22-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The assets keep the original's: tables of 16-bit places of records, low byte first. Here each becomes the C's own
 *    structures (src/sound/sound.h), and a place a pointer. What stays as it is: the tables of bytes, and the songs'
 *    events, which are MIDI's.
 */
#include "game/data.h"
#include "game/platform.h"
#include "game/port.h"
#include "sound.h"
#include "sound/events_log.h"
#include "sound/samples.h"

#include <string.h>

#define TEMPLATES       13u
#define PARTS_MOST      101u    /* the first template has the effects' 5 parts, the others the music's 8 */
#define INSTRUMENTS     37u
#define DRUM_KITS       3u
#define PRESETS         11u
#define SONGS           128u
#define SOUNDS_MOST     160u
#define PLAYLISTS_MOST  238u    /* bytes of the playlists */
#define FNUMBERS        256u
#define RATES           576u

#define PART_BYTES      9u
#define BANK_BYTES      0x2000u
#define BANKS_AT        0xA000u    /* a place from here on is one of the 8 KB of a bank */

uint32_t sound_samples[SOUND_SAMPLES];

static struct midi_part parts[PARTS_MOST];
static const struct midi_part *templates[TEMPLATES];
static struct instrument all_instruments[INSTRUMENTS];
static struct drum_kit kits[DRUM_KITS];
static struct vibrato_preset presets[PRESETS];
static const uint8_t *song_events[SONGS];
static struct sound_header sounds[SOUNDS_MOST];
static struct sound_list lists[SOUND_GROUPS];
static struct playlist_step steps[PLAYLISTS_MOST];
static uint16_t fnumbers[FNUMBERS], rates[RATES];

static uint16_t number_at(const uint8_t *bytes)
{
	return (uint16_t)(bytes[0] | bytes[1] << 8);
}

/* the record a table's entry leads to */
static const uint8_t *record_of(const uint8_t *table, uint32_t entry)
{
	return &game_sound[number_at(table + 2u * entry)];
}

/* a place of the sampled sounds, by its bank of 8 KB (as the original's two bank ports take it) and its page there */
static uint32_t sample_place(uint8_t bank_high, uint8_t bank_low, uint8_t page)
{
	const uint32_t bank = (bank_low & 0x3Fu) | (bank_high & 4u) << 4 | (bank_high & 3u) << 7;

	return (bank * BANK_BYTES + ((uint32_t)page << 8) % BANK_BYTES) % GAME_SOUND_SIZE;
}

/* a song's events, by its record: flags, its bank and its place */
static const uint8_t *events_of_song(const uint8_t *record)
{
	const uint16_t place = number_at(record + 2);

	if (place < BANKS_AT)
		return &game_sound[place];
	return &game_sound[(record[1] & 0x3Fu) * BANK_BYTES + (place - BANKS_AT)];
}

static void make_parts(const uint8_t *table)
{
	struct midi_part *part = parts;

	for (uint32_t number = 0; number < TEMPLATES; number++)
	{
		const uint8_t *record = record_of(table, number);
		const uint32_t count = number == 0u ? MIDI_PARTS - MUSIC_PARTS : MUSIC_PARTS;

		templates[number] = part;
		for (uint32_t i = 0; i < count; i++, record += PART_BYTES, part++)
			*part = (struct midi_part){ .flags = record[0], .midi_channel = record[1], .volume = record[2], .program = record[3],
				.transpose = (int8_t)record[4], .fm_detune = (int8_t)record[5], .effective_volume = record[8] };
	}
	part_templates = templates;
}

static void make_instruments(const uint8_t *table, const uint8_t *kit_table, const uint8_t *preset_table)
{
	for (uint32_t number = 0; number < INSTRUMENTS; number++)
	{
		const uint8_t *const record = record_of(table, number);

		all_instruments[number] = (struct instrument){ .flags = record[0], .sample_or_fm_patch = record[1], .pan = record[3],
			.detune = (int8_t)record[4] };
	}
	for (uint32_t number = 0; number < DRUM_KITS; number++)
	{
		const uint8_t *record = record_of(kit_table, number);

		for (uint32_t note = 0; note < 128u; note++, record += 4)
			kits[number].notes[note] = (struct drum_note){ .pitch = number_at(record), .pan = record[2], .sample = record[3] };
	}
	for (uint32_t number = 0; number < PRESETS; number++)
	{
		const uint8_t *const record = record_of(preset_table, number);

		presets[number] = (struct vibrato_preset){ .delay = record[0], .wait = record[1], .range = record[2], .depth = record[3],
			.rise = record[4], .fall = record[5], .phase = record[6] };
	}
	instruments = all_instruments;
	drum_kits = kits;
	vibrato_presets = presets;
}

/* the step at a place of the playlists */
static struct playlist_step *step_of(const uint8_t *place, const uint8_t *playlists, uint32_t bytes, const uint8_t *step_at)
{
	if (place < playlists || (uint32_t)(place - playlists) >= bytes)
		game_data_refuse();
	return &steps[step_at[place - playlists]];
}

/* The playlists, a step a song or a command, and the step each jump leads to: step_at has the step a byte of them is. */
static void make_playlists(const uint8_t *playlists, uint32_t bytes, uint8_t *step_at)
{
	uint32_t count = 0;

	if (bytes > PLAYLISTS_MOST)
		game_data_refuse();
	for (uint32_t at = 0; at < bytes; at++, count++)
	{
		const uint8_t song = playlists[at];
		const bool jumps = song >= 0xF0u && song != 0xF1u && song != 0xF2u && song != 0xFEu && song != 0xFFu;

		steps[count].song = song;
		step_at[at] = (uint8_t)count;
		if (jumps)
			at += 2;
	}
	for (uint32_t at = 0; at < bytes; at++)
	{
		struct playlist_step *const step = &steps[step_at[at]];
		const bool jumps = step->song >= 0xF0u && step->song != 0xF1u && step->song != 0xF2u && step->song != 0xFEu
			&& step->song != 0xFFu;

		if (!jumps)
			continue;
		step->jump = step_of(&game_sound[number_at(&playlists[at + 1u])], playlists, bytes, step_at);
		at += 2;
	}
}

/* The lists of sounds the game asks by, and the songs. */
static void make_sounds(const uint8_t *groups, const uint8_t *song_table, const uint8_t *playlists, uint32_t playlist_bytes)
{
	uint8_t step_at[PLAYLISTS_MOST] = { 0 };
	struct sound_header *sound_made = sounds;

	make_playlists(playlists, playlist_bytes, step_at);
	for (uint32_t number = 0; number < SONGS; number++)
		song_events[number] = events_of_song(record_of(song_table, number));
	for (uint32_t group = 0; group < SOUND_GROUPS; group++)
	{
		const uint8_t *const list = record_of(groups, group);

		lists[group] = (struct sound_list){ .last_number = list[0], .sounds = sound_made };
		for (uint32_t number = 0; number <= list[0]; number++, sound_made++)
		{
			const uint8_t *const record = record_of(list + 1, number);

			if (sound_made == sounds + SOUNDS_MOST)
				game_data_refuse();
			/* (an effect, music written there, a song's record, or a playlist) */
			sound_made->flags = record[0];
			if ((record[0] & 0xC0u) != 0u)
				sound_made->events = record + 1;
			else if ((record[0] & 0x20u) != 0u)
				sound_made->events = events_of_song(record);
			else
				sound_made->playlist = step_of(record + 1, playlists, playlist_bytes, step_at);
		}
	}
	sound_groups = lists;
	songs = song_events;
}

/* A table of pitches: its first entries lead to each semitone's pitch with no bend, 16 steps from one to the next, among
   the numbers that follow them. */
static const uint16_t *make_pitches(const uint8_t *table, uint16_t *pitches, uint32_t count)
{
	const uint8_t *const numbers = table + 2u * 12u;

	for (uint32_t i = 0; i < count; i++)
		pitches[i] = number_at(numbers + 2u * i);
	if (record_of(table, 0) < numbers || (uint32_t)(record_of(table, 0) - numbers) / 2u >= count)
		game_data_refuse();
	return &pitches[(record_of(table, 0) - numbers) / 2];
}

/* All of it, once the game has its assets. */
void sound_data_attach(void)
{
	const uint8_t *const playlists = game_sound_named("playlist_stages_b_to_f");
	const uint8_t *const samples = game_sound_named("pcm_sample_headers");

	pcm_channel_bits = game_sound_named("pcm_channel_bits");
	note_codes = game_sound_named("note_codes");
	velocity_levels = game_sound_named("velocity_levels");
	pitch_bend_steps = game_sound_named("pitch_bend_steps");
	fm_fnumbers = make_pitches(game_sound_named("fm_fnum_tables"), fnumbers, FNUMBERS);
	pcm_rates = make_pitches(game_sound_named("pcm_pitch_tables"), rates, RATES);
	make_parts(game_sound_named("part_templates"));
	make_instruments(game_sound_named("instruments"), game_sound_named("drum_kits"), game_sound_named("vibrato_presets"));
	make_sounds(game_sound_named("sound_groups"), game_sound_named("songs"), playlists,
		(uint32_t)(game_sound_named("song_records") - playlists));
	for (uint32_t number = 0; number < SOUND_SAMPLES; number++)
	{
		const uint8_t *const record = record_of(samples, number);

		sound_samples[number] = sample_place(record[0], record[1], record[2]);
	}
}

/* ---- the game's side of the program: the sound it asks for, and its hold ---- */

static struct
{
	uint8_t group, number;
	uint8_t held;
} asked;

void platform_sound_command(uint8_t group, uint8_t number)
{
	asked.number = number;
	asked.group = group;
}

void platform_sound_hold(uint8_t hold)
{
	asked.held = hold;
}

void sound_requests_clear(void)
{
	asked.group = asked.number = 0;
}

uint8_t sound_request_group(void)
{
	return asked.group;
}

uint8_t sound_request_number(void)
{
	return asked.number;
}

void sound_request_taken(void)
{
	SOUND_EVENT_NAMED("request", asked.group, asked.number);
	asked.group = 0;
}

bool sound_held(void)
{
	return asked.held != 0;
}
