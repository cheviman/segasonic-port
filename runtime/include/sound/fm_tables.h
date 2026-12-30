/**
 *    Name:        fm_tables.h
 *    Description: the arcade synthesizer's tables, for the sampler's notes and the first run's samples
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SOUND_FM_TABLES_H
#define SOUND_FM_TABLES_H

#include <stdint.h>

/* how much an envelope moves on each of eight successive steps at a rate (0-63), a nibble each with the first step lowest;
   on attack it is how big a part of the way to 0 it goes, in sixteenths */
extern const uint32_t fm_envelope_steps[64];

/* what a detune of 0-3 adds to an operator's phase step (4-7 take it away), by key code */
extern const uint8_t fm_detune_steps[32][4];

/* quarter of a sine as an attenuation, and the fraction of an attenuation as a volume */
extern const uint16_t fm_sine[256];
extern const uint16_t fm_mantissa[256];

/* by algorithm, which operators are heard and which ones modulate each: a bit an operator, 1-4 from bit 0 */
extern const uint8_t fm_carriers[8];
extern const uint8_t fm_modulators[8][4];

#endif
