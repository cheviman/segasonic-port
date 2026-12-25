"""
Name:        video_place_rules.py
Description: the places the game keeps in the video memories moved by the video layer's own steps, its constants by
             page, column and row or palette and colour, the chips' words built by name (runtime/include/video/layer.h)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

video_draw_rules.py hands each function here after its own rules. What a variable is comes from the call it is
handed to, from the place put in it and, where a function only moves it, from its name. Arithmetic on a place that
is none of the steps stops the decompile.
"""
import re

# (coins and credits are out of the work: coins.c and the test mode's coin screens)
COINS = frozenset(("draw_attract_credits", "blink_start_prompt", "erase_start_prompt", "update_coins",
                   "draw_coin_credit_cell"))
# the RAM tests walk the board's memories by their addresses: the board's, not the game's
RAM_TESTS = re.compile(r"test_(palette|video|sprite|work|sound)_ram|test_memory")
# the routines of bitmap.c the game runs that draw by themselves (the rest of the file's drawing has no caller)
BITMAP = frozenset(("draw_line", "fill_span_8bpp", "draw_vertical_span_8bpp", "draw_line_shallow_even_pixel",
                    "draw_line_shallow_odd_pixel", "draw_line_shallow_set_high_nibble", "fill_span_4bpp",
                    "draw_vertical_span_4bpp_here", "fill_rect_unclipped",
                    # (and the font's expanders, whose characters are bytes of the tile memory)
                    "expand_font", "expand_font_2bpp", "expand_font_2bpp_transparent",
                    # (and the rest of bitmap.c's that reach pixels by themselves, with no caller or not)
                    "draw_pixel", "read_pixel", "draw_dotted_line_8bpp", "draw_rect_sides_8bpp",
                    "draw_rect_top_bottom_8bpp", "rotate_bitmap_for_monitor_flip",
                    # (shapes.c, which has no caller either: every mem_ of these is a pixel; its other functions'
                    # are of work RAM's lists)
                    "fill_span_list", "plot_circle_point_4bpp", "plot_circle_point_8bpp", "flood_fill",
                    "flood_fill_span", "flood_fill_span_left_pair", "flood_fill_span_left_pixel",
                    "flood_fill_span_scan_right", "flood_fill_span_right_pair", "flood_fill_span_right_pixel",
                    "flood_fill_span_fill_run", "flood_fill_scan_row", "flood_fill_scan_row_skip_parent",
                    "flood_fill_skip_parent_right", "fill_span_at_point", "fill_span_at_point_left_byte",
                    "fill_span_at_point_scan_right", "fill_span_at_point_right_byte", "fill_span_at_point_fill_run"))

# the picture unpacker's marks of the pixels written, a bit a pixel in the sprite memory: the layer's, by the byte
# of the marks ("done_bits" starts at 0); and its pixels, at 'bitmap'. Its other mem_ calls are of work RAM
MARKS = {
    "init_picture_unpacker": (
        (r"\*p_done_bits = SPRITE_RAM \+ 0x100u;", "*p_done_bits = 0u;"),
        (r"set_halfwords\(SPRITE_RAM \+ 0x100u, 0x1C00u, fill_value\);", "video_picture_marks_clear(fill_value);"),
    ),
    "unpack_picture_pixels": (
        (r"mem_write32\((\w+), \(mem_read32\(\1\) & ~shl32\(1u, (\(int\)\(\w+ & 7u\))\)\) \| shl32\(1u, \2\)\);",
         r"video_picture_mark(\1, \2);"),
        (r"mem_read32\(done_bits \+ \(offset >> 3\)\)", "video_picture_marks(done_bits + (offset >> 3))"),
        (r"\bmem_(read|write)8\((bitmap \+ )", r"video_bitmap_\g<1>8(\2"),
    ),
    # (the turned screen's two ends: the bitmap's first pixel)
    "rotate_bitmap_for_monitor_flip": ((r"top_cursor = VIDEO_RAM;", "top_cursor = video_bitmap_pixel(0u, 0u);"),),
}

# a call whose first argument is a place, and the kind of place
CALLS = {"video_text_word": "text", "video_text_words": "text", "video_tile_word": "cell",
         "video_tile_words": "cell", "video_tile_word_at": "cell", "video_words_fill": "cell",
         "video_line_value": "line", "video_line_long_put": "line", "video_line_long_at": "line",
         "video_colour_put": "colour", "video_colours_put": "colour", "video_sprite_setting": "setting"}
