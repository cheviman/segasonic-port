/**
 *    Name:        port.h
 *    Description: what a port gives the game (controls, hooks, what was saved) and what it runs
 *    Version:     0.1.0
 *    Created:     24-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A port loads the assets (game/data.h), starts the picture (video/picture.h) and the sound (sound/schedule.h), sets
 *    its hooks, calls game_power_on, gives back what it kept (game_saved_put) and calls game_run, which does not come
 *    back: the port leaves it from its frame_done hook, with longjmp.
 *
 *    The game takes no time: when it waits for a frame, the clock goes from one of the frame's events to the next
 *    (runtime/src/clock.c). The port paces the frames in frame_done.
 */
#ifndef GAME_PORT_H
#define GAME_PORT_H

#include <stddef.h>
#include <stdint.h>
#include "game/controls.h"

#ifdef __cplusplus
extern "C" {
#endif

#define GAME_CLOCK       16107950u    /* the game's time: ticks a second */
#define GAME_FRAME_RATE  60

/* What the game calls, NULL for what a port does not need */
struct game_hooks
{
	void (*frame_shown)(void);            /* the frame is drawn and shown: the vertical blank starts */
	void (*controls_update)(void);        /* then game_controls takes what is pressed */
	void (*sprites_due)(void);            /* the list of sprites goes out, just after the frame starts */
	void (*time_passes)(uint64_t until);  /* the time is about to move on: the sound runs up to 'until' */
	void (*frame_done)(void);             /* the game finished a frame */
	void (*log)(const char *message);
};
extern struct game_hooks game_hooks;

extern struct game_controls game_controls;

/* The cabinet's outputs as the game last set them */
struct game_cabinet
{
	uint8_t outputs;    /* bits 0-1 the coin counters, 2-3 the moving seats of players 1 and 2 */
	uint8_t lamps;      /* the last event sent to the lamps */
};
extern struct game_cabinet game_cabinet;

void game_power_on(void);
void game_run(void);

/* The port's: everything as at power-on again (game_power_on, the game's state and the sound's too), after game_run was
   left */
void game_restart(void);

uint64_t game_time(void);            /* in ticks of GAME_CLOCK, from the power-on */
uint64_t game_clock_frame(void);     /* the frame whose events come next */
uint64_t game_frames(void);          /* frames the game finished */

/* What the cabinet kept when it was off, as bytes for a file: the settings and their copy, then the bookkeeping, its
   copy and the ranking. A port reads them when game_saved_changed says so (it says so once) and gives them back after
   game_power_on; 'size' may be GAME_SAVED_SETTINGS, the settings alone */
#define GAME_SAVED_SETTINGS  0x80u
#define GAME_SAVED_BYTES     0x180u
int game_saved_changed(void);
void game_saved_get(uint8_t bytes[GAME_SAVED_BYTES]);
void game_saved_put(const uint8_t *bytes, size_t size);

#ifdef __cplusplus
}
#endif

#endif
