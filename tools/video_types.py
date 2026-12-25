"""
Name:        video_types.py
Description: the places of the video as types of their own (video/layer.h): a variable or a parameter the game only
             hands to the layer, moves by its steps and passes on is a video_<kind>_place; where a place meets the
             game's numbers (the state keeps it, a register carries it with other things) it is converted by name
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Runs over every function's C at once, after the text rules. A variable takes a kind from the calls it is handed to
and from what it is put from or passed as; one that is also worked with as a number stays a uint32_t, and the calls
get a conversion (video_text_place_of(number), video_text_number(place)).
"""
import collections
import re

import video_checks

# layer call -> {argument's index: (kind, by reference)}
CALLS = {}
for _name, _kind in (("video_text_word", "text"), ("video_text_words", "text"), ("video_tile_word", "cell"),
                     ("video_tile_words", "cell"), ("video_tile_word_at", "cell"), ("video_words_fill", "cell"),
                     ("video_line_value", "line"), ("video_line_long_put", "line"), ("video_line_long_at", "line"),
                     ("video_colour_put", "colour"), ("video_colours_put", "colour"),
                     ("video_sprite_list_end", "sprite"), ("video_sprite_setting", "setting")):
    CALLS[_name] = {0: (_kind, False)}
for _name, _kind in (("video_text_right", "text"), ("video_text_left", "text"), ("video_text_down", "text"),
                     ("video_text_move", "text"), ("video_cell_right", "cell"), ("video_cell_down", "cell"),
                     ("video_cell_up", "cell"), ("video_cell_down_wide", "cell"), ("video_cell_move", "cell"),
                     ("video_cells_from", "cell"), ("video_line_next", "line"), ("video_line_next_long", "line"),
                     ("video_colour_next", "colour"), ("video_colour_step", "colour"),
                     ("video_colour_pairs_from", "colour"), ("video_sprite_add", "sprite"),
                     ("video_sprite_add_clip", "sprite"), ("video_sprite_add_origin", "sprite"),
                     ("video_sprite_setting_next", "setting")):
    CALLS[_name] = {0: (_kind, True)}
for _name, _kind in (("video_program_colours", "colour"), ("video_program_cells", "cell"),
                     ("video_program_sprites", "sprite")):
    CALLS[_name] = {1: (_kind, False), 3: (_kind, True)}
CALLS["video_lines_between"] = {0: ("line", False), 1: ("line", False)}
CALLS["video_sprite_list"] = {0: ("sprite", False)}
CALLS["video_colours_copy"] = {0: ("colour", False)}
# the constants of the places: what the text rules print -> (the layer's function, the kind it gives)
MAKERS = {"VIDEO_TEXT_CELL": ("video_text_cell", "text"), "VIDEO_TEXT_PLACE": ("video_text_named", "text"),
          "VIDEO_CELL_AT": ("video_cell_at", "cell"), "VIDEO_CELL": ("video_cell_numbered", "cell"),
          "VIDEO_FONT_CHARACTERS": ("video_font_characters()", "cell"), "VIDEO_LINE": ("video_line_at", "line"),
          "VIDEO_COLOUR_AT": ("video_colour_of", "colour"), "VIDEO_PALETTE_OFFSET": ("video_colour_named", "colour"),
          "VIDEO_SPRITE_LISTS": ("video_sprite_lists()", "sprite"), "VIDEO_SPRITE_LIST": ("video_sprite_list", "sprite"),
          "VIDEO_SPRITE_SETTINGS": ("video_sprite_settings()", "setting"),
          "VIDEO_BITMAP_8BPP": ("video_bitmap_pixel", None)}
MADE = {name.rstrip("()"): kind for name, kind in MAKERS.values() if kind}
KINDS = ("text", "cell", "line", "colour", "sprite", "setting")
COINS = ("arcade/coins.c",)


def place_type(kind):
    return f"video_{kind}_place"


def split_arguments(text):
    out, depth, current = [], 0, ""
    for character in text:
        depth += character in "([{"
        depth -= character in ")]}"
        if character == "," and not depth:
            out.append(current.strip())
            current = ""
        else:
            current += character
    return out + [current.strip()] if current.strip() else out


