/**
 *    Name:        video/text.c
 *    Description: text: the text layer's font, printing and erasing text, lines, fractions and digits, and the strings drawn with sprites
 *    Version:     0.1.0
 *    Created:     12-10-2026
 *    Modified:    23-12-2026
 *    Author:      Sebastian Toyos
 *
 *    SegaSonic The Hedgehog (arcade, 1993): the game in C.
 */
#include "game.h"

/* draw_queued_strings draws this many at most */
#define STRING_QUEUE_LENGTH 43

/* the glyphs of draw_fraction, the digit added */
#define FRACTION_NUMERATOR_CHARACTER   0x80u
#define FRACTION_DENOMINATOR_CHARACTER 0x90u

/* load_text_font: the font's 4 bpp characters, copied as they are (32 bytes each), then those of 1 bit a
   pixel */
#define FONT_4BPP_CHARACTERS 154
#define FONT_1BPP_CHARACTERS 91

/* What follows each run of characters of a formatted text. Any other value ends it. */
enum formatted_code
{
	TEXT_WIDTH_1       = 3,     /* go on, this many cells a character */
	TEXT_WIDTH_2       = 6,
	TEXT_WIDTH_3       = 9,
	TEXT_STYLE         = 12,    /* a new style */
	TEXT_AT_WIDTH_1    = 15,    /* a new position, style and width */
	TEXT_STYLE_WIDTH_1 = 18,    /* a new style and width */
	TEXT_AT_WIDTH_2    = 21,
	TEXT_STYLE_WIDTH_2 = 24,
	TEXT_AT_WIDTH_3    = 27,
	TEXT_STYLE_WIDTH_3 = 30,
	TEXT_SKIP          = 33,    /* a move of a few cells */
	TEXT_LONG_SKIP     = 36     /* of many */
};

/* Queues the string of a record (x, y, palette, scale, then the characters), as the GAME OVER banner
   does. */
void queue_string_record(const struct string_record *record)
{
	queue_string_at(record->x, record->y, record->palette, record->scale, record->string);
}

/* Queues the string text at screen x, y with palette and scale, for draw_queued_strings to draw with sprites.
   Ignored once STRING_QUEUE_LENGTH strings are queued. */
void queue_string_at(int16_t x, int16_t y, uint16_t palette, uint16_t scale, const uint8_t *text)
{
	struct queued_string *entry = NULL;

	if (game->string_count >= STRING_QUEUE_LENGTH)
		return;
	entry = &game->queued_strings[game->string_count];
	entry->x = x;
	entry->y = y;
	entry->palette = palette;
	entry->scale = scale;
	entry->text = text;
	game->string_count++;
}

/* After build_sprite_list: turns queued_strings, last string first, into sprite entries at sprite_entry,
   one per character through text_frames, all sized by the string's scale and its first visible
   character's frame (blanks only move x); then sprite_list_end_command, and string_count 0. */
void draw_queued_strings(video_sprite_place sprite_entry)
{
	while (--game->string_count >= 0)
	{
		const struct queued_string *entry = &game->queued_strings[game->string_count];
		const uint8_t *text = entry->text;
		struct video_sprite sprite = {0};
		uint32_t leading_blanks = 0, string_scale = 0;
		uint16_t x = 0, advance = 0;
		uint8_t character = 0;
		bool visible = false;

		x = entry->x;
		string_scale = entry->scale;
		sprite.flags = VIDEO_SPRITE_STRING_FLAGS;
		sprite.y = entry->y;
		sprite.palette = entry->palette;
		character = *text++;
		do
		{
			const uint16_t tile = text_frames[character];

			if (tile != 0u)
			{
				const struct sprite_frame_record *frame = sprite_frame_record_by_tile(tile);

				if (!visible)
				{
					const uint16_t width = frame->width, height = frame->height;

					visible = true;
					advance = ((height & 0xFFu) * string_scale + 0x80u) >> 8;
					sprite.source_width = width;
					sprite.source_height = height & 0xFFu;
					sprite.width = (width * string_scale + 0x80u) >> 8;
					sprite.height = (height & 0xFF00u) | advance;
					sprite.bank = frame->bank_bits;
					x += leading_blanks * advance;
				}
				sprite.x = x;
				sprite.pixels = frame->address;
				video_sprite_add(&sprite_entry, &sprite);
			}
			else
				leading_blanks++;
			x += advance;
			character = *text++;
		} while (character != 0u);
		stale_depth = visible;
	}
	game->string_count = 0;
	video_sprite_list_end(sprite_entry, game->sprite_list_end_command);
}

