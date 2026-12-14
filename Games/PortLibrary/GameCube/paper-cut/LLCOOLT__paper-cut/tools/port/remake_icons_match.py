#!/usr/bin/env python3
"""Remake icons: proposes the icon table (port/settings/hd/remake_icons_table.inc) by image matching.

Runs on this computer only, on pictures the test tool wrote from your own disc and your own extracted remake
folder (never commit them):

    remake_tool gc icon.tpl icon.bin GCDIR                 # the disc's icons, GCDIR/index.tsv + <n>.png
    remake_tool dump <romfs>/ui/icon/icon.bntx.zst RMDIR   # the remake's icons, <name>.png
    python tools/port/remake_icons_match.py GCDIR RMDIR OUTDIR [--decisions FILE]

Writes OUTDIR/proposals.tsv (each item/badge picture of the game: its key, the items that use it, the top
candidates with scores), OUTDIR/sheet_<n>.png contact sheets (game icon, then the top candidates) for review, and,
with --decisions (lines "<icon id hex> <remake name> [stretch]" or "<icon id hex> -" for none; stretch: the
picture stretched to each frame, for a spinning icon), OUTDIR/table.inc, the table
rows in the game's key names, and OUTDIR/unmatched.txt.
"""
import os
import re
import sys

import numpy as np
from PIL import Image, ImageDraw

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
N = 32  # the size pictures are compared at


def items_by_icon():
    """US item table: icon id -> [item internal names] (src/data/item_data.c, the retail table, US branches)."""
    lines = open(os.path.join(ROOT, 'src', 'data', 'item_data.c'), encoding='utf-8', errors='replace').read().split('\n')
    start = [k for k, l in enumerate(lines) if l.startswith('ItemData itemDataTable')][-1]
    out = {}
    take = [True]
    for l in lines[start + 1:]:
        s = l.strip()
        if s.startswith('#if'):
            take.append('VERSION >= VERSION_US' in s)
            continue
        if s.startswith('#else'):
            take[-1] = not take[-1]
            continue
        if s.startswith('#endif'):
            if len(take) == 1:
                break
            take.pop()
            continue
        if not all(take) or not s.startswith('{"'):
            continue
        f = [x.strip() for x in s.strip('{},').split(',')]
        m = re.findall(r'"(in_[^"]*)"', s)
        if not m or len(f) < 15:
            continue
        icon = int(f[14], 16)
        out.setdefault(icon, []).append(m[0][3:])
    return out


