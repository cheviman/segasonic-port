"""
Name:        fold_rules.py
Description: what is left of the original's jumps as copies in the C: a tail repeated in every branch that jumped to
             it, routines that differ by a constant, and the player's states calling their own dispatcher
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Run over the written C (video_layer_rules.clean_ram). Every copy is compared line by line before it is folded, and
the number of copies is given: anything else stops the decompile.
"""
import re


def die(text):
    raise SystemExit("fold_rules: " + text)


# ---- the written C ----

def function(source, name):
    """(start, end, head line, body lines) of a function, its comment left out."""
    found = re.search(rf"(?ms)^[a-z][\w ]*?[ *]{name}\([^\n;]*\)\n\{{\n(.*?)^\}}\n?", source)
    if not found:
        die(f"not in the C: {name}")
    head = source[found.start():source.index("\n", found.start())]
    return found.start(), found.end(), head, found[1].rstrip("\n").split("\n")


def put(source, name, lines):
    start, end, head, _ = function(source, name)
    return source[:start] + head + "\n{\n" + "\n".join(tidy(lines)) + "\n}\n" + source[end:]


def before(source, name, text):
    """'text' (a whole function) over the function 'name' and its comment."""
    start = function(source, name)[0]
    comment = re.search(r"(?s)/\*(?:(?!\*/).)*\*/\n\Z", source[:start])
    if comment:
        start = comment.start()
    return source[:start] + text + "\n" + source[start:]


def tidy(lines):
    """The lines without the declarations of the variables nothing names any more."""
    declaration = re.compile(r"\t((?:const )?(?:struct \w+|u?int\d+_t|bool|video_sprite_place))( \*| )(.*);")
    out = []
    for index, line in enumerate(lines):
        found = declaration.fullmatch(line)
        if not found or "[" in found[3]:
            out.append(line)
            continue
        others = "\n".join(lines[:index] + lines[index + 1:])
        kept = [part for part in re.split(r", (?=\*?\w+(?: = |$))", found[3])
                if re.search(rf"\b{part.lstrip('*').split(' = ')[0]}\b", others)]
        if kept:
            out.append(f"\t{found[1]}{found[2]}{', '.join(kept)};")
    return out


def indent(line):
    return len(line) - len(line.lstrip("\t"))


def blocks(lines, first, last):
    """[(start, end)] of the runs from a line 'first' to the next line 'last(stripped)' at the same depth."""
    out, index = [], 0
    while index < len(lines):
        if first(lines, index):
            depth = indent(lines[index])
            end = index
            while not (indent(lines[end]) == depth and last(lines[end].strip())):
                end += 1
                if end == len(lines) or lines[end] and indent(lines[end]) < depth:
                    die(f"a block without its end: {lines[index].strip()}")
            out.append((index, end))
            index = end
        index += 1
    return out


def dedent(lines, start, end):
    depth = indent(lines[start])
    return [line[depth:] for line in lines[start:end + 1]]


def replace(lines, spans, calls):
    """'lines' with each span (start, end) as the lines calls(start) gives, at its depth."""
    out, at = [], 0
    for start, end in spans:
        out += lines[at:start] + ["\t" * indent(lines[start]) + call for call in calls(start)]
        at = end + 1
    return out + lines[at:]


def extract(lines, first, last, count, call, what):
    """(lines with the 'count' identical blocks as 'call', the block's lines at depth 0)."""
    spans = blocks(lines, first, last)
    copies = [dedent(lines, start, end) for start, end in spans]
    if len(copies) != count or any(copy != copies[0] for copy in copies):
        die(f"{what}: {len(copies)} copies, {sum(copy == copies[0] for copy in copies) if copies else 0} alike")
    return replace(lines, spans, lambda _: [call]), copies[0]


def starts(text):
    return lambda lines, index: lines[index].strip() == text


def body_of(block):
    return ["\t" + line for line in block]


# ---- the camera: every branch of move_camera_along_path ends the same way ----

def camera(source):
    name = "move_camera_along_path"
    lines, block = extract(function(source, name)[3], starts("current_position = game->scroll_position;"),
                           lambda line: line == "return current_position;", 10,
                           "return move_camera_by_limits(speed);", name)
    source = put(source, name, lines)
    return before(source, name, "\n".join(
        [f"/* The end of {name}: scroll_position + speed past the section end also stops the scroll, then",
         "   the camera moves the ways camera_limits_reached leaves. Hands back that position. */",
         "static uint16_t move_camera_by_limits(uint32_t speed)", "{", "\tuint32_t current_position = 0;", ""]
        + body_of(block) + ["}", ""]))


# ---- a frame of the system mode, the end of every branch of the start check ----

