import json
import math
import re
import shutil
import tempfile
from pathlib import Path

from tools.port.editor import blockout, doors, imported, lighting, sound, surfaces, triggers
from tools.port.editor.architecture import blocks_navigation, wall_parts
from tools.port.editor.project import authoring_project, release_names, valid_id, valid_title
from tools.port.scene import glb, gltf_level, navmesh, waypoints
from tools.port.scene.examples.gallery_contract import make_recipe

TEMPLATE = "gallery-v1"
ACTORS = {"guard_patrol": ("Guard", "guard_rifle"), "guard_hallway": ("Guard", "guard_smg"),
          "worker": ("Worker", "worker"), "target_don": ("Target", "target_don"),
          "target_son": ("Target", "target_son"), "target_agent": ("Target", "target_agent")}
PRESETS = {template: key for key, (_, template) in ACTORS.items()}
STOCK_TARGETS = {"Don": "target_don", "DonSon": "target_son", "Broker": "target_agent"}


def model_file(path):
    make_recipe.showcase.build(path, make_recipe.EXTRA_ACTORS, make_recipe.EXTRA_EMPTIES,
                               generator="tools/port/scene/examples/gallery_contract/make_recipe.py")


def read_recipe():
    return json.loads((make_recipe.HERE / "level.json").read_bytes())


def make_project():
    with tempfile.TemporaryDirectory() as tmp:
        model = Path(tmp) / "gallery.glb"
        model_file(model)
        level = gltf_level.read_level(model)
    recipe = read_recipe()
    objectives = {target["actor"]: target for target in recipe["mission"]["targets"]}
    objects = []
    for name, actor in level.actors.items():
        kind, template = ACTORS[actor["extras"]["type"]]
        x, y, z = actor["position"]
        points = level.routes.get(name, {})
        stops = [list(points[k][0]) for k in sorted(points)]
        if stops and stops[0] == list(actor["position"]):
            stops.pop(0)
        item = dict(kind=kind, name=name, actorKey=name, x=x, y=y, z=z, yaw=actor["yaw"], template=template,
                    route=stops, patrolMode="loop" if actor["extras"].get("route") == "LOOPING" else "return",
                    pace="run" if actor["extras"].get("run") else "walk")
        if kind == "Target":
            item.update(name=objectives[name]["who"], objective=objectives[name]["objective"], detail=objectives[name]["detail"])
        objects.append(item)
    for kind, (position, yaw) in (("Start", level.empties[recipe["start_from"]]), ("Exit", level.objects["Exit"][:2])):
        item = dict(kind=kind, name="Player start" if kind == "Start" else "Storeroom exit", yaw=yaw,
                    x=position[0], y=position[1], z=position[2])
        if kind == "Exit":
            item.update(objective=recipe["mission"]["exit_objective"]["objective"], detail=recipe["mission"]["exit_objective"]["detail"])
        objects.append(item)
    project = dict(mission="M01", mode="new-world", template=TEMPLATE, objects=objects, briefing=recipe["mission"]["briefing"])
    return authoring_project(project, recipe["title"], True)


def mission_text(value, limit):
    return isinstance(value, str) and bool(value.strip()) and value.isprintable() and len(value.encode("utf-8", errors="surrogatepass")) <= limit


