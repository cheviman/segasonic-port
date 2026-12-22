"""
Name:        video_draw_rules.py
Description: SegaSonic's writes into the video memories (sprite list, palette, tile maps, line tables, text cells)
             printed as the video layer's calls (runtime/include/video/layer.h)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

video_layer_rules.py hands each function here after its own rules. The rules go by the variable a write is through
(sprite_entry) or by the list of the functions that write one memory. A memory the rules take that is still written
by its address in a function of theirs stops the decompile, and so does a list's function that takes nothing.
"""
import re

import video_place_rules

# ---- places: the layer's handles instead of the board's addresses ----
# coins.c's functions stay as they are (coins and credits are out of the work)
COINS = frozenset(("draw_attract_credits", "blink_start_prompt", "erase_start_prompt", "update_coins"))
# (the RAM tests walk the board's memories by their addresses, and the unused picture unpacker scratches in them)
RAM_TESTS = frozenset(("test_palette_ram", "test_palette_ram_verify_first_half", "test_palette_ram_fill_second_half",
                       "test_palette_ram_verify_second_half", "test_video_ram", "test_video_ram_verify",
                       "test_sprite_ram", "test_sprite_ram_verify", "test_work_ram", "test_work_ram_verify",
                       "test_sound_ram", "test_sound_ram_verify", "test_memory"))

# ---- copies and writes: by function ----
# function -> (the call of a 16-bit store, the call of a 32-bit store)
TEXT = ("video_text_word", "video_text_words")
TILE = ("video_tile_word", "video_tile_words")
LINE = ("video_line_value", "video_line_values")
COLOUR = ("video_colour_put", "video_colours_put")
STORES = {name: TEXT for name in (
    "draw_fraction", "print_text_here", "erase_text_here", "print_text_lines", "erase_text_lines",
    "formatted_text_single", "formatted_text_double", "formatted_text_triple", "erase_formatted_text_single",
    "erase_formatted_text_double", "erase_formatted_text_triple", "draw_hex_digits", "draw_bcd_digits",
    "draw_blinking_test_cursor")}
STORES.update({name: TILE for name in (
    "run_vram_script", "vram_script_fill", "vram_script_count_up", "vram_script_count_down", "vram_script_bytes",
    "vram_script_words", "vram_script_words_to_dictionary", "vram_script_fill_down", "vram_script_fill_up",
    "vram_script_fill_down_wide", "vram_script_repeat", "erase_vram_script", "erase_vram_script_fill",
    "erase_vram_script_bytes", "erase_vram_script_words", "erase_vram_script_fill_down",
    "erase_vram_script_fill_up", "erase_vram_script_fill_down_wide", "erase_vram_script_repeat",
    "set_nbg3_page_5_flags", "game_mode_stage_select")})
STORES.update({name: LINE for name in ("title_sky_wave", "init_nbg2_layer", "ending_eggman_fly_away")})
STORES.update({"copy_palettes_with_pen_0": COLOUR})

# the pointers of those functions that are no place of the video memory
OTHER_POINTERS = ("dictionary_cursor", "cleared_stages_ADDRESS")

# the functions whose moves are into the video's memories
COPIES = frozenset(("copy_palette_block", "repeat_palette_block", "run_vblank_copies", "load_stage_palette",
                    "load_text_font", "init_sprite_hardware"))

SPRITE_FIELDS = ("flags", "source_width", "height", "width", "y", "x", "pixels", "palette")
# a clip command's words as the sprite chip reads them: the rectangle drawn in, then the one left alone
CLIP_FIELDS = ("control_top", "bottom", "left", "right", "outside_top", "outside_bottom", "outside_left",
               "outside_right")

