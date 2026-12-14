"""Scene animation archive (`.ANM`): a CHUNKFILE tree holding the scene's animations.

`ZEngineDataBase::AllocSequence` loads the member whole into `m_pPackedAnims`
(src/engine/enginedata/enginedatabase.cpp, `GetAnimsData`) and, once the geoms are in,
hands child 4 to `Animation::Manager::LoadDataBlock` (src/engine/animation/animation.cpp).
The other children are read in place: 5 is not read by the PS2 code, 6 are the per-model
animation variation buffers (`ZLNKOBJ::LoadAnimVariationsBuffer`,
src/engine/geomsextend/zlnkobj.cpp), 7 is the template name table
(`ZAnimTemplatesNames::Init`, src/engine/zstdlib/zanimfile.cpp), 8 and 9 the meta keys
and their strings (`LoadDataBlock`). docs/internals/formats/anm.md describes it all.

`parse` builds the chunk tree (`CHUNKFILE`, src/engine/zstdlib/chunk.h) and decodes
chunk 4 into `AnimationDatabase`; `write` rebuilds every size and offset.

    python -I tools/port/scene/anm.py roundtrip build/scene-corpus
    python -I tools/port/scene/anm.py list FILE.ANM
    python -I tools/port/scene/anm.py selftest FILE.ANM
"""
import glob
import os
import struct
import sys
from dataclasses import dataclass, field

_HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(_HERE))))

from tools.port.scene.binary import Reader, Writer  # noqa: E402

# CHUNKFILE::EType: the top two bits of m_lTotalSize.
PLAIN = 0x00000000
DATA_PIECES = 0x40000000
CHILD_CHUNKS = 0x80000000
CHILD_CHUNKS_AND_DATA = 0xC0000000
TYPE_MASK = 0xC0000000
SIZE_MASK = 0x3FFFFFFF

ROOT_NAME = 0x00414E4D          # the multi-character constant 'ANM' (the bytes 4d 4e 41 00)
CHUNK_ANIMATIONS = 4            # Animation::Manager::LoadDataBlock
CHUNK_COLLECTION = 5            # "anmcol:animationdatabase#<name>", not read on the PS2
CHUNK_VARIATIONS = 6            # ZLNKOBJ::LoadAnimVariationsBuffer
CHUNK_TEMPLATES = 7             # ZAnimTemplatesNames
CHUNK_META_KEYS = 8             # Manager::m_pMetaKeyData (ZMetaKey records)
CHUNK_META_STRINGS = 9          # Manager::m_pMetaKeyDataStrings

# Animation::Header (src/engine/animation/animation.h); m_Name is a pointer the loader
# fills from the name list, so the file holds a placeholder word there.
HEADER = struct.Struct("<4h2i5if3fii I")
HEADER_FIELDS = ("m_States", "m_OrgStartFrame", "m_Frames", "m_RealFPS", "m_Mask", "m_Size",
                 "m_StateOffset", "m_QuatOffset", "m_GroundOffset", "m_MetaDataOffset", "m_PoseDataOffset",
                 "m_BlendFrames", "m_CycleDist0", "m_CycleDist1", "m_CycleDist2", "m_OldControl",
                 "m_SoundIndex", "m_Name")
assert HEADER.size == 0x40
MANAGER_WORDS = ("m_Animcount", "m_Pos", "m_BoneNames.m_Size", "m_AnimNames.m_Size", "m_PoseNames.m_Size",
                 "m_BoneNames.m_Count", "m_AnimNames.m_Count", "m_PoseNames.m_Count", "m_SizeUncompressed",
                 "m_StateSize", "m_HumanQuatSize", "m_QuatSize", "m_PoseSize")


@dataclass
class Chunk:
    name: int
    kind: int                      # PLAIN, DATA_PIECES, CHILD_CHUNKS or CHILD_CHUNKS_AND_DATA
    data: bytes = b""              # the chunk's own data (after the children)
    children: list = field(default_factory=list)
    pieces: list = field(default_factory=list)   # PieceSizes of a DATA_PIECES chunk

    def find(self, name):
        return next((c for c in self.children if c.name == name), None)


