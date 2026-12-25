/**
 *    Name:        sound_layer.c
 *    Description: the sound layer (sound/layer.h) as the game has it: the events, and which sampled voices reach their
 *                 sample's end
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The notes are played on the game's sampler (sound/sampler.h), each event at its own time. What the program is told
 *    back is this file's too, as it frees a voice by it: the
 *    original streams each sounding sample into the sampled voices' memory ahead of its playing, a voice a turn, and
 *    a page whose last byte is FF is the sample's end.
 */
#include "sound.h"
#include "game/data.h"
#include "game/port.h"
#include "sound/events_log.h"
#include "sound/sampler.h"
#include "sound/schedule.h"

#include <stdbool.h>
#include <string.h>

#define PAGE_BYTES    0x100u
#define BANK_BYTES    0x2000u
#define VOICES        8u
#define REWOUND       0x7FFu    /* a voice's place with no page asked for */
#define OUTPUT_PAIRS  4096u     /* rendered and not yet taken: a port takes them every frame (545) */

/* samples of the sampler's in 'time' of the game's: 50000000 / 1536 a second */
#define SAMPLE_CYCLES (1536ull * GAME_CLOCK)

static struct
{
	bool wanted;
	uint64_t made;                          /* samples rendered since the game's time 0 */
	size_t count;
	int16_t samples[OUTPUT_PAIRS * 2u];
} output;

static uint64_t samples_at(uint64_t time)
{
	return time / SAMPLE_CYCLES * 50000000u + time % SAMPLE_CYCLES * 50000000u / SAMPLE_CYCLES;
}

/* renders what sounded up to 'time', before the voices change then */
static void render_until(uint64_t time)
{
	const uint64_t due = samples_at(time);

	if (!output.wanted || due <= output.made)
		return;
	uint64_t count = due - output.made;
	if (count > OUTPUT_PAIRS - output.count)
		count = OUTPUT_PAIRS - output.count;    /* nobody is taking them: the rest is not made */
	sampler_render(output.samples + output.count * 2u, (size_t)count);
	output.count += (size_t)count;
	output.made = due;
}

size_t sound_layer_samples(uint64_t time, int16_t *samples, size_t max)
{
	if (!output.wanted)
	{
		output.wanted = true;
		output.made = samples_at(time);
	}
	render_until(time);
	const size_t count = output.count < max ? output.count : max;
	memcpy(samples, output.samples, count * 2u * sizeof(int16_t));
	output.count -= count;
	memmove(output.samples, output.samples + count * 2u, output.count * 2u * sizeof(int16_t));
	return count;
}

/* the synthesizer's voice of the program's voice number (8-19), or -1 */
static int synth_of(uint8_t voice)
{
	return voice >= VOICES && voice < VOICES + SAMPLER_SYNTH ? (int)(voice - VOICES) : -1;
}

static void all_notes_off(void)
{
	render_until(sound_time);
	for (unsigned voice = 0; voice < SAMPLER_SYNTH; voice++)
		sampler_synth_off(voice);
}

static struct
{
	struct
	{
		uint16_t pitch;
		uint16_t position;    /* adds the pitch every turn: every 0x800 it passes are 2 pages more */
		uint32_t next_page;   /* in the sound ROM */
	} voice[VOICES];
	uint8_t turn;
	uint64_t next_turn;
} streaming;

void sound_layer_power_on(void)
{
	sampler_power_on();
	memset(&streaming, 0, sizeof streaming);
	output.made = 0;
	output.count = 0;
}

void sound_tick_connect(void)
{
	SOUND_EVENT_NONE();
}

void sound_layer_open(void)
{
	SOUND_EVENT_NONE();
	sampler_synth_bank(game_synth);
	all_notes_off();
	sampler_sounding(0);
}

void sound_layer_silence(void)
{
	SOUND_EVENT_NONE();
	all_notes_off();
}

void sound_tick_start(void)
{
	SOUND_EVENT_NONE();
	streaming.next_turn = sound_time + SOUND_BOOT_CYCLES + SOUND_TURN_PERIOD;
}

void sound_tick_taken(void)
{
	sound_log_tick();
}

void sampled_reset(void)
{
	SOUND_EVENT_NONE();
	render_until(sound_time);
	sampler_sounding(0);
	streaming.turn = 0;
	for (unsigned voice = 0; voice < VOICES; voice++)
		streaming.voice[voice].position = REWOUND;
}

void sampled_voice(uint8_t voice)
{
	SOUND_EVENT(voice);
}

void sampled_prepare(uint8_t voice)
{
	SOUND_EVENT(voice);
}

void sampled_load(uint8_t voice, uint8_t sample, uint8_t sounding)
{
	const struct pcm_sample_header *const header = pcm_sample_headers[sample];
	/* (the header's bank as the two bank ports take it) */
	const uint32_t bank = (header->bank_low & 0x3Fu) | (header->bank_high & 4u) << 4 | (header->bank_high & 3u) << 7;

	SOUND_EVENT(voice, sample, sounding);
	render_until(sound_time);
	sampler_sounding(sounding);
	sampler_load(voice & 7u, game_sound
		+ (bank * BANK_BYTES + ((uint32_t)header->start_page << 8 & (BANK_BYTES - 1u))) % GAME_SOUND_SIZE,
		game_sound + GAME_SOUND_SIZE);
	/* (the first page is loaded here, and its end is not looked at) */
	streaming.voice[voice & 7u].next_page = bank * BANK_BYTES + ((uint32_t)header->start_page << 8 & (BANK_BYTES - 1u))
		+ PAGE_BYTES;
}

