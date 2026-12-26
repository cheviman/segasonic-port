/**
 *    Name:        prompts.c
 *    Description: the CONTROLS page's pictures of the keys and the game controller's buttons
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The pictures are Kenney's Input Prompts Pixel (CC0, prompts/License.txt): input_prompts.bmp, 16 x 16 tiles. The
 *    buttons are drawn as the player's own game controller has them, as outrunners-port's CONTROLS does: PlayStation's
 *    symbols for a DualShock or a DualSense, the Switch's own there, else the letters.
 */
#include "prompts.h"
#include "actions.h"
#include "console.h"
#include "video/picture.h"
#include "video/port_picture.h"

#include <stdio.h>
#include <string.h>

#ifdef __SWITCH__
#include <switch.h>    /* hidGetNpadStyleSet: a Pro Controller or the Joy-Con */
#endif

typedef struct
{
	int what;      /* an SDL_Scancode or an SDL_GamepadButton */
	uint8_t row, column, tiles;    /* where in the sheet, and how many tiles wide */
	uint8_t over;  /* a tile of the same row drawn over it (the rest of PlayStation's symbols), or 0 */
} prompt;

#ifndef __SWITCH__
static const prompt key_prompts[] = {
	{ SDL_SCANCODE_ESCAPE, 0, 17, 1 }, { SDL_SCANCODE_F1, 0, 18, 1 }, { SDL_SCANCODE_F2, 0, 19, 1 },
	{ SDL_SCANCODE_F3, 0, 20, 1 }, { SDL_SCANCODE_F4, 0, 21, 1 }, { SDL_SCANCODE_F5, 0, 22, 1 },
	{ SDL_SCANCODE_F6, 0, 23, 1 }, { SDL_SCANCODE_F7, 0, 24, 1 }, { SDL_SCANCODE_F8, 0, 25, 1 },
	{ SDL_SCANCODE_F9, 0, 26, 1 }, { SDL_SCANCODE_F10, 0, 27, 1 }, { SDL_SCANCODE_F11, 0, 28, 1 },
	{ SDL_SCANCODE_F12, 0, 29, 1 },
	{ SDL_SCANCODE_1, 1, 17, 1 }, { SDL_SCANCODE_2, 1, 18, 1 }, { SDL_SCANCODE_3, 1, 19, 1 },
	{ SDL_SCANCODE_4, 1, 20, 1 }, { SDL_SCANCODE_5, 1, 21, 1 }, { SDL_SCANCODE_6, 1, 22, 1 },
	{ SDL_SCANCODE_7, 1, 23, 1 }, { SDL_SCANCODE_8, 1, 24, 1 }, { SDL_SCANCODE_9, 1, 25, 1 },
	{ SDL_SCANCODE_0, 1, 26, 1 }, { SDL_SCANCODE_MINUS, 1, 27, 1 }, { SDL_SCANCODE_EQUALS, 1, 29, 1 },
	{ SDL_SCANCODE_BACKSPACE, 1, 32, 2 },
	{ SDL_SCANCODE_Q, 2, 17, 1 }, { SDL_SCANCODE_W, 2, 18, 1 }, { SDL_SCANCODE_E, 2, 19, 1 },
	{ SDL_SCANCODE_R, 2, 20, 1 }, { SDL_SCANCODE_T, 2, 21, 1 }, { SDL_SCANCODE_Y, 2, 22, 1 },
	{ SDL_SCANCODE_U, 2, 23, 1 }, { SDL_SCANCODE_I, 2, 24, 1 }, { SDL_SCANCODE_O, 2, 25, 1 },
	{ SDL_SCANCODE_P, 2, 26, 1 }, { SDL_SCANCODE_LEFTBRACKET, 2, 27, 1 }, { SDL_SCANCODE_RIGHTBRACKET, 2, 28, 1 },
	{ SDL_SCANCODE_BACKSLASH, 2, 31, 1 },
	{ SDL_SCANCODE_A, 3, 18, 1 }, { SDL_SCANCODE_S, 3, 19, 1 }, { SDL_SCANCODE_D, 3, 20, 1 },
	{ SDL_SCANCODE_F, 3, 21, 1 }, { SDL_SCANCODE_G, 3, 22, 1 }, { SDL_SCANCODE_H, 3, 23, 1 },
	{ SDL_SCANCODE_J, 3, 24, 1 }, { SDL_SCANCODE_K, 3, 25, 1 }, { SDL_SCANCODE_L, 3, 26, 1 },
	{ SDL_SCANCODE_APOSTROPHE, 3, 27, 1 }, { SDL_SCANCODE_SEMICOLON, 3, 30, 1 },
	{ SDL_SCANCODE_RETURN, 3, 32, 2 }, { SDL_SCANCODE_KP_ENTER, 3, 32, 2 },
	{ SDL_SCANCODE_Z, 4, 19, 1 }, { SDL_SCANCODE_X, 4, 20, 1 }, { SDL_SCANCODE_C, 4, 21, 1 },
	{ SDL_SCANCODE_V, 4, 22, 1 }, { SDL_SCANCODE_B, 4, 23, 1 }, { SDL_SCANCODE_N, 4, 24, 1 },
	{ SDL_SCANCODE_M, 4, 25, 1 }, { SDL_SCANCODE_COMMA, 4, 26, 1 }, { SDL_SCANCODE_PERIOD, 4, 27, 1 },
	{ SDL_SCANCODE_SLASH, 4, 29, 1 },
	{ SDL_SCANCODE_UP, 4, 30, 1 }, { SDL_SCANCODE_RIGHT, 4, 31, 1 }, { SDL_SCANCODE_DOWN, 4, 32, 1 },
	{ SDL_SCANCODE_LEFT, 4, 33, 1 },
	{ SDL_SCANCODE_LALT, 5, 17, 2 }, { SDL_SCANCODE_RALT, 5, 17, 2 }, { SDL_SCANCODE_TAB, 5, 19, 2 },
	{ SDL_SCANCODE_DELETE, 5, 21, 2 }, { SDL_SCANCODE_END, 5, 23, 2 },
	{ SDL_SCANCODE_LCTRL, 6, 17, 2 }, { SDL_SCANCODE_RCTRL, 6, 17, 2 }, { SDL_SCANCODE_CAPSLOCK, 6, 19, 2 },
	{ SDL_SCANCODE_HOME, 6, 21, 2 }, { SDL_SCANCODE_PAGEUP, 6, 23, 2 }, { SDL_SCANCODE_PAGEDOWN, 6, 25, 2 },
	{ SDL_SCANCODE_SPACE, 6, 32, 2 },
	{ SDL_SCANCODE_LSHIFT, 7, 17, 2 }, { SDL_SCANCODE_RSHIFT, 7, 17, 2 }, { SDL_SCANCODE_INSERT, 7, 19, 2 },
	{ SDL_SCANCODE_PAUSE, 7, 25, 2 },
};
#endif

