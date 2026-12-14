#!/usr/bin/env python3
"""Remake maps: score every room's remake stills for rendering faults, worst first.

The bar is fidelity to the remake (its own models, textures and materials drawn right), not likeness to the
GameCube: "differs from GC" is no fault on its own. The GameCube pair (same camera) only tells what the view should
hold (a dark room stays dark) and checks the fit; hues are judged against the remake room's own textures
(--texhue: per room, the share of its colour textures' texels in each hue band, made on the player's machine).

Input: still runs made from tools/port/remake_room_rows.py specs (rows <room>__gc and <room>__rm, shots
<room>__<view>_final.png, stdout.log), or older runs (rows named with the room and "_remake"/"_gc"/"_both"/"fit").
Per remake still:
  black   large flat near-black blobs (blowout; beyond GC's view)   -> material/decal (or lighting)
  white   large flat near-white blobs (blowout)                     -> material/decal (or lighting)
  flat    large untextured flat-colour regions                      -> material/decal (a flat card, a missing texture)
  hue     saturated colour, per 30-degree hue bin, beyond what the room's own remake textures carry (a magenta
          sun, a rainbow placeholder, a cyan glow)                  -> lighting/material
          (no texture numbers: magenta/orange against GC's share, a hint)
  inside  one surface fills most of the frame ("camera in a box")  -> fit/camera-in-geometry
  layout  almost nothing lines up with GC's view (same camera)     -> fit/camera (a wrong placement)
  feet    Mario's feet vs the remake floor ([remake3d] feet lines)  -> fit
  sight   remake mesh between the camera and Mario (same lines)    -> fit/camera-in-geometry
Each metric is a penalty (1 = clearly bad, calibrated on known rooms); a room's score is its worst penalty plus a
quarter of the rest. Output: a CSV of every still (appended, newest wins), a ranked markdown table, and small JPG
pairs (GC | remake) the table links.

  remake_room_score.py RUN [RUN ...] --db scores.csv --md table.md --thumbs DIR [--delete-stills] [--tag NAME]
                       [--texhue texhue.json] [--coverage REMAKE_COVERAGE.md]
  remake_room_score.py --rank-only --db scores.csv --md table.md --thumbs DIR

--delete-stills removes each scored row's PNGs once its thumbnail is written (only rows this tool scored).
"""
import argparse
import csv
import datetime
import os
import re
import statistics
import sys

import numpy as np
from PIL import Image

W, H = 480, 270  # analysis size
B = 8            # block size for the blob maps (60 x 33 blocks)
THUMB = (320, 180)

CAUSE = {
    "black": "material/decal",
    "white": "material/decal",
    "flat": "material/decal",
    "magenta": "lighting",
    "orange": "lighting/material",
    "inside": "fit/camera-in-geometry",
    "layout": "fit/camera",
    "feet": "fit",
    "sight": "fit/camera-in-geometry",
    "hue": "lighting/material",
}
# penalty = (value - offset) / scale, clipped at 0; calibrated on jin_00 (black floor, decals on), las_10 (camera in
# a box), gor_01 (cream plane), mri_00 (washed out) and hei_00 (close to GC)
SCALE = {
    "black": (0.02, 0.10),
    "white": (0.01, 0.08),
    "flat": (0.10, 0.25),
    "magenta": (0.01, 0.06),
    "orange": (0.03, 0.10),
    "inside": (0.20, 0.25),
    "layout": (0.85, 0.15),
    "feet": (3.0, 10.0),
    "sight": (0.2, 0.4),
    "hue": (0.03, 0.10),
}


def load(path):
    im = Image.open(path).convert("RGB")
    a = np.asarray(im.resize((W, H), Image.BILINEAR), dtype=np.float32)
    return im, a


def hsv(a):
    r, g, b = a[..., 0] / 255, a[..., 1] / 255, a[..., 2] / 255
    mx = np.maximum(np.maximum(r, g), b)
    mn = np.minimum(np.minimum(r, g), b)
    d = mx - mn
    s = np.where(mx > 0, d / np.maximum(mx, 1e-6), 0)
    h = np.zeros_like(mx)
    m = d > 1e-6
    rr = m & (mx == r)
    gg = m & (mx == g) & ~rr
    bb = m & ~rr & ~gg
    h[rr] = ((g - b)[rr] / d[rr]) % 6
    h[gg] = (b - r)[gg] / d[gg] + 2
    h[bb] = (r - g)[bb] / d[bb] + 4
    return h * 60, s, mx


