/**
 *    Name:        extract_synth.c
 *    Description: the first run's synthesizer samples: the sound program's patches rendered into the bank the game
 *                 plays (game/data.h game_synth), as tools/fm_samples.py renders them for the assets
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Part of the asset extraction, not of the game's sound: integers only, and every byte the same as the tool's (its
 *    format and what the arithmetic means are there). The patch's four operators are the arcade's synthesizer's.
 */
#include "game/extract.h"

#include "game/data.h"
#include "sound/fm_tables.h"

#include <stdlib.h>
#include <string.h>

#define INSTRUMENTS    0x193Bu     /* 37 pointers, then as many records of 5 bytes */
#define PROGRAMS       37u
#define FM_PATCHES     0x242Eu     /* 256 pointers to 25 bytes */
#define OPERATORS      4
#define CHIP_CLOCK     8053975u
#define REFERENCE_CAP  256
#define SILENT         0x3FF

typedef struct
{
	int rates[4];       /* attack, decay, sustain, release */
	int sustain;
	int level;
	int stage;
	uint32_t counter;
} envelope;

typedef struct
{
	envelope env;
	uint32_t multiple;
	int level;
	int drift;
} fm_operator;

/* one of the chip's envelope steps */
static void envelope_step(envelope *e)
{
	e->counter++;
	if (e->stage == 0 && e->level == 0)
		e->stage = 1;
	if (e->stage == 1 && e->level >= e->sustain)
		e->stage = 2;
	const int rate = e->rates[e->stage];
	const int shift = rate >> 2;
	const uint32_t shifted = e->counter << shift;
	if (shifted & 0x7FFu)
		return;
	const int increment = (int)(fm_envelope_steps[rate] >> (4u * (shifted >> (shift > 11 ? shift : 11) & 7u)) & 15u);
	if (e->stage == 0)
	{
		if (rate < 62)
			e->level += (~e->level * increment) >> 4;
	}
	else
		e->level = e->level + increment < SILENT ? e->level + increment : SILENT;
}

static int32_t operator_value(uint32_t point, int attenuation)
{
	if (attenuation > 0x3FF)
		attenuation = 0x3FF;
	const int total = fm_sine[((point & 0x100u) ? ~point : point) & 0xFFu] + attenuation * 4;
	int32_t value = (int32_t)((fm_mantissa[total & 0xFF] | 0x400u) << 2);
	value = total >= 0 ? value >> (total >> 8) : value * (1 << -(total >> 8));
	return (point & 0x200u) ? -value : value;
}

/* the key code of a note of 'hertz': its block and the top bits of its frequency number */
static unsigned key_code_of(uint32_t hertz)
{
	uint64_t number = ((uint64_t)hertz << 21) / (CHIP_CLOCK / 144u);
	unsigned block = 0;

	while (number > 0x7FFu)
	{
		number >>= 1;
		block++;
	}
	return block << 2 | (unsigned)(number >> 10 & 1u) << 1 | (0xFE80u >> (number >> 7 & 15u) & 1u);
}

/* The sample of a zone into 'data' (at most 'room' bytes): its length, or 0 when it does not fit or there is no
   memory; 'gain' and the voice's envelope (7 bytes) */
