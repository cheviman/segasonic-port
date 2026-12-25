/**
 *    Name:        script.h
 *    Description: scripted controls for test runs: coins, starts, buttons, trackballs, DIP switches and
 *                 memory pokes, applied when VBLANK starts in the frames a text script names
 *    Version:     0.1.0
 *    Created:     11-10-2026
 *    Modified:    11-10-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A run that applies the same script at the same frame boundaries sees the same inputs, so the
 *    translated game and tools/reference/s32ref stay comparable frame by frame.
 *
 *    Script format, one event per line, '#' starts a comment:
 *      FRAME ACTION [ARGUMENTS]        FRAME is a frame number, or +N for N frames after the previous event
 *      press INPUT [FRAMES]            pressed for FRAMES frames (4 by default), then released
 *      hold INPUT / release INPUT      pressed / released until another event changes it
 *      roll PLAYER DX DY               trackball of player 1-3 moves DX, DY counts every frame from now on
 *      dip SWITCH on|off               DIP switch 1-4
 *      mode VALUE                      the high byte of the screen's mode (hexadecimal)
 *      saved PLACE VALUE               a byte of what is saved, by its place in a port's file (game/port.h)
 *      poke ADDRESS VALUE              the reference alone: writes a byte through the board's bus (hexadecimal)
 *      set MEMBER = VALUE              a member of the game's state takes a value (state_notes.h's state_set)
 *      made PLACE VALUE                a value of the made-up records the state is set to point at (made_up), of as
 *                                      many bytes as its digits say (hexadecimal: 2, 4 or 8)
 *      end                             the run ends with this frame
 *    INPUT: coin1 coin2 coin3 start1 start2 start3 button1 button2 button3 service test
 */
#ifndef HEADLESS_SCRIPT_H
#define HEADLESS_SCRIPT_H

#include "game/controls.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct test_script test_script;

/* NULL if the script cannot be read or parsed; 'error' then says what and where */
test_script *test_script_load(const char *path, char *error, size_t error_size);
void test_script_free(test_script *script);

/* What a script's actions on the game do, by the program that runs it: NULL for those it does not have */
struct script_actions
{
	bool (*set)(const char *path, const char *value);
	void (*made)(uint32_t place, uint32_t value, uint32_t bytes);
	void (*mode)(uint8_t value);
	void (*saved)(uint32_t place, uint8_t value);
	/* 'start' is where the halfword or long the byte is of starts, ~0 for a byte of its own */
	void (*poke)(uint32_t address, uint8_t value, uint32_t start, bool is_long);
};

/* Applies what is due in 'frame' (counted from 0) to the controls: when the frame's vertical blank starts, the moment
   MAME polls them */
void test_script_apply(test_script *script, uint64_t frame, struct game_controls *now, const struct script_actions *actions);

/* Frames the script asks to run ('end'), or 0 if it does not say */
uint64_t test_script_frames(const test_script *script);

#ifdef __cplusplus
}
#endif

#endif
