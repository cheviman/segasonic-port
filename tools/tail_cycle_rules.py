"""
Name:        tail_cycle_rules.py
Description: routines of the original that only jump to each other, written as the loop they are: the two formatted
             text routines (one interpreter of the text's codes each) and draw_line's shallow run at 4 bpp
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Run over the written C (video_layer_rules.clean_ram). Every function it takes out is first matched against the
shape it is rebuilt from, and the codes of each width against each other: anything else stops the decompile.
"""
import re

WIDTHS = ("single", "double", "triple")


def die(text):
    raise SystemExit("tail_cycle_rules: " + text)


def functions(text):
    """{name: match} of the functions of a file, each with the comment over it."""
    found = {}
    for match in re.finditer(r"(?ms)^(?:/\*(?:(?!\*/).)*?\*/\n)?[a-z][\w ]*?[ *](\w+)\([^\n;]*\)\n\{\n.*?^\}\n?", text):
        found[match[1]] = match
    return found


def body(match):
    """The body's statements, stripped, without the blank lines and the declarations."""
    lines = match[0][match[0].index("\n{\n") + 3:match[0].rindex("}")].split("\n")
    return [line.strip() for line in lines
            if line.strip() and not re.match(r"\t(?:const )?(?:struct \w+|u?int\d+_t|bool|video_pixel|video_text_place) .*;", line)]


def expect(name, found, wanted):
    if found != wanted:
        die(f"{name}: not the shape it is rebuilt from: {found}")


# ---- the formatted texts ----

def run_of(prefix, width, text):
    """(the run's lines at the loop's indent, {code: (what, width, None for the run's own)}) of a width's function."""
    name = f"{prefix}_{width}"
    lines = text.split("\n")
    start = lines.index("\tfor (;;)") + 2
    code_at = lines.index("\t\tcode = FORMATTED_TEXT(text)[0];")
    run = [line for line in lines[start:code_at] if not line.strip().startswith("zero = ")]
    if any("return" in line or "break" in line for line in run):
        die(f"{name}: the run leaves the loop")
    expect(name, [line.strip() for line in lines[code_at + 1:code_at + 3]], ["text++;", "switch (code)"])
    table, codes, index = {}, [], code_at + 4
    number = WIDTHS.index(width) + 1
    while lines[index] != "\t\t}":
        case = re.fullmatch(r"\t\tcase 0x([0-9A-F]+)u:", lines[index])
        if case:
            codes.append(int(case[1], 16))
            index += 1
            continue
        action = lines[index].strip()
        if action == "break;":
            target = None
            index += 1
        elif action == "continue;":
            target = ("run", number)
            index += 1
        else:
            call = re.fullmatch(rf"{prefix}_(?:(attribute|position|skip|skip_long)_)?({'|'.join(WIDTHS)})\(.*\);", action)
            if not call or lines[index + 1].strip() != "return;":
                die(f"{name}: a code does {action}")
            target = (call[1] or "run", WIDTHS.index(call[2]) + 1)
            index += 2
        for code in codes:
            if target is not None:
                table[code] = target
        codes = []
    # what follows the switch: the end of the text (the run ends on a 0, so its zero test always holds)
    tail = [line.strip() for line in lines[index + 1:-1] if line.strip() not in ("", "{", "}")]
    if tail not in (["if (zero)", "return;"],
                    ["break;", "if (zero)", "return;", f"{prefix}_single(cell, text, text_position);"]):
        die(f"{name}: after the codes: {tail}")
    return run, table


def codes_of(prefix, tables):
    """[(codes, what, width or None for the current one)] that the three widths share."""
    codes = set(tables[0])
    if any(set(table) != codes for table in tables):
        die(f"{prefix}: the widths know different codes")
    merged = {}
    for code in sorted(codes):
        targets = [table[code] for table in tables]
        if len(set(targets)) == 1:
            target = targets[0]
        elif len({what for what, _ in targets}) == 1 and [width for _, width in targets] == [1, 2, 3]:
            target = (targets[0][0], None)
        else:
            die(f"{prefix}: code {code:X} goes to {targets}")
        merged.setdefault(target, []).append(code)
    return [(found, what, width) for (what, width), found in merged.items()]


