/**
 *    Name:        tables.c
 *    Description: the loader of the program's tables into the C's pointers (game/assets.h)
 *    Version:     0.1.0
 *    Created:     22-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A table of plain values is the piece's own. One of records becomes an array of the C's structures, and one of
 *    links or of places an array of pointers (game/records.h): the game follows pointers and calls functions, and what
 *    the file has in their place stays in this loader.
 */
#include "game/assets.h"
#include "game/data.h"
#include "data_image.h"

#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint32_t function_number(const char *name)
{
	for (uint32_t number = 1; number < game_function_count; number++)
		if (strcmp(game_functions[number].name, name) == 0)
			return number;
	fprintf(stderr, "The assets name a function the game does not have: %s\n", name);
	exit(3);
}

/* ---- the records ---- */

/* what the loader made: 'count' structures, the first from 'place' of the data, or from what a test made up at
   'source' */
typedef struct
{
	uint32_t place;
	const uint8_t *source;
	const record_layout *kind;
	uint8_t *made;
	uint32_t count;
	uint32_t *places;    /* how far from the first each is, for a kind of several lengths */
} made_records;

/* While the tables are made, all they come from is in the pack; what is made up is the tests', later. */
static bool attaching;

/* the bytes of plain values at most in what a script makes up */
#define MADE_UP_MOST 0x100u

static made_records *made;
static size_t made_count, made_most;

/* While the tables are made, what was made from each place, and of the plain values also what was made from each piece of
   the data they are in: lists by a number of the place, the newest first */
#define MADE_LISTS 0x4000u

typedef struct
{
	uint32_t place;
	size_t made, next;    /* (next: one more than its place in made_from, 0 at the end) */
} made_place;

static made_place *made_from;
static size_t made_from_count, made_from_most, made_lists[MADE_LISTS];

static void *take_memory(size_t count, size_t size)
{
	void *taken = calloc(count ? count : 1u, size);

	if (!taken)
	{
		fprintf(stderr, "No memory for the game's data\n");
		exit(3);
	}
	return taken;
}

/* a number of the file, which has the low byte first */
static uint32_t read_number(const uint8_t *at, uint32_t bytes)
{
	uint32_t number = 0;

	while (bytes--)
		number = number << 8 | at[bytes];
	return number;
}

/* and as the C has it */
static void write_number(uint8_t *to, uint32_t number, uint32_t bytes)
{
	const uint16_t half = (uint16_t)number;

	if (bytes == 1u)
		*to = (uint8_t)number;
	else if (bytes == 2u)
		memcpy(to, &half, sizeof half);
	else
		memcpy(to, &number, sizeof number);
}

static void copy_numbers(uint8_t *to, const uint8_t *from, uint32_t bytes, uint32_t each)
{
	for (uint32_t at = 0; at + each <= bytes; at += each)
		write_number(to + at, read_number(from + at, each), each);
}

uint32_t records_number_at(const uint8_t *place, uint32_t bytes)
{
	return read_number(place, bytes);
}

/* plain values */
const record_layout bytes_layout = { 1u, 1u, NULL, 0u, LIST_TO_NEXT_TABLE, NULL, 0u };
const record_layout halves_layout = { 2u, 2u, NULL, 0u, LIST_TO_NEXT_TABLE, NULL, 0u };
const record_layout words_layout = { 4u, 4u, NULL, 0u, LIST_TO_NEXT_TABLE, NULL, 0u };

static bool is_plain(const record_layout *kind)
{
	return !kind->members && !kind->variant;
}

static bool in_program(const uint8_t *at)
{
	return (uintptr_t)at - (uintptr_t)data_image < data_image_size;
}

static void check_source(const uint8_t *source, size_t bytes)
{
	if (attaching && (!in_program(source) || bytes > data_image_size + DATA_IMAGE_MARGIN - (size_t)(source - data_image)))
		game_data_refuse();
}

/* the bytes from a place of the data to the next table's; what the tests make up is one record each */
static uint32_t bytes_to_next_table(const uint8_t *source)
{
	return in_program(source) ? data_image_room((uint32_t)(source - data_image)) : 0u;
}

static const record_layout *variant_of(const record_layout *kind, const uint8_t *record)
{
	return kind->variant ? kind->variant(record) : kind;
}

