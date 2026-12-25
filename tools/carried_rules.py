"""
Name:        carried_rules.py
Description: the values the frame hands to the game modes and they hand on to the next run of a mode, as variables
             of their own (stage/game_modes.c) instead of parameters of every mode and attract screen
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Run over the written C (video_layer_rules.clean_ram). A mode takes a copy of the ones it uses where it starts and
puts back what it hands on right before it runs a mode again: what each routine reads is what its parameter held.
The drawing scale has been one variable all along (main_loop's, by address): it is carried_scale everywhere.
"""
import re

from sig_rules import FUNC, arguments, name_of, uncast


def die(text):
    raise SystemExit("carried_rules: " + text)


# run_game_mode's parameters, in order: (the variable, its type); None for the scale, which goes by address
CARRIED = [("carried_pressed", "uint16_t"), ("carried_position", "uint32_t"), ("carried_speed", "uint32_t"),
           ("carried_scroll_position", "uint16_t"), ("carried_object", "uint32_t"), ("carried_scale", "uint32_t"),
           ("carried_count", "uint32_t")]
SCALE = 5
MODE, FRAME = "run_game_mode", "run_system_mode_frame"
SAME_ORDER = ("event_12_stage_frame", "attract_demo_1", "attract_demo_2")    # (they take the seven as they are)
SCALE_ONLY = ("attract_warning", "attract_ranking", "attract_title")
FRAMES = ("game_frame", "run_frame_check_p2_start", "run_frame_start_game", FRAME)
MAIN = "stage/game_modes.c"


def assigned(name, text):
    return re.search(rf"&{name}\b|(?<![\w.>]){name}\s*(\+\+|--|(?:<<|>>|[-+|&^*/%])?=(?!=))", text)


def split_params(head):
    inside = head[head.index("(") + 1:head.rindex(")")]
    return [] if inside == "void" else [part.strip() for part in inside.split(",")]


class Function:
    def __init__(self, source, name):
        for match in FUNC.finditer(source):
            if match[2] == name:
                self.start, self.end = match.start(), match.end()
                self.opening = source[match.start():match.start(3)]
                self.params = [] if match[3] == "void" else [part.strip() for part in match[3].split(",")]
                self.body = match[4].rstrip("\n")
                return
        die(f"not in the C: {name}")


def calls_of(body, name):
    """[(start of the name, after "(", at ")", arguments)] in a body, in order."""
    out = []
    for match in re.finditer(rf"(?<![\w]){name}\(", body):
        found, close = arguments(body, match.end())
        out.append((match.start(), match.end(), close, found))
    return out