static const prompt button_prompts[] = {
#ifdef __SWITCH__
	/* a Switch's own: B at the bottom, A at the right, Y at the left and X at the top, a Pro Controller's pad
	   (joycon_prompts has the Joy-Con's), - and +, L, R, ZL and ZR, HOME and the capture's */
	{ SDL_GAMEPAD_BUTTON_SOUTH, 0, 14, 1 }, { SDL_GAMEPAD_BUTTON_EAST, 0, 13, 1 },
	{ SDL_GAMEPAD_BUTTON_WEST, 0, 16, 1 }, { SDL_GAMEPAD_BUTTON_NORTH, 0, 15, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_UP, 3, 1, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 3, 2, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_DOWN, 3, 3, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_LEFT, 3, 4, 1 },
	{ SDL_GAMEPAD_BUTTON_BACK, 20, 13, 1 }, { SDL_GAMEPAD_BUTTON_START, 20, 14, 1 },
	{ SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 22, 15, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 22, 16, 1 },
	{ ACTION_LEFT_TRIGGER, 22, 13, 1 }, { ACTION_RIGHT_TRIGGER, 22, 14, 1 },
	{ SDL_GAMEPAD_BUTTON_GUIDE, 20, 2, 1 }, { SDL_GAMEPAD_BUTTON_MISC1, 20, 12, 1 },
#else
	{ SDL_GAMEPAD_BUTTON_SOUTH, 0, 4, 1 }, { SDL_GAMEPAD_BUTTON_EAST, 0, 5, 1 },
	{ SDL_GAMEPAD_BUTTON_WEST, 0, 6, 1 }, { SDL_GAMEPAD_BUTTON_NORTH, 0, 7, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_UP, 1, 1, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 1, 2, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_DOWN, 1, 3, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_LEFT, 1, 4, 1 },
	{ SDL_GAMEPAD_BUTTON_BACK, 18, 4, 1 }, { SDL_GAMEPAD_BUTTON_START, 18, 5, 1 },
	{ SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 18, 7, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 18, 8, 1 },
	{ ACTION_LEFT_TRIGGER, 18, 9, 1 }, { ACTION_RIGHT_TRIGGER, 18, 10, 1 },
	{ SDL_GAMEPAD_BUTTON_GUIDE, 18, 2, 1 }, { SDL_GAMEPAD_BUTTON_MISC1, 18, 6, 1 },
#endif
	{ SDL_GAMEPAD_BUTTON_LEFT_STICK, 12, 16, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_STICK, 14, 16, 1 },
	{ ACTION_RIGHT_STICK_UP, 14, 9, 1 }, { ACTION_RIGHT_STICK_RIGHT, 14, 10, 1 },
	{ ACTION_RIGHT_STICK_DOWN, 14, 11, 1 }, { ACTION_RIGHT_STICK_LEFT, 14, 12, 1 },
};

