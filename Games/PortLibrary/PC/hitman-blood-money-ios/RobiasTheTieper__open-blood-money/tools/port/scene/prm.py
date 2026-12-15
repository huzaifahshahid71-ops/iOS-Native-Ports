"""Scene prim buffer (`.PRM`): every mesh, light and sprite record of a scene.

`ZEngineDataBase::AllocSequence` loads the member (`GetPrimsData`), the render DLL
compacts it (`ZRenderBaseDll::CompactPrimBuffer`, src/engine/drawing/renderbase.cpp)
and installs it (`InstallPrimBuffer`). docs/internals/formats/prm.md describes the records;
this module handles the container and adds new static meshes.

The file is a handle table. Handle 0 is the 16-byte `SPrimBufferHeader`, handles 1
to n-1 are blocks laid out back to back in handle order from offset 0x10, and the
`SHandleTableEntry` table follows the last block. `parse` keeps each block's bytes
and reference count; `write` lays them out again and derives every offset, size and
header field, so a round trip checks that rule against the disc.

    python -I tools/port/scene/prm.py roundtrip build/scene-corpus
    python -I tools/port/scene/prm.py info FILE.PRM
    python -I tools/port/scene/prm.py selftest FILE.PRM
"""
import glob
import math
import os
import struct
import sys
from dataclasses import dataclass, field

_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(_HERE))))
sys.path.insert(0, os.path.dirname(_HERE))

from tools.port.scene.binary import Reader, Writer  # noqa: E402
import prm_dump  # noqa: E402  (tools/port/prm_dump.py: record layouts and stream decoders)

HEADER_SIZE = 0x10          # SPrimBufferHeader, padded to one quadword
HANDLE_ENTRY_SIZE = 0x10    # SHandleTableEntry
MAX_HANDLES = 0xA000        # g_apPrimHandleToPointerTable; InstallPrimBuffer sets FreeBack to 0x9fff
COLORS16_FLAG = 0x80000000  # bit 31 of lColors: RGBA5551 colours

# Prim types (PRIMTYPE_* in zprimcontrolbase.h) and draw modes used here.
PRIMTYPE_STRIPS = 0
PRIMDRAWMODE_TRANSPARENT = 0x1
PRIMDRAWMODE_ALPHA_BLEND = 0x200
PRIMDRAWMODE_LIT = 0x80
PRIMDRAWMODE_RECEIVE_SHADOWS = 0x800
PRIMDRAWMODE_HIDDEN = 0x800000
PRIMDRAWMODE_ONE_SIDED = 0x4000000
PRIMDEST_CUSTOM = 0x80
DD_RGB = 1

# VIF codes of a chunk's vertex and UV packets (zolddrawps2.cpp).
VIF_STMOD_DIFFERENCE = 0x05000002
VIFCODE_UNPACK_V4_16 = 0x6D008000
VIFCODE_UNPACK_V4_8 = 0x6E008000
VERTEX_UNPACK_BASE = 3      # vertex packet unpacks to VU1 address elems + 3
UV_UNPACK_BASE = 4          # UV packet unpacks to elems + 4
NORMAL_SCALE = 63           # normals are stored as (int)(n * 63.0f)

# Chunk limits measured on the disc for drawn static strips (pack type 0).
MAX_CHUNK_ELEMS = 62
MAX_CHUNK_STRIPS = 16
MAX_CHUNKS = 255


@dataclass
class Block:
    """One handle's bytes. `refs` is SHandleTableEntry::lRefCount, `pad` its lPad[0]."""
    data: bytes
    refs: int = 1
    pad: int = 0


@dataclass
class PrimBuffer:
    blocks: list = field(default_factory=list)   # index = handle; blocks[0] is the header
    header_pad: int = 0                            # the fourth header word (always 0)

    def add_block(self, data, refs=1):
        if len(data) % 16:
            data = data + bytes(16 - len(data) % 16)
        self.blocks.append(Block(bytes(data), refs))
        if len(self.blocks) > MAX_HANDLES:
            raise ValueError("prim buffer has more handles than g_apPrimHandleToPointerTable holds")
        return len(self.blocks) - 1

    def data(self, handle):
        return self.blocks[handle & 0x7FFFFFFF].data


