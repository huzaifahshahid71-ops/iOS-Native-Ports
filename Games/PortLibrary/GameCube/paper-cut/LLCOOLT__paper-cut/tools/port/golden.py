#!/usr/bin/env python3
"""Known-good stills (goldens) for the test pass: a passed row's stills kept, every later run's stills compared.

A row that a judge passed completely keeps its stills as that row's golden set (accept). After every run, compare
sorts each still of the run against its golden:
  same     looks the same (inside the tolerances, masked regions left out): auto-pass, noted
  changed  differs: goes to the judge, with a sheet (golden | this run | diff heatmap)
  new      no golden yet (a new row or still, another layout or language): goes to the judge
and writes RUN/golden_summary.txt (+ .json) for a "run finished" message.

The goldens are game frames: LOCAL ONLY, never committed. They live in $PAPERCUT_GOLDEN_DIR, else
the git-ignored local-docs/golden in this checkout:
  golden/<row>/<version>/meta.json            row, version, layout, language, build, run, who accepted, when
  golden/<row>/<version>/<still path>.png     the still at its path inside the run's row folder (shots/x.png,
                                              host/shots/x.png, ...)
  golden/masks.json                           local masks (the mask command), merged with tools/port/golden_masks.json

Run layouts read (testpass.py and remake_room_rows.py runs):
  RUN/<row>/<version>/[host/|guest/]shots/*.png   (+ result.json, report.txt in RUN)
  RUN/<row>/shots/*.png                           (still runs with no version folder: version "-")

  golden.py compare RUN [--rows GLOB ...] [--no-sheets]
  golden.py accept RUN ROW [--version V] [--shot GLOB ...] [--by WHO] [--note TEXT] [--build HASH] [--force]
  golden.py accept-changed RUN [--rows GLOB ...] [--by WHO]       every "changed" still of RUN's last compare
  golden.py seed RUN [RUN ...] [--rows GLOB ...] [--by WHO]       whole rows the run's report.txt marks PASS
  golden.py mask ROWGLOB SHOTGLOB X0 Y0 X1 Y1 --why TEXT          a region left out (0..1 of the picture)
  golden.py list [--rows GLOB ...]
  golden.py prune [--scenarios DIR] [--dry-run]                   goldens of rows that no longer exist
  golden.py diff A.png B.png [--sheet OUT.jpg]                    one pair's numbers (tuning)

accept with no --shot replaces the row's whole golden set (stills gone from the row are dropped); with --shot it adds
or replaces those stills only. Accept only what a judge or a person looked at: a golden is a promise it looked right.
Images are read one at a time (memory stays small); nothing here launches the game.
"""
import argparse
import datetime
import fnmatch
import glob
import hashlib
import json
import os
import re
import shutil
import subprocess
import sys

import numpy as np
from PIL import Image
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
REPO_MASKS = os.path.join(HERE, "golden_masks.json")
SKIP_DIRS = {"clip", "gifs", "golden_cmp", "burst", "frames", "__pycache__"}

# the comparison: both stills scaled to at most ANALYSIS_W wide (box filter), a 3x3 blur, each pixel's difference
# the smallest over 1-pixel shifts (anti-aliasing and sub-pixel jitter are no change), a pixel "changed" past
# PIXEL_TOL (0..255, the largest channel); blocks of BLOCK px "changed" past BLOCK_SHARE of their pixels.
# same = changed share <= SAME_SHARE and no changed cluster above SAME_CLUSTER blocks and SSIM >= SAME_SSIM.
ANALYSIS_W = 960
PIXEL_TOL = 28.0
BLOCK = 8
BLOCK_SHARE = 0.20
SAME_SHARE = 0.0015
SAME_CLUSTER = 3
SAME_SSIM = 0.975
SHEET_W = 1800
# colour (strict where the pixel tolerance is loose): each COLOUR_BLOCK px block's mean colour against the golden's,
# best over the same 1-pixel shifts; a block "recoloured" past COLOUR_TOL (0..255, the largest channel of the mean:
# noise and dithering average out, a tint or a hue swap does not); same also needs recoloured blocks <= COLOUR_SHARE
COLOUR_BLOCK = 16
COLOUR_TOL = 10.0
COLOUR_SHARE = 0.004
# strong local change (text, digits, a glyph): the per-pixel best over 1-pixel shifts let an "8" hide a "3" (each
# pixel took its own shift) and blur, share and patch limits passed a changed digit or letter as SAME at every
# font size. Each BLOCK px block instead takes ONE best shift of the unblurred stills; a block with STRONG_PIXELS or
# more pixels past STRONG_TOL under it is a change. Tuned 2026-11-17 on the first waves' 128 real SAME pairs (worst
# block: 2 such pixels) against digit swaps at 14-28 px on a 640x480 still (fewest: 5)
STRONG_TOL = 128.0
STRONG_PIXELS = 4
CHANGED_SHEET_TILES = 12  # the contact sheet of CHANGED stills only: tiles a page


