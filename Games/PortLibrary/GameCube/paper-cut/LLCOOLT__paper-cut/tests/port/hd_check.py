#!/usr/bin/env python3
"""HD textures' checks (docs/HD_TEXTURES.md), with tests/port/hd_tool (build it: ninja -C BUILD hd_tool). Standard
library only; reads the tester's own disc, writes into a scratch folder (nothing from the disc is kept or committed).

  hd_check.py --tool BUILD/hd_tool --iso DISC.iso [--out DIR] [--weights port/assets/hd/realesr-animevideov3.pcsr]
              [--dumps RUN/plat_texdump_gor_01/us/cache/texture_dumps] [--ncnn DIR_OF_realesrgan-ncnn-vulkan]

1. keys: hd_tool's names for the disc's textures checked against this file's own XXH64 of the TPL images'
   base levels (a sample), so the offline keys are Aurora's texture-pack keys.
2. dumps (--dumps): the names the game dumped (TTYD_DUMP_TEXTURES) on a map: each one of a disc texture's size
   and format must be among the disc's keys (the rest are textures made at run time).
3. build: a classic 4x set of Mario's and Rogueport's textures (and, with --weights, an HD 4x set through the
   GPU): every file named by a disc key, the right size, decodable (BC7 mode 6 or PNG), and close to its source
   once shrunk back (the per-texture quality check, recomputed here).
4. parity (--ncnn, --weights): the WGSL network against the ncnn reference exe (realesr-animevideov3, local
   comparison only, never shipped) on a few textures: PSNR and the largest difference.
"""
import argparse
import math
import os
import random
import struct
import subprocess
import sys
import tempfile
import zlib

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "tools", "port"))
import gcdisc  # noqa: E402
import tpl2png  # noqa: E402

M64 = (1 << 64) - 1
P1, P2, P3, P4, P5 = (0x9E3779B185EBCA87, 0xC2B2AE3D27D4EB4F, 0x165667B19E3779F9, 0x85EBCA77C2B2AE63,
                      0x27D4EB2F165667C5)


def rotl(x, r):
    return ((x << r) | (x >> (64 - r))) & M64


def xxh64(data, seed=0):
    """XXH64, written from the xxHash specification (independent of the C library the tool uses)"""
    n = len(data)
    i = 0
    if n >= 32:
        v = [(seed + P1 + P2) & M64, (seed + P2) & M64, seed & M64, (seed - P1) & M64]
        while i + 32 <= n:
            for k in range(4):
                lane = struct.unpack_from("<Q", data, i + 8 * k)[0]
                v[k] = (rotl((v[k] + lane * P2) & M64, 31) * P1) & M64
            i += 32
        h = (rotl(v[0], 1) + rotl(v[1], 7) + rotl(v[2], 12) + rotl(v[3], 18)) & M64
        for k in range(4):
            h ^= (rotl((v[k] * P2) & M64, 31) * P1) & M64
            h = (h * P1 + P4) & M64
    else:
        h = (seed + P5) & M64
    h = (h + n) & M64
    while i + 8 <= n:
        k1 = (rotl((struct.unpack_from("<Q", data, i)[0] * P2) & M64, 31) * P1) & M64
        h = (rotl(h ^ k1, 27) * P1 + P4) & M64
        i += 8
    if i + 4 <= n:
        h = (rotl(h ^ ((struct.unpack_from("<I", data, i)[0] * P1) & M64), 23) * P2 + P3) & M64
        i += 4
    while i < n:
        h = (rotl(h ^ ((data[i] * P5) & M64), 11) * P1) & M64
        i += 1
    h ^= h >> 33
    h = (h * P2) & M64
    h ^= h >> 29
    h = (h * P3) & M64
    h ^= h >> 32
    return h


