/*
 *    Name:        state_places.c
 *    Description: what the state's pointers and functions lead to, by name
 */
#include "game.h"
#include "state_places.h"
#include "game/extract.h"
#include "game/records.h"
#include "records.h"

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
	/* (a record the loader made says the place of the data it is from) */
	const uint8_t *source;
	const uint32_t at = records_place(pointer, &source);
	const uintptr_t made = (uintptr_t)source - (uintptr_t)made_bytes;

	if (source && made < 0x10000u)
	{
		*offset = (uint32_t)made;
		return "made_up";
	}
	if (at == 0xFFFFFFFFu)
		return NULL;
	for (uint32_t i = 0; i < pack_piece_count; i++)
		if (pack_pieces[i].region == 0 && at - pack_pieces[i].offset < pack_pieces[i].size)
		{
			*offset = at - pack_pieces[i].offset;
			return pack_pieces[i].name;
		}
	*offset = at;
	return "program";
}

uint8_t *state_made_up(void)
{
	return made_bytes;
}

/* the members the scripts set to a place of the data that has records with a layout (records.c) */
static const struct
{
	const char *member;
	const record_layout *layout;
} cursors[] =
{
	{ "handler_spawn_cursor", &handler_spawn_record_layout },
	{ "ring_spawn_cursor", &ring_row_layout },
	{ "group_spawn_cursor", &group_spawn_record_layout },
	{ "bridge_spawn_cursor", &bridge_spawn_record_layout },
	{ "wall_spawn_cursor", &wall_spawn_layout },
};

const void *state_records_at(const char *member, const char *name, uint32_t offset)
{
	const record_layout *layout = &halves_layout;

	for (size_t i = 0; i < sizeof cursors / sizeof cursors[0]; i++)
		if (strcmp(cursors[i].member, member) == 0)
			layout = cursors[i].layout;
	if (strcmp(name, "made_up") == 0)
		return records_at(made_bytes + offset, layout);
	for (uint32_t i = 0; i < pack_piece_count; i++)
		if (pack_pieces[i].region == 0 && strcmp(pack_pieces[i].name, name) == 0)
			return records_of(pack_pieces[i].offset + offset, layout);
	return NULL;
}

void state_made(uint32_t place, uint32_t value, uint32_t bytes)
{
	/* (as the data's files have it: the low byte first) */
	for (uint32_t i = 0; i < bytes; i++)
		made_bytes[(place & 0xFFFFu) + i] = (uint8_t)(value >> (8u * i));
}