NAMES = {"text_position": "text", "line_start": "text", "message_position": "text", "prompt_position": "text"}
# what a kind's step of so many bytes is called
STEPS = {
    "text": {2: "video_text_right", -2: "video_text_left", 0x80: "video_text_down"},
    "cell": {2: "video_cell_right", 0x40: "video_cell_down", -0x40: "video_cell_up", 0x80: "video_cell_down_wide"},
    "line": {2: "video_line_next", 4: "video_line_next_long"},
    "colour": {2: "video_colour_next"},
    "setting": {2: "video_sprite_setting_next"},
}
MOVES = {"text": "video_text_move", "cell": "video_cell_move", "colour": "video_colour_step"}
PAIRS = ("video_text_words", "video_tile_words", "video_colours_put")

# a cell's two parts: what the C puts above and below (a text cell's style and character, a tile's group of 256)
HIGH = {"TEXT": "TEXT_STYLE", "TILE": "TILE_GROUP"}
LOW = {"TEXT": "TEXT_CHARACTER", "TILE": "TILE_IN_GROUP"}

used = set()


def number(text):
    return int(text.rstrip("u"), 0)


def place_argument(name):
    """'name' as the address a step takes: &dest, or p_dest where the statement is through *p_dest."""
    return name[1:] if name.startswith("*") else "&" + name


def split_call(statement, name):
    """(head, [arguments], tail) of the first call of 'name' in 'statement', or None."""
    start = statement.find(name + "(")
    if start < 0 or (start and (statement[start - 1].isalnum() or statement[start - 1] == "_")):
        return None
    depth, current, arguments = 0, "", []
    for index in range(start + len(name), len(statement)):
        character = statement[index]
        depth += character in "(["
        depth -= character in ")]"
        if depth == 1 and character == "," :
            arguments.append(current.strip())
            current = ""
        elif not (depth == 1 and character == "(" and not current) and depth:
            current += character
        if not depth:
            arguments.append(current.strip())
            return statement[:start], arguments, statement[index + 1:]
    return None


def words(statement):
    """The two words of a call that took them in one number, each by itself; the line tables' 32-bit sums by
    their own names."""
    statement = re.sub(r"\bvideo_line_values_at\(", "video_line_long_at(", statement)
    statement = re.sub(r"\bvideo_line_values\(", "video_line_long_put(", statement)
    for name in PAIRS:
        found = split_call(statement, name)
        if found and len(found[1]) == 2:
            head, (place, value), tail = found
            if not re.fullmatch(r"\w+(?:\([^()]*\)->\w+)?", value):
                raise SystemExit(f"video_place_rules: two words of another shape: {value}")
            statement = f"{head}{name}({place}, (uint16_t){value}, (uint16_t)({value} >> 16)){tail}"
    return statement


def kinds(function, lines):
    """{variable as the statements name it: kind of place}."""
    found = {}
    for line in lines:
        statement = line.lstrip("\t")
        if line == statement:
            continue
        for call, kind in CALLS.items():
            parts = split_call(statement, call)
            if parts and re.fullmatch(r"\*?\w+", parts[1][0]):
                if found.get(parts[1][0]) not in (None, kind) and "line" not in (kind, found[parts[1][0]]):
                    raise SystemExit(f"video_place_rules: {function}: {parts[1][0]} is two kinds of place")
                if found.get(parts[1][0]) != "line":
                    found[parts[1][0]] = kind
    for line in lines:
        statement = line.lstrip("\t")
        if line == statement:
            continue
        if "VIDEO_CELL(0xDFA0u)" in statement or statement.endswith("= VIDEO_RAM;"):
            continue    # (the bitmap's pixels)
        put = re.match(r"(\*?\w+) = (VIDEO_CELL|VIDEO_COLOUR|VIDEO_TEXT_PLACE|TEXT_CELL)\b", statement)
        if put:
            found.setdefault(put[1], {"VIDEO_CELL": "cell", "VIDEO_COLOUR": "colour"}.get(put[2], "text"))
        for name, kind in NAMES.items():
            for spelled in (name, f"*p_{name}"):
                if re.search(rf"(?<![\w>.]){re.escape(spelled)}\b", statement):
                    found.setdefault(spelled, kind)
        if "vram_script" in function:
            for spelled in ("dest", "*p_dest"):
                if re.search(rf"(?<![\w>.]){re.escape(spelled)}\b", statement):
                    found.setdefault(spelled, "cell")
    if function == "cycle_palette":    # (its destination, a row of the palette after another)
        found["*p_dest"] = "colour"
    return found


