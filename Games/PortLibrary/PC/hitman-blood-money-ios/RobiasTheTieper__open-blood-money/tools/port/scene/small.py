"""The small scene members (`.SUP`, `.ZGF`, `.SGD`) and the two containers they use.

`ChunkFile` is the engine's `CHUNKFILE` tree (src/engine/zstdlib/chunk.h); the
`.SUP` member and the files inside a `.ZGF` are chunk files, and so is the
extra init data (`lExData`) that `.GMS` records point at in the `.BUF`.
`PackedChunk` is the `ZPackedDataChunk` wrapper (src/engine/zstdlib/iozip.h)
that `.ZGF` and `.GMS` are stored in. docs/internals/formats/scene-small.md describes all
of them.

Each member module offers `parse(data) -> object` and `write(object) -> bytes`;
`parse_sup`/`write_sup`, `parse_zgf`/`write_zgf` and `parse_sgd`/`write_sgd`
are the per-extension entry points that roundtrip.py uses.
"""
from dataclasses import dataclass, field
import os
import struct
import sys
import zlib

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))))

from tools.port.scene.binary import Reader, Writer  # noqa: E402


# --- CHUNKFILE -------------------------------------------------------------

CHUNK_PLAIN = 0            # data follows the 8-byte header
CHUNK_DATA_PIECES = 1      # TYPE1: DataOffset, NrDataPieces, PieceSizes[]
CHUNK_CHILDREN = 2         # TYPE2: DataOffset, NrChunks, children
CHUNK_CHILDREN_AND_DATA = 3  # TYPE3: DataOffset, NrChunks, NrDataPieces, PieceSizes[], children

SIZE_MASK = 0x3FFFFFFF


def chunk_tag(name):
    """The four-character constant a chunk name stands for ('ZGFT' for b"TFGZ")."""
    raw = struct.pack(">I", name & 0xFFFFFFFF)
    if all(0x20 <= c < 0x7F for c in raw):
        return raw.decode("ascii")
    return None


def chunk_name(tag):
    """Inverse of chunk_tag: the 32-bit name of a four-character constant."""
    return struct.unpack(">I", tag.encode("ascii"))[0]


@dataclass
class ChunkFile:
    """One CHUNKFILE node.

    kind is bits 30-31 of m_lTotalSize. `gap` holds the bytes between the end
    of the header (and children) and DataOffset; the engine never reads them.
    `data` runs from DataOffset to the end of the chunk (Data()/GetFileLen()).
    """
    name: int
    kind: int = CHUNK_PLAIN
    piece_sizes: list = field(default_factory=list)
    children: list = field(default_factory=list)
    gap: bytes = b""
    data: bytes = b""

    @property
    def tag(self):
        return chunk_tag(self.name)

    def find_child(self, name):
        for child in self.children:
            if child.name == name:
                return child
        return None


def parse_chunkfile(data, offset=0):
    """Parses the chunk at `offset`; returns (ChunkFile, size in bytes)."""
    r = Reader(data, offset)
    name, total = r.unpack("II")
    kind = total >> 30
    size = total & SIZE_MASK
    end = offset + size
    if size < 8 or end > len(data):
        raise ValueError(f"chunk at {offset:#x} has size {size:#x} past {len(data):#x}")
    chunk = ChunkFile(name=name, kind=kind)
    if kind == CHUNK_PLAIN:
        chunk.data = bytes(data[offset + 8:end])
        return chunk, size
    data_offset = r.u32()
    nr_children = 0
    nr_pieces = 0
    if kind == CHUNK_DATA_PIECES:
        nr_pieces = r.u32()
    elif kind == CHUNK_CHILDREN:
        nr_children = r.u32()
    else:
        nr_children = r.u32()
        nr_pieces = r.u32()
    chunk.piece_sizes = [r.u32() for _ in range(nr_pieces)]
    if kind == CHUNK_CHILDREN:
        # FirstChild() of a TYPE2 chunk is &Type3.NrDataPieces, offset 16.
        r.seek(offset + 16)
    for _ in range(nr_children):
        child, child_size = parse_chunkfile(data, r.tell())
        chunk.children.append(child)
        r.seek(r.tell() + child_size)
    if offset + data_offset < r.tell() or data_offset > size:
        raise ValueError(f"chunk at {offset:#x}: data offset {data_offset:#x} overlaps its header or children")
    chunk.gap = bytes(data[r.tell():offset + data_offset])
    chunk.data = bytes(data[offset + data_offset:end])
    return chunk, size


