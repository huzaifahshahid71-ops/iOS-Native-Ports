#!/usr/bin/env python3
"""Candidate remake answers for GameCube scripted map parts the bridge leaves unanswered (offline, parts writers).

  python -I tools/port/remake_bridge_bones.py --bridge RB.tsv --areas muj,dou [--write] [--all]

RB.tsv is a gen_remake_bridge.py --out table (its room fits and its part misses). For each fitted room it reads the
GameCube map (m/<room>/d from --iso) and the remake room mesh (map/field/<room>.bfres.zst from --romfs) and puts
every unanswered part (used by the game; --all: every one) next to:
  - the remake's placed records (remake_tables map/mobj.csv + aobj.csv; locator-attached ones have no world place),
  - the remake room mesh's bones (union of each bone's shapes at rest),
both moved into GameCube units through the room fit (as remake_bridge_pc.c's RoomToGc). A GameCube part's box is
its joint's own mesh box joined with its children's (script groups like S_b have no mesh of their own).

Rules (GameCube units):
  rec:   nearest record within 30u in xz and y within max(60, the part's height) (any y within 12u: lifts, doors)
  bone:  the bone whose box overlaps the part's box best, overlap (IoU) >= 0.30
  @room: a part at least 150u wide whose box the room mesh's shown shapes (each at most 3x the part's size) cover
         >= 60%, the keep sweep's own test (remake_3d.cpp): the room mesh draws it. Smaller parts (doors, props) sit
         inside wall boxes too easily: they stay for a hand decision.
Bones named *_SM are the remake's shadow meshes and are never candidates.
Rows that pass a rule are written active with reason "place: ..."; the rest go in as "#? " comment lines with the
nearest candidates, for a hand decision. Nothing here is committed data until a writer reviews the rows.

--write replaces the block between the CANDIDATES markers in tests/port/remake_score/part_pairs/<area>.tsv (rows
above the block are hand rows and stay). Without --write the rows go to stdout. Names and numbers only.
"""
import argparse
import collections
import csv
import math
import os
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "../.."))
DOCS = os.environ.get("PAPERCUT_DOCS", os.path.join(REPO, "local-docs"))  # the local remake tables
BEGIN = "# --- CANDIDATES (tools/port/remake_bridge_bones.py; reviewed rows only) ---"
END = "# --- END CANDIDATES ---"


# ---------------------------------------------------------------- GameCube map joints
def _mul(x, y):
    return [[sum(x[i][k] * y[k][j] for k in range(4)) for j in range(4)] for i in range(4)]


def _rot(ax, deg):
    r = math.radians(deg)
    c, s = math.cos(r), math.sin(r)
    if ax == "x":
        return [[1, 0, 0, 0], [0, c, -s, 0], [0, s, c, 0], [0, 0, 0, 1]]
    if ax == "y":
        return [[c, 0, s, 0], [0, 1, 0, 0], [-s, 0, c, 0], [0, 0, 0, 1]]
    return [[c, -s, 0, 0], [s, c, 0, 0], [0, 0, 1, 0], [0, 0, 0, 1]]


def _union(a, b):
    if a is None:
        return b
    if b is None:
        return a
    return ([min(a[0][i], b[0][i]) for i in range(3)], [max(a[1][i], b[1][i]) for i in range(3)])