/* Sets up the text layer: its map and characters set (video_text_source), copies the 4 bpp characters of
   text_font into the text characters, expands the 1-bit ones that follow them in color 1 (expand_font) and
   clears the text map. Returns the last row expanded. */
uint32_t load_text_font(void)
{
	const uint8_t *font = text_font_data;
	video_cell_place end = {0};
	uint32_t pixels = 0;

	video_text_source(VIDEO_TEXT_SOURCE(31u, 7u));
	end = video_program_cells(font, video_font_characters(), FONT_4BPP_CHARACTERS * 16);
	pixels = expand_font(font + FONT_4BPP_CHARACTERS * 32, video_cell_number(end));
	video_text_clear();
	return pixels;
}

/* Expands the font's FONT_1BPP_CHARACTERS 1-bit characters, 8 rows of a byte, from rows into 4-bit characters
   at dest in pen 1, a row's lowest bit in its leftmost pixel once stored; each row's blank pixels take the row
   above's pixels moved one pixel right, in pen 2. Returns the last row's pixels. */
uint32_t expand_font(const uint8_t *rows, uint32_t dest)
{
	uint32_t character = 0, row = 0, x = 0, pixels = 0, shadow = 0;

	for (character = 0; character < FONT_1BPP_CHARACTERS; character++)
	{
		shadow = 0u;
		for (row = 0; row < 8u; row++)
		{
			const uint8_t bits = *rows++;

			pixels = 0u;
			for (x = 0; x < 8u; x++)
				pixels |= ((bits >> x) & 1u) << (4u * x);
			video_bitmap_write32(dest, byte_swap32((shadow & ~(pixels * 0xFu)) | pixels));
			shadow = (pixels + pixels) >> 4;
			dest += 4u;
		}
	}
	return pixels;
}

/* The 8 pixels of a 2-bit character row as nibbles, the row's two top bits in the highest. */
static uint32_t font_row_2bpp(uint16_t row)
{
	uint32_t pixels = 0, x = 0;

	for (x = 0; x < 8u; x++)
		pixels |= ((row >> (2u * x)) & 3u) << (4u * x);
	return pixels;
}

/* Unused: as expand_font for 2-bit characters: count characters of 8 rows from source, each pixel (0-3) plus
   color (its low four bits) making a 4-bit pixel of the character at dest. */
void expand_font_2bpp(uint8_t color, uint16_t count, const uint16_t *source, uint32_t dest)
{
	const uint32_t color_nibbles = (color & 0xFu) * 0x11111111u;
	uint32_t rows = 0;

	for (rows = count * 8u; rows != 0u; rows--)
	{
		video_bitmap_write32(dest, byte_swap32(font_row_2bpp(*source++) + color_nibbles));
		dest += 4u;
	}
}

/* Unused: the same, but pixels that are 0 stay 0 (transparent): color is added only where a pixel is
   set. */
void expand_font_2bpp_transparent(uint8_t color, uint16_t count, const uint16_t *source, uint32_t dest)
{
	const uint32_t color_nibbles = (color & 0xFu) * 0x11111111u;
	uint32_t rows = 0, x = 0;

	for (rows = count * 8u; rows != 0u; rows--)
	{
		const uint32_t pixels = font_row_2bpp(*source++);
		uint32_t opaque = 0;

		for (x = 0; x < 8u; x++)
			if (((pixels >> (4u * x)) & 0xFu) != 0u)
				opaque |= 0xFu << (4u * x);
		video_bitmap_write32(dest, byte_swap32((pixels + color_nibbles) & opaque));
		dest += 4u;
	}
}

/* Writes a small fraction in two cells at place with attribute: the font's numerator and denominator digits
   (0 to 15): the coins toward a credit over credit_coin_cost. Leaves the two cells written in numerator (its
   low 16 bits) and denominator, and place at the second cell. */
