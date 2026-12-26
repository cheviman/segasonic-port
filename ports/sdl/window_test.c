/**
 *    Name:        window_test.c
 *    Description: the window driven by a script, for its checks (window_test.h)
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The game controller is SDL's virtual one, so the game takes it as any other (its event, its place among the
 *    players, controls.ini), and the user's keyboard and mouse are left alone.
 */
#include "window_test.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE *script;
static char line[512];         /* the script's next line */
static int line_frame = -1;    /* and its frame; -1: none left */
static int frames;
static char capture[400];      /* the capture the next picture is for */
static SDL_Joystick *pads[4], *pad;    /* the game controllers plugged in, and the one the lines press */

static void read_line(void)
{
	int after = 0;

	line_frame = -1;
	while (script && fgets(line, sizeof(line), script))
	{
		line[strcspn(line, "\r\n")] = '\0';
		if (sscanf(line, "%d %n", &line_frame, &after) == 1 && after > 0)
		{
			memmove(line, line + after, strlen(line + after) + 1);
			return;
		}
		line_frame = -1;
	}
}

void window_test_hints(void)
{
	const char *const path = getenv("SEGASONIC_WINDOW_SCRIPT");

	SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");    /* (the window is not the one in front) */
	SDL_SetHint(SDL_HINT_WINDOW_ACTIVATE_WHEN_SHOWN, "0");
	script = path ? fopen(path, "r") : NULL;
	read_line();
}

/* The game controller 'number' (from 1) is the one the next lines press: plugged in the first time, a DualShock 4 for
   SDL with 'playstation' */
static void plug_pad(int number, bool playstation)
{
	SDL_VirtualJoystickDesc desc;
	SDL_JoystickID id;

	if (number < 1 || number > (int)SDL_arraysize(pads))
		return;
	pad = pads[number - 1];
	if (pad)
		return;
	SDL_INIT_INTERFACE(&desc);
	if (playstation)
	{
		desc.vendor_id = 0x054C;
		desc.product_id = 0x09CC;
	}
	desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
	desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
	desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
	desc.name = "window test";
	id = SDL_AttachVirtualJoystick(&desc);
	pad = pads[number - 1] = id ? SDL_OpenJoystick(id) : NULL;
	if (!pad)
		fprintf(stderr, "window test: no game controller: %s\n", SDL_GetError());
	else    /* (a trigger rests at the end of its axis) */
	{
		SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, -32768);
		SDL_SetJoystickVirtualAxis(pad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, -32768);
	}
}

static void send_finger(SDL_Window *window, const char *what, int number, float x, float y)
{
	SDL_Event event;

	SDL_zero(event);
	event.type = strcmp(what, "down") == 0 ? SDL_EVENT_FINGER_DOWN : strcmp(what, "up") == 0 ? SDL_EVENT_FINGER_UP
		: strcmp(what, "cancel") == 0 ? SDL_EVENT_FINGER_CANCELED : SDL_EVENT_FINGER_MOTION;
	event.tfinger.touchID = 1;
	event.tfinger.fingerID = (SDL_FingerID)number;
	event.tfinger.x = x;
	event.tfinger.y = y;
	event.tfinger.pressure = 1.0f;
	event.tfinger.windowID = SDL_GetWindowID(window);
	SDL_PushEvent(&event);
}

/* A key pressed and let go, for what reads its event (CONTROLS); the keyboard's state is left alone */
static void send_key(SDL_Window *window, const char *name)
{
	SDL_Event event;

	SDL_zero(event);
	event.key.windowID = SDL_GetWindowID(window);
	event.key.scancode = SDL_GetScancodeFromName(name);
	event.key.key = SDL_GetKeyFromScancode(event.key.scancode, SDL_KMOD_NONE, false);
	event.type = SDL_EVENT_KEY_DOWN;
	event.key.down = true;
	SDL_PushEvent(&event);
	event.type = SDL_EVENT_KEY_UP;
	event.key.down = false;
	SDL_PushEvent(&event);
}

