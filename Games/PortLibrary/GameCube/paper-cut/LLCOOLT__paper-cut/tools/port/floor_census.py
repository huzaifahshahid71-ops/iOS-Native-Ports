#!/usr/bin/env python3
"""Remake look: floor census. The vertical gap between Mario's GameCube floor (what he stands on) and the remake
floor drawn under his feet, over each room's walkable area, measured in the game by the feet probe
($TTYD_REMAKE_FEETLOG, remake_3d_pc.c feetLog + remake_3d_api/feet_probe.inc: the room, skinned shapes, placed
objects, swaps, bends and fits as drawn).

  floor_census.py points ROOM [ROOM ...] --out DIR [--step 12] [--max 220]
        sample points over the GameCube's walkable hit floor (disc m/<room>/d); one input script per room
        (goto X Y Z, wait 31: feetLog writes one line every 30 frames)
  floor_census.py run --exe EXE --out DIR [--rooms a,b] [--jobs 2]
        one game per room (TTYD_MAP, TTYD_FAST, offscreen, fresh user dir), through game_slot.sh
  floor_census.py report --out DIR [--md FILE] [--thresh 3]
        per room: max and p95 |gap| (area weighted), points over the threshold, the failing shapes

Sampling: a 12-unit x/z grid over hit triangles facing up (ny > 0.6), one point per storey (heights 20 apart),
leaving out pass-through, water, spikes and damage floors, the map's animated joints, and anything within 36 of an
exit or pipe hit (bero/dokan: a goto there would leave the room). Points on stairs, slopes, steps and edges are kept
first (they are what fails); flat points fill the rest, each carrying the area it stands for.
Nothing of the disc or the remake dump is written: the points are numbers, the logs the game's own lines.
"""
import argparse
import glob
import json
import math
import os
import re
import shutil
import subprocess
import sys
import time
import struct
from concurrent.futures import ThreadPoolExecutor

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
from gcdisc import Disc  # noqa: E402
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

ISO = os.environ.get("TTYD_ISO") or (glob.glob(os.path.join(REPO, "orig", "G8ME01", "*.iso")) or [""])[0]
SLOT = os.path.join(os.path.dirname(REPO), "game_slot.sh")
LIMIT = int(os.environ.get("CENSUS_LIMIT", "70"))
BAD_ATTR = 0x4 | 0x200 | 0x400 | 0x800 | 0x40000000
EXIT_RE = re.compile(r"bero|dokan", re.I)


# ------------------------------------------------------------------------------------------- GameCube hits ---
def _u32(b, a):
    return struct.unpack_from(">I", b, a)[0]


def _s32(b, a):
    return struct.unpack_from(">i", b, a)[0]


def _f3(b, a):
    return struct.unpack_from(">fff", b, a)


def _cstr(b, a):
    return b[a:b.index(b"\0", a)].decode("ascii", "replace")


def _mat(j):
    sx, sy, sz = j["scale"]
    rx, ry, rz = (math.radians(r) for r in j["rot"])
    cx, sxr, cy, syr, cz, szr = math.cos(rx), math.sin(rx), math.cos(ry), math.sin(ry), math.cos(rz), math.sin(rz)
    R = np.array([[cz * cy, cz * syr * sxr - szr * cx, cz * syr * cx + szr * sxr],
                  [szr * cy, szr * syr * sxr + cz * cx, szr * syr * cx - cz * sxr],
                  [-syr, cy * sxr, cy * cx]]) * np.array([sx, sy, sz])
    L = np.eye(4)
    L[:3, :3] = R
    L[:3, 3] = j["trans"]
    return L


_disc = None