void draw_fraction(uint16_t attribute, uint32_t *numerator, uint32_t *denominator, video_text_place *place)
{
	const uint16_t style = VIDEO_TEXT_STYLE(attribute);
	const uint16_t top = style | (FRACTION_NUMERATOR_CHARACTER + (*numerator & 0xFu));
	const uint16_t bottom = style | (FRACTION_DENOMINATOR_CHARACTER + (*denominator & 0xFu));

	video_text_word(*place, top);
	video_text_right(place);
	video_text_word(*place, bottom);
	*numerator = (*numerator & 0xFFFF0000u) | top;
	*denominator = bottom;
}

/* Prints each placed text from text until a position of 0; returns where that is. */
const uint8_t *draw_text_list(const uint8_t *text)
{
	while (PLACED_TEXT_IN(text)->position != 0u)
		text = draw_text(text);
	return text;
}

/* Prints a placed text: at its position, print_text_here writes its style and characters. Returns where it
   ends. */
const uint8_t *draw_text(const uint8_t *text)
{
	const struct placed_text *placed = PLACED_TEXT_IN(text);
	video_text_place place = video_text_named(placed->position);
	const uint8_t *characters = placed->string;

	print_text_here(&characters, &place);
	return characters;
}

/* Writes *text, a style then characters up to a 0, at *place, a cell of that style each; leaves *text past
   the 0 and *place after the last cell. Returns the cell that ended it: the style, with character 0. */
uint16_t print_text_here(const uint8_t **text, video_text_place *place)
{
	const uint8_t *characters = *text;
	uint16_t cell = VIDEO_TEXT_STYLE(characters[0]);

	cell |= characters[1];
	characters += 2;
	while ((cell & 0xFFu) != 0u)
	{
		video_text_word(*place, cell);
		cell = VIDEO_TEXT_CHARACTER(cell, *characters++);
		video_text_right(place);
	}
	*text = characters;
	return cell;
}

/* Unused: erase_text for each placed text from text until a position of 0. */
void erase_text_list(const uint8_t *text)
{
	while (PLACED_TEXT_IN(text)->position != 0u)
		text = erase_text(text);
}

/* Writes 0 over the cells the placed text covers (erase_text_here at its position); returns where it
   ends. */
const uint8_t *erase_text(const uint8_t *text)
{
	const struct placed_text *placed = PLACED_TEXT_IN(text);
	video_text_place place = video_text_named(placed->position);
	const uint8_t *characters = placed->string;

	erase_text_here(0u, &characters, &place);
	return characters;
}

/* Writes cell over as many cells from *place as *text has characters (after its style, up to a 0); leaves
   *text past the 0 and *place after the last cell. */
void erase_text_here(uint16_t cell, const uint8_t **text, video_text_place *place)
{
	const uint8_t *characters = *text + 1;

	while (*characters++ != 0u)
	{
		video_text_word(*place, cell);
		video_text_right(place);
	}
	*text = characters;
}

/* Writes *text like print_text_here over several lines: a character from 128 up starts the next line, one
   text row below the start of the line before, instead of being written. */
void print_text_lines(const uint8_t **text, video_text_place *place)
{
	const uint8_t *characters = *text;
	video_text_place line_start = *place;
	uint16_t cell = VIDEO_TEXT_STYLE(*characters++);

	for (;;)
	{
		cell = VIDEO_TEXT_CHARACTER(cell, *characters++);
		if ((cell & 0xFFu) == 0u)
			break;
		if ((cell & 0x80u) == 0u)
		{
			video_text_word(*place, cell);
			video_text_right(place);
		}
		else
		{
			video_text_down(&line_start);
			*place = line_start;
		}
	}
	*text = characters;
}

/* Writes 0 over the cells print_text_lines writes for *text at *place. */
void erase_text_lines(const uint8_t **text, video_text_place *place)
{
	const uint8_t *characters = *text + 1;
	video_text_place line_start = *place;
	uint8_t character = 0;

	while ((character = *characters++) != 0u)
	{
		if ((character & 0x80u) == 0u)
		{
			video_text_word(*place, 0u);
			video_text_right(place);
		}
		else
		{
			video_text_down(&line_start);
			*place = line_start;
		}
	}
	*text = characters;
}

