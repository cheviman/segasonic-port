/**
 *    Name:        actions.c
 *    Description: the keys and game controller buttons of each player's actions, which are held and pressed
 *                 this frame, and the file that keeps them (controls.ini)
 *    Version:     0.1.1
 *    Created:     19-10-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    The defaults below; controls.ini, beside the executable, keeps what the console's CONTROLS screen
 *    changes: a section a player, "[player 1]", and a line an action, "jump = Z, Space | a" (SDL's names of
 *    the keys, then of the buttons and the triggers, and the right stick's ways: "rightstickup"). A player's
 *    game controller is the one plugged in in their turn; its left stick counts as its directional pad.
 */
#include "actions.h"

#include <stdio.h>
#include <string.h>

#define NO_KEY     SDL_SCANCODE_UNKNOWN
#define NO_BUTTON  SDL_GAMEPAD_BUTTON_INVALID
#define STICK_DEAD 16000    /* how far a stick goes before it counts as a direction, */
#define TRIGGER_DEAD 8000   /* and a trigger as a button */
#define AXIS_BOUND 16384    /* CONTROLS takes an axis's button from halfway */
#define LINE_SIZE  256

/* controls.ini's version: 2 has the Switch's own buttons and no keys there (1, before, said no version) */
#define FILE_VERSION  2

/* The actions' names in controls.ini */
static const char *const action_names[ACTIONS] = {
	[ACTION_UP] = "up", [ACTION_DOWN] = "down", [ACTION_LEFT] = "left", [ACTION_RIGHT] = "right",
	[ACTION_ACCEPT] = "accept", [ACTION_BACK] = "back", [ACTION_START] = "start", [ACTION_JUMP] = "jump",
};

/* Player 1 the arrows (or WASD), Z or Space and Enter; player 2 IJKL, U and 2; player 3 the keypad's 8456,
   0 and 3; every one their game controller's pad, A, B and Start */
#ifndef __SWITCH__
static const SDL_Scancode default_keys[ACTION_PLAYERS][ACTIONS][ACTION_KEYS] = {
	{
		[ACTION_UP] = { SDL_SCANCODE_UP, SDL_SCANCODE_W }, [ACTION_DOWN] = { SDL_SCANCODE_DOWN, SDL_SCANCODE_S },
		[ACTION_LEFT] = { SDL_SCANCODE_LEFT, SDL_SCANCODE_A }, [ACTION_RIGHT] = { SDL_SCANCODE_RIGHT, SDL_SCANCODE_D },
		[ACTION_ACCEPT] = { SDL_SCANCODE_RETURN, SDL_SCANCODE_KP_ENTER, SDL_SCANCODE_Z, SDL_SCANCODE_SPACE },
#ifdef __ANDROID__
		[ACTION_BACK] = { SDL_SCANCODE_ESCAPE, SDL_SCANCODE_BACKSPACE, SDL_SCANCODE_AC_BACK },    /* (its back) */
#else
		[ACTION_BACK] = { SDL_SCANCODE_ESCAPE, SDL_SCANCODE_BACKSPACE },
#endif
		[ACTION_START] = { SDL_SCANCODE_RETURN, SDL_SCANCODE_KP_ENTER, SDL_SCANCODE_P },
		[ACTION_JUMP] = { SDL_SCANCODE_Z, SDL_SCANCODE_SPACE },
	},
	{
		[ACTION_UP] = { SDL_SCANCODE_I }, [ACTION_DOWN] = { SDL_SCANCODE_K },
		[ACTION_LEFT] = { SDL_SCANCODE_J }, [ACTION_RIGHT] = { SDL_SCANCODE_L },
		[ACTION_ACCEPT] = { SDL_SCANCODE_U }, [ACTION_BACK] = { SDL_SCANCODE_O },
		[ACTION_START] = { SDL_SCANCODE_2 }, [ACTION_JUMP] = { SDL_SCANCODE_U },
	},
	{
		[ACTION_UP] = { SDL_SCANCODE_KP_8 }, [ACTION_DOWN] = { SDL_SCANCODE_KP_5 },
		[ACTION_LEFT] = { SDL_SCANCODE_KP_4 }, [ACTION_RIGHT] = { SDL_SCANCODE_KP_6 },
		[ACTION_ACCEPT] = { SDL_SCANCODE_KP_0 }, [ACTION_BACK] = { SDL_SCANCODE_KP_PERIOD },
		[ACTION_START] = { SDL_SCANCODE_3 }, [ACTION_JUMP] = { SDL_SCANCODE_KP_0 },
	},
};
#endif

