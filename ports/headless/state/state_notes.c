/*
 *    Name:        state_notes.c
 *    Description: the game's state by its members' names, for the tests (state_notes.h)
 */
#include "game.h"
#include "state_notes.h"
#include "state_places.h"

#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#define NOTES_MOST 2048

state_notes_options state_notes;

static uint64_t mix(uint64_t value)
{
	value ^= value >> 30;
	value *= 0xbf58476d1ce4e5b9ull;
	value ^= value >> 27;
	value *= 0x94d049bb133111ebull;
	return value ^ value >> 31;
}

static uint64_t hash_text(const char *text)
{
	uint64_t hash = 0xcbf29ce484222325ull;

	while (*text)
		hash = (hash ^ (uint8_t)*text++) * 0x100000001b3ull;
	return hash;
}

static uint32_t rows_of(const state_member *members)
{
	uint32_t count = 0;

	while (members[count].name)
		count++;
	return count;
}

/* ---- what a pointer leads to ---- */

/* the place in the state as text: objects[5].x, and what is past a member */
static void path_of(const state_member *members, uint32_t offset, char *text, size_t size)
{
	const uint32_t rows = rows_of(members);

	for (uint32_t r = 0; r < rows; r++)
	{
		const state_member *row = &members[r];

		if (offset - row->offset >= row->bytes)
			continue;
		const uint32_t each = row->bytes / row->count, index = (offset - row->offset) / each, rest = (offset - row->offset) % each;
		int used = row->count > 1 ? snprintf(text, size, "%s[%u]", row->name, (unsigned)index) : snprintf(text, size, "%s", row->name);

		if (row->kind == STATE_STRUCT && rest)
		{
			used += snprintf(text + used, size - used, ".");
			path_of(row->members, rest, text + used, size - used);
		}
		else if (rest)
			snprintf(text + used, size - used, "+%u", (unsigned)rest);
		return;
	}
	snprintf(text, size, "+%u", (unsigned)offset);
}

static const char *function_name(uint64_t value)
{
	const state_function *function = state_function_of(value);

	return function ? function->name : NULL;
}

/* a pointer of a 64-bit host has something in its high half, which no number of the state has; a 32-bit host's may
   be any number */
static bool may_be_pointer(uint64_t word)
{
	return sizeof(void *) == 8u ? word >> 48 == 0 && word >> 32 != 0 : word != 0 && word >> 32 == 0;
}

/* the text of a word that may be a pointer: false if it is none */
static bool pointer_text(uint64_t word, char *text, size_t size)
{
	const uintptr_t at = (uintptr_t)word - (uintptr_t)game;
	const char *name;
	uint32_t offset;

	if (!may_be_pointer(word))
		return false;
	if (at < sizeof *game)
	{
		snprintf(text, size, "&");
		path_of(state_members_game, (uint32_t)at, text + 1, size - 1);
		return true;
	}
	if ((name = state_data_of((const void *)(uintptr_t)word, &offset)) != NULL)
	{
		if (offset)
			snprintf(text, size, "%s+0x%X", name, (unsigned)offset);
		else
			snprintf(text, size, "%s", name);
		return true;
	}
	for (size_t i = 0; i < state_function_count; i++)
		if ((uintptr_t)state_functions[i].function == (uintptr_t)word)
		{
			snprintf(text, size, "%s()", state_functions[i].name);
			return true;
		}
	return false;
}

static uint64_t pointer_hash(uint64_t word)
{
	static struct
	{
		uint64_t word, hash;
	} seen[1 << 14];
	const uint32_t at = (uint32_t)(mix(word) & ((1 << 14) - 1));

	if (word == 0)
		return 0;
	if (seen[at].word != word)
	{
		char text[256];

		seen[at].word = word;
		if (pointer_text(word, text, sizeof text))
			seen[at].hash = hash_text(text);
		else
			seen[at].hash = may_be_pointer(word) ? 1u : word;    /* (another table of the program) */
	}
	return seen[at].hash;
}

/* ---- the notes ---- */

