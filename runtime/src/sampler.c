/**
 *    Name:        sampler.c
 *    Description: the game's sampler (sound/sampler.h)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A synthesizer patch is a looped sample of the game's bank (tools/fm_samples.py), a voice of it follows an
 *    envelope of the arcade synthesizer's kind. The vibrato is the chips' one slow oscillator. No patch has the
 *    tremolo's bit on an operator, so the tremolo's depth moves nothing.
 *    The notes of one moment start one after another, STRIKE_SAMPLES apart, as the arcade's: its sound processor wrote a
 *    voice's 30 registers before each. Many songs strike a note on two voices for its body; started at once, the two are
 *    one wave twice as high (the logo's chord came out 4 dB louder than the arcade's).
 */
#include "sound/sampler.h"

#include <stdbool.h>
#include <string.h>

#define SAMPLE_END    0xFFu
#define RING_VALUES   0x1000u
#define LFO_PERIOD    5408u     /* samples of the vibrato's cycle: 6.02 Hz */
#define SILENT        0x3FF     /* an envelope's bottom: an attenuation of 10 bits, 0.09375 dB a step */
#define QUIET         0x380     /* ... past which nothing is heard */
#define STRIKE_SAMPLES 44u      /* 1.35 ms: from a note's start to the next one's in the original's writes (21,900 cycles
                                   of its main processor's 16.1 MHz within a chip) */
/* the envelope's steps (8053975 / 144 / 3 a second) a sample, in 1/65536 */
#define ENVELOPE_STEPS ((uint32_t)(65536ull * 8053975u * 1536u / (144u * 3u * 50000000ull)))

/* how much an envelope moves on each of eight successive steps at a rate, a nibble each with the first step lowest;
   on attack it is how big a part of the way to 0 it goes, in sixteenths */
static const uint32_t envelope_steps[64] =
{
	0x00000000, 0x00000000, 0x10101010, 0x10101010, 0x10101010, 0x10101010,
	0x11101110, 0x11101110, 0x10101010, 0x10111010, 0x11101110, 0x11111110,
	0x10101010, 0x10111010, 0x11101110, 0x11111110, 0x10101010, 0x10111010,
	0x11101110, 0x11111110, 0x10101010, 0x10111010, 0x11101110, 0x11111110,
	0x10101010, 0x10111010, 0x11101110, 0x11111110, 0x10101010, 0x10111010,
	0x11101110, 0x11111110, 0x10101010, 0x10111010, 0x11101110, 0x11111110,
	0x10101010, 0x10111010, 0x11101110, 0x11111110, 0x10101010, 0x10111010,
	0x11101110, 0x11111110, 0x10101010, 0x10111010, 0x11101110, 0x11111110,
	0x11111111, 0x21112111, 0x21212121, 0x22212221, 0x22222222, 0x42224222,
	0x42424242, 0x44424442, 0x44444444, 0x84448444, 0x84848484, 0x88848884,
	0x88888888, 0x88888888, 0x88888888, 0x88888888
};

/* 2^(-n / 64) in 15 bits */
static const uint16_t power_of_half[64] =
{
	32768, 32415, 32066, 31720, 31379, 31041, 30706, 30376, 30048, 29725, 29405, 29088,
	28774, 28464, 28158, 27855, 27554, 27258, 26964, 26674, 26386, 26102, 25821, 25543,
	25268, 24995, 24726, 24460, 24196, 23936, 23678, 23423, 23170, 22921, 22674, 22430,
	22188, 21949, 21713, 21479, 21247, 21019, 20792, 20568, 20347, 20127, 19911, 19696,
	19484, 19274, 19066, 18861, 18658, 18457, 18258, 18061, 17867, 17674, 17484, 17296,
	17109, 16925, 16743, 16562
};

/* the vibrato's depths (0, 3.4, 6.7, 10, 14, 20, 40 and 80 cents) as fractions of 65536 */
static const uint16_t vibrato_depths[8] = { 0, 129, 254, 379, 531, 758, 1517, 3034 };

static struct
{
	const uint8_t *data;
	const uint8_t *limit;
	uint32_t position;      /* 11 bits of fraction */
	uint32_t stop;          /* a value it does not reach; 0: none */
	uint16_t pitch;
	uint8_t level;
	uint8_t pan;
	bool sounding;
	bool done;
} sampled[SAMPLER_SAMPLED];

enum
{
	ATTACK,
	DECAY,
	SUSTAIN,
	RELEASE
};