/* Unused: prints a formatted text: a position, a style, then runs of characters ending in 0, each followed by
   a code (enum formatted_code). */
void print_formatted_text(const uint8_t *text)
{
	video_text_place text_position = video_text_cell(0, 0);
	uint16_t cell = 0;
	uint8_t code = TEXT_AT_WIDTH_1;    /* a text starts with a position, an attribute, a run a cell wide */
	uint32_t column = 0, width = 1u;

	for (;;)
	{
		switch (code)
		{
		case TEXT_WIDTH_1:
		case TEXT_WIDTH_2:
		case TEXT_WIDTH_3:
			width = code / 3u;
			break;
		case TEXT_STYLE:
			cell = VIDEO_TEXT_STYLE(*text++);
			break;
		case TEXT_STYLE_WIDTH_1:
		case TEXT_STYLE_WIDTH_2:
		case TEXT_STYLE_WIDTH_3:
			cell = VIDEO_TEXT_STYLE(*text++);
			width = (code - TEXT_STYLE) / 6u;
			break;
		case TEXT_AT_WIDTH_1:
		case TEXT_AT_WIDTH_2:
		case TEXT_AT_WIDTH_3:
			text_position = video_text_named(PLACED_TEXT_IN(text)->position);
			text = PLACED_TEXT_IN(text)->string;
			cell = VIDEO_TEXT_STYLE(*text++);
			width = (code - TEXT_WIDTH_3) / 6u;
			break;
		case TEXT_SKIP:
			video_text_move(&text_position, TILEMAP_SKIP_IN(text)->cells);
			text += sizeof(struct tilemap_skip);
			break;
		case TEXT_LONG_SKIP:
			video_text_move(&text_position, TILEMAP_LONG_SKIP_IN(text)->cells);
			text += sizeof(struct tilemap_long_skip);
			break;
		default:
			return;
		}
		cell = VIDEO_TEXT_CHARACTER(cell, *text++);
		while ((cell & 0xFFu) != 0u)
		{
			/* a wide character: the cells that follow it in the font */
			for (column = 1u; column < width; column++)
			{
				video_text_word(text_position, cell);
				cell++;
				video_text_right(&text_position);
			}
			video_text_word(text_position, cell);
			cell = VIDEO_TEXT_CHARACTER(cell, *text++);
			video_text_right(&text_position);
		}
		code = *text++;
	}
}

/* Unused: erases what print_formatted_text prints for text, writing 0 over the cells (at widths 2 and 3 the
   second cell of a character takes wide_cell), the styles skipped. A long skip ends it (a bug kept). */
void erase_formatted_text(uint16_t wide_cell, const uint8_t *text)
{
	video_text_place text_position = video_text_cell(0, 0);
	uint8_t code = TEXT_AT_WIDTH_1;    /* a text starts with a position, an attribute, a run a cell wide */
	uint32_t width = 1u;

	for (;;)
	{
		switch (code)
		{
		case TEXT_WIDTH_1:
		case TEXT_WIDTH_2:
		case TEXT_WIDTH_3:
			width = code / 3u;
			break;
		case TEXT_STYLE:
			text++;
			break;
		case TEXT_STYLE_WIDTH_1:
		case TEXT_STYLE_WIDTH_2:
		case TEXT_STYLE_WIDTH_3:
			text++;
			width = (code - TEXT_STYLE) / 6u;
			break;
		case TEXT_AT_WIDTH_1:
		case TEXT_AT_WIDTH_2:
		case TEXT_AT_WIDTH_3:
			text_position = video_text_named(PLACED_TEXT_IN(text)->position);
			text = PLACED_TEXT_IN(text)->string + 1;
			width = (code - TEXT_WIDTH_3) / 6u;
			break;
		case TEXT_SKIP:
			video_text_move(&text_position, TILEMAP_SKIP_IN(text)->cells);
			text += sizeof(struct tilemap_skip);
			break;
		default:
			return;
		}
		while (*text++ != 0u)
		{
			if (width == 1u)
			{
				video_text_word(text_position, 0u);
				video_text_right(&text_position);
				continue;
			}
			video_text_words(text_position, 0u, wide_cell);
			video_text_move(&text_position, 2u);
			if (width != 2u)
			{
				video_text_word(text_position, 0u);
				video_text_right(&text_position);
			}
		}
		code = *text++;
	}
}