/* ---- what the pack says a place holds ---- */

static data_link *held_links, *held_functions;    /* by place; a function's target is its number */
static uint32_t held_link_count, held_function_count;

static int by_place(const void *a, const void *b)
{
	const uint32_t first = ((const data_link *)a)->place, second = ((const data_link *)b)->place;

	return first < second ? -1 : first > second;
}

static const data_link *held_at(const data_link *list, uint32_t count, const uint8_t *at)
{
	const data_link wanted = { (uint32_t)(at - data_image), 0 };

	return count && in_program(at) ? (const data_link *)bsearch(&wanted, list, count, sizeof *list, by_place) : NULL;
}

static const uint8_t *link_at(const uint8_t *at)
{
	const data_link *link = held_at(held_links, held_link_count, at);

	return link ? data_image + link->target : NULL;
}

/* (what the tests make up holds the function's number itself) */
static handler_function function_at(const uint8_t *at)
{
	const data_link *link = held_at(held_functions, held_function_count, at);
	const uint32_t number = link ? link->target : in_program(at) ? 0u : read_number(at, 4u);

	return number < game_function_count ? game_functions[number].function : NULL;
}

static const void *make_records(const uint8_t *source, const record_layout *kind, uint32_t count, const uint8_t *base);

handler_function records_function_at(const uint8_t *place)
{
	return function_at(place);
}

bool records_link_at(const uint8_t *place)
{
	return link_at(place) != NULL;
}

/* the structure at 'record' from the file's at 'from'; 'base' is where the places it has count from */
static void fill_record(const record_layout *kind, const uint8_t *from, uint8_t *record, const uint8_t *base)
{
	check_source(from, 0);
	kind = variant_of(kind, from);
	check_source(from, kind->bytes);
	for (uint32_t m = 0; m < kind->member_count; m++)
	{
		const record_member *member = &kind->members[m];
		const uint8_t *at = from + member->from;
		handler_function function = NULL;
		const void *pointer = NULL;
		uint32_t number;

		switch (member->what)
		{
		case MEMBER_VALUE:
			copy_numbers(record + member->at, at, member->bytes, member->unit);
			break;
		case MEMBER_FUNCTION:
			function = function_at(at);
			memcpy(record + member->at, &function, sizeof function);
			break;
		case MEMBER_LINK:
			if ((pointer = link_at(at)) != NULL)
				pointer = records_at((const uint8_t *)pointer, member->kind);
			memcpy(record + member->at, &pointer, sizeof pointer);
			break;
		case MEMBER_PLACE:
			/* (a negative one is none) */
			number = read_number(at, 2u);
			if (number < 0x8000u)
				pointer = member->table ? records_of(data_image_named(member->table) + number, member->kind) : records_at(base + number, member->kind);
			memcpy(record + member->at, &pointer, sizeof pointer);
			break;
		case MEMBER_NUMBER:
			number = (read_number(at, member->bytes) - member->first) / member->unit;
			write_number(record + member->at, number, member->bytes);
			break;
		case MEMBER_LENGTH:
			number = link_at(at) && link_at(at + member->first) ? (uint32_t)(link_at(at + member->first) - link_at(at)) / member->unit : 0u;
			memcpy(record + member->at, &number, sizeof number);
			break;
		case MEMBER_PART:
		case MEMBER_AFTER:
			at += member->what == MEMBER_AFTER ? kind->bytes : 0u;
			number = member->unit ? read_number(from, 2u) : 0u;
			pointer = is_plain(member->kind) ? records_at(at, member->kind) : make_records(at, member->kind, number, from);
			memcpy(record + member->at, &pointer, sizeof pointer);
			break;
		case MEMBER_ROWS:
			number = read_number(from, 2u) + member->first;
			/* (what is not such a list says more than there is room for: nothing uses it, and it is cut, its count too) */
			if (number > member->bytes / member->kind->size)
			{
				number = member->bytes / member->kind->size;
				write_number(record + kind->members[0].at, number - member->first, 2u);
			}
			for (uint32_t row = 0; row < number; row++)
				fill_record(member->kind, at + row * member->kind->bytes, record + member->at + row * member->kind->size, at);
			break;
		}
	}
}