def write_chunkfile(chunk):
    w = Writer()
    if chunk.kind == CHUNK_PLAIN:
        w.u32(chunk.name)
        w.u32(8 + len(chunk.data))
        w.write(chunk.data)
        return w.getvalue()
    body = Writer()
    if chunk.kind == CHUNK_DATA_PIECES:
        body.u32(len(chunk.piece_sizes))
    elif chunk.kind == CHUNK_CHILDREN:
        body.u32(len(chunk.children))
    else:
        body.u32(len(chunk.children))
        body.u32(len(chunk.piece_sizes))
    for piece in chunk.piece_sizes:
        body.u32(piece)
    for child in chunk.children:
        body.write(write_chunkfile(child))
    body.write(chunk.gap)
    data_offset = 12 + body.tell()
    size = data_offset + len(chunk.data)
    w.u32(chunk.name)
    w.u32((chunk.kind << 30) | size)
    w.u32(data_offset)
    w.write(body.getvalue())
    w.write(chunk.data)
    return w.getvalue()


# --- ZPackedDataChunk --------------------------------------------------------

@dataclass
class PackedChunk:
    """A ZPackedDataChunk file: raw length, packed length, stored flag, payload.

    A zipped payload is a raw deflate stream (inflateInit2 with -15 window
    bits) followed by the big-endian Adler-32 of the raw bytes: the zlib
    format without its two-byte header. zlib level 6 reproduces every packed
    member on the disc. `packed_length` is the whole file length on the disc;
    None means "compute it".
    """
    payload: bytes
    stored: bool = False
    level: int = 6
    packed_length: int = None
    compressed: bytes = None  # original stream, kept only if recompression differs


def parse_packed(data):
    raw_length, packed_length, stored = struct.unpack_from("<IIB", data)
    body = data[9:]
    if stored:
        payload = bytes(body[:raw_length])
        chunk = PackedChunk(payload=payload, stored=True)
        if len(body) != raw_length:
            chunk.compressed = bytes(body)
    else:
        z = zlib.decompressobj(-15)
        payload = z.decompress(body)
        if len(payload) != raw_length:
            raise ValueError(f"packed chunk inflates to {len(payload):#x}, header says {raw_length:#x}")
        chunk = PackedChunk(payload=payload)
        if _deflate(payload, chunk.level) != bytes(body):
            chunk.compressed = bytes(body)
    if packed_length != len(data):
        chunk.packed_length = packed_length
    return chunk


def _unpack_body(body, stored, raw_length):
    if stored:
        return bytes(body[:raw_length])
    return zlib.decompressobj(-15).decompress(body)


def _deflate(payload, level):
    # zlib.compress gives header + deflate + Adler-32; the engine's stream is
    # the same bytes without the two-byte header.
    return zlib.compress(payload, level)[2:]


def write_packed(chunk):
    if chunk.compressed is not None and _unpack_body(chunk.compressed, chunk.stored, len(chunk.payload)) == chunk.payload:
        body = chunk.compressed
    elif chunk.stored:
        body = chunk.payload
    else:
        body = _deflate(chunk.payload, chunk.level)
    packed_length = chunk.packed_length if chunk.packed_length is not None else 9 + len(body)
    return struct.pack("<IIB", len(chunk.payload), packed_length, 1 if chunk.stored else 0) + body


# --- .SUP ------------------------------------------------------------------

@dataclass
class SceneUp:
    """The `.SUP` member: a CHUNKFILE that DoLoadScene loads and never reads."""
    root: ChunkFile