def check_stubs(prefix, printing, found):
    carried = "cell, " if not printing else ""
    for number, width in enumerate(WIDTHS):
        name = f"{prefix}_attribute_{width}"
        expect(name, body(found[name]),
               (["cell = VIDEO_TEXT_STYLE(FORMATTED_TEXT(text)[0]);"] if printing else [])
               + ["text++;", f"{prefix}_{width}(cell, text, text_position);"])
        name = f"{prefix}_position_{width}"
        if name in found:
            expect(name, body(found[name]),
                   ["text_position = video_text_named(text->position);", "text = text + 1;",
                    f"{prefix}_attribute_{width}({carried}address_of(text), text_position);"])
        for kind in ("skip", "skip_long"):
            name = f"{prefix}_{kind}_{width}"
            if name in found:
                expect(name, body(found[name]),
                       ["video_text_move(&text_position, text->cells);", "text = text + 1;",
                        f"{prefix}_{width}(cell, address_of(text), text_position);"])


def print_run(runs):
    """The run at any of the three widths: a word a cell of the character's, the cells the width."""
    def wanted(width):
        step = ["\t\t\t\tvideo_text_word(text_position, cell);", "\t\t\t\tcell++;",
                "\t\t\t\tvideo_text_right(&text_position);"] * (width - 1)
        return (["\t\tcell = VIDEO_TEXT_CHARACTER(cell, FORMATTED_TEXT(text)[0]);", "\t\ttext++;",
                 "\t\tif ((uint8_t)cell != 0u)", "\t\t{", "\t\t\tdo", "\t\t\t{"] + step
                + ["\t\t\t\tvideo_text_word(text_position, cell);", "\t\t\t\tnext_char = FORMATTED_TEXT(text)[0];",
                   "\t\t\t\ttext++;", "\t\t\t\tcell = VIDEO_TEXT_CHARACTER(cell, next_char);",
                   "\t\t\t\tvideo_text_right(&text_position);", "\t\t\t} while ((uint8_t)cell != 0u);", "\t\t}"])
    for number, run in enumerate(runs, 1):
        expect(f"formatted_text, the run {number} wide", run, wanted(number))
    lines = wanted(1)
    at = lines.index("\t\t\t\tvideo_text_word(text_position, cell);")
    lines[at:at] = ["\t\t\t\tfor (column = 1u; column < width; column++)", "\t\t\t\t{",
                    "\t\t\t\t\tvideo_text_word(text_position, cell);", "\t\t\t\t\tcell++;",
                    "\t\t\t\t\tvideo_text_right(&text_position);", "\t\t\t\t}"]
    return lines


def erase_run(runs):
    """The run at any of the three widths: each writes its cells its own way, which only moves the place (so the
    next character can be read after the switch on the width)."""
    steps = []
    for number, run in enumerate(runs, 1):
        inner = [line.strip() for line in run]
        head = ["first_char = FORMATTED_TEXT(text)[0];", "text++;", "if (first_char != 0u)", "{", "do", "{"]
        read = ["next_char = FORMATTED_TEXT(text)[0];", "text++;"]
        if inner[:len(head)] != head or inner[-2:] != ["} while (next_char != 0u);", "}"]:
            die(f"erase_formatted_text: the run {number} wide")
        inner = inner[len(head):-2]
        at = inner.index(read[0])
        if inner[at:at + 2] != read or any(not line.startswith("video_text_") for line in inner[:at] + inner[at + 2:]):
            die(f"erase_formatted_text: the run {number} wide")
        steps.append(inner[:at] + inner[at + 2:])
    lines = ["\t\tnext_char = FORMATTED_TEXT(text)[0];", "\t\ttext++;", "\t\twhile (next_char != 0u)", "\t\t{",
             "\t\t\tswitch (width)", "\t\t\t{"]
    for number, step in enumerate(steps, 1):
        lines.append(f"\t\t\tcase {number}u:" if number < 3 else "\t\t\tdefault:")
        lines += ["\t\t\t\t" + line for line in step] + ["\t\t\t\tbreak;"]
    return lines + ["\t\t\t}", "\t\t\tnext_char = FORMATTED_TEXT(text)[0];", "\t\t\ttext++;", "\t\t}"]