def parse(data):
    r = Reader(data)
    table, count, used, header_pad = r.unpack("4I")
    if table + count * HANDLE_ENTRY_SIZE != len(data) or used != table:
        raise ValueError("handle table is not at the end of the buffer")
    entries = [struct.unpack_from("<4I", data, table + HANDLE_ENTRY_SIZE * i) for i in range(count)]
    if entries[0] != (0, HEADER_SIZE, 1, 0):
        raise ValueError(f"handle 0 is {entries[0]}, not the header")
    blocks = [Block(b"", entries[0][2], entries[0][3])]
    position = HEADER_SIZE
    for index, (offset, size, refs, pad) in enumerate(entries[1:], 1):
        if offset != position:
            raise ValueError(f"handle {index} at {offset:#x}, expected {position:#x}")
        blocks.append(Block(data[offset:offset + size], refs, pad))
        position += size
    if position != table:
        raise ValueError("blocks do not end at the handle table")
    return PrimBuffer(blocks, header_pad)


def write(buf):
    w = Writer()
    table = HEADER_SIZE + sum(len(b.data) for b in buf.blocks[1:])
    w.pack("4I", table, len(buf.blocks), table, buf.header_pad)
    for block in buf.blocks[1:]:
        w.write(block.data)
    offset = HEADER_SIZE
    w.pack("4I", 0, HEADER_SIZE, buf.blocks[0].refs, buf.blocks[0].pad)
    for block in buf.blocks[1:]:
        w.pack("4I", offset, len(block.data), block.refs, block.pad)
        offset += len(block.data)
    return w.getvalue()


# ---------------------------------------------------------------------------
# Record views (layouts from prm_dump.py, named after SPrimStripsPS2 and friends)

def record(buf, handle):
    """The record at a handle as a dict of named fields, or None if it is not a mesh record."""
    data = buf.data(handle)
    if len(data) < 8:
        return None
    prim_type = struct.unpack_from("<H", data, 2)[0]
    if prim_type not in prm_dump.RECORD_SIZES or len(data) < prm_dump.RECORD_SIZES[prim_type]:
        return None
    return prm_dump.read_fields(data, 0, prm_dump.fields_for_type(prim_type))


def pack_record(fields, prim_type=PRIMTYPE_STRIPS):
    layout = prm_dump.fields_for_type(prim_type)
    return struct.pack("<" + "".join(code for _, code in layout), *(fields[name] for name, _ in layout))


def set_record(buf, handle, fields):
    old = buf.data(handle)
    new = pack_record(fields, fields["lType"])
    buf.blocks[handle].data = new + old[len(new):]


def as_dump(buf):
    """The dictionary prm_dump.py's decoders take, built from the parsed buffer."""
    data = write(buf)
    table = struct.unpack_from("<I", data, 0)[0]
    handles = [struct.unpack_from("<3I", data, table + 16 * i) for i in range(len(buf.blocks))]
    return {"path": "<memory>", "data": data, "handles": handles, "used": table}


def decode_mesh(buf, root, dump=None):
    """Every sub-prim of a chain decoded to vertices and triangles (prm_dump.decode_subprim)."""
    dump = dump or as_dump(buf)
    stats = prm_dump.new_stats()
    out = []
    handle = root
    seen = set()
    while handle and handle not in seen:
        seen.add(handle)
        sub = prm_dump.decode_subprim(dump, handle, stats)
        out.append(sub)
        handle = record(buf, handle)["lNextPrim"]
    return out


# ---------------------------------------------------------------------------
# New static meshes