# ---------------------------------------------------------------------------------------------------- places ---
def golden_root():
    env = os.environ.get("PAPERCUT_GOLDEN_DIR")
    if env:
        return os.path.abspath(env)
    return os.path.join(REPO, "local-docs", "golden")


def now():
    return datetime.datetime.now().strftime("%Y-%m-%d %H:%M")


def row_matches(row, globs):
    return not globs or any(fnmatch.fnmatchcase(row, g) for g in globs)


def row_units(run, globs=None):
    """(row, version, folder) for every row folder of RUN that holds stills"""
    out = []
    for row in sorted(os.listdir(run)):
        rdir = os.path.join(run, row)
        if row in SKIP_DIRS or row.startswith(".") or not os.path.isdir(rdir) or not row_matches(row, globs):
            continue
        if os.path.isdir(os.path.join(rdir, "shots")):
            out.append((row, "-", rdir))
            continue
        for ver in sorted(os.listdir(rdir)):
            vdir = os.path.join(rdir, ver)
            if os.path.isdir(vdir) and ver not in SKIP_DIRS:
                out.append((row, ver, vdir))
    return out


def stills_of(folder):
    """relative paths (forward slashes) of a row/version folder's stills: the PNGs in its shots/ folder and in each
    online role's <role>/shots/ (host, guest, ...); nothing else (user dirs, art caches, clips are not stills)"""
    out = []
    if not os.path.isdir(folder):
        return out
    subs = [""] + sorted(d for d in os.listdir(folder) if os.path.isdir(os.path.join(folder, d, "shots")))
    for sub in subs:
        sdir = os.path.join(folder, sub, "shots")
        if not os.path.isdir(sdir):
            continue
        for f in sorted(os.listdir(sdir)):
            if f.lower().endswith(".png") and os.path.isfile(os.path.join(sdir, f)):
                out.append((sub + "/shots/" + f) if sub else ("shots/" + f))
    return out


MAP_PREFIX = re.compile(r"(^|/)[a-z0-9]{3}_\d\d__")


def still_key(still):
    """a still's name with the map warp's prefix left out: a $TTYD_MAP run names its stills <map>__NAME, a run that
    starts from a catalog state (no map warp) NAME; the same picture either way"""
    return MAP_PREFIX.sub(r"\1", still)


def unit_dir(row, ver):
    return os.path.join(golden_root(), row, ver)


def read_json(path, default=None):
    try:
        with open(path, encoding="utf-8") as f:
            return json.load(f)
    except (OSError, ValueError):
        return default


def write_json(path, data):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    tmp = path + ".tmp"
    with open(tmp, "w", encoding="utf-8") as f:
        json.dump(data, f, indent=1, sort_keys=True)
    os.replace(tmp, path)


def file_hash(path):
    h = hashlib.sha1()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def image_size(path):
    with Image.open(path) as im:
        return im.size


# --------------------------------------------------------------------------------------------- the row's key ---
def tree_head_at(tree, part, result_path):
    """the tree's commit when the run started (its part's time stamp, else result.json's time): the build it ran,
    as near as the run folder tells (marked "~"; --build or $PAPERCUT_BUILD give it exactly)"""
    m = re.match(r"(\d{8})-(\d{6})", part or "")
    if m:
        when = datetime.datetime.strptime(m.group(1) + m.group(2), "%Y%m%d%H%M%S")
    elif os.path.exists(result_path):
        when = datetime.datetime.fromtimestamp(os.path.getmtime(result_path))
    else:
        return ""
    try:
        out = subprocess.run(["git", "-C", tree, "log", "-1", "--first-parent", "--format=%h", "--abbrev=9",
                              "--before=" + when.strftime("%Y-%m-%d %H:%M:%S"), "HEAD"],
                             capture_output=True, text=True, timeout=30).stdout.strip()
    except (OSError, subprocess.SubprocessError):
        return ""
    return ("~" + out) if out else ""


STAGED_DIR = r"build-pc-[a-z]+-[a-z]+(?:-touch)?-(?:[a-z0-9]*s|bsn)_([0-9a-f]{7,40})"


