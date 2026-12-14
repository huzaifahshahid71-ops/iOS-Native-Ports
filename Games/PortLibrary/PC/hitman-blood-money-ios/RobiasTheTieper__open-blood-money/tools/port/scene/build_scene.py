#!/usr/bin/env python3
"""Build a new scene from the player's disc and our own content, as a port mod.

The spec (JSON, see tools/port/scene/specs/) names a base scene on the disc whose non-world
objects the new scene keeps: the Hitman and his setup, the camera, the OSD and menus, game
data, items and weapons, the ZDefines and, for a mission base, the level control and the
characters' models, outfits and animations. Everything else is removed by path rules: the
base level's world geometry, rooms, lights, characters, sounds and effects. The tool then
adds our own world:

- rooms (a textured floor and four walls each), joined by doorways with portals (ZExit),
  sound-graph exits and one navigation graph that spans them all;
- their collision (.OCT), room trees (.RMC/.RMI), sound graph (.SGP), navigation (the .GMS
  pathfinder block) and lights;
- actors cloned from the base scene's characters, with their AI scripts, outfits and
  waypoint routes;
- the mission: the level control's script imports pointed at our targets and exit.

It moves the Hitman's start into the level and writes a mod folder that the port loads
(docs/modding/levels/new-scene.md).

    python -I tools/port/scene/build_scene.py SPEC.json --out MOD_DIR [--iso ISO]

Nothing from the disc goes into the repository: the base members are read from the ISO
each time the tool runs.
"""
import argparse
import copy
import io
import json
import math
import struct
import sys
import zipfile
from dataclasses import dataclass, field
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT_DIR))
sys.path.insert(0, str(ROOT_DIR / "tools" / "port"))

from tools.port import disc as disc_reader  # noqa: E402
from tools.port.scene import gms, prp, prp_schema, prm, tex, rooms, sgp  # noqa: E402
from tools.port.scene import oct as octree  # noqa: E402
from tools.port.scene import mission as mission_logic  # noqa: E402
import prm_dump  # noqa: E402  (tools/port/prm_dump.py)

IDENTITY = [0.0, 0.0, 1.0, 0.0, 1.0, 0.0, 1.0, 0.0, 0.0]   # IOI's unrotated matrix
GEOMCLASS_GROUP = 0x100001
GEOMCLASS_ROOM = 0x100021
GEOMCLASS_STDOBJ = 0x200002
GEOMCLASS_USEPOINT = 0x200445
GEOMCLASS_LIST = 0x800001a
GROUP_CLASS_BIT = 0x100000
ROOT_NAME = "ROOT"
GT_TREEGROUPS = 4          # eGlobalTreeType: the slot of a group's bound trees that lists child tree groups
EXIT_CONNECTED = 0x2       # ZROOM::ZExit::EXIT_CONNECTED

_schema = prp_schema.load()


# --------------------------------------------------------------------------- scene tree

@dataclass
class Node:
    """One geometry: its PRP record, its GMS record (None for ROOT) and its children."""
    geom: prp.Geom
    compiled: gms.CompiledGeom | None
    name: str
    children: list = field(default_factory=list)

    @property
    def geom_type(self):
        return GEOMCLASS_ROOM if self.compiled is None else self.compiled.geom_type

    def walk(self, depth=0):
        yield depth, self
        for child in self.children:
            yield from child.walk(depth + 1)


def build_tree(g, p, buf):
    """Pair the PRP tree with the GMS packed tree (CreateGeoms reads them in step)."""
    def name_at(offset):
        end = buf.find(b"\0", offset)
        return buf[offset:end].decode("latin-1")

    records = iter(g.geoms)

    def make(geom, compiled):
        node = Node(geom, compiled, name_at(compiled.name_offset) if compiled else ROOT_NAME)
        for child in geom.children:
            node.children.append(make(child, next(records)))
        return node

    root = make(p.root, None)
    if next(records, None) is not None:
        raise ValueError("GMS has more geometries than the PRP tree")
    return root


def path_index(root):
    """Lower-case geometry path -> node, as ZGROUP::FindGeom resolves them."""
    index = {}

    def visit(node, path):
        index.setdefault(path.lower(), node)
        for child in node.children:
            visit(child, path + "\\" + child.name)

    visit(root, ROOT_NAME)
    return index


def node_paths(root):
    out = {}

    def visit(node, path):
        out[id(node)] = path
        for child in node.children:
            visit(child, path + "\\" + child.name)

    visit(root, ROOT_NAME)
    return out


def class_of(node):
    return _schema.geom_classes.get(node.geom_type, (None,))[0]


def lineage(class_name):
    return set(_schema.lineage(class_name)) if class_name else set()


# --------------------------------------------------------------------------- base-geom slots

_list_types = {}


def base_geom_list_type(geom_type):
    """GetBaseGeomListType(SCompiledGeom *): 0 group, 1 std obj, 2 light, 3 other."""
    if geom_type not in _list_types:
        cls = _schema.geom_classes.get(geom_type, (None,))[0]
        lin = lineage(cls)
        if not cls:
            value = 3
        elif "ZSHAPE" in lin:
            value = 1
        elif "ZSTDOBJ" in lin:
            value = 3 if ("ZBOUND" in lin or "ZSNDOBJ" in lin) else 1
        elif "ZGROUP" in lin:
            value = 0
        elif "ZLIGHT" in lin:
            value = 2
        else:
            value = 3
        _list_types[geom_type] = value
    return _list_types[geom_type]


def list_slot(compiled):
    return base_geom_list_type(compiled.geom_type) + 8 * compiled.assumed_draw_list


def simulate_refs(g):
    """The run-time REF (base-geom slot + 1) CreateGeoms gives each tree entry.

    ROOT is slot 0 (AllocRootGroup). When a group's first child arrives, CreateGeoms
    allocates the group's counter-row sum of ZBaseGeoms in one run and hands them out per
    list type in type order. Checked against the .OCT/.RMC REFs of the disc scenes."""
    next_slot = 1
    stack, current = [], None
    group_nr, new_group = 1, True
    refs = []
    for compiled in g.geoms:
        for _ in range(compiled.parents_closed):
            current = stack.pop()
        if new_group:
            row = g.group_counters[group_nr - 1]
            current = {}
            for i in range(gms.GEOM_TYPE_LISTS):
                if row[i]:
                    current[i] = next_slot
                    next_slot += row[i]
            new_group = False
        slot_type = list_slot(compiled)
        refs.append(current[slot_type] + 1)
        current[slot_type] += 1
        if compiled.geom_type & GROUP_CLASS_BIT:
            group_nr += 1
        if compiled.opens_group:
            stack.append(current)
            new_group = True
    return refs


def static_containers(root):
    """Static ZTreeGroups in the order CreateBoundTrees hands out .OCT blocks:
    ZGROUP::RecurGetNext from the root, which visits children in reverse attach order."""
    out = []

    def visit(node):
        if node.compiled is None or "ZROOM" in lineage(class_of(node)) or "ZBackdrop" in lineage(class_of(node)):
            out.append(node)
        for child in reversed(node.children):
            visit(child)

    visit(root)
    return out


# --------------------------------------------------------------------------- references

def _string_tokens(obj):
    """Every String token in an object that holds a geometry path, with its property."""
    for item in obj.items:
        if isinstance(item, prp.Property):
            for token, parent in _strings_in(item.values, item):
                yield item, token, parent


def _strings_in(values, parent):
    for v in values:
        if isinstance(v, prp.Scalar):
            if v.tag == prp.TAG_String:
                yield v, parent
        elif isinstance(v, prp.Array):
            yield from _strings_in(v.items, v)


def is_path(text):
    return isinstance(text, str) and text[:5].upper() == "ROOT\\"


def resolves(index, text):
    return text.lower() in index


def scrub_references(root, report):
    """Clear every geometry path that no longer resolves (single references become '',
    entries of a REFTAB container are dropped)."""
    index = path_index(root)
    cleared = 0
    for _, node in root.walk():
        objects = [node.geom.object] + [c.object for c in node.geom.controllers]
        for obj in objects:
            for item in obj.items:
                if not isinstance(item, prp.Property):
                    continue
                vals = item.values
                if vals and isinstance(vals[0], prp.Scalar) and vals[0].tag == prp.TAG_Container and \
                        all(isinstance(v, prp.Scalar) and v.tag == prp.TAG_String for v in vals[1:]):
                    kept = [v for v in vals[1:] if not (is_path(v.value) and not resolves(index, v.value))]
                    if len(kept) != len(vals) - 1:
                        cleared += len(vals) - 1 - len(kept)
                        item.values = [prp.Scalar(prp.TAG_Container, len(kept))] + kept
                    continue
                for token, _parent in _strings_in(vals, item):
                    if is_path(token.value) and not resolves(index, token.value):
                        token.value = ""
                        cleared += 1
    report.append(f"cleared {cleared} references to removed geometries")