static uint64_t value_of(const uint8_t *at, uint32_t bytes)
{
	if (bytes == 1u)
		return *at;
	if (bytes == 2u)
	{
		uint16_t value;

		memcpy(&value, at, 2);
		return value;
	}
	if (bytes == 4u)
	{
		uint32_t value;

		memcpy(&value, at, 4);
		return value;
	}
	uint64_t value;

	memcpy(&value, at, 8);
	return value;
}

static uint64_t function_hash(const uint8_t *at, uint32_t each)
{
	const uint64_t value = value_of(at, each);
	const char *name = value ? function_name(value) : NULL;

	return value == 0 ? 0 : name ? hash_text(name) : value;
}

/* what the tests leave out: the members leave_out_path lists */
static bool left_out(const char *name)
{
	static char *names;

	if (!names)
	{
		FILE *input = state_notes.leave_out_path ? fopen(state_notes.leave_out_path, "rb") : NULL;

		names = (char *)calloc(1, 0x10000);
		names[0] = '\n';
		if (input)
		{
			names[1 + fread(names + 1, 1, 0xFFF0, input)] = '\n';
			fclose(input);
		}
	}
	for (const char *found = strstr(names, name); found; found = strstr(found + 1, name))
		if (found[-1] == '\n' && (found[strlen(name)] == '\n' || found[strlen(name)] == '\r'))
			return true;
	return false;
}

typedef struct
{
	const state_member *members;
	uint32_t rows, bytes;
	uint64_t *names;
	uint16_t *first;    /* the first row past each word's start */
	bool *out;
} state_index;

static const state_index *index_of(const state_member *members, uint32_t bytes)
{
	static state_index made[8];
	uint32_t i = 0;

	while (made[i].members && made[i].members != members)
		i++;
	if (!made[i].members)
	{
		made[i].members = members;
		made[i].rows = rows_of(members);
		made[i].bytes = bytes;
		made[i].names = (uint64_t *)calloc(made[i].rows, 8);
		made[i].out = (bool *)calloc(made[i].rows, 1);
		made[i].first = (uint16_t *)calloc(bytes / 8u + 2u, 2);
		for (uint32_t r = 0; r < made[i].rows; r++)
			made[i].names[r] = hash_text(members[r].name), made[i].out[r] = left_out(members[r].name);
		for (uint32_t word = 0; word < bytes / 8u + 1u; word++)
		{
			uint32_t r = 0;

			while (r < made[i].rows && members[r].offset + members[r].bytes <= word * 8u)
				r++;
			made[i].first[word] = (uint16_t)r;
		}
	}
	return &made[i];
}

static uint64_t note_row(const state_member *row, uint64_t name, const uint8_t *record)
{
	uint64_t note = 0;
	const uint32_t each = row->bytes / row->count;

	if (row->kind == STATE_RAW)
	{
		for (uint32_t at = 0; at < row->bytes; at += 8)
		{
			uint64_t word = 0;

			memcpy(&word, record + row->offset + at, row->bytes - at < 8 ? row->bytes - at : 8);
			if (word)
				note += mix(name + at * 0x9e3779b97f4a7c15ull + pointer_hash(word) * 0x2545f4914f6cdd1dull);
		}
		return note;
	}
	for (uint32_t i = 0; i < row->count; i++)
	{
		const uint8_t *at = record + row->offset + i * each;
		const uint64_t value = row->kind == STATE_POINTER ? pointer_hash(value_of(at, sizeof(void *))) : row->kind == STATE_FUNCTION ? function_hash(at, each) : value_of(at, each);

		if (value)
			note += mix(name + i * 0x9e3779b97f4a7c15ull + value * 0x2545f4914f6cdd1dull);
	}
	return note;
}