def closing(text, start):
    depth = 0
    for index in range(start, len(text)):
        depth += text[index] == "("
        depth -= text[index] == ")"
        if not depth:
            return index
    raise SystemExit(f"video_types: no closing parenthesis: {text}")


def calls_of(statement):
    """[(name, start of the name, start of the arguments, end of them, [(start, end) of each])]."""
    found = []
    for match in re.finditer(r"\b([A-Za-z_]\w*)\(", statement):
        open_at = match.end() - 1
        close = closing(statement, open_at)
        spans, position = [], open_at + 1
        for argument in split_arguments(statement[open_at + 1:close]):
            position = statement.index(argument, position)
            spans.append((position, position + len(argument)))
            position += len(argument)
        found.append((match[1], match.start(), open_at, close, spans))
    return found


def makers(statement):
    """The text rules' constants as the layer's functions."""
    for old in sorted(MAKERS, key=len, reverse=True):
        new, _ = MAKERS[old]
        if new.endswith("()"):
            statement = re.sub(rf"\b{old}\b(?!\()", new, statement)
        else:
            statement = re.sub(rf"\b{old}\(", new + "(", statement)
    return statement


class Function:
    def __init__(self, name, text):
        self.name = name
        self.lines = text.split("\n")
        self.head = next(i for i, line in enumerate(self.lines)
                         if line and not line.startswith(("/", " ", "\t")) and "(" in line)
        head = self.lines[self.head]
        inside = head[head.index("(") + 1:head.rindex(")")]
        self.parameters = []    # (C type, name, is a pointer)
        for each in split_arguments(inside):
            match = re.match(r"(.*?)(\**)(\w+)$", each)
            if each != "void" and match:
                self.parameters.append((match[1].strip(), match[3], bool(match[2])))
        self.variables = {name: (ctype, star) for ctype, name, star in self.parameters}
        for line in self.lines[self.head + 1:]:
            declared = re.match(r"^\t+(?:const )?(struct \w+|u?int\d+_t|bool) (.*);$", line)
            if declared:
                for part in split_arguments(declared[2]):
                    match = re.match(r"(\**)(\w+)", part)
                    if match:
                        self.variables[match[2]] = (declared[1], bool(match[1]))

    def initializers(self):
        """(index, "name = value;") of the declarations' initializers."""
        for index in range(self.head + 1, len(self.lines)):
            declared = re.match(r"^\t+uint32_t (.*);$", self.lines[index])
            if declared:
                for part in split_arguments(declared[1]):
                    match = re.fullmatch(r"\**(\w+) = (.*)", part)
                    if match and match[2] not in ("0", "{0}"):
                        yield index, f"{match[1]} = {match[2]};"

    def uses(self):
        yield from self.initializers()
        yield from self.body()

    def body(self):
        """(index, statement) of the lines that are no declaration, comment or brace."""
        for index in range(self.head + 1, len(self.lines)):
            line = self.lines[index]
            statement = line.strip()
            if not statement or statement in "{}" or statement.startswith(("/*", "case ", "default:")) \
                    or re.match(r"(?:const )?(?:struct \w+|u?int\d+_t|bool) \**\w+.*;$", statement):
                continue
            yield index, statement

    def candidate(self, name):
        ctype, star = self.variables.get(name, (None, None))
        if ctype != "uint32_t" or name.startswith("ignored"):
            return False
        parameter = any(each == name for _, each, _ in self.parameters)
        return not star or parameter


def variable_of(expression, function):
    """The variable an argument is, whole: x, *p_x, &x or p_x (handed on by reference)."""
    match = re.fullmatch(r"([&*]?)(\w+)", expression)
    if match and match[2] in function.variables:
        return match[2]
    return None


