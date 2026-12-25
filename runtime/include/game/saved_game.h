/**
 *    Name:        saved_game.h
 *    Description: the game's settings and ranking moved member by member to and from what the platform keeps
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Included at the end of the generated game.h (tools/board_rules.py).
 */
#ifndef GAME_SAVED_GAME_H
#define GAME_SAVED_GAME_H

#include <string.h>
#include "game/platform.h"

/* the game's settings into the record */
static inline void settings_get(struct saved_settings *record)
{
	record->magic = game->eeprom_magic;
	record->rom_stamp = game->eeprom_rom_stamp;
	record->unused_06 = game->eeprom_unused_06;
	record->checksum = game->eeprom_checksum;
	record->write_count = game->eeprom_write_count;
	record->advertise_sound = game->setting_advertise_sound;
	record->coins_per_credit = game->setting_coins_per_credit;
	record->chute_1_multiplier = game->setting_chute_1_multiplier;
	record->chute_2_multiplier = game->setting_chute_2_multiplier;
	record->bonus_adder = game->setting_bonus_adder;
	record->cabinet_config = game->setting_cabinet_config;
	record->credits_to_start = game->setting_credits_to_start;
	memcpy(record->unused_15, game->setting_unused_15, sizeof record->unused_15);
	record->monitor_flip = game->setting_monitor_flip;
	record->unused_19 = game->setting_unused_19;
	record->coin_chute_type = game->setting_coin_chute_type;
	record->coin_number = game->setting_coin_number;
	memcpy(record->unused_1c, game->setting_unused_1c, sizeof record->unused_1c);
	record->difficulty = game->setting_difficulty;
	record->unused_21 = game->setting_unused_21;
	record->initial_vitality = game->setting_initial_vitality;
	record->no_start_buttons = game->setting_no_start_buttons;
	record->moving_seat = game->setting_moving_seat;
	record->cabinet_type = game->setting_cabinet_type;
	record->coin_number_individual = game->setting_coin_number_individual;
	record->small_large = game->setting_small_large;
	memcpy(record->unused_28, game->setting_unused_28, sizeof record->unused_28);
}

/* the record into the game's settings */
static inline void settings_put(const struct saved_settings *record)
{
	game->eeprom_magic = record->magic;
	game->eeprom_rom_stamp = record->rom_stamp;
	game->eeprom_unused_06 = record->unused_06;
	game->eeprom_checksum = record->checksum;
	game->eeprom_write_count = record->write_count;
	game->setting_advertise_sound = record->advertise_sound;
	game->setting_coins_per_credit = record->coins_per_credit;
	game->setting_chute_1_multiplier = record->chute_1_multiplier;
	game->setting_chute_2_multiplier = record->chute_2_multiplier;
	game->setting_bonus_adder = record->bonus_adder;
	game->setting_cabinet_config = record->cabinet_config;
	game->setting_credits_to_start = record->credits_to_start;
	memcpy(game->setting_unused_15, record->unused_15, sizeof record->unused_15);
	game->setting_monitor_flip = record->monitor_flip;
	game->setting_unused_19 = record->unused_19;
	game->setting_coin_chute_type = record->coin_chute_type;
	game->setting_coin_number = record->coin_number;
	memcpy(game->setting_unused_1c, record->unused_1c, sizeof record->unused_1c);
	game->setting_difficulty = record->difficulty;
	game->setting_unused_21 = record->unused_21;
	game->setting_initial_vitality = record->initial_vitality;
	game->setting_no_start_buttons = record->no_start_buttons;
	game->setting_moving_seat = record->moving_seat;
	game->setting_cabinet_type = record->cabinet_type;
	game->setting_coin_number_individual = record->coin_number_individual;
	game->setting_small_large = record->small_large;
	memcpy(game->setting_unused_28, record->unused_28, sizeof record->unused_28);
}

/* the game's copy of the settings into the record */
static inline void backup_get(struct saved_settings *record)
{
	record->magic = game->eeprom_backup;
	record->rom_stamp = game->eeprom_backup_rom_stamp;
	record->unused_06 = game->eeprom_backup_unused_06;
	record->checksum = game->eeprom_backup_checksum;
	record->write_count = game->eeprom_backup_write_count;
	record->advertise_sound = game->backup_setting_advertise_sound;
	record->coins_per_credit = game->backup_setting_coins_per_credit;
	record->chute_1_multiplier = game->backup_setting_chute_1_multiplier;
	record->chute_2_multiplier = game->backup_setting_chute_2_multiplier;
	record->bonus_adder = game->backup_setting_bonus_adder;
	record->cabinet_config = game->backup_setting_cabinet_config;
	record->credits_to_start = game->backup_setting_credits_to_start;
	memcpy(record->unused_15, game->backup_setting_unused_15, sizeof record->unused_15);
	record->monitor_flip = game->backup_setting_monitor_flip;
	record->unused_19 = game->backup_setting_unused_19;
	record->coin_chute_type = game->backup_setting_coin_chute_type;
	record->coin_number = game->backup_setting_coin_number;
	memcpy(record->unused_1c, game->backup_setting_unused_1c, sizeof record->unused_1c);
	record->difficulty = game->backup_setting_difficulty;
	record->unused_21 = game->backup_setting_unused_21;
	record->initial_vitality = game->backup_setting_initial_vitality;
	record->no_start_buttons = game->backup_setting_no_start_buttons;
	record->moving_seat = game->backup_setting_moving_seat;
	record->cabinet_type = game->backup_setting_cabinet_type;
	record->coin_number_individual = game->backup_setting_coin_number_individual;
	record->small_large = game->backup_setting_small_large;
	memcpy(record->unused_28, game->backup_setting_unused_28, sizeof record->unused_28);
}

