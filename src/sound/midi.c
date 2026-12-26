/**
 *    Name:        midi.c
 *    Description: the MIDI messages of the queue for each part on their channel: note on and off, pitch bend, control and program changes, picking a sample voice, retuning, FM modulation
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): its sound program in C.
 */
#include "sound.h"

/* what a note is: a semitone in its low four bits, an octave over them */
#define NOTE_SEMITONE(note)  ((note) & 0xFu)

#define FIRST_DRUM_KIT  0xF0u    /* the programs from here on are the drum kits */
#define DRUM_CHANNEL    0xFu

/* The channel of the message being played. */
static uint8_t message_channel(void)
{
	return sound->midi_status & 0xFu;
}

/* One of the voices that play samples. */
static bool is_sampled(const struct voice *voice)
{
	return voice->number < SAMPLED_VOICES;
}

/* A voice playing a note of the channel. */
static bool is_sounding_on(const struct voice *voice, uint8_t channel)
{
	return (voice->flags & VOICE_SOUNDING) != 0u && voice->midi_channel == channel;
}

/* Takes one message off the MIDI queue when midi_queue_count is not 0: its status byte, or under running
   status midi_status again, then play_midi_message for each of the 13 parts that is on and listens to
   its channel, each reading from the same place; then skip_midi_data moves past it. */
void handle_midi_message(void)
{
	uint8_t first_byte = 0, message_start = 0, channel = 0;
	struct midi_part *part = NULL;

	if (sound->midi_queue_count == 0u)
		return;
	sound->midi_queue_count--;
	first_byte = read_midi_byte();
	if ((first_byte & 0x80u) != 0u)
		sound->midi_status = first_byte;
	channel = message_channel();
	message_start = sound->midi_queue_read;
	for (part = sound->midi_parts; part < &sound->midi_parts[MIDI_PARTS]; part++)
	{
		if ((part->flags & PART_ON) == 0u || part->midi_channel != channel)
			continue;
		play_midi_message(first_byte, part);
		sound->midi_queue_read = message_start;
	}
	skip_midi_data(first_byte);
}

/* Moves midi_queue_read to the last byte of the message that starts with first_byte: one data byte for
   0xC0 and 0xD0 (program change, channel pressure), two for the others, after the status byte when
   first_byte is one. */
void skip_midi_data(uint8_t first_byte)
{
	const uint8_t command = sound->midi_status & 0xF0u;

	if ((first_byte & 0x80u) != 0u)
		sound->midi_queue_read++;
	if (command != 0xC0u && command != 0xD0u)
		sound->midi_queue_read++;
}

/* What part's volume comes to under music_volume (parts with PART_OWN_VOLUME go without it): volume * that >> 8, + 1
   when not 0. */
void set_effective_volume(struct midi_part *part)
{
	const uint8_t scale = (part->flags & PART_OWN_VOLUME) != 0u ? 0xFFu : sound->music_volume;
	const uint8_t volume = multiply_bytes(scale, part->volume) >> 8;

	part->effective_volume = volume != 0u ? volume + 1u : 0u;
}

/* A volume controller's 7 bits as 8: twice the value, + 1 when not 0. */
static uint8_t volume_of(uint8_t control_value)
{
	const uint8_t doubled = control_value * 2u;

	return doubled != 0u ? doubled + 1u : 0u;
}

/* A sounding sample voice's level again, after part's volume changed. */
static void apply_sampled_volume(const struct voice *voice, const struct midi_part *part)
{
	sampled_voice(voice->number);
	sampled_level(voice->number, multiply_bytes(part->effective_volume, voice->level) >> 8);
}

/* A vibrato preset into an FM voice. */
static void set_voice_vibrato(struct voice *voice, const struct vibrato_preset *preset)
{
	voice->vibrato_delay = preset->delay;
	voice->vibrato_wait = preset->wait;
	voice->vibrato_range = preset->range;
	voice->vibrato_depth = preset->depth;
	voice->vibrato_rise = preset->rise;
	voice->vibrato_fall = preset->fall;
	voice->vibrato_phase = preset->phase;
	voice->vibrato_rate = preset->wait;
}

