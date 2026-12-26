/**
 *    Name:        window_test.h
 *    Description: the window driven by a script, for its checks (tools/check_window.py): a game controller that is not
 *                 there, the window's size, and what it shows read back
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    Only in a build with SEGASONIC_WINDOW_TEST (a computer's check, no player's): there main.c calls these. The
 *    environment's SEGASONIC_WINDOW_SCRIPT names the script: a line a thing to do, its frame first (the frames the
 *    window waited for, those of the pause too), in order:
 *      FRAME press a | FRAME release a     a button of the game controller, by SDL's name of it: player 1's, until
 *      FRAME pad 2 | FRAME pad 2 playstation    another, plugged in the first time (a DualShock 4)
 *      FRAME key Escape                    a key's press as an event alone (CONTROLS': the keyboard's state has none)
 *      FRAME axis lefttrigger 32767        an axis of it
 *      FRAME size 1280 720                 the window's size, in pixels
 *      FRAME full yes | full no            full screen
 *      FRAME minimise | FRAME restore
 *      FRAME finger down 1 0.2 0.8         a finger (down, move, up, cancel), its number and its place, 0 to 1
 *      FRAME capture NAME.bmp              the window's next picture, whole, as the renderer has it
 *      FRAME note TEXT                     a line in the log, with the time
 *      FRAME quit
 *    SEGASONIC_TEST_HZ is the refresh the window takes the screen for (75), and SEGASONIC_SLOW_PIXELS the milliseconds a
 *    picture takes more and the first of PIXELS' kinds it takes them with (12,3: the CRTs), as a slow GPU would.
 */
#ifndef SEGASONIC_SDL_WINDOW_TEST_H
#define SEGASONIC_SDL_WINDOW_TEST_H

#include "port_sdl.h"

#include <stdint.h>

/* Before SDL starts: the game controller's hints */
void window_test_hints(void);

/* Each frame's wait: what the script has for it */
void window_test_frame(SDL_Window *window);

/* The screen's refresh, or the one asked for in its place */
float window_test_screen(float hz);

/* The picture drawn with PIXELS' 'kind', slower where it was asked for; whether any is (-1 asks that alone) */
bool window_test_slow(int kind);

/* The same for who draws the game's frames: SEGASONIC_SLOW_MIXER=G,C, G milliseconds more a frame of the GPU's and C of the
   CPU's */
void window_test_slow_mixer(bool gpu);

/* Before SDL_RenderPresent: the captures asked for */
void window_test_present(SDL_Renderer *renderer);

#endif
