import hashlib
import json
import math

from tools.port.editor import catalog, stock, surfaces
from tools.port.scene import build_scene as scene
from tools.port.scene import glb, gms, oct as octree, prm, prp, tex


def chain(buffer, handle):
    while handle:
        record = prm.record(buffer, handle)
        yield handle, record
        handle = record["lNextPrim"]


def inventory(builder, matrices):
    from tools.port.editor.missions import _human_label, is_architecture_path
    mission = builder.spec.get("level", "M01")
    labels = {v[0]: name for name, v in catalog.ASSETS.items()}
    labels[stock.RUG] = "Hacienda rug"
    texture_names = {}
    for _, handle in builder.textures.records():
        if handle:
            record = tex.record(builder.textures, handle)
            texture_names[record["m_lTextureId"]] = record["m_szName"]
    paths = scene.node_paths(builder.root)
    sources = {}
    for _, room in builder.root.walk():
        if room.geom_type != scene.GEOMCLASS_ROOM or not is_architecture_path(paths[id(room)], mission):
            continue
        tree = builder.old_block_of[id(room)][0]
        if not tree:
            continue
        boxes = {o.id: o for o in tree.objects}
        for node in room.children:
            if scene.class_of(node) != "ZSTDOBJ" or node.children:
                continue
            if mission == "M01" and node.name not in labels:
                continue
            if mission != "M01" and not (node.name in labels or node.name.startswith(("HF_", "HO_", "Prop_", "M"))):
                continue
            if mission != "M01" and any(w in node.name.lower() for w in ("wall", "floor", "ceiling", "roof", "col", "world")):
                continue
            compiled = node.compiled
            world = matrices[id(node)]
            bounds = boxes.get(builder.old_ref_of[id(compiled)])
            if not bounds or abs(world[5] - 1) > 0.0001 or not compiled.prim:
                continue
            handle = compiled.prim
            if scene.prop_int(node.geom.object, "Prim") != handle:
                continue
            source = f"{paths[id(node)]}#{compiled.geom_nr}"
            slots = sorted(
                {
                    r["lTextureId"]
                    for _, r in chain(builder.prims, handle)
                    if r["lTextureId"] and not r["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN
                }
            )
            if not slots:
                continue
            center = [
                tree.origin[i] + ((bounds.min[i] + bounds.max[i]) / 2 - octree.OCS_CENTRE) / tree.scale for i in range(3)
            ]
            center[1] = tree.origin[1] + (bounds.min[1] - octree.OCS_CENTRE) / tree.scale
            sources[source] = (
                node,
                dict(
                    source=source,
                    room=room.name,
                    name=labels.get(node.name) or _human_label(node.name),
                    movable=True,
                    geom_nr=compiled.geom_nr,
                    x=world[12],
                    y=world[13],
                    z=world[14],
                    yaw=math.degrees(math.atan2(world[2], world[0])),
                    center=center,
                    bounds=[[tree.origin[i] + (corner[i] - octree.OCS_CENTRE) / tree.scale for i in range(3)]
                            for corner in (bounds.min, bounds.max)],
                    mesh=f"stock-{handle}.glb",
                    slots=[dict(id=str(t), name=(texture_names.get(t) or f"Texture {t}").split("#")[-1]) for t in slots],
                ),
            )
    return sources


def export(builder, entries, directory):
    dump = prm.as_dump(builder.prims)
    textures = tex.images(builder.textures, {int(slot["id"]) for _, item in entries.values() for slot in item["slots"]})
    for texture, (w, h, rgba) in textures.items():
        (directory / f"stock-texture-{texture}.png").write_bytes(glb.png_encode(w, h, rgba))
    rug_size = None
    for node, item in entries.values():
        path = directory / item["mesh"]
        if not path.exists():
            parts = catalog.mesh_parts(builder, node, dump)
            catalog.write_mesh(builder, item["name"], parts, path, textures)
            if node.name == stock.RUG:
                points = [p for part in parts for p in part["positions"]]
                rug_size = [max(p[i] for p in points) - min(p[i] for p in points) for i in (0, 2)]
    return rug_size


def validate(project):
    finishes = project.get("stockFinishes", {})
    if (
        not isinstance(finishes, dict)
        or len(finishes) > 500
        or finishes
        and (project["version"] != 2 or project.get("mode") == "new-world")
    ):
        raise ValueError("Vineyard furniture finishes need a version 2 campaign project.")
    for source, slots in finishes.items():
        if (
            not isinstance(source, str)
            or not source.startswith("ROOT\\")
            or len(source) > 1024
            or not isinstance(slots, dict)
            or not slots
        ):
            raise ValueError("Choose a furnished vineyard object and one of its original material slots.")
        validate_slots(slots)


def validate_slots(slots):
    if not isinstance(slots, dict) or not 1 <= len(slots) <= 64:
        raise ValueError("Choose between one and 64 original texture slots.")
    for slot, brush in slots.items():
        if (
            not isinstance(slot, str)
            or not slot.isascii()
            or not slot.isdecimal()
            or len(slot) > 5
            or not 0 < int(slot) <= 65535
            or slot != str(int(slot))
        ):
            raise ValueError("Choose an original furniture texture slot.")
        surfaces.validate_image(brush, "vineyard furniture")
        if set(brush) - {"label", "image"}:
            raise ValueError("Vineyard furniture uses its original texture coordinates.")


def replacement_pixels(original, paint):
    from tools.port.scene.gltf_level import _resample

    ow, oh, stock_rgba = original
    w, h, rgba = paint
    if min(stock_rgba[3::4]) == 255:
        return paint
    width, height = max(ow, w), max(oh, h)
    data = bytearray(_resample(w, h, rgba, width, height) if (w, h) != (width, height) else rgba)
    alpha = _resample(ow, oh, stock_rgba, width, height) if (ow, oh) != (width, height) else stock_rgba
    data[3::4] = alpha[3::4]
    return width, height, bytes(data)


def texture_handle(builder, slot, brush, sources, originals, replacements):
    key = slot, brush["image"]
    if key not in replacements:
        paint = surfaces.pixels(brush["image"], sources)
        w, h, rgba = replacement_pixels(originals[slot], paint)
        replacements[key] = tex.add_texture(builder.textures, rgba, w, h, f"Furniture{len(replacements)}", fmt="rgba32")
    return replacements[key]


def apply(builder, project, entries):
    finishes = project["stockFinishes"]
    used = set()
    for source, slots in finishes.items():
        entry = entries.get(source)
        if not entry or set(slots) - {s["id"] for s in entry[1]["slots"]}:
            raise ValueError("A painted furniture object or texture slot is missing from this disc.")
        used.update(map(int, slots))
    originals = tex.images(builder.textures, used)
    replacements = {}
    chains = {}
    for source, slots in finishes.items():
        node = entries[source][0]
        old = node.compiled.prim
        key = old, tuple(sorted((int(slot), brush["image"]) for slot, brush in slots.items()))
        if key not in chains:
            next_handle = 0
            for handle, record in reversed(list(chain(builder.prims, old))):
                slot = record["lTextureId"]
                brush = slots.get(str(slot))
                if brush and not record["lDrawMode"] & prm.PRIMDRAWMODE_HIDDEN:
                    record["lTextureId"] = texture_handle(
                        builder, slot, brush, project.get("surfaceSources", {}), originals, replacements
                    )
                record["lNextPrim"] = next_handle
                next_handle = builder.prims.add_block(builder.prims.data(handle))
                prm.set_record(builder.prims, next_handle, record)
            chains[key] = next_handle
        node.compiled.prim = chains[key]
        scene.set_prop(node.geom.object, "Prim", chains[key])
    return dict(
        PRP=prp.write(builder.p), GMS=gms.write(builder.g), PRM=prm.write(builder.prims), TEX=tex.write(builder.textures)
    )


def preview_files(selections, sources, world_dir, folder):
    files = {}
    for source, (filename, slots) in selections.items():
        mesh = world_dir / filename
        images = {slot: brush["image"] for slot, brush in slots.items()}
        key = hashlib.sha256(json.dumps([str(mesh), images], sort_keys=True).encode()).hexdigest()
        path = folder / (key + ".glb")
        if not path.exists():
            original = glb.Gltf.load(mesh)
            writer = glb.GltfWriter()
            writer.doc = original.json
            writer.bin = bytearray(original.buffers[0])
            for material in writer.doc["materials"]:
                slot = material["name"]
                if slot in images:
                    texture = material["pbrMetallicRoughness"]["baseColorTexture"]
                    image = writer.doc["textures"][texture["index"]]["source"]
                    pixels = surfaces.pixels(images[slot], sources)
                    w, h, rgba = replacement_pixels(original.image(image), pixels)
                    texture["index"] = writer.add_texture(images[slot], w, h, rgba)
            writer.write(path)
        files[source] = path.as_uri()
    return files
