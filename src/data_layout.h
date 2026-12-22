/**
 *    Name:        data_layout.h
 *    Description: what the program's data holds, for the game's loader
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    22-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, Sega System 32): the game's V60 program decompiled into C by
 *    tools/decompile.py, with the names of symbols.txt.
 */

#include <stddef.h>
#include <stdint.h>

typedef struct data_struct data_struct;

/* a field of a structure of the program's data, at 'offset' bytes of the original's record */
typedef struct
{
	const char *name;
	uint16_t offset;
	uint8_t width;        /* bytes of one value: 1, 2 or 4; 0 for a structure inside ('member') */
	uint8_t is_signed;
	int32_t count;        /* values (or members) one after the other; -1: they go on past the record's end */
	const data_struct *member;    /* the structure inside, or of the records after it; NULL: values */
	const char *link;     /* what the value is the address of (32 bits), or the low half of (16); NULL: no link */
	const data_struct *link_struct;    /* ... its description, where it is data of the program's; else NULL */
	uint8_t is_function;  /* 1: the value is a function's address (by the field's name, 'handler') */
} data_field;

/* a case of a structure whose records are of several sizes: its size, how it is told, and its own fields */
typedef struct
{
	const char *name;
	uint16_t size;
	const char *selector;    /* the member whose value in [low, high] picks it; NULL: it follows 'after' */
	int32_t low, high;
	const char *after;
	uint8_t ends;            /* 1: it is the last record */
	const data_field *fields;
	size_t field_count;
} data_variant;

struct data_struct
{
	const char *name;
	uint32_t size;        /* of one record in the original's data */
	const data_field *fields;
	size_t field_count;
	const data_variant *variants;
	size_t variant_count;
};

/* a table of game_tables, in its order */
typedef struct
{
	const char *name;
	uint32_t address;
	uint8_t width;        /* bytes of one element: 1, 2 or 4; 0 for a table of records */
	uint8_t is_signed;
	uint32_t count;       /* elements or records; 0: symbols.txt does not say (the assets' piece ends it) */
	const data_struct *record;
	const char *link;     /* what each element is the address of; NULL: symbols.txt does not say */
} data_table;

extern const data_table game_table_layouts[];
extern const data_struct *const game_data_structs[];
extern const size_t game_data_struct_count;