def step(function, kind, name, amount, sign):
    """The call for 'name' += or -= 'amount' bytes."""
    by = re.fullmatch(r"(.+?) \* 2u", amount)
    if by and sign > 0 and kind in MOVES:
        return f"{MOVES[kind]}({place_argument(name)}, {by[1]});"
    if not re.fullmatch(r"0x[0-9A-F]+u|\d+u", amount):
        raise SystemExit(f"video_place_rules: {function}: {name} moved by {amount}")
    value = sign * number(amount)
    call = STEPS[kind].get(value)
    if call:
        return f"{call}({place_argument(name)});"
    if value > 0 and not value % 2 and kind in MOVES:
        return f"{MOVES[kind]}({place_argument(name)}, {value // 2}u);"
    raise SystemExit(f"video_place_rules: {function}: a {kind} place moved by {amount}")


def constants(kind, statement):
    """The constant places by what they are."""
    def cell(found):
        value = number(found[1])
        page, row, column = value >> 9, value >> 5 & 15, value & 31
        if kind == "line":
            return f"VIDEO_LINE(0x{page:X}u, 0x{value & 0x1FF:X}u)"
        return f"VIDEO_CELL_AT(0x{page:X}u, {column}u, {row}u)"

    statement = statement.replace("VIDEO_CELL(0xE000u)", "VIDEO_FONT_CHARACTERS")
    statement = statement.replace("bitmap_address = VIDEO_CELL(0x7000u)", "bitmap_address = VIDEO_BITMAP_8BPP(0u, 112u)")
    statement = statement.replace("VIDEO_CELL(0xDFA0u)", "VIDEO_BITMAP_8BPP(320u, 223u)")
    statement = re.sub(r"\bVIDEO_CELL\((0x[0-9A-F]+u|\d+u)\)", cell, statement)
    statement = re.sub(r"\bVIDEO_COLOUR\((0x[0-9A-F]+u|\d+u)\)",
                       lambda found: f"VIDEO_COLOUR_AT(0x{number(found[1]) >> 4:X}u, {number(found[1]) & 15}u)", statement)
    statement = re.sub(r"\bTEXT_CELL\(0, 0\) \+ \(\(\(uint32_t\)([\w>-]+) << 7\) \+ \(\(uint32_t\)([\w>-]+) << 1\)\)",
                       r"VIDEO_TEXT_CELL(\2, \1)", statement)
    return re.sub(r"\bTEXT_CELL\(", "VIDEO_TEXT_CELL(", statement)


def text_words(variables, statement):
    """The text cells and tile cells the C builds from their parts."""
    found = re.fullmatch(r"(\w+) = \(uint16_t\)\(\(uint32_t\)(.+) << 8\);", statement)
    if found and found[1] in variables:
        used.add("word")
        return f"{found[1]} = VIDEO_{HIGH[variables[found[1]]]}({found[2]});"
    found = re.fullmatch(r"(\w+) = \(uint16_t\)\(\(\1 & ~0xFFu\) \| (.+)\);", statement)
    if found and found[1] in variables:
        used.add("word")
        return f"{found[1]} = VIDEO_{LOW[variables[found[1]]]}({found[1]}, {found[2]});"
    return statement


def built_words(function, lines):
    """{variable: "TEXT" or "TILE"} of those whose built value goes into a cell."""
    found = {}
    for line in lines:
        for call, kind in (("video_text_word", "TEXT"), ("video_tile_word", "TILE")):
            parts = split_call(line.lstrip("\t"), call)
            if parts and len(parts[1]) == 2 and re.fullmatch(r"\w+", parts[1][1]):
                found[parts[1][1]] = kind
    # (draw_hex_digits and draw_bcd_digits work the digit out inside the word's low byte)
    if function in ("draw_hex_digits", "draw_bcd_digits"):
        return {}
    return found


