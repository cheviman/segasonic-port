/**
 *    Name:        midi.c
 *    Description: the MIDI messages of the queue for each part on their channel: note on and off, pitch bend, control and program changes, picking a sample voice, retuning, FM modulation
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* Takes one message off the MIDI queue when midi_queue_count is not 0: its status byte, or under running
   status midi_status again, then play_midi_message for each of the 13 parts that is on and listens to
   its channel, each reading from the same place; then skip_midi_data moves past it. */
void handle_midi_message(void)
{
	uint8_t status = 0, part_index = 0, status_copy = 0, message_start = 0, channel = 0;
	struct midi_part *part = NULL;

	if (sound->midi_queue_count == 0u)
	{
		return;
	}
	sound->midi_queue_count--;
	read_midi_byte(&status_copy, &status);
	if (status >> 7 == 0u)
	{
		status = sound->midi_status;
	}
	else
	{
		sound->midi_status = status;
	}
	channel = (status & 0xFu);
	message_start = sound->midi_queue_read;
	part = &sound->midi_parts[0];
	for (part_index = 0u; part_index < 0xDu; part_index++)
	{
		if (part->flags >> 7)
		{
			if (channel == part->midi_channel)
			{
				play_midi_message(status_copy, part);
				sound->midi_queue_read = message_start;
			}
		}
		part++;
	}
	skip_midi_data(status_copy);
}

/* Moves midi_queue_read to the last byte of the message that starts with first_byte: one data byte for
   0xC0 and 0xD0 (program change, channel pressure), two for the others, after the status byte when
   first_byte is one. */
void skip_midi_data(uint8_t first_byte)
{
	uint8_t command = 0;

	if ((first_byte >> 7) != 0u)
	{
		command = first_byte & 0xF0u;
		sound->midi_queue_read++;
	}
	else
	{
		command = sound->midi_status & 0xF0u;
	}
	if (command == 0xC0u)
	{
		return;
	}
	if (command == 0xD0u)
	{
		return;
	}
	sound->midi_queue_read++;
}

/* One MIDI message for part, by midi_status's high nibble: note on and off (FM voices, or sample voices
   for sample instruments and drum kits), pitch bend (retune_voice), control change (1, 7, 0x10, 0x11,
   0x20, 0x40, 0x50, 0x51, 0x7B, 0x80) or program change; 0xA0 and 0xD0 only skip their data. The sample
   loops of CC 0x7B and CC 0x50 0x7E never leave the first voice. */