/* (an action with one button: none is SDL_GAMEPAD_BUTTON_INVALID, not 0, which is A) */
#define ONE_BUTTON(first)  { first, NO_BUTTON, NO_BUTTON }

#ifdef __SWITCH__
#define OLD_BUTTONS  old_buttons    /* (a computer's, the Switch's up to version 1) */

/* A Switch's controllers (outrunners-port's issues 68 and 92): the menus' OK is A and back is B, as Nintendo's; A or Y
   jumps, + is START. SDL's names are the places': A is at the right (EAST), B at the bottom, Y at the left */
static const SDL_GamepadButton default_buttons[ACTIONS][ACTION_BUTTONS] = {
	[ACTION_UP] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_UP), [ACTION_DOWN] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_DOWN),
	[ACTION_LEFT] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_LEFT), [ACTION_RIGHT] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_RIGHT),
	[ACTION_ACCEPT] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_EAST), [ACTION_BACK] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_SOUTH),
	[ACTION_START] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_START),
	[ACTION_JUMP] = { SDL_GAMEPAD_BUTTON_EAST, SDL_GAMEPAD_BUTTON_WEST, NO_BUTTON },
};
#else
#define OLD_BUTTONS  default_buttons
#endif

static const SDL_GamepadButton OLD_BUTTONS[ACTIONS][ACTION_BUTTONS] = {
	[ACTION_UP] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_UP), [ACTION_DOWN] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_DOWN),
	[ACTION_LEFT] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_LEFT), [ACTION_RIGHT] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_DPAD_RIGHT),
	[ACTION_ACCEPT] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_SOUTH), [ACTION_BACK] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_EAST),
	[ACTION_START] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_START), [ACTION_JUMP] = ONE_BUTTON(SDL_GAMEPAD_BUTTON_SOUTH),
};

action_binding action_bindings[ACTION_PLAYERS][ACTIONS];

static uint32_t held, pressed, player_held[ACTION_PLAYERS], player_pressed[ACTION_PLAYERS];
static uint32_t touched;    /* player 1's actions the touch screen holds (actions_touch) */
static char file_path[1024];

static void set_defaults(int player)
{
	for (int action = 0; action < ACTIONS; action++)
	{
		action_binding *binding = &action_bindings[player][action];

		binding->name = action_names[action];
		for (int key = 0; key < ACTION_KEYS; key++)
#ifdef __SWITCH__
			binding->keys[key] = NO_KEY;
#else
			binding->keys[key] = default_keys[player][action][key];    /* (0 is SDL_SCANCODE_UNKNOWN: none) */
#endif
		for (int button = 0; button < ACTION_BUTTONS; button++)
			binding->buttons[button] = default_buttons[action][button];
	}
}

/* The axes' buttons: each its axis and its way along it (a stick's up is its axis's minus), and its name in
   controls.ini where SDL has none (the triggers' are their axes') */
typedef struct
{
	SDL_GamepadButton button;
	SDL_GamepadAxis axis;
	int way, dead;
	const char *name;
} axis_button;

static const axis_button axis_buttons[] = {
	{ ACTION_LEFT_TRIGGER, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, 1, TRIGGER_DEAD, NULL },
	{ ACTION_RIGHT_TRIGGER, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, 1, TRIGGER_DEAD, NULL },
	{ ACTION_RIGHT_STICK_UP, SDL_GAMEPAD_AXIS_RIGHTY, -1, STICK_DEAD, "rightstickup" },
	{ ACTION_RIGHT_STICK_DOWN, SDL_GAMEPAD_AXIS_RIGHTY, 1, STICK_DEAD, "rightstickdown" },
	{ ACTION_RIGHT_STICK_LEFT, SDL_GAMEPAD_AXIS_RIGHTX, -1, STICK_DEAD, "rightstickleft" },
	{ ACTION_RIGHT_STICK_RIGHT, SDL_GAMEPAD_AXIS_RIGHTX, 1, STICK_DEAD, "rightstickright" },
};

