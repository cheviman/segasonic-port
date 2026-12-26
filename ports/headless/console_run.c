/**
 *    Name:        console_run.c
 *    Description: what the headless has more of with the console game: its actions, its LAN game, its restarts
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    --actions FILE presses the console's actions in the frames a file names, as the window port's keys do: the menus,
 *    OPTIONS, the map (tools/make_screenshots.py); and section+ and section-, the window's F8 and F7, move the camera to
 *    the stage's section after or before.
 *    A LAN game between two or three of them on one computer (tests/console/lan_check.py runs them): --lan-name NAME
 *    this one's player, --pace (its network is in real time), --lan-hashes FILE each frame's state as the devices
 *    compare it, --lan-port N another beacon port than the game's (several games at once), --lan-loss N the percent of
 *    its datagrams lost, and --lan-at FRAME:WHAT[:MS] something that happens to it in the game (lan_events). What the
 *    network is at goes to the standard error, a line each time it changes.
 */
#include "console_run.h"

#include "console.h"
#include "game.h"
#include "game/data.h"
#include "game/port.h"
#include "video/port_picture.h"

#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>    /* (Sleep: --pace) */
#endif

static void sleep_ms(int milliseconds)
{
#ifdef _WIN32
	Sleep((unsigned long)milliseconds);
#else
	const struct timespec wait = { 0, (long)milliseconds * 1000000L };

	nanosleep(&wait, NULL);
#endif
}

/* (the system's steady clock: Android's bionic has no timespec_get before API 29) */
static double seconds_now(void)
{
#ifdef _WIN32
	LARGE_INTEGER now, frequency;

	QueryPerformanceCounter(&now);
	QueryPerformanceFrequency(&frequency);
	return (double)now.QuadPart / (double)frequency.QuadPart;
#else
	struct timespec now;

	clock_gettime(CLOCK_MONOTONIC, &now);
	return (double)now.tv_sec + (double)now.tv_nsec / 1e9;
#endif
}

/* --pace: the frame's sixtieth of a second, as a window's (TMNT's headless') */
static void pace_frame(void)
{
	static double next;
	double now = seconds_now();

	if (next == 0.0 || now > next + 0.1)
		next = now;
	next += 1.0 / 60.0;
	while ((now = seconds_now()) < next)
		sleep_ms(1);
}

static bool pace;                  /* --pace: 60 frames a second, as a window's (a LAN game's rooms are found in seconds) */
static bool lan_sound;             /* --lan-name or --lan-hashes: the sound runs, as the window port's always does */
static bool wide_video;            /* --wide */
static bool lan_restart_wanted;    /* the program left for a LAN game's start or end (console_lan_reset_wanted) */
static bool menu_restart_wanted;   /* --actions' exit, the pause's EXIT: the program left for the main menu */
static int lan_port, lan_loss;

/* --actions: the console's actions (console_actions.h) a file presses, as the window port's keys do, one a
   line: "FRAME ACTION [FRAMES]", FRAME a frame number or +N for N frames after the previous line, held FRAMES
   frames (1 by default) and pressed on the first; '#' starts a comment. ACTION "exit" is the pause's EXIT: at that
   frame's end the game is left for the main menu, as the window port's EXIT leaves it */
#define MAX_ACTION_EVENTS 1024

static struct
{
	uint64_t frame, frames;
	console_action action;
	int section;          /* section+ (1) or section- (-1) instead of an action: the window's F8 and F7; exit (2) */
	bool done;            /* (exit's: once, as its frame's number comes again after the board's reset) */
} action_events[MAX_ACTION_EVENTS];
static int action_event_count;

static const char *const action_names[ACTIONS] = { "up", "down", "left", "right", "accept", "back", "start", "jump" };

