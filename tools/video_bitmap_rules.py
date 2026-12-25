"""
Name:        video_bitmap_rules.py
Description: the bitmap drawing without the board's forms: the packed picture's bit stream read through the
             runtime at a bit position of its own, and the places of pixels as video_pixel, reached and stepped by
             the layer's calls and constants (video/layer.h)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Runs over the written C (video_layer_rules.clean_ram): after every other pass, none of which knows these types.
Each rule stops the decompile where its statement is not there.
"""
import re

from decompiler import place_splits

FILES = ("video/bitmap.c", "video/shapes.c")
ROW, ROW4 = "VIDEO_BITMAP_ROW", "VIDEO_BITMAP_ROW_4BPP"
BASE, SPANS = "game->bitmap_address", "address_of(current_player)"

# ---- the packed picture's stream ----

# function -> (its head, what the bit position is there)
STREAM = {
    "draw_packed_picture": ("void draw_packed_picture(const uint8_t *picture)", "bit_position"),
    "init_picture_unpacker": ("void init_picture_unpacker(uint32_t *p_colour_cache, uint32_t *p_newest_slot, "
                              "uint32_t *p_done_bits, uint32_t *p_bit_position)", "*p_bit_position"),
    "read_picture_size": ("void read_picture_size(const uint8_t *stream, uint32_t *p_width, uint32_t *p_height, "
                          "uint32_t *p_bit_position)", "*p_bit_position"),
    "unpack_picture_pixels": ("void unpack_picture_pixels(const uint8_t *stream, uint32_t width, uint16_t height, "
                              "uint32_t colour_cache, uint32_t newest_slot, uint32_t done_bits, "
                              "uint32_t *p_bit_position)", "*p_bit_position"),
    "read_picture_colour": ("void read_picture_colour(const uint8_t *stream, uint32_t colour_cache, "
                            "uint32_t *p_colour, uint32_t *p_newest_slot, uint32_t *p_bit_position)",
                            "*p_bit_position"),
    "unpack_lz_bytes": ("void unpack_lz_bytes(const uint8_t *packed, uint8_t *dest)", "bit_position"),
}
# the calls between them, and what each hands the position as
STREAM_CALLS = {
    "draw_packed_picture": (("init_picture_unpacker", "&bit_position"), ("read_picture_size", "&bit_position"),
                            ("unpack_picture_pixels", "&bit_position")),
    "unpack_picture_pixels": (("read_picture_colour", "p_bit_position"),),
}

PLAYER = r"address_of\(current_player\)"


def stream(function, lines):
    head, position = STREAM[function]
    text = "\n".join(lines[1:])
    text = re.sub(rf"shr32\(mem_read32\(stream \+ \({PLAYER} >> 3\)\), \(int\)\({PLAYER} & 7u\)\)",
                  f"packed_bits(stream, {position})", text)
    text = re.sub(rf"current_player = pointer_to\({PLAYER} \+ (\w+)\);", rf"{position} += \1;", text)
    text = re.sub(r"current_player = pointer_(?:to|if_any)\(0u\);", f"{position} = 0u;", text)
    text = re.sub(rf"search_bits_up\(stream, (?:{PLAYER}|0u), 0xFu, 0u, &ignored\)",
                  f"packed_ones(stream, {position}, 0xFu)", text)
    for callee, argument in STREAM_CALLS.get(function, ()):
        text, found = re.subn(rf"(?m)^(\t+{callee}\(.*)\);$", rf"\1, {argument});", text)
        if not found:
            raise SystemExit(f"video_bitmap_rules: {function}: no call of {callee}")
    if function == "unpack_lz_bytes":
        for old, new in ((r"mem_write8\(dest, mem_read8\(copy_source\)\);", "*dest = *copy_source;"),
                         (r"mem_write8\(dest, (literal|game->recent_literals\[.*\])\);", r"*dest = \1;")):
            text, found = re.subn(old, new, text)
            if not found:
                raise SystemExit(f"video_bitmap_rules: {function}: no {old}")
    lines = [head] + text.split("\n")
    if re.search(r"current_player|mem_(read|write)32|mem_(read|write)8\(dest|search_bits", "\n".join(lines[1:])):
        raise SystemExit(f"video_bitmap_rules: {function}: the stream is still read another way")
    if "&ignored" not in "\n".join(lines):
        lines = undeclare(lines, ("ignored",))
    if function == "draw_packed_picture":
        lines = undeclare(lines, ("stream",))
        lines = declare(lines, ["const uint8_t *stream = NULL;", "uint32_t bit_position = 0;"])
    elif function == "unpack_lz_bytes":
        lines = undeclare(lines, ("stream", "copy_source"))
        lines = declare(lines, ["const uint8_t *stream = NULL, *copy_source = NULL;", "uint32_t bit_position = 0;"])
    return lines