# constants of the chips' words the C wrote itself: (function, the C, the same by its name in layer.h)
NAMED = (
    ("init_sprite_hardware", r"sprite_list_end_command = 0xFFFFu;", "sprite_list_end_command = VIDEO_SPRITE_END;"),
    ("init_sprite_hardware", r"(video_sprite_list_end\(.+), 0xFFFFu\);", r"\1, VIDEO_SPRITE_END);"),
    ("build_sprite_list", r"sprite_flags &= 0x2FFFu;", "sprite_flags &= VIDEO_SPRITE_PLAIN_FLAGS;"),
    ("draw_queued_strings", r"sprite\.flags = 0xAu;", "sprite.flags = VIDEO_SPRITE_STRING_FLAGS;"),
    ("set_nbg3_page_5_flags", r"\| 0x2000u\)", "| VIDEO_TILE_MARK)"),
    ("draw_blinking_test_cursor", r"0x200u \| TEST_CURSOR", "VIDEO_TEXT_COLOUR(1u) | TEST_CURSOR"),
)

used = set()


def split_long(value):
    """The two halves of a 32-bit store's value, "(low | ((uint32_t)high << 16u))"."""
    found = re.fullmatch(r"\((.+?) \| \(\(uint32_t\)(.+) << 16u\)\)", value)
    if found is None:
        raise SystemExit(f"video_draw_rules: no two words: {value}")
    return found[1], found[2]


def sprite_entries(function, lines):
    """The stores through sprite_entry: a sprite's fields by name, a command's words, an origin, the list's end."""
    out, fields, words, index, position, declared = [], [], [], 0, 0, set()
    command = False
    while index < len(lines):
        line = lines[index]
        statement = line.lstrip("\t")
        indent = line[:len(line) - len(statement)]
        found = re.fullmatch(r"mem_write(16|32)\(sprite_entry, (.+)\);", statement)
        if not found:
            if position and re.fullmatch(r"sprite_entry\b.*", statement):
                raise SystemExit(f"video_draw_rules: {function}: a sprite entry is left half written: {statement}")
            out.append(line)
            index += 1
            continue
        width, value = int(found[1]), found[2]
        advance = None
        if index + 1 < len(lines):
            step = re.fullmatch(r"sprite_entry \+= (0x[0-9A-F]+|\d+)u;", lines[index + 1].lstrip("\t"))
            advance = int(step[1], 0) if step else None
        used.add("sprite")
        if advance is None:
            if position or width != 16:
                raise SystemExit(f"video_draw_rules: {function}: a store with no step: {statement}")
            out.append(f"{indent}video_sprite_list_end(sprite_entry, {value});")
            index += 1
            continue
        index += 2
        if position == 0 and value == "(sprite_entry >> 4) - 0x7FFFu":
            following = re.fullmatch(r"mem_write32\(sprite_entry, (.+)\);", lines[index].lstrip("\t"))
            if not following or lines[index + 1].lstrip("\t") != "sprite_entry += 0xEu;":
                raise SystemExit(f"video_draw_rules: {function}: an origin of another shape")
            y, x = split_long(following[1])
            out.append(f"{indent}video_sprite_add_origin(&sprite_entry, {x}, {y});")
            index += 2
            continue
        if position == 0:
            command = width == 32 and "rotate_by" not in value
        if command:
            for half in split_long(value):
                out.append(f"{indent}clip.{CLIP_FIELDS[position]} = {half};")
                position += 1
            declared.add("command")
        else:
            halves = split_long(value) if width == 32 else (value,)
            for half in halves:
                name = SPRITE_FIELDS[position]
                if name == "source_width":
                    rotated = re.fullmatch(r"rotate_by\((\w+), scale_shift, 16\)", half)
                    out.append(f"{indent}sprite.source_width = {rotated[1] if rotated else half};")
                    out.append(f"{indent}sprite.source_height = source_height;")
                    declared.add("source_height")
                elif name == "width":
                    joined = re.fullmatch(r"(shift_by\(.+\)) \| width_bits", half)
                    out.append(f"{indent}sprite.width = {f'(uint16_t){joined[1]}' if joined else half};")
                    out.append(f"{indent}sprite.bank = {'width_bits' if joined else 'frame_bank'};")
                    if not joined:
                        declared.add("frame_bank")
                else:
                    out.append(f"{indent}sprite.{name} = {half};")
                position += 1
            declared.add("sprite")
        if position == 8:
            out.append(f"{indent}video_sprite_{'add_clip' if command else 'add'}(&sprite_entry, "
                       f"&{'clip' if command else 'sprite'});")
            position = 0
    if position:
        raise SystemExit(f"video_draw_rules: {function}: a sprite entry is left half written")
    return out, declared


