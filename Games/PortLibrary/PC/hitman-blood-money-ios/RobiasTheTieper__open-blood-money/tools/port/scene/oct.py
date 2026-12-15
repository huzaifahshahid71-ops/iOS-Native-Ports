"""Scene collision trees (`<scene>.OCT`): reader, writer and builder.

docs/internals/formats/oct.md describes the layout. The file holds, in order:

- a 16-byte header;
- one block of five bound trees for every static-container ZTreeGroup of the
  scene graph (ZTreeGroup::LoadBoundTrees), whose leaves are geometry refs;
- the per-mesh collision trees (ZCollisionBase::LoadInternColiTree) that
  prim records point at through lColiId, whose leaves are byte offsets into
  the sub-strip table;
- 0xffffffff, then the sub-strip table (ZCollisionBase::LoadUniqueSubStripInfo).

Every tree is a ZOctreeCompiled image (`CompiledTree`), the same format the
room files use (rooms.py).

Command line (run with `python -I`):

    oct.py roundtrip <corpus>     rewrite every .OCT, print `N/M identical`
    oct.py rebuild <corpus>       rebuild every tree's nodes from its own objects
    oct.py compare-prm <corpus>   rebuild every collision tree and the sub-strip table
                                  from the scene's .PRM triangles (uses tools/port/prm_dump.py)
    oct.py selftest [corpus]      build a one-room scene and query it
"""

import struct
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import List, Optional, Tuple


if __package__ in (None, ""):
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from binary import Reader, Writer
else:
    from .binary import Reader, Writer


# eGlobalTreeType: the five bound-tree slots of a ZTreeGroup, in file order.
GT_STD_OBJS, GT_LIGHTS, GT_GATES, GT_GROUPS, GT_TREE_GROUPS = range(5)
GT_SIZE = 5
GT_NAMES = ("GT_StdObjs", "GT_Lights", "GT_Gates", "GT_Groups", "GT_TreeGroups")

# ZNodeCompiled::m_iInfo bits.
NODE_CHILDINDEX_MASK = 0x7
NODE_OBJECTCOUNT_SHIFT = 3
NODE_OBJECTCOUNT_MASK = 0xfff
NODE_LASTSIBLING = 0x8000

TREE_HEADER_SIZE = 0x14     # SCompiledTreeHeader
NODE_SIZE = 6               # ZNodeCompiled
OBJECT_SIZE = 0x10          # CObjectInfo
COLI_RECORD_HEADER = 0x20   # size word + room for a placement-new ZOctreeCompiled
SLOT_HEADER = 0x20          # size, scale, origin, 12 zero bytes
EMPTY_SLOT_SIZE = 0x10      # size 0 and 12 zero bytes
END_MARKER = 0xffffffff
SUBSTRIP_SIZE = 8           # SUniqueSubStripInfo / STempStripsUniqueId

# The tool that wrote the files was an MSVC debug build: uninitialised bytes
# between the node array and the object array are 0xcd, and the stale
# ZOctreeCompiled image at the start of each collision tree record carries the
# editor's vtable address.
DEBUG_FILL = 0xcd
EDITOR_OCTREE_VTABLE = 0x00fe497c

OCS_CENTRE = 32768.0        # octree coordinates run 0..0xffff around the origin
TREE_SCALE_NUMERATOR = 32000.0
COLI_TREE_MIN_HALF_SIZE = 10.0


def f32(value):
    """Round a Python float to single precision."""
    return struct.unpack("<f", struct.pack("<f", value))[0]


@dataclass
class TreeNode:
    """ZNodeCompiled: 6 bytes. Children of a node are contiguous, the last one flagged."""
    octant: int            # bit 0 +x, bit 1 +y, bit 2 +z half of the parent
    is_last: bool          # last sibling of its parent's child block
    num_objects: int
    first_child: int       # node index, 0 = no children
    first_object: int      # object index

    def info(self):
        if not 0 <= self.num_objects <= NODE_OBJECTCOUNT_MASK:
            raise ValueError(f"node holds {self.num_objects} objects, at most {NODE_OBJECTCOUNT_MASK} fit")
        return (self.octant & NODE_CHILDINDEX_MASK) | (self.num_objects << NODE_OBJECTCOUNT_SHIFT) | (
            NODE_LASTSIBLING if self.is_last else 0)


@dataclass
class TreeObject:
    """CObjectInfo: a leaf id and its bounds in octree coordinates (0..0xffff)."""
    id: int
    min: Tuple[int, int, int]
    max: Tuple[int, int, int]