# ---- the places of pixels ----

def at(x, y, base=BASE):
    return f"video_pixel_at({base}, {x}, {y})"


def at4(column, y, base=BASE):
    return f"video_pixel_at_4bpp({base}, {column}, {y})"


def in_row(row, column, base=BASE):
    return f"video_pixel_in({base}, {row}, {column})"


# function -> [(the C, what it becomes)]: exact text, one or two statements (a row's offset and the place in it)
TEXT = {
    "rotate_bitmap_for_monitor_flip": [("bottom_cursor -= 0xC0u;", f"bottom_cursor -= {ROW} - 320u;"),
                                       ("top_cursor += 0xC0u;", f"top_cursor += {ROW} - 320u;")],
    "unpack_picture_pixels": [("row_bytes = 0x200u;", f"row_bytes = {ROW};"),
                              ("row_skip = 0x200u - width;", f"row_skip = {ROW} - width;")],
    "get_bitmap_address": [("x_shift + 9u", "x_shift + VIDEO_BITMAP_ROW_BITS")],
    "get_bitmap_address_2": [("x_shift + 9u", "x_shift + VIDEO_BITMAP_ROW_BITS")],
    "draw_pixel": [(f"(y << 9) + x + {BASE}", at("x", "y")),
                   (f"y = (y << 8) + ((int32_t)x >> 1) + {BASE};", f"y = {at4('(uint32_t)((int32_t)x >> 1)', 'y')};")],
    "read_pixel": [(f"(y << 9) + x + {BASE}", at("x", "y")),
                   (f"(y << 8) + ((int32_t)x >> 1) + {BASE}", at4("(uint32_t)((int32_t)x >> 1)", "y"))],
    "draw_line": [
        ("row_step_4bpp = 0x100u;", f"row_step_4bpp = {ROW4};"),
        (f"start_y = ((uint32_t)(uint16_t)start_y << 8) + ((uint16_t)start_x >> 1) + {BASE};",
         f"start_y = {at4('(uint16_t)start_x >> 1', '(uint16_t)start_y')};"),
        (f"start_y = ((uint32_t)(uint16_t)start_y << 9) + start_x + {BASE};",
         f"start_y = {at('start_x', '(uint16_t)start_y')};"),
        (f"start_y = (uint32_t)(uint16_t)start_y << 9;\nstart_y = LINKED(start_y, (uint16_t)(start_y + start_x)) + {BASE};",
         f"start_y = {in_row(f'(uint32_t)(uint16_t)start_y * {ROW}', 'start_x')};"),
        (f"start_y = ((uint32_t)(int16_t)start_y << 9) + start_x + {BASE};",
         f"start_y = {at('start_x', '(uint32_t)(int16_t)start_y')};")],
    "draw_vertical_line_8bpp": [("row_step = 0x200u;", f"row_step = {ROW};")],
    "fill_span_4bpp": [
        (f"start_y = ((uint32_t)(uint16_t)start_y << 8) + {BASE};", f"start_y = {at4('0u', '(uint16_t)start_y')};"),
        ("LINKED(start_y, (uint16_t)(start_y + start_x))", "video_pixel_right(start_y, start_x)")],
    "draw_vertical_span_4bpp": [
        ("start_y = (uint32_t)(uint16_t)start_y << 8;\n"
         f"start_y = ((start_y & ~0xFFFFu) | (uint16_t)(start_y + ((uint16_t)start_x >> 1))) + {BASE};",
         f"start_y = {in_row(f'(uint32_t)(uint16_t)start_y * {ROW4}', '(uint16_t)start_x >> 1')};")],
    "draw_dotted_line_8bpp": [
        (f"start_y = ((uint32_t)(uint16_t)start_y << 9) + start_x + {BASE};",
         f"start_y = {at('start_x', '(uint16_t)start_y')};"),
        (f"start_y = (uint32_t)(uint16_t)start_y << 9;\nstart_y = LINKED(start_y, (uint16_t)(start_y + start_x)) + {BASE};",
         f"start_y = {in_row(f'(uint32_t)(uint16_t)start_y * {ROW}', 'start_x')};"),
        ("row_step = 0x400u;", f"row_step = {ROW} * 2u;"),
        ("start_y = PAGE_ADD(start_y + 1u, 1u);", "start_y = video_pixel_right(start_y + 1u, 1u);")],
    "draw_rect_outline": [
        (f"top = (top << 8) + left_byte_offset + {BASE};", f"top = {at4('left_byte_offset', 'top')};"),
        ("top = (top & ~0xFFFFu) | (uint16_t)(top + ((left >> 1) - left_byte_offset));",
         "top = video_pixel_right(top, (left >> 1) - left_byte_offset);"),
        (f"top = (top << 9) + left + {BASE};", f"top = {at('left', 'top')};"),
        ("top += height << 9;", f"top += height * {ROW};"),
        ("row_step = (int16_t)0xFE00u;", f"row_step = 0u - {ROW};")],
    "draw_rect_sides_8bpp": [("row_step = 0x200u;", f"row_step = {ROW};")],
    "draw_rect_top_bottom_8bpp": [("bottom_address = (height << 9) + pixel_address;",
                                   "bottom_address = video_pixel_below(pixel_address, height);")],
    "fill_rect_unclipped": [
        (f"top = top << 9;\ntop = LINKED(top, (uint16_t)(top + left)) + {BASE};",
         f"top = {in_row(f'top * {ROW}', 'left')};"),
        (f"top = top << 8;\ntop = LINKED(top, (uint16_t)(top + ((uint16_t)left >> 1))) + {BASE};",
         f"top = {in_row(f'top * {ROW4}', '(uint16_t)left >> 1')};"),
        ("row_pitch_8bpp = 0x200u;", f"row_pitch_8bpp = {ROW};"),
        ("pair_skip = 0x3F8u;", f"pair_skip = {ROW} * 2u - 8u;"),
        ("row_offset_longs = 0x80u;", f"row_offset_longs = {ROW} / 4u;"),
        ("row_offset_halfwords = 0x100u;", f"row_offset_halfwords = {ROW} / 2u;"),
        ("*p_lower_row_cursor = 0x100u;", f"*p_lower_row_cursor = {ROW4};"),
        ("*p_row_pairs_left = 0x100u;", f"*p_row_pairs_left = {ROW4};"),
        ("(uint16_t)(rows_left << 8) + top;", f"(uint16_t)(rows_left * {ROW4}) + top;")],
    "fill_triangle_sorted": [(f"(top_y << 9) + top_x + {SPANS}", at("top_x", "top_y", SPANS)),
                             ("span_pitch = 0x200u;", f"span_pitch = {ROW};")],
    "fill_flat_top_triangle": [(f"{SPANS} + ((top_y << 9) + left_x)", at("left_x", "top_y", SPANS)),
                               ("span_pitch = 0x200u;", f"span_pitch = {ROW};")],
    "fill_quad": [
        ("row_bytes = 0x200u;", f"row_bytes = {ROW};"),    # (carried_depth keeps the number: the state's)
        ("span_address = (uint32_t)(uint16_t)top_y << 9;\n"
         f"span_address = ((span_address & ~0xFFFFu) | (uint16_t)(span_address + left_x)) + {SPANS};",
         f"span_address = {in_row(f'(uint32_t)(uint16_t)top_y * {ROW}', 'left_x', SPANS)};"),
        ("span_address = top_y << 9;\n"
         f"span_address = ((span_address & ~0xFFFFu) | (uint16_t)(span_address + left_x)) + {SPANS};",
         f"span_address = {in_row(f'top_y * {ROW}', 'left_x', SPANS)};"),
        ("top_y = top_y << 9;\n"
         f"top_y = ((top_y & ~0xFFFFu) | (uint16_t)(top_y + left_x)) + {SPANS};",
         f"top_y = {in_row(f'top_y * {ROW}', 'left_x', SPANS)};"),
        (f"(top_y << 9) + left_x + {SPANS}", at("left_x", "top_y", SPANS))],
    "plot_circle_point_4bpp": [("point_y = (point_y << 8) + ((int32_t)point_x >> 1) + bitmap_base;",
                                f"point_y = {at4('(uint32_t)((int32_t)point_x >> 1)', 'point_y', 'bitmap_base')};")],
    "plot_circle_point_8bpp": [("(point_y << 9) + point_x + bitmap_base",
                                at("point_x", "point_y", "bitmap_base"))],
    "flood_fill": [("carried_depth = (uint32_t)(uint16_t)seed_y << 9;\n"
                    f"carried_depth = LINKED(carried_depth, (uint16_t)(carried_depth + seed_x)) + {BASE};",
                    f"carried_depth = {in_row(f'(uint32_t)(uint16_t)seed_y * {ROW}', 'seed_x')};")],
    "flood_fill_scan_row": [("game->flood_fill_left_address + (direction << 9)",
                             "video_pixel_below(game->flood_fill_left_address, direction)")],
    "flood_fill_scan_row_skip_parent": [("game->flood_fill_left_address + (direction << 9)",
                                         "video_pixel_below(game->flood_fill_left_address, direction)")],
    "fill_span_at_point": [(f"(point_y << 9) + point_x + {BASE}", at("point_x", "point_y")),
                           (f"(point_y << 8) + (point_x >> 1) + {BASE}", at4("point_x >> 1", "point_y"))],
}
# a step of one or two bytes along the row (16 bits, as the original adds them), of these places
STEPPED = r"LINKED\((carried_depth|row_address|run_address|pixel_address), \(uint16_t\)\(\1 ([-+]) ([12]u)\)\)"

