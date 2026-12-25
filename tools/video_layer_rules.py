"""
Name:        video_layer_rules.py
Description: SegaSonic's writes and reads of the board's registers, printed as the video layer's and the platform's
             calls (runtime/include/video/layer.h, game/platform.h; runtime/src/video_layer.c writes the board)
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

The core hands memory.SOURCE_REWRITE the C of each function before it writes src/. Each rule takes one statement or
read of one register; a register of HANDLED left in the C after the rules stops the decompile, and so does a rule
that would leave a temporary of the C reading what no call gives it.
"""
import atexit
import os
import pickle
import re

import video_checks
import video_draw_rules
import fold_rules
import tail_cycle_rules
import video_bitmap_rules
import video_work_rules

PLANES = ("PLANE_0", "PLANE_1", "PLANE_2", "PLANE_3", "PLANE_TEXT", "PLANE_BITMAP", "OUTSIDE_PLANE_0",
          "OUTSIDE_PLANE_1", "OUTSIDE_PLANE_2", "OUTSIDE_PLANE_3", "OUTSIDE_BITMAP", "WINDOWS_PLANE_0",
          "WINDOWS_PLANE_1", "WINDOWS_PLANE_2", "WINDOWS_PLANE_3", "WINDOWS_BITMAP")
MODES = {9: "FLIP", 10: "TILE_BANK", 11: "BITMAP_8BPP", 12: "PLANE_2_OFF", 13: "PLANE_3_OFF", 14: "ZOOM_Y_APART",
         15: "WIDE"}
EDGES = {"left": "VIDEO_WINDOW_LEFT", "top": "VIDEO_WINDOW_TOP", "right": "VIDEO_WINDOW_RIGHT",
         "bottom": "VIDEO_WINDOW_BOTTOM"}
WINDOWS = {"video_clip_1": "1u", "video_bitmap_clip": "VIDEO_WINDOW_OF_BITMAP"}

# the registers no C may name once the rules have run
HANDLED = ("io_cnt", "video_layer_disable", "video_rowscroll_control", "video_clip_select", "nbg0_page_select",
           "nbg2_page_select", "nbg0_zoom_x", "nbg0_zoom_y", "nbg1_zoom_x", "nbg1_zoom_y", "video_text_control",
           "video_backdrop_control", "video_clip_1_left", "video_clip_1_top", "video_clip_1_right",
           "video_clip_1_bottom", "video_bitmap_clip_left", "video_bitmap_clip_top", "video_bitmap_clip_right",
           "video_bitmap_clip_bottom", "video_bitmap_scroll_x", "video_bitmap_scroll_y", "video_layer_opaque_flags",
           "sprite_list_jump", "sprite_status", "sprite_flip", "sprite_wide_screen", "palette_color_4000",
           "backdrop_color", "palette_color_61D0", "mixer_nbg0", "mixer_nbg3", "mixer_bitmap", "irq_control_5",
           "irq_acknowledge", "timer_0_reload", "timer_1_reload", "io_port_a", "io_port_b", "io_port_e",
           "io_port_f", "io_port_h")

# (function, register) left as they are: the EEPROM's port taken by its address
LEFT = {("eeprom_select", "io_port_f")}

used = set()
called = set()    # the video_* the C calls
faults = []       # what video_checks found taken out that is not the board's
# (to try the rules without a decompile: VIDEO_DUMP=file keeps each function's C as the rules get it)
dumped = {}
if os.environ.get("VIDEO_DUMP"):
    atexit.register(lambda: pickle.dump(dumped, open(os.environ["VIDEO_DUMP"], "wb")))


def constant(text):
    """The number a constant of the C is ("0x2Fu", "~0x400u", "4u"), or None."""
    found = re.fullmatch(r"(~?)(0x[0-9A-F]+|\d+)u", text)
    if found is None:
        return None
    value = int(found[2], 0)
    return ~value if found[1] else value


def flags(value, names, prefix):
    """A constant of flags by their names, or-ed."""
    bits = [bit for bit in range(16) if value >> bit & 1]
    if not bits or any(bit not in names for bit in bits):
        return f"0x{value:X}u"
    return " | ".join(prefix + names[bit] for bit in bits)