def apply(out_dir):
    paths = [path for path in sorted(out_dir.rglob("*.c"))
             if path.relative_to(out_dir).parts[0] != "sound" and path.name != "table.c"]
    sources = {path: path.read_text(encoding="ascii") for path in paths}
    where = {}
    for path, source in sources.items():
        for match in FUNC.finditer(source):
            where[match[2]] = path

    def function(name):
        return Function(sources[where[name]], name)

    # which of the seven each mode's parameters get, from run_game_mode's own calls
    mode = function(MODE)
    own = [name_of(parameter) for parameter in mode.params]
    if len(own) != len(CARRIED):
        die(f"{MODE} takes {own}")
    takes = {}    # name: [(which, the initial value)] by parameter
    for name in re.findall(r"(?<![\w])(game_mode_\w+)\(", mode.body):
        calls = calls_of(mode.body, name)
        if len(calls) != 1:
            die(f"{MODE} calls {name} {len(calls)} times")
        passed = []
        for argument in calls[0][3]:
            found = [index for index, word in enumerate(own) if re.search(rf"(?<![\w]){word}\b", argument)]
            if len(found) != 1:
                break
            index = found[0]
            word = own[index]
            if index == SCALE:
                if argument != word:
                    break
                passed.append((SCALE, None))
            else:
                passed.append((index, re.sub(rf"(?<![\w]){word}\b", CARRIED[index][0], argument)))
        if len(passed) == len(calls[0][3]) and passed:
            takes[name] = passed
    for name in SAME_ORDER:
        takes[name] = [(index, None if index == SCALE else CARRIED[index][0]) for index in range(len(CARRIED))]
    takes[MODE] = takes["event_12_stage_frame"]
    for name in SCALE_ONLY:
        takes[name] = [(SCALE, None)]

    def rewrite(name):
        found = function(name)
        body = found.body
        words = [name_of(parameter) for parameter in found.params]
        head_words = dict(zip(words, takes.get(name, ())))
        # the scale: the parameter is the variable's address
        scales = [word for word, (index, _) in head_words.items() if index == SCALE]
        if name in FRAMES:
            scales = [word for word in words if word == "p_scale"]
        for word in scales:
            body = re.sub(rf"(?<![\w.>])\*{word}\b(?!\[)", "carried_scale", body)
            body = re.sub(rf"(?<![\w.>&]){word}\b", "&carried_scale", body)
        # which locals still hold what their variable holds
        kept = {word: index for word, (index, _) in head_words.items()
                if index != SCALE and not assigned(word, body)}
        family = [(at, close, callee, passed) for callee in takes
                  for _, at, close, passed in calls_of(body, callee)]
        tail = True
        for at, close, _, _ in family:
            rest = [line.strip() for line in body[close:].split("\n")[1:] if line.strip() not in ("{", "}")]
            tail = tail and (not rest or rest[0] in ("return;", "break;") or rest[0] == "else")
        frame_stores = []
        for at, close, callee, passed in sorted(family, reverse=True):
            if len(passed) != len(takes[callee]):
                die(f"{name}: {callee} takes {len(takes[callee])}, passes {len(passed)}")
            stores, left = [], []
            for argument, (index, _) in zip(passed, takes[callee]):
                if index == SCALE:
                    if argument != "&carried_scale":
                        die(f"{name}: hands {callee} the scale {argument}")
                    continue
                variable, _ = CARRIED[index]
                word = uncast(argument)
                address = re.fullmatch(r"address_of\((\w+)\)", word)
                word = address[1] if address else word
                # (run_game_mode hands the modes what it was run with: the variables as they are)
                if name != MODE and not (tail and kept.get(word) == index):
                    stores.append(f"{variable} = {argument};")
            if name == FRAME and stores:    # (one copy of them for its three calls, ahead of the steps)
                if frame_stores and stores != frame_stores:
                    die(f"{FRAME}: its calls pass different values")
                frame_stores, stores = stores, []
            line = body.rfind("\n", 0, at) + 1
            depth = body[line:at][:len(body[line:at]) - len(body[line:at].lstrip("\t"))]
            opening = body[line:at]
            if stores and not re.fullmatch(r"\t*(return )?\w+\(", opening):
                die(f"{name}: a call of {callee} that is no statement: {opening}")
            before = "".join(f"{depth}{store}\n" for store in stores)
            previous = body[:line].rstrip("\n").rsplit("\n", 1)[-1].strip()
            if stores and (re.match(r"(else )?if \(|else$|for \(|while \(|case |default:", previous)) \
                    and not previous.startswith(("case ", "default:")):
                after = body.index("\n", close) if "\n" in body[close:] else len(body)
                statement = body[line:after]
                body = (body[:line] + depth[1:] + "{\n" + before + statement[:at - line] + ")"
                        + statement[close - line + 1:] + "\n" + depth[1:] + "}" + body[after:])
                continue
            body = body[:line] + before + body[line:at] + body[close:]
        if frame_stores:
            steps = re.search(r"(?m)^\t+switch \(", body)
            if not steps:
                die(f"{FRAME}: no steps")
            depth = steps[0][:steps[0].index("s")]
            body = (body[:steps.start()] + "".join(f"{depth}{store}\n" for store in frame_stores) + "\n"
                    + body[steps.start():])
        locals_ = []
        for word, (index, value) in zip(words, takes.get(name, ())):
            if index == SCALE or not re.search(rf"(?<![\w.>]){word}\b", body):
                continue
            parameter = found.params[words.index(word)]
            locals_.append(f"\t{parameter} = {value};")
        if name in FRAMES:
            left = [parameter for parameter in found.params if name_of(parameter) != "p_scale"]
        else:
            left = []
        if locals_:
            if not re.match(r"\t(const )?(struct |u?int\d+_t |bool |video_)", body):
                locals_.append("")
            body = "\n".join(locals_) + "\n" + body
        head = found.opening + (", ".join(left) or "void") + ")\n{\n" + body + "\n}"
        path = where[name]
        sources[path] = sources[path][:found.start] + head + sources[path][found.end:]
        return left

    heads = {name: rewrite(name) for name in list(takes) + [frame for frame in FRAMES]}

    # the frame's calls: the scale's argument goes; the one that runs the modes stores what it was given
    def drop(name, position):
        for path, source in sources.items():
            for match in reversed(list(re.finditer(rf"(?<![\w]){name}\(", source))):
                if re.match(r"(static )?[a-z][\w ]*[ *]$", source[source.rfind("\n", 0, match.start()) + 1:match.start()]) \
                        and not source[source.rfind("\n", 0, match.start()) + 1:match.start()].startswith("return"):
                    continue
                found, close = arguments(source, match.end())
                if len(found) <= position or "carried_scale" not in found[position] and "scale" not in found[position]:
                    die(f"{name}: a call without the scale: {found}")
                del found[position]
                source = source[:match.end()] + ", ".join(found) + source[close:]
            sources[path] = source

    for name in FRAMES:
        params = [name_of(parameter) for parameter in split_params(original[name])]
        drop(name, params.index("p_scale"))
    path = where[FRAME]
    source = sources[path]
    source, count = re.subn(r"&scale\b", "&carried_scale", source)
    source = re.sub(r"(?m)^(\t(?:static )?uint32_t .*?)\bscale = 0, |^(\t(?:static )?uint32_t .*?), scale = 0\b",
                    lambda f: f[1] or f[2], source)
    source = re.sub(r"(?m)^\t(?:static )?uint32_t scale = 0;\n", "", source)
    # (the calls that take it by value and give it back name the variable too)
    first, rest = source.split("static void " + FRAME, 1)
    first, named = re.subn(r"(?s)(/\*.*?\*/)|(?<![\w.>&])scale\b",
                           lambda f: f[1] or "carried_scale", first)
    source = first + "static void " + FRAME + rest
    if not count or not named or re.search(r"(?<![\w.>])(u?int\d+_t )carried_scale\b", source):
        die("main_loop's scale is not where it was")
    sources[path] = source

    header = (out_dir / "game.h").read_text(encoding="ascii")
    for name, left in heads.items():
        header, count = re.subn(rf"(?m)^([a-z][\w ]*?[ *]+{name})\([^\n;]*\);$",
                                lambda f: f"{f[1]}({', '.join(left) or 'void'});", header)
        if count != 1 and name != FRAME:
            die(f"game.h: no prototype of {name}")
    declared = "".join(f"extern {kind} {variable};\n" for variable, kind in CARRIED)
    first = re.search(r"(?m)^[a-z][\w ]*?[ *]+\w+\(.*\);$", header)
    header = (header[:first.start()]
              + "/* What a frame hands to the game modes and a mode to the one it runs next (stage/game_modes.c). */\n"
              + declared + "\n" + header[first.start():])
    (out_dir / "game.h").write_text(header, encoding="ascii")
    path = out_dir / MAIN
    source = sources[path]
    start = function(MODE).start
    comment = re.search(r"(?s)/\*(?:(?!\*/).)*\*/\n\Z", source[:start])
    start = comment.start() if comment else start
    definitions = ("/* What the frame hands to the game modes, and each mode to the one it runs in the same frame: the\n"
                   "   inputs and counts of the start check as they stand, and the scale the drawing leaves for the next\n"
                   "   frame. */\n" + "".join(f"{kind} {variable};\n" for variable, kind in CARRIED) + "\n")
    sources[path] = source[:start] + definitions + source[start:]
    for path, source in sources.items():
        path.write_text(source, encoding="ascii")
    print(f"carried: {len(takes)} routines take the frame's values from the variables")


