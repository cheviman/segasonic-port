/**
 *    Name:        jingle.c
 *    Description: a MIDI message put in the sound program's queue, for the console's jingle
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Apart from console.c: the sound program's names (sound.h) and the game's (game.h) are two programs'.
 */
#include "sound.h"

#include "jingle.h"

void console_midi_message(uint8_t status, uint8_t first, uint8_t second, int bytes)
{
	const uint8_t message[3] = { status, first, second };
	int i;

	for (i = 0; i < bytes; i++)
		sound->midi_queue[sound->midi_queue_write++] = message[i];    /* (256 bytes round, as its 8-bit place) */
	sound->midi_queue_count++;
}
