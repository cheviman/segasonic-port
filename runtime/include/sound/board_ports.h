/**
 *    Name:        board_ports.h
 *    Description: the sound board's ports and RF5C68 places, for the runtime's side of the sound program
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    The program's C reaches none of them (sound.h no longer declares them).
 */
#ifndef SOUND_BOARD_PORTS_H
#define SOUND_BOARD_PORTS_H

#define FM1_ADDRESS 0x80u
#define FM1_DATA 0x81u
#define FM1_PART2_ADDRESS 0x82u
#define FM1_PART2_DATA 0x83u
#define FM2_ADDRESS 0x90u
#define FM2_DATA 0x91u
#define FM2_PART2_ADDRESS 0x92u
#define FM2_PART2_DATA 0x93u
#define ROM_BANK_LOW 0xA0u
#define ROM_BANK_HIGH 0xB0u
#define IRQ_CONTROL 0xC0u
#define IRQ_ACKNOWLEDGE 0xC1u
#define IRQ_VECTOR0_INPUT 0xD0u
#define IRQ_VECTOR1_INPUT 0xD1u
#define IRQ_VECTOR2_INPUT 0xD2u
#define IRQ_MASK 0xD3u
#define IRQ_CONTROL_D8 0xD8u
#define PCM_CONTROL 0xC007u
#define PCM_WAVE_WINDOW 0xD000u
#define PCM_SILENT_LOOP 0xD2BCu
#define ROM_BANK_WINDOW 0xA000u    /* 8 KB of the sound ROM, by the bank ports */

#endif
