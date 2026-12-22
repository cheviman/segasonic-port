/**
 *    Name:        events_log.h
 *    Description: the log of the sound layer's events: what each layer is asked to play, and when
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    With SONIC_SOUND_EVENTS=FILE in the environment, a line for each event of sound/layer.h, in its order:
 *        FRAME TICK TIME NAME ARGUMENTS
 *    the game's frame, the program's ticks so far, the game's cycle (S32_CPU_CLOCK a second), the event's name and its
 *    arguments in hexadecimal; and at the end "# ticks N passes M". Both the game's layer (runtime/src/sound_layer.c)
 *    and the comparison's (sound_layer_chips.c) write it: tools/compare_sound_events.py compares two logs.
 */
#ifndef SOUND_EVENTS_LOG_H
#define SOUND_EVENTS_LOG_H

#include <stddef.h>
#include <stdint.h>

void sound_log_event(const char *name, const unsigned *values, size_t count);
void sound_log_tick(void);
void sound_log_pass(void);

/* when what the program does now happens: each side's (sound_schedule.c, sound_cpu.c) */
uint64_t sound_log_time(void);

/* An event's line, its arguments' list first (the 0 before them: an event may have none) */
#define SOUND_EVENT_NAMED(name, ...) sound_log_event(name, (const unsigned[]){ 0, __VA_ARGS__ }, \
	sizeof((const unsigned[]){ 0, __VA_ARGS__ }) / sizeof(unsigned))
#define SOUND_EVENT(...) SOUND_EVENT_NAMED(__func__, __VA_ARGS__)
#define SOUND_EVENT_NONE() sound_log_event(__func__, NULL, 1)

#endif
