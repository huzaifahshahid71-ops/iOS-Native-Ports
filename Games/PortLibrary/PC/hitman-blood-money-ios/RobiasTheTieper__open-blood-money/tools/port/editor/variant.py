import json
import math
from collections import Counter
from pathlib import Path

from tools.port.scene import build_scene as scene
from tools.port.scene import gms, navmesh, oct as octree, prm, prp, rooms, tex, waypoints

from tools.port.editor.architecture import blocks_navigation, validate_opening, wall_parts
from tools.port.editor.stock import move_rug, prop_instances, prop_placements, rug_instances, rug_placements
from tools.port.editor.patrol import cuts, floor_at
from tools.port.editor.diagnostics import check_placements, room_at
from tools.port.editor.catalog import ASSETS, place_mesh, read_asset
from tools.port.editor import cameras, doors, furnishings, imported, lighting, missions, pickups, prefabs, sandbox, sandbox_meshes, sound, surfaces, triggers
from tools.port.editor.viewport import world_matrices
from tools.port.editor.project import disc_signature, valid_id, validate_metadata
from tools.port.editor.zones import ACCESS, CELLAR, ROOM_ZONES, cellar_info, set_access, set_room_zones, validate_room_zones

PRESET = Path(scene.__file__).parent / "bases/M01.json"
KINDS = ("Pickup", "Camera", "Sound", "Light", "Trigger", "Wall", "Crate", "Guard", "Worker", "Prop",
         "Mission guard", "Mission prop", "Mission door", *sandbox.SANDBOX_KINDS)
SOLID_COLLISION = 2 | 4 | 16 | 32 | 64 | 128
MATERIALS = {"Limestone": (159, 145, 118), "Brick": (145, 79, 61), "Timber": (114, 81, 54)}


def read_scene(iso, mission="M01"):
    return missions.read_mission_scene(iso, mission)


def navigation_surfaces(pf):
    arrays = pf.arrays
    surfaces = []
    for index, component in enumerate(arrays["components"]):
        points = []
        for _, vertex in arrays["corners"][component[6]:component[6] + component[0]]:
            x, z = arrays["vertices"][vertex][:2]
            y = navmesh.component_height(pf, index, x, z)
            points.append([x, y, z])
        surfaces.append(points)
    return surfaces


def placement_context(builder, nodes, world):
    mission_code = builder.spec.get("level", "M01")
    actors = []
    for path, node in nodes.items():
        if is_guard(path, node, mission_code):
            matrix = world[id(node)]
            actors.append((node.name, matrix[12:15], path, math.degrees(math.atan2(matrix[2], matrix[0]))))
    boxes = sorted((math.prod(box.size), box.room, *rooms.box_world_bounds(box)) for box in builder.old_rmi.boxes)
    arrays = builder.g.pathfinder.arrays
    data = {k: arrays[k] for k in ("graphs", "split_trees", "height_trees", "plane_equations", "components")}
    return dict(data, actors=actors, props=rug_placements(builder, world),
                editableProps=prop_placements(builder, world),
                missionDoors=doors.stock_doors(nodes, world, builder), roomBoxes=boxes)


def navigation_links(arrays):
    links = []
    for node in arrays["nodes"]:
        if node[3] < 0:
            continue
        for link in arrays["links"][node[3]:node[4]]:
            graph = arrays["graphs"][link[2]]
            other = arrays["nodes"][graph[5] + link[1]]
            links.append(dict(start=[node[0], node[2], node[1]], end=[other[0], other[2], other[1]],
                              graphs=[node[6], link[2]], type=link[3], keyMask=link[5]))
    return links


def mission_map(builder, furniture=None):
    mission_code = builder.spec.get("level", "M01")
    info = missions.mission_info(mission_code)
    nodes = scene.path_index(builder.root)
    world = {id(n): matrix for n, matrix in world_matrices(builder)}
    if furniture is None:
        furniture = furnishings.inventory(builder, world)
    start_pos = [0, 0, 0]
    start_groups = builder.spec.get("start_groups") or []
    hero_path = start_groups[2] if len(start_groups) > 2 else (start_groups[-1] if start_groups else None)
    if hero_path and hero_path.lower() in nodes:
        hero_node = nodes[hero_path.lower()]
        m = world.get(id(hero_node))
        prop_pos = scene.get_prop(hero_node.geom.object, "Position")
        start_pos = list(m[12:15]) if m else (list(prop_pos.value) if prop_pos else [0, 0, 0])
    room_names = {builder.old_ref_of[id(n.compiled)]: n.name for n in nodes.values()
                  if n.compiled is not None and n.geom_type == scene.GEOMCLASS_ROOM}
    discovered_rooms, zone_enums = missions.discover_rooms(builder, nodes)
    ctx = placement_context(builder, nodes, world)
    mission_actors = missions.discover_actors(nodes, world, mission_code)
    mission_items = missions.discover_items(builder)
    mission_outfits = missions.discover_outfits(builder, nodes)
    floors = missions.discover_floors(ctx["roomBoxes"])
    result = dict(
        ctx,
        mission=mission_code,
        missionTitle=info["title"],
        missionLocation=info["location"],
        furnishings=[item for _, item in furniture.values()],
        roomNames=room_names,
        rooms=discovered_rooms,
        zoneEnums=zone_enums,
        floors=floors,
        missionActors=mission_actors,
        missionItems=mission_items,
        missionOutfits=mission_outfits,
        navigationLinks=navigation_links(builder.g.pathfinder.arrays),
        surfaces=navigation_surfaces(builder.g.pathfinder),
        start=start_pos,
    )
    cellar = cellar_info(builder, nodes)
    if cellar is not None:
        result["cellar"] = cellar
    return result


