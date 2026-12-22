/**
 *    Name:        voices.c
 *    Description: the voices: the sample voices (stopping one) and the synthesizer's FM voices (note off, release with the sustain pedal, volumes, patches, the vibrato)
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Stops a sample voice (sampled_note_off); the voice freed (flags and midi_channel 0), its bit out of
   pcm_channels_on, pcm_voices_used - 1, and the higher allocation_orders lowered (unless its own is 0x10
   or more). */
void stop_pcm_voice(struct voice *voice)
{
	uint8_t own_order = 0, voice_index = 0;
	struct voice *other_order = NULL;

	sampled_note_off(voice_number(voice));
	voice->flags = 0u;
	sound->pcm_channels_on ^= pcm_channel_bits[voice->number];
	voice->midi_channel = 0u;
	sound->pcm_voices_used--;
	if (voice->allocation_order >= 0x10u)
	{
		return;
	}
	other_order = &sound->voices[0];
	own_order = voice->allocation_order;
	for (voice_index = 0u; voice_index < 8u; voice_index++)
	{
		if (own_order < other_order->allocation_order)
		{
			other_order->allocation_order--;
		}
		other_order++;
	}
}

/* Note off for an FM program: the sounding fm_voice on midi_status's channel playing note_code, unless
   held already, is stopped (stop_fm_voice), or held (flags bit 1) while the channel's sustain pedal is
   down. The voices' size, the walk and the channel come back as CC 0x7B/0x80's loop goes on from them
   (the original's bug): after a match that stopped or held a voice, the walk goes on from the channel's
   controls, whose bit 6 that loop clears, with the channel's number as its step; with no match, from the
   walk's low byte replaced by the channel, and 18 bytes a step. */
void fm_note_off(uint16_t *p_voice_size, struct voice_walk *walk, uint8_t *p_channel)
{
	uint8_t channel = 0, flags = 0, voices_left = 0, voice_size = 0;
	struct voice *voice = NULL;

	voice = &sound->voices[8];
	voice_size = 0x12u;
	voices_left = 0xCu;
	channel = sound->midi_status & 0xFu;
	do
	{
		if (channel == voice->midi_channel)
		{
			walk_to_channel(walk, channel);    /* CC 7B/80's walk: its low byte replaced, as the original's HL */
			if (sound->note_code == voice->note)
			{
				flags = voice->flags;
				if (((flags >> 1) & 1u) == 0u)
				{
					if ((flags & 0x7Fu) != 0u)
					{
						voice_size = channel;
						walk_to_controls(walk, channel);    /* the original's: the walk leaves the voices */
						if (sound->channel_controls[voice_size] >> 7 == 0u)
						{
							channel = stop_fm_voice(voice);
							break;
						}
						voice->flags |= 2u;
						break;
					}
				}
			}
		}
		voice++;
		voices_left--;
	} while (voices_left != 0u);
	*p_voice_size = voice_size;
	*p_channel = channel;
}

/* Frees the fm_voice voice (flags, midi_channel and its vibrato state 0) with its note off
   (synth_note_off); hands back its channel's number on its chip. */
uint8_t stop_fm_voice(struct voice *voice)
{
	voice->flags = 0u;
	voice->midi_channel = 0u;
	voice->vibrato_range = 0u;
	voice->vibrato_depth = 0u;
	voice->vibrato_offset = 0u;
	voice->vibrato_block = 0u;
	voice->vibrato_phase = 0u;
	synth_note_off(voice->number);
	return walk_channel_of(voice->number);
}

/* The sustain pedal let go for an fm_voice held at its note off: flags and midi_channel 0 and its note
   off (synth_pedal_off); unlike stop_fm_voice it leaves the vibrato fields as they are. */
void release_held_fm_voice(struct voice *voice)
{
	voice->flags = 0u;
	voice->midi_channel = 0u;
	synth_pedal_off(voice->number);
}

/* CC 0x10 for one sounding FM voice of part : note_level becomes 0x7F less half of the voice's level
   scaled by part's effective_volume (taken halfway to 0xFF); each of the 4 operator levels of its
   instrument's fm_patches entry with bit 7 clear is added to it (synth_level). */
