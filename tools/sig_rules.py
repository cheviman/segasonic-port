"""
Name:        sig_rules.py
Description: the parameters that only carried a register: one nothing in the routine names, one whose incoming value
             is written over before anything reads it, and one every caller passes the same constant or the same
             global's value
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

Run over the written C (video_layer_rules.clean_ram), until nothing more goes. A removed parameter is a local of the
routine, with the value the callers passed, read at its start: what it did with it stays as it was. A routine called
through the code table, from coins.c or the board's tests, or named by the runtime or the ports keeps its signature.
"""
import collections
import functools
import re
from pathlib import Path

FUNC = re.compile(r"(?ms)^((?:static )?(?:inline )?[a-z][\w ]*?[ *]+)(\w+)\(([^\n;()]*)\)\n\{\n(.*?)^\}")
FROZEN_FILES = ("arcade/coins.c", "arcade/board_memory_tests.c")
ROOT = Path(__file__).resolve().parent.parent


def die(text):
    raise SystemExit("sig_rules: " + text)


@functools.lru_cache(maxsize=None)
def blank(text):
    """The text with its comments as spaces (the same length)."""
    return re.sub(r"(?s)/\*.*?\*/|//[^\n]*", lambda f: re.sub(r"[^\n]", " ", f[0]), text)


def name_of(parameter):
    return re.search(r"(\w+)$", parameter)[1]


def arguments(text, at):
    """The arguments of the call whose "(" ends at 'at', and where its ")" is."""
    depth, parts, last = 1, [], at
    while depth:
        character = text[at]
        if character in "([{":
            depth += 1
        elif character in ")]}":
            depth -= 1
        elif character == "," and depth == 1:
            parts.append(text[last:at].strip())
            last = at + 1
        at += 1
    if text[last:at - 1].strip():
        parts.append(text[last:at - 1].strip())
    return parts, at - 1


def uncast(text):
    return re.sub(r"^\((?:u?int\d+_t)\)", "", text)


def constant(text):
    """"const", "global" or None: what kind of value an argument is that any routine can read for itself."""
    text = uncast(text)
    if re.fullmatch(r"-?(0x[0-9A-Fa-f]+|\d+)u?|NULL|[A-Z][A-Z0-9_]+|FUNCTION_\w+", text):
        return "const"
    if re.fullmatch(r"(address_of\()?\w+_data\)?", text):
        return "const"
    if re.fullmatch(r"game->[\w.]+|current_object|object_cursor|carried_depth|current_(object|player)->[\w.]+", text):
        return "global"
    return None


def written(name, text):
    return re.search(rf"&{name}\b|(?<![\w.>]){name}\s*(\+\+|--|(?:<<|>>|[-+|&^*/%])?=(?!=))", text)