def interpreter(prefix, entry_head, comment, codes, run, printing):
    """The function: the codes, then the run at the width, from a position and an attribute on."""
    lines = [comment.rstrip("\n"), entry_head, "{", "\tvideo_text_place text_position = {0};",
             "\tconst struct placed_text *placed = NULL;", "\tconst struct tilemap_skip *skip = NULL;"]
    if any(what == "skip_long" for _, what, _ in codes):
        lines.append("\tconst struct tilemap_long_skip *long_skip = NULL;")
    if printing:
        lines += ["\tuint16_t cell = 0;", "\tuint32_t code = 0, column = 0, width = 1u;", "\tuint8_t next_char = 0;"]
    else:
        lines += ["\tuint32_t code = 0, width = 1u;", "\tuint8_t next_char = 0;"]
    lines += ["", "\ttext_position = video_text_cell(0, 0);"]
    if not printing:
        lines.append("\tcell &= ~0xFFFFu;")
    lines += ["\tcode = 0xFu;    /* (a text starts as after code 0xF: a position, an attribute, a run a cell wide) */",
              "\tfor (;;)", "\t{", "\t\tswitch (code)", "\t\t{"]
    order = {"run": 0, "attribute": 1, "position": 2, "skip": 3, "skip_long": 4}
    for found, what, width in sorted(codes, key=lambda each: (order[each[1]], each[2] or 0)):
        lines += [f"\t\tcase 0x{code:X}u:" for code in found]
        if what == "position":
            lines += ["\t\t\tplaced = rom_pointer(text);", "\t\t\ttext_position = video_text_named(placed->position);",
                      "\t\t\ttext = address_of(placed + 1);"]
        if what in ("skip", "skip_long"):
            variable = "long_skip" if what == "skip_long" else "skip"
            lines += [f"\t\t\t{variable} = rom_pointer(text);",
                      f"\t\t\tvideo_text_move(&text_position, {variable}->cells);",
                      f"\t\t\ttext = address_of({variable} + 1);"]
        if what in ("attribute", "position"):
            if printing:
                lines.append("\t\t\tcell = VIDEO_TEXT_STYLE(FORMATTED_TEXT(text)[0]);")
            lines.append("\t\t\ttext++;")
        if width is not None and what not in ("skip", "skip_long"):
            lines.append(f"\t\t\twidth = {width}u;")
        elif what in ("skip", "skip_long") and width is not None:
            die(f"{prefix}: a skip that changes the width")
        lines.append("\t\t\tbreak;")
    lines += ["\t\tdefault:", "\t\t\treturn;", "\t\t}"] + run
    lines += ["\t\tcode = FORMATTED_TEXT(text)[0];", "\t\ttext++;", "\t}", "}", ""]
    return "\n".join(lines)


def formatted_text(source, prefix, entry, printing):
    """'source' with 'entry' and the functions 'prefix'_* it jumped through as one; the names taken out."""
    found = functions(source)
    names = [name for name in found if name.startswith(prefix + "_")]
    carried = "" if printing else "cell, "
    start = f"{prefix}_position_single({carried}rom_pointer(text), text_position);"
    statements = ["text_position = video_text_cell(0, 0);"] + ([] if printing else ["cell &= ~0xFFFFu;"]) + [start]
    expect(entry, body(found[entry]), statements)
    runs, tables = zip(*(run_of(prefix, width, found[f"{prefix}_{width}"][0].rstrip("\n")) for width in WIDTHS))
    check_stubs(prefix, printing, found)
    known = {f"{prefix}_{kind}{width}" for width in WIDTHS
             for kind in ("", "attribute_", "position_", "skip_", "skip_long_")}
    if set(names) - known:
        die(f"{prefix}: {sorted(set(names) - known)}")
    text = found[entry][0]
    comment = text[:text.index("*/\n") + 3]
    head = text[len(comment):].split("\n")[0]
    new = interpreter(prefix, head, comment, codes_of(prefix, tables),
                      print_run(runs) if printing else erase_run(runs), printing)
    spans = sorted([(found[name].start(), found[name].end(), "") for name in names]
                   + [(found[entry].start(), found[entry].end(), new)])
    out, at = [], 0
    for begin, end, put in spans:
        out += [source[at:begin], put]
        at = end
    out.append(source[at:])
    return re.sub(r"\n{3,}", "\n\n", "".join(out)).rstrip("\n") + "\n", names


# ---- draw_line's shallow run at 4 bpp ----

SHALLOW = ("draw_line_shallow_even_pixel", "draw_line_shallow_odd_pixel", "draw_line_shallow_set_high_nibble")
REST = "fraction, low_nibble_color, high_nibble_color, slope, steps_left, high_nibble_mask, row_step"
SHAPES = {
    "draw_line_shallow_even_pixel": [
        "pixel_byte = (video_bitmap_read8(pixel_address) & high_nibble_mask) | low_nibble_color;",
        "carry = (uint16_t)(fraction + slope) < fraction;", "fraction += slope;", "steps_left--;",
        "if ((steps_left != 0u) & (carry == 0u))",
        f"return draw_line_shallow_set_high_nibble(pixel_byte, pixel_address, {REST});",
        "video_bitmap_write8(pixel_address, pixel_byte);", "if (steps_left == 0u)", "return pixel_address;",
        "pixel_address += row_step;", f"return draw_line_shallow_odd_pixel(pixel_address, {REST});"],
    "draw_line_shallow_odd_pixel": [
        "pixel_byte = video_bitmap_read8(pixel_address);",
        f"return draw_line_shallow_set_high_nibble(pixel_byte, pixel_address, {REST});"],
    "draw_line_shallow_set_high_nibble": [
        "video_bitmap_write8(pixel_address, (pixel_byte & 0xFu) | high_nibble_color);",
        "carry = (uint16_t)(fraction + slope) < fraction;", "fraction += slope;", "steps_left--;",
        "pixel_address++;", "if (((steps_left != 0u) & (carry == 0u)) == 0u)", "{", "pixel_address += row_step;",
        "if (steps_left == 0u)", "return pixel_address;", "}",
        f"return draw_line_shallow_even_pixel(pixel_address, {REST});"],
}
SHALLOW_HEAD = ("video_pixel draw_line_shallow(video_pixel pixel_address, uint16_t fraction, uint8_t low_nibble_color, "
                "uint8_t high_nibble_color, uint16_t slope, uint32_t steps_left, uint8_t high_nibble_mask, "
                "uint32_t row_step, bool odd_first)")