def rewrite(function, text):
    """The C of 'function' with its places moved and named by the layer."""
    lines = text.split("\n")
    if function in COINS or RAM_TESTS.match(function):
        return text
    lines = [line if line == line.lstrip("\t") else words(line) for line in lines]
    variables = kinds(function, lines)
    built = built_words(function, lines)
    if function in ("print_formatted_text", "formatted_text_attribute_single", "formatted_text_attribute_double",
                    "formatted_text_attribute_triple"):
        built = {"cell": "TEXT"}
    if function == "draw_fraction":
        built = {"attribute": "TEXT"}
    out = []
    for line in lines:
        statement = line.lstrip("\t")
        indent = line[:len(line) - len(statement)]
        if not indent:
            out.append(line)
            continue
        statement = text_words(built, statement)
        if function == "cycle_palette_set":    # (the row of the set, in the number the game keeps)
            statement, found_row = re.subn(r"^dest = cycle_set->dest \+ \(\(uint32_t\)(\(uint8_t\)\([^;]*\)) << 5\);$",
                                           r"dest = video_colour_number_after(cycle_set->dest, (uint32_t)\1 << 4);",
                                           statement)
            if found_row:
                used.add("palette_row")
        found = re.fullmatch(r"(\*?\w+|\(\*\w+\)) (\+|-)= (.+);", statement)
        if found:
            name = found[1].strip("()")
            if name in variables:
                statement = step(function, variables[name], name, found[3], 1 if found[2] == "+" else -1)
                used.add(variables[name])
        for name, kind in variables.items():
            spelled = re.escape(name)
            if re.match(rf"\(?{spelled}\)?(\+\+|--);", statement):
                raise SystemExit(f"video_place_rules: {function}: {statement}")
            # (the position's low half replaced: the place the data names)
            placed = re.fullmatch(rf"{spelled} = \({spelled} & ~0xFFFFu\) \| (.+);", statement)
            if placed and kind in ("text", "colour"):
                call = "VIDEO_TEXT_PLACE" if kind == "text" else "VIDEO_PALETTE_OFFSET"
                statement = f"{name} = {call}({placed[1]});"
        statement = re.sub(r"\(int32_t\)\((\w+) - \((VIDEO_CELL\(0x[0-9A-F]+u\))\)\) >> 1",
                           r"video_lines_between(\2, \1)", statement)
        kind = None
        put = re.match(r"(\*?\w+) = VIDEO_CELL\(", statement)
        if put:
            kind = variables.get(put[1])
        elif "video_lines_between(" in statement:
            kind = "line"
        statement = constants(kind, statement)
        statement = re.sub(r"\blist_start \+ 0x([0-9A-F]+)u",
                           lambda found: f"VIDEO_SPRITE_LIST(list_start, {int(found[1], 16) // 0x1FF0}u)", statement)
        if function == "build_sprite_list":
            statement = statement.replace("switch ((sprite_flags >> 5) & 6u)",
                                          "switch (sprite_flags & (VIDEO_SPRITE_FLIP_X | VIDEO_SPRITE_FLIP_Y))")
            for old, new in (("0x0u", "0u"), ("0x2u", "VIDEO_SPRITE_FLIP_X"), ("0x4u", "VIDEO_SPRITE_FLIP_Y"),
                             ("0x6u", "VIDEO_SPRITE_FLIP_X | VIDEO_SPRITE_FLIP_Y")):
                if statement == f"case {old}:" and len(indent) == 4:
                    statement = f"case {new}:"
            statement = statement.replace("sprite_flags &= 0xF0u;", "sprite_flags &= VIDEO_SPRITE_PART_FLAGS;")
        for pattern, replacement in MARKS.get(function, ()):
            statement = re.sub(pattern, replacement, statement)
        if function in BITMAP:
            statement = re.sub(r"\bmem_(read|write)(8|16|32)\(", r"video_bitmap_\1\2(", statement)
        if function.startswith("get_bitmap_address"):
            statement = statement.replace("0x300000u", "VIDEO_BITMAP_8BPP(0u, 0u)")
        out.append(indent + statement)
    return "\n".join(blocks(function, whole(function, out)))


# build_sprite_list's kinds of entry: the case labels of each, as the jump table of the original has them
KINDS = (((0x0, 0x37), "DRAWN"), ((0x3, 0x4), "UNZOOMED"),
         ((0x7, 0x8, 0x9, 0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10, 0x13, 0x14), "CLIP CLIP_INSIDE"),
         ((0x17, 0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F, 0x20), "ORIGIN"), ((0x23, 0x24), "SIZED"),
         ((0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30), "PARTS"), ((0x33, 0x34), "PARTS_UNZOOMED"))
