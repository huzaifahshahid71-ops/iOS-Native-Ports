import math

from tools.port.editor.project import valid_id

BASE = r"root\m01/m01_characters.zip\m01/m01_locations.zip\m01/m01_loc_inside.zip\m01/m01_loc_ins_druglab.zip\m01_druglab_staircase_b101"
PANELS = {"Cellar panel": BASE + r"\ho_doorsc_01", "Hacienda panel": BASE + r"\ho_doorsa_01"}
STATES = {"Closed": "IDS_CLOSED", "Open": "IDS_OPEN", "Locked": "IDS_LOCKED"}
SWINGS = {"Away from operator": "AWAY", "Toward operator": "TOWARDS", "Inward": "_IN", "Outward": "_OUT"}
PICKS = {"None": "IMPOSSIBLE", "Easy": "EASY", "Hard": "HARD"}


def validate_state(door, name):
    if (not isinstance(door, dict) or door.get("initial") not in tuple(STATES) or door.get("swing") not in tuple(SWINGS)
            or door.get("pick") not in tuple(PICKS) or not isinstance(door.get("autoClose"), bool)):
        raise ValueError(f"{name} needs a swing direction, initial state and lock settings.")


def validate_panel(door, name):
    validate_state(door, name)
    if door.get("panel") not in tuple(PANELS) or door.get("hinge") not in ("Left", "Right"):
        raise ValueError(f"{name} needs a panel and a hinge side.")


def source_path(path):
    return isinstance(path, str) and path.startswith('ROOT\\') and len(path) <= 1024 and path.isprintable()


def validate_overrides(project):
    rows = project.get("doorOverrides", {})
    if (not isinstance(rows, dict) or len(rows) > 100 or
            rows and (project["version"] != 2 or project.get("mode") == "new-world")):
        raise ValueError("Use vineyard door settings in a version 2 campaign project.")
    for path, door in rows.items():
        if not source_path(path):
            raise ValueError("Choose a vineyard door from the scene.")
        validate_state(door, path.rsplit('\\', 1)[-1])


def _enclosing_room(builder, nodes, path):
    cur = path.rsplit("\\", 1)[0] if "\\" in path else ""
    while cur:
        node = nodes.get(cur.lower())
        if node is not None and id(node) in builder.old_block_of and builder.old_block_of[id(node)][0]:
            return node
        if "\\" not in cur:
            break
        cur = cur.rsplit("\\", 1)[0]
    return None


def _door_visual_leaves(node):
    from tools.port.scene import build_scene as scene
    if scene.class_of(node) == "ZSTDOBJ" and node.compiled:
        return [node]
    return [c for c in node.children if scene.class_of(c) == "ZSTDOBJ" and c.compiled]


def stock_doors(nodes, matrices, builder=None):
    from tools.port.scene import build_scene as scene
    from tools.port.scene import oct as octree
    result = []
    paths = scene.node_paths(nodes["root"])
    for path, node in nodes.items():
        if not node.compiled:
            continue
        event = next((c for c in node.geom.controllers if c.name in ("SingleDoor", "MultiDoor")), None)
        if not event:
            continue
        properties = {}
        for key, field, values in (("initial", "InitialState", STATES), ("swing", "m_eOpenDirection", SWINGS), ("pick", "m_eLockPickable", PICKS)):
            prop = scene.get_prop(event.object, field)
            properties[key] = next((k for k, v in values.items() if prop and v == prop.value), None)
        auto = scene.get_prop(event.object, "AutoClose")
        if auto is None or not all(properties.values()):
            continue
        properties["autoClose"] = auto.value
        matrix = matrices[id(node)]
        full_path = paths[id(node)]
        room_node = _enclosing_room(builder, nodes, full_path) if builder is not None else nodes[path.rsplit('\\', 1)[0]]
        room = room_node.name if room_node is not None else nodes[path.rsplit('\\', 1)[0]].name
        bounds = None
        if builder is not None and room_node is not None:
            tree = builder.old_block_of[id(room_node)][0]
            by_id = {o.id: o for o in tree.objects} if tree else {}
            leaf_boxes = []
            for leaf in _door_visual_leaves(node):
                ref = builder.old_ref_of.get(id(leaf.compiled))
                obj = by_id.get(ref)
                if obj is not None:
                    leaf_boxes.append([[tree.origin[a] + (corner[a] - octree.OCS_CENTRE) / tree.scale for a in range(3)]
                                       for corner in (obj.min, obj.max)])
            if leaf_boxes:
                bounds = [
                    [min(b[0][a] for b in leaf_boxes) for a in range(3)],
                    [max(b[1][a] for b in leaf_boxes) for a in range(3)],
                ]
        entry = dict(name=node.name, source=full_path, room=room, position=matrix[12:15],
                     yaw=math.degrees(math.atan2(matrix[2], matrix[0])), settings=properties,
                     controller=event.name, geom_nr=node.compiled.geom_nr)
        if bounds is not None:
            entry["bounds"] = bounds
        result.append(entry)
    return result