def build_of_run(run, folder, res):
    """the commit the run's program was built from, exact when anything tells it: $PAPERCUT_BUILD; result.json's
    build_hash unless it is a "~" guess; a staged build's folder (bs_/bsn_/c2s_/touch-bs_<h>) in the row's log; the
    run's name (must64*_<hash>_*, r_..., the grad and pipeline runs name their staged build); $STAGED_HASH; then the
    "~" guess. ("" when nothing: the caller falls back to the tree's HEAD at the run's time, marked "~".) (A -c2s_ folder
    was once not read as staged, so runs were labelled with the tree's HEAD.)"""
    if os.environ.get("PAPERCUT_BUILD"):
        return os.environ["PAPERCUT_BUILD"]
    guess = res.get("build_hash") or res.get("commit") or ""
    if guess and not guess.startswith("~"):
        return guess
    for log in [os.path.join(folder, "log.txt")] + sorted(glob.glob(os.path.join(folder, "*", "log.txt"))):
        try:
            m = re.search(STAGED_DIR, open(log, encoding="utf-8", errors="replace").read(400000))
        except OSError:
            m = None
        if m:
            return m.group(1)
    m = re.search(r"(?:^|_)([0-9a-f]{9})(?:_|$)", os.path.basename(os.path.normpath(str(run))))
    if m:
        return m.group(1)
    if re.fullmatch(r"[0-9a-f]{7,40}", os.environ.get("STAGED_HASH", "")):
        return os.environ["STAGED_HASH"]
    return guess


def unit_info(run, row, ver, folder):
    """layout, language and build of a run's row: from result.json, the scenario file and the still sizes"""
    res = read_json(os.path.join(folder, "result.json"), {}) or {}
    tree = res.get("tree") or ""
    scen = {}
    if tree:
        for ext in (".json",):
            scen = read_json(os.path.join(tree, "tests", "port", "testpass", row + ext), {}) or {}
            if scen:
                break
    st = scen.get("settings", {}) if isinstance(scen, dict) else {}
    env = res.get("env") or {}
    if not env and isinstance(res.get("games"), dict):
        env = next(iter(res["games"].values()), {}).get("env", {}) or {}
    # the layout: the pictures' own size (the first still), whatever the scenario asked for
    layout = None
    first = next(iter(stills_of(folder)), None)
    if first:
        layout = "%dx%d" % image_size(os.path.join(folder, first))
    elif env.get("TTYD_WINDOW_SIZE"):
        layout = env["TTYD_WINDOW_SIZE"]
    lang = st.get("menu_language")
    m = re.search(r"_(en|de|fr|es|it|ja|ko|zh|pt|nl)(?:_|$)", row)
    language = ("menu_language %s" % lang) if lang is not None else "default"
    if m:
        language += " (%s)" % m.group(1)
    build = build_of_run(run, folder, res)
    if not build and tree and os.path.isdir(tree):
        build = tree_head_at(tree, res.get("part", ""), os.path.join(folder, "result.json"))
    return dict(layout=layout or "?", language=language, build=build or "?", tree=tree, part=res.get("part", ""))


# ------------------------------------------------------------------------------------------------------ masks ---
def load_masks():
    masks = []
    for path in (REPO_MASKS, os.path.join(golden_root(), "masks.json")):
        data = read_json(path, [])
        if isinstance(data, list):
            masks += [m for m in data if isinstance(m, dict) and "rect" in m]
    return masks


def mask_for(masks, row, still, w, h):
    """bool array (h, w): True where the still is compared"""
    keep = np.ones((h, w), bool)
    name = still.rsplit("/", 1)[-1]
    for m in masks:
        if not fnmatch.fnmatchcase(row, m.get("row", "*")):
            continue
        sg = m.get("shot", "*")
        if not (fnmatch.fnmatchcase(name, sg) or fnmatch.fnmatchcase(still, sg) or
                fnmatch.fnmatchcase(still_key(name), sg)):
            continue
        x0, y0, x1, y1 = m["rect"]
        keep[int(round(y0 * h)):int(round(y1 * h)), int(round(x0 * w)):int(round(x1 * w))] = False
    return keep


# ------------------------------------------------------------------------------------------------ comparison ---
def load_small(path, width=ANALYSIS_W):
    with Image.open(path) as im:
        im = im.convert("RGB")
        if im.width > width:
            im = im.resize((width, max(1, round(im.height * width / im.width))), Image.BOX)
        return np.asarray(im, dtype=np.float32)


def box(a, r):
    """mean over a (2r+1)^2 window (edges clamped), any trailing channels"""
    if r <= 0:
        return a
    p = np.pad(a, [(r + 1, r)] + [(r + 1, r)] + [(0, 0)] * (a.ndim - 2), mode="edge")
    c = p.cumsum(0).cumsum(1)
    k = 2 * r + 1
    s = c[k:, k:] - c[:-k, k:] - c[k:, :-k] + c[:-k, :-k]
    return s / float(k * k)


def shift(a, dy, dx):
    return np.roll(np.roll(a, dy, 0), dx, 1)