void sampled_pitch(uint8_t voice, uint16_t pitch)
{
	SOUND_EVENT(voice, pitch);
	render_until(sound_time);
	sampler_pitch(voice & 7u, pitch);
	streaming.voice[voice & 7u].pitch = pitch;
}

void sampled_retune(uint8_t voice, uint16_t pitch)
{
	SOUND_EVENT(voice, pitch);
	render_until(sound_time);
	sampler_pitch(voice & 7u, pitch);
	streaming.voice[voice & 7u].position += (uint16_t)(pitch - streaming.voice[voice & 7u].pitch);
	streaming.voice[voice & 7u].pitch = pitch;
}

void sampled_level(uint8_t voice, uint8_t level)
{
	SOUND_EVENT(voice, level);
	render_until(sound_time);
	sampler_level(voice & 7u, level);
}

void sampled_pan(uint8_t voice, uint8_t pan)
{
	SOUND_EVENT(voice, pan);
	render_until(sound_time);
	sampler_pan(voice & 7u, pan);
}

void sampled_note_on(uint8_t voice, uint8_t sounding)
{
	SOUND_EVENT(voice, sounding);
	render_until(sound_time);
	sampler_sounding(sounding);
}

void sampled_cut(uint8_t voice, uint8_t sounding)
{
	SOUND_EVENT(voice, sounding);
	render_until(sound_time);
	sampler_sounding(sounding);
	streaming.voice[voice & 7u].position = REWOUND;
}

void sampled_note_off(uint8_t voice)
{
	SOUND_EVENT(voice);
	render_until(sound_time);
	sampler_release(voice & 7u);
	streaming.voice[voice & 7u].position = REWOUND;
}

/* The next voice's turn, when one is due: -1, or the voice whose pages reached its sample's end (it keeps the turn
   until the program has freed it) */
int sampled_stream(void)
{
	sound_log_pass();
	if (sound_time < streaming.next_turn)
		return -1;
	streaming.next_turn += SOUND_TURN_PERIOD * ((sound_time - streaming.next_turn) / SOUND_TURN_PERIOD + 1u);

	const uint8_t number = streaming.turn;
	if ((sound->voices[number].flags >> 6) & 1u)
	{
		uint16_t position = (uint16_t)(streaming.voice[number].position + streaming.voice[number].pitch);
		unsigned pages = 0;

		if (position & 0x1000u)
			pages = 4;
		else if (position & 0x800u)
			pages = 2;
		position &= (uint16_t)~(pages == 4 ? 0x1800u : pages == 2 ? 0x800u : 0u);
		streaming.voice[number].position = position;
		for (; pages != 0; pages--)
		{
			const uint32_t last = streaming.voice[number].next_page + PAGE_BYTES - 1u;

			streaming.voice[number].next_page += PAGE_BYTES;
			if (game_sound[last % GAME_SOUND_SIZE] == 0xFFu)
			{
				SOUND_EVENT_NAMED("sample_end", number);
				return number;
			}
		}
	}
	streaming.turn = (uint8_t)((number + 1u) % VOICES);
	return -1;
}

void synth_note_on(uint8_t voice, uint16_t pitch, uint8_t patch, uint8_t attenuation, uint8_t sides_and_depth)
{
	SOUND_EVENT(voice, pitch, patch, attenuation, sides_and_depth);
	const int synth = synth_of(voice);
	if (synth < 0)
		return;
	render_until(sound_time);
	sampler_synth_on((unsigned)synth, patch, pitch, attenuation, sides_and_depth);
}

void synth_retune(uint8_t voice, uint16_t pitch)
{
	SOUND_EVENT(voice, pitch);
	const int synth = synth_of(voice);
	if (synth < 0)
		return;
	render_until(sound_time);
	sampler_synth_pitch((unsigned)synth, pitch);
}

void synth_level(uint8_t voice, uint8_t patch, uint8_t attenuation)
{
	SOUND_EVENT(voice, patch, attenuation);
	const int synth = synth_of(voice);
	if (synth < 0)
		return;
	render_until(sound_time);
	sampler_synth_level((unsigned)synth, attenuation);
}

/* 'code' as the original's byte for a voice (80-8E) */
void synth_modulation_by_code(uint8_t code, uint8_t sides_and_depth)
{
	SOUND_EVENT(code, sides_and_depth);
	const int synth = (code & 3u) == 3u ? -1 : (int)(((code >> 2) & 3u) * 3u + (code & 3u));
	if (synth < 0)
		return;
	render_until(sound_time);
	sampler_synth_modulation((unsigned)synth, sides_and_depth);
}

static void synth_off(uint8_t voice)
{
	const int synth = synth_of(voice);
	if (synth < 0)
		return;
	render_until(sound_time);
	sampler_synth_off((unsigned)synth);
}

void synth_note_off(uint8_t voice)
{
	SOUND_EVENT(voice);
	synth_off(voice);
}

void synth_pedal_off(uint8_t voice)
{
	SOUND_EVENT(voice);
	synth_off(voice);
}

void song_close(void)
{
	/* a position is a pointer into the whole ROM: no window to map back */
}