class Program:
    def __init__(self, texts):
        self.functions = {}
        for key, text in texts.items():
            name = re.search(r"\b(\w+)\(", next(line for line in text.split("\n") if line
                                                 and not line.startswith(("/", " ", "\t")) and "(" in line))[1]
            self.functions[name] = Function(name, makers(text))
            self.functions[name].key = key
        self.kind = {}    # (function, variable) -> kind

    def numbers(self):
        """The variables also worked with as numbers: a use that is no whole argument, side of a plain assignment
        or returned value."""
        bad = set()
        for function in self.functions.values():
            for _, statement in function.uses():
                allowed = set()
                for name, _, _, _, spans in calls_of(statement):
                    # (what takes numbers, OBJECT(x) among them, uses a variable as one: but for what it writes)
                    layer = name in self.functions or name in CALLS
                    for start, end in spans:
                        match = re.fullmatch(r"([&*]?)(\w+)", statement[start:end])
                        if match and (layer or match[1] == "&"):
                            allowed.add(start + len(match[1]))
                whole = re.fullmatch(r"(\*?)(\w+) = (\*?)(\w+);", statement)
                if whole:
                    allowed.update((whole.start(2), whole.start(4)))
                put = re.match(r"(\*?)(\w+) = (?!\w+ [-+&|<>*/^])", statement)
                if put:
                    allowed.add(put.start(2))
                returned = re.fullmatch(r"(?:return|[\w>\-\.\[\]]+->[\w\.]+ =) (\*?)(\w+);", statement)
                if returned:
                    allowed.add(returned.start(2))
                for match in re.finditer(r"(?<![\w>.])([a-z_]\w*)\b(?!\()", statement):
                    if match[1] in function.variables and match.start() not in allowed:
                        bad.add((function.name, match[1]))
        return bad

    def infer(self):
        direct, edges = collections.defaultdict(set), collections.defaultdict(set)
        for function in self.functions.values():
            for _, statement in function.uses():
                for name, _, _, _, spans in calls_of(statement):
                    callee = self.functions.get(name)
                    for number, (start, end) in enumerate(spans):
                        variable = variable_of(statement[start:end], function)
                        if variable is None:
                            continue
                        if number in CALLS.get(name, {}):
                            direct[function.name, variable].add(CALLS[name][number][0])
                        elif callee and number < len(callee.parameters):
                            one, other = (function.name, variable), (name, callee.parameters[number][1])
                            edges[one].add(other)
                            edges[other].add(one)
                put = re.match(r"\*?(\w+) = (.*);$", statement)
                if put and put[1] in function.variables:
                    made = re.match(r"(video_\w+)\(", put[2])
                    if made and made[1] in MADE and closing(put[2], len(made[1])) == len(put[2]) - 1:
                        direct[function.name, put[1]].add(MADE[made[1]])
                    other = re.fullmatch(r"\*?(\w+)", put[2])
                    if other and other[1] in function.variables:
                        one, two = (function.name, put[1]), (function.name, other[1])
                        edges[one].add(two)
                        edges[two].add(one)
        bad = self.numbers()
        bad |= {(f.name, v) for f in self.functions.values() for v in f.variables if not f.candidate(v)}
        bad |= {node for node, found in direct.items() if len(found) > 1}
        # a variable's own calls say its kind; one without them takes its neighbours', and keeps the number if
        # they are two (a register the generic functions hand on)
        while True:
            own = {node: next(iter(found)) for node, found in direct.items() if node not in bad}
            kinds = {node: {kind} for node, kind in own.items()}
            work = list(kinds)
            while work:
                node = work.pop()
                for other in edges[node]:
                    if other not in bad and other not in own and not kinds[node] <= kinds.get(other, set()):
                        kinds.setdefault(other, set()).update(kinds[node])
                        work.append(other)
            mixed = {node for node, found in kinds.items() if len(found) > 1}
            if not mixed:
                break
            bad |= mixed
        self.kind = {node: next(iter(found)) for node, found in kinds.items()}

    # ---- writing it ----
    def of(self, function, expression):
        """The kind of an expression that is a place already, or None."""
        match = re.fullmatch(r"(\*?)(\w+)", expression)
        if match and match[2] in function.variables:
            return self.kind.get((function.name, match[2]))
        made = re.match(r"(video_\w+)\(", expression)
        if made and made[1] in MADE and closing(expression, len(made[1])) == len(expression) - 1:
            return MADE[made[1]]
        return None

    def as_place(self, function, expression, kind):
        have = self.of(function, expression)
        if have == kind:
            return expression
        if have:
            expression = f"video_{have}_number({expression})"
        return f"video_{kind}_place_of({expression})"

    def as_number(self, function, expression):
        have = self.of(function, expression)
        return f"video_{have}_number({expression})" if have else expression

    def statement(self, function, statement):
        """(the statement with its conversions, [(temporary's declaration, what is written back)])."""
        edits, around, temporaries = [], [], 0
        for name, start, open_at, close, spans in calls_of(statement):
            callee = self.functions.get(name)
            taken = dict(CALLS.get(name, {}))
            if callee:
                taken = {number: (self.kind.get((name, each)), star)
                         for number, (_, each, star) in enumerate(callee.parameters)}
            else:    # (a runtime call that writes a number through &x: a place takes it through one)
                for number, (first, last) in enumerate(spans):
                    argument = statement[first:last]
                    if number not in taken and re.fullmatch(r"&\w+", argument) \
                            and self.kind.get((function.name, argument[1:])):
                        taken[number] = (None, True)
            if not callee and not taken:
                if re.fullmatch(r"video_\w+_(place_of|number)", name):
                    continue
                for first, last in spans:    # (a place handed to what takes numbers)
                    argument = statement[first:last]
                    if self.of(function, argument):
                        edits.append((first, last, self.as_number(function, argument)))
                continue
            for number, (first, last) in enumerate(spans):
                argument = statement[first:last]
                kind, star = taken.get(number, (None, False))
                if not star:
                    if kind:
                        new = self.as_place(function, argument, kind)
                    else:
                        new = self.as_number(function, argument)
                    if new != argument:
                        edits.append((first, last, new))
                    continue
                by = re.fullmatch(r"(&?)(\w+)", argument)
                if not by or by[2] not in function.variables:
                    if kind:
                        raise SystemExit(f"video_types: {function.name}: {name} takes {argument} by reference")
                    continue
                variable, have = by[2], self.kind.get((function.name, by[2]))
                if have == kind:
                    continue
                value = variable if by[1] else "*" + variable
                # (one name a type: check_types reads a function's names without their blocks)
                temporary = f"{kind}_at" if kind else "place_number"
                temporary += f"_{temporaries}" if temporaries else ""
                if temporary in function.variables:
                    raise SystemExit(f"video_types: {function.name}: a variable is called {temporary}")
                temporaries += 1
                if kind:
                    ignored = variable.startswith("ignored")
                    number_value = f"video_{have}_number({value})" if have else value
                    before = f"{place_type(kind)} {temporary} = " + (
                        "{0}" if ignored else f"video_{kind}_place_of({number_value})") + ";"
                    back = None if ignored else (
                        f"{value} = " + (f"video_{have}_place_of(video_{kind}_number({temporary}))" if have
                                         else f"video_{kind}_number({temporary})") + ";")
                else:    # (a place handed where a number is taken by reference)
                    before = f"uint32_t {temporary} = video_{have}_number({value});"
                    back = f"{value} = video_{have}_place_of({temporary});"
                edits.append((first, last, "&" + temporary))
                around.append((before, back))
        for first, last, new in sorted(edits, reverse=True):
            statement = statement[:first] + new + statement[last:]
        put = re.fullmatch(r"(\*?\w+|[\w>\-\.\[\]]+->[\w\.]+) (=) (.*);", statement)
        if put:
            left, right = put[1], put[3]
            kind = self.of(function, left)
            if kind:
                statement = f"{left} = {self.as_place(function, right, kind)};"
            elif self.of(function, right):
                statement = f"{left} = {self.as_number(function, right)};"
        returned = re.fullmatch(r"return (\*?\w+);", statement)
        if returned and self.of(function, returned[1]):
            statement = f"return {self.as_number(function, returned[1])};"
        elif returned is None and re.match(r"return video_\w+\(", statement):
            inner = statement[len("return "):-1]
            if self.of(function, inner):
                statement = f"return video_{self.of(function, inner)}_number({inner});"
        return statement, around

    def declarations(self, function, line):
        """A declaration line with the places on lines of their own types."""
        found = re.match(r"^(\t+)uint32_t (.*);$", line)
        if not found:
            return [line]
        tab, parts = found[1], split_arguments(found[2])
        numbers, places = [], collections.defaultdict(list)
        for part in parts:
            match = re.fullmatch(r"(\**)(\w+)(?: = (.*))?", part)
            kind = match and self.kind.get((function.name, match[2]))
            if not kind:
                if match and match[3] not in (None, "0", "{0}"):
                    value, around = self.statement(function, f"{match[2]} = {match[3]};")
                    if around:
                        raise SystemExit(f"video_types: {function.name}: a temporary in {part}")
                    part = f"{match[1]}{value[:-1]}"
                numbers.append(part)
            elif match[3] in (None, "0"):
                places[kind].append(match[2] + ("" if match[3] is None else " = {0}"))
            else:
                places[kind].append(f"{match[2]} = {self.as_place(function, match[3], kind)}")
        out = [f"{tab}uint32_t {', '.join(numbers)};"] if numbers else []
        return out + [f"{tab}{place_type(kind)} {', '.join(names)};" for kind, names in sorted(places.items())]

    def head(self, function, head):
        for ctype, name, star in function.parameters:
            kind = self.kind.get((function.name, name))
            if kind:
                head, count = re.subn(rf"\b{ctype} (\**){name}\b", rf"{place_type(kind)} \g<1>{name}", head)
                if count != 1:
                    raise SystemExit(f"video_types: {function.name}: no parameter {name} in its head")
        return head

    def write(self, function):
        out = []
        body = dict(function.body())
        for index, line in enumerate(function.lines):
            if index == function.head:
                out.append(self.head(function, line))
                continue
            if index < function.head:
                out.append(line)
                continue
            if index not in body:
                out += self.declarations(function, line)
                continue
            tab = line[:len(line) - len(line.lstrip("\t"))]
            statement, around = self.statement(function, body[index])
            if around and statement.startswith(("if ", "else if ", "while ", "} while", "switch ", "return ")):
                raise SystemExit(f"video_types: {function.name}: a temporary in {statement}")
            if not around:
                out.append(tab + statement)
                continue
            out.append(tab + "{")
            out += [f"{tab}\t{before}" for before, _ in around]
            out.append(f"{tab}\t{statement}")
            out += [f"{tab}\t{back}" for _, back in around if back]
            out.append(tab + "}")
        return "\n".join(out)