static struct
{
	const uint8_t *data;    /* the sample: signed bytes; NULL: the voice has had none */
	uint32_t length;        /* its last 'loop' values repeat */
	uint32_t loop;
	uint32_t position;      /* 16 bits of fraction */
	uint32_t step;
	uint16_t gain;
	uint8_t period_log;
	uint8_t total_level;    /* 0.75 dB a step */
	uint8_t rates[4];
	uint16_t sustain;
	int16_t level;          /* the envelope */
	uint8_t stage;
	uint32_t counter;
	uint32_t due;           /* envelope steps to take, in 1/65536 */
	uint8_t attenuation;    /* 0.75 dB a step */
	uint8_t sides_and_depth;
	bool on;
	/* a note asked for, which starts in 'wait' samples (0: none); until then the voice goes on with the one before */
	uint32_t wait;
	uint16_t next_pitch;
	uint8_t next_patch;
	uint8_t next_attenuation;
	uint8_t next_sides_and_depth;
} synth[SAMPLER_SYNTH];

static uint32_t strikes_end;    /* samples until the last of the notes asked for has started */

static const uint8_t *bank;
static uint32_t lfo;

void sampler_power_on(void)
{
	memset(sampled, 0, sizeof sampled);
	memset(synth, 0, sizeof synth);
	lfo = 0;
	strikes_end = 0;
}

void sampler_load(unsigned voice, const uint8_t *data, const uint8_t *limit)
{
	sampled[voice].data = data;
	sampled[voice].limit = limit;
	sampled[voice].position = 0;
	sampled[voice].stop = 0;
	sampled[voice].done = false;
}

void sampler_pitch(unsigned voice, uint16_t pitch)
{
	sampled[voice].pitch = pitch;
}

void sampler_level(unsigned voice, uint8_t level)
{
	sampled[voice].level = level;
}

void sampler_pan(unsigned voice, uint8_t pan)
{
	sampled[voice].pan = pan;
}

void sampler_sounding(uint8_t sounding)
{
	for (unsigned voice = 0; voice < SAMPLER_SAMPLED; voice++)
	{
		const bool on = (sounding >> voice & 1u) != 0u;

		if (on && !sampled[voice].sounding)
		{
			sampled[voice].position = 0;
			sampled[voice].stop = 0;
			sampled[voice].done = false;
		}
		sampled[voice].sounding = on;
	}
}

void sampler_release(unsigned voice)
{
	sampled[voice].stop = ((sampled[voice].position >> 11) | (RING_VALUES - 1u)) + 1u;
}

static uint32_t little(const uint8_t *bytes, int count)
{
	uint32_t value = 0;

	for (int index = 0; index < count; index++)
		value |= (uint32_t)bytes[index] << (8 * index);
	return value;
}

/* a pitch's frequency in its own units: the low 11 bits times 2 to the octave */
static uint32_t frequency_of(uint16_t pitch)
{
	return (uint32_t)(pitch & 0x7FFu) << (pitch >> 11 & 7u);
}

/* the frequency's octave and top bits, as the synthesizer takes them for its envelopes' speed */
static unsigned key_code_of(uint16_t pitch)
{
	return (unsigned)(pitch >> 10 & 15u) << 1 | (0xFE80u >> (pitch >> 7 & 15u) & 1u);
}

void sampler_synth_bank(const uint8_t *samples)
{
	bank = samples;
}

static void set_step(unsigned voice, uint16_t pitch)
{
	/* frequency * 8053975 / 144 / 2^21 Hz, 2^period_log values a period, 16 bits of fraction */
	const uint64_t step = (uint64_t)frequency_of(pitch) * 8053975u * 1536u / 1800000000u;

	synth[voice].step = (uint32_t)(step << synth[voice].period_log >> 7);
}

/* (what a voice is told goes to the note it was asked for last, started or not) */
void sampler_synth_pitch(unsigned voice, uint16_t pitch)
{
	if (synth[voice].wait)
		synth[voice].next_pitch = pitch;
	else
		set_step(voice, pitch);
}

void sampler_synth_level(unsigned voice, uint8_t attenuation)
{
	if (synth[voice].wait)
		synth[voice].next_attenuation = attenuation;
	else
		synth[voice].attenuation = attenuation;
}

void sampler_synth_modulation(unsigned voice, uint8_t sides_and_depth)
{
	if (synth[voice].wait)
		synth[voice].next_sides_and_depth = sides_and_depth;
	else
		synth[voice].sides_and_depth = sides_and_depth;
}

