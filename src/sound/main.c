/**
 *    Name:        main.c
 *    Description: the sound program's frame: the reset, the timer interrupt (the players' tick), the main loop and sound_init; the sound layer opened and its tick started; the tracks' and MIDI parts' start values; multiply_bytes
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): its sound program in C.
 */
#include "sound.h"

static struct sound program_state;
struct sound *sound = &program_state;

/* The sound CPU's start: interrupts off, the shared RAM 0xE000-0xFEFF cleared, the tick's interrupt set
   up (sound_tick_connect), sound_init, then interrupts on. */
void sound_reset(void)
{
	*sound = (struct sound){0};
	sound_requests_clear();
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
	int ended_voice = 0;

	if (sound_held())
		return;
	ended_voice = sampled_stream();
	if (ended_voice >= 0)
		stop_pcm_voice(&sound->voices[ended_voice]);
	if (sound->vibrato_voice->vibrato_depth != 0u)
		step_fm_vibrato(sound->vibrato_voice);
	sound->vibrato_voice++;
	if (sound->vibrato_voice == VOICES_END)
		sound->vibrato_voice = FM_VOICES_START;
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
	sound->unread_start_value = 0x8Cu;
	sound->next_fm_voice = FM_VOICES_START;
	sound->fm_voices_to_end = FM_VOICES;
	sound->music_volume = 0xFFu;
	sound->midi_status = 0x80u;
	sound->midi_in_message_length = 2u;
	sound->vibrato_voice = FM_VOICES_START;
	init_track_channels();
	sampled_reset();
	init_midi_parts();
	sound_tick_start();
}

/* Numbers the 20 voices: 0-7 the sampled ones, 8-19 the synthesizer's (the 8 sample voices, then the 12
   FM voices after them). */
void init_track_channels(void)
{
	uint32_t i = 0;

	for (i = 0; i < VOICES; i++)
		sound->voices[i].number = i;
}

/* Starts the 13 MIDI parts: the music's 8 as part_templates[1] has them and the effects' 5 as part_templates[0], each at
   its volume (set_effective_volume). */
void init_midi_parts(void)
{
	uint32_t i = 0;

	for (i = 0; i < MIDI_PARTS; i++)
	{
		sound->midi_parts[i] = i < MUSIC_PARTS ? part_templates[1][i] : part_templates[0][i - MUSIC_PARTS];
		set_effective_volume(&sound->midi_parts[i]);
	}
}

/* Two bytes' product (the volume scalings keep its high byte). */
uint16_t multiply_bytes(uint8_t factor, uint8_t value)
{
	return (uint16_t)(value * factor);
}
