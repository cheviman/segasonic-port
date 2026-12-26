/**
 *    Name:        prompts.h
 *    Description: the CONTROLS page's pictures of the keys and the game controller's buttons (prompts.c)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SEGASONIC_SDL_PROMPTS_H
#define SEGASONIC_SDL_PROMPTS_H

#include "port_sdl.h"

#include <stdint.h>

/* input_prompts.bmp from the folder 'base' (with its separator); without it CONTROLS has the names alone */
void prompts_load(const char *base);

/* The frame (S32_VIDEO_MAX_WIDTH pixels a row) with the player's actions' keys and buttons on their lines, the buttons
   as their game controller 'pad' (or NULL) has them: a picture of this file's, until the next call */
const uint32_t *prompts_over(const uint32_t *pixels, int player, SDL_Gamepad *pad);

#endif
