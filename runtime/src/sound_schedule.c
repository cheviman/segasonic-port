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
 *    The C is the one without the original's time (src/sound/; sound/schedule.h says the rates). The board runs it
 *    whenever its time moves on (s32_board.time_passes): from its start (sound_reset) once the I/O chip lets it run,
 *    then the ticks and passes before that time, each at its own. While the game holds it in its RAM (sound_held) its
 *    passes do nothing and no tick is taken, as the original's, which holds its interrupts off then.
 */
#include "sound/chips.h"
#include "sound/events_log.h"
#include "sound/program_data.h"
#include "sound/requests.h"
#include "sound/schedule.h"
#include "sound/support.h"

#include <string.h>

#define CLEARED_BYTES 0x1F00u    /* E000-FEFF of the RAM shared with the game: what the program's reset clears */

/* the sound program's ways in (sound_symbols.txt) */
void sound_reset(void);
void sound_irq(void);
void sound_main_loop(void);

uint64_t sound_time;

static struct
{
	bool held;           /* by the I/O chip */
	bool running;
	uint64_t time;       /* it has run up to here */
	uint64_t next_tick;
	uint64_t next_pass;
} schedule;

static void on_time_passes(uint64_t until)
{
	if (schedule.held)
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

static void on_sound_reset(bool held)
{
	if (held)
		schedule.running = false;
	schedule.held = held;
}

uint64_t sound_log_time(void)
{
	return sound_time;
}

/* Hooks the sound program to the game; s32_board.sound_rom has to be set */
void sound_cpu_attach(void)
{
	sound_data_attach();
	schedule.time = s32_board.cycles;
	s32_board.time_passes = on_time_passes;
	s32_board.sound_reset_changed = on_sound_reset;
}

/* ---- what the program's C and its data's ask of the runtime ---- */

void copy_from_data(void *place, const uint8_t *source, uint16_t count)
{
	memcpy(place, source, count);
}

void sound_memory_reset(void)
{
	memset(s32_board.shared_ram, 0, CLEARED_BYTES);
}

void sound_data_block(int cycles)
{
	(void)cycles;    /* the time is the comparison's */
}

void sound_data_bank(uint8_t port, uint8_t value)
{
	(void)port;    /* a position is a pointer into the whole ROM: no window to map */
	(void)value;
}