def apply_overrides(nodes, stock, overrides):
    from tools.port.scene import build_scene as scene
    by_source = {d["source"]: d for d in stock}
    for path, settings in overrides.items():
        if path not in by_source:
            raise ValueError("This disc has no matching mission door: " + path)
        event = next(c for c in nodes[path.lower()].geom.controllers if c.name == by_source[path]["controller"])
        for name, value in controller(settings).items():
            scene.set_prop(event.object, name, value)


def move_stock_door(builder, item, nodes, matrices):
    """Move, rotate, or hide a stock PS2 campaign door (SingleDoor ZSTDOBJ or MultiDoor ZGROUP)."""
    from tools.port.scene import build_scene as scene
    from tools.port.scene import oct as octree
    path = item["source"]
    node = nodes.get(path.lower())
    if node is None or not node.compiled:
        raise ValueError(f'{item["name"]} does not identify a campaign door.')
    room = _enclosing_room(builder, nodes, path)
    leaves = _door_visual_leaves(node)

    if item.get("hidden"):
        removed_refs = set()
        for leaf in leaves:
            leaf.compiled.prim = 0
            scene.set_prop(leaf.geom.object, "Prim", 0)
            ref = builder.old_ref_of.get(id(leaf.compiled))
            if ref is not None:
                removed_refs.add(ref)
        if room is not None and removed_refs:
            group = builder.old_block_of[id(room)]
            tree = group[0]
            if tree:
                kept = [o for o in tree.objects if o.id not in removed_refs]
                group[0] = octree.build_nodes(tree.origin, tree.scale, kept) if kept else None
        event = next((c for c in node.geom.controllers if c.name in ("SingleDoor", "MultiDoor")), None)
        if event is not None:
            scene.set_prop(event.object, "InitialState", STATES["Open"])
            scene.set_prop(event.object, "AutoClose", False)
        return True

    world = matrices[id(node)]
    orig = world[12:15]
    orig_yaw = math.degrees(math.atan2(world[2], world[0]))
    pos = [item["x"], item["y"], item["z"]]
    turn = math.remainder(item["yaw"] - orig_yaw, 360)
    if math.dist(orig, pos) < 1e-4 and abs(turn) < 1e-4:
        return False

    parent_path = path.rsplit("\\", 1)[0]
    parent = nodes[parent_path.lower()]
    parent_world = matrices[id(parent)]
    delta = [pos[i] - parent_world[12 + i] for i in range(3)]
    local = tuple(sum(delta[i] * parent_world[j * 4 + i] for i in range(3)) for j in range(3))
    scene.set_prop(node.geom.object, "Position", local)
    node.compiled.position = len(builder.g.positions)
    builder.g.positions.append(local)

    if abs(turn) >= 1e-4:
        parent_yaw = math.degrees(math.atan2(parent_world[2], parent_world[0]))
        local_mat = tuple(scene.yaw_matrix(item["yaw"] - parent_yaw))
        scene.set_prop(node.geom.object, "Matrix", local_mat)
        node.compiled.matrix = len(builder.g.matrices)
        builder.g.matrices.append(local_mat)

    if room is not None and leaves:
        group = builder.old_block_of[id(room)]
        tree = group[0]
        if tree:
            objects = tree.objects[:]
            angle = math.radians(turn)
            ca, sa = math.cos(angle), math.sin(angle)
            dy = pos[1] - orig[1]
            changed_tree = False
            for leaf in leaves:
                ref = builder.old_ref_of.get(id(leaf.compiled))
                idx = next((i for i, o in enumerate(objects) if o.id == ref), None)
                if idx is None:
                    continue
                obj = objects[idx]
                low = [tree.origin[a] + (obj.min[a] - octree.OCS_CENTRE) / tree.scale for a in range(3)]
                high = [tree.origin[a] + (obj.max[a] - octree.OCS_CENTRE) / tree.scale for a in range(3)]
                pts = []
                for x in (low[0] - orig[0], high[0] - orig[0]):
                    for z in (low[2] - orig[2], high[2] - orig[2]):
                        pts.append((pos[0] + x * ca - z * sa, pos[2] + x * sa + z * ca))
                lo = [min(p[0] for p in pts), low[1] + dy, min(p[1] for p in pts)]
                hi = [max(p[0] for p in pts), high[1] + dy, max(p[1] for p in pts)]
                qlo, qhi = octree.quantise_bounds(tree.origin, tree.scale, lo, hi)
                qlo = tuple(max(1, min(65533, v)) for v in qlo)
                qhi = tuple(max(qlo[i] + 1, min(65534, qhi[i])) for i in range(3))
                objects[idx] = octree.TreeObject(ref, qlo, qhi)
                changed_tree = True
            if changed_tree:
                group[0] = octree.build_nodes(tree.origin, tree.scale, objects)
    return True