class Program:
    def __init__(self, out_dir, kept):
        self.files = {path: path.read_text(encoding="ascii") for path in sorted(out_dir.rglob("*.c"))
                      if path.relative_to(out_dir).parts[0] != "sound" and path.name != "table.c"}
        self.out_dir = out_dir
        self.header = (out_dir / "game.h").read_text(encoding="ascii")
        table = (out_dir / "table.c").read_text(encoding="ascii")
        self.functions, self.bodies = {}, {}
        for path, source in self.files.items():
            for match in FUNC.finditer(source):
                params = [] if match[3] == "void" else [part.strip() for part in match[3].split(",")]
                self.functions[match[2]] = (path, params, blank(match[4]), match.start(3), match.end(3), match.start(4))
                self.bodies.setdefault(path, []).append((match.start(4), match.end(4), match[2]))
        self.calls = collections.defaultdict(list)    # name: [(path, caller, arguments, where "(" ends, where ")" is)]
        self.kept = set(kept)
        for path, spans in self.bodies.items():
            code = blank(self.files[path])
            for start, end, caller in spans:
                for match in re.finditer(r"\b(\w+)\b", code[start:end]):
                    name = match[1]
                    if name not in self.functions:
                        continue
                    at = start + match.end()
                    if code[at:at + 1] == "(":
                        found, close = arguments(code, at + 1)
                        self.calls[name].append((path, caller, found, at + 1, close))
                    elif code[start + match.start() - 1] not in ".>":
                        self.kept.add(name)    # (its address taken)
        # (a call from a definition FUNC does not read, BOARD_ORIGINAL(name)'s: it could not be rewritten)
        mentions = collections.Counter(re.findall(r"\b(\w+)\(", "".join(blank(source) for source in self.files.values())))
        for name in self.functions:
            if mentions[name] != len(self.calls[name]) + 1:
                self.kept.add(name)
        outside = set(re.findall(r"\w+", table))
        for folder in ("runtime", "ports", "tests"):
            for path in (ROOT / folder).rglob("*.[ch]"):
                outside |= set(re.findall(r"\w+", path.read_text(encoding="utf-8", errors="ignore")))
        for name, (path, *_) in self.functions.items():
            relative = path.relative_to(out_dir).as_posix()
            if (name in outside or f"FUNCTION_{name}" in outside
                    or relative in FROZEN_FILES
                    or any(call[0].relative_to(out_dir).as_posix() in FROZEN_FILES for call in self.calls[name])):
                self.kept.add(name)

    def pure(self, argument):
        """An argument that can go unevaluated."""
        return not any(found in self.functions or found.startswith("io_")
                       for found in re.findall(r"\b(\w+)\(", argument)) and "++" not in argument

    def local_constant(self, caller, path, at, name):
        """The constant the local 'name' holds at 'at', set by a statement on the way there, else None."""
        lines = blank(self.files[path])[self.functions[caller][5]:at].split("\n")
        depth = len(lines[-1]) - len(lines[-1].lstrip("\t"))
        for line in reversed(lines[:-1]):
            level, text = len(line) - len(line.lstrip("\t")), line.strip()
            if not text or text in ("{", "}"):
                continue
            found = re.fullmatch(rf"{name} = (.*);", text)
            if found:
                return found[1] if level <= depth and constant(found[1]) == "const" else None
            if written(name, text) or level < depth and re.match(r"(for|while|do)\b|case |default:", text):
                return None
            depth = min(depth, level)
        return None

    def values(self, name, index, seen):
        """The values the parameter gets: a set with None when one is not known."""
        if (name, index) in seen:
            return set()
        seen.add((name, index))
        if name in self.kept or not self.calls[name]:
            return {None}
        out = set()
        for path, caller, found, at, _ in self.calls[name]:
            if len(found) <= index:
                die(f"{name}: a call with {len(found)} arguments")
            argument = found[index]
            kind = constant(argument)
            if kind:
                out.add(uncast(argument) if kind == "const" else argument)
                continue
            word = uncast(argument)
            if re.fullmatch(r"\w+", word):
                local = self.local_constant(caller, path, at, word)
                if local is not None:
                    out.add(local)
                    continue
                params = [name_of(part) for part in self.functions[caller][1]]
                if word in params and not written(word, self.functions[caller][2]):
                    passed = self.values(caller, params.index(word), seen)
                    # (a global may have changed by the time it is handed on)
                    out |= {None if value is not None and constant(value) != "const" else value for value in passed}
                    continue
            out.add(None)
        return out


def declaration(parameter, value):
    if value is None:
        value = "NULL" if "*" in parameter else "{0}" if not re.match(r"(const )?(u?int\d+_t|bool) ", parameter) else "0"
    return f"\t{parameter} = {value};"


def candidates(program):
    """{name: {index: (why, the local's value or None)}}"""
    out = collections.defaultdict(dict)
    for name, (path, params, body, *_) in program.functions.items():
        if name in program.kept:
            continue
        for index, parameter in enumerate(params):
            word = name_of(parameter)
            passed = [call[2][index] for call in program.calls[name]]
            unevaluated = all(program.pure(argument) for argument in passed)
            mention = re.search(rf"(?<![\w.>]){word}\b", body)
            if mention is None:
                if unevaluated:
                    out[name][index] = ("unused", False)
                continue
            line = body[body.rfind("\n", 0, mention.start()) + 1:body.index("\n", mention.start())]
            first = re.fullmatch(rf"\t{word} = (.*);", line)
            if first and not re.search(rf"\b{word}\b", first[1]) and unevaluated:
                out[name][index] = ("overwritten", None)
                continue
            found = program.values(name, index, set())
            if len(found) == 1 and None not in found and unevaluated:
                out[name][index] = ("same", next(iter(found)))
    return out