static uint64_t note_record(const state_member *members, const uint8_t *record, uint32_t bytes)
{
	const state_index *index = index_of(members, bytes);
	uint64_t note = 0;
	uint32_t done = 0;

	for (uint32_t word = 0; word * 8u < bytes; word++)
	{
		uint64_t value = 0;

		memcpy(&value, record + word * 8u, bytes - word * 8u < 8u ? bytes - word * 8u : 8u);
		if (value == 0)
			continue;
		for (uint32_t r = index->first[word] > done ? index->first[word] : done; r < index->rows && members[r].offset < word * 8u + 8u; r++)
		{
			const state_member *row = &members[r];

			done = r + 1u;
			if (index->out[r])
				continue;
			if (row->kind != STATE_STRUCT)
				note += note_row(row, index->names[r], record);
			else
				for (uint32_t i = 0; i < row->count; i++)
				{
					const uint64_t inside = note_record(row->members, record + row->offset + i * (row->bytes / row->count), row->bytes / row->count);

					if (inside)
						note += mix(index->names[r] + i + inside);
				}
		}
	}
	return note;
}

static uint32_t frame_notes(uint64_t *notes)
{
	const state_index *index = index_of(state_members_game, sizeof *game);
	const uint8_t *state = (const uint8_t *)game;
	uint32_t count = 0;

	for (uint32_t r = 0; r < index->rows; r++)
	{
		const state_member *row = &state_members_game[r];

		if (index->out[r])
			continue;
		if (row->kind != STATE_STRUCT)
			notes[count++] = note_row(row, index->names[r], state);
		else
			for (uint32_t i = 0; i < row->count; i++)
				notes[count++] = note_record(row->members, state + row->offset + i * (row->bytes / row->count), row->bytes / row->count);
	}
	return count;
}

static void name_of_note(uint32_t number, char *text, size_t size)
{
	const state_index *index = index_of(state_members_game, sizeof *game);
	uint32_t count = 0;

	for (uint32_t r = 0; r < index->rows; r++)
	{
		const state_member *row = &state_members_game[r];
		const uint32_t notes = row->kind == STATE_STRUCT ? row->count : 1u;

		if (index->out[r])
			continue;
		if (number - count < notes)
		{
			snprintf(text, size, notes > 1 ? "%s[%u]" : "%s", row->name, (unsigned)(number - count));
			return;
		}
		count += notes;
	}
	snprintf(text, size, "?");
}

/* ---- as text: the members that are not 0 ---- */

static void row_text(FILE *output, const char *path, const state_member *row, const uint8_t *record)
{
	const uint32_t each = row->bytes / row->count;
	char text[256];

	if (row->kind == STATE_RAW)
	{
		for (uint32_t at = 0; at < row->bytes; at += 8)
		{
			const uint32_t bytes = row->bytes - at < 8 ? row->bytes - at : 8;
			uint64_t word = 0;

			memcpy(&word, record + row->offset + at, bytes);
			if (word == 0)
				continue;
			if (pointer_text(word, text, sizeof text))
				fprintf(output, "%s%s+%u = %s\n", path, row->name, (unsigned)at, text);
			else
				fprintf(output, "%s%s+%u = 0x%llX\n", path, row->name, (unsigned)at, (unsigned long long)word);
		}
		return;
	}
	for (uint32_t i = 0; i < row->count; i++)
	{
		const uint8_t *at = record + row->offset + i * each;
		const uint64_t value = value_of(at, each);

		if (value == 0)
			continue;
		if (row->kind == STATE_FUNCTION && value && function_name(value))
			snprintf(text, sizeof text, "%s()", function_name(value));
		else if (row->kind != STATE_POINTER || !pointer_text(value, text, sizeof text))
			snprintf(text, sizeof text, "0x%llX", (unsigned long long)value);
		if (row->count > 1)
			fprintf(output, "%s%s[%u] = %s\n", path, row->name, (unsigned)i, text);
		else
			fprintf(output, "%s%s = %s\n", path, row->name, text);
	}
}

static void record_text(FILE *output, const char *path, const state_member *members, const uint8_t *record)
{
	for (uint32_t r = 0; members[r].name; r++)
	{
		const state_member *row = &members[r];

		if (row->kind != STATE_STRUCT)
			row_text(output, path, row, record);
		else
			for (uint32_t i = 0; i < row->count; i++)
			{
				char inside[256];
				const uint32_t at = row->offset + i * (row->bytes / row->count);

				snprintf(inside, sizeof inside, row->count > 1 ? "%s%s[%u]." : "%s%s.", path, row->name, (unsigned)i);
				record_text(output, inside, row->members, record + at);
			}
	}
}

