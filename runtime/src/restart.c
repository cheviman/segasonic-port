/**
 *    Name:        restart.c
 *    Description: the game as at power-on again, for a port that leaves a game without leaving the program
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program starts with all its state 0, as the system gives it. A restart has to leave it the same: a LAN game's
 *    devices start their games from here, some for the first time and some after others.
 */
#include "game.h"
#include "game/port.h"
#include "sound/schedule.h"

#include <string.h>

void game_restart(void)
{
	memset(game, 0, sizeof *game);
	stale_depth = 0;
	current_player = NULL;
	current_object = first_object = object_cursor = last_object = NULL;
	sound_power_on();
	game_power_on();
}