# the statements that put a place: the layer's calls, the board's place and what hands one back
RETURNED = (r"video_pixel_|bitmap_address|bitmap_base|"
            r"= draw_(vertical_line_8bpp|rect_sides_8bpp|rect_top_bottom_8bpp|line_shallow_\w+)\(|"
            r"= (block_cursor|top_left_address);")     # (a place, put from a variable that holds one)

# function -> {the variable that is a number before a place is put into it: (its name as a place, what else may
# write the place)}
SPLIT = {
    "draw_pixel": {"y": ("pixel_address", None)},
    "draw_line": {"start_y": ("pixel_address", r"= start_y [-+]")},
    "fill_span_4bpp": {"start_y": ("pixel_address", None)},
    "draw_vertical_span_4bpp": {"start_y": ("pixel_address", None)},
    "draw_dotted_line_8bpp": {"start_y": ("pixel_address", None)},
    "draw_rect_outline": {"top": ("corner_pixel", None)},
    "fill_rect_unclipped": {"top": ("top_pixel", r"= first_row \+")},
    "fill_triangle_sorted": {"top_y": ("row_pixel", None)},
    "fill_quad": {"top_y": ("row_pixel", None)},
    "plot_circle_point_4bpp": {"point_y": ("pixel_address", None)},
}

