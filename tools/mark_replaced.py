"""
Name:        mark_replaced.py
Description: marks in the game's C the functions the console build puts its own in place of
Version:     0.1.0
Created:     25-12-2026
Author:      Sebastian Toyos

The game's C (src/) comes from the decompilation as it is. The console build replaces the functions that
console/replaced.txt lists, and the port adds the hooks that let it: each one's definition reads
CONSOLE_ORIGINAL(name) (game/support.h), which is original_name in the console build and name elsewhere, and
game.h declares both. Run it after every merge of the decompilation:

    python tools/mark_replaced.py            marks what is not marked yet
    python tools/mark_replaced.py --check    changes nothing; exit 1 when a function of the list is not marked,
                                             is not in the C, or one is marked that the list does not have
"""
import argparse
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
MARK = "CONSOLE_ORIGINAL"


def wanted():
    names = []
    for line in (ROOT / "console" / "replaced.txt").read_text(encoding="utf-8").splitlines():
        name = line.split("#", 1)[0].strip()
        if name:
            names.append(name)
    return names


def main():
    arguments = argparse.ArgumentParser(description="Marks the functions the console build replaces")
    arguments.add_argument("--check", action="store_true", help="change nothing, say what is wrong")
    check = arguments.parse_args().check
    names = wanted()
    sources = {path: path.read_bytes().decode("utf-8") for path in sorted((ROOT / "src").rglob("*.c"))}
    header = ROOT / "src" / "game.h"
    declared = header.read_bytes().decode("utf-8")
    problems, changed = [], {}

    for name in names:
        plain = re.compile(rf"^((?:static )?[a-z_][\w ]*[ *]){name}(\([^;{{]*\)\r?\n\{{)", re.M)
        marked = re.compile(rf"^[a-z_][\w ]*[ *]{MARK}\({name}\)\(", re.M)
        found = [(path, text) for path, text in sources.items() if marked.search(text)]
        if not found:
            places = [(path, match) for path, text in sources.items() for match in plain.finditer(text)]
            if len(places) != 1:
                problems.append(f"{name}: defined {len(places)} times in src/")
                continue
            path, match = places[0]
            if match.group(1).startswith("static "):
                problems.append(f"{name}: static in {path.relative_to(ROOT)}")
                continue
            if check:
                problems.append(f"{name}: not marked in {path.relative_to(ROOT)}")
            text = sources[path]
            sources[path] = text[:match.start()] + f"{match.group(1)}{MARK}({name}){match.group(2)}" + text[match.end():]
            changed[path] = sources[path]
        if f"{MARK}({name})(" not in declared:
            prototype = re.search(rf"^([a-z_][\w ]*[ *]){name}(\([^;]*\);)(\r?\n)", declared, re.M)
            if not prototype:
                problems.append(f"{name}: not declared in game.h")
                continue
            if check:
                problems.append(f"{name}: not declared as {MARK} in game.h")
            line = f"{prototype.group(1)}{MARK}({name}){prototype.group(2)}{prototype.group(3)}"
            declared = declared[:prototype.end()] + line + declared[prototype.end():]
            changed[header] = declared
    for path, text in sources.items():
        for name in re.findall(rf"\b{MARK}\((\w+)\)", text):
            if name not in names:
                problems.append(f"{name}: marked in {path.relative_to(ROOT)}, not in console/replaced.txt")
    if not check:
        for path, text in changed.items():
            path.write_bytes(text.encode("utf-8"))
    for problem in problems:
        print(problem)
    print(f"{len(names)} functions, {len(changed)} files {'to change' if check else 'changed'}, {len(problems)} problems")
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