static const axis_button *axis_of(SDL_GamepadButton button)
{
	for (size_t each = 0; each < SDL_arraysize(axis_buttons); each++)
		if (axis_buttons[each].button == button)
			return &axis_buttons[each];
	return NULL;
}

static bool button_held(SDL_Gamepad *pad, SDL_GamepadButton button)
{
	const axis_button *axis = axis_of(button);

	return axis ? SDL_GetGamepadAxis(pad, axis->axis) * axis->way > axis->dead : SDL_GetGamepadButton(pad, button);
}

SDL_GamepadButton actions_axis_button(SDL_GamepadAxis axis, int value)
{
	for (size_t each = 0; each < SDL_arraysize(axis_buttons); each++)
		if (axis_buttons[each].axis == axis && value * axis_buttons[each].way >= AXIS_BOUND)
			return axis_buttons[each].button;
	return NO_BUTTON;
}

static bool stick_says(SDL_Gamepad *pad, int action)
{
	const int x = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTX);
	const int y = SDL_GetGamepadAxis(pad, SDL_GAMEPAD_AXIS_LEFTY);

	switch (action)
	{
		case ACTION_UP: return y < -STICK_DEAD;
		case ACTION_DOWN: return y > STICK_DEAD;
		case ACTION_LEFT: return x < -STICK_DEAD;
		case ACTION_RIGHT: return x > STICK_DEAD;
		default: return false;
	}
}

bool actions_holds(int player, SDL_Gamepad *pad, int action)
{
	const bool *keys = SDL_GetKeyboardState(NULL);
	const action_binding *binding = &action_bindings[player][action];

	for (int key = 0; key < ACTION_KEYS; key++)
		if (binding->keys[key] != NO_KEY && keys[binding->keys[key]])
			return true;
	for (int button = 0; pad && button < ACTION_BUTTONS; button++)
		if (binding->buttons[button] != NO_BUTTON && button_held(pad, binding->buttons[button]))
			return true;
	return false;
}

void actions_read(SDL_Gamepad *const *controllers)
{
	const bool alt = (SDL_GetModState() & SDL_KMOD_ALT) != 0;    /* (Alt+Enter is full screen, not an action) */
	uint32_t now = 0;

	for (int player = 0; player < ACTION_PLAYERS; player++)
	{
		uint32_t mine = 0;

		for (int action = 0; action < ACTIONS && !alt; action++)
			if (actions_holds(player, controllers[player], action)
				|| (controllers[player] && stick_says(controllers[player], action)))
				mine |= ACTION_BIT(action);
		if (player == 0)
			mine |= touched;
		player_pressed[player] = mine & ~player_held[player];
		player_held[player] = mine;
		now |= mine;
	}
	pressed = now & ~held;
	held = now;
}

void actions_touch(uint32_t actions)
{
	touched = actions;
}

void actions_forget_pressed(void)
{
	pressed = 0;
	for (int player = 0; player < ACTION_PLAYERS; player++)
		player_pressed[player] = 0;
}

uint32_t actions_held(void)
{
	return held;
}

uint32_t actions_pressed(void)
{
	return pressed;
}

uint32_t actions_player_held(int player)
{
	return player_held[player];
}

uint32_t actions_player_pressed(int player)
{
	return player_pressed[player];
}

/* ---- controls.ini ---- */

static char *trimmed(char *text)
{
	char *end;

	while (*text == ' ' || *text == '\t')
		text++;
	end = text + strlen(text);
	while (end > text && (end[-1] == ' ' || end[-1] == '\t' || end[-1] == '\r' || end[-1] == '\n'))
		*--end = 0;
	return text;
}

/* A button's name in controls.ini: SDL's, the triggers' their axes' ("lefttrigger", "righttrigger"), the right stick's
   ways' the table's ("rightstickup") */
static const char *button_name(SDL_GamepadButton button)
{
	const axis_button *axis = axis_of(button);

	if (axis)
		return axis->name ? axis->name : SDL_GetGamepadStringForAxis(axis->axis);
	return SDL_GetGamepadStringForButton(button);
}

static SDL_GamepadButton named_button(const char *name)
{
	const SDL_GamepadAxis axis = SDL_GetGamepadAxisFromString(name);

	if (axis == SDL_GAMEPAD_AXIS_LEFT_TRIGGER)
		return ACTION_LEFT_TRIGGER;
	if (axis == SDL_GAMEPAD_AXIS_RIGHT_TRIGGER)
		return ACTION_RIGHT_TRIGGER;
	for (size_t each = 0; each < SDL_arraysize(axis_buttons); each++)
		if (axis_buttons[each].name && SDL_strcasecmp(axis_buttons[each].name, name) == 0)
			return axis_buttons[each].button;
	return SDL_GetGamepadButtonFromString(name);
}

