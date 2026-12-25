/**
 *    Name:        main.c
 *    Description: the sound program's frame: the reset, the timer interrupt (the players' tick), the main loop and sound_init; the sound layer opened and its tick started; the tracks' and MIDI parts' start values; multiply_bytes
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the Z80 sound program decompiled into C by
 *    tools/decompile_sound.py, with the names of sound_symbols.txt.
 */
#include "sound.h"

/* The sound CPU's start: interrupts off, the shared RAM 0xE000-0xFEFF cleared, the tick's interrupt set
   up (sound_tick_connect), sound_init, then interrupts on. */
void sound_reset(void)
{
	*sound = (struct sound){0};
	sound_memory_reset();    /* the RAM shared with the game: 0xE000-0xFEFF cleared */
	sound_tick_connect();
	sound_init();
}

/* The timer interrupt (the first YM3438's timer A): acknowledges every pending input, takes the layer's
   tick and runs sequence_tick, the sequence players' tick. */
void sound_irq(void)
{
	sound_tick_taken();
	sequence_tick();
}

/* One pass of the sound program's main loop: returns at once while sound_cpu_hold is set; the layer's
   turn to feed the sounding samples (sampled_stream), a voice whose sample ended freed (stop_pcm_voice);
   step_fm_vibrato on vibrato_voice when its vibrato_depth is set, vibrato_voice moving on to the next of
   the 12 FM voices; poll_sound_command, handle_midi_message. */
void sound_main_loop(void)
{
	struct voice *fm_track = NULL, *next_fm_track = NULL;

	if (sound_held())
		return;
	const int ended_voice = sampled_stream();
	if (ended_voice >= 0)
		stop_pcm_voice(&sound->voices[ended_voice]);
	fm_track = sound->vibrato_voice;
	if (fm_track->vibrato_depth != 0u)
	{
		step_fm_vibrato(fm_track);
	}
	next_fm_track = fm_track + 1;
	sound->vibrato_voice = next_fm_track;
	if (next_fm_track == &sound->voices[20])
	{
		sound->vibrato_voice = &sound->voices[8];
	}
	poll_sound_command();
	handle_midi_message();
}

/* Sets up the sound program: the sound layer opened and silenced, the MIDI queue (midi_queue_read 0xFF,
   midi_queue_write 0, midi_status 0x80), tick_countdown 1, music_volume 0xFF, the voice cursors at their
   first voices, init_track_channels, sampled_reset and init_midi_parts; then the layer's tick started. */
void sound_init(void)
{
	sound_layer_open();
	sound_layer_silence();
	sound->midi_queue_write = 0u;
	sound->midi_queue_read = 0xFFu;
	sound->tick_countdown = 1u;
	sound->unread_e010 = 0x8Cu;
	sound->next_fm_voice = &sound->voices[8];
	sound->fm_voices_to_end = 0xCu;
	sound->music_volume = 0xFFu;
	sound->midi_status = 0x80u;
	sound->midi_in_message_length = 2u;
	sound->vibrato_voice = &sound->voices[8];
	init_track_channels();
	sampled_reset();
	init_midi_parts();
	sound_tick_start();
}

/* Numbers the 20 voices: 0-7 the sampled ones, 8-19 the synthesizer's (the 8 sample voices, then the 12
   FM voices after them). */
void init_track_channels(void)
{
	uint8_t voice_index = 0;
	struct voice *sample_voice = NULL;

	sample_voice = &sound->voices[0];
	for (voice_index = 0u; voice_index < 0x14u; voice_index++)
	{
		sample_voice->number = voice_number(sample_voice);
		sample_voice++;
	}
}

/* Starts the 13 MIDI parts: part_templates[1]'s 8 parts (0x48 bytes) to MIDI part 0 and the first 0x2D
   bytes of part_templates[0] (5 parts) to part 8; then each part's effective_volume = volume *
   (music_volume, or 0xFF for parts with flags bit 0) >> 8, + 1 when not 0. */
void init_midi_parts(void)
{
	uint8_t value = 0, count = 0;
	uint16_t volume_product = 0;
	struct midi_part *part = NULL;
	const uint8_t *part_template = NULL;

	part_template = part_templates[1];
	copy_from_data(&sound->midi_parts[0], part_template, 0x48u);
	part_template = part_templates[0];
	copy_from_data(&sound->midi_parts[8], part_template, 0x2Du);
	part = &sound->midi_parts[0];
	for (count = 0u; count < 0xDu; count++)
	{
		value = 0xFFu;
		if ((part->flags & 1u) == 0u)
		{
			value = sound->music_volume;
		}
		volume_product = multiply_bytes(value, part->volume);
		value = volume_product >> 8;
		if (value != 0u)
		{
			value++;
		}
		part->effective_volume = value;
		part++;
	}
}

/* Hands back value's high byte times factor's low byte, 8 by 8 bits by shift and add (the volume
   scalings keep the product's high byte). */
uint16_t multiply_bytes(uint8_t factor, uint8_t value)
{
	return (uint16_t)(value * factor);
}