def gc_hits(mp):
    """the hit tree's triangles in world units: (tris (N,3,3), joint name per tri, attr per tri), animated names"""
    global _disc
    if _disc is None:
        _disc = Disc(ISO)
    raw = _disc.read(f"m/{mp}/d")
    _, data_size, rel_count, chunk_count, extern_count = struct.unpack_from(">5i", raw, 0)
    data = raw[0x20:0x20 + data_size]
    at = 0x20 + data_size + rel_count * 4
    chunks = [struct.unpack_from(">II", raw, at + i * 8) for i in range(chunk_count)]
    strings_at = at + chunk_count * 8 + extern_count * 8
    names = {_cstr(raw, strings_at + s): o for o, s in chunks}
    info = names["information"]
    root = _u32(data, info + 4)
    hit_name = _cstr(data, _u32(data, info + 0xC)) if _u32(data, info + 0xC) else ""
    anim = set()
    if "animation_table" in names:
        t = names["animation_table"]
        for i in range(_u32(data, t)):
            h = _u32(data, t + 4 + 4 * i)
            jl = _u32(data, h + 0xC)
            if jl:
                for k in range(_u32(data, jl)):
                    anim.add(_cstr(data, _u32(data, _u32(data, jl + 4 + 4 * k))))

    def mesh_tris(mo):
        out = []
        packed = data[mo + 3]
        n = _s32(data, mo + 4)
        vcd = _u32(data, mo + 0xC)
        pos_arr = _u32(data, vcd)
        frac = _s32(data, vcd + 0x44)
        if not pos_arr:
            return out
        sc = 1.0 / (1 << frac)

        def pos(i):
            x, y, z = struct.unpack_from(">hhh", data, pos_arr + 4 + i * 6)
            return (x * sc, y * sc, z * sc)

        if packed:
            mask = _u32(data, mo + 8)
            stride = 2 * bin(mask & 0xFFF).count("1")
            for j in range(n):
                lst = _u32(data, mo + 0x10 + j * 8)
                cnt = struct.unpack_from(">H", data, lst + 1)[0]
                idx = [struct.unpack_from(">H", data, lst + 3 + k * stride)[0] for k in range(cnt)]
                for k in range(cnt - 2):
                    o = (idx[k], idx[k + 2], idx[k + 1]) if k % 2 == 0 else (idx[k], idx[k + 1], idx[k + 2])
                    out.append([pos(v) for v in o])
            return out
        for j in range(n):
            dl = _u32(data, mo + 0x10 + j * 4)
            vc = _s32(data, dl)
            vs = [pos(struct.unpack_from(">h", data, dl + 4 + k * 0x18)[0]) for k in range(vc)]
            for k in range(vc - 2):
                out.append([vs[k], vs[k + 1], vs[k + 2]])
        return out

    tris, jn, attrs, animated = [], [], [], []

    def walk(o, M, in_hit, attr_up, anim_up):
        while o:
            name = _cstr(data, _u32(data, o))
            j = dict(scale=_f3(data, o + 0x18), rot=_f3(data, o + 0x24), trans=_f3(data, o + 0x30))
            W = M @ _mat(j)
            hit = in_hit or (hit_name != "" and name == hit_name)
            draw = _u32(data, o + 0x58)
            attr = (_s32(data, draw + 8) & 0xFFFFFFFF) if draw else 0
            attr |= attr_up
            an = anim_up or name in anim
            if hit:
                for p in range(_s32(data, o + 0x5C)):
                    mo = _u32(data, o + 0x60 + p * 8 + 4)
                    if mo:
                        try:
                            t = mesh_tris(mo)
                        except Exception:
                            t = []
                        if t:
                            a = np.array(t, dtype=np.float64) @ W[:3, :3].T + W[:3, 3]
                            tris.append(a)
                            jn.extend([name] * len(a))
                            attrs.extend([attr] * len(a))
                            animated.extend([an] * len(a))
            walk(_u32(data, o + 0xC), W, hit, attr_up, an)
            o = _u32(data, o + 0x10)

    walk(root, np.diag([10.0, 10.0, 10.0, 1.0]), False, 0, False)
    T = np.concatenate(tris) if tris else np.zeros((0, 3, 3))
    return T, np.array(jn), np.array(attrs, dtype=np.int64), np.array(animated, dtype=bool)


def floor_at(T, ny, x, z):
    """heights of the up-facing triangles over (x, z)"""
    A, B, C = T[:, 0], T[:, 1], T[:, 2]
    d = (B[:, 2] - C[:, 2]) * (A[:, 0] - C[:, 0]) + (C[:, 0] - B[:, 0]) * (A[:, 2] - C[:, 2])
    ok = np.abs(d) > 1e-9
    d = np.where(ok, d, 1.0)
    l1 = ((B[:, 2] - C[:, 2]) * (x - C[:, 0]) + (C[:, 0] - B[:, 0]) * (z - C[:, 2])) / d
    l2 = ((C[:, 2] - A[:, 2]) * (x - C[:, 0]) + (A[:, 0] - C[:, 0]) * (z - C[:, 2])) / d
    l3 = 1 - l1 - l2
    m = ok & (l1 >= -1e-6) & (l2 >= -1e-6) & (l3 >= -1e-6)
    return (l1 * A[:, 1] + l2 * B[:, 1] + l3 * C[:, 1])[m], np.nonzero(m)[0]


