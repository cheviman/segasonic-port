/**
 *    Name:        platform.h
 *    Description: what the game asks of the machine besides the picture: interrupts, timers, random numbers
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    runtime/src/video_layer.c is the PC's back-end, on the board.
 */
#ifndef GAME_PLATFORM_H
#define GAME_PLATFORM_H

#include <stdint.h>

void platform_interrupt_acknowledge(uint8_t sources);
void platform_interrupt_control(uint8_t value);
void platform_timer_reload(uint32_t timer, uint16_t count);
/* a random number of the machine's, at a place of its table */
uint16_t platform_random(uint32_t place);
/* a button port of the controls (the panel's ports, a bit a button, 0 pressed) */
enum platform_button_port { PLATFORM_PORT_A, PLATFORM_PORT_B, PLATFORM_PORT_E = 4, PLATFORM_PORT_F = 5 };
uint8_t platform_buttons(uint32_t port);
/* the sound program let run (the I/O chip holds it in reset until then) */
void platform_sound_start(void);

#endif