def is_guard(path, node, mission_code="M01"):
    has_actor = any(scene.class_of(child) == "ZHM3Actor" for child in node.children)
    if not has_actor:
        return False
    if mission_code == "M01":
        return "!guards!" in path
    return True


def validate(project):
    if not isinstance(project, dict) or type(project.get("version")) is not int or project["version"] not in (1, 2) or not missions.valid_mission(project.get("mission")):
        raise ValueError("Choose a supported campaign mission project (version 1 or 2).")
    new_world = project.get("mode") == "new-world"
    override = project.get("roomAccess")
    if override is not None:
        if (new_world or project["version"] < 2 or not isinstance(override, dict) or override.get("room") != CELLAR or
                not isinstance(override.get("access"), str) or override["access"] not in ACCESS):
            raise ValueError("Choose a supported vineyard room and access setting.")
    validate_room_zones(project)
    sandbox.validate_project_extras(project)
    items = project.get("objects")
    if not isinstance(items, list) or len(items) > 500:
        raise ValueError("A project can contain up to 500 additions.")
    if "editableLights" in project and (project.get("template") != "gallery-v1" or type(project["editableLights"]) is not bool):
        raise ValueError("The editable Gallery light rig belongs in a Gallery project.")
    validate_metadata(project)
    furnishings.validate(project)
    imported.validate_library(project)
    allowed = ("Pickup", "Camera", "Sound", "Light", "Trigger", "Wall", "Crate", "Prop", "Guard", "Worker", "Target", "Start", "Exit", *sandbox.SANDBOX_KINDS) if new_world else KINDS
    if new_world:
        if project.get("template") == "rooms-v1":
            allowed = (*allowed, "Room")
        from tools.port.editor.gallery import validate_mission
        validate_mission(project)
    validate_items(project, items, allowed, new_world)
    doors.validate_walls(project)
    prefabs.validate(project)
    for asset in project.get("prefabs", {}).values():
        members = asset["members"]
        validate_items(project, members, prefabs.KINDS, new_world)
        doors.validate_walls(dict(version=2, objects=members))
    sound.validate_library(project)
    surfaces.validate_library(project)


