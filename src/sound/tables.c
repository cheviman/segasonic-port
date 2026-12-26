/**
 *    Name:        tables.c
 *    Description: the tables the sound program reads by name, which sound_data_attach sets
 *    Version:     0.1.0
 *    Created:     13-10-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): its sound program in C.
 */
#include "sound.h"

const uint8_t *pcm_channel_bits;
const uint8_t *note_codes;
const uint8_t *velocity_levels;
const uint8_t *pitch_bend_steps;
const uint16_t *fm_fnumbers;
const uint16_t *pcm_rates;
const struct midi_part *const *part_templates;
const struct instrument *instruments;
const struct drum_kit *drum_kits;
const struct vibrato_preset *vibrato_presets;
const struct sound_list *sound_groups;
const uint8_t *const *songs;
