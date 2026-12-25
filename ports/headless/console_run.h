/**
 *    Name:        console_run.h
 *    Description: what the headless has more of with the console game: its actions, its LAN game, its restarts
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 */
#ifndef HEADLESS_CONSOLE_RUN_H
#define HEADLESS_CONSOLE_RUN_H

#include <stdbool.h>
#include <stdint.h>

#define CONSOLE_USAGE " [--actions FILE] [--pace] [--lan-name NAME] [--lan-hashes FILE] [--lan-port N]" \
	" [--lan-loss PERCENT] [--lan-at FRAME:WHAT[:MS]]"

/* argv[*index] taken as an option of the console's (with its value: *index moved on to it): 1; 0, not one of them;
   -1, one that is wrong (said on the standard error) */
int console_run_option(int argc, char **argv, int *index);

/* After the options and game_power_on (the sprites' records are the game's tables): 'wide' is --wide */
void console_run_start(bool wide);
bool console_run_wants_sound(void);    /* a LAN game's, as the window's always runs */

/* A frame's controls: before the script's go on the ports, and after ('frame', counting every restart's) */
void console_run_controls_before(void);
void console_run_controls_after(uint64_t frame);

/* At a frame's end: true when the program has to be left for a restart, which console_run_restart then makes (false:
   none was wanted, the run is over) */
bool console_run_frame_done(uint64_t frame);
bool console_run_restart(void);

void console_run_end(void);

#endif