def _strips_from_triangles(triangles):
    """Greedy strips whose decoded triangles (prm_dump.strip_triangles) equal the input.

    A strip s0 s1 s2 ... draws (s0, s2, s1), (s1, s2, s3), (s2, s4, s3), ...: triangle k
    is (s_k, s_k+2, s_k+1) for even k and (s_k, s_k+1, s_k+2) for odd k.
    """
    remaining = {}
    by_edge = {}
    for index, tri in enumerate(triangles):
        if len(set(tri)) != 3:
            continue
        remaining[index] = tri
        a, b, c = tri
        for e in ((a, b), (b, c), (c, a)):
            by_edge.setdefault(e, []).append(index)

    def extend(strip):
        """Follows the strip as far as unused triangles allow; returns added vertices and triangles."""
        added, used = [], []
        strip = list(strip)
        while True:
            k = len(strip) - 2
            p, q = strip[-2], strip[-1]
            # even k draws (p, v, q): edge q->p; odd k draws (p, q, v): edge p->q
            edge = (q, p) if k % 2 == 0 else (p, q)
            found = next((i for i in by_edge.get(edge, ()) if i in remaining and i not in used), None)
            if found is None:
                return added, used
            tri = remaining[found]
            v = next(tri[(i + 2) % 3] for i in range(3) if (tri[i], tri[(i + 1) % 3]) == edge)
            used.append(found)
            added.append(v)
            strip.append(v)

    strips = []
    for index in list(remaining):
        if index not in remaining:
            continue
        a, b, c = remaining.pop(index)
        best = None
        # (a, b, c) is drawn by each of the strip starts [a, c, b], [b, a, c] and [c, b, a].
        for start in ([a, c, b], [b, a, c], [c, b, a]):
            added, used = extend(start)
            if best is None or len(added) > len(best[1]):
                best = (start, added, used)
        start, added, used = best
        for u in used:
            remaining.pop(u)
        strips.append(start + added)
    return strips


def _split_strip(strip, limit):
    """Cuts a strip into pieces of at most `limit` vertices, starting each at an even step."""
    limit -= limit % 2
    pieces = []
    start = 0
    while len(strip) - start > limit:
        pieces.append(strip[start:start + limit])
        start += limit - 2
    pieces.append(strip[start:])
    return pieces


def _chunks(strips, max_elems, max_strips):
    chunks = []
    current = []
    count = 0
    for strip in strips:
        for piece in _split_strip(strip, max_elems):
            if current and (count + len(piece) > max_elems or len(current) == max_strips):
                chunks.append(current)
                current, count = [], 0
            current.append(piece)
            count += len(piece)
    if current:
        chunks.append(current)
    return chunks


def _delta_packet(values, unpack_base, stmod, bits, extra_qword=False):
    """One chunk packet: STROW start values, two NOPs, STMOD (vertex packet) or 0, UNPACK, deltas.

    On the disc every UV packet is floor((32 + elems * step) / 16) + 1 quadwords, one more
    than it needs when the deltas end on a quadword; extra_qword reproduces that.
    """
    elems = len(values)
    row = list(values[0])
    code = (VIFCODE_UNPACK_V4_16 if bits == 16 else VIFCODE_UNPACK_V4_8) | (elems << 16) | (elems + unpack_base)
    out = bytearray(struct.pack("<4i4I", *row, 0, 0, stmod, code))
    fmt = "<4h" if bits == 16 else "<4b"
    limit = 0x7FFF if bits == 16 else 0x7F
    previous = row
    for value in values:
        delta = [value[i] - previous[i] for i in range(4)]
        if any(abs(d) > limit for d in delta):
            raise ValueError(f"delta {delta} does not fit {bits} bits")
        out += struct.pack(fmt, *delta)
        previous = value
    size = len(out) // 16 + 1 if extra_qword else (len(out) + 15) // 16
    return bytes(out) + bytes(size * 16 - len(out))


def _f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def _sphere(points):
    lo = [min(p[i] for p in points) for i in range(3)]
    hi = [max(p[i] for p in points) for i in range(3)]
    centre = [(lo[i] + hi[i]) / 2 for i in range(3)]
    radius = max(math.dist(centre, p) for p in points)
    return centre + [radius], lo, hi


