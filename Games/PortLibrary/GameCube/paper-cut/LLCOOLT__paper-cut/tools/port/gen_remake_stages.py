#!/usr/bin/env python3
"""Remake maps, battle stages: writes port/src/common/remake_3d_stages.inc, the GameCube side only.

The remake builds each battle stage as the theatre (map/battle/bti_0N.bfres) plus separate set pieces (mobj/battle/
Mobj_*_btl.bfres) that its own tables place: data/battle/dispos/<area>/data_BattleDispos.elf, one record per piece
(its name: its layer A1/A2/B/C/X, side, model and a number; a place in GameCube units) in stages that follow
the GameCube's <area>_btlstage_data order (each names the GameCube stage map, "//stg_01_4"). The game pairs every
GameCube stage with the remake's stage of its area and, inside it, every remake piece with the GameCube stage object
it stands for (same layer, nearest) or, when the remake added it, the nearest GameCube object of its layer to move
with, on the device from the player's files (port/settings/hd/remake_3d_stage_pair.h). The table written here holds
only what the decomp says (rels/*/battle_database_*.c): each GameCube stage, its objects, their layers and places,
and the enemy groups fought on it. Nothing of the remake's is committed.

  python tools/port/gen_remake_stages.py [--check]                  # the GameCube table (no remake files needed)
  python tools/port/gen_remake_stages.py --root <the remake folder> --pairs FILE [--report FILE]
      # dev only: the pairing the device makes, in the old REMAKE_STAGE/REMAKE_PIECE form (a local file, never
      # committed), to compare with the game's $TTYD_REMAKE_STAGE_DUMP
"""
import argparse
import math
import os
import re
import struct
import sys
from compression import zstd

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(REPO, 'port', 'src', 'common', 'remake_3d_stages.inc')

LAYERS = {0: 'A1', 1: 'A2', 2: 'B', 3: 'C'}
MAX_AT = 60.0  # GameCube units: a pair further apart keeps the remake's place (a guess, by eye on the reports)


# ---------------------------------------------------------------------------------------- the GameCube side ---

def preprocess(text, version=3):
    """keeps the lines a US (VERSION 3) PC build compiles: #if VERSION <op> VERSION_X, #ifdef TARGET_PC, #else"""
    vers = {'VERSION_DEMO_US': 0, 'VERSION_DEMO_JP': 1, 'VERSION_JP': 2, 'VERSION_US': 3, 'VERSION_DEMO_US2': 4,
            'VERSION_DEMO_EU': 5, 'VERSION_EU': 6}
    out, stack = [], []
    for line in text.split('\n'):
        s = line.strip()
        m = re.match(r'#if\s+VERSION\s*(<=|>=|==|<|>|!=)\s*(\w+)', s)
        if m:
            v = vers[m.group(2)]
            ok = eval('%d %s %d' % (version, m.group(1), v))
            stack.append([ok, ok])
            continue
        if s.startswith('#ifdef TARGET_PC') or s.startswith('#if defined(TARGET_PC)'):
            stack.append([True, True])
            continue
        if s.startswith('#ifndef TARGET_PC'):
            stack.append([False, False])
            continue
        if s.startswith('#if'):
            stack.append([True, True])  # (none in these tables decide data)
            continue
        if s.startswith('#else'):
            stack[-1][0] = not stack[-1][1]
            continue
        if s.startswith('#endif'):
            stack.pop()
            continue
        if all(e[0] for e in stack):
            out.append(line)
    return '\n'.join(out)


def gc_tables():
    """{area: [stage dict(dir, objects=[(name, layer, x, z)])]} from the decomp's battle databases"""
    areas = {}
    for dirpath, _, files in os.walk(os.path.join(REPO, 'rels')):
        for f in files:
            m = re.match(r'battle_database_(\w+)\.c$', f)
            if not m:
                continue
            area = m.group(1)
            text = preprocess(open(os.path.join(dirpath, f), encoding='utf-8').read())
            objs = {}
            for om in re.finditer(r'BattleStageObjectData (\w+)\[\] = \{(.*?)\n\};', text, re.S):
                rows = re.findall(r'\{"([^"]*)", (\d+), (\d+), \{([^}]*)\}', om.group(2))
                lst = []
                for name, _, layer, pos in rows:
                    p = [float(x.strip().rstrip('f')) for x in pos.split(',')] if pos.strip() != '0' else [0, 0, 0]
                    lst.append((name, int(layer), p[0], p[2]))
                objs[om.group(1)] = lst
            sm = re.search(r'BattleStageData \w+_btlstage_data\[\] = \{(.*?)\n\};', text, re.S)
            if not sm:
                continue
            stages = []
            for bm in re.finditer(r'\n    \{\n(.*?)\n    \},', sm.group(1), re.S):
                body = bm.group(1)
                g = re.search(r'(NULL|"[^"]*"), // globalStageDataDir\s*(NULL|"[^"]*"), // specificStageDataDir\s*'
                              r'(\d+), // numObjects\s*([^,]*), // objects', body)
                spec, num, ptr = g.group(2).strip('"'), int(g.group(3)), g.group(4).strip()
                lst = []
                pm = re.match(r'&?(\w+)(?:\[(\d+)\])?$', ptr)
                if ptr != 'NULL' and pm:
                    start = int(pm.group(2) or 0)
                    lst = objs[pm.group(1)][start:start + num]
                stages.append(dict(dir=None if spec == 'NULL' else spec, objects=lst, groups=set()))
            # the enemy groups each stage is fought on (NpcBattleSelect: weight, group, stage)
            for gm in re.finditer(r'\{\d+, &(\w+), &?%s_btlstage_data(?:\[(\d+)\])?\}' % area, text):
                i = int(gm.group(2) or 0)
                if i < len(stages):
                    stages[i]['groups'].add(re.sub(r'^btlgrp_%s_' % area, '', gm.group(1)))
            areas[area] = stages
    return areas


