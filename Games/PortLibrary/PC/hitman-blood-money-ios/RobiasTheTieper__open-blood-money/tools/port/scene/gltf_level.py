#!/usr/bin/env python3
"""Build a level modelled in a 3D tool (Blender, exported as binary glTF) as a port mod.

    python -I tools/port/scene/gltf_level.py SPEC.json --out MOD_DIR [--iso ISO]

The spec names the `.glb` ("gltf", relative to the spec) and everything the model does not
hold: the base scene and its removal rules (usually inherited from another spec with
"base_spec"), actor templates, mission objects and the mod manifest. The `.glb` holds the
level, by node (Blender object) name:

  room_<Name>          a box: its bounds are the room volume (not drawn)
  portal_<A>_<B>       a quad in the doorway between rooms A and B (not drawn)
  nav_<anything>       walkable surfaces for the NPCs; may slope (not drawn)
  col_<anything>       extra collision (not drawn)
  start                47's start; he faces the empty's local -Z (Blender +Y)
  actor_<Name>         an NPC's start; custom properties choose its type and route
  route_<Name>_<n>     the NPC's waypoints, in order of n
  object_<Name>        places the spec object <Name> (an exit, a guard-quarters box, ...)
  KHR punctual lights  baked into the vertex colours; also set each room's character light
  anything else        drawn and collides (custom property collide = false to only draw)

docs/modding/levels/new-scene.md ("Making a level in Blender") is the reference. The modules
used: glb.py (glTF and PNG), navmesh.py (Pathfinder4 from the nav meshes) and
build_scene.py (the scene build, which this module drives through a Builder subclass).
"""
import argparse
import copy
import json
import math
import sys
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT_DIR))
sys.path.insert(0, str(ROOT_DIR / "tools" / "port"))

from tools.port import disc as disc_reader  # noqa: E402
from tools.port.scene import build_scene, glb, navmesh, prm, tex  # noqa: E402

UNITS_PER_METRE = 100.0     # game units are centimetres
GLTF_Z_SIGN = -1.0          # glTF +Z (Blender -Y) is game -Z; see "Axes" in new-scene.md
COLI_BITS = 0x62            # Background, Sight, Hero (failure 2 in new-scene.md)
GEOM_CONTROL = 0x200e2
DRAW_BASE = 0x10 | prm.PRIMDRAWMODE_RECEIVE_SHADOWS
DRAW_TRANSPARENT = prm.PRIMDRAWMODE_TRANSPARENT      # PRIMDRAWMODE_TRANSPARENT: alpha test at lAlphaCutoff
DRAW_ALPHA_BLEND = prm.PRIMDRAWMODE_ALPHA_BLEND    # PRIMDRAWMODE_ALPHA_BLEND
DRAW_NO_ZWRITE = 0x100
PS2_ONE = 0x80              # vertex colour 1.0
MAX_TRIANGLES_PER_PRIM = 4000
MAX_CHARACTER_PITCH = 50.0  # degrees above the horizon of a room's character light

INHERITED = ("base", "remove", "keep", "drop_controllers", "defines", "level_group")


class LevelError(ValueError):
    pass


# --------------------------------------------------------------------------- coordinates

def to_game(p):
    return (p[0] * UNITS_PER_METRE, p[1] * UNITS_PER_METRE, GLTF_Z_SIGN * p[2] * UNITS_PER_METRE)


def dir_to_game(v):
    return (v[0], v[1], GLTF_Z_SIGN * v[2])


def yaw_of(world):
    """Game yaw (degrees, build_scene.yaw_matrix) of a node: it faces its local -Z."""
    d = dir_to_game(glb.mat_vector(world, (0.0, 0.0, -1.0)))
    if abs(d[0]) < 1e-9 and abs(d[2]) < 1e-9:
        return 0.0
    return round(math.degrees(math.atan2(d[0], -d[2])), 3)


def _sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def _cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def _dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def _norm(v):
    length = math.sqrt(_dot(v, v))
    return (v[0] / length, v[1] / length, v[2] / length) if length > 1e-12 else (0.0, 1.0, 0.0)


# --------------------------------------------------------------------------- reading the model

