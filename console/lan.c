/**
 *    Name:        lan.c
 *    Description: MULTIPLAYER, the LAN game: its rooms through arcade-lan, and its game played in lockstep, every
 *                 device the same frames from the same start (TMNT's console/lan.c, for SegaSonic)
 *    Version:     0.1.0
 *    Created:     07-11-2026
 *    Modified:    07-11-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Up to three devices, each with its player (the cabinet's three): HOST makes a room, JOIN finds them on the
 *    network, the host's START begins the game (the MULTIPLAYER pages: console.c). Every device then starts from the
 *    same state: the board as at power-on (the port's restart, console_lan_reset_wanted), the console's too
 *    (console_power_on), the host's settings (DIFFICULTY, VITALITY), CONTINUES and WIDE, and a game started
 *    as the menu's START GAME starts one, its player 1 the host's. Each frame on, every device gives its player's
 *    trackball, button and start, and runs the frame with every slot's: the room's list order is the cabinet's
 *    players' order. The state's hash (console_lan_state_hash) before each frame goes to
 *    the host, which compares them. The game over, the host gone, a device out of step or this one leaving (its
 *    BACK): the board as at power-on again, with this device's own settings, and the MULTIPLAYER page.
 *    Without the library (SEGASONIC_LAN not built) the page says NO NETWORK.
 */
#include "console.h"
#include "console_lan.h"

#ifdef SEGASONIC_LAN
#include "arcade_lan.h"    /* (before game.h: ram.h's names are macros) */
#endif
#include "game.h"
#include "game/data.h"
#include "game/port.h"
#include "video/native.h"

#include <stdio.h>
#include <string.h>

#ifdef SEGASONIC_LAN

_Static_assert(CONSOLE_LAN_CODE_LENGTH == LAN_CODE_LENGTH, "console_lan.h's code is arcade-lan's");

