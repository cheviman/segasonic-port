/**
 *    Name:        generic_joystick.h
 *    Description: the USB joysticks SDL has no game controller mapping for (DragonRise's "Generic USB Joystick", the
 *                 boards of home made arcade sticks), made game controllers with a common layout
 *    Version:     0.1.0
 *    Created:     30-12-2026
 *    Modified:    30-12-2026
 *    Author:      Sebastian Toyos, from andresadmim's report and layout (tmnt-port's pull request 38)
 *
 *    license:BSD-3-Clause
 *    The same file in every port on SDL 3. The game reads its players' controls as SDL's game controllers, and a
 *    joystick without a mapping is none: the game never saw it. Here it is given one (SDL_AddGamepadMapping), and SDL
 *    itself makes it a game controller from then on (SDL_EVENT_GAMEPAD_ADDED): the menus, the pause, CONTROLS and the
 *    game take it as any other, with nothing of theirs changed.
 *    - The layout: buttons 0 to 3 are A, B, X, Y; 4 and 5 the shoulders; 6 and 7 the triggers; 8 Back; 9 Start; 10
 *      and 11 the sticks' clicks; hat 0 the pad; axes 0 and 1 the left stick. A guess, as these boards do not say
 *      what each button is: CONTROLS binds them otherwise, and a line in gamecontrollerdb.txt goes over it (the
 *      joystick has a mapping then, and is not looked at here).
 *    - At its first button pressed, not as it is plugged in: some keyboards, mice and other devices show a joystick
 *      nobody plays with, which would take player 1 from the game controller plugged in after it.
 *    - Not a wheel or a throttle, whose axes rest away from their middle, nor a device with fewer than two buttons or
 *      without a hat or two axes.
 *    Nothing on the Switch and on the handhelds with SDL 2 (sdl2_layer.h): their controls are the device's own.
 */
#ifndef GENERIC_JOYSTICK_H
#define GENERIC_JOYSTICK_H

#include "port_sdl.h"

#if SDL_MAJOR_VERSION >= 3 && !defined(__SWITCH__)
#include <stdbool.h>
#include <stdio.h>

#define GENERIC_JOYSTICKS     8     /* watched at once */
#define GENERIC_MAPPING_SIZE  512

static struct
{
	SDL_Joystick *joystick;    /* open while it is plugged in: SDL tells the buttons of the open ones alone */
	bool mapped;               /* a game controller already */
} generic_joysticks[GENERIC_JOYSTICKS];

/* A joystick without a mapping plugged in: watched, if it may be a player's */
static void generic_joystick_added(SDL_JoystickID which)
{
	const SDL_JoystickType type = SDL_GetJoystickTypeForID(which);

	if (SDL_IsGamepad(which) || type == SDL_JOYSTICK_TYPE_WHEEL || type == SDL_JOYSTICK_TYPE_THROTTLE)
		return;
	for (int slot = 0; slot < GENERIC_JOYSTICKS; slot++)
		if (!generic_joysticks[slot].joystick)
		{
			SDL_Joystick *joystick = SDL_OpenJoystick(which);

			if (joystick && (SDL_GetNumJoystickButtons(joystick) < 2
				|| (SDL_GetNumJoystickHats(joystick) < 1 && SDL_GetNumJoystickAxes(joystick) < 2)))
			{
				SDL_CloseJoystick(joystick);
				return;
			}
			generic_joysticks[slot].joystick = joystick;
			generic_joysticks[slot].mapped = false;
			return;
		}
}

/* The joystick's mapping, SDL's line for it: the layout above, of the buttons, hat and axes it has */
static void generic_joystick_map(SDL_Joystick *joystick)
{
	static const char *const buttons[] = { "a", "b", "x", "y", "leftshoulder", "rightshoulder", "lefttrigger",
		"righttrigger", "back", "start", "leftstick", "rightstick" };
	char mapping[GENERIC_MAPPING_SIZE], guid[33], name[64];
	const char *own_name = SDL_GetJoystickName(joystick);
	size_t length;

	SDL_strlcpy(name, own_name && own_name[0] ? own_name : "Generic joystick", sizeof(name));
	for (char *at = name; *at; at++)
		if (*at == ',')
			*at = ' ';    /* (the line's own separator) */
	SDL_GUIDToString(SDL_GetJoystickGUID(joystick), guid, sizeof(guid));
	SDL_snprintf(mapping, sizeof(mapping), "%s,%s,", guid, name);
	for (int button = 0; button < (int)SDL_arraysize(buttons) && button < SDL_GetNumJoystickButtons(joystick); button++)
	{
		length = SDL_strlen(mapping);
		SDL_snprintf(mapping + length, sizeof(mapping) - length, "%s:b%d,", buttons[button], button);
	}
	if (SDL_GetNumJoystickHats(joystick) > 0)
		SDL_strlcat(mapping, "dpup:h0.1,dpright:h0.2,dpdown:h0.4,dpleft:h0.8,", sizeof(mapping));
	if (SDL_GetNumJoystickAxes(joystick) > 1)
		SDL_strlcat(mapping, "leftx:a0,lefty:a1,", sizeof(mapping));
	if (SDL_AddGamepadMapping(mapping) < 0)
		fprintf(stderr, "Generic joystick: SDL takes no mapping: %s\n", SDL_GetError());
	else    /* (the line a player corrects in gamecontrollerdb.txt) */
		fprintf(stderr, "Generic joystick: %splatform:%s,\n", mapping, SDL_GetPlatform());
}

/* Every event of the window's, before the game looks at it */
static void generic_joystick_event(const SDL_Event *event)
{
	if (event->type == SDL_EVENT_JOYSTICK_ADDED)
		generic_joystick_added(event->jdevice.which);
	else if (event->type == SDL_EVENT_JOYSTICK_REMOVED || event->type == SDL_EVENT_JOYSTICK_BUTTON_DOWN)
	{
		const bool removed = event->type == SDL_EVENT_JOYSTICK_REMOVED;
		const SDL_JoystickID which = removed ? event->jdevice.which : event->jbutton.which;

		for (int slot = 0; slot < GENERIC_JOYSTICKS; slot++)
		{
			SDL_Joystick *joystick = generic_joysticks[slot].joystick;

			if (!joystick || SDL_GetJoystickID(joystick) != which)
				continue;
			if (removed)
			{
				SDL_CloseJoystick(joystick);
				generic_joysticks[slot].joystick = NULL;
			}
			else if (!generic_joysticks[slot].mapped)
			{
				generic_joysticks[slot].mapped = true;
				if (!SDL_IsGamepad(which))    /* (one of its kind may have brought the mapping) */
					generic_joystick_map(joystick);
			}
		}
	}
}
#else
#define generic_joystick_event(event) ((void)0)
#endif

#endif
