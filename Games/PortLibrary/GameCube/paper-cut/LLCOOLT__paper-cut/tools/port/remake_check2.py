#!/usr/bin/env python3
"""Remake look, check 2: compare our remake-look render of a room against a reference frame of the remake.

Coarse scores only (video compression and dynamic resolution blur fine detail): numpy + Pillow, nothing else.

  remake_check2.py pair REF OURS --out SHEET.png [--mask x0,y0,x1,y1;...] [--json OUT.json] [--label TEXT]
  remake_check2.py batch PAIRS.json --outdir DIR      (PAIRS.json: [{"room", "ref", "ours", "mask"?, "emu_mask"?,
                   "ours_mask"?, "label"?}])
                   [--emu EMUDIR] [--emu-only]

--emu prefers emulator reference frames over the video frames: when EMUDIR/<room>/final.png exists, it is the
reference for that room, with the mask from EMUDIR/<room>/meta.json ("mask", same 640x360 format; the video row's
mask is for the video frame and is dropped; a pair's "emu_mask" is added to it). Emulator frames are captured at the room's default entrance, as ours
are, so fine scores mean more there. Each result records "ref_kind" ("emu" or "video"); --emu-only skips rooms
without an emulator frame.

A mask entry "img:PATH" is a mask image (white = left out), any size, stretched to the frame ("ours_mask" is in
our frame and moves with the alignment).

Both pictures are cut to 16:9 and scaled to 640x360. Masked rectangles (in that 640x360 frame: characters, HUD,
dialogue, particles) are left out of every score. Our output is then aligned to the reference by a search over scale and
shift (normalised cross-correlation of the edge images, a coarse similarity transform), and scored on the overlap:
  - global and per-region (4x3 grid) mean CIE L*a*b*, and the region dE76
  - the top band (sky / far fog) mean Lab
  - darkness: L* 5th and 50th percentiles (how deep the shadows go, how bright the middle is)
  - bloom: the halo around the brightest sources, the radius where the glow's excess falls to half
  - shadow direction: the mean direction from dark blobs to their lit neighbours (gradient of a blurred L*)
  - coarse SSIM on L* blurred to 160x90
and writes a sheet: reference | ours (aligned) | dE heat map, with the scores underneath.
"""
import argparse
import json
import math
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFilter, ImageFont

W, H = 640, 360
MIN_NCC = 0.2


# ------------------------------------------------------------------------------------------------ colour ---
def srgb_to_lab(rgb):
    c = rgb.astype(np.float64) / 255.0
    c = np.where(c <= 0.04045, c / 12.92, ((c + 0.055) / 1.055) ** 2.4)
    m = np.array([[0.4124564, 0.3575761, 0.1804375], [0.2126729, 0.7151522, 0.0721750],
                  [0.0193339, 0.1191920, 0.9503041]])
    xyz = c @ m.T
    xyz /= np.array([0.95047, 1.0, 1.08883])
    f = np.where(xyz > 0.008856, np.cbrt(xyz), 7.787 * xyz + 16.0 / 116.0)
    L = 116.0 * f[..., 1] - 16.0
    a = 500.0 * (f[..., 0] - f[..., 1])
    b = 200.0 * (f[..., 1] - f[..., 2])
    return np.stack([L, a, b], -1)


def load(path):
    im = Image.open(path).convert("RGB")
    w, h = im.size
    tw, th = w, int(round(w * 9 / 16))
    if th > h:
        th, tw = h, int(round(h * 16 / 9))
    x0, y0 = (w - tw) // 2, (h - th) // 2
    return im.crop((x0, y0, x0 + tw, y0 + th)).resize((W, H), Image.LANCZOS)


def blur(a, r):
    if a.ndim == 3:
        return np.stack([blur(a[..., i], r) for i in range(a.shape[-1])], -1)
    a = a.astype(np.float64)
    n = max(1, int(math.ceil(r * 3)))
    k = np.exp(-0.5 * (np.arange(-n, n + 1) / max(r, 1e-3)) ** 2)
    k /= k.sum()
    for ax in (0, 1):
        p = np.pad(a, [(n, n) if i == ax else (0, 0) for i in range(2)], mode="edge")
        L = a.shape[ax]
        acc = np.zeros_like(a)
        for i, w in enumerate(k):
            acc += w * (p[i:i + L] if ax == 0 else p[:, i:i + L])
        a = acc
    return a


