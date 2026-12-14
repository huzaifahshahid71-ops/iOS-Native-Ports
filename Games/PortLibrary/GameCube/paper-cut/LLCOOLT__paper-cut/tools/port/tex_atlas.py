#!/usr/bin/env python3
"""Texture pack atlas helper (the texture pack list, port/include/port/texture_packs.h).

A dumped scene is many small PNGs (texture_dumps, named as a pack names them). Painting them one by one loses how
they fit together; this stitches them into one picture to paint, and splits the painted picture back into the
pieces under their own names, ready for a pack folder.

  tex_atlas.py stitch ATLAS.png PIECE.png|DIR... [--pad 4] [--width 2048]
      the pieces packed into ATLAS.png (transparent between them), and ATLAS.json beside it: each piece's name and
      place. A folder adds every Dolphin-named PNG in it.
  tex_atlas.py split ATLAS.png OUTDIR [--json ATLAS.json]
      each piece cut back out into OUTDIR under its own name. The atlas may be painted larger (2x, 4x, any whole or
      fractional scale, the same both ways): the pieces come out at that scale, which is how a pack makes them HD.

Standard library only (no Pillow): reads 8- and 16-bit PNGs of every colour type, not interlaced; writes RGBA8.
Nothing here touches the disc or downloads anything: it works on the player's own dumps.
"""
import argparse
import json
import os
import struct
import sys
import zlib

# ---------------------------------------------------------------------------------------------------- PNG


def read_png(path):
    with open(path, "rb") as f:
        data = f.read()
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError(f"{path}: not a PNG")
    at, idat, plte, trns = 8, [], None, None
    w = h = depth = ctype = interlace = None
    while at < len(data):
        n, kind = struct.unpack(">I4s", data[at:at + 8])
        body = data[at + 8:at + 8 + n]
        at += 12 + n
        if kind == b"IHDR":
            w, h, depth, ctype, _, _, interlace = struct.unpack(">IIBBBBB", body)
        elif kind == b"PLTE":
            plte = body
        elif kind == b"tRNS":
            trns = body
        elif kind == b"IDAT":
            idat.append(body)
        elif kind == b"IEND":
            break
    if interlace:
        raise ValueError(f"{path}: interlaced PNG (save it again without interlacing)")
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[ctype]
    bits = depth * channels
    stride = (w * bits + 7) // 8
    bpp = max(1, bits // 8)
    raw = zlib.decompress(b"".join(idat))
    rows, prev, at = [], bytearray(stride), 0
    for _ in range(h):
        ft = raw[at]
        line = bytearray(raw[at + 1:at + 1 + stride])
        at += 1 + stride
        for i in range(stride):
            a = line[i - bpp] if i >= bpp else 0
            b = prev[i]
            c = prev[i - bpp] if i >= bpp else 0
            if ft == 1:
                line[i] = (line[i] + a) & 255
            elif ft == 2:
                line[i] = (line[i] + b) & 255
            elif ft == 3:
                line[i] = (line[i] + ((a + b) >> 1)) & 255
            elif ft == 4:
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                line[i] = (line[i] + (a if pa <= pb and pa <= pc else b if pb <= pc else c)) & 255
        rows.append(line)
        prev = line
    out = bytearray(w * h * 4)
    for y, line in enumerate(rows):
        for x in range(w):
            if depth < 8:  # palette or grey, 1/2/4 bits
                per = 8 // depth
                v = (line[x // per] >> ((per - 1 - x % per) * depth)) & ((1 << depth) - 1)
                vals = [v]
            elif depth == 16:
                vals = [line[(x * channels + k) * 2] for k in range(channels)]
            else:
                vals = list(line[x * channels:(x + 1) * channels])
            if ctype == 3:
                i = vals[0]
                r, g, b = plte[i * 3:i * 3 + 3]
                a = trns[i] if trns is not None and i < len(trns) else 255
            elif ctype == 0:
                g0 = vals[0] * 255 // ((1 << depth) - 1) if depth < 8 else vals[0]
                r = g = b = g0
                a = 255
            elif ctype == 4:
                r = g = b = vals[0]
                a = vals[1]
            elif ctype == 2:
                r, g, b = vals
                a = 255
            else:
                r, g, b, a = vals
            out[(y * w + x) * 4:(y * w + x) * 4 + 4] = bytes((r, g, b, a))
    return w, h, out


def write_png(path, w, h, rgba):
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        raw += rgba[y * w * 4:(y + 1) * w * 4]

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body) & 0xFFFFFFFF)

    with open(path, "wb") as f:
        f.write(b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)) +
                chunk(b"IDAT", zlib.compress(bytes(raw), 6)) + chunk(b"IEND", b""))


