/**
 *    Name:        pace.h
 *    Description: the frames' pace: 60 a second by the clock or by the screen's own refresh, VSYNC, the sound that follows
 *                 the screen, and the watch over a device whose GPU does not keep the pace
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef SEGASONIC_SDL_PACE_H
#define SEGASONIC_SDL_PACE_H

#include "port_sdl.h"

#include <stdbool.h>
#include <stdint.h>

#define PACE_FRAMES_A_SECOND 60    /* (the board's: S32_FRAME_RATE) */

/* VSYNC: each frame shown at the screen's refresh. When the setting changes, and each second (pace_second: the window
   may have gone to another screen). 'sound' is the frames' stream or NULL. Nothing on a game device, whose system has
   its screen's refresh */
void pace_vsync(SDL_Window *window, SDL_Renderer *renderer, SDL_AudioStream *sound, bool on);

/* A game's frame a whole frame's time behind the clock's pace, with VSYNC: not shown, so that it does not wait for the
   screen too. None where the screen has the pace. Once a frame, before it is drawn */
bool pace_behind(void);

/* The end of a frame: waits for its time */
void pace_wait(void);

/* The next frame's time counts from now (a pause's end, the game's start) */
void pace_restart(void);

/* Each frame, its sound given to 'sound': where the screen has the pace the sound plays at the frames' */
void pace_sound(SDL_AudioStream *sound, int bytes_a_frame);

/* ---- something too slow for the machine, and what is lighter in its place ---- */

typedef enum
{
	PACE_AS_IT_IS,    /* nothing to do */
	PACE_LIGHTER,     /* the frames do not come 60 a second: go to the lighter way, which is then measured the same */
	PACE_BACK         /* the lighter way was no quicker: it was not that. Back to the one before, and watch no more */
} pace_advice;

typedef struct
{
	uint64_t sum, means[6], slow;
	uint32_t frames;
	int count, measured;
	bool trying, over;
} pace_watch;

/* A game's frame that took 'taken' of the clock's ticks ('second' of them a second), its wait in it. 'lighter' says
   whether there is a lighter way still. After PACE_LIGHTER, where that keeps the pace or is quicker, the watch goes on
   from it. A zeroed pace_watch starts one */
pace_advice pace_watch_frame(pace_watch *watch, uint64_t taken, uint64_t second, bool lighter);

#endif
