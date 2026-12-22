"""
Name:        check_untimed.py
Description: the game's sound C and the reference comparison's differ in the timing calls alone
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

license:BSD-3-Clause

Compares src/sound (the game's) with the C tools/decompile_sound.py --timed --out build/sound/timed writes, token by
token after their headers: taking from the timed one its z80_block, z80_cycles and interrupts_on/off statements, and
what those leave empty, must give the game's; and the game's has none of them. It does its own taking out, not
decompile_sound.py's (tools/core/z80/untime.py): blank space, comments, braces and empty "else"s aside, and an "if"
with nothing under it read the other way round, the statements left are the same in the same order.

Usage: py tools/check_untimed.py [TIMED_DIR]
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
# the timing calls, and the one other difference, by name: the walks past the 20th voice (midi.c, play_midi_message),
# which only the comparison's C makes
CALL = re.compile(r"\b(?:z80_block|z80_cycles|interrupts_on|interrupts_on_after_block|interrupts_off|"
                  r"retune_past_voices|vibrato_past_voices)\s*\(([^;{}]*)\)\s*;")


def words(text):
    """The C's words after the file's header, without its comments."""
    return re.findall(r"\w+|->|==|!=|<=|>=|&&|\|\||<<|>>|\+\+|--|\S", re.sub(r"/\*.*?\*/", " ", text, flags=re.S))


def closing(tokens, at):
    """The place of the ")" of the "(" at 'at'."""
    depth = 0
    for index in range(at, len(tokens)):
        depth += (tokens[index] == "(") - (tokens[index] == ")")
        if not depth:
            return index
    raise SystemExit("a parenthesis is not closed")


def negated(condition):
    for operator, other in (("==", "!="), ("!=", "==")):
        if condition.count(operator) == 1 and not {"&&", "||"} & set(condition):
            return [other if word == operator else word for word in condition]
    if condition[0] == "!":
        return condition[1:]
    return ["!", *condition] if len(condition) == 1 or condition[1] == "->" and len(condition) == 3 \
        else ["!", "(", *condition, ")"]


def plain(tokens):
    """'tokens' with the empty statements gone: a ";" with nothing before it, "{ }", the "else" before nothing, and an
    "if" with nothing under it (its "else" then the other way round)."""
    changed = True
    while changed:
        changed = False
        at = 0
        while at < len(tokens):
            word, after = tokens[at], tokens[at + 1:at + 3]
            if word in ("{", ";", "}", ":") and after[:1] == [";"] and not (word == ";" and tokens[at - 1] in ("(", ";")):
                del tokens[at + 1]
            elif word == "else" and (after[:1] == [";"] or after[:2] == ["{", "}"]):
                del tokens[at:at + (2 if after[0] == ";" else 3)]
            elif word == "for" and tokens[closing(tokens, at + 1) + 1:closing(tokens, at + 1) + 3] == ["{", "}"]:
                del tokens[at:closing(tokens, at + 1) + 3]    # (a delay: its turns did only take time)
            elif word == "if":
                end = closing(tokens, at + 1)
                body = 1 if tokens[end + 1:end + 2] == [";"] else 2 if tokens[end + 1:end + 3] == ["{", "}"] else 0
                if not body:
                    at += 1
                    continue
                if tokens[end + 1 + body:end + 2 + body] == ["else"]:
                    condition = negated(tokens[at + 2:end])
                    tokens[at:end + 2 + body] = ["if", "(", *condition, ")"]
                else:
                    del tokens[at:end + 1 + body]
            else:
                at += 1
                continue
            changed = True
    # (braces say nothing here once the empty ones are gone: one statement may be left in a pair)
    return [word for word in tokens if word not in "{}"]


def main():
    timed = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "build" / "sound" / "timed"
    game = ROOT / "src" / "sound"
    names = sorted(path.name for path in game.glob("*.[ch]"))
    failed = 0
    if names != sorted(path.name for path in timed.glob("*.[ch]") if path.name != "sound_projection.c"):
        raise SystemExit(f"{game} and {timed} do not hold the same files")
    for name in names:
        ours = (game / name).read_text(encoding="ascii")
        theirs = (timed / name).read_text(encoding="ascii")
        calls = 0 if name.endswith(".h") else len(CALL.findall(theirs))
        left = 0 if name.endswith(".h") else len(CALL.findall(ours))
        if not name.endswith(".h"):
            theirs = CALL.sub(";", theirs)
        a, b = plain(words(theirs)), plain(words(ours))
        same = a == b and not left
        failed += not same
        print(f"{name:14} {calls:5} timing calls taken out  {'the same' if same else 'DIFFERENT'}")
        if not same:
            at = next((index for index, (x, y) in enumerate(zip(a, b)) if x != y), min(len(a), len(b)))
            print(f"    timed: {' '.join(a[max(at - 8, 0):at + 12])}\n    game:  {' '.join(b[max(at - 8, 0):at + 12])}"
                  f"\n    calls left in the game's: {left}")
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
