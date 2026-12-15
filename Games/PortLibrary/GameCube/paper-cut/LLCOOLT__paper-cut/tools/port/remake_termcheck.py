#!/usr/bin/env python3
"""Remake look, term by term: our renderer's per-pixel lighting against the remake's lighting chain evaluated on the
same inputs.

The game's term dump ($TTYD_REMAKE_TERMDUMP, port/include/port/remake_termdump.h) writes one frame of a room: the
room light pass's own per-pixel values (its taps) and, in the isolation runs, the inputs one at a time (the albedo,
the baked map's texels, the probes' light, the sky's light, the sun's, the lamps'). This tool evaluates the remake's
chain on those inputs, pixel by pixel, and says where ours parts from it:

  visibilities   p (the cascade's), Vrt = 1 - D (1 - p), w = 1 - max(0, max(N.L, 0) (1 - p) T),
                 Vb = min(g + l, 1), V_sun = mix(min(Vb, Vrt), Vb Vrt, R),
                 q = max(0, (k - 1) + (2 - k) (0.5 N.L + 0.5))^kexp, V_ibl = mix(min(Vb, 1 + q (Vrt - 1)), ..., R)
  terms          sun = A x sunColour x max(N.L, 0) x V_sun;  GI = A x probe light x indirectGain;
                 amb = A x globalAmbient;  iblD = A x the diffuse cube at N x its multiplier x V_ibl;
                 lamps (ours, as drawn); emission and the add colour (none on the rooms' world surfaces)
  occlusion      ao = min(w, O), aoT = mix(ao, 1, A x aoAlbedoMix); out = (sum of the terms) x aoT
  display        x = out x 2^bias, the GT curve, the sRGB encode

A is the diffuse albedo (linear), O, g, l the baked map's red, green and blue (sRGB, decoded once). The chain is our
written behaviour notes on how the remake lights a pixel; the constants come from the player's own remake files
through remake_parity.py's readers (never written into the tree). Our output: each term is the light the pass gives a run
that has only that light (its base x the pass's own factor, linear, exposure taken out).

  remake_termcheck.py run   --rooms gor_01,win_00 [--out DIR] [--jobs 6]      the game runs (one per room x mode)
  remake_termcheck.py check --out DIR [--rooms ...] [--report FILE]           the per-term check and heat maps

Outputs: DIR/<room>/ (heat maps, the room's sheet), DIR/termcheck.json, and --report (Markdown tables). Keep DIR
outside the tree: the dump holds the remake's pictures.
"""
import argparse
import glob
import json
import math
import os
import shutil
import subprocess
import sys
import threading
import time

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
try:
    import local_paths  # noqa: F401,E402  (this machine's paths: git-ignored local-docs/paths.env)
except ImportError:
    pass
import remake_parity as rp  # noqa: E402

ISOS = ["full", "albedo", "bake", "giraw", "iblraw", "sunraw", "gi", "ibl", "sun", "lamp"]
SLOTS = ["base", "normal", "viewpos", "vis", "occ", "kept", "a0", "amb", "sw", "iw", "litdisp", "lamp", "hl_lin",
         "refl", "glow", "final"]
SI = {n: i for i, n in enumerate(SLOTS)}
LUM = np.array([0.2126, 0.7152, 0.0722], np.float32)

# ---------------------------------------------------------------------------------------------- the game runs ---
RUN_SETTINGS = dict(rp.RUN_SETTINGS)


def run_one(job):
    room, iso, a, slot = job
    d = os.path.join(a.out, "runs", room + "." + iso)
    dump = os.path.join(a.out, "dump")
    os.makedirs(dump, exist_ok=True)
    if a.keep and os.path.exists(os.path.join(dump, "%s.%s.gpu.json" % (room, iso))):
        return "%s.%s: kept" % (room, iso)
    shutil.rmtree(d, ignore_errors=True)
    user = os.path.join(d, "user")
    os.makedirs(user)
    with open(os.path.join(user, "settings.txt"), "w") as f:
        f.write("".join("%s=%s\n" % kv for kv in RUN_SETTINGS.items()))
    inp = os.path.join(d, "input.txt")
    with open(inp, "w") as f:
        # (--pre ROOM=LINES: input lines once the room is in, ';' between: goto X Y Z for a reference's framing)
        pre = "".join(v.split("=", 1)[1].replace(";", "\n") + "\n" for v in (a.pre or []) if v.split("=", 1)[0] == room)
        f.write("wait_map %s 1500\n%swait %d\nend\n" % (room, pre, a.at + 240))
    env = dict(os.environ, TTYD_OFFSCREEN="1", TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_STORY=str(a.story),
               TTYD_PARTY="1", TTYD_MAP=room, TTYD_INPUT=inp, TTYD_WINDOW_POS="-5000,-5000",
               SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0", TTYD_WINDOW_SIZE=a.size, TTYD_REMAKE_ROOT=a.remake,
               TTYD_GOD="1", TTYD_AUTO_TEXT="1", TTYD_DISC_DIRECT="1", TTYD_SHOT_DIR=d, TTYD_REMAKE_ROOMS_DEV="1",
               TTYD_REMAKE_TERMDUMP=dump, TTYD_REMAKE_TERMDUMP_ISO=iso, TTYD_REMAKE_TERMDUMP_AT=str(a.at),
               TTYD_CACHE_DIR=os.path.join(a.out, ".cache", "slot%d" % slot))
    if iso == "full":
        env["TTYD_REMAKE_PARITY_DUMP"] = os.path.join(a.out, "parity", room)
    for kv in a.env or []:
        k, v = kv.split("=", 1)
        env[k] = v
    os.makedirs(env["TTYD_CACHE_DIR"], exist_ok=True)
    cmd = [a.exe, a.iso]
    if a.slots and os.path.exists(a.slots):
        cmd = ["bash", a.slots] + cmd
    t0 = time.time()
    with open(os.path.join(d, "stdout.log"), "w", encoding="utf-8", errors="replace") as log:
        try:
            rc = subprocess.run(cmd, env=env, stdout=log, stderr=subprocess.STDOUT, timeout=a.timeout,
                                cwd=os.path.dirname(a.exe)).returncode
        except subprocess.TimeoutExpired:
            rc = "timeout"
    shutil.rmtree(user, ignore_errors=True)
    ok = os.path.exists(os.path.join(dump, "%s.%s.gpu.json" % (room, iso)))
    return "%s.%s: rc=%s %s %.0fs" % (room, iso, rc, "dumped" if ok else "NO DUMP", time.time() - t0)


