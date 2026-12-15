#!/usr/bin/env python3
"""Fails when the tree talks about the remake's program instead of our own code.

Paper Cut's remake look is our own code: it reads the player's own copy of the remake (its data files) on their
device and draws, plays and times things our way. Comments, strings, docs and tools describe what our code does;
none of them talks about the remake's program: how it was taken apart, its executable, its own symbols and
addresses, or what its code does inside. This check is run by ctest (remake_source_lint) and can be run by hand:

    python tools/port/remake_source_lint.py [repo root]

It reads the tracked text files under port/ and tools/ (and the top CMakeLists.txt) and fails on:
  1. taking a program apart: a word of the decompile/disassembly family or a disassembler's name, anywhere in a
     remake look file (tools/port/remake_names.py in_scope) and on any line that names the remake or a shader; the
     GameCube decomp's own name ("the decomp") only where the same line names the remake;
  2. the remake's executable: its code files' names and parts (an .nso, its entry point, its sub-SDK modules) or the
     executable/binary/program of the remake;
  3. what the remake's code, engine, renderer or shaders do inside ("the remake's code ...", "... internally");
  4. symbol-style names of a program: a disassembler's names (FUN_7100..., sub_..., DAT_...), a code address of
     the Switch's (0x71xxxxxxxx), Itanium-mangled names (_ZN...), the namespaces of the remake's code and of the
     Switch's SDK and libraries (in the remake look's files);
Only this file holds the words it looks for.
"""
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
SELF = "tools/port/remake_source_lint.py"
ROOTS = ("port/", "tools/", "CMakeLists.txt")
TEXT_EXT = (".c", ".cc", ".cpp", ".h", ".hpp", ".inc", ".mm", ".m", ".py", ".json", ".tsv", ".txt", ".md", ".csv",
            ".cmake", ".sh", ".cmd", ".ps1", ".toml", ".wgsl", ".hlsl", ".metal", ".java", ".kt", ".gradle", ".xml",
            ".patch", ".in", ".yml", ".yaml")

REMAKE = re.compile(r"remake", re.I)
SHADER = re.compile(r"shader", re.I)
TAKE_APART = re.compile(r"de-?compil\w*|disassembl\w*|\bghidra\b|\bIDA\s+Pro\b|\bobjdump\b|\bbinary\s+ninja\b|"
                        r"\bradare2?\b|reverse[- ]engineer\w*", re.I)
DECOMP = re.compile(r"\bdecomp\b|\bdecomp'?s\b", re.I)
EXE = re.compile(r"\.nso\b|\bnnMain\b|\bsubsdk\d*\b|\bmain\.nso\b|"
                 r"\bremake(?:'s|’s)?\s+(?:executable|exe|binary)\b|"
                 r"\b(?:executable|exe|binary|program)\s+of\s+the\s+remake\b|"
                 r"\bremake(?:'s|’s)\s+program\b", re.I)
INSIDE = re.compile(r"\bremake(?:'s|’s)\s+(?:own\s+)?(?:code|engine|renderer|shaders?|source|functions?)\b", re.I)
INTERNALLY = re.compile(r"\binternally\b", re.I)
SYMBOL = re.compile(r"\b(?:FUN|DAT|LAB|PTR|sub|off|thunk|loc)_[0-9a-fA-F]{6,}\b|\b0x0*71[0-9a-fA-F]{8}\b|"
                    r"\b_ZN\d+[A-Za-z_]|\b(?:wld|sead|agl|gsys|nvn)::[A-Za-z_]|::[A-Z][A-Za-z]*Component\b")
SDK = re.compile(r"\bnn::[a-z]")


def in_scope(rel):
    """the remake look's files (tools/port/remake_names.py in_scope: the same rule)"""
    low = rel.lower()
    return ("remake" in low or low.startswith(("tests/port/remake_score/", "tests/port/testpass/rm")) or
            "/rm_" in low or "_rm." in low or "_rm_" in low)


def git_files(root):
    out = subprocess.run(["git", "-C", root, "ls-files", "-z"], capture_output=True, check=True).stdout
    return [p for p in out.decode("utf-8", "replace").split("\0") if p]


def check_line(rel, scope, line):
    why = []
    remake = REMAKE.search(line) is not None
    if TAKE_APART.search(line) and (scope or remake or SHADER.search(line)):
        why.append("a note on taking a program apart")
    elif DECOMP.search(line) and remake:
        why.append("the GameCube decomp named beside the remake (say \"the GameCube game's code\")")
    if EXE.search(line):
        why.append("the remake's executable")
    if INSIDE.search(line) or (remake and INTERNALLY.search(line)):
        why.append("what the remake's code does inside (say what ours does)")
    if SYMBOL.search(line) or (scope and SDK.search(line)):
        why.append("a program's symbol-style name")
    return why


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else REPO
    bad = []
    for rel in git_files(root):
        if rel == SELF or not rel.startswith(ROOTS) or not rel.endswith(TEXT_EXT):
            continue
        try:
            text = open(os.path.join(root, rel), encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        scope = in_scope(rel)
        for n, line in enumerate(text.split("\n"), 1):
            for why in check_line(rel, scope, line):
                bad.append("%s:%d: %s" % (rel, n, why))
    if bad:
        print("remake_source_lint: %d finding(s)" % len(bad))
        for b in bad[:300]:
            print("  " + b)
        return 1
    print("remake_source_lint: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
