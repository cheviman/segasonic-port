/**
 *    Name:        game.c
 *    Description: starts and runs the game's program, and the stops it can come to
 *    Version:     0.1.0
 *    Created:     11-10-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/port.h"
#include "game/support.h"
#include "internal.h"
#include "video/native.h"

#include <stdio.h>
#include <stdlib.h>

/* the end at a fault. With SONIC_STOP_HERE set it is a crash, so that a debugger says who called */
static GAME_NORETURN void stop_game(void)
{
	fflush(stderr);
	if (getenv("SONIC_STOP_HERE") != NULL)
		*(volatile int *)0 = 0;
	exit(3);
}

GAME_NORETURN void no_data_link(uint32_t link)
{
	fprintf(stderr, "No link of the data: %08X (frame %llu)\n", link, (unsigned long long)game_frames());
	stop_game();
}

GAME_NORETURN void broken_code(const char *function)
{
	fprintf(stderr, "%s: the original's code stops here (frame %llu)\n", function, (unsigned long long)game_frames());
	stop_game();
}

void game_power_on(void)
{
	clock_power_on();
	cabinet_power_on();
	saved_power_on();
	game_tables_attach();
	video_power_on();
}

void game_run(void)
{
	game_entry();
}
