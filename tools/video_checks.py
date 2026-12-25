"""
Name:        video_checks.py
Description: what the video rules take out of a function's C must be the board's: a video access, a cursor's step or
             a local nobody reads after. Anything else stops the decompile. And every video_* the C calls is declared
             in video/layer.h
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

The check does not know which rule ran: it compares a function's statements before the rules and after them, so a
new rule is checked as the others are.
"""
import collections
import difflib
import re
from pathlib import Path

LAYER_H = Path(__file__).resolve().parents[1] / "runtime" / "include" / "video" / "layer.h"
# calls that move memory or reach a device: one taken out must have written (or read) the video's
MOVERS = re.compile(r"(mem_(read|write)\d+|io_(read|write)\d+|move_halfwords(_backward)?|move_string|set_halfwords|"
                    r"fill_halfwords|copy_blocks|clear_blocks)$")
# arithmetic and conversions: they change nothing
PURE = frozenset(("rotate_by", "shift_by", "shift_signed_by", "shl32", "shr32", "byte_swap32", "address_of",
                  "pointer_to", "rom_pointer", "record_at", "data_at", "sizeof", "if", "while", "switch", "for",
                  "return"))
STEP = re.compile(r"\bvideo_(?:\w+_(?:right|left|down|up|down_wide|move|next|next_long|step)|sprite_add\w*|"
                  r"cells_from|colours_from)\((&?)(\w+)")
WRITE = re.compile(r"^(\(?\*?[A-Za-z_]\w*\)?(?:(?:->|\.)\w+|\[[^\]]*\])*)\s*(?:(?:[-+*/|&^]|<<|>>)?=(?!=)|\+\+|--)")
VIDEO_VALUE = re.compile(r"\bVIDEO_\w+|\bvideo_\w+|\bTEXT_CELL\b|\bPALETTE_RAM\b|\bSPRITE_RAM\b|\bSPRITE_CONTROL\b|"
                         r"\bMIXER_REGISTERS\b|\bbitmap_address\b|\bmixer_\w+\b|\bio_\w+|\b0x(?:3[01]|40|50|60|61)[0-9A-F]{4}u|\b0xD80000u")
DECLARATION = re.compile(r"(?:const )?(?:struct \w+ |u?int\d+_t |bool |video_\w+_place )\**\w+")


def statements(text):
    """(the statements of a function's body, the names of its locals and parameters)."""
    lines = text.split("\n")
    head = next(line for line in lines if line and not line.startswith(("/", " ", "\t")) and "(" in line)
    local = {found for found in re.findall(r"(\w+)(?=[,)])", head[head.index("("):])}
    out = []
    for line in lines:
        statement = line.strip()
        if line == line.lstrip("\t") or statement in ("{", "}", "") or statement.startswith(("/*", "case ", "default:")):
            continue
        if DECLARATION.match(statement) and statement.endswith(";") and not statement.startswith("return"):
            body = DECLARATION.match(statement)
            names = re.findall(r"(?:^|, )\**(\w+)(?: = |\[|, |;|$)", statement[body.start():].split(" ", 1)[1])
            names += re.findall(r", \**(\w+)", statement)
            local.update(names)
            local.update(re.findall(r"\**(\w+)(?: = [^,;]+)?[,;]", statement))
            continue
        out.append(statement)
    return out, local


def writes(found):
    """{what is written: how often}: assignments and the layer's steps."""
    counted = collections.Counter()
    for statement in found:
        write = WRITE.match(statement)
        if write:
            counted[write[1].strip("()")] += 1
        for step in STEP.finditer(statement):
            counted[step[2] if step[1] else "*" + step[2]] += 1
    return counted


def calls(statement):
    return [name for name in re.findall(r"\b([a-z_]\w*)\(", statement) if not re.fullmatch(r"u?int\d+_t", name)]


def game_calls(found):
    return collections.Counter(name for statement in found for name in calls(statement)
                               if not name.startswith(("video_", "platform_")) and not MOVERS.match(name)
                               and name not in PURE)


def dead(name, after):
    """Nobody reads the local 'name' of the C after the rules: every read is the layer's or comes after a write."""
    written = False
    for statement in after:
        if not re.search(rf"(?<![\w>.]){name}\b", statement):
            continue
        write = WRITE.match(statement)
        if write and write[1] == name and statement[write.end() - 1] == "=" and statement[write.end() - 2] == " " \
                and not re.search(rf"(?<![\w>.]){name}\b", statement[write.end():]):
            written = True
            continue
        if not written and not re.match(r"(sprite\.|clip\.|video_)", statement):
            return False
    return True