def check_types(texts):
    """Reads the C as written and stops where a place and a number meet without a conversion: no compiler runs here."""
    functions = {}
    for text in texts.values():
        lines = text.split("\n")
        head = next(line for line in lines if line and not line.startswith(("/", " ", "\t")) and "(" in line)
        name = re.search(r"\b(\w+)\(", head)[1]
        types, parameters = {}, []
        for each in split_arguments(head[head.index("(") + 1:head.rindex(")")]):
            match = re.match(r"(.*?)(\**)(\w+)$", each)
            if match and each != "void":
                kind = re.fullmatch(r"video_(\w+)_place", match[1].strip())
                types[match[3]] = (kind and kind[1], len(match[2]))
                parameters.append(types[match[3]])
        for line in lines:
            declared = re.match(r"^\t+video_(\w+)_place (.*);$", line)
            if declared:
                for part in split_arguments(declared[2]):
                    match = re.match(r"(\**)(\w+)", part)
                    types[match[2]] = (declared[1], len(match[1]))
        functions[name] = (lines, types, parameters)

    for name, (lines, types, _) in functions.items():
        def kind_of(expression):
            match = re.fullmatch(r"([&*]?)(\w+)", expression)
            if match and match[2] in types:
                kind, stars = types[match[2]]
                stars += {"&": 1, "*": -1, "": 0}[match[1]]
                return (kind, stars) if kind else None
            made = re.match(r"video_(\w+?)_(?:place_of|of|named|at|cell|numbered|lists|list|settings|characters)\(", expression)
            named = re.match(r"(video_\w+)\(", expression)
            if named and named[1] in MADE and closing(expression, len(named[1])) == len(expression) - 1:
                return MADE[named[1]], 0
            if made and made[1] in KINDS and expression.startswith(f"video_{made[1]}_place_of("):
                return made[1], 0
            return None

        def stop(statement, why):
            raise SystemExit(f"video_types: {name}: {why}: {statement}")

        inside = False
        for line in lines:
            statement = line.strip()
            inside = inside or line == "{"
            if not inside or not statement or statement.startswith(("/*", "case ")):
                continue
            declared = re.match(r"^(?:const )?(struct \w+|u?int\d+_t|bool|video_\w+_place) (.*);$", statement)
            if declared:
                for part in split_arguments(declared[2]):
                    match = re.fullmatch(r"\**(\w+) = (.*)", part)
                    if match and match[2] != "{0}":
                        want = re.fullmatch(r"video_(\w+)_place", declared[1])
                        have = kind_of(match[2])
                        if (want[1] if want else None) != (have[0] if have else None):
                            stop(statement, "initialized with another type")
                continue
            used = set()
            for callee, start, _, close, spans in calls_of(statement):
                taken = CALLS.get(callee)
                for number, (first, last) in enumerate(spans):
                    argument = statement[first:last]
                    have = kind_of(argument)
                    if re.fullmatch(r"[&*]?\w+", argument):
                        used.add(first + len(argument) - len(argument.lstrip("&*")))
                    if callee in functions:
                        kind, stars = functions[callee][2][number]
                        want = (kind, stars) if kind else None
                    elif taken and number in taken:
                        want = (taken[number][0], 1 if taken[number][1] else 0)
                    elif re.fullmatch(r"video_\w+_number", callee):
                        want = (callee[len("video_"):-len("_number")], 0)
                    else:
                        want = None
                    if want != have:
                        stop(statement, f"argument {number} of {callee} is {have}, not {want}")
            put = re.fullmatch(r"(\*?\w+|[\w>\-\.\[\]]+->[\w\.]+) = (.*);", statement)
            returned = re.fullmatch(r"return (.*);", statement)
            if put:
                if kind_of(put[1]) != kind_of(put[2]):
                    stop(statement, "assigned another type")
                used.update((put.start(1) + put[1].startswith("*"),))
                if re.fullmatch(r"\*?\w+", put[2]):
                    used.add(put.start(2) + put[2].startswith("*"))
            if returned and kind_of(returned[1]):
                stop(statement, "returns a place")
            for match in re.finditer(r"(?<![\w>.])([a-z_]\w*)\b(?!\()", statement):
                if types.get(match[1], (None,))[0] and match.start() not in used:
                    stop(statement, f"{match[1]} is a place worked with as a number")


def rewrite(texts, header, wrapped):
    """Rewrites the functions' texts in place; returns (game.h with their prototypes, the counts)."""
    program = Program(texts)
    program.infer()
    counts = collections.Counter()
    for function in program.functions.values():
        texts[function.key] = program.write(function)
        head = function.lines[function.head]
        new = program.head(function, head)
        if new != head and function.name in wrapped:
            raise SystemExit(f"video_types: {function.name} takes a place and is called through a slot")
        if new != head:
            counts["signatures"] += 1
            header, found = re.subn(rf"^[\w \*]+?\b{function.name}\(.*\);$", lambda _: new + ";", header,
                                    flags=re.M)
            if found != 1:
                raise SystemExit(f"video_types: {function.name}: {found} prototypes in game.h")
    for (name, variable), kind in program.kind.items():
        counts[kind] += 1
    check_types(texts)
    whole = "\n".join(texts.values())
    video_checks.declared(set(re.findall(r"\b(video_\w+)\(", whole)))
    counts["to place"] = len(re.findall(r"\bvideo_\w+_place_of\(", whole))
    counts["to number"] = len(re.findall(r"\bvideo_(?:%s)_number\(" % "|".join(KINDS), whole))
    return header, counts
