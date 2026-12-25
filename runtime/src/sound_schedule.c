/**
 *    Name:        sound_schedule.c
 *    Description: when the sound program runs: its tick and its main loop's passes, each at its own rate, up to where
 *                 the game's time is
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The C is the one without the original's time (src/sound/; sound/schedule.h says the rates). It runs whenever
 *    the game's time moves on (game_hooks.time_passes): from its start (sound_reset) once the game lets it run,
 *    then the ticks and passes before that time, each at its own. While the game holds it (sound_held) its
 *    passes do nothing and no tick is taken, as the original's, which holds its interrupts off then.
 */
#include "game/platform.h"
#include "game/port.h"
#include "sound/events_log.h"
#include "sound/layer.h"
#include "sound/program_data.h"
#include "sound/requests.h"
#include "sound/schedule.h"
#include "sound/support.h"

#include <string.h>

/* the sound program's ways in (sound_symbols.txt) */
void sound_reset(void);
void sound_irq(void);
void sound_main_loop(void);

uint64_t sound_time;

static struct
{
	bool started;        /* the game lets it run */
	bool running;
	uint64_t time;       /* it has run up to here */
	uint64_t next_tick;
	uint64_t next_pass;
} schedule;

static void on_time_passes(uint64_t until)
{
	if (!schedule.started)
	{
		if (schedule.time < until)
			schedule.time = until;
		return;
	}
	if (!schedule.running)
	{
		schedule.running = true;
		sound_time = schedule.time;
		schedule.next_tick = schedule.time + SOUND_BOOT_CYCLES + SOUND_TICK_PERIOD;
		schedule.next_pass = schedule.time + SOUND_BOOT_CYCLES + SOUND_PASS_PERIOD;
		sound_reset();
	}
	while (schedule.next_tick < until || schedule.next_pass < until)
	{
		if (schedule.next_tick <= schedule.next_pass)
		{
			sound_time = schedule.next_tick;
			schedule.next_tick += SOUND_TICK_PERIOD;
			if (!sound_held())
				sound_irq();
		}
		else
		{
			sound_time = schedule.next_pass;
			schedule.next_pass += SOUND_PASS_PERIOD;
			sound_main_loop();
		}
	}
	if (schedule.time < until)
		schedule.time = until;
}

void sound_power_on(void)
{
	memset(&schedule, 0, sizeof schedule);
	sound_time = 0;
	sound_requests_clear();
	platform_sound_hold(0);
	sound_layer_power_on();
}

void platform_sound_start(void)
{
	schedule.started = true;
}

uint64_t sound_log_time(void)
{
	return sound_time;
}

/* Hooks the sound program to the game, whose data has to be loaded */
void sound_attach(void)
{
	sound_data_attach();
	game_hooks.time_passes = on_time_passes;
}

/* ---- what the program's C and its data's ask of the runtime ---- */

void copy_from_data(void *place, const uint8_t *source, uint16_t count)
{
	memcpy(place, source, count);
}

void sound_memory_reset(void)
{
	sound_requests_clear();
}
