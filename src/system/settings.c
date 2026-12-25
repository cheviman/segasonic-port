/**
 *    Name:        system/settings.c
 *    Description: what the cabinet keeps when it is off: the settings and the bookkeeping, with their checksums
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* eeprom_magic of settings this game saved ("S32A"), and of another game by SEGA ("SEGA") */
#define SETTINGS_MAGIC 0x53333241u
#define SEGA_MAGIC 0x41474553u

/* One byte's eight steps of the CRC-16 (polynomial 0x1021), the remainder kept in the top half. */
static uint32_t crc16_byte_steps(uint32_t crc)
{
	for (uint32_t bit = 0; bit < 8; bit++)
		crc = (crc & 0x80000000u) != 0u ? (crc << 1) ^ 0x10210000u : crc << 1;
	return crc;
}

/* This ROM's stamp, kept with the settings and the bookkeeping: what another ROM saved is reset. */
static uint16_t program_rom_stamp(void)
{
	return rom_checksums + rom_checksum_ic8;
}

/* Unused: compute_crc16's division by 0x11021 over count bytes from data, byte_gap + 1 apart, except
   that the first three bytes take the place of the DE BD EB seed; hands back the 16-bit remainder. */
uint32_t compute_crc16_strided(uint32_t count, const uint8_t *data, uint32_t byte_gap)
{
	const uint32_t stride = byte_gap + 1u;
	uint32_t crc = 0;

	crc = (uint32_t)program_byte_at(data) << 24;
	data += stride;
	crc |= (uint32_t)program_byte_at(data) << 16;
	data += stride;
	crc |= (uint32_t)program_byte_at(data) << 8;
	count -= 3u;
	do
	{
		data += stride;
		crc = crc16_byte_steps((crc & ~0xFFu) | program_byte_at(data));
		count--;
	} while (count != 0u);
	return crc16_byte_steps(crc) >> 16;
}

/* Reads the settings and checks them: settings that are not this game's get eeprom_defaults (another SEGA
   game's also start at 100 writes), another ROM's stamp or two bad CRCs reset them to default_settings, a
   bad CRC takes the backup, a bad backup is rewritten. New settings also take the moving seat from its DIP
   switch, reset the bookkeeping at its next load and are saved. */
void load_settings(void)
{
	struct saved_bookkeeping bookkeeping;
	struct saved_settings record;

	eeprom_read_all();
	if (game->eeprom_magic != SETTINGS_MAGIC)
	{
		settings_defaults(&record, eeprom_defaults_data);
		settings_reset(&record, record_at(eeprom_defaults_data, 14u));
		if (game->eeprom_magic == SEGA_MAGIC)
			record.write_count = 100u;
		settings_put(&record);
	}
	else if (game->eeprom_rom_stamp != program_rom_stamp())
	{
		settings_get(&record);
		settings_reset(&record, default_settings_data);
		settings_put(&record);
	}
	else
	{
		const uint16_t checksum = compute_eeprom_checksum();
		const uint16_t backup_checksum = compute_eeprom_backup_checksum();

		if (checksum == game->eeprom_checksum)
		{
			if (backup_checksum != game->eeprom_backup_checksum || backup_checksum != game->eeprom_checksum)
				eeprom_save();
			return;
		}
		if (backup_checksum == game->eeprom_backup_checksum)
		{
			backup_get(&record);
			settings_put(&record);
			eeprom_save();
			return;
		}
		settings_get(&record);
		settings_reset(&record, default_settings_data);
		settings_put(&record);
	}
	platform_saved_moving_seat_set(platform_buttons(PLATFORM_PORT_F) & 1u);
	platform_bookkeeping_load(SAVED_BLOCK, &bookkeeping);
	bookkeeping.rom_stamp = 0;    /* the bookkeeping is reset at its load */
	platform_bookkeeping_store(SAVED_BLOCK, &bookkeeping);
	game->eeprom_rom_stamp = program_rom_stamp();
	game->eeprom_checksum = compute_eeprom_checksum();
	eeprom_save();
}

/* Reads the settings and their backup copy that the platform saved into the game's. */
void eeprom_read_all(void)
{
	struct saved_settings record, backup;

	platform_settings_load(&record, &backup);
	settings_put(&record);
	backup_put(&backup);
}

/* Saves the settings: eeprom_write_count + 1, eeprom_checksum recomputed, and the block written
   with its backup copy. */
void eeprom_save(void)
{
	struct saved_settings record;

	game->eeprom_write_count++;
	settings_get(&record);
	record.checksum = platform_settings_crc(&record);
	game->eeprom_checksum = record.checksum;
	backup_put(&record);
	platform_settings_store(&record, &record);
}