/* One line "name = Key, Key | button, button": the player's action it names takes those, in place of its
   own */
static void read_line(int player, char *line)
{
	char *equals = strchr(line, '='), *bar, *part, *next;
	const char *name;
	action_binding *binding;
	int action, slot;

	if (line[0] == ';' || line[0] == '#' || !equals)
		return;
	*equals = 0;
	name = trimmed(line);
	for (action = 0; action < ACTIONS && strcmp(action_names[action], name) != 0; action++)
		;
	if (action == ACTIONS)
		return;
	binding = &action_bindings[player][action];
	bar = strchr(equals + 1, '|');
	if (bar)
		*bar = 0;
	for (slot = 0; slot < ACTION_KEYS; slot++)
		binding->keys[slot] = NO_KEY;
	for (slot = 0; slot < ACTION_BUTTONS; slot++)
		binding->buttons[slot] = NO_BUTTON;
	for (part = equals + 1, slot = 0; part && slot < ACTION_KEYS; part = next)
	{
		next = strchr(part, ',');
		if (next)
			*next++ = 0;
#ifndef __SWITCH__    /* (it has no keyboard: its files had a computer's keys) */
		if (*trimmed(part))
			binding->keys[slot++] = SDL_GetScancodeFromName(trimmed(part));
#endif
	}
	for (part = bar ? bar + 1 : NULL, slot = 0; part && slot < ACTION_BUTTONS; part = next)
	{
		next = strchr(part, ',');
		if (next)
			*next++ = 0;
		if (*trimmed(part))
			binding->buttons[slot++] = named_button(trimmed(part));
	}
}

#ifdef __SWITCH__
/* Whether the player's buttons are the defaults of before */
static bool has_old_buttons(int player)
{
	for (int action = 0; action < ACTIONS; action++)
		for (int slot = 0; slot < ACTION_BUTTONS; slot++)
			if (action_bindings[player][action].buttons[slot] != old_buttons[action][slot])
				return false;
	return true;
}
#endif

void actions_open(const char *path)
{
	FILE *file;
	char line[LINE_SIZE];
	int player = 0, number = 0, version = 1;

	for (int each = 0; each < ACTION_PLAYERS; each++)
		set_defaults(each);
	SDL_strlcpy(file_path, path, sizeof(file_path));
	file = fopen(file_path, "r");
	if (!file)
	{
		actions_save();
		return;
	}
	while (fgets(line, sizeof(line), file))
	{
		/* "version = N" before the players; "[player N]" starts that player's lines (the lines before any are
		   player 1's) */
		if (sscanf(trimmed(line), "version = %d", &number) == 1)
			version = number;
		else if (sscanf(trimmed(line), "[player %d]", &number) == 1)
			player = number >= 1 && number <= ACTION_PLAYERS ? number - 1 : -1;
		else if (player >= 0)
			read_line(player, line);
	}
	fclose(file);
	if (version >= FILE_VERSION)
		return;
#ifdef __SWITCH__
	for (int each = 0; each < ACTION_PLAYERS; each++)
		if (has_old_buttons(each))
			set_defaults(each);    /* (a player's own stay) */
#endif
	actions_save();
}