def validate_mission(project):
    if project["version"] != 2 or project.get("template") not in (TEMPLATE, blockout.TEMPLATE) or not valid_id(project.get("projectId")) or not valid_title(project.get("title")):
        raise ValueError("Choose a version 2 custom mission with a project ID and title.")
    briefing = project.get("briefing")
    if not isinstance(briefing, list) or not 1 <= len(briefing) <= 12 or any(not mission_text(line, 800) for line in briefing):
        raise ValueError("Write 1 to 12 briefing paragraphs of up to 800 bytes each.")
    kinds = []
    actors = set()
    targets = 0
    for item in project["objects"]:
        if not isinstance(item, dict) or not valid_id(item.get("id")):
            raise ValueError("Every Gallery object needs its editor ID.")
        kind = item.get("kind")
        kinds.append(kind)
        if kind in ("Guard", "Worker", "Target"):
            key = actor_name(item)
            if not isinstance(key, str) or not re.fullmatch("[A-Za-z][A-Za-z0-9_]{0,44}", key) or key.casefold() in actors:
                raise ValueError("Each Gallery actor needs a unique scene name.")
            actors.add(key.casefold())
        if kind == "Target":
            targets += 1
            if item.get("template") not in STOCK_TARGETS.values():
                raise ValueError("Choose a supported target character.")
        if kind in ("Target", "Exit") and (not mission_text(item.get("objective"), 180) or not mission_text(item.get("detail"), 800)):
            raise ValueError("Give each target and exit an objective and a description.")
    if project["template"] == blockout.TEMPLATE and not 1 <= kinds.count("Room") <= 32:
        raise ValueError("Use one to 32 rooms in the blockout.")
    if kinds.count("Start") != 1 or kinds.count("Exit") != 1:
        raise ValueError("Keep one player start and one exit.")
    if targets + sum(o.get("effect") in triggers.OBJECTIVES for o in project["objects"] if o["kind"] == "Trigger") + 1 > 8:
        raise ValueError("Use up to eight objectives including the targets and exit.")
    if not 1 <= targets <= 4:
        raise ValueError("The Gallery briefing has space for one to four targets.")


def actor_name(item):
    return item.get("actorKey") or "Actor_" + item["id"]


def scene_writer(model):
    writer = glb.GltfWriter()
    writer.doc.update(model.json)
    writer.lights = list(model.lights())
    writer.bin = bytearray(model.buffers[0])
    return writer


def recipe_map(level):
    from tools.port.editor.missions import discover_floors
    from tools.port.editor.variant import navigation_links, navigation_surfaces
    pf, _ = navmesh.build(level.nav)
    data = {k: pf.arrays[k] for k in ("graphs", "split_trees", "height_trees", "plane_equations", "components")}
    boxes = []
    for name, room in level.rooms.items():
        lo, hi = room["lo"], room["hi"]
        boxes.append((math.prod(b - a for a, b in zip(lo, hi)), name, lo, hi))
    sorted_boxes = sorted(boxes)
    return dict(data, actors=[], props=[], catalog=[], roomBoxes=sorted_boxes, roomNames={n: n for n in level.rooms},
                floors=discover_floors(sorted_boxes),
                navigationLinks=navigation_links(pf.arrays), surfaces=navigation_surfaces(pf),
                start=level.empties[read_recipe()["start_from"]][0])


def prepare_gallery(directory, project=None):
    directory.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=directory) as tmp:
        root = Path(tmp)
        model = root / "source.glb"
        rooms = project and project.get("template") == blockout.TEMPLATE
        if rooms:
            blockout.make_model(model, project)
        else:
            model_file(model)
        level = gltf_level.read_level(model)
        mission = recipe_map(level)
        if not rooms:
            mission["presetLights"] = lighting.template_rows(level, read_recipe().get("light_scale", 50))
        if rooms:
            room_items = [r for r in project["objects"] if r["kind"] == "Room"]
            mission["roomNames"] = {blockout.key(r): r["name"] for r in room_items}
            mission["doorways"] = blockout.connections(room_items)
            start = next(o for o in project["objects"] if o["kind"] == "Start")
            mission["start"] = [start["x"], start["y"], start["z"]]
        writer = scene_writer(level.gltf)
        names = {m["name"] for m in level.meshes}
        visible = [i for i, node in enumerate(writer.doc["nodes"]) if node.get("name") in names]
        writer.doc["scenes"][0]["nodes"] = [len(writer.doc["nodes"])]
        writer.doc["nodes"].append(dict(name="Gallery", scale=[100, 100, 100], children=visible))
        for filename in ("enclosed.glb", "world.glb"):
            if filename == "world.glb":
                ceilings = {i for i, material in enumerate(writer.doc["materials"]) if surfaces.ceiling_material(material)}
                for mesh in writer.doc["meshes"]:
                    mesh["primitives"] = [p for p in mesh["primitives"] if p.get("material") not in ceilings]
            world = root / filename
            writer.write(world)
            world.replace(directory / filename)
    return json.dumps(mission), directory / "world.glb"


