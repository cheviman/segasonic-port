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
#include "sound/events_log.h"
#include "sound/program_data.h"
#include "sound/requests.h"
#include "sound/support.h"

#include <stdio.h>

#define SOUND_LINKS 2112    /* room for every table's links */

/* Each table's pointer set to its bytes in the program ROM, then each table of links' pointer moved to an array of
   pointers made from its words (low byte first, the Z80's order). A word past the ROM's first 40 KB reads the ROM
   there, as the C read it by its address */
void sound_data_attach(void)
{
	static const void *links[SOUND_LINKS];
	size_t used = 0;

	for (size_t index = 0; index < sound_table_count; index++)
		*sound_tables[index].data = &s32_board.sound_rom[sound_tables[index].address];
	for (size_t table = 0; table < sound_link_table_count; table++)
	{
		const uint8_t *const words = *sound_link_tables[table];
		const size_t count = sound_link_table_counts[table];

		if (used + count > SOUND_LINKS)
		{
			if (s32_board.log)
				s32_board.log("sound program: no room for its tables of links");
			return;
		}
		for (size_t entry = 0; entry < count; entry++)
			links[used + entry] = &s32_board.sound_rom[words[2 * entry] | words[2 * entry + 1] << 8];
		*sound_link_tables[table] = &links[used];
		used += count;
	}
}

/* ---- the game's side of the program: its request and its hold, which the V60 writes into the shared RAM ---- */

#define REQUEST_NUMBER 0xE700u
#define REQUEST_GROUP  0xE701u
#define HOLD           0xFFFFu

uint8_t sound_request_group(void)
{
	return SOUND_RAM8(REQUEST_GROUP);
}

uint8_t sound_request_number(void)
{
	return SOUND_RAM8(REQUEST_NUMBER);
}

void sound_request_taken(void)
{
	SOUND_EVENT_NAMED("request", SOUND_RAM8(REQUEST_GROUP), SOUND_RAM8(REQUEST_NUMBER));
	SOUND_RAM8(REQUEST_GROUP) = 0;
}

bool sound_held(void)
{
	return SOUND_RAM8(HOLD) != 0;
}

void sound_invalid_jump(uint32_t address)
{
	if (s32_board.log)
	{
		char message[64];
		snprintf(message, sizeof(message), "sound program: a jump to %04X, past its table", (unsigned)address);
		s32_board.log(message);
	}
}
