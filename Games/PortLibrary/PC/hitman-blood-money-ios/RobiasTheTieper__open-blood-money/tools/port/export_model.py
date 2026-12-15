#!/usr/bin/env python3
"""Open Blood Money glTF 2.0 (.glb) model helper & validator.

Generates valid binary glTF 2.0 (.glb) meshes — rigid, embedded-PNG textured,
and skeletal skinned (JOINTS_0 / WEIGHTS_0) — compatible with Open Blood Money's
runtime loader (port/engine/mods/_sdl/modglb.cpp) and validates Blender .glb
exports before packaging them into a mod.

Usage:
  python3 tools/port/export_model.py generate-crate out.glb [--size 35] [--textured] [--skinned]
  python3 tools/port/export_model.py inspect model.glb
"""
import argparse
import json
import os
import struct
import sys
import zlib

GLB_MAGIC = 0x46546C67
GLB_VERSION = 2
CHUNK_JSON = 0x4E4F534A
CHUNK_BIN = 0x004E4942


def make_ica_crate_png(w: int = 128, h: int = 128) -> bytes:
    """Build a crisp original 128x128 RGBA PNG crate texture (no external deps)."""
    raw = bytearray()
    for y in range(h):
        raw.append(0)
        for x in range(w):
            border = x < 8 or y < 8 or x >= w - 8 or y >= h - 8
            stripe = (x + y) % 24 < 6 and (x < 18 or y < 18 or x >= w - 18 or y >= h - 18)
            cross = (abs(x - w // 2) < 5 and 28 < y < h - 28) or (abs(y - h // 2) < 5 and 28 < x < w - 28)
            ring = 22 <= ((x - w // 2) ** 2 + (y - h // 2) ** 2) ** 0.5 <= 29
            if border:
                r, g, b = 185, 22, 30
            elif stripe:
                r, g, b = 228, 186, 54
            elif cross or ring:
                r, g, b = 235, 230, 220
            else:
                panel = ((x // 16) + (y // 16)) % 2 == 0
                r, g, b = (34, 38, 44) if panel else (26, 29, 34)
            raw += bytes((r, g, b, 255))

    def chunk(tag: bytes, data: bytes) -> bytes:
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data) & 0xFFFFFFFF)

    ihdr = struct.pack(">IIBBBBB", w, h, 8, 6, 0, 0, 0)
    return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", ihdr) + chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b"")


def build_box_glb(out_path: str, half: float = 35.0, textured: bool = True, skinned: bool = False,
                  color=(0.95, 0.95, 0.95, 1.0)) -> None:
    """Write a valid indexed glTF 2.0 .glb mesh with optional embedded PNG texture and skin weights."""
    if not textured and color == (0.95, 0.95, 0.95, 1.0):
        color = (0.85, 0.14, 0.18, 1.0)
    faces = [
        ((0, 0, 1),  [(-1, -1, 1), (1, -1, 1), (1, 1, 1), (-1, 1, 1)]),
        ((0, 0, -1), [(1, -1, -1), (-1, -1, -1), (-1, 1, -1), (1, 1, -1)]),
        ((1, 0, 0),  [(1, -1, 1), (1, -1, -1), (1, 1, -1), (1, 1, 1)]),
        ((-1, 0, 0), [(-1, -1, -1), (-1, -1, 1), (-1, 1, 1), (-1, 1, -1)]),
        ((0, 1, 0),  [(-1, 1, 1), (1, 1, 1), (1, 1, -1), (-1, 1, -1)]),
        ((0, -1, 0), [(-1, -1, -1), (1, -1, -1), (1, -1, 1), (-1, -1, 1)]),
    ]
    uvs_quad = [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)]

    pos_buf = bytearray()
    norm_buf = bytearray()
    uv_buf = bytearray()
    col_buf = bytearray()
    joint_buf = bytearray()
    weight_buf = bytearray()
    idx_buf = bytearray()

    for fi, (normal, corners) in enumerate(faces):
        base = fi * 4
        shade = 0.88 + 0.12 * (fi % 2)
        c = (min(1.0, color[0] * shade), min(1.0, color[1] * shade), min(1.0, color[2] * shade), color[3])
        for ci, (x, y, z) in enumerate(corners):
            pos_buf += struct.pack("<3f", x * half, y * half, z * half)
            norm_buf += struct.pack("<3f", float(normal[0]), float(normal[1]), float(normal[2]))
            uv_buf += struct.pack("<2f", uvs_quad[ci][0], uvs_quad[ci][1])
            col_buf += struct.pack("<4f", *c)
            if skinned:
                joint_buf += struct.pack("<4B", 0, 0, 0, 0)
                weight_buf += struct.pack("<4f", 1.0, 0.0, 0.0, 0.0)
        idx_buf += struct.pack("<6H", base, base + 1, base + 2, base, base + 2, base + 3)

    def pad4(b: bytes) -> bytes:
        rem = len(b) % 4
        return bytes(b) + (b"\x00" * ((4 - rem) % 4))

    blobs = [bytes(pos_buf), bytes(norm_buf), bytes(uv_buf), bytes(col_buf), bytes(idx_buf)]
    targets = [34962, 34962, 34962, 34962, 34963]
    if skinned:
        blobs += [bytes(joint_buf), bytes(weight_buf)]
        targets += [34962, 34962]
    png_bytes = make_ica_crate_png() if textured else b""
    if textured:
        blobs.append(png_bytes)
        targets.append(None)

    padded = [pad4(b) for b in blobs]
    offsets = []
    cur = 0
    for p in padded:
        offsets.append(cur)
        cur += len(p)
    bin_blob = b"".join(padded)

    n_verts = 24
    n_idx = 36
    buffer_views = []
    for i, raw_b in enumerate(blobs):
        bv = {"buffer": 0, "byteOffset": offsets[i], "byteLength": len(raw_b)}
        if targets[i] is not None:
            bv["target"] = targets[i]
        buffer_views.append(bv)

    accessors = [
        {"bufferView": 0, "componentType": 5126, "count": n_verts, "type": "VEC3",
         "min": [-half, -half, -half], "max": [half, half, half]},
        {"bufferView": 1, "componentType": 5126, "count": n_verts, "type": "VEC3"},
        {"bufferView": 2, "componentType": 5126, "count": n_verts, "type": "VEC2"},
        {"bufferView": 3, "componentType": 5126, "count": n_verts, "type": "VEC4"},
        {"bufferView": 4, "componentType": 5123, "count": n_idx, "type": "SCALAR"},
    ]
    attrs = {"POSITION": 0, "NORMAL": 1, "TEXCOORD_0": 2, "COLOR_0": 3}
    next_bv = 5
    if skinned:
        accessors.append({"bufferView": next_bv, "componentType": 5121, "count": n_verts, "type": "VEC4"})
        attrs["JOINTS_0"] = len(accessors) - 1
        next_bv += 1
        accessors.append({"bufferView": next_bv, "componentType": 5126, "count": n_verts, "type": "VEC4"})
        attrs["WEIGHTS_0"] = len(accessors) - 1
        next_bv += 1

    prim = {"attributes": attrs, "indices": 4}
    gltf = {
        "asset": {"version": "2.0", "generator": "Open Blood Money export_model.py"},
        "scene": 0,
        "scenes": [{"nodes": [0]}],
        "nodes": [{"mesh": 0, "name": "ICA_Supply_Crate"}],
        "meshes": [{"name": "ICA_Supply_Crate", "primitives": [prim]}],
        "buffers": [{"byteLength": len(bin_blob)}],
        "bufferViews": buffer_views,
        "accessors": accessors,
    }
    if textured:
        prim["material"] = 0
        gltf["images"] = [{"bufferView": next_bv, "mimeType": "image/png"}]
        gltf["textures"] = [{"source": 0}]
        gltf["materials"] = [{"pbrMetallicRoughness": {"baseColorTexture": {"index": 0}}}]

    json_bytes = json.dumps(gltf, separators=(",", ":")).encode("utf-8")
    json_pad = json_bytes + (b" " * ((4 - (len(json_bytes) % 4)) % 4))
    bin_pad = bin_blob + (b"\x00" * ((4 - (len(bin_blob) % 4)) % 4))
    total_len = 12 + 8 + len(json_pad) + 8 + len(bin_pad)

    os.makedirs(os.path.dirname(os.path.abspath(out_path)), exist_ok=True)
    with open(out_path, "wb") as f:
        f.write(struct.pack("<3I", GLB_MAGIC, GLB_VERSION, total_len))
        f.write(struct.pack("<2I", len(json_pad), CHUNK_JSON))
        f.write(json_pad)
        f.write(struct.pack("<2I", len(bin_pad), CHUNK_BIN))
        f.write(bin_pad)
    print(f"wrote {out_path} ({total_len} bytes, textured={textured}, skinned={skinned})")


def inspect_glb(path: str) -> int:
    with open(path, "rb") as f:
        data = f.read()
    if len(data) < 20:
        print("ERROR: file too short")
        return 1
    magic, ver, length = struct.unpack_from("<3I", data, 0)
    if magic != GLB_MAGIC or ver != GLB_VERSION:
        print(f"ERROR: not a glTF 2.0 binary (magic=0x{magic:08x}, version={ver})")
        return 1
    off = 12
    gltf = None
    bin_size = 0
    while off + 8 <= len(data):
        clen, ctype = struct.unpack_from("<2I", data, off)
        off += 8
        if ctype == CHUNK_JSON:
            gltf = json.loads(data[off:off + clen].decode("utf-8"))
        elif ctype == CHUNK_BIN:
            bin_size = clen
        off += clen
    if not gltf:
        print("ERROR: missing JSON chunk")
        return 1
    meshes = gltf.get("meshes", [])
    accessors = gltf.get("accessors", [])
    images = gltf.get("images", [])
    print(f"OK: {path} ({length} bytes, BIN {bin_size} bytes, {len(meshes)} mesh(es), {len(images)} embedded image(s))")
    for mi, m in enumerate(meshes):
        for pi, p in enumerate(m.get("primitives", [])):
            attrs = p.get("attributes", {})
            pos = accessors[attrs["POSITION"]]["count"] if "POSITION" in attrs else 0
            idx = accessors[p["indices"]]["count"] if "indices" in p else pos
            skinned = "JOINTS_0" in attrs and "WEIGHTS_0" in attrs
            print(f"  mesh[{mi}].prim[{pi}]: {pos} verts, {idx} indices, skinned={skinned}, attrs={list(attrs.keys())}")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description="Open Blood Money glTF 2.0 (.glb) model helper")
    sub = ap.add_subparsers(dest="cmd", required=True)
    g = sub.add_parser("generate-crate", help="Generate a valid glTF 2.0 ICA supply crate .glb")
    g.add_argument("output")
    g.add_argument("--size", type=float, default=35.0)
    g.add_argument("--textured", action="store_true")
    g.add_argument("--skinned", action="store_true")
    ins = sub.add_parser("inspect", help="Validate and inspect a .glb file")
    ins.add_argument("input")
    args = ap.parse_args()
    if args.cmd == "generate-crate":
        build_box_glb(args.output, half=args.size, textured=args.textured, skinned=args.skinned)
        return 0
    return inspect_glb(args.input)


if __name__ == "__main__":
    sys.exit(main())