FRAME_PARAMETERS = [("uint16_t", "credits"), ("uint32_t", "blink_bit"), ("uint32_t", "credits_needed"), ("uint16_t", "cursor"),
                    ("uint32_t", "text_position"), ("uint32_t", "count"), ("uint32_t", "message_text"),
                    ("uint32_t *", "p_scale"), ("uint32_t *", "p_cursor"), ("uint32_t *", "p_height")]


def frame(source):
    names = ("game_frame", "run_frame_check_p2_start", "run_frame_start_game")
    counts = (4, 2, 1)
    cleared = "*p_cursor = string_cursor;"
    renames = [("(uint16_t)*p_cursor", "cursor"), ("(uint16_t)pressed", "credits"), ("released", "blink_bit"),
               ("input_cursor", "credits_needed"), ("trackball_cursor", "text_position"),
               ("trackball_port", "message_text")]
    template = None
    for name, count in zip(names, counts):
        lines = function(source, name)[3]
        spans = blocks(lines, starts("switch (game->system_mode)"), lambda line: line.startswith(("draw_queued_strings(", "draw_queued_strings_results(")))
        # a switch of the system mode that does not run on to the strings would not end where one is looked for
        if len(spans) != count:
            die(f"{name}: {len(spans)} frames, not {count}")
        calls = {}
        for start, end in spans:
            block = dedent(lines, start, end)
            first = start == spans[0][0] and name == "game_frame"
            if name == "run_frame_start_game":
                block.remove(cleared)
            for old, new in renames if name == "game_frame" else renames[:1]:
                block = [re.sub(rf"(?<![\w]){re.escape(old)}(?![\w])", new, line) for line in block]
            if template is None:
                template = block
            if block != template:
                die(f"{name}: a frame differs: {[line for line in block if line not in template]}")
            if name == "game_frame":
                values = {"credits": "(uint16_t)pressed", "blink_bit": "released", "credits_needed": "input_cursor",
                          "cursor": "(uint16_t)*p_cursor", "text_position": "trackball_cursor" if first else "text_position",
                          "message_text": "trackball_port" if first else "message_text"}
            else:
                values = {"cursor": "cursor" if name == "run_frame_start_game" else "(uint16_t)*p_cursor"}
            # (the ones the frame names: which are left depends on the results the C still has)
            used = [(kind, word) for kind, word in FRAME_PARAMETERS
                    if re.search(rf"(?<![\w]){word}(?![\w])", "\n".join(block))]
            call = f"run_system_mode_frame({', '.join(values.get(word, word) for _, word in used)});"
            calls[start] = ["*p_cursor = 0u;", call] if name == "run_frame_start_game" else [call]
        lines = replace(lines, spans, lambda start: calls[start])
        if name == "run_frame_start_game":
            lines.remove("\tuint32_t string_cursor = 0;")
        source = put(source, name, lines)
    parameters = ", ".join(f"{kind}{'' if kind.endswith('*') else ' '}{word}" for kind, word in used)
    head = f"static void run_system_mode_frame({parameters})"
    return before(source, names[0], "\n".join(
        ["/* The frame once the start check is done: the system mode's handler, run_objects, build_sprite_list and",
         "   draw_queued_strings. */", head, "{", "\tvideo_sprite_place sprite_entry = {0};", ""]
        + body_of(template) + ["}", ""]))


# ---- the chasers' leader: its move and its catch-up speed ----