def ssim_map(x, y, r=3):
    # (float64: box's running sums of x*x over a 960-wide frame lost the variance to float32 rounding, so a flat
    # area's variance came out negative and SSIM above 1, up to 1.018 on real menus)
    x, y = x.astype(np.float64), y.astype(np.float64)
    c1, c2 = (0.01 * 255) ** 2, (0.03 * 255) ** 2
    mx, my = box(x, r), box(y, r)
    vx = box(x * x, r) - mx * mx
    vy = box(y * y, r) - my * my
    cxy = box(x * y, r) - mx * my
    return ((2 * mx * my + c1) * (2 * cxy + c2)) / ((mx * mx + my * my + c1) * (vx + vy + c2))


def cluster_list(blocks):
    """the 8-connected clusters of True blocks, each a list of (y, x)"""
    seen = np.zeros_like(blocks)
    out = []
    h, w = blocks.shape
    for y0, x0 in zip(*np.nonzero(blocks)):
        if seen[y0, x0]:
            continue
        stack, cl = [(y0, x0)], []
        seen[y0, x0] = True
        while stack:
            y, x = stack.pop()
            cl.append((y, x))
            for dy in (-1, 0, 1):
                for dx in (-1, 0, 1):
                    yy, xx = y + dy, x + dx
                    if 0 <= yy < h and 0 <= xx < w and blocks[yy, xx] and not seen[yy, xx]:
                        seen[yy, xx] = True
                        stack.append((yy, xx))
        out.append(cl)
    return out


def clusters(blocks):
    """size of the largest 8-connected cluster of True blocks"""
    return max((len(c) for c in cluster_list(blocks)), default=0)


def compare_pair(gpath, cpath, keep_fn=None):
    """numbers for one golden/current pair; keep_fn(w, h) -> mask of compared pixels"""
    if os.path.getsize(gpath) == os.path.getsize(cpath) and file_hash(gpath) == file_hash(cpath):
        return dict(same=True, identical=True, share=0.0, cluster=0, ssim=1.0, why="identical file"), None
    gs, cs = image_size(gpath), image_size(cpath)
    if gs != cs:
        return dict(same=False, identical=False, share=1.0, cluster=-1, ssim=0.0,
                    why="size %dx%d -> %dx%d" % (gs[0], gs[1], cs[0], cs[1])), None
    g, c = load_small(gpath), load_small(cpath)
    h, w = g.shape[:2]
    keep = keep_fn(w, h) if keep_fn else np.ones((h, w), bool)
    gb, cb = box(g, 1), box(c, 1)
    diff = None
    for dy in (-1, 0, 1):
        for dx in (-1, 0, 1):
            d = np.abs(gb - shift(cb, dy, dx)).max(2)
            diff = d if diff is None else np.minimum(diff, d)
    diff[~keep] = 0
    changed = diff > PIXEL_TOL
    n_keep = max(1, int(keep.sum()))
    share = float(changed.sum()) / n_keep
    bh, bw = h // BLOCK, w // BLOCK
    blk = changed[:bh * BLOCK, :bw * BLOCK].reshape(bh, BLOCK, bw, BLOCK).mean((1, 3)) > BLOCK_SHARE
    cluster = clusters(blk) if blk.any() else 0
    lum = np.array([0.299, 0.587, 0.114], np.float32)
    sm = ssim_map(gb @ lum, cb @ lum)  # (blurred: sensor-like noise is no structure change)
    ssim = float(sm[keep].mean()) if keep.any() else 1.0
    # colour: block means (a tint under PIXEL_TOL everywhere moved no pixel past it, and SSIM is luma only)
    ch, cw = h // COLOUR_BLOCK, w // COLOUR_BLOCK
    recol = 0.0
    if ch and cw:
        def means(a):
            return a[:ch * COLOUR_BLOCK, :cw * COLOUR_BLOCK].reshape(ch, COLOUR_BLOCK, cw, COLOUR_BLOCK, 3).mean((1, 3))
        gm = means(gb)
        cdiff = None
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                d = np.abs(gm - means(shift(cb, dy, dx))).max(2)
                cdiff = d if cdiff is None else np.minimum(cdiff, d)
        kb = keep[:ch * COLOUR_BLOCK, :cw * COLOUR_BLOCK].reshape(ch, COLOUR_BLOCK, cw, COLOUR_BLOCK).mean((1, 3)) > 0.5
        recol = float(((cdiff > COLOUR_TOL) & kb).sum()) / max(1, int(kb.sum()))
    strong = 0
    if bh and bw:
        kblk = keep[:bh * BLOCK, :bw * BLOCK].reshape(bh, BLOCK, bw, BLOCK).mean((1, 3)) > 0.5
        cnt = None
        for dy in (-1, 0, 1):
            for dx in (-1, 0, 1):
                d = np.abs(g - shift(c, dy, dx)).max(2)[:bh * BLOCK, :bw * BLOCK] > STRONG_TOL
                n = d.reshape(bh, BLOCK, bw, BLOCK).sum((1, 3))
                cnt = n if cnt is None else np.minimum(cnt, n)
        strong = int((cnt * kblk).max())
    same = (share <= SAME_SHARE and cluster <= SAME_CLUSTER and ssim >= SAME_SSIM and recol <= COLOUR_SHARE and
            strong < STRONG_PIXELS)
    why = "%.2f%% of pixels changed, largest patch %d blocks, SSIM %.4f, %.1f%% of blocks recoloured" % (
        share * 100, cluster, ssim, recol * 100) + (", a block with %d sharp changes (text?)" % strong
                                                    if strong >= STRONG_PIXELS else "")
    return dict(same=same, identical=False, share=round(share, 6), cluster=int(cluster), ssim=round(ssim, 5),
                recoloured=round(recol, 5), strong=strong, why=why), (diff, keep)


