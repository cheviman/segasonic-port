"""
Name:        check_comments.py
Description: the names a comment of the C gives that the C does not have (a parameter, a variable or a routine that
             is gone), and the comments that speak of the board where the game's terms would do
Version:     0.1.0
Created:     22-12-2026
Modified:    22-12-2026
Author:      Sebastian Toyos

    py tools/check_comments.py --src ../X [--board] [--against ../Y]

--against names an earlier C: lists, for each function, the words of its comment that were a parameter there and
are nothing of the function here (plain words NAME cannot tell from prose: read each one).

Exit code 1 while a name is unknown. --board also lists the comments with an address of the board or a word of it.
"""
import argparse
import pathlib
import re
import sys

# a name: with an underscore or a call's brackets; plain words are prose
NAME = re.compile(r"(?<![\w.\-/\\])([A-Za-z_]\w*_\w*|[a-z]\w*(?=\(\)))(?![\w\\/]|\.(?:py|c|h|txt|json|bin)\b)")
TOKEN = re.compile(r"/\*.*?\*/|//[^\n]*|\"(?:\\.|[^\"\\])*\"|'(?:\\.|[^'\\])*'|[A-Za-z_]\w*", re.S)
# the board: its addresses, its processor and its chips
BOARD = re.compile(r"\b0x(?:2[0-2][0-9A-F]{4}|3[0-9A-F]{5}|[456]0[0-9A-F]{4}|C0[0-9A-F]{4}|D8[0-9A-F]{4}|F00[0-9A-F]{3})\b|\bR\d{1,2}\b|\bV60\b|\bZ80\b|\binterrupts?\b|"
                   r"\bregisters?\b|\bI/?O ports?\b|\bYM3438\b|\bRF5C68\b|\bpriority chip\b")
# outside these, a comment says what the game does
BOARD_FILES = re.compile(r"(^|/)(sound/|arcade/coins\.c|arcade/board_memory_tests\.c|arcade/|runtime/)")


def sources(root):
    for path in sorted(root.rglob("*.[ch]")):
        yield path.relative_to(root).as_posix(), path.read_text(encoding="utf-8", errors="replace")


DEFINITION = re.compile(r"(?ms)^(/\*(?:(?!\*/).)*\*/)\n(?:static )?[a-z][\w ]*?[ *]+(\w+)\(([^\n]*)\)\n\{\n(.*?)^\}")


def functions(root):
    found = {}
    for name, text in sources(root):
        if not name.startswith("sound/"):
            for match in DEFINITION.finditer(text):
                words = [re.findall(r"\w+", part.split("[")[0])[-1]
                         for part in match[3].split(",") if part.strip() != "void"]
                found[match[2]] = (name, match[1], words, match[4])
    return found


def removed_parameters(root, earlier):
    """[(file, function, word)]: a comment's word that was a parameter and is not in the function any more."""
    out, before = [], functions(earlier)
    for function, (name, comment, words, body) in sorted(functions(root).items()):
        for word in before.get(function, ("", "", [], ""))[2]:
            word_in = rf"(?<![\w.\-]){re.escape(word.removeprefix('p_'))}(?![\w-])"
            here = {w.removeprefix("p_") for w in words}
            if word.removeprefix("p_") not in here and re.search(word_in, comment) and not re.search(word_in, body):
                out.append((name, function, word))
    return out


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--src", required=True)
    parser.add_argument("--board", action="store_true")
    parser.add_argument("--against")
    options = parser.parse_args()
    root = pathlib.Path(options.src)
    known, comments = set(), []
    for name, text in sources(root):
        line, at = 1, 0
        for match in TOKEN.finditer(text):
            word = match[0]
            if word[:2] in ("/*", "//"):
                line += text.count("\n", at, match.start())
                at = match.start()
                comments.append((name, line, word))
            elif word[0] in "\"'":
                known.update(re.findall(r"[A-Za-z_]\w*", word))
            else:
                known.add(word)
    # a table or a place of the RAM is named where its address or its copy is
    known.update(re.sub(r"_(ADDRESS|data)$", "", word) for word in list(known))
    unknown, board = [], []
    for name, line, comment in comments:
        missing = sorted({match[1] for match in NAME.finditer(comment) if match[1] not in known})
        # (coins and credits stay as they are; the sound program's C is not written by this tool)
        if missing and not name.endswith("arcade/coins.c") and not name.startswith("sound/"):
            unknown.append(f"{name}:{line}: {' '.join(missing)}")
        found = BOARD.findall(comment)
        if found and not BOARD_FILES.search(name) and not comment.startswith("/**"):    # (a file's heading)
            board.append(f"{name}:{line}: {' '.join(found)}")
    for entry in unknown:
        print(entry)
    print(f"comments: {len(comments)}, with a name the C does not have: {len(unknown)}, "
          f"with a word of the board outside its files: {len(board)}")
    if options.against:
        removed = removed_parameters(root, pathlib.Path(options.against))
        for name, function, word in removed:
            print(f"{name}: {function}: the comment has '{word}', a parameter it had")
        print(f"words of a parameter that is gone: {len(removed)}")
    if options.board:
        for entry in board:
            print(entry)
    return 1 if unknown else 0


if __name__ == "__main__":
    sys.exit(main())