def group_leader(source):
    name = "group_leader_move_step"
    lines = function(source, name)[3]
    spans = blocks(lines, starts("game->chaser_speed = speed;"), lambda line: line == "}")
    copies = [dedent(lines, start, end) for start, end in spans]
    if len(copies) != 5 or any(copy != copies[0] for copy in copies) or spans[-1][1] != len(lines) - 1:
        die(f"{name}: {len(copies)} moves")
    # a copy followed by "return;" inside the branches is a jump to the one at the end: a break reaches it
    for start, end in reversed(spans[:-1]):
        if lines[end + 1].strip() != "return;":
            die(f"{name}: a move that goes on")
        after = end + 2
        while lines[after].strip() == "}":
            after += 1
        falls = lines[after].strip() == "break;"
        lines[start:end + 2] = [] if falls else ["\t" * (indent(lines[start]) - 1) + "break;"]
    text = "\n".join(lines)
    # (braces a lone statement is left with)
    text = re.sub(r"\n(\t+)\{\n(\t+speed = [^\n]*;)\n\1\}(?=\n)", r"\n\2", text)
    text = re.sub(r"\n(\t+)\{\n(\t+speed = [^\n]*;)\n\t+break;\n\1\}(?=\n)", r"\n\1{\n\2\n\1\tbreak;\n\1}", text)
    lines = text.split("\n")

    # (the last line of a copy is one tab deeper, under its if)
    spans = []
    for index, line in enumerate(lines):
        if line.strip() == "compute_camera_ground_speed(0u);":
            end = index + 3
            if lines[end - 1].strip() != "if ((int16_t)speed <= current_object->group_leader_move.base_speed)":
                die(f"{name}: a catch-up without its limit")
            spans.append((index, end))
    catch = [dedent(lines, start, end) for start, end in spans]
    if len(catch) != 6 or any(copy != catch[0] for copy in catch):
        die(f"{name}: {len(catch)} catch-ups")
    lines = replace(lines, spans, lambda _: ["speed = group_leader_catch_up_speed();"])

    def switch(body, index):
        return body[index].strip() == "switch (current_object->direction)" and body[index + 3].strip() == "case 2:"

    lines, by_screen = extract(lines, switch, lambda line: line == "}", 2,
                               "speed = group_leader_speed_by_screen();", name)
    source = put(source, name, lines)
    source = before(source, name, "\n".join(
        ["/* The camera's ground speed by catch_up_factor, at least base_speed. */",
         "static uint16_t group_leader_catch_up_speed(void)", "{", "\tuint16_t speed = 0;", ""]
        + body_of(catch[0]) + ["\treturn speed;", "}", ""]))
    return before(source, name, "\n".join(
        ["/* The speed by the side of screen_threshold the leader is on: base_speed, or past it the catch-up. */",
         "static uint16_t group_leader_speed_by_screen(void)", "{", "\tuint16_t speed = 0;", ""]
        + body_of(by_screen) + ["\treturn speed;", "}", ""]))


# ---- routines that differ by a constant ----

def merge(source, first, second, shared, parameters, comment):
    """'first' and 'second' as calls of 'shared': parameters are (type, name, value in first, value in second)."""
    bodies = []
    for name, side in ((first, 2), (second, 3)):
        lines = function(source, name)[3]
        for parameter in parameters:
            text = "\n".join(lines)
            if len(re.findall(rf"(?<![\w]){parameter[side]}(?![\w])", text)) != 1:
                die(f"{name}: not one {parameter[side]}")
            lines = re.sub(rf"(?<![\w]){parameter[side]}(?![\w])", parameter[1], text).split("\n")
        bodies.append(lines)
    if bodies[0] != bodies[1]:
        die(f"{first} and {second} differ by more")
    for name, side in ((first, 2), (second, 3)):
        source = put(source, name, [f"\t{shared}({', '.join(parameter[side] for parameter in parameters)});"])
    arguments = ", ".join(f"{kind}{'' if kind.endswith('*') else ' '}{name}" for kind, name, _, _ in parameters)
    return before(source, first, "\n".join([comment, f"static void {shared}({arguments})", "{"] + bodies[0] + ["}", ""]))


def credits(source):
    for first, second, frames in (("design", "voice_actor", ("0x97E8u", "0x97F0u")),
                                  ("program", "sound", ("0x97C0u", "0x97E0u"))):
        source = merge(source, f"ending_credits_{first}_scroll", f"ending_credits_{second}_scroll",
                       f"ending_credits_{first}_or_{second}_scroll",
                       [("uint32_t", "title_frame", *frames),
                        ("const void *", "parts", f"credits_{first}_parts_data", f"credits_{second}_parts_data")],
                       f"/* The credits of the {first} and {second.replace('_', ' ')} sections: their title's frame and parts. */")
    return source


def same(source, name, twin):
    """'name', whose body is 'twin''s, as a call of it."""
    start, end, head, lines = function(source, name)
    if lines != function(source, twin)[3]:
        die(f"{name} is not {twin}")
    passed = [argument.split()[-1].lstrip("*") for argument in head[head.index("(") + 1:-1].split(", ")]
    return put(source, name, [f"\t{twin}({', '.join(passed)});"])


# ---- the player's states: the dispatcher loops ----

# the routines that reach player_dispatch_state from inside it
STATES = """player_hurt_fly player_hurt_set_animation player_hurt_knockback player_state_stage_b_sequence
player_state_knocked_off player_state_trapped player_state_carried_off player_state_stunned
player_state_stuck_on_object player_state_entering_stage player_state_pulled player_state_floor_8_sequence
player_in_zone_steer player_state_in_zone player_state_stage_exit player_state_intro_turn player_state_stage_scene
player_state_held player_state_climbing player_animate_skidding player_animate player_move_check_edge player_move
player_state_hurt player_state_scene_thrown""".split()
ENTRY = "player_update"
ASK = "player_dispatch_state_again"