void play_midi_message(uint8_t message_byte, struct midi_part *part)
{
	uint8_t bend = 0, bend_high = 0, bend_sign = 0, bend_steps = 0, channel = 0, control_value = 0, controller = 0, controls = 0, depth = 0, effective_volume = 0, event = 0, first_data_byte = 0, fm_detune = 0, unused_byte = 0, level = 0, note = 0, note_number = 0, note_to_mark = 0, program = 0, rounded_volume = 0, sample = 0, scale = 0, velocity = 0, vibrato_preset = 0, walked_voice = 0, voices_left = 0, voices_or_bytes_left = 0, voices_unchecked = 0, volume = 0, volume_curve = 0, volume_scale = 0, voice_index = 0, voice_turn = 0, part_index = 0, channel_index = 0, channel_number = 0, part_number = 0, velocity_byte = 0, data_byte = 0, unused_copy = 0, sign_bit = 0;
	uint16_t controls_entry = 0, fnum = 0, level_product_word = 0, level_product = 0, scaled_part_volume = 0, voice_field = 0, voice_size = 0;
	const struct drum_note *kit_note = NULL;
	struct voice *free_fm_voice = NULL, *new_voice = NULL, *new_voice_field = NULL, *preset_target = NULL, *vibrato_voice_at = NULL;
	const struct instrument *instrument = NULL;
	struct midi_part *each_part = NULL;
	const uint8_t *setup_data = NULL;
	struct voice *channel_voice = NULL, *marked_voice = NULL, *music_voice = NULL, *voice = NULL;
	const struct vibrato_preset *preset_link = NULL;
	uint16_t detuned_bend = 0;
	uint8_t old_voices_to_end = 0, negated_bend = 0, negated_steps = 0, doubled_volume = 0, doubled_music_volume = 0;

	first_data_byte = message_byte;
	event = sound->midi_status & 0xF0u;
	if (event == 0x90u)
	{
		if (first_data_byte >> 7)
		{
			read_midi_byte(&data_byte, &unused_byte);
			first_data_byte = data_byte;
		}
		note_number = first_data_byte;
		sound->note_code = note_codes[(uint8_t)(part->transpose + first_data_byte)];
		read_midi_byte(&velocity_byte, &velocity);
		if (velocity == 0u)
		{
			note_off(part);
			return;
		}
		sound->note_level = velocity_levels[velocity];
		program = part->program;
		if (program >= 0xF0u)
		{
			program += 0x10u;
			kit_note = drum_kits[program];
			kit_note += note_number;
			sound->kit_pitch = kit_note->pitch_low | (kit_note->pitch_high << 8);
			sound->note_pan = kit_note->pan;
			sample = kit_note->sample;
			sound->sample_or_patch = sample;
			if (sample == 0xFFu)
			{
				return;
			}
			allocate_sample_voice(velocity_byte, part);
			return;
		}
		instrument = instruments[program];
		if (((instrument->flags >> 1) & 1u) != 0u)
		{
			sound->sample_or_patch = instrument->sample_or_fm_patch;
			free_fm_voice = sound->next_fm_voice;
			voices_left = sound->fm_voices_to_end;
			voices_unchecked = 0xCu;
			while (free_fm_voice->flags != 0u)
			{
				voices_unchecked--;
				free_fm_voice++;
				voices_left--;
				if (voices_left == 0u)
				{
					if (voices_unchecked == 0u)
					{
						return;
					}
					free_fm_voice = &sound->voices[8];
					voices_left = voices_unchecked;
					while (free_fm_voice->flags != 0u)
					{
						free_fm_voice++;
						voices_left--;
						if (voices_left == 0u)
						{
							return;
						}
					}
					break;
				}
			}
			sound->new_fm_voice = free_fm_voice;
			vibrato_preset = sound->channel_vibrato_presets[sound->midi_status & 0xFu];
			if (vibrato_preset != 0u)
			{
				preset_link = vibrato_presets[vibrato_preset];
				preset_target = sound->new_fm_voice;
				preset_target->vibrato_delay = preset_link->delay;
				preset_target->vibrato_wait = preset_link->wait;
				preset_target->vibrato_range = preset_link->range;
				preset_target->vibrato_depth = preset_link->depth;
				preset_target->vibrato_rise = preset_link->rise;
				preset_target->vibrato_fall = preset_link->fall;
				preset_target->vibrato_phase = preset_link->phase;
				new_voice = sound->new_fm_voice;
				new_voice->vibrato_phase += new_voice->vibrato_range & 0xF0u;
				new_voice->vibrato_rate = new_voice->vibrato_wait;
			}
			old_voices_to_end = sound->fm_voices_to_end;
			sound->fm_voices_to_end = old_voices_to_end - 1u;
			if (old_voices_to_end != 1u)
			{
				sound->next_fm_voice += 1;
			}
			else
			{
				sound->fm_voices_to_end = 0xCu;
				sound->next_fm_voice = &sound->voices[8];
			}
			new_voice_field = sound->new_fm_voice;
			new_voice_field->flags = 0x40u;
			note = sound->note_code;
			new_voice_field->note = note;
			channel = sound->midi_status & 0xFu;
			new_voice_field->midi_channel = channel;
			level = (sound->note_level >> 3) - 0x20u;
			new_voice_field->level = level;
			effective_volume = part->effective_volume;
			volume_curve = effective_volume;
			if (effective_volume != 0u)
			{
				volume_curve += (uint8_t)~effective_volume >> 1;
			}
			level_product = multiply_bytes(volume_curve, level);
			sound->note_level = 0x7Fu - (level_product >> 9);
			sound->fm_pan_modulation = (sound->channel_controls[channel] & 7u) | 0xC0u;
			fm_detune = part->fm_detune;
			detuned_bend = sound->channel_pitch_bends[channel] + (uint16_t)(int8_t)fm_detune;
			fnum = fm_fnumber(note & 0xFu, detuned_bend);
			fnum += ((note & 0x70u) << 7);
			synth_note_on(new_voice_field->number, fnum, sound->sample_or_patch, sound->note_level, sound->fm_pan_modulation);
			return;
		}
		sound->sample_or_patch = instrument->sample_or_fm_patch;
		sound->note_pan = instrument->pan;
		sound->sample_detune = instrument->detune;
		allocate_sample_voice(velocity_byte, part);
		return;
	}
	if (event == 0x80u)
	{
		if (first_data_byte >> 7)
		{
			read_midi_byte(&data_byte, &unused_byte);
			first_data_byte = data_byte;
		}
		sound->note_code = note_codes[(uint8_t)(part->transpose + first_data_byte)];
		sound->midi_queue_read++;
		note_off(part);
		return;
	}
	if (event == 0xE0u)
	{
		if (first_data_byte >> 7)
		{
			read_midi_byte(&data_byte, &unused_byte);
			first_data_byte = data_byte;
		}
		read_midi_byte(&unused_copy, &bend_high);
		bend_sign = bend_high >> 1;
		bend = first_data_byte;
		if (bend_high & 1u)
		{
			bend |= 0x80u;
		}
		sign_bit = bend_sign & 1u;
		bend_sign = bend_sign >> 1;
		bend = (bend >> 5) | ((sign_bit & 1u) << 3) | (bend_sign << 4);
		bend_sign = bend_sign >> 4;
		if ((bend_sign & 1u) == 0u)
		{
			negated_bend = ~bend + 1u;
			bend = negated_bend;
			if (negated_bend == 0u)
			{
				bend--;
			}
		}
		bend_steps = pitch_bend_steps[bend];
		sign_bit = bend_sign & 1u;
		bend_sign = bend_sign >> 1;
		if (sign_bit == 0u)
		{
			bend_sign--;
			negated_steps = ~bend_steps + 1u;
			bend_steps = negated_steps;
			if (negated_steps == 0u)
			{
				bend_steps--;
			}
		}
		sound->pitch_bend = bend_steps | (bend_sign << 8);
		sound->channel_pitch_bends[sound->midi_status & 0xFu] = (uint16_t)(bend_steps | bend_sign << 8);
		voice = &sound->voices[0];
		voices_left = 0x14u;
		channel = sound->midi_status & 0xFu;
		do
		{
			/* A sample voice's retune whose shifts count an octave hands the count back as 0 (retune_voice), and the
			   original walks on for 255 voices more: past the 20th nothing sounds */
			if (voice == &sound->voices[20])
			{
				break;
			}
			if (channel == voice->midi_channel)
			{
				if ((voice->flags & 0x7Fu) != 0u)
				{
					voices_left = retune_voice(voices_left, part, voice);
				}
			}
			voice++;
			voices_left--;
		} while (voices_left != 0u);
		return;
	}
	if (event == 0xB0u)
	{
		if (first_data_byte >> 7)
		{
			read_midi_byte(&data_byte, &unused_byte);
			first_data_byte = data_byte;
		}
		read_midi_byte(&data_byte, &unused_byte);
		control_value = data_byte;
		controller = first_data_byte;
		if (controller == 1u)
		{
			depth = (control_value >> 4) & 7u;
			sound->fm_pan_modulation = depth;
			controls = sound->channel_controls[sound->midi_status & 0xFu];
			if ((controls & 0x7Fu) == depth)
			{
				return;
			}
			sound->channel_controls[sound->midi_status & 0xFu] = (controls & 0x80u) | depth;
			struct voice_walk walk = { 3u, 0u };    /* the first voice's midi_channel byte; see update_fm_modulation */
			channel = sound->midi_status & 0xFu;
			for (voice_index = 0u; voice_index < 0x14u; voice_index++)
			{
				if (channel == walk_read(&walk, 0u))
				{
					walk.at -= 3u;    /* the record's flags */
					if ((walk_read(&walk, 0u) & 0x7Fu) != 0u)
					{
						walk.at += update_fm_modulation(walk_read(&walk, 1u));    /* its code byte */
					}
					walk.at += 3u;
				}
				walk.at += VOICE_IMAGE_BYTES;
			}
			return;
		}
		if (controller == 7u)
		{
			doubled_volume = control_value * 2u;
			volume = doubled_volume;
			if (doubled_volume != 0u)
			{
				volume++;
			}
			part->volume = volume;
			volume_scale = 0xFFu;
			if ((part->flags & 1u) == 0u)
			{
				volume_scale = sound->music_volume;
			}
			scale = volume_scale;
			scaled_part_volume = multiply_bytes(scale, volume);
			rounded_volume = scaled_part_volume >> 8;
			if (rounded_volume != 0u)
			{
				rounded_volume++;
			}
			part->effective_volume = rounded_volume;
			channel_voice = &sound->voices[0];
			for (voice_turn = 0u; voice_turn < 0x14u; voice_turn++)
			{
				if ((channel_voice->flags >> 6) & 1u)
				{
					if ((sound->midi_status & 0xFu) == channel_voice->midi_channel)
					{
						walked_voice = channel_voice->number;
						if (walked_voice < 8u)
						{
							sampled_voice(voice_number(channel_voice));
							scale = part->effective_volume;
							level_product_word = multiply_bytes(scale, channel_voice->level);
							sampled_level(voice_number(channel_voice), level_product_word >> 8);
						}
						else
						{
							apply_fm_channel_volume(walked_voice, channel_voice, part);
						}
					}
				}
				channel_voice++;
			}
			return;
		}
		if (controller == 0x10u)
		{
			doubled_music_volume = control_value * 2u;
			volume = doubled_music_volume;
			if (doubled_music_volume != 0u)
			{
				volume++;
			}
			sound->music_volume = volume;
			each_part = &sound->midi_parts[0];
			for (part_index = 0u; part_index < 8u; part_index++)
			{
				volume_scale = 0xFFu;
				if ((each_part->flags & 1u) == 0u)
				{
					volume_scale = sound->music_volume;
				}
				scale = volume_scale;
				scaled_part_volume = multiply_bytes(scale, each_part->volume);
				rounded_volume = scaled_part_volume >> 8;
				if (rounded_volume != 0u)
				{
					rounded_volume++;
				}
				each_part->effective_volume = rounded_volume;
				music_voice = &sound->voices[0];
				for (voices_left = 0u; voices_left < 0x14u; voices_left++)
				{
					if (each_part->midi_channel == music_voice->midi_channel)
					{
						if ((music_voice->flags >> 6) & 1u)
						{
							walked_voice = music_voice->number;
							if (walked_voice < 8u)
							{
								sampled_voice(voice_number(music_voice));
								scale = each_part->effective_volume;
								level_product_word = multiply_bytes(scale, music_voice->level);
								sampled_level(voice_number(music_voice), level_product_word >> 8);
							}
							else
							{
								apply_fm_music_volume(walked_voice, music_voice, each_part);
							}
						}
					}
					music_voice++;
				}
				each_part++;
			}
			return;
		}
		if (controller == 0x40u)
		{
			if (control_value >= 0x40u)
			{
				sound->channel_controls[sound->midi_status & 0xFu] |= 0x80u;
				return;
			}
			voice = &sound->voices[0];
			channel = sound->midi_status & 0xFu;
			for (voices_left = 0u; voices_left < 0x14u; voices_left++)
			{
				if (channel == voice->midi_channel)
				{
					if ((voice->flags >> 1) & 1u)
					{
						if (voice->number < 8u)
						{
							stop_pcm_voice(voice);
						}
						else
						{
							release_held_fm_voice(voice);
						}
					}
				}
				voice++;
			}
			sound->channel_controls[sound->midi_status & 0xFu] &= 0x7Fu;
			return;
		}
		if (controller == 0x7Bu)
		{
			control_value = sound->midi_status & 0xFu;
			voice = &sound->voices[0];
			for (voices_left = 0u; voices_left < 8u; voices_left++)
			{
				if ((voice->flags >> 6) & 1u)
				{
					if (control_value == voice->midi_channel)
					{
						stop_pcm_voice(voice);
					}
				}
			}
		}
		else
		{
			if (controller == 0x50u)
			{
				if (control_value == 0x7Eu)
				{
					voice = &sound->voices[0];
					for (voices_left = 0u; voices_left < 8u; voices_left++)
					{
						if ((voice->flags >> 6) & 1u)
						{
							if (((voice->flags >> 4) & 1u) == 0u)
							{
								stop_pcm_voice(voice);
							}
							else
							{
								if (voice->midi_channel == 0xFu)
								{
									stop_pcm_voice(voice);
								}
							}
						}
					}
				}
				else
				{
					voice = &sound->voices[0];
					for (voices_left = 0u; voices_left < 8u; voices_left++)
					{
						if ((voice->flags >> 6) & 1u)
						{
							stop_pcm_voice(voice);
						}
						voice++;
					}
				}
				voice = &sound->voices[8];
				for (voices_left = 0u; voices_left < 0xCu; voices_left++)
				{
					if ((voice->flags >> 6) & 1u)
					{
						stop_fm_voice(voice);
					}
					voice++;
				}
				controls_entry = 0u;
				for (channel_index = 0u; channel_index < 0x10u; channel_index++)
				{
					sound->channel_controls[controls_entry] = 0u;
					controls_entry++;
				}
				voice_field = 0u;    /* the byte of the bends */
				for (channel_number = 0u; channel_number < 0x10u; channel_number++)
				{
					/* 16 bytes, the first 8 bends: whole ones, nothing reads them between the two */
					sound->channel_pitch_bends[voice_field / 2u] = 0u;
					voice_field++;
				}
				return;
			}
			if (controller == 0x20u)
			{
				setup_data = part_templates[control_value];
				copy_from_data(&sound->midi_parts[0], setup_data, 0x48u);
				each_part = &sound->midi_parts[0];
				for (part_number = 0u; part_number < 8u; part_number++)
				{
					volume_scale = 0xFFu;
					if ((each_part->flags & 1u) == 0u)
					{
						volume_scale = sound->music_volume;
					}
					scale = volume_scale;
					level_product_word = multiply_bytes(scale, each_part->volume);
					rounded_volume = level_product_word >> 8;
					if (rounded_volume != 0u)
					{
						rounded_volume++;
					}
					each_part->effective_volume = rounded_volume;
					each_part++;
				}
				return;
			}
			if (controller == 0x51u)
			{
				note_to_mark = note_codes[control_value];
				marked_voice = &sound->voices[0];
				for (voices_left = 0u; voices_left < 8u; voices_left++)
				{
					if ((marked_voice->flags >> 6) & 1u)
					{
						if (note_to_mark == marked_voice->note)
						{
							if ((sound->midi_status & 0xFu) == marked_voice->midi_channel)
							{
								marked_voice->flags |= 1u;
							}
						}
					}
					marked_voice++;
				}
				return;
			}
			if (controller == 0x11u)
			{
				if (control_value == 0u)
				{
					control_value = 0u;
					channel = sound->midi_status & 0xFu;
					sound->channel_vibrato_presets[channel] = 0u;
					voices_left = 0xCu;
					vibrato_voice_at = &sound->voices[8];
					while (channel != vibrato_voice_at->midi_channel)
					{
						vibrato_voice_at++;
						voices_left--;
						if (voices_left == 0u)
						{
							return;
						}
					}
					vibrato_voice_at->level = control_value;
					vibrato_voice_at->vibrato_delay = control_value;
					vibrato_voice_at->vibrato_wait = control_value;
					vibrato_voice_at->vibrato_range = control_value;
					vibrato_voice_at++;    /* 4 + 6 + 8 bytes: one voice */
				}
				else
				{
					sound->channel_vibrato_presets[sound->midi_status & 0xFu] = control_value;
					voices_or_bytes_left = 0xCu;
					vibrato_voice_at = &sound->voices[8];
					while ((vibrato_voice_at->flags & 0x40u) == 0u)
					{
						vibrato_voice_at++;
						voices_or_bytes_left--;
						if (voices_or_bytes_left == 0u)
						{
							return;
						}
					}
				}
				while (vibrato_voice_at != &sound->voices[20])
				{
					/* Controller 0x11 with value 0 counts 6 bytes down in the voices' counter and leaves it 0: the original walks on
					   for 255 voices from the one after the channel's first, past the 20th too: nothing past it sounds */
					if ((sound->midi_status & 0xFu) == vibrato_voice_at->midi_channel)
					{
						preset_link = vibrato_presets[control_value];
						vibrato_voice_at->vibrato_delay = preset_link->delay;
						vibrato_voice_at->vibrato_wait = preset_link->wait;
						vibrato_voice_at->vibrato_range = preset_link->range;
						vibrato_voice_at->vibrato_depth = preset_link->depth;
						vibrato_voice_at->vibrato_rise = preset_link->rise;
						vibrato_voice_at->vibrato_fall = preset_link->fall;
						vibrato_voice_at->vibrato_phase = preset_link->phase;
						vibrato_voice_at->vibrato_rate = vibrato_voice_at->vibrato_wait;
						vibrato_voice_at->vibrato_phase = (vibrato_voice_at->vibrato_phase & 1u) + vibrato_voice_at->vibrato_range;
					}
					do
					{
						vibrato_voice_at++;
						voices_or_bytes_left--;
						if (voices_or_bytes_left == 0u)
						{
							return;
						}
						if (vibrato_voice_at == &sound->voices[20])
						{
							return;
						}
						} while ((vibrato_voice_at->flags & 0x40u) == 0u);
				}
				return;
			}
			if (controller != 0x80u)
			{
				return;
			}
		}
		channel = sound->midi_status & 0xFu;
		struct voice_walk walk = { 8u * VOICE_IMAGE_BYTES, 0u };    /* the first FM voice */
		voice_size = 0x12u;
		for (voices_left = 0u; voices_left < 0xCu; voices_left++)
		{
			if ((walk_read(&walk, 0u) >> 6) & 1u)
			{
				walk.at += 3u;
				if (channel != walk_read(&walk, 0u))
				{
					walk.at -= 3u;
				}
				else
				{
					walk.at -= 3u;
					fm_note_off(&voice_size, &walk, &channel);
					walk_write(&walk, walk_read(&walk, 0u) & 0xBFu);    /* sounding no more */
				}
			}
			walk.at += voice_size;
		}
		clear_channel(control_value);    /* on CC 80 the value, past the 16 channels: the original's */
		return;
	}
	if (event == 0xC0u)
	{
		if (first_data_byte >> 7)
		{
			read_midi_byte(&data_byte, &unused_byte);
			first_data_byte = data_byte;
		}
		part->program = first_data_byte;
		return;
	}
	if (event != 0xD0u)
	{
		if (event != 0xA0u)
		{
			return;
		}
	}
	skip_midi_data(message_byte);
}

