#!/usr/bin/env python3
"""Remake maps: the offline part matcher (mapping writer C, 2026-11-18).

For every GameCube map part a room script names (the bridge's part universe), decide what the remake has for it:

  PAIR    the remake has the same thing under another name: a placed record (data_Mobj/Aobj) or a piece of the room
          (a bone's subtree), matched by world-space box overlap, box shape, a name hint and the same event's calls
  FOLDED  the remake baked it into the room mesh: the room's visible shapes cover the part's footprint
  GONE    the remake removed it: nothing of the remake's stands there and the game doesn't need it
  UNSURE  a loose piece pair, a fold over a part the game needs, an event-only pair, or anything matched through a
          proposed fit: the class it leans to is in the report's why column ("leans X")
  KEEP    the game needs it (the scripts move it, or it carries GameCube collision Mario stands on) and the remake has
          nothing for it: the GameCube part stays, and is listed

Rooms with no fitted row (drawn wholly GameCube) get a proposed fit (scale 10, no turn; the move voted from part and
piece boxes) and every part is matched through it, marked PROPOSED.

The run-time side is port/settings/hd/remake_3d_partmatch.inc: the same rules at room load against the player's own
dump (the keep sweep's last step). This tool is its offline reference and the count report.

Reads (never writes): the player's remake RomFS (--romfs), the tables made from it (--tables), the GameCube disc
(--iso), the bridge table (--bridge) and the port's own room rows and decomp. Writes ONLY local files (derived from the
dump: never commit them): --out report.tsv and --summary summary.md.

  python -I tools/port/remake_part_match.py [--rooms gor_01,gor_02] [--out F] [--summary F] [--cache DIR]
"""
import argparse
import collections
import csv
import math
import os
import pickle
import re
import struct
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_remake_bridge as gb  # noqa: E402  (room rows, keep lists, the GameCube game's evt calls)
from gcdisc import Disc  # noqa: E402

DOCS = gb.DOCS  # $PAPERCUT_DOCS: the local remake tables
OUTDIR = os.path.join(DOCS, "audit", "remake_part_match")

# rooms drawn wholly GameCube (no fitted row), first; then the census's top gap rooms
FIRST = ["gor_10", "gor_12", "tou_00", "tou_20", "muj_20", "muj_21", "rsh_02", "rsh_06_a", "hom_11", "hom_12",
         "moo_04", "aji_03", "kpa_00", "kpa_05", "sys_00", "sys_01",
         "gor_02", "gor_01", "gor_03", "muj_00", "tou_01"]

# GameCube name pieces -> words in the remake's names (our own reading of the GameCube's romaji)
HINTS = {"doa": ("door",), "tobira": ("door",), "kusa": ("grass", "bush", "hedge", "plant"), "ki_": ("tree",),
         "tree": ("tree",), "ie": ("house",), "hasi": ("bridge",), "hashi": ("bridge",), "mizu": ("water",),
         "iwa": ("rock", "stone"), "kaidan": ("stair",), "hako": ("box",), "box": ("box",), "taru": ("barrel",),
         "kabe": ("wall",), "yuka": ("floor",), "sora": ("sky",), "kumo": ("cloud",), "fune": ("ship", "boat"),
         "hune": ("ship", "boat"), "mado": ("window",), "hata": ("flag",), "kanban": ("sign", "board"),
         "dokan": ("dokan", "pipe"), "isu": ("chair",), "tukue": ("desk", "table"), "hon": ("book",),
         "lamp": ("lamp", "light"), "light": ("light", "lamp"), "hikari": ("light",), "gondora": ("gondola",),
         "train": ("train",), "kisya": ("train",), "kaiten": ("rot",), "moji": ("letter", "alphabet", "sign")}

MOVE_CALLS = ("evt_mapobj_trans", "evt_mapobj_rotate", "evt_mapobj_scale")


# ---------------------------------------------------------------- GameCube side
def gc_joints(d):
    """m/<room>/d: [(root 'map'|'hit', name, world box or None, pos)] in GameCube units (map drawn x10)"""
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
    out = []

    def walk(j, M, root, one=False):
        acc = None   # the union of the boxes of this level (its siblings) and below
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
            W = gb._mul(M, gb._mul(gb._mul(gb._mul(gb._mul(T, gb._rot("z", r[2])), gb._rot("y", r[1])),
                                          gb._rot("x", r[0])), S))
            wb = None
            if parts:
                xs = [[W[i][0] * cx + W[i][1] * cy + W[i][2] * cz + W[i][3] for i in range(3)]
                      for cx in (bmin[0], bmax[0]) for cy in (bmin[1], bmax[1]) for cz in (bmin[2], bmax[2])]
                wb = ([min(v[i] for v in xs) for i in range(3)], [max(v[i] for v in xs) for i in range(3)])
            idx = len(out)
            out.append([root, name, wb, (W[0][3], W[1][3], W[2][3])])
            c = p(j + 0xC)
            if c:
                kid = walk(c, W, root)
                if kid is not None:   # (a group: its box takes in everything drawn under it)
                    wb = kid if wb is None else ([min(wb[0][i], kid[0][i]) for i in range(3)],
                                                  [max(wb[1][i], kid[1][i]) for i in range(3)])
                    out[idx][2] = wb
            if wb is not None:
                acc = wb if acc is None else ([min(acc[0][i], wb[0][i]) for i in range(3)],
                                              [max(acc[1][i], wb[1][i]) for i in range(3)])
            if one:
                return acc
            j = p(j + 0x10)
        return acc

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
    for root, rn in (("map", s(p(info + 8))), ("hit", s(p(info + 12)))):
        walk(find(p(info + 4), rn), S10, root, True)
    return [tuple(x) for x in out]