# function -> the variables and parameters (by name; p_name a pointer to one) that only hold places; "return":
# what it hands back is one
PLACES = {
    "rotate_bitmap_for_monitor_flip": "top_cursor bottom_cursor",
    "unpack_picture_pixels": "bitmap",
    "draw_vertical_line_8bpp": "pixel_address return",
    "draw_vertical_span_8bpp": "pixel_address p_pixel_address",
    "draw_vertical_span_4bpp_here": "pixel_address p_pixel_address",
    "fill_span_8bpp": "pixel_address p_pixel_address",
    "draw_line_shallow_even_pixel": "pixel_address return",
    "draw_line_shallow_odd_pixel": "pixel_address return",
    "draw_line_shallow_set_high_nibble": "pixel_address return",
    "draw_rect_outline": "column_address pixel_address saved_top_left top_left_address",
    "draw_rect_sides_8bpp": "pixel_address right_address return",
    "draw_rect_top_bottom_8bpp": "pixel_address bottom_address return",
    "fill_rect_unclipped": "top_2 first_row upper_cursor lower_cursor column_cursor block_cursor",
    "fill_triangle_sorted": "span_address",
    "fill_flat_top_triangle": "span_address",
    "fill_quad": "span_address",
    "fill_span_list": "pixel_address",
    "draw_circle": "bitmap_base",
    "plot_circle_point_4bpp": "bitmap_base",
    "plot_circle_point_8bpp": "bitmap_base",
    "flood_fill": "span_right_address",
    "flood_fill_push_span": "p_right_address",
    "flood_fill_span": "seed_address p_right_address",
    "flood_fill_span_left_pair": "seed_address p_right_address",
    "flood_fill_span_left_pixel": "seed_address p_right_address",
    "flood_fill_span_set_left_x": "seed_address p_right_address",
    "flood_fill_span_scan_right": "seed_address right_address p_right_address",
    "flood_fill_span_right_pair": "right_cursor p_right_cursor",
    "flood_fill_span_right_pixel": "right_cursor p_right_cursor",
    "flood_fill_span_set_right_x": "right_address p_right_cursor",
    "flood_fill_span_fill_run": "fill_start right_address return",
    "flood_fill_scan_row": "right_address scan_start",
    "flood_fill_scan_row_skip_parent": "right_address scan_start",
    "flood_fill_skip_parent_right": "right_address scan_start",
    "fill_span_at_point": "right_cursor",
    "fill_span_at_point_left_byte": "right_cursor",
    "fill_span_at_point_left_even_pixel": "right_cursor",
    "fill_span_at_point_scan_right": "right_cursor",
    "fill_span_at_point_right_byte": "right_cursor",
    "fill_span_at_point_right_odd_pixel": "right_cursor",
    "fill_span_at_point_fill_run": "fill_start fill_cursor",
}
# what a place is put from
SOURCE = (r"bitmap_address|video_pixel_|video_bitmap_pixel|\b(carried_depth|row_address|run_address|fill_start)\b|\b(draw|flood_fill)_\w+\(|flood_fill_\w+_address|"
          r"->address\b|\*p_(pixel_address|right_cursor)")


