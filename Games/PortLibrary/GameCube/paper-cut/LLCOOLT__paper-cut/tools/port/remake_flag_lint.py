#!/usr/bin/env python3
"""Fails when a table of the remake's story flags comes back into the tree.

The pairs of GameCube story flags and words with the remake's are made on the player's device, from their own
remake files, when the bridge table is prepared (port/src/common/remake_bridge_build_pc.c flagRules). What stays
committed are our own rules (port/src/common/remake_flag_rules.inc, port/src/common/remake_3d_staterules.inc), and
those name only GameCube things in the clear: GameCube flag, word and item names (include/evt/evt_story.h,
include/mario/mario_pouch.h), GameCube rooms, record names and EVT function names the GameCube scripts use (rels/),
and numbers that are distances between GameCube flag numbers. A remake name appears only as a one-way key ("#h" +
the 64-bit FNV-1a of the name), matched on the player's machine against the names in their own files. This check is
run by ctest (remake_flag_lint) and can be run by hand:

    python tools/port/remake_flag_lint.py [repo root]

It fails on:
  1. a committed flag-pair table: remake_3d_flagpairs.inc or any *flagpairs* file, a REMAKE_FLAGPAIR row anywhere;
  2. story-flag or word rows (categories 11 and 12) in the bridge's committed layer (remake_bridge_keys.inc);
  3. a remake name in the clear in the state rules (remake_3d_staterules.inc): a name in its strings that is not a
     GameCube flag, word or item name, a room, one of the rules' own words, or a one-way key;
  4. a rule in remake_flag_rules.inc that names something the GameCube does not have: a flag or word name not in
     evt_story.h, a room with no GameCube source, a record name or function its GameCube room never names; a 'K'
     rule whose a is not a one-way key;
  5. the tattle flags' remake prefix in the clear anywhere in port/ or tools/.
"""
import os
import re
import subprocess
import sys

KEYS = "port/src/common/remake_bridge_keys.inc"
RULES = "port/src/common/remake_flag_rules.inc"
STATERULES = "port/src/common/remake_3d_staterules.inc"
HKEY = re.compile(r"#h[0-9a-f]{16}")
TOK = re.compile(r"[A-Za-z_][A-Za-z0-9_]*(?:::[A-Za-z_][A-Za-z0-9_]*)*")
OWN_WORDS = {"Peach", "Koopa", "always", "phi", "seq"}  # (the rules' own words: the GameCube player, the reader's)
TATTLE_KEY = "#hd2da942a2ef3fb5f"  # (the tattle flags' remake prefix, by its one-way key)