static void do_line(SDL_Window *window)
{
	char what[32] = "", name[64] = "";
	int value = 0, height = 0;
	float x = 0.0f, y = 0.0f;

	sscanf(line, "%31s", what);
	if (strcmp(what, "press") == 0 || strcmp(what, "release") == 0)
	{
		sscanf(line, "%*s %63s", name);
		if (pad)
			SDL_SetJoystickVirtualButton(pad, SDL_GetGamepadButtonFromString(name), what[0] == 'p');
	}
	else if (strcmp(what, "axis") == 0 && sscanf(line, "%*s %63s %d", name, &value) == 2)
	{
		if (pad)
			SDL_SetJoystickVirtualAxis(pad, SDL_GetGamepadAxisFromString(name), (Sint16)value);
	}
	else if (strcmp(what, "pad") == 0 && sscanf(line, "%*s %d", &value) == 1)
		plug_pad(value, strstr(line, "playstation") != NULL);
	else if (strcmp(what, "key") == 0 && sscanf(line, "%*s %63[^\n]", name) == 1)
		send_key(window, name);
	else if (strcmp(what, "size") == 0 && sscanf(line, "%*s %d %d", &value, &height) == 2)
	{
		SDL_SetWindowBordered(window, false);    /* (a bordered one is held to the screen's size) */
		SDL_SetWindowSize(window, value, height);
		SDL_SyncWindow(window);
	}
	else if (strcmp(what, "full") == 0)
		SDL_SetWindowFullscreen(window, strstr(line, "yes") != NULL);
	else if (strcmp(what, "minimise") == 0)
		SDL_MinimizeWindow(window);
	else if (strcmp(what, "restore") == 0)
		SDL_RestoreWindow(window);
	else if (strcmp(what, "finger") == 0 && sscanf(line, "%*s %63s %d %f %f", name, &value, &x, &y) == 4)
		send_finger(window, name, value, x, y);
	else if (strcmp(what, "capture") == 0)
		sscanf(line, "%*s %399s", capture);
	else if (strcmp(what, "note") == 0)
		fprintf(stderr, "window test: %.3f s, frame %d:%s\n", (double)SDL_GetTicksNS() / 1e9, frames, line + 4);
	else if (strcmp(what, "quit") == 0)
	{
		SDL_Event event;

		SDL_zero(event);
		event.type = SDL_EVENT_QUIT;
		SDL_PushEvent(&event);
	}
	else
		fprintf(stderr, "window test: what is '%s'?\n", line);
}

void window_test_frame(SDL_Window *window)
{
	if (!script)
		return;
	if (frames++ == 0)
		plug_pad(1, false);
	for (; line_frame >= 0 && line_frame <= frames; read_line())
	{
		if (capture[0] && strncmp(line, "capture", 7) == 0)
			break;    /* (the one before has had no picture yet) */
		do_line(window);
	}
}

float window_test_screen(float hz)
{
	const char *const asked = getenv("SEGASONIC_TEST_HZ");

	return asked ? (float)atof(asked) : hz;
}

bool window_test_slow(int kind)
{
	const char *const asked = getenv("SEGASONIC_SLOW_PIXELS");
	int more = 0, first = 0;

	if (!asked || sscanf(asked, "%d,%d", &more, &first) != 2)
		return false;
	if (kind >= first)
		SDL_Delay((Uint32)more);
	return true;
}

void window_test_slow_mixer(bool gpu)
{
	const char *const asked = getenv("SEGASONIC_SLOW_MIXER");
	int more_gpu = 0, more_cpu = 0;

	if (asked && sscanf(asked, "%d,%d", &more_gpu, &more_cpu) == 2)
		SDL_Delay((Uint32)(gpu ? more_gpu : more_cpu));
}

void window_test_present(SDL_Renderer *renderer)
{
	SDL_Surface *shown;

	if (!capture[0])
		return;
	shown = SDL_RenderReadPixels(renderer, NULL);
	if (!shown || !SDL_SaveBMP(shown, capture))
		fprintf(stderr, "window test: no %s: %s\n", capture, SDL_GetError());
	else
		fprintf(stderr, "window test: %s, %d x %d, at frame %d\n", capture, shown->w, shown->h, frames);
	SDL_DestroySurface(shown);
	capture[0] = '\0';
}
