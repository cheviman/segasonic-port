/**
 *    Name:        saved.c
 *    Description: what the cabinet keeps when it is off: the settings, the bookkeeping and the ranking
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game has them as records (game/platform.h). Their bytes, low one first on any host, are what the checksums go
 *    over and what a port keeps in a file (game/port.h).
 */
#include "game/platform.h"
#include "game/port.h"
#include "internal.h"

#include <string.h>

#define SETTINGS_BYTES     0x40u
#define BOOKKEEPING_BYTES  0x40u
#define RANKING_BYTES      (8u * SAVED_RANKS)

/* where each is in a port's file, after the two settings: as the cabinet's battery kept them */
#define BOOKKEEPING_CHECKSUM_AT  (GAME_SAVED_SETTINGS + 0x00u)
#define BOOKKEEPING_AT           (GAME_SAVED_SETTINGS + 0x02u)
#define BOOKKEEPING_BACKUP_AT    (GAME_SAVED_SETTINGS + 0x42u)
#define RANKING_AT               (GAME_SAVED_SETTINGS + 0x82u)
#define RANKING_CHECKSUM_AT      (GAME_SAVED_SETTINGS + 0xFAu)
#define MOVING_SEAT_AT           (GAME_SAVED_SETTINGS + 0xFEu)

static struct
{
	struct saved_settings settings, settings_backup;
	uint16_t bookkeeping_checksum;
	struct saved_bookkeeping bookkeeping[2];    /* enum saved_copy */
	struct saved_ranking ranking;
	uint16_t ranking_checksum;
	uint8_t moving_seat;
	int changed;
} saved;

/* ---- records and their bytes ---- */

static void put16(uint8_t *at, uint16_t value)
{
	at[0] = (uint8_t)value;
	at[1] = (uint8_t)(value >> 8);
}

static void put32(uint8_t *at, uint32_t value)
{
	put16(at, (uint16_t)value);
	put16(at + 2, (uint16_t)(value >> 16));
}

static uint16_t get16(const uint8_t *at)
{
	return (uint16_t)(at[0] | at[1] << 8);
}

static uint32_t get32(const uint8_t *at)
{
	return get16(at) | (uint32_t)get16(at + 2) << 16;
}

/* CRC-16 (polynomial 0x1021, the register seeded with DE BD EB), with 8 more shifts at the end */
static uint16_t saved_crc(const uint8_t *bytes, size_t count)
{
	uint32_t crc = 0xDEBDEB00u;

	for (size_t i = 0; i <= count; i++)
	{
		if (i < count)
			crc = (crc & ~0xFFu) | bytes[i];
		for (int bit = 0; bit < 8; bit++)
			crc = crc & 0x80000000u ? (crc << 1) ^ 0x10210000u : crc << 1;
	}
	return (uint16_t)(crc >> 16);
}

static void settings_bytes(const struct saved_settings *record, uint8_t bytes[0x40])
{
	put32(bytes + 0x00, record->magic);
	put16(bytes + 0x04, record->rom_stamp);
	put16(bytes + 0x06, record->unused_06);
	put16(bytes + 0x08, record->checksum);
	put32(bytes + 0x0A, record->write_count);
	bytes[0x0E] = (uint8_t)record->advertise_sound;
	bytes[0x0F] = (uint8_t)record->coins_per_credit;
	bytes[0x10] = (uint8_t)record->chute_1_multiplier;
	bytes[0x11] = (uint8_t)record->chute_2_multiplier;
	bytes[0x12] = (uint8_t)record->bonus_adder;
	bytes[0x13] = (uint8_t)record->cabinet_config;
	bytes[0x14] = (uint8_t)record->credits_to_start;
	memcpy(bytes + 0x15, record->unused_15, sizeof record->unused_15);
	bytes[0x18] = (uint8_t)record->monitor_flip;
	bytes[0x19] = (uint8_t)record->unused_19;
	bytes[0x1A] = (uint8_t)record->coin_chute_type;
	bytes[0x1B] = (uint8_t)record->coin_number;
	memcpy(bytes + 0x1C, record->unused_1c, sizeof record->unused_1c);
	bytes[0x20] = (uint8_t)record->difficulty;
	bytes[0x21] = (uint8_t)record->unused_21;
	bytes[0x22] = (uint8_t)record->initial_vitality;
	bytes[0x23] = (uint8_t)record->no_start_buttons;
	bytes[0x24] = (uint8_t)record->moving_seat;
	bytes[0x25] = (uint8_t)record->cabinet_type;
	bytes[0x26] = (uint8_t)record->coin_number_individual;
	bytes[0x27] = (uint8_t)record->small_large;
	memcpy(bytes + 0x28, record->unused_28, sizeof record->unused_28);
}