def validate_items(project, items, allowed, new_world):
    if sum(isinstance(o, dict) and o.get("kind") == "Light" and o.get("lighting") == "dynamic" for o in items) > 16:
        raise ValueError("The game can display up to 16 dynamic lights.")
    if sum(isinstance(o, dict) and o.get("kind") == "Trigger" for o in items) > 64:
        raise ValueError("Use at most 64 trigger volumes in a mission.")
    names = set()
    sources = set()
    for item in items:
        if not isinstance(item, dict) or item.get("kind") not in allowed:
            raise ValueError("Unknown object type.")
        name = item.get("name")
        if not isinstance(name, str) or not name.strip() or len(name) > 64 or name.casefold() in names:
            raise ValueError("Give each addition a unique name of up to 64 characters.")
        names.add(name.casefold())
        fields = ["x", "y", "z", "yaw"]
        if item["kind"] in ("Mission prop", "Mission door") and project["version"] < 2:
            raise ValueError("Editing a stock mission object requires project version 2.")
        if item["kind"] in ("Mission guard", "Mission prop", "Mission door"):
            path = item.get("source")
            if not isinstance(path, str) or not path or path in sources:
                raise ValueError("Each campaign object can have one placement override.")
            if "hidden" in item and not isinstance(item["hidden"], bool):
                raise ValueError(f"{name}: hidden must be a boolean.")
            sources.add(path)
        if item["kind"] == "Pickup":
            if project["version"] != 2 or not valid_id(item.get("id")):
                raise ValueError("Pickups need a version 2 project with stable IDs.")
            p_val = item.get("pickup")
            if not isinstance(p_val, str) or not p_val.strip() or (project.get("mission", "M01") == "M01" and p_val not in pickups.ITEMS and not p_val.startswith(("Item_", "Equip_", "Weapon_"))):
                pickups.validate_choice(item, "pickup", pickups.ITEMS, "a mission pickup")
        if item["kind"] in sandbox.SANDBOX_KINDS:
            sandbox.validate_item(item, project)
        if item["kind"] == "Camera":
            if project["version"] != 2 or not valid_id(item.get("id")):
                raise ValueError("Cameras need a version 2 project with stable object IDs.")
            cameras.validate(item)
        if item["kind"] == "Sound":
            if project["version"] != 2 or not valid_id(item.get("id")):
                raise ValueError("Sound emitters need a version 2 project with stable IDs.")
            sound.validate_item(item)
        if item["kind"] == "Light":
            if project["version"] != 2 or not valid_id(item.get("id")):
                raise ValueError("Lights need a version 2 project with stable object IDs.")
            lighting.validate(item, new_world)
        if "layer" in item:
            layer = item["layer"]
            if (project["version"] != 2 or item.get("source") or not isinstance(layer, str) or not 1 <= len(layer) <= 64
                    or layer != layer.strip() or not layer.isprintable()):
                raise ValueError(f"{name} needs a printable layer name of up to 64 characters on an authored object.")
        if "finishes" in item:
            surfaces.validate_faces(item)
        if "materialSlots" in item:
            if new_world or item["kind"] != "Prop" or not isinstance(item.get("asset"), str) or item["asset"] not in ASSETS:
                raise ValueError("Material slots require a vineyard library prop.")
            furnishings.validate_slots(item["materialSlots"])
        if item["kind"] == "Trigger":
            if project["version"] < 2 or not valid_id(item.get("id")):
                raise ValueError(f"{name} needs a version 2 project and a stable trigger ID.")
            fields += ["length", "width", "height"]
            triggers.validate_trigger(item, new_world)
        if item["kind"] in ("Wall", "Crate", "Prop", "Room"):
            fields += ["length", "width", "height"]
            if item["kind"] == "Prop":
                if item.get("collision", "solid") not in ("solid", "mesh", "visual"):
                    raise ValueError(f"{name} needs a supported prop collision setting.")
                asset = item.get("asset")
                if not isinstance(asset, str) or (asset not in project.get("models", {}) and (new_world or asset not in ASSETS)):
                    raise ValueError(f"{name} needs a model from the project’s prop library.")
            if item["kind"] != "Prop" and (not isinstance(item.get("material"), str) or item["material"] not in MATERIALS):
                raise ValueError(f"{name} needs a material.")
        for key in fields:
            value = item.get(key)
            if type(value) not in (float, int) or abs(value) > 100000 or not math.isfinite(value):
                raise ValueError(f"{name} has an invalid {key}.")
            if key in ("length", "width", "height") and not 5 <= value <= 5000:
                raise ValueError(f"{name} {key} must be 5 to 5000 cm.")
        if "entrance" in item:
            entrance = item["entrance"]
            if (item["kind"] != "Room" or not isinstance(entrance, dict) or not valid_id(entrance.get("from"))
                    or entrance["from"] == item["id"] or entrance.get("style") not in ("Steps", "Ramp")
                    or type(entrance.get("run")) not in (int, float) or not 100 <= entrance["run"] <= 5000
                    or type(entrance.get("width")) not in (int, float) or not 130 <= entrance["width"] <= 1000):
                raise ValueError(f"{name} needs a lower room, steps or a ramp, width from 130 to 1000 cm and a run from 100 to 5000 cm.")
        if item["kind"] == "Room":
            if "ambient" in item and not lighting.rgb(item["ambient"]) or type(item.get("ceilingLight", True)) is not bool:
                raise ValueError(f"{name} needs a valid room ambient colour and ceiling light setting.")
            if "outdoor" in item and type(item["outdoor"]) is not bool:
                raise ValueError(f"{name} needs a valid outdoor courtyard toggle.")
            if "parapet" in item and type(item["parapet"]) is not bool:
                raise ValueError(f"{name} needs a valid courtyard parapet toggle.")
            if "windows" in item:
                wins = item["windows"]
                if not isinstance(wins, list) or len(wins) > 16:
                    raise ValueError(f"{name} can have up to 16 windows.")
                for w in wins:
                    side_val = w.get("side") if isinstance(w, dict) else None
                    valid_side = side_val in (0, 1, 2, 3) or (isinstance(side_val, str) and side_val.lower() in ("south", "east", "north", "west"))
                    if (not isinstance(w, dict) or not valid_side
                            or type(w.get("width", 140)) not in (int, float) or not 40 <= w.get("width", 140) <= 600
                            or type(w.get("height", 130)) not in (int, float) or not 40 <= w.get("height", 130) <= 400
                            or type(w.get("sill", 95)) not in (int, float) or not 0 <= w.get("sill", 95) <= 250):
                        raise ValueError(f"{name} has an invalid window opening definition.")
            if "zone" in item and item["zone"] not in ROOM_ZONES:
                raise ValueError(f"{name} needs a supported security zone ({', '.join(ROOM_ZONES)}).")
            if item["yaw"] != 0 or min(item["length"], item["width"]) < 200 or item["height"] < 210:
                raise ValueError(f"{name} needs axis-aligned walls, at least 2 m across and a ceiling at least 2.1 m high.")
        if item.get("opening") is not None:
            if project["version"] < 2:
                raise ValueError("Wall openings require project version 2.")
            validate_opening(item)
        if "stopActions" in item and (item["kind"] not in ("Guard", "Worker", "Target") or project["version"] != 2 or not item.get("route")):
            raise ValueError(f"{name} needs a patrol route for its stop actions.")
        if item["kind"] in ("Guard", "Worker", "Target"):
            if project["version"] < 2 and (item["kind"] == "Worker" or any(k in item for k in ("template", "pace", "patrolMode"))):
                raise ValueError("Actor templates and patrol settings require project version 2.")
            templates = ("guard_rifle", "guard_smg") if item["kind"] == "Guard" else ("worker",)
            if item["kind"] == "Target":
                templates = ("target_don", "target_son", "target_agent")
            if item.get("template", templates[0]) not in templates:
                raise ValueError(f"{name} needs a supported mission {item['kind'].lower()} template.")
            if item.get("pace", "walk") not in ("walk", "run") or item.get("patrolMode", "return") not in ("return", "loop"):
                raise ValueError(f"{name} needs a valid patrol pace and route mode.")
            sandbox.validate_actor_extras(item)
            route = item.get("route")
            if not isinstance(route, list) or len(route) > 64:
                raise ValueError(f"{name} can have up to 64 patrol points.")
            waypoints.validate(item.get("stopActions", {}), len(route) + 1)
            for p in route:
                if not isinstance(p, list) or len(p) != 3 or any(type(v) not in (float, int) or abs(v) > 100000 or not math.isfinite(v) for v in p):
                    raise ValueError(f"{name} has an invalid patrol point.")