# set_screen_mode's chip bits worked out of the two bits of the screen's mode
MODE_BLOCK = (
    "control_bits = (uint16_t)(mode & 1u);", "video_sprites_wide((uint8_t)control_bits);",
    "video_mode_clear(VIDEO_MODE_FLIP | VIDEO_MODE_WIDE);", "mode &= 2u;",
    "mode = (uint16_t)(((uint32_t)mode << 8) | (mode >> 8));",
    "control_bits = (uint16_t)(((uint32_t)control_bits << 15) | (control_bits >> 1) | mode);",
    "mode = (uint16_t)(mode * 3u);", "video_sprites_flip(((uint32_t)mode << 7) | (mode >> 9));",
    "video_mode_set(control_bits);")
MODE_CALLS = (
    "video_sprites_wide((mode & VIDEO_SCREEN_WIDE) != 0u);", "video_mode_clear(VIDEO_MODE_FLIP | VIDEO_MODE_WIDE);",
    "video_sprites_flip((mode & VIDEO_SCREEN_FLIPPED) != 0u ? VIDEO_SPRITES_FLIPPED : 0u);",
    "video_mode_set(((mode & VIDEO_SCREEN_WIDE) != 0u ? VIDEO_MODE_WIDE : 0u)"
    " | ((mode & VIDEO_SCREEN_FLIPPED) != 0u ? VIDEO_MODE_FLIP : 0u));",)
# a digit's character worked out inside the low byte of a text cell
DIGITS = {
    "draw_hex_digits": ((
        "attribute = (uint16_t)((attribute & ~0xFFu) | (uint8_t)value);",
        "attribute = (uint16_t)(attribute & ~0xF0u);", "if ((uint8_t)attribute >= 0xAu)",
        "attribute = (uint16_t)((attribute & ~0xFFu) | (uint8_t)(attribute + 7u));",
        "attribute = (uint16_t)((attribute & ~0xFFu) | (uint8_t)(attribute + 0x30u));"), "VIDEO_TEXT_HEX_DIGIT"),
    "draw_bcd_digits": ((
        "attribute = (uint16_t)((attribute & ~0xFFu) | (uint8_t)value);",
        "attribute = (uint16_t)(attribute & ~0xF0u);",
        "attribute = (uint16_t)((attribute & ~0xFFu) | (uint8_t)(attribute + 1u));"), "VIDEO_TEXT_DIGIT"),
}


def find_block(function, lines, block):
    """Where the statements 'block' are in 'lines', one after the other."""
    stripped = [line.strip() for line in lines]
    for start in range(len(lines) - len(block) + 1):
        if tuple(stripped[start:start + len(block)]) == tuple(block):
            return start
    raise SystemExit(f"video_place_rules: {function}: no block from: {block[0]}")


def tabs(line):
    return line[:len(line) - len(line.lstrip("\t"))]


def without_local(lines, name):
    """The declarations without 'name'."""
    out = []
    for line in lines:
        found = re.fullmatch(r"(\t(?:u?int\d+_t|bool) )(.*);", line)
        if found:
            kept = [each for each in found[2].split(", ") if not re.match(rf"{name}\b", each)]
            if not kept:
                continue
            line = f"{found[1]}{', '.join(kept)};"
        out.append(line)
    return out