/* Unused: a drum note on that, for MIDI note 0x2C (its note), walks the 8 sample voices for one whose
   note is 0xCA but changes nothing whichever it finds; then, as for every other note,
   allocate_sample_voice. */
void scan_drum_note_voices(uint8_t note, uint8_t velocity, struct midi_part *part)
{
	uint8_t voice_index = 0;
	struct voice *voice_field = NULL;

	if (note != 0x2Cu)
	{
		allocate_sample_voice(velocity, part);
		return;
	}
	voice_field = &sound->voices[0];
	for (voice_index = 0u; voice_index < 8u; voice_index++)
	{
		voice_field++;
	}
	allocate_sample_voice(velocity, part);
}

/* A sample note on for part: takes a free sample_voice, or keys off and takes the one with the lowest
   allocation_order (every order drops by 1; drum notes off channel 15 get orders from 0xF0, stolen
   last); takes its voice, loads the sample and gives it the pitch (pcm_pitch_tables, bend, detune and
   octave, or kit_pitch), the level and the pan; then its note on (the sampled_ events). */
void allocate_sample_voice(uint8_t velocity, struct midi_part *part)
{
	uint8_t channel = 0, count_or_channel = 0, detune = 0, lowest_order = 0, note = 0, octave = 0, order = 0, scale = 0, velocity_then_steal_low = 0;
	uint16_t level_product = 0, pitch = 0;
	struct voice *free_voice = NULL, *new_voice = NULL, *order_entry = NULL;
	uint16_t detuned_bend = 0;
	uint8_t octave_bits = 0;

	velocity_then_steal_low = velocity;
	free_voice = &sound->voices[0];
	count_or_channel = 8u;
	lowest_order = 0u;
	for (;;)
	{
		if (lowest_order == free_voice->flags)
		{
			new_voice = free_voice;
			break;
		}
		free_voice++;
		count_or_channel--;
		if (count_or_channel == 0u)
		{
			order_entry = &sound->voices[0];
			lowest_order--;
			for (count_or_channel = 0u; count_or_channel < 8u; count_or_channel++)
			{
				if (order_entry->allocation_order <= lowest_order)
				{
					lowest_order = order_entry->allocation_order;
					velocity_then_steal_low = voice_number(order_entry);
				}
				order_entry++;
			}
			new_voice = &sound->voices[velocity_then_steal_low];    /* one is always found: no order is past 0xFF */
			sound->voices[0].allocation_order--;
			sound->voices[1].allocation_order--;
			sound->voices[2].allocation_order--;
			sound->voices[3].allocation_order--;
			sound->voices[4].allocation_order--;
			sound->voices[5].allocation_order--;
			sound->voices[6].allocation_order--;
			sound->voices[7].allocation_order--;
			sound->pcm_voices_used = 7u;
			sound->pcm_channels_on ^= pcm_channel_bits[new_voice->number];
			sampled_cut(voice_number(new_voice), sound->pcm_channels_on);
			break;
		}
	}
	if (part->program < 0xF0u)
	{
		sound->pcm_note_channel = new_voice->number;
		sampled_prepare(voice_number(new_voice));
		note = sound->note_code;
		new_voice->note = note;
		channel = sound->midi_status & 0xFu;
		new_voice->midi_channel = channel;
		count_or_channel = channel;
		new_voice->level = sound->note_level;
		order = sound->pcm_voices_used;
		new_voice->allocation_order = order;
		sound->pcm_voices_used = order + 1u;
		sampled_load(voice_number(new_voice), sound->sample_or_patch, sound->pcm_channels_on);
		new_voice->flags = 0x40u;
		detune = sound->sample_detune;
		detuned_bend = sound->channel_pitch_bends[count_or_channel] + (uint16_t)(int8_t)detune;
		pitch = pcm_pitch_step(note & 0xFu, detuned_bend);
		octave_bits = note & 0xF0u;
		octave = octave_bits;
		if (octave_bits != 0u)
		{
			octave = (octave >> 4) | (octave << 4);
			if (octave < 8u)
			{
				count_or_channel = octave;
				do
				{
					pitch = pitch << 1;
					count_or_channel--;
				} while (count_or_channel != 0u);
			}
			else
			{
				count_or_channel = (~octave + 1u) & 0xFu;
				do
				{
					pitch = pitch >> 1;
					count_or_channel--;
				} while (count_or_channel != 0u);
			}
		}
	}
	else
	{
		sound->pcm_note_channel = new_voice->number;
		sampled_prepare(voice_number(new_voice));
		new_voice->note = sound->note_code;
		new_voice->midi_channel = sound->midi_status & 0xFu;
		new_voice->level = sound->note_level;
		if ((sound->midi_status & 0xFu) == 0xFu)
		{
			order = sound->pcm_voices_used;
			new_voice->allocation_order = order;
			sound->pcm_voices_used = order + 1u;
		}
		else
		{
			order = sound->pcm_voices_used | 0xF0u;
			new_voice->allocation_order = order;
			sound->pcm_voices_used = (order & 0xFu) + 1u;
		}
		sampled_load(voice_number(new_voice), sound->sample_or_patch, sound->pcm_channels_on);
		new_voice->flags = 0x50u;
		pitch = sound->kit_pitch;
	}
	sampled_pitch(voice_number(new_voice), pitch);
	scale = part->effective_volume;
	level_product = multiply_bytes(scale, sound->note_level);
	sampled_level(voice_number(new_voice), level_product >> 8);
	sampled_pan(voice_number(new_voice), sound->note_pan);
	sound->pcm_channels_on |= pcm_channel_bits[sound->pcm_note_channel];
	sampled_note_on(voice_number(new_voice), sound->pcm_channels_on);
}

