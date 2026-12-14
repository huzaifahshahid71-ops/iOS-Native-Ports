"""Scene static buffer (`.BUF`): the blob heap the other members point into.

`ZEngineDataBase::AllocSequence` loads the member whole (`GetStaticData`) and
keeps it for the life of the scene as `m_pStaticBuffer`; nothing walks it.
Every use is an offset from somewhere else: geom names and extra init data
from `.GMS` records, the material description database, weapon prim table,
excluded animation names and physics data from the `.GMS` header, and many
property values in the `.PRP` (room exits, crowd setup, animation keys...).
docs/internals/formats/buf.md describes the blocks.

The file is a 16-byte magic followed by blocks, each starting on a 16-byte
boundary. `parse_with_context(data, path)` reads the scene's `.GMS` next to
the file, splits the buffer at every offset the GMS names and decodes those
blocks; the bytes between a decoded block and the next known offset stay as
an `unknown` block (mostly data the PRP points at). `parse(data)` without the
GMS returns the magic and one unknown block. `write` concatenates the blocks,
so offsets are preserved as long as block sizes are.

`BufBuilder` lays out a new buffer and returns the offset of each block, for
writing a new scene.

    python -I tools/port/scene/buf.py info FILE.BUF
"""
from dataclasses import dataclass, field
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))))

from tools.port.scene.binary import Reader, Writer  # noqa: E402
from tools.port.scene.small import parse_chunkfile, write_chunkfile  # noqa: E402

MAGIC = b"0123456789abcdef"   # offset 0 is never a valid reference
ALIGN = 16
STRING_FILL = 0xCD            # the material database pads its strings with heap fill


# --- block payloads --------------------------------------------------------

@dataclass
class WeaponPrims:
    """ZHM3GameData::InitWeaponHandles: three tables of (prim handle, hash 0, hash 1).

    `total` lists every weapon and ammo prim of the scene, `used` the ones the
    level places, `big` the ones NoHitmanBigWeaponsPurge keeps. PurgePrimBuffer
    frees the prims of `total` that are not used and not in the loadout.
    """
    total: list
    used: list
    big: list


@dataclass
class MaterialDB:
    """BS_Runtime::ZMaterialDescriptionDB bytestream (materialdescriptiondb.h).

    All internal references are offsets from the start of the block. `layout`
    records where each part sits so the writer can reproduce the original;
    `MaterialDB.canonical()` drops it and the writer lays the parts out in the
    order the disc uses.
    """
    materials: list             # SMaterialDef: (name string id, material id)
    properties: list            # SPropertyDef: (name string id, EPropertyType, offset, enum index or -1)
    enums: list                 # SEnumDef: (name string id, [(value name string id, index), ...])
    material_size: int          # m_MaterialSize: bytes per material in material_data
    material_data: bytes        # ZStream: material_size bytes per material, in material id order
    strings: list               # ZStringDB entries in id order
    string_pad: list = None     # bytes after each string's terminator (to the next 4-byte boundary)
    layout: dict = None         # original offsets when they differ from the canonical layout

    def string(self, string_id):
        return self.strings[string_id]

    def value(self, material_id, prop, enum_index=None):
        """The 4 raw bytes GetProperty_ returns for a material (1-based id) and property index."""
        name, ptype, offset, enum = self.properties[prop]
        base = self.material_size * (material_id - 1) + offset
        if enum == -1:
            return self.material_data[base:base + 4]
        stride = struct.unpack_from("<i", self.material_data, base)[0]
        at = base + 4 + stride * (enum_index or 0)
        return self.material_data[at:at + 4]


@dataclass
class Block:
    """One block of the buffer: its decoded value and the bytes after it.

    kind is one of 'magic', 'name', 'ex_data', 'material_db', 'weapon_prims',
    'excluded_anim_names', 'physics', 'unknown'. `trailing` is the padding
    up to the next 16-byte boundary (zero for names, 0xcd or 0xcc fill
    elsewhere).
    """
    kind: str
    value: object
    trailing: bytes = b""
    offset: int = None          # where parse found it; informational