def rewritten(function, lines):
    """The statements of TEXT and STEPPED in the body."""
    text = "\n".join(lines[1:])
    for old, new in TEXT.get(function, ()):
        first, *rest = old.split("\n")
        pattern = re.escape(first) + "".join(r"\n\t+" + re.escape(each) for each in rest)
        text, found = re.subn(pattern, lambda _: new, text)
        if not found:
            raise SystemExit(f"video_bitmap_rules: {function}: no {old}")
    text = re.sub(STEPPED, lambda f: f"video_pixel_{'right' if f[2] == '+' else 'left'}({f[1]}, {f[3]})", text)
    return [lines[0]] + text.split("\n")


def undeclare(lines, names):
    """The declarations without 'names' (those that start a variable of 0 or NULL, or of none)."""
    out = []
    for line in lines:
        found = re.fullmatch(r"(\t(?:const )?(?:struct \w+ |u?int\d+_t |video_pixel ))(.*);", line)
        if found:
            kept = [each for each in found[2].split(", ") if not re.match(rf"\**(?:{'|'.join(names)})\b", each)]
            if not kept:
                continue
            line = f"{found[1]}{', '.join(kept)};"
        out.append(line)
    return out


def declare(lines, declarations):
    """'declarations' after the function's last one, or first in a body with none."""
    found = [index for index, line in enumerate(lines)
             if re.fullmatch(r"\t(?:const )?(?:struct \w+|u?int\d+_t|bool|video_pixel) .*;", line)]
    if found:
        return lines[:found[-1] + 1] + ["\t" + line for line in declarations] + lines[found[-1] + 1:]
    start = lines.index("{") + 1
    return lines[:start] + ["\t" + line for line in declarations] + [""] + lines[start:]