static bool load_actions(const char *path)
{
	FILE *input = fopen(path, "r");
	char line[256];
	uint64_t previous = 0;
	int number = 0;

	if (!input)
	{
		fprintf(stderr, "%s: cannot be read\n", path);
		return false;
	}
	while (fgets(line, sizeof(line), input))
	{
		char when[32], name[32];
		unsigned long long frames = 1;
		char *comment = strchr(line, '#');
		int fields, action = 0, section;

		number++;
		if (comment)
			*comment = '\0';
		fields = sscanf(line, "%31s %31s %llu", when, name, &frames);
		if (fields <= 0)
			continue;
		while (fields >= 2 && action < ACTIONS && strcmp(name, action_names[action]) != 0)
			action++;
		section = fields < 2 ? 0 : (strcmp(name, "section+") == 0 ? 1 : (strcmp(name, "section-") == 0 ? -1 : 0));
		if (fields >= 2 && strcmp(name, "exit") == 0)
			section = 2;
		if (fields < 2 || (action == ACTIONS && !section) || frames == 0 || action_event_count == MAX_ACTION_EVENTS)
		{
			fprintf(stderr, "%s:%d: not an action line\n", path, number);
			fclose(input);
			return false;
		}
		previous = when[0] == '+' ? previous + strtoull(when + 1, NULL, 10) : strtoull(when, NULL, 10);
		action_events[action_event_count].frame = previous;
		action_events[action_event_count].frames = frames;
		action_events[action_event_count].action = (console_action)(section ? 0 : action);
		action_events[action_event_count].section = section;
		action_event_count++;
	}
	fclose(input);
	return true;
}

static bool actions_hold_start, actions_hold_button;    /* player 1's start and button, held by the actions */

/* The frame's actions, as the window port hands them over (ports/sdl/main.c): start is player 1's start
   button too outside a game (or with their start prompt up), jump their button, the directions roll their
   trackball */
static void apply_actions(uint64_t frame)
{
	uint32_t pressed = 0, held = 0;
	bool start, button;
	int roll_x, roll_y;

	for (int index = 0; index < action_event_count; index++)
		if (action_events[index].section == 2)
		{
			if (frame == action_events[index].frame && !action_events[index].done)
				menu_restart_wanted = action_events[index].done = true;
		}
		else if (action_events[index].section)
		{
			if (frame == action_events[index].frame)
				console_debug_section(action_events[index].section);
		}
		else if (frame >= action_events[index].frame && frame - action_events[index].frame < action_events[index].frames)
		{
			held |= ACTION_BIT(action_events[index].action);
			if (frame == action_events[index].frame)
				pressed |= ACTION_BIT(action_events[index].action);
		}
	start = (held & ACTION_BIT(ACTION_START))
		&& (console_lan_playing() || !console_in_game() || console_start_prompted(0));    /* (a LAN game's: lan_controls') */
	button = (held & ACTION_BIT(ACTION_JUMP)) != 0;
	/* (the ports are active low; a button the actions held is released when they let go of it) */
	if (start)
		game_controls.port_e &= (uint8_t)~0x10u;
	else if (actions_hold_start)
		game_controls.port_e |= 0x10u;
	if (button)
		game_controls.port_a &= (uint8_t)~0x01u;
	else if (actions_hold_button)
		game_controls.port_a |= 0x01u;
	actions_hold_start = start;
	actions_hold_button = button;
	/* up, down, left and right roll player 1's trackball, TRACKBALL's KEYS counts a frame (the board's x counts
	   the other way) */
	roll_x = ((held & ACTION_BIT(ACTION_LEFT)) != 0u) - ((held & ACTION_BIT(ACTION_RIGHT)) != 0u);
	roll_y = ((held & ACTION_BIT(ACTION_DOWN)) != 0u) - ((held & ACTION_BIT(ACTION_UP)) != 0u);
	game_controls.trackball_x[0] = (uint16_t)(game_controls.trackball_x[0] + roll_x * console_window_settings.key_roll);
	game_controls.trackball_y[0] = (uint16_t)(game_controls.trackball_y[0] + roll_y * console_window_settings.key_roll);
	if (console_lan_playing())
	{
		if (pressed & ACTION_BIT(ACTION_BACK))
			console_lan_leave_game();    /* (a LAN game's: out of it, as the window's BACK) */
		console_actions(0, 0);
		return;
	}
	if (!console_in_game() && (pressed & ACTION_BIT(ACTION_BACK)))
		console_back();
	console_actions(pressed, held);
}

/* --lan-hashes: each LAN frame's number and the state's hash before it, as the host compares them */
static FILE *lan_hashes;
static bool lan_given;
static struct game_controls lan_own;     /* player 1's controls as the script and the actions make them, apart from the board's */
static struct game_controls lan_board;   /* the board's, every slot's, while the script and the actions make player 1's */

/* --lan-at FRAME:WHAT[:MS]: before a LAN game's frame FRAME (0 its first), what may happen to a device in it:
   "stall" stops it for MS milliseconds (a phone's game in the background, a device that starts late), "leave" is its
   BACK, "quit" ends it with no word to the others (its power off), "diverge" changes its state behind the game's back,
   which the others must find out */
