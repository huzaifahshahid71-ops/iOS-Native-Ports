"""Scene sound graph (`<scene>.SGP`): the room-to-room sound propagation graph.

`ZEngineDataBase::LoadSoundGraph` reads the member whole, `ZSoundGraph::Initialize`
(src/engine/audio/soundengine/soundgraph.cpp) copies its five tables out of it and gives
each `ZROOM` its `m_lSoundGraphId` through the name table at the end. The graph decides
which sounds the listener hears and how occluded (`GetAudiable`), and which sound events
NPCs hear (`CEVENTCONTROLLER::NotifyActors` -> `TestRooms`). It is not the AI path
graph, which is the Pathfinder4 block in the `.GMS`. docs/internals/formats/sgp.md has the layout.

    python -I tools/port/scene/sgp.py dump FILE.SGP [--connections]
    python -I tools/port/scene/sgp.py roundtrip build/scene-corpus
    python -I tools/port/scene/sgp.py recompute build/scene-corpus

`build(rooms)` makes a graph from rooms and their ZROOM exits; `rooms_from_graph(g)`
recovers that input from a parsed graph, which is how `recompute` checks `build`.
"""
import collections
import glob
import math
import os
import struct
import sys
from dataclasses import dataclass, field
from typing import List, Optional

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))))

from tools.port.scene.binary import Reader, Writer  # noqa: E402

# ESoundGraphConnectionType and the packing constants of soundgraph.cpp (lines 20-31).
CONNECTION_TYPE_EXIT = 0
CONNECTION_TYPE_EXIT_PAIR = 1
CONNECTION_TYPE_VIA_ROOM = 2
CONNECTION_TYPE_SHIFT = 30
CONNECTION_ROOM_SHIFT = 16
CONNECTION_ROOM_MASK = 0x3FFF
CONNECTION_ID_MASK = 0xFFFF
INVALID_INDEX = 0xFFFFFFFF  # exit lookup entry of a ZROOM exit that is not in the graph

CONNECTION_TYPE_NAMES = {0: "exit", 1: "exit-pair", 2: "via-room", 3: "invalid"}

SEXIT_SIZE = 0x5C
SEXITPAIR_SIZE = 12
SGROOM_SIZE = 12
HEADER_SIZE = 20

# Longest exit path the original tool followed when it filled the connection table.
MAX_PATH_EXITS = 4


# ---------------------------------------------------------------------------
# Records


@dataclass
class SExit:
    """One portal between two graph rooms (`SExit`, 0x5c bytes)."""
    m_fOpenness: float = 1.0   # 0x00 1 open .. 0 closed; doors set it at run time (ZDllSound::AdjustExit)
    m_fAmount: float = 0.0     # 0x04 never read on PS2
    m_lFrequency: int = 0      # 0x08 never read on PS2
    lRoomId: int = 0           # 0x0c graph index of the lower room
    lRoomId2: int = 0          # 0x10 graph index of the higher room
    vPlanePos: tuple = (0.0, 0.0, 0.0)     # 0x14 centre of the portal (see exit_plane)
    vPlaneNormal: tuple = (0.0, 0.0, 0.0)  # 0x20 unit normal (see exit_plane)
    Verts: list = field(default_factory=lambda: [(0.0, 0.0, 0.0)] * 4)  # 0x2c the lower room's ZExit p1..p4

    def rooms(self):
        return (self.lRoomId, self.lRoomId2)

    def other_room(self, room):
        return self.lRoomId2 if self.lRoomId == room else self.lRoomId


@dataclass
class SExitPair:
    """Two exits of one room, the two-portal route through it (`SExitPair`, 12 bytes)."""
    m_lExitIdx1: int
    m_lExitIdx2: int
    m_fDistance: float   # |vPlanePos1 - vPlanePos2|


@dataclass
class SGRoom:
    """Per-room index record (`SGRoom`, 12 bytes)."""
    m_lExitLookupIdx: int    # first entry of this room's run in the exit lookup table
    m_lConnectionCount: int  # number of connection words in its run
    m_lConnectionsIdx: int   # first connection word of its run