def tpl_images(data):
    if len(data) < 12 or struct.unpack_from(">I", data, 0)[0] != 0x0020AF30:
        return []
    count, table = struct.unpack_from(">II", data, 4)
    out = []
    for n in range(min(count, 4096)):
        img_off, _ = struct.unpack_from(">II", data, table + 8 * n)
        h, w, fmt, off = struct.unpack_from(">HHII", data, img_off)
        if fmt not in tpl2png.BLOCKS or not w or not h:
            continue
        bw, bh, bpp = tpl2png.BLOCKS[fmt]
        size = ((w + bw - 1) // bw) * ((h + bh - 1) // bh) * bw * bh * bpp // 8
        if off + size <= len(data):
            out.append((w, h, fmt, off, size))
    return out


def name_of(w, h, fmt, digest):
    return "tex1_%dx%d_%016x_%d" % (w, h, digest, fmt)


def disc_tpls(iso):
    disc = gcdisc.Disc(iso)
    f = open(iso, "rb")
    for path, (off, size) in sorted(disc.files.items()):
        f.seek(off)
        head = f.read(4)
        if len(head) == 4 and struct.unpack(">I", head)[0] == 0x0020AF30:
            f.seek(off)
            yield path, f.read(size)


# ---- reading what the tool wrote
def decode_png(b):
    assert b[:8] == b"\x89PNG\r\n\x1a\n"
    o, w, h, z = 8, 0, 0, b""
    while o < len(b):
        n = struct.unpack_from(">I", b, o)[0]
        t = b[o + 4:o + 8]
        if t == b"IHDR":
            w, h = struct.unpack_from(">II", b, o + 8)
            assert b[o + 16] == 8 and b[o + 17] == 6, "RGBA8 PNG"
        elif t == b"IDAT":
            z += b[o + 8:o + 8 + n]
        o += 12 + n
    raw = zlib.decompress(z)
    stride = w * 4
    px = bytearray(w * h * 4)
    for y in range(h):
        f = raw[y * (stride + 1)]
        line = raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)]
        for i in range(stride):
            a = px[y * stride + i - 4] if i >= 4 else 0
            up = px[(y - 1) * stride + i] if y else 0
            c = px[(y - 1) * stride + i - 4] if y and i >= 4 else 0
            v = line[i]
            if f == 1:
                v += a
            elif f == 2:
                v += up
            elif f == 3:
                v += (a + up) // 2
            elif f == 4:
                p = a + up - c
                pa, pb, pc = abs(p - a), abs(p - up), abs(p - c)
                v += a if pa <= pb and pa <= pc else up if pb <= pc else c
            px[y * stride + i] = v & 255
    return w, h, px


W6 = [0, 4, 9, 13, 17, 21, 26, 30, 34, 38, 43, 47, 51, 55, 60, 64]