def dispatch(out_dir, header):
    paths = [path for path in sorted(out_dir.rglob("*.c"))
             if path.relative_to(out_dir).parts[0] != "sound" and path.name != "table.c"]
    pattern = rf"\b({'|'.join(STATES + ['player_dispatch_state'])})\("
    asked, dispatcher = 0, None
    for path in paths:
        source = path.read_text(encoding="ascii")
        names = re.findall(r"(?m)^[a-z][\w ]*?[ *](\w+)\([^\n;]*\)\n\{", source)
        changed = False
        for name in names:
            lines = function(source, name)[3]
            calls = [(index, found) for index, line in enumerate(lines) for found in re.findall(pattern, line)]
            if not calls:
                continue
            if name == ENTRY:
                if [found for _, found in calls] != ["player_dispatch_state"]:
                    die(f"{ENTRY} calls more than the dispatcher")
                continue
            if name == "player_dispatch_state":
                continue
            if name not in STATES:
                die(f"{name} calls into the states")
            for index, found in calls:
                # the call has to be the routine's last act, or asking later would not be the same
                rest = [line.strip() for line in lines[index + 1:] if line.strip() not in ("{", "}")]
                if rest and rest[0] != "return;":
                    if (name, found) != ("player_in_zone_steer", "player_animate"):
                        die(f"{name}: goes on after {found}")
                if found == "player_dispatch_state":
                    lines[index] = lines[index].replace("player_dispatch_state(", ASK + "(")
                    asked, changed = asked + 1, True
            if name == "player_in_zone_steer":
                # it goes on after player_animate: none of these states is dispatched by it
                values = set(re.findall(r"(?:next_state|current_player->state) = (\w+);", "\n".join(lines)))
                if values - {"0"} != {"0u", "1u", "0x13u", "0x14u", "0x22u", "next_state"}:
                    die(f"{name}: states {sorted(values)}")
            source = put(source, name, lines)
        if "player_dispatch_state" in names:
            dispatcher = path
        if changed or dispatcher == path:
            path.write_text(source, encoding="ascii")
    source = dispatcher.read_text(encoding="ascii")
    start, end, head, lines = function(source, "player_dispatch_state")
    run = head.replace("void player_dispatch_state(", "static void player_run_state(")
    source = source[:start] + "\n".join(
        [head, "{", "\tfor (;;)", "\t{", "\t\tstate_again.asked = false;", "\t\tplayer_run_state(depth, cursor);",
         "\t\tif (!state_again.asked)", "\t\t\treturn;", "\t\tdepth = state_again.depth;",
         "\t\tcursor = state_again.cursor;", "\t}", "}", ""]) + source[end:]
    comment = re.search(r"(?s)/\*(?:(?!\*/).)*\*/\n(?=void player_dispatch_state\()", source)
    helpers = "\n".join(
        ["/* Set by player_dispatch_state_again, read by player_dispatch_state's loop. */", "static struct", "{",
         "\tbool asked;", "\tuint16_t depth;", "\tuint32_t cursor;", "} state_again;", "",
         "/* A state that hands the player on to another one asks for it as its last act: player_dispatch_state",
         "   runs it once the state has returned, so the stack does not grow. */",
         f"void {ASK}(uint16_t depth, uint32_t cursor)", "{", "\tstate_again.asked = true;",
         "\tstate_again.depth = depth;", "\tstate_again.cursor = cursor;", "}", "",
         "/* One state of the player's: player_move for the moving ones, its own routine for each other. */",
         run, "{"] + lines + ["}", "", ""])
    at = comment.start() if comment else source.index(head)
    dispatcher.write_text(source[:at] + helpers + source[at:], encoding="ascii")
    header, found = re.subn(r"(?m)^(void player_dispatch_state\(.*\);\n)",
                            lambda f: f[1] + f"void {ASK}(uint16_t depth, uint32_t cursor);\n", header)
    if found != 1 or not asked:
        die("game.h or no state asking")
    return header


def apply(out_dir):
    def rewrite(relative, *steps):
        path = out_dir / relative
        source = path.read_text(encoding="ascii")
        for step in steps:
            source = step(source)
        path.write_text(source, encoding="ascii")

    rewrite("stage/camera.c", camera)
    rewrite("system/main.c", frame)
    rewrite("engine/objects.c", group_leader)
    rewrite("scenes/ending.c", credits)
    rewrite("video/bitmap.c", lambda source: same(source, "set_bitmap_clip_2", "set_bitmap_clip"),
            lambda source: same(source, "set_bitmap_window_2", "set_bitmap_window"))
    header = (out_dir / "game.h").read_text(encoding="ascii")
    (out_dir / "game.h").write_text(dispatch(out_dir, header), encoding="ascii")