@dataclass
class StaticBuffer:
    blocks: list = field(default_factory=list)

    def offsets(self):
        """Offset of each block as write() lays them out."""
        result, pos = [], 0
        for block in self.blocks:
            result.append(pos)
            pos += len(_encode(block)) + len(block.trailing)
        return result


# --- decoding --------------------------------------------------------------

def _decode_name(data, offset):
    end = data.index(b"\0", offset)
    return data[offset:end].decode("latin-1"), end + 1 - offset


def _decode_weapon_prims(data, offset):
    r = Reader(data, offset)
    tables = []
    for _ in range(3):
        tables.append([r.unpack("3I") for _ in range(r.u32())])
    return WeaponPrims(*tables), r.tell() - offset


def _decode_excluded(data, offset):
    r = Reader(data, offset)
    names = []
    for _ in range(r.u32()):
        length = r.u8()
        names.append(r.read(length).decode("latin-1"))
    return names, r.tell() - offset


def _decode_material_db(data, offset):
    def word(at):
        return struct.unpack_from("<i", data, offset + at)[0]

    mat_off, prop_off, enum_off, material_size, strdb_off, matdata_off = struct.unpack_from("<6i", data, offset)
    materials = [struct.unpack_from("<ii", data, offset + mat_off + 4 + 8 * i) for i in range(word(mat_off))]
    properties = [struct.unpack_from("<iiii", data, offset + prop_off + 4 + 16 * i) for i in range(word(prop_off))]
    enums, value_offs = [], []
    for i in range(word(enum_off)):
        name, values_off = struct.unpack_from("<ii", data, offset + enum_off + 4 + 8 * i)
        values = [struct.unpack_from("<ii", data, offset + values_off + 4 + 8 * k) for k in range(word(values_off))]
        enums.append((name, values))
        value_offs.append(values_off)
    n_strings = word(strdb_off)
    string_offs = list(struct.unpack_from(f"<{n_strings}i", data, offset + strdb_off + 4))
    strings, pads = [], []
    end = strdb_off + 4 + 4 * n_strings
    for k, s in enumerate(string_offs):
        stop = data.index(b"\0", offset + s)
        strings.append(data[offset + s:stop].decode("latin-1"))
        nxt = string_offs[k + 1] if k + 1 < n_strings else (stop + 1 - offset + 3) // 4 * 4
        pads.append(bytes(data[stop + 1:offset + nxt]))
        end = max(end, nxt)
    material_data = bytes(data[offset + matdata_off:offset + matdata_off + material_size * len(materials)])
    db = MaterialDB(materials=materials, properties=properties, enums=enums, material_size=material_size,
                    material_data=material_data, strings=strings, string_pad=pads)
    layout = {"root": (mat_off, prop_off, enum_off, strdb_off, matdata_off), "values": value_offs,
              "strings": string_offs}
    if _material_layout(db) != layout:
        db.layout = layout
    return db, end


def _material_layout(db):
    """Offsets of each part in the order the disc uses: root, materials,
    properties, enums, material data, each enum's values, string table, strings."""
    pos = 0x18
    mat_off = pos
    pos += 4 + 8 * len(db.materials)
    prop_off = pos
    pos += 4 + 16 * len(db.properties)
    enum_off = pos
    pos += 4 + 8 * len(db.enums)
    matdata_off = pos
    pos += len(db.material_data)
    value_offs = []
    for _, values in db.enums:
        value_offs.append(pos)
        pos += 4 + 8 * len(values)
    strdb_off = pos
    pos += 4 + 4 * len(db.strings)
    string_offs = []
    for k, s in enumerate(db.strings):
        string_offs.append(pos)
        pad = db.string_pad[k] if db.string_pad else _string_pad(s)
        pos += len(s.encode("latin-1")) + 1 + len(pad)
    return {"root": (mat_off, prop_off, enum_off, strdb_off, matdata_off), "values": value_offs,
            "strings": string_offs}