def union_boxes(js):
    """map joint name -> box of itself and everything drawn under it (a group's box)"""
    return {n: wb for root, n, wb, pos in js if root == "map"}


# ---------------------------------------------------------------- remake side (bfres shapes, as rmroom.py)
def bfres_shapes(path):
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
    res = []
    bones_all = []
    for mi in range(u16(0xDC)):
        mdl = u64(0x28) + mi * 0x78
        sk = u64(mdl + 0x18)
        nb = u32(u64(sk + 8) + 4)
        ba = u64(sk + 0x10)
        world, names, vis, parents = [], [], [], []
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
                P = world[par]
                W = [[sum(P[a][k] * L[k][j] for k in range(3)) + (P[a][3] if j == 3 else 0) for j in range(4)]
                     for a in range(3)]
                v = v and vis[par]
            else:
                W = L
                par = -1
            world.append(W)
            vis.append(v)
            parents.append(par)
        bones_all.append((names, parents, vis))
        mats = []
        ma = u64(mdl + 0x38)
        for k in range(u16(mdl + 0x6C)):
            mats.append(s(u64(ma + k * 0xA8 + 8)))
        sh = u64(mdl + 0x28)
        for i in range(u16(mdl + 0x6A)):
            so = sh + i * 0x60
            name = s(u64(so + 8))
            bone = u16(so + 0x54)
            mat = u16(so + 0x52)
            fv = u64(so + 0x10)
            na = u8(fv + 0x4C)
            nbuf = u8(fv + 0x4D)
            nv = u32(fv + 0x50)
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
            pts = []
            for v_ in range(nv):
                x, y, z = struct.unpack_from("<3f", d, bufs[pa[2]] + v_ * st + pa[1])
                pts.append(tuple(W[a][0] * x + W[a][1] * y + W[a][2] * z + W[a][3] for a in range(3)))
            if not pts:
                continue
            # the first mesh (finest level): triangles (as remake_3d.cpp's loader reads them)
            me = u64(so + 0x18)
            tris = []
            if u32(me + 0x24) == 3:
                ifmt, nidx, first = u32(me + 0x28), u32(me + 0x2C), u32(me + 0x30)
                ib = pool + u32(me + 0x20)
                if ifmt == 2:
                    rd_ = lambda k: u32(ib + 4 * k)
                elif ifmt == 1:
                    rd_ = lambda k: u16(ib + 2 * k)
                else:
                    rd_ = lambda k: u8(ib + k)
                ix = [first + rd_(k) for k in range(nidx - nidx % 3)]
                tris = [(ix[k], ix[k + 1], ix[k + 2]) for k in range(0, len(ix), 3)
                        if ix[k] < nv and ix[k + 1] < nv and ix[k + 2] < nv]
            mn = [min(q[a] for q in pts) for a in range(3)]
            mx = [max(q[a] for q in pts) for a in range(3)]
            res.append(dict(name=name, mat=mats[mat] if mat < len(mats) else "?", bone=bone, model=mi,
                            vis=vis[bone], mn=mn, mx=mx, pts=pts, tris=tris))
    return res, bones_all


class Remake:
    def __init__(self, romfs, tables, cache):
        self.romfs = romfs
        self.cache = cache
        os.makedirs(cache, exist_ok=True)
        self.models = {}
        for dp, dn, fn in os.walk(os.path.join(romfs, "mobj")):
            for f in fn:
                if f.endswith(".bfres.zst"):
                    self.models.setdefault(f[:-10], os.path.join(dp, f))
        self.recs = collections.defaultdict(list)
        for fname, kind in (("map/mobj.csv", "mobj"), ("map/aobj.csv", "aobj")):
            p = os.path.join(tables, fname)
            if not os.path.exists(p):
                continue
            for r in csv.DictReader(open(p, encoding="utf-8-sig")):
                if r.get("attach"):
                    continue
                try:
                    pos = (float(r["pos_x"]), float(r["pos_y"]), float(r["pos_z"]))
                except ValueError:
                    continue
                ry = float(r.get("rot_y") or 0.0)
                self.recs[r["room"]].append(dict(name=r["name"], model=r["model"], pos=pos, ry=ry, kind=kind,
                                                 hidden=r.get("hidden", "")))
        self.cond = collections.defaultdict(set)   # (room, evt func) -> {record}
        p = os.path.join(tables, "map/conditions/conditions.csv")
        if os.path.exists(p):
            for r in csv.DictReader(open(p, encoding="utf-8-sig")):
                t = r["target"]
                if t.startswith("mobj:") or t.startswith("aobj:"):
                    self.cond[(r["room"], r["func"].split("::")[-1])].add(t.split(":", 1)[1])

    def _cached(self, key, path):
        c = os.path.join(self.cache, key.replace("/", "_") + ".pkl")
        if os.path.exists(c) and os.path.getmtime(c) >= os.path.getmtime(path):
            return pickle.load(open(c, "rb"))
        r = bfres_shapes(path)
        pickle.dump(r, open(c, "wb"))
        return r

    def room(self, rem):
        p = os.path.join(self.romfs, "map", "field", rem + ".bfres.zst")
        return self._cached("room_" + rem, p) if os.path.exists(p) else ([], [])

    def model_box(self, model):
        name = model
        while name not in self.models and "_" in name[5:]:
            name = name.rsplit("_", 1)[0]   # (a colour variant's model -> its base model -> ...)
        if name not in self.models:
            return None
        shapes, _ = self._cached("mobj_" + name, self.models[name])
        if not shapes:
            return None
        return ([min(s["mn"][a] for s in shapes) for a in range(3)], [max(s["mx"][a] for s in shapes) for a in range(3)])


