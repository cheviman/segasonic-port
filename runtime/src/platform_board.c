/**
 *    Name:        platform_board.c
 *    Description: the PC's back-end of the platform's calls that are no video: interrupts, timers, random, buttons, sound
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 */
#include "game/platform.h"
#include "game/support.h"

#define IO_CHIP            0xC00000u
#define IRQ_CONTROLLER     0xD00000u
#define RANDOM_NUMBERS     0xD80000u

void platform_interrupt_acknowledge(uint8_t sources)
{
	mem_write8(IRQ_CONTROLLER + 7u, sources);
}

void platform_interrupt_control(uint8_t value)
{
	mem_write8(IRQ_CONTROLLER + 5u, value);
}

void platform_timer_reload(uint32_t timer, uint16_t count)
{
	mem_write16(IRQ_CONTROLLER + 8u + 2u * timer, count);
}

uint16_t platform_random(uint32_t place)
{
	return mem_read16(RANDOM_NUMBERS + place);
}

uint8_t platform_buttons(uint32_t port)
{
	return mem_read8(IO_CHIP + 2u * port);
}

void platform_sound_start(void)
{
	mem_write8(IO_CHIP + 0x1Cu, mem_read8(IO_CHIP + 0x1Cu) | 4u);
}
