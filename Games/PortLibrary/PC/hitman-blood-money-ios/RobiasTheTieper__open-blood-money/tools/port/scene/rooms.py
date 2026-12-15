"""Scene room trees (`<scene>.RMC` and `<scene>.RMI`): reader, writer and builder.

docs/internals/formats/rooms.md describes the layout. Both members have the same format:
a ZOctreeCompiled image (oct.CompiledTree) whose leaf ids are byte offsets from
the start of the file to SRoomTreeBox records stored right after the tree.

- RMC, the room collision tree (ZEngineDataBase::GetRoomColiTreeData ->
  ZCollisionBase::InstallCollisionBuffer -> m_pRoomColiTree): which rooms a
  line or box query has to look into (CalcLineColi_, GetGeomsInBox,
  GetColiRoomsLst).
- RMI, the room inside tree (GetRoomInsideTreeData -> InstallInsideBuffer ->
  m_pRoomInsideTree): which rooms a point or box is inside
  (GetInnerRoomsLst, GetInsideRoomsLst), optionally refined by a ZBound prim.

Command line (run with `python -I`):

    rooms.py roundtrip <corpus>   rewrite every .RMC and .RMI, print `N/M identical` per extension
    rooms.py rebuild <corpus>     rebuild every tree from its own objects and from its boxes
    rooms.py selftest             build a one-room tree and query it
"""
import struct
import sys
from dataclasses import dataclass
from pathlib import Path
from typing import List, Optional, Tuple

if __package__ in (None, ""):
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    from binary import Reader, Writer
    import oct as octree
else:
    from .binary import Reader, Writer
    from . import oct as octree

ROOM_BOX_SIZE = 0x54        # SRoomTreeBox
ROOM_TREE_SCALE_NUMERATOR = 16000.0
IDENTITY = (1.0, 0.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0)


@dataclass
class RoomBox:
    """SRoomTreeBox (zcollisionbaseold.h), 0x54 bytes."""
    axis_aligned: int                  # m_lMatIsAxisAligned: non-zero skips m_mMat in the box tests
    matrix: Tuple[float, ...]          # m_mMat, M33 row-major; the room's rotation
    centre: Tuple[float, float, float]  # m_vCen: box centre in world space
    position: Tuple[float, float, float]  # m_vPos: room geometry origin (bound-prim test frame)
    size: Tuple[float, float, float]   # m_vSize: half extents along the matrix axes
    room: int                          # m_rRoom: REF of the ZROOM geometry
    bound: int                         # m_rZBound: REF of a ZBound whose prim refines the inside test, or 0


@dataclass
class RoomTreeFile:
    tree: octree.CompiledTree          # leaf ids = file offsets of boxes
    boxes: List[RoomBox]

    @property
    def boxes_offset(self):
        return self.tree.size

    def box_offset(self, index):
        return self.tree.size + ROOM_BOX_SIZE * index

    def box_for_id(self, leaf_id):
        index, rest = divmod(leaf_id - self.tree.size, ROOM_BOX_SIZE)
        if rest or not 0 <= index < len(self.boxes):
            raise ValueError(f"leaf id {leaf_id:#x} is not a box offset")
        return self.boxes[index]


def parse(data):
    tree = octree.parse_tree(data, 0)
    r = Reader(data, tree.size)
    if r.remaining() % ROOM_BOX_SIZE:
        raise ValueError(f"{r.remaining()} bytes after the tree are not whole SRoomTreeBox records")
    boxes = []
    while r.remaining():
        axis = r.u32()
        matrix = r.unpack("9f")
        centre = r.unpack("3f")
        position = r.unpack("3f")
        size = r.unpack("3f")
        room, bound = r.unpack("2I")
        boxes.append(RoomBox(axis, tuple(matrix), tuple(centre), tuple(position), tuple(size), room, bound))
    f = RoomTreeFile(tree, boxes)
    for o in tree.objects:
        f.box_for_id(o.id)
    return f


def write(obj):
    w = Writer()
    octree.write_tree(w, obj.tree)
    for b in obj.boxes:
        w.u32(b.axis_aligned)
        w.pack("9f", *b.matrix)
        w.pack("3f", *b.centre)
        w.pack("3f", *b.position)
        w.pack("3f", *b.size)
        w.pack("2I", b.room, b.bound)
    return w.getvalue()


# roundtrip.py: both members share one format.
HANDLERS = {"RMC": (parse, write), "RMI": (parse, write)}


# --------------------------------------------------------------------------
# Building


def transform_box(matrix, size):
    """TransformBox: the world half extents of a box with half extents `size` along matrix rows."""
    f32 = octree.f32
    return tuple(f32(sum(abs(matrix[3 * k + a]) * size[k] for k in range(3))) for a in range(3))


def box_world_bounds(box):
    ext = box.size if box.axis_aligned else transform_box(box.matrix, box.size)
    lo = tuple(octree.f32(box.centre[a] - ext[a]) for a in range(3))
    hi = tuple(octree.f32(box.centre[a] + ext[a]) for a in range(3))
    return lo, hi


