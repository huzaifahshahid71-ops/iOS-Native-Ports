import base64
import hashlib
import math
import re
import struct
from functools import lru_cache

from tools.port.scene import gltf_level

SIDES = ("south", "east", "north", "west")
SOLID_FACES = ("bottom", "top", *SIDES)
ROOM_FACES = ("floor", "ceiling", *SIDES)
CORNERS = ((0, 1, 2, 3), (7, 6, 5, 4), (0, 4, 5, 1), (1, 5, 6, 2), (2, 6, 7, 3), (3, 7, 4, 0))
PRESETS = ("Ceramic tile", "Red brick", "Oak planks", "Cast concrete", "Terrazzo", "Brushed steel")
MAX_IMAGE = 256 * 256 * 4 + 4


def fingerprint(value):
    return isinstance(value, str) and re.fullmatch("[0-9a-f]{64}", value) is not None


def validate_image(brush, location):
    if not isinstance(brush, dict) or brush.get("image") not in PRESETS and not fingerprint(brush.get("image")):
        raise ValueError(f"Choose a surface for {location}.")
    label = brush.get("label","")
    if not isinstance(label,str) or len(label)>80 or label and not label.isprintable():
        raise ValueError("Use a printable surface name up to 80 characters.")


def validate_faces(item):
    faces = item.get("finishes", {})
    allowed = ROOM_FACES if item["kind"] == "Room" else SOLID_FACES if item["kind"] in ("Wall", "Crate") else ()
    if not isinstance(faces, dict) or set(faces) - set(allowed):
        raise ValueError(f"Choose a paintable face on {item['name']}.")
    for face, brush in faces.items():
        validate_image(brush, f"the {face} face of {item['name']}")
        if brush.get("alignment", "object") not in ("object", "world"):
            raise ValueError("Choose object or world texture alignment.")
        for key, low, high, default in (("tileU", 5, 2000, 100), ("tileV", 5, 2000, 100), ("angle", -360, 360, 0),
                                         ("shiftU", -2000, 2000, 0), ("shiftV", -2000, 2000, 0)):
            value = brush.get(key, default)
            if type(value) not in (int, float) or not low <= value <= high:
                raise ValueError(f"The {face} face needs {key} between {low} and {high}.")


def image_keys(project):
    groups = [project.get("objects", ()), *(asset["members"] for asset in project.get("prefabs", {}).values())]
    brushes = [brush for items in groups for item in items
               for field in ("finishes", "materialSlots") for brush in item.get(field, {}).values()]
    brushes.extend(brush for slots in project.get("stockFinishes", {}).values() for brush in slots.values())
    return {brush["image"] for brush in brushes if fingerprint(brush["image"])}


def decode_image(encoded):
    if not isinstance(encoded, str) or len(encoded) > (MAX_IMAGE + 2) // 3 * 4:
        raise ValueError("A surface image exceeds 256 by 256 pixels.")
    raw = base64.b64decode(encoded, validate=True)
    if len(raw) < 8:
        raise ValueError("A surface image has no pixels.")
    w, h = struct.unpack_from("<HH", raw)
    if min(w, h) < 1 or max(w, h) > 256 or w & (w - 1) or h & (h - 1) or len(raw) != 4 + w*h*4:
        raise ValueError("A surface image has invalid dimensions.")
    return w, h, raw


def validate_library(project):
    sources = project.get("surfaceSources", {})
    if not isinstance(sources, dict) or len(sources) > 64 or set(sources) != image_keys(project):
        raise ValueError("Include each painted image in the project, up to 64 images.")
    for key, encoded in sources.items():
        _, _, raw = decode_image(encoded)
        if hashlib.sha256(raw).hexdigest() != key:
            raise ValueError("A surface image differs from its fingerprint.")


def import_image(path):
    from tools.port.editor.imported import decode_image_bytes
    if path.stat().st_size > 16 * 1024 * 1024:
        raise ValueError("Choose a PNG or JPEG up to 16 MiB.")
    w, h, pixels = decode_image_bytes(path.read_bytes())
    tw, th = gltf_level._pow2(w, 256), gltf_level._pow2(h, 256)
    resized = bytearray(gltf_level._resample(w, h, pixels, tw, th) if (tw, th) != (w, h) else pixels)
    resized[3::4] = b"\xff" * (tw*th)
    raw = struct.pack("<HH", tw, th) + resized
    return hashlib.sha256(raw).hexdigest(), base64.b64encode(raw).decode("ascii")


