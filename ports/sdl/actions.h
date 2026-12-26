/**
 *    Name:        actions.h
 *    Description: the keys and game controller buttons of each player's actions (console/console_actions.h),
 *                 which are held and pressed this frame, and controls.ini
 *    Version:     0.1.1
 *    Created:     19-10-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 */
#ifndef SEGASONIC_PORT_ACTIONS_H
#define SEGASONIC_PORT_ACTIONS_H

#include "console_actions.h"

#include "port_sdl.h"
#include <stdbool.h>
#include <stdint.h>

#define ACTION_PLAYERS  3
#define ACTION_KEYS     4
#define ACTION_BUTTONS  3

/* The triggers and the right stick's ways as buttons of the bindings, past SDL's own (its game controller has them as
   axes). The left stick is the trackball, and the menus' directions, always */
#define ACTION_LEFT_TRIGGER       ((SDL_GamepadButton)SDL_GAMEPAD_BUTTON_COUNT)
#define ACTION_RIGHT_TRIGGER      ((SDL_GamepadButton)(SDL_GAMEPAD_BUTTON_COUNT + 1))
#define ACTION_RIGHT_STICK_UP     ((SDL_GamepadButton)(SDL_GAMEPAD_BUTTON_COUNT + 2))
#define ACTION_RIGHT_STICK_DOWN   ((SDL_GamepadButton)(SDL_GAMEPAD_BUTTON_COUNT + 3))
#define ACTION_RIGHT_STICK_LEFT   ((SDL_GamepadButton)(SDL_GAMEPAD_BUTTON_COUNT + 4))
#define ACTION_RIGHT_STICK_RIGHT  ((SDL_GamepadButton)(SDL_GAMEPAD_BUTTON_COUNT + 5))

typedef struct
{
	const char *name;                                  /* as the settings file says it */
	SDL_Scancode keys[ACTION_KEYS];                    /* SDL_SCANCODE_UNKNOWN: none */
	SDL_GamepadButton buttons[ACTION_BUTTONS];  /* SDL_GAMEPAD_BUTTON_INVALID: none; or a trigger */
} action_binding;

/* Each player's: their keys, and the buttons of their own game controller (the first one plugged in is
   player 1's, the second player 2's...) */
extern action_binding action_bindings[ACTION_PLAYERS][ACTIONS];

/* controls.ini at 'path': read (the defaults where it says nothing), or written when there is none */
void actions_open(const char *path);
void actions_save(void);
void actions_defaults(int player);    /* (and saved) */

/* The key or the game controller button pressed for a player's 'action' on the CONTROLS screen: its only one now (the
   ones it had before let go of it), and no longer that of any other of the player's actions it would do at the same
   time (and saved) */
void actions_bind_key(int player, int action, SDL_Scancode key);
void actions_bind_button(int player, int action, SDL_GamepadButton button);

/* The axis's button an axis moved to 'value' takes CONTROLS' action with, from halfway: a trigger, or the right stick's
   way; SDL_GAMEPAD_BUTTON_INVALID short of that, or for the left stick */
SDL_GamepadButton actions_axis_button(SDL_GamepadAxis axis, int value);

/* Once a frame (and while paused): the actions held now and the ones newly held, each player's with their
   keys, their game controller's buttons and its left stick (controllers[player], ACTION_PLAYERS of them) */
void actions_read(SDL_Gamepad *const *controllers);
uint32_t actions_held(void);       /* any player's: the menus' */
uint32_t actions_pressed(void);
uint32_t actions_player_held(int player);
uint32_t actions_player_pressed(int player);

/* A player's keys and game controller buttons alone (one held), without the stick: for the board's own
   controls, which take the sticks apart */
bool actions_holds(int player, SDL_Gamepad *pad, int action);

/* Player 1's actions the touch screen holds now (touch.c), for actions_read to count with their keys */
void actions_touch(uint32_t actions);

/* What was pressed this frame counts no more (a key the CONTROLS screen just took for an action) */
void actions_forget_pressed(void);

#endif