def validate_walls(project):
    validate_overrides(project)
    ids = {o.get("id") for o in project["objects"]}
    edges = set()
    for room in project["objects"]:
        if "doors" not in room:
            continue
        connections = room["doors"]
        if room["kind"] != "Room" or not isinstance(connections, list) or len(connections) > 31:
            raise ValueError("Choose an adjoining room for each swing door.")
        for link in connections:
            if (not isinstance(link, dict) or not valid_id(link.get("id")) or link["id"] in ids or
                    not valid_id(link.get("other")) or link["other"] == room["id"]):
                raise ValueError("Each connecting door needs its own ID and a neighbouring room.")
            edge = tuple(sorted((room["id"], link["other"])))
            if edge in edges:
                raise ValueError("Fit one door per room connection.")
            edges.add(edge)
            ids.add(link["id"])
            validate_panel(link, room["name"])
    for item in project["objects"]:
        if "door" not in item:
            continue
        if project["version"] != 2 or item["kind"] != "Wall" or not valid_id(item.get("id")):
            raise ValueError("Fit a swing door to a version 2 wall with an editor ID.")
        opening = item.get("opening", {})
        if not isinstance(opening, dict) or opening.get("width") != 100 or opening.get("height") != 230:
            raise ValueError(f"{item['name']} needs an opening 100 cm wide and 230 cm high for this panel.")
        validate_panel(item["door"], item["name"])


def panel_pose(x, y, z, yaw, hinge):
    sign = 1 if hinge == "Right" else -1
    angle = math.radians(yaw)
    return [x + sign * 45 * math.cos(angle), y, z + sign * 45 * math.sin(angle)], yaw + (180 if sign < 0 else 0)


def fitted(project):
    rows = []
    for item in project["objects"]:
        if item["kind"] != "Wall" or not item.get("door"):
            continue
        angle = math.radians(item["yaw"])
        offset = item["opening"]["offset"]
        x, z = item["x"] + offset * math.cos(angle), item["z"] + offset * math.sin(angle)
        position, yaw = panel_pose(x, item["y"], z, item["yaw"], item["door"]["hinge"])
        rows.append(dict(id=item["id"], label=item["name"], name="Door_" + item["id"], settings=item["door"],
                         position=position, yaw=yaw, center=dict(x=x, y=item["y"], z=z)))
    rooms = [o for o in project["objects"] if o["kind"] == "Room"]
    if any(r.get("doors") for r in rooms):
        from tools.port.editor.blockout import connections
        names = {"R" + r["id"]: r["name"] for r in rooms}
        for entry in connections(rooms):
            if "panel" not in entry:
                continue
            settings = entry["panel"]
            mid = (entry["left"] + entry["right"]) * 50
            side = entry["edge"] * 100
            x, z = (side, mid) if entry["axis"] == 0 else (mid, side)
            y, yaw = entry["floor"] * 100, 90 if entry["axis"] == 0 else 0
            position, yaw = panel_pose(x, y, z, yaw, settings["hinge"])
            rows.append(dict(id=settings["id"], label=names[entry["negative"]] + " / " + names[entry["positive"]],
                             name="Door_" + settings["id"], settings=settings, position=position, yaw=yaw,
                             center=dict(x=x, y=y, z=z), room=entry["negative"]))
    return rows


def controller(door):
    return dict(InitialState=STATES[door["initial"]], AutoClose=door["autoClose"], m_eOpenDirection=SWINGS[door["swing"]],
                m_eLockPickable=PICKS[door["pick"]])


def recipe_object(door, room):
    return dict(name=door["name"], template=PANELS[door["settings"]["panel"]], room=room, position=door["position"],
                yaw=door["yaw"], nav_door=[door["center"][axis] for axis in ("x", "y", "z")],
                controllers=dict(SingleDoor=controller(door["settings"])))


def preview_assets(builder, directory):
    from tools.port.editor.catalog import mesh_parts, write_mesh
    from tools.port.scene import build_scene as scene
    index = scene.path_index(builder.root)
    files = {}
    for i, (label, source) in enumerate(PANELS.items()):
        filename = f"hinged-panel-{i}.glb"
        meshes = mesh_parts(builder, index[source])
        write_mesh(builder, label, meshes, directory / filename)
        files[label] = filename
    return files


def preview_files(iso, cache):
    from pathlib import Path
    import tempfile
    from tools.port.editor.project import disc_signature
    from tools.port.editor.variant import read_scene
    folder = cache / "door-panels-v2" / disc_signature(iso)
    folder.mkdir(parents=True, exist_ok=True)
    files = {label: folder / f"hinged-panel-{i}.glb" for i, label in enumerate(PANELS)}
    if not all(p.is_file() for p in files.values()):
        with tempfile.TemporaryDirectory(dir=folder) as tmp:
            prepared = preview_assets(read_scene(iso), Path(tmp))
            for label, name in prepared.items():
                (Path(tmp) / name).replace(files[label])
    return files