def planes(value):
    return flags(value, dict(enumerate(PLANES)), "VIDEO_")


def modes(value):
    return flags(value, MODES, "VIDEO_MODE_")


def planes_statement(width, operator, operand):
    """video_layer_disable written: hidden planes set, hidden ones shown again, or all set."""
    value = constant(operand)
    if operator == "|":
        return f"video_planes_hide({operand if value is None else planes(value)});"
    if operator == "&":
        mask = 0xFF if width == "8" else 0xFFFF
        return f"video_planes_show({planes(~value & mask)});"
    if width == "8":    # (the low byte set whole, the windows of planes 2 and 3 and the bitmap's kept)
        return f"video_planes_show({planes(~value & 0xFF)});\nvideo_planes_hide({planes(value)});"
    return f"video_planes_set_hidden({planes(value)});"


def mode_statement(operator, operand):
    value = constant(operand)
    if operator == "|":
        return f"video_mode_set({operand if value is None else modes(value)});"
    return f"video_mode_clear({modes(~value & 0xFFFF)});"


def bits_of(value, names):
    """A constant of a setting's bits by the names of 'names' [(mask, name)], or None where a bit has none."""
    found, left = [], value
    for mask, name in names:
        if value & mask == mask:
            found.append(name)
            left &= ~mask
    return " | ".join(found) if found and not left else None


def line_effects(value):
    table = value >> 10
    names = [(1 << 0, "VIDEO_LINES_SCROLL(2u)"), (1 << 1, "VIDEO_LINES_SCROLL(3u)"),
             (1 << 2, "VIDEO_LINES_SELECT(2u)"), (1 << 3, "VIDEO_LINES_SELECT(3u)"),
             (1 << 4, "VIDEO_LINES_WINDOW(2u)"), (1 << 5, "VIDEO_LINES_WINDOW(3u)")]
    named = bits_of(value & 0x3FF, names) if value & 0x3FF else ""
    if named is None or not table:
        return None
    return f"VIDEO_LINES_TABLE({table}u)" + (" | " + named if named else "")


def mixing(value):
    if value & ~0x3FF:
        return None
    return f"VIDEO_MIXING(0x{value & 0xF:X}u, {value >> 4 & 0xF}u, {value >> 8 & 3}u)"


def plane_windows(value):
    return bits_of(value, [(1 << 4 * plane + window, f"VIDEO_PLANE_WINDOW({plane}u, {window}u)")
                           for plane in range(4) for window in range(4)]) if value else None


# a call's constant setting word, by its fields: (the call up to the word, the word's naming)
WORDS = (
    (r"video_line_effects\(", line_effects),
    (r"video_plane_windows\(", plane_windows),
    (r"video_plane_pages\(\w+, ", lambda value: "VIDEO_PLANE_PAGES(%s)" % ", ".join(f"{value >> at & 0x7F}u" for at in (0, 8, 16, 24))
     if not value & ~0x7F7F7F7F else None),
    (r"video_text_source\(", lambda value: f"VIDEO_TEXT_SOURCE(0x{value >> 4 & 0x1F:X}u, {value & 7}u)"
     if not value & ~0x1F7 else None),
    (r"video_backdrop_table(?:_set|_clear)?\(", lambda value: f"VIDEO_BACKDROP_BANK({value >> 9}u)"
     if value and not value & ~0x1E00 else None),
    (r"video_plane_mixing\(\w+, ", mixing),
)


def named_words(statement):
    """The calls' setting words by their fields' names (video/layer.h)."""
    for call, name in WORDS:
        def replaced(found, name=name):
            named = name(constant(found[2]))
            return found[0] if named is None else f"{found[1]}{named});"
        statement = re.sub(rf"({call})((?:0x[0-9A-F]+|\d+)u)\);", replaced, statement)
    # (a priority, or a shadow bit, on a word the program's table has)
    statement = re.sub(r"(video_plane_mixing\(\w+, [\w\[\]]+) \| 0xFu\);", r"\1 | VIDEO_MIXING(0xFu, 0u, 0u));", statement)
    return re.sub(r"(video_plane_mixing\(\w+, [\w\[\]]+) \+ 0x200u\);", r"\1 + VIDEO_MIXING(0u, 0u, 2u));", statement)