class Level:
    """What the .glb holds, in game space."""

    def __init__(self):
        self.rooms = {}          # name -> {"lo", "hi", "extras"}
        self.portals = []        # (room a, room b, [points])
        self.nav = []            # triangles
        self.meshes = []         # {"name", "extras", "collide", "triangles": [(mat, (v0, v1, v2))]}
        self.collision = []      # {"name", "triangles": [(p0, p1, p2)]}
        self.start = None        # (position, yaw)
        self.actors = {}         # name -> {"position", "yaw", "extras"}
        self.routes = {}         # name -> {n: (position, yaw)}
        self.route_actions = {}
        self.objects = {}        # name -> (position, yaw, extras)
        self.lights = []         # {"name", "type", "colour", "intensity", "range", "position", "direction"}
        self.empties = {}        # every node without a mesh: name -> (position, yaw)
        self.materials = []
        self.gltf = None


def _split_portal(name, rooms):
    rest = name[len("portal_"):]
    for k in range(1, len(rest)):
        if rest[k] == "_" and rest[:k] in rooms and rest[k + 1:] in rooms:
            return rest[:k], rest[k + 1:]
    raise LevelError(f"{name}: expected portal_<room>_<room> with two of the rooms {sorted(rooms)}")


def read_level(path):
    g = glb.Gltf.load(path)
    level = Level()
    level.gltf = g
    level.materials = g.json.get("materials", [])
    lights = g.lights()
    nodes = g.nodes()
    portals = []
    for n in nodes:
        name, low = n["name"], n["name"].lower()
        world = n["world"]
        position = to_game(glb.mat_point(world, (0, 0, 0)))
        if n["light"] is not None:
            spec = lights[n["light"]]
            level.lights.append({
                "name": name, "type": spec.get("type", "point"), "colour": tuple(spec.get("color", (1, 1, 1))),
                "intensity": spec.get("intensity", 1.0),
                "range": (spec.get("range") or n["extras"].get("range") or 0) * UNITS_PER_METRE,
                "position": position, "direction": _norm(dir_to_game(glb.mat_vector(world, (0, 0, -1)))),
                "cone": spec.get("spot", {}).get("outerConeAngle", math.pi / 4)})
        if n["mesh"] is None:
            level.empties[name] = (position, yaw_of(world))
        prims = []
        if n["mesh"] is not None:
            for material, pos, nrm, uv, col, tris in g.mesh_primitives(n["mesh"], world):
                if GLTF_Z_SIGN < 0:
                    tris = [(a, c, b) for a, b, c in tris]      # the axis change mirrors: keep the front
                gpos = [to_game(p) for p in pos]
                gnrm = [_norm(dir_to_game(v)) for v in nrm] if nrm else None
                prims.append((material, gpos, gnrm, uv, col, tris))
        if low.startswith("room_"):
            pts = [p for _, pos, _, _, _, _ in prims for p in pos]
            if not pts:
                raise LevelError(f"{name} has no mesh; model the room volume as a box")
            level.rooms[name[5:]] = {"lo": tuple(min(p[i] for p in pts) for i in range(3)),
                                     "hi": tuple(max(p[i] for p in pts) for i in range(3)), "extras": n["extras"]}
        elif low.startswith("portal_"):
            portals.append((name, [p for _, pos, _, _, _, _ in prims for p in pos]))
        elif low.startswith("nav_"):
            for _, pos, _, _, _, tris in prims:
                level.nav.extend(tuple(pos[i] for i in t) for t in tris)
        elif low.startswith("col_"):
            level.collision.append({"name": name, "extras": n["extras"],
                                    "triangles": [tuple(pos[i] for i in t) for _, pos, _, _, _, tris in prims
                                                  for t in tris]})
        elif low == "start":
            level.start = (position, yaw_of(world))
        elif low.startswith("actor_"):
            level.actors[name[6:]] = {"position": position, "yaw": yaw_of(world), "extras": n["extras"]}
        elif low.startswith("route_"):
            stem, _, num = name[6:].rpartition("_")
            if not stem or not num.isdigit():
                raise LevelError(f"{name}: expected route_<actor>_<number>")
            level.routes.setdefault(stem, {})[int(num)] = (position, yaw_of(world))
            if "stop_action" in n["extras"]:
                action = n["extras"]["stop_action"]
                if not isinstance(action, dict):
                    raise LevelError(f"{name} needs a stop action object.")
                level.route_actions.setdefault(stem, {})[int(num)] = dict(action, yaw=yaw_of(world))
        elif low.startswith("object_"):
            level.objects[name[7:]] = (position, yaw_of(world), n["extras"])
        elif prims:
            collide = n["extras"].get("collide", True) and not low.startswith("nocol_")
            tris = []
            for material, pos, nrm, uv, col, tri in prims:
                for t in tri:
                    tris.append((material, tuple((pos[i], nrm[i] if nrm else None, tuple(uv[i]),
                                                  tuple(col[i]) if col else None) for i in t)))
            level.meshes.append({"name": name, "extras": n["extras"], "collide": bool(collide), "triangles": tris})
    for name, pts in portals:
        a, b = _split_portal(name, level.rooms)
        level.portals.append((a, b, pts))
    if level.start is None:
        raise LevelError("the model has no 'start' empty")
    if not level.rooms:
        raise LevelError("the model has no room_<name> volumes")
    return level


