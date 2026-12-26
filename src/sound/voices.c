/**
 *    Name:        voices.c
 *    Description: the voices: the sample voices (stopping one) and the synthesizer's FM voices (note off, release with the sustain pedal, volumes, patches, the vibrato)
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): its sound program in C.
 */
#include "sound.h"

/* the F-numbers a note keeps to in its octave: past one the vibrato goes on in the next, at the other */
#define LOWEST_FNUMBER   0x269u
#define HIGHEST_FNUMBER  0x4CFu
#define FNUMBER_BITS     0x7FFu
#define OCTAVE_BITS      0x3800u    /* over the F-number, in the pitch the synthesizer takes */
#define ONE_OCTAVE       8u         /* in vibrato_block, whose bits 3 to 7 are over the F-number's high byte */

#define VIBRATO_FALLS    0x01u      /* vibrato_phase's: the way it moves */
#define VIBRATO_OCTAVES  0x70u      /* vibrato_range's: how far it may cross into other octaves */

/* The original's index for a note: 16 steps of bend a semitone. */
uint16_t fm_fnumber(uint8_t semitone, int16_t bend)
{
	return fm_fnumbers[16 * semitone + bend];
}

/* The same for a sample's rate. */
uint16_t pcm_pitch_step(uint8_t semitone, int16_t bend)
{
	return pcm_rates[16 * semitone + bend];
}

/* Stops a sample voice (sampled_note_off); the voice freed (flags and midi_channel 0), its bit out of
   pcm_channels_on, pcm_voices_used - 1, and the higher allocation_orders lowered (unless its own is 0x10
   or more). */
void stop_pcm_voice(struct voice *voice)
{
	struct voice *other = NULL;

	sampled_note_off(voice->number);
	voice->flags = 0u;
	sound->pcm_channels_on ^= pcm_channel_bits[voice->number];
	voice->midi_channel = 0u;
	sound->pcm_voices_used--;
	if (voice->allocation_order >= 0x10u)
		return;
	for (other = sound->voices; other < FM_VOICES_START; other++)
		if (other->allocation_order > voice->allocation_order)
			other->allocation_order--;
}

/* Note off for an FM instrument: the FM voice that plays note_code on the message's channel, unless
   held already, is stopped (stop_fm_voice), or held while the channel's sustain pedal is down. */
void fm_note_off(void)
{
	struct voice *voice = find_note_voice(FM_VOICES_START, VOICES_END);

	if (voice == NULL)
		return;
	if ((sound->channel_controls[voice->midi_channel] & CHANNEL_PEDAL) != 0u)
		voice->flags |= VOICE_HELD;
	else
		stop_fm_voice(voice);
}

/* Frees an FM voice (flags, midi_channel and its vibrato state 0) with its note off
   (synth_note_off). */
void stop_fm_voice(struct voice *voice)
{
	voice->flags = 0u;
	voice->midi_channel = 0u;
	voice->vibrato_range = 0u;
	voice->vibrato_depth = 0u;
	voice->vibrato_offset = 0u;
	voice->vibrato_block = 0u;
	voice->vibrato_phase = 0u;
	synth_note_off(voice->number);
}

/* The sustain pedal let go for an FM voice held at its note off: flags and midi_channel 0 and its note
   off (synth_pedal_off); unlike stop_fm_voice it leaves the vibrato fields as they are. */
void release_held_fm_voice(struct voice *voice)
{
	voice->flags = 0u;
	voice->midi_channel = 0u;
	synth_pedal_off(voice->number);
}

/* How far below its loudest an FM voice of part is, 0 to 0x7F: 0x7F less half of the voice's level scaled by part's
   effective_volume, which is taken halfway to 0xFF. */
uint8_t fm_attenuation(const struct midi_part *part, const struct voice *voice)
{
	uint8_t volume = part->effective_volume;

	if (volume != 0u)
		volume += (uint8_t)~volume >> 1;
	return 0x7Fu - (multiply_bytes(volume, voice->level) >> 9);
}

/* An FM voice's level again: note_level its attenuation under part's volume, added to the patch's levels that take it
   (synth_level). */
static void apply_fm_volume(const struct voice *voice, const struct midi_part *part)
{
	sound->note_level = fm_attenuation(part, voice);
	synth_level(voice->number, instruments[part->program].sample_or_fm_patch, sound->note_level);
}

/* CC 0x10 for one sounding FM voice of part. */
void apply_fm_music_volume(const struct voice *voice, const struct midi_part *part)
{
	apply_fm_volume(voice, part);
}

/* CC 7 for one sounding FM voice of part, the same. */
void apply_fm_channel_volume(const struct voice *voice, const struct midi_part *part)
{
	apply_fm_volume(voice, part);
}

/* An FM voice's vibrato turned round, and what its phase has of vibrato_range's octaves given back to it for the way
   there. */