#ifndef SEGASONIC_HANDHELD_KEYS    /* (some of Anbernic's handhelds have no stick) */
#define LEFT_STICK 1
/* The left stick is the trackball and the directions always, besides the actions' own buttons */
static const prompt stick_prompts[] = {
	{ ACTION_UP, 12, 9, 1 }, { ACTION_RIGHT, 12, 10, 1 }, { ACTION_DOWN, 12, 11, 1 }, { ACTION_LEFT, 12, 12, 1 },
};
#endif

#ifdef __SWITCH__
/* A Joy-Con has four buttons where a Pro Controller has its pad */
static const prompt other_prompts[] = {
	{ SDL_GAMEPAD_BUTTON_DPAD_UP, 22, 9, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_RIGHT, 22, 10, 1 },
	{ SDL_GAMEPAD_BUTTON_DPAD_DOWN, 22, 11, 1 }, { SDL_GAMEPAD_BUTTON_DPAD_LEFT, 22, 12, 1 },
};
#else
/* A DualShock's or a DualSense's own, where they differ: cross, circle, square and triangle (each its button and
   the tile with the rest of its symbol, as the sheet has them), L1, R1, L2 and R2 */
static const prompt other_prompts[] = {
	{ SDL_GAMEPAD_BUTTON_SOUTH, 16, 23, 1, 24 }, { SDL_GAMEPAD_BUTTON_EAST, 16, 19, 1, 20 },
	{ SDL_GAMEPAD_BUTTON_WEST, 16, 21, 1, 22 }, { SDL_GAMEPAD_BUTTON_NORTH, 16, 17, 1, 18 },
	{ SDL_GAMEPAD_BUTTON_LEFT_SHOULDER, 18, 19, 1 }, { SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER, 18, 20, 1 },
	{ ACTION_LEFT_TRIGGER, 18, 17, 1 }, { ACTION_RIGHT_TRIGGER, 18, 18, 1 },
};
#endif

#define PROMPT_SIZE  16
#define PROMPT_GAP   4
#define PROMPT_CLEAR 0xFFFF00FFu    /* magenta: the sheet's see-through */

static SDL_Surface *sheet;    /* input_prompts.bmp, as ARGB */
static uint32_t picture[PICTURE_MAX_WIDTH * PICTURE_HEIGHT];

void prompts_load(const char *base)
{
	char path[1024];
	SDL_Surface *loaded;

	snprintf(path, sizeof(path), "%sinput_prompts.bmp", base);
	loaded = SDL_LoadBMP(path);
	if (!loaded)
	{
		fprintf(stderr, "no %s: CONTROLS has the names alone\n", path);
		return;
	}
	sheet = SDL_ConvertSurface(loaded, SDL_PIXELFORMAT_ARGB8888);
	SDL_DestroySurface(loaded);
}

static const prompt *find_prompt(const prompt *list, size_t count, int what)
{
	for (size_t i = 0; i < count; i++)
		if (list[i].what == what)
			return &list[i];
	return NULL;
}

/* One prompt into the picture, its top left at (x, y): its tiles, and the one over them where it has one */
static void draw_prompt(const prompt *icon, int x, int y)
{
	const uint32_t *pixels = (const uint32_t *)sheet->pixels;
	const int pitch = sheet->pitch / 4;

	for (int layer = 0; layer < (icon->over ? 2 : 1); layer++)
	{
		const int from = layer == 0 ? icon->column : icon->over;

		for (int row = 0; row < PROMPT_SIZE; row++)
			for (int column = 0; column < PROMPT_SIZE * (layer == 0 ? icon->tiles : 1); column++)
			{
				const uint32_t color = pixels[(icon->row * PROMPT_SIZE + row) * pitch + from * PROMPT_SIZE + column];

				if ((color | 0xFF000000u) == PROMPT_CLEAR || y + row < 0 || y + row >= PICTURE_HEIGHT
					|| x + column >= PICTURE_MAX_WIDTH)
					continue;
				picture[(y + row) * PICTURE_MAX_WIDTH + x + column] = color | 0xFF000000u;
			}
	}
}