def reachable(T, ny, pts, step):
    """the points Mario can reach from the room's ways in (floors within 60 of an exit hit, and the origin's):
    grid neighbours joined when no GameCube wall crosses the way between them at knee and chest height, up 30 at
    most (a jump), down any; a floor shut in by walls (under a landing, inside a wall's top) is left out"""
    W = T[np.abs(ny) < 0.6]
    P = np.array([[p["x"], p["y"], p["z"]] for p in pts])
    cell = 48.0
    wb = {}
    if len(W):
        wmin = W.min(axis=1)
        wmax = W.max(axis=1)
        for i in range(len(W)):
            for cx in range(int(wmin[i, 0] // cell), int(wmax[i, 0] // cell) + 1):
                for cz in range(int(wmin[i, 2] // cell), int(wmax[i, 2] // cell) + 1):
                    wb.setdefault((cx, cz), []).append(i)

    def blocked(a, b):
        idx = set(wb.get((int(a[0] // cell), int(a[2] // cell)), [])) | set(wb.get((int(b[0] // cell), int(b[2] // cell)), []))
        if not idx:
            return False
        Wi = W[np.array(sorted(idx))]
        base = max(a[1], b[1])
        for hgt in (12.0, 28.0):
            o = np.array([a[0], base + hgt, a[2]])
            d = np.array([b[0] - a[0], 0.0, b[2] - a[2]])
            e1 = Wi[:, 1] - Wi[:, 0]
            e2 = Wi[:, 2] - Wi[:, 0]
            pv = np.cross(d, e2)
            det = np.einsum("ij,ij->i", e1, pv)
            ok = np.abs(det) > 1e-9
            inv = np.where(ok, 1.0 / np.where(ok, det, 1.0), 0.0)
            tv = o - Wi[:, 0]
            u = np.einsum("ij,ij->i", tv, pv) * inv
            qv = np.cross(tv, e1)
            v = np.einsum("ij,j->i", qv, d) * inv
            t = np.einsum("ij,ij->i", e2, qv) * inv
            if np.any(ok & (u >= 0) & (v >= 0) & (u + v <= 1) & (t >= 0) & (t <= 1)):
                return True
        return False

    key = {}
    for i, p in enumerate(pts):
        key.setdefault((math.floor(p["x"] / step), math.floor(p["z"] / step)), []).append(i)
    # (the room's own storey: the origin's floor nearest y 0. House interiors and hidden rooms the scripts move Mario
    # to (usu_00's at y 2016, aji_04's at 1000, tik_19's at -600) stand far above or below it with exits of their
    # own; seeded from those exits, their floors were sampled, and the remake draws them only through the house's
    # own door scene (or not at all), so a `goto` there measured "no remake floor". Exits more than 300 off the
    # room's storey seed nothing)
    near0 = [i for i, p in enumerate(pts) if abs(p["x"]) < 30 and abs(p["z"]) < 30]
    # (a room off the origin, rsh_06_a's roof at x -2720..-720: its exits' storey instead)
    yex = sorted(p["y"] for p in pts if p["dex"] < 60)
    y0 = (min((pts[i]["y"] for i in near0), key=abs) if near0 else yex[len(yex) // 2] if yex else 0.0)
    near0 = [i for i in near0 if abs(pts[i]["y"] - y0) < 60]
    seeds = [i for i, p in enumerate(pts) if p["dex"] < 60 and abs(p["y"] - y0) <= 300]
    seeds += near0
    if not seeds:  # (no exit hits: every point counts)
        return pts
    seen = set(seeds)
    todo = list(seeds)
    while todo:
        i = todo.pop()
        a = P[i]
        kx, kz = math.floor(pts[i]["x"] / step), math.floor(pts[i]["z"] / step)
        for dx, dz in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            for j in key.get((kx + dx, kz + dz), []):
                if j in seen:
                    continue
                b = P[j]
                # (up 30 at most, a jump; down 150 at most: a deeper drop is a pit or the catch plane under a stage,
                # rsh_06_a's ground plane 170-220 under the train roof)
                if b[1] - a[1] > 30 or a[1] - b[1] > 150:
                    continue
                if blocked(a, b):
                    continue
                seen.add(j)
                todo.append(j)
    return [pts[i] for i in sorted(seen)]


def room_points(room, step=12.0, cap=220):
    T, jn, attr, anim = gc_hits(room)
    if len(T) == 0:
        return []
    n = np.cross(T[:, 1] - T[:, 0], T[:, 2] - T[:, 0])
    ln = np.linalg.norm(n, axis=1) + 1e-12
    ny = n[:, 1] / ln
    up = ny > 0.6
    good = up & ((attr & BAD_ATTR) == 0) & ~anim & np.array([not EXIT_RE.search(s) for s in jn], dtype=bool)
    if not good.any():  # (every floor under an animated joint: the train's rsh_* rooms; measured at rest)
        good = up & ((attr & BAD_ATTR) == 0) & np.array([not EXIT_RE.search(s) for s in jn], dtype=bool)
    F = T[up]  # every up-facing hit (for storeys and edges)
    exits = T[np.array([bool(EXIT_RE.search(s)) for s in jn], dtype=bool)]
    ex = exits.reshape(-1, 3) if len(exits) else np.zeros((0, 3))
    # exit triangles' centroids + corners for the distance test
    if len(exits):
        ex = np.concatenate([ex, exits.mean(axis=1)])
    G = T[good]
    Gj = jn[good]
    Gny = ny[good]
    if len(G) == 0:
        return []
    lo = G.reshape(-1, 3).min(axis=0)
    hi = G.reshape(-1, 3).max(axis=0)
    pts = []
    xs = np.arange(math.floor(lo[0] / step) * step + step / 2, hi[0], step)
    zs = np.arange(math.floor(lo[2] / step) * step + step / 2, hi[2], step)
    # (bucket triangles by x/z cell for speed)
    cell = 48.0
    buckets = {}
    tmin = G.min(axis=1)
    tmax = G.max(axis=1)
    for i in range(len(G)):
        for cx in range(int(tmin[i, 0] // cell), int(tmax[i, 0] // cell) + 1):
            for cz in range(int(tmin[i, 2] // cell), int(tmax[i, 2] // cell) + 1):
                buckets.setdefault((cx, cz), []).append(i)
    fb = {}
    fmin = F.min(axis=1)
    fmax = F.max(axis=1)
    for i in range(len(F)):
        for cx in range(int(fmin[i, 0] // cell), int(fmax[i, 0] // cell) + 1):
            for cz in range(int(fmin[i, 2] // cell), int(fmax[i, 2] // cell) + 1):
                fb.setdefault((cx, cz), []).append(i)

    def heights(Tset, bk, x, z):
        idx = bk.get((int(x // cell), int(z // cell)))
        if not idx:
            return np.zeros(0), np.zeros(0, int)
        idx = np.array(idx)
        h, k = floor_at(Tset[idx], None, x, z)
        return h, idx[k]

    for x in xs:
        for z in zs:
            h, k = heights(G, buckets, x, z)
            if len(h) == 0:
                continue
            order = np.argsort(-h)
            used = []
            for o in order:
                y = h[o]
                if any(abs(y - u) < 20 for u in used):
                    continue
                used.append(y)
                dex = (np.min(np.hypot(ex[:, 0] - x, ex[:, 2] - z) + np.where(np.abs(ex[:, 1] - y) < 80, 0, 1e9))
                       if len(ex) else 1e9)
                ti = k[o]
                # local shape: the GameCube floor around (any up hit) at +-8 along x and z, same storey
                rel = []
                for dx, dz in ((8, 0), (-8, 0), (0, 8), (0, -8), (6, 6), (-6, -6), (6, -6), (-6, 6)):
                    hh, _ = heights(F, fb, x + dx, z + dz)
                    hh = hh[np.abs(hh - y) < 45] if len(hh) else hh
                    rel.append(hh[np.argmin(np.abs(hh - y))] - y if len(hh) else None)
                none = sum(r is None for r in rel)
                jumps = [abs(r) for r in rel if r is not None]
                big = max(jumps) if jumps else 0.0
                slope = float(Gny[ti]) < 0.995
                if none >= 1 or big > 30:
                    shape = "edge"
                elif big > 2.5 and not slope:
                    shape = "step"
                elif slope:
                    shape = "slope"
                else:
                    shape = "flat"
                pts.append(dict(x=round(float(x), 1), y=round(float(y), 1), z=round(float(z), 1),
                                j=str(Gj[ti]), shape=shape, dex=float(dex)))
    if not pts:
        return []
    pts = [p for p in reachable(T, ny, pts, step) if p["dex"] >= 36]
    for p in pts:
        p.pop("dex", None)
    if not pts:
        return []
    # keep: all non-flat (to cap*0.6), then flat to cap; weights = cells each kept point stands for, per class
    rng = np.random.default_rng(7)
    out = []
    groups = {}
    for p in pts:
        groups.setdefault(p["shape"] == "flat", []).append(p)
    nonflat = groups.get(False, [])
    flat = groups.get(True, [])
    kn = min(len(nonflat), int(cap * 0.6))
    kf = min(len(flat), cap - kn)
    if kf < cap - kn:  # flat short: more non-flat
        kn = min(len(nonflat), cap - kf)
    for lst, k in ((nonflat, kn), (flat, kf)):
        if not lst or k == 0:
            continue
        sel = rng.choice(len(lst), size=k, replace=False)
        w = len(lst) / k
        for i in sorted(sel):
            q = dict(lst[i])
            q["w"] = round(w, 3)
            out.append(q)
    # a tour: nearest neighbour from the first point (the camera follows Mario)
    left = out[:]
    tour = [left.pop(0)]
    while left:
        a = tour[-1]
        d = [(p["x"] - a["x"]) ** 2 + (p["z"] - a["z"]) ** 2 + 4 * (p["y"] - a["y"]) ** 2 for p in left]
        tour.append(left.pop(int(np.argmin(d))))
    return tour


def write_input(d, pts):
    """the room's input script: wait for control (a battle, a scene), put Mario over the point, let him land and
    the feet probe write its line"""
    with open(os.path.join(d, "input.txt"), "w", newline="\n") as f:
        f.write("wait 90\n")
        for p in pts:
            f.write(f"expect control 3000\ngoto {p['x']} {p['y'] + 3:.1f} {p['z']}\nwait 31\n")
        f.write("wait 40\nend\n")


def cmd_points(a):
    os.makedirs(a.out, exist_ok=True)
    rooms = a.rooms
    if rooms == ["all"]:
        rooms = [r["room"] for r in json.load(open(os.path.join(REPO, "tests", "port", "remake_score", "rooms.json")))["rooms"]]
    for room in rooms:
        try:
            pts = room_points(room, a.step, a.max)
        except Exception as e:  # (a room with no map file of its own)
            print(f"{room}: no points ({e})")
            pts = []
        d = os.path.join(a.out, room)
        os.makedirs(d, exist_ok=True)
        json.dump(pts, open(os.path.join(d, "points.json"), "w"))
        write_input(d, pts)
        from collections import Counter
        print(f"{room}: {len(pts)} points {dict(Counter(p['shape'] for p in pts))}")


# ----------------------------------------------------------------------------------------------------- run ---
def run_room(exe, out, room, story, timeout):
    d = os.path.join(out, room)
    pts = json.load(open(os.path.join(d, "points.json")))
    if LIMIT and len(pts) > LIMIT:  # (fewer flat points: they stand for more area each)
        flat = [i for i, p in enumerate(pts) if p["shape"] == "flat"]
        other = [i for i, p in enumerate(pts) if p["shape"] != "flat"]
        keepf = max(LIMIT - len(other), int(LIMIT * 0.4))
        keepo = LIMIT - min(keepf, len(flat))
        rng = np.random.default_rng(11)
        ko = set(rng.choice(other, size=min(keepo, len(other)), replace=False).tolist()) if other else set()
        kf = set(rng.choice(flat, size=min(keepf, len(flat)), replace=False).tolist()) if flat else set()
        for keep, group in ((ko, other), (kf, flat)):
            for i in keep:
                pts[i]["w"] = pts[i]["w"] * len(group) / len(keep)
        pts = [p for i, p in enumerate(pts) if i in ko or i in kf]
        json.dump(pts, open(os.path.join(d, "points.json"), "w"))
        write_input(d, pts)
    if not pts:
        with open(os.path.join(d, "log.txt"), "w") as f:
            f.write("[census] no points\n")
        return room, "no points"
    user = os.path.join(d, "user")
    shutil.rmtree(user, ignore_errors=True)
    os.makedirs(user)
    with open(os.path.join(user, "settings.txt"), "w", newline="\n") as f:
        for k, v in {"skip_intro": 1, "fullscreen": 0, "discord_status": 0, "settings_hint_shown": 1,
                     "update_check": 0, "paper_notes": 0, "skip_scenes": 1, "skip_any_scene": 1}.items():
            f.write(f"{k}={v}\n")
    env = {k: v for k, v in os.environ.items() if not k.startswith("TTYD_")}
    frames = 90 + 31 * len(pts) + 6000
    env.update(TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_OFFSCREEN="1", TTYD_NO_LAUNCHER="1",
               TTYD_WINDOW_POS="-5000,-5000", SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0", TTYD_WATCHDOG="60",
               TTYD_WINDOW_SIZE="640x360", TTYD_CACHE_DIR=os.path.join(out, ".cache"), TTYD_MAP=room,
               TTYD_STORY=str(story), TTYD_INPUT=os.path.join(d, "input.txt"), TTYD_EXIT_FRAMES=str(frames),
               TTYD_GOD="1", TTYD_AUTO_BATTLE="1", TTYD_AUTO_TEXT="1", TTYD_AUTO_BATTLE_FRAMES="2400",
               TTYD_REMAKE_ROOT=os.environ.get("TTYD_REMAKE_ROMFS", ""),
               TTYD_REMAKE_MODELS="1", TTYD_REMAKE_MAPS="1", TTYD_REMAKE_FEETLOG="1")
    cmd = [exe, ISO]
    if os.path.exists(SLOT):
        cmd = ["bash", SLOT] + cmd
    t0 = time.time()
    with open(os.path.join(d, "log.txt"), "w", encoding="utf-8", errors="replace") as f:
        p = subprocess.Popen(cmd, env=env, stdout=f, stderr=subprocess.STDOUT, cwd=os.path.dirname(exe))
        try:
            p.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            subprocess.run(["taskkill", "/T", "/F", "/PID", str(p.pid)], capture_output=True)
            p.kill()
            p.wait()
            f.write("\n[census] TIMEOUT\n")
    shutil.rmtree(user, ignore_errors=True)
    return room, f"{time.time() - t0:.0f}s rc={p.returncode}"


def limit_points(d):
    """the room's points cut to LIMIT once (flat points first; the rest stand for more area), kept in points.json so
    every pass (before, after) measures the same points"""
    pts = json.load(open(os.path.join(d, "points.json")))
    if not LIMIT or len(pts) <= LIMIT:
        return pts
    flat = [i for i, p in enumerate(pts) if p["shape"] == "flat"]
    other = [i for i, p in enumerate(pts) if p["shape"] != "flat"]
    keepf = max(LIMIT - len(other), int(LIMIT * 0.4))
    keepo = LIMIT - min(keepf, len(flat))
    rng = np.random.default_rng(11)
    ko = set(rng.choice(other, size=min(keepo, len(other)), replace=False).tolist()) if other else set()
    kf = set(rng.choice(flat, size=min(keepf, len(flat)), replace=False).tolist()) if flat else set()
    for keep, group in ((ko, other), (kf, flat)):
        for i in keep:
            pts[i]["w"] = pts[i]["w"] * len(group) / len(keep)
    pts = [p for i, p in enumerate(pts) if i in ko or i in kf]
    json.dump(pts, open(os.path.join(d, "points.json"), "w"))
    return pts


def run_batch(exe, pdir, out, rooms, story, every, wait, extra_env, tag):
    """one game for several rooms: the first by $TTYD_MAP, the others by `practice warp`; the log is cut per room"""
    bdir = os.path.join(out, "_batch_" + tag)
    shutil.rmtree(bdir, ignore_errors=True)
    user = os.path.join(bdir, "user")
    os.makedirs(user)
    with open(os.path.join(user, "settings.txt"), "w", newline="\n") as f:
        for k, v in {"skip_intro": 1, "fullscreen": 0, "discord_status": 0, "settings_hint_shown": 1,
                     "update_check": 0, "paper_notes": 0, "skip_scenes": 1, "skip_any_scene": 1}.items():
            f.write(f"{k}={v}\n")
    lines = []
    frames = 0
    # $CENSUS_SHOTS: a JSON {room: [point index, ...]}: a still at each (the tear check: a bend that shears a wall or
    # opens a seam still passes the feet probe), named <first room>__<room>_p<index>
    shots = json.load(open(os.environ["CENSUS_SHOTS"])) if os.environ.get("CENSUS_SHOTS") else {}
    for n, room in enumerate(rooms):
        pts = json.load(open(os.path.join(pdir, room, "points.json")))
        if n == 0:
            lines.append("wait 90")
        else:
            lines += [f"practice warp {room}", "wait 60"]
        for i, p in enumerate(pts):
            lines += ["expect control 1500", f"goto {p['x']} {p['y'] + 3:.1f} {p['z']}", f"wait {wait}"]
            if i in shots.get(room, []):
                lines += ["wait 30", f"shot {room}_p{i}"]
                frames += 40
        frames += 200 + (wait + 2) * len(pts)
    lines += ["wait 20", "end"]
    with open(os.path.join(bdir, "input.txt"), "w", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    env = {k: v for k, v in os.environ.items() if not k.startswith("TTYD_")}
    env.update(TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_OFFSCREEN="1", TTYD_NO_LAUNCHER="1",
               TTYD_WINDOW_POS="-5000,-5000", SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0", TTYD_WATCHDOG="60",
               TTYD_WINDOW_SIZE="640x360", TTYD_CACHE_DIR=os.path.join(out, ".cache"), TTYD_MAP=rooms[0],
               TTYD_STORY=str(story), TTYD_INPUT=os.path.join(bdir, "input.txt"),
               TTYD_EXIT_FRAMES=str(frames + 20000), TTYD_GOD="1", TTYD_AUTO_BATTLE="1", TTYD_AUTO_TEXT="1",
               TTYD_AUTO_BATTLE_FRAMES="2400",
               TTYD_REMAKE_ROOT=os.environ.get("TTYD_REMAKE_ROMFS", ""),
               TTYD_REMAKE_MODELS="1", TTYD_REMAKE_MAPS="1", TTYD_REMAKE_FEETLOG="1",
               TTYD_REMAKE_FEETLOG_EVERY=str(every))
    if shots:
        env.update(TTYD_SHOT_FINAL="1", TTYD_SHOT_DIR=os.path.join(out, "shots"), TTYD_WINDOW_SIZE="960x540")
    env.update(extra_env)
    cmd = [exe, ISO]
    if os.path.exists(SLOT):
        cmd = ["bash", SLOT] + cmd
    t0 = time.time()
    log = os.path.join(bdir, "log.txt")
    stuck = None
    with open(log, "w", encoding="utf-8", errors="replace") as f:
        p = subprocess.Popen(cmd, env=env, stdout=f, stderr=subprocess.STDOUT, cwd=os.path.dirname(exe))
        limit = time.time() + 240 + 150 * len(rooms)
        # (a room that holds the controls for good, a scene or a battle that never ends: two failed `expect control`
        # in one room stop the game; the rooms after it go to a new game)
        while p.poll() is None:
            time.sleep(5)
            try:
                tail = open(log, encoding="utf-8", errors="replace").read()
            except OSError:
                tail = ""
            warps = [m.group(1) for m in re.finditer(r"\[input\] frame \d+: practice warp (\S+)", tail)]
            cur = warps[-1] if warps else rooms[0]
            since = tail[tail.rfind(f"practice warp {cur}"):] if warps else tail
            if since.count("FAIL: expect control") >= 2 or time.time() > limit:
                stuck = cur if time.time() <= limit else None
                subprocess.run(["taskkill", "/T", "/F", "/PID", str(p.pid)], capture_output=True)
                p.kill()
                p.wait()
                f.write(f"\n[census] {'STUCK in ' + cur if stuck else 'TIMEOUT'}\n")
                break
    # cut per room: from the room's warp (the first: the start) to the next warp
    txt = open(log, encoding="utf-8", errors="replace").read().splitlines()
    seg = {rooms[0]: []}
    cur = rooms[0]
    for ln in txt:
        m = re.search(r"\[input\] frame \d+: practice warp (\S+)", ln)
        if m and m.group(1) in rooms:
            cur = m.group(1)
            seg[cur] = []
            continue
        seg[cur].append(ln)
    done = []
    for room in rooms:
        d = os.path.join(out, room)
        os.makedirs(d, exist_ok=True)
        shutil.copy(os.path.join(pdir, room, "points.json"), os.path.join(d, "points.json"))
        # (a room's lines count only once the game says it is there: its expect lines name the map; a warp that
        # failed or landed late would otherwise pair this room's points with the last room's lines)
        if room in seg:
            body = seg[room]
            ok = [i for i, ln in enumerate(body) if f"map '{room}'" in ln]
            if not ok:
                continue
            seg[room] = body[ok[0]:]
            with open(os.path.join(d, "log.txt"), "w", encoding="utf-8") as f:
                f.write("\n".join(seg[room]) + "\n")
            done.append(room)
    shutil.rmtree(user, ignore_errors=True)
    res = f"{tag}: {len(done)}/{len(rooms)} rooms in {time.time() - t0:.0f}s rc={p.returncode}"
    if stuck is not None:
        res += f" (stuck in {stuck})"
        rest = rooms[rooms.index(stuck) + 1:]
        if rest:
            res += "; " + run_batch(exe, pdir, out, rest, story, every, wait, extra_env, tag + "r")
    return res


def cmd_batch(a):
    rooms = a.rooms.split(",") if a.rooms else sorted(os.path.basename(os.path.dirname(p))
                                                      for p in glob.glob(os.path.join(a.points, "*", "points.json")))
    keep = []
    for r in rooms:
        if limit_points(os.path.join(a.points, r)):
            keep.append(r)
    if a.skip_done:
        keep = [r for r in keep if not os.path.exists(os.path.join(a.out, r, "log.txt"))]
    extra = dict(kv.split("=", 1) for kv in a.env)
    batches = [keep[i:i + a.batch] for i in range(0, len(keep), a.batch)]
    with ThreadPoolExecutor(a.jobs) as ex:
        for res in ex.map(lambda ib: run_batch(a.exe, a.points, a.out, ib[1], a.story, a.every, a.wait, extra,
                                               f"{ib[0]:03d}"), enumerate(batches)):
            print(res, flush=True)


def cmd_run(a):
    rooms = a.rooms.split(",") if a.rooms else sorted(os.path.basename(os.path.dirname(p))
                                                      for p in glob.glob(os.path.join(a.out, "*", "points.json")))
    if a.skip_done:
        rooms = [r for r in rooms if not os.path.exists(os.path.join(a.out, r, "log.txt"))]
    with ThreadPoolExecutor(a.jobs) as ex:
        for room, res in ex.map(lambda r: run_room(a.exe, a.out, r, a.story, a.timeout), rooms):
            print(f"{room}: {res}", flush=True)


# -------------------------------------------------------------------------------------------------- report ---
FEET = re.compile(r"\[remake3d\] feet at (-?[\d.]+) (-?[\d.]+) (-?[\d.]+): gc floor (none )?(-?[\d.]+), remake floor "
                  r"(none )?(-?[\d.]+) \(([^)]*)\), dy (-?[\d.]+); sight [^;]*; on ([^;]*); gc hit ([^;]*); gc part ([^;\n]*)(.*)")
STAIR_RE = re.compile(r"stair|step|kaidan|kaidn|dan_|Ladder", re.I)


def parse(room, out):
    d = os.path.join(out, room)
    pts = json.load(open(os.path.join(d, "points.json")))
    try:
        txt = open(os.path.join(d, "log.txt"), encoding="utf-8", errors="replace").read()
    except OSError:
        return pts, []
    rows = []
    for m in FEET.finditer(txt):
        x, y, z = float(m.group(1)), float(m.group(2)), float(m.group(3))
        rest = m.group(13)
        if "battle" in rest or "no room" in rest or m.group(4):
            continue
        if m.group(10).strip().endswith(" above") and not m.group(6):
            # (only a surface over him: no remake floor under his feet at all, counted with "none")
            m_rm_none = True
        else:
            m_rm_none = bool(m.group(6))
        fo = re.search(r"feetoff (-?[\d.]+)", rest)
        off = float(fo.group(1)) if fo else 0.0
        # (dy: the gap as seen, the character drawn `off` over the GameCube floor; raw: the floors' own gap)
        rows.append(dict(x=x, y=y, z=z, gc=float(m.group(5)), rm=None if m_rm_none else float(m.group(7)),
                         mat=m.group(8), dy=float(m.group(9)) - off, raw=float(m.group(9)), off=off,
                         on=m.group(10).strip(), hit=m.group(11).strip(), part=m.group(12).strip()))
    # each log row to the target point it belongs to (nearest in x/z within 6, same storey within 30)
    P = np.array([[p["x"], p["y"], p["z"]] for p in pts]) if pts else np.zeros((0, 3))
    got = {}
    for r in rows:
        if not len(P):
            break
        dd = np.hypot(P[:, 0] - r["x"], P[:, 2] - r["z"]) + np.where(np.abs(P[:, 1] - r["gc"]) < 30, 0, 1e9)
        i = int(np.argmin(dd))
        if dd[i] < 6:  # (the last line at a point: he has landed)
            r["shape"] = pts[i]["shape"]
            r["w"] = pts[i]["w"]
            r["j"] = pts[i]["j"]
            r["pt"] = i
            got[i] = r
    return pts, [got[i] for i in sorted(got)]


def shape_of(r):
    s = r["shape"]
    if STAIR_RE.search(r["on"]) or STAIR_RE.search(r["j"]) or STAIR_RE.search(r["hit"]):
        return "stairs"
    return s


def cmd_report(a):
    rooms = sorted(os.path.basename(os.path.dirname(p)) for p in glob.glob(os.path.join(a.out, "*", "points.json")))
    res = []
    allrows = {}
    for room in rooms:
        pts, rows = parse(room, a.out)
        log = os.path.join(a.out, room, "log.txt")
        status = "ok"
        if not pts:
            status = "no points"
        elif not os.path.exists(log):
            status = "not run"
        elif not rows:
            status = "no feet lines"
        if not rows:
            res.append(dict(room=room, status=status, n=len(pts), got=0))
            continue
        allrows[room] = rows
        none = [r for r in rows if r["rm"] is None]
        have = [r for r in rows if r["rm"] is not None]
        g = np.array([abs(r["dy"]) for r in have]) if have else np.zeros(0)
        w = np.array([r["w"] for r in have]) if have else np.zeros(0)
        p95 = 0.0
        if len(g):
            o = np.argsort(g)
            cw = np.cumsum(w[o]) / w.sum()
            p95 = float(g[o][min(len(o) - 1, int(np.searchsorted(cw, 0.95)))])
        over = [r for r in have if abs(r["dy"]) > a.thresh]
        from collections import Counter
        shapes = Counter(shape_of(r) for r in over)
        sunk = sum(1 for r in over if r["dy"] > 0)
        # (no remake surface under a point away from an edge: Mario inside remake geometry or over a hole, as off as it
        # gets; at an edge the GameCube floor runs on under the walls Mario's body keeps him from: not counted)
        hole = [r for r in none if r["shape"] != "edge"]
        wover = sum(r["w"] for r in over) / max(1e-9, sum(r["w"] for r in rows))
        whole = sum(r["w"] for r in over + hole) / max(1e-9, sum(r["w"] for r in rows))
        worst = max(have, key=lambda r: abs(r["dy"])) if have else None
        if len(rows) < 0.5 * len(pts):
            status = f"partial {len(rows)}/{len(pts)}"
        res.append(dict(room=room, status=status, n=len(pts), got=len(rows), none=len(none),
                        max=float(g.max()) if len(g) else 0.0, p95=p95, over=len(over), sunk=sunk,
                        area_over=wover, holes=len(hole), area_off=whole, shapes=dict(shapes),
                        worst=(f"{worst['dy']:+.1f} at {worst['x']:.0f},{worst['gc']:.0f},{worst['z']:.0f} on "
                               f"{worst['on']} ({shape_of(worst)}; gc {worst['hit']})") if worst else ""))
    json.dump(res, open(os.path.join(a.out, "census.json"), "w"), indent=1)
    json.dump(allrows, open(os.path.join(a.out, "rows.json"), "w"))
    ok = [r for r in res if r.get("got")]
    for r in sorted(ok, key=lambda r: (-r["over"], -r["max"])):
        print(f"{r['room']:9} pts {r['got']:3}/{r['n']:3} none {r['none']:3} max {r['max']:6.1f} p95 {r['p95']:5.1f} "
              f"over {r['over']:3} ({100*r['area_over']:4.1f}% area) sunk {r['sunk']:3} {r['shapes']}  {r['status']}")
    for r in res:
        if not r.get("got"):
            print(f"{r['room']:9} {r['status']}")


def main():
    ap = argparse.ArgumentParser()
    sp = ap.add_subparsers(dest="cmd", required=True)
    p = sp.add_parser("points")
    p.add_argument("rooms", nargs="+")
    p.add_argument("--out", required=True)
    p.add_argument("--step", type=float, default=12.0)
    p.add_argument("--max", type=int, default=100)
    p = sp.add_parser("run")
    p.add_argument("--exe", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--rooms", default="")
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--story", type=int, default=405)
    p.add_argument("--timeout", type=int, default=900)
    p.add_argument("--skip-done", action="store_true")
    p = sp.add_parser("batch")
    p.add_argument("--exe", required=True)
    p.add_argument("--points", required=True)
    p.add_argument("--out", required=True)
    p.add_argument("--rooms", default="")
    p.add_argument("--jobs", type=int, default=2)
    p.add_argument("--batch", type=int, default=12)
    p.add_argument("--story", type=int, default=405)
    p.add_argument("--every", type=int, default=6)
    p.add_argument("--wait", type=int, default=9)
    p.add_argument("--env", action="append", default=[])
    p.add_argument("--skip-done", action="store_true")
    p = sp.add_parser("report")
    p.add_argument("--out", required=True)
    p.add_argument("--thresh", type=float, default=3.0)
    a = ap.parse_args()
    {"points": cmd_points, "run": cmd_run, "batch": cmd_batch, "report": cmd_report}[a.cmd](a)


if __name__ == "__main__":
    main()
