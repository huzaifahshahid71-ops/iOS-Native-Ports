#!/usr/bin/env python3
"""Check a test pass run's Wardrobe outline scenarios (tools/port/gen_outline_scenarios.py).

  outline_check.py RUN_DIR [--off OFF_RUN_DIR]

RUN_DIR is local-docs/testpass/<run>: each cosmetic_outline_* scenario's folder in it is read.

The textures (TTYD_COSMETIC_DUMP's <set>_<index>_was.png and _now.png):
  - every texel that changed was the ink or its blend: dark in the texture as the game has it, or beside a
    texel that was (no part's texel changed: a bright texel away from any ink is as it was);
  - the outline took the colour: texels of exactly the chosen colour are there, in every texture that changed;
  - nothing but colour changed: every texel's alpha is as it was;
  - no line inside is lost: a texel that took the colour more than a line's width in from the silhouette has a
    part beside it the colour shows against (a white line through a white glove would erase its fingers: there
    the game's ink is kept, and only the outer edge of the silhouette's line takes the colour);
  - every line took the colour: each ink line in the texture (a texel darker, as L*, by LINE_CONTRAST than the
    texels on both sides of it, the way cosmetics.cpp finds a line inside a part), but for little dots and
    rings (eyes, buttons, bolts: no wider or taller than DETAIL), changed, unless the colour is near the part
    beside it (there the game's ink is kept, so the line doesn't vanish); lines within EYE_REACH of a pupil (a
    solid near-black dot: the game boxes out an eye joined to a line, with the line beside it) don't count, and a
    few texels may stay (MISSED_SHARE);
  - the status bar's faces and the menus' small pictures are as the game drew them: none is dumped.
The captures, against the twin's (cosmetic_outline_off, the same input with every outline the game's own; by
default the twin in RUN_DIR):
  - the pictures differ, and where they differ the outline scenario's pixel is nearer the chosen colour than
    the twin's was (the line took it) or is a pixel beside one that is (its blend with what it lies on);
  - no more than a small share of the picture changed: the parts and the world are as they were.
Only the stills are compared (standing poses, the menus, the battle before a move): a swing or a jump is not the
same frame in two runs. The input scenarios (cosmetic_outline_input_*) set their colour by the keyboard, the
mouse or a finger, not in their settings, and dump nothing: they are passed or failed by the test pass itself
and are not read here.
Fails (exit 1) with each texture or capture that doesn't hold.
"""
import glob
import json
import os
import re
import sys

import numpy as np
from PIL import Image

PALETTE = {1: (0xE6, 0x28, 0x14), 5: (0xEB, 0xEB, 0xEB), 6: (0x28, 0x46, 0xE6)}
DARK = 190  # (an ink's brightest channel is under this in every file: Peach's lighter maroon is the brightest)
BAND = 3    # (the silhouette's line: this many texels in from the outside; cosmetics.cpp's kInkBand)
REACH = 4   # (how far from a line's texel the part beside it is looked for; kInkReach)
# (a colour nearer a part than this, as CIE L*a*b* distance, doesn't show as a line on it. The game keeps its ink
# from 40 down, kInkNear, where three in four of the texels beside are that near; this fails well inside that)
NEAR = 24.0
LOST_MAX = 32  # (texels: a corner where two parts meet may hold a few)
LOST_SHARE = 0.035  # (of the line texels: a whole picture has many corners)
LINE_CONTRAST = 25.0  # (cosmetics.cpp's kLineContrast)
LINE_REACH = 4        # (kLineReach)
LINE_TOP = 160        # (kInkSoftTop: no line is brighter than this, in its brightest channel)
DETAIL = 14           # (kDetail)
NEAR_LINE = 40.0      # (kInkNear: a line kept where three in four of the texels beside it are this near the colour)
MISSED_SHARE = 0.05   # (of a texture's line texels, left as they were with the colour far from the part)
MISSED_MIN = 24
EYE_DARK = 25.0       # (a pupil: L* under this, solid over a 3 by 3 square)
EYE_REACH = 8
STILLS = ("front_right", "front_left", "back_right", "back_left", "menu", "party", "battle")