static void strike(unsigned voice, uint8_t patch, uint16_t pitch, uint8_t attenuation, uint8_t sides_and_depth)
{
	const uint32_t place = bank ? little(bank + patch * 4u, 4) : 0u;

	if (!place)
		return;
	const uint8_t *const record = bank + place;
	const uint8_t *zone = record + 8;
	for (unsigned left = record[7]; left > 1u && frequency_of(pitch) > little(zone, 4); left--)
		zone += 16;

	if (!synth[voice].data)
		synth[voice].level = SILENT;
	synth[voice].data = bank + little(zone + 8, 4);
	synth[voice].length = little(zone + 12, 4);
	synth[voice].gain = (uint16_t)little(zone + 4, 2);
	synth[voice].period_log = zone[6];
	synth[voice].loop = 2u << zone[6];
	synth[voice].total_level = record[0];

	/* the rates with the note's key scaling; the release's 4 bits are a rate of 5, with its lowest one set */
	const unsigned scaling = key_code_of(pitch) >> (record[6] ^ 3u);
	const unsigned rates[4] = { record[1] * 2u, record[2] * 2u, record[4] * 2u, record[5] * 4u + 2u };
	for (int stage = 0; stage < 4; stage++)
		synth[voice].rates[stage] = (uint8_t)(!rates[stage] ? 0u : (rates[stage] + scaling < 63u ? rates[stage] + scaling : 63u));
	synth[voice].sustain = (uint16_t)((record[3] | ((record[3] + 1u) & 0x10u)) << 5);

	set_step(voice, pitch);
	synth[voice].attenuation = attenuation;
	synth[voice].sides_and_depth = sides_and_depth;
	/* (a key already on is not struck again, as the arcade's) */
	if (!synth[voice].on)
	{
		synth[voice].on = true;
		synth[voice].position = 0;
		synth[voice].stage = ATTACK;
		if (synth[voice].rates[ATTACK] >= 62u)
			synth[voice].level = 0;
	}
}

static void strike_next(unsigned voice)
{
	synth[voice].wait = 0;
	strike(voice, synth[voice].next_patch, synth[voice].next_pitch, synth[voice].next_attenuation,
		synth[voice].next_sides_and_depth);
}

void sampler_synth_on(unsigned voice, uint8_t patch, uint16_t pitch, uint8_t attenuation, uint8_t sides_and_depth)
{
	strikes_end += STRIKE_SAMPLES;
	synth[voice].wait = strikes_end;
	synth[voice].next_patch = patch;
	synth[voice].next_pitch = pitch;
	synth[voice].next_attenuation = attenuation;
	synth[voice].next_sides_and_depth = sides_and_depth;
}

void sampler_synth_off(unsigned voice)
{
	if (synth[voice].wait)
		strike_next(voice);    /* (over before it started: its release is heard) */
	synth[voice].on = false;
	synth[voice].stage = RELEASE;
}

/* one step of a voice's envelope */
static void envelope_step(unsigned voice)
{
	const int level = synth[voice].level;

	synth[voice].counter++;
	if (synth[voice].stage == ATTACK && level == 0)
		synth[voice].stage = DECAY;
	if (synth[voice].stage == DECAY && level >= synth[voice].sustain)
		synth[voice].stage = SUSTAIN;
	const unsigned rate = synth[voice].rates[synth[voice].stage];
	const unsigned shift = rate >> 2;
	const uint32_t shifted = synth[voice].counter << shift;
	if (shifted & 0x7FFu)
		return;
	const int increment = (int)(envelope_steps[rate] >> (4u * (shifted >> (shift > 11u ? shift : 11u) & 7u)) & 15u);
	if (synth[voice].stage == ATTACK)
	{
		/* (the rates 62 and 63 move only at the key on) */
		if (rate < 62u)
			synth[voice].level = (int16_t)(level - (((level + 1) * increment + 15) >> 4));
	}
	else
		synth[voice].level = (int16_t)(level + increment < SILENT ? level + increment : SILENT);
}

/* 'value' attenuated by 'attenuation' (64 of its steps are 6 dB) */
static int32_t attenuated(int32_t value, uint32_t attenuation)
{
	const uint32_t shift = attenuation >> 6;

	if (shift >= 16u)
		return 0;
	const int32_t magnitude = (int32_t)(((uint32_t)(value < 0 ? -value : value) * power_of_half[attenuation & 63u]) >> (15u + shift));
	return value < 0 ? -magnitude : magnitude;
}