def parse_mask(s):
    m = np.ones((H, W), bool)
    for part in (s or "").split(";"):
        part = part.strip()
        if part.startswith("img:"):  # a mask image (white = out of the score), any size, stretched to the frame
            im = Image.open(part[4:]).convert("L").resize((W, H), Image.BILINEAR)
            m &= np.asarray(im) < 128
            continue
        if part:
            x0, y0, x1, y1 = [int(float(v)) for v in part.split(",")]
            m[max(0, y0):min(H, y1), max(0, x0):min(W, x1)] = False
    return m


# --------------------------------------------------------------------------------------------- alignment ---
def edges(L):
    g = blur(L, 1.5)
    gx = np.zeros_like(g)
    gy = np.zeros_like(g)
    gx[:, 1:-1] = g[:, 2:] - g[:, :-2]
    gy[1:-1] = g[2:] - g[:-2]
    return np.hypot(gx, gy)


def ncc_shift(a, b, ma, mb):
    """best integer shift of b onto a (both HxW, masks), by FFT cross-correlation of zero-mean masked images"""
    a = np.where(ma, a - a[ma].mean(), 0)
    b = np.where(mb, b - b[mb].mean(), 0)
    sh = (a.shape[0] * 2, a.shape[1] * 2)
    fa = np.fft.rfft2(a, sh)
    fb = np.fft.rfft2(b, sh)
    cc = np.fft.irfft2(fa * np.conj(fb), sh)
    # normalise by the overlap energy (coarsely: by the overlap area)
    ov = np.fft.irfft2(np.fft.rfft2(ma.astype(float), sh) * np.conj(np.fft.rfft2(mb.astype(float), sh)), sh)
    ov = np.maximum(ov, 1)
    score = cc / np.sqrt(ov) * (ov > 0.45 * a.size)
    i = np.unravel_index(np.argmax(score), score.shape)
    dy, dx = i
    if dy > sh[0] // 2:
        dy -= sh[0]
    if dx > sh[1] // 2:
        dx -= sh[1]
    na = np.sqrt((a ** 2).sum()) + 1e-9
    nb = np.sqrt((b ** 2).sum()) + 1e-9
    return dx, dy, float(cc[i] / (na * nb))


def warp(img, s, dx, dy):
    """scale about the centre by s, then shift by (dx, dy), in the WxH frame; returns the image and its valid mask"""
    a = 1.0 / s
    cx, cy = W / 2, H / 2
    # inverse affine for PIL: out(x,y) <- in(a*(x-dx-cx)+cx, a*(y-dy-cy)+cy)
    coeffs = (a, 0, cx - a * (dx + cx), 0, a, cy - a * (dy + cy))
    out = img.transform((W, H), Image.AFFINE, coeffs, Image.BILINEAR)
    m = Image.new("L", img.size, 255).transform((W, H), Image.AFFINE, coeffs, Image.NEAREST)
    return out, np.asarray(m) > 0


def align(ref, ours, mref, mours):
    Lr = srgb_to_lab(np.asarray(ref))[..., 0]
    Lo = srgb_to_lab(np.asarray(ours))[..., 0]
    er = edges(Lr)[::2, ::2]
    mr = mref[::2, ::2]
    best = (-1, 1.0, 0, 0)
    for s in np.arange(0.70, 1.46, 0.05):
        wo, vm = warp(Image.fromarray(Lo.astype(np.float32), "F"), s, 0, 0)
        wm, _ = warp(Image.fromarray((mours * 255).astype(np.uint8)), s, 0, 0)
        eo = edges(np.asarray(wo))[::2, ::2]
        mo = (vm & (np.asarray(wm) > 127))[::2, ::2]
        dx, dy, sc = ncc_shift(er, eo, mr, mo)
        if sc > best[0]:
            best = (sc, s, dx * 2, dy * 2)
    return best


# ---------------------------------------------------------------------------------------------- metrics ---
def ssim(x, y, m):
    x = x[m]
    y = y[m]
    c1, c2 = (0.01 * 100) ** 2, (0.03 * 100) ** 2
    mx, my = x.mean(), y.mean()
    vx, vy = x.var(), y.var()
    cxy = ((x - mx) * (y - my)).mean()
    return float(((2 * mx * my + c1) * (2 * cxy + c2)) / ((mx ** 2 + my ** 2 + c1) * (vx + vy + c2)))


