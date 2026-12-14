#!/usr/bin/env python3
"""Which enemies' next move Turn order's enemy intent can tell (port/src/common/battle_order_pc.c), read from the
unit sources (rels/*/src/unit/unit_*.c) by the same rules the game applies to the scripts at run time:

  - the attack script (each one btlevtcmd_SetEventAttack sets) and every script it runs name one weapon, always as
    a literal (&weapon), never in a variable;
  - nothing in them draws lots (btlevtcmd_DrawLots, btlevtcmd_GetRandomValue, evt_sub_random);
  - before the weapon is named they call only kBefore's functions (read from the C file, so the two keep in step);
  - a script run from a variable is only a held item's (after btlevtcmd_EnemyItemUseCheck).

Prints a line a script: OK (its box shows the move) or -- and why not ("?"), then the count.
  battle_order_survey.py           every unit
  battle_order_survey.py --ok      the predictable ones only
"""
import glob
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
C_FILE = os.path.join(ROOT, "port", "src", "common", "battle_order_pc.c")
EVT = re.compile(r"EVT_BEGIN\((\w+)\)(.*?)EVT_END", re.S)
TOK = re.compile(r"\b(CALL|CALL_CHILD|SPAWN_EVENT|SPAWN_EVENT_GET_ID|RESTART_EVENT)\(([^\n]*)\)")
WEAPON_ARG = {"btlevtcmd_SamplingEnemy": 2, "btlevtcmd_ChoiceSamplingEnemy": 0, "btlevtcmd_WeaponAftereffect": 0,
              "btlevtcmd_CheckDamage": 3, "btlevtcmd_PreCheckDamage": 3, "btlevtcmd_PayWeaponCost": 1,
              "btlevtcmd_ResultACDefence": 1}
CHANCE = {"btlevtcmd_DrawLots", "btlevtcmd_GetRandomValue", "evt_sub_random"}


def before_list():
    src = open(C_FILE, encoding="utf-8").read()
    block = src[src.index("kBefore[] = {"):]
    block = block[:block.index("};")]
    return set(re.findall(r"\(const void\*\)(\w+)", block))


def survey():
    before = before_list()
    seen = {}
    for f in sorted(glob.glob(os.path.join(ROOT, "rels", "*", "src", "unit", "unit_*.c"))):
        name = os.path.basename(f)[5:-2]
        if name in seen:
            continue
        src = open(f, encoding="utf-8", errors="replace").read()
        scripts = {m.group(1): m.group(2) for m in EVT.finditer(src)}
        rows = []
        for attack in sorted(set(re.findall(r"btlevtcmd_SetEventAttack,\s*\w+,\s*PTR\(&?(\w+)\)", src))):
            st = {"committed": False, "weapons": set(), "why": [], "item": False, "visited": set()}

            def walk(s, depth):
                if s not in scripts or depth > 6:
                    st["why"].append("runs " + s)
                    return
                if s in st["visited"]:
                    return
                st["visited"].add(s)
                for kind, args in TOK.findall(scripts[s]):
                    a = [x.strip() for x in args.split(",")]
                    if kind == "CALL":
                        fn, rest = a[0], a[1:]
                        if fn in CHANCE:
                            st["why"].append("chance " + fn)
                        if fn == "btlevtcmd_EnemyItemUseCheck":
                            st["item"] = True
                        if fn in WEAPON_ARG:
                            i = WEAPON_ARG[fn]
                            if i < len(rest) and rest[i].startswith("PTR(&"):
                                st["weapons"].add(rest[i][5:-1])
                                st["committed"] = True
                            else:
                                st["why"].append("weapon in a variable")
                        elif not st["committed"] and fn not in before:
                            st["why"].append("reads " + fn)
                    else:
                        target = a[0]
                        if target.startswith("LW(") or target.startswith("LW"):
                            if not st["item"]:
                                st["why"].append("runs a variable")
                            continue
                        m = re.match(r"PTR\(&?(\w+)\)|&?(\w+)$", target)
                        nm = (m.group(1) or m.group(2)) if m else target
                        if nm != "subsetevt_confuse_flustered":
                            walk(nm, depth + 1)

            walk(attack, 0)
            if len(st["weapons"]) != 1:
                st["why"].append("%d weapons" % len(st["weapons"]))
            rows.append((attack, not st["why"], sorted(st["weapons"]), sorted(set(st["why"]))))
        seen[name] = rows
    return seen


def main():
    only_ok = "--ok" in sys.argv[1:]
    n = 0
    for name, rows in sorted(survey().items()):
        for attack, ok, weapons, why in rows:
            n += ok
            if ok or not only_ok:
                print("%s %-28s %-26s %s" % ("OK" if ok else "--", name, attack,
                                              ",".join(weapons) if ok else "; ".join(why)[:160]))
    print("predictable scripts:", n)


if __name__ == "__main__":
    main()