def clean(body):
    """The body without the locals that are only ever set."""
    lines = body.split("\n")
    declared = re.compile(r"\t((?:const )?(?:struct \w+|u?int\d+_t|bool|video_\w+))( \*| )(.*);")
    changed = True
    while changed:
        changed = False
        for index, line in enumerate(lines):
            found = declared.fullmatch(line)
            if not found or "[" in found[3]:
                continue
            parts = re.split(r", (?=\*?\w+(?: = |$))", found[3])
            for part in parts:
                word = part.lstrip("*").split(" = ")[0]
                mentions = [at for at, other in enumerate(lines)
                            if at != index and re.search(rf"(?<![\w.>]){word}\b", blank(other))]
                stores = [at for at in mentions
                          if re.fullmatch(rf"\t+{word} = (?:\((?:u?int\d+_t)\))?[\w.>-]+;", lines[at])]
                # a store that is a braceless branch's only statement stays
                if mentions != stores or any(re.match(r"\t*(if|else|for|while)\b", lines[at - 1]) for at in stores):
                    continue
                kept = [other for other in parts if other != part]
                lines[index] = f"\t{found[1]}{found[2]}{', '.join(kept)};" if kept else None
                lines = [other for at, other in enumerate(lines) if at not in stores and other is not None]
                changed = True
                break
            if changed:
                break
    return "\n".join(lines).lstrip("\n")


def rewrite(program, chosen):
    edits = collections.defaultdict(list)    # path: [(start, end, text)]
    for name, removed in chosen.items():
        path, params, _, start, end, body = program.functions[name]
        left = [part for index, part in enumerate(params) if index not in removed]
        edits[path].append((start, end, ", ".join(left) or "void"))
        locals_ = [declaration(params[index], value) for index, (_, value) in sorted(removed.items())
                   if value is not False]
        if locals_:
            first = program.files[path][body:program.files[path].index("\n", body)]
            if not re.match(r"\t(const )?(struct |u?int\d+_t |bool |video_)", first):
                locals_.append("")
            edits[path].append((body, body, "\n".join(locals_) + "\n"))
        program.header, count = re.subn(rf"(?m)^([a-z][\w ]*?[ *]+{name})\([^\n;]*\);$",
                                        lambda f: f"{f[1]}({', '.join(left) or 'void'});", program.header)
        if count != 1 and not re.search(rf"(?m)^static [^\n]*\b{name}\(", program.files[path]):
            die(f"game.h: no prototype of {name}")
    # the calls, the inner ones of an argument first
    calls = collections.defaultdict(list)
    for name, removed in chosen.items():
        for path, _, found, at, close in program.calls[name]:
            left = [part for index, part in enumerate(found) if index not in removed]
            calls[path].append((at, close, ", ".join(left)))
    for path, spans in calls.items():
        spans.sort()
        for (_, close, _), (at, _, _) in zip(spans, spans[1:]):
            if at < close:
                die(f"{path.name}: a call inside a call's arguments")
        edits[path] += spans
    for path, spans in edits.items():
        source = program.files[path]
        for start, end, text in sorted(spans, key=lambda span: (span[0], span[1]), reverse=True):
            source = source[:start] + text + source[end:]
        for name, removed in chosen.items():
            if program.functions[name][0] == path:
                left = ", ".join(part for index, part in enumerate(program.functions[name][1]) if index not in removed)
                source = re.sub(rf"(?m)^(static [a-z][\w ]*?[ *]+{name})\([^\n;]*\);$",
                                lambda f: f"{f[1]}({left or 'void'});", source)
        source = FUNC.sub(lambda f: f[0][:f.start(4) - f.start()] + clean(f[4].rstrip("\n")) + "\n}", source)
        path.write_text(source, encoding="ascii")
    (program.out_dir / "game.h").write_text(program.header, encoding="ascii")


def apply(out_dir):
    totals, rounds = collections.Counter(), 0
    while True:
        program = Program(out_dir, ())
        chosen = candidates(program)
        # a call among the arguments of another that changes too waits for the next round
        for name in list(chosen):
            for other in list(chosen):
                if other != name and name in chosen and other in chosen and any(
                        a[0] == b[0] and a[3] < b[3] and b[4] < a[4]
                        for a in program.calls[name] for b in program.calls[other]):
                    del chosen[name]
        if not chosen:
            break
        rounds += 1
        if rounds > 20:
            die("it does not settle")
        for removed in chosen.values():
            totals.update(why for why, _ in removed.values())
        rewrite(program, chosen)
    print(f"signatures: {sum(totals.values())} parameters out in {rounds} rounds: {dict(totals)}")