static void settings_record(struct saved_settings *record, const uint8_t bytes[0x40])
{
	record->magic = get32(bytes + 0x00);
	record->rom_stamp = get16(bytes + 0x04);
	record->unused_06 = get16(bytes + 0x06);
	record->checksum = get16(bytes + 0x08);
	record->write_count = get32(bytes + 0x0A);
	record->advertise_sound = (uint8_t)bytes[0x0E];
	record->coins_per_credit = (uint8_t)bytes[0x0F];
	record->chute_1_multiplier = (uint8_t)bytes[0x10];
	record->chute_2_multiplier = (uint8_t)bytes[0x11];
	record->bonus_adder = (uint8_t)bytes[0x12];
	record->cabinet_config = (uint8_t)bytes[0x13];
	record->credits_to_start = (uint8_t)bytes[0x14];
	memcpy(record->unused_15, bytes + 0x15, sizeof record->unused_15);
	record->monitor_flip = (uint8_t)bytes[0x18];
	record->unused_19 = (uint8_t)bytes[0x19];
	record->coin_chute_type = (uint8_t)bytes[0x1A];
	record->coin_number = (int8_t)bytes[0x1B];
	memcpy(record->unused_1c, bytes + 0x1C, sizeof record->unused_1c);
	record->difficulty = (uint8_t)bytes[0x20];
	record->unused_21 = (uint8_t)bytes[0x21];
	record->initial_vitality = (uint8_t)bytes[0x22];
	record->no_start_buttons = (uint8_t)bytes[0x23];
	record->moving_seat = (uint8_t)bytes[0x24];
	record->cabinet_type = (uint8_t)bytes[0x25];
	record->coin_number_individual = (int8_t)bytes[0x26];
	record->small_large = (uint8_t)bytes[0x27];
	memcpy(record->unused_28, bytes + 0x28, sizeof record->unused_28);
}

static void bookkeeping_bytes(const struct saved_bookkeeping *record, uint8_t bytes[0x40])
{
	put16(bytes + 0x00, record->coin_credits);
	put16(bytes + 0x02, record->service_credits);
	put16(bytes + 0x04, record->coin_chutes[0]);
	put16(bytes + 0x06, record->coin_chutes[1]);
	put16(bytes + 0x08, record->coin_chutes[2]);
	put16(bytes + 0x0A, record->games);
	put32(bytes + 0x0C, record->longest_game);
	put32(bytes + 0x10, record->power_on_time);
	put16(bytes + 0x14, record->power_on_time_high);
	put32(bytes + 0x16, record->play_time);
	put16(bytes + 0x1A, record->play_time_high);
	put32(bytes + 0x1C, record->player_time);
	put16(bytes + 0x20, record->player_time_high);
	put32(bytes + 0x22, record->shortest_game);
	put16(bytes + 0x26, record->rom_stamp);
	put16(bytes + 0x28, record->unused_28[0]);
	put16(bytes + 0x2A, record->unused_28[1]);
	put16(bytes + 0x2C, record->saved_credits[0]);
	put16(bytes + 0x2E, record->saved_credits[1]);
	put16(bytes + 0x30, record->saved_credits[2]);
	put16(bytes + 0x32, record->unused_32[0]);
	put16(bytes + 0x34, record->unused_32[1]);
	put16(bytes + 0x36, record->unused_32[2]);
	put16(bytes + 0x38, record->unused_32[3]);
	put16(bytes + 0x3A, record->unused_32[4]);
	put16(bytes + 0x3C, record->unused_32[5]);
	put16(bytes + 0x3E, record->unused_32[6]);
}