def add_mesh(buf, positions, uvs, triangles, normals=None, colors=None, texture_id=0,
             draw_mode=None, draw_destination=PRIMDEST_CUSTOM | DD_RGB, alpha_cutoff=0x80,
             lod_control=0xFF, coli_bits=0, colors16=False, one_sided=False):
    """Appends one static textured strips prim (type 0, pack type 0) and returns its handle.

    positions, uvs, normals and colors are per-vertex lists; triangles index them and
    use the winding prm_dump.strip_triangles decodes. Colours are RGBA in PS2 units
    (0x80 is 1.0); without them the PS2 uploads g_WhiteChunk. Normals make the prim lit.
    texture_id is the TEX record's m_lTextureId (0 draws untextured). The prim needs a
    geom in the GMS/BUF that names the returned handle to be drawn.
    """
    if draw_mode is None:
        draw_mode = 0x10 | PRIMDRAWMODE_RECEIVE_SHADOWS | (PRIMDRAWMODE_LIT if normals else 0)
    if one_sided:
        draw_mode |= PRIMDRAWMODE_ONE_SIDED
    strips = _strips_from_triangles([tuple(t) for t in triangles])
    chunks = _chunks(strips, MAX_CHUNK_ELEMS, MAX_CHUNK_STRIPS)
    if len(chunks) > MAX_CHUNKS:
        raise ValueError("mesh needs more than 255 chunks; split it into several prims")
    order = [v for chunk in chunks for strip in chunk for v in strip]
    if not order:
        raise ValueError("no triangles")

    # UV scale: the largest power of two step whose deltas fit 16 bits.
    uv_used = [uvs[v] for v in order]
    span = max(1e-6, max(max(abs(u), abs(v)) for u, v in uv_used) * 2)
    uv_shift = max(0, min(20, int(math.floor(math.log2(0x7000 / span)))))
    uv_scale = _f32(1.0 / (1 << uv_shift))

    def nq(n):
        return [int(_f32(c * 63.0)) for c in n]  # truncation like SetPrimExtraData

    vertex_blocks = bytearray()
    uv_blocks = bytearray()
    chunk_table = bytearray()
    color_bytes = bytearray()
    length_handles = []
    all_points = [positions[v] for v in order]
    for chunk in chunks:
        verts = [v for strip in chunk for v in strip]
        points = [positions[v] for v in verts]
        lo = [min(p[i] for p in points) for i in range(3)]
        hi = [max(p[i] for p in points) for i in range(3)]
        extent = max(max(hi[i] - lo[i] for i in range(3)), 1e-3)
        scale = _f32(extent / 32000.0)
        vertex_values = []
        uv_values = []
        for v in verts:
            n = nq(normals[v]) if normals else [0, 0, 0]
            p = positions[v]
            vertex_values.append([int(round(p[i] / scale)) for i in range(3)] + [n[2]])
            u, t = uvs[v]
            uv_values.append([int(round(u / uv_scale)), int(round(t / uv_scale)), n[0], n[1]])
        vertex_packet = _delta_packet(vertex_values, VERTEX_UNPACK_BASE, VIF_STMOD_DIFFERENCE, 16)
        uv_packet = _delta_packet(uv_values, UV_UNPACK_BASE, 0, 16, extra_qword=True)
        vertex_blocks += vertex_packet
        uv_blocks += uv_packet
        lengths = bytes(len(s) for s in chunk)
        length_handles.append(buf.add_block(lengths))
        sphere, _, _ = _sphere(points)
        chunk_table += struct.pack("<BBBBIf4f", len(vertex_packet) // 16, len(uv_packet) // 16, len(chunk),
                                   len(verts), length_handles[-1], scale, *sphere)
        if colors:
            for v in verts:
                r, g, b, a = colors[v]
                if colors16:
                    color_bytes += struct.pack("<H", (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10) | (0x8000 if a >= 0x80 else 0))
                else:
                    color_bytes += bytes((r, g, b, a))

    _, lo, hi = _sphere(all_points)
    # SPrimHeaderStrip: Plane0[0] >= 2 disables the normal planes (GetNormalPlanes); the
    # disc's 64,169 headers without planes all store 1e38 in Plane0[0] and Plane1[0].
    # vMax and vMin bound the prim (CalcPrimCenSize).
    temp = struct.pack("<4f4f3f3f", 1e38, 0, 0, 0, 1e38, 0, 0, 0, *hi, *lo)
    h_temp = buf.add_block(temp)
    h_vertices = buf.add_block(bytes(vertex_blocks))
    h_uvs = buf.add_block(bytes(uv_blocks))
    h_chunks = buf.add_block(bytes(chunk_table))
    h_colors = buf.add_block(bytes(color_bytes)) if colors else 0
    if colors and colors16:
        h_colors |= COLORS16_FLAG
    fields = {
        "lDrawDestination": draw_destination, "lPackType": 0, "lType": PRIMTYPE_STRIPS,
        "lTextureId": texture_id, "lDrawEntryId": 0, "lNextPrim": 0, "lLODControl": lod_control,
        "lBias": 0, "lVariantId": 0, "lDrawMode": draw_mode, "lDiffuseColor": 0xFFFFFFFF,
        "lTempHeader": h_temp, "lNrStrips": sum(len(c) for c in chunks), "lNrEntries": len(order),
        "lVertices": h_vertices, "lColors": h_colors, "lKeys": 0, "lInsideCheckData": 0, "lColiId": 0,
        "lColiBits": coli_bits, "lUVCds": h_uvs, "lPrimChunks": h_chunks, "lRigidBoneId": 0,
        "lZOffset": 0, "lAlphaCutoff": alpha_cutoff, "lNrChunks": len(chunks), "fUVScale": uv_scale,
    }
    return buf.add_block(pack_record(fields))