def gltf_position(p):
    return [p[0] / 100, p[1] / 100, -p[2] / 100]


def set_marker(writer, name, point, yaw, extras=None):
    angle = math.radians(yaw - 180) / 2
    writer.add_node(name, translation=gltf_position(point), rotation=(0, math.sin(angle), 0, math.cos(angle)), extras=extras)


def add_solid(writer, item, materials, parent=None, sources=None):
    from tools.port.editor.variant import MATERIALS, footprint
    material = item["material"]
    if material not in materials:
        color = [v / 255 for v in MATERIALS[material]]
        materials[material] = writer.add_material(material, colour=(*color, 1.0))
    if item.get("finishes"):
        batches = {}
        for face, brush, points, uv in surfaces.solid_faces(item, parent or item):
            mat = surfaces.material(writer, materials, brush, sources or {}) if brush else materials[material]
            positions, coords, triangles = batches.setdefault(mat, ([], [], []))
            first = len(positions)
            positions.extend(gltf_position(p) for p in points)
            coords.extend(uv)
            triangles.extend(((first, first+2, first+1), (first, first+3, first+2)))
        mesh = writer.add_mesh(item["name"], [(mat, p, None, uv, tri) for mat, (p, uv, tri) in batches.items()])
        writer.add_node("Solid_" + item["id"], mesh=mesh)
        return
    corners = [gltf_position((x, item["y"] + h, z)) for h in (0, item["height"]) for x, z in footprint(item)]
    points, uv, triangles = [], [], []
    for face in ((0, 3, 2, 1), (4, 5, 6, 7), (0, 1, 5, 4), (1, 2, 6, 5), (2, 3, 7, 6), (3, 0, 4, 7)):
        first = len(points)
        points.extend(corners[i] for i in face)
        uv.extend(((0, 0), (1, 0), (1, 1), (0, 1)))
        triangles.extend(((first, first + 1, first + 2), (first, first + 2, first + 3)))
    mesh = writer.add_mesh(item["name"], [(materials[material], points, None, uv, triangles)])
    writer.add_node("Solid_" + item["id"], mesh=mesh)


def add_static_objects(writer, project):
    materials = {}
    models = {}
    solids = []
    for item in project["objects"]:
        kind = item["kind"]
        point = [item[k] for k in ("x", "y", "z")]
        if kind == "Prop":
            asset = item["asset"]
            if asset not in models:
                model = imported.embedded_model(project, asset)
                models[asset] = (imported.write_mesh(writer, model, asset), model["size"])
            mesh, size = models[asset]
            scale = [item[k] / extent for k, extent in zip(("length", "height", "width"), size)]
            angle = math.radians(item["yaw"]) / 2
            writer.add_node("Prop_" + item["id"], mesh=mesh, translation=gltf_position(point), scale=scale,
                            rotation=(0, math.sin(angle), 0, math.cos(angle)), extras=dict(collide=item.get("collision") != "visual"))
            if blocks_navigation(item):
                solids.append(item)
        elif kind in ("Wall", "Crate"):
            for suffix, part in wall_parts(item):
                add_solid(writer, dict(part, id=item["id"] + suffix), materials, item, project.get("surfaceSources", {}))
                solids.append(part)
    from tools.port.editor import sandbox_meshes
    solids.extend(sandbox_meshes.add_gltf_sandbox_meshes(writer, project, materials))
    return solids