def cmd_run(a):
    from concurrent.futures import ThreadPoolExecutor
    import queue
    slots = queue.Queue()
    for i in range(a.jobs):
        slots.put(i)
    lock = threading.Lock()

    def job(x):
        s = slots.get()
        try:
            line = run_one(x + (s,))
        finally:
            slots.put(s)
        with lock:
            print(line, flush=True)

    jobs = [(r, i, a) for r in a.rooms.split(",") if r for i in (a.isos.split(",") if a.isos else ISOS)]
    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(job, jobs))


# ------------------------------------------------------------------------------------------- reading the dump ---
class Dump:
    def __init__(self, folder, room, iso):
        self.tag = "%s.%s" % (room, iso)
        base = os.path.join(folder, self.tag)
        self.ok = os.path.exists(base + ".gpu.json") and os.path.exists(base + ".json")
        if not self.ok:
            return
        self.c = json.load(open(base + ".json"))
        g = json.load(open(base + ".gpu.json"))
        self.w, self.h = g["width"], g["height"]
        self._s = {}
        self.base = base

    def s(self, name):
        if name not in self._s:
            a = np.fromfile(self.base + ".t%02d.f32" % SI[name], np.float32)
            self._s[name] = a.reshape(self.h, self.w, 4)
        return self._s[name]


def to_linear(c):
    """the pass's to_linear (the display encode taken back; past 1 its power)"""
    x = np.maximum(c, 0.0)
    lo = x / 12.92
    mid = ((x + 0.055) / 1.055) ** 2.4
    hi = x ** 2.4
    return np.where(x > 1.0, hi, np.where(x <= 0.04045, lo, mid))


def srgb_decode(c):
    c = np.clip(c, 0.0, 1.0)
    return np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)


def srgb_encode(x):
    x = np.clip(x, 0.0, 1.0)
    return np.where(x < 0.0031308, 12.92 * x, 1.055 * np.power(np.maximum(x, 1e-7), 1 / 2.4) - 0.055)


def gt(x, P, a, m, l, c, b, e=1.0):
    """the GT tone curve (2017), per channel, as our tone pass draws it"""
    x = np.maximum(x, 0.0)
    if abs(e - 1.0) >= 0.001:
        x = np.power(np.maximum(x, 1e-8), e)
    m = max(m, 1e-4)
    l0 = (P - m) * l / a
    S0 = m + l0
    S1 = m + a * l0
    C2 = max(P - S1, 1e-6)
    CP = -(a * P / C2) / P
    T = m * np.power(np.maximum(x / m, 1e-8), c) + b
    L = m + a * (x - m)
    S = P - C2 * np.exp(CP * (x - S0))
    q = np.clip(x / m, 0.0, 1.0)
    w0 = 1.0 - q * q * (3.0 - 2.0 * q)
    w2 = (x >= S0).astype(np.float32)
    w1 = 1.0 - w0 - w2
    return np.clip(T * w0 + L * w1 + S * w2, 0.0, 1.0)


def inv_shown(dump):
    """rset::shownGx taken back (a display level -> the light it stands for), from the dump's table"""
    lv = np.array(dump.c["shown_levels"], np.float64)
    vv = np.array(dump.c["shown_values"], np.float64)
    order = np.argsort(vv)
    vv, lv = vv[order], lv[order]
    keep = np.concatenate([[True], np.diff(vv) > 0])
    vv, lv = vv[keep], lv[keep]
    return lambda d: np.interp(d, vv, lv).astype(np.float32)


def read_exr(path):
    """a scanline EXR, uncompressed (half or float channels): {channel: h x w float32}"""
    import struct
    f = open(path, "rb").read()
    i, hdr = 8, {}
    while f[i] != 0:
        j = f.index(b"\0", i)
        k = f.index(b"\0", j + 1)
        size = int.from_bytes(f[k + 1:k + 5], "little")
        hdr[f[i:j].decode()] = f[k + 5:k + 5 + size]
        i = k + 5 + size
    i += 1
    if hdr.get("compression", b"\0") != b"\0":
        raise ValueError("%s: compressed EXR" % path)
    ch, c, p = [], hdr["channels"], 0
    while c[p] != 0:
        q = c.index(b"\0", p)
        ch.append((c[p:q].decode(), struct.unpack("<i", c[q + 1:q + 5])[0]))
        p = q + 17
    x0, y0, x1, y1 = struct.unpack("<4i", hdr["dataWindow"])
    w, h = x1 - x0 + 1, y1 - y0 + 1
    off = np.frombuffer(f, np.uint64, h, i)
    out = {n: np.zeros((h, w), np.float32) for n, _ in ch}
    for r in range(h):
        o = int(off[r])
        y = struct.unpack("<i", f[o:o + 4])[0]
        o += 8
        for n, t in ch:
            dt, bs = (np.float16, 2) if t == 1 else (np.float32, 4)
            out[n][y - y0] = np.frombuffer(f, dt, w, o).astype(np.float32)
            o += w * bs
    return out