def parse_sup(data):
    root, size = parse_chunkfile(data)
    if size != len(data):
        raise ValueError(f".SUP chunk is {size:#x} bytes, file is {len(data):#x}")
    return SceneUp(root=root)


def write_sup(sup):
    return write_chunkfile(sup.root)


def default_sup():
    """The 24-byte `.SUP` every scene on the disc carries."""
    return SceneUp(root=ChunkFile(name=0, kind=CHUNK_CHILDREN, children=[ChunkFile(name=chunk_name("FCLD"))]))


# --- .ZGF ------------------------------------------------------------------

@dataclass
class GeomFile:
    """One file of the "GeomFiles" big file (ZBigFile::Find/Load/GetSize)."""
    path: str
    contents: bytes
    entry_gap: bytes = b""     # bytes between the entry's child and its name string
    name_tail: bytes = b""     # bytes after the name's terminating zero
    content_name: int = None   # the inner chunk's name; GetSize() returns it (None: len(contents))


@dataclass
class GeomFiles:
    """The `.ZGF` member: a packed chunk holding a 'ZGFT' CHUNKFILE directory."""
    packing: PackedChunk
    root: ChunkFile
    files: list = field(default_factory=list)


ZGF_ROOT = chunk_name("ZGFT")


def parse_zgf(data):
    packing = parse_packed(data)
    root, size = parse_chunkfile(packing.payload)
    if size != len(packing.payload):
        raise ValueError(f".ZGF chunk is {size:#x} bytes, payload is {len(packing.payload):#x}")
    files = []
    for entry in root.children:
        text, _, tail = entry.data.partition(b"\0")
        inner = entry.children[0]
        files.append(GeomFile(path=text.decode("latin-1"), contents=inner.data, entry_gap=entry.gap,
                              name_tail=tail, content_name=inner.name))
    packing_copy = PackedChunk(payload=b"", stored=packing.stored, level=packing.level,
                               packed_length=packing.packed_length, compressed=packing.compressed)
    return GeomFiles(packing=packing_copy, root=root, files=files)


def write_zgf(zgf):
    root = zgf.root
    if zgf.files or root.children:
        root = ChunkFile(name=root.name, kind=CHUNK_CHILDREN if zgf.files else root.kind, gap=root.gap, data=root.data)
        for f in zgf.files:
            inner = ChunkFile(name=len(f.contents) if f.content_name is None else f.content_name, data=f.contents)
            entry = ChunkFile(name=0, kind=CHUNK_CHILDREN, children=[inner], gap=f.entry_gap,
                              data=f.path.encode("latin-1") + b"\0" + f.name_tail)
            root.children.append(entry)
    payload = write_chunkfile(root)
    packing = zgf.packing
    return write_packed(PackedChunk(payload=payload, stored=packing.stored, level=packing.level,
                                    packed_length=packing.packed_length, compressed=packing.compressed))


def default_zgf():
    """The 17-byte `.ZGF` every scene on the disc carries: no files, stored."""
    return GeomFiles(packing=PackedChunk(payload=b"", stored=True), root=ChunkFile(name=ZGF_ROOT))


# --- .SGD ------------------------------------------------------------------

@dataclass
class StaticGameLevelData:
    """The `.SGD` member (ZStaticGameLevelData::Load keeps a pointer, nothing reads it).

    Every scene stores the word 0xffffffff followed by four bytes of the
    packer's uninitialised heap fill (0xcd); `tail` keeps those bytes.
    """
    first_block: int = 0xFFFFFFFF
    tail: bytes = b"\xcd\xcd\xcd\xcd"


def parse_sgd(data):
    r = Reader(data)
    return StaticGameLevelData(first_block=r.u32(), tail=bytes(data[4:]))


def write_sgd(sgd):
    return struct.pack("<I", sgd.first_block) + sgd.tail


# roundtrip.py looks these up by extension.
HANDLERS = {
    "SUP": (parse_sup, write_sup),
    "ZGF": (parse_zgf, write_zgf),
    "SGD": (parse_sgd, write_sgd),
}