static void turn_vibrato(struct voice *voice)
{
	voice->vibrato_range += voice->vibrato_phase & VIBRATO_OCTAVES;
	voice->vibrato_phase ^= VIBRATO_FALLS;
}

/* How far the vibrato goes from the note's F-number. */
static uint16_t vibrato_reach(const struct voice *voice)
{
	return (voice->vibrato_range & 7u) << 8 | voice->vibrato_depth;
}

/* One move of the vibrato down. While it may cross into other octaves it goes on past the lowest F-number at the highest
   of the octave below, down to vibrato_range's octaves under the note's; then down to the reach under the note, and
   there it turns. Hands back the pitch it comes to, less vibrato_block. */
static uint16_t lower_vibrato(struct voice *voice, uint16_t note_pitch)
{
	uint16_t pitch = 0, lowest = 0;
	uint8_t octave = 0, limit = 0;

	voice->vibrato_offset -= voice->vibrato_fall;
	pitch = voice->vibrato_offset + note_pitch;
	if ((voice->vibrato_range & VIBRATO_OCTAVES) != 0u)
	{
		if ((pitch & FNUMBER_BITS) >= LOWEST_FNUMBER)
			return pitch;
		pitch &= OCTAVE_BITS;
		octave = (voice->vibrato_block & 0xF8u) + (pitch >> 8);
		limit = (pitch >> 8) - ((voice->vibrato_range & VIBRATO_OCTAVES) >> 1);
		if (limit < ONE_OCTAVE || limit >= 0x40u)
			limit = ONE_OCTAVE;
		pitch += HIGHEST_FNUMBER;
		voice->vibrato_offset = HIGHEST_FNUMBER - sound->vibrato_center;
		voice->vibrato_block -= ONE_OCTAVE;
		if (octave > limit)
			return pitch;
	}
	voice->vibrato_range &= 0xFu;
	lowest = sound->vibrato_center - vibrato_reach(voice);
	if (lowest >= 0x4000u ? pitch != 0u : lowest >= (pitch & FNUMBER_BITS))
		turn_vibrato(voice);
	return pitch;
}

/* One move of the vibrato up, the same the other way round. */
static uint16_t raise_vibrato(struct voice *voice, uint16_t note_pitch)
{
	uint16_t pitch = 0, highest = 0;
	uint8_t octave = 0, limit = 0;

	voice->vibrato_offset += voice->vibrato_rise;
	pitch = voice->vibrato_offset + note_pitch;
	if ((voice->vibrato_range & VIBRATO_OCTAVES) != 0u)
	{
		if ((pitch & FNUMBER_BITS) < HIGHEST_FNUMBER - 1u)
			return pitch;
		pitch &= OCTAVE_BITS;
		octave = ((voice->vibrato_block & 0xF8u) + (pitch >> 8)) & 0xF8u;
		limit = (pitch >> 8) + ((voice->vibrato_range & VIBRATO_OCTAVES) >> 1) - ONE_OCTAVE;
		if (limit >= 6u * ONE_OCTAVE)
			limit = 5u * ONE_OCTAVE;
		pitch += LOWEST_FNUMBER;
		voice->vibrato_offset = LOWEST_FNUMBER - sound->vibrato_center;
		voice->vibrato_block += ONE_OCTAVE;
		if (octave <= limit)
			return pitch;
	}
	voice->vibrato_range &= 0xFu;
	highest = sound->vibrato_center + vibrato_reach(voice);
	if ((highest & 0xFFFu) >= 0x400u)
		highest = 0x500u | (highest & 0xFFu);
	if ((highest & FNUMBER_BITS) < (pitch & FNUMBER_BITS))
		turn_vibrato(voice);
	return pitch;
}

/* One FM voice's software vibrato: vibrato_delay counts down first, then vibrato_wait (from
   vibrato_rate) between moves; each moves vibrato_offset, what is added to the note's own pitch under pitch_bend, one
   way or the other (vibrato_phase), and the voice takes the new pitch (synth_retune). */
void step_fm_vibrato(struct voice *voice)
{
	uint16_t pitch = 0;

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
	sound->vibrato_center = fm_fnumber(voice->note & 0xFu, sound->pitch_bend);
	pitch = sound->vibrato_center + ((voice->note & 0x70u) << 7);
	if ((voice->vibrato_phase & VIBRATO_FALLS) != 0u)
		pitch = lower_vibrato(voice, pitch);
	else
		pitch = raise_vibrato(voice, pitch);
	synth_retune(voice->number, pitch + ((voice->vibrato_block & 0xF8u) << 8));
}

/* Unused: hands back 0x3AE, read as registers A4/A0 take a frequency: block 0, F-number 0x3AE, a value
   of fm_fnumbers. */
uint16_t load_fixed_fm_frequency(void)
{
	return 0x3AEu;
}