@dataclass
class CompiledTree:
    """A ZOctreeCompiled image: SCompiledTreeHeader, nodes, padding, objects."""
    origin: Tuple[float, float, float]
    scale: float
    nodes: List[TreeNode]
    objects: List[TreeObject]
    node_padding: bytes = b""   # bytes between the node array and the 16-aligned object array

    @property
    def object_offset(self):
        return align16(TREE_HEADER_SIZE + NODE_SIZE * len(self.nodes))

    @property
    def size(self):
        return self.object_offset + OBJECT_SIZE * len(self.objects)

    def children(self, index):
        node = self.nodes[index]
        out = []
        if node.first_child:
            child = node.first_child
            while True:
                out.append(child)
                if self.nodes[child].is_last:
                    break
                child += 1
        return out

    def walk(self):
        """Yield (node index, depth, cell centre) in depth-first order."""
        stack = [(0, 0, (0x8000, 0x8000, 0x8000))]
        while stack:
            index, depth, centre = stack.pop()
            yield index, depth, centre
            half = 0x8000 >> (depth + 1)
            for child in reversed(self.children(index)):
                octant = self.nodes[child].octant
                c = tuple(centre[a] + (half if octant >> a & 1 else -half) for a in range(3))
                stack.append((child, depth + 1, c))

    def to_ocs(self, point):
        """World (tree-local) position to octree coordinates, as ZOctreeCompiled::CheckPoint does."""
        return tuple(f32(f32(point[a] - self.origin[a]) * self.scale) + OCS_CENTRE for a in range(3))


def align16(value):
    return (value + 15) & ~15


def parse_tree(data, offset, size=None):
    """Read a ZOctreeCompiled image at offset. Returns the tree; its size is tree.size."""
    r = Reader(data, offset)
    object_offset = r.u32()
    origin = r.unpack("3f")
    scale = r.f32()

    def raw_node(i):
        return struct.unpack_from("<3H", data, offset + TREE_HEADER_SIZE + NODE_SIZE * i)

    # The node count is not stored: walk the tree from the root.
    seen = 0
    stack = [0]
    while stack:
        i = stack.pop()
        seen = max(seen, i)
        info, first_child, _ = raw_node(i)
        if first_child:
            j = first_child
            while True:
                stack.append(j)
                if raw_node(j)[0] & NODE_LASTSIBLING:
                    break
                j += 1
    nodes = []
    for i in range(seen + 1):
        info, first_child, first_object = raw_node(i)
        nodes.append(TreeNode(info & NODE_CHILDINDEX_MASK, bool(info & NODE_LASTSIBLING),
                              (info >> NODE_OBJECTCOUNT_SHIFT) & NODE_OBJECTCOUNT_MASK, first_child, first_object))
    nodes_end = TREE_HEADER_SIZE + NODE_SIZE * len(nodes)
    if object_offset != align16(nodes_end):
        raise ValueError(f"tree at {offset:#x}: object offset {object_offset:#x} is not the aligned end of "
                         f"{len(nodes)} nodes")
    node_padding = bytes(data[offset + nodes_end:offset + object_offset])
    num_objects = sum(n.num_objects for n in nodes)
    objects = []
    for i in range(num_objects):
        values = struct.unpack_from("<I6H", data, offset + object_offset + OBJECT_SIZE * i)
        objects.append(TreeObject(values[0], tuple(values[1:4]), tuple(values[4:7])))
    tree = CompiledTree(tuple(origin), scale, nodes, objects, node_padding)
    for n in nodes:
        if n.num_objects and n.first_object + n.num_objects > num_objects:
            raise ValueError(f"tree at {offset:#x}: node objects run past the object array")
    if size is not None and size != tree.size:
        raise ValueError(f"tree at {offset:#x}: stored size {size:#x}, contents {tree.size:#x}")
    return tree


def write_tree(w, tree):
    start = w.tell()
    w.u32(tree.object_offset)
    w.pack("3f", *tree.origin)
    w.f32(tree.scale)
    for n in tree.nodes:
        w.pack("3H", n.info(), n.first_child, n.first_object)
    pad = tree.object_offset - (TREE_HEADER_SIZE + NODE_SIZE * len(tree.nodes))
    padding = tree.node_padding if len(tree.node_padding) == pad else bytes([DEBUG_FILL]) * pad
    w.write(padding)
    for o in tree.objects:
        w.pack("I6H", o.id, *o.min, *o.max)
    assert w.tell() - start == tree.size


# --------------------------------------------------------------------------
# OCT file


@dataclass
class SubStripId:
    """STempStripsUniqueId of one collision sub-strip: a window of one strip of one prim chunk.

    lIdLo = reversed << 31 | chunk << 24 | first_vertex << 16 | vertex_count, lIdHi = prim handle
    (ZCollisionPS2::GetVerticesFromId, GetStripsFromPrim, CreateSubStripId)."""
    prim: int            # sub-prim handle (a strips or dot3 strips record of the owning chain)
    chunk: int           # 0..127, index into the sub-prim's ZPrimChunk array
    first_vertex: int    # 0..255, element index inside the chunk
    vertex_count: int    # vertices in the window, triangles = vertex_count - 2
    reversed: bool       # parity of first_vertex inside its strip: flips the winding of the first triangle

    @classmethod
    def from_words(cls, lo, hi):
        return cls(hi, (lo >> 24) & 0x7f, (lo >> 16) & 0xff, lo & 0xffff, bool(lo >> 31))

    def words(self):
        return ((0x80000000 if self.reversed else 0) | (self.chunk & 0x7f) << 24 | (self.first_vertex & 0xff) << 16
                | (self.vertex_count & 0xffff)), self.prim