def scrub_defines(defines, root, report):
    index = path_index(root)
    for d in defines:
        if d.type == prp.CCOM_TYPE_GEOMREF and is_path(d.data) and not resolves(index, d.data):
            report.append(f"ZDefine {d.name}: {d.data!r} removed")
            d.data = ""
        elif d.type == prp.CCOM_TYPE_GEOMREFTAB:
            d.data = [x for x in d.data if not (is_path(x) and not resolves(index, x))]


# --------------------------------------------------------------------------- pruning

def matches(rule, path, node):
    """A path rule: {"path": exact}, {"prefix": ...}, {"name_prefix": ...}, {"class": ...}."""
    low = path.lower()
    if "path" in rule:
        return low == rule["path"].lower()
    if "prefix" in rule:
        return low.startswith(rule["prefix"].lower())
    if "name_prefix" in rule:
        return node.name.lower().startswith(rule["name_prefix"].lower())
    if "class" in rule:
        return class_of(node) == rule["class"]
    raise ValueError(f"unknown rule {rule}")


def prune(root, rules, report, keep_rules=()):
    """Remove every subtree a rule matches, except those a keep rule matches."""
    paths = node_paths(root)
    removed = []

    def visit(node):
        kept = []
        for child in node.children:
            path = paths[id(child)]
            if any(matches(rule, path, child) for rule in rules) and \
                    not any(matches(rule, path, child) for rule in keep_rules):
                removed.append(child)
                continue
            visit(child)
            kept.append(child)
        node.children = kept

    visit(root)
    count = sum(1 for n in removed for _ in n.walk())
    report.append(f"removed {len(removed)} subtrees, {count} geometries")
    return removed


def prune_unreferenced_clone_groups(root, report):
    """CloneGroup_* groups hold the clones that a ZAllocMany (m_rCloneGroup) fills; drop the
    ones whose owner is gone."""
    while True:
        wanted = set()
        for _, node in root.walk():
            for obj in [node.geom.object] + [c.object for c in node.geom.controllers]:
                for _, token, _ in _string_tokens(obj):
                    if is_path(token.value):
                        wanted.add(token.value.lower())
        before = len(root.children)
        root.children = [c for c in root.children
                         if not c.name.startswith("CloneGroup_") or ("root\\" + c.name.lower()) in wanted]
        if len(root.children) == before:
            break
        report.append(f"removed {before - len(root.children)} clone groups without an owner")


def drop_controllers(root, rules, report):
    paths = node_paths(root)
    for _, node in root.walk():
        before = len(node.geom.controllers)
        for rule in rules:
            if paths[id(node)].lower() == rule["path"].lower():
                node.geom.controllers = [c for c in node.geom.controllers if c.name not in rule["controllers"]]
        if len(node.geom.controllers) != before:
            report.append(f"{paths[id(node)]}: dropped {before - len(node.geom.controllers)} controllers")


# --------------------------------------------------------------------------- property helpers

def get_prop(obj, name):
    for item in obj.items:
        if isinstance(item, prp.Property) and item.name == name:
            return item
    return None


def prop_int(obj, name):
    item = get_prop(obj, name)
    value = item.value if item is not None else 0
    return value if isinstance(value, int) else 0


def set_prop(obj, name, value):
    item = get_prop(obj, name)
    if item is None:
        raise KeyError(name)
    kind = "ZDataProperty"
    if item.values and isinstance(item.values[0], prp.Scalar) and item.values[0].tag == prp.TAG_Enum:
        prop = next(p for p in _schema.chain(obj.class_name) if p.name == name and p.owner == item.owner)
        if value not in _schema.enums[prop.enum].values:
            raise ValueError(f"Unknown {item.type} value for {name}: {value}")
        kind = prop.kind
    item.values = prp.encode_value(item.type, value, kind, _schema)


def set_import(obj, name, value):
    """Set one script import (a ScriptC object's SIT_* property) to a value of its kind:
    a path for a REF import, a number (or list) for the others."""
    item = get_prop(obj, name)
    if item is None:
        raise KeyError(f"script import {name}")
    if item.type.startswith("SIT_REF"):
        values = value if isinstance(value, list) else [value]
        item.values = [prp.Scalar(prp.TAG_String, v) for v in values]
    else:
        old = item.values[0]
        values = value if isinstance(value, list) else [value]
        tag = old.items[0].tag if isinstance(old, prp.Array) and old.items else prp.TAG_Int32
        item.values = [prp.Array([prp.Scalar(tag, float(v) if tag == prp.TAG_Float32 else int(v)) for v in values])]


def yaw_matrix(degrees):
    """IOI's M33 for a turn about +Y; 0 degrees is IDENTITY (0,0,1, 0,1,0, 1,0,0), with
    which 47 faces -Z (checked in the port: obm.world.player() reports fz = -1)."""
    a = math.radians(degrees)
    c, s = math.cos(a), math.sin(a)
    return [-s, 0.0, c, 0.0, 1.0, 0.0, c, 0.0, s]


# --------------------------------------------------------------------------- our rooms

@dataclass
class Rect:
    """An axis-aligned rectangle in world (x, z)."""
    x0: float
    x1: float
    z0: float
    z1: float


def room_bounds(room):
    """A room's contents in room-local space (lo, hi): the box, or `bounds` when its geometry
    reaches further (modelled levels)."""
    if "bounds" in room:
        return tuple(room["bounds"][0]), tuple(room["bounds"][1])
    w, d, h = room["size"]
    return (-w / 2, 0.0, -d / 2), (w / 2, h, d / 2)


def room_rect(room):
    cx, _, cz = room["centre"]
    w, d, _ = room["size"]
    return Rect(cx - w / 2, cx + w / 2, cz - d / 2, cz + d / 2)


EPS = 0.01

# A room's four walls, in room-local space: name, the wall's origin corner, its along-axis
# direction (unit), the wall length key and the inward normal. The along coordinate `u`
# runs from the origin corner; the mesh uses this parametrisation and so do doorways.
WALLS = {
    "-z": lambda x0, x1, z0, z1: ((x0, z0), (1.0, 0.0), x1 - x0, (0.0, 0.0, 1.0)),
    "+z": lambda x0, x1, z0, z1: ((x1, z1), (-1.0, 0.0), x1 - x0, (0.0, 0.0, -1.0)),
    "-x": lambda x0, x1, z0, z1: ((x0, z1), (0.0, -1.0), z1 - z0, (1.0, 0.0, 0.0)),
    "+x": lambda x0, x1, z0, z1: ((x1, z0), (0.0, 1.0), z1 - z0, (-1.0, 0.0, 0.0)),
}


def shared_wall(a, b):
    """(side of a, side of b, axis, plane, overlap lo, hi) of two rooms that touch, or None.
    axis 'x' means the shared wall is a plane x = plane; lo..hi is the z overlap."""
    ra, rb = room_rect(a), room_rect(b)
    if abs(ra.x1 - rb.x0) < EPS or abs(ra.x0 - rb.x1) < EPS:
        lo, hi = max(ra.z0, rb.z0), min(ra.z1, rb.z1)
        if hi - lo > EPS:
            if abs(ra.x1 - rb.x0) < EPS:
                return "+x", "-x", "x", ra.x1, lo, hi
            return "-x", "+x", "x", ra.x0, lo, hi
    if abs(ra.z1 - rb.z0) < EPS or abs(ra.z0 - rb.z1) < EPS:
        lo, hi = max(ra.x0, rb.x0), min(ra.x1, rb.x1)
        if hi - lo > EPS:
            if abs(ra.z1 - rb.z0) < EPS:
                return "+z", "-z", "z", ra.z1, lo, hi
            return "-z", "+z", "z", ra.z0, lo, hi
    return None


@dataclass
class Doorway:
    rooms: tuple            # (room a, room b) spec dicts
    axis: str               # 'x': the wall is x = plane, the door spans z; 'z': wall z = plane, spans x
    plane: float
    lo: float               # world along-wall range of the opening
    hi: float
    floor: float
    height: float
    sides: tuple            # wall side of each room


def plan_doorways(spec_rooms, spec_doors):
    by_name = {r["name"]: r for r in spec_rooms}
    out = []
    for d in spec_doors:
        a, b = by_name[d["rooms"][0]], by_name[d["rooms"][1]]
        shared = shared_wall(a, b)
        if shared is None:
            raise ValueError(f"rooms {a['name']} and {b['name']} do not share a wall")
        side_a, side_b, axis, plane, lo, hi = shared
        if abs(a["centre"][1] - b["centre"][1]) > EPS:
            raise ValueError("a doorway needs both rooms on one floor height")
        centre = d.get("centre", (lo + hi) / 2)
        half = d["width"] / 2
        if centre - half < lo + EPS or centre + half > hi - EPS:
            raise ValueError(f"doorway {a['name']}-{b['name']} does not fit the shared wall {lo}..{hi}")
        height = d.get("height", 260.0)
        if height > min(a["size"][2], b["size"][2]):
            raise ValueError("a doorway is higher than its rooms")
        out.append(Doorway((a, b), axis, plane, centre - half, centre + half, a["centre"][1], height,
                           (side_a, side_b)))
    return out