def _string_pad(text):
    n = len(text.encode("latin-1")) + 1
    return bytes([STRING_FILL]) * ((-n) % 4)


def _encode_material_db(db):
    layout = db.layout or _material_layout(db)
    mat_off, prop_off, enum_off, strdb_off, matdata_off = layout["root"]
    parts = [(0, struct.pack("<6i", mat_off, prop_off, enum_off, db.material_size, strdb_off, matdata_off))]
    w = Writer()
    w.u32(len(db.materials))
    for m in db.materials:
        w.pack("ii", *m)
    parts.append((mat_off, w.getvalue()))
    w = Writer()
    w.u32(len(db.properties))
    for p in db.properties:
        w.pack("iiii", *p)
    parts.append((prop_off, w.getvalue()))
    w = Writer()
    w.u32(len(db.enums))
    for (name, _), values_off in zip(db.enums, layout["values"]):
        w.pack("ii", name, values_off)
    parts.append((enum_off, w.getvalue()))
    parts.append((matdata_off, db.material_data))
    for (_, values), values_off in zip(db.enums, layout["values"]):
        w = Writer()
        w.u32(len(values))
        for v in values:
            w.pack("ii", *v)
        parts.append((values_off, w.getvalue()))
    w = Writer()
    w.u32(len(db.strings))
    for s in layout["strings"]:
        w.i32(s)
    parts.append((strdb_off, w.getvalue()))
    for k, (s, at) in enumerate(zip(db.strings, layout["strings"])):
        pad = db.string_pad[k] if db.string_pad else _string_pad(s)
        parts.append((at, s.encode("latin-1") + b"\0" + pad))
    size = max(at + len(b) for at, b in parts)
    out = bytearray([STRING_FILL]) * size
    for at, b in parts:
        out[at:at + len(b)] = b
    return bytes(out)


def _encode(block):
    kind, value = block.kind, block.value
    if kind == "magic":
        return value
    if kind == "name":
        return value.encode("latin-1") + b"\0"
    if kind == "ex_data":
        return write_chunkfile(value)
    if kind == "weapon_prims":
        w = Writer()
        for table in (value.total, value.used, value.big):
            w.u32(len(table))
            for row in table:
                w.pack("3I", *row)
        return w.getvalue()
    if kind == "excluded_anim_names":
        w = Writer()
        w.u32(len(value))
        for name in value:
            raw = name.encode("latin-1")
            w.u8(len(raw))
            w.write(raw)
        return w.getvalue()
    if kind == "material_db":
        return _encode_material_db(value)
    if kind in ("physics", "unknown"):
        return value
    raise ValueError(f"unknown block kind {kind}")


# --- parse / write ---------------------------------------------------------

def gms_references(gms):
    """{BUF offset: kind} for every offset a parsed GeomList names."""
    refs = {}
    for geom in gms.geoms:
        refs.setdefault(geom.name_offset, "name")
        if geom.ex_data:
            refs[geom.ex_data] = "ex_data"
    if gms.material_desc_offset:
        refs[gms.material_desc_offset] = "material_db"
    if gms.weapon_prims_offset:
        refs[gms.weapon_prims_offset] = "weapon_prims"
    if gms.excluded_anim_names_offset:
        refs[gms.excluded_anim_names_offset] = "excluded_anim_names"
    if gms.physics_data_offset not in (0, 0xFFFFFFFF):
        refs[gms.physics_data_offset] = "physics"
    return refs


DECODERS = {
    "name": _decode_name,
    "ex_data": parse_chunkfile,
    "weapon_prims": _decode_weapon_prims,
    "excluded_anim_names": _decode_excluded,
    "material_db": _decode_material_db,
}


def _is_padding(chunk):
    return len(chunk) < ALIGN and len(set(chunk)) <= 1