@dataclass
class ColiTree:
    """One per-mesh collision tree record; prims point at offset + 4 with lColiId = (offset + 4) | 1.

    Leaf ids are byte offsets into OctFile.substrips (8 per entry)."""
    tree: CompiledTree
    editor_tree_pointer: int = 0          # stale ZOctreeCompiled::m_pxTree of the tool that wrote the file
    editor_vtable: int = EDITOR_OCTREE_VTABLE
    editor_pad: int = 0


@dataclass
class OctFile:
    header: Tuple[int, int, int, int]                 # word 0: root is a static container
    groups: List[List[Optional[CompiledTree]]]        # per static ZTreeGroup, GT_SIZE slots
    coli_trees: List[ColiTree]
    substrips: List[SubStripId]

    def coli_tree_offsets(self):
        """File offset of each ColiTree record; lColiId of its prims is offset + 4 + 1."""
        offset = 16 + sum(group_size(g) for g in self.groups)
        out = []
        for c in self.coli_trees:
            out.append(offset)
            offset += COLI_RECORD_HEADER + c.tree.size
        return out


def group_size(group):
    return sum(SLOT_HEADER + align16(t.size) if t is not None else EMPTY_SLOT_SIZE for t in group)


def _looks_like_coli_record(data, offset):
    # A bound-tree slot has 12 zero bytes at +0x14; a collision tree record has the
    # stale object's scale there, which is never zero.
    size = struct.unpack_from("<I", data, offset)[0]
    return size != 0 and data[offset + 0x14:offset + 0x20] != bytes(12)


def parse(data):
    r = Reader(data)
    header = r.unpack("4I")
    groups = []
    while True:
        if r.remaining() < 4:
            raise ValueError("no end marker")
        word = struct.unpack_from("<I", data, r.tell())[0]
        if word == END_MARKER or _looks_like_coli_record(data, r.tell()):
            break
        group = []
        for _ in range(GT_SIZE):
            start = r.tell()
            size = r.u32()
            if size == 0:
                if r.read(12) != bytes(12):
                    raise ValueError(f"empty slot at {start:#x} has non-zero padding")
                group.append(None)
                continue
            scale = r.f32()
            origin = r.unpack("3f")
            if r.read(12) != bytes(12):
                raise ValueError(f"slot at {start:#x} has non-zero padding")
            tree = parse_tree(data, r.tell(), size)
            if struct.pack("<4f", scale, *origin) != struct.pack("<f3f", tree.scale, *tree.origin):
                raise ValueError(f"slot at {start:#x}: scale/origin differ from the tree header")
            r.seek(r.tell() + size)
            tail = r.read(align16(size) - size)
            if tail != bytes(len(tail)):
                raise ValueError(f"slot at {start:#x}: non-zero tail")
            group.append(tree)
        groups.append(group)
    coli_trees = []
    while True:
        start = r.tell()
        size = r.u32()
        if size == END_MARKER:
            break
        vtable = r.u32()
        origin = r.unpack("3f")
        scale = r.f32()
        pointer = r.u32()
        pad = r.u32()
        tree = parse_tree(data, start + COLI_RECORD_HEADER, size - COLI_RECORD_HEADER)
        if struct.pack("<3ff", *origin, scale) != struct.pack("<3ff", *tree.origin, tree.scale):
            raise ValueError(f"collision tree at {start:#x}: stale object differs from the tree header")
        coli_trees.append(ColiTree(tree, pointer, vtable, pad))
        r.seek(start + size)
    if r.remaining() % SUBSTRIP_SIZE:
        raise ValueError("sub-strip table is not a whole number of entries")
    substrips = []
    while r.remaining():
        lo, hi = r.unpack("2I")
        substrips.append(SubStripId.from_words(lo, hi))
    return OctFile(tuple(header), groups, coli_trees, substrips)


def write(obj):
    w = Writer()
    w.pack("4I", *obj.header)
    for group in obj.groups:
        if len(group) != GT_SIZE:
            raise ValueError("a tree group has exactly five slots")
        for tree in group:
            if tree is None:
                w.u32(0)
                w.write(bytes(12))
                continue
            w.u32(tree.size)
            w.f32(tree.scale)
            w.pack("3f", *tree.origin)
            w.write(bytes(12))
            write_tree(w, tree)
            w.align(16)
    for c in obj.coli_trees:
        w.u32(COLI_RECORD_HEADER + c.tree.size)
        w.u32(c.editor_vtable)
        w.pack("3f", *c.tree.origin)
        w.f32(c.tree.scale)
        w.u32(c.editor_tree_pointer)
        w.u32(c.editor_pad)
        write_tree(w, c.tree)
    w.u32(END_MARKER)
    for s in obj.substrips:
        w.pack("2I", *s.words())
    return w.getvalue()