# ---------------------------------------------------------------- geometry (the run-time sweep's measures)
def longest(lo, hi):
    return max(hi[0] - lo[0], hi[1] - lo[1], hi[2] - lo[2])


def alike(alo, ahi, blo, bhi, near, ratio):
    la, lb = longest(alo, ahi), longest(blo, bhi)
    if la <= 0 or lb <= 0 or la > ratio * lb or lb > ratio * la:
        return -1.0
    d = math.sqrt(sum(((alo[c] + ahi[c]) - (blo[c] + bhi[c])) ** 2 / 4.0 for c in range(3)))
    return d if d < near * max(la, lb) else -1.0


def iou(alo, ahi, blo, bhi):
    inter = va = vb = 1.0
    for c in range(3):
        am, ah = (alo[c] + ahi[c]) / 2, max(2.0, (ahi[c] - alo[c]) / 2)
        bm, bh = (blo[c] + bhi[c]) / 2, max(2.0, (bhi[c] - blo[c]) / 2)
        lo, hi = max(am - ah, bm - bh), min(am + ah, bm + bh)
        inter *= (hi - lo) if hi > lo else 0.0
        va *= 2 * ah
        vb *= 2 * bh
    return inter / (va + vb - inter)


def share(alo, ahi, blo, bhi):
    """boxShare: how much of the smaller box lies in the other (remake_3d.cpp)"""
    al, bl = longest(alo, ahi), longest(blo, bhi)
    inter = va = vb = 1.0
    for c in range(3):
        am, ah = (alo[c] + ahi[c]) / 2, max(2.0, 0.05 * al, (ahi[c] - alo[c]) / 2)
        bm, bh = (blo[c] + bhi[c]) / 2, max(2.0, 0.05 * bl, (bhi[c] - blo[c]) / 2)
        lo, hi = max(am - ah, bm - bh), min(am + ah, bm + bh)
        inter *= (hi - lo) if hi > lo else 0.0
        va *= 2 * ah
        vb *= 2 * bh
    return inter / min(va, vb)


def dims_like(alo, ahi, blo, bhi, ratio=2.5):
    a = sorted(max(4.0, ahi[c] - alo[c]) for c in range(3))
    b = sorted(max(4.0, bhi[c] - blo[c]) for c in range(3))
    return all(max(x, y) <= ratio * min(x, y) for x, y in zip(a, b))


def hinted(gc, rm):
    g, r = gc.lower(), rm.lower()
    return any(k in g and any(w in r for w in ws) for k, ws in HINTS.items())


class Fit:
    def __init__(self, s, tx, ty, tz, ry):
        self.s, self.tx, self.ty, self.tz = s, tx, ty, tz
        self.ca, self.sa = math.cos(math.radians(ry)), math.sin(math.radians(ry))

    def pt(self, p):
        X, Z = p[0] * self.s, p[2] * self.s
        return (self.tx + self.ca * X + self.sa * Z, self.ty + p[1] * self.s, self.tz - self.sa * X + self.ca * Z)

    def box(self, lo, hi):
        ps = [self.pt((x, y, z)) for x in (lo[0], hi[0]) for y in (lo[1], hi[1]) for z in (lo[2], hi[2])]
        return [min(q[a] for q in ps) for a in range(3)], [max(q[a] for q in ps) for a in range(3)]


def rec_box(rm, r, fit):
    mb = rm.model_box(r["model"])
    if mb is None:
        lo, hi = [-2.5, 0.0, -2.5], [2.5, 5.0, 2.5]   # (a block or a model the dump names apart: a small box)
    else:
        lo, hi = mb
    ca, sa = math.cos(math.radians(r["ry"])), math.sin(math.radians(r["ry"]))
    ps = []
    for x in (lo[0], hi[0]):
        for y in (lo[1], hi[1]):
            for z in (lo[2], hi[2]):
                ps.append((r["pos"][0] + ca * x + sa * z, r["pos"][1] + y, r["pos"][2] - sa * x + ca * z))
    return fit.box([min(q[a] for q in ps) for a in range(3)], [max(q[a] for q in ps) for a in range(3)])


