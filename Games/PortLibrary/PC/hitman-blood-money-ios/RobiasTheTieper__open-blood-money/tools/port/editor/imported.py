import base64
import hashlib
import io
import json
import math
import re
import struct
import tempfile
import zlib
from pathlib import Path

from tools.port.editor.catalog import ASSETS
from tools.port.editor.thumbnail import thumbnail
from tools.port.scene import glb, gltf_level, prm, tex

MAX_SOURCE = 16 * 1024 * 1024
MAX_LIBRARY = 64 * 1024 * 1024
MAX_TRIANGLES = 20000
RESERVED = {"__proto__", "prototype", "constructor", "toString", "valueOf", "hasOwnProperty", "toLocaleString",
            "isPrototypeOf", "propertyIsEnumerable", "__defineGetter__", "__defineSetter__", "__lookupGetter__", "__lookupSetter__"}


def validate_library(project):
    models = project.get("models", {})
    sources = project.get("modelSources", {})
    if not isinstance(models, dict) or not isinstance(sources, dict) or len(models) > 128:
        raise ValueError("A project can hold up to 128 imported models.")
    used = {name.casefold() for name in (*ASSETS, *RESERVED)}
    for name, key in models.items():
        if (not isinstance(name, str) or not name.strip() or not name.isprintable() or len(name) > 48 or name.casefold() in used
                or not isinstance(key, str) or not re.fullmatch("[0-9a-f]{64}", key)):
            raise ValueError("An imported model has an invalid name or fingerprint.")
        used.add(name.casefold())
    if set(models.values()) != set(sources):
        raise ValueError("The project is missing an imported model or contains an unlisted source.")
    total = 0
    for key, encoded in sources.items():
        if not isinstance(encoded, str) or len(encoded) > 4 * ((MAX_SOURCE + 2) // 3):
            raise ValueError("An imported model exceeds 16 MiB.")
        raw = base64.b64decode(encoded, validate=True)
        if hashlib.sha256(raw).hexdigest() != key:
            raise ValueError("An embedded model no longer matches its fingerprint.")
        total += len(raw)
    if total > MAX_LIBRARY:
        raise ValueError("The embedded model library exceeds 64 MiB.")


def image_pixels(model, index):
    row = model.json["images"][index]
    if "bufferView" in row:
        raw = bytes(model.view_bytes(row["bufferView"])[0])
    elif row.get("uri", "").startswith("data:"):
        raw = base64.b64decode(row["uri"].split(",", 1)[1], validate=True)
    else:
        raise ValueError("Embed model textures in the GLB before importing.")
    w, h, rgba = decode_image_bytes(raw)
    width, height = gltf_level._pow2(w, 256), gltf_level._pow2(h, 256)
    if (width, height) != (w, h):
        rgba = gltf_level._resample(w, h, rgba, width, height)
    return width, height, rgba


def decode_image_bytes(raw):
    if raw.startswith(b"\x89PNG\r\n\x1a\n") and len(raw) >= 24:
        w, h = struct.unpack_from(">II", raw, 16)
        if not (0 < w <= 4096 and 0 < h <= 4096):
            raise ValueError("Use textures up to 4096 pixels on each side.")
        try:
            return glb.png_decode(raw)
        except ValueError:
            pass
    try:
        from PIL import Image
    except ImportError as exc:
        raise ValueError("Use an embedded PNG texture (or install Pillow to decode other image formats).") from exc
    with Image.open(io.BytesIO(raw)) as image:
        w, h = image.size
        if not (0 < w <= 4096 and 0 < h <= 4096):
            raise ValueError("Use a supported embedded image up to 4096 pixels on each side.")
        rgba = image.convert("RGBA").tobytes()
    return w, h, rgba


def material_data(model, indices):
    materials = {}
    images = {}
    for index in indices:
        mat = model.json["materials"][index] if index is not None else {}
        pbr = mat.get("pbrMetallicRoughness", {})
        info = pbr.get("baseColorTexture")
        image = None
        if info is not None:
            if info.get("texCoord", 0) != 0 or info.get("extensions"):
                raise ValueError("Bake the base colour texture into the first UV set before importing.")
            image = model.json["textures"][info["index"]]["source"]
            if image not in images:
                images[image] = image_pixels(model, image)
        factor = pbr.get("baseColorFactor", [1.0] * 4)
        if len(factor) != 4 or any(not math.isfinite(c) or not 0 <= c <= 1 for c in factor):
            raise ValueError("A model material has an invalid base colour.")
        materials[index] = dict(name=str(mat.get("name") or "Surface"), image=image, factor=factor,
                                alpha=mat.get("alphaMode", "OPAQUE"), cutoff=mat.get("alphaCutoff", .5),
                                double=bool(mat.get("doubleSided", False)))
    return materials, images


def read_model(data):
    if len(data) > MAX_SOURCE or data[:4] != b"glTF":
        raise ValueError("Choose a self-contained GLB model up to 16 MiB.")
    try:
        source = glb.Gltf.from_bytes(data)
        doc = source.json
        if doc.get("skins") or doc.get("animations") or doc.get("extensionsRequired"):
            raise ValueError("Export an uncompressed static mesh with its transforms applied and textures embedded.")
        nodes = doc.get("nodes", [])
        if len(nodes) > 1024 or any(type(a["count"]) is not int or not 0 <= a["count"] <= 3 * MAX_TRIANGLES
                                    for a in doc.get("accessors", [])):
            raise ValueError("Use a static prop with up to 20,000 triangles and 1,024 nodes.")
        children = [child for node in nodes for child in node.get("children", [])]
        if len(set(children)) != len(children) or any(type(i) is not int or not 0 <= i < len(nodes) for i in children):
            raise ValueError("The model needs a valid glTF node hierarchy.")
        parts = []
        count = 0
        for node in source.nodes():
            if node["mesh"] is None:
                continue
            primitives = doc["meshes"][node["mesh"]]["primitives"]
            if any(p.get("targets") or p.get("mode", 4) != 4 for p in primitives):
                raise ValueError("Triangulate the static mesh and remove morph targets before importing.")
            for mat, pos, normals, uv, colors, triangles in source.mesh_primitives(node["mesh"], node["world"]):
                if not triangles:
                    continue
                count += len(triangles)
                if count > MAX_TRIANGLES:
                    raise ValueError("Split props larger than 20,000 triangles into smaller models.")
                if (len(uv) != len(pos) or (normals and len(normals) != len(pos)) or (colors and len(colors) != len(pos))
                        or any(type(i) is not int or not 0 <= i < len(pos) for row in triangles for i in row)
                        or any(not math.isfinite(c) for fields in (pos, normals or [], uv, colors or []) for v in fields for c in v)):
                    raise ValueError("The model contains invalid vertex data.")
                parts.append((mat, pos, normals, uv, colors, triangles))
        if not parts:
            raise ValueError("The default scene contains no static mesh triangles.")
        materials, images = material_data(source, dict.fromkeys(part[0] for part in parts))
        points = [v for part in parts for v in part[1]]
        lo = [min(p[i] for p in points) for i in range(3)]
        hi = [max(p[i] for p in points) for i in range(3)]
        origin = [(lo[0] + hi[0]) / 2, lo[1], (lo[2] + hi[2]) / 2]
        size = [max(.01, (h - l) * 100) for h, l in zip(hi, lo)]
        local = [(mat, [tuple(v[i] - origin[i] for i in range(3)) for v in pos], normals, uv, colors, tris)
                 for mat, pos, normals, uv, colors, tris in parts]
        return dict(parts=local, materials=materials, images=images, size=size, triangles=count)
    except (ArithmeticError, IndexError, KeyError, RecursionError, TypeError, struct.error, zlib.error) as exc:
        raise ValueError(f"The GLB contains unreadable model data ({exc}).") from exc


def write_mesh(writer, model, name, units=1):
    images = {i: writer.add_texture(name + "_image" + str(i), *pixels) for i, pixels in model["images"].items()}
    materials = {i: writer.add_material(mat["name"], images.get(mat["image"]), mat["factor"], mat["alpha"],
                                        mat["cutoff"], mat["double"]) for i, mat in model["materials"].items()}
    primitives, colors = [], []
    for mat, pos, normals, uv, rgba, tris in model["parts"]:
        points = [tuple(c * units for c in p) for p in pos] if units != 1 else pos
        primitives.append((materials[mat], points, normals, uv, tris))
        colors.append(rgba)
    return writer.add_mesh(name, primitives, colors)


def model_thumbnail(model):
    meshes = []
    textures = {}
    for i, mat in model["materials"].items():
        w, h, rgba = model["images"].get(mat["image"], (1, 1, bytes([255] * 4)))
        tables = [bytes(round(x * c) for x in range(256)) for c in mat["factor"]]
        pixels = bytearray(rgba)
        for channel, table in enumerate(tables):
            pixels[channel::4] = pixels[channel::4].translate(table)
        textures[i] = (w, h, pixels)
    for mat, pos, _, uv, _, tris in model["parts"]:
        meshes.append((mat, [gltf_level.to_game(p) for p in pos], uv, tris))
    return thumbnail(meshes, textures)


def preview_model(data, key, cache):
    directory = cache / key
    manifest = directory / "model.json"
    if manifest.is_file() and (directory / "model.glb").is_file() and (directory / "thumbnail.png").is_file():
        try:
            result = json.loads(manifest.read_bytes())
            if len(result["size"]) != 3 or not result["triangles"]:
                raise ValueError
        except (OSError, ValueError, KeyError, TypeError):
            result = None
    else:
        result = None
    if result is None:
        model = read_model(data)
        result = dict(size=model["size"], triangles=model["triangles"], category="Imported",
                      materials=len(model["materials"]), sourceBytes=len(data),
                      texturePixels=sum(w * h for w, h, _ in model["images"].values()))
        directory.mkdir(exist_ok=True, parents=True)
        with tempfile.TemporaryDirectory(dir=directory) as tmp:
            work = Path(tmp)
            writer = glb.GltfWriter("Open Blood Money model preview")
            writer.add_node("Model", mesh=write_mesh(writer, model, "Prop", 100))
            writer.write(work / "model.glb")
            (work / "thumbnail.png").write_bytes(model_thumbnail(model))
            (work / "model.json").write_bytes(json.dumps(result).encode())
            for name in ("model.glb", "thumbnail.png", "model.json"):
                (work / name).replace(directory / name)
    return dict(result, modelUrl=(directory / "model.glb").as_uri(), thumbnailUrl=(directory / "thumbnail.png").as_uri())


def import_file(path, cache):
    if path.stat().st_size > MAX_SOURCE:
        raise ValueError("Choose a self-contained GLB model up to 16 MiB.")
    model = read_model(path.read_bytes())
    writer = glb.GltfWriter("Open Blood Money embedded static prop")
    writer.add_node("Prop", mesh=write_mesh(writer, model, "Prop"))
    data = writer.to_bytes()
    if len(data) > MAX_SOURCE:
        raise ValueError("The imported prop exceeds 16 MiB after conversion.")
    key = hashlib.sha256(data).hexdigest()
    entry = preview_model(data, key, cache)
    return key, base64.b64encode(data).decode("ascii"), entry


def short_name(stem, library):
    base = "".join(c for c in stem if c.isprintable()).strip()[:42] or "Imported prop"
    used = {name.casefold() for name in (*ASSETS, *RESERVED, *library)}
    name = base
    index = 2
    while name.casefold() in used:
        name = f"{base} {index}"
        index += 1
    return name


def previews(project, cache):
    return {key: preview_model(base64.b64decode(encoded), key, cache) for key, encoded in project.get("modelSources", {}).items()}


def embedded_model(project, name):
    key = project["models"][name]
    return read_model(base64.b64decode(project["modelSources"][key], validate=True))


def campaign_mesh(builder, model, key, item, textures, collision):
    handles = []
    scale = [item[k] / extent for k, extent in zip(("length", "height", "width"), model["size"])]
    angle = math.radians(item["yaw"])
    cosine, sine = math.cos(angle), math.sin(angle)
    for material, pos, _, uv, colors, triangles in model["parts"]:
        mat = model["materials"][material]
        image = mat["image"]
        texture = 0
        if image is not None:
            cache_key = (key, image)
            if cache_key not in textures:
                w, h, pixels = model["images"][image]
                textures[cache_key] = tex.add_texture(builder.textures, pixels, w, h, "User" + key[:12] + str(image), fmt="rgba32")
            texture = textures[cache_key]
        mode = gltf_level.DRAW_BASE
        cutoff = 128
        if mat["alpha"] == "MASK":
            mode |= gltf_level.DRAW_TRANSPARENT
            cutoff = max(1, min(127, round(128 * mat["cutoff"])))
        elif mat["alpha"] == "BLEND":
            mode |= gltf_level.DRAW_ALPHA_BLEND | gltf_level.DRAW_NO_ZWRITE
        vertices = []
        for i, point in enumerate(pos):
            x, y, z = [v * s for v, s in zip(gltf_level.to_game(point), scale)]
            rotated = (x * cosine - z * sine, y, x * sine + z * cosine)
            rgba = colors[i] if colors else (1, 1, 1, 1)
            tint = tuple(max(0, min(255, round(a * b * 128))) for a, b in zip(rgba, mat["factor"]))
            vertices.append((rotated, uv[i], tint))
        faces = [(vertices[a], vertices[c], vertices[b]) for a, b, c in triangles]
        handles.extend(gltf_level.add_static_prims(builder.prims, faces, (0, 0, 0), texture, mode, cutoff, collision))
    if not handles:
        raise ValueError(f"{item['name']} has no drawable triangles at this scale.")
    prm.chain_bounds(builder.prims, handles)
    return prm.link(builder.prims, handles)