def parse(data, references=None):
    """Split the buffer at `references` ({offset: kind}); see gms_references."""
    if data[:len(MAGIC)] != MAGIC:
        raise ValueError("BUF does not start with the 0123456789abcdef magic")
    refs = dict(references or {})
    refs.pop(0, None)
    starts = sorted(o for o in refs if len(MAGIC) <= o < len(data))
    blocks = [Block("magic", bytes(MAGIC), offset=0)]
    pos = len(MAGIC)
    bounds = starts + [len(data)]
    for i, start in enumerate([len(MAGIC)] + starts):
        stop = bounds[i]
        if i == 0:
            # bytes between the magic and the first reference
            if stop > pos:
                blocks.append(Block("unknown", bytes(data[pos:stop]), offset=pos))
            pos = stop
            continue
        kind = refs[start]
        decoder = DECODERS.get(kind)
        size = None
        if decoder is not None:
            try:
                value, size = decoder(data, start)
            except (ValueError, struct.error, UnicodeDecodeError):
                size = None
            if size is not None and start + size > stop:
                size = None
        if size is None:
            blocks.append(Block("physics" if kind == "physics" else "unknown", bytes(data[start:stop]), offset=start))
        else:
            block = Block(kind, value, offset=start)
            if _encode(block) != bytes(data[start:start + size]):
                blocks.append(Block("unknown", bytes(data[start:stop]), offset=start))
            else:
                rest = bytes(data[start + size:stop])
                pad_len = min(len(rest), (-(start + size)) % ALIGN)
                block.trailing = rest[:pad_len]
                blocks.append(block)
                if len(rest) > pad_len:
                    blocks.append(Block("unknown", rest[pad_len:], offset=start + size + pad_len))
        pos = stop
    return StaticBuffer(blocks=blocks)


def parse_with_context(data, path):
    """parse() with the references of the `.GMS` next to `path`, when there is one."""
    from tools.port.scene import gms as gms_module
    gms_path = os.path.splitext(path)[0] + ".GMS"
    if not os.path.exists(gms_path):
        return parse(data)
    with open(gms_path, "rb") as f:
        geoms = gms_module.parse(f.read())
    return parse(data, gms_references(geoms))


def write(buf):
    w = Writer()
    for block in buf.blocks:
        w.write(_encode(block))
        w.write(block.trailing)
    return w.getvalue()


# --- building a new buffer ---------------------------------------------------

class BufBuilder:
    """Appends blocks on 16-byte boundaries and returns their offsets.

        b = BufBuilder()
        name = b.add_name("Room01")
        db = b.add_block("material_db", material_db)
        data = write(b.buffer)
    """

    def __init__(self):
        self.buffer = StaticBuffer(blocks=[Block("magic", bytes(MAGIC))])
        self._size = len(MAGIC)
        self._names = {}

    def add_block(self, kind, value, fill=0):
        offset = self._size
        block = Block(kind, value, offset=offset)
        size = len(_encode(block))
        block.trailing = bytes([fill]) * ((-(offset + size)) % ALIGN)
        self.buffer.blocks.append(block)
        self._size += size + len(block.trailing)
        return offset

    def add_name(self, name):
        """Offset of a geom name block; equal names share one block, as on the disc."""
        if name not in self._names:
            self._names[name] = self.add_block("name", name)
        return self._names[name]


# --- survey ------------------------------------------------------------------

def coverage(buf):
    """Bytes per block kind."""
    totals = {}
    for block in buf.blocks:
        size = len(_encode(block)) + len(block.trailing)
        totals[block.kind] = totals.get(block.kind, 0) + size
    return totals


def main(argv):
    if len(argv) == 3 and argv[1] == "info":
        data = open(argv[2], "rb").read()
        buf = parse_with_context(data, argv[2])
        print(f"{len(buf.blocks)} blocks")
        for kind, size in sorted(coverage(buf).items(), key=lambda kv: -kv[1]):
            print(f"  {kind:20s} {size:#10x}")
        return 0
    print(__doc__)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