def write_statement(width, register, value):
    """The call for io_write<width>(register, value), or None for a register the rules do not take."""
    modify = re.fullmatch(rf"io_read{width}\({register}\) ([|&]) (.+)", value)
    operator, operand = (modify[1], modify[2]) if modify else ("=", value)
    if operand.startswith("(") and operand.endswith(")") and constant(operand[1:-1]) is not None:
        operand = operand[1:-1]
    if register == "video_layer_disable":
        return planes_statement(width, operator, operand)
    if register == "video_control":
        return mode_statement(operator, operand) if modify else None
    zoom = re.fullmatch(r"nbg([01])_zoom_([xy])", register)
    if zoom:
        return f"video_plane_zoom_{zoom[2]}({zoom[1]}u, {value});"
    page = re.fullmatch(r"nbg([02])_page_select", register)
    if page:
        return f"video_plane_pages({page[1]}u, {value});"
    window = re.fullmatch(r"(video_clip_1|video_bitmap_clip)_(left|top|right|bottom)", register)
    if window and width == "16":
        return f"video_window_set({WINDOWS[window[1]]}, {EDGES[window[2]]}, {value});"
    if register == "video_bitmap_clip_left" and value == "0u":    # (left and top in one write)
        return ("video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_LEFT, 0u);\n"
                "video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_TOP, 0u);")
    if register == "video_backdrop_control":
        if operator == "|":
            return f"video_backdrop_table_set({operand});"
        if operator == "&":
            return f"video_backdrop_table_clear(0x{~constant(operand) & 0xFFFF:X}u);"
        return f"video_backdrop_table({value});"
    if register in ("mixer_nbg0", "mixer_nbg3", "mixer_bitmap"):
        plane = {"mixer_nbg0": "VIDEO_PLANE_0", "mixer_nbg3": "VIDEO_PLANE_3",
                 "mixer_bitmap": "VIDEO_PLANE_BITMAP"}[register]
        if value == f"io_read16({register}) & ~0xFu":
            return f"video_plane_no_priority({plane});"
        return f"video_plane_mixing({plane}, {value});"
    simple = {"video_rowscroll_control": "video_line_effects", "video_clip_select": "video_plane_windows",
              "video_text_control": "video_text_source", "video_bitmap_scroll_x": "video_scroll_bitmap_x",
              "video_bitmap_scroll_y": "video_scroll_bitmap_y", "video_layer_opaque_flags": "video_planes_opaque",
              "backdrop_color": "video_backdrop_colour", "sprite_list_jump": "video_sprite_list_show",
              "sprite_flip": "video_sprites_flip", "sprite_wide_screen": "video_sprites_wide",
              "irq_acknowledge": "platform_interrupt_acknowledge", "irq_control_5": "platform_interrupt_control"}
    if register in simple and operator == "=":
        return f"{simple[register]}({value});"
    if register == "palette_color_4000":
        return f"video_colour_other(0u, {value});"
    if register.startswith("timer_"):
        return f"platform_timer_reload({register[6]}u, {value});"
    return None


def reads(line):
    """The reads of registers inside a line's expressions."""
    line = re.sub(r"\(io_read(?:16|32)\(video_control\) & 0x200u\)", "video_mode(VIDEO_MODE_FLIP)", line)
    line = line.replace("(int16_t)io_read16(video_control) < 0", "video_mode(VIDEO_MODE_WIDE) != 0u")
    line = re.sub(r"io_read16\((video_clip_1|video_bitmap_clip)_(left|top|right|bottom)\)",
                  lambda found: f"video_window_edge({WINDOWS[found[1]]}, {EDGES[found[2]]})", line)
    line = line.replace("io_read16(palette_color_61D0)", "video_colour_at(0x61D0u)")
    line = line.replace("io_read8(sprite_status)", "video_sprites_status()")
    line = re.sub(r"io_read8\(io_port_([abef])\)",
                  lambda found: f"platform_buttons(PLATFORM_PORT_{found[1].upper()})", line)
    return line