/* how many records of 'kind' there are from 'source' on */
static uint32_t count_records(const uint8_t *source, const record_layout *kind)
{
	/* (a list with an end may go on into the next pieces of the data) */
	const uint32_t room = kind->end != LIST_TO_NEXT_TABLE && in_program(source) ? data_image_size - (uint32_t)(source - data_image) : bytes_to_next_table(source);
	uint32_t count = 0, at = 0, bytes;

	if (!in_program(source))
		return 16u;
	/* (one with something else after it is alone) */
	for (uint32_t m = 0; m < kind->member_count; m++)
		if (kind->members[m].what >= MEMBER_PART)
			return 1u;
	/* (the last one may be just its first number, the one that says the list is over) */
	while (at + 2u <= room)
	{
		bytes = variant_of(kind, source + at)->bytes;
		count++;
		if (count == kind->most || (kind->end == LIST_TO_FFFF && read_number(source + at, 2u) == 0xFFFFu)
			|| (kind->end == LIST_TO_NO_LINK && !link_at(source + at)))
			break;
		at += bytes;
	}
	return count ? count : 1u;
}

static size_t *made_list(uint32_t place)
{
	return &made_lists[(place ^ place >> 14) % MADE_LISTS];
}

static void list_made(uint32_t place, size_t index)
{
	size_t *const list = made_list(place);

	if (made_from_count == made_from_most)
	{
		made_from_most = made_from_most ? made_from_most * 2u : 256u;
		if (!(made_from = (made_place *)realloc(made_from, made_from_most * sizeof *made_from)))
			exit(3);
	}
	made_from[made_from_count] = (made_place){ place, index, *list };
	*list = ++made_from_count;
}

static void keep(uint32_t place, const uint8_t *source, const record_layout *kind, uint8_t *records, uint32_t count, uint32_t *places)
{
	if (made_count == made_most)
	{
		made_most = made_most ? made_most * 2u : 256u;
		if (!(made = (made_records *)realloc(made, made_most * sizeof *made)))
			exit(3);
	}
	if (attaching && place != DATA_NO_PLACE)
	{
		list_made(place, made_count);
		for (uint32_t at = place, bytes, start; is_plain(kind) && at < data_image_size && at - place < count * kind->bytes; at = start + bytes)
			if ((start = data_image_piece(at, &bytes)) != place)
				list_made(start, made_count);
	}
	made[made_count++] = (made_records){ place, source, kind, records, count, places };
}

/* 'count' records of 'kind' from 'source' on; 0 for as many as there are */
static const void *make_records(const uint8_t *source, const record_layout *kind, uint32_t count, const uint8_t *base)
{
	uint32_t *places = NULL;
	uint32_t at = 0;
	uint8_t *records;

	if (in_program(source))
	{
		const uint32_t place = (uint32_t)(source - data_image);
		size_t first = made_count;

		for (size_t i = *made_list(place); i; i = made_from[i - 1u].next)
			if (made[made_from[i - 1u].made].kind == kind && made[made_from[i - 1u].made].place == place)
				first = made_from[i - 1u].made;
		if (first < made_count)
			return made[first].made;
	}
	if (!count)
		count = count_records(source, kind);
	records = (uint8_t *)take_memory(count, kind->size);
	if (kind->variant)
		places = (uint32_t *)take_memory(count, sizeof *places);
	keep(in_program(source) ? (uint32_t)(source - data_image) : DATA_NO_PLACE, source, kind, records, count, places);
	for (uint32_t i = 0; i < count; i++)
	{
		if (places)
			places[i] = at;
		fill_record(kind, source + at, records + i * kind->size, base);
		at += variant_of(kind, source + at)->bytes;
	}
	return records;
}

/* The values that come after a piece in the file, kept after it here: the original goes past the end of some, as when
   a wall turns the player's animation into a bounce's half way, whose steps are more. */
#define VALUES_PAST 16u