def wall_openings(room, doorways):
    """{side: [(u0, u1, height)]}: the openings in each wall of `room`, in the wall's
    along coordinate (see WALLS)."""
    cx, cy, cz = room["centre"]
    w, d, _ = room["size"]
    x0, x1, z0, z1 = -w / 2, w / 2, -d / 2, d / 2
    out = {}
    for door in doorways:
        for k, r in enumerate(door.rooms):
            if r is not room:
                continue
            side = door.sides[k]
            (ox, oz), (ux, uz), _, _ = WALLS[side](x0, x1, z0, z1)
            if door.axis == "x":
                a, b = door.lo - cz, door.hi - cz
                u = sorted(((a - oz) * uz, (b - oz) * uz))
            else:
                a, b = door.lo - cx, door.hi - cx
                u = sorted(((a - ox) * ux, (b - ox) * ux))
            out.setdefault(side, []).append((u[0], u[1], door.height))
    return out


def room_mesh(room, openings=None):
    """Floor and four inward-facing walls of an axis-aligned room, in room-local space, with
    the doorway openings cut out of the walls. Returns positions, uvs, triangles, normals."""
    w, d, h = room["size"]
    tile = room.get("tile", 100.0)
    x0, x1, z0, z1, y0, y1 = -w / 2, w / 2, -d / 2, d / 2, 0.0, h
    positions, uvs, normals, triangles = [], [], [], []
    openings = openings or {}
    cell = max(w, d) / room.get("cells", 6)

    def quad(corners, uv, normal):
        base = len(positions)
        for p, t in zip(corners, uv):
            positions.append(p)
            uvs.append(t)
            normals.append(normal)
        triangles.append((base, base + 1, base + 2))
        triangles.append((base + 2, base + 1, base + 3))

    def grid(origin, du, dv, ua, ub, va, vb, normal):
        # Split each face into cells of about two metres so that no chunk spans far and
        # per-vertex fog/lighting have vertices to work with. u, v are the lengths along
        # du, dv (unit vectors); the UVs tile at `tile` units.
        nu = max(1, int(round((ub - ua) / cell)))
        nv = max(1, int(round((vb - va) / cell)))
        for i in range(nu):
            for j in range(nv):
                c, t = [], []
                for a, b in ((i, j), (i + 1, j), (i, j + 1), (i + 1, j + 1)):
                    u = ua + (ub - ua) * a / nu
                    v = va + (vb - va) * b / nv
                    c.append(tuple(origin[k] + du[k] * u + dv[k] * v for k in range(3)))
                    t.append((u / tile, v / tile))
                quad(c, t, normal)

    grid((x0, y0, z0), (1, 0, 0), (0, 0, 1), 0.0, w, 0.0, d, (0, 1, 0))
    for side in ("-z", "+z", "-x", "+x"):
        (ox, oz), (ux, uz), length, normal = WALLS[side](x0, x1, z0, z1)
        origin = (ox, y0, oz)
        du = (ux, 0.0, uz)
        cuts = sorted(openings.get(side, []))
        u = 0.0
        for a, b, door_h in cuts:
            if a > u + EPS:
                grid(origin, du, (0, 1, 0), u, a, 0.0, h, normal)
            if door_h < h - EPS:
                grid(origin, du, (0, 1, 0), a, b, door_h, h, normal)    # lintel above the door
            u = b
        if length > u + EPS:
            grid(origin, du, (0, 1, 0), u, length, 0.0, h, normal)
    return positions, uvs, triangles, normals


def exit_corners(door, room):
    """The ZExit corners p1..p4 of a doorway for one of its rooms, in world space: top edge
    first, as on the disc, ordered so that the normal (p2 - p1) x (p3 - p1) points into the
    room (ZOldViewBase::InitializeExit passes a portal only to a camera on that side)."""
    y0, y1 = door.floor, door.floor + door.height
    if door.axis == "x":
        a, b = (door.plane, y1, door.lo), (door.plane, y1, door.hi)
        c, dd = (door.plane, y0, door.hi), (door.plane, y0, door.lo)
    else:
        a, b = (door.lo, y1, door.plane), (door.hi, y1, door.plane)
        c, dd = (door.hi, y0, door.plane), (door.lo, y0, door.plane)
    pts = [a, b, c, dd]
    e1 = [pts[1][i] - pts[0][i] for i in range(3)]
    e2 = [pts[2][i] - pts[0][i] for i in range(3)]
    n = (e1[1] * e2[2] - e1[2] * e2[1], e1[2] * e2[0] - e1[0] * e2[2], e1[0] * e2[1] - e1[1] * e2[0])
    inward = [room["centre"][i] - pts[0][i] for i in range(3)]
    if sum(n[i] * inward[i] for i in range(3)) < 0:
        pts = [b, a, dd, c]
    return pts


GEOMCLASS_ENVIRONMENT = 0x80000d
PRIMTYPE_LIGHT = 12
LIGHTTYPE_ENVIRONMENT = 3


def light_record(light):
    """An SPrimLightEnvironment (zprimcontrolbase.h): the SPrims head with lType 12, then
    lLightType, lLightControl, lDiffuseColor, fMultiplier, lProjectorMap,
    lStaticShadowColor, lDiffuseColorBack and bIsDirectional. Colours are R, G, B, A bytes."""
    data = struct.pack("<BBHII", 0, 0, PRIMTYPE_LIGHT, 0, 0)
    data += struct.pack("<BBH", LIGHTTYPE_ENVIRONMENT, 0, 0)
    data += bytes(light["colour"]) + struct.pack("<fII", light.get("multiplier", 1.0), 0, 0)
    data += bytes(light.get("back_colour", light["colour"])) + struct.pack("<I", 1 if light.get("directional") else 0)
    return data + bytes(64 - len(data))