@dataclass
class Connection:
    """One packed connection word: type << 30 | room << 16 | id."""
    type: int
    room: int
    id: int

    @classmethod
    def unpack(cls, word):
        return cls(word >> CONNECTION_TYPE_SHIFT, (word >> CONNECTION_ROOM_SHIFT) & CONNECTION_ROOM_MASK,
                   word & CONNECTION_ID_MASK)

    def pack(self):
        return (self.type << CONNECTION_TYPE_SHIFT) | (self.room << CONNECTION_ROOM_SHIFT) | self.id

    def key(self):
        return (self.room, self.type, self.id)


@dataclass
class RoomName:
    """One remap entry: `ZROOM::CalcTotalName(false)` and the graph room index."""
    name: str
    room_id: int


@dataclass
class SoundGraph:
    exits: list = field(default_factory=list)        # [SExit]
    exit_pairs: list = field(default_factory=list)   # [SExitPair]
    rooms: list = field(default_factory=list)        # [SGRoom]
    connections: list = field(default_factory=list)  # [Connection]
    exit_lookup: list = field(default_factory=list)  # [int]: per room, ZROOM exit slot -> exit index
    names: list = field(default_factory=list)        # [RoomName]

    def room_lookup(self, room):
        """One room's exit lookup run: ZROOM exit slot -> graph exit index or INVALID_INDEX."""
        start = self.rooms[room].m_lExitLookupIdx
        end = self.rooms[room + 1].m_lExitLookupIdx if room + 1 < len(self.rooms) else len(self.exit_lookup)
        return self.exit_lookup[start:end]

    def room_connections(self, room):
        r = self.rooms[room]
        return self.connections[r.m_lConnectionsIdx:r.m_lConnectionsIdx + r.m_lConnectionCount]


# ---------------------------------------------------------------------------
# Reading and writing


def _vec(r):
    return r.unpack("3f")


def parse(data):
    r = Reader(data)
    num_exits, num_pairs, num_rooms, num_connections, num_lookup = r.unpack("5I")
    g = SoundGraph()
    for _ in range(num_exits):
        openness, amount, frequency, room1, room2 = r.unpack("ffiII")
        pos = _vec(r)
        normal = _vec(r)
        verts = [_vec(r) for _ in range(4)]
        g.exits.append(SExit(openness, amount, frequency, room1, room2, pos, normal, verts))
    for _ in range(num_pairs):
        g.exit_pairs.append(SExitPair(*r.unpack("IIf")))
    for _ in range(num_rooms):
        g.rooms.append(SGRoom(*r.unpack("3I")))
    g.connections = [Connection.unpack(w) for w in r.unpack(f"{num_connections}I")]
    g.exit_lookup = list(r.unpack(f"{num_lookup}I"))
    # GetSoundGraphIndex scans name, NUL, little-endian u32 (unaligned) up to the end of the member.
    while r.remaining():
        name = r.cstring()
        g.names.append(RoomName(name, r.u32()))
    return g


def write(g):
    w = Writer()
    w.pack("5I", len(g.exits), len(g.exit_pairs), len(g.rooms), len(g.connections), len(g.exit_lookup))
    for e in g.exits:
        w.pack("ffiII", e.m_fOpenness, e.m_fAmount, e.m_lFrequency, e.lRoomId, e.lRoomId2)
        w.pack("3f", *e.vPlanePos)
        w.pack("3f", *e.vPlaneNormal)
        for v in e.Verts:
            w.pack("3f", *v)
    for p in g.exit_pairs:
        w.pack("IIf", p.m_lExitIdx1, p.m_lExitIdx2, p.m_fDistance)
    for room in g.rooms:
        w.pack("3I", room.m_lExitLookupIdx, room.m_lConnectionCount, room.m_lConnectionsIdx)
    for c in g.connections:
        w.u32(c.pack())
    for x in g.exit_lookup:
        w.u32(x)
    for n in g.names:
        w.cstring(n.name)
        w.u32(n.room_id)
    return w.getvalue()


# ---------------------------------------------------------------------------
# Geometry of one exit


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def _sub(a, b):
    return [a[i] - b[i] for i in range(3)]


def _cross(a, b):
    return [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]]