def local_ssim(x, y, m, r=4):
    """mean of a windowed SSIM over the valid area (windows by Gaussian blur)"""
    c1, c2 = 1.0, 9.0
    mx, my = blur(x, r), blur(y, r)
    vx = blur(x * x, r) - mx * mx
    vy = blur(y * y, r) - my * my
    cxy = blur(x * y, r) - mx * my
    s = ((2 * mx * my + c1) * (2 * cxy + c2)) / ((mx * mx + my * my + c1) * (vx + vy + c2))
    return float(s[m].mean())


def bloom_radius(L, m):
    """radius (px in 640x360) where the glow around the brightest sources falls to half its excess; None if no source"""
    Lm = np.where(m, L, 0)
    thr = np.percentile(L[m], 99.7)
    if thr < 75:
        return None, float(thr)
    src = (Lm >= thr) & m
    if src.sum() < 6:
        return None, float(thr)
    bg = np.percentile(L[m], 50)
    prof = []
    srcf = src.astype(np.float32)
    prev = srcf
    for r in (2, 4, 6, 9, 13, 18, 25, 34):
        d = blur(srcf, r) > 0.02
        ring = d & ~(prev > 0.5) & m & ~src
        prev = d.astype(np.float32)
        prof.append((r, float(L[ring].mean()) if ring.any() else bg))
    peak = float(L[src].mean())
    half = bg + (peak - bg) * 0.5
    rad = prof[-1][0]
    for (r0, v0), (r1, v1) in zip([(0, peak)] + prof[:-1], prof):
        if v1 <= half:
            rad = r0 + (r1 - r0) * ((v0 - half) / max(1e-6, v0 - v1))
            break
    return float(rad), float(thr)


def shadow_dir(L, m):
    """mean light direction in screen space: from dark to lit across the strongest mid-scale edges (degrees, 0 = right,
    90 = down), and how consistent that is (0..1)"""
    g = blur(L, 3)
    gx = np.zeros_like(g)
    gy = np.zeros_like(g)
    gx[:, 1:-1] = g[:, 2:] - g[:, :-2]
    gy[1:-1] = g[2:] - g[:-2]
    mag = np.hypot(gx, gy) * m
    t = np.percentile(mag[m], 90)
    sel = mag >= t
    vx, vy = gx[sel].sum(), gy[sel].sum()
    cons = math.hypot(vx, vy) / (mag[sel].sum() + 1e-9)
    return math.degrees(math.atan2(vy, vx)), cons