def sprite_values(function, lines):
    """The statements that packed a frame's words: the source's height and the frame's bank apart."""
    out = []
    for line in lines:
        statement = line.lstrip("\t")
        indent = line[:len(line) - len(statement)]
        if re.fullmatch(r"(\w+) = \(uint16_t\)\(\(uint32_t\)\1 << 6\);", statement):
            continue
        if re.fullmatch(r"(\w+) = rotate_by\(\1, shift, 16\);", statement):
            continue
        found = re.fullmatch(r"(\w+) = \(uint16_t\)\(\(\1 & ~0xFFu\) \| \(uint8_t\)height\);", statement)
        if found:
            out.append(f"{indent}source_height = (uint8_t)height;")
            continue
        found = re.fullmatch(r"(\w+) = \(uint16_t\)\((.+) \| (SPRITE_FRAME_RECORD\([^()]*\)->bank_bits)\);",
                             statement)
        if found:
            out.append(f"{indent}frame_bank = {found[3]};")
            if found[2] != found[1]:
                value = found[2] if found[2].startswith("current_object->") else f"(uint16_t){found[2]}"
                out.append(f"{indent}{found[1]} = {value};")
            continue
        out.append(line)
    return out


def declare(lines, declared):
    """The declarations of what the sprite rules name, after the function's own."""
    wanted = []
    if "sprite" in declared:
        wanted.append("\tstruct video_sprite sprite = {0};")
    if "command" in declared:
        wanted.append("\tstruct video_sprite_clip clip = {0};")
    halves = [name for name in ("source_height", "frame_bank") if name in declared]
    if halves:
        wanted.append("\tuint16_t " + ", ".join(f"{name} = 0" for name in halves) + ";")
    start = lines.index("{") + 1
    while start < len(lines) and lines[start].startswith("\t") and re.match(
            r"\t(const |struct |u?int\d+_t |bool )", lines[start]):
        start += 1
    return lines[:start] + wanted + lines[start:]


def places(function, statement):
    """The constants of the video memories as the layer's places."""
    if function in COINS or function in RAM_TESTS:
        return statement
    statement = re.sub(r"\bPALETTE_RAM \+ 0x([0-9A-F]+)u",
                       lambda found: f"VIDEO_COLOUR(0x{int(found[1], 16) // 2:X}u)", statement)
    if function in ("load_palette_list", "copy_blocks") or "load_palette" in function:
        statement = statement.replace("dest = 0x600000u;", "dest = VIDEO_COLOUR(0u);")
    statement = re.sub(r"\b0x310000u \| ((?:\w+\[[\w>-]+\])|(?:\w+->\w+)|(?:PLACED_TEXT\([^()]*\)->position)|\w+)",
                       r"VIDEO_TEXT_PLACE(\1)", statement)
    statement = re.sub(r"\b0x300000u \+ (VRAM_SCRIPT_\w+\([^()]*\)->cell) \* 2u", r"VIDEO_CELL(\1)", statement)
    statement = re.sub(r"\bVIDEO_RAM \+ 0x([0-9A-F]+)u",
                       lambda found: f"VIDEO_CELL(0x{int(found[1], 16) // 2:X}u)", statement)
    return statement