def write_recipe(project, out, start=None, report=None, starter=None):
    from tools.port.editor.diagnostics import check_placements
    from tools.port.editor.variant import validate
    validate(project)
    if starter:
        shutil.copytree(starter, out)
    else:
        make_recipe.main([out])
    names = release_names(project)
    code = names["code"]
    level_id = names["level_id"]
    level_dir = out / "levels" / level_id
    (out / "levels" / make_recipe.LEVEL).rename(level_dir)
    recipe = read_recipe()
    model_path = level_dir / recipe["model"]
    rooms = project["template"] == blockout.TEMPLATE
    if rooms:
        blockout.make_model(model_path, project)
        blockout.write_map(level_dir / recipe["map"]["image"], project["objects"])
        recipe["map"]["title"] = project["title"]
        recipe["mission"]["location"] = dict(brief=project["title"], detail="A custom mission.", time="")
        hints = project.get("intelHints") or ["Check the briefing for the objectives and reach the marked exit."]
        recipe["mission"]["hints"] = list(hints)
    level = gltf_level.read_level(model_path)
    mission = recipe_map(level)
    if start is not None:
        if len(start) != 3 or any(type(n) not in (float, int) or not math.isfinite(n) for n in start):
            raise ValueError("Choose a finite point on the walkable floor.")
        objects = [dict(item, x=start[0], y=start[1], z=start[2]) if item["kind"] == "Start" else item
                   for item in project["objects"]]
        project = dict(project, objects=objects)
    result = check_placements(project, mission)
    if result["issues"]:
        raise ValueError("\n".join(row["name"] + ": " + row["message"] for row in result["issues"]))
    if report is not None:
        report.update(result)
    writer = scene_writer(level.gltf)
    nodes = writer.doc["nodes"]
    roots = writer.doc["scenes"][0]["nodes"]
    replaced = {recipe["start_from"], "object_Exit"}
    roots[:] = [i for i in roots if nodes[i]["name"] not in replaced and not nodes[i]["name"].startswith(("actor_", "route_"))]
    targets = {STOCK_TARGETS[t["actor"]]: t for t in recipe["mission"]["targets"]}
    recipe["mission"]["targets"] = []
    for index, item in enumerate(project["objects"]):
        point = [item[k] for k in ("x", "y", "z")]
        kind = item["kind"]
        if kind == "Start":
            set_marker(writer, recipe["start_from"], point, item["yaw"])
        elif kind == "Exit":
            set_marker(writer, "object_Exit", point, item["yaw"])
            recipe["mission"]["exit_objective"].update(who=item["name"], objective=item["objective"], detail=item["detail"])
        elif kind in ("Guard", "Worker", "Target"):
            name = actor_name(item)
            preset = item.get("template", "worker" if kind == "Worker" else "guard_rifle")
            extras = dict(type=PRESETS[preset], route="LOOPING" if item.get("patrolMode") == "loop" else "PINGPONG",
                          run=item.get("pace") == "run")
            set_marker(writer, "actor_" + name, point, item["yaw"], extras)
            route = result["routes"].get(str(index), [])
            if extras["route"] == "LOOPING" and route:
                route = route[:-1]
            actions = waypoints.compiled_actions(item, result["routeStops"].get(str(index), []))
            for number, position in enumerate(route, 1):
                action = actions.get(str(number - 1))
                set_marker(writer, f"route_{name}_{number}", position, action.get("yaw", 180) if action else 180,
                           dict(stop_action=action) if action else None)
            if kind == "Target":
                target = dict(targets[preset], actor=name, who=item["name"], objective=item["objective"], detail=item["detail"])
                recipe["mission"]["targets"].append(target)
    solids = add_static_objects(writer, project)
    lighting.write_lights(writer, project, recipe.get("light_scale", 50))
    panels = doors.fitted(project)
    if panels:
        from tools.port.editor.diagnostics import room_at
        for door in panels:
            room = door.get("room") or room_at(mission["roomBoxes"], door["center"])
            if room is None:
                raise ValueError(f"{door['label']} needs a room for its door.")
            recipe.setdefault("objects", []).append(doors.recipe_object(door, room))
    if solids:
        from tools.port.editor.walkable import cut_floors
        roots[:] = [i for i in roots if not nodes[i]["name"].startswith("nav_")]
        tris = cut_floors(level.nav, solids)
        if not tris:
            raise ValueError("The Gallery needs some walkable floor after building its walls.")
        points, faces = navmesh.weld(tris)
        mesh = writer.add_mesh("Navigation", [(None, [gltf_position(p) for p in points], None, None,
                                               [(a, c, b) for a, b, c in faces])])
        writer.add_node("nav_Editor", mesh=mesh)
    writer.doc["nodes"] = [nodes[i] for i in roots]
    writer.doc["scenes"][0]["nodes"] = list(range(len(roots)))
    writer.write(model_path)
    recipe.update(id=level_id, scene_code=code, title=project["title"])
    recipe["mission"]["briefing"] = project["briefing"]
    target_names = [t["actor"] for t in recipe["mission"]["targets"]]
    if rooms:
        first = recipe["mission"]["targets"][0]
        recipe["news"]["mission_data"].update(location=project["title"], innocent="civilian", innocents="civilians",
                                             target1_picture_text=first["who"], target1_background=[first["detail"]])
    goals = triggers.objective_rows(project)
    if goals:
        recipe["mission"]["extra_objectives"] = goals
    if rooms or target_names != list(STOCK_TARGETS) or goals:
        from tools.port.editor.mission_logic import write_logic
        write_logic(level_dir / recipe["mission"]["script"], target_names, not rooms, goals, any(g["type"] == "R" for g in goals))
    recipe["mission"].setdefault("sounds", []).extend(sound.write_clips(project, level_dir / "sounds"))
    if triggers.needs_script(project):
        for item in triggers.volumes(project):
            if item.get("effect") == "fail":
                recipe["mission"].setdefault("strings", {})[triggers.failure_key(project, item)] = item["message"]
        with (level_dir / recipe["mission"]["script"]).open("ab") as script:
            script.write(b"\n" + triggers.trigger_script(project, bool(goals), level_id, result["soundRooms"]).encode())
    (level_dir / "level.json").write_bytes((json.dumps(recipe, indent=2, ensure_ascii=False) + "\n").encode())
    path = out / "mod.json"
    manifest = json.loads(path.read_bytes())
    manifest.update(id=names["mod_id"], name=project["title"], description=project["briefing"][0])
    manifest["levels"][0].update(id=level_id, title=project["title"], scene_code=code, base_scene=f"{code}/{code}_main",
                                 recipe=f"levels/{level_id}/level.json", briefing=project["briefing"][0])
    path.write_bytes((json.dumps(manifest, indent=2, ensure_ascii=False) + "\n").encode())


