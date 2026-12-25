"""
Name:        board_rules.py
Description: the last of the board in the game's C: the EEPROM's bits, the battery RAM by address and the trackballs'
             ports, as calls of the platform with the saved data as records (runtime/include/game/platform.h)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Run by machine_rules.late, over each function's C once decompile.py has made its own rewrites of the accesses
(memory.PROGRAM_JOINS and what follows), so before the results nothing reads are taken out (result_params.py). BODIES replaces a whole function's body; RULES a
part of one; LINE_RULES any function's. Every rule has to take something (check). The members move one by one in
runtime/include/game/saved_game.h. The bookkeeping of coins (arcade/coins.c, the test mode's screens) stays as it is.
"""
import re

# at the end of game.h
HEADER = "game/saved_game.h"

# the places of game_profile.py's STATE_OVERLAYS that only the rewritten bodies named
OVERLAYS_GONE = frozenset(("0x20F64Au", "eeprom_backup_ADDRESS", "eeprom_magic_ADDRESS",
                           "setting_advertise_sound_ADDRESS"))

# the functions the platform's calls leave with nothing to do: out of the C and of game.h
DROPPED = frozenset("""
    eeprom_send_command eeprom_select eeprom_deselect eeprom_set_lines eeprom_read_word eeprom_write_word
    compute_eeprom_crc compute_bookkeeping_crc copy_ranking_records
""".split())

DEFAULTS_AND_SAVE = """\
	platform_saved_moving_seat_set(platform_buttons(PLATFORM_PORT_F) & 1u);
	platform_bookkeeping_load(SAVED_BLOCK, &bookkeeping);
	bookkeeping.rom_stamp = 0;    /* the bookkeeping is reset at its load */
	platform_bookkeeping_store(SAVED_BLOCK, &bookkeeping);
	game->eeprom_rom_stamp = rom_checksums + rom_checksum_ic8;
	compute_eeprom_checksum(&checksum, &polynomial);
	game->eeprom_checksum = checksum;
	eeprom_save(&command, &words_left);
"""

BODIES = {
    "load_settings": """\
	struct saved_bookkeeping bookkeeping;
	struct saved_settings record;
	uint16_t backup_crc = 0;
	uint32_t checksum = 0, command = 0, polynomial = 0, words_left = 0;

	eeprom_read_all(crc);
	if (program_halves32(&game->eeprom_magic) != 0x53333241u)
	{
		const uint32_t magic = program_halves32(&game->eeprom_magic);

		settings_defaults(&record, (const uint8_t *)eeprom_defaults_data);
		settings_reset(&record, (const uint8_t *)eeprom_defaults_data + 0xE);
		if (magic == 0x41474553u)
			record.write_count = 0x64u;
		settings_put(&record);
	}
	else if (game->eeprom_rom_stamp != (uint16_t)(rom_checksums + rom_checksum_ic8))
	{
		settings_get(&record);
		settings_reset(&record, (const uint8_t *)default_settings_data);
		settings_put(&record);
	}
	else
	{
		compute_eeprom_checksum(&checksum, &polynomial);
		backup_crc = compute_eeprom_backup_checksum();
		if (checksum == game->eeprom_checksum)
		{
			if (backup_crc != game->eeprom_backup_checksum || backup_crc != game->eeprom_checksum)
				eeprom_save(&command, &words_left);
			return;
		}
		if (backup_crc == game->eeprom_backup_checksum)
		{
			backup_get(&record);
			settings_put(&record);
			eeprom_save(&command, &words_left);
			return;
		}
		settings_get(&record);
		settings_reset(&record, (const uint8_t *)default_settings_data);
		settings_put(&record);
	}
""" + DEFAULTS_AND_SAVE,
    "eeprom_read_all": """\
	struct saved_settings record, backup;

	platform_settings_load(&record, &backup);
	settings_put(&record);
	backup_put(&backup);
""",
    "eeprom_read_word_at": """\
	platform_eeprom_read_word(command);
	platform_vblank_release();
	return data;
""",
    "eeprom_write_word_at": """\
	platform_eeprom_write_word(command, data);
	platform_vblank_release();
""",
    "eeprom_lock": """\
	platform_settings_lock();
""",
    "eeprom_unlock": """\
	platform_settings_unlock();
""",
    "eeprom_save": """\
	struct saved_settings record;

	set_halves32(&game->eeprom_write_count, program_halves32(&game->eeprom_write_count) + 1u);
	settings_get(&record);
	record.checksum = platform_settings_crc(&record);
	game->eeprom_checksum = record.checksum;
	backup_put(&record);
	platform_settings_store(&record, &record);
	*p_command = 0x10210080u;
	*p_words_left = 0;
""",
    "compute_eeprom_checksum": """\
	struct saved_settings record;

	settings_get(&record);
	*p_crc = platform_settings_crc(&record);
	*p_polynomial = 0x10210000u;
""",
    "compute_eeprom_backup_checksum": """\
	struct saved_settings record;

	backup_get(&record);
	return platform_settings_crc(&record);
""",
    "load_bookkeeping": """\
	struct saved_bookkeeping record;

	platform_bookkeeping_load(SAVED_BLOCK, &record);
	if ((uint16_t)(rom_checksums + rom_checksum_ic8) != record.rom_stamp)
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
	game->power_on_frames_top = record.power_on_time_high;
""",
    "reset_bookkeeping": """\
	struct saved_bookkeeping record;

	platform_bookkeeping_defaults(&record, (const uint16_t *)bookkeeping_defaults_data);
	record.rom_stamp = rom_checksums + rom_checksum_ic8;
	platform_bookkeeping_store(SAVED_BLOCK, &record);
	platform_bookkeeping_store(SAVED_BACKUP, &record);
	update_bookkeeping_checksum();
""",
    "update_bookkeeping_checksum": """\
	struct saved_bookkeeping record;
	uint16_t crc = 0;

	platform_bookkeeping_load(SAVED_BLOCK, &record);
	crc = platform_bookkeeping_crc(&record);
	platform_bookkeeping_checksum_set(crc);
	return crc;
""",
    "add_play_time": """\
	struct saved_bookkeeping record;

	platform_bookkeeping_load(SAVED_BLOCK, &record);
	record.play_time += game->game_frames;
	if (record.play_time < game->game_frames)
		record.play_time_high++;
	platform_bookkeeping_store(SAVED_BLOCK, &record);
""",
    "load_ranking": """\
	struct saved_ranking record;

	platform_ranking_load(&record);
	if (platform_ranking_checksum() != platform_ranking_crc(&record))
		return reset_ranking();
	ranking_restore(&record);
	return 0x10210000u;
""",
}