static void bookkeeping_record(struct saved_bookkeeping *record, const uint8_t bytes[0x40])
{
	record->coin_credits = get16(bytes + 0x00);
	record->service_credits = get16(bytes + 0x02);
	record->coin_chutes[0] = get16(bytes + 0x04);
	record->coin_chutes[1] = get16(bytes + 0x06);
	record->coin_chutes[2] = get16(bytes + 0x08);
	record->games = get16(bytes + 0x0A);
	record->longest_game = get32(bytes + 0x0C);
	record->power_on_time = get32(bytes + 0x10);
	record->power_on_time_high = get16(bytes + 0x14);
	record->play_time = get32(bytes + 0x16);
	record->play_time_high = get16(bytes + 0x1A);
	record->player_time = get32(bytes + 0x1C);
	record->player_time_high = get16(bytes + 0x20);
	record->shortest_game = get32(bytes + 0x22);
	record->rom_stamp = get16(bytes + 0x26);
	record->unused_28[0] = get16(bytes + 0x28);
	record->unused_28[1] = get16(bytes + 0x2A);
	record->saved_credits[0] = get16(bytes + 0x2C);
	record->saved_credits[1] = get16(bytes + 0x2E);
	record->saved_credits[2] = get16(bytes + 0x30);
	record->unused_32[0] = get16(bytes + 0x32);
	record->unused_32[1] = get16(bytes + 0x34);
	record->unused_32[2] = get16(bytes + 0x36);
	record->unused_32[3] = get16(bytes + 0x38);
	record->unused_32[4] = get16(bytes + 0x3A);
	record->unused_32[5] = get16(bytes + 0x3C);
	record->unused_32[6] = get16(bytes + 0x3E);
}

/* ---- the ranking: 8 bytes a place, rings, character, stages, the three letters and a byte ---- */

static void ranking_bytes(const struct saved_ranking *record, uint8_t bytes[8 * SAVED_RANKS])
{
	for (int i = 0; i < SAVED_RANKS; i++, bytes += 8)
	{
		put16(bytes, (uint16_t)record->ranks[i].rings);
		bytes[2] = record->ranks[i].character;
		bytes[3] = record->ranks[i].stages_reached;
		bytes[4] = record->ranks[i].first_initial;
		bytes[5] = record->ranks[i].second_initial;
		bytes[6] = record->ranks[i].third_initial;
		bytes[7] = record->ranks[i].initials_pad;
	}
}

static void ranking_record(struct saved_ranking *record, const uint8_t *bytes)
{
	for (int i = 0; i < SAVED_RANKS; i++, bytes += 8)
	{
		record->ranks[i].rings = (int16_t)get16(bytes);
		record->ranks[i].character = bytes[2];
		record->ranks[i].stages_reached = bytes[3];
		record->ranks[i].first_initial = bytes[4];
		record->ranks[i].second_initial = bytes[5];
		record->ranks[i].third_initial = bytes[6];
		record->ranks[i].initials_pad = bytes[7];
	}
}

/* ---- what the game asks ---- */

void platform_settings_load(struct saved_settings *settings, struct saved_settings *backup)
{
	*settings = saved.settings;
	*backup = saved.settings_backup;
}

void platform_settings_store(const struct saved_settings *settings, const struct saved_settings *backup)
{
	saved.settings = *settings;
	saved.settings_backup = *backup;
	saved.changed = 1;
}

uint16_t platform_settings_crc(const struct saved_settings *record)
{
	uint8_t bytes[SETTINGS_BYTES];

	settings_bytes(record, bytes);
	return saved_crc(bytes + 0x0A, SETTINGS_BYTES - 0x0A);
}

void platform_bookkeeping_load(enum saved_copy copy, struct saved_bookkeeping *record)
{
	*record = saved.bookkeeping[copy];
}

void platform_bookkeeping_store(enum saved_copy copy, const struct saved_bookkeeping *record)
{
	saved.bookkeeping[copy] = *record;
	saved.changed = 1;
}

