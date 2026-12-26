"""Every name a function of the generated C uses is declared: in a block that encloses the use, as a parameter, as a
global, a macro or a function of the headers. What a compiler would say about undeclared names, in seconds.

    py tools/check_scope.py [SRC]

SRC is src/ by default, without its sound/ (its names are the Z80's runtime's)."""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
WORDS = {"auto", "break", "case", "char", "const", "continue", "default", "do", "double", "else", "enum", "extern",
         "float", "for", "goto", "if", "inline", "int", "long", "register", "return", "short", "signed", "sizeof",
         "static", "struct", "switch", "typedef", "union", "unsigned", "void", "volatile", "while", "bool", "true",
         "false", "NULL", "_Static_assert", "_Alignof", "_Alignas", "_Noreturn", "defined", "offsetof", "assert",
         "EOF", "stderr", "stdout", "fprintf", "printf", "exit", "memcpy", "memmove", "memset", "memcmp", "abs"}
TYPE = re.compile(r"^(?:u?int(?:8|16|32|64)_t|u?intptr_t|size_t|bool|char|int|float|double|void|unsigned|signed|long|short)$")
TOKEN = re.compile(r'"(?:\\.|[^"\\])*"|\'(?:\\.|[^\'\\])*\'|->|[A-Za-z_]\w*|0[xX][0-9A-Fa-f]+\w*|\d[\w.]*|\S')
NAME = re.compile(r"[A-Za-z_]\w*$")


def plain(text):
    return re.sub(r"/\*.*?\*/|//[^\n]*", lambda match: "\n" * match.group().count("\n") or " ", text, flags=re.S)


def pasted(text):
    """The names a header's macros make by pasting (name##part##name), from the uses of those macros in it."""
    found, uses = set(), []
    definitions = [each.group() for each in re.finditer(r"^#define \w+\([\w, ]+\)(?:[^\n]*\\\n)*[^\n]*", text, re.M)]
    for macro, parameters, body in re.findall(r"^#define (\w+)\(([\w, ]+)\)((?:[^\n]*\\\n)*[^\n]*)", text, re.M):
        parameters = [each.strip() for each in parameters.split(",")]
        made = re.findall(r"\w+(?:##\w+)+", body)
        for arguments in re.findall(rf"^(?:static |const )*{macro}\(([^)\n]*)\)", text, re.M):
            values = dict(zip(parameters, (each.strip() for each in arguments.split(","))))
            found.update("".join(values.get(part, part) for part in name.split("##")) for name in made)
            # (and those of a macro its body uses, on a line of its own)
            for inner, inside in re.findall(r"^\s*(?:static |const )*([A-Z]\w*)\(([^()\n]*)\)", body, re.M):
                given = ", ".join(values.get(each.strip(), each.strip()) for each in inside.split(","))
                uses.append(f"{inner}({given})")
    if uses:
        found |= pasted("\n".join(definitions) + "\n" + "\n".join(uses))
    return found


def declared_in_headers(paths):
    """The names the headers give the whole program, and the types."""
    names, types = set(), set()
    for path in paths:
        text = plain(path.read_text(encoding="utf-8", errors="ignore"))
        names.update(re.findall(r"^[ \t]*#[ \t]*define[ \t]+(\w+)", text, re.M))
        names.update(pasted(text))
        text = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", "", text, flags=re.M)
        types.update(re.findall(r"\}\s*(\w+)\s*;", text))
        types.update(re.findall(r"\btypedef\b[^;{]*?\b(\w+)\s*(?:\[[^\]]*\])?\s*;", text))
        types.update(re.findall(r"\btypedef\b[^;{]*?\(\s*\*\s*(\w+)\s*\)", text))
        for body in re.findall(r"\benum\b[^{};]*\{([^{}]*)\}", text):
            names.update(re.findall(r"(?:^|,)\s*(\w+)", body))
        names.update(re.findall(r"\b(\w+)\s*\(", text))                         # functions
        names.update(re.findall(r"\(\s*\*\s*(\w+)\s*(?:\[[^\]]*\])?\)", text))  # pointers to functions
        names.update(re.findall(r"^extern[^;(]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*;", text, re.M))
        names.update(re.findall(r"^(?:static |const )*[A-Za-z_][\w \t\*]*?\b(\w+)\s*(?:\[[^\]]*\])*\s*(?:=|;)", text, re.M))
        for listed in re.findall(r"^extern[^;(\[{]*;", text, re.M):    # (several of one type)
            names.update(re.findall(r"(\w+)\s*[,;]", listed))
    return names, types


