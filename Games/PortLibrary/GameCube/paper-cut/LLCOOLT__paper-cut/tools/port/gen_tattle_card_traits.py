#!/usr/bin/env python3
"""Generate port/src/common/tattle_card_traits_gen.c: each enemy kind's card abilities for Tattle cards 2.0
(port/src/aurora/cards_stage_aurora.c), read from the decomp's own battle units as gen_tattle_cards.py reads
their numbers (the same files, the same first-found order):

  Spiky   a part's COUNTER_ATTR_TOP_SPIKY / FRONT_SPIKY / PREEMPTIVE_FRONT_SPIKY
  Shock   COUNTER_ATTR_ELECTRIC, an ELEMENT_ELECTRIC weapon or one with an electricChance
  Flying  a part that is PART_ATTR_WINGED
  Fiery   COUNTER_ATTR_FIERY, an ELEMENT_FIRE weapon or one with a burnChance
  Icy     COUNTER_ATTR_ICY, an ELEMENT_ICE weapon or one with a freezeChance
  Sleepy  a weapon with a sleepChance, stopChance or dizzyChance
  Poison  COUNTER_ATTR_POISON or a weapon with a poisonChance
  Charge  a weapon with a chargeStrength
  Fade    PART_ATTR_EVASIVE, or a weapon with a dodgyChance or invisibleChance
  Pierce  a weapon with SPECIAL_PIERCES_DEFENSE
  Blast   an ELEMENT_EXPLOSION weapon or COUNTER_ATTR_EXPLOSIVE

  gen_tattle_card_traits.py           write the table
  gen_tattle_card_traits.py --check   fail if it is out of date
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_tattle_cards as g  # noqa: E402

OUT = os.path.join(g.ROOT, "port", "src", "common", "tattle_card_traits_gen.c")
TRAITS = ["SPIKY", "SHOCK", "FLYING", "FIERY", "ICY", "SLEEPY", "POISON", "CHARGE", "FADE", "PIERCE", "BLAST"]
# a weapon's fields after targetWeightFlags, in order (battle_database_common.h)
CHANCES = ["sleepChance", "sleepTime", "stopChance", "stopTime", "dizzyChance", "dizzyTime", "poisonChance",
           "poisonTime", "poisonStrength", "confuseChance", "confuseTime", "electricChance", "electricTime",
           "dodgyChance", "dodgyTime", "burnChance", "burnTime", "freezeChance", "freezeTime", "sizeChangeChance",
           "sizeChangeTime", "sizeChangeStrength", "atkChangeChance", "atkChangeTime", "atkChangeStrength",
           "defChangeChance", "defChangeTime", "defChangeStrength", "allergicChance", "allergicTime", "ohkoChance",
           "chargeStrength", "fastChance", "fastTime", "slowChance", "slowTime", "frightChance", "galeForceChance",
           "paybackTime", "holdFastTime", "invisibleChance", "invisibleTime"]


def weapon_fields(body):
    """the status chances of one weapon initializer (0 for a field it doesn't reach)"""
    at = body.find("// targetWeightFlags")
    out = dict.fromkeys(CHANCES, 0)
    if at < 0:
        return out
    rest = body[body.index("\n", at) + 1:]
    rest = rest.split("pad_AE")[0]
    words = []
    for line in rest.splitlines():
        line = line.split("//")[0]
        words += [w.strip() for w in line.replace("{", ",").replace("}", ",").split(",") if w.strip()]
    for name, w in zip(CHANCES, words):
        try:
            out[name] = int(w, 0)
        except ValueError:
            out[name] = 0
    return out


def scan(path, enum):
    text = g.us_lines(open(path, encoding="utf-8", errors="replace").read())
    t = set()
    if re.search(r"COUNTER_ATTR_(TOP_SPIKY|FRONT_SPIKY|PREEMPTIVE_FRONT_SPIKY)", text):
        t.add("SPIKY")
    if "COUNTER_ATTR_ELECTRIC" in text:
        t.add("SHOCK")
    if "COUNTER_ATTR_FIERY" in text:
        t.add("FIERY")
    if "COUNTER_ATTR_ICY" in text:
        t.add("ICY")
    if "COUNTER_ATTR_POISON" in text:
        t.add("POISON")
    if re.search(r"COUNTER_ATTR_(VOLATILE_)?EXPLOSIVE", text):
        t.add("BLAST")
    if "PART_ATTR_WINGED" in text:
        t.add("FLYING")
    if "PART_ATTR_EVASIVE" in text:
        t.add("FADE")
    for m in re.finditer(r"BattleWeapon \w+ = \{(.*?)\n\};", text, re.S):
        body = m.group(1)
        f = weapon_fields(body)
        if "ELEMENT_ELECTRIC" in body or f["electricChance"] > 0:
            t.add("SHOCK")
        if "ELEMENT_FIRE" in body or f["burnChance"] > 0:
            t.add("FIERY")
        if "ELEMENT_ICE" in body or f["freezeChance"] > 0:
            t.add("ICY")
        if f["sleepChance"] > 0 or f["stopChance"] > 0 or f["dizzyChance"] > 0:
            t.add("SLEEPY")
        if f["poisonChance"] > 0:
            t.add("POISON")
        if f["chargeStrength"] > 0:
            t.add("CHARGE")
        if f["dodgyChance"] > 0 or f["invisibleChance"] > 0:
            t.add("FADE")
        if "SPECIAL_PIERCES_DEFENSE" in body:
            t.add("PIERCE")
        if "ELEMENT_EXPLOSION" in body:
            t.add("BLAST")
    found = []
    for m in re.finditer(r"\nBattleUnitKind (\w+) = \{(.*?)\n\};", text, re.S):
        v = g.values(m.group(2))
        if not v:
            continue
        kind = g.number(v[0], enum)
        if kind is None or kind <= 0:
            continue
        found.append((kind, t))
    return found


def main():
    enum = g.unit_enum()
    files = []
    for area in sorted(os.listdir(os.path.join(g.ROOT, "rels"))):
        d = os.path.join(g.ROOT, "rels", area, "src", "unit")
        if os.path.isdir(d):
            files += [(area, os.path.join(d, f)) for f in sorted(os.listdir(d)) if f.endswith(".c")]
    d = os.path.join(g.ROOT, "src", "unit")
    files += [("dol", os.path.join(d, f)) for f in sorted(os.listdir(d)) if f.endswith(".c")]

    def rank(area):
        return g.AREA_ORDER.index(area) if area in g.AREA_ORDER else len(g.AREA_ORDER) - 2

    files.sort(key=lambda af: (rank(af[0]), af[1]))
    best = {}
    for area, path in files:
        for kind, t in scan(path, enum):
            if kind not in best:
                best[kind] = t
    names = {v: k for k, v in enum.items()}
    lines = [
        "/* Generated by tools/port/gen_tattle_card_traits.py from the decomp's battle units: do not edit. */",
        "/* Each enemy kind's Tattle card abilities (port/include/port/party.h, PORT_CARD_TRAIT_*). */",
        '#include "port/party.h"',
        "",
        "const PortCardTraits gPortCardTraits[] = {",
    ]
    for kind in sorted(best):
        t = best[kind]
        if not t:
            continue
        mask = " | ".join("PORT_CARD_TRAIT_" + x for x in TRAITS if x in t)
        lines.append("    {%d, %s}, /* %s */" % (kind, mask, names.get(kind, "?")))
    lines += ["};", "const int gPortCardTraitsCount = (int)(sizeof(gPortCardTraits) / sizeof(gPortCardTraits[0]));",
              ""]
    text = "\n".join(lines)
    if "--check" in sys.argv:
        old = open(OUT, encoding="utf-8").read().replace("\r\n", "\n") if os.path.exists(OUT) else ""
        if old != text:
            print("tattle_card_traits_gen.c is out of date: run tools/port/gen_tattle_card_traits.py")
            return 1
        return 0
    with open(OUT, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("%d kinds with abilities" % sum(1 for k in best if best[k]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
