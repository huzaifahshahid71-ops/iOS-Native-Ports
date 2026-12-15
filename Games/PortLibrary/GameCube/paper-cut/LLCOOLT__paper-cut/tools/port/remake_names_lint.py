#!/usr/bin/env python3
"""Fails when a remake name comes back into the tree in plain text.

The tables and code of Paper Cut's remake look keep the remake's names (sounds, models, records, effects, clips,
bones, text labels, script calls) as one-way keys, "#h" + a 64-bit FNV-1a, that the game resolves against the
player's own remake files on their device (port/remake_names.h). This check is run by ctest (remake_names_lint) and
can be run by hand:

    python tools/port/remake_names_lint.py [repo root]

It fails on:
  1. a name of the list in tools/port/remake_names_lint.txt (sha256[:16] only, so the list repeats nothing):
     in the remake look's files (tools/port/remake_names.py in_scope) a name anywhere outside code identifiers
     ("n"), or a plain word that is one of the remake's names in a string or table field ("d"); in every other file a
     name shaped like the remake's (a sound, music, object, effect or clip name);
  2. remake_name_keys.inc out of date (a key added to a table but not to the game's wanted list);
  3. notes on the remake's script flow (its inlined script functions).
"""
import hashlib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import remake_names as rn  # noqa: E402

SELF = ("tools/port/remake_names_lint.py", "tools/port/remake_names_lint.txt")
SHAPED = re.compile(r"^(SE|BGM|Mobj|Gobj|Eff|Mt|Lct)_[A-Za-z0-9]|^N_[A-Z][a-z]+[A-Z]?[0-9]")
INLINE = re.compile(r"__inline_[A-Za-z0-9_]*[0-9]")
# the bridge's committed layer holds the story-flag rows (rmflags1126) and GameCube unit kinds: flag and unit-kind
# names are the GameCube game's naming, checked by their own owner
GC_FAMILY = re.compile(r"^(GSWF?|UNITKIND)_")


def h(tok):
    return hashlib.sha256(tok.encode()).hexdigest()[:16]


def main():
    root = sys.argv[1] if len(sys.argv) > 1 else rn.REPO
    rn.REPO = root
    names, data = set(), set()
    for line in open(os.path.join(root, rn.LINT_TXT), encoding="utf-8"):
        p = line.split()
        if len(p) == 2 and p[0] in ("n", "d"):
            (names if p[0] == "n" else data).add(p[1])
    bad = []
    keys = set()
    for rel in rn.git_files():
        if rel in SELF or not rel.endswith(rn.TEXT_EXT) or rel.startswith(rn.GC_DIRS):
            continue
        try:
            text = open(os.path.join(root, rel), encoding="utf-8", errors="replace").read()
        except OSError:
            continue
        if rel != rn.KEYS_INC and rel.startswith(("port/", "tests/")):
            keys |= set(k for k in rn.KEY.findall(text) if k[1] == "h")
        scope = rn.in_scope(rel)
        for a, b, comment in rn.spans(rel, text):
            for m in rn.TOK.finditer(text, a, b):
                t = m.group(0)
                if len(t) < 3 or GC_FAMILY.match(t):
                    continue
                hh = h(t)
                hit = (hh in names and (scope or SHAPED.search(t))) or (scope and not comment and hh in data)
                if hit:
                    bad.append("%s:%d: a remake name in plain text%s (write it as its key: tools/port/remake_names.py"
                               " --hash)" % (rel, text.count("\n", 0, m.start()) + 1,
                                             (", " + t) if os.environ.get("REMAKE_NAMES_LINT_ALL") else ""))
        for m in INLINE.finditer(text):
            bad.append("%s:%d: a note on the remake's script flow" % (rel, text.count("\n", 0, m.start()) + 1))
    try:
        have = set("#h" + x[2:-3] for x in re.findall(r"RN_KEY\((0x[0-9a-f]{16}ull)\)",
                                                       open(os.path.join(root, rn.KEYS_INC)).read()))
    except OSError:
        have = set()
    if have != keys:
        bad.append("%s: out of date (%d keys in the tree, %d listed): python -I tools/port/remake_names.py --keys" %
                   (rn.KEYS_INC, len(keys), len(have)))
    if bad:
        print("remake_names_lint: %d finding(s)" % len(bad))
        for b in (bad if os.environ.get("REMAKE_NAMES_LINT_ALL") else bad[:200]):
            print("  " + b)
        return 1
    print("remake_names_lint: OK (%d keys)" % len(keys))
    return 0


if __name__ == "__main__":
    sys.exit(main())