/* Whether the player's buttons are other_prompts' where those have them */
#ifdef __SWITCH__
static bool has_others(int player, SDL_Gamepad *pad)
{
	const u32 style = hidGetNpadStyleSet((HidNpadIdType)(HidNpadIdType_No1 + player))
		| (player == 0 ? hidGetNpadStyleSet(HidNpadIdType_Handheld) : 0u);

	(void)pad;
	return (style & HidNpadStyleTag_NpadFullKey) == 0;
}
#elif !defined(SEGASONIC_HANDHELD) || defined(SEGASONIC_TOUCH)
/* PlayStation's for SDL's type of the controller; with none plugged in, RecompLauncher's RECOMPLAUNCHER_PAD
   ("playstation" or "xbox", the player's) says which */
static bool has_others(int player, SDL_Gamepad *pad)
{
	const char *const asked = SDL_getenv("RECOMPLAUNCHER_PAD");

	(void)player;
	if (pad)
	{
		const SDL_GamepadType type = SDL_GetGamepadType(pad);

		return type == SDL_GAMEPAD_TYPE_PS3 || type == SDL_GAMEPAD_TYPE_PS4 || type == SDL_GAMEPAD_TYPE_PS5;
	}
	return asked && strcmp(asked, "playstation") == 0;
}
#else
static bool has_others(int player, SDL_Gamepad *pad)    /* (a handheld's are its own buttons: the letters) */
{
	(void)player;
	(void)pad;
	return false;
}
#endif

#ifndef __SWITCH__    /* (it has no keyboard) */
/* An action's keys, each in its column, the third one close after the second where it fits: all of them but one with the
   picture of another (Enter and the keypad's) or without one */
static void draw_keys(const action_binding *binding, int y)
{
	const prompt *drawn[ACTION_KEYS];
	int count = 0, end = 0;

	for (int key = 0; key < ACTION_KEYS; key++)
	{
		const prompt *const icon = find_prompt(key_prompts, SDL_arraysize(key_prompts), binding->keys[key]);
		int x = count == 0 ? CONSOLE_CONTROLS_KEYS_X : CONSOLE_CONTROLS_SECOND_X;
		bool again = false;

		for (int before = 0; before < count; before++)
			again |= icon && drawn[before]->row == icon->row && drawn[before]->column == icon->column;
		if (!icon || again)
			continue;
		if (count >= 2)
			x = end + PROMPT_GAP;
		if (x + icon->tiles * PROMPT_SIZE > CONSOLE_CONTROLS_BUTTON_X)
			return;
		draw_prompt(icon, picture_side() + x, y);
		drawn[count++] = icon;
		end = x + icon->tiles * PROMPT_SIZE;
	}
}
#endif

const uint32_t *prompts_over(const uint32_t *pixels, int player, SDL_Gamepad *pad)
{
	const action_binding *const bindings = action_bindings[player];
	const bool others = has_others(player, pad);

	if (!sheet)
		return pixels;
	memcpy(picture, pixels, sizeof(picture));
	for (int action = 0; action < ACTIONS; action++)
	{
		const int y = console_controls_row(action) * 8 - 4;
		int x = picture_side() + CONSOLE_CONTROLS_BUTTON_X;
		const prompt *icon;

#ifndef __SWITCH__
		draw_keys(&bindings[action], y);
#endif
		for (int button = 0; button < ACTION_BUTTONS; button++)
		{
			const int what = bindings[action].buttons[button];

			icon = others ? find_prompt(other_prompts, SDL_arraysize(other_prompts), what) : NULL;
			if (!icon && !(icon = find_prompt(button_prompts, SDL_arraysize(button_prompts), what)))
				continue;
			draw_prompt(icon, x, y);
			x += PROMPT_SIZE + PROMPT_GAP;
		}
#ifdef LEFT_STICK
		if ((icon = find_prompt(stick_prompts, SDL_arraysize(stick_prompts), action)) != NULL)
			draw_prompt(icon, x, y);
#endif
	}
	return picture;
}