def gc_joints(d):
    """m/<room>/d -> {joint: (box of the joint + its children or None, joint origin, has own mesh)}, x10 units"""
    fsz, dsz, nrel, ntab, ntab2 = struct.unpack_from(">5I", d, 0)
    base = 0x20
    tabs = base + dsz + nrel * 4
    strs = tabs + (ntab + ntab2) * 8
    tables = {}
    for i in range(ntab + ntab2):
        off, no = struct.unpack_from(">II", d, tabs + i * 8)
        e = d.index(b"\0", strs + no)
        tables[d[strs + no:e].decode("latin-1")] = off
    p = lambda o: struct.unpack_from(">I", d, base + o)[0]

    def s(o):
        if not o:
            return ""
        e = d.index(b"\0", base + o)
        return d[base + o:e].decode("shift_jis", "replace")
    out = {}

    def walk(j, M, one=False):
        tot = None
        while j:
            name = s(p(j))
            sc = struct.unpack_from(">3f", d, base + j + 0x18)
            r = struct.unpack_from(">3f", d, base + j + 0x24)
            t = struct.unpack_from(">3f", d, base + j + 0x30)
            bmin = struct.unpack_from(">3f", d, base + j + 0x3C)
            bmax = struct.unpack_from(">3f", d, base + j + 0x48)
            parts = struct.unpack_from(">i", d, base + j + 0x5C)[0]
            T = [[1, 0, 0, t[0]], [0, 1, 0, t[1]], [0, 0, 1, t[2]], [0, 0, 0, 1]]
            S = [[sc[0], 0, 0, 0], [0, sc[1], 0, 0], [0, 0, sc[2], 0], [0, 0, 0, 1]]
            W = _mul(M, _mul(_mul(_mul(_mul(T, _rot("z", r[2])), _rot("y", r[1])), _rot("x", r[0])), S))
            wb = None
            if parts:
                xs = [[W[i][0] * cx + W[i][1] * cy + W[i][2] * cz + W[i][3] for i in range(3)]
                      for cx in (bmin[0], bmax[0]) for cy in (bmin[1], bmax[1]) for cz in (bmin[2], bmax[2])]
                wb = ([min(v[i] for v in xs) for i in range(3)], [max(v[i] for v in xs) for i in range(3)])
            c = p(j + 0xC)
            box = _union(wb, walk(c, W) if c else None)
            out.setdefault(name, (box, (W[0][3], W[1][3], W[2][3]), bool(parts)))
            tot = _union(tot, box)
            if one:
                return tot
            j = p(j + 0x10)
        return tot

    def find(j, want):
        while j:
            if s(p(j)) == want:
                return j
            c = p(j + 0xC)
            if c:
                r = find(c, want)
                if r:
                    return r
            j = p(j + 0x10)
        return 0
    info = tables["information"]
    S10 = [[10, 0, 0, 0], [0, 10, 0, 0], [0, 0, 10, 0], [0, 0, 0, 1]]
    for rn in (s(p(info + 8)), s(p(info + 12))):
        walk(find(p(info + 4), rn), S10, True)
    return out


# ---------------------------------------------------------------- remake room mesh (bfres): bone boxes at rest
def remake_bones(path):
    """map/field/<room>.bfres.zst -> ({bone: (box min, box max)} shapes joined per bone, [(box, shown at rest)] per
    shape), remake units"""
    from compression import zstd
    d = zstd.decompress(open(path, "rb").read())
    u8 = lambda o: d[o]
    u16 = lambda o: struct.unpack_from("<H", d, o)[0]
    u32 = lambda o: struct.unpack_from("<I", d, o)[0]
    u64 = lambda o: struct.unpack_from("<Q", d, o)[0]
    f = lambda o: struct.unpack_from("<f", d, o)[0]

    def s(o):
        n = u16(o)
        return d[o + 2:o + 2 + n].decode("latin-1")
    pool = u64(u64(0xB0) + 8)
    out, shapes = {}, []
    for mi in range(u16(0xDC)):
        mdl = u64(0x28) + mi * 0x78
        sk = u64(mdl + 0x18)
        nb = u32(u64(sk + 8) + 4)
        ba = u64(sk + 0x10)
        world, names, vis = [], [], []
        for i in range(nb):
            b = ba + i * 0x60
            par = u16(b + 0x2A)
            names.append(s(u64(b)))
            sc = [f(b + 0x38 + 4 * k) for k in range(3)]
            r = [f(b + 0x44 + 4 * k) for k in range(3)]
            t = [f(b + 0x54 + 4 * k) for k in range(3)]
            cx, sx, cy, sy, cz, sz = (math.cos(r[0]), math.sin(r[0]), math.cos(r[1]), math.sin(r[1]),
                                      math.cos(r[2]), math.sin(r[2]))
            m = [[cz * cy, cz * sy * sx - sz * cx, cz * sy * cx + sz * sx],
                 [sz * cy, sz * sy * sx + cz * cx, sz * sy * cx - cz * sx], [-sy, cy * sx, cy * cx]]
            L = [[m[a][j] * sc[j] for j in range(3)] + [t[a]] for a in range(3)]
            v = bool(u32(b + 0x34) & 1)
            if par != 0xFFFF and par < i:
                v = v and vis[par]
                P = world[par]
                W = [[sum(P[a][k] * L[k][j] for k in range(3)) + (P[a][3] if j == 3 else 0) for j in range(4)]
                     for a in range(3)]
            else:
                W = L
            world.append(W)
            vis.append(v)
        sh = u64(mdl + 0x28)
        for i in range(u16(mdl + 0x6A)):
            so = sh + i * 0x60
            bone = u16(so + 0x54)
            fv = u64(so + 0x10)
            na, nbuf, nv = u8(fv + 0x4C), u8(fv + 0x4D), u32(fv + 0x50)
            at = pool + u32(fv + 0x48)
            bufs = []
            for k in range(nbuf):
                bufs.append(at)
                at += (u32(u64(fv + 0x30) + 16 * k) + 7) & ~7
            aa = u64(fv + 8)
            pa = None
            for k in range(na):
                ao = aa + 16 * k
                if s(u64(ao)) == "_p0":
                    pa = (u32(ao + 8), u16(ao + 0xC), u16(ao + 0xE))
            if not pa or pa[0] != 0x1805 or bone >= len(world):
                continue
            st = u32(u64(fv + 0x38) + 16 * pa[2])
            W = world[bone]
            lo, hi = [1e30] * 3, [-1e30] * 3
            for v in range(nv):
                x, y, z = struct.unpack_from("<3f", d, bufs[pa[2]] + v * st + pa[1])
                q = [W[a][0] * x + W[a][1] * y + W[a][2] * z + W[a][3] for a in range(3)]
                lo = [min(lo[a], q[a]) for a in range(3)]
                hi = [max(hi[a], q[a]) for a in range(3)]
            if nv:
                out[names[bone]] = _union(out.get(names[bone]), (lo, hi))
                shapes.append(((lo, hi), vis[bone]))
    return out, shapes