def build_gallery(iso, project, folder, start=None, report=None):
    from tools.port.scene import build_level
    with tempfile.TemporaryDirectory(prefix="openblood-gallery-") as tmp:
        source = Path(tmp) / "recipe"
        starter = Path(__file__).with_name("starter")
        write_recipe(project, source, start, report, starter if starter.is_dir() else None)
        built = Path(tmp) / "built"
        build_level.build(source, iso, built, [])
        folder.mkdir(parents=True, exist_ok=True)
        for name in ("levels", "raw"):
            shutil.move(built / name, folder / name)
        manifest = json.loads((built / "mod.json").read_bytes())
        manifest["levels"][0].pop("recipe")
        (folder / "mod.json").write_bytes((json.dumps(manifest, indent=2, ensure_ascii=False) + "\n").encode())


def gallery_map(project=None):
    with tempfile.TemporaryDirectory() as tmp:
        model = Path(tmp) / "gallery.glb"
        if project and project["template"] == blockout.TEMPLATE:
            blockout.make_model(model, project)
        else:
            model_file(model)
        return recipe_map(gltf_level.read_level(model))


def export_recipe(project, target):
    if project.get("mode") != "new-world":
        raise ValueError("Choose a new-world project to export a level recipe.")
    target = Path(target).resolve()
    if target.exists():
        raise ValueError("Choose a new directory for the editable level recipe.")
    target.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=target.parent) as tmp:
        root = Path(tmp) / "recipe"
        starter = Path(__file__).with_name("starter")
        write_recipe(project, root, starter=starter if starter.is_dir() else None)
        root.rename(target)