# --------------------------------------------------------------------------
# Building trees


def quantise_bounds(tree_origin, scale, vmin, vmax):
    """Float bounds to CObjectInfo bounds the way the original tool did it: (v - origin) * scale
    + 32768 evaluated in double precision (x87 code of the PC tool), truncated, max + 1, clamped."""
    lo = []
    hi = []
    for a in range(3):
        q0 = int((vmin[a] - tree_origin[a]) * scale + OCS_CENTRE)
        q1 = int((vmax[a] - tree_origin[a]) * scale + OCS_CENTRE) + 1
        lo.append(min(max(q0, 0), 0xffff))
        hi.append(min(max(q1, 0), 0xffff))
    return tuple(lo), tuple(hi)


def object_depth(obj, max_depth=15):
    """Depth of the loose-octree node an object goes to: the deepest whose cell edge (0x10000 >> depth)
    exceeds the number of octree units the object covers (max - min + 1). Holds for every object on
    the disc."""
    extent = max(obj.max[a] - obj.min[a] for a in range(3)) + 1
    depth = 0
    while depth < max_depth and extent < (0x10000 >> (depth + 1)):
        depth += 1
    return depth


def build_nodes(origin, scale, objects, node_padding=None, max_depth=15):
    """Lay out a CompiledTree from quantised objects (ids and bounds), reproducing the original tool:

    - loose octree: a node at depth d has cell edge 0x10000 >> d (its loose box is the cell doubled,
      ZNodeCompiled::CheckPoint); an object covering the units [min, max] goes to the deepest node
      whose edge exceeds max - min + 1, the one whose cell holds (min + max + 1) >> 1 on every axis;
    - only nodes on the path to an object exist; siblings are sorted by octant;
    - nodes are numbered root first, then each node's child block followed by the blocks of its
      children in order (ZNodeCompiled::GetFirstChildPtr + IsLast);
    - objects are stored in depth-first node order; inside a node in descending input order
      (the tool's list inserted at the head).
    """
    root = {"children": {}, "objects": []}
    for obj in objects:
        depth = object_depth(obj, max_depth)
        node = root
        for d in range(1, depth + 1):
            octant = 0
            for a in range(3):
                centre = (obj.min[a] + obj.max[a] + 1) >> 1
                if centre >> (16 - d) & 1:
                    octant |= 1 << a
            node = node["children"].setdefault(octant, {"children": {}, "objects": []})
        node["objects"].append(obj)

    nodes = [TreeNode(0, False, 0, 0, 0)]
    order = [(root, 0)]

    def layout(tnode, index):
        kids = sorted(tnode["children"].items())
        if not kids:
            return
        first = len(nodes)
        nodes[index].first_child = first
        for k, (octant, child) in enumerate(kids):
            nodes.append(TreeNode(octant, k == len(kids) - 1, 0, 0, 0))
        for k, (octant, child) in enumerate(kids):
            order.append((child, first + k))
            layout(child, first + k)

    layout(root, 0)
    out_objects = []
    by_index = sorted(order, key=lambda item: item[1])
    tree_nodes = {index: tnode for tnode, index in by_index}

    def place(index):
        tnode = tree_nodes[index]
        if tnode["objects"]:
            nodes[index].first_object = len(out_objects)
            nodes[index].num_objects = len(tnode["objects"])
            out_objects.extend(reversed(tnode["objects"]))
        if nodes[index].first_child:
            child = nodes[index].first_child
            while True:
                place(child)
                if nodes[child].is_last:
                    break
                child += 1

    place(0)
    tree = CompiledTree(tuple(origin), scale, nodes, out_objects)
    pad = tree.object_offset - (TREE_HEADER_SIZE + NODE_SIZE * len(nodes))
    tree.node_padding = node_padding if node_padding is not None else bytes([DEBUG_FILL]) * pad
    return tree


def bounds_origin_and_half(points):
    """Collision tree frame: origin = max - (max - min) * 0.5 in single precision (reproduces every
    collision tree on the disc), and the largest half extent."""
    vmin = [min(p[a] for p in points) for a in range(3)]
    vmax = [max(p[a] for p in points) for a in range(3)]
    half = [f32(f32(vmax[a] - vmin[a]) * 0.5) for a in range(3)]
    centre = tuple(f32(vmax[a] - half[a]) for a in range(3))
    return centre, max(half)


