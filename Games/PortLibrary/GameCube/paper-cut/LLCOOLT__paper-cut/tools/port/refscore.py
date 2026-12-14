#!/usr/bin/env python3
"""Remake rooms: score our remake still against reference images, per room, and flag the rooms worth a look.

Two references:
  geometry  an offline render of the remake's own room model at Paper Cut's placement, seen by the very camera of
            our still (refrender.py: CPU rasteriser, albedo x simple sun, no game shader). It checks geometry,
            textures and placement: what is drawn where, not how it is lit.
  colour    a remake gallery picture of the same place (--gallery MAP.json: {"room": "path.jpg" or
            {"image": path, "view": "spawn"}}), for colour and lighting only, where one exists (they are other
            cameras: only whole-picture colour numbers are compared).

  refscore.py render RUN --refrender DIR --refs REFDIR [--tree TREE] [--dump DUMP] [--rooms ROOM ...]
  refscore.py score RUN --refs REFDIR [--gallery MAP.json] [--out DIR] [--threshold T] [--rooms ROOM ...]
  refscore.py calibrate RUN --refs REFDIR --good ROOM ... --bad ROOM ... [--gallery MAP.json]

RUN is a still run from tools/port/remake_room_rows.py: rows <room>__rm (and <room>__gc), shots
<room>__room_<view>_final.png, stdout.log with "[remake3d] camera eye ..." lines (each still's camera = the last
camera line before its "[shot] wrote"). render writes REFDIR/<room>__<view>.png and .cam (the camera line; a
render with the same camera is kept). It loads refrender.py from --refrender (a scratch tool, which
reads a local dump); the placement rows come from TREE/port/src/common/remake_3d_rooms_<area>.inc. One child
process per room; waits while under 8 GB of RAM is free.

score writes OUT/refscore.csv, OUT/refscore.md (worst first, FLAG under the threshold) and OUT/sheets/<room>__<view>.jpg
(our still | reference | where they disagree). Default OUT: RUN/refscore. Per still (0..1, 1 = matches):
  edges     edge F-score: the reference's strong edges found near ours and ours near the reference's (geometry:
            a missing prop or a wrong mesh loses edges; small specks of ours, snow and sparkles, are not counted)
  struct    SSIM of the two pictures' local contrast (each normalised for brightness: lighting left out)
  tone      luminance ranks compared at a coarse scale (a bright floor where the reference's is dark)
  hue       hue-histogram overlap where both have colour (a wrong or missing texture moves hue; the reference is albedo)
  empty     share of the reference's empty background (nothing drawn: sky/void) where ours is plain too
  local     one cell of a 6x5 grid much darker than the reference against the picture's usual offset (a black lamp
            glass, a dark hole); brighter cells are left alone (our glass, lights and sparkles)
  colour    (gallery only) mean colour / brightness / contrast closeness to the gallery picture; reported, not scored
geometry score = 0.25 edges + 0.15 struct + 0.20 tone + 0.15 hue + 0.05 empty + 0.20 local; a room's score is its
worst still. Pure-black regions of the reference (materials it could not decode) are no evidence and left out, and so
is the bottom-centre box where Mario and the partner stand (--keep-all compares everything). The reference uses
Paper Cut's own placement row, so a placement error shows only where our renderer then differs (sections hidden, a
floor that is not there); remake_room_score.py checks placement against the GameCube still. Images are read one at a time; nothing here launches the game.
"""
import argparse
import csv
import json
import os
import re
import subprocess
import sys
import time

import numpy as np
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
VIEWS = ("spawn", "center")
REF_W, REF_H = 1056, 834
AW = 528  # analysis width
WEIGHTS = dict(edges=0.25, struct=0.15, tone=0.20, hue=0.15, empty=0.05, local=0.20)
# calibrated on r60_r3dref (2026-11-16): known bad mri_17 0.51, tik_13 0.60; known good muj_12 0.68, nok_01 0.73,
# bom_01 0.76
DEFAULT_THRESHOLD = 0.64
REF_BG = (40, 40, 48)  # refrender's background (nothing drawn)
CAM_RE = re.compile(r"\[remake3d\] camera eye")