def typed(function, lines, names, others):
    """'names' of the function as video_pixel; 'others' are variables that are places already."""
    head = lines[0]
    local, parameters = [], []
    for name in names:
        if name == "return":
            if not head.startswith("uint32_t "):
                raise SystemExit(f"video_bitmap_rules: {function}: hands back no uint32_t")
            head = "video_pixel " + head[len("uint32_t "):]
            continue
        star = "*" if name.startswith("p_") else ""
        parameter = re.search(rf"\buint32_t {re.escape(star)}{name}\b", head)
        if parameter:
            head = head[:parameter.start()] + "video_pixel" + head[parameter.start() + len("uint32_t"):]
            parameters.append(name)
        else:
            local.append(name)
    moved = []
    for name in local:
        for index, line in enumerate(lines):
            single = re.fullmatch(rf"\tuint32_t ({name} = \*p_\w+);", line)
            if single:
                lines[index] = f"\tvideo_pixel {single[1]};"
                break
            found = re.fullmatch(r"\tuint32_t (.*);", line)
            if found and f"{name} = 0" in found[1].split(", "):
                lines = lines[:index] + undeclare([line], (name,)) + lines[index + 1:]
                moved.append(f"{name} = 0")
                break
        else:
            raise SystemExit(f"video_bitmap_rules: {function}: no uint32_t {name}")
    lines[0] = head
    if moved:
        lines = declare(lines, [f"video_pixel {', '.join(moved)};"])
    # (a place is stepped and put from places: never shifted or multiplied, never from a number)
    known = [name for name in names if name != "return"]
    for line in lines[1:]:
        if line.lstrip().startswith(("/*", "*")) or re.match(r"\t(uint\d+_t|video_pixel) ", line):
            continue
        for name in known:
            if re.search(rf"(?<![\w.>]){name} (<<|>>|\*) ", line):
                raise SystemExit(f"video_bitmap_rules: {function}: {name} is worked with as a number: {line.strip()}")
            put = re.fullmatch(rf"\s*{name} = (.*);", line)
            if put and not re.search("|".join([SOURCE, rf"^{name}\b"] + [rf"\b{each}\b" for each in
                                              (*known, *others) if each != name]), put[1]):
                raise SystemExit(f"video_bitmap_rules: {function}: {name} is put from no place: {line.strip()}")
    return lines


# draw_circle_polygon's angle and its step are numbers: the step is 0x200000, the address the work RAM starts at, and
# the folded constant takes the first object's name; the angle turned left 15 is no entry's address either
# (mov.w R8,R6; add.w R9,R8; rot.w #F,R6: 09B995).
TEXT["draw_circle_polygon"] = [
    ("angle_step = &game->objects[0];", "angle_step = 0x200000u;"),
    ("sine_entry = rom_pointer(angle);", "turned_angle = angle;"),
    ("angle += address_of(angle_step);", "angle += angle_step;"),
    ("(address_of(sine_entry) << 15) | (address_of(sine_entry) >> 17)",
     "(turned_angle << 15) | (turned_angle >> 17)"),
]
NUMBERS = {"draw_circle_polygon": (["angle_step"], ["uint32_t angle_step = 0, turned_angle = 0;"])}

# Two functions that only hand on to each other are one loop of the original (flood_fill's and
# fill_span_at_point's scans: a pixel or a byte a step, as many as the pixels allow, none of it on the V60's
# stack): the second's statements stand in the first where it called it, and its call back is the next turn. The
# second stays for who enters the loop at it, and calls the first.
LOOPS = [("video/shapes.c", "flood_fill_span_left_pair", "flood_fill_span_left_pixel"),
         ("video/shapes.c", "flood_fill_span_right_pair", "flood_fill_span_right_pixel"),
         ("video/shapes.c", "fill_span_at_point_left_byte", "fill_span_at_point_left_even_pixel"),
         ("video/shapes.c", "fill_span_at_point_right_byte", "fill_span_at_point_right_odd_pixel")]
DECLARATION = r"\t(?:const )?(?:struct \w+|u?int\d+_t|bool|video_pixel) .*;"