static int32_t clamp16(int32_t value)
{
	return value < -32768 ? -32768 : (value > 32767 ? 32767 : value);
}

static void sampled_mix(int32_t out[2])
{
	for (unsigned voice = 0; voice < SAMPLER_SAMPLED; voice++)
	{
		if (!sampled[voice].sounding || sampled[voice].done || !sampled[voice].data)
			continue;
		const uint32_t at = sampled[voice].position >> 11;
		if ((sampled[voice].stop && at >= sampled[voice].stop) || sampled[voice].data + at >= sampled[voice].limit
				|| sampled[voice].data[at] == SAMPLE_END)
		{
			sampled[voice].done = true;
			continue;
		}
		const unsigned value = sampled[voice].data[at];
		const int32_t left = (int32_t)((value & 0x7Fu) * ((sampled[voice].pan & 15u) * sampled[voice].level)) >> 5;
		const int32_t right = (int32_t)((value & 0x7Fu) * ((uint32_t)(sampled[voice].pan >> 4) * sampled[voice].level)) >> 5;

		out[0] += value & 0x80u ? left : -left;
		out[1] += value & 0x80u ? right : -right;
		sampled[voice].position += sampled[voice].pitch;
	}
}

static void synth_mix(int32_t out[2])
{
	/* the vibrato's triangle, -65536 to 65536 */
	const uint32_t quarter = LFO_PERIOD / 4u;
	const int32_t at = (int32_t)((lfo + quarter) % LFO_PERIOD);
	const int32_t wave = (at < (int32_t)(2u * quarter) ? at - (int32_t)quarter : (int32_t)(3u * quarter) - at)
		* 65536 / (int32_t)quarter;

	lfo = (lfo + 1u) % LFO_PERIOD;
	if (strikes_end)
	{
		strikes_end--;
		for (unsigned voice = 0; voice < SAMPLER_SYNTH; voice++)
			if (synth[voice].wait && --synth[voice].wait == 0)
				strike_next(voice);
	}
	for (unsigned voice = 0; voice < SAMPLER_SYNTH; voice++)
	{
		const uint8_t *const data = synth[voice].data;

		if (!data || (!synth[voice].on && synth[voice].level >= QUIET))
			continue;
		for (synth[voice].due += ENVELOPE_STEPS; synth[voice].due >= 0x10000u; synth[voice].due -= 0x10000u)
			envelope_step(voice);

		/* between two values of the sample: the last one's next is the loop's first */
		const uint32_t at = synth[voice].position >> 16;
		const uint32_t next = at + 1u < synth[voice].length ? at + 1u : synth[voice].length - synth[voice].loop;
		const int32_t here = (int8_t)data[at];
		const int32_t there = (int8_t)data[next];
		const int32_t between = here * 256 + (there - here) * (int32_t)(synth[voice].position >> 8 & 0xFFu);
		const uint32_t attenuation = (uint32_t)synth[voice].level
			/* (the arcade's level is 7 bits: the sum wraps, as the original's writes) */
			+ ((synth[voice].attenuation + synth[voice].total_level) & 0x7Fu) * 8u;
		int32_t value = attenuated((int32_t)(((int64_t)between * synth[voice].gain) >> 8), attenuation) >> 8;
		/* 9 bits, then six channels a chip averaged into 16 */
		value = (value < -256 ? -256 : (value > 255 ? 255 : value)) * 128 / 6;

		if (synth[voice].sides_and_depth & 0x80u)
			out[0] += value;
		if (synth[voice].sides_and_depth & 0x40u)
			out[1] += value;

		const int32_t bend = (int32_t)((int64_t)synth[voice].step * vibrato_depths[synth[voice].sides_and_depth & 7u]
			* wave >> 32);
		synth[voice].position += synth[voice].step + (uint32_t)bend;
		while (synth[voice].position >> 16 >= synth[voice].length)
			synth[voice].position -= synth[voice].loop << 16;
	}
}

void sampler_render(int16_t *samples, size_t count)
{
	for (size_t index = 0; index < count; index++)
	{
		int32_t pcm[2] = { 0, 0 }, fm[2] = { 0, 0 };

		sampled_mix(pcm);
		synth_mix(fm);
		/* the cabinet's mix: the sampled voices (10 bits at the top of 16) at 0.40, the synthesizer at 0.30 */
		for (int side = 0; side < 2; side++)
			samples[index * 2 + side] = (int16_t)clamp16(((clamp16(pcm[side]) & ~0x3F) * 2 / 5) + fm[side] * 3 / 10);
	}
}