# ---------------------------------------------------------------------------------------------------- stitch


def pieces_of(inputs):
    out = []
    for p in inputs:
        if os.path.isdir(p):
            for name in sorted(os.listdir(p)):
                if name.lower().endswith(".png") and name.lower().startswith("tex1_") and "_mip" not in name:
                    out.append(os.path.join(p, name))
        else:
            out.append(p)
    return out


def stitch(args):
    files = pieces_of(args.inputs)
    if not files:
        sys.exit("no pieces: name PNGs or a folder of dumps")
    pieces = []
    for path in files:
        w, h, px = read_png(path)
        pieces.append({"name": os.path.basename(path), "w": w, "h": h, "px": px})
    # shelves, the tallest first
    order = sorted(range(len(pieces)), key=lambda i: (-pieces[i]["h"], -pieces[i]["w"]))
    # about square (the pieces' area), at most --width, at least the widest piece
    area = sum((p["w"] + 2 * args.pad) * (p["h"] + 2 * args.pad) for p in pieces)
    width = max(min(args.width, int(area ** 0.5 * 1.25) + 1), max(p["w"] for p in pieces) + 2 * args.pad)
    x = y = shelf = 0
    for i in order:
        p = pieces[i]
        if x + p["w"] + 2 * args.pad > width:
            x, y, shelf = 0, y + shelf, 0
        p["x"], p["y"] = x + args.pad, y + args.pad
        x += p["w"] + 2 * args.pad
        shelf = max(shelf, p["h"] + 2 * args.pad)
    height = y + shelf
    atlas = bytearray(width * height * 4)
    for p in pieces:
        for row in range(p["h"]):
            at = ((p["y"] + row) * width + p["x"]) * 4
            atlas[at:at + p["w"] * 4] = p["px"][row * p["w"] * 4:(row + 1) * p["w"] * 4]
    write_png(args.atlas, width, height, atlas)
    meta = {"tex_atlas": 1, "width": width, "height": height, "pad": args.pad,
            "pieces": [{k: p[k] for k in ("name", "x", "y", "w", "h")} for p in pieces]}
    with open(os.path.splitext(args.atlas)[0] + ".json", "w", encoding="utf-8") as f:
        json.dump(meta, f, indent=1)
    print(f"{len(pieces)} pieces in {args.atlas} ({width}x{height})")


# ---------------------------------------------------------------------------------------------------- split


def split(args):
    meta_path = args.json or os.path.splitext(args.atlas)[0] + ".json"
    with open(meta_path, encoding="utf-8") as f:
        meta = json.load(f)
    w, h, px = read_png(args.atlas)
    sx, sy = w / meta["width"], h / meta["height"]
    if abs(sx - sy) > 1e-6:
        sys.exit(f"the atlas was scaled {sx:g}x across and {sy:g}x down: scale it the same both ways")
    os.makedirs(args.outdir, exist_ok=True)
    for p in meta["pieces"]:
        x0, y0 = round(p["x"] * sx), round(p["y"] * sy)
        pw, ph = round(p["w"] * sx), round(p["h"] * sy)
        out = bytearray(pw * ph * 4)
        for row in range(ph):
            at = ((y0 + row) * w + x0) * 4
            out[row * pw * 4:(row + 1) * pw * 4] = px[at:at + pw * 4]
        write_png(os.path.join(args.outdir, p["name"]), pw, ph, out)
    print(f"{len(meta['pieces'])} pieces at {sx:g}x in {args.outdir}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    a = sub.add_parser("stitch")
    a.add_argument("atlas")
    a.add_argument("inputs", nargs="+")
    a.add_argument("--pad", type=int, default=4)
    a.add_argument("--width", type=int, default=2048)
    b = sub.add_parser("split")
    b.add_argument("atlas")
    b.add_argument("outdir")
    b.add_argument("--json")
    args = ap.parse_args()
    stitch(args) if args.cmd == "stitch" else split(args)


if __name__ == "__main__":
    main()