def parts(function, text):
    """(head, parameters as (type, name), declarations, statements, {local copy: its parameter}) of a function."""
    lines = text.split("\n")
    found = re.search(r"\((.*)\)$", lines[0])
    parameters = [(each[:each.rindex(" ")] + (" *" if "*" in each else ""), each.split()[-1].lstrip("*"))
                  for each in found[1].split(", ")]
    declarations, statements, copies = [], [], {}
    for line in lines[2:-1]:
        copy = re.fullmatch(r"\t\w+ (\w+) = \*(p_\w+);", line)
        if copy:
            copies[copy[1]] = copy[2]
        if re.fullmatch(DECLARATION, line):
            declarations.append(line)
        elif line or statements:
            statements.append(line)
    if any(re.match(r"\s*(for|while|do|switch)\b", line) for line in statements):
        raise SystemExit(f"video_bitmap_rules: {function}: a loop or a switch in a function to be merged")
    return lines[0], parameters, declarations, statements, copies


def call_of(statements, index, function):
    """(indent, arguments, lines taken) where statements[index] calls 'function' and nothing more (a return; after
    it is taken with it)."""
    found = re.fullmatch(rf"(\t+){function}\((.*)\);", statements[index])
    if not found:
        return None
    after = statements[index + 1] if index + 1 < len(statements) else ""
    return found[1], found[2].split(", "), 2 if after == f"{found[1]}return;" else 1


def declared_names(declaration):
    return [each.split("=")[0].strip().lstrip("*")
            for each in re.sub(DECLARATION_TYPE, "", declaration).rstrip(";").split(", ")]


DECLARATION_TYPE = r"^\t(?:const )?(?:struct \w+|u?int\d+_t|bool|video_pixel) "


def merged(first, first_text, second, second_text):
    head, parameters, declarations, statements, copies = parts(first, first_text)
    _, inner_parameters, inner_declarations, inner, inner_copies = parts(second, second_text)
    by_parameter = {parameter: local for local, parameter in copies.items()}
    own = [f"&{by_parameter[name]}" if name in by_parameter else name for _, name in parameters]

    # the second's statements: no write-backs (they are the first's), its call back the next turn
    inner = [line for line in inner
             if not re.match(r"\t(\w+ )?(\w+) = \*p_|\t\*p_\w+ = ", line)]
    turn, index, back = [], 0, 0
    while index < len(inner):
        found = call_of(inner, index, first)
        if found is None:
            turn.append(inner[index])
            index += 1
            continue
        indent, arguments, taken = found
        if arguments != own:
            raise SystemExit(f"video_bitmap_rules: {second}: calls {first} with {arguments}, not its own {own}")
        turn.append(indent + "continue;")
        index += taken
        back += 1
    calls = [index for index in range(len(statements)) if call_of(statements, index, second)]
    if len(calls) != 1 or not back:
        raise SystemExit(f"video_bitmap_rules: {first} and {second} are no loop")
    index = calls[0]
    indent, arguments, taken = call_of(statements, index, second)
    have = {name for _, name in parameters} | {name for line in declarations for name in declared_names(line)}
    handed, added = [], []
    for (kind, name), argument in zip(inner_parameters, arguments):
        if name.startswith("p_"):
            local = next((local for local, parameter in inner_copies.items() if parameter == name), None)
            if argument != (f"&{local}" if local else name):
                raise SystemExit(f"video_bitmap_rules: {first}: hands {argument} to {second}'s {name}")
            continue
        if argument != name:
            handed.append(f"{indent}{name} = {argument};")
            if name not in have:
                added.append(f"\t{kind} {name} = 0;")
                have.add(name)
    for line in inner_declarations:
        new = [name for name in declared_names(line) if name not in have]
        if new:
            kind = re.match(DECLARATION_TYPE, line)[0]
            added.append(f"{kind}{', '.join(f'{name} = 0' for name in new)};")
            have |= set(new)
    body = [indent + line[1:] if line else line for line in turn]
    braced = not re.match(r"(if|else)\b", statements[index - 1].strip())
    block = handed + body if braced else [indent[:-1] + "{"] + handed + body + [indent[:-1] + "}"]
    statements = statements[:index] + block + statements[index + taken:]
    lone = 1
    while lone < len(statements) - 1:    # (braces around the next turn alone)
        if statements[lone].strip() == "continue;" and statements[lone - 1].strip() == "{" \
                and statements[lone + 1].strip() == "}":
            statements[lone - 1:lone + 2] = [statements[lone]]
        lone += 1
    # the write-backs after the loop
    end = len(statements)
    while end and re.match(r"\t\*p_\w+ = ", statements[end - 1]):
        end -= 1
    loop = ["\tfor (;;)", "\t{"] + ["\t" + line if line else line for line in statements[:end]] \
        + ["\t\tbreak;", "\t}"]
    return "\n".join([head, "{"] + declarations + added + [""] + loop + statements[end:] + ["}"])