/* A note off for part (MIDI 0x80, or a note on with velocity 0): nothing for a drum kit (program 0xF0
   and up); an FM instrument's goes to fm_note_off; else the sample voice on midi_status's channel
   playing note_code, if it is sounding and not already released, is stopped (stop_pcm_voice) unless the
   channel's sustain pedal is down (channel_controls bit 7), which only marks it released (flags bit 1). */
void note_off(struct midi_part *part)
{
	uint8_t channel = 0, flags = 0, unused_byte = 0, program = 0, voice_index = 0;
	uint16_t unused_copy = 0;
	const struct instrument *instrument = NULL;
	struct voice *voice = NULL;

	program = part->program;
	if (program >= 0xF0u)
	{
		return;
	}
	instrument = instruments[program];
	if (((instrument->flags >> 1) & 1u) != 0u)
	{
		fm_note_off(&unused_copy, NULL, &unused_byte);    /* no walk goes on from here */
		return;
	}
	voice = &sound->voices[0];
	channel = sound->midi_status & 0xFu;
	for (voice_index = 0u; voice_index < 8u; voice_index++)
	{
		if (channel == voice->midi_channel)
		{
			if (sound->note_code == voice->note)
			{
				flags = voice->flags;
				if (((flags >> 1) & 1u) == 0u)
				{
					if ((flags & 0x7Fu) != 0u)
					{
						if (sound->channel_controls[channel] >> 7 == 0u)
						{
							stop_pcm_voice(voice);
							return;
						}
						voice->flags |= 2u;
						return;
					}
				}
			}
		}
		voice++;
	}
}