def _parse_chunk(data, pos):
    name, total = struct.unpack_from("<II", data, pos)
    kind, size = total & TYPE_MASK, total & SIZE_MASK
    end = pos + size
    if kind == PLAIN:
        return Chunk(name, kind, data[pos + 8:end]), end
    if kind == CHILD_CHUNKS:
        offset, count = struct.unpack_from("<II", data, pos + 8)
        first = pos + 16
        pieces = []
    elif kind == DATA_PIECES:
        offset, count = struct.unpack_from("<II", data, pos + 8)
        pieces = list(struct.unpack_from(f"<{count}I", data, pos + 16))
        if offset != 16 + 4 * count:
            raise ValueError(f"data pieces chunk at {pos:#x} has its data at {offset:#x}")
        return Chunk(name, kind, data[pos + offset:end], [], pieces), end
    else:
        offset, count, npieces = struct.unpack_from("<III", data, pos + 8)
        pieces = list(struct.unpack_from(f"<{npieces}I", data, pos + 20))
        first = pos + 20 + 4 * npieces
    children = []
    p = first
    for _ in range(count):
        child, p = _parse_chunk(data, p)
        children.append(child)
    if p != pos + offset:
        raise ValueError(f"chunk at {pos:#x}: children end at {p:#x}, data at {pos + offset:#x}")
    return Chunk(name, kind, data[pos + offset:end], children, pieces), end


def _write_chunk(chunk):
    if chunk.kind == PLAIN:
        return struct.pack("<II", chunk.name, PLAIN | (8 + len(chunk.data))) + chunk.data
    if chunk.kind == DATA_PIECES:
        header = 16 + 4 * len(chunk.pieces)
        size = header + len(chunk.data)
        return (struct.pack("<IIII", chunk.name, DATA_PIECES | size, header, len(chunk.pieces))
                + struct.pack(f"<{len(chunk.pieces)}I", *chunk.pieces) + chunk.data)
    body = b"".join(_write_chunk(c) for c in chunk.children)
    if chunk.kind == CHILD_CHUNKS:
        head = 16
        offset = head + len(body)
        size = offset + len(chunk.data)
        return struct.pack("<IIII", chunk.name, CHILD_CHUNKS | size, offset, len(chunk.children)) + body + chunk.data
    head = 20 + 4 * len(chunk.pieces)
    offset = head + len(body)
    size = offset + len(chunk.data)
    return (struct.pack("<IIIII", chunk.name, CHILD_CHUNKS_AND_DATA | size, offset, len(chunk.children),
                        len(chunk.pieces)) + struct.pack(f"<{len(chunk.pieces)}I", *chunk.pieces) + body + chunk.data)


# ---------------------------------------------------------------------------
# Chunk 4: the Animation::Manager data block

@dataclass
class AnimationDatabase:
    counts: dict                  # the 13 leading words, by Manager member name
    headers: list                 # Animation::Header dicts, m_Name resolved to the string
    data: bytes                   # m_Data: the packed state/quat/ground/pose/meta streams
    bone_names: list
    anim_names: list
    pose_names: list
    name_padding: dict = field(default_factory=dict)  # zero bytes after each list's m_Count names
    tail: bytes = b""             # bytes after the name lists


def _names(blob, count):
    """The first count NUL-terminated names and the number of zero bytes after them."""
    names, p = [], 0
    for _ in range(count):
        q = blob.index(b"\0", p)
        names.append(blob[p:q].decode("latin-1"))
        p = q + 1
    if blob[p:].strip(b"\0"):
        raise ValueError("name list padding is not zero")
    return names, len(blob) - p


def _blob(names):
    return b"".join(n.encode("latin-1") + b"\0" for n in names)


def parse_database(data):
    r = Reader(data)
    counts = dict(zip(MANAGER_WORDS, r.unpack("13i")))
    headers = []
    for _ in range(counts["m_Animcount"]):
        headers.append(dict(zip(HEADER_FIELDS, HEADER.unpack(r.read(HEADER.size)))))
    blob = r.read(counts["m_Pos"])
    padding = {}
    lists = []
    for key in ("m_BoneNames", "m_AnimNames", "m_PoseNames"):
        names, padding[key] = _names(r.read(counts[key + ".m_Size"]), counts[key + ".m_Count"])
        lists.append(names)
    tail = data[r.tell():]
    for header, name in zip(headers, lists[1]):
        header["name"] = name
    return AnimationDatabase(counts, headers, blob, *lists, padding, tail)