def loops(out_dir):
    for name, first, second in LOOPS:
        path = out_dir / name
        text = path.read_text(encoding="ascii")
        found = [re.search(rf"(?ms)^[a-z][\w ]*?[ *]{function}\([^\n;]*\)\n\{{\n.*?^\}}", text)
                 for function in (first, second)]
        if None in found:
            raise SystemExit(f"video_bitmap_rules: not in the C: {first} or {second}")
        new = merged(first, found[0][0], second, found[1][0])
        path.write_text(text[:found[0].start()] + new + text[found[0].end():], encoding="ascii")


def rewrite(function, text):
    lines = text.split("\n")
    if function in STREAM:
        lines = stream(function, lines)
    lines = rewritten(function, lines)
    if function in NUMBERS:
        dropped, added = NUMBERS[function]
        lines = declare(undeclare(lines, dropped), added)
    for name, (new, keeps) in SPLIT.get(function, {}).items():
        changed, kept = place_splits.split("\n".join(lines), name, new,
                                           RETURNED, keeps)
        lines = changed.split("\n")
        if not kept:
            raise SystemExit(f"video_bitmap_rules: {function}: {name} is a place throughout")
        lines = declare(lines, [f"video_pixel {new} = 0;"])
    if function in PLACES:
        lines = typed(function, lines, PLACES[function].split(),
                      [new for new, _ in SPLIT.get(function, {}).values()])
    return "\n".join(lines)


def apply(out_dir):
    """The rules over the written C, and game.h's prototypes after the heads they change."""
    wanted = set(STREAM) | set(TEXT) | set(SPLIT) | set(PLACES)
    done, heads = set(), {}
    for name in FILES:
        path = out_dir / name
        lines = path.read_text(encoding="ascii").split("\n")
        out, index = [], 0
        while index < len(lines):
            found = re.match(r"[a-z][\w ]*?[ *](\w+)\(", lines[index])
            if not (found and index + 1 < len(lines) and lines[index + 1] == "{"):
                out.append(lines[index])
                index += 1
                continue
            end = lines.index("}", index)
            function = found[1]
            body = "\n".join(lines[index:end + 1])
            if function in wanted:
                body = rewrite(function, body)
                done.add(function)
                if body.split("\n")[0] != lines[index]:
                    heads[function] = body.split("\n")[0]
            out += body.split("\n")
            index = end + 1
        path.write_text("\n".join(out), encoding="ascii")
    if wanted - done:
        raise SystemExit("video_bitmap_rules: not in the C: " + ", ".join(sorted(wanted - done)))
    loops(out_dir)
    header = (out_dir / "game.h").read_text(encoding="ascii")
    for function, head in heads.items():
        header, found = re.subn(rf"(?m)^[a-z][\w ]*?[ *]{function}\(.*\);$", lambda _: head + ";", header)
        if found != 1:
            raise SystemExit(f"video_bitmap_rules: game.h: no prototype of {function}")
    (out_dir / "game.h").write_text(header, encoding="ascii")
    # (nothing calls the two that start the unpackers: nothing reads the position they leave)
    for path in out_dir.rglob("*.[ch]"):
        if "sound" in path.relative_to(out_dir).parts[:1]:
            continue
        for line in path.read_text(encoding="ascii").split("\n"):
            if line.startswith("\t") and not line.lstrip().startswith("/*") \
                    and re.search(r"\b(draw_packed_picture|unpack_lz_bytes)\b", re.sub(r"/\*.*", "", line)):
                raise SystemExit(f"video_bitmap_rules: an unpacker is used: {line.strip()}")