void apply_fm_music_volume(uint8_t number, struct voice *voice, struct midi_part *part)
{
	uint8_t effective_volume = 0, patch = 0, program = 0, volume_curve = 0;
	uint16_t product = 0;
	const struct instrument *instrument = NULL;

	effective_volume = part->effective_volume;
	volume_curve = effective_volume;
	if (effective_volume != 0u)
	{
		volume_curve += (uint8_t)~effective_volume >> 1;
	}
	product = multiply_bytes(volume_curve, voice->level);
	sound->note_level = 0x7Fu - (product >> 9);
	program = part->program;
	instrument = instruments[program];
	patch = instrument->sample_or_fm_patch;
	synth_level(number, patch, sound->note_level);
}

/* CC 7 for one sounding FM voice of part, the same as apply_fm_music_volume does for CC 0x10: from the
   voice's level and part's effective_volume a new note_level, added to the patch's operator levels that
   have bit 7 clear (synth_level). */
void apply_fm_channel_volume(uint8_t number, struct voice *voice, struct midi_part *part)
{
	uint8_t effective_volume = 0, patch = 0, program = 0, volume_curve = 0;
	uint16_t product = 0;
	const struct instrument *instrument = NULL;

	effective_volume = part->effective_volume;
	volume_curve = effective_volume;
	if (effective_volume != 0u)
	{
		volume_curve += (uint8_t)~effective_volume >> 1;
	}
	product = multiply_bytes(volume_curve, voice->level);
	sound->note_level = 0x7Fu - (product >> 9);
	program = part->program;
	instrument = instruments[program];
	patch = instrument->sample_or_fm_patch;
	synth_level(number, patch, sound->note_level);
}

/* One FM voice's software vibrato: vibrato_delay counts down first, then vibrato_wait (from
   vibrato_rate) between moves; each move takes vibrato_offset up by vibrato_rise or down by vibrato_fall
   (vibrato_phase bit 0) around vibrato_center, the note's F-number with pitch_bend, turning at the depth
   (vibrato_range, vibrato_depth), shifting vibrato_block; then the new frequency (synth_retune). */
