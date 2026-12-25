/**
 *    Name:        schedule.h
 *    Description: when the sound program runs: its tick and its main loop's passes, each at a fixed rate
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The times are the game's (game_time, GAME_CLOCK a second: game/port.h).
 */
#ifndef SOUND_SCHEDULE_H
#define SOUND_SCHEDULE_H

#include <stdint.h>

/* The tick (sound_irq) moves the music on: 8053975 / 144 / (1024 - 0x3EF) a second (3290), 2448 of 8053975 Hz, two
   of the game's cycles each */
#define SOUND_TICK_PERIOD 4896u
/* A pass of the main loop (sound_main_loop) takes a request and a MIDI message and moves one synthesizer voice's
   vibrato on (each voice's once every 12 passes: the vibrato has no timer of its own, the passes are it). The
   original's passes followed one another as fast as the processor went: here they are 6 a tick (16 540 a second).
   The comparison's events log (tools/compare_sound_events.py) says what the original's program did */
#define SOUND_PASS_PERIOD 816u
/* The sampled voices' streaming turn, one voice each time: 144 * (1024 - 0x399) of 8053975 Hz (543 a second) */
#define SOUND_TURN_PERIOD 29664u
/* From the program's start to its first tick and pass: what its reset takes (the clearing of its memories) */
#define SOUND_BOOT_CYCLES 3852000u

/* When what the program does now happens */
extern uint64_t sound_time;

/* Hooks the sound program to the game, whose data has to be loaded */
void sound_attach(void);

/* The sound as at power-on: the program not started, no voice, no sample waiting (game_restart's) */
void sound_power_on(void);

#endif
