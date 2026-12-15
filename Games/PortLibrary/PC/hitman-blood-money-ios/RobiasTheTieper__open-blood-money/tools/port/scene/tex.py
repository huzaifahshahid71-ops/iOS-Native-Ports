"""Scene texture buffer (`.TEX`): every texture record, palette and texel block of a scene.

`ZEngineDataBase::InstallTextureBuffer` (src/engine/enginedata/enginedatabase.cpp) loads
the member, `ZRenderDll::CompactTextureBuffer` (src/engine/drawing/old/_ps2/renderdll.cpp)
compacts it and `ZRenderDll::InstallTextureBuffer` turns its handles into pointers and
registers each record under its `m_lTextureId`. docs/internals/formats/tex.md describes texels,
palettes and sampler state; this module handles the container and adds new textures.

The container is the prim buffer's: a 16-byte `ZTextureBufferHeader` as handle 0, blocks
back to back in handle order from 0x10, then the `SHandleTableEntry` table. The header
names the handle of the texture list (always the last block), the table offset, the used
size (the file size) and the handle count. `write` derives all of these.

    python -I tools/port/scene/tex.py roundtrip build/scene-corpus
    python -I tools/port/scene/tex.py list FILE.TEX
    python -I tools/port/scene/tex.py selftest FILE.TEX
"""
import functools
import glob
import heapq
import os
import struct
import sys
from collections import Counter
from dataclasses import dataclass, field
from operator import itemgetter

_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(_HERE))))
sys.path.insert(0, os.path.dirname(_HERE))

from tools.port.scene.binary import Reader, Writer  # noqa: E402
import tex_dump  # noqa: E402  (tools/port/tex_dump.py: GS addressing and the decoder)

HEADER_SIZE = 0x10
HANDLE_ENTRY_SIZE = 0x10
RECORD_SIZE = 0x60          # ZTexturePS2
MAX_TEXTURE_ID = 2047       # ZRenderDll::SetTexture keeps 2048 slots; CompactTextureBuffer's alTextureIdToHandle[2048]

# ZPFORMAT (engine/drawing/old/ztexturebase.h)
ZPF8888 = 3
ZPFP256 = 5
ZPFP16 = 6

# ZTexturePS2 record, named after engine/drawing/old/ztexturebase.h and hitman3/_ps2/startup.h.
RECORD = struct.Struct("<2H2f2f24sIIIIfHHIIIIB3B2I")
RECORD_FIELDS = (
    "m_usSizeX", "m_usSizeY", "m_fOffsetX", "m_fOffsetY", "m_fMoveSpeedX", "m_fMoveSpeedY", "m_szName",
    "m_pUserData", "m_pAnimData", "m_Format", "m_dwDataSize", "m_fScaleFactor", "m_lTextureId",
    "m_lDrawEntryId", "m_lFlags", "m_lOffsetPaletteData", "m_lOffsetTextureData", "m_lMaterialDescription",
    "m_lMipLevels", "m_lPad0", "m_lPad1", "m_lPad2", "m_lPad2_0", "m_lPad2_1",
)
assert RECORD.size == RECORD_SIZE

# Bitfield word at 0x44: m_lNrColors:13, m_bIsNormalMap:1, m_L:2, m_K:12 (signed, 1/16), m_MMag:1, m_MMin:3.
DEFAULT_SAMPLER = 0x3F700000  # bilinear, no mips, K = -9.0: 24,355 of the disc's 24,869 textures


@dataclass
class Block:
    data: bytes
    refs: int = 1
    pad: int = 0


@dataclass
class TextureBuffer:
    blocks: list = field(default_factory=list)   # index = handle; blocks[0] is the header
    texture_list: int = 0                          # handle of [count, record handles...]

    def data(self, handle):
        return self.blocks[handle].data

    def records(self):
        """(list index, record handle) for every texture."""
        data = self.data(self.texture_list)
        count = struct.unpack_from("<I", data, 0)[0]
        return list(enumerate(struct.unpack_from(f"<{count}I", data, 4)))


def parse(data):
    r = Reader(data)
    texture_list, table, used, count = r.unpack("4I")
    if table + count * HANDLE_ENTRY_SIZE != len(data) or used != len(data):
        raise ValueError("handle table is not at the end of the buffer")
    entries = [struct.unpack_from("<4I", data, table + HANDLE_ENTRY_SIZE * i) for i in range(count)]
    if entries[0][:2] != (0, HEADER_SIZE):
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
    return TextureBuffer(blocks, texture_list)