void platform_bookkeeping_defaults(struct saved_bookkeeping *record, const uint16_t *halves)
{
	uint8_t bytes[BOOKKEEPING_BYTES];

	for (unsigned i = 0; i < BOOKKEEPING_BYTES / 2u; i++)
		put16(bytes + 2 * i, halves[i]);
	bookkeeping_record(record, bytes);
}

uint16_t platform_bookkeeping_crc(const struct saved_bookkeeping *record)
{
	uint8_t bytes[BOOKKEEPING_BYTES];

	bookkeeping_bytes(record, bytes);
	return saved_crc(bytes, sizeof bytes);
}

uint16_t platform_bookkeeping_checksum(void)
{
	return saved.bookkeeping_checksum;
}

void platform_bookkeeping_checksum_set(uint16_t checksum)
{
	saved.bookkeeping_checksum = checksum;
}

void platform_ranking_load(struct saved_ranking *record)
{
	*record = saved.ranking;
}

void platform_ranking_store(const struct saved_ranking *record)
{
	saved.ranking = *record;
	saved.changed = 1;
}

uint16_t platform_ranking_crc(const struct saved_ranking *record)
{
	uint8_t bytes[RANKING_BYTES];

	ranking_bytes(record, bytes);
	return saved_crc(bytes, sizeof bytes);
}

uint16_t platform_ranking_checksum(void)
{
	return saved.ranking_checksum;
}

void platform_ranking_checksum_set(uint16_t checksum)
{
	saved.ranking_checksum = checksum;
}

uint8_t platform_saved_moving_seat(void)
{
	return saved.moving_seat;
}

void platform_saved_moving_seat_set(uint8_t on)
{
	saved.moving_seat = on;
}

/* ---- a port's file ---- */

int game_saved_changed(void)
{
	const int changed = saved.changed;

	saved.changed = 0;
	return changed;
}

void game_saved_get(uint8_t bytes[GAME_SAVED_BYTES])
{
	memset(bytes, 0, GAME_SAVED_BYTES);
	settings_bytes(&saved.settings, bytes);
	settings_bytes(&saved.settings_backup, bytes + SETTINGS_BYTES);
	put16(bytes + BOOKKEEPING_CHECKSUM_AT, saved.bookkeeping_checksum);
	bookkeeping_bytes(&saved.bookkeeping[SAVED_BLOCK], bytes + BOOKKEEPING_AT);
	bookkeeping_bytes(&saved.bookkeeping[SAVED_BACKUP], bytes + BOOKKEEPING_BACKUP_AT);
	ranking_bytes(&saved.ranking, bytes + RANKING_AT);
	put16(bytes + RANKING_CHECKSUM_AT, saved.ranking_checksum);
	bytes[MOVING_SEAT_AT] = saved.moving_seat;
}

void game_saved_put(const uint8_t *bytes, size_t size)
{
	if (size >= GAME_SAVED_SETTINGS)
	{
		settings_record(&saved.settings, bytes);
		settings_record(&saved.settings_backup, bytes + SETTINGS_BYTES);
	}
	if (size >= GAME_SAVED_BYTES)
	{
		saved.bookkeeping_checksum = get16(bytes + BOOKKEEPING_CHECKSUM_AT);
		bookkeeping_record(&saved.bookkeeping[SAVED_BLOCK], bytes + BOOKKEEPING_AT);
		bookkeeping_record(&saved.bookkeeping[SAVED_BACKUP], bytes + BOOKKEEPING_BACKUP_AT);
		ranking_record(&saved.ranking, bytes + RANKING_AT);
		saved.ranking_checksum = get16(bytes + RANKING_CHECKSUM_AT);
		saved.moving_seat = bytes[MOVING_SEAT_AT];
	}
}

/* nothing kept yet: the settings all ones, the rest zeros */
void saved_power_on(void)
{
	uint8_t none[GAME_SAVED_SETTINGS];

	memset(&saved, 0, sizeof saved);
	memset(none, 0xFF, sizeof none);
	game_saved_put(none, sizeof none);
}