def check(path, names, types):
    """(line, function, name) of each use of an undeclared name."""
    text = plain(path.read_text(encoding="utf-8", errors="ignore"))
    # the file's own macros and the variables declared where their struct's body closes; offsetof's member is none
    names = names | set(re.findall(r"(?m)^[ \t]*#define (\w+)", text)) | set(re.findall(r"(?m)^\} (\w+)[;\[=]", text)) | pasted(text)
    for body in re.findall(r"\benum\b[^{};]*\{([^{}]*)\}", text):
        names |= set(re.findall(r"(?:^|,)\s*(\w+)", body))
    text = re.sub(r"\b(offsetof\(\s*struct \w+\s*),[^()]*\)", r"\1)", text)
    text = re.sub(r"^[ \t]*#(?:[^\n]*\\\n)*[^\n]*", "", text, flags=re.M)
    tokens, line, at = [], 1, 0
    for match in TOKEN.finditer(text):
        line += text.count("\n", at, match.start())
        at = match.start()
        tokens.append((match.group(), line))
    # the file's own globals and functions
    names = names | set(re.findall(r"^(?:static |const )*[A-Za-z_][\w \t\*]*?\b(\w+)\s*(?:\(|\[|=|;)", text, re.M))
    for listed in re.findall(r"^static [\w \t\*]+,[^;({]*;", text, re.M):    # (several of one type)
        names.update(re.findall(r"(\w+)\s*[,;]", listed))
    found, scopes, function, parameters = [], [], None, None
    index, depth, declaring = 0, 0, None
    while index < len(tokens):
        word, line = tokens[index]
        before = tokens[index - 1][0] if index else ""
        after = tokens[index + 1][0] if index + 1 < len(tokens) else ""
        if not scopes:
            if word == "(" and index and NAME.match(before):    # a function's head, or a table's initializer
                end, level = index, 0
                while True:
                    level += tokens[end][0] == "("
                    level -= tokens[end][0] == ")"
                    if not level:
                        break
                    end += 1
                if end + 1 < len(tokens) and tokens[end + 1][0] == "{":
                    function, parameters = before, set()
                    for position in range(index + 1, end + 1):
                        if tokens[position][0] in (",", ")", "[") and NAME.match(tokens[position - 1][0]):
                            parameters.add(tokens[position - 1][0])
                    scopes, index, declaring = [parameters], end + 2, None
                    continue
            index += 1
            continue
        if word == "{":
            scopes.append(set())
            if declaring is not None:    # (an initializer's)
                declaring += 1
        elif word == "}":
            scopes.pop()
            if declaring is not None and declaring > 0:
                declaring -= 1
        elif word in "([":
            depth += 1
        elif word in ")]":
            depth -= 1
        elif word == ";" and not declaring:
            declaring = None
        elif NAME.match(word):
            start = before in (";", "{", "}", ")", ":") or before == "(" and tokens[index - 2][0] == "for" \
                or before in ("static", "const")
            if before in (".", "->") or before in ("struct", "union", "enum", "goto"):
                pass
            elif (TYPE.match(word) or word in types or word in ("struct", "union", "enum", "const", "static")) \
                    and (start or before in ("static", "const")):
                declaring = 0    # (a declaration: its names follow; a cast's type starts no statement)
                if before == ")" and after == ")":
                    declaring = None
            elif word in WORDS or TYPE.match(word) or word in types or re.match(r"__\w+", word):
                pass
            elif declaring == 0 and depth <= (1 if "for" in [t for t, _ in tokens[max(index - 8, 0):index]] else 0) \
                    and (before == "*" or before == "," or before in types or TYPE.match(before)
                         or before == "const" or tokens[index - 2][0] in ("struct", "union", "enum")):
                scopes[-1].add(word)
            elif after == ":" and before in (";", "{", "}"):    # a label
                pass
            elif not any(word in scope for scope in scopes) and word not in names:
                found.append((line, function, word))
        index += 1
    return found


def main():
    source = Path(sys.argv[1]) if len(sys.argv) > 1 else ROOT / "src"
    headers = [path for path in source.rglob("*.h") if "sound" not in path.relative_to(source).parts]
    headers += sorted((ROOT / "runtime" / "include").rglob("*.h"))
    names, types = declared_in_headers(headers)
    found, files = [], 0
    for path in sorted(source.rglob("*.c")):
        if "sound" in path.relative_to(source).parts:
            continue
        files += 1
        found += [(path.relative_to(source).as_posix(), *each) for each in check(path, names, types)]
    for path, line, function, name in found:
        print(f"{path}:{line}: {function}: {name} is not declared")
    print(f"scope: {len(found)} uses of undeclared names in {files} files")
    sys.exit(1 if found else 0)


if __name__ == "__main__":
    main()