void state_dump(FILE *output)
{
	record_text(output, "", state_members_game, (const uint8_t *)game);
}

/* ---- in step ---- */

static void dump_to(const char *path)
{
	FILE *output = path ? fopen(path, "wb") : NULL;

	if (!output)
		return;
	state_dump(output);
	fclose(output);
}

/* the notes go through the standard input or output as bytes, not text */
static void open_way(void)
{
	static bool opened;

	if (opened)
		return;
	opened = true;
#ifdef _WIN32
	_setmode(state_notes.send ? 1 : 0, _O_BINARY);
#endif
	setvbuf(state_notes.send ? stdout : stdin, NULL, _IOFBF, 1 << 20);
}

/* the notes between two programs are of 8 bytes, the low one first, whatever each one's processor */
static void turn_notes(uint64_t *notes, uint32_t count)
{
	for (uint32_t i = 0; i < count; i++)
	{
		const uint8_t *bytes = (const uint8_t *)&notes[i];
		uint64_t note = 0;

		for (uint32_t b = 0; b < 8u; b++)
			note |= (uint64_t)bytes[b] << (8u * b);
		notes[i] = note;
	}
}

static void compare_notes(uint64_t frame, const uint64_t *mine, uint32_t count)
{
	static uint64_t theirs[NOTES_MOST];
	uint32_t shown = 0;

	if (fread(theirs, 8, count, stdin) != count)
	{
		fprintf(stderr, "@@ no more of the reference at %llu\n", (unsigned long long)frame);
		exit(8);
	}
	turn_notes(theirs, count);
	if (memcmp(mine, theirs, 8u * count) == 0)
		return;
	fprintf(stderr, "@@ state %llu\n", (unsigned long long)frame);
	for (uint32_t i = 0; i < count && shown < 40; i++)
		if (mine[i] != theirs[i])
		{
			char text[256];

			shown++;
			name_of_note(i, text, sizeof text);
			fprintf(stderr, "@@  %s\n", text);
		}
	dump_to(state_notes.difference_path);
	exit(7);
}

void state_notes_frame(uint64_t frame)
{
	static uint64_t notes[NOTES_MOST];
	uint32_t count;

	if (state_notes.dump_path && frame == state_notes.dump_frame)
		dump_to(state_notes.dump_path);
	if (!state_notes.send && !state_notes.compare && !state_notes.hashes)
		return;
	count = frame_notes(notes);
	notes[count++] = 0;    /* (the frame's end) */
	if (count > NOTES_MOST)
		abort();
	if (state_notes.hashes)
	{
		uint64_t hash = 0;

		for (uint32_t i = 0; i < count; i++)
			hash = mix(hash ^ notes[i]);
		fprintf(state_notes.hashes, "%llu %016llx\n", (unsigned long long)frame, (unsigned long long)hash);
	}
	if (state_notes.send || state_notes.compare)
		open_way();
	if (state_notes.send)
	{
		turn_notes(notes, count);
		fwrite(notes, 8, count, stdout);
	}
	else if (state_notes.compare)
		compare_notes(frame, notes, count);
}

/* ---- set ---- */

