/*
 *    Name:        state_places.c
 *    Description: what the state's pointers and functions lead to, by name
 */
#include "game.h"
#include "state_places.h"
#include "game/extract.h"

#include <string.h>

/* the records the scripts make up (made) and set the state to point at */
static uint64_t made_up[0x10010 / 8];
static uint8_t *const made_bytes = (uint8_t *)made_up;

const state_function *state_function_of(uint64_t value)
{
	for (size_t i = 0; i < state_function_count; i++)
		if ((uint64_t)(uintptr_t)state_functions[i].function == value)
			return &state_functions[i];
	return NULL;
}

bool state_function_value(const char *text, uint64_t *value)
{
	for (size_t i = 0; i < state_function_count; i++)
	{
		const size_t length = strlen(state_functions[i].name);

		if (strncmp(state_functions[i].name, text, length) == 0 && text[length] == '(')
		{
			*value = (uint64_t)(uintptr_t)state_functions[i].function;
			return true;
		}
	}
	return false;
}

const char *state_data_of(const void *pointer, uint32_t *offset)
{
	const uintptr_t at = (uintptr_t)pointer - (uintptr_t)game_program, made = (uintptr_t)pointer - (uintptr_t)made_bytes;

	if (made < 0x10000u)
	{
		*offset = (uint32_t)made;
		return "made_up";
	}
	if (at >= game_program_size)
		return NULL;
	for (uint32_t i = 0; i < pack_piece_count; i++)
		if (pack_pieces[i].region == 0 && at - pack_pieces[i].offset < pack_pieces[i].size)
		{
			*offset = (uint32_t)at - pack_pieces[i].offset;
			return pack_pieces[i].name;
		}
	*offset = (uint32_t)at;
	return "program";
}

const void *state_data_named(const char *name)
{
	if (strcmp(name, "made_up") == 0)
		return made_bytes;
	if (strcmp(name, "program") == 0)
		return game_program;
	for (uint32_t i = 0; i < pack_piece_count; i++)
		if (pack_pieces[i].region == 0 && strcmp(pack_pieces[i].name, name) == 0)
			return game_program + pack_pieces[i].offset;
	return NULL;
}

void state_made(uint32_t place, uint32_t value, uint32_t bytes)
{
	const uint16_t halfword = (uint16_t)value;
	const uint8_t byte = (uint8_t)value;

	memcpy(made_bytes + (place & 0xFFFFu), bytes == 4u ? (const void *)&value : bytes == 2u ? (const void *)&halfword : &byte, bytes);
}