def write(buf):
    w = Writer()
    table = HEADER_SIZE + sum(len(b.data) for b in buf.blocks[1:])
    end = table + HANDLE_ENTRY_SIZE * len(buf.blocks)
    w.pack("4I", buf.texture_list, table, end, len(buf.blocks))
    for block in buf.blocks[1:]:
        w.write(block.data)
    w.pack("4I", 0, HEADER_SIZE, buf.blocks[0].refs, buf.blocks[0].pad)
    offset = HEADER_SIZE
    for block in buf.blocks[1:]:
        w.pack("4I", offset, len(block.data), block.refs, block.pad)
        offset += len(block.data)
    return w.getvalue()


def record(buf, handle):
    values = RECORD.unpack_from(buf.data(handle), 0)
    fields = dict(zip(RECORD_FIELDS, values))
    fields["m_szName"] = fields["m_szName"].split(b"\0")[0].decode("latin-1")
    return fields


def pack_record(fields):
    values = [fields[name] for name in RECORD_FIELDS]
    values[RECORD_FIELDS.index("m_szName")] = fields["m_szName"].encode("latin-1")[:23]
    return RECORD.pack(*values)


def _pad16(data):
    return bytes(data) + bytes(-len(data) % 16)


# ---------------------------------------------------------------------------
# Encoding new textures (inverse of tex_dump.decode_texture)

@functools.lru_cache(maxsize=128)
def _level_order(psm, width, height, w, h, level):
    """Element index stored for each texel of a level, from tex_dump's write-then-read model."""
    tbw = tex_dump.make_buf_width(w, psm != tex_dump.PSMCT32)
    up_mode, up_w, up_h, dbw = tex_dump.level_location(width, height, psm, level)
    permutation = tex_dump.level_permutation(psm, w, h, tbw, up_mode, up_w, up_h, dbw)
    order = tuple(range(w * h)) if permutation is None else tuple(permutation)
    if psm != tex_dump.PSMCT32 and len(set(order)) != len(order):
        raise ValueError("level layout is not one-to-one")
    return order


def _encode_level(psm, width, height, level, w, h, texels):
    """texels: RGBA bytes (PSMCT32) or one index per texel (PSMT8/PSMT4), row-major."""
    order = _level_order(psm, width, height, w, h, level)
    size = tex_dump.level_byte_size(psm, width, height, level)
    if psm == tex_dump.PSMCT32:
        out = bytearray(size)
        for i, element in enumerate(order):
            out[element * 4:element * 4 + 4] = texels[i * 4:i * 4 + 4]
        return bytes(out)
    per_byte = 1 if psm == tex_dump.PSMT8 else 2
    elements = bytearray(size * per_byte)
    for i, element in enumerate(order):
        elements[element] = texels[i]
    if per_byte == 1:
        return bytes(elements)
    return bytes(elements[i] | (elements[i + 1] << 4) for i in range(0, len(elements), 2))


def _encode_palette(psm, colors):
    width, height = tex_dump.clut_raster(psm, False)
    memory = tex_dump.clut_memory(width, height)
    raw = bytearray(width * height * 4)
    for entry, color in enumerate(colors):
        p = tex_dump.clut_entry_raster(memory, entry, 0) * 4
        raw[p:p + 4] = bytes(color)
    return bytes(raw)


_CHANNEL_GETTERS = (itemgetter(0), itemgetter(1), itemgetter(2), itemgetter(3))


def _box_spread(box):
    if len(box) < 2:
        return -1, 0
    best_spread = -1
    best_axis = 0
    for k, getter in enumerate(_CHANNEL_GETTERS):
        vals = list(map(getter, box))
        spread = max(vals) - min(vals)
        if spread > best_spread:
            best_spread = spread
            best_axis = k
    return best_spread, best_axis