def move(function, statement):
    """A move into the video's memories."""
    found = re.fullmatch(r"move_string\(([^,]+), (\w+), (.+), \2, 2u, 0u, 0u, 0u, (&\w+), (&\w+)\);", statement)
    if found:
        source, count, dest, dest_end, source_end = found.groups()
        dest = dest.replace("0x400000u", "VIDEO_SPRITE_LISTS")
        used.add(("copy", function))
        # (what each function copies into: the sprite lists' head, the text's characters, else the palette)
        into = {"init_sprite_hardware": "sprites", "load_text_font": "cells"}.get(function, "colours")
        return f"video_program_{into}({source}, {dest}, {count}, {dest_end}, {source_end});"
    found = re.fullmatch(r"move_halfwords\((.+)\);", statement)
    if found:
        used.add(("copy", function))
        return f"video_colours_copy({found[1]});"
    return statement


def rewrite(function, text):
    """The C of 'function' with the layer's calls."""
    lines = text.split("\n")
    declared = set()
    if any(re.search(r"\bmem_write\d+\(sprite_entry,", line) for line in lines):
        lines = sprite_values(function, lines)
        lines, declared = sprite_entries(function, lines)
    out = []
    for line in lines:
        statement = line.lstrip("\t")
        indent = line[:len(line) - len(statement)]
        if not indent:
            out.append(line)
            continue
        statement = places(function, statement)
        if function == "clear_page_0_and_scroll":
            statement = statement.replace("dest = 0x300000u;", "dest = VIDEO_CELL(0u);")
        if function not in RAM_TESTS:
            # (a fill of words of the video memory at a place)
            statement = re.sub(r"\bset_halfwords\((?=VIDEO_CELL\()", "video_words_fill(", statement)
        if function == "vram_script_clear_pages":
            statement = statement.replace("set_halfwords(*p_dest, ", "video_words_fill(*p_dest, ")
        if function == "init_sprite_hardware":
            statement = statement.replace("control_cursor = SPRITE_CONTROL + 0x6u;",
                                          "control_cursor = VIDEO_SPRITE_SETTINGS;")
            statement = re.sub(r"^mem_write16\(control_cursor, ", "video_sprite_setting(control_cursor, ", statement)
            statement = re.sub(r"^mem_write16\((list_start(?: \+ 0x[0-9A-F]+u)?), ", r"video_sprite_list_end(\1, ",
                               statement)
        if function in COPIES:
            statement = move(function, statement)
        if function in STORES:
            narrow, wide = STORES[function]
            found = re.match(r"mem_write(16|32)\(", statement)
            if found and not any(statement.startswith(f"mem_write{found[1]}({name},") for name in OTHER_POINTERS):
                call = narrow if found[1] == "16" else wide
                statement = call + statement[found.end() - 1:]
                used.add(("store", function))
            if STORES[function] is LINE:
                statement = re.sub(r"\bmem_read32\(row_offset\)", "video_line_values_at(row_offset)", statement)
            if function == "set_nbg3_page_5_flags":
                statement = statement.replace("mem_read16(dest)", "video_tile_word_at(dest)")
        out.append(indent + statement)
    for number, (only, pattern, replacement) in enumerate(NAMED):
        if only == function:
            for index, line in enumerate(out):
                out[index], found = re.subn(pattern, replacement, line)
                if found:
                    used.add(("named", number))
    if declared:
        out = declare(out, declared)
    return video_place_rules.rewrite(function, "\n".join(out))


def check():
    """Stops where a function of the lists took nothing."""
    video_place_rules.check()
    missing = [name for name in STORES if ("store", name) not in used]
    missing += [name for name in COPIES if ("copy", name) not in used]
    missing += [NAMED[number][1] for number in range(len(NAMED)) if ("named", number) not in used]
    if "sprite" not in used:
        missing.append("sprite_entry")
    if missing:
        raise SystemExit("video_draw_rules: took nothing: " + ", ".join(sorted(missing)))