static uint32_t render(const uint8_t *patch, const synth_design *design, uint8_t *data, uint32_t room, uint16_t *gain,
	uint8_t voice[7])
{
	static const int slots[OPERATORS] = { 0, 2, 1, 3 };
	const uint32_t chip_samples = design->chip_samples;
	const uint32_t period = 1u << design->period_log;
	const unsigned algorithm = patch[20] & 7u;
	const unsigned feedback = patch[20] >> 3 & 7u;
	const unsigned carriers = fm_carriers[algorithm];
	const unsigned code = key_code_of(CHIP_CLOCK / (144u * chip_samples));
	fm_operator operators[OPERATORS];
	int main_carrier = 3;

	for (int number = 0; number < OPERATORS; number++)
	{
		const int slot = slots[number];
		fm_operator *const each = &operators[number];
		const int scaling = (int)(code >> ((patch[4 + slot] >> 6) ^ 3));
		const int rates[4] = { (patch[4 + slot] & 31) * 2, (patch[8 + slot] & 31) * 2, (patch[12 + slot] & 31) * 2,
			(patch[16 + slot] & 15) * 4 + 2 };
		const int sustain = patch[16 + slot] >> 4;
		const unsigned detune = patch[slot] >> 4 & 7u;

		for (int stage = 0; stage < 4; stage++)
			each->env.rates[stage] = !rates[stage] ? 0 : (rates[stage] + scaling < 63 ? rates[stage] + scaling : 63);
		each->env.sustain = (sustain | ((sustain + 1) & 0x10)) << 5;
		each->env.level = each->env.rates[0] >= 62 ? 0 : SILENT;
		each->env.stage = 0;
		each->env.counter = 0;
		each->multiple = (patch[slot] & 15u) ? (patch[slot] & 15u) * 2u : 1u;
		each->level = (patch[21 + slot] & 0x7F) << 3;
		each->drift = fm_detune_steps[code][detune & 3u] * (int)each->multiple * ((detune & 4u) ? -1 : 1);
	}
	for (int number = 0; number < OPERATORS; number++)
		if ((carriers >> number & 1u) && operators[number].level < operators[main_carrier].level)
			main_carrier = number;
	const int slot = slots[main_carrier];
	voice[0] = patch[21 + slot] & 0x7Fu;
	voice[1] = patch[4 + slot] & 31u;
	voice[2] = patch[8 + slot] & 31u;
	voice[3] = patch[16 + slot] >> 4;
	voice[4] = patch[12 + slot] & 31u;
	voice[5] = patch[16 + slot] & 15u;
	voice[6] = patch[4 + slot] >> 6;

	const int base = operators[main_carrier].level;
	for (int number = 0; number < OPERATORS; number++)
		if (carriers >> number & 1u)
			operators[number].level -= base;

	const uint32_t cycle = 2u * chip_samples;
	const uint32_t held = (design->hold + cycle - 1u) / cycle * cycle;
	const uint32_t count = held + 3u * cycle + 1u;
	const uint32_t start = held / chip_samples * period;
	const uint32_t length = start + 2u * period;
	int32_t *const values = length <= room ? malloc(count * sizeof(*values)) : NULL;
	int32_t *const taken = values ? malloc(length * sizeof(*taken)) : NULL;
	if (!taken)
	{
		free(values);
		return 0;
	}
	int32_t last = 0, before = 0, outputs[OPERATORS] = { 0, 0, 0, 0 };
	int reference = 0;

	for (uint32_t time = 0; time < count; time++)
	{
		if (time < held && time % 3u == 2u)
		{
			for (int number = 0; number < OPERATORS; number++)
				envelope_step(&operators[number].env);
			reference = operators[main_carrier].env.level < REFERENCE_CAP ? operators[main_carrier].env.level
				: REFERENCE_CAP;
		}
		int32_t mixed = 0;
		for (int number = 0; number < OPERATORS; number++)
		{
			const fm_operator *const each = &operators[number];
			int32_t modulation = 0;

			if (number == 0)
				modulation = feedback ? (last + before) >> (10u - feedback) : 0;
			else
			{
				for (int source = 0; source < number; source++)
					if (fm_modulators[algorithm][number] >> source & 1u)
						modulation += outputs[source];
				modulation >>= 1;
			}
			const int64_t phase = (int64_t)each->multiple * 512 * time / chip_samples
				+ (((int64_t)each->drift * (time < held ? time : held)) >> 11);
			const uint32_t point = (uint32_t)(phase + modulation) & 0x3FFu;
			int32_t value;

			if (carriers >> number & 1u)
			{
				value = operator_value(point, each->env.level + each->level - reference);
				mixed += value >> 5;
			}
			else
				value = operator_value(point, each->env.level + each->level);
			outputs[number] = value < -8192 ? -8192 : (value > 8191 ? 8191 : value);
		}
		before = last;
		last = outputs[0];
		values[time] = mixed;
	}

	int32_t peak = 1;
	for (uint32_t index = 0; index < length; index++)
	{
		uint64_t at = (uint64_t)index * chip_samples;
		if (index >= start)
			at += (uint64_t)cycle * period;
		const uint32_t whole = (uint32_t)(at >> design->period_log);
		const int32_t part = (int32_t)(at & (period - 1u));

		taken[index] = (values[whole] * ((int32_t)period - part) + values[whole + 1u] * part) >> design->period_log;
		if (abs(taken[index]) > peak)
			peak = abs(taken[index]);
	}
	for (uint32_t index = 0; index < length; index++)
		data[index] = (uint8_t)(taken[index] * 127 / peak);
	*gain = (uint16_t)((peak * 256 + 63) / 127);
	free(taken);
	free(values);
	return length;
}

static void put_bytes(uint8_t *at, uint32_t value, int bytes)
{
	for (int index = 0; index < bytes; index++)
		at[index] = (uint8_t)(value >> (8 * index));
}

/* The bank from the sound program's ROM into game_synth: false when it does not fit or there is no memory */
bool synth_render(const uint8_t *sound)
{
	uint8_t named[256] = { 0 };
	uint32_t end = 256u * 4u;

	for (uint32_t program = 0; program < PROGRAMS; program++)
	{
		const uint32_t record = sound[INSTRUMENTS + 2u * program] | (uint32_t)sound[INSTRUMENTS + 2u * program + 1u] << 8;
		if (sound[record] & 2u)
			named[sound[record + 1u]] = 1u;
	}
	memset(game_synth, 0, GAME_SYNTH_SIZE);
	for (uint32_t first = 0; first < synth_design_count; )
	{
		const unsigned number = synth_designs[first].patch;
		uint32_t zones = 1;

		while (first + zones < synth_design_count && synth_designs[first + zones].patch == number)
			zones++;
		if (named[number])
		{
			const uint32_t pointer = sound[FM_PATCHES + 2u * number] | (uint32_t)sound[FM_PATCHES + 2u * number + 1u] << 8;
			uint8_t *const record = game_synth + end;

			if (end + 8u + 16u * zones > GAME_SYNTH_SIZE)
				return false;
			put_bytes(game_synth + number * 4u, end, 4);
			end += 8u + 16u * zones;
			record[7] = (uint8_t)zones;
			for (uint32_t zone = 0; zone < zones; zone++)
			{
				const synth_design *const design = &synth_designs[first + zone];
				uint8_t *const entry = record + 8u + 16u * zone;
				uint16_t gain = 0;
				const uint32_t length = render(sound + pointer, design, game_synth + end, GAME_SYNTH_SIZE - end, &gain,
					record);

				if (!length)
					return false;
				put_bytes(entry, design->highest, 4);
				put_bytes(entry + 4, gain, 2);
				entry[6] = design->period_log;
				put_bytes(entry + 8, end, 4);
				put_bytes(entry + 12, length, 4);
				end += length;
			}
		}
		first += zones;
	}
	return true;
}