void step_fm_vibrato(struct voice *voice)
{
	bool fall_block_check = false;
	uint8_t fall_block = 0, fall_limit = 0, rise_block = 0, rise_limit = 0, value = 0;
	uint16_t fnumber = 0, frequency = 0;
	uint8_t fall_limit_bits = 0;
	uint16_t fall_fnumber = 0, fall_floor = 0, rise_fnumber = 0, rise_ceiling = 0;

	if (voice->vibrato_delay != 0u)
	{
		voice->vibrato_delay--;
		return;
	}
	if (voice->vibrato_wait != 0u)
	{
		voice->vibrato_wait--;
		return;
	}
	voice->vibrato_wait = voice->vibrato_rate;
	value = voice->note;
	frequency = sound->pitch_bend;
	fnumber = fm_fnumber(value & 0xFu, frequency);
	sound->vibrato_center = fnumber;
	fnumber += ((value & 0x70u) << 7);
	if ((voice->vibrato_phase & 1u) != 0u)
	{
		frequency = fnumber;
		fnumber = voice->vibrato_offset - voice->vibrato_fall;
		voice->vibrato_offset = fnumber;
		fnumber += frequency;
		if ((voice->vibrato_range & 0x70u) != 0u)
		{
			fall_fnumber = fnumber & 0x7FFu;
			if (fall_fnumber >= 0x269u)
			{
				fnumber += ((voice->vibrato_block & 0xF8u) << 8);
				synth_retune(voice->number, fnumber);
				return;
			}
			frequency = fnumber;
			fnumber = 0x4CFu - sound->vibrato_center;
			voice->vibrato_offset = fnumber;
			fnumber = sound->vibrato_center + voice->vibrato_offset;
			fnumber += (frequency & 0x3800u);
			frequency = fnumber & 0x3800u;
			fall_block = (voice->vibrato_block & 0xF8u) + (frequency >> 8);
			value = 0u - ((voice->vibrato_range & 0x70u) >> 1) + (frequency >> 8);
			fall_limit = value;
			fall_limit_bits = value & 0xF8u;
			value = fall_limit_bits;
			fall_block_check = fall_limit_bits == 0u;
			if (!fall_block_check)
			{
				fall_block_check = (value & 0xC0u) != 0u;
				if (!fall_block_check)
				{
					if (fall_limit < fall_block)
					{
						voice->vibrato_block -= 8u;
						fnumber += ((voice->vibrato_block & 0xF8u) << 8);
						synth_retune(voice->number, fnumber);
						return;
					}
				}
			}
			if (fall_block_check)
			{
				if (fall_block > 8u)
				{
					voice->vibrato_block -= 8u;
					fnumber += ((voice->vibrato_block & 0xF8u) << 8);
					synth_retune(voice->number, fnumber);
					return;
				}
			}
			voice->vibrato_block -= 8u;
		}
		voice->vibrato_range &= 0xFu;
		frequency = fnumber;
		fnumber = sound->vibrato_center - (((voice->vibrato_range & 7u) << 8) | voice->vibrato_depth);
		if (((fnumber >> 8) & 0xC0u) == 0u)
		{
			fall_floor = fnumber;
			fnumber = frequency;
			if (fall_floor < (frequency & 0x7FFu))
			{
				fnumber += ((voice->vibrato_block & 0xF8u) << 8);
				synth_retune(voice->number, fnumber);
				return;
			}
			voice->vibrato_range += voice->vibrato_phase & 0x70u;
			voice->vibrato_phase--;
			fnumber += ((voice->vibrato_block & 0xF8u) << 8);
			synth_retune(voice->number, fnumber);
			return;
		}
		fnumber = frequency;
		if (frequency > 0u)
		{
			voice->vibrato_range += voice->vibrato_phase & 0x70u;
			voice->vibrato_phase--;
		}
	}
	else
	{
		frequency = fnumber;
		fnumber = voice->vibrato_offset + voice->vibrato_rise;
		voice->vibrato_offset = fnumber;
		fnumber += frequency;
		if ((voice->vibrato_range & 0x70u) != 0u)
		{
			rise_fnumber = fnumber & 0x7FFu;
			if (rise_fnumber < 0x4CEu)
			{
				fnumber += ((voice->vibrato_block & 0xF8u) << 8);
				synth_retune(voice->number, fnumber);
				return;
			}
			frequency = fnumber;
			fnumber = 0x269u - sound->vibrato_center;
			voice->vibrato_offset = fnumber;
			fnumber = sound->vibrato_center + voice->vibrato_offset;
			fnumber += (frequency & 0x3800u);
			frequency = fnumber & 0x3800u;
			rise_block = ((voice->vibrato_block & 0xF8u) + (frequency >> 8)) & 0xF8u;
			value = ((voice->vibrato_range & 0x70u) >> 1) + (frequency >> 8) - 8u;
			rise_limit = value;
			if (value >= 0x30u)
			{
				rise_limit = 0x28u;
			}
			if ((rise_limit & 0xC0u) != 0u)
			{
				if (rise_block <= (uint8_t)(rise_limit + 8u))
				{
					voice->vibrato_block += 8u;
					fnumber += ((voice->vibrato_block & 0xF8u) << 8);
					synth_retune(voice->number, fnumber);
					return;
				}
			}
			else
			{
				if (rise_block <= rise_limit)
				{
					voice->vibrato_block += 8u;
					fnumber += ((voice->vibrato_block & 0xF8u) << 8);
					synth_retune(voice->number, fnumber);
					return;
				}
			}
			voice->vibrato_block += 8u;
		}
		voice->vibrato_range &= 0xFu;
		frequency = fnumber;
		fnumber = sound->vibrato_center + (((voice->vibrato_range & 7u) << 8) | voice->vibrato_depth);
		if (((fnumber >> 8) & 0xFu) >= 4u)
		{
			fnumber = (fnumber & 0xFFu) | 0x500u;
		}
		rise_ceiling = fnumber & 0x7FFu;
		fnumber = frequency;
		if (rise_ceiling < (frequency & 0x7FFu))
		{
			voice->vibrato_range += voice->vibrato_phase & 0x70u;
			voice->vibrato_phase++;
		}
	}
	fnumber += ((voice->vibrato_block & 0xF8u) << 8);
	synth_retune(voice->number, fnumber);
}

/* Unused: hands back 0x3AE, read as registers A4/A0 take a frequency: block 0, F-number 0x3AE, a value
   of fm_fnum_tables. */
uint16_t load_fixed_fm_frequency(void)
{
	uint16_t fixed_frequency = 0;

	fixed_frequency = 0x3AEu;
	return fixed_frequency;
}