/* Retunes a sounding voice to pitch_bend: FM (voice 8 and up), a frequency from fm_fnum_tables plus
   part's fm_detune (synth_retune); a sample voice, a rate from pcm_pitch_tables shifted by its octave
   (sampled_retune). A sample voice of a nonzero octave uses up the caller's count: the count handed back
   is 0. */
uint8_t retune_voice(uint8_t walk_count, struct midi_part *part, struct voice *voice)
{
	uint8_t count_or_shifts = 0, fm_detune = 0, note = 0, octave = 0, number_read = 0;
	uint16_t bend = 0, fnum = 0, pitch = 0;
	uint8_t octave_bits = 0;

	count_or_shifts = walk_count;
	number_read = voice->number;
	if (number_read >= 8u)
	{
		note = voice->note;
		bend = sound->pitch_bend;
		fm_detune = part->fm_detune;
		fnum = fm_fnumber(note & 0xFu, bend) + (uint16_t)(int8_t)fm_detune;
		fnum += ((note & 0xF0u) << 7);
		synth_retune(voice->number, fnum);
		return count_or_shifts;
	}
	sampled_voice(voice_number(voice));
	note = voice->note;
	bend = sound->pitch_bend;
	pitch = pcm_pitch_step(note & 0xFu, bend);
	octave_bits = note & 0xF0u;
	octave = octave_bits;
	if (octave_bits == 0u)
	{
		sampled_retune(voice_number(voice), pitch);
		return count_or_shifts;
	}
	octave = (octave >> 4) | (octave << 4);
	if (octave < 8u)
	{
		count_or_shifts = octave;
		do
		{
			pitch = pitch << 1;
			count_or_shifts--;
		} while (count_or_shifts != 0u);
		sampled_retune(voice_number(voice), pitch);
		return count_or_shifts;
	}
	count_or_shifts = (~octave + 1u) & 0xFu;
	do
	{
		pitch = pitch >> 1;
		count_or_shifts--;
	} while (count_or_shifts != 0u);
	sampled_retune(voice_number(voice), pitch);
	return count_or_shifts;
}