#define LAN_GAME_VERSION    2          /* the game's datagrams and play: another version's devices are not heard (2: 2.0's) */
#define LAN_BEACON_PORT     27760      /* (TMNT's 27740, OutRunners' 27720) */
#define LAN_DELAY           3          /* frames: a player's controls play 3 frames after they are given */
#define SETTINGS_LAYOUT     2u         /* the START's settings: this layout, CONTINUES, WIDE, the game's data's hash */
#define SETTINGS_DATA       3          /* (data_hash, its low byte first), */
#define SETTINGS_SAVED      (SETTINGS_DATA + 8)    /* the operator's settings */
#define SETTINGS_BYTES      (SETTINGS_SAVED + GAME_SAVED_SETTINGS)
#define OTHER_DATA          "NOT THE SAME GAME DATA AS THE HOST"
#define LEAVE_AFTER         30         /* a game over's host keeps its room half a second more (lan_update on the
                                          MULTIPLAYER page): a device a frame or two behind takes the game's last
                                          frames and its own game over, not HOST GONE (arcade-lan's LEAVE ends a
                                          guest's game at once); and the host of a game out of step, whose frames
                                          tell the others so */

static struct
{
	lan_device *device;
	const char *problem;       /* what went wrong last, shown on the MULTIPLAYER page until a line is moved to */
	bool reset_wanted;         /* a LAN game's start or end: the board to be reset for it, at the frame's end */
	bool starting;             /* ... its start (else its end) */
	bool playing;              /* its game, from the reset */
	bool page_after;           /* the reset after a game: the MULTIPLAYER page, not the title */
	bool frame_given;          /* a frame's inputs on the board: its state's hash at the next one */
	uint32_t frame;
	uint8_t settings[LAN_SETTINGS_MOST];
	size_t settings_size;
	int first_slot;
	int continues;             /* the host's CONTINUES and WIDE, while its game goes on */
	bool wide;
	char waiting[LAN_NAME_LENGTH + 1];
	int leave_after;           /* the host of a game ended for all: frames before it leaves its room (LEAVE_AFTER) */
	lan_room chosen;           /* JOIN's room whose code is being written: as it was chosen */
} lan;

/* Out of the room now (a game over's host too, before its half second) */
static void leave_now(void)
{
	lan.leave_after = 0;
	if (lan.device)
		lan_leave(lan.device);
}

static lan_config config = { { 'S', 'S', 'O', 'N' }, LAN_GAME_VERSION, LAN_BEACON_PORT, CONSOLE_LAN_INPUT, LAN_DELAY,
	0, LAN_LOCKSTEP };

void console_lan_test(int beacon_port, int loss)
{
	if (beacon_port > 0)
		config.beacon_port = (uint16_t)beacon_port;
	config.loss = loss;
}

static uint64_t hash_bytes(uint64_t hash, const uint8_t *bytes, size_t size)
{
	for (size_t at = 0; at < size; at++)
		hash = (hash ^ bytes[at]) * 0x100000001B3ull;
	return hash;
}

#define HASH_START          0xCBF29CE484222325ull    /* FNV-1a's */

/* The game's data that its play reads, hashed once: the program's tables and the sound's. Two devices with other
   data (an assets pack its player changed, another ROM set's) would play other games and part at some frame, so they
   do not begin one. Not the tiles nor the sprites, which only draw */
static uint64_t data_hash(void)
{
	static uint64_t hash;

	if (!hash)
		hash = hash_bytes(hash_bytes(HASH_START, game_program, game_program_size), game_sound, GAME_SOUND_SIZE);
	return hash;
}

/* What a device says of its data in the room, a byte of the hash (arcade-lan sends a device's status with its JOIN and
   the room's list whatever the game's mode): the whole one comes with the START */
static uint8_t data_status(void)
{
	return (uint8_t)(data_hash() >> 56 ^ data_hash());
}

/* The device, opened when first wanted (its name OPTIONS' NAME, the settings') */
static lan_device *device_of(void)
{
	if (!lan.device)
	{
		lan.device = lan_open(&config, console_window_settings.name[0] ? console_window_settings.name
			: CONSOLE_DEFAULT_NAME, 1);
		if (!lan.device)
			lan.problem = "NO NETWORK";
		lan_set_status(lan.device, data_status());
	}
	return lan.device;
}

static void take_problem(void)
{
	const char *problem = lan.device ? lan_problem(lan.device) : NULL;

	if (problem)
		lan.problem = problem;
}

bool console_lan_host(void)
{
	if (lan.leave_after > 0)
		leave_now();
	lan.problem = NULL;
	return device_of() && (console_window_settings.room_code ? lan_host_coded(lan.device) : lan_host(lan.device));
}

void console_lan_search(void)
{
	if (lan.leave_after > 0)
		leave_now();
	lan.problem = NULL;
	if (device_of())
		lan_search(lan.device);
	take_problem();
}

void console_lan_leave(void)
{
	leave_now();
}

/* NAME changed: the device opened again with it, when in no room */
void console_lan_name_changed(void)
{
	if (lan.device && lan_role_of(lan.device) == LAN_OFF)
	{
		lan_close(lan.device);
		lan.device = NULL;
	}
}

/* The network in use: rooms looked for, a room, its game */
bool console_lan_open(void)
{
	return lan_role_of(lan.device) != LAN_OFF;
}

bool console_lan_searching(void)
{
	return lan_role_of(lan.device) == LAN_SEARCHING;
}

bool console_lan_in_room(void)
{
	return lan_role_of(lan.device) == LAN_IN_ROOM || lan_role_of(lan.device) == LAN_JOINING;
}

bool console_lan_joining(void)
{
	return lan_role_of(lan.device) == LAN_JOINING;
}

bool console_lan_hosting(void)
{
	return lan_hosting(lan.device);
}

int console_lan_room_count(void)
{
	lan_room rooms[LAN_ROOMS];

	return lan.device ? lan_rooms(lan.device, rooms) : 0;
}

/* A room found, as JOIN lists it: its host's name, its players, PLAYING when its game goes on, else CODE when it asks
   for one */
void console_lan_room_text(int index, char *text, size_t size)
{
	lan_room rooms[LAN_ROOMS];
	const int count = lan.device ? lan_rooms(lan.device, rooms) : 0;

	if (index < 0 || index >= count)
	{
		snprintf(text, size, "?");
		return;
	}
	snprintf(text, size, "%-10s %d OF %d%s", rooms[index].name, rooms[index].players, CONSOLE_LAN_SLOTS,
		rooms[index].playing ? " PLAYING" : (rooms[index].coded ? " CODE" : ""));
}

/* A room picked, kept as it is now (the list may change while its code is written): false when it takes no one */
bool console_lan_choose(int index, bool *coded)
{
	lan_room rooms[LAN_ROOMS];
	const int count = lan.device ? lan_rooms(lan.device, rooms) : 0;

	if (index < 0 || index >= count || rooms[index].playing || rooms[index].players >= CONSOLE_LAN_SLOTS)
		return false;
	lan.chosen = rooms[index];
	*coded = rooms[index].coded;
	return true;
}

bool console_lan_join_chosen(const char *code)
{
	if (lan_role_of(lan.device) != LAN_SEARCHING)
		return false;
	lan.problem = NULL;
	return lan_join_coded(lan.device, &lan.chosen, code);
}

bool console_lan_code(char code[CONSOLE_LAN_CODE_LENGTH + 1])
{
	return lan.device && lan_code(lan.device, code);
}

const char *console_lan_code_letters(void)
{
	return LAN_CODE_LETTERS;
}

int console_lan_member_count(void)
{
	lan_member members[LAN_DEVICES];

	return lan.device ? lan_members(lan.device, members) : 0;
}

/* A device of the room, as the room's page lists it: its player's number, its name, HOST, YOU, WAITING when
   unheard; one past the cabinet's three players has none, till it leaves (check_room) */
void console_lan_member_text(int index, char *text, size_t size)
{
	lan_member members[LAN_DEVICES];
	const int count = lan.device ? lan_members(lan.device, members) : 0;

	if (index < 0 || index >= count)
	{
		snprintf(text, size, "?");
		return;
	}
	if (members[index].first_slot >= CONSOLE_LAN_SLOTS)
		snprintf(text, size, "-- %-10s%s", members[index].name, members[index].own ? " YOU" : "");
	else
		snprintf(text, size, "%dP %-10s%s%s%s", members[index].first_slot + 1, members[index].name,
			index == 0 ? " HOST" : "", members[index].own ? " YOU" : "", members[index].heard ? "" : " WAITING");
}

/* The host's START: two or three devices (the cabinet's players), every one heard: a game begun with one unheard held
   for it 3 seconds and went on with its player standing still (outrunners-port's console_network_can_start) */
bool console_lan_can_start(void)
{
	lan_member members[LAN_DEVICES];
	const int count = lan.device ? lan_members(lan.device, members) : 0;

	if (!lan_hosting(lan.device) || lan_role_of(lan.device) != LAN_IN_ROOM || count < 2 || count > CONSOLE_LAN_SLOTS)
		return false;
	for (int index = 0; index < count; index++)
		if (!members[index].heard)
			return false;
	return true;
}

/* The host's START: its settings that change the play, sent to every device (the operator's as the game keeps them now:
   OPTIONS' DIFFICULTY and VITALITY are kept there) */
void console_lan_start(void)
{
	uint8_t settings[SETTINGS_BYTES], saved[GAME_SAVED_BYTES];

	settings[0] = SETTINGS_LAYOUT;
	settings[1] = (uint8_t)(int8_t)console_window_settings.continues;
	settings[2] = console_window_settings.wide ? 1u : 0u;
	for (int at = 0; at < 8; at++)
		settings[SETTINGS_DATA + at] = (uint8_t)(data_hash() >> (8 * at));
	game_saved_get(saved);
	memcpy(settings + SETTINGS_SAVED, saved, GAME_SAVED_SETTINGS);
	if (console_lan_can_start())
		lan_start(lan.device, settings, sizeof(settings));
}

const char *console_lan_problem(void)
{
	take_problem();
	return lan.problem;
}

void console_lan_problem_seen(void)
{
	lan.problem = NULL;
}

/* In a room this device has no place in, out of it with why (the library's rooms hold four devices, the cabinet three
   players: JOIN's list says a room is full half a second late, and four devices at once left a room whose host could
   not START); or one whose host has other data (data_hash) */
static void check_room(void)
{
	lan_member members[LAN_DEVICES];
	const int count = lan_role_of(lan.device) == LAN_IN_ROOM && !lan_hosting(lan.device)
		? lan_members(lan.device, members) : 0;
	const char *problem = NULL;

	for (int index = 0; index < count; index++)
		if (members[index].own && members[index].first_slot >= CONSOLE_LAN_SLOTS)
			problem = "ROOM FULL";
	if (count > 0 && members[0].status != data_status())
		problem = OTHER_DATA;
	if (problem)
	{
		leave_now();
		lan.problem = problem;
	}
}

/* Each frame on the MULTIPLAYER pages: the datagrams, and the game's start */
void console_lan_update(void)
{
	if (!lan.device)
		return;
	if (lan.leave_after > 0)
	{
		/* (the host of a game ended for all: its last frames sent again a half second, what it hears now no problem
		   of this device's, then out of its room) */
		lan_update(lan.device);
		(void)lan_problem(lan.device);
		if (--lan.leave_after == 0)
			lan_leave(lan.device);
		return;
	}
	lan_update(lan.device);
	take_problem();
	check_room();
	if (lan_game_started(lan.device, lan.settings, &lan.settings_size, &lan.first_slot))
	{
		lan.reset_wanted = true;
		lan.starting = true;
	}
}

/* ---- the game ---- */

bool console_lan_reset_wanted(void)
{
	return lan.reset_wanted;
}

bool console_lan_playing(void)
{
	return lan.playing;
}

bool console_lan_page_after(void)
{
	const bool after = lan.page_after;

	lan.page_after = false;
	return after;
}

bool console_lan_settings(int *continues, bool *wide)
{
	if (!lan.playing)
		return false;
	*continues = lan.continues;
	*wide = lan.wide;
	return true;
}

/* Why the START taken cannot begin a game here (NULL: it can): settings this version does not read, or a host with
   other data */
static const char *start_refused(void)
{
	uint64_t host_data = 0;

	if (lan.settings_size < SETTINGS_BYTES || lan.settings[0] != SETTINGS_LAYOUT)
		return "OTHER VERSION";
	for (int at = 0; at < 8; at++)
		host_data |= (uint64_t)lan.settings[SETTINGS_DATA + at] << (8 * at);
	return host_data == data_hash() ? NULL : OTHER_DATA;
}

void console_lan_power_on(void)
{
	const char *const refused = lan.starting ? start_refused() : NULL;
	const bool starting = lan.starting && !refused;
	uint8_t saved[GAME_SAVED_BYTES] = { 0 };

	lan.reset_wanted = false;
	lan.starting = false;
	lan.frame_given = false;
	lan.waiting[0] = '\0';
	console_power_on();
	if (!starting)
	{
		/* (the game's end, or a START refused: this device's own, and the MULTIPLAYER page; out of a room whose
		   START it refused) */
		if (refused)
		{
			leave_now();
			lan.problem = refused;
		}
		if (lan.playing || lan.problem)
			lan.page_after = true;
		lan.playing = false;
		return;
	}
	lan.playing = true;
	lan.page_after = false;
	lan.continues = (int8_t)lan.settings[1];
	lan.wide = lan.settings[2] != 0u;
	/* (the host's settings in this device's place, and no bookkeeping or ranking: the same on every device) */
	memcpy(saved, lan.settings + SETTINGS_SAVED, GAME_SAVED_SETTINGS);
	game_saved_put(saved, sizeof(saved));
}

/* The game ended for this device ('all': for every device at once, the game over or out of step): the board to be reset
   with its own settings, the MULTIPLAYER page; out of the room, the host of a game ended for all half a
   second later */
static void end_game(const char *problem, bool all)
{
	if (all && lan.device && lan_hosting(lan.device))
		lan.leave_after = LEAVE_AFTER;
	else
		leave_now();
	if (problem)
		lan.problem = problem;
	lan.frame_given = false;
	lan.reset_wanted = true;
	lan.starting = false;
	lan.page_after = true;
}

void console_lan_game_over(void)
{
	if (lan.playing && !lan.reset_wanted)
		end_game(NULL, true);
}

void console_lan_leave_game(void)
{
	if (lan.playing && !lan.reset_wanted)
		end_game(NULL, false);
}

static uint64_t hash_value(uint64_t hash, uint32_t value)
{
	return (hash ^ value) * 0x100000001B3ull;
}

static uint64_t hash_words(uint64_t hash, const uint16_t *words, size_t count)
{
	for (size_t at = 0; at < count; at++)
		hash = hash_value(hash, words[at]);
	return hash;
}

/* The state the devices compare: FNV-1a over the values a game's course shows in (the random numbers' position,
   the modes, the camera, every object's place and picture, the players) and the picture's text and colours. The
   state's bytes themselves are not the same on every device: its pointers are 32 or 64 bits, and somewhere else */
uint64_t console_lan_state_hash(void)
{
	uint64_t hash = HASH_START;

	hash = hash_value(hash, game->random_position);
	hash = hash_value(hash, game->frame_counter);
	hash = hash_value(hash, (uint32_t)game->system_mode << 24 | (uint32_t)game->system_mode_step << 16
		| (uint32_t)game->game_mode << 8 | game->current_game_mode);
	hash = hash_value(hash, game->stage);
	hash = hash_value(hash, (uint32_t)game->camera_x);
	hash = hash_value(hash, (uint32_t)game->camera_y);
	for (size_t at = 0; at < sizeof(game->objects) / sizeof(game->objects[0]); at++)
	{
		const struct object *object = &game->objects[at];

		hash = hash_value(hash, object->handler != NULL);
		hash = hash_value(hash, (uint32_t)object->x);
		hash = hash_value(hash, (uint32_t)object->y);
		hash = hash_value(hash, (uint32_t)object->z);
		hash = hash_value(hash, object->flags);
		hash = hash_value(hash, (uint32_t)object->sprite_frame << 16 | object->sprite_palette);
		hash = hash_value(hash, (uint32_t)(uint16_t)object->timer << 16 | (uint32_t)object->step << 8 | object->kind);
	}
	for (size_t at = 0; at < CONSOLE_LAN_SLOTS; at++)
	{
		const struct player *player = &game->players[at];

		hash = hash_value(hash, (uint32_t)(uint16_t)player->trackball_x << 16 | (uint16_t)player->trackball_y);
		hash = hash_value(hash, (uint32_t)player->rings << 16 | (uint32_t)player->heading);
		hash = hash_value(hash, (uint32_t)player->ground_speed);
		hash = hash_value(hash, (uint8_t)player->in_game);
	}
	for (uint32_t at = 0; at < 0x800u; at++)
		hash = hash_value(hash, video_tile_memory_word(VIDEO_TEXT_FIRST_WORD + at));
	return hash_words(hash, video_state.colour, VIDEO_COLOURS);
}

/* Whom the game waits for when the library says no one: the host says it of the others, and a host unheard says nothing,
   so a guest's picture stood still with no word till HOST GONE, 3 seconds later */
static void wait_for_host(void)
{
	lan_member members[LAN_DEVICES];

	if (!lan_hosting(lan.device) && lan_members(lan.device, members) > 0 && !members[0].heard)
		memcpy(lan.waiting, members[0].name, sizeof(lan.waiting));
	else
		lan.waiting[0] = '\0';
}

bool console_lan_frame(const uint8_t own[CONSOLE_LAN_INPUT], uint8_t slots[CONSOLE_LAN_SLOTS][CONSOLE_LAN_INPUT])
{
	uint8_t all[LAN_PLAYERS * CONSOLE_LAN_INPUT];
	const char *problem;
	bool parted;

	if (!lan.playing || lan.reset_wanted)
	{
		memset(slots, 0, CONSOLE_LAN_SLOTS * CONSOLE_LAN_INPUT);
		return true;
	}
	if (lan.frame_given)
	{
		lan_frame_hash(lan.device, lan.frame, console_lan_state_hash());
		lan.frame_given = false;
	}
	lan_update(lan.device);
	problem = lan_problem(lan.device);
	parted = problem && strcmp(problem, "OUT OF STEP") == 0;
	if (lan_role_of(lan.device) != LAN_PLAYING || parted)
	{
		/* (the host gone, or a device out of step: the game ended where it is, for this device) */
		end_game(problem ? problem : "HOST GONE", parted);
		memset(slots, 0, CONSOLE_LAN_SLOTS * CONSOLE_LAN_INPUT);
		return true;
	}
	lan_give_inputs(lan.device, own);
	if (!lan_next_frame(lan.device, all))
	{
		if (!lan_waiting(lan.device, lan.waiting))
			wait_for_host();
		return false;
	}
	lan.waiting[0] = '\0';
	lan.frame = lan_frame_number(lan.device) - 1u;
	lan.frame_given = true;
	memcpy(slots, all, CONSOLE_LAN_SLOTS * CONSOLE_LAN_INPUT);
	return true;
}

uint32_t console_lan_frame_number(void)
{
	return lan.frame;
}

const char *console_lan_waiting(void)
{
	return lan.playing && lan.waiting[0] ? lan.waiting : NULL;
}

/* (lan.problem, not lan_problem: the library gives a problem once, and it is console_lan_frame's to act on) */
void console_lan_describe(char *text, size_t size)
{
	static const char *const roles[] = { "off", "searching", "joining", "in room", "playing" };
	lan_member members[LAN_DEVICES];
	const int count = lan.device ? lan_members(lan.device, members) : 0;
	char code[CONSOLE_LAN_CODE_LENGTH + 1] = "";
	int at = snprintf(text, size, "%s%s", roles[lan_role_of(lan.device)], lan_hosting(lan.device) ? " (host)" : "");

	if (console_lan_code(code) && at > 0 && (size_t)at < size)
		at += snprintf(text + at, size - (size_t)at, ", code %s", code);

	if (lan_role_of(lan.device) == LAN_SEARCHING)
	{
		char room[40];

		for (int index = 0; index < console_lan_room_count() && at > 0 && (size_t)at < size; index++)
		{
			console_lan_room_text(index, room, sizeof(room));
			at += snprintf(text + at, size - (size_t)at, ", [%s]", room);
		}
	}
	for (int index = 0; index < count && at > 0 && (size_t)at < size; index++)
		at += snprintf(text + at, size - (size_t)at, ", %dP %s%s%s%s", members[index].first_slot + 1, members[index].name,
			members[index].own ? " (this)" : "", members[index].gone ? " gone" : "",
			members[index].heard ? "" : " unheard");
	if (lan.waiting[0] && lan.playing && at > 0 && (size_t)at < size)
		at += snprintf(text + at, size - (size_t)at, ", WAITING FOR %s", lan.waiting);
	if (lan.problem && at > 0 && (size_t)at < size)
		snprintf(text + at, size - (size_t)at, ", problem: %s", lan.problem);
}

#else

/* (no LAN in this build: the page says so) */
bool console_lan_host(void) { return false; }
void console_lan_search(void) { }
void console_lan_leave(void) { }
void console_lan_name_changed(void) { }
bool console_lan_open(void) { return false; }
bool console_lan_searching(void) { return false; }
bool console_lan_in_room(void) { return false; }
bool console_lan_joining(void) { return false; }
bool console_lan_hosting(void) { return false; }
int console_lan_room_count(void) { return 0; }
void console_lan_room_text(int index, char *text, size_t size) { (void)index; snprintf(text, size, "?"); }
bool console_lan_choose(int index, bool *coded) { (void)index; (void)coded; return false; }
bool console_lan_join_chosen(const char *code) { (void)code; return false; }
bool console_lan_code(char code[CONSOLE_LAN_CODE_LENGTH + 1]) { (void)code; return false; }
const char *console_lan_code_letters(void) { return "A"; }
int console_lan_member_count(void) { return 0; }
void console_lan_member_text(int index, char *text, size_t size) { (void)index; snprintf(text, size, "?"); }
bool console_lan_can_start(void) { return false; }
void console_lan_start(void) { }
const char *console_lan_problem(void) { return "NO NETWORK"; }
void console_lan_problem_seen(void) { }
void console_lan_update(void) { }
bool console_lan_reset_wanted(void) { return false; }
bool console_lan_playing(void) { return false; }
bool console_lan_page_after(void) { return false; }
bool console_lan_settings(int *continues, bool *wide) { (void)continues; (void)wide; return false; }
void console_lan_power_on(void) { console_power_on(); }
void console_lan_game_over(void) { }
void console_lan_leave_game(void) { }
uint64_t console_lan_state_hash(void) { return 0; }
bool console_lan_frame(const uint8_t own[CONSOLE_LAN_INPUT], uint8_t slots[CONSOLE_LAN_SLOTS][CONSOLE_LAN_INPUT])
{
	(void)own;
	memset(slots, 0, CONSOLE_LAN_SLOTS * CONSOLE_LAN_INPUT);
	return true;
}
uint32_t console_lan_frame_number(void) { return 0; }
const char *console_lan_waiting(void) { return NULL; }
void console_lan_test(int beacon_port, int loss) { (void)beacon_port; (void)loss; }
void console_lan_describe(char *text, size_t size) { snprintf(text, size, "no network"); }

#endif