def heat(diff, keep):
    """diff (0..255) as a heatmap: dark below the tolerance, red to yellow above, masked regions blue"""
    t = np.clip((diff - PIXEL_TOL * 0.5) / 96.0, 0, 1)
    rgb = np.stack([np.clip(t * 2, 0, 1), np.clip(t * 2 - 1, 0, 1), np.zeros_like(t)], 2) * 255
    rgb[diff <= PIXEL_TOL * 0.5] = (16, 16, 16)
    rgb[~keep] = (20, 30, 90)
    return Image.fromarray(rgb.astype(np.uint8))


def make_sheet(gpath, cpath, extra, out, title):
    from PIL import ImageDraw
    ims = [Image.open(gpath).convert("RGB"), Image.open(cpath).convert("RGB")]
    if extra is not None:
        ims.append(heat(*extra))
    tw = SHEET_W // len(ims)
    th = max(round(im.height * tw / im.width) for im in ims)
    sheet = Image.new("RGB", (tw * len(ims), th + 36), (0, 0, 0))
    for i, im in enumerate(ims):
        sheet.paste(im.resize((tw, round(im.height * tw / im.width)), Image.BILINEAR), (i * tw, 36))
    d = ImageDraw.Draw(sheet)
    d.text((4, 3), title, fill=(255, 255, 0))
    for i, lab in enumerate(["golden", "this run", "difference (masked: blue)"][:len(ims)]):
        d.text((i * tw + 4, 20), lab, fill=(200, 200, 200))
    os.makedirs(os.path.dirname(out), exist_ok=True)
    sheet.save(out, quality=85)
    for im in ims:
        im.close()


