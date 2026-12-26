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
/* the bytes the scripts make up */
uint8_t *state_made_up(void);

/* what a member of the state has for a place of the data: the structures the loader makes of it, for a member that leads
   to structures of the C's own */
const void *state_records_at(const char *member, const char *name, uint32_t offset);

/* a value of the records a script makes up (the piece of data called made_up) */
void state_made(uint32_t place, uint32_t value, uint32_t bytes);

#endif