/* The first FM voice with nothing in it, from next_fm_voice around, or NULL. */
static struct voice *find_free_fm_voice(void)
{
	struct voice *voice = sound->next_fm_voice;
	uint32_t i = 0;

	for (i = 0; i < FM_VOICES; i++)
	{
		if (voice->flags == 0u)
			return voice;
		if (++voice == VOICES_END)
			voice = FM_VOICES_START;
	}
	return NULL;
}

/* A note on for an FM instrument: a free voice (none: the note is lost) takes the channel's vibrato preset, the note, the
   channel and the level, and sounds (synth_note_on). */
static void play_fm_note(const struct instrument *instrument, const struct midi_part *part)
{
	const uint8_t channel = message_channel();
	struct voice *voice = NULL;
	uint16_t fnumber = 0;

	sound->sample_or_patch = instrument->sample_or_fm_patch;
	voice = find_free_fm_voice();
	if (voice == NULL)
		return;
	sound->new_fm_voice = voice;
	if (sound->channel_vibrato_presets[channel] != 0u)
	{
		set_voice_vibrato(voice, &vibrato_presets[sound->channel_vibrato_presets[channel]]);
		voice->vibrato_phase += voice->vibrato_range & 0xF0u;
	}
	/* the next search starts one voice on from where this one did */
	sound->next_fm_voice++;
	sound->fm_voices_to_end--;
	if (sound->fm_voices_to_end == 0u)
	{
		sound->fm_voices_to_end = FM_VOICES;
		sound->next_fm_voice = FM_VOICES_START;
	}
	voice->flags = VOICE_SOUNDING;
	voice->note = sound->note_code;
	voice->midi_channel = channel;
	voice->level = (sound->note_level >> 3) - 0x20u;
	sound->note_level = fm_attenuation(part, voice);
	sound->fm_pan_modulation = SYNTH_BOTH_SIDES | (sound->channel_controls[channel] & MODULATION_DEPTH);
	fnumber = fm_fnumber(NOTE_SEMITONE(voice->note), sound->channel_pitch_bends[channel] + part->fm_detune);
	fnumber += (voice->note & 0x70u) << 7;
	synth_note_on(voice->number, fnumber, sound->sample_or_patch, sound->note_level, sound->fm_pan_modulation);
}

/* A note on for part: note_number's code, the velocity's level (velocity 0 is a note off), then an FM note, a sample's,
   or a drum of a kit, by the part's program. */
static void note_on(uint8_t note_number, struct midi_part *part)
{
	const uint8_t velocity = read_midi_byte();
	const struct instrument *instrument = NULL;
	const struct drum_note *drum = NULL;

	sound->note_code = note_codes[(uint8_t)(part->transpose + note_number)];
	if (velocity == 0u)
	{
		note_off(part);
		return;
	}
	sound->note_level = velocity_levels[velocity];
	if (part->program >= FIRST_DRUM_KIT)
	{
		drum = &drum_kits[part->program - FIRST_DRUM_KIT].notes[note_number];
		sound->kit_pitch = drum->pitch;
		sound->note_pan = drum->pan;
		sound->sample_or_patch = drum->sample;
		if (drum->sample != 0xFFu)
			allocate_sample_voice(velocity, part);
		return;
	}
	instrument = &instruments[part->program];
	if ((instrument->flags & INSTRUMENT_FM) != 0u)
	{
		play_fm_note(instrument, part);
		return;
	}
	sound->sample_or_patch = instrument->sample_or_fm_patch;
	sound->note_pan = instrument->pan;
	sound->sample_detune = instrument->detune;
	allocate_sample_voice(velocity, part);
}

/* A pitch bend message's 14 bits (0x2000 no bend) as the steps the notes' tables go by: pitch_bend_steps of how far from
   the middle, at least one step down when below it. */
static int16_t bend_steps_of(uint16_t bend)
{
	const uint8_t distance = bend >> 5;
	uint8_t down = 0, steps = 0;

	if (bend >= 0x2000u)
		return pitch_bend_steps[distance];
	down = 0u - distance;
	steps = pitch_bend_steps[down != 0u ? down : 0xFFu];
	return steps != 0u ? -steps : -1;
}