def build(triangles_by_id, min_half_size=COLI_TREE_MIN_HALF_SIZE):
    """Build a per-mesh collision tree from triangles.

    triangles_by_id: list of (leaf id, [vertex, ...]) where a leaf is one sub-strip (a byte offset
    into the sub-strip table) and its vertices are tree-local (prim root space) positions.
    The origin is the centre of all vertices, the scale 32000 / max(half extent, 10).
    """
    points = [p for _, verts in triangles_by_id for p in verts]
    if not points:
        return CompiledTree((0.0, 0.0, 0.0), f32(TREE_SCALE_NUMERATOR / min_half_size), [TreeNode(0, False, 0, 0, 0)],
                            [], bytes([DEBUG_FILL]) * 14)
    origin, half = bounds_origin_and_half(points)
    scale = f32(TREE_SCALE_NUMERATOR / max(half, min_half_size))
    objects = []
    for leaf, verts in triangles_by_id:
        vmin = [min(p[a] for p in verts) for a in range(3)]
        vmax = [max(p[a] for p in verts) for a in range(3)]
        lo, hi = quantise_bounds(origin, scale, vmin, vmax)
        objects.append(TreeObject(leaf, lo, hi))
    return build_nodes(origin, scale, objects)


def split_strip(first, length, max_vertices=16):
    """Sub-strip windows of one strip: runs of up to max_vertices vertices overlapping by two."""
    out = []
    start = 0
    while start + 2 < length:
        count = min(max_vertices, length - start)
        out.append((first + start, count, bool(start & 1)))
        start += count - 2
    return out


def build_coli_tree_for_chain(chain, table_offset):
    """Sub-strips and collision tree of one prim chain.

    chain: [(sub-prim handle, chunks)] in lNextPrim order, chunks = [[strip vertices, ...], ...]
    with each strip a list of (x, y, z) in the prim's local space, exactly as the PRM decodes them.
    table_offset: index of the chain's first entry in the file's sub-strip table.
    Returns (substrips, tree). The tool walked the chain last sub-prim first (GetStripsFromPrim
    prepends), every chunk and strip in order, and cut each strip into 16-vertex windows."""
    substrips = []
    leaves = []
    for handle, chunks in reversed(chain):
        for c, strips in enumerate(chunks):
            first = 0
            for verts in strips:
                for start, count, rev in split_strip(first, len(verts)):
                    leaf = (table_offset + len(substrips)) * SUBSTRIP_SIZE
                    substrips.append(SubStripId(handle, c, start, count, rev))
                    leaves.append((leaf, verts[start - first:start - first + count]))
                first += len(verts)
    return substrips, build(leaves)


def build_bound_tree(entries, origin=None, scale=None, min_half_size=1000.0):
    """A ZTreeGroup bound tree from (geometry ref, vmin, vmax) in the group's local space.

    Without a frame the tool's rule is used: the centre of all bounds widened by 0.1 and
    scale 32000 / max(half extent, 1000) (ZTreeGroup::GetOriginAndSize / CreateDynamicTrees).
    All five trees of one group share the group's frame."""
    if origin is None or scale is None:
        lo = [f32(min(e[1][a] for e in entries) - 0.1) for a in range(3)]
        hi = [f32(max(e[2][a] for e in entries) + 0.1) for a in range(3)]
        half = [f32(f32(hi[a] - lo[a]) * 0.5) for a in range(3)]
        origin = tuple(f32(lo[a] + half[a]) for a in range(3))
        scale = f32(TREE_SCALE_NUMERATOR / max(max(half), min_half_size))
    objects = []
    for ref, vmin, vmax in entries:
        lo, hi = quantise_bounds(origin, scale, vmin, vmax)
        objects.append(TreeObject(ref, lo, hi))
    return build_nodes(origin, scale, objects)


def build_file(groups, chains, root_static=True):
    """Assemble an OctFile.

    groups: per static-container ZTreeGroup in scene-graph order (the root first), a list of
    GT_SIZE trees or None (build them with build_bound_tree).
    chains: per collision mesh, the chain argument of build_coli_tree_for_chain.
    Returns (OctFile, lColiId per chain): write each value into the root prim's lColiId."""
    obj = OctFile((1 if root_static else 0, 1, 1, 1), [list(g) for g in groups], [], [])
    for chain in chains:
        substrips, tree = build_coli_tree_for_chain(chain, len(obj.substrips))
        obj.substrips.extend(substrips)
        obj.coli_trees.append(ColiTree(tree))
    return obj, [(offset + 4) | 1 for offset in obj.coli_tree_offsets()]


# --------------------------------------------------------------------------
# Queries (mirrors of the engine's traversals, for checking generated trees)