# ---------------------------------------------------------------- the matcher
class RoomMatch:
    def __init__(self, g, rem, fit, rm, js, proposed=False):
        self.g, self.rem, self.fit, self.proposed = g, rem, fit, proposed
        shapes, bones = rm.room(rem)
        self.shapes = []
        self.grid = collections.defaultdict(set)   # 10-unit xz cell -> [y] of visible room points (GC units)
        for s_ in shapes:
            if not s_["vis"]:
                continue
            lo, hi = fit.box(s_["mn"], s_["mx"])
            self.shapes.append((s_, lo, hi))
            if s_["mat"] == "lambert1" or gb.rhash(s_["mat"]) == "#h3e251e8d4271f185" or s_["name"].endswith("_SM"):
                continue   # (shadow casters: never drawn)
            q = [fit.pt(p) for p in s_["pts"]]
            for a, b, c in s_["tris"]:
                A, B, C = q[a], q[b], q[c]
                n = int(max(math.dist(A, B), math.dist(B, C), math.dist(C, A)) // 5) + 1
                n = min(n, 200)
                for i in range(n + 1):
                    for k in range(n + 1 - i):
                        u, v = i / n, k / n
                        w = 1.0 - u - v
                        x = w * A[0] + u * B[0] + v * C[0]
                        z = w * A[2] + u * B[2] + v * C[2]
                        self.grid[(int(x // 10), int(z // 10))].add(round(w * A[1] + u * B[1] + v * C[1]))
        # bone subtree boxes (every bone but a model's roots), visible at rest
        self.bones = []
        if bones:
            names, parents, vis = bones[0]
            acc = {}
            for s_, lo, hi in self.shapes:
                if s_["model"] != 0:
                    continue
                b = s_["bone"]
                while b >= 0:
                    if b in acc:
                        a = acc[b]
                        acc[b] = ([min(a[0][c], lo[c]) for c in range(3)], [max(a[1][c], hi[c]) for c in range(3)])
                    else:
                        acc[b] = (list(lo), list(hi))
                    b = parents[b]
            for b, (lo, hi) in acc.items():
                if parents[b] >= 0 and vis[b]:
                    self.bones.append((names[b], lo, hi))
        self.recs = [(r, *rec_box(rm, r, fit)) for r in rm.recs.get(rem, [])]
        self.cond = rm.cond
        self.map = {n: wb for root, n, wb, pos in js if root == "map" and wb}
        self.hit = [(n, wb) for root, n, wb, pos in js if root == "hit" and wb]
        self.hitnames = {n for n, wb in self.hit}

    def cover(self, lo, hi):
        """share of the part's xz footprint (up to 8 x 8 cells) where the room's visible points stand in its height"""
        pad = max(4.0, 0.1 * longest(lo, hi))
        nx = max(1, min(8, int((hi[0] - lo[0]) // 5) + 1))
        nz = max(1, min(8, int((hi[2] - lo[2]) // 5) + 1))
        hit = 0
        for i in range(nx):
            for k in range(nz):
                x = lo[0] + (i + 0.5) * (hi[0] - lo[0]) / nx
                z = lo[2] + (k + 0.5) * (hi[2] - lo[2]) / nz
                ys = self.grid.get((int(x // 10), int(z // 10)), ())
                if any(lo[1] - pad <= y <= hi[1] + pad for y in ys):
                    hit += 1
        return hit / float(nx * nz)

    def needs(self, part, lo, hi, calls):
        why = []
        if any(c in MOVE_CALLS for c in calls):
            why.append("scripts move it")
        if part in self.hitnames:
            why.append("GC collision of its own")
        else:
            for n, (hlo, hhi) in self.hit:
                if (hhi[1] - hlo[1]) < 0.5 * max(hhi[0] - hlo[0], hhi[2] - hlo[2]) and share(lo, hi, hlo, hhi) > 0.6 \
                        and longest(hlo, hhi) < 3 * max(longest(lo, hi), 10.0):
                    why.append("stands on GC collision " + n)
                    break
        return why

    def classify(self, part, calls, funcs):
        wb = self.map.get(part)
        if wb is None:
            return "GONE", "@none", ("no drawn joint of that name in m/%s/d (a hit name, or not on this disc): "
                                     "nothing of the GameCube's draws" % self.g)
        lo, hi = wb
        L = longest(lo, hi)
        best = None
        # (1) records: box share + alike, or a record named in the same event
        evrecs = set()
        for f in funcs:
            evrecs |= self.cond.get((self.rem, f), set()) | self.cond.get((self.g, f), set())
        for r, rlo, rhi in self.recs:
            sh = share(lo, hi, rlo, rhi)
            d = alike(rlo, rhi, lo, hi, 0.5, 2.0)
            ev = r["name"] in evrecs
            score = sh + (0.5 if ev else 0.0) + (0.2 if hinted(part, r["model"]) else 0.0)
            ok = (d >= 0 and sh >= 0.3) or (ev and (d >= 0 or sh >= 0.2))
            if ok and (best is None or score > best[0]):
                best = (score, "rec:" + r["name"], "share %.0f%%%s model %s" % (100 * sh, ", same event" if ev else "",
                                                                                r["model"]), sh)
        if best:
            return ("PAIR" if best[3] >= 0.3 else "UNSURE:PAIR"), best[1], best[2]
        # (2) room pieces: the sweep's rule (alike 0.35/1.6, boxes 40% shared), then looser with shape + name
        if L <= 600:
            for n, blo, bhi in self.bones:
                d = alike(blo, bhi, lo, hi, 0.35, 1.6)
                u = iou(blo, bhi, lo, hi) if d >= 0 else 0.0
                strict = d >= 0 and u >= 0.4
                loose = not strict and alike(blo, bhi, lo, hi, 0.5, 2.0) >= 0 and dims_like(blo, bhi, lo, hi) and \
                    (u >= 0.25 or (u >= 0.15 and hinted(part, n)))
                if strict or loose:
                    score = u + (0.3 if strict else 0.0) + (0.2 if hinted(part, n) else 0.0)
                    if best is None or score > best[0]:
                        best = (score, "bone:" + n, "%s, boxes %.0f%% shared" % ("sweep rule" if strict else "loose",
                                                                                 100 * u))
        if best:
            return ("UNSURE:PAIR" if best[2].startswith("loose") else "PAIR"), best[1], best[2]
        # (3) the room's mesh
        cv = self.cover(lo, hi)
        need = self.needs(part, lo, hi, calls)
        if cv >= 0.5:
            return ("UNSURE:FOLDED" if need else "FOLDED"), "@room", "room mesh covers %.0f%% of its footprint%s" % (
                100 * cv, ("; needed: " + ", ".join(need)) if need else "")
        if need:
            return "KEEP", "@kept", "; ".join(need) + " (room mesh %.0f%%)" % (100 * cv)
        return "GONE", "@hidden", "nothing of the remake's there (room mesh %.0f%%, %d records, %d pieces)" % (
            100 * cv, len(self.recs), len(self.bones))


def propose_fit(g, rem, rm, js):
    """a fit for a room with no row: scale 10, no turn; the move voted from GameCube part boxes vs remake piece and
    record boxes of about the same size (10-unit bins); (fit, votes, parts)"""
    shapes, bones = rm.room(rem)
    rboxes = [(s_["mn"], s_["mx"]) for s_ in shapes if s_["vis"]]
    rboxes += [rec_box(rm, r, Fit(1, 0, 0, 0, 0)) for r in rm.recs.get(rem, [])]
    rboxes = [([v * 10 for v in lo], [v * 10 for v in hi]) for lo, hi in rboxes]
    gboxes = [wb for root, n, wb, pos in js if root == "map" and wb and 5 < longest(*wb) < 400]
    if not rboxes or not gboxes:
        return None, 0, len(gboxes)
    votes = collections.Counter()
    for glo, ghi in gboxes:
        for rlo, rhi in rboxes:
            lg, lr = longest(glo, ghi), longest(rlo, rhi)
            if lr <= 0 or not (0.7 * lg <= lr <= 1.4 * lg):
                continue
            mv = tuple(int(round(((glo[c] + ghi[c]) - (rlo[c] + rhi[c])) / 2 / 10.0)) for c in range(3))
            votes[mv] += 1
    if not votes:
        return None, 0, len(gboxes)
    (mx, my, mz), n = votes.most_common(1)[0]
    return Fit(10.0, mx * 10.0, my * 10.0, mz * 10.0, 0.0), n, len(gboxes)


def write_moves(a):
    """the committed GameCube-side table the run-time rules read: room + part for every evt_mapobj_trans/rotate/scale
    call with a literal part name in the room's source (nothing of the remake's)"""
    src = gb.Src(a.repo)
    pairs = set()
    for path, text in src.files.items():
        m = re.match(r"rels/([a-z]{3})/src/(?:.+/)?([a-z]{3}_\d{2})\.c$", path)  # (also in subfolders: rels/win/src/window/)
        if not m:
            continue
        rooms = [m.group(2)]
        if m.group(2).startswith("rsh_"):
            rooms = [m.group(2) + x for x in ("_a", "_b", "_c")] + rooms
        for fn, lst in gb.gc_parts(text):
            for c, part in lst:
                if c in MOVE_CALLS:
                    for r in rooms:
                        pairs.add((r, part))
    L = ["/* GameCube map parts each room's scripts move (evt_mapobj_trans/rotate/scale with the part's name), from the",
         " * GameCube game's code: GameCube keys only. Made by tools/port/remake_part_match.py --moves; read by remake_3d_partmatch.inc",
         " * (a part the scripts move is never dropped as gone or folded: nothing would show it move). */"]
    for r, part in sorted(pairs):
        L.append('RB_PART_MOVES("%s", "%s")' % (r, part))
    text = "\n".join(L) + "\n"
    path = os.path.join(a.repo, "port/src/common/remake_3d_partmoves.inc")
    if a.check:
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else ""
        if old != text:
            print("remake_3d_partmoves.inc is stale: rerun remake_part_match.py --moves")
            sys.exit(1)
        print("remake_3d_partmoves.inc is current")
        return
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("moves %d -> %s" % (len(pairs), path))


TOGGLE_CALL = re.compile(r"CALL\(evt_mapobj_flag_onoff\s*,\s*([^,]+),\s*([^,]+),\s*([^,]+?)\s*,\s*([^)]*\)?)\s*\)")
TOGGLE_FLAGS = ("MAPOBJ_FLAG_HIDE", "MAPOBJ_FLAG_DISABLE")
SET_STR = re.compile(r"SET_VALUE\(\s*(\w+\(\d+\))\s*,\s*STRING\(\"([^\"]+)\"\)\s*\)")


def write_toggles(a):
    """the committed GameCube-side table: room + part for every map part (or group) a room's scripts show or hide
    (evt_mapobj_flag_onoff with MAPOBJ_FLAG_HIDE / MAPOBJ_FLAG_DISABLE / flag 1, on or off; the name literal or a
    variable set to one in the same event), from the decomp. An area's shared files (rels/<area>/src/<area>.c and the
    like) count for each of its rooms"""
    rels = os.path.join(a.repo, "rels")
    by_area = collections.defaultdict(lambda: (set(), set()))   # area -> (rooms, names from its shared files)
    pairs = set()
    for area in sorted(os.listdir(rels)):
        src = os.path.join(rels, area, "src")
        if not os.path.isdir(src):
            continue
        for dp, dn, fn in os.walk(src):
            for f in sorted(fn):
                if not f.endswith(".c"):
                    continue
                text = open(os.path.join(dp, f), encoding="utf-8", errors="replace").read()
                m = re.match(r"([a-z]{3}_\d{2})\.c$", f)
                names = set()
                for blk in re.split(r"EVT_BEGIN\(", text)[1:]:
                    blk = blk.split("EVT_END()", 1)[0]
                    sets = collections.defaultdict(set)
                    for var, s in SET_STR.findall(blk):
                        sets[var].add(s)
                    for c in TOGGLE_CALL.finditer(blk):
                        flag = c.group(4).strip()
                        if not (any(t in flag for t in TOGGLE_FLAGS) or flag == "1"):
                            continue
                        arg = c.group(3).strip()
                        sm = re.match(r"STRING\(\"([^\"]+)\"\)$", arg)
                        if sm:
                            names.add(sm.group(1))
                        else:
                            names |= sets.get(arg, set())
                if m:
                    room = m.group(1)
                    rooms = [room + x for x in ("_a", "_b", "_c")] + [room] if room.startswith("rsh_") else [room]
                    for r in rooms:
                        by_area[area][0].add(r)
                        pairs |= {(r, n) for n in names}
                else:
                    by_area[area][1].update(names)
    for area, (rooms, names) in by_area.items():
        pairs |= {(r, n) for r in rooms for n in names}
    L = ["/* GameCube map parts (or groups) each room's scripts show or hide (evt_mapobj_flag_onoff with",
         " * MAPOBJ_FLAG_HIDE/DISABLE, on or off; the area's shared files count for each of its rooms), from the decomp:",
         " * GameCube keys only. Made by tools/port/remake_part_match.py --toggles; read by remake_3d_partmatch.inc (the",
         " * keep sweep's toggled-part rule). */"]
    for r, part in sorted(pairs):
        L.append('RB_PART_TOGGLES("%s", "%s")' % (r, part))
    text = "\n".join(L) + "\n"
    path = os.path.join(a.repo, "port/src/common/remake_3d_parttoggles.inc")
    if a.check:
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else ""
        if old != text:
            print("remake_3d_parttoggles.inc is stale: rerun remake_part_match.py --toggles")
            sys.exit(1)
        print("remake_3d_parttoggles.inc is current")
        return
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print("toggles %d (%d rooms) -> %s" % (len(pairs), len({r for r, _ in pairs}), path))


GROUNDED = re.compile(r"CALL\((evt_mobj_(?:itembox|switch_\w+|lock|kururing_floor)|evt_item_entry)\s*,([^;]*?)\)\s*$",
                      re.M)


def lit(x):
    x = x.strip()
    m = re.match(r"FLOAT\(\s*(-?[\d.]+)\s*\)$", x)
    if m:
        return float(m.group(1))
    return float(x) if re.match(r"-?\d+(\.\d+)?$", x) else None


def write_support(a, src, rm, disc):
    """every grounded object a room script places at a literal spot, and what stands under its base: the GameCube
    part(s) (top within 6 units under it, its x/z inside), the remake room's triangles, a remake record's box.
    at_risk: a GameCube part carries it and nothing of the remake's does (the run-time support check's case)"""
    rows = []
    c = collections.Counter()
    for g in sorted(a.fits):
        text = src.room_src(g)
        objs = []
        for m in GROUNDED.finditer(text):
            args = gb.split_args(m.group(2))
            names = re.findall(r'STRING\("([^"]+)"\)', m.group(2))
            if not names:
                continue
            nums = [lit(x) for x in args]
            idx = [i for i, v in enumerate(nums) if v is not None]
            si = next((i for i, x in enumerate(args) if "STRING(" in x), 0)
            after = [i for i in idx if i > si]
            if m.group(1) == "evt_item_entry":
                after = [i for i in after if i > si + 1]   # (the item kind comes first)
            if len(after) < 3 or after[2] - after[0] != 2:
                continue
            x, y, z = nums[after[0]], nums[after[1]], nums[after[2]]
            if y < -500:
                continue   # (parked out of sight until a script moves it)
            objs.append((m.group(1).replace("evt_mobj_", ""), names[0], x, y, z))
        if not objs:
            continue
        try:
            js = gc_joints(disc.read("m/%s/d" % g))
        except Exception:
            continue
        M = RoomMatch(g, a.room_remake.get(g, g), Fit(*a.fits[g]), rm, js)
        for kind, name, x, y, z in objs:
            def under(lo, hi):
                return lo[0] - 2 <= x <= hi[0] + 2 and lo[2] - 2 <= z <= hi[2] + 2 and y - 6 <= hi[1] <= y + 2
            gcs = [n for n, (lo, hi) in M.map.items() if under(lo, hi) and longest(lo, hi) < 600]
            rmesh = any(y - 6 <= v <= y + 2 for v in M.grid.get((int(x // 10), int(z // 10)), ()))
            rrec = [r["name"] for r, lo, hi in M.recs if under(lo, hi)]
            state = "remake" if (rmesh or rrec) else ("at_risk" if gcs else "floor_or_none")
            c[state] += 1
            rows.append((g, kind, name, "%.0f %.0f %.0f" % (x, y, z), state, ",".join(gcs[:4]),
                         "mesh" if rmesh else "", ",".join(rrec[:3])))
    with open(a.out, "w", encoding="utf-8", newline="\n") as f:
        f.write("# remake_part_match.py --support: derived from the player's dump; never commit\n")
        f.write("room\tkind\tname\tbase\tstate\tgc_under\tremake_mesh\tremake_records\n")
        for r in rows:
            f.write("\t".join(r) + "\n")
    print("support: %d objects: %s -> %s" % (len(rows), dict(c), a.out))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--repo", default=gb.REPO)
    ap.add_argument("--tables", default=os.path.join(DOCS, "remake_tables"))
    ap.add_argument("--romfs", default=os.environ.get("TTYD_REMAKE_ROMFS", ""),
                    help="your remake folder (default $TTYD_REMAKE_ROMFS)")
    ap.add_argument("--iso", default=os.environ.get(
        "TTYD_ISO", os.path.join(gb.REPO, "orig/G8ME01/Paper Mario - The Thousand-Year Door.iso")))
    ap.add_argument("--bridge", default=os.path.join(DOCS, "remake_tables/bridge/remake_bridge.tsv"))
    ap.add_argument("--rooms", default="")
    ap.add_argument("--all-parts", action="store_true", help="also re-match parts the bridge already answers")
    ap.add_argument("--out", default=os.path.join(OUTDIR, "report.tsv"))
    ap.add_argument("--summary", default=os.path.join(OUTDIR, "summary.md"))
    ap.add_argument("--cache", default=os.path.join(OUTDIR, "cache"))
    ap.add_argument("--moves", action="store_true",
                    help="write port/src/common/remake_3d_partmoves.inc (GameCube keys only, from the GameCube game's code: the "
                         "parts each room's scripts move) and stop; --check: fail when it differs")
    ap.add_argument("--toggles", action="store_true",
                    help="write port/src/common/remake_3d_parttoggles.inc (GameCube keys only, from the GameCube game's code: the "
                         "parts each room's scripts show or hide) and stop; --check: fail when it differs")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--support", action="store_true",
                    help="the support list instead: every grounded object the room scripts place (item boxes, "
                         "switches, locks, spin floors, field items at a literal place) and what stands under its "
                         "base, GameCube and remake (--out support.tsv)")
    a = ap.parse_args()
    if a.moves:
        write_moves(a)
        return
    if a.toggles:
        write_toggles(a)
        return
    gb.MODE = "full"
    a.fits, a.room_parts = {}, {}
    src = gb.Src(a.repo)
    gb.gen_rooms(a, src)
    rm = Remake(a.romfs, a.tables, a.cache)
    disc = Disc(a.iso)
    if a.support:
        if a.out == ap.get_default("out"):
            a.out = os.path.join(OUTDIR, "support.tsv")
        write_support(a, src, rm, disc)
        return

    # the part universe and its current answers (the bridge table)
    uni = collections.OrderedDict()
    for r in csv.reader(open(a.bridge, encoding="utf-8"), delimiter="\t"):
        if len(r) >= 8 and r[0] == "part":
            uni[(r[1], r[2])] = dict(value=r[3], conf=r[5], uses=int(r[6] or 0))
    want = set(a.rooms.split(",")) if a.rooms else None
    by_room = collections.defaultdict(list)
    for (g, p), v in uni.items():
        if want is None or g in want:
            by_room[g].append((p, v))
    order = [g for g in FIRST if g in by_room] + sorted(g for g in by_room if g not in FIRST)
    # every unfitted room the bridge names, even with no scripted part (the 16 wholly-GameCube rooms)
    for g in FIRST:
        if (want is None or g in want) and g not in by_room:
            order.append(g)
    os.makedirs(os.path.dirname(a.out), exist_ok=True)
    out = []
    fits_proposed = []
    counts = collections.Counter()
    counts_used = collections.Counter()
    per_room = collections.defaultdict(collections.Counter)
    for g in order:
        rem = a.room_remake.get(g) or ""
        fit = a.fits.get(g)
        try:
            js = gc_joints(disc.read("m/%s/d" % g))
        except Exception:
            js = []
        proposed = False
        if not fit:
            if not rem or not js:
                for p, v in by_room.get(g, []):
                    out.append((g, p, v["uses"], v["conf"], "KEEP", "@kept", "no remake room / no GC map file"))
                    counts["KEEP"] += 1
                    counts_used["KEEP"] += v["uses"] > 0
                    per_room[g]["KEEP"] += 1
                continue
            f, n, tot = propose_fit(g, rem, rm, js)
            if f is None:
                fits_proposed.append((g, rem, None, 0, tot))
                for p, v in by_room.get(g, []):
                    out.append((g, p, v["uses"], v["conf"], "KEEP", "@kept", "no fit could be voted"))
                    counts["KEEP"] += 1
                    per_room[g]["KEEP"] += 1
                continue
            fits_proposed.append((g, rem, f, n, tot))
            fit = (f.s, f.tx, f.ty, f.tz, 0.0)
            proposed = True
        F = Fit(*fit)
        M = RoomMatch(g, rem, F, rm, js, proposed)
        text = src.room_src(g)
        calls = collections.defaultdict(set)
        funcs = collections.defaultdict(set)
        for fn, lst in gb.gc_parts(text):
            for c, p in lst:
                calls[p].add(c)
                funcs[p].add(fn)
        parts = by_room.get(g, [])
        if proposed and not parts:
            # (a wholly-GameCube room: every drawn part is matched through the proposed fit)
            parts = [(n, dict(value="", conf="none", uses=0)) for n in M.map]
        for p, v in parts:
            answered = v["conf"] not in ("none", "")
            if answered and not a.all_parts:
                cls = "GONE" if v["value"] == "@hidden" else "PAIR"
                out.append((g, p, v["uses"], v["conf"], cls, v["value"], "bridge (static)"))
            else:
                cls, val, why = M.classify(p, calls.get(p, ()), funcs.get(p, ()))
                if proposed:
                    why = "PROPOSED fit; " + why
                    if cls != "GONE" or val != "@none":
                        cls = "UNSURE:" + cls.split(":")[-1]   # (nothing is sure through a guessed fit)
                lean = cls.split(":")[-1]
                cls = "UNSURE" if cls.startswith("UNSURE") else cls
                why = ("leans %s; " % lean if cls == "UNSURE" else "") + why
                out.append((g, p, v["uses"], v["conf"], cls, val, why))
            counts[cls] += 1
            counts_used[cls] += v["uses"] > 0
            per_room[g][cls] += 1
    with open(a.out, "w", encoding="utf-8", newline="\n") as f:
        f.write("# remake_part_match.py: derived from the player's dump; never commit\n")
        f.write("room\tpart\tuses\tbridge_conf\tclass\tvalue\twhy\n")
        for r in out:
            f.write("\t".join(str(x) for x in r) + "\n")
    misses = [r for r in out if r[3] in ("none", "")]
    mc = collections.Counter(r[4] for r in misses)
    mu = collections.Counter(r[4] for r in misses if r[2] > 0)
    L = ["# Remake part matcher (local, derived from the dump; never commit)", "",
         "tools/port/remake_part_match.py; report %s" % a.out, "",
         "| class | all parts | bridge misses | misses used by the game |", "|---|---|---|---|"]
    for c in ("PAIR", "FOLDED", "GONE", "KEEP", "UNSURE"):
        L.append("| %s | %d | %d | %d |" % (c, counts[c], mc[c], mu[c]))
    L += ["", "## Proposed fits (rooms with no row; scale 10, no turn; votes = part/piece box pairs agreeing)", ""]
    for g, rem, f, n, tot in fits_proposed:
        L.append("- %s (remake %s): %s" % (g, rem, "no vote" if f is None else
                                           "%.0f %.0f %.0f, %d votes over %d GC parts" % (f.tx, f.ty, f.tz, n, tot)))
    L += ["", "## Per room (PAIR / FOLDED / GONE / KEEP / UNSURE)", ""]
    for g in order:
        c = per_room[g]
        if sum(c.values()):
            L.append("- %s: %d / %d / %d / %d / %d" % (g, c["PAIR"], c["FOLDED"], c["GONE"], c["KEEP"], c["UNSURE"]))
    with open(a.summary, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(L) + "\n")
    print("parts %d: %s" % (len(out), dict(counts)))
    print("bridge misses %d: %s (used: %s)" % (len(misses), dict(mc), dict(mu)))
    print("->", a.out, a.summary)


if __name__ == "__main__":
    main()