/* A pitch bend: kept as the channel's, and every sounding voice on the channel retuned to it (retune_voice). */
static void bend_channel(uint16_t bend, const struct midi_part *part)
{
	const uint8_t channel = message_channel();
	const struct voice *voice = NULL;

	sound->pitch_bend = bend_steps_of(bend);
	sound->channel_pitch_bends[channel] = sound->pitch_bend;
	for (voice = sound->voices; voice < VOICES_END; voice++)
		if (voice->midi_channel == channel && (voice->flags & 0x7Fu) != 0u)
			retune_voice(part, voice);
}

/* CC 1, the modulation: the channel's depth of vibrato, 0 to 7, for its notes to come and its FM voices that sound. */
static void set_modulation(uint8_t control_value)
{
	const uint8_t channel = message_channel();
	const uint8_t depth = (control_value >> 4) & MODULATION_DEPTH;
	uint8_t *controls = &sound->channel_controls[channel];
	const struct voice *voice = NULL;

	sound->fm_pan_modulation = depth;
	if ((*controls & 0x7Fu) == depth)
		return;
	*controls = (*controls & CHANNEL_PEDAL) | depth;
	for (voice = sound->voices; voice < VOICES_END; voice++)
	{
		if (voice->midi_channel != channel || (voice->flags & 0x7Fu) == 0u)
			continue;
		/* the original's bug: past a sample voice on the channel it looks for the others in the wrong place, and
		   finds none */
		if (is_sampled(voice))
			return;
		update_fm_modulation(voice);
	}
}

/* CC 7, the volume of part, and of its channel's voices that sound. */
static void set_part_volume(uint8_t control_value, struct midi_part *part)
{
	const struct voice *voice = NULL;

	part->volume = volume_of(control_value);
	set_effective_volume(part);
	for (voice = sound->voices; voice < VOICES_END; voice++)
	{
		if (!is_sounding_on(voice, message_channel()))
			continue;
		if (is_sampled(voice))
			apply_sampled_volume(voice, part);
		else
			apply_fm_channel_volume(voice, part);
	}
}

/* CC 0x10, the music's volume: the first 8 parts' volumes, and their voices that sound. */
static void set_music_volume(uint8_t control_value)
{
	struct midi_part *part = NULL;
	const struct voice *voice = NULL;

	sound->music_volume = volume_of(control_value);
	for (part = sound->midi_parts; part < &sound->midi_parts[MUSIC_PARTS]; part++)
	{
		set_effective_volume(part);
		for (voice = sound->voices; voice < VOICES_END; voice++)
		{
			if (!is_sounding_on(voice, part->midi_channel))
				continue;
			if (is_sampled(voice))
				apply_sampled_volume(voice, part);
			else
				apply_fm_music_volume(voice, part);
		}
	}
}

/* CC 0x40, the sustain pedal: down it is noted for the note offs to come, up it lets go the voices it held. */
static void set_pedal(uint8_t control_value)
{
	const uint8_t channel = message_channel();
	struct voice *voice = NULL;

	if (control_value >= 0x40u)
	{
		sound->channel_controls[channel] |= CHANNEL_PEDAL;
		return;
	}
	for (voice = sound->voices; voice < VOICES_END; voice++)
	{
		if (voice->midi_channel != channel || (voice->flags & VOICE_HELD) == 0u)
			continue;
		if (is_sampled(voice))
			stop_pcm_voice(voice);
		else
			release_held_fm_voice(voice);
	}
	sound->channel_controls[channel] &= (uint8_t)~CHANNEL_PEDAL;
}

/* CC 0x50: every voice stopped, and the channels' controls and bends as at the start (the original's bug: only the first
   8 bends). 0x7E, which the music's fade sends, leaves the sample voices but the first, which it stops if it is no drum
   or the drums' own channel's (the original's bug: its walk stays on it). */
