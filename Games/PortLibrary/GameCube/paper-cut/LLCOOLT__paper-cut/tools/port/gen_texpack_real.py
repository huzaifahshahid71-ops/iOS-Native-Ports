#!/usr/bin/env python3
"""A texture pack made at test time from this run's own texture dumps (TTYD_DUMP_TEXTURES: the tester's own disc,
decoded by the game), each picture scaled up with its own pixels, written the ways third-party packs write theirs,
so the pack code sees real alpha (cut-out foliage, black fills) and not tinted checkers (gen_test_texpack.py).
Nothing it makes is committed.

usage: gen_texpack_real.py DEST DUMPDIR [MODE] [SCALE]
  DEST     the folder made (a user folder's textures/<name>)
  DUMPDIR  a run's cache/texture_dumps (RGBA8 DDS files named tex1_WxH_..., aurora's dds_io write_rgba8_dds)
  MODE     rgba (8-bit RGBA PNG, default), la (grey + alpha PNG where the picture is grey, as optimisers write
           them), pal (palette + tRNS PNG where 256 colours do, else RGBA), mix (each picture one of the three,
           in turn), mips (rgba with _mip1.. files beside it, as Dolphin packs ship them), clear (every
           picture fully transparent: what dropped draws of broken pack pictures look like, the checks' own
           test), clearsome (every third one so), arbmips (rgba with _mip1.. files beside it that are fully
           transparent: mips Dolphin never samples for a texture the game doesn't mipmap, so a pack's may be
           anything), ddsarb (each picture an RGBA8 DDS whose own mip levels are fully transparent, likewise), mtwin (rgba,
           and beside each a fully transparent picture under the same name with Dolphin's "_m": the file for the
           texture drawn with mipmaps, which Dolphin never uses for the one drawn without)
  SCALE    1, 2 or 4 (default 4): nearest-neighbour, so every source texel's colour and alpha stay as they were
"""
import os
import struct
import sys
import zlib


def read_dds_rgba(path):
    b = open(path, "rb").read()
    if b[:4] != b"DDS ":
        return None
    h, w = struct.unpack_from("<II", b, 12)
    flags, fourcc, bits = struct.unpack_from("<III", b, 80)
    if fourcc != 0 or bits != 32:
        return None
    px = b[128:128 + w * h * 4]
    return (w, h, px) if len(px) == w * h * 4 else None


def scale_up(w, h, px, s):
    if s == 1:
        return w, h, px
    out = bytearray()
    for y in range(h):
        row = px[y * w * 4:(y + 1) * w * 4]
        wide = b"".join(row[x * 4:x * 4 + 4] * s for x in range(w))
        out += wide * s
    return w * s, h * s, bytes(out)


def half(w, h, px):
    W, H = max(w // 2, 1), max(h // 2, 1)
    out = bytearray(W * H * 4)
    for y in range(H):
        for x in range(W):
            for c in range(4):
                t = 0
                for dy in (0, 1):
                    for dx in (0, 1):
                        t += px[((min(2 * y + dy, h - 1)) * w + min(2 * x + dx, w - 1)) * 4 + c]
                out[(y * W + x) * 4 + c] = (t + 2) // 4
    return W, H, bytes(out)


def chunk(k, d):
    return struct.pack(">I", len(d)) + k + d + struct.pack(">I", zlib.crc32(k + d) & 0xFFFFFFFF)


def png(path, w, h, colour_type, rows, extra=b""):
    raw = b"".join(b"\0" + r for r in rows)
    open(path, "wb").write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, colour_type, 0, 0, 0))
                           + extra + chunk(b"IDAT", zlib.compress(raw, 6)) + chunk(b"IEND", b""))


def write_rgba(path, w, h, px):
    png(path, w, h, 6, [px[y * w * 4:(y + 1) * w * 4] for y in range(h)])


def write_la(path, w, h, px):
    if any(px[i] != px[i + 1] or px[i] != px[i + 2] for i in range(0, len(px), 4)):
        return write_rgba(path, w, h, px)
    la = bytes(v for i in range(0, len(px), 4) for v in (px[i], px[i + 3]))
    png(path, w, h, 4, [la[y * w * 2:(y + 1) * w * 2] for y in range(h)])
    return "la"


