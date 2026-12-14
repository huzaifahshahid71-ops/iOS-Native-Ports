#!/usr/bin/env python3
"""The battle maker's catalog (port/src/aurora/battle_maker_catalog.inc) from the decomp's own battle databases.

For each of the battle puzzles' places (port/src/aurora/puzzles_aurora.c kAreas, in its order), the entries of
the area's btlsetup_<area>_tbl that are ordinary battles (their music BGM_ZAKO_BATTLE*: a battle Mario can run
from, not a boss's), each with the enemy kinds of its first group, and the kinds its groups hold. Read from
rels/<area>/src/data/battle/battle_database_<area>.c and the areas' unit files: source in this repository, no
disc data. The game checks the catalog against the real table when a made battle starts (battle_maker_aurora.c).

  python tools/port/gen_battle_maker.py          write it
  python tools/port/gen_battle_maker.py --check  exit 1 if it would change
"""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, 'port', 'src', 'aurora', 'battle_maker_catalog.inc')
AREAS = ['tik', 'hei', 'gon', 'gor', 'jin', 'mri', 'dou', 'muj', 'eki', 'rsh', 'bom', 'moo', 'aji', 'gra', 'pik',
         'las']
MAX_FOES = 5


def read(path):
    with open(path, encoding='utf-8', errors='replace') as f:
        return f.read()


def unitEnum():
    """UNIT_* names to their numbers (include/battle/battle_unit.h's BattleUnitType)."""
    text = read(os.path.join(ROOT, 'include', 'battle', 'battle_unit.h'))
    m = re.search(r'typedef enum BattleUnitType[^{]*\{(.*?)\} BattleUnitType;', text, re.S)
    if m is None:
        sys.exit('gen_battle_maker: no BattleUnitType in battle_unit.h')
    names, value = {}, -1
    for line in m.group(1).splitlines():
        line = line.split('//')[0].strip().rstrip(',')
        if not line:
            continue
        mm = re.match(r'(UNIT_\w+)(?:\s*=\s*(\w+))?$', line)
        if mm is None:
            continue
        if mm.group(2) is not None:
            value = int(mm.group(2), 0) if mm.group(2)[0].isdigit() else names[mm.group(2)]
        else:
            value += 1
        names[mm.group(1)] = value
    return names


def unitTypes(area, enum):
    """unit_<x> symbols defined for the area to their BattleUnitType numbers."""
    out = {}
    for d in (os.path.join(ROOT, 'rels', area, 'src', 'unit'), os.path.join(ROOT, 'src', 'battle', 'unit')):
        if not os.path.isdir(d):
            continue
        for name in sorted(os.listdir(d)):
            if not name.endswith('.c'):
                continue
            for m in re.finditer(r'^BattleUnitKind (unit_\w+) = \{\s*(\w+),', read(os.path.join(d, name)), re.M):
                v = m.group(2)
                if m.group(1) not in out:
                    out[m.group(1)] = int(v, 0) if v[0].isdigit() else enum.get(v, -1)
    return out


def banned(kind):
    """The tutorial's units (UNIT_TUTORIAL_GOOMBELLA .. UNIT_TUTORIAL_FRANKLY_B4) and Mario's side's."""
    return 0xB1 <= kind <= 0xB4 or kind >= 0xDE


def catalog(area, enum):
    path = os.path.join(ROOT, 'rels', area, 'src', 'data', 'battle', 'battle_database_%s.c' % area)
    if not os.path.exists(path):
        return [], []  # (no battles of its own: not offered)
    text = read(path)
    types = unitTypes(area, enum)
    parties = {}
    for m in re.finditer(r'^BattleUnitSetup (\w+)\[\] = \{(.*?)^\};', text, re.M | re.S):
        kinds = []
        for u in re.finditer(r'&(unit_\w+), // unitKindParams\s*(-?\d+), // alliance', m.group(2)):
            if int(u.group(2)) == 1 and types.get(u.group(1), -1) > 0:
                kinds.append(types[u.group(1)])
        parties[m.group(1)] = kinds
    groups = {}
    for m in re.finditer(r'^BattleGroupSetup (\w+) = \{\s*(\d+), // numEnemies\s*(\w+), // enemyData', text, re.M):
        groups[m.group(1)] = parties.get(m.group(3), [])[:int(m.group(2))]
    selects = {}
    for m in re.finditer(r'^NpcBattleSelect (\w+)\[\] = \{(.*?)^\};', text, re.M | re.S):
        selects[m.group(1)] = [groups.get(g, []) for g in re.findall(r'\{\d+, &(\w+),', m.group(2))]
    m = re.search(r'^NpcSetupBattleInfo btlsetup_%s_tbl\[\] = \{(.*?)^\};' % area, text, re.M | re.S)
    if m is None:
        sys.exit('gen_battle_maker: no btlsetup_%s_tbl' % area)
    entries = re.findall(r'(\w+|NULL), // select\n.*?(?:"(\w*)"|NULL), // bgmName', m.group(1), re.S)
    stages, pool = [], []
    for i, (sel, bgm) in enumerate(entries):
        if sel == 'NULL' or not bgm.startswith('BGM_ZAKO_BATTLE') or not selects.get(sel):
            continue
        if any(banned(k) for g in selects[sel] for k in g):
            continue  # (the prologue's lesson with Frankly: its scripted units)
        first = selects[sel][0][:MAX_FOES]
        if not first:
            continue
        stages.append((i, first))
        for g in selects[sel]:
            for k in g:
                if k not in pool:
                    pool.append(k)
    return stages, sorted(pool)


def generate():
    enum = unitEnum()
    lines = ['/* The battle maker\'s catalog: generated by tools/port/gen_battle_maker.py from the decomp\'s battle',
             ' * databases (rels/<area>/src/data/battle). Do not edit: run the script. */', '']
    for area in AREAS:
        stages, pool = catalog(area, enum)
        lines.append('static const MadeStage kStages_%s[] = {' % area)
        for i, kinds in stages:
            lines.append('    {%d, %d, {%s}},' % (i, len(kinds), ', '.join(str(k) for k in kinds)))
        if not stages:
            lines.append('    {-1, 0, {0}},')
        lines.append('};')
        lines.append('static const short kKinds_%s[] = {%s};' % (area, ', '.join(str(k) for k in pool) or '0'))
    lines.append('')
    lines.append('static const MadeArea kCatalog[%d] = {' % len(AREAS))
    for area in AREAS:
        stages, pool = catalog(area, enum)
        lines.append('    {"%s", kStages_%s, %d, kKinds_%s, %d},' % (area, area, len(stages), area, len(pool)))
    lines.append('};')
    return '\n'.join(lines) + '\n'


def main():
    text = generate()
    old = read(OUT) if os.path.exists(OUT) else ''
    if '--check' in sys.argv:
        if old != text:
            print('gen_battle_maker: %s is out of date: run tools/port/gen_battle_maker.py' % OUT)
            return 1
        print('gen_battle_maker: up to date')
        return 0
    with open(OUT, 'w', encoding='utf-8', newline='\n') as f:
        f.write(text)
    print('gen_battle_maker: wrote', OUT)
    return 0


if __name__ == '__main__':
    sys.exit(main())
