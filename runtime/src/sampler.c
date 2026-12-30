/**
 *    Name:        sampler.c
 *    Description: the game's sampler (sound/sampler.h)
 *    Version:     0.2.0
 *    Created:     22-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A synthesizer's note is its patch's four operators worked out as the arcade's chip does: their envelopes, their
 *    detune and how they modulate each other. 2.0.0 played each patch as a looped sample: the operators' detune, which
 *    turns a note's overtones slowly over each other, stood still in the loop, and some overtones stayed loud and
 *    others lost; and those of the high notes past 16 kHz came back down as other tones. The music and the logo sounded
 *    out of tune (issue 11). The vibrato is the chips' one slow oscillator. No patch has the tremolo's bit on an
 *    operator, so the tremolo's depth moves nothing.
 *    The notes of one moment start one after another, STRIKE_SAMPLES apart, as the arcade's: its sound processor wrote a
 *    voice's 30 registers before each. Many songs strike a note on two voices for its body; started at once, the two are
 *    one wave twice as high (the logo's chord came out 4 dB louder than the arcade's). The same for the effects played on
 *    two sampled voices: up to 5 dB louder until each waited for the one before.
 */
#include "sound/sampler.h"
#include "sound/fm_tables.h"

#include <stdbool.h>
#include <string.h>

#define SAMPLE_END    0xFFu
#define RING_VALUES   0x1000u
#define LFO_PERIOD    5408u     /* samples of the vibrato's cycle: 6.02 Hz */
#define SILENT        0x3FF     /* an envelope's bottom: an attenuation of 10 bits, 0.09375 dB a step */
#define QUIET         0x380     /* ... past which nothing is heard */
#define STRIKE_SAMPLES 44u      /* 1.35 ms: from a note's start to the next one's in the original's writes (21,900 cycles
                                   of its main processor's 16.1 MHz within a chip) */
#define LOAD_SAMPLES  38u       /* 1.17 ms: the same for a sampled voice, whose first page its sound processor copied before */
/* the envelope's steps (8053975 / 144 / 3 a second) a sample, in 1/65536 */
#define ENVELOPE_STEPS ((uint32_t)(65536ull * 8053975u * 1536u / (144u * 3u * 50000000ull)))

#define OPERATORS     4u

/* The synthesizer runs at twice the output's rate (65104 a second, the arcade's 55930), and this filter halves it: 31
   taps, those not here 0 but the middle one, a half; these are the others from the outermost in, the same on both sides,
   in 1/32768 (a sinc under a Kaiser window of beta 4.5). Flat to 13 kHz, 6 dB down at 16.3 kHz and 52 dB down from 19.5
   kHz, which would come back at 13 */
#define HALVING_TAPS  31u
#define HALVING_RING  32u
static const int16_t halving[8] = { -40, 125, -278, 532, -947, 1665, -3211, 10346 };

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
	uint32_t wait;          /* samples until it starts */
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

typedef struct
{
	uint32_t phase;         /* its top 10 bits are the point of the wave */
	uint32_t step;
	uint8_t rates[4];
	uint8_t stage;
	int16_t sustain;
	int16_t level;          /* the envelope */
	uint16_t total_level;   /* in the envelope's steps, the note's attenuation in it */
} fm_operator;

static struct
{
	const uint8_t *patch;   /* NULL: the voice has had none */
	fm_operator operators[OPERATORS];
	int32_t last, before;   /* the first operator's last values, which it feeds back */
	uint8_t sides_and_depth;
	bool on;
	/* a note asked for, which starts in 'wait' samples (0: none); until then the voice goes on with the one before */
	uint32_t wait;
	uint16_t next_pitch;
	uint8_t next_patch;
	uint8_t next_attenuation;
	uint8_t next_sides_and_depth;
} synth[SAMPLER_SYNTH];

static uint32_t strikes_end;    /* samples until the last of the notes asked for has started, sampled ones too */

static const uint8_t *patch_places, *patch_data;
static int32_t halving_ring[2][HALVING_RING];    /* the synthesizer's last values, a side each */
static uint32_t halving_at;
static uint32_t envelope_counter;
static uint32_t envelope_due;    /* envelope steps to take, in 1/65536 */
static uint32_t lfo;

void sampler_power_on(void)
{
	memset(sampled, 0, sizeof sampled);
	memset(synth, 0, sizeof synth);
	memset(halving_ring, 0, sizeof halving_ring);
	halving_at = 0;
	envelope_counter = envelope_due = 0;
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
			strikes_end += LOAD_SAMPLES;
			sampled[voice].wait = strikes_end;
		}
		sampled[voice].sounding = on;
	}
}

