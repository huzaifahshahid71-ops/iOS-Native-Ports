"""Scene geometry list (`.GMS`): the compiled geometry tree of a scene.

`ZEngineDataBase::AllocSequence` loads the member (`GetGeomsData`), unpacks it
(`ZPackedDataChunk`, see small.py) and hands it to `CreateGeoms`, which builds
one `ZBaseGeom` per `SCompiledGeom` record, walks the packed geoms tree to
attach them to their groups, installs the light lists (`CListUser`), the
pathfinder data (`PF4::CreatePathFinder`) and the resource geoms
(`ZGeomBuffer::InitResourceGeoms`). docs/internals/formats/gms.md describes the layout.

`parse` decodes every section into named fields; `write` lays the sections out
again and derives every offset, the packed-tree words and the light list IDs.

    python -I tools/port/scene/gms.py info FILE.GMS
"""
from dataclasses import dataclass, field
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))))

from tools.port.scene.binary import Reader, Writer  # noqa: E402
from tools.port.scene.small import PackedChunk, parse_packed, write_packed  # noqa: E402

HEADER_SIZE = 0x48          # SPackedGeomsHeader
COMPILED_GEOM_SIZE = 0x38   # SCompiledGeom
GEOM_TYPE_LISTS = 24        # SGeomTypeCounters::m_lTypeCounters
ALIGN = 16                  # every section and every pooled record starts on a quadword

# Bits of SPackedGeomsTree::lCompiledGeomOffset (CreateGeoms).
TREE_OFFSET_MASK = 0x00FFFFFF   # word offset of the SCompiledGeom
TREE_OPENS_GROUP = 0x01000000   # the following entries are this group's children
TREE_PARENTS_SHIFT = 25         # number of groups to close before this entry

# CListUser entry flags (listuser.cpp).
LISTUSER_END = 1
LISTUSER_FROMTO = 2
LIGHT_POOL_FILL = 0xCD


def _align(value, alignment=ALIGN):
    return (value + alignment - 1) // alignment * alignment


# --- records ---------------------------------------------------------------

@dataclass
class CompiledGeom:
    """SCompiledGeom (zbasegeom.h) plus its SPackedGeomsTree entry.

    `position` and `matrix` index GeomList.positions / GeomList.matrices; the
    file stores them as byte offsets into the GMS. `name_offset` and
    `ex_data` are byte offsets into the scene's `.BUF`.
    """
    name_offset: int            # lOffsetName: BUF offset of the geom name
    matrix: int                 # lOffsetMat, as an index into GeomList.matrices
    position: int               # lOffsetPos, as an index into GeomList.positions
    prim: int                   # lPrim: PRM handle of the geom's prim (0: none)
    coli_id: int                # iColiId
    geom_type: int              # lGeomType: class id (GEOMCLASS_*, 0x100000 marks a group class)
    events: int                 # lEvents
    geom_and_group_con: int     # lGeomAndGroupCon: low 20 bits ZBaseGeom control, high byte ZGROUP control
    ex_data: int                # lExData: BUF offset of a CHUNKFILE of extra init data (0: none)
    data_block: int             # lDataBlock
    world_file_id: int          # lWorldFileId
    scripts: int                # lScripts
    geom_nr: int                # m_iGeomNr: 1-based number the PRP and refs use (pRemaps[geom_nr - 1])
    light_con: int              # cLightCon
    assumed_draw_list: int      # cAssumedGeomDrawList: selects the base-geom list (+ 8 * value)
    dummy: bytes                # cDummy[2]
    # SPackedGeomsTree
    opens_group: bool           # bit 24: following entries are children of this geom
    parents_closed: int         # bits 25-31: groups to close before this entry
    light_list: int = None      # lLightListID as an index into LightTable.lists (None: 0)


@dataclass
class LightList:
    """One static list of the light table: the dynamic head word and its entries.

    Each entry is a geom reference offset in bits 3-31 with LISTUSER_END
    (bit 0, last entry) and LISTUSER_FROMTO (bit 1, a range up to the next
    entry) flags. FixMember turns the offset into the REF ((offset + 0x60) |
    0x40000000). An empty list is the single entry 1.
    """
    head: int
    entries: list


@dataclass
class LightTable:
    """The CListUser buffer (StartQuad[6]): static lists, then two pools of 0xcd."""
    header_word: int            # static buffer word 3; 0xffffffff everywhere
    dynamic_words: int          # m_uSizeOfDynamicBuf
    runtime_words: int          # m_uSizeOfRuntimeBuf
    lists: list
    pool: bytes = None          # the pool bytes when they are not all LIGHT_POOL_FILL


