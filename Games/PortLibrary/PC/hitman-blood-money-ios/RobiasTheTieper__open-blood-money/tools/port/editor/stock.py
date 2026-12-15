import math

from tools.port.scene import build_scene as scene
from tools.port.scene import oct as octree, rooms

RUG = "HF_CarpetA_01"


def is_rug(node):
    return node.name == RUG and scene.class_of(node) == "ZSTDOBJ" and not node.children


_SHELL_TOKENS = (
    "wall", "floor", "ceiling", "cealing", "roof", "col", "world", "terrain",
    "ground", "sky", "water", "cliff", "rock", "mountain", "road", "stair", "step",
    "plane", "shadow", "occlud", "clip", "bound", "portal", "cover", "helper",
    "dummy", "marker", "ai0", "ai1", "ai2", "ai_",
)


def is_editable_prop(node, mission="M01"):
    if scene.class_of(node) != "ZSTDOBJ" or node.children:
        return False
    if not node.compiled or not node.compiled.prim:
        return False
    # Doors are handled by Mission door so they keep their door controller + panel settings.
    if any(c.name in ("SingleDoor", "MultiDoor") for c in node.geom.controllers):
        return False
    if node.name == RUG:
        return True
    low = node.name.lower()
    if any(w in low for w in _SHELL_TOKENS):
        return False
    m = scene.get_prop(node.geom.object, "Matrix")
    if m:
        b = m.value
        # Only expose upright, unscaled, non-mirrored props so yaw_matrix editing is lossless.
        if (abs(b[4] - 1.0) > 0.02 or abs(b[1]) > 0.02 or abs(b[3]) > 0.02
                or abs(b[5]) > 0.02 or abs(b[7]) > 0.02):
            return False
        if abs(b[0] * b[0] + b[2] * b[2] - 1.0) > 0.05 or abs(b[6] * b[6] + b[8] * b[8] - 1.0) > 0.05:
            return False
        if b[6] * b[2] - b[8] * b[0] < 0.9:
            return False
    return True


def prop_instances(builder):
    """Yield `(source, node, room)` for all movable/editable stock ZSTDOBJ props."""
    from tools.port.editor.missions import is_architecture_path
    mission = builder.spec.get("level", "M01")
    paths = scene.node_paths(builder.root)
    for _, parent in builder.root.walk():
        if parent.geom_type != scene.GEOMCLASS_ROOM or not is_architecture_path(paths[id(parent)], mission):
            continue
        tree = builder.old_block_of[id(parent)][0]
        if not tree:
            continue
        refs = {o.id for o in tree.objects}
        for node in parent.children:
            if not is_editable_prop(node, mission):
                continue
            if builder.old_ref_of.get(id(node.compiled)) not in refs:
                continue
            source = f"{paths[id(node)]}#{node.compiled.geom_nr}"
            yield source, node, parent


def rug_instances(builder):
    from tools.port.editor.missions import is_architecture_path
    mission = builder.spec.get("level", "M01")
    paths = scene.node_paths(builder.root)
    for _, parent in builder.root.walk():
        if parent.geom_type != scene.GEOMCLASS_ROOM or not is_architecture_path(paths[id(parent)], mission):
            continue
        for node in parent.children:
            if is_rug(node):
                source = f"{paths[id(node)]}#{node.compiled.geom_nr}"
                yield source, node, parent


def rug_placements(builder, matrices):
    result = []
    for source, node, room in rug_instances(builder):
        result.append(rug_placement(builder, source, node, room, matrices))
    return result


def prop_placements(builder, matrices):
    result = []
    for source, node, room in prop_instances(builder):
        result.append(rug_placement(builder, source, node, room, matrices))
    return result


def rug_placement(builder, source, node, room, matrices):
    from tools.port.editor.missions import _human_label
    world = matrices[id(node)]
    room_ref = builder.old_ref_of[id(room.compiled)]
    ref = builder.old_ref_of[id(node.compiled)]
    tree = builder.old_block_of[id(room)][0]
    obj = next(obj for obj in tree.objects if obj.id == ref)
    bounds = [[tree.origin[a] + (corner[a] - octree.OCS_CENTRE) / tree.scale for a in range(3)]
              for corner in (obj.min, obj.max)]
    boxes = [rooms.box_world_bounds(box) for box in builder.old_rmi.boxes if box.room == room_ref]
    label = "Hacienda rug" if node.name == RUG else _human_label(node.name)
    return dict(source=source, room=room.name, name=label, x=world[12], y=world[13], z=world[14],
                yaw=math.degrees(math.atan2(world[2], world[0])), bounds=bounds,
                roomBoxes=boxes, origin=tree.origin, scale=tree.scale, geom_nr=node.compiled.geom_nr,
                movable=True)


