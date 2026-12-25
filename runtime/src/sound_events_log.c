/**
 *    Name:        sound_events_log.c
 *    Description: the log of the sound layer's events (sound/events_log.h)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "sound/events_log.h"

#include "game/port.h"

#include <stdio.h>
#include <stdlib.h>

static struct
{
	FILE *file;
	unsigned long ticks;
	unsigned long passes;
} events_log;

static void close_log(void)
{
	fprintf(events_log.file, "# ticks %lu passes %lu\n", events_log.ticks, events_log.passes);
	fclose(events_log.file);
}

void sound_log_open(const char *path)
{
	if (!(events_log.file = fopen(path, "w")))
	{
		fprintf(stderr, "Cannot write the sound's events to %s\n", path);
		exit(3);
	}
	atexit(close_log);
}

void sound_log_event(const char *name, const unsigned *values, size_t count)
{
	FILE *const file = events_log.file;

	if (!file)
		return;
	fprintf(file, "%llu %lu %llu %s", (unsigned long long)game_clock_frame(), events_log.ticks,
		(unsigned long long)sound_log_time(), name);
	for (size_t index = 1; index < count; index++)
		fprintf(file, " %X", values[index]);
	fputc('\n', file);
}

void sound_log_tick(void)
{
	events_log.ticks++;
}

void sound_log_pass(void)
{
	events_log.passes++;
}