# -------------------------------------------------------------------------------------------------- the run ---
def rooms_of(run, only=None):
    rooms = sorted(d[:-4] for d in os.listdir(run) if d.endswith("__rm") and os.path.isdir(os.path.join(run, d)))
    return [r for r in rooms if not only or r in only]


def still_path(run, room, side, view):
    return os.path.join(run, "%s__%s" % (room, side), "shots", "%s__room_%s_final.png" % (room, view))


def cameras(run, room):
    """[(view, camera line)]: each still's camera, the last camera line before its "[shot] wrote" """
    log = os.path.join(run, room + "__rm", "stdout.log")
    pairs, last = [], None
    if not os.path.exists(log):
        return pairs
    with open(log, encoding="utf-8", errors="replace") as f:
        for line in f:
            if CAM_RE.search(line):
                last = line.strip()
            if "[shot] wrote" in line and last is not None:
                for view in VIEWS:
                    if ("__room_%s_final.png" % view) in line:
                        pairs.append((view, last))
    return pairs


def free_gb():
    if sys.platform == "win32":
        import ctypes

        class MS(ctypes.Structure):
            _fields_ = [("len", ctypes.c_ulong), ("load", ctypes.c_ulong), ("total", ctypes.c_ulonglong),
                        ("avail", ctypes.c_ulonglong), ("tpf", ctypes.c_ulonglong), ("apf", ctypes.c_ulonglong),
                        ("tv", ctypes.c_ulonglong), ("av", ctypes.c_ulonglong), ("ave", ctypes.c_ulonglong)]
        ms = MS()
        ms.len = ctypes.sizeof(MS)
        ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(ms))
        return ms.avail / 2.0 ** 30
    try:
        with open("/proc/meminfo") as f:
            for line in f:
                if line.startswith("MemAvailable:"):
                    return int(line.split()[1]) / 2.0 ** 20
    except OSError:
        pass
    return 99.0


# ---------------------------------------------------------------------------------------------------- render ---
def render_room(a, room):
    """child process: the reference render of each of the room's stills"""
    sys.path.insert(0, os.path.abspath(a.refrender))
    import refrender as R
    inc = os.path.join(os.path.abspath(a.tree), "port", "src", "common")
    if os.path.isdir(inc):
        R.INC_DIR = inc
    if a.dump:
        R.DUMP = a.dump
    for view, line in cameras(a.run, room):
        out = os.path.join(a.refs, "%s__%s.png" % (room, view))
        camf = out[:-4] + ".cam"
        if os.path.exists(out) and os.path.exists(camf) and open(camf, encoding="utf-8").read().strip() == line:
            print("%s %s: reference kept (same camera)" % (room, view))
            continue
        im, _ = R.render(room, R.parse_cam(line), log=lambda s: print("  " + s))
        im.save(out)
        with open(camf, "w", encoding="utf-8") as f:
            f.write(line + "\n")
        print("%s %s -> %s" % (room, view, out))


def cmd_render(a):
    a.run = os.path.abspath(a.run)
    os.makedirs(a.refs, exist_ok=True)
    if a.one:
        render_room(a, a.one)
        return
    for room in rooms_of(a.run, a.rooms):
        while free_gb() < 8.0:
            print("under 8 GB of RAM free; waiting")
            time.sleep(30)
        cmd = [sys.executable, "-I", os.path.abspath(__file__), "render", a.run, "--refrender", a.refrender,
               "--refs", a.refs, "--tree", a.tree, "--one", room] + (["--dump", a.dump] if a.dump else [])
        r = subprocess.run(cmd)
        if r.returncode:
            print("%s: render failed (%d)" % (room, r.returncode))


# ---------------------------------------------------------------------------------------------------- score ---
def load(path, w=AW):
    with Image.open(path) as im:
        im = im.convert("RGB")
        return np.asarray(im.resize((w, max(1, round(im.height * w / im.width))), Image.BOX), dtype=np.float32)