def link(buf, handles):
    """Chains sub-prims through lNextPrim and returns the root handle."""
    for a, b in zip(handles, handles[1:]):
        fields = record(buf, a)
        fields["lNextPrim"] = b
        set_record(buf, a, fields)
    return handles[0]


def chain_bounds(buf, handles):
    headers = [record(buf, handle)["lTempHeader"] for handle in handles]
    bounds = [struct.unpack_from("<6f", buf.data(header), 32) for header in headers]
    high = [max(box[i] for box in bounds) for i in range(3)]
    low = [min(box[i + 3] for box in bounds) for i in range(3)]
    data = buf.data(headers[0])
    buf.blocks[headers[0]].data = data[:32] + struct.pack("<6f", *high, *low) + data[56:]
    return low, high


# ---------------------------------------------------------------------------
# Command line

def corpus_files(corpus, ext="PRM"):
    return sorted(glob.glob(os.path.join(corpus, "**", "*." + ext), recursive=True))


def first_difference(a, b):
    for i in range(min(len(a), len(b))):
        if a[i] != b[i]:
            return i
    return min(len(a), len(b))


def cmd_roundtrip(corpus):
    files = corpus_files(corpus)
    same = 0
    for path in files:
        data = open(path, "rb").read()
        try:
            out = write(parse(data))
        except Exception as exc:
            print(f"FAIL {path}: {exc}")
            continue
        if out == data:
            same += 1
        else:
            print(f"DIFF {path}: first difference at {first_difference(out, data):#x}")
    print(f"{same}/{len(files)} identical")
    return same == len(files)


def cmd_info(path):
    buf = parse(open(path, "rb").read())
    types = {}
    for handle in range(1, len(buf.blocks)):
        rec = record(buf, handle)
        if rec and len(buf.data(handle)) == (prm_dump.RECORD_SIZES[rec["lType"]] + 15) & ~15:
            types[rec["lType"]] = types.get(rec["lType"], 0) + 1
    print(f"{len(buf.blocks)} handles, {sum(len(b.data) for b in buf.blocks)} bytes of blocks")
    print("candidate mesh records by type:", dict(sorted(types.items())))


def _box_mesh():
    corners = [(x, y, z) for x in (-50.0, 50.0) for y in (0.0, 120.0) for z in (-30.0, 30.0)]
    faces = [(0, 1, 3, 2, (-1, 0, 0)), (4, 6, 7, 5, (1, 0, 0)), (0, 4, 5, 1, (0, 0, -1)),
             (2, 3, 7, 6, (0, 0, 1)), (0, 2, 6, 4, (0, -1, 0)), (1, 5, 7, 3, (0, 1, 0))]
    positions, uvs, normals, colors, triangles = [], [], [], [], []
    for a, b, c, d, n in faces:
        base = len(positions)
        for corner, uv in zip((a, b, c, d), ((0, 0), (0, 2), (2, 2), (2, 0))):
            positions.append(corners[corner])
            uvs.append(uv)
            normals.append(n)
            colors.append((0x80, 0x60, 0x40, 0x80))
        triangles += [(base, base + 1, base + 2), (base, base + 2, base + 3)]
    return positions, uvs, normals, colors, triangles