static const uint8_t *copy_values(uint32_t start, const record_layout *kind, uint32_t count)
{
	const uint32_t past = (data_image_size - start) / kind->bytes - count < VALUES_PAST ? 0u : VALUES_PAST;
	uint8_t *copy = (uint8_t *)take_memory(count + past, kind->size);

	check_source(data_image + start, (size_t)count * kind->bytes);
	copy_numbers(copy, data_image + start, (count + past) * kind->bytes, kind->bytes);
	keep(start, data_image + start, kind, copy, count, NULL);
	return copy;
}

static bool values_in(const made_records *records, uint32_t place, const record_layout *kind)
{
	return records->kind == kind && records->place <= place && place - records->place < records->count * kind->bytes
		&& (place - records->place) % kind->bytes == 0u;
}

/* the plain values at a place: the piece they are in, on its own */
static const uint8_t *values_of(uint32_t place, const record_layout *kind)
{
	uint32_t bytes, start;
	size_t first = made_count;

	/* (once the tables are made, for the tests: one of those) */
	for (size_t i = 0; !attaching && i < made_count; i++)
		if (values_in(&made[i], place, kind))
			return made[i].made + (place - made[i].place);
	if (place >= data_image_size)
		return NULL;
	start = data_image_piece(place, &bytes);
	for (size_t i = *made_list(start); i; i = made_from[i - 1u].next)
		if (values_in(&made[made_from[i - 1u].made], place, kind))
			first = made_from[i - 1u].made;
	if (first < made_count)
		return made[first].made + (place - made[first].place);
	if ((place - start) % kind->bytes != 0u)
	{
		bytes -= place - start;
		start = place;
	}
	return copy_values(start, kind, bytes / kind->bytes) + (place - start);
}

const void *records_at(const uint8_t *source, const record_layout *kind)
{
	uint8_t *copy;

	if (!is_plain(kind))
		return make_records(source, kind, 0, source);
	if (in_program(source))
		return values_of((uint32_t)(source - data_image), kind);
	check_source(source, MADE_UP_MOST);
	copy = (uint8_t *)take_memory(MADE_UP_MOST, 1u);
	copy_numbers(copy, source, MADE_UP_MOST, kind->bytes);
	keep(DATA_NO_PLACE, source, kind, copy, MADE_UP_MOST / kind->bytes, NULL);
	return copy;
}

const void *records_of(uint32_t place, const record_layout *kind)
{
	if (is_plain(kind))
		return values_of(place, kind);
	if (place < data_image_size)
		return make_records(data_image + place, kind, 0, data_image + place);
	/* (once the tables are made, for the tests: one of those) */
	for (size_t i = 0; i < made_count; i++)
	{
		const uint32_t into = place - made[i].place;

		if (made[i].kind != kind || made[i].place == DATA_NO_PLACE || made[i].place > place)
			continue;
		if (!made[i].places && into % kind->bytes == 0u && into / kind->bytes < made[i].count)
			return made[i].made + into / kind->bytes * kind->size;
		for (uint32_t r = 0; made[i].places && r < made[i].count; r++)
			if (made[i].places[r] == into)
				return made[i].made + r * kind->size;
	}
	return NULL;
}

static int by_address(const void *a, const void *b)
{
	const uintptr_t first = (uintptr_t)(*(made_records *const *)a)->made, second = (uintptr_t)(*(made_records *const *)b)->made;

	return first < second ? -1 : first > second;
}

/* the records 'pointer' leads into, or to the end of, where a cursor is once it has gone past the last */
static const made_records *records_with(const void *pointer)
{
	static const made_records **sorted;
	static size_t sorted_count;
	size_t low = 0, high = made_count;

	if (sorted_count != made_count)
	{
		free(sorted);
		sorted = (const made_records **)take_memory(made_count, sizeof *sorted);
		for (sorted_count = 0; sorted_count < made_count; sorted_count++)
			sorted[sorted_count] = &made[sorted_count];
		qsort(sorted, made_count, sizeof *sorted, by_address);
	}
	while (low < high)
	{
		const size_t middle = (low + high) / 2u;

		if ((uintptr_t)sorted[middle]->made <= (uintptr_t)pointer)
			low = middle + 1u;
		else
			high = middle;
	}
	if (low == 0 || (uintptr_t)pointer - (uintptr_t)sorted[low - 1u]->made > sorted[low - 1u]->count * sorted[low - 1u]->kind->size)
		return NULL;
	return sorted[low - 1u];
}