def _quantise(rgba, count):
    """Palette of at most `count` RGBA colours and one index per pixel (exact when it fits)."""
    pixels = list(struct.iter_unpack("4B", rgba))
    weights = Counter(pixels)
    if len(weights) <= count:
        unique = sorted(weights)
        palette = [bytes(c) for c in unique] + [b"\0\0\0\0"] * (count - len(unique))
        lookup = {c: i for i, c in enumerate(unique)}
        return palette, [lookup[p] for p in pixels]
    # Median cut over the distinct colours, weighted by use, using a max-heap so each
    # box's channel spread is computed once on creation rather than rescanned every split.
    initial = list(weights)
    spread, axis = _box_spread(initial)
    heap = [(-spread, 0, axis, initial)]
    seq = 1
    while len(heap) < count:
        neg_spread, _, axis, box = heapq.heappop(heap)
        if len(box) < 2 or neg_spread == 0:
            heapq.heappush(heap, (neg_spread, seq, axis, box))
            break
        box.sort(key=_CHANNEL_GETTERS[axis])
        half = len(box) // 2
        left, right = box[:half], box[half:]
        ls, la = _box_spread(left)
        heapq.heappush(heap, (-ls, seq, la, left))
        seq += 1
        rs, ra = _box_spread(right)
        heapq.heappush(heap, (-rs, seq, ra, right))
        seq += 1
    palette_tuples = []
    for _, _, _, box in heap:
        total = 0
        sr = sg = sb = sa = 0
        for c in box:
            w = weights[c]
            total += w
            sr += c[0] * w
            sg += c[1] * w
            sb += c[2] * w
            sa += c[3] * w
        palette_tuples.append((round(sr / total), round(sg / total), round(sb / total), round(sa / total)))
    # Assign each distinct colour to its nearest palette entry (Voronoi, not raw box membership)
    # so gradients and P4 textures keep optimal fidelity while mapping only unique colours.
    lookup = {}
    for c in weights:
        cr, cg, cb, ca = c
        best_i = 0
        best_d = 1 << 30
        for i, (pr, pg, pb, pa) in enumerate(palette_tuples):
            dr = cr - pr
            dg = cg - pg
            db = cb - pb
            da = ca - pa
            d = dr * dr + dg * dg + db * db + da * da
            if d < best_d:
                best_d = d
                best_i = i
                if d == 0:
                    break
        lookup[c] = best_i
    palette = [bytes(p) for p in palette_tuples] + [b"\0\0\0\0"] * (count - len(palette_tuples))
    return palette, [lookup[p] for p in pixels]


def _mip_chain(rgba, width, height, mips):
    levels = [(width, height, bytes(rgba))]
    while len(levels) < mips:
        w, h, src = levels[-1]
        if w < 16 or h < 16:
            break
        nw, nh = w // 2, h // 2
        out = bytearray(nw * nh * 4)
        for y in range(nh):
            for x in range(nw):
                for k in range(4):
                    s = sum(src[((2 * y + dy) * w + 2 * x + dx) * 4 + k] for dy in (0, 1) for dx in (0, 1))
                    out[(y * nw + x) * 4 + k] = (s + 2) // 4
        levels.append((nw, nh, bytes(out)))
    return levels


def add_texture(buf, rgba, width, height, name, fmt="p8", texture_id=None, mips=1, sampler=None,
                material=1):
    """Appends a texture and returns its m_lTextureId (what a prim's lTextureId names).

    rgba is width*height*4 bytes, row-major, alpha 255 opaque (docs/internals/formats/tex.md, Alpha).
    fmt is "rgba32" (ZPF8888, PSMCT32), "p8" (ZPFP256, PSMT8) or "p4" (ZPFP16, PSMT4).
    Sizes must be powers of two of at least 8. The blocks go before the texture list,
    which stays the last block, in the disc's palette, texels, record order.
    """
    if width & (width - 1) or height & (height - 1) or width < 8 or height < 8 or width > 1024 or height > 1024:
        raise ValueError("texture sizes must be powers of two from 8 to 1024")
    if len(rgba) != width * height * 4:
        raise ValueError("rgba is not width * height * 4 bytes")
    psm, zpf, colors = {"rgba32": (tex_dump.PSMCT32, ZPF8888, 0), "p8": (tex_dump.PSMT8, ZPFP256, 256),
                        "p4": (tex_dump.PSMT4, ZPFP16, 16)}[fmt]
    used_ids = {record(buf, h)["m_lTextureId"] for _, h in buf.records() if h}
    if texture_id is None:
        texture_id = max(used_ids, default=0) + 1
    if texture_id in used_ids or not 0 < texture_id <= MAX_TEXTURE_ID:
        raise ValueError(f"texture id {texture_id} is taken or out of range")
    levels = _mip_chain(rgba, width, height, mips)
    if psm == tex_dump.PSMCT32:
        palette_bytes = b""
        encoded = [_encode_level(psm, width, height, i, w, h, px) for i, (w, h, px) in enumerate(levels)]
    else:
        palette, indices = _quantise(b"".join(px for _, _, px in levels), colors)
        encoded, start = [], 0
        for i, (w, h, _) in enumerate(levels):
            encoded.append(_encode_level(psm, width, height, i, w, h, indices[start:start + w * h]))
            start += w * h
        palette_bytes = _encode_palette(psm, palette)
    texels = b"".join(encoded)
    if sampler is None:
        sampler = DEFAULT_SAMPLER if len(levels) == 1 else 0x9F800000  # LINEAR_MIPMAP_NEAREST, K = -8
    flags = (sampler & ~0x1FFF) | colors

    list_block = buf.blocks.pop()
    assert len(buf.blocks) == buf.texture_list
    h_palette = 0
    if palette_bytes:
        buf.blocks.append(Block(_pad16(palette_bytes)))
        h_palette = len(buf.blocks) - 1
    buf.blocks.append(Block(_pad16(texels)))
    h_texels = len(buf.blocks) - 1
    fields = {
        "m_usSizeX": width, "m_usSizeY": height, "m_fOffsetX": 0.0, "m_fOffsetY": 0.0,
        "m_fMoveSpeedX": 0.0, "m_fMoveSpeedY": 0.0, "m_szName": name, "m_pUserData": h_texels,
        "m_pAnimData": 0, "m_Format": zpf, "m_dwDataSize": len(texels), "m_fScaleFactor": 1.0,
        "m_lTextureId": texture_id, "m_lDrawEntryId": 0, "m_lFlags": flags,
        "m_lOffsetPaletteData": h_palette, "m_lOffsetTextureData": h_texels,
        "m_lMaterialDescription": material, "m_lMipLevels": len(levels), "m_lPad0": 0, "m_lPad1": 0,
        "m_lPad2": 0, "m_lPad2_0": 0, "m_lPad2_1": 0,
    }
    buf.blocks.append(Block(pack_record(fields)))
    h_record = len(buf.blocks) - 1
    count = struct.unpack_from("<I", list_block.data, 0)[0]
    handles = list(struct.unpack_from(f"<{count}I", list_block.data, 4)) + [h_record]
    buf.blocks.append(Block(_pad16(struct.pack(f"<{len(handles) + 1}I", len(handles), *handles)), list_block.refs, list_block.pad))
    buf.texture_list = len(buf.blocks) - 1
    return texture_id