def blocks(function, lines):
    """The rules on several statements: copies of the data's words, the sprite list's kinds, the screen's mode and
    the digits."""
    if function in DIGITS:
        block, digit = DIGITS[function]
        start = find_block(function, lines, block)
        used.add(function)
        lines[start:start + len(block)] = [
            f"{tabs(lines[start])}attribute = VIDEO_TEXT_CHARACTER(attribute, {digit}(value & 0xFu));"]
    if function == "set_screen_mode":
        start = find_block(function, lines, MODE_BLOCK)
        used.add(function)
        tab = tabs(lines[start])
        lines[start:start + len(MODE_BLOCK)] = [tab + line for line in MODE_CALLS]
        lines = without_local(lines, "control_bits")
    if function == "vram_script_words":
        block = ("video_tile_word(*p_dest, VRAM_SCRIPT_CELLS(script)[0]);", "video_cell_right(p_dest);", "count--;",
                 "script += 2u;", "} while (count != 0u);")
        start = find_block(function, lines, ("do", "{") + block)
        used.add(function)
        tab = tabs(lines[start])
        lines[start:start + 7] = [f"{tab}video_cells_from(p_dest, VRAM_SCRIPT_CELLS(script), count);",
                                  f"{tab}script += count * 2u;", f"{tab}count = 0u;"]
    if function == "copy_palettes_with_pen_0":
        block = ["pens_1 = PALETTE_PENS_1_15(source)->pens_1_2;", "source += 4u;", "video_colour_next(&dest);",
                 "video_colours_put(dest, (uint16_t)pens_1, (uint16_t)(pens_1 >> 16));"]
        for number, name in enumerate(("3_4", "5_6", "7_8", "9_10", "11_12", "13_14")):
            pens = f"pens_{3 + 2 * number}"
            block += [f"{pens} = PALETTE_PENS_1_15(source - 0x{4 * number + 4:X}u)->pens_{name};", "source += 4u;",
                      "video_colour_step(&dest, 2u);",
                      f"video_colours_put(dest, (uint16_t){pens}, (uint16_t)({pens} >> 16));"]
        block += ["pen_15 = PALETTE_PENS_1_15(source - 0x1Cu)->pen_15;", "source += 2u;",
                  "video_colour_step(&dest, 2u);", "video_colour_put(dest, pen_15);"]
        start = find_block(function, lines, block)
        used.add(function)
        tab = tabs(lines[start])
        lines[start:start + len(block)] = [
            f"{tab}video_colour_next(&dest);",
            f"{tab}video_colour_pairs_from(&dest, &PALETTE_PENS_1_15(source)->pens_1_2, 7u);",
            f"{tab}video_colour_put(dest, PALETTE_PENS_1_15(source)->pen_15);", f"{tab}source += 0x1Eu;"]
        for name in ("pen_15", "pens_1", "pens_3", "pens_5", "pens_7", "pens_9", "pens_11", "pens_13"):
            lines = without_local(lines, name)
    if function == "build_sprite_list":
        start = find_block(function, lines, ("flags_word = sprite_flags;",
                                             "flags_word = (uint16_t)((flags_word << 6) | (flags_word >> 10));",
                                             "switch (flags_word & 0x34u)"))
        lines[start:start + 3] = [f"{tabs(lines[start])}switch (sprite_flags & VIDEO_SPRITE_KIND)"]
        for labels, kind in KINDS:
            block = [f"case 0x{label:X}u:" for label in labels]
            first = find_block(function, lines, block)
            lines[first:first + len(block)] = [f"{tabs(lines[first])}case VIDEO_SPRITE_{each}:" for each in kind.split()]
        lines = without_local(lines, "flags_word")
        used.add(function)
    return lines


def whole(function, lines):
    """The two functions that set a video memory or its registers up whole."""
    if function == "clear_text_layer":
        start = lines.index("{") + 1
        used.add("clear_text")
        return lines[:start] + ["\tvideo_text_clear();", "\t*p_value = 0u;", "\t*p_count = 0u;",
                                "\t*p_dest = VIDEO_TEXT_CELL(0, 28);"] + lines[lines.index("}", start):]
    if function == "init_video_registers":
        first = next(index for index, line in enumerate(lines) if line.startswith("\tdefaults_cursor = "))
        last = next(index for index, line in enumerate(lines) if "->bitmap_control);" in line)
        used.add("registers")
        lines = lines[:first] + ["\tvideo_registers_default((const struct video_registers_table *)video_register_defaults_data);"] + lines[last + 1:]
        return [line for line in lines if not re.match(r"\tuint(16|32)_t ", line)]
    if function == "clear_page_0_and_scroll":
        first = next(index for index, line in enumerate(lines) if "dest = VIDEO_" in line)
        if not lines[first + 2].startswith("\tclear_blocks("):
            raise SystemExit("video_place_rules: clear_page_0_and_scroll: another shape")
        used.add("clear_page")
        return lines[:first] + ["\tvideo_pages_fill(0x0u, 0x1u, 0u);"] + lines[first + 3:]
    return lines


def check():
    """Stops where a kind of step or a whole function's rule took nothing."""
    missing = [name for name in ("set_screen_mode", "vram_script_words", "copy_palettes_with_pen_0", "build_sprite_list", "draw_hex_digits",
                              "draw_bcd_digits", "text", "cell", "line", "colour", "setting", "word", "clear_text", "registers", "clear_page", "palette_row")
               if name not in used]
    if missing:
        raise SystemExit("video_place_rules: took nothing: " + ", ".join(missing))