def largest(mask, near=None):
    """largest 4-connected component of True blocks (fraction of all blocks); with near (block mean colours),
    neighbours join only when their colours are within 14 levels"""
    hh, ww = mask.shape
    seen = np.zeros_like(mask, dtype=bool)
    best = 0
    for y0 in range(hh):
        for x0 in range(ww):
            if not mask[y0, x0] or seen[y0, x0]:
                continue
            stack = [(y0, x0)]
            seen[y0, x0] = True
            n = 0
            while stack:
                y, x = stack.pop()
                n += 1
                for dy, dx in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                    v, u = y + dy, x + dx
                    if 0 <= v < hh and 0 <= u < ww and mask[v, u] and not seen[v, u]:
                        if near is not None and np.abs(near[v, u] - near[y, x]).max() > 14:
                            continue
                        seen[v, u] = True
                        stack.append((v, u))
            best = max(best, n)
    return best / float(hh * ww)


def metrics(a):
    y = 0.299 * a[..., 0] + 0.587 * a[..., 1] + 0.114 * a[..., 2]
    h, s, v = hsv(a)
    hb, wb = H // B, W // B
    blk = a[: hb * B, : wb * B].reshape(hb, B, wb, B, 3)
    yb = y[: hb * B, : wb * B].reshape(hb, B, wb, B)
    mean = blk.mean(axis=(1, 3))
    ystd = yb.std(axis=(1, 3))
    ymean = yb.mean(axis=(1, 3))
    flatb = ystd < 2.0
    smooth = ystd < 7.0
    gy, gx = np.gradient(y)
    edge = np.hypot(gx, gy)
    eb = edge[: hb * B, : wb * B].reshape(hb, B, wb, B).mean(axis=(1, 3))
    return {
        "luma": float(y.mean()),
        "spread": float(np.percentile(y, 95) - np.percentile(y, 5)),
        "dark": float((y < 14).mean()),
        "black": largest(flatb & (ymean < 16)),
        "white": largest(flatb & (ymean > 238)),
        "flat": largest(flatb & (ymean >= 16) & (ymean <= 238), mean),
        "magenta": float(((h >= 285) & (h <= 345) & (s > 0.45) & (v > 0.25)).mean()),
        "orange": float(((h >= 15) & (h <= 45) & (s > 0.8) & (v > 0.4)).mean()),
        "inside": largest(smooth, mean),
        "_edge": eb,
        # saturated pixels by 30-degree hue bin (texhue.json holds the same for the room's own textures)
        "hue12": [float(x) for x in np.bincount((h[(s > 0.6) & (v > 0.35)] // 30).astype(int) % 12,
                                                  minlength=12)[:12] / float(h.size)],
    }


def corr(a, b):
    a = a - a.mean()
    b = b - b.mean()
    d = float(np.sqrt((a * a).sum() * (b * b).sum()))
    return float((a * b).sum() / d) if d > 0 else 0.0


def pen(name, val):
    off, sc = SCALE[name]
    return max(0.0, (val - off) / sc)


def penalties(rm, gc, feet, tex=None, lc=None):
    """faults only: brightness and contrast against GC are reported (luma columns), not scored"""
    p = {}
    g = gc or {}
    for k in ("black", "white", "flat"):
        p[k] = pen(k, rm[k] - g.get(k, 0.0))
    # hue errors: saturated colour on screen beyond what the room's own remake textures carry, bin by bin (the
    # texture's share x 1.5 + 2% allowed: lights brighten a colour, they don't invent one); a rainbow placeholder,
    # a magenta sun, a cyan glow. Without texture numbers: magenta/orange against GC's share, as a hint
    if tex and "hue12" in tex and rm.get("hue12"):
        p["hue"] = pen("hue", sum(max(0.0, a - (b * 1.5 + 0.02)) for a, b in zip(rm["hue12"], tex["hue12"])))
    else:
        for k in ("magenta", "orange"):
            p[k] = pen(k, rm[k] - g.get(k, 0.0))
    # one surface over most of the frame (more than GC's own largest): the camera inside geometry, or a card in front
    # of it; then the same blob isn't also counted as a flat region
    p["inside"] = pen("inside", rm["inside"] - g.get("inside", 0.0)) if rm["inside"] > 0.55 else 0.0
    if p["inside"] > 0:
        p["flat"] = 0.0
    if gc and lc is not None:
        p["layout"] = pen("layout", 1.0 - lc)
    if feet is not None:
        # the median sink/float; a floor the remake lacks under him (most samples "none") counts as clearly bad
        p["feet"] = max(pen("feet", abs(feet["dy"])) if feet["dy"] is not None else 0.0,
                        1.5 if feet["none"] > 0.5 else 0.0)
        # remake mesh between the camera and Mario in most samples: something drawn in front (a box, a frame piece)
        p["sight"] = pen("sight", feet["sight"])
    return p


def combine(p):
    if not p:
        return 0.0, "-"
    worst = max(p, key=p.get)
    rest = sum(v for k, v in p.items() if k != worst)
    return min(p[worst], 3.0) + 0.25 * min(rest, 4.0), worst


FEET = re.compile(r"\[remake3d\] feet at .*?gc floor (none )?(-?[0-9.]+), remake floor (none )?(-?[0-9.]+) "
                  r"\(([^)]*)\), dy (-?[0-9.]+)(?:; sight (hit (\S+)|clear) (-?[0-9.]+))?")
GCPART = re.compile(r"; gc part (?!-)\S+ box")


def feet_of(log):
    """the remake row's [remake3d] feet lines: {"dy": median or None, "none": share of samples with a GameCube floor
    and no remake one, "sight": share with remake mesh on the camera's line to Mario short of him, "mat", "occ"}"""
    if not log or not os.path.exists(log):
        return None
    dys, mats, occ = [], [], []
    n = none = blocked = 0
    with open(log, encoding="utf-8", errors="replace") as f:
        for line in f:
            m = FEET.search(line)
            if not m or m.group(1):
                continue  # no GameCube floor (in the air, a cutscene): not a sample
            n += 1
            if m.group(3):
                # (a GameCube part still drawn there, "gc part <name> box", is a floor he is seen on: not a gap)
                if not GCPART.search(line):
                    none += 1
            else:
                dys.append(float(m.group(6)))
                mats.append(m.group(5))
            if m.group(8) and float(m.group(9)) < 0.9:
                blocked += 1
                occ.append(m.group(8))
    if n == 0:
        return None
    top = lambda xs: max(set(xs), key=xs.count) if xs else ""
    return {"dy": statistics.median(dys) if dys else None, "none": none / n, "sight": blocked / n,
            "mat": top(mats), "occ": top(occ)}


ROOM = re.compile(r"([a-z]{3}_[0-9]{2}(?:_[a-z])?)")


def rows_of(run):
    """{(room, view): {"gc": png, "rm": png, "rmlog": path, "row": name}} for a run"""
    out = {}
    for row in sorted(os.listdir(run)):
        shots = os.path.join(run, row, "shots")
        if not os.path.isdir(shots):
            continue
        variant = ""
        own = re.match(r"^.+__(gc|rm)(?:@(.+))?$", row)
        if own:  # ours: <room>__gc, <room>__rm, <room>__rm@<variant> (remake_room_rows.py --variant)
            kind, variant = own.group(1), own.group(2) or ""
        else:  # older runs: <n>_<room>_remake[_variant], <n>_<room>_gc, 5_fit_<room> (GC + remake drawn: kept)
            low = re.sub(r"^[0-9A-Z]+_", "", row)
            if "_both" in low or "battle" in low or "crash" in low or "objects" in low:
                continue
            kind = "gc" if low.endswith("_gc") else "rm"
            if low.startswith("fit_"):
                variant = "fit"
            else:
                m = re.search(r"_remake_?(.*)$", low)
                variant = m.group(1) if m else ""
                if not m and kind == "rm":
                    variant = re.sub(r"^[a-z]{3}_?[0-9]{2}(_[a-z](?=_|$))?_?", "", low)
        for fn in sorted(os.listdir(shots)):
            if not fn.endswith(".png"):
                continue
            if not fn.endswith("_final.png") and os.path.exists(os.path.join(shots, fn[:-4] + "_final.png")):
                continue  # the pre-post 640x480 copy of a final shot
            m = re.match(r"(.+?)__(.+?)(_final)?\.png$", fn)
            if not m:
                continue
            room, view = m.group(1), m.group(2)
            if variant:
                view += "@" + variant
            e = out.setdefault((room, view), {"row": row})
            e[kind] = os.path.join(shots, fn)
            if kind == "rm":
                e["rmlog"] = os.path.join(run, row, "stdout.log")
                e["row"] = row
    return out


RAW = ("black", "white", "flat", "magenta", "orange", "inside")
FIELDS = (["when", "tag", "room", "view", "score", "worst", "cause", "paired", "feet_dy", "feet_none", "feet_sight",
           "feet_mat", "luma_rm", "luma_gc"] + list(RAW) + ["gc_" + k for k in RAW] + ["layout_corr"] +
          ["p_" + k for k in ("black", "white", "flat", "hue", "magenta", "orange", "inside", "layout", "feet",
                              "sight")] + ["hue12", "thumb", "run", "row"])


def repenalize(r, texhue):
    """a stored row scored again from its raw numbers (after the scales or texture numbers change)"""
    f = lambda v: float(v) if v not in ("", None) else None
    rm = {k: f(r.get(k)) or 0.0 for k in RAW}
    rm["hue12"] = [float(x) for x in r["hue12"].split()] if r.get("hue12") else None
    gc = {k: f(r.get("gc_" + k)) or 0.0 for k in RAW} if str(r.get("paired")) == "1" and r.get("gc_black") else None
    feet = None
    if r.get("feet_none") not in ("", None):
        feet = {"dy": f(r.get("feet_dy")), "none": f(r["feet_none"]), "sight": f(r["feet_sight"])}
    p = penalties(rm, gc, feet, texhue.get(r["room"]), f(r.get("layout_corr")))
    sc, worst = combine(p)
    r.update({"score": f"{sc:.2f}", "worst": worst, "cause": CAUSE.get(worst, "-")})
    for k in SCALE:
        r["p_" + k] = f"{p[k]:.2f}" if k in p else ""
    return r


def score_run(run, tag, thumbs, delete, scored, texhue=None):
    """scores a run's remake stills; with delete, adds the PNGs scored to `scored` (removed once the CSV is
    written: the caller)"""
    res = []
    allrows = rows_of(run)
    for (room, view), e in sorted(allrows.items()):
        if "rm" not in e:
            continue
        if "gc" not in e and "@" in view:  # a variant row: the room's plain GC row of that view
            base = allrows.get((room, view.split("@")[0]), {})
            if "gc" in base:
                e = dict(e, gc=base["gc"], gcshared=1)
        im_rm, rm_a = load(e["rm"])
        rm = metrics(rm_a)
        gc = None
        im_gc = None
        if "gc" in e:
            im_gc, gc_a = load(e["gc"])
            gc = metrics(gc_a)
        feet = feet_of(e.get("rmlog", ""))
        lc = corr(rm["_edge"], gc["_edge"]) if gc else None
        p = penalties(rm, gc, feet, (texhue or {}).get(room), lc)
        sc, worst = combine(p)
        os.makedirs(thumbs, exist_ok=True)
        tn = f"{room}__{view}__{tag}.jpg"
        sheet = Image.new("RGB", (THUMB[0] * 2 + 4, THUMB[1]), (40, 40, 40))
        if im_gc is not None:
            sheet.paste(im_gc.resize(THUMB, Image.BILINEAR), (0, 0))
        sheet.paste(im_rm.resize(THUMB, Image.BILINEAR), (THUMB[0] + 4, 0))
        sheet.save(os.path.join(thumbs, tn), quality=72)
        r = {"when": datetime.datetime.now().strftime("%Y-%m-%d %H:%M"), "tag": tag, "room": room, "view": view,
             "score": f"{sc:.2f}", "worst": worst, "cause": CAUSE.get(worst, "-"), "paired": int(gc is not None),
             "feet_dy": "" if feet is None or feet["dy"] is None else f"{feet['dy']:.1f}",
             "feet_mat": "" if feet is None else f"{feet['mat']} none={feet['none']:.2f} sight={feet['sight']:.2f} "
                                                 f"{feet['occ']}".strip(),
             "luma_rm": f"{rm['luma']:.0f}", "luma_gc": "" if gc is None else f"{gc['luma']:.0f}",
             "layout_corr": "" if lc is None else f"{lc:.3f}", "thumb": tn,
             "feet_none": "" if feet is None else f"{feet['none']:.3f}",
             "feet_sight": "" if feet is None else f"{feet['sight']:.3f}",
             "run": os.path.basename(os.path.normpath(run)), "row": e["row"]}
        r["hue12"] = " ".join(f"{x:.4f}" for x in rm["hue12"])
        for k in RAW:
            r[k] = f"{rm[k]:.4f}"
            r["gc_" + k] = "" if gc is None else f"{gc[k]:.4f}"
        for k in SCALE:
            if k in p:
                r["p_" + k] = f"{p[k]:.2f}"
        res.append(r)
        if delete and re.search(r"__rm(@.+)?$", e["row"]):  # only rows of our own specs
            for k in ("gc", "rm"):
                if k in e:
                    scored.add(e[k])
    return res


def read_db(path):
    if not os.path.exists(path):
        return []
    with open(path, newline="", encoding="utf-8") as f:
        return list(csv.DictReader(f))


def write_db(path, rows):
    with open(path, "w", newline="", encoding="utf-8") as f:
        w = csv.DictWriter(f, fieldnames=FIELDS, extrasaction="ignore")
        w.writeheader()
        w.writerows(rows)


def rank(rows, md, thumbs, notes):
    # newest per (room, view): paired rows beat unpaired ones of the same age order
    latest = {}
    for r in rows:
        if "@" in r["view"]:
            continue  # variant rows (calibration controls, older runs' settings): not the room's ranking
        k = (r["room"], r["view"])
        if k not in latest or (r["when"], int(r["paired"])) >= (latest[k]["when"], int(latest[k]["paired"])):
            latest[k] = r
    rooms = {}
    for (room, view), r in latest.items():
        if room not in rooms or float(r["score"]) > float(rooms[room]["score"]):
            rooms[room] = r
    order = sorted(rooms.values(), key=lambda r: -float(r["score"]))
    # the room's score in the round before its latest (re-scoring after fixes): per run tag, its worst plain view
    byTag = {}
    for r in rows:
        if "@" not in r["view"]:
            k = (r["room"], r["tag"])
            if k not in byTag or float(r["score"]) > float(byTag[k][1]):
                byTag[k] = (r["when"], r["score"], int(r["paired"]))
    before = {}
    for room in rooms:
        hist = sorted(v for (rm, _), v in byTag.items() if rm == room and v[2] == int(rooms[room]["paired"]))
        if len(hist) > 1:
            before[room] = hist[-2][1]
    rel = os.path.relpath(thumbs, os.path.dirname(os.path.abspath(md))).replace("\\", "/")
    lines = ["# Remake rooms: scores, worst first (local, never committed)", "",
             "tools/port/remake_room_score.py; rows from tools/port/remake_room_rows.py. Score: the worst penalty "
             "(1 = clearly bad, calibrated) plus a quarter of the rest; a room's worst view counts. Thumbnails: "
             "GameCube | remake (unpaired: remake only). Cause classes route: material/decal, lighting, "
             "fit/camera-in-geometry, fit/missing GC parts, fit (feet).", "",
             f"{len(order)} rooms scored, {datetime.datetime.now().strftime('%Y-%m-%d %H:%M')}.", "",
             "| # | room | score | before | worst | cause | view | paired | luma rm/gc | feet dy | run | thumbs | note |",
             "|---|---|---|---|---|---|---|---|---|---|---|---|---|"]
    for i, r in enumerate(order, 1):
        lines.append(f"| {i} | {r['room']} | {r['score']} | {before.get(r['room'], '-')} | {r['worst']} | {r['cause']} | {r['view']} | "
                     f"{'yes' if str(r['paired']) == '1' else 'no'} | {r['luma_rm']}/{r['luma_gc'] or '-'} | "
                     f"{r['feet_dy'] or '-'} | {r['run']} | [pair]({rel}/{r['thumb']}) | {notes.get(r['room'], '')} |")
    with open(md, "w", encoding="utf-8", newline="\n") as f:
        f.write("\n".join(lines) + "\n")
    return order


def coverage(path, order):
    """REMAKE_COVERAGE.md's room score column: a block between markers (rewritten each time), area by area"""
    begin, end = "<!-- remake_room_score: begin -->", "<!-- remake_room_score: end -->"
    text = open(path, encoding="utf-8").read() if os.path.exists(path) else ""
    areas = {}
    for r in sorted(order, key=lambda r: r["room"]):
        areas.setdefault(r["room"][:3], []).append(r)
    out = [begin, "## Room scores (tools/port/remake_room_score.py; worst view; 1 = clearly bad)", "",
           "| area | rooms scored | worst | rooms (score, worst issue) |", "|---|---|---|---|"]
    for a, rs in sorted(areas.items()):
        w = max(rs, key=lambda r: float(r["score"]))
        out.append(f"| {a} | {len(rs)} | {w['room']} {w['score']} | " +
                   ", ".join(f"{r['room']} {r['score']} {r['worst']}" for r in rs) + " |")
    out.append(end)
    block = "\n".join(out)
    if begin in text and end in text:
        text = text[: text.index(begin)] + block + text[text.index(end) + len(end):]
    else:
        text = text.rstrip("\n") + "\n\n" + block + "\n"
    with open(path, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("runs", nargs="*")
    ap.add_argument("--db", required=True)
    ap.add_argument("--md", required=True)
    ap.add_argument("--thumbs", required=True)
    ap.add_argument("--tag", default="")
    ap.add_argument("--delete-stills", action="store_true")
    ap.add_argument("--rank-only", action="store_true")
    ap.add_argument("--repenalize", action="store_true", help="score every stored row again from its raw numbers")
    ap.add_argument("--texhue", default="", help="per-room texture hue shares (JSON, made locally)")
    ap.add_argument("--coverage", default="", help="REMAKE_COVERAGE.md: write the room score block into it")
    args = ap.parse_args()
    rows = read_db(args.db)
    scored = set()
    texhue = {}
    if args.texhue and os.path.exists(args.texhue):
        import json
        texhue = {k: v for k, v in json.load(open(args.texhue, encoding="utf-8")).items() if "hue12" in v}
    if args.repenalize:
        rows = [repenalize(r, texhue) for r in rows]
        write_db(args.db, rows)
    if not args.rank_only:
        for run in args.runs:
            tag = args.tag or os.path.basename(os.path.normpath(run))
            new = score_run(run, tag, args.thumbs, args.delete_stills, scored, texhue)
            keys = {(r["room"], r["view"], r["tag"]) for r in new}
            rows = [r for r in rows if (r["room"], r["view"], r["tag"]) not in keys] + new
            print(f"{run}: {len(new)} stills scored")
        write_db(args.db, rows)
        for png in sorted(scored):  # the pre-post copies of the same shots too
            for f in (png, png.replace("_final.png", ".png")):
                if os.path.exists(f):
                    os.remove(f)
        if scored:
            print(f"deleted {len(scored)} scored stills")
    notes = {}
    rj = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests", "port", "remake_score",
                      "rooms.json")
    if os.path.exists(rj):
        import json
        notes = {r["room"]: r.get("note", "") for r in json.load(open(rj, encoding="utf-8"))["rooms"]}
    order = rank(rows, args.md, args.thumbs, notes)
    if args.coverage:
        coverage(args.coverage, order)
    for r in order[:25]:
        print(f"{r['room']:10s} {r['score']:>5s} {r['worst']:9s} {r['cause']:24s} {r['view']} ({r['run']})")


if __name__ == "__main__":
    main()
