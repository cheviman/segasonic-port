/**
 *    Name:        requests.h
 *    Description: what the game asks of the sound program: a sound, and to hold
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game's program writes them into the RAM it shares with the sound program (runtime/src/sound_cpu.c reads them
 *    there); a port that runs the two together hands them over itself.
 */
#ifndef SOUND_REQUESTS_H
#define SOUND_REQUESTS_H

#include <stdbool.h>
#include <stdint.h>

/* The sound asked for: its group (0: none) and its number in it; taken, the group is 0 again */
uint8_t sound_request_group(void);
uint8_t sound_request_number(void);
void sound_request_taken(void);
void sound_requests_clear(void);    /* the program's reset forgets it */

/* While it is set, the program's main loop does nothing */
bool sound_held(void);

#endif
