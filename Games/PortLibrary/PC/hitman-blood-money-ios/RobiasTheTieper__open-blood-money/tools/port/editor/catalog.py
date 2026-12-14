import math

from tools.port.scene import build_scene as scene
from tools.port.scene import glb, prm, tex
from tools.port.editor.thumbnail import thumbnail

ASSETS = {
    "Packing box": ("DP_CardboardBoxA_08", "Storage"),
    "Cellar barrel rack": ("WC_Octagon_BarrelA_02", "Winery"),
    "Dining chair": ("HF_ChairB_03", "Furniture"),
    "Kitchen table": ("HF_TableA_01", "Furniture"),
    "Wine barrel": ("WP_1_Barrel_01", "Winery"),
    "Wine crate": ("WP_WineCrateA_01", "Winery"),
    "Champagne bottle": ("HP_BottleChampagneA_01", "Winery"),
    "Steel drum": ("Barrel_M01_Metal_01_01", "Storage"),
    "Worktable": ("DP_TableA_01", "Storage"),
    "Hacienda sideboard": ("HF_CabinetA_01", "Furniture"),
    "Hacienda sofa": ("HF_SofaA_01", "Furniture"),
    "Bedside table": ("HF_BedTableA_01", "Furniture"),
    "Desk lamp": ("HF_TableLampA_01", "Furniture"),
    "Snooker table": ("HP_SnookerTableA_01", "Furniture"),
}


def mesh_parts(builder, node, dump=None, include_collision=False):
    if dump is None:
        dump = prm.as_dump(builder.prims)
    handle = node.compiled.prim
    parts = []
    while handle:
        record = prm.record(builder.prims, handle)
        if include_collision or not record["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN:
            sub = scene.prm_dump.decode_subprim(dump, handle, scene.prm_dump.new_stats())
            vertices = sub["vertices"]
            if sub["triangles"]:
                parts.append(dict(record=record, positions=[v["p"] for v in vertices], uv=[v["uv"] for v in vertices],
                                  normals=[v["n"] for v in vertices], colors=[v["c"] for v in vertices], triangles=sub["triangles"]))
        handle = record["lNextPrim"]
    return parts


def read_asset(builder, name, nodes=None, dump=None, include_collision=False):
    source = ASSETS[name][0]
    if nodes is None:
        nodes = scene.path_index(builder.root)
    node = next(n for path, n in nodes.items()
                if "/m01_locations.zip" in path and n.name == source and n.compiled.prim)
    parts = mesh_parts(builder, node, dump, include_collision)
    points = [p for part in parts if not part["record"]["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN for p in part["positions"]]
    low = [min(p[i] for p in points) for i in range(3)]
    high = [max(p[i] for p in points) for i in range(3)]
    size = [high[i] - low[i] for i in range(3)]
    origin = ((low[0] + high[0]) / 2, low[1], (low[2] + high[2]) / 2)
    for part in parts:
        part["positions"] = [tuple(p[i] - origin[i] for i in range(3)) for p in part["positions"]]
    return size, parts


def write_catalog(builder, directory):
    nodes = scene.path_index(builder.root)
    dump = prm.as_dump(builder.prims)
    assets = {name: read_asset(builder, name, nodes, dump) for name in ASSETS}
    textures = tex.images(builder.textures, {part["record"]["lTextureId"] for _, parts in assets.values() for part in parts} - {0})
    catalog = {}
    for name, (size, parts) in assets.items():
        source, category = ASSETS[name]
        write_mesh(builder, name, parts, directory / (source + ".glb"), textures)
        meshes = [(p["record"]["lTextureId"], p["positions"], p["uv"], p["triangles"]) for p in parts]
        (directory / (source + ".png")).write_bytes(thumbnail(meshes, textures))
        catalog[name] = dict(size=size, category=category, filename=source + ".glb", thumbnail=source + ".png",
                             triangles=sum(len(part["triangles"]) for part in parts))
    return catalog


def write_mesh(builder, name, parts, path, textures=None):
    if textures is None:
        textures = tex.images(builder.textures, {part["record"]["lTextureId"] for part in parts} - {0})
    writer = glb.GltfWriter("Open Blood Money prop library")
    primitives = []
    colors = []
    for part in parts:
        record = part["record"]
        texture = record["lTextureId"]
        handle = writer.add_texture(str(texture), *textures[texture]) if texture in textures else None
        mode = record["lDrawMode"]
        alpha = "BLEND" if mode & prm.PRIMDRAWMODE_ALPHA_BLEND else "MASK" if mode & prm.PRIMDRAWMODE_TRANSPARENT else "OPAQUE"
        material = writer.add_material(str(texture), handle, alpha_mode=alpha, alpha_cutoff=record["lAlphaCutoff"] / 128)
        normals = [(x, y, -z) for x, y, z in part["normals"]] if mode & prm.PRIMDRAWMODE_LIT else None
        colors.append([tuple(min(1, c / 128) for c in color) for color in part["colors"]])
        primitives.append((material, [(x, y, -z) for x, y, z in part["positions"]], normals, part["uv"],
                           [(c, b, a) for a, b, c in part["triangles"]]))
    writer.add_node(name, mesh=writer.add_mesh(name, primitives, colors))
    writer.write(path)


def place_mesh(buffer, size, parts, item, replacements, solid):
    if set(replacements) - {p["record"]["lTextureId"] for p in parts if not p["record"]["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN}:
        raise ValueError(f"{item['name']} has a texture slot missing from the model.")
    scales = [item[key] / axis for key, axis in zip(("length", "height", "width"), size)]
    angle = math.radians(item["yaw"])
    sine, cosine = math.sin(angle), math.cos(angle)
    handles = []
    for part in parts:
        source = part["record"]
        rotated = []
        for x, y, z in part["positions"]:
            x, z = x * scales[0], z * scales[2]
            rotated.append((x * cosine - z * sine, y * scales[1], x * sine + z * cosine))
        normals = []
        for x, y, z in part["normals"]:
            x, y, z = x / scales[0], y / scales[1], z / scales[2]
            length = math.hypot(x, y, z) or 1
            normals.append(((x * cosine - z * sine) / length, y / length, (x * sine + z * cosine) / length))
        texture = source["lTextureId"]
        if not source["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN:
            texture = replacements.get(texture, texture)
        handle = prm.add_mesh(buffer, rotated, part["uv"], part["triangles"], normals=normals, colors=part["colors"],
                              texture_id=texture, draw_mode=source["lDrawMode"], draw_destination=source["lDrawDestination"],
                              alpha_cutoff=source["lAlphaCutoff"], lod_control=source["lLODControl"],
                              coli_bits=source["lColiBits"] if solid else 0)
        record = prm.record(buffer, handle)
        for field in ("lBias", "lZOffset", "lDiffuseColor"):
            record[field] = source[field]
        prm.set_record(buffer, handle, record)
        handles.append(handle)
    prm.chain_bounds(buffer, handles)
    return prm.link(buffer, handles)