# PF4 data block: the 14 ZIndex counts LoadDataBlock reads, then one array per
# count in this order (pf4runtime.h record layouts, little-endian).
PF4_ARRAYS = [
    ("split_trees", "hhfff", ("side0", "side1", "a", "b", "c")),                 # ZSplitTree
    ("height_trees", "hhfff", ("side0", "side1", "a", "b", "c")),                # ZSplitTree
    ("plane_equations", "fff", ("a", "b", "c")),                                  # ZPlaneEquation
    ("components", "BBBBIhhhhhH", ("corners", "sub_nodes", "obstacle_ids", "padding", "meta_nodes",
                                   "graph", "first_corner", "first_sub_node", "first_obstacle_id",
                                   "first_height_tree", "tail_padding")),        # ZComponent
    ("graphs", "hhhhhhhhHhhhffffff", ("nodes", "vertices", "components", "exits", "entrances", "first_node",
                                       "first_vertex", "first_component", "first_exit_dist", "split_tree",
                                       "height_tree", "equations", "min_x", "min_y", "min_z", "max_x",
                                       "max_y", "max_z")),                       # ZGraph
    ("nodes", "fffhhhh", ("x", "z", "height", "first_link", "last_link", "component", "graph")),  # ZNode
    ("vertices", "fffff", ("x", "z", "height", "normal_x", "normal_z")),       # ZVertex
    ("links", "hhhBBHHI", ("cost", "node", "graph", "type", "action", "key_mask", "padding",
                           "door_controller")),                                  # ZLink
    ("exit_dists", "h", ("value",)),                                             # ZIndex
    ("corners", "hh", ("component", "vertex")),                                  # ZCorner
    ("sub_nodes", "hhhh", ("node", "divider", "source_component", "component")),  # ZSubNode
    ("static_obstacle_ids", "h", ("value",)),                                    # ZIndex
    ("static_obstacles", "hh", ("first_vertex", "vertices")),                    # ZStaticObstacle
]


@dataclass
class Pathfinder:
    """PF4RunTime::ZData::LoadDataBlock input: each array is a list of tuples
    in the field order of PF4_ARRAYS."""
    arrays: dict
    unused_count: int = 0       # the fourteenth count (iTemp), read and ignored


@dataclass
class GeomList:
    """A whole `.GMS` member."""
    packing: PackedChunk
    start_quad_1: int           # StartQuad[1]; 0 everywhere
    start_quad_2: int           # StartQuad[2]; 0 everywhere
    start_quad_3: int           # StartQuad[3]; 4 everywhere
    event_length: int           # StartQuad[7]: event buffer bytes CreateGeoms adds to 0x57800
    collision_data_offset: int  # m_iCollisionDataOffset; 0 everywhere
    material_desc_offset: int   # m_iMaterialDescOffset: BUF offset of the ZMaterialDescriptionDB
    physics_data_offset: int    # m_lPhysicsDataOffset: BUF offset, 0xffffffff for none
    highest_geom_nr: int        # m_iHighestGeomNr: remap table size - 1 (largest geom_nr + 1)
    weapon_prims_offset: int    # m_iWeaponPrimsOffset: BUF offset (0: none)
    excluded_anim_names_offset: int  # m_iExcludedAnimNamesOffset: BUF offset
    geoms: list                 # CompiledGeom, in packed-tree order
    positions: list             # V3 tuples, in first-use order
    matrices: list              # M33 tuples (9 floats, row major), in first-use order
    group_counters: list        # per group, GEOM_TYPE_LISTS base-geom counts (StartQuad[5])
    light_table: LightTable     # StartQuad[6]
    room_environments: list     # (word, word) pairs at m_lRoomEnvironmentListOffset; unread
    pathfinder: Pathfinder      # m_lOffsetPathfinder4Data
    geom_resources: list = None         # SGeomResources (geom type, unused count) or None
    geom_resource_headers: list = None  # SGeomResourcesHeader (id, start, count) or None
    geom_type_counts: list = field(default_factory=list)  # SGeomTypeCount (type, count, no-need-extra)


# --- parse -----------------------------------------------------------------

def parse(data):
    packing = parse_packed(data)
    g = parse_payload(packing.payload)
    g.packing = PackedChunk(payload=b"", stored=packing.stored, level=packing.level,
                            packed_length=packing.packed_length, compressed=packing.compressed)
    return g