def norm(img):
    """premultiplied RGBA, the subject (alpha) cropped and fitted into N x N, centred"""
    a = np.asarray(img.convert('RGBA'), dtype=np.float32) / 255.0
    ys, xs = np.where(a[:, :, 3] > 0.06)
    if len(xs) == 0:
        box = (0, 0, img.width, img.height)
    else:
        box = (xs.min(), ys.min(), xs.max() + 1, ys.max() + 1)
    c = img.convert('RGBA').crop(box)
    s = (N - 2) / max(c.width, c.height)
    c = c.resize((max(1, round(c.width * s)), max(1, round(c.height * s))), Image.LANCZOS)
    canvas = Image.new('RGBA', (N, N), (0, 0, 0, 0))
    canvas.paste(c, ((N - c.width) // 2, (N - c.height) // 2))
    a = np.asarray(canvas, dtype=np.float32) / 255.0
    a[:, :, :3] *= a[:, :, 3:4]
    return a, (box[2] - box[0]) / max(1, box[3] - box[1])


def features(img):
    a, aspect = norm(img)
    mask = a[:, :, 3] > 0.5
    rgb = a[:, :, :3]
    gray = rgb.mean(axis=2)
    # colour: a hue/value histogram of the opaque, weighted by saturation
    mx, mn = rgb.max(axis=2), rgb.min(axis=2)
    sat = np.where(mx > 1e-3, (mx - mn) / np.maximum(mx, 1e-3), 0)
    r, g, b = rgb[:, :, 0], rgb[:, :, 1], rgb[:, :, 2]
    hue = (np.degrees(np.arctan2(np.sqrt(3) * (g - b), 2 * r - g - b)) + 360) % 360
    hb = (hue / 30).astype(int) % 12
    hist = np.zeros(14)
    for k in range(12):
        hist[k] = (sat * (hb == k) * mask).sum()
    hist[12] = ((sat < 0.2) & (mx > 0.6) & mask).sum()  # whites/greys
    hist[13] = ((mx < 0.25) & mask).sum()                # darks
    hist /= max(hist.sum(), 1e-6)
    gx = np.diff(gray, axis=1, append=gray[:, -1:])
    gy = np.diff(gray, axis=0, append=gray[-1:, :])
    edge = np.hypot(gx, gy)
    return {'mask': mask, 'rgb': rgb, 'hist': hist, 'edge': edge, 'aspect': aspect}


def score(f, g):
    inter = (f['mask'] & g['mask']).sum()
    union = max((f['mask'] | g['mask']).sum(), 1)
    iou = inter / union
    hist = 1 - 0.5 * np.abs(f['hist'] - g['hist']).sum()
    col = 1 - np.sqrt(((f['rgb'] - g['rgb']) ** 2).mean()) * 2
    e1, e2 = f['edge'].ravel() - f['edge'].mean(), g['edge'].ravel() - g['edge'].mean()
    edge = float((e1 * e2).sum() / (np.linalg.norm(e1) * np.linalg.norm(e2) + 1e-6))
    asp = 1 - min(1, abs(np.log(f['aspect'] / g['aspect'])))
    return 0.30 * iou + 0.30 * hist + 0.20 * col + 0.12 * edge + 0.08 * asp


def main():
    args = sys.argv[1:]
    decisions = None
    if '--decisions' in args:
        k = args.index('--decisions')
        decisions = args[k + 1]
        del args[k:k + 2]
    gcdir, rmdir, outdir = args
    os.makedirs(outdir, exist_ok=True)
    rows = []
    for line in open(os.path.join(gcdir, 'index.tsv')):
        i, w, h, fmt, key, users = (line.rstrip('\n').split('\t') + [''])[:6]
        rows.append((int(i), key, [int(u, 16) for u in users.split(',') if u]))
    items = items_by_icon()
    # the US release's per-language badge letters (icondrv.c's icon_049_lang_tbl, icon_067_lang_tbl)
    for base, alts in ((0x49, (0x4A, 0x4B, 0x4C, 0x4D)), (0x67, (0x68, 0x69, 0x6A, 0x6B))):
        for a in alts:
            items.setdefault(a, [n + '@lang%X' % a for n in items.get(base, ['badge'])])
    # the item/badge pictures: the first frame of each icon an item uses
    wanted = []
    seen = set()
    for i, key, users in rows:
        names = sorted({n for u in users for n in items.get(u, [])})
        if names and key not in seen:
            seen.add(key)
            wanted.append((i, key, users, names))
    remake = sorted(n[:-4] for n in os.listdir(rmdir) if n.endswith('.png'))
    rf = {}
    for n in remake:
        im = Image.open(os.path.join(rmdir, n + '.png'))
        if im.width < 90 or n.endswith('_3d'):
            continue  # the item set: 100 x 100 and larger, not the _3d variants
        rf[n] = features(im)
    out = open(os.path.join(outdir, 'proposals.tsv'), 'w')
    sheet_rows = []
    best = {}
    for i, key, users, names in wanted:
        f = features(Image.open(os.path.join(gcdir, f'{i}.png')))
        sc = sorted(((score(f, g), n) for n, g in rf.items()), reverse=True)[:4]
        best[users[0]] = sc
        out.write('%03X\t%s\t%s\t%s\n' % (users[0], key, ','.join(names),
                                           '\t'.join('%s:%.3f' % (n, s) for s, n in sc)))
        sheet_rows.append((i, users[0], names, sc))
    out.close()
    # contact sheets, 24 rows each: game icon (scaled), then the candidates
    for p in range(0, len(sheet_rows), 24):
        chunk = sheet_rows[p:p + 24]
        sheet = Image.new('RGBA', (560, 72 * len(chunk)), (48, 48, 64, 255))
        d = ImageDraw.Draw(sheet)
        for r, (i, icon, names, sc) in enumerate(chunk):
            y = r * 72
            g = Image.open(os.path.join(gcdir, f'{i}.png')).convert('RGBA').resize((64, 64), Image.NEAREST)
            sheet.alpha_composite(g, (4, y + 4))
            d.text((72, y + 4), '%03X %s' % (icon, names[0][:16]), fill=(255, 255, 255, 255))
            for c, (s, n) in enumerate(sc):
                im = Image.open(os.path.join(rmdir, n + '.png')).convert('RGBA').resize((56, 56), Image.LANCZOS)
                x = 180 + c * 95
                sheet.alpha_composite(im, (x, y + 2))
                d.text((x, y + 59), '%s %.2f' % (n[:10], s), fill=(255, 255, 160, 255))
        sheet.save(os.path.join(outdir, 'sheet_%02d.png' % (p // 24)))
    print('%d game pictures, %d remake icons; proposals in %s' % (len(wanted), len(rf), outdir))
    if decisions:
        dec = {}
        for line in open(decisions):
            line = line.split('#')[0].strip()
            if line:
                parts = line.split()
                dec[int(parts[0], 16)] = (parts[1], 1 if 'stretch' in parts[2:] else 0)
        inc = open(os.path.join(outdir, 'table.inc'), 'w', newline='\n')
        un = open(os.path.join(outdir, 'unmatched.txt'), 'w', newline='\n')
        n = 0
        for i, key, users, names in wanted:
            pick, fit = dec.get(users[0], (None, 0))
            what = ', '.join(names)
            if pick and pick != '-':
                inc.write('{"%s", "%s", "%s", %d},\n' % (key, pick, what, fit))
                n += 1
            else:
                un.write('%03X %s: %s\n' % (users[0], what, 'no remake counterpart' if pick == '-' else 'undecided'))
        print('%d rows decided, %d unmatched' % (n, len(wanted) - n))


if __name__ == '__main__':
    main()