original = {}


def remember(out_dir):
    """The heads of the frame's routines before anything is rewritten."""
    for path in out_dir.rglob("*.c"):
        for match in FUNC.finditer(path.read_text(encoding="ascii")):
            if match[2] in FRAMES:
                original[match[2]] = f"{match[2]}({match[3]})"


# The variables whose value nothing reads: a mode that started from them now starts from 0.
#   carried_pressed: check_hit's box edge is set again by every slope kind (floor_slopes' flags are 0-3),
#       queue_string_record takes y from the record, update_fade's result goes nowhere.
#   carried_scroll_position: update_screen_wipe looks at the low byte of edges_done, which it clears first
#       (its test of 0xFFFF cannot pass).
#   carried_count: only check_stage_clear and game_mode_event_1F read it, as the upper bytes of a count of 3
#       or less, which are 0 when a frame starts.
# carried_speed is here too: a mode's speed starts as 0, the game's own value; what the original's routine
# before it left there (most often the address of the released inputs) is not kept
DEAD = ("carried_pressed", "carried_scroll_position", "carried_count", "carried_speed")
# the modes whose object may be where stage 3's end scripts write: they go on taking the one carried
OBJECT_KEPT = ("game_mode_play_stage", "game_mode_stage_clear", "game_mode_stage_results", "game_mode_event_15")
# the other modes' object starts where the frame's starts: trackball_1_x + 12, which is the stage