def footprint(item):
    a = math.radians(item["yaw"])
    pts = []
    for u, v in ((-1, -1), (1, -1), (1, 1), (-1, 1)):
        dx, dz = u * item["length"] / 2, v * item["width"] / 2
        pts.append((item["x"] + dx * math.cos(a) - dz * math.sin(a),
                    item["z"] + dx * math.sin(a) + dz * math.cos(a)))
    return pts


def solid_mesh(builder, item, texture):
    base = footprint(item)
    vertices = []
    uv = []
    triangles = []
    corners = [(x - item["x"], y, z - item["z"]) for y in (0, item["height"]) for x, z in base]
    for face in ((0, 1, 2, 3), (7, 6, 5, 4), (0, 4, 5, 1), (1, 5, 6, 2), (2, 6, 7, 3), (3, 7, 4, 0)):
        start = len(vertices)
        face_points = [corners[i] for i in face]
        u = math.dist(face_points[0], face_points[1]) / 100
        v = math.dist(face_points[1], face_points[2]) / 100
        vertices.extend(face_points)
        uv.extend(((0, 0), (u, 0), (u, v), (0, v)))
        triangles.extend(((start, start + 1, start + 2), (start, start + 2, start + 3)))
    return prm.add_mesh(builder.prims, vertices, uv, triangles, colors=[(128, 128, 128, 128)] * 24,
                        texture_id=texture, coli_bits=SOLID_COLLISION)


def painted_solid(builder, part, parent, textures, sources):
    batches = {}
    for _, brush, points, uv in surfaces.solid_faces(part, parent):
        texture = textures[part["material"]]
        if brush:
            key = ("surface", brush["image"])
            if key not in textures:
                w, h, data = surfaces.pixels(key[1], sources)
                textures[key] = tex.add_texture(builder.textures, data, w, h, "Paint" + str(len(textures)), fmt="rgba32")
            texture = textures[key]
        positions, coords, triangles = batches.setdefault(texture, ([], [], []))
        start = len(positions)
        positions.extend((x - part["x"], y - part["y"], z - part["z"]) for x, y, z in points)
        coords.extend(uv)
        triangles.extend(((start, start+1, start+2), (start, start+2, start+3)))
    handles = [prm.add_mesh(builder.prims, p, uv, tri, colors=[(128, 128, 128, 128)] * len(p),
                            texture_id=t, coli_bits=SOLID_COLLISION) for t, (p, uv, tri) in batches.items()]
    prm.chain_bounds(builder.prims, handles)
    return prm.link(builder.prims, handles)


