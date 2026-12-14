#!/usr/bin/env python3
"""Fails when Super Paper Mario program addresses come back into the Pixl / SPM files' notes.

The Pixl and SPM link code describes what it does in plain words. Its notes never name Super Paper Mario's
function or memory addresses (fn_80xxxxxx, 0x80xxxxxx), struct offsets (FooWork+0x3C) or the build they came from.
Disc file and asset names the code reads at run time (eff/effdata.dat, a/FRY_*) are fine. This check is run by
ctest (spm_notes_lint) and can be run by hand (a sibling of remake_shader_lint.py):

    python tools/port/spm_notes_lint.py [repo root]

Files checked: tracked files under port, tools and docs whose name has pixl, spm or flip3d in it (not remake or
PM64 files, which are not SPM's).
"""
import os
import re
import subprocess
import sys

ROOTS = ("port", "tools", "docs")
SELF = "tools/port/spm_notes_lint.py"
NAME = re.compile(r"pixl|spm|flip3d", re.I)
SKIP = re.compile(r"remake|pm64", re.I)
NOTES = [
    (re.compile(r"\bfn_8[0-9A-Fa-f]{7}\b"), "a function address"),
    (re.compile(r"\b0x80[0-9A-Fa-f]{6}\b"), "a memory address"),
    (re.compile(r"\b[A-Z][A-Za-z]*Work\s*\+\s*0x[0-9A-Fa-f]+"), "a struct offset"),
    (re.compile(r"main\.dol|spm-decomp names none|US 1\.0's", re.I), "an address-provenance note"),
]


def tracked(root):
    out = subprocess.run(["git", "-C", root, "ls-files", "-z", "--"] + list(ROOTS), capture_output=True,
                         check=True).stdout
    return [p for p in out.decode("utf-8", "replace").split("\0") if p]


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "..", "..")
    bad = []
    for rel in tracked(root):
        base = os.path.basename(rel)
        if rel == SELF or not NAME.search(base) or SKIP.search(base):
            continue
        try:
            with open(os.path.join(root, rel), encoding="utf-8", errors="replace") as f:
                lines = f.readlines()
        except OSError:
            continue
        for n, line in enumerate(lines, 1):
            for rx, what in NOTES:
                if rx.search(line):
                    bad.append(f"{rel}:{n}: {what}: {line.strip()[:120]}")
    for b in bad:
        print(b)
    if bad:
        print(f"spm_notes_lint: {len(bad)} finding(s): describe what the code does instead")
        return 1
    print("spm_notes_lint: OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