def rkey(name):
    h = 0xCBF29CE484222325
    for c in name.encode():
        h = ((h ^ c) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return "#h%016x" % h
RULE = re.compile(r'^RB_FLAGRULE\((\d+), "([^"]*)", \'(.)\', "([^"]*)", "([^"]*)", (-?\d+), "([^"]*)", (\d+), '
                  r'"([^"]*)"\)$')


def tracked(root):
    try:
        out = subprocess.run(["git", "-C", root, "ls-files"], capture_output=True, text=True, check=True).stdout
        return out.splitlines()
    except (OSError, subprocess.CalledProcessError):
        return []


def read(root, rel):
    try:
        with open(os.path.join(root, rel), encoding="utf-8", errors="replace") as f:
            return f.read()
    except OSError:
        return None


def gc_names(root):
    st = read(root, "include/evt/evt_story.h") or ""
    return set(re.findall(r"^\s*(GSWF?_[A-Z0-9_]+)\b", st, re.M))


def gc_items(root):
    t = read(root, "include/mario/mario_pouch.h") or ""
    return set(re.findall(r"^\s*(ITEM_[A-Z0-9_]+)\b", t, re.M))


def gc_sources(root):
    """GameCube room / file stem -> its source (rels/<area>/src/**/<stem>.c)"""
    out = {}
    rels = os.path.join(root, "rels")
    for area in sorted(os.listdir(rels)) if os.path.isdir(rels) else ():
        sd = os.path.join(rels, area, "src")
        for dp, dn, fn in os.walk(sd):
            for n in fn:
                if n.endswith(".c"):
                    with open(os.path.join(dp, n), encoding="utf-8", errors="replace") as f:
                        out[n[:-2]] = out.get(n[:-2], "") + f.read()
    return out


def main():
    root = os.path.abspath(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(__file__), "..", ".."))
    fails = []
    files = tracked(root)
    for rel in files:
        if "flagpairs" in os.path.basename(rel).lower() and os.path.exists(os.path.join(root, rel)):
            fails.append("%s: a committed flag-pair table" % rel)
    for rel in files:
        if rel.endswith((".c", ".cpp", ".h", ".inc", ".py")) and rel != "tools/port/remake_flag_lint.py":
            t = read(root, rel)
            if t is not None and "REMAKE_FLAGPAIR" in t:
                fails.append("%s: REMAKE_FLAGPAIR rows (a flag-pair table)" % rel)
    keys = read(root, KEYS) or ""
    for i, line in enumerate(keys.split("\n"), 1):
        if re.match(r"^RB_ROW\((11|12),", line):
            fails.append("%s:%d: a story-flag/word row in the committed layer" % (KEYS, i))
    names = gc_names(root)
    clear = names | gc_items(root) | OWN_WORDS
    st = read(root, STATERULES)
    if st is None:
        fails.append("%s: missing" % STATERULES)
        st = ""
    for i, line in enumerate(st.split("\n"), 1):
        if not line.startswith("REMAKE_"):
            continue
        for lit in re.findall(r'"((?:[^"\\]|\\.)*)"', line):
            for tok in TOK.findall(HKEY.sub(" ", lit)):
                if tok not in clear and not re.fullmatch(r"[a-z]{3}_\d\d", tok):
                    fails.append("%s:%d: %s in the clear (not a GameCube name: a remake name goes by its key)"
                                 % (STATERULES, i, tok))
    for rel in files:  # (the tattle prefix: its key's name, by the words of GSWF_ names around it)
        if rel.startswith(("port/", "tools/")) and rel.endswith((".c", ".cpp", ".h", ".inc", ".py")) and \
                rel != "tools/port/remake_flag_lint.py":
            t = read(root, rel) or ""
            for m in re.finditer(r"GSWF_[A-Z0-9]+_[A-Z0-9]+_", t):
                if rkey(m.group(0)) == TATTLE_KEY:
                    fails.append("%s: the tattle flags' remake prefix in the clear" % rel)
                    break
    src = gc_sources(root)
    rules = read(root, RULES)
    if rules is None:
        fails.append("%s: missing" % RULES)
        rules = ""
    n = 0
    for i, line in enumerate(rules.split("\n"), 1):
        if not line.startswith("RB_FLAGRULE("):
            continue
        n += 1
        m = RULE.match(line)
        if m is None:
            fails.append("%s:%d: not a rule row" % (RULES, i))
            continue
        cat, key, kind, a, b = int(m.group(1)), m.group(2), m.group(3), m.group(4), m.group(5)
        for tok in re.findall(r"\bGSWF?_[A-Za-z0-9_]+", line):
            if tok not in names:
                fails.append("%s:%d: %s is not a GameCube flag or word name" % (RULES, i, tok))
        if cat not in (11, 12):
            fails.append("%s:%d: category %d" % (RULES, i, cat))
        if key.split("+")[0] not in names:
            fails.append("%s:%d: key %s is not a GameCube name" % (RULES, i, key))
        if kind == "R":
            if a not in src:
                fails.append("%s:%d: room %s has no GameCube source" % (RULES, i, a))
            elif '"%s"' % b not in src[a]:
                fails.append("%s:%d: record %s is not named by GameCube %s" % (RULES, i, b, a))
        elif kind in "FSU":
            if a not in src or not re.search(r"EVT_BEGIN\(%s\)" % re.escape(b), src[a]):
                fails.append("%s:%d: %s::%s is not a GameCube EVT function" % (RULES, i, a, b))
        elif kind in "DNT":
            if a.split("+")[0] not in names:
                fails.append("%s:%d: anchor %s is not a GameCube name" % (RULES, i, a))
        elif kind == "K":
            if not re.fullmatch(r"#h[0-9a-f]{16}", a):
                fails.append("%s:%d: a 'K' rule's a is not a one-way key" % (RULES, i))
        elif kind not in "XH":
            fails.append("%s:%d: unknown kind %s" % (RULES, i, kind))
    for f in fails:
        print("remake_flag_lint: " + f)
    print("remake_flag_lint: %d rules checked, %d problems" % (n, len(fails)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
