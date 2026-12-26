/**
 *    Name:        pace.c
 *    Description: the frames' pace (pace.h)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    As outrunners-port's window has it. On a screen within half a percent of 60 Hz or a multiple of it (59.94, 119.88,
 *    120 Hz) with VSYNC each frame stays as many refreshes, and the screen paces the game: no frame left out, none shown
 *    twice more than the others, and the sound follows (pace_sound). On another (75, 144 Hz) the game keeps its own
 *    pace, 60 frames a second by the clock, and the screen shows them as they come.
 */
#include "pace.h"

#include <stdio.h>
#include <string.h>
#ifdef SEGASONIC_WINDOW_TEST
#include "window_test.h"
#endif

static uint64_t next_frame;      /* performance counter value the next frame waits for */
static bool vsync_on;            /* the renderer shows each frame at the screen's refresh */
static int screen_paced;         /* the refreshes each frame stays where the screen paces them; 0: the clock does */
static int screen_pace_lost;     /* those, while the clock has the pace of a machine late for them (pace_wait) */
static uint32_t frames_in_time;  /* the frames since one was left out */
#ifndef SEGASONIC_HANDHELD
static SDL_AudioStream *following;    /* the sound at the screen's pace (pace_sound) */
#endif

void pace_restart(void)
{
	next_frame = SDL_GetPerformanceCounter();
}

/* The sound back at the clock's pace */
static void sound_at_the_clocks(void)
{
#ifndef SEGASONIC_HANDHELD
	if (following)
		SDL_SetAudioStreamFrequencyRatio(following, 1.0f);
	following = NULL;
#endif
}

void pace_vsync(SDL_Window *window, SDL_Renderer *renderer, SDL_AudioStream *sound, bool on)
{
#ifndef SEGASONIC_HANDHELD
	static int interval = -1;
	static float shown_hz;
	const SDL_DisplayMode *const mode = window ? SDL_GetCurrentDisplayMode(SDL_GetDisplayForWindow(window)) : NULL;
#ifdef SEGASONIC_WINDOW_TEST
	const float hz = mode ? window_test_screen(mode->refresh_rate) : 0.0f;
#else
	const float hz = mode ? mode->refresh_rate : 0.0f;
#endif
	const int refreshes = (int)(hz / PACE_FRAMES_A_SECOND + 0.5f);
	int wanted = on ? 1 : 0, paced = 0;

	if (!renderer)
		return;
	if (on && refreshes >= 1 && refreshes <= 4 && SDL_fabsf(hz - (float)(refreshes * PACE_FRAMES_A_SECOND))
		<= (float)(refreshes * PACE_FRAMES_A_SECOND) * 0.005f)
		wanted = paced = refreshes;
	if (wanted == interval && hz == shown_hz)
		return;
	interval = wanted;
	shown_hz = hz;
	if (wanted > 1 && !SDL_SetRenderVSync(renderer, wanted))
	{
		wanted = 1;    /* (the renderer takes no interval but each refresh: the clock paces the frames) */
		paced = 0;
	}
	vsync_on = SDL_SetRenderVSync(renderer, wanted) && wanted != 0;
	screen_paced = vsync_on ? paced : 0;
	screen_pace_lost = 0;
	if (sound && !screen_paced)
		sound_at_the_clocks();
	if (vsync_on)
		fprintf(stderr, screen_paced ? "vsync: on, the screen at %.2f Hz paces the frames, %d refreshes each\n"
			: "vsync: on, the screen at %.2f Hz, the frames at the clock's pace\n", hz, screen_paced);
	else
		fprintf(stderr, "vsync: off\n");
#else
	(void)window, (void)renderer, (void)sound, (void)on;    /* (nor has SDL 2.0.12 a SDL_SetRenderVSync) */
#endif
}

/* (None is left out where the screen paces the game: the next frame would have to do two frames' work in one refresh, so
   on a machine near its limit it came late too, and so on: outrunners-port's issue 86) */
bool pace_behind(void)
{
	const bool behind = vsync_on && !screen_paced
		&& SDL_GetPerformanceCounter() > next_frame + SDL_GetPerformanceFrequency() / PACE_FRAMES_A_SECOND;

	frames_in_time = behind ? 0 : frames_in_time + 1;
	return behind;
}

