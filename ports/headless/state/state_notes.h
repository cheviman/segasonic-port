/*
 *    Name:        state_notes.h
 *    Description: the game's state by its members' names, for the tests: each frame's notes, the scripts' set, the dumps
 */
#ifndef STATE_NOTES_H
#define STATE_NOTES_H

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdbool.h>

typedef enum
{
	STATE_VALUE,       /* a number of 1, 2 or 4 bytes */
	STATE_POINTER,     /* to the state, to the program's data, or none */
	STATE_FUNCTION,    /* a function of the game */
	STATE_RAW,         /* a structure of the C's own: its words, the pointers among them told */
	STATE_STRUCT       /* a structure with a table of its own */
} state_kind;

typedef struct state_member state_member;
struct state_member
{
	const char *name;
	uint32_t offset, bytes, count;
	state_kind kind;
	const state_member *members;
};
/* how many elements a member has: what the array holds over what one takes */
#define COUNT_AS(type, member) (sizeof(member) / sizeof(type))

typedef struct
{
	const char *name;
	void (*function)(void);
} state_function;

extern const state_member state_members_game[], state_members_object[], state_kinds_object[], state_other_game[];
extern const state_function state_functions[];
extern const size_t state_function_count;

/* The notes of a frame are one number a member, the same whatever the members' places are: a pointer's is its name's.
   What they are for: 'send' writes them to the standard output, 'compare' takes another program's from the standard input,
   says the first members that differ, writes the whole state to difference_path and ends the program (7; 8 if the other's
   run out), 'hashes' writes one number of each frame's. dump_path gets the state of dump_frame as text. leave_out_path
   lists members to leave out, one a line */
typedef struct
{
	bool send, compare;
	FILE *hashes;
	uint64_t dump_frame;
	const char *dump_path, *difference_path, *leave_out_path;
} state_notes_options;

extern state_notes_options state_notes;

/* at each frame's end */
void state_notes_frame(uint64_t frame);
void state_dump(FILE *output);
/* a script's: 'path' takes 'value': a number, &PATH, function(), or a piece of the data with +OFFSET */
bool state_set(const char *path, const char *value);

#endif