/* the record into the game's copy of the settings */
static inline void backup_put(const struct saved_settings *record)
{
	game->eeprom_backup = record->magic;
	game->eeprom_backup_rom_stamp = record->rom_stamp;
	game->eeprom_backup_unused_06 = record->unused_06;
	game->eeprom_backup_checksum = record->checksum;
	game->eeprom_backup_write_count = record->write_count;
	game->backup_setting_advertise_sound = record->advertise_sound;
	game->backup_setting_coins_per_credit = record->coins_per_credit;
	game->backup_setting_chute_1_multiplier = record->chute_1_multiplier;
	game->backup_setting_chute_2_multiplier = record->chute_2_multiplier;
	game->backup_setting_bonus_adder = record->bonus_adder;
	game->backup_setting_cabinet_config = record->cabinet_config;
	game->backup_setting_credits_to_start = record->credits_to_start;
	memcpy(game->backup_setting_unused_15, record->unused_15, sizeof record->unused_15);
	game->backup_setting_monitor_flip = record->monitor_flip;
	game->backup_setting_unused_19 = record->unused_19;
	game->backup_setting_coin_chute_type = record->coin_chute_type;
	game->backup_setting_coin_number = record->coin_number;
	memcpy(game->backup_setting_unused_1c, record->unused_1c, sizeof record->unused_1c);
	game->backup_setting_difficulty = record->difficulty;
	game->backup_setting_unused_21 = record->unused_21;
	game->backup_setting_initial_vitality = record->initial_vitality;
	game->backup_setting_no_start_buttons = record->no_start_buttons;
	game->backup_setting_moving_seat = record->moving_seat;
	game->backup_setting_cabinet_type = record->cabinet_type;
	game->backup_setting_coin_number_individual = record->coin_number_individual;
	game->backup_setting_small_large = record->small_large;
	memcpy(game->backup_setting_unused_28, record->unused_28, sizeof record->unused_28);
}

/* the defaults' record, a halfword at a time up to its bytes (the table is eeprom_defaults) */
static inline void settings_defaults(struct saved_settings *record, const uint8_t *table)
{
	const uint16_t *halves = (const uint16_t *)table;

	record->magic = halves[0] | (uint32_t)halves[1] << 16;
	record->rom_stamp = halves[2];
	record->unused_06 = halves[3];
	record->checksum = halves[4];
	record->write_count = halves[5] | (uint32_t)halves[6] << 16;
}

/* the settings alone, from their bytes (eeprom_defaults from its byte 0xE, default_settings) */
static inline void settings_reset(struct saved_settings *record, const uint8_t *bytes)
{
	record->advertise_sound = bytes[0];
	record->coins_per_credit = bytes[1];
	record->chute_1_multiplier = bytes[2];
	record->chute_2_multiplier = bytes[3];
	record->bonus_adder = bytes[4];
	record->cabinet_config = bytes[5];
	record->credits_to_start = bytes[6];
	memcpy(record->unused_15, bytes + 7, sizeof record->unused_15);
	record->monitor_flip = bytes[10];
	record->unused_19 = bytes[11];
	record->coin_chute_type = bytes[12];
	record->coin_number = (int8_t)bytes[13];
	memcpy(record->unused_1c, bytes + 14, sizeof record->unused_1c);
	record->difficulty = bytes[18];
	record->unused_21 = bytes[19];
	record->initial_vitality = bytes[20];
	record->no_start_buttons = bytes[21];
	record->moving_seat = bytes[22];
	record->cabinet_type = bytes[23];
	record->coin_number_individual = (int8_t)bytes[24];
	record->small_large = bytes[25];
	memcpy(record->unused_28, bytes + 26, sizeof record->unused_28);
}

/* the ranking (20CE00) into what is saved, and its checksum */
static inline void ranking_save(void)
{
	const struct ranking_record *records = game->ranking_records;
	struct saved_ranking record;

	for (int i = 0; i < SAVED_RANKS; i++)
	{
		record.ranks[i].rings = records[i].rings;
		record.ranks[i].character = records[i].character;
		record.ranks[i].stages_reached = records[i].stages_reached;
		record.ranks[i].first_initial = records[i].first_initial;
		record.ranks[i].second_initial = records[i].second_initial;
		record.ranks[i].third_initial = records[i].third_initial;
		record.ranks[i].initials_pad = records[i].initials_pad;
	}
	platform_ranking_store(&record);
	platform_ranking_checksum_set(platform_ranking_crc(&record));
}

/* and back, with the checksum written again */
static inline void ranking_restore(const struct saved_ranking *record)
{
	struct ranking_record *records = game->ranking_records;

	for (int i = 0; i < SAVED_RANKS; i++)
	{
		records[i].rings = record->ranks[i].rings;
		records[i].character = record->ranks[i].character;
		records[i].stages_reached = record->ranks[i].stages_reached;
		records[i].first_initial = record->ranks[i].first_initial;
		records[i].second_initial = record->ranks[i].second_initial;
		records[i].third_initial = record->ranks[i].third_initial;
		records[i].initials_pad = record->ranks[i].initials_pad;
	}
	platform_ranking_checksum_set(platform_ranking_crc(record));
}

#endif