static uint8_t *place_of(const state_member *members, uint8_t *record, const char *path, const state_member **row, uint32_t *each)
{
	char name[128];
	const size_t length = strcspn(path, ".[+");
	uint32_t index = 0;
	const char *rest = path + length;

	if (length >= sizeof name)
		return NULL;
	memcpy(name, path, length);
	name[length] = 0;
	if (*rest == '[')
	{
		index = (uint32_t)strtoul(rest + 1, NULL, 0);
		rest = strchr(rest, ']');
		if (!rest)
			return NULL;
		rest++;
	}
	/* (what a kind of object has is NAME.MEMBER in the kinds' table, and so are a few members in the others) */
	for (uint32_t table = 0; table < 2u; table++)
	{
		const state_member *rows = table == 0 ? members : members == state_members_object ? state_kinds_object : NULL;

		for (uint32_t r = 0; rows && rows[r].name; r++)
		{
			const state_member *found = &rows[r];
			const size_t whole = strlen(found->name);

			if (!strchr(found->name, '.') || strncmp(found->name, path, whole) != 0 || (path[whole] != 0 && path[whole] != '['))
				continue;
			index = path[whole] == '[' ? (uint32_t)strtoul(path + whole + 1, NULL, 0) : 0u;
			*row = found;
			*each = found->bytes / found->count;
			return index < found->count ? record + found->offset + index * *each : NULL;
		}
	}
	for (uint32_t r = 0; members[r].name; r++)
	{
		if (strcmp(members[r].name, name) != 0 || index >= members[r].count)
			continue;
		uint8_t *at = record + members[r].offset + index * (members[r].bytes / members[r].count);

		if (*rest == '.' && members[r].kind == STATE_STRUCT)
			return place_of(members[r].members, at, rest + 1, row, each);
		*row = &members[r];
		*each = members[r].bytes / members[r].count;
		if (*rest == '+')
		{
			const uint32_t past = (uint32_t)strtoul(rest + 1, NULL, 0);

			if (past >= *each)
				return NULL;
			*each = *each - past < 8u ? *each - past : 8u;
			at += past;
		}
		return at;
	}
	return members == state_members_game ? place_of(state_other_game, record, path, row, each) : NULL;
}

/* set made[PLACE] = FUNCTION(): the function's number, as the program's data holds one, in a record the script makes up */
static bool set_made(uint32_t place, const char *value)
{
	uint8_t *record = state_made_up();

	for (uint32_t number = 1; number < game_function_count; number++)
	{
		const state_function *function = NULL;

		for (size_t i = 0; i < state_function_count && !function; i++)
			if (state_functions[i].function == game_functions[number].function)
				function = &state_functions[i];
		if (function && strncmp(function->name, value, strlen(function->name)) == 0 && strcmp(value + strlen(function->name), "()") == 0)
		{
			for (uint32_t i = 0; i < 4u; i++)
				record[(place & 0xFFFFu) + i] = (uint8_t)(number >> (8u * i));
			return true;
		}
	}
	return false;
}

bool state_set(const char *path, const char *value)
{
	const state_member *row = NULL, *other = NULL;
	uint32_t each = 0, bytes = 0;
	uint8_t *at = place_of(state_members_game, (uint8_t *)game, path, &row, &each);
	uint64_t number = 0;

	if (strncmp(path, "made[", 5) == 0)
		return set_made((uint32_t)strtoul(path + 5, NULL, 16), value);
	if (!at || each > 8u)
		return false;
	if (*value == '&')
	{
		uint8_t *target = place_of(state_members_game, (uint8_t *)game, value + 1, &other, &bytes);

		if (!target)
			return false;
		number = (uint64_t)(uintptr_t)target;
	}
	else if ((*value >= '0' && *value <= '9') || *value == '-')
		number = (uint64_t)strtoll(value, NULL, 0);
	else if (strstr(value, "()"))
	{
		if (!state_function_value(value, &number))
			return false;
	}
	else
	{
		const char *plus = strchr(value, '+');
		char name[128];
		const void *data;

		snprintf(name, sizeof name, "%.*s", (int)(plus ? plus - value : (int)strlen(value)), value);
		data = state_records_at(row->name, name, plus ? (uint32_t)strtoul(plus + 1, NULL, 0) : 0u);
		if (!data)
			return false;
		number = (uint64_t)(uintptr_t)data;
	}
	if (each == 1u)
		*at = (uint8_t)number;
	else if (each == 2u)
	{
		const uint16_t half = (uint16_t)number;

		memcpy(at, &half, 2);
	}
	else if (each == 4u)
	{
		const uint32_t whole = (uint32_t)number;

		memcpy(at, &whole, 4);
	}
	else
		memcpy(at, &number, 8);
	return true;
}