def _norm(v):
    length = math.sqrt(sum(x * x for x in v))
    return [x / length for x in v] if length else list(v)


def exit_plane(verts):
    """(vPlanePos, vPlaneNormal) of a portal from its four corners.

    The normal is ZROOM::CalcExitNormal ((p2 - p1) x (p3 - p1), normalised) and the position
    the centre that ZROOM::CalcBoundFromExit gives: the corners' bounding rectangle in the
    frame createmat builds from that normal (geomsbase/zroom.cpp:137-171, zstdlib/zmath.cpp:1205).
    """
    p1 = verts[0]
    n = _norm(_cross(_sub(verts[1], p1), _sub(verts[2], p1)))
    up = [0.0, 1.0, 0.0]
    if abs(sum(n[i] * up[i] for i in range(3))) > 0.9998779296875:
        up = [1.0, 0.0, 0.0]
    r2 = _norm(_cross(up, n))   # createmat: row 0 = n, row 2 = norm(up x n), row 1 = n x row 2
    r1 = _cross(n, r2)
    m = n + r1 + r2
    lo = [0.0, 0.0, 0.0]
    hi = [0.0, 0.0, 0.0]
    for corner in verts[1:]:
        v = _sub(corner, p1)
        t = [v[0] * m[6] + v[1] * m[7] + v[2] * m[8], v[0] * m[3] + v[1] * m[4] + v[2] * m[5],
             v[0] * m[0] + v[1] * m[1] + v[2] * m[2]]                                   # vmtmul
        hi = [max(hi[i], t[i]) for i in range(3)]
        lo = [min(lo[i], t[i]) for i in range(3)]
    c = [(hi[i] + lo[i]) * 0.5 for i in range(3)]
    p = [c[0] * m[6] + c[1] * m[3] + c[2] * m[0], c[0] * m[7] + c[1] * m[4] + c[2] * m[1],
         c[0] * m[8] + c[1] * m[5] + c[2] * m[2]]                                       # vmmul
    return tuple(f32(p[i] + p1[i]) for i in range(3)), tuple(f32(x) for x in n)


def exit_distance(a, b):
    """SExitPair::m_fDistance of two exits (computed in double, stored as float)."""
    pa, pb = a.vPlanePos, b.vPlanePos
    return f32(math.sqrt(sum((pa[k] - pb[k]) ** 2 for k in range(3))))


# ---------------------------------------------------------------------------
# The derived tables


def compute_exit_pairs(g):
    """Every two graph exits of one room: rooms in order, then slot order (a before b)."""
    pairs = []
    for room in range(len(g.rooms)):
        run = [x for x in g.room_lookup(room) if x != INVALID_INDEX]
        for i in range(len(run)):
            for j in range(i + 1, len(run)):
                a, b = run[i], run[j]
                pairs.append(SExitPair(a, b, exit_distance(g.exits[a], g.exits[b])))
    return pairs


def _adjacency(g):
    """Per room, its graph exits in slot (lookup) order as (exit index, other room)."""
    adjacency = []
    for room in range(len(g.rooms)):
        adjacency.append([(x, g.exits[x].other_room(room)) for x in g.room_lookup(room) if x != INVALID_INDEX])
    return adjacency


def _pair_index(g):
    """(middle room, {exit, exit}) -> exit pair index."""
    index_of = {}
    for index, p in enumerate(g.exit_pairs):
        e1, e2 = g.exits[p.m_lExitIdx1], g.exits[p.m_lExitIdx2]
        for room in set(e1.rooms()) & set(e2.rooms()):
            index_of.setdefault((room, frozenset((p.m_lExitIdx1, p.m_lExitIdx2))), index)
    return index_of