def texture_for(builder, material):
    rgb = MATERIALS[material]
    pixels = bytearray()
    for y in range(64):
        for x in range(64):
            shade = 1.0 + ((x * 13 + y * 7 + x * y) % 13 - 6) / 90
            if material == "Timber":
                shade -= 0.25 if y % 16 == 0 else 0.05 * math.sin(y + x / 16)
            elif y % 16 == 0 or (x + 16 * (y // 16)) % 32 == 0:
                shade *= 0.73
            pixels.extend(int(c * shade) for c in rgb)
            pixels.append(255)
    return tex.add_texture(builder.textures, pixels, 64, 64, "Editor" + material, fmt="rgba32")


def local_position(world, position):
    delta = [position[i] - world[12+i] for i in range(3)]
    return [sum(delta[i] * world[j*4+i] for i in range(3)) for j in range(3)]


def inverse_basis(world):
    return [world[2], world[6], world[10], world[1], world[5], world[9], world[0], world[4], world[8]]


def append_obstacles(builder, solids):
    pf = builder.g.pathfinder
    arrays = pf.arrays
    affected = {}
    if not solids:
        return
    surfaces = navigation_surfaces(builder.g.pathfinder)
    for item in solids:
        outline = footprint(item)
        index = len(arrays["static_obstacles"])
        arrays["static_obstacles"].append((len(arrays["vertices"]), 4))
        for x, z in outline:
            arrays["vertices"].append((x, z, item["y"], 0, 0))
        for i, poly in enumerate(surfaces):
            if max(p[1] for p in poly) < item["y"] - 50 or min(p[1] for p in poly) > item["y"] + item["height"]:
                continue
            if any(max(p[a] for p in poly) < min(q[b] for q in outline) or
                   min(p[a] for p in poly) > max(q[b] for q in outline) for a, b in ((0, 0), (2, 1))):
                continue
            affected.setdefault(i, []).append((index,))
    for i, extra in affected.items():
        comp = list(arrays["components"][i])
        original = arrays["static_obstacle_ids"][comp[8]:comp[8] + comp[2]]
        comp[8] = len(arrays["static_obstacle_ids"])
        comp[2] = len(original) + len(extra)
        if comp[2] > 255 or comp[8] > 32767:
            raise ValueError("Too many solid objects in this walkable region.")
        arrays["static_obstacle_ids"].extend(original + extra)
        arrays["components"][i] = tuple(comp)


def light_ref(entry):
    slot, remainder = divmod((entry & ~7) + 0x60, 0x70)
    if remainder:
        raise ValueError("Unexpected vineyard light reference.")
    return slot + 1


def light_offset(ref):
    return (ref - 1) * 0x70 - 0x60


def remap_lights(lists, remap):
    for light in lists:
        entries = []
        i = 0
        while i < len(light.entries):
            entry = light.entries[i]
            i += 1
            if entry & 2:
                last = light.entries[i]
                i += 1
                first_ref, last_ref = light_ref(entry), light_ref(last)
                new_refs = [remap[ref] for ref in range(first_ref, last_ref + 1)]
                if all(ref == new_refs[0] + k for k, ref in enumerate(new_refs)):
                    entries.extend((light_offset(new_refs[0]) | 2, light_offset(new_refs[-1]) | (last & 7)))
                else:
                    entries.extend(light_offset(ref) for ref in new_refs)
                    entries[-1] |= last & 7
            elif entry & ~7:
                entries.append(light_offset(remap[light_ref(entry)]) | (entry & 7))
            else:
                entries.append(entry)
        light.entries = entries


def compose(builder, project, report=None):
    b = builder
    nodes = scene.path_index(b.root)
    matrices = {id(n): world for n, world in world_matrices(b)}
    by_ref = {b.old_ref_of[id(n.compiled)]: n for n in nodes.values() if n.compiled}
    context = placement_context(b, nodes, matrices)
    result = check_placements(project, context)
    if report is not None:
        report.update(result)
        report["soundRooms"] = {key: by_ref[ref].name for key, ref in result["soundRooms"].items()}
    if result["issues"]:
        first = result["issues"][0]
        raise ValueError(f'{first["name"]}: {first["message"]}')
    textures = {}
    assets = {}
    additions = []
    actors = []
    solids = []
    original_offsets = b.old_oct.coli_tree_offsets()
    rugs = {source: (node, room) for source, node, room in prop_instances(b)}
    rugs.update({source: (node, room) for source, node, room in rug_instances(b)})
    moved_stock = False
    painted_slots = {int(slot) for item in project["objects"] for slot in item.get("materialSlots", {})}
    original_textures = tex.images(b.textures, painted_slots) if painted_slots else {}
    furniture_textures = {}
    mission_code = b.spec.get("level", "M01")
    script_only = ("Pickup", "Camera", "Trigger", "Light", "Sound")
    for number, item in enumerate(project["objects"], 1):
        if item["kind"] in script_only:
            continue
        name = f"Editor_{item['kind']}_{number}"
        pos = [item["x"], item["y"], item["z"]]
        if item["kind"] in sandbox.SANDBOX_KINDS:
            ref = room_at(context["roomBoxes"], item)
            if ref is None:
                continue
            parent = by_ref[ref]
            world = matrices[id(parent)]
            is_solid = item["kind"] in sandbox_meshes.SOLID_SANDBOX_KINDS
            c_bits = SOLID_COLLISION if is_solid else 0
            handle = sandbox_meshes.build_campaign_prim(b, item, textures, solid=is_solid, coli_bits=c_bits)
            if handle is None:
                continue
            values = dict(BoundingBox="BOUNDING_Static", Matrix=inverse_basis(world),
                          Position=local_position(world, pos), Prim=handle)
            node = b.new_node(name, "ZSTDOBJ", values, scene.GEOMCLASS_STDOBJ, 0x20000 | c_bits, handle)
            parent.children.append(node)
            wlo, whi = sandbox_meshes.entity_bounds_world(item)
            corners = [local_position(world, [x, y, z])
                       for x in (wlo[0], whi[0]) for y in (wlo[1], whi[1]) for z in (wlo[2], whi[2])]
            lo = tuple(min(p[i] for p in corners) for i in range(3))
            hi = tuple(max(p[i] for p in corners) for i in range(3))
            additions.append((parent, node, lo, hi))
            if is_solid:
                solids.append(dict(
                    name=item["name"], x=(wlo[0] + whi[0]) / 2, y=wlo[1], z=(wlo[2] + whi[2]) / 2,
                    yaw=0, length=max(40, whi[0] - wlo[0]), width=max(40, whi[2] - wlo[2]),
                    height=max(40, whi[1] - wlo[1]),
                ))
            continue
        if item["kind"] == "Mission prop":
            pair = rugs.get(item["source"])
            if pair is None:
                raise ValueError(f'{item["name"]} does not identify an editable mission prop.')
            moved_stock |= move_rug(b, item, *pair, matrices)
            continue
        if item["kind"] == "Mission door":
            moved_stock |= doors.move_stock_door(b, item, nodes, matrices)
            continue
        if item["kind"] == "Mission guard":
            path = item["source"]
            node = nodes.get(path)
            if node is None or not is_guard(path, node, mission_code):
                raise ValueError(f'{item["name"]} does not identify a campaign actor.')
            parent = nodes[path.rsplit("\\", 1)[0]]
            world = matrices[id(parent)]
            scene.set_prop(node.geom.object, "Position", local_position(world, pos))
            parent_yaw = math.degrees(math.atan2(world[2], world[0]))
            scene.set_prop(node.geom.object, "Matrix", scene.yaw_matrix(item["yaw"] - parent_yaw))
            continue
        if item["kind"] in ("Guard", "Worker"):
            template = item.get("template", "guard_rifle" if item["kind"] == "Guard" else "worker")
            if template not in b.spec["templates"]:
                raise ValueError(f"{item['name']}: this mission has no {template} template.")
            actor = dict(name=name, template=b.spec["templates"][template], position=pos, yaw=item["yaw"])
            if item["kind"] == "Guard" and "guard_quarters" in b.spec["templates"]:
                actor["script"] = dict(imports=dict(quarters=b.spec["templates"]["guard_quarters"], registersWithQuarters=0))
            route = result["routes"].get(str(number - 1))
            if route:
                loop = item.get("patrolMode") == "loop"
                actor["route"] = dict(points=route[:-1] if loop else route, type="LOOPING" if loop else "PINGPONG",
                                      run=item.get("pace") == "run")
                if item.get("stopActions"):
                    actor["route"]["actions"] = waypoints.compiled_actions(item, result["routeStops"][str(number - 1)])
            actors.append(actor)
            continue
        parent = by_ref[room_at(context["roomBoxes"], item)]
        world = matrices[id(parent)]
        for suffix, part in wall_parts(item):
            pos = [part["x"], part["y"], part["z"]]
            collision_bits = 0 if part.get("collision") == "visual" and part["kind"] == "Prop" else SOLID_COLLISION
            if part["kind"] == "Prop" and part["asset"] in project.get("models", {}):
                asset = part["asset"]
                if asset not in assets:
                    assets[asset] = imported.embedded_model(project, asset)
                handle = imported.campaign_mesh(b, assets[asset], project["models"][asset], part, textures, collision_bits)
            elif part["kind"] == "Prop":
                asset = part["asset"]
                if asset not in assets:
                    assets[asset] = read_asset(b, asset, include_collision=True)
                size, parts = assets[asset]
                replacements = {}
                for slot, brush in part.get("materialSlots", {}).items():
                    if int(slot) not in original_textures:
                        raise ValueError(f"{part['name']} has a texture slot missing from the disc.")
                    replacements[int(slot)] = furnishings.texture_handle(b, int(slot), brush, project.get("surfaceSources", {}),
                                                                         original_textures, furniture_textures)
                handle = place_mesh(b.prims, size, parts, part, replacements, collision_bits)
            else:
                if part["material"] not in textures:
                    textures[part["material"]] = texture_for(b, part["material"])
                handle = painted_solid(b, part, item, textures, project.get("surfaceSources", {})) if item.get("finishes") else solid_mesh(b, part, textures[part["material"]])
            values = dict(BoundingBox="BOUNDING_Static", Matrix=inverse_basis(world),
                          Position=local_position(world, pos), Prim=handle)
            node = b.new_node(name + suffix, "ZSTDOBJ", values, scene.GEOMCLASS_STDOBJ, 0x20000 | collision_bits, handle)
            parent.children.append(node)
            outline = footprint(part)
            corners = [local_position(world, [x, y, z]) for x, z in outline for y in (pos[1], pos[1] + part["height"])]
            lo = tuple(min(p[i] for p in corners) for i in range(3))
            hi = tuple(max(p[i] for p in corners) for i in range(3))
            additions.append((parent, node, lo, hi))
            if blocks_navigation(part):
                solids.append(part)

    door_handles = set()
    crossings = []
    for door in doors.fitted(project):
        ref = room_at(context["roomBoxes"], door["center"])
        if ref is None:
            raise ValueError(f"{door['label']} needs a room for its door.")
        parent = by_ref[ref]
        world = matrices[id(parent)]
        pos = local_position(world, door["position"])
        node = b.clone(nodes[doors.PANELS[door["settings"]["panel"]]], door["name"])
        parent_yaw = math.degrees(math.atan2(world[2], world[0]))
        scene.set_prop(node.geom.object, "Position", pos)
        scene.set_prop(node.geom.object, "Matrix", scene.yaw_matrix(door["yaw"] - parent_yaw))
        event = next(c for c in node.geom.controllers if c.name == "SingleDoor")
        for key, value in doors.controller(door["settings"]).items():
            scene.set_prop(event.object, key, value)
        parent.children.append(node)
        door_handles.add(node.compiled.prim)
        crossings.append(dict(center=[door["center"][k] for k in ("x", "y", "z")], yaw=door["yaw"],
                              controller=node.compiled.geom_nr, name=door["label"]))
        lo = (pos[0] - 100, pos[1], pos[2] - 100)
        hi = (pos[0] + 100, pos[1] + 230, pos[2] + 100)
        additions.append((parent, node, lo, hi))

    if not additions and not actors and all(item["kind"] in (*script_only, "Mission prop", "Mission door", *sandbox.SANDBOX_KINDS) for item in project["objects"]):
        if not moved_stock:
            return {}
        update_collision_offsets(b, original_offsets, b.old_oct.coli_tree_offsets())
        return dict(PRP=prp.write(b.p), GMS=gms.write(b.g), OCT=octree.write(b.old_oct), PRM=prm.write(b.prims))
    b.spec.update(actors=actors, level_group="EditorPatrols")
    b.templates = {p.lower(): nodes[p.lower()] for p in b.spec["templates"].values() if p.lower() in nodes}
    b.add_level_objects()
    if crossings:
        from tools.port.editor.campaign_nav import fit_doors
        fit_doors(b.g.pathfinder, crossings, solids)
    append_obstacles(b, solids)
    old_lists = b.g.light_table.lists
    environments = b.g.room_environments
    lights = [(c, c.light_list) for c in b.g.geoms]
    counts = b.g.geom_type_counts
    scene.layout_gms(b.g, b.root)
    extra = Counter(c.geom_type for c in b.g.geoms if id(c) not in b.old_ref_of)
    b.g.geom_type_counts = [(t, count + extra.pop(t, 0), n) for t, count, n in counts]
    b.g.geom_type_counts.extend((t, n, 0) for t, n in extra.items())
    b.g.geom_type_counts.sort()
    b.g.room_environments = environments
    b.g.light_table.lists = old_lists
    refs = dict(zip((id(c) for c in b.g.geoms), scene.simulate_refs(b.g)))
    remap = {old: refs[k] for k, old in b.old_ref_of.items()}
    remap[1] = 1
    for c, light in lights:
        c.light_list = light
    remap_lights(old_lists, remap)
    problems = gms.check(b.g)
    if problems:
        raise ValueError(", ".join(problems))
    out = {}
    for ext, tree in (("RMC", b.old_rmc), ("RMI", b.old_rmi)):
        for box in tree.boxes:
            box.room = remap[box.room]
            if box.bound:
                box.bound = remap[box.bound]
        out[ext] = rooms.write(tree)
    for group in b.old_oct.groups:
        for tree in group:
            if tree:
                for obj in tree.objects:
                    obj.id = remap[obj.id]
    colliders = []
    for parent, node, lo, hi in additions:
        group = b.old_block_of[id(parent)]
        tree = group[0]
        if tree:
            qlo, qhi = octree.quantise_bounds(tree.origin, tree.scale, lo, hi)
            if min(qlo) <= 0 or max(qhi) >= 65535:
                raise ValueError(f"{node.name} extends outside {parent.name}'s collision bounds.")
            objects = tree.objects + [octree.TreeObject(refs[id(node.compiled)], qlo, qhi)]
            group[0] = octree.build_nodes(tree.origin, tree.scale, objects)
        else:
            group[0] = octree.build_bound_tree([(refs[id(node.compiled)], lo, hi)])
        if node.compiled.prim in door_handles:
            continue
        chain = scene.strips_of_prim(b.prims, node.compiled.prim)
        if not chain:
            continue
        colliders.append(node)
        strips, collision = octree.build_coli_tree_for_chain(chain, len(b.old_oct.substrips))
        b.old_oct.substrips.extend(strips)
        b.old_oct.coli_trees.append(octree.ColiTree(collision))
    new_offsets = b.old_oct.coli_tree_offsets()
    update_collision_offsets(b, original_offsets, new_offsets)
    for node, offset in zip(colliders, new_offsets[len(original_offsets):]):
        handle = node.compiled.prim
        rec = prm.record(b.prims, handle)
        rec["lColiId"] = offset + 5
        prm.set_record(b.prims, handle, rec)
    b.p.root = scene.rebuild_prp(b.root)
    out.update(GMS=gms.write(b.g), PRP=prp.write(b.p), BUF=bytes(b.buf), PRM=prm.write(b.prims),
               OCT=octree.write(b.old_oct), TEX=tex.write(b.textures))
    return out


def update_collision_offsets(builder, original, offsets):
    moved = {old + 5: new + 5 for old, new in zip(original, offsets) if old != new}
    if moved:
        for handle in scene.prm_dump.classify(prm.as_dump(builder.prims))[0]:
            record = prm.record(builder.prims, handle)
            if record.get("lColiId") in moved:
                record["lColiId"] = moved[record["lColiId"]]
                prm.set_record(builder.prims, handle, record)


def build(iso, project, folder, start=None, release=None, report=None):
    validate(project)
    mission = project.get("mission", "M01")
    if project.get("base") and project["base"]["sha256"] != disc_signature(iso, mission):
        raise ValueError("The mission archive on this disc differs from the project's base revision.")
    if project.get("mode") == "new-world":
        from tools.port.editor.gallery import build_gallery
        return build_gallery(iso, project, folder, start, report)
    b = read_scene(iso, mission)
    out = dict(b.raw)
    if start is not None:
        if len(start) != 3 or not all(math.isfinite(v) for v in start):
            raise ValueError("Choose a finite playtest position.")
        height = floor_at(b.g.pathfinder.arrays, *start)
        if height is None or abs(height - start[1]) > 90:
            raise ValueError("Choose a playtest start on the walkable floor.")
        pos = [start[0], height, start[2]]
        for item in project["objects"]:
            if blocks_navigation(item) and any(cuts(part, pos, pos) for _, part in wall_parts(item)):
                raise ValueError(f'The playtest start is inside {item["name"]}.')
        b.spec["start"] = dict(groups=b.spec["start_groups"], position=pos)
        b.move_hero()
        out["PRP"] = prp.write(b.p)
    if project.get("doorOverrides"):
        nodes = scene.path_index(b.root)
        matrices = {id(n): matrix for n, matrix in world_matrices(b)}
        doors.apply_overrides(nodes, doors.stock_doors(nodes, matrices), project["doorOverrides"])
        out["PRP"] = prp.write(b.p)
    if project.get("roomAccess") and set_access(b, project["roomAccess"]):
        out["PRP"] = prp.write(b.p)
    if project.get("roomZones") and set_room_zones(b, project["roomZones"]):
        out["PRP"] = prp.write(b.p)
    if report is None:
        report = {}
    furniture = None
    if project.get("stockFinishes"):
        furniture = furnishings.inventory(b, {id(n): matrix for n, matrix in world_matrices(b)})
    if project["objects"]:
        out.update(compose(b, project, report))
    if furniture is not None:
        out.update(furnishings.apply(b, project, furniture))
    names = release or missions.default_playtest_names(mission)
    slot = names.get("mission_slot", mission)
    manifest = dict(schema_version=1, id=names["mod_id"], name=names["title"], version="1.0",
                    category="level", levels=[dict(id=names["level_id"], title=names["title"],
                                                  mission_slot=slot, base_scene=names["scene"])])
    if triggers.needs_script(project):
        relative = triggers.script_path(names["level_id"])
        manifest["levels"][0]["mission"] = relative
        script = folder / relative
        script.parent.mkdir(parents=True, exist_ok=True)
        sound.write_clips(project, script.parent / "sounds")
        script.write_bytes(triggers.trigger_script(project, level_id=names["level_id"], rooms=report.get("soundRooms", {})).encode())
    b.spec.update(mod=dict(manifest=manifest), scene=dict(archive=names["archive"]))
    scene.write_mod(b.spec, out, b.members, b.loose, b.spec["base"]["scene"], "Scenes/" + names["scene"], folder, [])