/* Draws value's two hex digits at place (draw_hex_digits), a leading 0 cleared. */
void draw_hex_2(uint8_t value, uint16_t attribute, video_text_place place)
{
	draw_hex_digits(value, 2u, attribute, place);
}

/* Draws value's four hex digits at place (draw_hex_digits), leading zeros cleared; returns what it
   returns. */
uint16_t draw_hex_4(uint16_t value, uint16_t attribute, video_text_place place)
{
	return draw_hex_digits(value, 4u, attribute, place);
}

/* Unused: draws value's low 24 bits as 6 hex digits at place (draw_hex_digits). */
void draw_hex_6(uint32_t value, uint16_t attribute, video_text_place place)
{
	draw_hex_digits(value & 0xFFFFFFu, 6u, attribute, place);
}

/* Draws value as 8 hex digits at place (draw_hex_digits), leading zeros cleared. */
void draw_hex_8(uint32_t value, video_text_place place)
{
	draw_hex_digits(value, 8u, VIDEO_TEXT_STYLE(0x1C), place);
}

/* Writes digit_count hex digits of value ('0'-'9', 'A'-'F') right to left into the cells from place, in
   attribute's style; once the rest of value is 0 the leading cells are cleared to 0 (the last digit
   is always drawn). Returns the cell of the last digit drawn, the leftmost. */
uint16_t draw_hex_digits(uint32_t value, uint32_t digit_count, uint16_t attribute, video_text_place place)
{
	uint16_t cell = attribute;

	video_text_move(&place, digit_count);
	do
	{
		cell = VIDEO_TEXT_CHARACTER(cell, VIDEO_TEXT_HEX_DIGIT(value & 0xFu));
		video_text_left(&place);
		video_text_word(place, cell);
		value >>= 4;
		digit_count--;
	} while (digit_count != 0u && value != 0u);
	for (; digit_count != 0u; digit_count--)
	{
		video_text_left(&place);
		video_text_word(place, 0u);
	}
	return cell;
}

/* Draws value's two BCD digits at place (draw_bcd_digits), a leading 0 cleared: the credit count of
   draw_credit_count_now; returns what it returns. */
uint16_t draw_credit_digits(uint8_t value, uint16_t attribute, video_text_place place)
{
	return draw_bcd_digits(value, 2u, attribute, place);
}

/* Unused: draw_bcd_digits with the 4 digits of value. */
void draw_bcd_4(uint16_t value, uint16_t attribute, video_text_place place)
{
	draw_bcd_digits(value, 4u, attribute, place);
}

/* Unused: draw_bcd_digits with the 6 digits of value's low 24 bits. */
void draw_bcd_6(uint32_t value, uint16_t attribute, video_text_place place)
{
	draw_bcd_digits(value & 0xFFFFFFu, 6u, attribute, place);
}

/* Unused: draw_bcd_digits with all 8 digits of value. */
void draw_bcd_8(uint32_t value, uint16_t attribute, video_text_place place)
{
	draw_bcd_digits(value, 8u, attribute, place);
}

/* draw_hex_digits for BCD: each digit's character is the digit + 1. */
uint16_t draw_bcd_digits(uint32_t value, uint32_t digit_count, uint16_t attribute, video_text_place place)
{
	uint16_t cell = attribute;

	video_text_move(&place, digit_count);
	do
	{
		cell = VIDEO_TEXT_CHARACTER(cell, VIDEO_TEXT_DIGIT(value & 0xFu));
		video_text_left(&place);
		video_text_word(place, cell);
		value >>= 4;
		digit_count--;
	} while (digit_count != 0u && value != 0u);
	for (; digit_count != 0u; digit_count--)
	{
		video_text_left(&place);
		video_text_word(place, 0u);
	}
	return cell;
}