def box(a, r):
    if r <= 0:
        return a
    p = np.pad(a, [(r + 1, r), (r + 1, r)] + [(0, 0)] * (a.ndim - 2), mode="edge")
    c = p.cumsum(0).cumsum(1)
    k = 2 * r + 1
    return (c[k:, k:] - c[:-k, k:] - c[k:, :-k] + c[:-k, :-k]) / float(k * k)


def dilate(m, r):
    out = m.copy()
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            if dy or dx:
                out |= np.roll(np.roll(m, dy, 0), dx, 1)
    return out


def gray(a):
    return a @ np.array([0.299, 0.587, 0.114], np.float32)


def edges(g):
    """strong edges: gradient magnitude of the blurred picture, above its own 88th percentile (and a floor)"""
    b = box(g, 1)
    gx = np.zeros_like(b)
    gy = np.zeros_like(b)
    gx[:, 1:-1] = b[:, 2:] - b[:, :-2]
    gy[1:-1, :] = b[2:, :] - b[:-2, :]
    mag = np.hypot(gx, gy)
    t = max(np.percentile(mag, 88), 6.0)
    return mag > t


def local_norm(g, r=6):
    m = box(g, r)
    v = np.maximum(box(g * g, r) - m * m, 0)
    return (g - m) / np.sqrt(v + 25.0)


def ssim(x, y, keep, r=4):
    c = 0.02
    mx, my = box(x, r), box(y, r)
    vx = box(x * x, r) - mx * mx
    vy = box(y * y, r) - my * my
    cxy = box(x * y, r) - mx * my
    s = ((2 * mx * my + c) * (2 * cxy + c)) / ((mx * mx + my * my + c) * (vx + vy + c))
    return float(np.clip(s[keep], -1, 1).mean())


def hue_hist(a, keep, bins=12):
    mx, mn = a.max(2), a.min(2)
    sat = (mx - mn) / np.maximum(mx, 1)
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    hue = (np.degrees(np.arctan2(np.sqrt(3) * (g - b), 2 * r - g - b)) + 360) % 360
    w = np.where(keep & (sat > 0.18) & (mx > 30), sat, 0)
    h, _ = np.histogram(hue, bins=bins, range=(0, 360), weights=w)
    return h, float(w.sum())


def small_parts(m, most):
    """the pixels of m in 8-connected parts whose bounding box is under `most` px both ways (snow, sparkles)"""
    lab = np.zeros(m.shape, np.int32)
    out = np.zeros_like(m)
    h, w = m.shape
    n = 0
    for y0, x0 in zip(*np.nonzero(m)):
        if lab[y0, x0]:
            continue
        n += 1
        stack, pix = [(y0, x0)], []
        lab[y0, x0] = n
        while stack:
            y, x = stack.pop()
            pix.append((y, x))
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    yy, xx = y + dy, x + dx
                    if 0 <= yy < h and 0 <= xx < w and m[yy, xx] and not lab[yy, xx]:
                        lab[yy, xx] = n
                        stack.append((yy, xx))
        ys, xs = zip(*pix)
        if max(ys) - min(ys) < most and max(xs) - min(xs) < most:
            out[ys, xs] = True
    return out


def ranks(g, sel):
    """each judged pixel's luminance as its rank among the judged pixels (0..1): lighting's overall level and curve
    left out; pixels outside sel get 0.5"""
    rk = np.full(g.shape, 0.5, np.float32)
    vals = g[sel]
    if vals.size:
        order = np.argsort(vals, kind="stable")
        r = np.empty(vals.size, np.float32)
        r[order] = np.linspace(0, 1, vals.size, dtype=np.float32)
        rk[sel] = r
    return rk


