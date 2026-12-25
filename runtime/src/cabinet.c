/**
 *    Name:        cabinet.c
 *    Description: the cabinet as the game uses it: buttons, trackballs, outputs and random numbers
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/platform.h"
#include "game/port.h"
#include "internal.h"

#include <string.h>

#define PLAYERS 3

struct game_controls game_controls;
struct game_cabinet game_cabinet;

static uint16_t seen_x[PLAYERS], seen_y[PLAYERS];    /* the trackballs' counters at the last read */
static uint32_t random_state;

void cabinet_power_on(void)
{
	memset(&game_controls, 0, sizeof game_controls);
	game_controls.port_a = game_controls.port_b = game_controls.port_c = 0xFFu;
	game_controls.port_e = game_controls.port_f = 0xFFu;
	memset(seen_x, 0, sizeof seen_x);
	memset(seen_y, 0, sizeof seen_y);
	memset(&game_cabinet, 0, sizeof game_cabinet);
	random_state = 0x9D14ABD7u;
}

/* ---- buttons and trackballs ---- */

uint8_t platform_buttons(enum platform_button_port port)
{
	switch (port)
	{
	case PLATFORM_PORT_A: return game_controls.port_a;
	case PLATFORM_PORT_B: return game_controls.port_b;
	case PLATFORM_PORT_E: return game_controls.port_e;
	default: return game_controls.port_f | 0x80u;
	}
}

void platform_input_read(int8_t moved[6])
{
	for (int player = 0; player < PLAYERS; player++)
	{
		moved[2 * player] = (int8_t)(game_controls.trackball_x[player] - seen_x[player]);
		moved[2 * player + 1] = (int8_t)(game_controls.trackball_y[player] - seen_y[player]);
		seen_x[player] = game_controls.trackball_x[player];
		seen_y[player] = game_controls.trackball_y[player];
	}
}

/* ---- outputs ---- */

uint8_t platform_outputs(void)
{
	return game_cabinet.outputs;
}

void platform_outputs_set(uint8_t outputs)
{
	game_cabinet.outputs = outputs;
}

void platform_lamps_set(uint8_t event)
{
	game_cabinet.lamps = event;
}

/* ---- random numbers: MAME's generator for this machine, so that a run is the reference's ---- */

static uint16_t next_random(void)
{
	random_state = 1664525u * random_state + 1013904223u;
	return (uint16_t)(random_state ^ (random_state >> 15));
}

uint16_t platform_random(uint32_t place)
{
	/* an odd place takes the high half of a number and the low half of the next; the last has no next: ones */
	const uint32_t LAST_PLACE = 0x7FFFFu;

	if (place & 1u)
	{
		const uint8_t low = (uint8_t)(next_random() >> 8);

		return (uint16_t)(low | (place == LAST_PLACE ? 0xFF00u : next_random() << 8));
	}
	return next_random();
}
