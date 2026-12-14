#!/usr/bin/env python3
"""lint_game_font_utf8: no Paper Cut code measures a game message's UTF-8 with the game's font.

A text made for portModsSetMessage (a choice's rows, a speech) is UTF-8 until the message is set; the game's font
reads Latin-1 (Shift-JIS on the JP release), so FontGetMessageWidth on the UTF-8 itself read an accented letter as
two: "Donjon aux 1000 étages" logged "font: no glyph for 0x00A9" (lab_world_entrances_look_fr_169) and measured
the row too wide. Such a text is measured with portModsMessageWidth (port/include/port/mod_host.h), which converts
it as portModsSetMessage will.

The rule: a C function in port/ that sets a message (portModsSetMessage) or builds a choice ("<select ") never
calls FontGetMessageWidth / FontGetMessageWidthLine itself.

  python tools/port/lint_game_font_utf8.py [-v]
"""
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
ROOTS = ["port/src", "port/settings", "port/mods"]
SETS = re.compile(r'portModsSetMessage\s*\(|"<select ')
MEASURES = re.compile(r'\bFontGetMessageWidth(Line)?\s*\(')
FUNC = re.compile(r'^[A-Za-z_][\w \*]*\b(\w+)\s*\([^;{]*\)\s*\{', re.M)


def strip(src):
    """comments out (kept as spaces, so offsets and lines stay)"""
    def blank(m):
        return re.sub(r'[^\n]', ' ', m.group(0))
    return re.sub(r'/\*.*?\*/|//[^\n]*', blank, src, flags=re.S)


def functions(src):
    """(name, start offset, body text) for each top-level function: its '{' to the matching '}'"""
    for m in FUNC.finditer(src):
        depth, i = 0, m.end() - 1
        while i < len(src):
            c = src[i]
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0:
                    break
            elif c == '"':  # (a string: its braces aren't the code's)
                i += 1
                while i < len(src) and src[i] != '"':
                    i += 2 if src[i] == '\\' else 1
            elif c == "'":
                i += 1
                while i < len(src) and src[i] != "'":
                    i += 2 if src[i] == '\\' else 1
            i += 1
        yield m.group(1), m.start(), src[m.end() - 1:i + 1]


def main():
    verbose = "-v" in sys.argv[1:]
    bad, checked = [], 0
    for root in ROOTS:
        for dirpath, _, files in os.walk(os.path.join(REPO, root)):
            for f in files:
                if not f.endswith((".c", ".cpp")):
                    continue
                path = os.path.join(dirpath, f)
                with open(path, encoding="utf-8", errors="replace") as fh:
                    src = strip(fh.read())
                if not SETS.search(src) or not MEASURES.search(src):
                    continue
                for name, at, body in functions(src):
                    if SETS.search(body) and MEASURES.search(body):
                        line = src.count("\n", 0, at) + 1
                        bad.append(f"{os.path.relpath(path, REPO)}:{line}: {name}() sets a message and measures "
                                   "with FontGetMessageWidth: use portModsMessageWidth (UTF-8 as set)")
                    checked += 1
    for b in bad:
        print(b)
    if verbose or bad:
        print(f"lint_game_font_utf8: {checked} functions in files that set messages, {len(bad)} bad")
    print("lint_game_font_utf8: " + ("FAILED" if bad else "ok"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