def grid_mean(a, keep, gy=5, gx=6):
    """mean of a over keep in each cell of a gy x gx grid (NaN where a cell has little to judge)"""
    h, w = a.shape
    out = np.full((gy, gx), np.nan)
    for j in range(gy):
        for i in range(gx):
            sl = (slice(j * h // gy, (j + 1) * h // gy), slice(i * w // gx, (i + 1) * w // gx))
            k = keep[sl]
            if k.sum() > 0.25 * k.size:
                out[j, i] = float(a[sl][k].mean())
    return out


def score_still(ours_p, ref_p, keep_all=False):
    o, r = load(ours_p), load(ref_p)
    h = min(o.shape[0], r.shape[0])
    o, r = o[:h], r[:h]
    keep = np.ones((h, AW), bool)
    if not keep_all:
        keep[int(h * 0.50):int(h * 0.95), int(AW * 0.38):int(AW * 0.62)] = False  # Mario and the partner
    empty_ref = np.abs(r - np.array(REF_BG, np.float32)).max(2) < 3
    # the reference's own gaps: pure black (a material it could not decode, a skipped floor) is no evidence
    unknown = dilate(box((r.max(2) < 2).astype(np.float32), 2) > 0.9, 2)
    judge = keep & ~empty_ref & ~unknown
    go, gr = gray(o), gray(r)
    eo = edges(go) & keep & ~unknown
    eo &= ~small_parts(eo, 14)
    er = edges(gr) & keep & ~unknown
    near = 4
    eo_hit, er_hit = eo & dilate(er, near), er & dilate(eo, near)
    prec = float(eo_hit.sum()) / max(1, eo.sum())
    rec = float(er_hit.sum()) / max(1, er.sum())
    f = 2 * prec * rec / max(1e-6, prec + rec)
    struct = max(0.0, ssim(local_norm(go), local_norm(gr), judge, 6)) if judge.sum() > 200 else 1.0
    # tone: luminance ranks at a coarse scale (a bright floor where the reference is dark, a black wall)
    ro, rr = box(ranks(go, judge), 6), box(ranks(gr, judge), 6)
    tone_err = np.abs(ro - rr)
    tone = 1.0 - float(tone_err[judge].mean()) * 2 if judge.sum() > 200 else 1.0
    ho, wo = hue_hist(o, judge)
    hr, wr = hue_hist(r, judge)
    if wr < 50 and wo < 50:
        hue = 1.0
    else:
        hue = float(np.minimum(ho / max(wo, 1e-6), hr / max(wr, 1e-6)).sum())
    ek = keep & empty_ref & ~unknown
    if ek.sum() > 50:
        flat_o = box(np.abs(go - box(go, 3)), 2) < 4
        empty = float((flat_o & ek).sum()) / float(ek.sum())
    else:
        empty = 1.0
    # local: one grid cell much darker than the reference, against the picture's usual offset (a black lamp
    # glass, a missing light, a dark hole in a wall). Brighter cells are left alone: our glass, sparkles and lights
    # are things the albedo reference cannot hold.
    signed = grid_mean(ro - rr, judge)
    vals = signed[~np.isnan(signed)]
    dark = float(np.median(vals) - vals.min()) if len(vals) >= 4 else 0.0
    local = float(np.clip(1.0 - 2.0 * dark, 0, 1))
    parts = dict(edges=f, struct=struct, tone=max(0.0, tone), hue=hue, empty=empty, local=local)
    total = sum(WEIGHTS[k] * parts[k] for k in WEIGHTS)
    extra = dict(prec=prec, rec=rec, ref_empty=float(empty_ref[keep].mean()), ref_unknown=float(unknown.mean()),
                 eo=eo, er=er, keep=keep & ~unknown)
    return total, parts, extra


def colour_score(ours_p, gal_p):
    o, g = load(ours_p, 256), load(gal_p, 256)

    def stats(a):
        lum = gray(a)
        mx, mn = a.max(2), a.min(2)
        return np.array([lum.mean(), lum.std(), ((mx - mn) / np.maximum(mx, 1)).mean() * 255] + list(a.mean((0, 1))))
    so, sg = stats(o), stats(g)
    d = np.abs(so - sg) / np.array([60, 40, 60, 60, 60, 60])
    return float(np.clip(1 - d.mean(), 0, 1)), dict(zip(["luma", "contrast", "sat", "r", "g", "b"],
                                                        [round(float(x), 1) for x in so - sg]))


def disagree_sheet(ours_p, ref_p, extra, out, title):
    o = Image.open(ours_p).convert("RGB")
    r = Image.open(ref_p).convert("RGB")
    tw = 600
    o2 = o.resize((tw, round(o.height * tw / o.width)), Image.BILINEAR)
    r2 = r.resize((tw, round(r.height * tw / r.width)), Image.BILINEAR)
    eo, er, keep = extra["eo"], extra["er"], extra["keep"]
    near = 4
    m = np.zeros(eo.shape + (3,), np.uint8)
    m[er & ~dilate(eo, near)] = (255, 60, 60)    # reference edge we lack
    m[eo & ~dilate(er, near)] = (60, 160, 255)   # our edge the reference lacks
    m[eo & dilate(er, near)] = (90, 200, 90)     # matched
    m[~keep] //= 3
    m[~keep] += 25
    d = Image.fromarray(m).resize((tw, round(m.shape[0] * tw / m.shape[1])), Image.NEAREST)
    hh = max(o2.height, r2.height, d.height)
    sheet = Image.new("RGB", (tw * 3, hh + 22), (0, 0, 0))
    for i, im in enumerate((o2, r2, d)):
        sheet.paste(im, (i * tw, 22))
    dr = ImageDraw.Draw(sheet)
    dr.text((4, 4), title, fill=(255, 255, 0))
    dr.text((tw * 2 + 4, 4 + 0), "red: reference only  blue: ours only  green: both", fill=(220, 220, 220))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    sheet.save(out, quality=85)
    for im in (o, r):
        im.close()


def load_gallery(path):
    if not path:
        return {}
    with open(path, encoding="utf-8") as f:
        data = json.load(f)
    base = os.path.dirname(os.path.abspath(path))
    out = {}
    for room, v in data.items():
        if isinstance(v, str):
            v = dict(image=v)
        v["image"] = os.path.join(base, v["image"]) if not os.path.isabs(v["image"]) else v["image"]
        out[room] = v
    return out


def score_run(a, sheets=True):
    run = os.path.abspath(a.run)
    gal = load_gallery(a.gallery)
    rows = []
    for room in rooms_of(run, a.rooms):
        for view in VIEWS:
            ours = still_path(run, room, "rm", view)
            ref = os.path.join(a.refs, "%s__%s.png" % (room, view))
            if not os.path.exists(ours):
                continue
            if not os.path.exists(ref):
                rows.append(dict(room=room, view=view, score="", note="no reference render (run render)"))
                continue
            total, parts, extra = score_still(ours, ref, a.keep_all)
            row = dict(room=room, view=view, score=round(total, 3), **{k: round(v, 3) for k, v in parts.items()},
                       prec=round(extra["prec"], 3), rec=round(extra["rec"], 3),
                       ref_empty=round(extra["ref_empty"], 3), ours=ours, ref=ref)
            g = gal.get(room)
            if g and g.get("view", view) == view and os.path.exists(g["image"]):
                cs, cd = colour_score(ours, g["image"])
                row.update(colour=round(cs, 3), colour_delta=json.dumps(cd), gallery=g["image"])
            if sheets:
                out = os.path.join(a.out, "sheets", "%s__%s.jpg" % (room, view))
                disagree_sheet(ours, ref, extra, out, "%s %s  score %.3f  edges %.2f (p %.2f r %.2f) struct %.2f "
                               "tone %.2f hue %.2f empty %.2f local %.2f" % (
                                   room, view, total, parts["edges"], extra["prec"], extra["rec"], parts["struct"],
                                   parts["tone"], parts["hue"], parts["empty"], parts["local"]))
                row["sheet"] = out
            rows.append(row)
            print("%-10s %-6s %.3f  %s" % (room, view, total, " ".join("%s %.2f" % (k, v) for k, v in parts.items())))
    return rows


def per_room(rows):
    rooms = {}
    for r in rows:
        if r.get("score") == "":
            continue
        cur = rooms.get(r["room"])
        if cur is None or r["score"] < cur["score"]:
            rooms[r["room"]] = r
    return rooms


def cmd_score(a):
    a.out = a.out or os.path.join(os.path.abspath(a.run), "refscore")
    os.makedirs(a.out, exist_ok=True)
    rows = score_run(a)
    keys = ["room", "view", "score", "edges", "struct", "tone", "hue", "empty", "local", "prec", "rec", "ref_empty", "colour",
            "colour_delta", "note", "ours", "ref", "gallery", "sheet"]
    with open(os.path.join(a.out, "refscore.csv"), "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, keys, extrasaction="ignore")
        w.writeheader()
        for r in rows:
            w.writerow(r)
    rooms = per_room(rows)
    ranked = sorted(rooms.values(), key=lambda r: r["score"])
    flagged = [r for r in ranked if r["score"] < a.threshold]
    lines = ["# Remake reference scores: %s" % os.path.basename(os.path.abspath(a.run)), "",
             "threshold %.2f: %d of %d rooms flagged for review (worst still per room; 1 = matches the reference)"
             % (a.threshold, len(flagged), len(ranked)), "",
             "| room | view | score | edges | struct | tone | hue | empty | local | colour | flag | sheet |",
             "|---|---|---|---|---|---|---|---|---|---|---|---|"]
    for r in ranked:
        lines.append("| %s | %s | %.3f | %.2f | %.2f | %.2f | %.2f | %.2f | %.2f | %s | %s | %s |" % (
            r["room"], r["view"], r["score"], r["edges"], r["struct"], r["tone"], r["hue"], r["empty"], r["local"],
            ("%.2f" % r["colour"]) if "colour" in r else "-", "FLAG" if r["score"] < a.threshold else "",
            r.get("sheet", "")))
    missing = [r for r in rows if r.get("score") == ""]
    if missing:
        lines += ["", "No reference render: " + ", ".join("%s %s" % (r["room"], r["view"]) for r in missing)]
    with open(os.path.join(a.out, "refscore.md"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print("\n".join(lines[:3]))
    print("flagged: " + (", ".join(r["room"] for r in flagged) or "none"))
    print("table: " + os.path.join(a.out, "refscore.md"))


def cmd_calibrate(a):
    a.out = a.out or os.path.join(os.path.abspath(a.run), "refscore")
    a.rooms = (a.good or []) + (a.bad or []) + (a.rooms or [])
    rooms = per_room(score_run(a, sheets=False))
    good = [rooms[r]["score"] for r in a.good if r in rooms]
    bad = [rooms[r]["score"] for r in a.bad if r in rooms]
    for r in sorted(rooms.values(), key=lambda r: r["score"]):
        tag = "good" if r["room"] in a.good else "bad" if r["room"] in a.bad else "?"
        print("%-10s %-5s %.3f" % (r["room"], tag, r["score"]))
    if good and bad:
        lo, hi = max(bad), min(good)
        print("known bad up to %.3f, known good from %.3f -> threshold %.3f (%s)"
              % (lo, hi, (lo + hi) / 2, "separated" if hi > lo else "NOT separated"))


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("render")
    p.add_argument("run")
    p.add_argument("--refrender", required=True, help="folder holding refrender.py (and rtex.py)")
    p.add_argument("--refs", required=True)
    p.add_argument("--tree", default=REPO)
    p.add_argument("--dump", default="")
    p.add_argument("--rooms", nargs="*")
    p.add_argument("--one", help=argparse.SUPPRESS)
    p.set_defaults(fn=cmd_render)
    for name, fn in (("score", cmd_score), ("calibrate", cmd_calibrate)):
        p = sub.add_parser(name)
        p.add_argument("run")
        p.add_argument("--refs", required=True)
        p.add_argument("--gallery")
        p.add_argument("--out")
        p.add_argument("--rooms", nargs="*")
        p.add_argument("--threshold", type=float, default=DEFAULT_THRESHOLD)
        p.add_argument("--keep-all", action="store_true")
        if name == "calibrate":
            p.add_argument("--good", nargs="*", default=[])
            p.add_argument("--bad", nargs="*", default=[])
        p.set_defaults(fn=fn)
    a = ap.parse_args(argv)
    a.fn(a)


if __name__ == "__main__":
    main(sys.argv[1:])