def floor_split(ratio, mask):
    """a level floor's irrad (light over albedo) split into its lit and shadowed pixels: medians of each side of
    the geometric middle between the 10th and 90th percentiles"""
    r = ratio[mask]
    r = r[np.isfinite(r) & (r > 0)]
    if r.size < 200:
        return None
    lo, hi = np.percentile(r, 10), np.percentile(r, 90)
    cut = math.sqrt(max(lo, 1e-6) * max(hi, 1e-6))
    lit, sh = r[r >= cut], r[r < cut]
    return {"lit": float(np.median(lit)), "shadow": float(np.median(sh)) if sh.size > 50 else None,
            "p5": float(np.percentile(r, 5)), "lit_share": float(lit.size / r.size), "n": int(r.size)}


def emu_floor(folder):
    """the remake's own frame (an emulator capture's passes, folder/passes.json): its deferred light over its
    G-buffer albedo on the level floor. The G-buffer is the first pass with three colour targets, the light the first
    pass after it with a float target, an 8-bit one and the depth; images are bottom-up (flipped here)"""
    from PIL import Image
    meta = json.load(open(os.path.join(folder, "passes.json")))
    gbuf = light = None
    for ps in meta["passes"]:
        if not ps.get("kept"):
            continue
        cols = [t["file"] for t in ps["targets"] if not t.get("depth")]
        if gbuf is None and len(cols) == 3:
            gbuf = cols
        elif (gbuf is not None and light is None and len(cols) == 2 and cols[0].endswith(".exr") and
              "R8G8B8A8" in cols[1] and any(t.get("depth") for t in ps["targets"])):
            light = cols[0]  # (the deferred light: a float target, an 8-bit one beside it, the scene's depth)
    if gbuf is None or light is None:
        return None
    pd = os.path.join(folder, "passes")
    L = read_exr(os.path.join(pd, light))
    rgb = np.stack([L["R"], L["G"], L["B"]], -1)[::-1]
    A = np.asarray(Image.open(os.path.join(pd, gbuf[0])).convert("RGB"), np.float32)[::-1] / 255.0
    N = np.asarray(Image.open(os.path.join(pd, gbuf[1])).convert("RGB"), np.float32)[::-1] / 255.0
    # (its level floor: the normal target's up value, the most common bright green at the frame's lower half)
    lower = N[N.shape[0] // 2:]
    g = np.round(lower[..., 1], 2)
    up = np.bincount((g[g > 0.6] * 100).astype(int)).argmax() / 100.0
    floor = (np.abs(N[..., 1] - up) < 0.02) & (np.abs(N[..., 0] - 0.5) < 0.03)
    ratio = (rgb @ LUM) / np.maximum(A @ LUM, 1e-3)
    st = floor_split(ratio, floor & (A @ LUM > 0.01))
    if st:
        st["light"] = light
        st["albedo"] = gbuf[0]
    return st


def mat34(v):
    m = np.array(v, np.float64).reshape(3, 4)
    return m[:, :3]


# ------------------------------------------------------------------------------------- the remake's constants ---
def remake_constants(a, room, parity):
    """the remake's values for the room-state our full run dumped (its set and category)"""
    rm = rp.Remake(a.remake)
    sset = parity.get("set") if parity else None
    cat = parity.get("category", "") if parity else ""
    e = rp.Expected(rm, room, sset, "" if cat == "default" else cat)
    return e.v


def ours_parity(a, room):
    fs = sorted(glob.glob(os.path.join(a.out, "parity", room, "*.json")))
    for f in fs:
        try:
            d = json.load(open(f))
        except ValueError:
            continue
        if d.get("room") == room or len(fs) == 1:
            return d
    return json.load(open(fs[0])) if fs else None


CONST_FIELDS = ["gi.indirect", "gi.saturation", "sun.rgb", "sun.toward", "ambient.rgb", "ibl.diffuse",
                "ibl.name_diff", "shadow.sun_on", "shadow.darkness", "shadow.to_occlusion", "shadow.diff_ibl_k",
                "shadow.diff_ibl_exp", "shadow.mul_bake_ratio", "shadow.toward", "ao.mix_albedo", "hl.intensity",
                "exposure.mul", "tone.max_brightness", "tone.contrast", "tone.linear_start", "tone.linear_length",
                "tone.black_tightness", "bloom.on"]


def fnum(x):
    if isinstance(x, bool):
        return "on" if x else "off"
    if isinstance(x, (int, float)):
        return "%.4g" % x
    if isinstance(x, list):
        return "(" + ", ".join("%.3g" % v for v in x) + ")"
    return str(x)


def same(a, b):
    if isinstance(a, list) and isinstance(b, list) and len(a) == len(b):
        return all(same(x, y) for x, y in zip(a, b))
    if isinstance(a, bool) or isinstance(b, bool):
        return bool(a) == bool(b)
    if isinstance(a, (int, float)) and isinstance(b, (int, float)):
        return abs(a - b) <= 1e-3 + 1e-3 * abs(b)
    return a == b


# ------------------------------------------------------------------------------------------------- the check ---
SPLIT = {}  # (check_room) "lit" / "shadow": the cascade's lit (p > 0.99) and shadowed (p < 0.5) pixels


def stats(ours, spec, mask, floor):
    """relative error of luminance-like values: median, p95, the share past 5%, and the median ratio ours/spec
    (all pixels, then the cascade's lit and shadowed ones apart)"""
    o, s = ours[mask], spec[mask]
    if o.size == 0:
        return None
    rel = np.abs(o - s) / np.maximum(np.abs(s), floor)
    ratio = (np.maximum(ours, 0) + floor) / (np.maximum(spec, 0) + floor)
    st = {"n": int(o.size), "med": float(np.median(rel)), "p95": float(np.percentile(rel, 95)),
          "off5": float(np.mean(rel > 0.05)), "ratio": float(np.median(ratio[mask])),
          "ours": float(np.median(o)), "spec": float(np.median(s))}
    for k, m in SPLIT.items():
        mm = mask & m
        st["ratio_" + k] = float(np.median(ratio[mm])) if mm.sum() > 50 else None
        st["n_" + k] = int(mm.sum())
    return st


def abs_stats(ours, spec, mask, tol):
    """absolute differences (directions' cosines): median, p95, the share past tol, the median difference"""
    o, s = ours[mask], spec[mask]
    if o.size == 0:
        return None
    d = np.abs(o - s)
    return {"n": int(o.size), "med": float(np.median(d)), "p95": float(np.percentile(d, 95)),
            "off5": float(np.mean(d > tol)), "ratio": float(np.median(o - s)),
            "ours": float(np.median(o)), "spec": float(np.median(s)), "abs": True}


def heat(path, ours, spec, mask, floor, absolute=False):
    from PIL import Image
    if absolute:
        t = np.clip((ours - spec) / 0.5, -1, 1)
    else:
        t = np.clip(np.log2((np.maximum(ours, 0) + floor) / (np.maximum(spec, 0) + floor)) / 2.0, -1, 1)
    # blue (ours lower) - white - red (ours higher); masked dark grey
    r = np.where(t > 0, 1.0, 1.0 + t)
    g = 1.0 - np.abs(t)
    b = np.where(t < 0, 1.0, 1.0 - t)
    img = np.stack([r, g, b], -1)
    img[~mask] = 0.15
    Image.fromarray((img * 255).astype(np.uint8)).save(path)
    return path


def sheet(path, items, w, h):
    from PIL import Image, ImageDraw
    cols = 4
    sw, sh = w // 2, h // 2
    rows = (len(items) + cols - 1) // cols
    out = Image.new("RGB", (cols * sw, rows * (sh + 18)), (24, 24, 24))
    dr = ImageDraw.Draw(out)
    for i, (label, p) in enumerate(items):
        im = Image.open(p).convert("RGB").resize((sw, sh))
        x, y = (i % cols) * sw, (i // cols) * (sh + 18)
        out.paste(im, (x, y + 18))
        dr.text((x + 4, y + 3), label, fill=(230, 230, 230))
    out.save(path)


def check_room(a, room):
    D = {iso: Dump(os.path.join(a.out, "dump"), room, iso) for iso in ISOS}
    missing = [i for i, d in D.items() if not d.ok]
    if "full" in missing:
        return {"room": room, "error": "no full dump"}
    full = D["full"]
    w, h = full.w, full.h
    par = ours_parity(a, room)
    rc = remake_constants(a, room, par)
    ofl = (par or {}).get("fields", {})
    consts = [{"field": k, "ours": ofl.get(k), "remake": rc.get(k),
               "match": same(ofl.get(k), rc.get(k)) if k in ofl and k in rc else None} for k in CONST_FIELDS]

    # ---- masks: a lit world pixel (normal, depth, not paper, not glowing), the same surface in every run
    nrm = full.s("normal")
    occ = full.s("occ")
    flags = occ[..., 3]
    paper = occ[..., 2] > 0.5
    glowing = (np.floor(flags / 8.0) % 2) > 0.5  # (level + 8 glowing + 16 custom bloom)
    # (a custom-bloom shape is lit as any other: kept)
    leaf = (np.floor(flags / 32.0) % 2) > 0.5  # (+ 32 a tracing-paper leaf's mark: forward-lit, not the pass's)
    world = (nrm[..., 3] > 0.5) & ~paper & ~glowing & ~leaf
    d0 = full.s("viewpos")[..., 3]
    for iso, d in D.items():
        if d.ok and iso != "full" and (d.w, d.h) == (w, h):
            world &= np.abs(d.s("viewpos")[..., 3] - d0) <= 2e-4 * np.maximum(np.abs(d0), 1e-3)
    inv = inv_shown(full)
    have = {i: D[i].ok and (D[i].w, D[i].h) == (w, h) for i in ISOS}

    def lin3(x):
        return x[..., :3]

    def Y(x):
        return x @ LUM

    e_ours = max(float(full.c["exposure"]), 1e-6)
    # ---- the inputs
    A = srgb_decode(lin3(D["albedo"].s("base"))) if have["albedo"] else None
    bk = lin3(D["bake"].s("base")) if have["bake"] else None
    O = srgb_decode(bk[..., 0]) if bk is not None else np.ones((h, w), np.float32)
    g = srgb_decode(bk[..., 1]) if bk is not None else np.ones((h, w), np.float32)
    lb = srgb_decode(bk[..., 2]) if bk is not None else np.zeros((h, w), np.float32)
    pg = max(float(full.c["probe_gain"]), 1e-6)
    E = inv(lin3(D["giraw"].s("base"))) / pg if have["giraw"] else None      # the probes' light (saturated), ours
    Ci = inv(lin3(D["iblraw"].s("base"))) if have["iblraw"] else None         # the sky term at N, ours (x its mul)
    pervtx = np.zeros((h, w), bool)
    for i in ("giraw", "iblraw", "sunraw"):
        if have[i]:
            pervtx |= Y(lin3(D[i].s("base"))) > 0.5 / 255
    world &= pervtx if any(have[i] for i in ("giraw", "iblraw", "sunraw")) else world
    if A is not None:
        world &= Y(A) > 1e-4
    nworld = int(world.sum())

    # normal and sun in the remake room's axes
    V = mat34(full.c["view"])
    T = mat34(full.c["to_room"]) if "to_room" in full.c else np.eye(3)
    M = T @ np.linalg.inv(V)  # view -> world -> room
    Nr = nrm[..., :3] @ M.T.astype(np.float32)
    Nr /= np.maximum(np.linalg.norm(Nr, axis=-1, keepdims=True), 1e-6)
    Lr = np.array(rc.get("sun.toward", [0, 1, 0]), np.float32)
    nl = Nr @ Lr
    nlc = np.maximum(nl, 0.0)
    vis = full.s("vis")
    p = vis[..., 0]
    shadow_on = bool(rc.get("shadow.sun_on", True))
    if not shadow_on:
        p = np.ones_like(p)
    Dk = float(rc.get("shadow.darkness", 80.0)) / 100.0
    To = float(rc.get("shadow.to_occlusion", 0.0)) / 100.0
    Rr = float(rc.get("shadow.mul_bake_ratio", 0.0))
    k = float(rc.get("shadow.diff_ibl_k", 0.0))
    kexp = float(rc.get("shadow.diff_ibl_exp", 1.0))
    aoMix = float(rc.get("ao.mix_albedo", 0.5))
    sunC = np.array(rc.get("sun.rgb", [0, 0, 0]), np.float32) if rc.get("sun.on", True) else np.zeros(3, np.float32)
    ind = float(rc.get("gi.indirect", 1.0))
    ambR = np.array(rc.get("ambient.rgb", [0, 0, 0]), np.float32)
    mulR = np.array(rc.get("ibl.diffuse", [1, 1, 1]), np.float32)
    mulO = np.array(ofl.get("ibl.diffuse", rc.get("ibl.diffuse", [1, 1, 1])), np.float32)
    bias = float(rc.get("exposure.mul", 1.0))

    # ---- the chain
    Vrt = 1.0 - Dk * (1.0 - p)
    wS = 1.0 - np.maximum(0.0, nlc * (1.0 - p) * To)
    Vb = np.minimum(g + lb, 1.0)
    Vsun = (1 - Rr) * np.minimum(Vb, Vrt) + Rr * Vb * Vrt
    q = np.power(np.maximum(0.0, (k - 1.0) + (2.0 - k) * (0.5 * nl + 0.5)), kexp)
    Vq = 1.0 + q * (Vrt - 1.0)
    Vibl = (1 - Rr) * np.minimum(Vb, Vq) + Rr * Vb * Vq
    ao = np.minimum(wS, O)
    SPLIT.clear()
    SPLIT["lit"] = vis[..., 0] > 0.99
    SPLIT["shadow"] = vis[..., 0] < 0.5
    res = {"room": room, "size": [w, h], "pixels": nworld, "missing": missing, "constants": consts, "terms": {}}
    terms = res["terms"]
    outdir = os.path.join(a.out, "check", room)
    os.makedirs(outdir, exist_ok=True)
    hm = []
    floor_vis = 0.02

    def add(name, ours, spec, floor, absolute=False, note=""):
        st = (abs_stats if absolute else stats)(ours, spec, world, floor)
        if st is None:
            return
        st["note"] = note
        terms[name] = st
        hm.append((name, heat(os.path.join(outdir, name + ".png"), ours, spec, world, floor, absolute)))

    # the inputs ours draws with, against the remake's from the same pixel
    add("N.L", vis[..., 1], nl, 0.05, absolute=True, note="ours: the pass's N.L (its sun way); remake: N . the set's sun")
    add("q", vis[..., 2], q, floor_vis, note="the realtime shadow's weight on the diffuse IBL")
    add("w", occ[..., 0], wS, floor_vis, note="the realtime shadow's share into the occlusion")
    sw = full.s("sw")[..., :3] @ LUM
    dark_o = float(full.c["darkness"])
    vrt_o = 1.0 - dark_o * (1.0 - vis[..., 0]) * sw
    add("Vrt", vrt_o, Vrt, floor_vis, note="ours: 1 - darkness (1 - p) x the sun share weight (sw)")
    a0 = Y(full.s("a0")[..., :3])
    ambf = Y(full.s("amb")[..., :3])
    ibl_o = np.where(a0 > 1e-5, ambf / np.maximum(a0, 1e-5), 1.0)
    share = max(float(full.c.get("ibl_share", 0.0)), 1e-6)
    vibl_o = 1.0 - (1.0 - ibl_o) / share  # (the pass darkens only the IBL's share of its ambient)
    add("V_ibl", vibl_o, Vibl, floor_vis, note="ours: the pass's ambient darkening over its IBL share")

    # the terms (linear, before the exposure). Ours: the full run's light (its base x the pass's factor, linear,
    # the exposure taken out) split between the sun, the probes and the sky by the single-light runs' own shares
    # (each run's light linear alone, its baked map and the pass's factor in): our vertex light's shoulder (shownGx)
    # keeps the single runs from adding up to the full one, so their sum is reported (additivity) and the split
    # takes the full run's total
    def ours_alone(iso):
        if not have[iso]:
            return None
        return to_linear(lin3(D[iso].s("litdisp"))) / e_ours

    spec_t = {}
    if A is not None:
        spec_t["sun"] = A * sunC * (nlc * Vsun)[..., None]
        if E is not None:
            spec_t["GI"] = A * E * ind
        spec_t["amb"] = A * ambR
        if Ci is not None:
            spec_t["iblD"] = A * (Ci / np.maximum(mulO, 1e-6) * mulR) * Vibl[..., None]
    full_lit = to_linear(lin3(full.s("litdisp"))) / e_ours
    lamp_pass = (to_linear(lin3(full.s("litdisp")) + lin3(full.s("lamp"))) - to_linear(lin3(full.s("litdisp")))) / e_ours
    alone = {"sun": ours_alone("sun"), "GI": ours_alone("gi"), "iblD": ours_alone("ibl"), "lampgx": ours_alone("lamp")}
    parts = {k: v for k, v in alone.items() if v is not None}
    tot = sum(parts.values()) if parts else None
    ours_t = {}
    for k, v in parts.items():
        ours_t[k] = full_lit * v / np.maximum(tot, 1e-6)
    ours_t["lamps"] = lamp_pass + ours_t.pop("lampgx", 0.0)
    fl = 2e-3
    if A is not None:
        aoT = (1.0 - A * aoMix) * ao[..., None] + A * aoMix
        spec_t["lamps"] = ours_t["lamps"]  # (ours as drawn: the chain takes the lamps as they are)
        lit = sum(v for v in spec_t.values())
        out = lit * aoT
        if tot is not None:
            res["additivity"] = stats(Y(tot), Y(full_lit), world, fl)
        res["aoT_remake"] = float(np.median(Y(aoT)[world])) if nworld else None
        for name, note in (("sun", "the sun run's share"), ("GI", "the probes run's share"),
                           ("iblD", "the sky run's share")):
            if name in spec_t and ours_t.get(name) is not None:
                add(name, Y(ours_t[name]), Y(spec_t[name] * aoT), fl, note=note + "; remake x aoT")
        ours_sum = (to_linear(lin3(full.s("litdisp")) + lin3(full.s("lamp"))) + lin3(full.s("hl_lin")) +
                    lin3(full.s("refl"))) / e_ours
        add("sum", Y(ours_sum), Y(out), fl, note="lit x aoT, before the exposure")
        add("exposed", Y(lin3(full.s("final"))), Y(out) * bias, fl, note="ours: the HDR light (fog, glow in); remake: out x 2^bias")
        to = full.c["tone"]
        fo = gt(lin3(full.s("final")), *to[:6], e=to[6] if to[6] > 0 else 1.0)
        fr = gt(out * bias, float(rc.get("tone.max_brightness", 2.0)), float(rc.get("tone.contrast", 1.0)),
                float(rc.get("tone.linear_start", 0.22)), float(rc.get("tone.linear_length", 0.4)),
                float(rc.get("tone.black_tightness", 1.0)), float(rc.get("tone.black_pedestal", 0.0)),
                float(rc.get("tone.exponent", 1.0)))
        add("display", Y(fo), Y(fr), fl, note="toned, linear (no bloom, no sharpen, before the encode)")
        res["exposure"] = {"ours": e_ours, "remake": bias}
        # the bake's sun visibility against the realtime one where both darken a sunlit face: ours' sun visibility
        # (its sun term over the unshadowed sun, scaled so fully lit unbaked faces are 1) against Vb x Vrt and
        # against min(Vb, Vrt) (the remake's at ratio 0)
        if ours_t.get("sun") is not None:
            sref = Y(A * sunC) * nlc
            vis_o = Y(ours_t["sun"]) / np.maximum(sref, 1e-5)
            clean = world & (nlc > 0.3) & (Vb > 0.97) & (p > 0.99)
            both = world & (nlc > 0.3) & (Vb < 0.8) & (p < 0.5) & (Vb > 0.05)
            if clean.sum() > 200 and both.sum() > 200:
                vis_o = vis_o / float(np.median(vis_o[clean]))
                mul, mn = Vb * Vrt, np.minimum(Vb, Vrt)
                res["bake_vs_rt"] = {"n": int(both.sum()), "ours": float(np.median(vis_o[both])),
                                     "product": float(np.median(mul[both])), "min": float(np.median(mn[both])),
                                     "err_product": float(np.median(np.abs(vis_o - mul)[both])),
                                     "err_min": float(np.median(np.abs(vis_o - mn)[both]))}
        # the level floor's irrad (light over albedo, before the exposure): ours, and the chain on our inputs
        lvl = world & (Nr[..., 1] > 0.95) & (Y(A) > 0.01)
        res["floor"] = {"ours": floor_split(Y(ours_sum) / np.maximum(Y(A), 1e-3), lvl),
                        "chain": floor_split(Y(out) / np.maximum(Y(A), 1e-3), lvl)}
        # each term's share of the light, ours and the remake's (medians over the pixels)
        tl = Y(sum(ours_t.values())) + 1e-6
        sl = Y(lit) + 1e-6
        res["shares"] = {n: [float(np.median((Y(ours_t[n]) / tl)[world])) if n in ours_t else None,
                             float(np.median((Y(spec_t[n]) / sl)[world])) if n in spec_t else None]
                         for n in ("sun", "GI", "iblD", "amb", "lamps")}
    # the inputs' own medians (what the chain ran on)
    def med(x):
        return float(np.median(x[world])) if nworld else None
    res["inputs"] = {"albedo_Y": med(Y(A)) if A is not None else None, "O": med(O), "g": med(g), "l": med(lb),
                     "Vb": med(Vb), "p": med(p), "p_lit_share": float(np.mean(p[world] > 0.99)) if nworld else None,
                     "probe_Y": med(Y(E)) if E is not None else None, "sky_Y": med(Y(Ci)) if Ci is not None else None,
                     "nl": med(nl)}
    kf = Y(full.s("kept")[..., :3]) / np.maximum(full.s("kept")[..., 3], 1.0)
    res["pass_factor"] = {k: (float(np.median(kf[world & m])) if (world & m).sum() > 50 else None)
                          for k, m in SPLIT.items()}
    sheet(os.path.join(outdir, "sheet.png"), hm, w, h)
    res["verdict"] = verdict(res)
    return res


CHAIN = ["N.L", "Vrt", "w", "q", "V_ibl", "sun", "GI", "iblD", "sum", "exposed", "display"]

CAUSE = {
    "N.L": "port/settings/hd/remake_3d.cpp lightPass (in.sunView from light().dir), lookLight/dirFrom (the sun's way)",
    "Vrt": "port/settings/features/room_light.cpp shade(): the realtime shadow on the sun (chain block: vrt x pl, "
           "applied through the room-mean share; old pass: 1 - amb.w (1 - seen) sw); sun_seen (PCF, not the variance "
           "map); remake_3d.cpp lightPass in.darkness",
    "w": "port/settings/features/room_light.cpp shade(): the w block (toOcclusion), applied to kept",
    "q": "port/settings/features/room_light.cpp shade(): q (ibl_sh.y k, ibl_sh.z exponent); remake_3d.cpp lightPass "
         "in.iblShadowK/Pow",
    "V_ibl": "port/settings/features/room_light.cpp shade(): the IBL's shadow goes on through the room's MEAN IBL share "
             "(hlb.z of sun_sh_a), not this pixel's, and with no min against the bake (Vb x, not min(Vb, ...))",
    "sun": "the sun in the GX channel (port/settings/hd/room_set.cpp rset::channel: kSunGain, kSunWrap, the per-shape "
           "recolour) through shownGx's shoulder; the bake's sun share (remake_matclass.cpp bakeStageRgb: Vb x, not "
           "min); room_light.cpp shade() the realtime shadow by the room-mean share",
    "GI": "port/settings/hd/remake_3d.cpp giVtxBuild (probes x rset::probeGain, per vertex) through room_set.cpp "
          "shownGx's shoulder; room_light.cpp shade() chain block: the pixel's shadow ratio is from the room's mean "
          "shares, so the probe light under a shadow is darkened too",
    "iblD": "port/settings/hd/remake_3d.cpp skyAtNormal / lookLight (sky = cube x multiplier, per vertex) through "
            "room_set.cpp shownGx's shoulder; remake_matclass.cpp bakeStageRgb (the bake on the IBL)",
    "sum": "port/settings/hd/room_set.cpp shownGx: the vertex light is encoded with a soft shoulder from 0.9 toward "
           "the headroom (1.5) before the pass, so a sunlit face's light past it is lost; plus the terms above",
    "exposed": "port/settings/hd/room_set.cpp shownGx (exposure 2^(stops + kExpoBias) inside the vertex light)",
    "display": "port/settings/features/room_light.cpp kCompShader gt()",
}


def wrong(st):
    if st is None:
        return False
    return st["off5"] > 0.25 or st["med"] > (0.05 if not st.get("abs") else 0.05)


# a visibility matters only where its term carries light: the share of the remake's light it needs (2%)
NEEDS = {"Vrt": "sun", "w": "sun", "V_ibl": "iblD", "q": "iblD", "sun": "sun", "GI": "GI", "iblD": "iblD"}


def relevant(res, name):
    sh = (res.get("shares") or {}).get(NEEDS.get(name, ""), None)
    return sh is None or sh[1] is None or sh[1] > 0.02


def verdict(res):
    t = res["terms"]
    for name in CHAIN:
        if wrong(t.get(name)) and relevant(res, name):
            st = t[name]
            if st.get("abs"):
                how = "off by %.3f (median)" % st["med"]
            else:
                how = "x%.2f (median ours/remake; lit %s, shadowed %s), %.0f%% of pixels past 5%%" % (
                    st["ratio"], "x%.2f" % st["ratio_lit"] if st.get("ratio_lit") is not None else "-",
                    "x%.2f" % st["ratio_shadow"] if st.get("ratio_shadow") is not None else "-", 100 * st["off5"])
            return "first wrong: %s, %s" % (name, how)
    return "no term past the bar"


def fmt_st(st):
    if st is None:
        return "-", "-", "-", "-", "-", "-"
    if st.get("abs"):
        return "%.3f" % st["med"], "%.3f" % st["p95"], "%.0f%%" % (100 * st["off5"]), "%+.3f" % st["ratio"], "", ""
    def r(k):
        return "x%.2f" % st[k] if st.get(k) is not None else "-"
    return ("%.1f%%" % (100 * st["med"]), "%.0f%%" % (100 * st["p95"]), "%.0f%%" % (100 * st["off5"]),
            "x%.2f" % st["ratio"], r("ratio_lit"), r("ratio_shadow"))


def report(results, path, a):
    L = ["# Remake look, term by term: ours against the remake's chain on the same pixels", ""]
    L.append("Generated by tools/port/remake_termcheck.py check (dump: %s). Per lit world pixel (not paper, not "
             "glowing, the same surface in every run). Errors are of luminance Y; median and p95 of the relative "
             "error, the share of pixels past 5%%, and the median ratio ours/remake (N.L: absolute)." % a.out)
    L.append("")
    for r in results:
        L.append("## %s" % r["room"])
        if "error" in r:
            L.append("")
            L.append("Not checked: %s." % r["error"])
            L.append("")
            continue
        L.append("")
        L.append("**%s.** %d pixels at %dx%d%s." % (r["verdict"], r["pixels"], r["size"][0], r["size"][1],
                                                  "; runs missing: " + ", ".join(r["missing"]) if r["missing"] else ""))
        ex = r.get("exposure")
        if ex:
            L.append("Exposure: ours %.3f, remake %.3f." % (ex["ours"], ex["remake"]))
        ad = r.get("additivity")
        if ad:
            L.append("Our single-light runs add up to x%.2f of our full run (median; %.0f%% of pixels past 5%%): past 1 "
                     "the vertex light is compressed before the pass (port/settings/hd/room_set.cpp shownGx's shoulder "
                     "from 0.9 toward the headroom), so bright light is lost, not tone-mapped." % (ad["ratio"], 100 * ad["off5"]))
        pf = r.get("pass_factor")
        if pf:
            L.append("The pass's own factor on the drawn light (kept / headroom, median): lit %s, shadowed %s." % (
                "%.2f" % pf["lit"] if pf.get("lit") is not None else "-",
                "%.2f" % pf["shadow"] if pf.get("shadow") is not None else "-"))
        fl = r.get("floor")
        if fl:
            def fs(k):
                v = fl.get(k)
                if not v:
                    return "-"
                return "lit %.2f, shadowed %s, p5 %.2f (lit share %.0f%%)" % (
                    v["lit"], "%.2f" % v["shadow"] if v["shadow"] else "-", v["p5"], 100 * v["lit_share"])
            L.append("Level floor irrad (light / albedo, Y, before exposure): ours %s; the chain on our inputs %s%s." % (
                fs("ours"), fs("chain"), "; the remake's own frame (emulator, other camera) " + fs("remake")
                if fl.get("remake") else ""))
        bv = r.get("bake_vs_rt")
        if bv:
            L.append("Where the bake and the cascade both shade a sunlit face (%d pixels): ours' sun visibility %.3f, "
                     "Vb x Vrt %.3f, min(Vb, Vrt) %.3f; ours is nearer the %s (median error %.3f against %.3f)." % (
                         bv["n"], bv["ours"], bv["product"], bv["min"],
                         "product" if bv["err_product"] < bv["err_min"] else "min",
                         min(bv["err_product"], bv["err_min"]), max(bv["err_product"], bv["err_min"])))
        inp = r.get("inputs", {})
        L.append("Inputs (medians): " + ", ".join("%s %s" % (k, "%.3g" % v if v is not None else "-")
                                                  for k, v in inp.items()) + ".")
        L.append("")
        L.append("| term | median err | p95 | past 5% | ours/remake | lit | shadowed | ours | remake | likely cause in our code |")
        L.append("|---|---|---|---|---|---|---|---|---|---|")
        for name in CHAIN:
            st = r["terms"].get(name)
            if st is None:
                continue
            m, p95, off, ratio, rl, rs = fmt_st(st)
            cause = CAUSE.get(name, "") if wrong(st) else "ok"
            if wrong(st) and not relevant(r, name):
                cause = "(no light of its own here: %s's share is under 2%%)" % NEEDS[name]
            up = r["terms"].get("sum")
            if name in ("exposed", "display") and wrong(st) and up and abs(st["ratio"] / max(up["ratio"], 1e-6) - 1) < 0.05:
                cause = "follows the sum (no gap of its own)"
            L.append("| %s | %s | %s | %s | %s | %s | %s | %.3g | %.3g | %s |" % (
                name, m, p95, off, ratio, rl, rs, st["ours"], st["spec"], cause))
        sh = r.get("shares")
        if sh:
            L.append("")
            L.append("Shares of the light (median, ours / remake): " + ", ".join(
                "%s %s / %s" % (k, "%.2f" % v[0] if v[0] is not None else "-", "%.2f" % v[1] if v[1] is not None else "-")
                for k, v in sh.items()) + (". The remake's aoT median %.2f." % r["aoT_remake"] if r.get("aoT_remake") else "."))
        L.append("")
        bad = [c for c in r["constants"] if c["match"] is False]
        unused = [c["field"] for c in r["constants"] if c["ours"] is None and c["remake"] is not None]
        L.append("Constants: %d of %d match the remake's%s." % (
            sum(1 for c in r["constants"] if c["match"]), len(r["constants"]),
            "; ours doesn't use " + ", ".join(unused) if unused else ""))
        L.append("")
        if bad:
            L.append("Constants that differ: " + "; ".join("%s ours %s, remake %s" % (c["field"], fnum(c["ours"]),
                                                                                       fnum(c["remake"])) for c in bad) + ".")
            L.append("")
    open(path, "w", encoding="utf-8").write("\n".join(L) + "\n")


def cmd_check(a):
    rooms = a.rooms.split(",") if a.rooms else sorted({os.path.basename(f).split(".")[0] for f in
                                                       glob.glob(os.path.join(a.out, "dump", "*.full.json"))})
    results = []
    for r in rooms:
        try:
            res = check_room(a, r)
        except Exception as ex:  # (one room's failure is reported, the rest still run)
            import traceback
            traceback.print_exc()
            res = {"room": r, "error": "%s: %s" % (type(ex).__name__, ex)}
        if a.emu and os.path.exists(os.path.join(a.emu, r, "passes.json")) and "floor" in res:
            res["floor"]["remake"] = emu_floor(os.path.join(a.emu, r))
        results.append(res)
        print("%s: %s" % (r, res.get("verdict", res.get("error"))), flush=True)
    json.dump(results, open(os.path.join(a.out, "termcheck.json"), "w"), indent=1)
    if a.report:
        report(results, a.report, a)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--remake", default=os.environ.get("PAPERCUT_REMAKE_DIR", ""), help="the player's remake folder")
    p.add_argument("--out", required=True, help="the dump and the results (outside the tree)")
    sp = p.add_subparsers(dest="cmd", required=True)
    r = sp.add_parser("run")
    r.add_argument("--rooms", required=True)
    r.add_argument("--isos", default="", help="the modes (default all): " + ",".join(ISOS))
    r.add_argument("--exe", default=os.path.join(ROOT, "build-pc-us-aurora", "ttyd-us.exe"))
    r.add_argument("--iso", default=os.environ.get("TTYD_ISO") or (glob.glob(os.path.join(ROOT, "orig", "G8ME01", "*.iso")) or [""])[0])
    r.add_argument("--story", type=int, default=405)
    r.add_argument("--at", type=int, default=240, help="the frame dumped, from the room's first lit frame")
    r.add_argument("--size", default="960x540")
    r.add_argument("--jobs", type=int, default=6)
    r.add_argument("--timeout", type=int, default=420)
    r.add_argument("--slots", default=os.environ.get("PAPERCUT_GAME_SLOTS", ""),
                   help="a game-slot wrapper script (bash) to start each game through ($PAPERCUT_GAME_SLOTS)")
    r.add_argument("--keep", action="store_true", help="skip runs already dumped")
    r.add_argument("--env", action="append")
    r.add_argument("--pre", action="append", help="ROOM=input lines (';' between) once the room is in")
    r.set_defaults(fn=cmd_run)
    c = sp.add_parser("check")
    c.add_argument("--rooms", default="")
    c.add_argument("--report", default="")
    c.add_argument("--emu", default="", help="emulator captures of the remake (<emu>/<room>/passes.json): the floor's "
                   "light against the remake's own deferred light")
    c.set_defaults(fn=cmd_check)
    a = p.parse_args()
    a.fn(a)


if __name__ == "__main__":
    main()