# statements of the video memory's and the mixer's that are no write of one register: (function, the C, the call)
STATEMENTS = (
    ("apply_video_registers", r"move_halfwords\(VIDEO_RAM \+ 0x1FF10u, (\w+), 0x20u\);", r"video_scrolls_send((const struct video_scrolls *)&game->video_registers_latched);"),
    ("vblank_start", r"move_halfwords\(MIXER_REGISTERS \+ 0x30u, (\w+), 0x10u\);", r"video_blending_send((const struct video_blending *)&game->mixer_text_blend);"),
    ("init_mixer", r"move_halfwords_backward\(MIXER_REGISTERS, mixer_defaults_ADDRESS, 0x28u\);",
     r"video_mixing_defaults((const struct video_mixing_table *)mixer_defaults_data);"),
    ("set_stage_layer_mixing", r"mixer_register = mixer_nbg0;", r"plane = VIDEO_PLANE_0;"),
    ("set_stage_layer_mixing", r"mem_write16\(mixer_register, (.+)\);$", r"video_plane_mixing(plane, \1);"),
    ("set_stage_layer_mixing", r"mixer_register \+= 2u;", r"plane <<= 1;"),
    ("set_stage_layer_mixing", r"\bmixer_register = 0\b", r"plane = 0"),
    (None, r"random_offset = \(random_offset \+ mem_read16\(random_offset \+ 0xD80000u\)\)",
     r"random_offset = (random_offset + platform_random(random_offset))"),
    (None, r"mem_read16\(random_offset \+ 0xD80000u\)", r"platform_random(random_offset)"),
    # (power on: the I/O chip's outputs that are the picture's)
    ("init_io_ports", r"io_write8\(io_port_h, 0u\);", "video_tile_bank_external(0u);"),
    ("init_io_ports", r"io_write8\(io_cnt, 0x80u\);", "video_display_reset();"),
)


def fills(line):
    """A clear of tile map pages: set_halfwords over whole pages of the video memory."""
    found = re.search(r"set_halfwords\(VIDEO_RAM(?: \+ 0x([0-9A-F]+)u)?, 0x([0-9A-F]+)u, (\*?\w+)\);", line)
    if found is None:
        return line
    start, count = int(found[1] or "0", 16), int(found[2], 16)
    if start % 0x400 or count % 0x200:
        return line
    return (line[:found.start()] + f"video_pages_fill(0x{start // 0x400:X}u, 0x{count // 0x200:X}u, {found[3]});"
            + line[found.end():])


def rewrite(function, text):
    """The C of 'function' with the layer's calls, checked: nothing but the board's is taken out."""
    dumped[function] = text
    result = apply(function, text)
    try:
        video_checks.removed_statements(function, text, result)
    except SystemExit as fault:
        faults.append(str(fault))
    try:
        result = video_work_rules.rewrite(function, result)    # (work memory, after the check of the board's)
    except SystemExit as fault:
        faults.append(str(fault))
    called.update(re.findall(r"\b(video_\w+)\(", result))
    return result