# ------------------------------------------------------------------------------------------ the remake side ---

def elf(path):
    d = zstd.decompress(open(path, 'rb').read())
    shoff = struct.unpack_from('<Q', d, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', d, 0x3A)
    secs = []
    for i in range(shnum):
        name, typ, _, _, off, size, link, info, _, _ = struct.unpack_from('<IIQQQQIIQQ', d, shoff + i * shentsize)
        secs.append(dict(name=name, typ=typ, off=off, size=size, link=link, info=info))

    def cs(o):
        return d[o:d.index(b'\0', o)].decode('utf-8', 'replace')
    for s in secs:
        s['n'] = cs(secs[shstrndx]['off'] + s['name'])
    symsec = [s for s in secs if s['typ'] == 2][0]
    strt = secs[symsec['link']]['off']
    syms = []
    for i in range(symsec['size'] // 24):
        nm, _, _, shn, val, sz = struct.unpack_from('<IBBHQQ', d, symsec['off'] + i * 24)
        syms.append((cs(strt + nm), shn, val, sz))
    rel = {}
    for s in secs:
        if s['typ'] == 4:
            for i in range(s['size'] // 24):
                off, info, add = struct.unpack_from('<QQq', d, s['off'] + i * 24)
                rel[(s['info'], off)] = (info >> 32, add)

    def ptr(sec, off):
        """a relocated pointer: ('s', text) into strings, ('p', section, address), or None"""
        r = rel.get((sec, off))
        if r is None:
            return None
        sym = syms[r[0]]
        if secs[sym[1]]['n'].startswith('.rodata.str'):
            return ('s', cs(secs[sym[1]]['off'] + sym[2] + r[1]))
        return ('p', sym[1], sym[2] + r[1])
    return d, secs, syms, ptr


def remake_stages(root, area):
    """[(stage name, gc map, [(record name, model, x, z)])] in the table's order"""
    p = os.path.join(root, 'data', 'battle', 'dispos', area, 'data_BattleDispos.elf.zst')
    if not os.path.exists(p):
        return None
    d, secs, syms, ptr = elf(p)
    tbl = [s for s in syms if s[0].endswith('btlstage_tblE')][0]
    objs = [s for s in syms if s[0].endswith('btlobject_dataE')][0]
    out = []
    for r in range(tbl[3] // 192):
        o = tbl[2] + r * 192
        nm = ptr(tbl[1], o)
        if nm is None:
            continue
        gc = ptr(tbl[1], o + 8)
        cnt = struct.unpack_from('<I', d, secs[tbl[1]]['off'] + o + 40)[0]
        first = ptr(tbl[1], o + 48)
        recs = []
        if first is not None and cnt:
            base = (first[2] - objs[2]) // 496
            for k in range(base, base + cnt):
                ro = objs[2] + k * 496
                rn = ptr(objs[1], ro)
                rm = ptr(objs[1], ro + 16)
                x, _, z = struct.unpack_from('<3f', d, secs[objs[1]]['off'] + ro + 32)
                recs.append((rn[1] if rn else '', rm[1] if rm else '', x, z))
        out.append((nm[1], (gc[1] if gc else '').lstrip('/'), recs))
    # the enemy groups and the stage each is fought on (btlgrp_tbl, 128 bytes a group: its name, its stage's)
    groups = {}
    gt = [s for s in syms if s[0].endswith('btlgrp_tblE')]
    if gt:
        gt = gt[0]
        for r in range(gt[3] // 128):
            gn, sn = ptr(gt[1], gt[2] + r * 128), ptr(gt[1], gt[2] + r * 128 + 24)
            if gn is not None and sn is not None and gn[0] == 's' and sn[0] == 's':
                groups[gn[1]] = sn[1]
    return out, groups


# ------------------------------------------------------------------------------------------------- pairing ---

def layer_of(rec):
    m = re.match(r'(A1|A2|B|C)_', rec)
    return m.group(1) if m else None


def pair(gc_objs, recs):
    """[(record, gc anchor, 'pair'|'follow'|'')] : one GameCube object per remake piece of its layer (nearest first),
    the rest follow the nearest of their layer; X_ records (lighting, the curtain's pattern) and models-less ones
    are left out"""
    rows = []
    by_layer = {}
    for g in gc_objs:
        by_layer.setdefault(LAYERS.get(g[1]), []).append(g)
    pieces = [r for r in recs if r[1] and layer_of(r[0])]
    cand = []
    for r in pieces:
        for g in by_layer.get(layer_of(r[0]), []):
            cand.append((math.hypot(r[2] - g[2], r[3] - g[3]), r[0], g[0]))
    cand.sort()
    used_r, used_g, paired = set(), set(), {}
    for dist, rn, gn in cand:
        if rn in used_r or gn in used_g:
            continue
        used_r.add(rn)
        used_g.add(gn)
        paired[rn] = (gn, dist)
    at = {g[0]: (g[2], g[3]) for g in gc_objs}
    for r in pieces:
        if r[0] in paired:
            gn, dist = paired[r[0]]
            # a piece where the GameCube one stands: drawn there; a whole layer (placed at 0 or named for its layer,
            # its pieces inside) or a piece the remake moved far: at the remake's place, moving with it
            whole = at[gn] == (0.0, 0.0) or gn in ('A1', 'A2', 'B', 'C')
            rows.append((r[0], gn, 'with' if whole or dist > MAX_AT else 'at', dist))
            continue
        near = sorted(by_layer.get(layer_of(r[0]), []), key=lambda g: math.hypot(r[2] - g[2], r[3] - g[3]))
        rows.append((r[0], near[0][0] if near else '', 'near', 0.0))
    unpaired_gc = [g[0] for g in gc_objs if g[0] not in used_g]
    return rows, unpaired_gc


def gc_inc(gc):
    """the committed GameCube table: REMAKE_STAGE_GC rows, each followed by its objects"""
    lines = []
    nst = nob = 0
    for area in sorted(gc):
        if area == 'tst':
            continue
        for i, st in enumerate(gc[area]):
            sig = (st['dir'] or '') + ':' + ','.join(o[0] for o in st['objects'])
            lines.append('REMAKE_STAGE_GC("%s", %d, %s, "%s", "%s")' % (
                area, i, '"%s"' % st['dir'] if st['dir'] is not None else 'nullptr', sig,
                ','.join(sorted(st['groups']))))
            for name, layer, x, z in st['objects']:
                lines.append('    REMAKE_STAGE_OBJ("%s", %d, %r, %r)' % (name, layer, float(x), float(z)))
                nob += 1
            nst += 1
    head = "\n".join([
        "/* Remake maps, battle stages, the GameCube side (the GameCube game's battle_database_<area>.c; no remake data):",
        " * REMAKE_STAGE_GC(area, index, dir, sig, groups): <area>_btlstage_data[index], its stage map (dir; nullptr none),",
        " * its key \"<stage map>:<object>,<object>,...\" (as remake_3d_stage_pc.c builds it) and the enemy groups fought on",
        " * it (btlgrp_<area>_ dropped, sorted); then REMAKE_STAGE_OBJ(name, layer, x, z) for each of its objects (layer",
        " * 0 A1, 1 A2, 2 B, 3 C; place in GameCube units). The device pairs these with the remake's stages and pieces read",
        " * from the player's data/battle/dispos/<area>/data_BattleDispos.elf (port/settings/hd/remake_3d_stage_pair.h).",
        " * Written by tools/port/gen_remake_stages.py (--check to compare); %d stages, %d objects. */",
        "#ifndef REMAKE_STAGE_GC",
        "#define REMAKE_STAGE_GC(area, index, dir, sig, groups)",
        "#endif",
        "#ifndef REMAKE_STAGE_OBJ",
        "#define REMAKE_STAGE_OBJ(name, layer, x, z)",
        "#endif",
        ""]) % (nst, nob)
    return head + '\n'.join(lines) + '\n#undef REMAKE_STAGE_GC\n#undef REMAKE_STAGE_OBJ\n'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--root', help='the remake folder (holds data/battle/dispos): with --pairs only')
    ap.add_argument('--check', action='store_true')
    ap.add_argument('--pairs', help="dev: write the device's pairing (old form) to this local file")
    ap.add_argument('--report', help='a text report (local review)')
    a = ap.parse_args()
    gc = gc_tables()
    if not a.pairs:
        text = gc_inc(gc)
        if a.check:
            old = open(OUT, encoding='utf-8').read() if os.path.exists(OUT) else ''
            if old != text:
                print('remake_3d_stages.inc is out of date (run gen_remake_stages.py)')
                return 1
            print('remake_3d_stages.inc: up to date')
            return 0
        open(OUT, 'w', encoding='utf-8', newline='\n').write(text)
        print('wrote %s' % OUT)
        return 0
    if not a.root:
        ap.error('--pairs needs --root')
    lines, report = [], []
    nstage = nobj = 0
    for area in sorted(gc):
        if area == 'tst':
            continue
        got = remake_stages(a.root, area)
        if got is None:
            report.append('%s: the remake has no dispos table' % area)
            continue
        rk, rgroups = got
        byname = {r[0]: r for r in rk}
        taken = set()
        choice = {}

        def vote(st, same_map):
            votes = {}
            for g in st['groups']:
                s = rgroups.get(g)
                if s in byname and (not same_map or byname[s][1] == st['dir']):
                    votes[s] = votes.get(s, 0) + 1
            return sorted(votes.items(), key=lambda kv: (-kv[1], kv[0]))
        # 1. the remake stage its enemy groups are fought on there (a vote), on the same stage map
        for i, st in enumerate(gc[area]):
            best = vote(st, True)
            if best:
                if len(best) > 1:
                    report.append('%s[%d]: groups split between %s' % (area, i, best))
                choice[i] = (best[0][0], 'its groups are fought there')
                taken.add(best[0][0])
        # 2. the rest (groups the remake dropped or moved): a stage on its map no other takes, then any on its map,
        #    then the one the remake moved its groups to
        for i, st in enumerate(gc[area]):
            if i in choice:
                continue
            same = [r[0] for r in rk if r[1] == st['dir']]
            free = [s for s in same if s not in taken]
            moved = vote(st, False)
            if free:
                choice[i] = (free[0], 'guess: the stage on its map no other takes')
                taken.add(free[0])
            elif same:
                choice[i] = (same[0], 'guess: the first stage on its map')
            elif moved:
                choice[i] = (moved[0][0], 'guess: the remake fights its groups there (another stage map)')
            else:
                report.append('%s[%d] %s: no remake stage' % (area, i, st['dir']))
                continue
            report.append('%s[%d] %s -> %s (%s)' % (area, i, st['dir'], choice[i][0], choice[i][1]))
        for i, st in enumerate(gc[area]):
            if i not in choice:
                continue
            rname, how = choice[i]
            recs = byname[rname][2]
            rows, lone = pair(st['objects'], recs)
            sig = st['dir'] + ':' + ','.join(o[0] for o in st['objects'])
            lines.append('REMAKE_STAGE("%s", %d, "%s", "%s", "%s") // %s' % (area, i, sig, area, rname, how))
            for rn, gn, mode, dist in rows:
                lines.append('    REMAKE_PIECE("%s", "%s", %s)' % (rn, gn, {'at': 'kAt', 'with': 'kWith', 'near': 'kNear'}[mode]))
                report.append('%s[%d] %-10s %-28s %-6s %-14s %.0f' % (area, i, rname, rn, mode, gn, dist))
                nobj += 1
            for g in lone:
                report.append('%s[%d] %-10s %-28s GameCube object with no remake piece (stays drawn)' % (area, i, rname, g))
            nstage += 1
        left = [r[0] for r in rk if r[0] not in taken]
        if left:
            report.append('%s: remake stages no GameCube stage takes: %s' % (area, ' '.join(left)))
    head = "\n".join([
        "/* Remake maps, battle stages: each GameCube stage (<area>_btlstage_data[i], known by its stage map and its",
        " * objects' names) as the remake's stage of that area, and each remake set piece with the GameCube stage",
        " * object it stands for or moves with: kAt, drawn where that GameCube object is (a piece the battle can hit or",
        " * that falls: gameplay places stay the GameCube's); kWith, at the remake's place in place of that object (a",
        " * whole layer, the backdrop or sky, or a piece the remake moved); kNear, the remake added it: at the remake's",
        " * place, moving and hiding with the nearest GameCube object of its layer (\"\": still). GameCube objects no",
        " * kAt/kWith piece takes stay drawn. Names only: the places come from the player's",
        " * data/battle/dispos/<area>/data_BattleDispos.elf.",
        " * Written by tools/port/gen_remake_stages.py (--check to compare); %d stages, %d pieces. */",
        ""]) % (nstage, nobj)
    text = head + '\n'.join(lines) + '\n'
    if a.report:
        open(a.report, 'w', encoding='utf-8').write('\n'.join(report) + '\n')
    open(a.pairs, 'w', encoding='utf-8', newline='\n').write(text)
    print('wrote %s: %d stages, %d pieces' % (a.pairs, nstage, nobj))
    return 0


if __name__ == '__main__':
    sys.exit(main())
