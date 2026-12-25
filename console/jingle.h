/**
 *    Name:        jingle.h
 *    Description: a MIDI message put in the sound program's queue, for the console's jingle
 *    Version:     0.1.0
 *    Created:     25-12-2026
 *    Modified:    25-12-2026
 *    Author:      Sebastian Toyos
 */
#ifndef SEGASONIC_CONSOLE_JINGLE_H
#define SEGASONIC_CONSOLE_JINGLE_H

#include <stdint.h>

/* 'bytes' (2 or 3) of the message, after those already in the queue; the sound program plays them as its own songs' */
void console_midi_message(uint8_t status, uint8_t first, uint8_t second, int bytes);

#endif
