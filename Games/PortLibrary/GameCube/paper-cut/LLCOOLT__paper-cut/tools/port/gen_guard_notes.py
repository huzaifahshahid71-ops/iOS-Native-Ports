#!/usr/bin/env python3
"""Generate port/src/common/guard_notes_gen.c: the Tattle Log's Guard notes' move names (port/include/port/
guard_notes.h), from the decomp's own battle units (rels/*/src/unit/*.c, src/unit/*.c) and the names in
tools/port/guard_notes_names.txt.

Each enemy weapon (a BattleWeapon defined in a unit file) is a move of every enemy kind that file defines. At run
time the game knows only the weapon an enemy attacks with, so a move is told by a signature of the weapon's
numbers, the same here as guard_notes_pc.c's portGuardNotesSignature: its HP and FP damage (the default power
function's number; -1 another function, -2 none), whether it can be Superguarded, its element, damage pattern,
action-command level and accuracy, and its 46 status bytes (sleepChance .. fpRegenStrength). #if blocks are read
as the US release builds them (VERSION_US), as gen_tattle_cards.py does; a move whose numbers differ on another
release falls back to a plain description there.

A row: kind, signature, the move's English name (a portTr key; its words are Paper Cut's own: the game never
names its foes' moves). Two weapons of one kind with the same signature are one move to the notes: their names
must then agree (the names file gives both the same name), or this fails.

  gen_guard_notes.py           write the table
  gen_guard_notes.py --check   fail if it is out of date (or a weapon has no name)
  gen_guard_notes.py --dump    list every enemy weapon: file, kinds, symbol, numbers, its name
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gen_tattle_cards import unit_enum, us_lines  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "port", "src", "common", "guard_notes_gen.c")
NAMES = os.path.join(ROOT, "tools", "port", "guard_notes_names.txt")

ELEMENTS = {"ELEMENT_NORMAL": 0, "ELEMENT_FIRE": 1, "ELEMENT_ICE": 2, "ELEMENT_EXPLOSION": 3, "ELEMENT_ELECTRIC": 4}
FIELDS = ["name", "icon", "pad_06", "itemId", "description", "baseAccuracy", "baseFpCost", "baseSpCost",
          "superguardsAllowed", "reserved_14", "stylishCommandMultiplier", "reserved_19", "bingoSlotChance",
          "reserved_1B", "hpDamageFn", "hpDamageWork", "fpDamageFn", "fpDamageWork", "targetClassFlags",
          "targetPropertyFlags", "element", "damagePattern", "acLevel", "reserved_6F", "acHelpMsg", "special",
          "counterResistFlags", "targetWeightFlags"] + ["status%d" % i for i in range(46)] + [
          "pad_AE", "attackEvtScript", "stageEffectRates"]
# player-side weapons defined in unit files (the partners' own, a few enemy copies of them): not foes' moves
SKIP = re.compile(r"^(partyWeapon_|_lec_weapon|lec_weapon|test_attack)")


def items(body):
    """the initializer's top-level items, comments out; a brace group is one item (its inner items listed)"""
    body = re.sub(r"//[^\n]*", "", body)
    body = re.sub(r"/\*.*?\*/", "", body, flags=re.S)
    out, depth, cur = [], 0, ""
    for ch in body:
        if ch == "{":
            depth += 1
            if depth == 1:
                cur = ""
                continue
        if ch == "}":
            depth -= 1
            if depth == 0:
                out.append([x.strip() for x in cur.split(",") if x.strip()])
                cur = None
                continue
        if depth == 0 and ch == ",":
            if cur is not None and cur.strip():
                out.append(cur.strip())
            cur = ""
            continue
        if cur is None:
            cur = ""
        cur += ch
    if cur is not None and cur.strip():
        out.append(cur.strip())
    return out


