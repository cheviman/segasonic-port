/**
 *    Name:        platform.h
 *    Description: what the game asks of the machine besides the picture: the frames, the controls, the sound, what is kept
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The runtime answers it (runtime/src: clock.c, cabinet.c, saved.c, sound_data.c); a port gives game/port.h what
 *    the machine has.
 */
#ifndef GAME_PLATFORM_H
#define GAME_PLATFORM_H

#include <stdint.h>

/* the game's work for the two events of a frame, which the machine calls during platform_wait_frame: the vertical
   blank's start and its end */
void platform_frame_events(void (*vblank_start)(void), void (*vblank_end)(void));
/* waits for the next frame: until 'frames_to_wait', which the game counts down at the vertical blank's end, is below 0 */
void platform_wait_frame(const int8_t *frames_to_wait);

/* a random number of the machine's, at a place of its table */
uint16_t platform_random(uint32_t place);

/* the controls: a port of buttons (a bit a button, 0 pressed: struct game_controls, game/port.h); each trackball's
   movement since the last read, x then y, the three of them */
enum platform_button_port { PLATFORM_PORT_A, PLATFORM_PORT_B, PLATFORM_PORT_E, PLATFORM_PORT_F };
uint8_t platform_buttons(enum platform_button_port port);
void platform_input_read(int8_t moved[6]);

/* the sound program let run; asked for a sound; held still (1) or let go (0) */
void platform_sound_start(void);
void platform_sound_command(uint8_t group, uint8_t number);
void platform_sound_hold(uint8_t hold);

/* the cabinet's outputs, a bit each (coin counters, the moving seats), and its lamps' events */
uint8_t platform_outputs(void);
void platform_outputs_set(uint8_t outputs);
void platform_lamps_set(uint8_t event);

/* What the machine keeps when it is off. The game has it as these records; how their bytes lie is the platform's. */
struct saved_settings    /* the settings */
{
	uint32_t magic;
	uint16_t rom_stamp;
	uint16_t unused_06;
	uint16_t checksum;
	uint32_t write_count;
	uint8_t advertise_sound;
	uint8_t coins_per_credit;
	uint8_t chute_1_multiplier;
	uint8_t chute_2_multiplier;
	uint8_t bonus_adder;
	uint8_t cabinet_config;
	uint8_t credits_to_start;
	uint8_t unused_15[3];
	uint8_t monitor_flip;
	uint8_t unused_19;
	uint8_t coin_chute_type;
	int8_t coin_number;
	uint8_t unused_1c[4];
	uint8_t difficulty;
	uint8_t unused_21;
	uint8_t initial_vitality;
	uint8_t no_start_buttons;
	uint8_t moving_seat;
	uint8_t cabinet_type;
	int8_t coin_number_individual;
	uint8_t small_large;
	uint8_t unused_28[24];
};

/* reads the settings and their copy, writes them; the checksum of one (from write_count on) */
void platform_settings_load(struct saved_settings *settings, struct saved_settings *backup);
void platform_settings_store(const struct saved_settings *settings, const struct saved_settings *backup);
uint16_t platform_settings_crc(const struct saved_settings *record);

struct saved_bookkeeping    /* coins, games and times, kept twice */
{
	uint16_t coin_credits, service_credits, coin_chutes[3], games;
	uint32_t longest_game, power_on_time;
	uint16_t power_on_time_high;
	uint32_t play_time;
	uint16_t play_time_high;
	uint32_t player_time;
	uint16_t player_time_high;
	uint32_t shortest_game;
	uint16_t rom_stamp, unused_28[2], saved_credits[3], unused_32[7];
};
enum saved_copy { SAVED_BLOCK, SAVED_BACKUP };
void platform_bookkeeping_load(enum saved_copy copy, struct saved_bookkeeping *record);
void platform_bookkeeping_store(enum saved_copy copy, const struct saved_bookkeeping *record);
/* from the game's defaults, its halfwords */
void platform_bookkeeping_defaults(struct saved_bookkeeping *record, const uint16_t *halves);
uint16_t platform_bookkeeping_crc(const struct saved_bookkeeping *record);
/* the checksum kept with the two copies */
uint16_t platform_bookkeeping_checksum(void);
void platform_bookkeeping_checksum_set(uint16_t checksum);

#define SAVED_RANKS 15
struct saved_ranking
{
	struct
	{
		int16_t rings;
		uint8_t character, stages_reached, first_initial, second_initial, third_initial, initials_pad;
	} ranks[SAVED_RANKS];
};
void platform_ranking_load(struct saved_ranking *record);
void platform_ranking_store(const struct saved_ranking *record);
uint16_t platform_ranking_crc(const struct saved_ranking *record);
uint16_t platform_ranking_checksum(void);
void platform_ranking_checksum_set(uint16_t checksum);

/* whether the cabinet was last seen as the moving seat one */
uint8_t platform_saved_moving_seat(void);
void platform_saved_moving_seat_set(uint8_t on);

#endif