SHALLOW_TEXT = f"""/* draw_line at 4 bpp, more columns than rows: a pixel a step from pixel_address on, the even x in its byte's low
   nibble and the odd x in the high one, then the next byte; a row further where the slope carries out of fraction.
   odd_first starts at a high nibble. Hands back the address when the steps run out. */
{SHALLOW_HEAD}
{{
	uint32_t carry = 0;
	uint8_t pixel_byte = 0;

	if (odd_first)
		pixel_byte = video_bitmap_read8(pixel_address);
	for (;;)
	{{
		if (!odd_first)
		{{
			pixel_byte = (video_bitmap_read8(pixel_address) & high_nibble_mask) | low_nibble_color;
			carry = (uint16_t)(fraction + slope) < fraction;
			fraction += slope;
			steps_left--;
			if (steps_left == 0u || carry != 0u)
			{{
				video_bitmap_write8(pixel_address, pixel_byte);
				if (steps_left == 0u)
					return pixel_address;
				pixel_address += row_step;
				pixel_byte = video_bitmap_read8(pixel_address);
			}}
		}}
		odd_first = false;
		video_bitmap_write8(pixel_address, (pixel_byte & 0xFu) | high_nibble_color);
		carry = (uint16_t)(fraction + slope) < fraction;
		fraction += slope;
		steps_left--;
		pixel_address++;
		if (steps_left == 0u || carry != 0u)
		{{
			pixel_address += row_step;
			if (steps_left == 0u)
				return pixel_address;
		}}
	}}
}}
"""


def shallow_line(source):
    found = functions(source)
    for name in SHALLOW:
        if name not in found:
            die(f"not in the C: {name}")
        expect(name, body(found[name]), SHAPES[name])
    spans = sorted((found[name].start(), found[name].end(), SHALLOW_TEXT if name == SHALLOW[0] else "")
                   for name in SHALLOW)
    out, at = [], 0
    for begin, end, put in spans:
        out += [source[at:begin], put]
        at = end
    out.append(source[at:])
    source = re.sub(r"\n{3,}", "\n\n", "".join(out)).rstrip("\n") + "\n"
    source, calls = re.subn(r"draw_line_shallow_(even|odd)_pixel\(([^;]*)\);",
                            lambda f: f"draw_line_shallow({f[2]}, {'true' if f[1] == 'odd' else 'false'});", source)
    if calls != 2 or re.search(r"draw_line_shallow_\w+\(", source):
        die(f"draw_line_shallow: {calls} calls")
    return source


def apply(out_dir):
    header = (out_dir / "game.h").read_text(encoding="ascii")

    def drop(names):
        nonlocal header
        for name in names:
            header, found = re.subn(rf"(?m)^[a-z][\w ]*?[ *]{name}\(.*\);\n", "", header)
            if found != 1:
                die(f"game.h: no prototype of {name}")

    path = out_dir / "video" / "text.c"
    source = path.read_text(encoding="ascii")
    for prefix, entry, printing in (("formatted_text", "print_formatted_text", True),
                                    ("erase_formatted_text", "erase_formatted_text", False)):
        source, names = formatted_text(source, prefix, entry, printing)
        drop(names)
    path.write_text(source, encoding="ascii")

    path = out_dir / "video" / "bitmap.c"
    path.write_text(shallow_line(path.read_text(encoding="ascii")), encoding="ascii")
    drop(SHALLOW[1:])
    header, found = re.subn(rf"(?m)^video_pixel {SHALLOW[0]}\(.*\);$", lambda _: SHALLOW_HEAD + ";", header)
    if found != 1:
        die(f"game.h: no prototype of {SHALLOW[0]}")
    (out_dir / "game.h").write_text(header, encoding="ascii")
