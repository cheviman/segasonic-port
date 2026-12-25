/**
 *    Name:        system/sound.c
 *    Description: the sound the game asks the sound program for: init_sound, play_sound and the sound queue
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* Starts the sound: the queue emptied but for SOUND_RESET_MUSIC, the sound program started and left running,
   output 8 off. */
void init_sound(void)
{
	game->sound_queue_read = 0u;
	game->sound_queue_write = 1u;
	game->sound_queue[0] = SOUND_RESET_MUSIC;
	game->sound_queue[1] = 0u;
	platform_sound_start();
	platform_outputs_set(platform_outputs() & ~8u);
	platform_sound_hold(0u);
}

/* Unused: output 8 on when sound_allowed_byte, game_in_progress or setting_advertise_sound is set;
   init_sound turns it off. */
void turn_output_8_on_if_sound_allowed(void)
{
	if (game->sound_allowed_byte != 0u || game->game_in_progress != 0u || game->setting_advertise_sound != 0u)
		platform_outputs_set(platform_outputs() | 8u);
}

/* Unused: output 8 on, and the coin sound queued, as update_coins does. */
void queue_coin_sound(void)
{
	platform_outputs_set(platform_outputs() | 8u);
	queue_sound(SOUND_COIN);
}

/* Asks for sound sound_id: during a game (game_in_progress) always through queue_sound; outside one only
   when setting_advertise_sound is on and sound_id's bit is set in attract_sound_mask. */
void CONSOLE_ORIGINAL(play_sound)(uint8_t sound_id)
{
	if (game->game_in_progress != 0u)
		queue_sound(sound_id);
	else if (game->setting_advertise_sound != 0u
		&& (attract_sound_mask[sound_id >> 5] & (1u << (sound_id & 31u))) != 0u)
		queue_sound(sound_id);
}

/* Puts sound_id in sound_queue at sound_queue_write and moves it on, wrapping at 32, with no filter (the
   test mode, the coins and the ending use it directly). */
void queue_sound(uint8_t sound_id)
{
	const uint32_t next_write = (game->sound_queue_write + 1u) & 0x1Fu;

	game->sound_queue[game->sound_queue_write] = sound_id;
	game->sound_queue_write = next_write;
}
