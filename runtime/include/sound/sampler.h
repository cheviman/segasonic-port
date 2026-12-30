/**
 *    Name:        sampler.h
 *    Description: the game's sampler: 8 voices of one-shot samples and 12 of the arcade synthesizer's kind, in stereo
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What the sound layer (runtime/src/sound_layer.c) plays the program's notes on: 20 voices (the Saturn's SCSP has
 *    32). Its rate is the sampled voices' own, 50000000 / 4 / 384 (about 32552) a second.
 */
#ifndef SOUND_SAMPLER_H
#define SOUND_SAMPLER_H

#include <stddef.h>
#include <stdint.h>

#define SAMPLER_RATE    (50000000.0 / 4.0 / 384.0)
#define SAMPLER_SAMPLED 8u     /* voices 0-7: the sampled ones */
#define SAMPLER_SYNTH   12u    /* ... and the synthesizer's, numbered apart */

void sampler_power_on(void);    /* a restart's: no voice sounding */

/* ---- the sampled voices ---- */

/* The sample voice 'voice' plays when it next starts: 8-bit sign-and-magnitude data (bit 7 set: positive) up to the
   byte FF, never past 'limit' */
void sampler_load(unsigned voice, const uint8_t *data, const uint8_t *limit);
void sampler_pitch(unsigned voice, uint16_t pitch);     /* a rate of 5.11 bits */
void sampler_level(unsigned voice, uint8_t level);      /* linear */
void sampler_pan(unsigned voice, uint8_t pan);          /* the left's factor in the low four bits, the right's above */

/* The voices of 'sounding' (a bit each) sound, the rest are silent; one that starts, starts from its sample's start */
void sampler_sounding(uint8_t sounding);

/* The note ends: it goes on to the next 4096th value of its sample, where the original's ring of loaded pages ends */
void sampler_release(unsigned voice);

/* ---- the synthesizer's voices, 0-11 ---- */

/* The program's patches, before any note: its table of their places, two bytes each, in 'data' */
void sampler_synth_patches(const uint8_t *places, const uint8_t *data);

/* 'patch' is a number of the program's table of patches; 'pitch' as sound/layer.h's */
void sampler_synth_on(unsigned voice, uint8_t patch, uint16_t pitch, uint8_t attenuation, uint8_t sides_and_depth);
void sampler_synth_pitch(unsigned voice, uint16_t pitch);
void sampler_synth_level(unsigned voice, uint8_t attenuation);
void sampler_synth_modulation(unsigned voice, uint8_t sides_and_depth);
void sampler_synth_off(unsigned voice);

/* The next 'count' samples, left and right, mixed as the cabinet mixes its two kinds of voice */
void sampler_render(int16_t *samples, size_t count);

#endif