def stepped(found, target):
    """How far the constant steps of 'target' in 'found' move it, or None if it is written another way."""
    total = 0
    for statement in found:
        write = WRITE.match(statement)
        if write and write[1].strip("()") == target:
            step = re.fullmatch(r".*\+= (0x[0-9A-F]+|\d+)u;", statement)
            if not step:
                return None
            total += int(step[1], 0)
    return total


def removed_statements(function, before, after):
    """Stops where a statement the rules took out is not the board's."""
    old, local = statements(before)
    new, new_local = statements(after)
    local |= new_local
    gone = collections.Counter(old) - collections.Counter(new)
    came = list(collections.Counter(new) - collections.Counter(old))
    if not gone:
        return
    written, now_written = writes(old), writes(new)
    had, has = game_calls(old), game_calls(new)
    # where each statement of before went: {statement: [(the statements that came there, where they start)]}
    spots = collections.defaultdict(list)
    for tag, first, last, start, end in difflib.SequenceMatcher(None, old, new, autojunk=False).get_opcodes():
        if tag in ("replace", "delete"):
            for statement in old[first:last]:
                spots[statement].append((new[start:end], start))
    # the variables that hold places of the video: put there from one, or handed to the layer's calls
    places = {"sprite_entry", "video_base", "mixer_register", "register_cursor", "bitmap_base",
              "pixel_address", "bottom_address", "right_address", "start_y", "done_bits", "done_address",
              "chain_done_address"}
    places |= {name for statement in new for name in re.findall(r"\bvideo_\w+\(&?\*?(\w+)", statement)}
    for _ in range(3):
        for statement in old:
            write = WRITE.match(statement)
            if write and (VIDEO_VALUE.search(statement[write.end():])
                          or any(re.search(rf"\b{name}\b", statement[write.end():]) for name in places)):
                places.add(write[1].strip("()*"))

    def stop(statement, why):
        raise SystemExit(f"video_checks: {function}: taken out and {why}: {statement}")

    for statement in gone:
        for name in calls(statement):
            if name in had and has[name] < had[name]:
                stop(statement, f"the call of {name} is lost")
        movers = [name for name in calls(statement) if MOVERS.match(name)]
        if movers:
            if not (VIDEO_VALUE.search(statement)
                    or any(re.search(rf"\b{name}\b", statement) for name in places)):
                stop(statement, "it reaches no place of the video")
        write = WRITE.match(statement)
        if write:
            target = write[1].strip("()")
            base = re.match(r"\*?(\w+)", target)[1]
            if now_written[target] >= written[target] or stepped(old, target) is not None \
                    and stepped(old, target) == stepped(new, target):    # (several steps of a cursor made one)
                continue
            if re.fullmatch(r".*(\+|-)= (0x[0-9A-F]+u|\d+u|.+ \* 2u);", statement) \
                    and any(STEP.search(other) and writes([other])[target] for other in new):
                continue    # (a cursor's step, the layer's now)
            if target != base or base not in local:    # (the game's state, or a caller's variable)
                stop(statement, f"{target} is written no more")
            for put, start in spots[statement]:
                if any(writes([other])[base] and re.search(r"\bvideo_|\bVIDEO_", other) for other in put):
                    continue    # (the layer works it out there)
                if not dead(base, new[start:]):
                    stop(statement, f"{base} is read after")
        elif movers or any(name.startswith(("video_", "platform_")) for name in calls(statement)):
            continue
        elif re.match(r"(\} while|(else )?if|switch|do\b|while)", statement):
            # (a condition the rules print another way: the same state tested in one that came in)
            read = set(re.findall(r"->(\w+)", statement))
            if read and any(re.match(r"(\} while|(else )?if|switch|while)", other)
                            and read <= set(re.findall(r"->(\w+)", other)) for other in came):
                continue
            names = set(re.findall(r"(?<![\w>.])([a-z_]\w*)\b(?!\()", statement)) - PURE - {"do"}
            names = {name for name in names if not re.fullmatch(r"u?int\d+_t", name)}
            if "->" in statement or names - local:
                stop(statement, "it tests the game's state")
        elif not calls(statement):
            stop(statement, "it is no access, step or local")


def declared(used):
    """Stops where the C calls a video_* that video/layer.h does not declare."""
    text = LAYER_H.read_text(encoding="utf-8") + LAYER_H.with_name("place_numbers.h").read_text(encoding="utf-8")
    found = set(re.findall(r"^(?:static inline )?[\w ]+?[ *](video_\w+)\(", text, re.M))
    found |= set(re.findall(r"^#define (video_\w+)\(", text, re.M))
    # (place_numbers.h makes each kind's pair by a macro)
    found |= {f"video_{kind}_{what}" for kind in ("text", "cell", "line", "colour", "sprite", "setting")
              for what in ("place_of", "number")}
    missing = sorted(used - found)
    if missing:
        raise SystemExit("video_checks: not declared in video/layer.h: " + ", ".join(missing))