def apply(function, text):
    """The rules on the C of 'function'."""
    lines = text.split("\n")
    out, dropped, pending = [], set(), {}
    index = 0
    while index < len(lines):
        line = lines[index]
        index += 1
        indent = line[:len(line) - len(line.lstrip("\t"))]
        if not indent:
            out.append(line)
            continue
        statement = line[len(indent):]
        for number, (only, pattern, replacement) in enumerate(STATEMENTS):
            if only in (None, function) and re.search(pattern, statement):
                statement = re.sub(pattern, replacement, statement)
                used.add(number)
        # the I/O chip's outputs: a read into a temporary and the write of it with a bit changed
        read = re.fullmatch(r"(\w+) = io_read8\(io_cnt\);", statement)
        if read and index < len(lines):
            write = re.fullmatch(rf"io_write8\(io_cnt, {read[1]} (\| 2u|& ~2u|\| 4u)\);", lines[index].lstrip("\t"))
            if write:
                calls = {"| 2u": "video_display_on", "& ~2u": "video_display_off", "| 4u": "platform_sound_start"}
                out.append(f"{indent}{calls[write[1]]}();")
                dropped.add(read[1])
                index += 1
                continue
        write = re.fullmatch(r"io_write(8|16|32)\((\w+), (.+)\);", statement)
        if write:
            call = write_statement(write[1], write[2], write[3])
            if call is not None:
                statement = call.replace("\n", "\n" + indent)
        statement = named_words(reads(statement))
        # the bitmap window's right and bottom written through the video registers' address
        statement = statement.replace(
            "mem_write32(video_base + 0x84u, clip_right_bottom);",
            "video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_RIGHT, (uint16_t)clip_right_bottom);\n"
            + indent + "video_window_set(VIDEO_WINDOW_OF_BITMAP, VIDEO_WINDOW_BOTTOM, (uint16_t)(clip_right_bottom >> 16));")
        out.append(fills(indent + statement))
    out = "\n".join(out).split("\n")
    # (the address that window's write was through)
    if any("video_base = video_control;" in line for line in out):
        rest = [line for line in out if line.strip() != "video_base = video_control;"]
        if all(re.match(r"\tuint32_t ", line) for line in rest if line.startswith("\t") and re.search(r"\bvideo_base\b", line)):
            out = rest
            dropped.add("video_base")
    if function == "set_stage_layer_mixing":
        out = [re.sub(r"\bmixer_register\b", "plane", line) if line.startswith("\t") else line for line in out]
    for name in sorted(dropped):
        uses = [line for line in out if line.startswith("\t") and re.search(rf"\b{name}\b", line)]
        declarations = [line for line in uses if re.match(r"\t(uint\d+_t|int\d+_t) ", line)]
        if len(uses) != len(declarations):
            raise SystemExit(f"video_layer_rules: {function}: {name} is read where no call gives it")
        for line in declarations:
            kind, names = re.match(r"\t(\w+) (.*);$", line).groups()
            kept = [each for each in names.split(", ") if not re.match(rf"{name}\b", each)]
            position = out.index(line)
            if kept:
                out[position] = f"\t{kind} {', '.join(kept)};"
            else:
                del out[position]
    for line in out:
        if line.startswith("\t") and not line.lstrip().startswith("/*"):
            left = [name for name in re.findall(r"\b\w+\b", re.sub(r"/\*.*?\*/", "", line)) if name in HANDLED and (function, name) not in LEFT]
            if left:
                raise SystemExit(f"video_layer_rules: {function}: {left[0]} is left: {line.strip()}")
    return video_draw_rules.rewrite(function, "\n".join(out))


def check():
    """Stops where a statement of STATEMENTS took nothing."""
    unused = [pattern for number, (_, pattern, _) in enumerate(STATEMENTS) if number not in used and number != 6]
    if unused:
        raise SystemExit("video_layer_rules: took nothing: " + "; ".join(unused))
    video_draw_rules.check()
    video_checks.declared(called)
    if faults:
        raise SystemExit("\n".join(faults))
    video_work_rules.check()


def clean_ram(out_dir):
    """The bitmap's rules over the written C (video_bitmap_rules.py), then ram.h without the addresses of the
    registers no C names any more."""
    video_bitmap_rules.apply(out_dir)
    tail_cycle_rules.apply(out_dir)
    fold_rules.apply(out_dir)
    code = "\n".join(re.sub(r"/\*.*?\*/", "", path.read_text(encoding="ascii"), flags=re.S)
                     for path in out_dir.rglob("*.c") if "sound" not in path.relative_to(out_dir).parts[:1])
    path = out_dir / "ram.h"
    lines = path.read_text(encoding="ascii").split("\n")
    lines = [line for line in lines
             if not ((found := re.match(r"#define (\w+) 0x[0-9A-F]+u$", line)) and found[1] in HANDLED
                     and not re.search(rf"\b{found[1]}\b", code))]
    path.write_text("\n".join(lines), encoding="ascii")