uint32_t records_place(const void *pointer, const uint8_t **source)
{
	const made_records *records = records_with(pointer);
	uint32_t index, rest;

	*source = (const uint8_t *)pointer;
	if (!records)
		return DATA_NO_PLACE;
	index = (uint32_t)(((uintptr_t)pointer - (uintptr_t)records->made) / records->kind->size);
	rest = (uint32_t)(((uintptr_t)pointer - (uintptr_t)records->made) % records->kind->size);
	for (uint32_t m = 0; rest && m < records->kind->member_count; m++)
		if (records->kind->members[m].at == rest)
		{
			rest = records->kind->members[m].from;
			break;
		}
	if (records->places && index == records->count)
		return DATA_NO_PLACE;
	rest += (uint32_t)(records->places ? records->places[index] : index * records->kind->bytes);
	*source = records->place == DATA_NO_PLACE ? records->source + rest : NULL;
	return records->place == DATA_NO_PLACE ? DATA_NO_PLACE : records->place + rest;
}

/* ---- the tables ---- */

static const void *make_table(const game_table *table, const uint8_t *data)
{
	const uint8_t *base = data += table->from;
	const void **pointers;
	uint32_t count = table->count;

	switch (table->what)
	{
	case TABLE_VALUES:
		return count ? copy_values((uint32_t)(data - data_image), table->kind, count) : records_at(data, table->kind);
	case TABLE_RECORDS:
		return make_records(data, table->kind, table->count, data);
	case TABLE_LISTS:
	case TABLE_LINKS:
		break;
	}
	if (!count && table->what == TABLE_LINKS)
		count = bytes_to_next_table(data) / 4u;
	else if (!count)
	{
		/* (up to where the first of the lists starts) */
		uint32_t first = bytes_to_next_table(data);

		for (; count * 2u < first; count++)
			if (read_number(data + count * 2u, 2u) < first)
				first = read_number(data + count * 2u, 2u);
	}
	check_source(data, (size_t)count * (table->what == TABLE_LINKS ? 4u : 2u));
	pointers = (const void **)take_memory(count, sizeof *pointers);
	if (table->base)
		base = data_image + data_image_named(table->base);
	if (table->base && data_image_named(table->base) == DATA_NO_PLACE)
	{
		fprintf(stderr, "The assets have no %s\n", table->base);
		exit(3);
	}
	for (uint32_t i = 0; i < count; i++)
		if (table->what == TABLE_LISTS)
			pointers[i] = records_at(base + read_number(data + i * 2u, 2u), table->kind);
		else
		{
			const uint8_t *const link = link_at(data + i * 4u);

			pointers[i] = link ? records_at(link, table->kind) : NULL;
		}
	return pointers;
}

void game_tables_attach(void)
{
	static int attached;
	const data_link *links;
	const data_name *functions;
	uint32_t index;

	if (attached)
		return;
	attached = 1;
	attaching = true;
	links = data_image_links(&held_link_count);
	held_links = (data_link *)take_memory(held_link_count, sizeof *held_links);
	memcpy(held_links, links, held_link_count * sizeof *held_links);
	qsort(held_links, held_link_count, sizeof *held_links, by_place);
	functions = data_image_functions(&held_function_count);
	held_functions = (data_link *)take_memory(held_function_count, sizeof *held_functions);
	for (index = 0; index < held_function_count; index++)
		held_functions[index] = (data_link){ functions[index].place, function_number(functions[index].name) };
	qsort(held_functions, held_function_count, sizeof *held_functions, by_place);
	for (index = 0; index < game_table_count; index++)
	{
		const uint32_t place = data_image_named(game_tables[index].name);

		if (place == DATA_NO_PLACE)
		{
			fprintf(stderr, "The assets have no %s\n", game_tables[index].name);
			exit(3);
		}
		*game_tables[index].data = make_table(&game_tables[index], data_image + place);
	}
	attaching = false;
	free(made_from);
	made_from = NULL;
	made_from_count = made_from_most = 0;
	memset(made_lists, 0, sizeof made_lists);
	free(held_links);
	free(held_functions);
	held_link_count = held_function_count = 0;
	data_image_release();
}