def write_database(db):
    w = Writer()
    counts = dict(db.counts)
    counts["m_Animcount"] = len(db.headers)
    counts["m_Pos"] = len(db.data)
    for key, names in (("m_BoneNames", db.bone_names), ("m_AnimNames", db.anim_names), ("m_PoseNames", db.pose_names)):
        counts[key + ".m_Size"] = len(_blob(names)) + db.name_padding.get(key, 0)
        counts[key + ".m_Count"] = len(names)
    w.pack("13i", *(counts[k] for k in MANAGER_WORDS))
    for header in db.headers:
        w.write(HEADER.pack(*(header[k] for k in HEADER_FIELDS)))
    w.write(db.data)
    for key, names in (("m_BoneNames", db.bone_names), ("m_AnimNames", db.anim_names), ("m_PoseNames", db.pose_names)):
        w.write(_blob(names) + bytes(db.name_padding.get(key, 0)))
    w.write(db.tail)
    return w.getvalue()


@dataclass
class AnimationFile:
    root: Chunk
    database: AnimationDatabase = None   # decoded chunk 4; written back in its place


def parse(data):
    root, end = _parse_chunk(data, 0)
    if end != len(data):
        raise ValueError(f"root chunk ends at {end:#x}, file at {len(data):#x}")
    anims = root.find(CHUNK_ANIMATIONS)
    db = parse_database(anims.data) if anims else None
    if db is not None and write_database(db) != anims.data:
        raise ValueError("animation data block does not rebuild")
    return AnimationFile(root, db)


def write(anm):
    if anm.database is not None:
        anm.root.find(CHUNK_ANIMATIONS).data = write_database(anm.database)
    return _write_chunk(anm.root)


# ---------------------------------------------------------------------------
# Variation buffers (chunk 6) and templates (chunk 7)

def variation_name(chunk):
    return chunk.data[:chunk.data.index(b"\0")].decode("latin-1")


def variation_buffer(chunk):
    """The ZAnimVariationBuffer after the 4-byte aligned name: (lists, anim list).

    lists: per variation, [(iFlags, animation index)...] ending with the iFlags == 0 pair.
    The anim list maps a template id to a byte offset of its list in this buffer, or -1.
    """
    size = (len(variation_name(chunk)) + 1 + 3) & ~3
    buf = chunk.data[size:]
    count = struct.unpack_from("<i", buf, 0)[0]
    p = 4
    lists = []
    for _ in range(count):
        pairs = []
        while True:
            flags, offset = struct.unpack_from("<Ii", buf, p)
            p += 8
            pairs.append((flags, offset))
            if flags == 0:
                break
        lists.append(pairs)
    # FindAnimListStart points m_pAnimList at the iOffset slot of the pair after the
    # last list, so one word (an iFlags slot) sits between the lists and the anim list.
    gap = buf[p:p + 4]
    n = struct.unpack_from("<i", buf, p + 4)[0]
    anim_list = list(struct.unpack_from(f"<{n}i", buf, p + 8))
    return lists, gap, anim_list, buf[p + 8 + 4 * n:]


def pack_variation(chunk, lists, gap, anim_list, rest=b""):
    """Rebuilds a chunk 6 body from variation_buffer's pieces (name kept)."""
    name = variation_name(chunk).encode("latin-1") + b"\0"
    name += bytes(-len(name) % 4)
    body = struct.pack("<i", len(lists))
    for pairs in lists:
        for flags, offset in pairs:
            body += struct.pack("<Ii", flags, offset)
    body += gap + struct.pack(f"<i{len(anim_list)}i", len(anim_list), *anim_list) + rest
    return name + body


def list_offsets(lists):
    """Byte offset of each pair list from the buffer start (after the count word)."""
    offsets, p = [], 4
    for pairs in lists:
        offsets.append(p)
        p += 8 * len(pairs)
    return offsets