def parse_payload(u):
    r = Reader(u)
    sq = r.unpack("8I")
    (res_hdrs_off, res_off, room_env_off, coli_off, mat_desc_off, pf4_off, phys_off, highest,
     weapon_off, excl_off) = r.unpack("10I")
    tree_off, typecount_off, groupinfo_off, light_off, event_length = sq[0], sq[4], sq[5], sq[6], sq[7]

    # Packed geoms tree and the records it points at.
    r.seek(tree_off)
    n = r.u32()
    tree = [r.unpack("II") for _ in range(n)]
    light_index = {}
    light_table = None
    if light_off:
        light_table, light_index = _parse_light_table(u, light_off)
    pos_index, mat_index = {}, {}
    positions, matrices, geoms = [], [], []
    for word, light_id in tree:
        off = (word & TREE_OFFSET_MASK) * 4
        rec = struct.unpack_from("<13IBB2s", u, off)
        mat_off, pos_off = rec[1], rec[2]
        if pos_off not in pos_index:
            pos_index[pos_off] = len(positions)
            positions.append(struct.unpack_from("<3f", u, pos_off))
        if mat_off not in mat_index:
            mat_index[mat_off] = len(matrices)
            matrices.append(struct.unpack_from("<9f", u, mat_off))
        if light_id and light_id not in light_index:
            raise ValueError(f"geom at {off:#x} uses light list {light_id:#x}, which does not start a list")
        geoms.append(CompiledGeom(
            name_offset=rec[0], matrix=mat_index[mat_off], position=pos_index[pos_off], prim=rec[3],
            coli_id=rec[4], geom_type=rec[5], events=rec[6], geom_and_group_con=rec[7], ex_data=rec[8],
            data_block=rec[9], world_file_id=rec[10], scripts=rec[11], geom_nr=rec[12], light_con=rec[13],
            assumed_draw_list=rec[14], dummy=rec[15], opens_group=bool(word & TREE_OPENS_GROUP),
            parents_closed=word >> TREE_PARENTS_SHIFT, light_list=light_index[light_id] if light_id else None))

    r.seek(groupinfo_off)
    group_counters = [list(r.unpack(f"{GEOM_TYPE_LISTS}I")) for _ in range(r.u32())]

    room_environments = None
    if room_env_off:
        r.seek(room_env_off)
        room_environments = [r.unpack("II") for _ in range(r.u32())]

    pathfinder = _parse_pathfinder(u, pf4_off) if pf4_off else None

    geom_resources = None
    if res_off:
        r.seek(res_off)
        geom_resources = [r.unpack("II") for _ in range(r.u32())]
    geom_resource_headers = None
    if res_hdrs_off:
        r.seek(res_hdrs_off)
        geom_resource_headers = [r.unpack("III") for _ in range(r.u32())]

    r.seek(typecount_off)
    type_counts = [r.unpack("III") for _ in range(r.u32())]

    return GeomList(
        packing=None, start_quad_1=sq[1], start_quad_2=sq[2], start_quad_3=sq[3], event_length=event_length,
        collision_data_offset=coli_off, material_desc_offset=mat_desc_off, physics_data_offset=phys_off,
        highest_geom_nr=highest, weapon_prims_offset=weapon_off, excluded_anim_names_offset=excl_off,
        geoms=geoms, positions=positions, matrices=matrices, group_counters=group_counters,
        light_table=light_table, room_environments=room_environments, pathfinder=pathfinder,
        geom_resources=geom_resources, geom_resource_headers=geom_resource_headers, geom_type_counts=type_counts)


def _parse_light_table(u, offset):
    size = struct.unpack_from("<I", u, offset)[0]
    words = struct.unpack_from(f"<{size // 4}I", u, offset + 4)
    static_words, dynamic_words, runtime_words, header_word = words[:4]
    if static_words + dynamic_words + runtime_words != size // 4:
        raise ValueError("light table sizes do not add up")
    lists, index = [], {}
    i = 4
    while i < static_words:
        index[i] = len(lists)
        head = words[i]
        i += 1
        entries = []
        while True:
            value = words[i]
            i += 1
            entries.append(value)
            if value & LISTUSER_END:
                break
        lists.append(LightList(head=head, entries=entries))
    if i != static_words:
        raise ValueError("light lists overrun the static buffer")
    pool = bytes(u[offset + 4 + static_words * 4:offset + 4 + size])
    table = LightTable(header_word=header_word, dynamic_words=dynamic_words, runtime_words=runtime_words,
                       lists=lists, pool=None if pool == bytes([LIGHT_POOL_FILL]) * len(pool) else pool)
    return table, index