def decode_bc7_dds(b):
    assert b[:4] == b"DDS " and b[84:88] == b"DX10" and struct.unpack_from("<I", b, 128)[0] == 98
    h, w = struct.unpack_from("<II", b, 12)
    px = bytearray(w * h * 4)
    o = 148
    for by in range((h + 3) // 4):
        for bx in range((w + 3) // 4):
            bits = int.from_bytes(b[o:o + 16], "little")
            o += 16
            assert bits & 0x7F == 0x40, "BC7 mode 6"
            pos = 7

            def get(n):
                nonlocal pos
                v = (bits >> pos) & ((1 << n) - 1)
                pos += n
                return v
            e = [[0] * 4, [0] * 4]
            for c in range(4):
                e[0][c] = get(7) << 1
                e[1][c] = get(7) << 1
            p0, p1 = get(1), get(1)
            for c in range(4):
                e[0][c] |= p0
                e[1][c] |= p1
            for t in range(16):
                wgt = W6[get(3 if t == 0 else 4)]
                x, y = bx * 4 + t % 4, by * 4 + t // 4
                if x < w and y < h:
                    for c in range(4):
                        px[(y * w + x) * 4 + c] = ((64 - wgt) * e[0][c] + wgt * e[1][c] + 32) >> 6
    return w, h, px


def shrink_psnr(src, w, h, up, uw, uh):
    """the result box-shrunk to the source's size: PSNR of premultiplied RGB (the per-texture quality check)"""
    f = uw // w
    mse = 0.0
    for y in range(h):
        for x in range(w):
            acc = [0.0, 0.0, 0.0]
            for yy in range(f):
                row = ((y * f + yy) * uw + x * f) * 4
                for xx in range(f):
                    p = row + xx * 4
                    a = up[p + 3] / 255.0
                    for c in range(3):
                        acc[c] += up[p + c] * a
            s = src[y * w + x]
            sa = s[3] / 255.0
            for c in range(3):
                d = s[c] * sa - acc[c] / (f * f)
                mse += d * d
    mse /= w * h * 3
    return 99.0 if mse == 0 else 10 * math.log10(255 * 255 / mse)


def check_keys(tool, iso, out):
    keys_txt = os.path.join(out, "keys.txt")
    r = subprocess.run([tool, "keys", iso, keys_txt], capture_output=True, text=True)
    print(r.stdout.strip())
    if r.returncode != 0:
        sys.exit("hd_tool keys failed: " + r.stderr)
    keys = {}
    for line in open(keys_txt):
        name, path, ws, wt, kind = line.rstrip("\n").split(" ", 4)
        keys[name] = (path, kind)
    mine = {}
    random.seed(7)
    tpls = list(disc_tpls(iso))
    for path, data in random.sample(tpls, min(60, len(tpls))):
        for (w, h, fmt, off, size) in tpl_images(data):
            mine[name_of(w, h, fmt, xxh64(data[off:off + size]))] = path
    missing = [n for n in mine if n not in keys]
    print("keys: %d from the tool, %d recomputed here from %d sample TPLs, %d missing" %
          (len(keys), len(mine), min(60, len(tpls)), len(missing)))
    if missing:
        sys.exit("keys differ, e.g. " + ", ".join(missing[:5]))
    return keys


def check_dumps(keys, dumps):
    sizes = {(n.split("_")[1], n.rsplit("_", 1)[1]) for n in keys}
    names = [os.path.splitext(f)[0] for f in os.listdir(dumps) if f.startswith("tex1_")]
    hit = [n for n in names if n in keys]
    disc_shaped = [n for n in names if (n.split("_")[1], n.rsplit("_", 1)[1]) in sizes and "_m_" not in n]
    print("dumps: %d dumped, %d are disc keys; %d more of a disc texture's size and format are not (made at run "
          "time, or a key mismatch)" % (len(names), len(hit), len(disc_shaped) - len(hit)))
    if not hit:
        sys.exit("no dumped texture matches the disc's keys: the offline keys aren't the game's")


def check_build(tool, iso, out, keys, mode, weights):
    dest = os.path.join(out, "set-" + mode)
    cmd = [tool, "build", iso, dest, mode, "4", "--only", "a/a_mario,m/gor_01/", "--limit", "40"]
    if weights:
        cmd += ["--weights", weights]
    r = subprocess.run(cmd, capture_output=True, text=True)
    print(r.stdout.strip())
    if r.returncode != 0:
        sys.exit("hd_tool build failed: " + r.stderr + r.stdout)
    sources = {}
    for path, data in disc_tpls(iso):
        if path.startswith("a/a_mario") or path.startswith("m/gor_01/"):
            for (w, h, fmt, off, size) in tpl_images(data):
                sources[name_of(w, h, fmt, xxh64(data[off:off + size]))] = (w, h, fmt, data, off)
    worst = []
    files = [f for f in os.listdir(dest) if f.startswith("tex1_")]
    for f in sorted(files)[:16]:
        name, ext = os.path.splitext(f)
        if name not in keys:
            sys.exit(f"{f}: not a disc key")
        b = open(os.path.join(dest, f), "rb").read()
        uw, uh, up = decode_bc7_dds(b) if ext == ".dds" else decode_png(b)
        w, h, fmt, data, off = sources[name]
        if (uw, uh) not in ((w * 4, h * 4), (w * 2, h * 2)):
            sys.exit(f"{f}: {uw}x{uh} isn't 2x or 4x of {w}x{h}")
        src = tpl2png.decode(data, w, h, fmt, off)
        psnr = shrink_psnr(src, w, h, up, uw, uh)
        worst.append((psnr, f))
        if psnr < 24:
            sys.exit(f"{f}: shrunk back it is {psnr:.1f} dB from its source")
    worst.sort()
    print("build %s: %d files, the first %d checked, worst %.1f dB (%s)" % (mode, len(files), len(worst),
                                                                       worst[0][0], worst[0][1]) if worst else
          "build %s: no files" % mode)
    rejected = [l for l in open(os.path.join(dest, "manifest.txt")) if " fallback " in l]
    print("build %s: %d results failed their check and fell back to the classic scaler" % (mode, len(rejected)))
    return dest


def check_parity(tool, iso, out, weights, ncnn):
    work = os.path.join(out, "parity")
    os.makedirs(work, exist_ok=True)
    picks = []
    for path, data in disc_tpls(iso):
        if path.startswith("a/a_mario") or path.startswith("m/gor_01/"):
            for (w, h, fmt, off, size) in tpl_images(data):
                if fmt == 14 and 48 <= max(w, h) <= 200 and len(picks) < 4:
                    picks.append((path, w, h, fmt, data, off))
    inputs = []
    for i, (path, w, h, fmt, data, off) in enumerate(picks):
        px = tpl2png.decode(data, w, h, fmt, off)
        p = os.path.join(work, "t%d.png" % i)
        tpl2png.write_png(p, w, h, [(r, g, b, 255) for (r, g, b, a) in px])
        inputs.append(p)
    r = subprocess.run([tool, "parity", weights, work] + inputs, capture_output=True, text=True)
    print(r.stdout.strip())
    if r.returncode != 0:
        sys.exit("hd_tool parity failed: " + r.stderr + r.stdout)
    exe = os.path.join(ncnn, "realesrgan-ncnn-vulkan.exe" if os.name == "nt" else "realesrgan-ncnn-vulkan")
    for p in inputs:
        ref = p[:-4] + "_ncnn.png"
        subprocess.run([exe, "-i", p, "-o", ref, "-n", "realesr-animevideov3", "-s", "4", "-m",
                        os.path.join(ncnn, "models")], check=True, capture_output=True)
        a = decode_png(open(p[:-4] + "_gpu.png", "rb").read())
        b = decode_ncnn(ref)
        if b is None:
            print(os.path.basename(p), "ncnn's PNG isn't RGBA8: compare by eye")
            continue
        for border in (0, 32):
            mse, mx, n = 0.0, 0, 0
            for y in range(border, a[1] - border):
                for x in range(border, a[0] - border):
                    for c in range(3):
                        d = abs(a[2][(y * a[0] + x) * 4 + c] - b[2][(y * b[0] + x) * 4 + c])
                        mse += d * d
                        mx = max(mx, d)
                        n += 1
            psnr = 99.0 if mse == 0 else 10 * math.log10(255 * 255 / (mse / n))
            print("%s %dx%d vs ncnn%s: PSNR %.2f dB, max %d" % (os.path.basename(p), a[0] // 4, a[1] // 4,
                                                               " (inside %d px)" % border if border else "", psnr, mx))


def decode_ncnn(path):
    b = open(path, "rb").read()
    o = 8
    while o < len(b):
        n = struct.unpack_from(">I", b, o)[0]
        if b[o + 4:o + 8] == b"IHDR":
            if b[o + 16] != 8 or b[o + 17] not in (2, 6):
                return None
            if b[o + 17] == 2:  # RGB: widen to RGBA for decode_png
                return decode_rgb_png(b)
            return decode_png(b)
        o += 12 + n
    return None


def decode_rgb_png(b):
    o, w, h, z = 8, 0, 0, b""
    while o < len(b):
        n = struct.unpack_from(">I", b, o)[0]
        t = b[o + 4:o + 8]
        if t == b"IHDR":
            w, h = struct.unpack_from(">II", b, o + 8)
        elif t == b"IDAT":
            z += b[o + 8:o + 8 + n]
        o += 12 + n
    raw = zlib.decompress(z)
    stride = w * 3
    rows = []
    prev = bytearray(stride)
    for y in range(h):
        f = raw[y * (stride + 1)]
        line = bytearray(raw[y * (stride + 1) + 1:(y + 1) * (stride + 1)])
        for i in range(stride):
            a = line[i - 3] if i >= 3 else 0
            up = prev[i]
            c = prev[i - 3] if i >= 3 else 0
            if f == 1:
                line[i] = (line[i] + a) & 255
            elif f == 2:
                line[i] = (line[i] + up) & 255
            elif f == 3:
                line[i] = (line[i] + (a + up) // 2) & 255
            elif f == 4:
                p = a + up - c
                pa, pb, pc = abs(p - a), abs(p - up), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else up if pb <= pc else c)) & 255
        rows.append(line)
        prev = line
    px = bytearray(w * h * 4)
    for y in range(h):
        for x in range(w):
            px[(y * w + x) * 4:(y * w + x) * 4 + 3] = rows[y][x * 3:x * 3 + 3]
            px[(y * w + x) * 4 + 3] = 255
    return w, h, px


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--tool", required=True)
    ap.add_argument("--iso", required=True)
    ap.add_argument("--out")
    ap.add_argument("--weights")
    ap.add_argument("--dumps")
    ap.add_argument("--ncnn")
    a = ap.parse_args()
    out = a.out or tempfile.mkdtemp(prefix="hd_check_")
    os.makedirs(out, exist_ok=True)
    keys = check_keys(a.tool, a.iso, out)
    if a.dumps:
        check_dumps(keys, a.dumps)
    check_build(a.tool, a.iso, out, keys, "classic", None)
    if a.weights:
        check_build(a.tool, a.iso, out, keys, "hd", a.weights)
        if a.ncnn:
            check_parity(a.tool, a.iso, out, a.weights, a.ncnn)
    print("hd_check: passed (scratch in %s: made from your disc, delete it when done)" % out)


if __name__ == "__main__":
    main()
