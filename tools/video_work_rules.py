"""
Name:        video_work_rules.py
Description: the work memory the bitmap drawing keeps by address, as what it is: the colour cache by its slots,
             fill_quad's corners as a local array instead of the stack, draw_circle_polygon's points by index
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

video_layer_rules.py runs it after video_checks.py, which only lets the board's accesses go: what is taken out here
is work memory, each statement replaced by its own line below, and a function of another shape stops the decompile.
"""
import re

used = set()

# read_picture_colour: the slots are 3 bytes each (next, previous, colour); (old statements, new statements)
CACHE = (
    (("newest_slot = mem_read8(colour_cache + newest_slot * 3u);",
      "mem_write8(colour_cache + 2u + newest_slot * 3u, picked_colour);"),
     ("newest_slot = slots[newest_slot].next;", "slots[newest_slot].colour = picked_colour;")),
    (("slot_offset = slot * 3u;",
      "previous_slot = mem_read8(colour_cache + 1u + slot_offset);",
      "next_slot = mem_read8(colour_cache + slot_offset);",
      "mem_write8(colour_cache + previous_slot * 3u, next_slot);",
      "mem_write8(colour_cache + 1u + next_slot * 3u, previous_slot);",
      "newest_offset = newest_slot * 3u;",
      "oldest_slot = mem_read8(colour_cache + newest_offset);",
      "mem_write8(colour_cache + 1u + oldest_slot * 3u, slot);",
      "mem_write8(colour_cache + slot_offset, oldest_slot);",
      "mem_write8(colour_cache + newest_offset, slot);",
      "mem_write8(colour_cache + 1u + slot_offset, newest_slot);"),
     ("previous_slot = slots[slot].previous;", "next_slot = slots[slot].next;",
      "slots[previous_slot].next = next_slot;", "slots[next_slot].previous = previous_slot;",
      "oldest_slot = slots[newest_slot].next;", "slots[oldest_slot].previous = slot;",
      "slots[slot].next = oldest_slot;", "slots[newest_slot].next = slot;",
      "slots[slot].previous = newest_slot;")),
    (("picked_colour = mem_read8(colour_cache + 2u + slot * 3u);",),
     ("picked_colour = slots[slot].colour;",)),
)

# fill_quad: the eight pushes leave the corners in order at the stack's top, and every way out pops them
CORNERS = ("left_x", "top_y", "second_x", "second_y", "third_x", "third_y", "bottom_x", "bottom_y")
POP = "stack_pointer = stack_pointer + 0x10u;"
QUAD = (
    (tuple(line for name in reversed(CORNERS)
           for line in ("stack_pointer = stack_pointer - 2u;", f"mem_write16(stack_pointer, {name});")),
     tuple(f"corners[{index // 2}].{'xy'[index % 2]} = (int16_t){name};" for index, name in enumerate(CORNERS))),
    (("vertex_index = pointer_if_any(bottom_index & 3u);",
      "bottom_vertex = pointer_if_any(stack_pointer + address_of(vertex_index) * 4u);"),
     ("corner = bottom_index & 3u;", "bottom_vertex = &corners[corner];")),
    (("vertex_index = pointer_if_any((uint8_t)(address_of(vertex_index) + 1u));",
      "vertex_index = pointer_to(address_of(vertex_index) & 3u);",
      "triangle_right_x = (int16_t)mem_read16(stack_pointer + address_of(vertex_index) * 4u);",
      "vertex_index = pointer_if_any((uint8_t)(address_of(vertex_index) + 2u));",
      "vertex_index = pointer_if_any(stack_pointer + (address_of(vertex_index) & 3u) * 4u);"),
     ("corner = (corner + 1u) & 3u;", "triangle_right_x = corners[corner].x;",
      "corner = (corner + 2u) & 3u;", "left_vertex = &corners[corner];")),
    (("triangle_left_x = vertex_index->x;", "triangle_top_y = vertex_index->y;"),
     ("triangle_left_x = left_vertex->x;", "triangle_top_y = left_vertex->y;")),
)

# draw_circle_polygon: the points' halfwords by index (20B500 is index 0); a byte offset is twice an index
CIRCLE_LOCALS = {"point_cursor": "point_at", "mirror_cursor": "mirror_at", "x_cursor": "x_at", "y_cursor": "y_at"}
CIRCLE_STARTS = (
    (r"points = (?:bitmap_draw_buffer_ADDRESS|0x20B500u);", "circle_points = pointer_to(bitmap_draw_buffer_ADDRESS);"),
    (r"point_cursor = (?:bitmap_draw_buffer_ADDRESS|0x20B500u);", "point_at = 0u;"),
    (r"mirror_cursor = 0x20B600u;", "mirror_at = 0x80u;"),
    (r"y_cursor = points;", "y_at = 0u;"),
    (r"x_cursor = y_cursor;", "x_at = y_at;"),
    (r"center_x = \(center_x & ~0xFFFFu\) \| \(uint16_t\)game->bitmap_draw_buffer;",
     "center_x = (center_x & ~0xFFFFu) | circle_points[0];"),
    (r"center_y = \(center_y & ~0xFFFFu\) \| \(uint16_t\)\(game->bitmap_draw_buffer >> 16u\);",
     "center_y = (center_y & ~0xFFFFu) | circle_points[1];"),
)
CURSOR = r"(point_cursor|mirror_cursor|x_cursor|y_cursor)(?: ([-+]) (0x[0-9A-F]+|\d+)u)?"