def light_matrix(yaw, pitch):
    """A rotation by yaw about +Y then pitch about +X, in IOI's row order (IDENTITY is the
    unrotated matrix)."""
    cy, sy = math.cos(math.radians(yaw)), math.sin(math.radians(yaw))
    cp, sp = math.cos(math.radians(pitch)), math.sin(math.radians(pitch))
    ry = [[cy, 0, sy], [0, 1, 0], [-sy, 0, cy]]
    rx = [[1, 0, 0], [0, cp, -sp], [0, sp, cp]]
    m = [[sum(ry[i][k] * rx[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
    base = [[0, 0, 1], [0, 1, 0], [1, 0, 0]]
    r = [[sum(m[i][k] * base[k][j] for k in range(3)) for j in range(3)] for i in range(3)]
    return [r[i][j] for i in range(3) for j in range(3)]


def tile_texture(spec):
    """Our texture: square tiles with grout lines and a darker corner mark, generated here."""
    size = spec.get("size", 128)
    a = spec.get("colour", [196, 170, 120])
    b = spec.get("colour2", [150, 120, 80])
    grout = spec.get("grout", [60, 50, 40])
    tiles = spec.get("tiles", 2)
    px = bytearray()
    step = size // tiles
    for y in range(size):
        for x in range(size):
            tx, ty = x // step, y // step
            lx, ly = x % step, y % step
            if lx < 2 or ly < 2:
                c = grout
            else:
                c = a if (tx + ty) % 2 == 0 else b
                shade = 1.0 - 0.15 * ((lx + ly) / (2 * step))
                c = [int(v * shade) for v in c]
                if lx < step // 6 and ly < step // 6:
                    c = [int(v * 0.6) for v in c]
            px += bytes((c[0], c[1], c[2], 255))
    return bytes(px), size, size


def strips_of_prim(buf, handle):
    """Collision input of a prim chain: [(sub-prim, chunks)] with each chunk a list of
    strips of quantised local positions, exactly as the engine decodes them."""
    dump = prm.as_dump(buf)
    cache = {}
    chain = []
    h = handle
    while h:
        if not prm.record(buf, h)["lColiBits"]:
            h = prm.record(buf, h)["lNextPrim"]        # a sub-prim that only draws (lColiBits 0)
            continue
        chunks = []
        for vertices, lengths in octree._chunk_vertices(dump, h, cache):
            strips, at = [], 0
            for n in lengths:
                strips.append(vertices[at:at + n])
                at += n
            chunks.append(strips)
        chain.append((h, chunks))
        h = prm.record(buf, h)["lNextPrim"]
    return chain


# --------------------------------------------------------------------------- GMS layout

def layout_gms(g, root):
    """Rewrite the GMS tree, group counters and type counts from the node tree."""
    entries = []
    for depth, node in root.walk():
        if node.compiled is not None:
            entries.append((depth, node))
    geoms = []
    current = 1
    for depth, node in entries:
        c = node.compiled
        c.parents_closed = current - depth
        c.opens_group = bool(node.children)
        if c.opens_group and not (c.geom_type & GROUP_CLASS_BIT):
            raise ValueError(f"{node.name} has children but is not a group class")
        current = depth + 1 if c.opens_group else depth
        c.light_list = None
        geoms.append(c)
    g.geoms = geoms
    rows = []

    def row_of(node):
        r = [0] * gms.GEOM_TYPE_LISTS
        for child in node.children:
            r[list_slot(child.compiled)] += 1
        return r

    rows.append(row_of(root))
    for _, node in entries:
        if node.compiled.geom_type & GROUP_CLASS_BIT:
            rows.append(row_of(node))
    g.group_counters = rows
    counts = {t: c for t, c, _ in gms.compute_type_counts(geoms)}
    old = {t: (c, n) for t, c, n in g.geom_type_counts}
    merged = []
    for t in sorted(set(counts) | set(old)):
        # Keep the base scene's counts where they are larger: they include the resource
        # geoms (ITEM, ZCOB) created later, and they keep CountNrGeoms' _main
        # subtraction from wrapping.
        merged.append((t, max(counts.get(t, 0), old.get(t, (0, 0))[0]), 0))
    g.geom_type_counts = merged
    g.highest_geom_nr = max(c.geom_nr for c in geoms) + 1
    if g.light_table is not None:
        g.light_table.lists = []
    g.room_environments = []
    return entries


# --------------------------------------------------------------------------- navigation

PF4_FILL16 = 0xCDCD     # the packer's heap fill in unused ZIndex fields (ZGraph::m_iEntrances, ZComponent padding)


def nav_rects(spec_rooms, doorways):
    """The walkable rectangles: each room's floor inset by its nav_margin, and one bridge
    per doorway that spans the wall between the two insets."""
    rects = []
    for room in spec_rooms:
        r = room_rect(room)
        m = room.get("nav_margin", 40.0)
        rects.append(Rect(r.x0 + m, r.x1 - m, r.z0 + m, r.z1 - m))
    for door in doorways:
        ma = door.rooms[0].get("nav_margin", 40.0)
        mb = door.rooms[1].get("nav_margin", 40.0)
        m = max(ma, mb)
        if door.axis == "x":
            rects.append(Rect(door.plane - m, door.plane + m, door.lo + m, door.hi - m))
        else:
            rects.append(Rect(door.lo + m, door.hi - m, door.plane - m, door.plane + m))
    return rects


def _shared_segments(a, b):
    """Shared boundary segments between two rectangles: [(edge of a, edge of b, p, q)] with p, q
    the world (x, z) end points in increasing coordinate order."""
    out = []
    for ea, eb, fixed_a, fixed_b in (("+x", "-x", a.x1, b.x0), ("-x", "+x", a.x0, b.x1)):
        if abs(fixed_a - fixed_b) < EPS:
            lo, hi = max(a.z0, b.z0), min(a.z1, b.z1)
            if hi - lo > EPS:
                out.append((ea, eb, (fixed_a, lo), (fixed_a, hi)))
    for ea, eb, fixed_a, fixed_b in (("+z", "-z", a.z1, b.z0), ("-z", "+z", a.z0, b.z1)):
        if abs(fixed_a - fixed_b) < EPS:
            lo, hi = max(a.x0, b.x0), min(a.x1, b.x1)
            if hi - lo > EPS:
                out.append((ea, eb, (lo, fixed_a), (hi, fixed_a)))
    return out


def level_pathfinder(rects, y):
    """Navigation for flat axis-aligned rectangles on one floor height: one graph whose
    components are the rectangles, joined where they share an edge.

    PF4RunTime::ZGraph::GetComponent walks the split tree (a node's side is
    eqn[0] * x + eqn[1] * z >= eqn[2]; a negative side is the leaf -2 - component, so -1 is
    "outside"); ComponentHeight walks the component's height tree to a plane equation
    (~side). Corners list each outline clockwise in (x, z), as the disc's components do
    (MapInside's inside test), and a corner's m_iComponent names the component across the
    edge that starts at it (-1 for a wall). Each shared edge has one node at its middle and
    one sub-node per side (m_Divider is the source component's corner that starts the edge,
    m_Component the component across it), which is what FindComponentPathAStar walks within a
    graph; the gate it passes to StraightenGates is that edge. One graph needs no exit nodes,
    links or exit distances."""
    arrays = {name: [] for name, _, _ in gms.PF4_ARRAYS}
    # Split tree: a chain of four tests per rectangle; the first failed test moves on to the
    # next rectangle's chain, the last passed test is that rectangle's leaf.
    for i, r in enumerate(rects):
        base = 4 * i
        fail = 4 * (i + 1) if i + 1 < len(rects) else -1
        tests = [(1.0, 0.0, r.x0), (-1.0, 0.0, -r.x1), (0.0, 1.0, r.z0), (0.0, -1.0, -r.z1)]
        for k, (a, b, c) in enumerate(tests):
            passed = base + k + 1 if k < 3 else -2 - i
            arrays["split_trees"].append((fail, passed, a, b, c))
    arrays["height_trees"] = [(-1, -1, 0.0, 0.0, 0.0)]          # both sides: plane equation ~(-1) = 0
    arrays["plane_equations"] = [(0.0, 0.0, y)]                  # height = A x + B z + C
    # Shared edges and their nodes.
    shared = {}                   # (i, edge) -> [(lo, hi, j, node)]
    nodes = []
    for i in range(len(rects)):
        for j in range(i + 1, len(rects)):
            for ea, eb, p, q in _shared_segments(rects[i], rects[j]):
                node = len(nodes)
                nodes.append(((p[0] + q[0]) / 2, (p[1] + q[1]) / 2, i))
                axis = 1 if ea in ("+x", "-x") else 0
                shared.setdefault((i, ea), []).append((p[axis], q[axis], j, node))
                shared.setdefault((j, eb), []).append((p[axis], q[axis], i, node))
    for x, z, comp in nodes:
        arrays["nodes"].append((x, z, y, 0, 0, comp, 0))
    s = math.sqrt(0.5)
    for i, r in enumerate(rects):
        # Clockwise in (x, z): (x0, z0) -> (x0, z1) -> (x1, z1) -> (x1, z0).
        edges = [("-x", (r.x0, r.z0), (r.x0, r.z1), (1.0, 0.0)), ("+z", (r.x0, r.z1), (r.x1, r.z1), (0.0, -1.0)),
                 ("+x", (r.x1, r.z1), (r.x1, r.z0), (-1.0, 0.0)), ("-z", (r.x1, r.z0), (r.x0, r.z0), (0.0, 1.0))]
        corner_normals = {(r.x0, r.z0): (s, s), (r.x0, r.z1): (s, -s), (r.x1, r.z1): (-s, -s), (r.x1, r.z0): (-s, s)}
        first_corner = len(arrays["corners"])
        first_sub = len(arrays["sub_nodes"])
        corners = []                                   # (x, z, neighbour, node, normal)
        for name, p, q, inward in edges:
            axis = 1 if name in ("+x", "-x") else 0
            forward = q[axis] > p[axis]
            segs = sorted(shared.get((i, name), []), key=lambda t: t[0], reverse=not forward)
            at = p
            for lo, hi, j, node in segs:
                start, end = (lo, hi) if forward else (hi, lo)
                sp = (start, p[1]) if axis == 0 else (p[0], start)
                ep = (end, p[1]) if axis == 0 else (p[0], end)
                if abs(sp[axis] - at[axis]) > EPS:
                    corners.append((at[0], at[1], -1, None, corner_normals.get(at, inward)))
                corners.append((sp[0], sp[1], j, node, corner_normals.get(sp, inward)))
                at = ep
            if abs(q[axis] - at[axis]) > EPS or not segs:
                corners.append((at[0], at[1], -1, None, corner_normals.get(at, inward)))
        for k, (x, z, nb, node, (nx, nz)) in enumerate(corners):
            vertex = len(arrays["vertices"])
            arrays["vertices"].append((x, z, y, nx, nz))
            arrays["corners"].append((nb, vertex))
            if node is not None:
                arrays["sub_nodes"].append((node, k, i, nb))
        arrays["components"].append((len(corners), len(arrays["sub_nodes"]) - first_sub, 0, 0, 0, 0,
                                     first_corner, first_sub, -1, 0, PF4_FILL16))
    lo_x = min(r.x0 for r in rects)
    hi_x = max(r.x1 for r in rects)
    lo_z = min(r.z0 for r in rects)
    hi_z = max(r.z1 for r in rects)
    arrays["graphs"] = [(len(nodes), len(arrays["vertices"]), len(rects), 0, PF4_FILL16 - 0x10000, 0, 0, 0, 0, 0,
                         0, 1, lo_x, y - 100.0, lo_z, hi_x, y + 100.0, hi_z)]
    return gms.Pathfinder(arrays, 0)


def nav_component(rects, x, z):
    """The component GetComponent returns for a point (first rectangle that holds it)."""
    for i, r in enumerate(rects):
        if r.x0 <= x <= r.x1 and r.z0 <= z <= r.z1:
            return i
    return -1


# --------------------------------------------------------------------------- the build

def read_base(iso, spec):
    base = spec["base"]
    with open(iso, "rb") as disc:
        archive = disc_reader.read_file(disc, base["archive"])
        extras = {}
        for name in base.get("loose", []):
            extras[name] = disc_reader.read_file(disc, base["loose_dir"] + "/" + name)
    members = {}
    with zipfile.ZipFile(io.BytesIO(archive)) as z:
        for info in z.infolist():
            members[info.filename.replace("\\", "/")] = z.read(info)
    return members, extras


def find_member(members, stem, ext):
    want = (stem + "." + ext).lower()
    for name in members:
        if name.lower() == want:
            return name
    raise KeyError(want)


def normalise_spec(spec):
    """Milestone 2's specs have one "room"; the builder works on "rooms" and "doorways"."""
    spec = dict(spec)
    if "rooms" not in spec:
        spec["rooms"] = [dict(spec["room"])]
    spec.setdefault("doorways", [])
    for room in spec["rooms"]:
        room.setdefault("name", "NewRoom")
        room.setdefault("mesh_name", "RoomShell")
    return spec


class Builder:
    """The scene being built: the base scene's tree, members and the new geometries."""

    def __init__(self, spec, iso, log):
        self.spec = normalise_spec(spec)
        self.room_object_bounds = {}
        self.log = log
        self.iso = iso
        self.members, self.loose = read_base(iso, self.spec)
        base_stem = self.spec["base"]["scene"]
        self.raw = {ext: self.members[find_member(self.members, base_stem, ext)] for ext in
                    ("GMS", "BUF", "PRP", "PRM", "TEX", "OCT", "RMC", "RMI", "SGP", "SUP", "ZGF", "SGD", "ANM", "SND",
                     "LOC")
                    if any(n.lower() == (base_stem + "." + ext).lower() for n in self.members)}
        self.g = gms.parse(self.raw["GMS"])
        self.buf = bytearray(self.raw["BUF"])
        self.p = prp.parse(self.raw["PRP"], prp.scene_geoms(self.raw["GMS"], self.raw["BUF"]))
        self.root = build_tree(self.g, self.p, self.raw["BUF"])
        self.old_refs = simulate_refs(self.g)
        self.old_ref_of = {id(c): r for c, r in zip(self.g.geoms, self.old_refs)}
        old_containers = static_containers(self.root)
        self.old_oct = octree.parse(self.raw["OCT"])
        if len(self.old_oct.groups) != len(old_containers):
            raise ValueError(f"{len(self.old_oct.groups)} OCT blocks for {len(old_containers)} static containers")
        self.old_block_of = {id(n): blk for n, blk in zip(old_containers, self.old_oct.groups)}
        self.old_rmc, self.old_rmi = rooms.parse(self.raw["RMC"]), rooms.parse(self.raw["RMI"])
        self.prims = prm.parse(self.raw["PRM"])
        self.textures = tex.parse(self.raw["TEX"])
        self.next_nr = self.g.highest_geom_nr
        self.named = {}          # "@name" -> geometry path of objects the spec creates
        self.room_nodes = []     # (spec room, room node, mesh node, light nodes, mesh handle)
        self.clones = set()      # id() of compiled records made by cloning

    # ------------------------------------------------------------------ new geometries

    def new_compiled(self, name, geom_type, control, prim=0, draw_list=0):
        name_offset = len(self.buf)
        self.buf.extend(name.encode("latin-1") + b"\0")
        while len(self.buf) % 16:
            self.buf.append(0)
        self.g.positions.append((0.0, 0.0, 0.0))
        self.g.matrices.append(tuple(IDENTITY))
        c = gms.CompiledGeom(name_offset=name_offset, matrix=len(self.g.matrices) - 1,
                             position=len(self.g.positions) - 1, prim=prim, coli_id=0, geom_type=geom_type,
                             events=0, geom_and_group_con=control, ex_data=0, data_block=0, world_file_id=0,
                             scripts=0, geom_nr=self.next_nr, light_con=0, assumed_draw_list=draw_list,
                             dummy=b"\0\0", opens_group=False, parents_closed=0)
        self.next_nr += 1
        return c

    def new_node(self, name, class_name, values, geom_type, control, prim=0, draw_list=0):
        obj = prp.new_object(class_name, values)
        return Node(prp.Geom(obj), self.new_compiled(name, geom_type, control, prim, draw_list), name)

    def clone(self, node, name=None, children=None):
        """A copy of a subtree with new geometry numbers; the top node may be renamed and its
        children limited to `children` (names)."""
        def copy_node(n, new_name, top):
            c = copy.copy(n.compiled)
            c.geom_nr = self.next_nr
            self.next_nr += 1
            if new_name != n.name:
                c.name_offset = len(self.buf)
                self.buf.extend(new_name.encode("latin-1") + b"\0")
                while len(self.buf) % 16:
                    self.buf.append(0)
            geom = prp.Geom(copy.deepcopy(n.geom.object), copy.deepcopy(n.geom.controllers))
            out = Node(geom, c, new_name)
            self.clones.add(id(c))
            kids = n.children
            if top and children is not None:
                kids = [k for k in kids if k.name in children]
            out.children = [copy_node(k, k.name, False) for k in kids]
            return out
        return copy_node(node, name or node.name, True)

    # ------------------------------------------------------------------ steps

    def remove_world(self):
        spec = self.spec
        index = path_index(self.root)
        # Templates for actors and objects are copied before their originals go.
        self.templates = {}
        for item in spec.get("actors", []) + spec.get("objects", []):
            path = item["template"]
            node = index.get(path.lower())
            if node is None:
                raise ValueError(f"template {path} is not in the base scene")
            self.templates[path.lower()] = node
        self.removed = prune(self.root, spec["remove"], self.log, spec.get("keep", []))
        drop_controllers(self.root, spec.get("drop_controllers", []), self.log)

    def move_hero(self):
        start = self.spec["start"]
        paths = node_paths(self.root)
        wanted = [x.lower() for x in start["groups"]]
        found = 0
        for _, node in self.root.walk():
            if paths[id(node)].lower() in wanted:
                set_prop(node.geom.object, "Position", list(start["position"]))
                set_prop(node.geom.object, "Matrix", yaw_matrix(start.get("yaw", 0.0)))
                found += 1
        if found != len(wanted):
            raise ValueError(f"start: found {found} of {len(wanted)} groups")

    def add_rooms(self):
        spec = self.spec
        self.doorways = plan_doorways(spec["rooms"], spec["doorways"])
        textures = {}
        for room in spec["rooms"]:
            mesh_handle = self.room_shell(room, textures)
            room_name = room["name"]
            room_node = self.new_node(room_name, "ZROOM", {
                "BoundingBox": "BOUNDING_Static", "Matrix": IDENTITY, "Position": list(room["centre"]),
                "m_fPFResMultiplier": 1.0, "LightShinesIn": True, "LightShinesOut": True, "StaticContainer": True,
                "m_eNoiseLevel": "eNormal", "m_eLocationState": room.get("location", "eUNDEFINED")},
                GEOMCLASS_ROOM, 0x7200000)
            mesh_name = room.get("mesh_name", "RoomShell")
            mesh_node = self.new_node(mesh_name, "ZSTDOBJ", {
                "BoundingBox": "BOUNDING_Static", "Matrix": IDENTITY, "Position": [0.0, 0.0, 0.0],
                "Prim": mesh_handle}, GEOMCLASS_STDOBJ, room.get("geom_control", 0x20082), mesh_handle)
            room_node.children.append(mesh_node)
            # Lighting: the room's environment (ambient) light, and the "_env_character" light
            # that ZENVIRONMENT::ClassInit finds beside it and that lights characters in the
            # room (ZOldDrawBase::CalcBoneEnvironment).
            light_nodes = []
            for light in room.get("lights", []):
                handle = self.prims.add_block(light_record(light))
                values = {"BoundingBox": "BOUNDING_Static",
                          "Matrix": light_matrix(light.get("yaw", 0.0), light.get("pitch", 0.0)),
                          "Position": list(light.get("position", [0.0, 300.0, 0.0])), "Prim": handle,
                          "AmbientEnable": light.get("ambient", True), "CharacterLight": light.get("character", False),
                          "CharacterShadow": light.get("character", False), "FogEnable": True}
                node = self.new_node(light["name"], "ZENVIRONMENT", values, GEOMCLASS_ENVIRONMENT, 0x80, handle)
                room_node.children.append(node)
                light_nodes.append(node)
                if light.get("room_environment"):
                    set_prop(room_node.geom.object, "EnvironmentLight", "\\".join((ROOT_NAME, room_name, light["name"])))
            self.root.children.insert(len(self.room_nodes), room_node)
            self.room_nodes.append((room, room_node, mesh_node, light_nodes, mesh_handle))
            self.named["@" + room_name] = "\\".join((ROOT_NAME, room_name))
        self.log.append(f"rooms: {len(self.room_nodes)}, doorways: {len(self.doorways)}")

    def room_shell(self, room, textures):
        """The room's mesh (a prim chain in room-local space); returns its root handle. A
        subclass (gltf_level.GltfBuilder) supplies modelled geometry instead of the box."""
        tspec = room.get("texture", self.spec.get("texture", {}))
        key = tspec.get("name", "newroom_tiles")
        if key not in textures:
            rgba, tw, th = tile_texture(tspec)
            textures[key] = tex.add_texture(self.textures, rgba, tw, th, key, fmt="rgba32",
                                            material=tspec.get("material", 1))
        positions, uvs, triangles, normals = room_mesh(room, wall_openings(room, self.doorways))
        colours = [tuple(room.get("vertex_colour", [0x80, 0x80, 0x80, 0x80]))] * len(positions)
        return prm.add_mesh(self.prims, positions, uvs, triangles, normals=None, colors=colours,
                            texture_id=textures[key], coli_bits=room.get("coli_bits", 0x2))

    def add_level_objects(self):
        """The level group: actors cloned from the base scene's characters, their waypoints
        and routes, and objects cloned from base templates (the mission exit)."""
        spec = self.spec
        if not spec.get("actors") and not spec.get("objects"):
            return
        group_name = spec.get("level_group", "Level")
        group = self.new_node(group_name, "ZGROUP", {"Matrix": IDENTITY, "Position": [0.0, 0.0, 0.0],
                                                     "m_fPFResMultiplier": 1.0, "LightShinesIn": True,
                                                     "LightShinesOut": True}, GEOMCLASS_GROUP, 0x3000000)
        self.root.children.insert(len(self.room_nodes), group)
        gpath = "\\".join((ROOT_NAME, group_name))
        self.level_group = group
        object_nodes = {}
        for item in spec.get("objects", []):
            node = self.clone(self.templates[item["template"].lower()], item["name"], item.get("children"))
            if "position" in item:
                set_prop(node.geom.object, "Position", list(item["position"]))
            if "yaw" in item:
                set_prop(node.geom.object, "Matrix", yaw_matrix(item["yaw"]))
            for name, value in item.get("properties", {}).items():
                set_prop(node.geom.object, name, self.resolve(value))
            object_nodes[item["name"]] = node
            if "room" in item:
                parent_path = self.attach_room_object(node, item)
            else:
                group.children.append(node)
                parent_path = gpath
            self.named["@" + item["name"]] = parent_path + "\\" + item["name"]
        for actor in spec.get("actors", []):
            self.add_actor(group, gpath, actor)
        # Object properties and controllers may name actors and lists made after them.
        for item in spec.get("objects", []):
            node = object_nodes[item["name"]]
            for ctrl_name, values in item.get("controllers", {}).items():
                ctrl = next(c for c in node.geom.controllers if c.name == ctrl_name)
                for name, value in values.items():
                    set_prop(ctrl.object, name, self.resolve(value))
        self.log.append(f"actors: {len(spec.get('actors', []))}, objects: {len(spec.get('objects', []))}")

    def attach_room_object(self, node, item):
        room = next(((r, parent) for r, parent, _, _, _ in self.room_nodes if r["name"] == item["room"]), None)
        if room is None or "position" not in item or not node.compiled.prim:
            raise ValueError(f"{node.name} needs a room, a world position and a mesh to attach to the room")
        spec, parent = room
        position = [p - c for p, c in zip(item["position"], spec["centre"])]
        set_prop(node.geom.object, "Position", position)
        parent.children.append(node)
        chain = strips_of_prim(self.prims, node.compiled.prim)
        points = [v for _, chunks in chain for chunk in chunks for strip in chunk for v in strip]
        if not points:
            raise ValueError(f"{node.name} needs collision geometry for the room bounds")
        radius = max(math.hypot(p[0], p[2]) for p in points)
        lo = (position[0] - radius, position[1] + min(p[1] for p in points), position[2] - radius)
        hi = (position[0] + radius, position[1] + max(p[1] for p in points), position[2] + radius)
        self.room_object_bounds.setdefault(spec["name"], []).append((node, lo, hi))
        return ROOT_NAME + "\\" + spec["name"]

    def resolve(self, value):
        if isinstance(value, str) and value.startswith("@"):
            if value not in self.named:
                raise ValueError(f"unknown name {value}")
            return self.named[value]
        if isinstance(value, list):
            return [self.resolve(v) for v in value]
        return value

    def add_actor(self, group, gpath, actor):
        """One NPC: the template character's group with only its ZHM3Actor (Ground), placed
        and turned, with its script replaced or its imports set, and a waypoint route."""
        name = actor["name"]
        node = self.clone(self.templates[actor["template"].lower()], name, actor.get("children", ["Ground"]))
        set_prop(node.geom.object, "Position", list(actor["position"]))
        set_prop(node.geom.object, "Matrix", yaw_matrix(actor.get("yaw", 0.0)))
        ground = next(c for c in node.children if c.name == "Ground")
        set_prop(ground.geom.object, "Position", [0.0, 0.0, 0.0])
        set_prop(ground.geom.object, "Matrix", IDENTITY)
        actor_path = gpath + "\\" + name + "\\Ground"
        self.named["@" + name] = actor_path
        for prop_name, value in actor.get("properties", {}).items():
            set_prop(ground.geom.object, prop_name, self.resolve(value))
        route = actor.get("route")
        list_path = ""
        if route:
            from tools.port.scene import waypoints
            actions = route.get("actions", {})
            waypoints.validate(actions, len(route["points"]))
            points = []
            for k, pt in enumerate(route["points"]):
                wp_name = f"{name}_Wp_{k + 1:02d}"
                action = actions.get(str(k))
                yaw = pt[3] if len(pt) > 3 else 0.0
                values = dict(Matrix=yaw_matrix(action.get("yaw", yaw) if action else yaw), Position=list(pt[:3]))
                if action:
                    values.update(m_fProbability=1.0, m_rRelocBox="")
                    wp = self.new_node(wp_name, "ZUsePoint", values, GEOMCLASS_USEPOINT, 0x200000)
                    wp.geom.controllers.append(waypoints.controller(action))
                else:
                    wp = self.new_node(wp_name, "ZSTDOBJ", values, GEOMCLASS_STDOBJ, 0x200000)
                group.children.append(wp)
                points.append(gpath + "\\" + wp_name)
            list_name = f"{name}_Route"
            lst = self.new_node(list_name, "ZLIST", {"Matrix": IDENTITY, "Position": [0.0, 0.0, 0.0],
                                                     "GeomList": points}, GEOMCLASS_LIST, 0x200000)
            group.children.append(lst)
            list_path = gpath + "\\" + list_name
            self.named["@" + list_name] = list_path
        controllers = []
        for ctrl in ground.geom.controllers:
            if ctrl.name == "PathFollower":
                if not route:
                    continue
                set_prop(ctrl.object, "m_WayPointLists", [list_path])
                set_prop(ctrl.object, "m_eType", route.get("type", "LOOPING"))
                set_prop(ctrl.object, "m_bUseWalk", not route.get("run", False))
                set_prop(ctrl.object, "m_bUseClosestOnStart", route.get("closest_on_start", False))
            elif ctrl.name == "ScriptC":
                script = actor.get("script", {})
                if "name" in script:
                    ctrl = prp.Controller("ScriptC", prp.new_script(script["name"],
                                                                    self.resolve(script.get("imports", {}))))
                else:
                    for imp, value in script.get("imports", {}).items():
                        set_import(ctrl.object, imp, self.resolve(value))
            controllers.append(ctrl)
        if route and not any(c.name == "PathFollower" for c in controllers):
            follower = prp.new_object("ZPathFollower", {"m_WayPointLists": [list_path],
                                                         "m_eType": route.get("type", "LOOPING"),
                                                         "m_bUseWalk": not route.get("run", False),
                                                         "m_bPlayAnimsWhileWalking": True})
            controllers.insert(0, prp.Controller("PathFollower", follower))
        ground.geom.controllers = controllers
        group.children.append(node)

    def apply_mission(self):
        """Point the level control's script imports (and controller properties) at our
        objects."""
        mission = self.spec.get("mission")
        if not mission:
            return
        index = path_index(self.root)
        node = index.get(mission["level_control"].lower())
        if node is None:
            raise ValueError(f"level control {mission['level_control']} was removed")
        for ctrl in node.geom.controllers:
            if ctrl.name == "ScriptC":
                for imp, value in mission.get("script_imports", {}).items():
                    set_import(ctrl.object, imp, self.resolve(value))
            elif ctrl.name in mission.get("controllers", {}):
                for name, value in mission["controllers"][ctrl.name].items():
                    set_prop(ctrl.object, name, self.resolve(value))

    # ------------------------------------------------------------------ the members

    def build(self, out_dir):
        spec, log, g = self.spec, self.log, self.g
        self.remove_world()
        self.move_hero()
        self.add_rooms()
        self.add_level_objects()
        self.apply_mission()
        mission_logic.apply(self, out_dir)   # our level script, text and sounds (mission.py)
        prune_unreferenced_clone_groups(self.root, log)

        # References, defines, scripts.
        scrub_references(self.root, log)
        scrub_defines(self.p.defines, self.root, log)
        for d in self.p.defines:
            if d.name in spec.get("defines", {}):
                d.data = spec["defines"][d.name]

        # GMS layout and the run-time REFs it implies.
        layout_gms(g, self.root)
        g.pathfinder = self.make_navigation()
        self.check_routes()
        problems = gms.check(g)
        if problems:
            raise ValueError("GMS: " + "; ".join(problems))
        new_refs = simulate_refs(g)
        ref_of = {id(c): r for c, r in zip(g.geoms, new_refs)}

        def ref(node):
            return 1 if node.compiled is None else ref_of[id(node.compiled)]

        remap = {}
        for _, node in self.root.walk():
            if node.compiled is not None and id(node.compiled) in self.old_ref_of and id(node.compiled) not in self.clones:
                remap[self.old_ref_of[id(node.compiled)]] = ref(node)
        remap[1] = 1

        # Portals: each doorway is one ZExit in each of its rooms.
        room_by_name = {r["name"]: (r, n) for r, n, _, _, _ in self.room_nodes}
        exits = self.room_exits()                           # room -> [(world corners, neighbour name)]
        slot_of = {}
        for name, lst in exits.items():
            for k, (_, nb) in enumerate(lst):
                slot_of.setdefault((name, nb), []).append(k)
        for name, lst in exits.items():
            if not lst:
                continue
            room, node = room_by_name[name]
            data = b""
            used = {}
            for corners, nb in lst:
                k = used.get(nb, 0)
                used[nb] = k + 1
                back = slot_of[(nb, name)][k]
                local = [tuple(c[i] - room["centre"][i] for i in range(3)) for c in corners]
                data += struct.pack("<12fIHBB", *[v for c in local for v in c],
                                    room_by_name[nb][1].compiled.geom_nr, back, EXIT_CONNECTED, 0)
            while len(self.buf) % 16:
                self.buf.append(0)
            offset = len(self.buf)
            self.buf.extend(data)
            set_prop(node.geom.object, "ExitsOffset", offset)
            set_prop(node.geom.object, "m_lNrExits", len(lst))

        # OCT: one block per static container, kept containers' trees remapped.
        containers = static_containers(self.root)
        ours = {id(n): (room, mesh, lights, handle) for room, n, mesh, lights, handle in self.room_nodes}
        chains = []
        coli_of = {}
        for room, n, mesh, lights, handle in self.room_nodes:
            coli_of[handle] = len(chains)
            chains.append(strips_of_prim(self.prims, handle))
        groups = []
        for node in containers:
            if id(node) in ours:
                room, mesh, lights, handle = ours[id(node)]
                lo, hi = room_bounds(room)
                light_tree = octree.build_bound_tree([(ref(n), lo, hi) for n in lights]) if lights else None
                bounds = [(ref(mesh), lo, hi)]
                bounds.extend((ref(obj), low, high) for obj, low, high in self.room_object_bounds.get(room["name"], []))
                groups.append([octree.build_bound_tree(bounds), light_tree, None, None, None])
                continue
            old = self.old_block_of[id(node)]
            slots_out = []
            for slot, tree in enumerate(old):
                objects = []
                if tree is not None:
                    for o in tree.objects:
                        if o.id in remap:
                            objects.append(octree.TreeObject(remap[o.id], o.min, o.max))
                if node.compiled is None and slot == GT_TREEGROUPS:
                    for room, rnode, _, _, _ in self.room_nodes:
                        lo, hi = room_bounds(room)
                        c = room["centre"]
                        world_lo = tuple(c[i] + lo[i] for i in range(3))
                        world_hi = tuple(c[i] + hi[i] for i in range(3))
                        if tree is None:
                            raise ValueError("the base scene's root has no tree-group tree")
                        qlo, qhi = octree.quantise_bounds(tree.origin, tree.scale, world_lo, world_hi)
                        if min(qlo) <= 0 or max(qhi) >= 0xffff:
                            # The root's trees keep the base scene's frame (all five share it).
                            raise ValueError("a room lies outside the base scene's root tree frame; move it closer "
                                             f"to {tree.origin} (half extent {32768 / tree.scale:.0f})")
                        objects.append(octree.TreeObject(ref(rnode), qlo, qhi))
                if not objects:
                    slots_out.append(None)
                else:
                    slots_out.append(octree.build_nodes(tree.origin, tree.scale, objects))
            groups.append(slots_out)
        oct_file, coli_ids = octree.build_file(groups, chains)
        for handle, k in coli_of.items():
            fields = prm.record(self.prims, handle)
            fields["lColiId"] = coli_ids[k]
            prm.set_record(self.prims, handle, fields)
        # Kept prims keep their collision trees: copy them after ours, with the sub-strip runs.
        kept_nodes = [n for _, n in self.root.walk()]
        kept_roots = {n.compiled.prim for n in kept_nodes if n.compiled is not None and n.compiled.prim}
        kept_roots |= {prop_int(n.geom.object, "Prim") for n in kept_nodes}
        removed_nodes = [n for sub in self.removed for _, n in sub.walk()]
        removed_roots = {n.compiled.prim for n in removed_nodes if n.compiled.prim}
        removed_roots |= {prop_int(n.geom.object, "Prim") for n in removed_nodes}
        removed_roots -= kept_roots
        keep_coli_trees(self.old_oct, oct_file, self.prims, removed_roots, kept_roots, log, set(coli_of))
        blank_removed_prims(self.prims, removed_roots, kept_roots, log)
        scrub_static_buffer(self.buf, kept_nodes, removed_nodes, log)

        # Room trees: kept rooms' boxes (remapped) plus ours.
        room_files = {}
        for ext, old in (("RMC", self.old_rmc), ("RMI", self.old_rmi)):
            boxes = []
            for b in old.boxes:
                if b.room in remap and (b.bound == 0 or b.bound in remap):
                    boxes.append(rooms.RoomBox(b.axis_aligned, b.matrix, b.centre, b.position, b.size, remap[b.room],
                                               remap.get(b.bound, 0)))
            for room, rnode, _, _, _ in self.room_nodes:
                if room.get("map"):
                    continue        # a pause-map room (build_level.py) is never a place 47 can be in
                w, d, h = room["size"]
                c = room["centre"]
                boxes.append(rooms.RoomBox(1, tuple(IDENTITY), (c[0], c[1] + h / 2, c[2]), (0.0, 0.0, 0.0),
                                           (w / 2, h / 2, d / 2), ref(rnode), 0))
            room_files[ext] = rooms.write(rooms.build(boxes))

        # Sound graph: every kept room by name; ours with their exits.
        paths = node_paths(self.root)
        graph_rooms = []
        graph_index = {}
        for _, node in self.root.walk():
            if node.compiled is not None and "ZROOM" in lineage(class_of(node)):
                graph_index[node.name if any(node is n for _, n, _, _, _ in self.room_nodes) else id(node)] = \
                    len(graph_rooms)
                graph_rooms.append(sgp.RoomSpec(paths[id(node)][len(ROOT_NAME) + 1:]))
        for name, lst in exits.items():
            spec_room = graph_rooms[graph_index[name]]
            used = {}
            for corners, nb in lst:
                k = used.get(nb, 0)
                used[nb] = k + 1
                spec_room.exits.append(sgp.ExitSlot(corners, graph_index[nb], slot_of[(nb, name)][k]))
        sound_graph = sgp.write(sgp.build(graph_rooms))

        # Write the members.
        self.p.root = rebuild_prp(self.root)
        out = {
            "GMS": gms.write(g), "BUF": bytes(self.buf), "PRP": prp.write(self.p), "PRM": prm.write(self.prims),
            "TEX": tex.write(self.textures), "OCT": octree.write(oct_file), "RMC": room_files["RMC"],
            "RMI": room_files["RMI"], "SGP": sound_graph,
        }
        for ext in ("SUP", "ZGF", "SGD", "ANM", "SND", "LOC"):
            if ext in self.raw:
                out[ext] = self.raw[ext]
        log.append(f"geoms {len(g.geoms)}, rooms " +
                   ", ".join(f"{r['name']} REF {ref(n)}" for r, n, _, _, _ in self.room_nodes) +
                   f", OCT blocks {len(groups)}, nav components {len(self.rects)}")
        self.write_report(ref, out_dir)
        return write_mod(spec, out, self.members, self.loose, spec["base"]["scene"], spec["scene"]["path"],
                         out_dir, log)

    def room_exits(self):
        """{room name: [(world corners p1..p4, neighbour room name)]}: the portals."""
        exits = {r["name"]: [] for r in self.spec["rooms"]}
        for door in self.doorways:
            a, b = door.rooms
            exits[a["name"]].append((exit_corners(door, a), b["name"]))
            exits[b["name"]].append((exit_corners(door, b), a["name"]))
        return exits

    def make_navigation(self):
        """The .GMS pathfinder block: rectangles from the rooms and doorways."""
        floor = self.spec["rooms"][0]["centre"][1]
        self.rects = nav_rects(self.spec["rooms"], self.doorways)
        return level_pathfinder(self.rects, floor)

    def check_routes(self):
        """Every waypoint and actor start must lie on the navigation."""
        for actor in self.spec.get("actors", []):
            pts = [actor["position"]] + [p[:3] for p in actor.get("route", {}).get("points", [])]
            for pt in pts:
                if nav_component(self.rects, pt[0], pt[2]) < 0:
                    raise ValueError(f"actor {actor['name']}: {pt} is off the navigation")

    def write_report(self, ref, out_dir):
        """level.json beside mod.json: where the tool put every room, actor and waypoint, for
        probes and tests."""
        report = {"rooms": [], "actors": [], "named": self.named,
                  "nav": [[r.x0, r.x1, r.z0, r.z1] for r in self.rects],
                  "doorways": [{"rooms": [d.rooms[0]["name"], d.rooms[1]["name"]], "axis": d.axis,
                                "plane": d.plane, "range": [d.lo, d.hi]} for d in self.doorways]}
        for room, node, _, _, _ in self.room_nodes:
            report["rooms"].append({"name": room["name"], "ref": ref(node), "centre": room["centre"],
                                    "size": room["size"]})
        for actor in self.spec.get("actors", []):
            report["actors"].append({"name": actor["name"], "role": actor.get("role", ""),
                                     "path": self.named["@" + actor["name"]],
                                     "start": actor["position"],
                                     "route": [p[:3] for p in actor.get("route", {}).get("points", [])]})
        Path(out_dir).mkdir(parents=True, exist_ok=True)
        (Path(out_dir) / "level.json").write_text(json.dumps(report, indent=1) + "\n")


def build(spec, iso, out_dir, log):
    return Builder(spec, iso, log).build(out_dir)


def keep_coli_trees(old_oct, new_oct, prims, removed_roots, kept_roots, log, our_handles=()):
    """Copy the base scene's collision trees except those whose prims only removed geoms
    reach, then point every kept prim's lColiId at its record's new offset."""
    dump = prm.as_dump(prims)
    old_offsets = old_oct.coli_tree_offsets()
    owners = octree._prim_owners(dump, old_offsets)
    dead = prim_closure(prims, removed_roots) - prim_closure(prims, kept_roots)
    live = prim_closure(prims, kept_roots)
    keep = []
    unowned = 0
    for index, tree in enumerate(old_oct.coli_trees):
        own = owners.get(index, [])
        if own and all(h in dead for h in own):
            continue
        if not any(h in live for h in own):
            unowned += 1
        keep.append(index)
    # sub-strip runs per tree
    runs = {}
    for index, tree in enumerate(old_oct.coli_trees):
        ids = [o.id // octree.SUBSTRIP_SIZE for o in tree.tree.objects]
        runs[index] = (min(ids), max(ids) + 1) if ids else (0, 0)
    new_index_of = {}
    for index in keep:
        start, end = runs[index]
        base = len(new_oct.substrips)
        new_oct.substrips.extend(old_oct.substrips[start:end])
        t = old_oct.coli_trees[index]
        tree = t.tree
        for o in tree.objects:
            o.id = (o.id // octree.SUBSTRIP_SIZE - start + base) * octree.SUBSTRIP_SIZE
        new_index_of[index] = len(new_oct.coli_trees)
        new_oct.coli_trees.append(t)
    new_offsets = new_oct.coli_tree_offsets()
    old_to_new = {old_offsets[i] + 4: new_offsets[j] + 4 for i, j in new_index_of.items()}
    # Only real mesh records carry an lColiId. Many other blocks (bone tables, vertex and UV
    # streams, bone definitions) start with bytes that read as a strips header, and the word
    # at 0x30 of such a block is data: rewriting it broke the characters' skinning (bone
    # matrices and quaternions of the M01 base). prm_dump.classify finds the real records.
    real = set(prm_dump.classify(dump)[0])
    changed = cleared = 0
    for h in sorted(real):
        if h in our_handles:
            continue            # our room meshes already name our trees
        rec = prm.record(prims, h)
        if rec is None or "lColiId" not in rec:
            continue
        coli = rec["lColiId"]
        if not coli & 1:
            continue
        old = coli & ~1
        if old in old_to_new:
            rec["lColiId"] = old_to_new[old] | 1
            changed += 1
        else:
            rec["lColiId"] = 0
            cleared += 1
        prm.set_record(prims, h, rec)
    log.append(f"collision trees: kept {len(keep)} of {len(old_oct.coli_trees)} ({unowned} of them owned by "
               f"prims no geometry names), "
               f"{changed} prims repointed, {cleared} cleared")


PAYLOAD_FIELDS = ("lVertices", "lUVCds", "lColors", "lPrimChunks", "lTangents", "lBiNormals", "lKeys",
                  "lInsideCheckData", "lSplineVertices", "lSplineIndices", "lTempHeader")


def prim_closure(prims, roots):
    """Every record a set of root prims reaches through lNextPrim (and a bone variant's lPrim)."""
    seen, todo = set(), [h for h in roots if h]
    while todo:
        h = todo.pop()
        if h in seen or not 0 < h < len(prims.blocks):
            continue
        rec = prm.record(prims, h)
        if rec is None:
            continue
        seen.add(h)
        todo.append(rec["lNextPrim"])
        if rec["lType"] == 5:
            todo.append(rec["lPrim"])
    return seen


def blank_removed_prims(prims, removed_roots, kept_roots, log):
    """Zero the geometry of the base level's world prims: the vertex, UV, colour, chunk and
    strip-length blocks of every record only removed geometries reach. The handles stay, so
    no reference anywhere shifts; a record left without geometry draws nothing."""
    dead = prim_closure(prims, removed_roots) - prim_closure(prims, kept_roots)
    dump = prm.as_dump(prims)
    users = {}
    for h in range(1, len(prims.blocks)):
        rec = prm.record(prims, h)
        if rec is None:
            continue
        refs = [rec[f] & 0x7fffffff for f in PAYLOAD_FIELDS if f in rec and rec[f]]
        if rec.get("lPrimChunks") and rec.get("lNrChunks") and rec["lType"] in (0, 1, 3, 4, 6):
            try:
                refs += [c["m_lLengths"] for c in prm_dump_read_chunks(dump, rec)]
            except Exception:
                pass
        for b in refs:
            users.setdefault(b, set()).add(h)
    zeroed = 0
    for b, who in users.items():
        if 0 < b < len(prims.blocks) and who <= dead:
            prims.blocks[b].data = bytes(len(prims.blocks[b].data))
            zeroed += 1
    for h in dead:
        rec = prm.record(prims, h)
        if "lColiId" in rec and rec["lColiId"]:
            rec["lColiId"] = 0
            prm.set_record(prims, h, rec)
    log.append(f"PRM: {len(dead)} world prim records of the base level blanked, {zeroed} geometry blocks zeroed")


def prm_dump_read_chunks(dump, rec):
    import prm_dump
    return prm_dump.read_chunks(dump, rec)


ZEXIT_SIZE = 0x38   # ZROOM::ZExit in the static buffer: p1..p4, neighbour, index, control, type


def scrub_static_buffer(buf, kept_nodes, removed_nodes, log):
    """Zero what the static buffer held for removed geometries only: their names and their
    rooms' exit (portal) arrays."""
    keep = set()
    for node in kept_nodes:
        if node.compiled is not None:
            keep.add(node.compiled.name_offset)
    names = exits = 0
    done = set()
    for node in removed_nodes:
        c = node.compiled
        if c is None:
            continue
        if c.name_offset not in keep and c.name_offset not in done and c.name_offset:
            end = buf.index(0, c.name_offset)
            buf[c.name_offset:end] = bytes(end - c.name_offset)
            done.add(c.name_offset)
            names += 1
        if "ZROOM" in lineage(class_of(node)):
            offset = get_prop(node.geom.object, "ExitsOffset")
            count = get_prop(node.geom.object, "m_lNrExits")
            if offset is not None and count is not None and offset.value and count.value:
                buf[offset.value:offset.value + ZEXIT_SIZE * count.value] = bytes(ZEXIT_SIZE * count.value)
                exits += count.value
    log.append(f"BUF: zeroed {names} names and {exits} room exits of removed geometries")


def rebuild_prp(root):
    def make(node):
        node.geom.children = [make(c) for c in node.children]
        return node.geom
    return make(root)


def write_mod(spec, out, members, loose, base_stem, new_stem, out_dir, log):
    out_dir = Path(out_dir)
    mod = spec["mod"]
    files = out_dir / mod.get("files_dir", "raw")
    archive_path = files / spec["scene"]["archive"]
    archive_path.parent.mkdir(parents=True, exist_ok=True)

    def entry(name):
        # A fixed time stamp keeps the archive the same from run to run.
        info = zipfile.ZipInfo(name, date_time=(2006, 5, 26, 0, 0, 0))
        info.create_system = 3
        info.compress_type = zipfile.ZIP_DEFLATED
        return info

    with zipfile.ZipFile(archive_path, "w") as z:
        for ext, data in out.items():
            z.writestr(entry(f"{new_stem}.{ext}"), data)
        for name, data in members.items():
            # GUI files the menu code opens while the archive is mounted (menu/*.xml, ...).
            if not name.lower().startswith("scenes/"):
                z.writestr(entry(name), data)
    for name, data in loose.items():
        target = archive_path.with_suffix(Path(name).suffix)
        target.write_bytes(data)
    manifest = dict(mod["manifest"])
    (out_dir / "mod.json").write_bytes((json.dumps(manifest, indent=2) + "\n").encode("utf-8"))
    log.append(f"wrote {archive_path} ({archive_path.stat().st_size} bytes)")
    return out


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("spec", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=disc_reader.default_iso())
    args = parser.parse_args(argv)
    spec = json.loads(args.spec.read_text())
    log = []
    try:
        build(spec, args.iso, args.out, log)
    finally:
        print("\n".join(log))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