def lab(rgb):
    """sRGB (..., 3) 0-255 to CIE L*a*b* (D65)"""
    c = np.asarray(rgb, np.float64) / 255.0
    c = np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)
    x = (0.4124 * c[..., 0] + 0.3576 * c[..., 1] + 0.1805 * c[..., 2]) / 0.9505
    y = 0.2126 * c[..., 0] + 0.7152 * c[..., 1] + 0.0722 * c[..., 2]
    z = (0.0193 * c[..., 0] + 0.1192 * c[..., 1] + 0.9505 * c[..., 2]) / 1.089
    f = [np.where(v > 0.008856, np.cbrt(v), 7.787 * v + 16.0 / 116.0) for v in (x, y, z)]
    return np.stack([116.0 * f[1] - 16.0, 500.0 * (f[0] - f[1]), 200.0 * (f[1] - f[2])], -1)


def lost_lines(was, now, colour):
    """texels that took the colour inside the picture, on parts the colour doesn't show against (three in four
    of the texels beside it, the way cosmetics.cpp's inkKeep counts: unchanged ones not of the line's own ink)"""
    opaque = was[..., 3] >= 128
    took = (now[..., :3] == np.array(colour)).all(-1) & (was[..., :3] != now[..., :3]).any(-1)
    inner = took & ~grow(~opaque, BAND)
    if not inner.any():
        return 0
    part = opaque & (was[..., :3] == now[..., :3]).all(-1)
    near = part & (np.sqrt(((lab(now[..., :3]) - lab(colour)) ** 2).sum(-1)) < NEAR)
    h, w = opaque.shape
    lost = 0
    for y, x in zip(*np.nonzero(inner)):
        y0, y1, x0, x1 = max(y - REACH, 0), min(y + REACH + 1, h), max(x - REACH, 0), min(x + REACH + 1, w)
        own = ((was[y0:y1, x0:x1, :3] - was[y, x, :3]) ** 2).sum(-1) <= 40 * 40
        total = int((part[y0:y1, x0:x1] & ~own).sum())
        lost += total > 0 and int((near[y0:y1, x0:x1] & ~own).sum()) * 4 >= total * 3
    return lost


def lines(was):
    """the texture's ink lines: valleys darker than both sides by LINE_CONTRAST, in strokes larger than DETAIL"""
    opaque = was[..., 3] >= 128
    lum = np.where(opaque, lab(was[..., :3])[..., 0], 0.0)
    h, w = opaque.shape
    pad = LINE_REACH
    lp = np.pad(lum, pad)
    valley = np.zeros((h, w), bool)
    for dx, dy in ((1, 0), (0, 1), (1, 1), (1, -1)):
        sides = []
        for sgn in (1, -1):
            m = np.zeros((h, w))
            for k in range(1, LINE_REACH + 1):
                ox, oy = sgn * dx * k, sgn * dy * k
                m = np.maximum(m, lp[pad + oy:pad + oy + h, pad + ox:pad + ox + w])
            sides.append(m)
        valley |= np.minimum(sides[0], sides[1]) - lum >= LINE_CONTRAST
    valley &= opaque & (was[..., :3].max(-1) < LINE_TOP)
    # (strokes: 8-connected pieces whose box is wider or taller than DETAIL)
    keep = np.zeros_like(valley)
    seen = np.zeros_like(valley)
    for y0, x0 in zip(*np.nonzero(valley)):
        if seen[y0, x0]:
            continue
        stack, piece = [(y0, x0)], []
        seen[y0, x0] = True
        while stack:
            y, x = stack.pop()
            piece.append((y, x))
            for ny in (y - 1, y, y + 1):
                for nx in (x - 1, x, x + 1):
                    if 0 <= ny < h and 0 <= nx < w and valley[ny, nx] and not seen[ny, nx]:
                        seen[ny, nx] = True
                        stack.append((ny, nx))
        ys, xs = zip(*piece)
        if max(ys) - min(ys) + 1 > DETAIL or max(xs) - min(xs) + 1 > DETAIL:
            keep[ys, xs] = True
    return keep