def drop_dead(out_dir):
    """The dead variables go: their stores, their declarations, and the frame's parameters that fed only them."""
    paths = [path for path in sorted(out_dir.rglob("*.c"))
             if path.relative_to(out_dir).parts[0] != "sound" and path.name != "table.c"]
    sources = {path: path.read_text(encoding="ascii") for path in paths}
    names = "|".join(DEAD)
    for path, source in sources.items():
        source = re.sub(rf"(?m)^\t+(?:{names}) = [^;\n]*;\n", "", source)
        source = re.sub(rf"(?m)^(?:uint16_t|uint32_t) (?:{names});\n", "", source)
        source = re.sub(rf"pointer_if_any\((?:{names})\)", "NULL", source)
        sources[path] = re.sub(rf"(?<== )(?:\((?:uint16_t|uint32_t)\))?(?:{names})(?=;)", "0u", source)
        left = re.search(rf"(?<![\w])(?:{names})(?![\w])", re.sub(r"(?s)/\*.*?\*/", "", sources[path]))
        if left:
            die(f"{path.name}: {left[0]} is still used")
    header = (out_dir / "game.h").read_text(encoding="ascii")
    header = re.sub(rf"(?m)^extern (?:uint16_t|uint32_t) (?:{names});\n", "", header)
    # a parameter of the frame's routines that nothing uses any more, and its arguments
    dropped = True
    while dropped:
        dropped = False
        for name in FRAMES:
            path = next(path for path, source in sources.items() if any(m[2] == name for m in FUNC.finditer(source)))
            found = Function(sources[path], name)
            for position, parameter in enumerate(found.params):
                word = name_of(parameter)
                if re.search(rf"(?<![\w.>]){word}(?![\w])", found.body):
                    continue
                for other, source in sources.items():
                    for match in reversed(list(re.finditer(rf"(?<![\w]){name}\(", source))):
                        start = source.rfind("\n", 0, match.start()) + 1
                        if re.match(r"(static )?(void|u?int\d+_t) $", source[start:match.start()]):
                            kept = found.params[:position] + found.params[position + 1:]
                            close = source.index(")\n", match.end())
                            close = source.index(")", close)
                            source = source[:match.end()] + (", ".join(kept) or "void") + source[close:]
                        else:
                            arguments_, close = arguments(source, match.end())
                            del arguments_[position]
                            source = source[:match.end()] + ", ".join(arguments_) + source[close:]
                    sources[other] = source
                header = re.sub(rf"(?m)^([a-z][\w ]*?[ *]+{name})\([^\n;]*\);$",
                                lambda f: f"{f[1]}({', '.join(found.params[:position] + found.params[position + 1:]) or 'void'});",
                                header)
                dropped = True
                break
        # a local of theirs that only filled a parameter that went
        for path, source in sources.items():
            for name in FRAMES:
                if any(m[2] == name for m in FUNC.finditer(source)):
                    found = Function(source, name)
                    body = found.body
                    for match in re.finditer(r"(?m)^\t(?:u?int\d+_t) (\w+) = \(u?int\d+_t\)\*p_\w+;\n", body):
                        if len(re.findall(rf"(?<![\w.>]){match[1]}(?![\w])", body)) == 1:
                            body = body.replace(match[0] + "\n", "").replace(match[0], "")
                            dropped = True
                    if body != found.body:
                        source = source.replace(found.body, body, 1)
            sources[path] = source
    (out_dir / "game.h").write_text(header, encoding="ascii")
    for path, source in sources.items():
        path.write_text(source, encoding="ascii")
    print(f"carried: {len(DEAD)} variables nothing reads are gone")


