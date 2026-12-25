/*
 *    Name:        state_places.h
 *    Description: what the state's pointers and functions lead to, by name (state_notes.c)
 */
#ifndef STATE_PLACES_H
#define STATE_PLACES_H

#include <stdbool.h>
#include <stdint.h>
#include "state_notes.h"

const state_function *state_function_of(uint64_t value);
bool state_function_value(const char *text, uint64_t *value);    /* "name()" */
const char *state_data_of(const void *pointer, uint32_t *offset);
const void *state_data_named(const char *name);

/* a value of the records a script makes up (the piece of data called made_up) */
void state_made(uint32_t place, uint32_t value, uint32_t bytes);

#endif