static void stop_all_voices(uint8_t control_value)
{
	struct voice *voice = NULL;
	uint32_t channel = 0;

	for (voice = sound->voices; voice < FM_VOICES_START; voice++)
	{
		if ((voice->flags & VOICE_SOUNDING) != 0u
			&& (control_value != 0x7Eu || (voice->flags & VOICE_DRUM) == 0u || voice->midi_channel == DRUM_CHANNEL))
			stop_pcm_voice(voice);
		if (control_value == 0x7Eu)
			break;
	}
	for (voice = FM_VOICES_START; voice < VOICES_END; voice++)
		if ((voice->flags & VOICE_SOUNDING) != 0u)
			stop_fm_voice(voice);
	for (channel = 0; channel < MIDI_CHANNELS; channel++)
		sound->channel_controls[channel] = 0u;
	for (channel = 0; channel < MIDI_CHANNELS / 2u; channel++)
		sound->channel_pitch_bends[channel] = 0u;
}

/* CC 0x20: the music's 8 parts as another of part_templates has them. */
static void load_music_parts(uint8_t number)
{
	const struct midi_part *template = part_templates[number];
	uint32_t i = 0;

	for (i = 0; i < MUSIC_PARTS; i++)
	{
		sound->midi_parts[i] = template[i];
		set_effective_volume(&sound->midi_parts[i]);
	}
}

/* CC 0x51: marks the channel's sample voices that play a note. Nothing reads the mark. */
static void mark_note(uint8_t note_number)
{
	struct voice *voice = NULL;

	for (voice = sound->voices; voice < FM_VOICES_START; voice++)
		if (is_sounding_on(voice, message_channel()) && voice->note == note_codes[note_number])
			voice->flags |= VOICE_MARKED;
}

/* CC 0x11: the channel's vibrato preset, for its notes to come and its FM voices that sound; no sequence has it. With 0
   the channel's first FM voice loses its vibrato and those after it take preset 0, the next one even if it does not
   sound. */
static void set_vibrato_preset(uint8_t number)
{
	const uint8_t channel = message_channel();
	struct voice *voice = FM_VOICES_START, *any_state = NULL;

	sound->channel_vibrato_presets[channel] = number;
	if (number == 0u)
	{
		while (voice->midi_channel != channel)
			if (++voice == VOICES_END)
				return;
		voice->level = 0u;
		voice->vibrato_delay = 0u;
		voice->vibrato_wait = 0u;
		voice->vibrato_range = 0u;
		voice++;
		any_state = voice;
	}
	for (; voice < VOICES_END; voice++)
	{
		if (voice->midi_channel != channel || ((voice->flags & VOICE_SOUNDING) == 0u && voice != any_state))
			continue;
		set_voice_vibrato(voice, &vibrato_presets[number]);
		voice->vibrato_phase = (voice->vibrato_phase & 1u) + voice->vibrato_range;
	}
}

/* CC 0x7B: the notes off of the first sample voice (the original's bug: its walk over the 8 stays on it) and of the FM
   voices as CC 0x80 has them. */
static void stop_channel_samples(void)
{
	if (is_sounding_on(&sound->voices[0], message_channel()))
		stop_pcm_voice(&sound->voices[0]);
}

/* CC 0x7B and 0x80: the channel's FM notes off. The original's bugs: each voice of the channel goes through the note off
   of the last note (fm_note_off), and that loses the walk's place, so it ends at the first; and the controls and the
   bend cleared are not the channel's but those of the channel the value names, 0 in every sequence. */
static void stop_channel_fm_notes(uint8_t control_value)
{
	const struct voice *voice = NULL;

	for (voice = FM_VOICES_START; voice < VOICES_END; voice++)
	{
		if (is_sounding_on(voice, message_channel()))
		{
			fm_note_off();
			break;
		}
	}
	if (control_value < MIDI_CHANNELS)
	{
		sound->channel_controls[control_value] = 0u;
		sound->channel_pitch_bends[control_value] = 0u;
	}
}