#define MAX_LAN_EVENTS 8
enum { LAN_STALL, LAN_LEAVE, LAN_QUIT, LAN_DIVERGE, LAN_EVENTS };
static const char *const lan_event_names[LAN_EVENTS] = { "stall", "leave", "quit", "diverge" };
static struct
{
	uint32_t frame;
	int what, ms;
	bool done;
} lan_events[MAX_LAN_EVENTS];
static int lan_event_count;

static bool take_lan_event(const char *text)
{
	char name[16];
	unsigned frame;
	int ms = 0, what = 0;

	if (lan_event_count == MAX_LAN_EVENTS || sscanf(text, "%u:%15[a-z]:%d", &frame, name, &ms) < 2)
		return false;
	while (what < LAN_EVENTS && strcmp(name, lan_event_names[what]) != 0)
		what++;
	if (what == LAN_EVENTS)
		return false;
	lan_events[lan_event_count].frame = frame;
	lan_events[lan_event_count].what = what;
	lan_events[lan_event_count++].ms = ms;
	return true;
}

/* The log's: what the network is at, a line each time it changes (--lan-name's runs) */
static void lan_log(uint64_t frame)
{
	static char last[256];
	static double started = -1.0;
	char now[256];

	if (!lan_sound)
		return;
	if (started < 0.0)
		started = seconds_now();
	console_lan_describe(now, sizeof(now));
	if (strcmp(now, last) == 0)
		return;
	memcpy(last, now, sizeof(last));
	fprintf(stderr, "lan %8.3f frame %" PRIu64 ": %s\n", seconds_now() - started, frame, now);
	fflush(stderr);
}

static void lan_frame_events(uint32_t frame)
{
	for (int index = 0; index < lan_event_count; index++)
	{
		if (lan_events[index].done || lan_events[index].frame != frame)
			continue;
		lan_events[index].done = true;    /* (once, not in a second game too) */
		fprintf(stderr, "lan event: %s at frame %" PRIu32 "\n", lan_event_names[lan_events[index].what], frame);
		fflush(stderr);
		switch (lan_events[index].what)
		{
		case LAN_STALL:
			sleep_ms(lan_events[index].ms);
			break;
		case LAN_LEAVE:
			console_lan_leave_game();
			break;
		case LAN_QUIT:
			fclose(lan_hashes ? lan_hashes : stderr);
			_Exit(0);
		default:
			game->random_position ^= 1u;    /* (the game's place in its random numbers) */
			break;
		}
	}
}

/* A LAN game's frame (the window port's lan_controls): player 1's controls, the script's and the actions', to the
   network (the trackball's turn since the last frame, its button and START), every slot's back onto the board's
   players; held a frame at a time till they come */
static void lan_controls(uint64_t frame)
{
	uint8_t own[CONSOLE_LAN_INPUT], slots[CONSOLE_LAN_SLOTS][CONSOLE_LAN_INPUT];
	const struct game_controls mine = game_controls;
	const int turn_x = (int16_t)(mine.trackball_x[0] - lan_own.trackball_x[0]);
	const int turn_y = (int16_t)(mine.trackball_y[0] - lan_own.trackball_y[0]);
	uint8_t port_a = 0xFFu, port_b = 0xFFu, port_e = 0xFFu;
	int held = 0;

	own[0] = (uint8_t)(int8_t)(turn_x < -127 ? -127 : (turn_x > 127 ? 127 : turn_x));
	own[1] = (uint8_t)(int8_t)(turn_y < -127 ? -127 : (turn_y > 127 ? 127 : turn_y));
	own[2] = (uint8_t)(((mine.port_a & 0x01u) == 0u ? CONSOLE_LAN_BUTTON : 0u)
		| ((mine.port_e & 0x10u) == 0u ? CONSOLE_LAN_START : 0u));
	lan_own = mine;
	if (lan_given && lan_hashes)
		fprintf(lan_hashes, "%" PRIu32 " %016" PRIx64 "\n", console_lan_frame_number(), console_lan_state_hash());
	lan_frame_events(lan_given ? console_lan_frame_number() + 1u : 0u);
	while (!console_lan_frame(own, slots))
	{
		lan_log(frame);
		sleep_ms(16);
		if (++held > 60 * 30)
		{
			fprintf(stderr, "the LAN game held 30 seconds\n");
			exit(4);
		}
	}
	lan_given = console_lan_playing();
	game_controls = lan_board;
	for (int slot = 0; slot < CONSOLE_LAN_SLOTS; slot++)
	{
		static const uint8_t start_bits[CONSOLE_LAN_SLOTS] = { 0x10u, 0x20u, 0x80u };
		const bool button = (slots[slot][2] & CONSOLE_LAN_BUTTON) != 0u;
		const bool start = (slots[slot][2] & CONSOLE_LAN_START) != 0u && (!console_in_game() || console_start_prompted(slot));

		game_controls.trackball_x[slot] = (uint16_t)(game_controls.trackball_x[slot] + (int8_t)slots[slot][0]);
		game_controls.trackball_y[slot] = (uint16_t)(game_controls.trackball_y[slot] + (int8_t)slots[slot][1]);
		if (button && slot == 1)
			port_b &= (uint8_t)~0x01u;
		else if (button)
			port_a &= (uint8_t)~(slot == 0 ? 0x01u : 0x04u);
		if (start)
			port_e &= (uint8_t)~start_bits[slot];
	}
	game_controls.port_a = port_a;
	game_controls.port_b = port_b;
	game_controls.port_e = port_e;
}