def write_pal(path, w, h, px):
    colours = {}
    idx = bytearray()
    for i in range(0, len(px), 4):
        c = px[i:i + 4]
        if c not in colours:
            if len(colours) == 256:
                return write_rgba(path, w, h, px)
            colours[c] = len(colours)
        idx.append(colours[c])
    order = sorted(colours, key=colours.get)
    plte = b"".join(c[:3] for c in order)
    trns = bytes(c[3] for c in order)
    png(path, w, h, 3, [bytes(idx[y * w:(y + 1) * w]) for y in range(h)], chunk(b"PLTE", plte) + chunk(b"tRNS", trns))
    return "pal"


def write_dds(path, w, h, levels):
    """an RGBA8 DDS (legacy header, 32-bit RGBA masks) with these levels' pixels, the top level first"""
    hdr = struct.pack("<4sIIIIIII44x", b"DDS ", 124, 0x1 | 0x2 | 0x4 | 0x1000 | 0x20000, h, w, w * 4, 0, len(levels))
    pf = struct.pack("<IIIIIIII", 32, 0x41, 0, 32, 0xFF, 0xFF00, 0xFF0000, 0xFF000000)
    caps = struct.pack("<IIIII", 0x1000 | 0x8 | 0x400000, 0, 0, 0, 0)
    open(path, "wb").write(hdr + pf + caps + b"".join(levels))


def main():
    dest, dumps = sys.argv[1], sys.argv[2]
    mode = sys.argv[3] if len(sys.argv) > 3 else "rgba"
    scale = int(sys.argv[4]) if len(sys.argv) > 4 else 4
    os.makedirs(dest, exist_ok=True)
    names = sorted(f for dp, _, fs in os.walk(dumps) for f in fs if f.startswith("tex1_") and f.endswith(".dds"))
    paths = {f: os.path.join(dp, f) for dp, _, fs in os.walk(dumps) for f in fs}
    made = {}
    for i, f in enumerate(names):
        got = read_dds_rgba(paths[f])
        if got is None:
            continue
        w, h, px = scale_up(*got, scale)
        out = os.path.join(dest, f[:-4] + ".png")
        m = mode if mode != "mix" else ("rgba", "la", "pal")[i % 3]
        if m == "clear" or (m == "clearsome" and i % 3 == 0):
            # (the checks' own test: a picture drawn as nothing, as a dropped draw of a broken pack picture looks)
            b = bytearray(px)
            b[3::4] = bytes(len(b) // 4)
            px = bytes(b)
        if m in ("clear", "clearsome"):
            m = "rgba"
        if m == "mtwin":
            write_rgba(out, w, h, px)
            parts = f[:-4].split("_")
            if parts[2] != "m":
                twin = "_".join(parts[:2] + ["m"] + parts[2:]) + ".png"
                write_rgba(os.path.join(dest, twin), w, h, bytes(len(px)))
            made["mtwin"] = made.get("mtwin", 0) + 1
            continue
        if m == "ddsarb":
            levels, lw, lh = [px], w, h
            while max(lw, lh) > 1 and len(levels) < 4:
                lw, lh = max(lw // 2, 1), max(lh // 2, 1)
                levels.append(bytes(lw * lh * 4))
            os.remove(out) if os.path.exists(out) else None
            write_dds(out[:-4] + ".dds", w, h, levels)
            made["ddsarb"] = made.get("ddsarb", 0) + 1
            continue
        if m == "la":
            kind = write_la(out, w, h, px) or "rgba"
        elif m == "pal":
            kind = write_pal(out, w, h, px) or "rgba"
        else:
            write_rgba(out, w, h, px)
            kind = "rgba"
            if m in ("mips", "arbmips"):
                lw, lh, lp, lvl = w, h, px, 0
                while max(lw, lh) > 1 and lvl < 3:
                    lw, lh, lp = half(lw, lh, lp)
                    lvl += 1
                    write_rgba(os.path.join(dest, f"{f[:-4]}_mip{lvl}.png"), lw, lh,
                               lp if m == "mips" else bytes(len(lp)))
                kind = m
        made[kind] = made.get(kind, 0) + 1
    if not made:
        sys.exit(f"no RGBA8 dumps in {dumps}")
    print(f"{sum(made.values())} textures x{scale}: " + ", ".join(f"{k} {v}" for k, v in sorted(made.items())))


if __name__ == "__main__":
    main()
