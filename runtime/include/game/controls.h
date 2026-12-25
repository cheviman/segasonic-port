/**
 *    Name:        controls.h
 *    Description: the controls as the game reads them: the cabinet's buttons and its three trackballs
 *    Version:     0.1.0
 *    Created:     24-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_CONTROLS_H
#define GAME_CONTROLS_H

#include <stdint.h>

/* Active low: a cleared bit is a pressed button */
struct game_controls
{
	uint8_t port_a;              /* bit 0: player 1 button, bit 2: player 3 button */
	uint8_t port_b;              /* bit 0: player 2 button */
	uint8_t port_c;              /* nothing */
	uint8_t port_e;              /* 0: service, 1: test, 2-3: coins 1-2, 4-5: starts 1-2, 6: coin 3, 7: start 3 */
	uint8_t port_f;              /* 0-3: DIP switches, 4-5: the service panel's buttons */
	uint16_t trackball_x[3];     /* counters that run on: 12 bits are used */
	uint16_t trackball_y[3];
};

#endif