def rug_bounds(item, stock):
    if item.get("hidden"):
        return None
    turn = math.remainder(item["yaw"] - stock["yaw"], 360)
    is_carpet = stock["name"] == "Hacienda rug"
    if is_carpet and abs(item["y"] - stock["y"]) > 1:
        raise ValueError(f'{item["name"]} must stay on the floor of {stock["room"]}.')
    angle = math.radians(turn)
    low, high = stock["bounds"]
    points = []
    for x in (low[0] - stock["x"], high[0] - stock["x"]):
        for z in (low[2] - stock["z"], high[2] - stock["z"]):
            points.append((item["x"] + x * math.cos(angle) - z * math.sin(angle),
                           item["z"] + x * math.sin(angle) + z * math.cos(angle)))
    if is_carpet and not all(any(lo[0] <= x <= hi[0] and lo[2] <= z <= hi[2] for lo, hi in stock["roomBoxes"]) for x, z in points):
        raise ValueError(f'Keep the whole prop inside {stock["room"]}.')
    dy = item["y"] - stock["y"]
    lo = [min(p[0] for p in points), low[1] + dy, min(p[1] for p in points)]
    hi = [max(p[0] for p in points), high[1] + dy, max(p[1] for p in points)]
    qlo, qhi = octree.quantise_bounds(stock["origin"], stock["scale"], lo, hi)
    if is_carpet and (min(qlo) <= 0 or max(qhi) >= 65535):
        raise ValueError(f'{item["name"]} extends outside the room collision tree.')
    qlo = tuple(max(1, min(65533, v)) for v in qlo)
    qhi = tuple(max(qlo[i] + 1, min(65534, qhi[i])) for i in range(3))
    return qlo, qhi


def move_rug(builder, item, node, room, matrices):
    if item.get("hidden"):
        node.compiled.prim = 0
        scene.set_prop(node.geom.object, "Prim", 0)
        ref = builder.old_ref_of.get(id(node.compiled))
        group = builder.old_block_of[id(room)]
        tree = group[0]
        if tree and ref is not None:
            kept = [obj for obj in tree.objects if obj.id != ref]
            group[0] = octree.build_nodes(tree.origin, tree.scale, kept) if kept else None
        return True
    world = matrices[id(node)]
    original = world[12:15]
    position = [item[k] for k in ("x", "y", "z")]
    stock = rug_placement(builder, item["source"], node, room, matrices)
    turn = math.remainder(item["yaw"] - stock["yaw"], 360)
    if math.dist(original, position) < 1e-4 and abs(turn) < 1e-4:
        return False
    qlo, qhi = rug_bounds(item, stock)
    compiled = node.compiled
    ref = builder.old_ref_of[id(compiled)]
    group = builder.old_block_of[id(room)]
    tree = group[0]
    index = next(i for i, obj in enumerate(tree.objects) if obj.id == ref)
    objects = tree.objects[:]
    objects[index] = octree.TreeObject(ref, qlo, qhi)
    group[0] = octree.build_nodes(tree.origin, tree.scale, objects)
    parent = matrices[id(room)]
    delta = [position[i] - parent[12+i] for i in range(3)]
    local = tuple(sum(delta[i] * parent[j*4+i] for i in range(3)) for j in range(3))
    scene.set_prop(node.geom.object, "Position", local)
    compiled.position = len(builder.g.positions)
    builder.g.positions.append(local)
    if abs(turn) >= 1e-4:
        yaw = item["yaw"] - math.degrees(math.atan2(parent[2], parent[0]))
        matrix = tuple(scene.yaw_matrix(yaw))
        scene.set_prop(node.geom.object, "Matrix", matrix)
        compiled.matrix = len(builder.g.matrices)
        builder.g.matrices.append(matrix)
    return True