def scores(ref, ours_al, valid):
    Lr = srgb_to_lab(np.asarray(ref))
    Lo = srgb_to_lab(np.asarray(ours_al))
    out = {}
    out["mean_ref"] = [round(float(v), 1) for v in Lr[valid].mean(0)]
    out["mean_ours"] = [round(float(v), 1) for v in Lo[valid].mean(0)]
    out["dL"] = round(out["mean_ours"][0] - out["mean_ref"][0], 1)
    out["da"] = round(out["mean_ours"][1] - out["mean_ref"][1], 1)
    out["db"] = round(out["mean_ours"][2] - out["mean_ref"][2], 1)
    regs = []
    for j in range(3):
        for i in range(4):
            sl = (slice(j * H // 3, (j + 1) * H // 3), slice(i * W // 4, (i + 1) * W // 4))
            mm = valid[sl]
            if mm.sum() < 200:
                regs.append(None)
                continue
            a, b = Lr[sl][mm].mean(0), Lo[sl][mm].mean(0)
            regs.append([round(float(b[0] - a[0]), 1), round(float(np.linalg.norm(b - a)), 1)])
    out["regions_dL_dE"] = regs
    top = valid.copy()
    top[int(H * 0.22):] = False
    if top.sum() > 500:
        out["top_ref"] = [round(float(v), 1) for v in Lr[top].mean(0)]
        out["top_ours"] = [round(float(v), 1) for v in Lo[top].mean(0)]
    for k, L in (("ref", Lr[..., 0]), ("ours", Lo[..., 0])):
        out["p5_" + k] = round(float(np.percentile(L[valid], 5)), 1)
        out["p50_" + k] = round(float(np.percentile(L[valid], 50)), 1)
        out["p95_" + k] = round(float(np.percentile(L[valid], 95)), 1)
        out["chroma_" + k] = round(float(np.hypot(*np.moveaxis(srgb_to_lab(np.asarray(ref if k == "ref" else ours_al))[..., 1:][valid], -1, 0)).mean()), 1)
        br, thr = bloom_radius(L, valid)
        out["bloom_" + k] = None if br is None else round(br, 1)
        d, c = shadow_dir(L, valid)
        out["light_dir_" + k] = [round(float(d)), round(float(c), 2)]
    sm = valid & np.isfinite(Lr[..., 0])
    out["ssim_coarse"] = round(local_ssim(blur(Lr[..., 0], 2)[::4, ::4], blur(Lo[..., 0], 2)[::4, ::4], sm[::4, ::4], 2), 3)
    dE = np.linalg.norm(blur(Lo, 3) - blur(Lr, 3), axis=-1)
    out["dE_mean"] = round(float(dE[valid].mean()), 1)
    return out, dE


def heat(dE, valid):
    v = np.clip(dE / 40.0, 0, 1)
    # dark blue -> cyan -> yellow -> red
    stops = np.array([[10, 10, 40], [0, 160, 200], [250, 220, 40], [220, 30, 30]], float)
    x = v * 3
    i = np.clip(x.astype(int), 0, 2)
    f = (x - i)[..., None]
    rgb = stops[i] * (1 - f) + stops[i + 1] * f
    rgb[~valid] = (60, 60, 60)
    return Image.fromarray(rgb.astype(np.uint8))


def sheet(ref, ours_al, hm, sc, label, out, ref_title="remake (reference frame)"):
    pad = 8
    tw = W * 3 + pad * 4
    th = H + pad * 2 + 120
    im = Image.new("RGB", (tw, th), (24, 24, 28))
    for k, p in enumerate((ref, ours_al, hm)):
        im.paste(p, (pad + k * (W + pad), pad))
    d = ImageDraw.Draw(im)
    try:
        font = ImageFont.truetype("arial.ttf", 15)
        fbig = ImageFont.truetype("arialbd.ttf", 17)
    except OSError:
        font = fbig = ImageFont.load_default()
    for k, t in enumerate((ref_title, "Paper Cut remake look (aligned)", "dE76 heat map (0..40)")):
        d.text((pad + k * (W + pad) + 6, pad + 4), t, fill=(255, 255, 255), font=font, stroke_width=2, stroke_fill=(0, 0, 0))
    y = H + pad * 2 + 4
    d.text((pad, y), label, fill=(255, 230, 120), font=fbig)
    lines = [
        "mean Lab ref %s  ours %s   dL %+.1f  da %+.1f  db %+.1f   dE %.1f   coarse SSIM %.3f" % (
            sc["mean_ref"], sc["mean_ours"], sc["dL"], sc["da"], sc["db"], sc["dE_mean"], sc["ssim_coarse"]),
        "L* p5/p50/p95  ref %.0f/%.0f/%.0f  ours %.0f/%.0f/%.0f    chroma ref %.1f ours %.1f    top band ref %s ours %s" % (
            sc["p5_ref"], sc["p50_ref"], sc["p95_ref"], sc["p5_ours"], sc["p50_ours"], sc["p95_ours"],
            sc["chroma_ref"], sc["chroma_ours"], sc.get("top_ref"), sc.get("top_ours")),
        "bloom half-radius ref %s ours %s px    light dir (deg, consistency) ref %s ours %s    align s=%.2f dx=%d dy=%d ncc=%.2f" % (
            sc["bloom_ref"], sc["bloom_ours"], sc["light_dir_ref"], sc["light_dir_ours"], sc["align"][1],
            sc["align"][2], sc["align"][3], sc["align"][0]),
    ]
    for i, t in enumerate(lines):
        d.text((pad, y + 28 + i * 22), t, fill=(220, 220, 220), font=font)
    im.save(out)


def emu_ref(emu_dir, room):
    """The emulator reference for `room` under `emu_dir`: (path, mask), or None when there is none."""
    if not emu_dir:
        return None
    p = os.path.join(emu_dir, room, "final.png")
    if not os.path.exists(p):
        return None
    mask = ""
    meta = os.path.join(emu_dir, room, "meta.json")
    if os.path.exists(meta):
        mask = json.load(open(meta)).get("mask", "")
    return p, mask


def run_pair(ref_p, ours_p, out_p, mask="", label="", no_align=False, ours_mask="",
             ref_title="remake (reference frame)"):
    ref = load(ref_p)
    ours = load(ours_p)
    mref = parse_mask(mask)
    # the video's own black bars (top / bottom, left / right): out of every score
    g = np.asarray(ref.convert("L"), float)
    rows, cols = g.mean(1), g.mean(0)
    for idx in (range(H), range(H - 1, -1, -1)):
        for y in idx:
            if rows[y] > 6:
                break
            mref[y] = False
    for idx in (range(W), range(W - 1, -1, -1)):
        for x in idx:
            if cols[x] > 6:
                break
            mref[:, x] = False
    mours = parse_mask(ours_mask) if ours_mask else np.ones((H, W), bool)
    if no_align:
        al = (0.0, 1.0, 0, 0)
    else:
        al = align(ref, ours, mref, mours)
        if al[0] < MIN_NCC:  # no trustworthy fit (other framing): score the frames as they are
            al = (al[0], 1.0, 0, 0)
    ours_al, vm = warp(ours, al[1], al[2], al[3])
    om, _ = warp(Image.fromarray((mours * 255).astype(np.uint8)), al[1], al[2], al[3])
    valid = mref & vm & (np.asarray(om) > 127)
    sc, dE = scores(ref, ours_al, valid)
    sc["align"] = [round(float(al[0]), 3), round(float(al[1]), 2), int(al[2]), int(al[3])]
    hm = heat(dE, valid)
    if out_p:
        sheet(ref, ours_al, hm, sc, label, out_p, ref_title)
    return sc


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = p.add_subparsers(dest="cmd", required=True)
    a = sp.add_parser("pair")
    a.add_argument("ref")
    a.add_argument("ours")
    a.add_argument("--out")
    a.add_argument("--mask", default="")
    a.add_argument("--ours-mask", default="")
    a.add_argument("--label", default="")
    a.add_argument("--json")
    a.add_argument("--no-align", action="store_true")
    b = sp.add_parser("batch")
    b.add_argument("pairs")
    b.add_argument("--outdir", required=True)
    b.add_argument("--json", required=True)
    b.add_argument("--rooms")
    b.add_argument("--emu", help="prefer EMU/<room>/final.png (emulator frames) as the reference")
    b.add_argument("--emu-only", action="store_true", help="with --emu: only the rooms that have an emulator frame")
    x = p.parse_args()
    if x.cmd == "pair":
        sc = run_pair(x.ref, x.ours, x.out, x.mask, x.label, x.no_align, x.ours_mask)
        print(json.dumps(sc))
        if x.json:
            json.dump(sc, open(x.json, "w"), indent=1)
        return
    pairs = json.load(open(x.pairs))
    res = {}
    if os.path.exists(x.json):
        res = json.load(open(x.json))
    os.makedirs(x.outdir, exist_ok=True)
    only = set(x.rooms.split(",")) if x.rooms else None
    for e in pairs:
        if only and e["room"] not in only:
            continue
        out = os.path.join(x.outdir, e["room"] + ".png")
        emu = emu_ref(x.emu, e["room"])
        if emu:
            em = ";".join(x for x in (emu[1], e.get("emu_mask", "")) if x)
            sc = run_pair(emu[0], e["ours"], out, em, e.get("label", e["room"]) + "  [emulator reference]",
                          e.get("no_align", False), e.get("ours_mask", ""), "remake (emulator frame)")
            sc["ref_kind"] = "emu"
        elif x.emu_only:
            continue
        else:
            sc = run_pair(e["ref"], e["ours"], out, e.get("mask", ""), e.get("label", e["room"]),
                          e.get("no_align", False), e.get("ours_mask", ""))
            sc["ref_kind"] = "video"
        res[e["room"]] = sc
        print(e["room"], json.dumps(sc), flush=True)
        json.dump(res, open(x.json, "w"), indent=1)


if __name__ == "__main__":
    sys.exit(main())