/* CC 1 (modulation) for one sounding voice, by the byte the walk reads as its chip channel: an FM voice
   (bit 7) gets both sides and fm_pan_modulation's depth of vibrato (synth_modulation); a sample voice is
   left alone. Hands back the bytes the caller's walk slips: 0 for an FM voice, 1 for a sample voice (the
   original comes back one byte on there, so every voice after it is read a byte later). */
uint8_t update_fm_modulation(uint8_t walk_byte)
{
	if (walk_byte >> 7 == 0u)
	{
		return 1u;
	}
	synth_modulation_by_code(walk_byte, (sound->fm_pan_modulation & 7u) | 0xC0u);
	return 0u;
}

/* Moves midi_queue_read on by one and hands back the midi_queue byte there in byte (and in byte_copy's
   low byte) and its address in queue_slot. */
void read_midi_byte(uint8_t *p_word, uint8_t *p_byte)
{
	uint8_t byte = 0;

	sound->midi_queue_read++;
	byte = sound->midi_queue[sound->midi_queue_read];
	*p_word = byte;
	*p_byte = byte;
}

/* Unused: an empty function, a lone return left after receive_midi_byte's own. */
void receive_midi_byte_spare_return_1(void)
{
}

/* Unused: an empty function, a second lone return left after receive_midi_byte, before send_midi_byte. */
void receive_midi_byte_spare_return_2(void)
{
}