/* A control change for part. */
static void change_control(uint8_t controller, uint8_t control_value, struct midi_part *part)
{
	switch (controller)
	{
	case 0x01:
		set_modulation(control_value);
		break;
	case 0x07:
		set_part_volume(control_value, part);
		break;
	case 0x10:
		set_music_volume(control_value);
		break;
	case 0x11:
		set_vibrato_preset(control_value);
		break;
	case 0x20:
		load_music_parts(control_value);
		break;
	case 0x40:
		set_pedal(control_value);
		break;
	case 0x50:
		stop_all_voices(control_value);
		break;
	case 0x51:
		mark_note(control_value);
		break;
	case 0x7B:
		stop_channel_samples();
		stop_channel_fm_notes(control_value);
		break;
	case 0x80:
		stop_channel_fm_notes(control_value);
		break;
	}
}

/* One MIDI message for part, by midi_status's high nibble: note on and off, pitch bend, control change or program change;
   0xA0 and 0xD0 do nothing. first_byte is the message's status, or its first data byte under running status. */
void play_midi_message(uint8_t first_byte, struct midi_part *part)
{
	const uint8_t data_byte = (first_byte & 0x80u) != 0u ? read_midi_byte() : first_byte;

	switch (sound->midi_status & 0xF0u)
	{
	case 0x80:
		sound->note_code = note_codes[(uint8_t)(part->transpose + data_byte)];
		note_off(part);
		break;
	case 0x90:
		note_on(data_byte, part);
		break;
	case 0xB0:
		change_control(data_byte, read_midi_byte(), part);
		break;
	case 0xC0:
		part->program = data_byte;
		break;
	case 0xE0:
		bend_channel(read_midi_byte() << 7 | data_byte, part);
		break;
	}
}

/* Unused: a drum note on that, for MIDI note 0x2C, looked for a sample voice with the note 0xCA and did nothing with it;
   every note goes on to allocate_sample_voice. */
void scan_drum_note_voices(uint8_t note, uint8_t velocity, struct midi_part *part)
{
	(void)note;
	allocate_sample_voice(velocity, part);
}

/* The sample voice to take when none is free: the one with the lowest allocation_order (the last of them), keyed off;
   every order drops by 1. */
static struct voice *steal_sample_voice(void)
{
	struct voice *voice = NULL, *lowest = &sound->voices[0];

	for (voice = sound->voices; voice < FM_VOICES_START; voice++)
		if (voice->allocation_order <= lowest->allocation_order)
			lowest = voice;
	for (voice = sound->voices; voice < FM_VOICES_START; voice++)
		voice->allocation_order--;
	sound->pcm_voices_used = SAMPLED_VOICES - 1u;
	sound->pcm_channels_on ^= pcm_channel_bits[lowest->number];
	sampled_cut(lowest->number, sound->pcm_channels_on);
	return lowest;
}

/* A sampler's rate moved by the note's octave: up 1 to 7, or down from 0xF (one octave) to 8. */
static uint16_t rate_in_octave(uint16_t rate, uint8_t note)
{
	const uint32_t octave = note >> 4;

	return octave < 8u ? rate << octave : rate >> (16u - octave);
}

/* A sample note on for part: takes a free sample_voice, or steals one (drum notes off channel 15 get orders from 0xF0,
   stolen last); loads the sample and gives it the pitch (its note's, bend, detune and octave, or kit_pitch), the level
   and the pan; then its note on (the sampled_ events). The velocity is already in note_level. */