RECORD_GAME = """\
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
"""

POWER_ON_TIME = """\
\\1{
\\1	struct saved_bookkeeping record;

\\1	platform_bookkeeping_load(SAVED_BLOCK, &record);
\\1	record.power_on_time = game->power_on_time;
\\1	record.power_on_time_high = game->power_on_frames_top;
\\1	platform_bookkeeping_store(SAVED_BLOCK, &record);
\\1	update_bookkeeping_checksum();
\\1	platform_bookkeeping_load(SAVED_BACKUP, &record);
\\1	record.power_on_time = game->power_on_time;
\\1	record.power_on_time_high = game->power_on_frames_top;
\\1	platform_bookkeeping_store(SAVED_BACKUP, &record);
\\1}
"""

TRACKBALLS = """\
	{
		int8_t moved[6];

		platform_input_read(moved);
		trackball_cursor = trackball_1_x_ADDRESS;
		for (uint32_t axis = 0; axis < 6; axis++)
		{
			/* a movement past 0x60 is left out */
			if (moved[axis] <= 0x60 && moved[axis] >= -0x60)
				mem_write16(trackball_cursor, moved[axis]);
			trackball_cursor += 2u;
		}
	}
	inputs &= ~0xFFFFu;
"""

# (function, pattern over its text, replacement)
RULES = (
    ("record_player_game", re.compile(r"\tbookkeeping_block = bookkeeping_coin_credits;\n.*"
                                      r"move_halfwords\(bookkeeping_block \+ 0x40u, bookkeeping_block, 0x20u\);\n", re.S),
     RECORD_GAME),
    ("record_player_game", re.compile(r"\n\{\n"), "\n{\n\tstruct saved_bookkeeping record;\n"),
    ("count_frames_and_check_test_switch",
     re.compile(r"(\t+)(?:io_write32|mem_write32_halves)\(bookkeeping_power_on_time, .*?"
                r"io_write16\(bookkeeping_backup_power_on_time_high, [^\n]*;\n", re.S), POWER_ON_TIME),
    ("reset_ranking", re.compile(r"\tsource = [^\n]*;\n\tdest = saved_ranking;\n.*?return copy_ranking_records\(source, dest, count\);\n",
                                 re.S), "\tranking_save();\n\treturn 0x10210000u;\n"),
    ("enter_ranking_initials_save_record",
     re.compile(r"\tcopy_source = [^\n]*ranking[^\n]*;\n.*?io_write16\(ranking_checksum, crc\);\n", re.S),
     "\tranking_save();\n"),
    # (its declaration with the others', before a later pass takes the pointer's star with it)
    ("enter_ranking_initials_save_record", re.compile(r"\*copy_source = NULL, "), ""),
    ("check_moving_seat_dip", re.compile(r"\tdip_flag_address = moving_seat_dip;\n"), ""),
    ("check_moving_seat_dip", re.compile(r"mem_write8\(dip_flag_address, "), "platform_saved_moving_seat_set("),
    ("read_controls",
     re.compile(r"\ttrackball_port = [^\n]*;\n\ttrackball_cursor = .*?trackball_port_3 \+= 8u;\n\t\}[^\n]*\n", re.S),
     TRACKBALLS),
    # (the port's address handed on, which nothing reads)
    ("read_controls", re.compile(r"\*p_trackball_port = trackball_port_3;"), "*p_trackball_port = 0u;"),
)

LINE_RULES = (
    (re.compile(r"\bio_read8\(moving_seat_dip\)"), "platform_saved_moving_seat()"),
)

_taken = set()


def rewrite(function, text):
    """The function's C with the rules; the second value says whether locals may be left unused."""
    if function in BODIES:
        start, end = text.index("\n{\n") + 3, text.rindex("\n}") + 1
        _taken.add(("body", function))
        return text[:start] + BODIES[function] + text[end:], False
    before = text
    for index, (name, pattern, replacement) in enumerate(RULES):
        if name == function:
            text, count = pattern.subn(replacement, text, count=1)
            if count:
                _taken.add(("part", index))
    for index, (pattern, replacement) in enumerate(LINE_RULES):
        text, count = pattern.subn(replacement, text)
        if count:
            _taken.add(("line", index))
    return text, text != before


def check():
    missing = [name for name in BODIES if ("body", name) not in _taken]
    missing += [f"{name}: {pattern.pattern}" for index, (name, pattern, _) in enumerate(RULES)
                if ("part", index) not in _taken]
    missing += [pattern.pattern for index, (pattern, _) in enumerate(LINE_RULES) if ("line", index) not in _taken]
    if missing:
        raise SystemExit("board_rules.py: a rule took nothing: " + "; ".join(missing))