def decode(buf, texture_id):
    """Decodes a texture of the buffer with tex_dump's reader: (psm, levels)."""
    data = write(buf)
    for t in tex_dump.parse_texture_buffer(data):
        if t["id"] == texture_id:
            psm, _, levels = tex_dump.decode_texture(data, t)
            return psm, levels
    raise KeyError(texture_id)


def handles_by_id(buf):
    """{m_lTextureId: record handle}."""
    return {record(buf, h)["m_lTextureId"]: h for _, h in buf.records() if h}


def images(buf, texture_ids):
    """{texture id: (width, height, rgba)} of the top level of each texture, decoded in one pass."""
    data = write(buf)
    wanted = set(texture_ids)
    out = {}
    for t in tex_dump.parse_texture_buffer(data):
        if t["id"] in wanted:
            _, _, levels = tex_dump.decode_texture(data, t)
            level = levels[0]
            out[t["id"]] = (level["width"], level["height"], bytes(level["rgba"]))
    missing = wanted - set(out)
    if missing:
        raise KeyError(f"textures {sorted(missing)} are not in the buffer")
    return out


def _users(buf, field, handle):
    """How many texture records point their `field` at a block (a block's lRefCount counts
    other things: shared blocks are those two records name)."""
    return sum(1 for _, h in buf.records() if h and record(buf, h)[field] == handle)


def replace_texels(buf, texture_id, rgba):
    """Re-encodes a texture in place: same size, format and record, new texels (and palette).

    The texel and palette blocks keep their handles and lengths, so nothing else in the
    scene moves: the front-end scenes and the menus use this to put our pictures in the
    disc's picture slots (docs/modding/levels/front-end-scenes.md). One mip level only."""
    handle = handles_by_id(buf)[texture_id]
    fields = record(buf, handle)
    width, height = fields["m_usSizeX"], fields["m_usSizeY"]
    if len(rgba) != width * height * 4:
        raise ValueError(f"texture {texture_id}: rgba is not {width} x {height}")
    psm, colors = {ZPF8888: (tex_dump.PSMCT32, 0), ZPFP256: (tex_dump.PSMT8, 256),
                   ZPFP16: (tex_dump.PSMT4, 16)}[fields["m_Format"]]
    levels = _mip_chain(rgba, width, height, max(1, fields["m_lMipLevels"]))
    if len(levels) != max(1, fields["m_lMipLevels"]):
        raise ValueError(f"texture {texture_id}: {fields['m_lMipLevels']} mip levels cannot be rebuilt")
    if psm == tex_dump.PSMCT32:
        texels = b"".join(_encode_level(psm, width, height, i, w, h, px) for i, (w, h, px) in enumerate(levels))
    else:
        palette, indices = _quantise(b"".join(px for _, _, px in levels), colors)
        encoded, start = [], 0
        for i, (w, h, _) in enumerate(levels):
            encoded.append(_encode_level(psm, width, height, i, w, h, indices[start:start + w * h]))
            start += w * h
        texels = b"".join(encoded)
        old = buf.blocks[fields["m_lOffsetPaletteData"]]
        new = _encode_palette(psm, palette)
        if len(new) > len(old.data) or _users(buf, "m_lOffsetPaletteData", fields["m_lOffsetPaletteData"]) != 1:
            raise ValueError(f"texture {texture_id}: palette block cannot be replaced in place")
        old.data = new + old.data[len(new):]
    block = buf.blocks[fields["m_lOffsetTextureData"]]
    if len(texels) > len(block.data) or _users(buf, "m_lOffsetTextureData", fields["m_lOffsetTextureData"]) != 1:
        raise ValueError(f"texture {texture_id}: texel block cannot be replaced in place")
    block.data = texels + block.data[len(texels):]