/* The CRC of the settings' backup copy, for eeprom_backup_checksum. */
uint16_t compute_eeprom_backup_checksum(void)
{
	struct saved_settings record;

	backup_get(&record);
	return platform_settings_crc(&record);
}

/* The CRC of the settings, for eeprom_checksum. */
uint16_t compute_eeprom_checksum(void)
{
	struct saved_settings record;

	settings_get(&record);
	return platform_settings_crc(&record);
}

/* Loads the bookkeeping at power-on: reset when its stamp is not this ROM's; else the block if its CRC
   matches the saved one (then copied to the backup), or the backup copied back, or a reset. Then
   power_on_time and power_on_time_high from the bookkeeping. */
void load_bookkeeping(void)
{
	struct saved_bookkeeping record;

	platform_bookkeeping_load(SAVED_BLOCK, &record);
	if (record.rom_stamp != program_rom_stamp())
		reset_bookkeeping();
	else if (platform_bookkeeping_crc(&record) == platform_bookkeeping_checksum())
	{
		platform_bookkeeping_store(SAVED_BACKUP, &record);
		update_bookkeeping_checksum();
	}
	else
	{
		platform_bookkeeping_load(SAVED_BACKUP, &record);
		if (platform_bookkeeping_crc(&record) == platform_bookkeeping_checksum())
		{
			platform_bookkeeping_store(SAVED_BLOCK, &record);
			update_bookkeeping_checksum();
		}
		else
			reset_bookkeeping();
	}
	platform_bookkeeping_load(SAVED_BLOCK, &record);
	game->power_on_time = record.power_on_time;
	game->power_on_time_high = record.power_on_time_high;
}

/* Fills the bookkeeping block and its backup with bookkeeping_defaults, stamps both with this ROM's
   stamp and updates its checksum. */
void reset_bookkeeping(void)
{
	struct saved_bookkeeping record;

	platform_bookkeeping_defaults(&record, bookkeeping_defaults_data);
	record.rom_stamp = program_rom_stamp();
	platform_bookkeeping_store(SAVED_BLOCK, &record);
	platform_bookkeeping_store(SAVED_BACKUP, &record);
	update_bookkeeping_checksum();
}

/* Sets the bookkeeping's checksum to the CRC of the saved bookkeeping block. */
void update_bookkeeping_checksum(void)
{
	struct saved_bookkeeping record;

	platform_bookkeeping_load(SAVED_BLOCK, &record);
	platform_bookkeeping_checksum_set(platform_bookkeeping_crc(&record));
}

/* CRC-16 (polynomial 0x1021, seeded with DE BD EB) of count bytes from data, with 8 more shifts at the
   end. The settings', bookkeeping's and ranking's checks use it. */
uint16_t compute_crc16(uint32_t count, const uint8_t *data)
{
	uint32_t crc = 0xDEBDEB00u;

	for (uint32_t i = 0; i < count; i++)
		crc = crc16_byte_steps((crc & ~0xFFu) | program_byte_at(data + i));
	return crc16_byte_steps(crc) >> 16;
}

/* Adds game_frames to the play time booked, carrying into its high part. */
void add_play_time(void)
{
	struct saved_bookkeeping record;

	platform_bookkeeping_load(SAVED_BLOCK, &record);
	record.play_time += game->game_frames;
	if (record.play_time < game->game_frames)
		record.play_time_high++;
	platform_bookkeeping_store(SAVED_BLOCK, &record);
}

/* Books a player's game at its end: one game more, its time (game_frames - join_time) added to
   the players' time and checked against the longest and shortest; when nobody is still playing (no
   one in play, joining or out of health) add_play_time. Then the checksum and the backup copy. */
void record_player_game(void)
{
	struct saved_bookkeeping record;
	uint32_t player_time = 0, player = 0;

	for (player = 0; player < 3u; player++)
	{
		const uint8_t status = game->player_statuses[player];

		if ((int8_t)status < 0 || status == STATUS_LAST_HEALTH || status == STATUS_JOINING)
			break;
	}
	if (player == 3u)
		add_play_time();
	platform_bookkeeping_load(SAVED_BLOCK, &record);
	record.games++;
	player_time = game->game_frames - current_player->join_time;
	record.player_time += player_time;
	if (record.player_time < player_time)
		record.player_time_high++;
	if (record.longest_game <= player_time)
		record.longest_game = player_time;
	if (player_time < record.shortest_game)
		record.shortest_game = player_time;
	platform_bookkeeping_store(SAVED_BLOCK, &record);
	update_bookkeeping_checksum();
	platform_bookkeeping_store(SAVED_BACKUP, &record);
}