# --------------------------------------------------------------------------- lighting

def bake_vertex(level, p, n, ambient, scale):
    """Light at a point with normal n: ambient plus every light (Lambert, smooth range falloff)."""
    r, g, b = ambient
    for light in level.lights:
        brightness = light["intensity"] / scale
        if light["type"] == "directional":
            l = (-light["direction"][0], -light["direction"][1], -light["direction"][2])
            atten = 1.0
        else:
            d = _sub(light["position"], p)
            dist = math.sqrt(_dot(d, d)) or 1.0
            l = (d[0] / dist, d[1] / dist, d[2] / dist)
            reach = light["range"] or 1200.0
            x = min(1.0, dist / reach)
            atten = (1.0 - x * x) ** 2
            if light["type"] == "spot":
                cos_angle = -_dot(l, light["direction"])
                if cos_angle < math.cos(light["cone"]):
                    atten = 0.0
        ndl = max(0.0, _dot(n, l))
        k = brightness * atten * ndl
        r += light["colour"][0] * k
        g += light["colour"][1] * k
        b += light["colour"][2] * k
    return r, g, b


# --------------------------------------------------------------------------- textures

def _resample(w, h, rgba, nw, nh):
    out = bytearray(nw * nh * 4)
    for y in range(nh):
        y0, y1 = y * h // nh, max(y * h // nh + 1, (y + 1) * h // nh)
        for x in range(nw):
            x0, x1 = x * w // nw, max(x * w // nw + 1, (x + 1) * w // nw)
            acc = [0, 0, 0, 0]
            count = 0
            for sy in range(y0, y1):
                row = sy * w
                for sx in range(x0, x1):
                    i = (row + sx) * 4
                    acc[0] += rgba[i]
                    acc[1] += rgba[i + 1]
                    acc[2] += rgba[i + 2]
                    acc[3] += rgba[i + 3]
                    count += 1
            o = (y * nw + x) * 4
            out[o:o + 4] = bytes((v + count // 2) // count for v in acc)
    return bytes(out)


def _pow2(v, limit):
    p = 8
    while p * 2 <= min(v, limit):
        p *= 2
    return p


# --------------------------------------------------------------------------- the spec

def load_spec(path):
    """The spec with `base_spec` merged in: the base scene, removal rules, ZDefines and the
    hero setup groups come from that file unless this one sets them."""
    path = Path(path)
    spec = json.loads(path.read_text())
    if "base_spec" in spec:
        base = json.loads((path.parent / spec["base_spec"]).read_text())
        merged = {k: copy.deepcopy(base[k]) for k in INHERITED if k in base}
        if "start" in base:
            merged["start"] = {"groups": base["start"]["groups"]}
        for k, v in spec.items():
            if k == "start":
                merged.setdefault("start", {}).update(v)
            else:
                merged[k] = v
        spec = merged
    spec["_dir"] = str(path.parent)
    return spec


def expand_spec(spec, level):
    """The build_scene spec: rooms, start, actors and objects from the model."""
    out = copy.deepcopy({k: v for k, v in spec.items() if not k.startswith("_")})
    out.setdefault("start", {})
    start = level.start
    if "start_from" in spec:            # another empty, for test runs that start 47 elsewhere
        if spec["start_from"] not in level.empties:
            raise LevelError(f"start_from: no empty named {spec['start_from']!r}")
        start = level.empties[spec["start_from"]]
    out["start"]["position"] = list(start[0])
    out["start"]["yaw"] = start[1]
    rooms = []
    for name, room in level.rooms.items():
        lo, hi = room["lo"], room["hi"]
        rooms.append({"name": name, "mesh_name": f"{name}_Geometry",
                      "centre": [(lo[0] + hi[0]) / 2, lo[1], (lo[2] + hi[2]) / 2],
                      "size": [hi[0] - lo[0], hi[2] - lo[2], hi[1] - lo[1]],
                      "geom_control": spec.get("geom_control", GEOM_CONTROL),
                      "location": room["extras"].get("location", "eUNDEFINED")})
    out["rooms"] = rooms
    out["doorways"] = []
    # Actors: type presets from the spec, placed and routed by the model.
    presets = spec.get("actor_types", {})
    overrides = {a["name"]: a for a in spec.get("actors", [])}
    actors = []
    for name, a in level.actors.items():
        extras = dict(a["extras"])
        kind = extras.get("type", overrides.get(name, {}).get("type"))
        actor = copy.deepcopy(presets.get(kind, {})) if kind else {}
        if kind and kind not in presets:
            raise LevelError(f"actor_{name}: type {kind!r} is not one of the spec's actor_types {sorted(presets)}")
        actor.update(copy.deepcopy({k: v for k, v in overrides.get(name, {}).items() if k != "type"}))
        actor["name"] = name
        actor["position"] = list(a["position"])
        actor["yaw"] = a["yaw"]
        if "template" in extras:
            actor["template"] = extras["template"]
        if "role" in extras:
            actor["role"] = extras["role"]
        imports = {k[len("import_"):]: v for k, v in extras.items() if k.startswith("import_")}
        if imports:
            actor.setdefault("script", {}).setdefault("imports", {}).update(imports)
        if "template" not in actor:
            raise LevelError(f"actor_{name}: no template (set the custom property 'type' or 'template')")
        points = level.routes.get(name, {})
        if points:
            route = dict(actor.get("route", {}))
            route["type"] = extras.get("route", route.get("type", "PINGPONG"))
            if "run" in extras:
                route["run"] = bool(extras["run"])
            route["points"] = [list(points[k][0]) + [points[k][1]] for k in sorted(points)]
            if name in level.route_actions:
                route["actions"] = {str(i): level.route_actions[name][k] for i, k in enumerate(sorted(points)) if k in level.route_actions[name]}
            actor["route"] = route
        actors.append(actor)
    for name in level.routes:
        if name not in level.actors:
            raise LevelError(f"route_{name}_*: no actor_{name}")
    out["actors"] = actors
    objects = []
    for obj in spec.get("objects", []):
        obj = copy.deepcopy(obj)
        if obj["name"] in level.objects:
            pos, yaw, _ = level.objects[obj["name"]]
            obj["position"] = list(pos)
            obj["yaw"] = yaw
        objects.append(obj)
    out["objects"] = objects
    return out


# --------------------------------------------------------------------------- the builder

def add_static_prims(prims, tris, origin, texture_id, draw, cutoff, coli_bits):
    """Strips prims for triangles of one material (room-local), split while a prim
    would need more than 255 chunks."""
    if len(tris) > MAX_TRIANGLES_PER_PRIM:
        return split_static_prims(prims, tris, origin, texture_id, draw, cutoff, coli_bits)
    index = {}
    positions, uvs, colours, triangles = [], [], [], []
    for tri in tris:
        ids = []
        for pos, uv, col in tri:
            local = tuple(pos[i] - origin[i] for i in range(3))
            key = (tuple(round(v, 2) for v in local), tuple(round(v, 5) for v in uv), col)
            if key not in index:
                index[key] = len(positions)
                positions.append(local)
                uvs.append(uv)
                colours.append(col)
            ids.append(index[key])
        if len(set(ids)) == 3:
            triangles.append(tuple(ids))
    if not triangles:
        return []
    try:
        handle = prm.add_mesh(prims, positions, uvs, triangles, colors=colours, texture_id=texture_id,
                              draw_mode=draw, alpha_cutoff=cutoff, coli_bits=coli_bits)
    except ValueError as exc:
        if "255 chunks" not in str(exc) or len(tris) < 2:
            raise
        return split_static_prims(prims, tris, origin, texture_id, draw, cutoff, coli_bits)
    return [handle]

def split_static_prims(prims, tris, origin, *args):
    axis = max(range(3), key=lambda i: max(v[0][i] for t in tris for v in t) - min(v[0][i] for t in tris for v in t))
    ordered = sorted(tris, key=lambda t: sum(v[0][axis] for v in t))
    half = len(ordered) // 2
    return add_static_prims(prims, ordered[:half], origin, *args) + add_static_prims(prims, ordered[half:], origin, *args)

def room_of(rooms, point, normal=None):
    """The room whose volume holds a point (a point just in front of a face decides
    between touching rooms); else the nearest room."""
    inside = [name for name, r in rooms.items()
              if all(r["lo"][i] - 1.0 <= point[i] <= r["hi"][i] + 1.0 for i in range(3))]
    if len(inside) > 1 and normal is not None:
        probe = tuple(point[i] + normal[i] * 10.0 for i in range(3))
        better = [name for name in inside if all(rooms[name]["lo"][i] <= probe[i] <= rooms[name]["hi"][i]
                                                 for i in range(3))]
        if better:
            inside = better
    if inside:
        return min(inside, key=lambda n: _volume(rooms[n]))

    def distance(r):
        return sum(max(r["lo"][i] - point[i], 0.0, point[i] - r["hi"][i]) ** 2 for i in range(3))
    return min(rooms, key=lambda n: distance(rooms[n]))


def bake_triangle(level, material, verts, forced, default_ambient, scale):
    p = [v[0] for v in verts]
    face = _norm(_cross(_sub(p[1], p[0]), _sub(p[2], p[0])))
    centroid = tuple(sum(q[i] for q in p) / 3 for i in range(3))
    normal = verts[0][1] if verts[0][1] is not None else face
    room = forced or room_of(level.rooms, centroid, normal)
    ambient = tuple(level.rooms[room]["extras"].get("ambient", default_ambient))
    mat = level.materials[material] if material is not None else {}
    factor = mat.get("pbrMetallicRoughness", {}).get("baseColorFactor", (1, 1, 1, 1))
    emissive = mat.get("emissiveFactor", (0.0, 0.0, 0.0))
    baked = []
    for pos, nrm, uv, col in verts:
        n = nrm if nrm is not None else face
        light = bake_vertex(level, pos, n, ambient, scale)
        light = tuple(light[i] + emissive[i] for i in range(3))
        c = col or (1.0, 1.0, 1.0, 1.0)
        rgba = [min(255, max(0, int(round(light[i] * c[i] * factor[i] * PS2_ONE)))) for i in range(3)]
        rgba.append(min(255, max(0, int(round(c[3] * factor[3] * PS2_ONE)))))
        baked.append((pos, uv, tuple(rgba)))
    return room, baked


class GltfBuilder(build_scene.Builder):
    """build_scene.Builder with the rooms, portals and navigation of a modelled level."""

    def __init__(self, spec, iso, log):
        self.source_spec = spec
        gltf_path = Path(spec["_dir"]) / spec["gltf"]
        self.level = read_level(gltf_path)
        log.append(f"model {gltf_path.name}: {len(self.level.rooms)} rooms, {len(self.level.portals)} portals, "
                   f"{len(self.level.meshes)} meshes, {len(self.level.collision)} collision meshes, "
                   f"{len(self.level.nav)} nav triangles, {len(self.level.lights)} lights, "
                   f"{len(self.level.actors)} actors")
        self.nav_pf, self.nav_polys = navmesh.build(self.level.nav) if self.level.nav else (None, [])
        expanded = expand_spec(spec, self.level)
        self.snap_to_nav(expanded)
        super().__init__(expanded, iso, log)
        self.assign_geometry()

    # ------------------------------------------------------------------ geometry

    def room_of(self, point, normal=None):
        return room_of(self.level.rooms, point, normal)

    def assign_geometry(self):
        """Split every mesh's triangles over the rooms and bake their vertex colours."""
        spec = self.source_spec
        scale = spec.get("light_scale", 50.0)
        default_ambient = tuple(spec.get("ambient", (0.30, 0.30, 0.32)))
        self.room_tris = {name: {} for name in self.level.rooms}      # room -> (material, collide) -> [tri]
        self.room_coli = {name: [] for name in self.level.rooms}
        for mesh in self.level.meshes:
            forced = mesh["extras"].get("room")
            for material, verts in mesh["triangles"]:
                room, baked = bake_triangle(self.level, material, verts, forced, default_ambient, scale)
                key = (material, mesh["collide"])
                self.room_tris[room].setdefault(key, []).append(baked)
        for coli in self.level.collision:
            for tri in coli["triangles"]:
                centroid = tuple(sum(q[i] for q in tri) / 3 for i in range(3))
                room = coli["extras"].get("room") or self.room_of(centroid)
                self.room_coli[room].append(tri)

    def texture_for(self, material_index, cache):
        """(texture id, draw mode, alpha cutoff) of a glTF material."""
        if material_index is None:
            return 0, DRAW_BASE, 0x80
        mat = self.level.materials[material_index]
        mode = mat.get("alphaMode", "OPAQUE")
        draw, cutoff = DRAW_BASE, 0x80
        if mode == "MASK":
            draw |= DRAW_TRANSPARENT
            cutoff = max(1, min(0x7f, int(round(mat.get("alphaCutoff", 0.5) * PS2_ONE))))
        elif mode == "BLEND":
            draw |= DRAW_ALPHA_BLEND | DRAW_NO_ZWRITE
        info = mat.get("pbrMetallicRoughness", {}).get("baseColorTexture")
        if info is None:
            return 0, draw, cutoff
        texture = self.level.gltf.json["textures"][info["index"]]
        image = texture["source"]
        extras = mat.get("extras") or {}
        fmt = extras.get("format", "rgba32" if mode != "OPAQUE" else self.source_spec.get("texture_format", "p8"))
        limit = extras.get("max_size", self.source_spec.get("max_texture_size", 256))
        key = (image, fmt, limit)
        if key not in cache:
            w, h, rgba = self.level.gltf.image(image)
            nw, nh = _pow2(w, limit), _pow2(h, limit)
            if (nw, nh) != (w, h):
                rgba = _resample(w, h, rgba, nw, nh)
                self.log.append(f"texture {self.level.gltf.json['images'][image].get('name', image)}: "
                                f"{w}x{h} resampled to {nw}x{nh}")
            name = (self.level.gltf.json["images"][image].get("name") or f"image{image}")[:23]
            mips = extras.get("mips", 1)
            cache[key] = tex.add_texture(self.textures, rgba, nw, nh, name, fmt=fmt, mips=mips,
                                         material=extras.get("material", 1))
            self.texture_log.append((name, nw, nh, fmt))
        return cache[key], draw, cutoff

    def room_shell(self, room, textures):
        """All of a room's geometry as one prim chain: one sub-prim per material (and per
        255 chunks), then the hidden collision sub-prims."""
        name = room["name"]
        origin = room["centre"]
        if not hasattr(self, "texture_log"):
            self.texture_log = []
        handles = []
        draw_tris = 0
        for (material, collide), tris in sorted(self.room_tris[name].items(), key=lambda kv: (kv[0][0] is None,
                                                                                            kv[0][0] or 0, kv[0][1])):
            texture_id, draw, cutoff = self.texture_for(material, textures)
            handles += add_static_prims(self.prims, tris, origin, texture_id, draw, cutoff, COLI_BITS if collide else 0)
            draw_tris += len(tris)
        coli = [tuple((p, (0.0, 0.0), (PS2_ONE,) * 4) for p in tri) for tri in self.room_coli[name]]
        if coli:
            handles += add_static_prims(self.prims, coli, origin, 0, 0x10 | prm.PRIMDRAWMODE_HIDDEN, 0x80, COLI_BITS)
        if not handles:
            raise LevelError(f"room {name} has no geometry")
        root = prm.link(self.prims, handles)
        lo, hi = prm.chain_bounds(self.prims, handles)
        # The room's contents for the bound trees: the volume and the geometry.
        w, d, h = room["size"]
        vol_lo, vol_hi = (-w / 2, 0.0, -d / 2), (w / 2, h, d / 2)
        room["bounds"] = [[min(vol_lo[i], lo[i]) - 1.0 for i in range(3)], [max(vol_hi[i], hi[i]) + 1.0 for i in range(3)]]
        room["lights"] = self.room_lights(name, room)
        self.log.append(f"room {name}: {draw_tris} triangles in {len(handles)} sub-prims, "
                        f"{len(self.room_coli[name])} collision-only triangles")
        return root

    def room_lights(self, name, room):
        """The room's environment light (ambient) and character light, from the model's
        lights: the brightest one at the room's centre sets the character light."""
        spec_ambient = tuple(self.level.rooms[name]["extras"].get("ambient", self.source_spec.get("ambient",
                                                                                                 (0.30, 0.30, 0.32))))
        scale = self.source_spec.get("light_scale", 50.0)
        centre = (room["centre"][0], room["centre"][1] + 150.0, room["centre"][2])
        best, best_k = None, 0.0
        for light in self.level.lights:
            if light["type"] == "directional":
                k = light["intensity"] / scale
            else:
                d = math.dist(light["position"], centre)
                reach = light["range"] or 1200.0
                k = light["intensity"] / scale * (1 - min(1.0, d / reach) ** 2) ** 2
            if k > best_k:
                best, best_k = light, k

        def byte(v):
            return max(0, min(255, int(round(v))))
        ambient = [byte(c * 220) for c in spec_ambient] + [255]
        lights = [{"name": "_env_ambient", "room_environment": True, "ambient": True, "character": False,
                   "colour": ambient, "back_colour": [byte(c * 0.6) for c in ambient[:3]] + [255],
                   "position": [0.0, room["size"][2] - 50.0, 0.0]}]
        colour = [150, 145, 135]
        yaw, pitch = 30.0, 50.0
        if best is not None:
            k = min(1.0, best_k)
            colour = [byte(60 + 120 * k * c) for c in best["colour"]]
            to = _sub(best["position"], centre) if best["type"] != "directional" else \
                tuple(-v for v in best["direction"])
            # A lamp straight over the room's centre would light characters from above only,
            # and their faces and fronts stay dark (the showcase's office). The character
            # light keeps the lamp's bearing but comes in no steeper than 50 degrees, as the
            # hand-set box rooms' lights do; a lamp right overhead gives the default bearing.
            horizontal = math.hypot(to[0], to[2])
            if horizontal > 50.0:
                yaw = math.degrees(math.atan2(to[0], -to[2]))
            pitch = min(MAX_CHARACTER_PITCH, math.degrees(math.atan2(max(0.0, to[1]), horizontal or 1.0)))
        lights.append({"name": "_env_character", "ambient": True, "character": True, "colour": colour + [255],
                       "back_colour": [byte(c * 0.45) for c in colour] + [255],
                       "position": [0.0, room["size"][2] - 50.0, 0.0], "yaw": round(yaw, 2), "pitch": round(pitch, 2)})
        return lights

    # ------------------------------------------------------------------ portals and navigation

    def room_exits(self):
        exits = {r["name"]: [] for r in self.spec["rooms"]}
        by_name = {r["name"]: r for r in self.spec["rooms"]}
        for a, b, pts in self.level.portals:
            corners = portal_corners(pts)
            for room, other in ((a, b), (b, a)):
                exits[room].append((orient_portal(corners, by_name[room]), other))
        return exits

    def make_navigation(self):
        if self.nav_pf is None:
            raise LevelError("the model has no nav_ meshes")
        doors = [obj for obj in self.spec.get("objects", []) if "nav_door" in obj]
        if doors:
            nodes = build_scene.path_index(self.root)
            crossings = []
            for obj in doors:
                node = nodes[self.named["@" + obj["name"]].lower()]
                crossings.append(dict(center=obj["nav_door"], yaw=obj["yaw"], name=obj["name"], controller=node.compiled.geom_nr))
            self.nav_pf, self.nav_polys = navmesh.build(self.level.nav, doorways=crossings)
        self.rects = self.nav_polys          # build() reports their count
        reached = navmesh.connected(self.nav_pf)
        if len(reached) != len(self.nav_polys):
            self.log.append(f"warning: {len(self.nav_polys) - len(reached)} of {len(self.nav_polys)} navigation "
                            "areas are not connected to the first one")
        a = self.nav_pf.arrays
        heights = sorted({round(p[2], 1) for p in a["plane_equations"] if abs(p[0]) < 1e-6 and abs(p[1]) < 1e-6})
        slopes = sum(1 for p in a["plane_equations"] if abs(p[0]) > 1e-6 or abs(p[1]) > 1e-6)
        self.log.append(f"navigation: {len(self.nav_polys)} areas, {len(a['nodes'])} shared edges, "
                        f"flat heights {heights}, {slopes} sloped planes")
        return self.nav_pf

    def snap_to_nav(self, spec):
        """Put actor starts and waypoints on the navigation's height (the model's empties may
        float a little above the floor)."""
        if not self.nav_polys:
            return
        for actor in spec.get("actors", []):
            pts = [actor["position"]] + [p for p in actor.get("route", {}).get("points", [])]
            for p in pts:
                comp, h = navmesh.locate(self.nav_polys, p[0], p[1], p[2])
                if comp < 0:
                    raise LevelError(f"actor {actor['name']}: ({p[0]:.0f}, {p[1]:.0f}, {p[2]:.0f}) is not on a nav_ "
                                     "mesh (within 1.2 m above or below)")
                p[1] = round(h, 2)

    def check_routes(self):
        for actor in self.spec.get("actors", []):
            for p in [actor["position"]] + [q[:3] for q in actor.get("route", {}).get("points", [])]:
                comp = navmesh.get_component(self.nav_pf, p[0], p[2])
                if comp < 0:
                    raise LevelError(f"actor {actor['name']}: {p} is off the navigation")

    def write_report(self, ref, out_dir):
        report = {"rooms": [], "actors": [], "named": self.named, "portals": [], "textures": [],
                  "nav": [[list(map(lambda v: round(v, 2), p)) for p in poly.points] for poly in self.nav_polys]}
        for room, node, _, _, _ in self.room_nodes:
            report["rooms"].append({"name": room["name"], "ref": ref(node), "centre": room["centre"],
                                    "size": room["size"], "bounds": room["bounds"]})
        for a, b, pts in self.level.portals:
            report["portals"].append({"rooms": [a, b], "corners": [list(c) for c in portal_corners(pts)]})
        for name, w, h, fmt in getattr(self, "texture_log", []):
            report["textures"].append({"name": name, "size": [w, h], "format": fmt})
        for actor in self.spec.get("actors", []):
            report["actors"].append({"name": actor["name"], "role": actor.get("role", ""),
                                     "path": self.named["@" + actor["name"]], "start": actor["position"],
                                     "route": [p[:3] for p in actor.get("route", {}).get("points", [])]})
        Path(out_dir).mkdir(parents=True, exist_ok=True)
        (Path(out_dir) / "level.json").write_text(json.dumps(report, indent=1) + "\n")


def _volume(r):
    return (r["hi"][0] - r["lo"][0]) * (r["hi"][1] - r["lo"][1]) * (r["hi"][2] - r["lo"][2])


def portal_corners(points):
    """The doorway rectangle of a portal mesh: its points' extent along the doorway and in
    height, as (top-left, top-right, bottom-right, bottom-left) in world space."""
    pts = list({tuple(round(v, 3) for v in p) for p in points})
    if len(pts) < 3:
        raise LevelError("a portal needs a quad")
    # The doorway's horizontal direction: the longest horizontal spread of the points.
    best = (0.0, (1.0, 0.0))
    for p in pts:
        for q in pts:
            d = (q[0] - p[0], q[2] - p[2])
            length = math.hypot(*d)
            if length > best[0]:
                best = (length, (d[0] / length, d[1] / length))
    ux, uz = best[1]
    base = pts[0]
    along = [((p[0] - base[0]) * ux + (p[2] - base[2]) * uz) for p in pts]
    offset = sum(((p[0] - base[0]) * -uz + (p[2] - base[2]) * ux) for p in pts) / len(pts)
    u0, u1 = min(along), max(along)
    y0, y1 = min(p[1] for p in pts), max(p[1] for p in pts)

    def at(u, y):
        return (base[0] + ux * u - uz * offset, y, base[2] + uz * u + ux * offset)
    return [at(u0, y1), at(u1, y1), at(u1, y0), at(u0, y0)]


def orient_portal(corners, room):
    """ZExit corner order for one room: top edge first, (p2 - p1) x (p3 - p1) into the room."""
    a, b, c, d = corners
    n = _cross(_sub(b, a), _sub(c, a))
    centre = (room["centre"][0], room["centre"][1] + room["size"][2] / 2, room["centre"][2])
    if _dot(n, _sub(centre, a)) < 0:
        return [b, a, d, c]
    return [a, b, c, d]


def build(spec_path, iso, out_dir, log):
    spec = load_spec(spec_path)
    return GltfBuilder(spec, iso, log).build(out_dir)


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("spec", type=Path)
    parser.add_argument("--out", type=Path, required=True)
    parser.add_argument("--iso", type=Path, default=disc_reader.default_iso())
    args = parser.parse_args(argv)
    log = []
    try:
        build(args.spec, args.iso, args.out, log)
    finally:
        print("\n".join(log))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