@lru_cache(maxsize=len(PRESETS))
def preset_pixels(name):
    data = bytearray()
    for y in range(128):
        for x in range(128):
            n = ((x*73 + y*37 + (x ^ y)*19 + x*y*11) % 29 - 14) / 100
            if name == "Ceramic tile":
                grout = min(x % 64, y % 64) < 3
                color = (183, 177, 155) if grout else (69, 101, 99) if (x//64 + y//64) % 2 else (217, 210, 183)
                shade = 1 + n*.25 - (.12 if min(x % 64, y % 64) == 3 else 0)
            elif name == "Red brick":
                row = y//24 if y < 96 else 4
                seam = y % 24 < 3 if y < 96 else y-96 < 3
                color = (160, 151, 130) if seam or (x + row*32) % 64 < 3 else (163, 82, 59)
                shade = 1 + n + .045 * (((x + row*32)//64 + row*3) % 3 - 1)
            elif name == "Oak planks":
                row = y//32
                color = (157, 112, 72)
                shade = (.57 if y % 32 < 2 or (x + row*32) % 128 < 2 else 1) + .06*math.sin(y*2 + math.sin(x*math.tau/128)*2) + n*.35
            elif name == "Cast concrete":
                color = (156, 155, 145)
                shade = 1 + n*.6 - (.25 if (x % 64 - 10)**2 + (y % 64 - 10)**2 < 6 else 0)
            elif name == "Terrazzo":
                seed = (x//3*37 + y//3*91) % 47
                color = (77, 86, 79) if seed < 5 else (191, 150, 116) if seed < 11 else (199, 195, 174)
                shade = 1 + n*.35
            else:
                color = (144, 154, 156)
                shade = 1 + .045 * math.sin(y*9) + n*.18
            data.extend(max(0, min(255, round(c*shade))) for c in color)
            data.append(255)
    return 128, 128, bytes(data)


def pixels(key, sources):
    if key in PRESETS:
        return preset_pixels(key)
    w, h, raw = decode_image(sources[key])
    return w, h, raw[4:]


def material(writer, cache, brush, sources, ceiling=False):
    image = brush["image"]
    key = ("surface", image, ceiling)
    if key not in cache:
        texture = ("texture", image)
        if texture not in cache:
            cache[texture] = writer.add_texture(image, *pixels(image, sources))
        cache[key] = writer.add_material(brush.get("label") or image, cache[texture], double_sided=False,
                                         extras={"editorCeiling": True} if ceiling else None)
    return cache[key]


def ceiling_material(mat):
    return mat.get("name") == "ceiling" or mat.get("extras", {}).get("editorCeiling") is True


def mapped_uv(uv, brush):
    a = math.radians(brush.get("angle", 0))
    c, s = math.cos(a), math.sin(a)
    tu, tv = brush.get("tileU", 100), brush.get("tileV", 100)
    du, dv = brush.get("shiftU", 0), brush.get("shiftV", 0)
    return [((u*c - v*s + du)/tu, (u*s + v*c + dv)/tv) for u, v in uv]


def planar_coords(face, u, y, v):
    if face in ("top", "bottom", "floor", "ceiling"):
        return u, -v
    if face in ("south", "north"):
        return (u if face == "south" else -u), -y
    return (v if face == "east" else -v), -y


def face_uv(points, parent, face, brush):
    world = brush.get("alignment") == "world"
    a = math.radians(parent["yaw"])
    c, s = math.cos(a), math.sin(a)
    coords = []
    for x, y, z in points:
        if not world:
            x, y, z = x-parent["x"], y-parent["y"], z-parent["z"]
        coords.append(planar_coords(face, x*c + z*s, y, -x*s + z*c))
    return mapped_uv(coords, brush)


def solid_faces(part, parent):
    from tools.port.editor.variant import footprint
    corners = [(x, part["y"] + h, z) for h in (0, part["height"]) for x, z in footprint(part)]
    for name, indices in zip(SOLID_FACES, CORNERS):
        points = [corners[i] for i in indices]
        brush = parent.get("finishes", {}).get(name)
        yield name, brush, points, face_uv(points, parent, name, brush or {})


def local_brush(item, face, brush):
    if brush.get("alignment") != "world":
        return brush
    offset = face_uv([(item["x"], item["y"], item["z"])], item, face, brush)[0]
    return dict(brush, alignment="object", shiftU=round((offset[0] % 1)*brush.get("tileU", 100), 5),
                shiftV=round((offset[1] % 1)*brush.get("tileV", 100), 5))


def preview_files(objects, sources, folder):
    import json
    from tools.port.editor import gallery
    from tools.port.editor.architecture import wall_parts
    from tools.port.scene import glb
    files = {}
    for item in objects:
        if item["kind"] not in ("Wall", "Crate") or not item.get("finishes"):
            continue
        local = {k: item[k] for k in ("kind", "length", "height", "width", "material", "finishes", "opening") if k in item}
        local["finishes"] = {face: local_brush(item, face, brush) for face, brush in item["finishes"].items()}
        key = hashlib.sha256(json.dumps(local, sort_keys=True).encode()).hexdigest()
        path = folder / (key + ".glb")
        if not path.is_file():
            local.update(id="preview", name="Painted surface", x=0, y=0, z=0, yaw=0)
            writer = glb.GltfWriter()
            materials = {}
            for suffix, part in wall_parts(local):
                gallery.add_solid(writer, dict(part, id=local["id"]+suffix), materials, local, sources)
            writer.write(path)
        files[item["id"]] = path.as_uri()
    return files