def subset(anm, keep):
    """Keeps only the animations in `keep`: indices, or full names (a name keeps every
    header with it; 13 scenes list one name, "extra", several times).

    Headers and names of the others are dropped and every animation index in the
    variation buffers (chunk 6) is renumbered; a variation list that names a dropped
    animation is removed and the template entries that pointed at it become -1. The
    stream blob m_Data is kept whole, since a header's streams are not one contiguous
    range (docs/internals/formats/anm.md, Unknown); headers keep their offsets into it. Chunk 5,
    which the PS2 never reads, is rewritten as the flattened pair indices.
    Returns the old-to-new index map.
    """
    keep = set(keep)
    db = anm.database
    remap = {}
    headers, names = [], []
    for index, header in enumerate(db.headers):
        if index in keep or header["name"] in keep:
            remap[index] = len(headers)
            headers.append(header)
            names.append(header["name"])
    missing = {k for k in keep if isinstance(k, str)} - set(names)
    if missing:
        raise KeyError(f"no such animations: {sorted(missing)[:5]}")
    db.headers, db.anim_names = headers, names
    collections = {c.data.split(b"\0")[0]: c for c in anm.root.children if c.name == CHUNK_COLLECTION}
    for chunk in anm.root.children:
        if chunk.name != CHUNK_VARIATIONS:
            continue
        lists, gap, anim_list, rest = variation_buffer(chunk)
        old_offsets = list_offsets(lists)
        kept_lists, moved = [], {}
        for pairs, old in zip(lists, old_offsets):
            if all(o in remap for _, o in pairs):
                moved[old] = len(kept_lists)
                kept_lists.append([(f, remap[o]) for f, o in pairs])
        new_offsets = list_offsets(kept_lists)
        anim_list = [new_offsets[moved[o]] if o in moved else -1 for o in anim_list]
        chunk.data = pack_variation(chunk, kept_lists, gap, anim_list, rest)
        col = collections.get(chunk.data.split(b"\0")[0])
        if col is not None and col.children:
            flat = [o for pairs in kept_lists for _, o in pairs]
            col.children[0].name = len(flat)
            col.children[0].data = struct.pack(f"<{len(flat)}i", *flat)
    return remap


def templates(chunk):
    """ZAnimTemplatesNames: sorted (name, template id) pairs."""
    data = chunk.data
    count = struct.unpack_from("<i", data, 0)[0]
    names = data[4 + 8 * count:]
    out = []
    for i in range(count):
        offset, template = struct.unpack_from("<ii", data, 4 + 8 * i)
        out.append((names[offset:names.index(b"\0", offset)].decode("latin-1"), template))
    return out


# ---------------------------------------------------------------------------
# Command line

def corpus_files(corpus):
    return sorted(glob.glob(os.path.join(corpus, "**", "*.ANM"), recursive=True))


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
    anm = parse(open(path, "rb").read())
    kinds = {}
    for c in anm.root.children:
        kinds[c.name] = kinds.get(c.name, 0) + 1
    print("children:", kinds)
    db = anm.database
    print(f"{len(db.headers)} animations, {len(db.data)} bytes of streams, {len(db.bone_names)} bones,"
          f" {len(db.pose_names)} poses; counts {db.counts}")
    for h in db.headers:
        print(f"  {h['name']:48} frames {h['m_Frames']:4} fps {h['m_RealFPS']:3} mask {h['m_Mask']:#06x}"
              f" size {h['m_Size']:7} sound {h['m_SoundIndex']:#x}")


def _resolve(anm):
    """{(variation name, template id): [(flags, animation index)...] or None}."""
    out = {}
    for chunk in anm.root.children:
        if chunk.name != CHUNK_VARIATIONS:
            continue
        lists, gap, anim_list, rest = variation_buffer(chunk)
        by_offset = dict(zip(list_offsets(lists), lists))
        for template, offset in enumerate(anim_list):
            out[(variation_name(chunk), template)] = by_offset.get(offset)
    return out


def selftest(path):
    data = open(path, "rb").read()
    anm = parse(data)
    # The variation buffers rebuild from their parsed form and every template entry is a list start or -1.
    for chunk in anm.root.children:
        if chunk.name == CHUNK_VARIATIONS:
            lists, gap, anim_list, rest = variation_buffer(chunk)
            assert pack_variation(chunk, lists, gap, anim_list, rest) == chunk.data
            starts = set(list_offsets(lists))
            assert all(o == -1 or o in starts for o in anim_list)
    before = _resolve(anm)
    old_headers = [dict(h) for h in anm.database.headers]
    indices = list(range(0, len(old_headers), 2))
    remap = subset(anm, indices)
    out = write(anm)
    again = parse(out)
    assert write(again) == out
    assert again.database.headers == [old_headers[i] for i in indices]
    after = _resolve(again)
    same = lost = 0
    for key, value in before.items():
        if value is not None and all(o in remap for _, o in value):
            assert after[key] == [(f, remap[o]) for f, o in value], key
            same += 1
        else:
            assert after[key] is None, key
            lost += value is not None
    print(f"kept {len(indices)} of {len(old_headers)} animations: {same} template entries resolve to the same"
          f" animations, {lost} now -1; {len(data)} -> {len(out)} bytes")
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