static bool lan_frame;    /* this frame's controls are a LAN game's */

void console_run_controls_before(void)
{
	lan_frame = console_lan_playing();
	if (lan_frame)
	{
		lan_board = game_controls;    /* (the script and the actions make player 1's apart: lan_controls) */
		game_controls = lan_own;
	}
}

void console_run_controls_after(uint64_t frame)
{
	apply_actions(frame);
	if (lan_frame && console_lan_playing())
		lan_controls(frame);
	else if (lan_frame)
		game_controls = lan_board;    /* (BACK left the game: the cabinet's own, its frame with nothing pressed) */
	if (wide_video)
		picture_set_wide(console_wide_now());    /* (as the console's port does: the stages wider) */
}

bool console_run_frame_done(uint64_t frame)
{
	if (pace)
		pace_frame();
	lan_log(frame);
	lan_restart_wanted = console_lan_reset_wanted();
	return lan_restart_wanted || menu_restart_wanted;
}

/* The game as at power-on, as the window port's restart: for the pause's EXIT the same saved settings and the title with
   its menu open; for a LAN game's start or end the console as at power-on, with the host's settings for a game */
bool console_run_restart(void)
{
	uint8_t saved[GAME_SAVED_BYTES];

	if (!menu_restart_wanted && !lan_restart_wanted)
		return false;
	game_saved_get(saved);
	game_restart();
	if (menu_restart_wanted)
	{
		game_saved_put(saved, GAME_SAVED_SETTINGS);
		console_menu_power_on();
	}
	else
	{
		console_lan_power_on();
		memset(&lan_own, 0, sizeof(lan_own));
		lan_given = false;
	}
	menu_restart_wanted = lan_restart_wanted = false;
	return true;
}

int console_run_option(int argc, char **argv, int *index)
{
	const char *option = argv[*index], *value = *index + 1 < argc ? argv[*index + 1] : NULL;

	if (strcmp(option, "--pace") == 0)
	{
		pace = true;
		return 1;
	}
	if (value == NULL)
		return 0;
	if (strcmp(option, "--actions") == 0)
	{
		if (!load_actions(value))
			return -1;
	}
	else if (strcmp(option, "--lan-name") == 0)
	{
		snprintf(console_window_settings.name, sizeof(console_window_settings.name), "%s", value);
		lan_sound = true;
	}
	else if (strcmp(option, "--lan-hashes") == 0)
	{
		lan_hashes = fopen(value, "w");
		lan_sound = true;
	}
	else if (strcmp(option, "--lan-port") == 0)
		lan_port = atoi(value);
	else if (strcmp(option, "--lan-loss") == 0)
		lan_loss = atoi(value);
	else if (strcmp(option, "--lan-at") == 0)
	{
		if (!take_lan_event(value))
		{
			fprintf(stderr, "%s: not FRAME:stall:MS, FRAME:leave, FRAME:quit or FRAME:diverge\n", value);
			return -1;
		}
	}
	else
		return 0;
	++*index;
	return 1;
}

void console_run_start(bool wide)
{
	wide_video = wide;
	console_window_settings.wide = wide ? CONSOLE_WIDE_16_9 : CONSOLE_WIDE_OFF;
	console_lan_test(lan_port, lan_loss);
	console_prepare_sprites(game_sprites, GAME_SPRITES_SIZE);
}

bool console_run_wants_sound(void)
{
	return lan_sound;
}

void console_run_end(void)
{
	if (lan_hashes)
		fclose(lan_hashes);
}