def query_cube(tree, qmin, qmax):
    """Leaf ids whose bounds overlap an octree-space box, visiting nodes as
    OctreeCompiled_CheckCube does (a child's loose box is its centre +- its cell edge)."""
    out = []
    stack = [(0, 0, (0x8000, 0x8000, 0x8000))]
    while stack:
        index, depth, centre = stack.pop()
        n = tree.nodes[index]
        for o in tree.objects[n.first_object:n.first_object + n.num_objects]:
            if all(o.min[a] <= qmax[a] and qmin[a] <= o.max[a] for a in range(3)):
                out.append(o.id)
        half = 0x8000 >> (depth + 1)
        for child in tree.children(index):
            octant = tree.nodes[child].octant
            c = tuple(centre[a] + (half if octant >> a & 1 else -half) for a in range(3))
            edge = 2 * half
            if all(c[a] - edge < qmax[a] and qmin[a] < c[a] + edge for a in range(3)):
                stack.append((child, depth + 1, c))
    return out


def query_point(tree, point):
    """Leaf ids whose bounds contain a tree-local point (ZNodeCompiled::CheckPoint)."""
    q = [int(v) for v in tree.to_ocs(point)]
    out = []
    stack = [(0, 0, (0x8000, 0x8000, 0x8000))]
    while stack:
        index, depth, centre = stack.pop()
        n = tree.nodes[index]
        for o in tree.objects[n.first_object:n.first_object + n.num_objects]:
            if all(o.min[a] <= q[a] <= o.max[a] for a in range(3)):
                out.append(o.id)
        size = 0x10000 >> (depth + 1)
        half = size >> 1
        for child in tree.children(index):
            octant = tree.nodes[child].octant
            c = tuple(centre[a] + (half if octant >> a & 1 else -half) for a in range(3))
            if all(c[a] - size <= q[a] < c[a] + size for a in range(3)):
                stack.append((child, depth + 1, c))
    return out


def tree_in_input_order(tree):
    """Objects of a parsed tree in the order the tool inserted them (inverse of the head insertion)."""
    out = []
    for index, depth, centre in tree.walk():
        n = tree.nodes[index]
        out.append(list(reversed(tree.objects[n.first_object:n.first_object + n.num_objects])))
    return out


# --------------------------------------------------------------------------
# Command line


def _corpus_files(corpus, ext):
    return sorted(p for p in Path(corpus).rglob("*") if p.suffix.upper() == ext and p.is_file())


def roundtrip_files(paths, parse_fn, write_fn):
    ok = 0
    failures = []
    for p in paths:
        data = p.read_bytes()
        try:
            out = write_fn(parse_fn(data))
        except Exception as exc:  # report and continue
            failures.append((p, f"error: {exc}"))
            continue
        if out == data:
            ok += 1
        else:
            first = next((i for i in range(min(len(out), len(data))) if out[i] != data[i]), min(len(out), len(data)))
            failures.append((p, f"first difference at {first:#x} (sizes {len(data)} / {len(out)})"))
    return ok, failures


def rebuild_tree(tree, sort_ids=False):
    """Rebuild a parsed tree's nodes from its own objects; True if identical.

    The insertion order is recovered from the file (depth-first, each node reversed);
    sort_ids=True inserts in ascending leaf id instead, which is what the tool did for
    collision trees."""
    ordered = [o for block in tree_in_input_order(tree) for o in block]
    if sort_ids:
        ordered.sort(key=lambda o: o.id)
    return build_nodes(tree.origin, tree.scale, ordered, tree.node_padding) == tree


def _prim_owners(prm, offsets):
    """Map collision tree index -> root prim handles whose lColiId points at it."""
    import prm_dump
    index = {o + 4: i for i, o in enumerate(offsets)}
    owners = {}
    for h in range(1, len(prm["handles"])):
        header = prm_dump.record_header(prm, h)
        if header is None:
            continue
        offset = prm_dump.handle_offset(prm, h)
        if header["lType"] in (0, 6):      # SPrimStrips::lColiId
            coli = struct.unpack_from("<I", prm["data"], offset + 0x30)[0]
        elif header["lType"] == 7:         # SPrimObjectHeader::lColiId
            coli = struct.unpack_from("<I", prm["data"], offset + 0x1c)[0]
        else:
            continue
        if coli & 1 and (coli & ~1) in index:
            owners.setdefault(index[coli & ~1], []).append(h)
    return owners


def _chunk_vertices(prm, handle, cache):
    import prm_dump
    if handle not in cache:
        rec = prm_dump.read_record(prm, handle)
        chunks = prm_dump.read_chunks(prm, rec)
        offset = prm_dump.handle_offset(prm, rec["lVertices"])
        out = []
        for ch in chunks:
            values, _, _ = prm_dump.unpack_stream(prm, offset, ch["m_lNrElems"])
            s = ch["m_fVertexScale"]
            lengths = prm["data"][prm_dump.handle_offset(prm, ch["m_lLengths"]):][:ch["m_lNrStrips"]]
            out.append(([(f32(v[0] * s), f32(v[1] * s), f32(v[2] * s)) for v in values], list(lengths)))
            offset += ch["m_lDMAVertexSize"] * 16
        cache[handle] = out
    return cache[handle]