void sampler_release(unsigned voice)
{
	sampled[voice].stop = ((sampled[voice].position >> 11) | (RING_VALUES - 1u)) + 1u;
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

void sampler_synth_patches(const uint8_t *places, const uint8_t *data)
{
	patch_places = places;
	patch_data = data;
}

/* where the patch has operator 'number' (0-3) among each four: it has them in the order 1, 3, 2, 4 */
static unsigned slot_of(unsigned number)
{
	static const uint8_t slots[OPERATORS] = { 0, 2, 1, 3 };

	return slots[number];
}

static uint8_t scaled_rate(unsigned rate, unsigned scaling)
{
	return (uint8_t)(!rate ? 0u : (rate + scaling < 63u ? rate + scaling : 63u));
}

/* The operators' steps and their envelopes' rates, which go with the pitch */
static void set_pitch(unsigned voice, uint16_t pitch)
{
	const uint8_t *const patch = synth[voice].patch;
	const unsigned code = key_code_of(pitch);

	if (!patch)
		return;
	for (unsigned number = 0; number < OPERATORS; number++)
	{
		const uint8_t *const settings = patch + slot_of(number);
		fm_operator *const each = &synth[voice].operators[number];
		const unsigned detune = settings[0] >> 4 & 7u, multiple = settings[0] & 15u;
		const unsigned scaling = code >> (settings[4] >> 6 ^ 3u);
		const uint32_t drift = fm_detune_steps[code][detune & 3u];
		const uint32_t half = frequency_of(pitch) >> 1;
		/* (the chip's step, a cycle 2^20 of them, on 17 bits before it is multiplied) */
		const uint32_t step = (((detune & 4u) != 0u ? half - drift : half + drift) & 0x1FFFFu) * (multiple ? 2u * multiple : 1u) >> 1;

		/* its 8053975 / 144 a second at this rate's 2 * 50000000 / 1536, a cycle 2^32 */
		each->step = (uint32_t)((uint64_t)step * 8053975u * 512u / 1171875u);
		each->rates[ATTACK] = scaled_rate((settings[4] & 31u) * 2u, scaling);
		each->rates[DECAY] = scaled_rate((settings[8] & 31u) * 2u, scaling);
		each->rates[SUSTAIN] = scaled_rate((settings[12] & 31u) * 2u, scaling);
		each->rates[RELEASE] = scaled_rate((settings[16] & 15u) * 4u + 2u, scaling);
	}
}

static void set_attenuation(unsigned voice, uint8_t attenuation)
{
	if (!synth[voice].patch)
		return;
	for (unsigned number = 0; number < OPERATORS; number++)
	{
		const uint8_t level = synth[voice].patch[21u + slot_of(number)];

		/* (bit 7: as it is, whatever the note's. The arcade's level is 7 bits: the sum wraps, as the original's writes) */
		synth[voice].operators[number].total_level =
			(uint16_t)((((level & 0x80u) != 0u ? level : level + attenuation) & 0x7Fu) << 3);
	}
}

/* (what a voice is told goes to the note it was asked for last, started or not) */
void sampler_synth_pitch(unsigned voice, uint16_t pitch)
{
	if (synth[voice].wait)
		synth[voice].next_pitch = pitch;
	else
		set_pitch(voice, pitch);
}

void sampler_synth_level(unsigned voice, uint8_t attenuation)
{
	if (synth[voice].wait)
		synth[voice].next_attenuation = attenuation;
	else
		set_attenuation(voice, attenuation);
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
	if (!patch_places)
		return;
	/* (a voice's first note comes up from silence) */
	for (unsigned number = 0; !synth[voice].patch && number < OPERATORS; number++)
		synth[voice].operators[number].level = SILENT;
	synth[voice].patch = patch_data + (patch_places[patch * 2u] | (uint32_t)patch_places[patch * 2u + 1u] << 8);
	set_pitch(voice, pitch);
	set_attenuation(voice, attenuation);
	synth[voice].sides_and_depth = sides_and_depth;
	for (unsigned number = 0; number < OPERATORS; number++)
	{
		const unsigned sustain = synth[voice].patch[16u + slot_of(number)] >> 4;
		fm_operator *const each = &synth[voice].operators[number];

		each->sustain = (int16_t)((sustain | ((sustain + 1u) & 0x10u)) << 5);
		/* (a key already on is not struck again, as the arcade's) */
		if (synth[voice].on)
			continue;
		each->phase = 0;
		each->stage = ATTACK;
		if (each->rates[ATTACK] >= 62u)
			each->level = 0;
	}
	synth[voice].on = true;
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
	for (unsigned number = 0; number < OPERATORS; number++)
		synth[voice].operators[number].stage = RELEASE;
}

/* one step of an operator's envelope */
static void envelope_step(fm_operator *each)
{
	const int level = each->level;

	if (each->stage == ATTACK && level == 0)
		each->stage = DECAY;
	if (each->stage == DECAY && level >= each->sustain)
		each->stage = SUSTAIN;
	const unsigned rate = each->rates[each->stage];
	const unsigned shift = rate >> 2;
	const uint32_t shifted = envelope_counter << shift;
	if (shifted & 0x7FFu)
		return;
	const int increment = (int)(fm_envelope_steps[rate] >> (4u * (shifted >> (shift > 11u ? shift : 11u) & 7u)) & 15u);
	if (each->stage == ATTACK)
	{
		/* (the rates 62 and 63 move only at the key on) */
		if (rate < 62u)
			each->level = (int16_t)(level - (((level + 1) * increment + 15) >> 4));
	}
	else
		each->level = (int16_t)(level + increment < SILENT ? level + increment : SILENT);
}

static void envelope_steps_due(void)
{
	for (envelope_due += ENVELOPE_STEPS; envelope_due >= 0x10000u; envelope_due -= 0x10000u)
	{
		envelope_counter++;
		for (unsigned voice = 0; voice < SAMPLER_SYNTH; voice++)
			for (unsigned number = 0; synth[voice].patch && number < OPERATORS; number++)
				envelope_step(&synth[voice].operators[number]);
	}
}

/* An operator's output: 14 bits, signed */
static int32_t operator_value(const fm_operator *each, int32_t modulation)
{
	const uint32_t point = (each->phase >> 22) + (uint32_t)modulation;
	uint32_t attenuation = (uint32_t)each->level + each->total_level;

	if (each->level > QUIET)
		return 0;
	if (attenuation > SILENT)
		attenuation = SILENT;
	attenuation = fm_sine[((point & 0x100u) != 0u ? ~point : point) & 0xFFu] + (attenuation << 2);
	const int32_t value = (int32_t)(((fm_mantissa[attenuation & 0xFFu] | 0x400u) << 2) >> (attenuation >> 8));
	return (point & 0x200u) != 0u ? -value : value;
}

/* Whether any operator heard of a voice still is */
static bool synth_sounds(unsigned voice)
{
	if (!synth[voice].patch)
		return false;
	for (unsigned number = 0; number < OPERATORS; number++)
		if ((fm_carriers[synth[voice].patch[20] & 7u] >> number & 1u) != 0u && synth[voice].operators[number].level <= QUIET)
			return true;
	return false;
}

/* A voice's next value; 'bend': the vibrato's part of a step, in 1/2^32 */
static int32_t synth_value(unsigned voice, int64_t bend)
{
	const unsigned algorithm = synth[voice].patch[20] & 7u, feedback = synth[voice].patch[20] >> 3 & 7u;
	int32_t values[OPERATORS], mixed = 0;

	for (unsigned number = 0; number < OPERATORS; number++)
	{
		fm_operator *const each = &synth[voice].operators[number];
		int32_t modulation = 0;

		if (number == 0u)
			modulation = feedback ? (synth[voice].last + synth[voice].before) >> (10u - feedback) : 0;
		else
		{
			for (unsigned source = 0; source < number; source++)
				if ((fm_modulators[algorithm][number] >> source & 1u) != 0u)
					modulation += values[source];
			modulation >>= 1;
		}
		values[number] = operator_value(each, modulation);
		if ((fm_carriers[algorithm] >> number & 1u) != 0u)
			mixed += values[number] >> 5;
		each->phase += each->step + (uint32_t)((int64_t)each->step * bend >> 32);
	}
	synth[voice].before = synth[voice].last;
	synth[voice].last = values[0];
	/* 9 bits, then six channels a chip averaged into 16 */
	return (mixed < -256 ? -256 : (mixed > 255 ? 255 : mixed)) * 128 / 6;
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
		if (sampled[voice].wait && --sampled[voice].wait)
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

/* a side's sample out of its last values at twice the rate */
static int32_t halved(const int32_t *ring)
{
	const uint32_t first = halving_at - HALVING_TAPS, last = halving_at - 1u;
	int64_t sum = (int64_t)ring[(first + HALVING_TAPS / 2u) % HALVING_RING] * 16384;

	for (uint32_t tap = 0; tap < 8u; tap++)
		sum += (int64_t)(ring[(first + 2u * tap) % HALVING_RING] + ring[(last - 2u * tap) % HALVING_RING]) * halving[tap];
	return (int32_t)(sum / 32768);
}

static void synth_mix(int32_t out[2])
{
	int32_t mixed[2][2] = { { 0, 0 }, { 0, 0 } };    /* (the sample's two halves, left and right) */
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
	envelope_steps_due();
	for (unsigned voice = 0; voice < SAMPLER_SYNTH; voice++)
	{
		if (!synth_sounds(voice))
			continue;
		const int64_t bend = (int64_t)vibrato_depths[synth[voice].sides_and_depth & 7u] * wave;

		for (unsigned half = 0; half < 2u; half++)
		{
			const int32_t value = synth_value(voice, bend);

			if (synth[voice].sides_and_depth & 0x80u)
				mixed[half][0] += value;
			if (synth[voice].sides_and_depth & 0x40u)
				mixed[half][1] += value;
		}
	}
	for (unsigned half = 0; half < 2u; half++, halving_at++)
		for (int side = 0; side < 2; side++)
			halving_ring[side][halving_at % HALVING_RING] = mixed[half][side];
	for (int side = 0; side < 2; side++)
		out[side] = halved(halving_ring[side]);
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
