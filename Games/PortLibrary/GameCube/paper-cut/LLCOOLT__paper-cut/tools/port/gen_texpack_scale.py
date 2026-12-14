#!/usr/bin/env python3
"""A texture pack at a real HD pack's scale, made at test time (nothing it makes is committed): every picture in the
given runs' texture dumps (TTYD_DUMP_TEXTURES: the tester's own disc, decoded by the game) scaled up with its own
pixels, plus filler pictures under made-up hashes until the pack has COUNT files, their sizes drawn from the real
ones', as a big Dolphin pack's thousands of textures for rooms not visited. For GitHub #109 (a 6,307-texture PNG
pack): rows walk rooms with it under a squeezed Texture pack memory budget and Aurora's $AURORA_REPLACEMENT_VERIFY
checks every replaced texture is drawn from its own file.

usage: gen_texpack_scale.py DEST COUNT SCALE DUMPDIR...
  DEST     the folder made (a user folder's textures/<name>); made once in the first DUMPDIR's run folder
           (scalepack_COUNT_SCALE) and copied from there for the next row of the run
  COUNT    the files wanted in all (dumped pictures first, then filler)
  SCALE    1, 2 or 4: nearest-neighbour, so each texel's colour and alpha stay; a side stays at 2048 at most
  DUMPDIR  runs' cache/texture_dumps (RGBA8 DDS files named tex1_WxH[_m]_..., Aurora's write_rgba8_dds)
"""
import os
import random
import shutil
import struct
import sys
import time
import zlib


def read_dds_rgba(path):
    b = open(path, "rb").read()
    if b[:4] != b"DDS ":
        return None
    h, w = struct.unpack_from("<II", b, 12)
    fourcc, bits = struct.unpack_from("<II", b, 84)
    if fourcc != 0 or bits != 32:
        return None
    px = b[128:128 + w * h * 4]
    return (w, h, px) if len(px) == w * h * 4 else None


def scale_up(w, h, px, s):
    while s > 1 and max(w, h) * s > 2048:
        s //= 2
    if s <= 1:
        return w, h, px
    out = bytearray()
    for y in range(h):
        row = px[y * w * 4:(y + 1) * w * 4]
        wide = b"".join(row[x * 4:x * 4 + 4] * s for x in range(w))
        out += wide * s
    return w * s, h * s, bytes(out)


def chunk(k, d):
    return struct.pack(">I", len(d)) + k + d + struct.pack(">I", zlib.crc32(k + d) & 0xFFFFFFFF)


def write_png(path, w, h, px):
    raw = b"".join(b"\0" + px[y * w * 4:(y + 1) * w * 4] for y in range(h))
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0))
                           + chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b""))


def main():
    final, count, scale, dumps = sys.argv[1], int(sys.argv[2]), int(sys.argv[3]), sys.argv[4:]
    cache = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(dumps[0]))), f"scalepack_{count}_{scale}")
    lock = cache + ".lock"  # (two rows of a run at once: one makes it, the other waits)
    while True:
        try:
            os.close(os.open(lock, os.O_CREAT | os.O_EXCL))
            break
        except FileExistsError:
            time.sleep(2)
    try:
        if not os.path.isfile(os.path.join(cache, ".done")):
            shutil.rmtree(cache, ignore_errors=True)
            make(cache, count, scale, dumps)
            open(os.path.join(cache, ".done"), "w").write("")
    finally:
        os.remove(lock)
    shutil.copytree(cache, final, dirs_exist_ok=True, ignore=shutil.ignore_patterns(".done"))


def make(dest, count, scale, dumps):
    os.makedirs(dest, exist_ok=True)
    seen, sizes = set(), []
    real = 0
    for d in dumps:
        for dp, _, fs in os.walk(d):
            for f in sorted(fs):
                if not (f.startswith("tex1_") and f.endswith(".dds")) or f in seen:
                    continue
                seen.add(f)
                got = read_dds_rgba(os.path.join(dp, f))
                if got is None:
                    continue
                w, h, px = scale_up(*got, scale)
                write_png(os.path.join(dest, f[:-4] + ".png"), w, h, px)
                sizes.append((got[0], got[1], f.split("_")[-1][:-4]))
                real += 1
    if not sizes:
        sys.exit(f"no RGBA8 dumps in {dumps}")
    rng = random.Random(109)
    filler = 0
    while real + filler < count:
        w, h, fmt = rng.choice(sizes)
        name = f"tex1_{w}x{h}_{rng.getrandbits(64):016x}_{fmt}.png"
        W, H = min(w * scale, 2048), min(h * scale, 2048)
        tone = bytes((rng.randrange(256), rng.randrange(256), rng.randrange(256), 255))
        write_png(os.path.join(dest, name), W, H, tone * (W * H))
        filler += 1
    print(f"{real + filler} textures x{scale}: {real} from the dumps, {filler} filler")


if __name__ == "__main__":
    main()