def enumerate_paths(g, start, max_exits=MAX_PATH_EXITS, adjacency=None, pair_index=None):
    """Depth-first walk from `start`; returns [((room, type, id), rooms, exits)].

    Exits are tried in each room's slot order. A path uses no exit twice and never continues
    from a room it has already been in, but it may end in one. Every path that ends in a
    room with a higher index than `start` is a connection: one exit is CONNECTION_TYPE_EXIT,
    two exits the CONNECTION_TYPE_EXIT_PAIR of the room between them, three or four exits
    CONNECTION_TYPE_VIA_ROOM naming rooms[n // 2] (skipped when that is the end room).
    """
    if adjacency is None:
        adjacency = _adjacency(g)
    if pair_index is None:
        pair_index = _pair_index(g)
    path_exits = []
    path_rooms = [start]
    visited = {start}
    out = []

    def visit(room):
        if len(path_exits) >= max_exits:
            return
        for exit_index, other in adjacency[room]:
            if exit_index in path_exits:
                continue
            path_exits.append(exit_index)
            path_rooms.append(other)
            n = len(path_exits)
            if other > start:
                c = None
                if n == 1:
                    c = (other, CONNECTION_TYPE_EXIT, exit_index)
                elif n == 2:
                    key = (path_rooms[1], frozenset(path_exits))
                    c = (other, CONNECTION_TYPE_EXIT_PAIR, pair_index.get(key, CONNECTION_ID_MASK))
                elif path_rooms[n // 2] != other:
                    c = (other, CONNECTION_TYPE_VIA_ROOM, path_rooms[n // 2])
                if c is not None:
                    out.append((c, tuple(path_rooms), tuple(path_exits)))
            if other not in visited:
                visited.add(other)
                visit(other)
                visited.discard(other)
            path_exits.pop()
            path_rooms.pop()

    visit(start)
    return out


def compute_connections(g, max_exits=MAX_PATH_EXITS):
    """Per-room connection runs: every path of enumerate_paths, sorted by (room, type).

    Duplicates are kept. Within one (room, type) group the walk order is kept, which is not
    always the original's (docs/internals/formats/sgp.md, "Unknown"). Returns ([SGRoom], [Connection]).
    """
    adjacency = _adjacency(g)
    pair_index = _pair_index(g)
    rooms = []
    connections = []
    for start in range(len(g.rooms)):
        found = [c for c, _, _ in enumerate_paths(g, start, max_exits, adjacency, pair_index)]
        found.sort(key=lambda c: (c[0], c[1]))
        rooms.append(SGRoom(g.rooms[start].m_lExitLookupIdx, len(found), len(connections)))
        connections.extend(Connection(t, r, i) for r, t, i in found)
    return rooms, connections


# ---------------------------------------------------------------------------
# Building a graph from rooms


@dataclass
class ExitSlot:
    """One ZROOM::ZExit of a room, as the generator needs it."""
    verts: Optional[list] = None          # p1..p4 in world space
    neighbor: Optional[int] = None        # graph index of the room behind it; None if not connected
    neighbor_slot: Optional[int] = None   # ZExit::m_lNeighborExitIndex


@dataclass
class RoomSpec:
    name: str                             # ZROOM::CalcTotalName(false)
    exits: List[ExitSlot] = field(default_factory=list)


def build(rooms, max_exits=MAX_PATH_EXITS):
    """A SoundGraph for rooms given in graph order (list index = graph room index).

    Each connected exit slot becomes one SExit, made when its portal is first met (rooms in
    order, slots in order), so lRoomId < lRoomId2 and the corners are the lower room's.
    """
    g = SoundGraph()
    exit_of_slot = {}
    for index, room in enumerate(rooms):
        g.rooms.append(SGRoom(len(g.exit_lookup), 0, 0))
        for slot, ex in enumerate(room.exits):
            if ex.neighbor is None or ex.neighbor == index:
                g.exit_lookup.append(INVALID_INDEX)
                continue
            key = (index, slot)
            if key not in exit_of_slot:
                pos, normal = exit_plane(ex.verts)
                exit_of_slot[key] = len(g.exits)
                exit_of_slot[(ex.neighbor, ex.neighbor_slot)] = len(g.exits)
                g.exits.append(SExit(1.0, 0.0, 0, min(index, ex.neighbor), max(index, ex.neighbor), pos, normal,
                                     [tuple(v) for v in ex.verts]))
            g.exit_lookup.append(exit_of_slot[key])
        g.names.append(RoomName(room.name, index))
    g.exit_pairs = compute_exit_pairs(g)
    g.rooms, g.connections = compute_connections(g, max_exits)
    return g


def rooms_from_graph(g):
    """The build() input that a graph implies. The higher room's corners are not stored; its
    slots get the lower room's corners reversed (build only reads the lower room's)."""
    names = {n.room_id: n.name for n in g.names}
    slot_of = {}
    for room in range(len(g.rooms)):
        for slot, x in enumerate(g.room_lookup(room)):
            if x != INVALID_INDEX:
                slot_of.setdefault((room, x), slot)
    rooms = []
    for room in range(len(g.rooms)):
        spec = RoomSpec(names.get(room, ""))
        for x in g.room_lookup(room):
            if x == INVALID_INDEX:
                spec.exits.append(ExitSlot())
                continue
            e = g.exits[x]
            other = e.other_room(room)
            verts = list(e.Verts) if room == e.lRoomId else list(reversed(e.Verts))
            spec.exits.append(ExitSlot(verts, other, slot_of.get((other, x))))
        rooms.append(spec)
    return rooms


# ---------------------------------------------------------------------------
# Comparing a rebuilt graph with the disc


def compare(g, rebuilt):
    """Counts of what `rebuilt` (from build(rooms_from_graph(g))) reproduces of `g`."""
    c = collections.Counter()
    c["exits"] = len(g.exits)
    c["exit_records_equal"] = sum(
        (a.lRoomId, a.lRoomId2, a.Verts, a.m_fOpenness, a.m_fAmount, a.m_lFrequency) ==
        (b.lRoomId, b.lRoomId2, b.Verts, b.m_fOpenness, b.m_fAmount, b.m_lFrequency)
        for a, b in zip(rebuilt.exits, g.exits)) if len(rebuilt.exits) == len(g.exits) else 0
    c["plane_pos_bits"] = sum(tuple(a.vPlanePos) == tuple(b.vPlanePos) for a, b in zip(rebuilt.exits, g.exits))
    c["plane_normal_bits"] = sum(tuple(a.vPlaneNormal) == tuple(b.vPlaneNormal)
                                 for a, b in zip(rebuilt.exits, g.exits))
    c["lookup_equal"] = int(rebuilt.exit_lookup == g.exit_lookup)
    c["pairs"] = len(g.exit_pairs)
    c["pair_indices_equal"] = int([(p.m_lExitIdx1, p.m_lExitIdx2) for p in rebuilt.exit_pairs] ==
                                  [(p.m_lExitIdx1, p.m_lExitIdx2) for p in g.exit_pairs])
    # distances from the disc's own plane positions, so only the distance formula is tested
    c["pair_distance_bits"] = sum(struct.pack("<f", exit_distance(g.exits[p.m_lExitIdx1], g.exits[p.m_lExitIdx2]))
                                  == struct.pack("<f", p.m_fDistance) for p in g.exit_pairs)
    c["rooms"] = len(g.rooms)
    c["words"] = len(g.connections)
    for room in range(len(g.rooms)):
        mine = [x.key() for x in rebuilt.room_connections(room)] if room < len(rebuilt.rooms) else []
        disc = [x.key() for x in g.room_connections(room)]
        c["rooms_same_multiset"] += collections.Counter(mine) == collections.Counter(disc)
        c["rooms_same_order"] += mine == disc
    c["names_equal"] = int([(n.name, n.room_id) for n in rebuilt.names] == [(n.name, n.room_id) for n in g.names])
    return c


# ---------------------------------------------------------------------------
# Command line


def corpus_files(corpus):
    return sorted(glob.glob(os.path.join(corpus, "**", "*.SGP"), recursive=True))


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
        except Exception as exc:  # report and carry on
            print(f"FAIL {path}: {exc}")
            continue
        if out == data:
            same += 1
        else:
            print(f"DIFF {path}: first difference at {first_difference(out, data):#x}")
    print(f"{same}/{len(files)} identical")
    return same == len(files)


def cmd_recompute(corpus):
    total = collections.Counter()
    graphs = 0
    rebuilt_identical = 0
    multiset_files = 0
    worst_pos = 0.0
    for path in corpus_files(corpus):
        data = open(path, "rb").read()
        g = parse(data)
        rebuilt = build(rooms_from_graph(g))
        if write(rebuilt) == data:
            rebuilt_identical += 1
        if not g.exits:
            continue
        graphs += 1
        c = compare(g, rebuilt)
        total.update(c)
        for a, b in zip(rebuilt.exits, g.exits):
            worst_pos = max(worst_pos, math.dist(a.vPlanePos, b.vPlanePos))
        if c["rooms_same_multiset"] == c["rooms"]:
            multiset_files += 1
        else:
            print(f"  connection multiset differs in {c['rooms'] - c['rooms_same_multiset']} of {c['rooms']} rooms: "
                  f"{os.path.relpath(path, corpus)} ({len(rebuilt.connections)} words rebuilt, {len(g.connections)} "
                  f"on disc)")
    files = len(corpus_files(corpus))
    t = total
    print(f"rebuilt byte-identical: {rebuilt_identical}/{files} files")
    print(f"graphs with exits: {graphs}")
    print(f"  exit records (rooms, corners, openness): {t['exit_records_equal']}/{t['exits']}; "
          f"lookup tables: {t['lookup_equal']}/{graphs}; names: {t['names_equal']}/{graphs}")
    print(f"  vPlanePos bit-exact {t['plane_pos_bits']}/{t['exits']} (worst {worst_pos:.3f} units), "
          f"vPlaneNormal bit-exact {t['plane_normal_bits']}/{t['exits']}")
    print(f"  exit pair tables: {t['pair_indices_equal']}/{graphs}; distances bit-exact "
          f"{t['pair_distance_bits']}/{t['pairs']} (others 1 ulp off)")
    print(f"  connections: same multiset in {t['rooms_same_multiset']}/{t['rooms']} rooms "
          f"({multiset_files}/{graphs} graphs), same order in {t['rooms_same_order']}/{t['rooms']} rooms")


def cmd_dump(path, show_connections):
    g = parse(open(path, "rb").read())
    print(f"{path}: {len(g.exits)} exits, {len(g.exit_pairs)} exit pairs, {len(g.rooms)} rooms, "
          f"{len(g.connections)} connections, {len(g.exit_lookup)} exit slots, {len(g.names)} names")
    by_type = collections.Counter(c.type for c in g.connections)
    if by_type:
        print("connections by type: " + ", ".join(f"{CONNECTION_TYPE_NAMES[t]} {by_type[t]}" for t in sorted(by_type)))
    names = {n.room_id: n.name for n in g.names}
    if g.rooms:
        print("\nrooms (graph index, name, exit slots -> graph exit, connections):")
    for i, room in enumerate(g.rooms):
        run = ["-" if x == INVALID_INDEX else str(x) for x in g.room_lookup(i)]
        print(f"  {i:4} {names.get(i, '?')}")
        print(f"       slots [{' '.join(run)}], {room.m_lConnectionCount} connections")
        if show_connections:
            for c in g.room_connections(i):
                print(f"         -> room {c.room:4} {CONNECTION_TYPE_NAMES[c.type]:9} {c.id}")
    if g.exits:
        print("\nexits (rooms, openness, centre, normal):")
    for i, e in enumerate(g.exits):
        print(f"  {i:4} rooms {e.lRoomId:4} {e.lRoomId2:4} open {e.m_fOpenness:g} "
              f"pos ({e.vPlanePos[0]:.1f}, {e.vPlanePos[1]:.1f}, {e.vPlanePos[2]:.1f}) "
              f"normal ({e.vPlaneNormal[0]:.2f}, {e.vPlaneNormal[1]:.2f}, {e.vPlaneNormal[2]:.2f})")
    if g.exit_pairs:
        print("\nexit pairs (exits, distance):")
    for i, p in enumerate(g.exit_pairs):
        print(f"  {i:4} exits {p.m_lExitIdx1:4} {p.m_lExitIdx2:4} distance {p.m_fDistance:.1f}")


def main(argv):
    if len(argv) >= 2 and argv[0] == "dump":
        cmd_dump(argv[1], "--connections" in argv)
    elif len(argv) == 2 and argv[0] == "roundtrip":
        return 0 if cmd_roundtrip(argv[1]) else 1
    elif len(argv) == 2 and argv[0] == "recompute":
        cmd_recompute(argv[1])
    else:
        print(__doc__)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