def tree_frame(boxes):
    """Origin (centre of all box bounds) and scale (16000 / largest half extent) of a room tree."""
    f32 = octree.f32
    lo = [min(box_world_bounds(b)[0][a] for b in boxes) for a in range(3)]
    hi = [max(box_world_bounds(b)[1][a] for b in boxes) for a in range(3)]
    half = [f32(f32(hi[a] - lo[a]) * 0.5) for a in range(3)]
    origin = tuple(f32(lo[a] + half[a]) for a in range(3))
    return origin, f32(ROOM_TREE_SCALE_NUMERATOR / max(half))


def build(boxes, origin=None, scale=None, order=None, bounds=None):
    """Build a room tree file from boxes. Box i becomes leaf id tree_size + 0x54 * i.

    origin, scale: the tree frame (default tree_frame(boxes)).
    order: insertion order of the boxes (default: box order); objects end up in nodes in
    reverse insertion order, as in the original files.
    bounds: optional world (lo, hi) per box for the tree objects instead of the box's own
    AABB; for the RMC use the union of the box and the room's collision geometry, because
    CalcRoomLineCallBack trusts the object bounds alone."""
    if not boxes:
        tree = octree.CompiledTree((0.0, 0.0, 0.0), 1.0, [octree.TreeNode(0, False, 0, 0, 0)], [],
                                   bytes([octree.DEBUG_FILL]) * 10)
        return RoomTreeFile(tree, [])
    if origin is None or scale is None:
        origin, scale = tree_frame(boxes)
    order = list(range(len(boxes))) if order is None else order
    objects = []
    for i in order:
        lo, hi = bounds[i] if bounds is not None else box_world_bounds(boxes[i])
        qlo, qhi = octree.quantise_bounds(origin, scale, lo, hi)
        objects.append(octree.TreeObject(i, qlo, qhi))
    tree = octree.build_nodes(origin, scale, objects)
    for o in tree.objects:
        o.id = tree.size + ROOM_BOX_SIZE * o.id
    return RoomTreeFile(tree, list(boxes))


# --------------------------------------------------------------------------
# Command line


def selftest():
    """One room: an axis-aligned box around a 10 x 3 x 10 m room."""
    box = RoomBox(1, (0.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 0.0), (0.0, 150.0, 0.0), (0.0, 0.0, 0.0),
                  (500.0, 150.0, 500.0), 2, 0)
    f = build([box])
    data = write(f)
    assert parse(data) == f and write(parse(data)) == data
    inside = octree.query_point(f.tree, (100.0, 100.0, -200.0))
    outside = octree.query_point(f.tree, (100.0, 400.0, -200.0))
    assert [f.box_for_id(i).room for i in inside] == [2], inside
    assert outside == [], outside
    print(f"minimal room tree: {len(data)} bytes, origin {f.tree.origin}, scale {f.tree.scale:.4f}; "
          f"point queries inside/outside behave")
    return 0


def main(argv):
    if argv[:1] == ["selftest"]:
        return selftest()
    if len(argv) < 2 or argv[0] not in ("roundtrip", "rebuild"):
        print("usage: rooms.py roundtrip|rebuild <corpus>")
        return 2
    status = 0
    for ext in (".RMC", ".RMI"):
        paths = octree._corpus_files(argv[1], ext)
        if argv[0] == "roundtrip":
            ok, failures = octree.roundtrip_files(paths, parse, write)
            for p, why in failures:
                print(f"{p}: {why}")
            print(f"{ext[1:]} {ok}/{len(paths)} identical")
            status |= ok != len(paths)
            continue
        placed = same = frame_same = bounds_same = total_objects = 0
        for p in paths:
            data = p.read_bytes()
            f = parse(data)
            # Insertion order recovered from the file: depth first, each node reversed.
            ordered = [o for block in octree.tree_in_input_order(f.tree) for o in block]
            placed += octree.build_nodes(f.tree.origin, f.tree.scale, ordered, f.tree.node_padding) == f.tree
            if not f.boxes:
                same += write(build([])) == data
                frame_same += 1
                continue
            origin, scale = tree_frame(f.boxes)
            frame_same += struct.pack("<4f", *origin, scale) == struct.pack("<4f", *f.tree.origin, f.tree.scale)
            for o in f.tree.objects:
                lo, hi = box_world_bounds(f.box_for_id(o.id))
                bounds_same += octree.quantise_bounds(f.tree.origin, f.tree.scale, lo, hi) == (o.min, o.max)
                total_objects += 1
            order = [(o.id - f.tree.size) // ROOM_BOX_SIZE for o in ordered]
            rebuilt = build(f.boxes, f.tree.origin, f.tree.scale, order=order)
            rebuilt.tree.node_padding = f.tree.node_padding
            same += write(rebuilt) == data
        print(f"{ext[1:]}: tree rebuilt from its own objects {placed}/{len(paths)}; object bounds equal to the "
              f"box AABB {bounds_same}/{total_objects}; frame reproduced from the boxes {frame_same}/{len(paths)}; "
              f"whole file rebuilt from the boxes in the file frame {same}/{len(paths)}")
    return status


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