def missed_lines(was, now, colour, boxes=()):
    """(line texels left as they were with the colour far from the part beside them, line texels); boxes: the
    texture's areas kept out of the outline (u0, v0, u1, v1), as the game's log names them"""
    line = lines(was)
    h, w = line.shape
    for u0, v0, u1, v1 in boxes:
        line[int(v0 * h):int(np.ceil(v1 * h)), int(u0 * w):int(np.ceil(u1 * w))] = False
    total = int(line.sum())
    if total == 0:
        return 0, 0
    same = line & (was[..., :3] == now[..., :3]).all(-1)
    opaque = was[..., 3] >= 128
    pupil = opaque & (lab(was[..., :3])[..., 0] < EYE_DARK)
    pupil = ~grow(~pupil, 1)  # (its core: a line is thinner than three)
    same &= ~grow(pupil, EYE_REACH)
    if not same.any():
        return 0, total
    part = opaque & ~line & (was[..., :3].max(-1) >= DARK // 2)
    near = part & (np.sqrt(((lab(now[..., :3]) - lab(colour)) ** 2).sum(-1)) < NEAR_LINE)
    missed = 0
    for y, x in zip(*np.nonzero(same)):
        y0, y1, x0, x1 = max(y - REACH, 0), min(y + REACH + 1, h), max(x - REACH, 0), min(x + REACH + 1, w)
        n = int(part[y0:y1, x0:x1].sum())
        missed += n > 0 and int(near[y0:y1, x0:x1].sum()) * 2 < n  # (the game keeps it from three in four)
    return missed, total


def grow(m, n=1):
    for _ in range(n):
        p = np.pad(m, 1)
        g = m.copy()
        for dy in (0, 1, 2):
            for dx in (0, 1, 2):
                g |= p[dy:dy + m.shape[0], dx:dx + m.shape[1]]
        m = g
    return m


def no_outline_boxes(folder):
    """{dump name: [(u0, v0, u1, v1)]} from the game's log: the boxes each texture keeps out of the outline"""
    boxes = {}
    try:
        text = open(os.path.join(folder, "log.txt"), encoding="utf-8", errors="replace").read()
    except OSError:
        return boxes
    for m in re.finditer(r"\[cosmetics\] dump (\S+) #(\d+): no outline in ([\d.]+) ([\d.]+) ([\d.]+) ([\d.]+)", text):
        box = tuple(float(v) for v in m.groups()[2:])
        key = f"{m.group(1)}_{m.group(2)}"
        if box not in boxes.setdefault(key, []):
            boxes[key].append(box)
    return boxes


def check_textures(folder, colour):
    bad, seen = [], 0
    boxes = no_outline_boxes(folder)
    for now_path in sorted(glob.glob(os.path.join(folder, "*_now.png"))):
        was_path = now_path.replace("_now.png", "_was.png")
        if not os.path.exists(was_path):
            continue
        was = np.array(Image.open(was_path).convert("RGBA")).astype(np.int32)
        now = np.array(Image.open(now_path).convert("RGBA")).astype(np.int32)
        name = os.path.basename(now_path)[:-8]
        if re.match(r"(hud|face)\d+_", name):
            bad.append(f"{name}: a status bar face or a menu's picture was recoloured (they keep the game's line)")
            continue
        if was.shape != now.shape:
            bad.append(f"{name}: size changed")
            continue
        changed = (was[..., :3] != now[..., :3]).any(-1)
        if not changed.any():
            continue
        seen += 1
        if (was[..., 3] != now[..., 3]).any():
            bad.append(f"{name}: alpha changed")
        opaque = was[..., 3] >= 128
        dark = opaque & (was[..., :3].max(-1) < DARK)
        stray = changed & ~grow(dark)
        if stray.any():
            bad.append(f"{name}: {int(stray.sum())} texels changed away from any ink")
        if not (now[..., :3] == np.array(colour)).all(-1)[changed].any():
            bad.append(f"{name}: no texel took the colour whole")
        missed, total = missed_lines(was, now, colour, boxes.get(name, ()))
        if missed > max(MISSED_MIN, MISSED_SHARE * total):
            bad.append(f"{name}: {missed} of {total} line texels kept the game's ink with the colour far from the part")
        lost = lost_lines(was, now, colour)
        if lost > max(LOST_MAX, LOST_SHARE * total):
            bad.append(f"{name}: {lost} texels of a line inside took a colour too near the part beside them")
    return seen, bad


def check_captures(folder, off, colour):
    bad, seen = [], 0
    c = np.array(colour, np.int32)
    for path in sorted(glob.glob(os.path.join(folder, "shots", "*.png"))):
        if os.path.basename(path)[:-4].split("__")[-1] not in STILLS:
            continue
        twin = os.path.join(off, "shots", os.path.basename(path))
        if not os.path.exists(twin):
            bad.append(f"{os.path.basename(path)}: the twin has no such capture")
            continue
        a = np.array(Image.open(path).convert("RGB")).astype(np.int32)
        b = np.array(Image.open(twin).convert("RGB")).astype(np.int32)
        name = os.path.basename(path)
        if a.shape != b.shape:
            bad.append(f"{name}: size differs from the twin's")
            continue
        seen += 1
        changed = (np.abs(a - b).max(-1) > 6)
        share = changed.mean()
        if not changed.any():
            bad.append(f"{name}: the same as the twin's (no outline took the colour)")
            continue
        if share > 0.06:
            bad.append(f"{name}: {share:.1%} of the picture changed (more than a line's worth)")
        nearer = changed & (np.abs(a - c).sum(-1) < np.abs(b - c).sum(-1))
        stray = changed & ~grow(nearer, 2)
        if stray.sum() > 0.1 * changed.sum():
            bad.append(f"{name}: {int(stray.sum())} of {int(changed.sum())} changed pixels are not the line's")
    return seen, bad


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    if not args:
        print(__doc__)
        return 2
    run = args[0]
    off_run = sys.argv[sys.argv.index("--off") + 1] if "--off" in sys.argv else run
    off = os.path.join(off_run, "cosmetic_outline_off", "us")
    failed = checked = 0
    for folder in sorted(glob.glob(os.path.join(run, "cosmetic_outline_*", "us"))):
        name = os.path.basename(os.path.dirname(folder))
        if "_input_" in name or "_auto_" in name:
            continue  # (colour set by input, nothing dumped; or Auto, a shade per part: the test pass's own verdict)
        if name.startswith("cosmetic_outline_off"):
            dumps = glob.glob(os.path.join(folder, "*_now.png"))
            print(f"{'FAIL' if dumps else 'ok  '} {name}: {len(dumps)} textures dumped (none may be)")
            failed += bool(dumps)
            checked += 1
            continue
        settings = {}
        try:
            scen = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests", "port",
                                               "testpass", name + ".json"), encoding="utf-8"))
            settings = scen.get("settings", {})
        except OSError:
            pass
        choice = next((v for k, v in settings.items() if re.fullmatch(r"cosmetic_\w+_outline", k)), None)
        if choice not in PALETTE:
            print(f"FAIL {name}: no outline colour in its settings")
            failed += 1
            continue
        colour = PALETTE[choice]
        n_tex, bad = check_textures(folder, colour)
        n_cap, bad_cap = 0, []
        # (the captures are compared where the twin plays the same: as Mario with every partner)
        if os.path.isdir(off) and settings.get("playable_luigi", 0) == 0 and "partner" not in name:
            n_cap, bad_cap = check_captures(folder, off, colour)
        bad += bad_cap
        if n_tex == 0:
            bad.append("no texture changed")
        checked += 1
        failed += bool(bad)
        print(f"{'FAIL' if bad else 'ok  '} {name}: {n_tex} textures, {n_cap} captures")
        for b in bad[:12]:
            print("     ", b)
    print(f"{checked - failed} of {checked} hold")
    return 1 if failed or not checked else 0


if __name__ == "__main__":
    sys.exit(main())