def object_start(out_dir):
    """A mode that is not in OBJECT_KEPT starts its object at game->stage, and the stores only such a start
    read (before event_12_stage_frame) go."""
    for path in sorted(out_dir.rglob("*.c")):
        if path.relative_to(out_dir).parts[0] == "sound" or path.name == "table.c":
            continue
        source = path.read_text(encoding="ascii")
        if "carried_object" not in source:
            continue
        changed = re.sub(r"(?m)^\t+carried_object = [^;\n]*;\n(?=\t+event_12_stage_frame\(\);)", "", source)
        for name in [match[2] for match in FUNC.finditer(changed)]:
            if name in OBJECT_KEPT:
                continue
            body = Function(changed, name).body
            new = body.replace("struct player *object = pointer_if_any(carried_object)", "struct player *object = NULL").replace("pointer_if_any(carried_object)", "(void *)&game->stage")
            new = re.sub(r"(?<== )carried_object(?=;)", "address_of(&game->stage)", new)
            if new != body:
                changed = changed.replace(body, new, 1)
        path.write_text(changed, encoding="ascii")


# the speed stage 9's event 12 frame starts with: the camera takes it, so it is not a start of 0
FRAME_12_SPEED = """/* The speed event 12's frame starts with. The players in play take its low byte; a scroll mode that sets no speed
   of its own moves the camera at the rest. */
#define EVENT_12_FRAME_SPEED 0xF024u

"""


def event_12_speed(out_dir):
    """event_12_stage_frame's speed starts at the constant, for both modes that run it."""
    for path in sorted(out_dir.rglob("*.c")):
        if path.relative_to(out_dir).parts[0] == "sound" or path.name == "table.c":
            continue
        source = path.read_text(encoding="ascii")
        if not any(match[2] == "event_12_stage_frame" for match in FUNC.finditer(source)):
            continue
        body = Function(source, "event_12_stage_frame").body
        start = "uint32_t in_play_count = 0u;"
        if body.count(start) != 1:
            die(f"{path.name}: event_12_stage_frame does not start its speed at 0")
        source = source.replace(body, body.replace(start, "uint32_t in_play_count = EVENT_12_FRAME_SPEED;"), 1)
        head = source.rindex("\n/*", 0, source.index("\nvoid event_12_stage_frame(void)\n{")) + 1
        path.write_text(source[:head] + FRAME_12_SPEED + source[head:], encoding="ascii")
        return
    die("event_12_stage_frame is not there")


def run(out_dir):
    remember(out_dir)
    apply(out_dir)
    drop_dead(out_dir)
    object_start(out_dir)
    event_12_speed(out_dir)