void actions_save(void)
{
	FILE *file = fopen(file_path, "w");

	if (!file)
		return;
#ifdef __SWITCH__
	fputs("; The console's controls, a section a player: an action a line, its buttons after |, 3 at the most.\n"
		"; a, b, x and y are the buttons' places, not their letters: a is the one at the bottom (B here), b at the\n"
		"; right (A), x at the left (Y) and y at the top (X). leftshoulder and rightshoulder are L and R,\n"
		"; lefttrigger and righttrigger ZL and ZR, back and start - and +; the right stick's ways are rightstickup,\n"
		"; rightstickdown, rightstickleft and rightstickright. OPTIONS > CONTROLS writes this file; it can be\n"
		"; changed by hand too.\n", file);
#else
	fputs("; The console's controls, a section a player: an action a line, its keys (SDL's names), then after |\n"
		"; its game controller buttons, triggers (lefttrigger, righttrigger) and right stick's ways (rightstickup,\n"
		"; rightstickdown, rightstickleft, rightstickright). OPTIONS > CONTROLS writes this file; it can be changed\n"
		"; by hand too, and there an action can have 4 keys and 3 buttons.\n", file);
#endif
	fprintf(file, "version = %d\n", FILE_VERSION);
	for (int player = 0; player < ACTION_PLAYERS; player++)
	{
		fprintf(file, "\n[player %d]\n", player + 1);
		for (int action = 0; action < ACTIONS; action++)
		{
			const action_binding *binding = &action_bindings[player][action];
			bool first = true;

			fprintf(file, "%s =", binding->name);
			for (int key = 0; key < ACTION_KEYS; key++)
				if (binding->keys[key] != NO_KEY)
				{
					fprintf(file, "%s %s", first ? "" : ",", SDL_GetScancodeName(binding->keys[key]));
					first = false;
				}
			fputs(" |", file);
			first = true;
			for (int button = 0; button < ACTION_BUTTONS; button++)
				if (binding->buttons[button] != NO_BUTTON)
				{
					fprintf(file, "%s %s", first ? "" : ",", button_name(binding->buttons[button]));
					first = false;
				}
			fputs("\n", file);
		}
	}
	fclose(file);
}

void actions_defaults(int player)
{
	set_defaults(player);
	actions_save();
}

/* Whether two of a player's actions may have the same key or button: the menus' accept is the game's jump, and Enter the
   menus' accept and the game's start, as by default. Any other two would be done at once */
static bool may_share(int one, int other)
{
	return (one == ACTION_ACCEPT && (other == ACTION_JUMP || other == ACTION_START))
		|| (other == ACTION_ACCEPT && (one == ACTION_JUMP || one == ACTION_START));
}

/* The key or button the player pressed for 'action' (its scancode or its number, in 'slots' of a binding): the action's
   only one, the ones it had before let go of it (outrunners-port's issue 56: a control still answered to what it had
   before), and the player's other actions let go of it too, but those that may share it. An action left with none takes
   the one 'action' had, where no other would be done with it; the menus' accept is never left without: a handheld with no
   keys could not choose DEFAULTS any more, so there nothing changes. More than one is controls.ini's, by hand */
static int *slots_of(int player, int action, bool keys)
{
	return keys ? (int *)action_bindings[player][action].keys : (int *)action_bindings[player][action].buttons;
}

static bool taken_by_other(int player, int action, bool keys, int what)
{
	const int count = keys ? ACTION_KEYS : ACTION_BUTTONS;

	for (int other = 0; other < ACTIONS; other++)
		for (int slot = 0; other != action && !may_share(action, other) && slot < count; slot++)
			if (slots_of(player, other, keys)[slot] == what)
				return true;
	return false;
}

static void bind(int player, int action, bool keys, int what)
{
	const int count = keys ? ACTION_KEYS : ACTION_BUTTONS, none = keys ? (int)NO_KEY : (int)NO_BUTTON;
	int *const mine = slots_of(player, action, keys);
	const int had = mine[0];
	action_binding kept[ACTIONS];

	memcpy(kept, action_bindings[player], sizeof(kept));
	for (int slot = 0; slot < count; slot++)
		mine[slot] = slot == 0 ? what : none;
	for (int other = 0; other < ACTIONS; other++)
	{
		int *const slots = slots_of(player, other, keys);

		if (other == action || may_share(action, other))
			continue;
		for (int slot = count - 1; slot >= 0; slot--)
			if (slots[slot] == what)
			{
				memmove(&slots[slot], &slots[slot + 1], (size_t)(count - 1 - slot) * sizeof(slots[0]));
				slots[count - 1] = none;
				if (slots[0] == none && had != none && had != what && !taken_by_other(player, other, keys, had))
					slots[0] = had;
			}
		if (other == ACTION_ACCEPT && slots[0] == none)
		{
			memcpy(action_bindings[player], kept, sizeof(kept));
			return;
		}
	}
	actions_save();
}

void actions_bind_key(int player, int action, SDL_Scancode key)
{
	bind(player, action, true, (int)key);
}

void actions_bind_button(int player, int action, SDL_GamepadButton button)
{
	bind(player, action, false, (int)button);
}