def tabs(line):
    return line[:len(line) - len(line.lstrip("\t"))]


def replace(function, lines, old, new):
    """The statements 'old', one after the other, as 'new'."""
    # (the emitter writes a number's pointer by either name)
    stripped = [line.strip().replace("pointer_if_any(", "pointer_to(") for line in lines]
    old = tuple(line.replace("pointer_if_any(", "pointer_to(") for line in old)
    for start in range(len(lines) - len(old) + 1):
        if tuple(stripped[start:start + len(old)]) == old:
            tab = tabs(lines[start])
            return lines[:start] + [tab + line for line in new] + lines[start + len(old):]
    raise SystemExit(f"video_work_rules: {function}: no block from: {old[0]}")


def without(lines, names):
    """The declarations without 'names'."""
    out = []
    for line in lines:
        found = re.fullmatch(r"(\t(?:const )?(?:struct \w+|u?int\d+_t) )(.*);", line)
        if found:
            kept = [each for each in found[2].split(", ") if not re.match(rf"\**(?:{'|'.join(names)})\b", each)]
            if not kept:
                continue
            line = f"{found[1]}{', '.join(kept)};"
        out.append(line)
    return out


def declare(lines, declarations):
    """'declarations' after the function's last one."""
    last = max(index for index, line in enumerate(lines)
               if re.fullmatch(r"\t(?:const )?(?:struct \w+|u?int\d+_t|bool) .*;", line))
    return lines[:last + 1] + ["\t" + line for line in declarations] + lines[last + 1:]


def index_of(offset, sign):
    value = int(offset, 0)
    if value % 2:
        raise SystemExit(f"video_work_rules: an odd offset: {offset}")
    return f" {sign} 0x{value // 2:X}u"


def circle(lines):
    out, odd = [], 0
    for line in lines:
        statement = line.strip()
        if line == line.lstrip("\t") or re.match(r"(?:const )?(?:struct \w+|u?int\d+_t) ", statement):
            out.append(line)
            continue
        tab = tabs(line)
        for number, (pattern, new) in enumerate(CIRCLE_STARTS):
            if re.fullmatch(pattern, statement):
                statement = new
                used.add(("circle", number))
        if statement == "mem_write16(point_cursor + 0x7Fu, coordinate);":
            # (the one store at an odd address: the high byte of a halfword and the low byte of the next)
            out += [f"{tab}circle_points[point_at + 0x3Fu] = (uint16_t)((circle_points[point_at + 0x3Fu] & 0xFFu) | ((coordinate & 0xFFu) << 8));",
                    f"{tab}circle_points[point_at + 0x40u] = (uint16_t)((circle_points[point_at + 0x40u] & 0xFF00u) | (coordinate >> 8));"]
            odd += 1
            continue
        found = re.fullmatch(rf"mem_write16\({CURSOR}, coordinate\);", statement)
        if found:
            offset = index_of(found[3], found[2]) if found[2] else ""
            statement = f"circle_points[{CIRCLE_LOCALS[found[1]]}{offset}] = coordinate;"
        statement = re.sub(r"\bmem_read16\((x_cursor|y_cursor)\)",
                           lambda each: f"circle_points[{CIRCLE_LOCALS[each[1]]}]", statement)
        found = re.fullmatch(r"(point_cursor|mirror_cursor|x_cursor|y_cursor) (\+|-)= 2u;", statement)
        if found:
            statement = f"{CIRCLE_LOCALS[found[1]]} {found[2]}= 1u;"
        if re.search(r"\b(mem_\w+|points|point_cursor|mirror_cursor|x_cursor|y_cursor)\b", statement):
            raise SystemExit(f"video_work_rules: draw_circle_polygon: {statement}")
        out.append(tab + statement)
    if odd != 1 or any(("circle", number) not in used for number in range(len(CIRCLE_STARTS))):
        raise SystemExit("video_work_rules: draw_circle_polygon: another shape")
    out = without(out, ("points", *CIRCLE_LOCALS))
    return declare(out, ["uint16_t *circle_points = NULL;", "uint32_t mirror_at = 0, point_at = 0, x_at = 0, y_at = 0;"])


def rewrite(function, text):
    """The C of 'function' with its work memory as what it is."""
    lines = text.split("\n")
    if function == "read_picture_colour":
        for old, new in CACHE:
            lines = replace(function, lines, old, new)
        lines = without(lines, ("slot_offset", "newest_offset"))
        lines = declare(lines, ["struct picture_colour_slot *slots = pointer_if_any(colour_cache);"])
    elif function == "fill_quad":
        for old, new in QUAD:
            lines = replace(function, lines, old, new)
        if sum(line.strip() == POP for line in lines) != 8:
            raise SystemExit("video_work_rules: fill_quad: not eight ways out")
        lines = [line for line in lines if line.strip() != POP]
        if any("stack_pointer" in line for line in lines if line.startswith("\t") and "/*" not in line):
            raise SystemExit("video_work_rules: fill_quad: the stack is still read")
        lines = without(lines, ("vertex_index",))
        lines = declare(lines, ["struct quad_vertex corners[4];", "struct quad_vertex *left_vertex = NULL;",
                                "uint32_t corner = 0;"])
    elif function == "draw_circle_polygon":
        lines = circle(lines)
    else:
        return text
    used.add(function)
    return "\n".join(lines)


def check():
    missing = [name for name in ("read_picture_colour", "fill_quad", "draw_circle_polygon") if name not in used]
    if missing:
        raise SystemExit("video_work_rules: took nothing: " + ", ".join(missing))