# ---------------------------------------------------------------- helpers
def to_gc(fit, x, y, z):
    sc, tx, ty, tz, ry = fit
    ca, sa = math.cos(math.radians(ry)), math.sin(math.radians(ry))
    X, Z = x * sc, z * sc
    return (tx + ca * X + sa * Z, ty + y * sc, tz - sa * X + ca * Z)


def box_to_gc(fit, b):
    pts = [to_gc(fit, a, c, e) for a in (b[0][0], b[1][0]) for c in (b[0][1], b[1][1]) for e in (b[0][2], b[1][2])]
    return ([min(q[i] for q in pts) for i in range(3)], [max(q[i] for q in pts) for i in range(3)])


def iou(a, b):
    inter = va = vb = 1.0
    for i in range(3):
        ea, eb = max(a[1][i] - a[0][i], 1.0), max(b[1][i] - b[0][i], 1.0)
        ov = min(a[1][i], b[1][i]) - max(a[0][i], b[0][i])
        if ov < -0.5:
            return 0.0
        inter *= max(ov, min(1.0, ea, eb))
        va *= ea
        vb *= eb
    return inter / (va + vb - inter)


def cover(box, shapes):
    """share of a 6x4x6 grid inside `box` that some shape box holds (as remake_3d.cpp's keep sweep shapeCover)"""
    if not shapes:
        return 0.0
    n = hit = 0
    for i in range(6):
        for j in range(4):
            for k in range(6):
                q = [box[0][a] + (box[1][a] - box[0][a]) * (s + 0.5) / m for a, s, m in ((0, i, 6), (1, j, 4), (2, k, 6))]
                n += 1
                if any(all(b[0][a] - 2.0 <= q[a] <= b[1][a] + 2.0 for a in range(3)) for b in shapes):
                    hit += 1
    return hit / n


def load_bridge(path):
    fits, rem, miss = {}, {}, collections.defaultdict(list)
    for r in csv.reader(open(path, encoding="utf-8"), delimiter="\t"):
        if len(r) < 8 or r[0].startswith("#"):
            continue
        if r[0] == "room":
            rem[r[2]] = r[3] or r[2]
            if r[5] == "exact" and r[4]:
                fits[r[2]] = [float(x) for x in r[4].split()]
        elif r[0] == "part" and r[5] == "none":
            miss[r[1]].append((r[2], int(r[6] or 0)))
    return fits, rem, miss


def load_records(tables):
    out = collections.defaultdict(list)
    for f in ("mobj.csv", "aobj.csv"):
        p = os.path.join(tables, "map", f)
        if not os.path.exists(p):
            continue
        for r in csv.DictReader(open(p, encoding="utf-8-sig")):
            if r.get("attach"):
                continue
            try:
                out[r["room"]].append((r["name"], float(r["pos_x"]), float(r["pos_y"]), float(r["pos_z"])))
            except (ValueError, KeyError):
                pass
    return out