# ---------------------------------------------------------------------------
# Command line

def corpus_files(corpus):
    return sorted(glob.glob(os.path.join(corpus, "**", "*.TEX"), recursive=True))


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


def cmd_list(path):
    buf = parse(open(path, "rb").read())
    for index, handle in buf.records():
        r = record(buf, handle)
        print(f"{index:4} id {r['m_lTextureId']:4} {r['m_usSizeX']:4}x{r['m_usSizeY']:<4} fmt {r['m_Format']}"
              f" mips {r['m_lMipLevels']} flags {r['m_lFlags']:#010x} {r['m_szName']}")


def _test_image(width, height, colours):
    out = bytearray()
    for y in range(height):
        for x in range(width):
            if colours <= 256:
                c = (x * 7 + y * 13 + (x // 8) * (y // 8)) % colours
                out += bytes((c, 255 - c, (c * 37) & 255, 255 if c % 3 else 128))
            else:
                out += bytes((x * 255 // (width - 1), y * 255 // (height - 1), (x ^ y) & 255, 255 - (x & 0x3f)))
    return bytes(out)


def selftest(path):
    """Adds textures of every format and several sizes, then decodes them with tex_dump."""
    data = open(path, "rb").read()
    buf = parse(data)
    before = len(buf.blocks) - 1
    cases = [("rgba32", 64, 32, 1 << 24), ("rgba32", 256, 256, 1 << 24), ("p8", 128, 64, 256),
             ("p8", 8, 8, 256), ("p8", 32, 16, 200), ("p4", 64, 128, 16), ("p4", 16, 8, 16), ("p4", 256, 8, 12),
             ("p8", 256, 128, 1 << 24)]
    added = []
    for fmt, w, h, colours in cases:
        rgba = _test_image(w, h, colours)
        added.append((add_texture(buf, rgba, w, h, f"new/{fmt}_{w}x{h}.tga", fmt), fmt, w, h, rgba, colours))
    out = write(buf)
    again = parse(out)
    assert write(again) == out
    assert again.blocks[:before] == buf.blocks[:before]
    for texture_id, fmt, w, h, rgba, colours in added:
        psm, levels = decode(again, texture_id)
        got = levels[0]["rgba"]
        exact = got == rgba
        worst = max(abs(a - b) for a, b in zip(got, rgba))
        print(f"id {texture_id}: {fmt} {w}x{h} psm {psm:#x} swizzled {levels[0]['swizzled']}:"
              f" {'exact' if exact else f'max channel error {worst}'}")
        if colours <= {"rgba32": 1 << 24, "p8": 256, "p4": 16}[fmt]:
            assert exact, "lossless case decoded differently"
    rgba = _test_image(64, 64, 1 << 24)
    chain = _mip_chain(rgba, 64, 64, 3)
    mip_id = add_texture(buf, rgba, 64, 64, "new/mips.tga", "rgba32", mips=3)
    psm, levels = decode(parse(write(buf)), mip_id)
    assert [lv["rgba"] for lv in levels] == [px for _, _, px in chain]
    print(f"id {mip_id}: rgba32 64x64 with {len(levels)} mip levels: every level exact")
    added.append(mip_id)
    print(f"{len(added)} textures added, buffer grew by {len(write(buf)) - len(data)} bytes; existing blocks unchanged")
    return True


def main(argv):
    if len(argv) >= 2 and argv[0] == "roundtrip":
        return 0 if cmd_roundtrip(argv[1]) else 1
    if len(argv) >= 2 and argv[0] == "list":
        cmd_list(argv[1])
        return 0
    if len(argv) >= 2 and argv[0] == "selftest":
        return 0 if selftest(argv[1]) else 1
    print(__doc__)
    return 2


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