void pace_wait(void)
{
	static uint32_t frames, late;    /* (the screen's pace: the frames counted, those late for their refresh) */
	const uint64_t frequency = SDL_GetPerformanceFrequency();
	uint64_t now = SDL_GetPerformanceCounter();

	/* the screen paces the frames: its refresh held this one at SDL_RenderPresent. Not when the frame came in less than
	   half its time (the swap chain filling up, a window the system does not show, the pause's still picture): the clock
	   waits for it then */
	if (screen_paced && now - next_frame >= frequency / (PACE_FRAMES_A_SECOND * 2))
	{
		/* a frame that missed its refresh waits for the next one, half the pace: a machine that misses them (8 of the
		   last 120 frames) gets the clock's pace, its late frames left out (pace_behind), until its frames are in time
		   again (below) */
		late += now - next_frame > frequency * 3 / (PACE_FRAMES_A_SECOND * 2) ? 1u : 0u;
		if (++frames == 120)
			frames = late = 0;
		else if (late == 8)
		{
			screen_pace_lost = screen_paced;
			screen_paced = 0;
			frames = late = 0;
			frames_in_time = 0;
			sound_at_the_clocks();
			fprintf(stderr, "vsync: frames late for the screen's refresh, the frames at the clock's pace\n");
		}
		next_frame = now;
		return;
	}
	next_frame += frequency / PACE_FRAMES_A_SECOND;
	if (now > next_frame + frequency / 4)
		next_frame = now;    /* far behind (the window was moved, the machine was busy): start over */
	/* asleep until its time, as near as the system's timer has it (half a millisecond on Windows): a loop that looked at the
	   clock for the last one or two, as this was, took a twentieth of a core for nothing. The next frame's time does not
	   move with it */
	while ((now = SDL_GetPerformanceCounter()) < next_frame)
		SDL_DelayNS((next_frame - now) * SDL_NS_PER_SECOND / frequency);
	/* two seconds with no frame left out: what was too much for the machine is over (another page, PIXELS or WIDE
	   changed), and the screen has the pace back */
	if (screen_pace_lost && frames_in_time >= 120)
	{
		screen_paced = screen_pace_lost;
		screen_pace_lost = 0;
		next_frame = now;
		fprintf(stderr, "vsync: the frames in time again, at the screen's pace\n");
	}
}

/* (a little faster or slower as its queue grows or shrinks around 3 frames, by half a percent at most, which no ear
   hears: 59.94 Hz takes a tenth of one, so that the device neither runs out of it nor falls behind) */
void pace_sound(SDL_AudioStream *sound, int bytes_a_frame)
{
#ifndef SEGASONIC_HANDHELD
	static float queued;    /* (the queue, smoothed: the device takes it by blocks) */
	const float wanted = (float)(bytes_a_frame * 3);
	float ratio;

	if (!sound || !screen_paced)
		return;
	if (following != sound)
		queued = wanted;
	following = sound;
	queued += ((float)SDL_GetAudioStreamQueued(sound) - queued) / 32.0f;
	ratio = 1.0f + 0.005f * (queued - wanted) / wanted;
	SDL_SetAudioStreamFrequencyRatio(sound, SDL_clamp(ratio, 0.995f, 1.005f));
#else
	(void)sound, (void)bytes_a_frame;
#endif
}

/* ---- something too slow for the machine ---- */

#define WATCH_FRAMES   40     /* the frames a measure takes */
#define WATCH_SLOW     6      /* the measures in a row under the pace that say it is not kept: four seconds at 60 a second,
                                 so that a hitch, a second of them even, is not taken for it */
#define WATCH_COMPARED 3      /* the measures of the lighter way: two seconds */
#define WATCH_FROM     300    /* the first frames, not measured: the shaders made, the graphics sent up */
#define WATCH_SETTLE   30     /* the first ones of the lighter way, not measured: the other's last */

/* The middle one of some measures (which it puts in order): a hitch in one of them does not count */
static uint64_t middle_measure(uint64_t *means, int count)
{
	for (int index = 1; index < count; index++)
		for (int at = index; at > 0 && means[at] < means[at - 1]; at--)
		{
			const uint64_t longer = means[at - 1];

			means[at - 1] = means[at];
			means[at] = longer;
		}
	return means[count / 2];
}

pace_advice pace_watch_frame(pace_watch *watch, uint64_t taken, uint64_t second, bool lighter)
{
	const uint64_t kept = second * 103 / (PACE_FRAMES_A_SECOND * 100);    /* (a frame's time and 3 in 100 more) */
	uint64_t mean;

	if (watch->over || (!watch->trying && !lighter))
		return PACE_AS_IT_IS;
	/* (a frame of over a quarter of a second is the pause, the app in the background or a load) */
	if (watch->frames < (watch->trying ? WATCH_SETTLE : WATCH_FROM) + 0u)
	{
		watch->frames++;
		return PACE_AS_IT_IS;
	}
	if (taken > second / 4)
		return PACE_AS_IT_IS;
	/* with its wait in it, a late frame the next ones make up for is no loss of pace: at 60 a second the mean is a
	   frame's time however uneven they are, and longer only where the machine does not keep up */
	watch->sum += taken;
	if (++watch->count < WATCH_FRAMES)
		return PACE_AS_IT_IS;
	mean = watch->sum / WATCH_FRAMES;
	watch->sum = 0;
	watch->count = 0;
	if (!watch->trying && mean <= kept)
		watch->measured = 0;
	else
		watch->means[watch->measured++] = mean;
	if (watch->measured < (watch->trying ? WATCH_COMPARED : WATCH_SLOW))
		return PACE_AS_IT_IS;
	mean = middle_measure(watch->means, watch->measured);
	watch->measured = 0;
	watch->frames = 0;
	if (!watch->trying)
	{
		watch->slow = mean;
		watch->trying = true;
		return PACE_LIGHTER;
	}
	watch->trying = false;
	if (mean <= kept || mean < watch->slow * 95 / 100)
		return PACE_AS_IT_IS;    /* (it stays, and is watched as the one before it) */
	watch->over = true;
	return PACE_BACK;
}