def substrips_for_chain(prm, root, cache):
    """The sub-strip ids the tool generated for a prim chain: GetStripsFromPrim order (last
    sub-prim first), every strip of every chunk cut into 16-vertex windows."""
    import prm_dump
    chain = []
    h = root
    while h:
        header = prm_dump.record_header(prm, h)
        if header is None or header["lType"] not in (0, 6, 7):
            break
        if header["lType"] in (0, 6):
            chain.append(h)
        h = header["lNextPrim"]
    out = []
    for h in reversed(chain):
        for c, (verts, lengths) in enumerate(_chunk_vertices(prm, h, cache)):
            first = 0
            for length in lengths:
                for start, count, rev in split_strip(first, length):
                    out.append(SubStripId(h, c, start, count, rev))
                first += length
    return out


def compare_prm(path):
    """Regenerate each collision tree of an OCT from the scene's PRM and compare."""
    import prm_dump
    obj = parse(path.read_bytes())
    prm = prm_dump.load_prm(path.with_suffix(".PRM"))
    owners = _prim_owners(prm, obj.coli_tree_offsets())
    cache = {}
    result = {"trees": len(obj.coli_trees), "owned": 0, "table": 0, "frame": 0, "tree": 0, "built": 0,
              "objects": 0, "objects_exact": 0}
    for i, c in enumerate(obj.coli_trees):
        if i not in owners:
            continue
        result["owned"] += 1
        ids = sorted(o.id for o in c.tree.objects)
        entries = [obj.substrips[k // SUBSTRIP_SIZE] for k in ids]
        if substrips_for_chain(prm, min(owners[i]), cache) == entries:
            result["table"] += 1
        tris = []
        for leaf, s in zip(ids, entries):
            verts = _chunk_vertices(prm, s.prim, cache)[s.chunk][0][s.first_vertex:s.first_vertex + s.vertex_count]
            tris.append((leaf, verts))
        built = build(tris)
        result["frame"] += struct.pack("<4f", *built.origin, built.scale) == struct.pack(
            "<4f", *c.tree.origin, c.tree.scale)
        built.node_padding = c.tree.node_padding
        result["built"] += built == c.tree
        # Quantise against the file's own frame to compare the object bounds and the layout.
        objects = []
        for leaf, verts in tris:
            lo, hi = quantise_bounds(c.tree.origin, c.tree.scale, [min(p[a] for p in verts) for a in range(3)],
                                     [max(p[a] for p in verts) for a in range(3)])
            objects.append(TreeObject(leaf, lo, hi))
        stored = {o.id: o for o in c.tree.objects}
        result["objects"] += len(objects)
        result["objects_exact"] += sum(1 for o in objects if stored[o.id] == o)
        result["tree"] += build_nodes(c.tree.origin, c.tree.scale, objects, c.tree.node_padding) == c.tree
    return result


def minimal_room_mesh(width=1000.0, depth=1000.0, height=300.0):
    """One sub-prim, one chunk, five quad strips: a floor and four inward-facing walls."""
    x0, x1, z0, z1, y0, y1 = -width / 2, width / 2, -depth / 2, depth / 2, 0.0, height
    floor = [(x0, y0, z0), (x0, y0, z1), (x1, y0, z0), (x1, y0, z1)]
    walls = [
        [(x0, y0, z0), (x1, y0, z0), (x0, y1, z0), (x1, y1, z0)],
        [(x1, y0, z0), (x1, y0, z1), (x1, y1, z0), (x1, y1, z1)],
        [(x1, y0, z1), (x0, y0, z1), (x1, y1, z1), (x0, y1, z1)],
        [(x0, y0, z1), (x0, y0, z0), (x0, y1, z1), (x0, y1, z0)],
    ]
    return [floor] + walls


def segment_hits(obj, coli_index, chain, a, b):
    """Leaf ids of a collision tree whose triangles a segment crosses (box query, then exact)."""
    tree = obj.coli_trees[coli_index].tree
    lo = [min(a[k], b[k]) for k in range(3)]
    hi = [max(a[k], b[k]) for k in range(3)]
    qlo, qhi = quantise_bounds(tree.origin, tree.scale, lo, hi)
    strips = {h: chunks for h, chunks in chain}
    hits = []
    for leaf in query_cube(tree, qlo, qhi):
        s = obj.substrips[leaf // SUBSTRIP_SIZE]
        flat = [v for strip in strips[s.prim][s.chunk] for v in strip]
        verts = flat[s.first_vertex:s.first_vertex + s.vertex_count]
        for t in range(len(verts) - 2):
            if _segment_triangle(a, b, verts[t], verts[t + 1], verts[t + 2]):
                hits.append(leaf)
                break
    return hits


def _segment_triangle(a, b, p0, p1, p2):
    def sub(u, v):
        return [u[i] - v[i] for i in range(3)]

    def cross(u, v):
        return [u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0]]

    def dot(u, v):
        return sum(u[i] * v[i] for i in range(3))

    d = sub(b, a)
    e1, e2 = sub(p1, p0), sub(p2, p0)
    p = cross(d, e2)
    det = dot(e1, p)
    if abs(det) < 1e-12:
        return False
    s = sub(a, p0)
    u = dot(s, p) / det
    q = cross(s, e1)
    v = dot(d, q) / det
    t = dot(e2, q) / det
    return u >= 0 and v >= 0 and u + v <= 1 and 0 <= t <= 1


def selftest(corpus=None):
    # A minimal scene: the root group lists the room in GT_TreeGroups, the room lists the
    # mesh geometry in GT_StdObjs, the mesh prim (handle 1) owns one collision tree.
    room_ref, mesh_ref = 2, 3
    strips = minimal_room_mesh()
    chain = [(1, [strips])]
    lo = (-500.0, 0.0, -500.0)
    hi = (500.0, 300.0, 500.0)
    room_tree = build_bound_tree([(mesh_ref, lo, hi)])
    root_tree = build_bound_tree([(room_ref, lo, hi)])
    obj, coli_ids = build_file([[None, None, None, None, root_tree], [room_tree, None, None, None, None]], [chain])
    data = write(obj)
    assert parse(data) == obj, "minimal OCT does not read back"
    assert write(parse(data)) == data
    down = segment_hits(obj, 0, chain, (10.0, 150.0, 20.0), (10.0, -50.0, 20.0))
    side = segment_hits(obj, 0, chain, (0.0, 150.0, 0.0), (900.0, 150.0, 0.0))
    assert down == [0], down          # the floor is the first sub-strip
    assert len(side) == 1, side
    assert query_point(room_tree, (0.0, 100.0, 0.0)) == [mesh_ref]
    print(f"minimal scene: OCT {len(data)} bytes, lColiId {coli_ids[0]:#x}, {len(obj.substrips)} sub-strips; "
          f"floor and wall rays hit")
    if corpus:
        checked = 0
        for p in _corpus_files(corpus, ".OCT")[:8]:
            f = parse(p.read_bytes())
            trees = [t for g in f.groups for t in g if t is not None] + [c.tree for c in f.coli_trees]
            for t in trees:
                for o in t.objects:
                    assert o.id in query_cube(t, o.min, o.max), (p, o)
                    checked += 1
        print(f"box queries find all {checked} objects of the first 8 OCT files")
    return 0


def main(argv):
    if argv[:1] == ["selftest"]:
        return selftest(argv[1] if len(argv) > 1 else None)
    if len(argv) < 2 or argv[0] not in ("roundtrip", "rebuild", "compare-prm"):
        print("usage: oct.py roundtrip|rebuild|compare-prm <corpus> | selftest [corpus]")
        return 2
    paths = _corpus_files(argv[1], ".OCT")
    if argv[0] == "roundtrip":
        ok, failures = roundtrip_files(paths, parse, write)
        for p, why in failures:
            print(f"{p}: {why}")
        print(f"OCT {ok}/{len(paths)} identical")
        return 0 if ok == len(paths) else 1
    if argv[0] == "rebuild":
        counts = {"bound": [0, 0], "coli": [0, 0], "coli_sorted": [0, 0]}
        for p in paths:
            obj = parse(p.read_bytes())
            for g in obj.groups:
                for t in g:
                    if t is not None:
                        counts["bound"][0] += rebuild_tree(t)
                        counts["bound"][1] += 1
            for c in obj.coli_trees:
                counts["coli"][0] += rebuild_tree(c.tree)
                counts["coli"][1] += 1
                counts["coli_sorted"][0] += rebuild_tree(c.tree, sort_ids=True)
                counts["coli_sorted"][1] += 1
        print(f"bound trees rebuilt from their own objects: {counts['bound'][0]}/{counts['bound'][1]} identical")
        print(f"collision trees rebuilt from their own objects: {counts['coli'][0]}/{counts['coli'][1]} identical "
              f"({counts['coli_sorted'][0]} with objects inserted in ascending id order)")
        return 0
    sys.path.insert(0, str(Path(__file__).resolve().parent.parent))
    total = {}
    for p in paths:
        for k, v in compare_prm(p).items():
            total[k] = total.get(k, 0) + v
    print(f"collision trees: {total['trees']}, with an owning prim: {total['owned']}")
    print(f"  sub-strip table regenerated from the PRM strips: {total['table']}/{total['owned']} identical")
    print(f"  origin and scale from the triangles: {total['frame']}/{total['owned']} identical")
    print(f"  object bounds from the triangles: {total['objects_exact']}/{total['objects']} identical")
    print(f"  whole tree from the triangles (file frame): {total['tree']}/{total['owned']} identical")
    print(f"  whole tree from the triangles alone (build()): {total['built']}/{total['owned']} identical")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
