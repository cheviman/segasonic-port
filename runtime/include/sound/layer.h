/**
 *    Name:        layer.h
 *    Description: the sound layer: what the sound program plays, with no chip in it
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The sound program calls these, an event each; a port plays them on its own mixer or hardware. For the comparison
 *    with the reference, tools/sound_reference/sound_layer_chips.c writes each event to the board's chips as the original does. The names are OutRunners'
 *    where they mean the same. SegaSonic has no screens, engines or tyres: a voice number says all.
 */
#ifndef SOUND_LAYER_H
#define SOUND_LAYER_H

#include <stddef.h>
#include <stdint.h>

/* The layer opened as the program starts, then everything silent. From sound_tick_start on, the layer calls the
   program's tick at its fixed rate, 8053975 / 144 / (1024 - 0x3EF) Hz (about 3290), and sound_tick_taken is the tick's
   word that it runs */
void sound_tick_connect(void);    /* before the rest: the tick's way to the program, nothing pending */
void sound_layer_open(void);
void sound_layer_silence(void);
void sound_tick_start(void);
void sound_tick_taken(void);

/* The sampled voices: 'voice' is 0-7. A sample is 8-bit sign-and-magnitude data played once: no loop. 'pitch' is a
   rate in 5.11 fixed point: pitch / 2048 samples of the data for each of 50000000 / 4 / 384 (about 32552) a second.
   'level' is linear, 0-FF; 'pan' the two sides' linear factors, the left in the low four bits and the right in the
   high four: a side plays sample * level * factor / 32 on 16 bits, and the eight voices add up. 'sounding' says which
   voices the program has sounding, a bit each (bit n: voice n): the others are silent.

   A new note is, in this order: sampled_cut (only when the voice is taken from another note), sampled_prepare,
   sampled_load, sampled_pitch, sampled_level, sampled_pan and sampled_note_on, which starts it. A change to a sounding
   voice starts with sampled_voice and is followed by sampled_retune or sampled_level: those two are of the voice named
   last by sampled_voice or sampled_prepare, as sampled_pan and sampled_level are. */
void sampled_reset(void);                                  /* no voice anywhere in a sample, the streaming at voice 0 */
void sampled_voice(uint8_t voice);                         /* the program is about to change this voice */
void sampled_prepare(uint8_t voice);                       /* the voice is taken for a new note */
void sampled_load(uint8_t voice, uint8_t sample, uint8_t sounding);    /* 'sample' (0-AE) from its start */
void sampled_pitch(uint8_t voice, uint16_t pitch);         /* the new note's rate */
void sampled_retune(uint8_t voice, uint16_t pitch);        /* a sounding note's new rate */
void sampled_level(uint8_t voice, uint8_t level);
void sampled_pan(uint8_t voice, uint8_t pan);
void sampled_note_on(uint8_t voice, uint8_t sounding);
void sampled_cut(uint8_t voice, uint8_t sounding);         /* silent at once, for another note to take the voice */
void sampled_note_off(uint8_t voice);

/* The layer's turn to feed the sounding samples, which the program gives it at every pass of its main loop: -1, or the
   number of a voice whose sample reached its end, which the program then frees */
int sampled_stream(void);

/* The synthesizer's notes: 12 voices, numbered 8-19 after the eight sampled ones. synth_modulation_by_code alone names
   its voice by the byte the original has for it (80 81 82, 84 85 86, 88 89 8A, 8C 8D 8E): the program's walk over
   CC 1 reads that byte, and by chance any other, where it walks the voices wrong, so a layer turns it into its voice
   and drops one of no voice ((code & 3) == 3).
   'patch' is a number of the program's table of patches (the four operators' settings, how they connect, and the four
   operators' levels, each either fixed or one the attenuation is added to). 'pitch' is a frequency: (the low 11 bits)
   * 2^(the octave, in the 3 above them) * 8053975 / 144 / 2^21 Hz. 'attenuation' (0-7F, 0 the loudest) is in steps of
   0.75 dB. 'sides_and_depth': bit 7 the left, bit 6 the right, bits 4-5 how deep the tremolo and bits 0-2 how deep the
   vibrato of the synthesizer's one slow oscillator (about 6 Hz at the program's one setting). A note off lets the
   patch's release run */
void synth_note_on(uint8_t voice, uint16_t pitch, uint8_t patch, uint8_t attenuation, uint8_t sides_and_depth);
void synth_retune(uint8_t voice, uint16_t pitch);
void synth_level(uint8_t voice, uint8_t patch, uint8_t attenuation);
void synth_modulation_by_code(uint8_t code, uint8_t sides_and_depth);
void synth_note_off(uint8_t voice);
void synth_pedal_off(uint8_t voice);    /* the note off of a voice the sustain pedal held: the same to the ear */

/* The port's side of the game's layer (not of the comparison's, which writes chips): what has sounded up to 'time'
   (s32_board.cycles) since the last call, at most 'max' pairs of left and right, SAMPLER_RATE (sound/sampler.h) a
   second. The first call starts the sound; a program that never calls renders nothing */
size_t sound_layer_samples(uint64_t time, int16_t *samples, size_t max);

#endif
