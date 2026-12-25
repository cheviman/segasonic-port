/**
 *    Name:        gl_mixer.h
 *    Description: the picture of each frame drawn on the GPU, into the window's texture
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    What runtime/src/video_draw.c draws (planes, text, bitmap, sprites and the mixing), as shaders in SDL 3's own GL
 *    renderer ("opengl" with OpenGL 3, "opengles2" with an OpenGL ES 3 context), from the frame's lists (video/frame.h):
 *    the CPU draws no pixel. The frame is video_draw.c's, pixel for pixel; one the GPU cannot draw exactly is the
 *    CPU's, counted (gl_mixer_counts). On a handheld's SDL 2 (SEGASONIC_SDL2_LAYER) the same, on its OpenGL ES renderer.
 *    Where there is no such GL (Metal, OpenGL ES 2), gl_mixer_open says so and every frame is the CPU's.
 *
 *    The port's wider picture and its own cells (video/port_picture.h) are drawn as they are set at gl_mixer_frame; the
 *    sprites', as at gl_mixer_sprites.
 *
 *    A port calls, in this order:
 *      picture_init(tiles, ...)               as without this; again at each power-on, and gl_mixer_graphics after it
 *      gl_mixer_graphics(tiles, ...)          the same graphics
 *      gl_mixer_open(renderer)                once; then gl_mixer_use(GL_MIXER_GPU) where it says true
 *      game_hooks.sprites_due = gl_mixer_sprites      (in place of picture_sprites)
 *      in game_hooks.frame_shown: gl_mixer_frame()    (in place of picture_draw_frame)
 *      then, there or when the frame is done:
 *        if (!gl_mixer_draw(renderer, texture, &place, first))
 *            SDL_UpdateTexture(texture, &place, gl_mixer_cpu_frame() + first, PICTURE_MAX_WIDTH * 4);
 */
#ifndef SEGASONIC_GL_MIXER_H
#define SEGASONIC_GL_MIXER_H

#include "port_sdl.h"    /* (SDL 3, or SDL 3's names over SDL 2: a handheld's, SEGASONIC_SDL2_LAYER) */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Who draws the frames. BOTH: the CPU draws each as well (picture_frame), to compare them */
enum gl_mixer_user { GL_MIXER_CPU, GL_MIXER_GPU, GL_MIXER_BOTH };

/* Why a frame was the CPU's with the GPU in use */
enum gl_mixer_reason
{
	GL_MIXER_WINDOWS,    /* windows whose right edge is left of their left one: video_draw.c takes some rows as empty by
	                        their number of transparent pixels, which only drawing them tells */
	GL_MIXER_FAILED,     /* the GPU's textures or framebuffers failed (the reason in the log) */
	GL_MIXER_REASONS
};

struct gl_mixer_counts
{
	uint64_t drawn;                     /* frames drawn on the GPU */
	uint64_t cpu[GL_MIXER_REASONS];     /* frames it did not draw */
	uint64_t plain;                     /* of 'drawn': mixed by the short programs, with the one that blends, black */
	uint64_t blended;
	uint64_t black;
	uint64_t layers_drawn;              /* layers drawn, and those that were as they had been and stayed */
	uint64_t layers_kept;
};

/* The graphics, as picture_init takes them; starts the sprites' buffers again as picture_init does */
void gl_mixer_graphics(const uint8_t *tiles, size_t tiles_size, const uint8_t *sprites, size_t sprites_size);

/* Builds the shaders on the renderer's GL, once; false where it cannot (the reason in the log) */
bool gl_mixer_open(SDL_Renderer *renderer);

/* Who draws from the next frame on: it changes at any frame, both ways, with nothing lost. The CPU as it starts, and
   always where gl_mixer_open said false */
void gl_mixer_use(enum gl_mixer_user user);

/* What the game calls (game_hooks): the list of sprites goes out; the vertical blank starts */
void gl_mixer_sprites(void);
void gl_mixer_frame(void);

/* The last frame's width: 320, or 416 (the game's, or a port's wider picture) */
int gl_mixer_width(void);

/* Draws the last frame into 'place' of 'texture' (one of the renderer's, ARGB8888), its column 'first' at its left. False:
   the CPU's to draw (gl_mixer_cpu_frame) */
bool gl_mixer_draw(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *place, int first);

/* The last frame drawn by the CPU, as picture_frame gives it, whoever has drawn the others */
const uint32_t *gl_mixer_cpu_frame(void);

/* Draws a picture over 'place' of 'texture' (a frame drawn there): 'pixels' ('row' pixels a row, 0xAARRGGBB) where
   they are not transparent (alpha 0), as the CPU puts a picture over the frame; nothing read back, the picture sent up
   only when it changed. False where it cannot (the caller then reads the frame back) */
bool gl_mixer_overlay(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *place, const uint32_t *pixels,
	int row);

/* Reads 'place' of 'texture' back into 'pixels' ('row' pixels a row), as picture_frame's are: 0x00RRGGBB */
bool gl_mixer_read(SDL_Renderer *renderer, SDL_Texture *texture, const SDL_Rect *place, uint32_t *pixels, int row);

const struct gl_mixer_counts *gl_mixer_counts(void);

#endif