def flag_enums():
    """the weapon flags' names (battle_database_common.h's enums: SPECIAL_, TARGET_CLASS_, TARGET_PROP_,
    COUNTER_RESIST_, TARGET_WEIGHT_) and values"""
    text = open(os.path.join(ROOT, "include", "battle", "battle_database_common.h"), encoding="utf-8").read()
    out = {}
    for m in re.finditer(r"^\s*((?:SPECIAL|TARGET_CLASS|TARGET_PROP|COUNTER_RESIST|TARGET_WEIGHT)_\w+)\s*=\s*([^,/]+)",
                         text, re.M):
        expr = m.group(2).strip()
        expr = re.sub(r"\b([A-Z_][A-Z0-9_]+)\b", lambda k: str(out.get(k.group(1), 0)), expr)
        try:
            out[m.group(1)] = int(eval(expr.replace("u", "").replace("U", ""), {}, {}))
        except Exception:
            pass
    return out


FLAGS = None


def num(word):
    global FLAGS
    if isinstance(word, list):
        return None
    w = word.strip()
    if w in ELEMENTS:
        return ELEMENTS[w]
    if FLAGS is None:
        FLAGS = flag_enums()
    if re.fullmatch(r"[A-Z_0-9|\s]+", w) and any(p in FLAGS for p in [x.strip() for x in w.split("|")]):
        total = 0
        for part in w.split("|"):
            part = part.strip()
            if part in FLAGS:
                total |= FLAGS[part]
            else:
                v = num(part) if part != w else None
                if v is None:
                    return None
                total |= v
        return total
    if w in ("NULL", "FALSE"):
        return 0
    if w == "TRUE":
        return 1
    try:
        return int(w, 0)
    except ValueError:
        try:
            return int(float(w.rstrip("fF")))
        except ValueError:
            return None


def power(fn, work):
    if fn == "NULL":
        return -2
    if fn == "weaponGetPowerDefault":
        v = num(work[0]) if work else 0
        return v if v is not None else -1
    return -1


def signature(f):
    """the weapon's numbers in portGuardNotesSignature's order, or None when one isn't a plain number"""
    vals = [power(f["hpDamageFn"], f["hpDamageWork"]), power(f["fpDamageFn"], f["fpDamageWork"])]
    for k in ("superguardsAllowed", "element", "damagePattern", "acLevel", "baseAccuracy", "targetClassFlags",
              "targetPropertyFlags", "special", "counterResistFlags", "targetWeightFlags"):
        vals.append(num(f[k]))
    vals += [num(f["status%d" % i]) for i in range(46)]
    rates = f["stageEffectRates"]
    vals += [num(x) for x in rates] + [0] * (12 - len(rates)) if isinstance(rates, list) else [None]
    if any(v is None for v in vals):
        return None
    return vals


def fnv(vals):
    """FNV-1a over each value as 4 little-endian bytes (portGuardNotesSignature's)"""
    h = 0x811C9DC5
    for v in vals:
        v &= 0xFFFFFFFF
        for i in range(4):
            h ^= (v >> (8 * i)) & 0xFF
            h = (h * 0x01000193) & 0xFFFFFFFF
    return h


def scan(path, enum):
    text = us_lines(open(path, encoding="utf-8", errors="replace").read())
    kinds = []
    for m in re.finditer(r"\nBattleUnitKind (\w+) = \{(.*?)\n\};", text, re.S):
        first = items(m.group(2))[0]
        k = num(first) if not isinstance(first, list) else None
        if k is None and isinstance(first, str):
            k = enum.get(first.strip())
        if k is not None and k > 0:
            kinds.append(k)
    weapons = []
    for m in re.finditer(r"\n(?:static )?BattleWeapon (\w+) = \{(.*?)\n\};", text, re.S):
        sym = m.group(1)
        if SKIP.match(sym):
            continue
        it = items(m.group(2))
        if len(it) != len(FIELDS):
            print("%s: %s has %d items, not %d" % (path, sym, len(it), len(FIELDS)), file=sys.stderr)
            continue
        f = dict(zip(FIELDS, it))
        weapons.append((sym, f))
    return kinds, weapons


