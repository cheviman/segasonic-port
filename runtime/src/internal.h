/**
 *    Name:        internal.h
 *    Description: what the runtime's own files ask of one another
 *    Version:     0.1.0
 *    Created:     24-12-2026
 *    Modified:    24-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#ifndef GAME_INTERNAL_H
#define GAME_INTERNAL_H

/* each part's state as it is when the machine is turned on (game_power_on) */
void clock_power_on(void);
void cabinet_power_on(void);
void saved_power_on(void);

#endif
