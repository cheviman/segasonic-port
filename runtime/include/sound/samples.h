/**
 *    Name:        samples.h
 *    Description: the sound's data for the program's C and for its layer, made of the assets
 *    Version:     0.1.0
 *    Created:     26-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SOUND_SAMPLES_H
#define SOUND_SAMPLES_H

#include <stdint.h>

#define SOUND_SAMPLES 175u

/* where in game_sound each sample starts; its first page that ends in FF ends it */
extern uint32_t sound_samples[SOUND_SAMPLES];

/* The program's tables (src/sound/sound.h) made of the assets the game has loaded */
void sound_data_attach(void);

#endif
