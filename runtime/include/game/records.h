/**
 *    Name:        records.h
 *    Description: how the game's data becomes the C's own structures: what the loader (runtime/src/tables.c) reads
 *    Version:     0.1.0
 *    Created:     26-12-2026
 *    Modified:    26-12-2026
 *    Author:      Sebastian Toyos
 *
 *    license:BSD-3-Clause
 *    A record of the data files is a run of bytes; the game's is a structure of the C's, laid out as the compiler
 *    likes, whose members are values, pointers to other records and functions. A kind says what each member is and
 *    where the file has it (src/records.c has the game's kinds). The loader makes every record once, when the game
 *    starts, and the game never sees the file's form of it.
 */
#ifndef GAME_RECORDS_H
#define GAME_RECORDS_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct record_layout record_layout;

/* A function the data names */
typedef void (*handler_function)(void);

typedef enum
{
	MEMBER_VALUE,       /* numbers one after another: the bytes they take, 'unit' each */
	MEMBER_FUNCTION,    /* a function of the game */
	MEMBER_LINK,        /* the record another piece of the data has, by its link: none is NULL */
	MEMBER_PLACE,       /* the same, as how far into 'table' (NULL: these records' own) it is: 16 bits, a negative one for
	                       none */
	MEMBER_NUMBER,      /* a record's number in its table, which the file has as how far into it: 'unit' bytes each */
	MEMBER_LENGTH,      /* the bytes from what the link there leads to up to what the next record's does */
	MEMBER_PART,        /* what the file has at that place of the record itself */
	MEMBER_AFTER,       /* the records that follow this one in the file */
	MEMBER_ROWS         /* records in the structure itself, as many as the first number of this one says and 'first' more */
} member_what;

typedef struct
{
	size_t at;                  /* in the structure */
	int32_t from;               /* in the file's record: where, and how much */
	uint32_t bytes;
	member_what what;
	const record_layout *kind;    /* what a pointer leads to, or the rows are */
	const char *table;          /* MEMBER_PLACE */
	uint32_t unit, first;       /* MEMBER_VALUE: a number's. MEMBER_NUMBER: a record's, and where the first is. MEMBER_ROWS: 1 if that number is the last row's. MEMBER_LENGTH: the bytes of
	                               each, and how far the next link is. MEMBER_AFTER: unit 1 if the first number of this
	                               one says how many */
} record_member;

typedef enum
{
	LIST_TO_NEXT_TABLE,
	LIST_TO_FFFF,       /* at the one whose first number is 0xFFFF */
	LIST_TO_NO_LINK     /* at the one that starts with no link */
} list_end;

struct record_layout
{
	uint32_t bytes;                                  /* a record's in the file */
	size_t size;                                     /* the structure's */
	const record_member *members;
	uint32_t member_count;
	list_end end;                                    /* where a list of them ends */
	/* for records that are not all alike: the kind (of the same structure) of the one there */
	const record_layout *(*variant)(const uint8_t *record);
	uint32_t most;                                   /* and no more than these, 0 for any number */
};

/* How a table of the data becomes the C's */
typedef enum
{
	TABLE_VALUES,     /* plain values, of a plain kind */
	TABLE_RECORDS,    /* records of a kind, one after another */
	TABLE_LISTS,      /* pointers, from how far into 'base' (the table itself: NULL) each leads: 16 bits */
	TABLE_LINKS       /* pointers, from links */
} table_what;

/* Plain values: bytes, or numbers of 16 or 32 bits (or structures of nothing else) */
extern const record_layout bytes_layout, halves_layout, words_layout;

/* The record or the records at a place of the data ('source') as the C has them: made the first time they are asked
   for */
const void *records_at(const uint8_t *source, const record_layout *kind);

/* A number of the data, whether it has a link at a place, and the function there: for the variants */
uint32_t records_number_at(const uint8_t *place, uint32_t bytes);
bool records_link_at(const uint8_t *place);
handler_function records_function_at(const uint8_t *place);

/* The same by the place's number; once the game's tables are made, only what they reach */
const void *records_of(uint32_t place, const record_layout *kind);

/* The place of the data what 'pointer' leads to was made from, for the tests, which say the state's pointers by their
   data's names; 0xFFFFFFFF for what is not of the data, with where it is in 'source' (what a script made up) */
uint32_t records_place(const void *pointer, const uint8_t **source);

#ifdef __cplusplus
}
#endif

#endif