# --------------------------------------------------------------------------------------------------- compare ---
def changed_sheets(run, rows):
    """contact sheets of the CHANGED (and MISSING-free) stills only, CHANGED_SHEET_TILES a page: each tile the
    still's own sheet (golden | this run | difference), its row and numbers above; RUN/golden_changed_<n>.jpg"""
    from PIL import ImageDraw
    for old in [f for f in os.listdir(run) if f.startswith("golden_changed_") and f.endswith(".jpg")]:
        os.remove(os.path.join(run, old))
    sel = [r for r in rows if r["status"] == "changed" and r.get("sheet") and os.path.exists(r["sheet"])]
    out = []
    cols, tw = 2, 900
    for n in range(0, len(sel), CHANGED_SHEET_TILES):
        page = sel[n:n + CHANGED_SHEET_TILES]
        tiles = []
        for r in page:
            im = Image.open(r["sheet"]).convert("RGB")
            tiles.append(im.resize((tw, round(im.height * tw / im.width)), Image.BILINEAR))
            im.close()
        th = max(t.height for t in tiles)
        rows_n = (len(tiles) + cols - 1) // cols
        sheet = Image.new("RGB", (cols * tw, rows_n * (th + 4)), (0, 0, 0))
        for i, t in enumerate(tiles):
            sheet.paste(t, ((i % cols) * tw, (i // cols) * (th + 4)))
        p = os.path.join(run, "golden_changed_%d.jpg" % (n // CHANGED_SHEET_TILES + 1))
        sheet.save(p, quality=82)
        out.append(p)
    return out


def cmd_compare(a):
    run = os.path.abspath(a.run)
    if getattr(a, "rows_file", None):
        a.rows = (a.rows or []) + [ln.strip() for ln in open(a.rows_file, encoding="utf-8") if ln.strip()]
    masks = load_masks()
    rows, counts = [], dict(same=0, changed=0, new=0)
    for row, ver, folder in row_units(run, a.rows):
        gdir = unit_dir(row, ver)
        meta = read_json(os.path.join(gdir, "meta.json"))
        info = unit_info(run, row, ver, folder)
        why_new = None
        if not meta:
            why_new = "no golden for this row"
        elif meta.get("layout", "?") != "?" and info["layout"] != "?" and meta["layout"] != info["layout"]:
            why_new = "golden is for layout %s, this run %s" % (meta["layout"], info["layout"])
        elif meta.get("language") and meta.get("language") != info["language"]:
            why_new = "golden is for %s, this run %s" % (meta["language"], info["language"])
        gold = {still_key(s): s for s in stills_of(gdir)} if meta else {}
        for still in stills_of(folder):
            cpath = os.path.join(folder, still)
            gpath = os.path.join(gdir, gold.get(still_key(still), still))
            ent = dict(row=row, version=ver, still=still, path=cpath)
            if why_new or not os.path.exists(gpath):
                ent.update(status="new", why=why_new or "no golden for this still")
            else:
                keep_fn = (lambda w, h, r=row, s=still: mask_for(masks, r, s, w, h))
                try:
                    num, extra = compare_pair(gpath, cpath, keep_fn)
                except (OSError, ValueError) as e:
                    num, extra = dict(same=False, why="unreadable: %s" % e), None
                ent.update(status="same" if num["same"] else "changed", golden=gpath, **{
                    k: v for k, v in num.items() if k != "same"})
                ent["golden_build"] = meta.get("build", "?")
                if not num["same"] and not a.no_sheets:
                    out = os.path.join(run, "golden_cmp", row, ver, still[:-4].replace("/", "__") + ".jpg")
                    make_sheet(gpath, cpath, extra, out, "%s %s %s  %s" % (row, ver, still, num["why"]))
                    ent["sheet"] = out
            counts[ent["status"]] += 1
            rows.append(ent)
        here = {still_key(s) for s in stills_of(folder)}
        gone = sorted(s for k, s in gold.items() if k not in here)
        for still in gone:
            rows.append(dict(row=row, version=ver, still=still, status="missing",
                             why="in the golden, not in this run"))
            counts.setdefault("missing", 0)
            counts["missing"] += 1
    sheets = changed_sheets(run, rows) if not a.no_sheets else []
    write_summary(run, rows, counts, sheets)
    if getattr(a, "quiet", False):
        print("golden: %d SAME (auto-pass), %d CHANGED, %d NEW, %d MISSING%s; %s" % (
            counts["same"], counts["changed"], counts["new"], counts.get("missing", 0),
            (" -> judge " + ", ".join(sheets)) if sheets else "", os.path.join(run, "golden_summary.txt")))
    else:
        print(open(os.path.join(run, "golden_summary.txt"), encoding="utf-8").read())


def write_summary(run, rows, counts, sheets=()):
    lines = ["# golden compare of %s (%s; goldens %s)" % (os.path.basename(run), now(), golden_root()), "",
             "%d same, %d changed, %d new%s" % (counts["same"], counts["changed"], counts["new"],
                                                ", %d missing" % counts["missing"] if counts.get("missing") else ""),
             ""] + (["contact sheets of the CHANGED stills only: " + ", ".join(sheets), ""] if sheets else [])
    for status, head in (("changed", "CHANGED (judge these: sheet = golden | this run | difference)"),
                         ("missing", "MISSING (in the golden, not in this run)")):
        sel = [r for r in rows if r["status"] == status]
        if sel:
            lines.append(head)
            for r in sel:
                lines.append("  %s %s %s: %s" % (r["row"], r["version"], r["still"], r.get("why", "")))
                if r.get("sheet"):
                    lines.append("      sheet %s" % r["sheet"])
            lines.append("")
    new = [r for r in rows if r["status"] == "new"]
    if new:
        lines.append("NEW (no golden yet; judge, then accept)")
        per = {}
        for r in new:
            per.setdefault((r["row"], r["version"], r["why"]), []).append(r["still"])
        for (row, ver, why), stills in sorted(per.items()):
            lines.append("  %s %s: %d stills (%s)" % (row, ver, len(stills), why))
        lines.append("")
    same = [r for r in rows if r["status"] == "same"]
    if same:
        lines.append("SAME (auto-pass)")
        per = {}
        for r in same:
            per.setdefault((r["row"], r["version"], r.get("golden_build", "?")), []).append(r)
        for (row, ver, build), rs in sorted(per.items()):
            ident = sum(1 for r in rs if r.get("identical"))
            lines.append("  %s %s: %d stills as golden (build %s; %d byte-identical)" % (row, ver, len(rs), build,
                                                                                          ident))
        lines.append("")
    with open(os.path.join(run, "golden_summary.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines))
    write_json(os.path.join(run, "golden_summary.json"), dict(run=run, when=now(), counts=counts, stills=rows))


# ---------------------------------------------------------------------------------------------------- accept ---
def accept_unit(run, row, ver, folder, shots, who, note, build, force=False, quiet=False):
    stills = stills_of(folder)
    if shots:
        stills = [s for s in stills if any(fnmatch.fnmatchcase(s, g) or fnmatch.fnmatchcase(s.rsplit("/", 1)[-1], g)
                                           for g in shots)]
    if not stills:
        print("%s %s: no stills to accept" % (row, ver))
        return 0
    info = unit_info(run, row, ver, folder)
    if build:
        info["build"] = build
    gdir = unit_dir(row, ver)
    meta = read_json(os.path.join(gdir, "meta.json"))
    if meta and shots and not force and (meta.get("layout") != info["layout"] or
                                         meta.get("language") != info["language"]):
        print("%s %s: the golden is for %s / %s, this run %s / %s; accept the whole row (no --shot) or --force"
              % (row, ver, meta.get("layout"), meta.get("language"), info["layout"], info["language"]))
        return 0
    if not shots and os.path.isdir(gdir):
        for old in set(stills_of(gdir)) - set(stills):
            os.remove(os.path.join(gdir, old))
    if not shots or not meta:
        meta = dict(row=row, version=ver, stills={})
    meta.update(layout=info["layout"], language=info["language"], build=info["build"], run=os.path.basename(run),
                tree=info["tree"], updated=now())
    for s in stills:
        for old in stills_of(gdir):  # (the same still under its other name: <map>__NAME / NAME)
            if old != s and still_key(old) == still_key(s):
                os.remove(os.path.join(gdir, old))
                meta.get("stills", {}).pop(old, None)
        dst = os.path.join(gdir, s)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        shutil.copyfile(os.path.join(folder, s), dst)
        meta.setdefault("stills", {})[s] = dict(run=os.path.basename(run), build=info["build"], by=who, when=now(),
                                                note=note or "", size="%dx%d" % image_size(dst))
    write_json(os.path.join(gdir, "meta.json"), meta)
    if not quiet:
        print("%s %s: %d stills accepted (build %s, %s, %s) -> %s" % (row, ver, len(stills), info["build"],
                                                                      info["layout"], info["language"], gdir))
    return len(stills)


def cmd_accept(a):
    run = os.path.abspath(a.run)
    units = [u for u in row_units(run, [a.row]) if a.version is None or u[1] == a.version]
    if not units:
        sys.exit("no row %s%s in %s" % (a.row, " " + a.version if a.version else "", run))
    for row, ver, folder in units:
        accept_unit(run, row, ver, folder, a.shot, a.by, a.note, a.build, a.force)


def cmd_accept_changed(a):
    run = os.path.abspath(a.run)
    summ = read_json(os.path.join(run, "golden_summary.json"))
    if not summ:
        sys.exit("no golden_summary.json in %s: run compare first" % run)
    per = {}
    for r in summ["stills"]:
        if r["status"] == "changed" and row_matches(r["row"], a.rows):
            per.setdefault((r["row"], r["version"]), []).append(r["still"])
    folders = {(r, v): f for r, v, f in row_units(run)}
    for (row, ver), stills in sorted(per.items()):
        accept_unit(run, row, ver, folders[(row, ver)], stills, a.by, a.note, a.build, force=True)
    if not per:
        print("nothing changed to accept")


def report_passes(run):
    """{(row, version)} the run's report.txt (or summary.txt) marks PASS"""
    out = set()
    for name in ("report.txt", "summary.txt"):
        p = os.path.join(run, name)
        if os.path.exists(p):
            for line in open(p, encoding="utf-8", errors="replace"):
                m = re.match(r"PASS (\S+) (\S+)", line)
                if m:
                    out.add((m.group(1), m.group(2)))
    return out


def cmd_seed(a):
    total = 0
    for run in a.run:
        run = os.path.abspath(run)
        passes = report_passes(run)
        for row, ver, folder in row_units(run, a.rows):
            if (row, ver) not in passes and not a.no_report:
                print("%s %s: not PASS in %s's report; skipped" % (row, ver, os.path.basename(run)))
                continue
            total += accept_unit(run, row, ver, folder, None, a.by, a.note, a.build)
    print("%d stills seeded" % total)


def cmd_mask(a):
    path = os.path.join(golden_root(), "masks.json")
    masks = read_json(path, []) or []
    masks.append(dict(row=a.row, shot=a.shot, rect=[a.x0, a.y0, a.x1, a.y1], why=a.why, when=now()))
    write_json(path, masks)
    print("mask added to %s (%d masks)" % (path, len(masks)))


def cmd_list(a):
    root = golden_root()
    if not os.path.isdir(root):
        print("no goldens yet (%s)" % root)
        return
    for row in sorted(os.listdir(root)):
        if not os.path.isdir(os.path.join(root, row)) or not row_matches(row, a.rows):
            continue
        for ver in sorted(os.listdir(os.path.join(root, row))):
            meta = read_json(os.path.join(root, row, ver, "meta.json"), {}) or {}
            print("%-60s %-4s %4d stills  build %-10s %-10s %-26s from %s %s" % (
                row, ver, len(meta.get("stills", {})), meta.get("build", "?"), meta.get("layout", "?"),
                meta.get("language", "?"), meta.get("run", "?"), meta.get("updated", "")))


def scenario_names(sdir):
    names = set()
    for f in os.listdir(sdir):
        base, ext = os.path.splitext(f)
        if ext in (".json", ".toml"):
            names.add(base)
            if ext == ".json":
                s = read_json(os.path.join(sdir, f), {})
                if isinstance(s, dict) and isinstance(s.get("name"), str):
                    names.add(s["name"])
    return names


def cmd_prune(a):
    root = golden_root()
    if not os.path.isdir(root):
        print("no goldens yet")
        return
    names = scenario_names(a.scenarios)
    gone = []
    for row in sorted(os.listdir(root)):
        if not os.path.isdir(os.path.join(root, row)):
            continue
        if "__" in row and row.rsplit("__", 1)[1] in ("gc", "rm"):
            continue  # a still-run room row (remake_room_rows.py): not a scenario file
        if row not in names:
            gone.append(row)
    for row in gone:
        print(("would drop " if a.dry_run else "dropped ") + row)
        if not a.dry_run:
            shutil.rmtree(os.path.join(root, row))
    print("%d golden rows %s (scenarios from %s)" % (len(gone), "to drop" if a.dry_run else "dropped", a.scenarios))


def cmd_relabel(a):
    """goldens labelled with a "~" guess (the tree's HEAD) get the build their run names, where it names one: the
    row's and each still's "build" (the stills keep their own run)"""
    root = golden_root()
    fixed = 0
    for meta_path in sorted(glob.glob(os.path.join(root, "*", "*", "meta.json"))):
        meta = read_json(meta_path, {}) or {}
        changed = False
        for ent in [meta] + list((meta.get("stills") or {}).values()):
            b, run = str(ent.get("build", "")), ent.get("run") or meta.get("run") or ""
            if not (b.startswith("~") or b in ("", "?")) or not run:
                continue
            new = build_of_run(run, os.path.join(root, "__none__"), {})
            if new and not new.startswith("~") and new != b:
                ent["build"] = new
                changed = True
        if changed:
            fixed += 1
            print("%s: build %s" % (os.path.relpath(os.path.dirname(meta_path), root), meta.get("build")))
            if not a.dry_run:
                write_json(meta_path, meta)
    print("%d golden rows %s" % (fixed, "to relabel" if a.dry_run else "relabelled"))


def cmd_diff(a):
    num, extra = compare_pair(a.a, a.b)
    print(json.dumps(num, indent=1))
    if a.sheet:
        make_sheet(a.a, a.b, extra, a.sheet, num["why"])


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("compare")
    p.add_argument("run")
    p.add_argument("--rows", nargs="*")
    p.add_argument("--rows-file", help="row names (or globs), one a line, over --rows")
    p.add_argument("--no-sheets", action="store_true")
    p.add_argument("--quiet", action="store_true", help="one line: the counts and the changed contact sheets")
    p.set_defaults(fn=cmd_compare)
    for name, fn in (("accept", cmd_accept), ("accept-changed", cmd_accept_changed), ("seed", cmd_seed)):
        p = sub.add_parser(name)
        if name == "seed":
            p.add_argument("run", nargs="+")
            p.add_argument("--rows", nargs="*")
            p.add_argument("--no-report", action="store_true", help="seed rows the report does not mark PASS too")
        elif name == "accept":
            p.add_argument("run")
            p.add_argument("row")
            p.add_argument("--version")
            p.add_argument("--shot", nargs="*")
            p.add_argument("--force", action="store_true")
        else:
            p.add_argument("run")
            p.add_argument("--rows", nargs="*")
        p.add_argument("--by", default=os.environ.get("PAPERCUT_GOLDEN_BY", "judge"))
        p.add_argument("--note", default="")
        p.add_argument("--build", default="")
        p.set_defaults(fn=fn)
    p = sub.add_parser("mask")
    for k in ("row", "shot"):
        p.add_argument(k)
    for k in ("x0", "y0", "x1", "y1"):
        p.add_argument(k, type=float)
    p.add_argument("--why", required=True)
    p.set_defaults(fn=cmd_mask)
    p = sub.add_parser("list")
    p.add_argument("--rows", nargs="*")
    p.set_defaults(fn=cmd_list)
    p = sub.add_parser("prune")
    p.add_argument("--scenarios", default=os.path.join(REPO, "tests", "port", "testpass"))
    p.add_argument("--dry-run", action="store_true")
    p.set_defaults(fn=cmd_prune)
    p = sub.add_parser("relabel")
    p.add_argument("--dry-run", action="store_true")
    p.set_defaults(fn=cmd_relabel)
    p = sub.add_parser("diff")
    p.add_argument("a")
    p.add_argument("b")
    p.add_argument("--sheet")
    p.set_defaults(fn=cmd_diff)
    a = ap.parse_args(argv)
    a.fn(a)


if __name__ == "__main__":
    main(sys.argv[1:])