void allocate_sample_voice(uint8_t velocity, struct midi_part *part)
{
	const uint8_t channel = message_channel();
	const bool is_drum = part->program >= FIRST_DRUM_KIT;
	struct voice *voice = sound->voices;
	uint16_t rate = 0;

	(void)velocity;
	while (voice < FM_VOICES_START && voice->flags != 0u)
		voice++;
	if (voice == FM_VOICES_START)
		voice = steal_sample_voice();
	sound->pcm_note_channel = voice->number;
	sampled_prepare(voice->number);
	voice->note = sound->note_code;
	voice->midi_channel = channel;
	voice->level = sound->note_level;
	voice->allocation_order = sound->pcm_voices_used;
	sound->pcm_voices_used++;
	if (is_drum && channel != DRUM_CHANNEL)
	{
		voice->allocation_order |= 0xF0u;
		sound->pcm_voices_used = (voice->allocation_order & 0xFu) + 1u;
	}
	sampled_load(voice->number, sound->sample_or_patch, sound->pcm_channels_on);
	voice->flags = is_drum ? VOICE_SOUNDING | VOICE_DRUM : VOICE_SOUNDING;
	if (is_drum)
		rate = sound->kit_pitch;
	else
	{
		rate = pcm_pitch_step(NOTE_SEMITONE(voice->note), sound->channel_pitch_bends[channel] + sound->sample_detune);
		rate = rate_in_octave(rate, voice->note);
	}
	sampled_pitch(voice->number, rate);
	sampled_level(voice->number, multiply_bytes(part->effective_volume, sound->note_level) >> 8);
	sampled_pan(voice->number, sound->note_pan);
	sound->pcm_channels_on |= pcm_channel_bits[sound->pcm_note_channel];
	sampled_note_on(voice->number, sound->pcm_channels_on);
}

/* A note off for part (MIDI 0x80, or a note on with velocity 0): nothing for a drum kit; an FM instrument's goes to
   fm_note_off; else the sample voice on the message's channel playing note_code, if it is sounding and not already
   released, is stopped (stop_pcm_voice) unless the channel's sustain pedal is down, which only marks it held. */
void note_off(struct midi_part *part)
{
	const uint8_t channel = message_channel();
	struct voice *voice = NULL;

	if (part->program >= FIRST_DRUM_KIT)
		return;
	if ((instruments[part->program].flags & INSTRUMENT_FM) != 0u)
	{
		fm_note_off();
		return;
	}
	voice = find_note_voice(sound->voices, FM_VOICES_START);
	if (voice == NULL)
		return;
	if ((sound->channel_controls[channel] & CHANNEL_PEDAL) != 0u)
		voice->flags |= VOICE_HELD;
	else
		stop_pcm_voice(voice);
}

/* The voice from first to end that plays note_code on the message's channel and is not held already, or NULL. */
struct voice *find_note_voice(struct voice *first, const struct voice *end)
{
	struct voice *voice = NULL;

	for (voice = first; voice < end; voice++)
		if (voice->midi_channel == message_channel() && voice->note == sound->note_code
			&& (voice->flags & VOICE_HELD) == 0u && (voice->flags & 0x7Fu) != 0u)
			return voice;
	return NULL;
}

/* Retunes a sounding voice to pitch_bend: FM, a frequency from fm_fnumbers plus part's fm_detune (synth_retune); a
   sample voice, a rate from pcm_rates in its octave (sampled_retune). */
void retune_voice(const struct midi_part *part, const struct voice *voice)
{
	uint16_t pitch = 0;

	if (!is_sampled(voice))
	{
		pitch = fm_fnumber(NOTE_SEMITONE(voice->note), sound->pitch_bend) + part->fm_detune;
		synth_retune(voice->number, pitch + ((voice->note & 0xF0u) << 7));
		return;
	}
	sampled_voice(voice->number);
	pitch = pcm_pitch_step(NOTE_SEMITONE(voice->note), sound->pitch_bend);
	sampled_retune(voice->number, rate_in_octave(pitch, voice->note));
}

/* CC 1 (modulation) for one sounding FM voice: both sides and fm_pan_modulation's depth of vibrato. */
void update_fm_modulation(const struct voice *voice)
{
	synth_modulation(voice->number, SYNTH_BOTH_SIDES | (sound->fm_pan_modulation & MODULATION_DEPTH));
}

/* The next byte of midi_queue, midi_queue_read moved on to it. */
uint8_t read_midi_byte(void)
{
	sound->midi_queue_read++;
	return sound->midi_queue[sound->midi_queue_read];
}

/* Unused: an empty function, a lone return left after receive_midi_byte's own. */
void receive_midi_byte_spare_return_1(void)
{
}

/* Unused: an empty function, a second lone return left after receive_midi_byte, before send_midi_byte. */
void receive_midi_byte_spare_return_2(void)
{
}