def _sphere_mesh(rings=24, segments=48, radius=300.0, centre=(1200.0, 150.0, -800.0)):
    positions, uvs, normals, colors, triangles = [], [], [], [], []
    for i in range(rings + 1):
        theta = math.pi * i / rings
        for j in range(segments + 1):
            phi = 2 * math.pi * j / segments
            n = (math.sin(theta) * math.cos(phi), math.cos(theta), math.sin(theta) * math.sin(phi))
            positions.append(tuple(centre[k] + radius * n[k] for k in range(3)))
            normals.append(n)
            uvs.append((4.0 * j / segments, 2.0 * i / rings))
            colors.append((0x40 + i * 2, 0x80, 0xff - j * 2, 0x80))
    for i in range(rings):
        for j in range(segments):
            a = i * (segments + 1) + j
            b, c, d = a + segments + 1, a + segments + 2, a + 1
            triangles += [(a, b, c), (a, c, d)]
    return positions, uvs, normals, colors, triangles


def check_mesh(buf, handle, mesh):
    """Decodes a prim added by add_mesh and compares it with the source mesh."""
    positions, uvs, normals, colors, triangles = mesh
    sub = decode_mesh(buf, handle)[0]
    verts = sub["vertices"]
    chunks = prm_dump.read_chunks(as_dump(buf), record(buf, handle))
    worst_scale = max(c["m_fVertexScale"] for c in chunks)

    def canon(t):
        return min(t, t[1:] + t[:1], t[2:] + t[:2])

    # add_mesh lays the strip vertices out in this order (it is deterministic), so decoded
    # vertex i is source vertex order[i] and decoded triangles map back to source indices.
    order = [v for chunk in _chunks(_strips_from_triangles([tuple(t) for t in triangles]),
                                    MAX_CHUNK_ELEMS, MAX_CHUNK_STRIPS) for strip in chunk for v in strip]
    assert len(order) == len(verts)
    got = sorted(canon(tuple(order[i] for i in tri)) for tri in sub["triangles"])
    want = sorted(canon(tuple(t)) for t in triangles if len(set(t)) == 3)
    assert got == want, "decoded triangles differ"
    pos_err = uv_err = n_err = 0.0
    for v, best in zip(verts, order):
        pos_err = max(pos_err, max(abs(v["p"][k] - positions[best][k]) for k in range(3)))
        uv_err = max(uv_err, max(abs(v["uv"][k] - uvs[best][k]) for k in range(2)))
        n_err = max(n_err, max(abs(v["n"][k] - normals[best][k]) for k in range(3)))
        assert tuple(v["c"]) == tuple(colors[best]), (v["c"], colors[best])
    limits = (worst_scale, record(buf, handle)["fUVScale"], 2 / 63)
    assert pos_err <= limits[0] and uv_err <= limits[1] and n_err < limits[2], (pos_err, uv_err, n_err, limits)
    return sub, len(chunks), pos_err, uv_err, n_err


def selftest(path):
    """Adds a box and a multi-chunk sphere to a real buffer, rewrites it and decodes both back."""
    data = open(path, "rb").read()
    buf = parse(data)
    before = [Block(b.data, b.refs, b.pad) for b in buf.blocks]
    meshes = [_box_mesh(), _sphere_mesh()]
    handles = [add_mesh(buf, *mesh[:2], mesh[4], mesh[2], mesh[3], texture_id=1) for mesh in meshes]
    out = write(buf)
    again = parse(out)
    assert write(again) == out
    assert again.blocks[:len(before)] == before, "existing blocks changed"
    for handle, mesh in zip(handles, meshes):
        sub, nchunks, pos_err, uv_err, n_err = check_mesh(again, handle, mesh)
        print(f"prim {handle}: {len(mesh[4])} triangles -> {len(sub['vertices'])} strip vertices in {nchunks} chunks;"
              f" max error position {pos_err:.4f}, uv {uv_err:.5f}, normal {n_err:.4f}; colours exact")
    print(f"buffer grew by {len(out) - len(data)} bytes, {len(again.blocks) - len(before)} handles; existing blocks unchanged")
    return True


def main(argv):
    if len(argv) >= 2 and argv[0] == "roundtrip":
        return 0 if cmd_roundtrip(argv[1]) else 1
    if len(argv) >= 2 and argv[0] == "info":
        cmd_info(argv[1])
        return 0
    if len(argv) >= 2 and argv[0] == "selftest":
        return 0 if selftest(argv[1]) else 1
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