def read_names():
    names = {}
    if not os.path.exists(NAMES):
        return names
    for line in open(NAMES, encoding="utf-8"):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        sym, _, name = line.partition("=")
        names[sym.strip()] = name.strip()
    return names


def main():
    enum = unit_enum()
    kind_names = {v: k for k, v in enum.items()}
    names = read_names()
    files = []
    for area in sorted(os.listdir(os.path.join(ROOT, "rels"))):
        d = os.path.join(ROOT, "rels", area, "src", "unit")
        if os.path.isdir(d):
            files += [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith(".c")]
    d = os.path.join(ROOT, "src", "unit")
    files += [os.path.join(d, f) for f in sorted(os.listdir(d)) if f.endswith(".c")]

    rows = {}  # (kind, sig) -> (name, symbol, file)
    missing, clashes, unsigned = [], [], []
    dump = "--dump" in sys.argv
    for path in files:
        rel = os.path.relpath(path, ROOT).replace("\\", "/")
        kinds, weapons = scan(path, enum)
        if not kinds:
            continue
        for sym, f in weapons:
            sig = signature(f)
            name = names.get(sym)
            if dump:
                print("%-44s %-46s dmg=%s sg=%s el=%s st=%s | %s" % (
                    rel.split("/src/unit/")[-1], sym, f["hpDamageWork"][0] if f["hpDamageFn"] != "NULL" else "-",
                    f["superguardsAllowed"], f["element"],
                    ",".join("%d:%s" % (i, f["status%d" % i]) for i in range(46) if f["status%d" % i] not in ("0",)),
                    name or "?"))
            if name is None:
                missing.append(sym)
                continue
            if name == "-":  # (not a foe's move on Mario's side: a heal, a charge, a stand-in)
                continue
            if sig is None:
                unsigned.append(sym)
                continue
            h = fnv(sig)
            for k in kinds:
                key = (k, h)
                if key in rows and rows[key][0] != name:
                    clashes.append("%s: %s (%s) and %s (%s)" % (kind_names.get(k, k), rows[key][1], rows[key][0],
                                                                sym, name))
                    continue
                rows.setdefault(key, (name, sym, rel))
    if dump:
        return 0
    problems = 0
    for sym in sorted(set(missing)):
        print("no name for %s (tools/port/guard_notes_names.txt)" % sym, file=sys.stderr)
        problems += 1
    for c in sorted(set(clashes)):
        print("same numbers, different names: %s" % c, file=sys.stderr)
        problems += 1
    for sym in sorted(set(unsigned)):
        print("note: %s's numbers aren't plain (left to the plain description)" % sym, file=sys.stderr)
    lines = [
        "/* Generated by tools/port/gen_guard_notes.py from the decomp's battle units and"
        " tools/port/guard_notes_names.txt: do not edit. */",
        "/* Each foe kind's moves: the weapon's signature (portGuardNotesSignature) and the move's English name"
        " (port/include/port/guard_notes.h). */",
        '#include "port/guard_notes.h"',
        "",
        "const PortGuardNoteName gPortGuardNoteNames[] = {",
    ]
    for (k, h) in sorted(rows):
        name, sym, rel = rows[(k, h)]
        lines.append('    {%d, 0x%08Xu, "%s"}, /* %s: %s */' % (k, h, name.replace('"', '\\"'), kind_names.get(k, "?"),
                                                            sym))
    lines += ["};",
              "const int gPortGuardNoteNamesCount = (int)(sizeof(gPortGuardNoteNames) / sizeof(gPortGuardNoteNames[0]));",
              ""]
    text = "\n".join(lines)
    if "--check" in sys.argv:
        old = open(OUT, encoding="utf-8").read().replace("\r\n", "\n") if os.path.exists(OUT) else ""
        if old != text or problems:
            print("guard_notes_gen.c is out of date: run tools/port/gen_guard_notes.py")
            return 1
        return 0
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("%d moves of %d kinds" % (len(rows), len(set(k for k, _ in rows))))
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
