/**
 *    Name:        clock.c
 *    Description: the game's time: the events of a frame, one after another while the game waits for the next
 *    Version:     0.1.0
 *    Created:     24-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A frame is 262 lines: the vertical blank starts at line 224 and ends with the frame, and the list of sprites goes
 *    out 50 us into the next one. What the game does between two waits takes no time.
 */
#include "game/platform.h"
#include "game/port.h"

#define LINES_PER_FRAME  262u
#define VISIBLE_LINES    224u

struct game_hooks game_hooks;

static struct
{
	uint64_t now;
	uint64_t frame;    /* whose events come next */
	enum { BLANK_START, BLANK_END, SPRITES_DUE } next;
	uint64_t frames_done;
	void (*vblank_start)(void);
	void (*vblank_end)(void);
} clock;

static uint64_t next_event_time(void)
{
	const uint64_t frame_end = (clock.frame + 1u) * GAME_CLOCK / GAME_FRAME_RATE;

	switch (clock.next)
	{
	case BLANK_START:
		return (clock.frame * LINES_PER_FRAME + VISIBLE_LINES) * GAME_CLOCK / (GAME_FRAME_RATE * LINES_PER_FRAME);
	case BLANK_END:
		return frame_end;
	default:
		return frame_end + GAME_CLOCK / 20000u;
	}
}

static void call(void (*hook)(void))
{
	if (hook)
		hook();
}

static void run_next_event(void)
{
	const uint64_t time = next_event_time();

	if (game_hooks.time_passes)
		game_hooks.time_passes(time);
	clock.now = time;
	switch (clock.next)
	{
	case BLANK_START:
		clock.next = BLANK_END;
		call(game_hooks.frame_shown);
		/* the game reads the trackballs right after the vertical blank ends: what moves now is seen whole then */
		call(game_hooks.controls_update);
		clock.vblank_start();
		break;
	case BLANK_END:
		clock.next = SPRITES_DUE;
		clock.vblank_end();
		break;
	default:
		clock.next = BLANK_START;
		clock.frame++;
		call(game_hooks.sprites_due);
		break;
	}
}

void clock_power_on(void)
{
	clock.now = clock.frame = clock.frames_done = 0;
	clock.next = BLANK_START;
}

void platform_frame_events(void (*vblank_start)(void), void (*vblank_end)(void))
{
	clock.vblank_start = vblank_start;
	clock.vblank_end = vblank_end;
}

void platform_wait_frame(const int8_t *frames_to_wait)
{
	while (*frames_to_wait >= 0)
		run_next_event();
	clock.frames_done++;
	call(game_hooks.frame_done);
}

uint64_t game_time(void)
{
	return clock.now;
}

uint64_t game_clock_frame(void)
{
	return clock.frame;
}

uint64_t game_frames(void)
{
	return clock.frames_done;
}
