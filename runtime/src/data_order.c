/**
 *    Name:        data_order.c
 *    Description: the program's data in the host's order (game/data_order.h)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Built with SONIC_DATA_ORDER: on a big-endian host, or on any one to check the map (SONIC_DATA_ORDER_CHECK)
 */
#include "game/data_order.h"

#include "game/data.h"
#include "game/host.h"

typedef struct
{
	size_t at;                       /* into game_data_map */
	uint32_t offset, count;          /* the run read last */
	unsigned width;
} run_reader;

static uint32_t next_number(run_reader *reader)
{
	uint32_t number = 0;
	unsigned shift = 0;
	uint8_t byte;

	do
	{
		byte = game_data_map[reader->at++];
		number |= (uint32_t)(byte & 0x7fu) << shift;
		shift += 7;
	} while (byte & 0x80u);
	return number;
}

/* the next run of the map into 'reader' (zeroed before the first); 0 past the last */
static int next_run(run_reader *reader)
{
	const uint32_t end = reader->offset + reader->count * reader->width;
	uint32_t count;

	if (reader->at >= game_data_map_size)
		return 0;
	reader->offset = end + next_number(reader);
	count = next_number(reader);
	reader->width = count & 1u ? 4 : 2;
	reader->count = count >> 1;
	return 1;
}

#if HOST_BIG_ENDIAN
uint8_t game_data_byte(uint32_t at)
{
	run_reader run = { 0 };

	/* (from the first run on: few of these are read) */
	while (next_run(&run) && run.offset <= at)
	{
		const uint32_t into = at - run.offset;

		if (into < run.count * run.width)
		{
			const uint32_t start = at - into % run.width;

			return game_program[start + run.width - 1u - (at - start)];
		}
	}
	return game_program[at];
}
#endif

void game_data_to_host(void)
{
	static int done;
	run_reader run = { 0 };

	if (done)
		return;
	done = 1;
	while (next_run(&run))
	{
#if HOST_BIG_ENDIAN
		for (uint32_t number = 0; number < run.count; number++)
		{
			uint8_t *value = &game_program[run.offset + number * run.width];

			for (unsigned low = 0, high = run.width - 1u; low < high; low++, high--)
			{
				const uint8_t byte = value[low];

				value[low] = value[high];
				value[high] = byte;
			}
		}
#endif
	}
}