def _parse_pathfinder(u, offset):
    length = struct.unpack_from("<I", u, offset)[0]
    r = Reader(u, offset + 4)
    counts = r.unpack("14H")
    arrays = {}
    for (name, fmt, _), count in zip(PF4_ARRAYS, counts):
        arrays[name] = [r.unpack(fmt) for _ in range(count)]
    if r.tell() != offset + 4 + length:
        raise ValueError(f"pathfinder arrays end at {r.tell():#x}, block ends at {offset + 4 + length:#x}")
    return Pathfinder(arrays=arrays, unused_count=counts[13])


# --- write -----------------------------------------------------------------

def write(g):
    packing = g.packing if g.packing is not None else PackedChunk(payload=b"")
    payload = write_payload(g)
    out = PackedChunk(payload=payload, stored=packing.stored, level=packing.level,
                      packed_length=packing.packed_length, compressed=packing.compressed)
    return write_packed(out)


def write_payload(g):
    w = Writer()
    w.write(bytes(HEADER_SIZE))
    w.align(ALIGN)

    # Geom area: for each geom in tree order its position (if new), matrix
    # (if new) and record, each on a quadword.
    pos_offsets, mat_offsets = {}, {}
    geom_offsets = []
    for geom in g.geoms:
        if geom.position not in pos_offsets:
            pos_offsets[geom.position] = w.tell()
            w.pack("3f", *g.positions[geom.position])
            w.align(ALIGN)
        if geom.matrix not in mat_offsets:
            mat_offsets[geom.matrix] = w.tell()
            w.pack("9f", *g.matrices[geom.matrix])
            w.align(ALIGN)
        geom_offsets.append(w.tell())
        w.pack("13IBB", geom.name_offset, mat_offsets[geom.matrix], pos_offsets[geom.position], geom.prim,
               geom.coli_id, geom.geom_type, geom.events, geom.geom_and_group_con, geom.ex_data,
               geom.data_block, geom.world_file_id, geom.scripts, geom.geom_nr, geom.light_con,
               geom.assumed_draw_list)
        w.write(geom.dummy)
        w.align(ALIGN)

    groupinfo_off = w.tell()
    w.u32(len(g.group_counters))
    for counters in g.group_counters:
        w.pack(f"{GEOM_TYPE_LISTS}I", *counters)
    w.align(ALIGN)

    light_off = 0
    list_ids = []
    if g.light_table is not None:
        light_off = w.tell()
        list_ids = _write_light_table(w, g.light_table)
        w.align(ALIGN)

    room_env_off = 0
    if g.room_environments is not None:
        room_env_off = w.tell()
        w.u32(len(g.room_environments))
        for pair in g.room_environments:
            w.pack("II", *pair)
        w.align(ALIGN)

    tree_off = w.tell()
    w.u32(len(g.geoms))
    for geom, off in zip(g.geoms, geom_offsets):
        word = (off // 4) | (TREE_OPENS_GROUP if geom.opens_group else 0) | (geom.parents_closed << TREE_PARENTS_SHIFT)
        w.pack("II", word, list_ids[geom.light_list] if geom.light_list is not None else 0)
    w.align(ALIGN)

    pf4_off = 0
    if g.pathfinder is not None:
        pf4_off = w.tell()
        _write_pathfinder(w, g.pathfinder)
        w.align(ALIGN)

    res_off = 0
    if g.geom_resources is not None:
        res_off = w.tell()
        w.u32(len(g.geom_resources))
        for entry in g.geom_resources:
            w.pack("II", *entry)
        w.align(ALIGN)
    res_hdrs_off = 0
    if g.geom_resource_headers is not None:
        res_hdrs_off = w.tell()
        w.u32(len(g.geom_resource_headers))
        for entry in g.geom_resource_headers:
            w.pack("III", *entry)
        w.align(ALIGN)

    typecount_off = w.tell()
    w.u32(len(g.geom_type_counts))
    for entry in g.geom_type_counts:
        w.pack("III", *entry)
    w.align(ALIGN)

    header = struct.pack("<18I", tree_off, g.start_quad_1, g.start_quad_2, g.start_quad_3, typecount_off,
                         groupinfo_off, light_off, g.event_length, res_hdrs_off, res_off, room_env_off,
                         g.collision_data_offset, g.material_desc_offset, pf4_off, g.physics_data_offset,
                         g.highest_geom_nr, g.weapon_prims_offset, g.excluded_anim_names_offset)
    out = bytearray(w.getvalue())
    out[:HEADER_SIZE] = header
    return bytes(out)


def _write_light_table(w, table):
    static = [0, table.dynamic_words, table.runtime_words, table.header_word]
    ids = []
    for lst in table.lists:
        ids.append(len(static))
        static.append(lst.head)
        static.extend(lst.entries)
    static[0] = len(static)
    pool_size = (table.dynamic_words + table.runtime_words) * 4
    w.u32(len(static) * 4 + pool_size)
    w.pack(f"{len(static)}I", *static)
    w.write(table.pool if table.pool is not None else bytes([LIGHT_POOL_FILL]) * pool_size)
    return ids


def _write_pathfinder(w, pf):
    body = Writer()
    counts = [len(pf.arrays[name]) for name, _, _ in PF4_ARRAYS] + [pf.unused_count]
    body.pack("14H", *counts)
    for name, fmt, _ in PF4_ARRAYS:
        for record in pf.arrays[name]:
            body.pack(fmt, *record)
    w.u32(body.tell())
    w.write(body.getvalue())


# --- helpers for new scenes ------------------------------------------------

def compute_type_counts(geoms, no_need_extra=None):
    """SGeomTypeCount rows sorted by type, as CountNrGeoms expects them.

    The disc sometimes counts more geoms of a type than the tree holds
    (resource geoms created later); this gives the plain count.
    """
    counts = {}
    for geom in geoms:
        counts[geom.geom_type] = counts.get(geom.geom_type, 0) + 1
    return [(t, c, (no_need_extra or {}).get(t, c)) for t, c in sorted(counts.items())]


GROUP_CLASS_BIT = 0x100000     # lGeomType bit CreateGeoms counts groups by


def check(g):
    """Problems CreateGeoms would trip over; every scene on the disc passes."""
    problems = []
    stack = [0]
    groups_seen = 0
    children = {}
    for i, geom in enumerate(g.geoms):
        if geom.parents_closed >= len(stack):
            problems.append(f"geom {i} closes {geom.parents_closed} groups, only {len(stack) - 1} open")
            break
        for _ in range(geom.parents_closed):
            stack.pop()
        children[stack[-1]] = children.get(stack[-1], 0) + 1
        row = None
        if geom.geom_type & GROUP_CLASS_BIT:
            groups_seen += 1
            row = groups_seen
        if geom.opens_group:
            if row is None:
                problems.append(f"geom {i} opens a group but its type {geom.geom_type:#x} is not a group class")
            stack.append(row)
        if not 0 <= geom.position < len(g.positions) or not 0 <= geom.matrix < len(g.matrices):
            problems.append(f"geom {i} has no position or matrix")
        if geom.light_list is not None and (g.light_table is None or geom.light_list >= len(g.light_table.lists)):
            problems.append(f"geom {i} uses a missing light list")
    if len(g.group_counters) != 1 + groups_seen:
        problems.append(f"{len(g.group_counters)} group counter rows, need 1 + {groups_seen} group-class geoms")
    for row, counters in enumerate(g.group_counters):
        if sum(counters) != children.get(row, 0):
            problems.append(f"group row {row} counts {sum(counters)} children, the tree gives {children.get(row, 0)}")
    nrs = [geom.geom_nr for geom in g.geoms]
    if len(set(nrs)) != len(nrs) or (nrs and min(nrs) < 1):
        problems.append("geom numbers must be unique and start at 1")
    if nrs and g.highest_geom_nr != max(nrs) + 1:
        problems.append(f"highest_geom_nr {g.highest_geom_nr} should be {max(nrs) + 1}")
    if g.physics_data_offset == 0:
        problems.append("physics_data_offset 0 makes AllocSequence parse the BUF magic; use 0xffffffff for none")
    return problems


def summary(g):
    lines = [
        f"geoms {len(g.geoms)}, positions {len(g.positions)}, matrices {len(g.matrices)}, "
        f"groups {len(g.group_counters)}, light lists {len(g.light_table.lists) if g.light_table else 0}",
        f"event length {g.event_length:#x}, highest geom nr {g.highest_geom_nr}",
        f"BUF offsets: material desc {g.material_desc_offset:#x}, physics {g.physics_data_offset:#x}, "
        f"weapon prims {g.weapon_prims_offset:#x}, excluded anims {g.excluded_anim_names_offset:#x}",
    ]
    if g.pathfinder:
        lines.append("pathfinder " + ", ".join(f"{k} {len(v)}" for k, v in g.pathfinder.arrays.items() if v))
    return "\n".join(lines)


def main(argv):
    if len(argv) == 3 and argv[1] == "info":
        print(summary(parse(open(argv[2], "rb").read())))
        return 0
    print(__doc__)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv))
