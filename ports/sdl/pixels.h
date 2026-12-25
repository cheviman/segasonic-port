/**
 *    Name:        pixels.h
 *    Description: the picture's pixels in the window, as OPTIONS > VIDEO's PIXELS has them: sharp, smooth, bilinear, CRT,
 *                 CRT SOFT and CRT ARCADE
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SEGASONIC_SDL_PIXELS_H
#define SEGASONIC_SDL_PIXELS_H

#include "port_sdl.h"

#include <stdbool.h>

/* The kinds, in OPTIONS' order (console.h's CONSOLE_PIXELS_*, segasonic.ini's names: settings.c) */
enum
{
	PIXELS_SHARP,         /* the game's pixels, square */
	PIXELS_SMOOTH,        /* sharp bilinear: square pixels with soft edges */
	PIXELS_BILINEAR,      /* plain bilinear, softer */
	PIXELS_CRT,           /* scanlines, a phosphor mask and a little vignette over smooth pixels */
	PIXELS_CRT_SOFT,      /* the same, lighter */
	PIXELS_CRT_ARCADE,    /* a tube's beam, mask and glow; as CRT where the GPU does not draw it */
	PIXELS_KINDS
};

/* CRT SOFT's look and CRT ARCADE's tube, each 0 to 100 (segasonic.ini's) */
void pixels_set_looks(double soft_scanlines, double soft_mask, double soft_vignette, double arcade_curve,
	double arcade_mask, double arcade_glow);

/* Whether the renderer's GPU draws CRT ARCADE */
bool pixels_has_arcade(SDL_Renderer *renderer);

/* The part 'from' of 'texture' (its texels, the game's pixels) at 'to' (the window's pixels), its pixels of 'kind': first
   what is made before the screen is cleared, then, over what is behind it, the picture */
void pixels_prepare(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *from, const SDL_Rect *to, int kind);
void pixels_draw(void);

#endif