def room_rows(g, parts, fit, rm, disc, romfs, recs):
    """-> [(active, part, value, reason, uses)]"""
    out = []
    try:
        js = gc_joints(disc.read("m/%s/d" % g))
    except Exception:
        return [(False, k, "?", "GameCube map m/%s/d unreadable" % g, n) for k, n in parts]
    bp = os.path.join(romfs, "map/field/%s.bfres.zst" % rm)
    bones, shapes = {}, []
    if os.path.exists(bp):
        bb, sh = remake_bones(bp)
        bones = {b: box_to_gc(fit, bx) for b, bx in bb.items() if not b.endswith("_SM")}   # _SM: shadow meshes
        shapes = [box_to_gc(fit, bx) for bx, shown in sh if shown]
    cand = [(nm,) + to_gc(fit, x, y, z) for nm, x, y, z in recs.get(rm, [])]
    for k, n in parts:
        j = js.get(k)
        if j is None:
            out.append((False, k, "?", "no joint of that name in m/%s/d" % g, n))
            continue
        box, pos, own = j
        if box:
            c = [(box[0][i] + box[1][i]) / 2 for i in range(3)]
            hx, hy = max(box[1][0] - box[0][0], box[1][2] - box[0][2]) / 2, box[1][1] - box[0][1]
        else:
            c, hx, hy = list(pos), 0.0, 0.0
        near = sorted((math.hypot(x - c[0], z - c[2]), abs(y - c[1]), nm) for nm, x, y, z in cand)
        best_b = sorted(((iou(box, bx), b) for b, bx in bones.items()), reverse=True) if box else []
        cv = 0.0
        if box:
            longest = max(box[1][a] - box[0][a] for a in range(3))
            cv = cover(box, [s for s in shapes if max(s[1][a] - s[0][a] for a in range(3)) <= 3.0 * longest])
        if hx <= 150 and near and near[0][0] <= 30.0 and (near[0][1] <= max(60.0, hy) or near[0][0] <= 12.0):
            d, dy, nm = near[0]
            out.append((True, k, "rec:" + nm, "place: rec %.0fu dy %.0f" % (d, dy), n))
        elif best_b and best_b[0][0] >= 0.30:
            out.append((True, k, "bone:" + best_b[0][1], "place: bone overlap %.2f" % best_b[0][0], n))
        elif cv >= 0.6 and hx >= 75.0:
            out.append((True, k, "@room", "place: the remake room mesh covers %.0f%% of it (%.0fu wide)" %
                        (100 * cv, 2 * hx), n))
        else:
            why = "size %.0f cover %.0f%%; recs %s; bones %s" % (
                2 * hx, 100 * cv, ", ".join("%s %.0fu dy%.0f" % (nm, d, dy) for d, dy, nm in near[:2]),
                ", ".join("%s %.2f" % (b, v) for v, b in best_b[:2] if v > 0))
            out.append((False, k, "?", why, n))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--bridge", required=True, help="gen_remake_bridge.py --out table")
    ap.add_argument("--areas", required=True, help="comma list of area prefixes (yours only)")
    ap.add_argument("--repo", default=REPO)
    ap.add_argument("--tables", default=os.path.join(DOCS, "remake_tables"))
    ap.add_argument("--iso", default=os.environ.get(
        "TTYD_ISO", os.path.join(REPO, "orig/G8ME01/Paper Mario - The Thousand-Year Door.iso")))
    ap.add_argument("--romfs", default=os.environ.get("TTYD_REMAKE_ROMFS", ""),
                    help="your remake folder (default $TTYD_REMAKE_ROMFS)")
    ap.add_argument("--all", action="store_true", help="also parts the game never names (uses 0)")
    ap.add_argument("--write", action="store_true", help="write the candidate block into part_pairs/<area>.tsv")
    a = ap.parse_args()
    sys.path.insert(0, HERE)
    from gcdisc import Disc
    disc = Disc(a.iso)
    fits, rem, miss = load_bridge(a.bridge)
    recs = load_records(a.tables)
    by_area = collections.defaultdict(list)
    for g in sorted(miss):
        if g[:3] not in a.areas.split(","):
            continue
        parts = sorted(((k, n) for k, n in miss[g] if n > 0 or a.all), key=lambda x: (-x[1], x[0]))
        if not parts:
            continue
        if g not in fits:
            by_area[g[:3]] += [(g, False, k, "?", "room has no fit", n) for k, n in parts]
            continue
        by_area[g[:3]] += [(g,) + r for r in room_rows(g, parts, fits[g], rem.get(g, g), disc, a.romfs, recs)]
    for ar, rows in sorted(by_area.items()):
        lines = [BEGIN]
        for g, act, k, val, why, n in rows:
            lines.append(("%s\t%s\t%s\t%s" if act else "#? %s\t%s\t%s\t%s") % (g, k, val, why + " (uses %d)" % n))
        lines.append(END)
        if not a.write:
            print("\n".join(lines))
            continue
        p = os.path.join(a.repo, "tests/port/remake_score/part_pairs/%s.tsv" % ar)
        keep = []
        if os.path.exists(p):
            t = open(p, encoding="utf-8").read().splitlines()
            if BEGIN in t:
                keep = t[:t.index(BEGIN)] + (t[t.index(END) + 1:] if END in t else [])
            else:
                keep = t
        else:
            keep = ["# %s: GameCube scripted map parts -> remake answers (room, part, rec:|bone:|@room|@hidden|noequiv,"
                    " reason). Names and numbers only." % ar]
        os.makedirs(os.path.dirname(p), exist_ok=True)
        with open(p, "w", encoding="utf-8", newline="\n") as f:
            f.write("\n".join(keep + lines) + "\n")
        print("%s: %d active, %d to decide -> %s" % (ar, sum(1 for r in rows if r[1]), sum(1 for r in rows if not r[1]), p))


if __name__ == "__main__":
    main()
