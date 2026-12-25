/**
 *    Name:        sound_data.c
 *    Description: what the sound program's C has of its runtime however it is run: its tables, and the game's requests
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/data.h"
#include "game/platform.h"
#include "game/port.h"
#include "sound/events_log.h"
#include "sound/program_data.h"
#include "sound/requests.h"
#include "sound/support.h"

#include <stdio.h>

#define SOUND_LINKS 2112    /* room for every table's links */

/* Each table's pointer set to its bytes in the sound's data, then each table of links' pointer moved to an array of
   pointers made from its words (low byte first, as the data has them). A word past the program's own data reads the
   samples there */
void sound_data_attach(void)
{
	static const void *links[SOUND_LINKS];
	size_t used = 0;

	for (size_t index = 0; index < sound_table_count; index++)
		*sound_tables[index].data = &game_sound[sound_tables[index].address];
	for (size_t table = 0; table < sound_link_table_count; table++)
	{
		const uint8_t *const words = *sound_link_tables[table];
		const size_t count = sound_link_table_counts[table];

		if (used + count > SOUND_LINKS)
		{
			if (game_hooks.log)
				game_hooks.log("sound program: no room for its tables of links");
			return;
		}
		for (size_t entry = 0; entry < count; entry++)
			links[used + entry] = &game_sound[words[2 * entry] | words[2 * entry + 1] << 8];
		*sound_link_tables[table] = &links[used];
		used += count;
	}
}

/* ---- the game's side of the program: the sound it asks for, and its hold ---- */

static struct
{
	uint8_t group, number;
	uint8_t held;
} asked;

void platform_sound_command(uint8_t group, uint8_t number)
{
	asked.number = number;
	asked.group = group;
}

void platform_sound_hold(uint8_t hold)
{
	asked.held = hold;
}

void sound_requests_clear(void)
{
	asked.group = asked.number = 0;
}

uint8_t sound_request_group(void)
{
	return asked.group;
}

uint8_t sound_request_number(void)
{
	return asked.number;
}

void sound_request_taken(void)
{
	SOUND_EVENT_NAMED("request", asked.group, asked.number);
	asked.group = 0;
}

bool sound_held(void)
{
	return asked.held != 0;
}

void sound_invalid_jump(uint32_t address)
{
	if (game_hooks.log)
	{
		char message[64];
		snprintf(message, sizeof(message), "sound program: a jump to %04X, past its table", (unsigned)address);
		game_hooks.log(message);
	}
}
