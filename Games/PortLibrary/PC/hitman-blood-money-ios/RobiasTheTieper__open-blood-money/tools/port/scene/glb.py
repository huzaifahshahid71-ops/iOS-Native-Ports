"""A small glTF 2.0 reader and writer (binary `.glb` and `.gltf` with embedded data), and a PNG
codec, in plain Python with no extra packages.

The reader returns what a level needs: every node with its name, world matrix, custom
properties (`extras`, which Blender writes from an object's custom properties) and light,
and every mesh primitive as world-space triangles with their UVs, normals, vertex colours
and material. tools/port/scene/gltf_level.py turns that into a scene
(docs/modding/levels/new-scene.md, "Making a level in Blender").

    python -I tools/port/scene/glb.py info FILE.glb
"""
import base64
import json
import math
import struct
import sys
import zlib

GLB_MAGIC = 0x46546C67          # "glTF"
CHUNK_JSON = 0x4E4F534A
CHUNK_BIN = 0x004E4942

COMPONENTS = {5120: ("b", 1), 5121: ("B", 1), 5122: ("h", 2), 5123: ("H", 2), 5125: ("I", 4), 5126: ("f", 4)}
NORMALISE = {5120: 127.0, 5121: 255.0, 5122: 32767.0, 5123: 65535.0}
TYPE_SIZES = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT2": 4, "MAT3": 9, "MAT4": 16}
MODE_TRIANGLES = 4


# --------------------------------------------------------------------------- matrices (column-major, as glTF)

def mat_identity():
    return [1.0, 0, 0, 0, 0, 1.0, 0, 0, 0, 0, 1.0, 0, 0, 0, 0, 1.0]


def mat_mul(a, b):
    """a * b for column-major 4x4 matrices."""
    out = [0.0] * 16
    for c in range(4):
        for r in range(4):
            out[c * 4 + r] = sum(a[k * 4 + r] * b[c * 4 + k] for k in range(4))
    return out


def mat_trs(t=(0, 0, 0), q=(0, 0, 0, 1), s=(1, 1, 1)):
    x, y, z, w = q
    m = [1 - 2 * (y * y + z * z), 2 * (x * y + z * w), 2 * (x * z - y * w), 0,
         2 * (x * y - z * w), 1 - 2 * (x * x + z * z), 2 * (y * z + x * w), 0,
         2 * (x * z + y * w), 2 * (y * z - x * w), 1 - 2 * (x * x + y * y), 0,
         t[0], t[1], t[2], 1]
    for c in range(3):
        for r in range(3):
            m[c * 4 + r] *= s[c]
    return m


def mat_point(m, p):
    return tuple(m[r] * p[0] + m[4 + r] * p[1] + m[8 + r] * p[2] + m[12 + r] for r in range(3))


def mat_vector(m, v):
    return tuple(m[r] * v[0] + m[4 + r] * v[1] + m[8 + r] * v[2] for r in range(3))


def mat_normal(m, n):
    """Normal transform: inverse transpose of the upper 3x3."""
    a = [[m[c * 4 + r] for c in range(3)] for r in range(3)]
    det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
           + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    if abs(det) < 1e-12:
        return n
    cof = [[(a[(r + 1) % 3][(c + 1) % 3] * a[(r + 2) % 3][(c + 2) % 3] -
             a[(r + 1) % 3][(c + 2) % 3] * a[(r + 2) % 3][(c + 1) % 3]) for c in range(3)] for r in range(3)]
    out = [sum(cof[r][c] * n[c] for c in range(3)) / det for r in range(3)]
    length = math.sqrt(sum(v * v for v in out)) or 1.0
    return tuple(v / length for v in out)


def mat_determinant3(m):
    a = [[m[c * 4 + r] for c in range(3)] for r in range(3)]
    return (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0])
            + a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))


# --------------------------------------------------------------------------- PNG

def png_decode(data):
    """(width, height, RGBA bytes) of a non-interlaced PNG of any colour type and bit depth."""
    if data[:8] != b"\x89PNG\r\n\x1a\n":
        raise ValueError("not a PNG file")
    pos = 8
    idat = bytearray()
    palette = None
    trns = None
    while pos < len(data):
        length, kind = struct.unpack_from(">I4s", data, pos)
        body = data[pos + 8:pos + 8 + length]
        pos += 12 + length
        if kind == b"IHDR":
            width, height, depth, colour, _, _, interlace = struct.unpack(">IIBBBBB", body)
            if interlace:
                raise ValueError("interlaced PNGs are not supported; save without interlacing")
        elif kind == b"PLTE":
            palette = [tuple(body[i:i + 3]) for i in range(0, len(body), 3)]
        elif kind == b"tRNS":
            trns = bytes(body)
        elif kind == b"IDAT":
            idat += body
        elif kind == b"IEND":
            break
    channels = {0: 1, 2: 3, 3: 1, 4: 2, 6: 4}[colour]
    bits = channels * depth
    stride = (width * bits + 7) // 8
    bpp = max(1, bits // 8)
    raw = zlib.decompress(bytes(idat))
    rows = []
    prev = bytearray(stride)
    at = 0
    for _ in range(height):
        filt = raw[at]
        line = bytearray(raw[at + 1:at + 1 + stride])
        at += 1 + stride
        if filt == 1:
            for i in range(bpp, stride):
                line[i] = (line[i] + line[i - bpp]) & 0xFF
        elif filt == 2:
            for i in range(stride):
                line[i] = (line[i] + prev[i]) & 0xFF
        elif filt == 3:
            for i in range(stride):
                left = line[i - bpp] if i >= bpp else 0
                line[i] = (line[i] + ((left + prev[i]) >> 1)) & 0xFF
        elif filt == 4:
            for i in range(stride):
                a = line[i - bpp] if i >= bpp else 0
                b = prev[i]
                c = prev[i - bpp] if i >= bpp else 0
                p = a + b - c
                pa, pb, pc = abs(p - a), abs(p - b), abs(p - c)
                pred = a if pa <= pb and pa <= pc else (b if pb <= pc else c)
                line[i] = (line[i] + pred) & 0xFF
        rows.append(line)
        prev = line
    out = bytearray()
    maxv = (1 << depth) - 1
    for line in rows:
        if depth == 16:
            samples = [line[i] for i in range(0, len(line), 2)]
        elif depth == 8:
            samples = line
        else:
            samples = []
            for byte in line:
                for shift in range(8 - depth, -1, -depth):
                    samples.append((byte >> shift) & maxv)
        for x in range(width):
            if colour == 3:
                index = samples[x]
                r, g, b = palette[index]
                a = trns[index] if trns and index < len(trns) else 255
            elif colour in (0, 4):
                v = samples[x * channels]
                v = v * 255 // maxv if depth < 8 else v
                r = g = b = v
                a = samples[x * channels + 1] if colour == 4 else 255
            else:
                r, g, b = samples[x * channels:x * channels + 3]
                a = samples[x * channels + 3] if colour == 6 else 255
            out += bytes((r, g, b, a))
    return width, height, bytes(out)


def png_encode(width, height, rgba):
    """An RGBA 8-bit PNG (filter 'sub' on every row)."""
    raw = bytearray()
    stride = width * 4
    for y in range(height):
        line = rgba[y * stride:(y + 1) * stride]
        raw.append(1)
        raw += bytes(line[:4])
        raw += bytes((line[i] - line[i - 4]) & 0xFF for i in range(4, stride))

    def chunk(kind, body):
        return struct.pack(">I", len(body)) + kind + body + struct.pack(">I", zlib.crc32(kind + body) & 0xFFFFFFFF)
    return (b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", struct.pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)) +
            chunk(b"IDAT", zlib.compress(bytes(raw), 9)) + chunk(b"IEND", b""))


# --------------------------------------------------------------------------- reading

class Gltf:
    """A parsed glTF asset: `json` and the binary buffers."""

    def __init__(self, doc, buffers):
        self.json = doc
        self.buffers = buffers

    @classmethod
    def load(cls, path):
        with open(path, "rb") as f:
            return cls.from_bytes(f.read())

    @classmethod
    def from_bytes(cls, data):
        if data[:4] == b"glTF":
            if len(data) < 12:
                raise ValueError("Incomplete GLB header")
            _, version, length = struct.unpack_from("<III", data, 0)
            if length != len(data):
                raise ValueError("GLB length differs from its header")
            if version != 2:
                raise ValueError(f"glTF version {version}; only 2 is supported")
            pos = 12
            doc, binary = None, b""
            while pos < length:
                if length - pos < 8:
                    raise ValueError("Incomplete GLB chunk header")
                size, kind = struct.unpack_from("<II", data, pos)
                if size > length - pos - 8:
                    raise ValueError("Incomplete GLB chunk")
                body = data[pos + 8:pos + 8 + size]
                pos += 8 + size
                if kind == CHUNK_JSON:
                    doc = json.loads(body.decode("utf-8"))
                elif kind == CHUNK_BIN and not binary:
                    binary = body
        else:
            doc = json.loads(data.decode("utf-8"))
            binary = b""
        if not isinstance(doc, dict):
            raise ValueError("Missing glTF document")
        buffers = []
        for i, b in enumerate(doc.get("buffers", [])):
            uri = b.get("uri")
            if uri is None:
                buffers.append(binary)
            elif uri.startswith("data:"):
                buffers.append(base64.b64decode(uri.split(",", 1)[1]))
            else:
                raise ValueError(f"buffer {i} is an external file ({uri}); export as .glb or embed the data")
        return cls(doc, buffers)

    def view_bytes(self, index):
        v = self.json["bufferViews"][index]
        buf = self.buffers[v["buffer"]]
        start = v.get("byteOffset", 0)
        return buf[start:start + v["byteLength"]], v.get("byteStride")

    def accessor(self, index):
        """A list of tuples (or scalars) of an accessor, normalised integers as floats."""
        a = self.json["accessors"][index]
        if "sparse" in a:
            raise ValueError("sparse accessors are not supported")
        code, size = COMPONENTS[a["componentType"]]
        n = TYPE_SIZES[a["type"]]
        count = a["count"]
        if "bufferView" not in a:
            values = [(0,) * n] * count
        else:
            data, stride = self.view_bytes(a["bufferView"])
            offset = a.get("byteOffset", 0)
            stride = stride or size * n
            fmt = "<" + code * n
            values = [struct.unpack_from(fmt, data, offset + i * stride) for i in range(count)]
        if a.get("normalized") and a["componentType"] in NORMALISE:
            scale = NORMALISE[a["componentType"]]
            values = [tuple(max(-1.0, v / scale) for v in t) for t in values]
        if n == 1:
            return [t[0] for t in values]
        return values

    def image(self, index):
        """(width, height, RGBA) of an image (PNG; JPEG is not supported)."""
        img = self.json["images"][index]
        if "bufferView" in img:
            data, _ = self.view_bytes(img["bufferView"])
        elif img.get("uri", "").startswith("data:"):
            data = base64.b64decode(img["uri"].split(",", 1)[1])
        else:
            raise ValueError(f"image {index} ({img.get('uri')}) is not embedded; export as .glb")
        if data[:8] != b"\x89PNG\r\n\x1a\n":
            raise ValueError(f"image {index} ({img.get('name', '')}) is not a PNG; use PNG textures")
        return png_decode(bytes(data))

    # ------------------------------------------------------------------ scene

    def nodes(self):
        """Every node of the default scene: dicts with index, name, world (matrix), mesh,
        extras, light (index) and parent name."""
        doc = self.json
        scene = doc.get("scenes", [{}])[doc.get("scene", 0)] if doc.get("scenes") else {"nodes": list(range(len(doc.get("nodes", []))))}
        out = []

        def visit(index, parent_matrix, parent):
            n = doc["nodes"][index]
            if "matrix" in n:
                local = list(n["matrix"])
            else:
                local = mat_trs(n.get("translation", (0, 0, 0)), n.get("rotation", (0, 0, 0, 1)), n.get("scale", (1, 1, 1)))
            world = mat_mul(parent_matrix, local)
            light = n.get("extensions", {}).get("KHR_lights_punctual", {}).get("light")
            out.append({"index": index, "name": n.get("name", f"node{index}"), "world": world, "mesh": n.get("mesh"),
                        "extras": n.get("extras") or {}, "light": light, "parent": parent})
            for child in n.get("children", []):
                visit(child, world, n.get("name", f"node{index}"))

        for root in scene.get("nodes", []):
            visit(root, mat_identity(), None)
        return out

    def lights(self):
        return self.json.get("extensions", {}).get("KHR_lights_punctual", {}).get("lights", [])

    def mesh_primitives(self, mesh_index, world):
        """[(material index, positions, normals, uvs, colours, triangles)] of a mesh in world
        space. Triangles keep the glTF winding; a mirroring transform flips them back."""
        mesh = self.json["meshes"][mesh_index]
        flip = mat_determinant3(world) < 0
        out = []
        for prim in mesh["primitives"]:
            if prim.get("mode", MODE_TRIANGLES) != MODE_TRIANGLES:
                continue
            attrs = prim["attributes"]
            pos = [mat_point(world, p) for p in self.accessor(attrs["POSITION"])]
            nrm = [mat_normal(world, n) for n in self.accessor(attrs["NORMAL"])] if "NORMAL" in attrs else None
            uv = self.accessor(attrs["TEXCOORD_0"]) if "TEXCOORD_0" in attrs else [(0.0, 0.0)] * len(pos)
            col = None
            if "COLOR_0" in attrs:
                col = [tuple(c) + (1.0,) * (4 - len(c)) for c in self.accessor(attrs["COLOR_0"])]
                if self.json["accessors"][attrs["COLOR_0"]]["componentType"] != 5126 and \
                        not self.json["accessors"][attrs["COLOR_0"]].get("normalized"):
                    col = [tuple(v / 255.0 for v in c) for c in col]
            idx = self.accessor(prim["indices"]) if "indices" in prim else list(range(len(pos)))
            tris = [(idx[i], idx[i + 1], idx[i + 2]) for i in range(0, len(idx) - 2, 3)]
            if flip:
                tris = [(a, c, b) for a, b, c in tris]
            out.append((prim.get("material"), pos, nrm, uv, col, tris))
        return out


# --------------------------------------------------------------------------- writing

class GltfWriter:
    """Builds a .glb: add meshes (one primitive per material), nodes, materials with
    embedded PNG textures and KHR_lights_punctual lights."""

    def __init__(self, generator="Open Blood Money gltf writer"):
        self.doc = {"asset": {"version": "2.0", "generator": generator}, "scene": 0, "scenes": [{"nodes": []}],
                    "nodes": [], "meshes": [], "materials": [], "textures": [], "images": [], "samplers": [],
                    "accessors": [], "bufferViews": [], "buffers": [{"byteLength": 0}]}
        self.bin = bytearray()
        self.lights = []

    def _view(self, data, target=None):
        while len(self.bin) % 4:
            self.bin.append(0)
        view = {"buffer": 0, "byteOffset": len(self.bin), "byteLength": len(data)}
        if target:
            view["target"] = target
        self.bin += data
        self.doc["bufferViews"].append(view)
        return len(self.doc["bufferViews"]) - 1

    def _accessor(self, values, kind, component=5126, target=None, bounds=False):
        n = TYPE_SIZES[kind]
        code = COMPONENTS[component][0]
        flat = [v for t in values for v in (t if n > 1 else (t,))]
        view = self._view(struct.pack("<" + code * len(flat), *flat), target)
        acc = {"bufferView": view, "componentType": component, "count": len(values), "type": kind}
        if bounds:
            acc["min"] = [min(t[i] for t in values) for i in range(n)]
            acc["max"] = [max(t[i] for t in values) for i in range(n)]
        self.doc["accessors"].append(acc)
        return len(self.doc["accessors"]) - 1

    def add_texture(self, name, width, height, rgba, nearest=False, png=None):
        view = self._view(png if png is not None else png_encode(width, height, rgba))
        self.doc["images"].append({"name": name, "bufferView": view, "mimeType": "image/png"})
        sampler = {"magFilter": 9728 if nearest else 9729, "minFilter": 9728 if nearest else 9729}
        self.doc["samplers"].append(sampler)
        self.doc["textures"].append({"source": len(self.doc["images"]) - 1, "sampler": len(self.doc["samplers"]) - 1})
        return len(self.doc["textures"]) - 1

    def add_material(self, name, texture=None, colour=(1, 1, 1, 1), alpha_mode="OPAQUE", alpha_cutoff=0.5,
                     double_sided=True, extras=None):
        pbr = {"baseColorFactor": list(colour), "metallicFactor": 0.0, "roughnessFactor": 1.0}
        if texture is not None:
            pbr["baseColorTexture"] = {"index": texture}
        mat = {"name": name, "pbrMetallicRoughness": pbr, "doubleSided": double_sided}
        if alpha_mode != "OPAQUE":
            mat["alphaMode"] = alpha_mode
            if alpha_mode == "MASK":
                mat["alphaCutoff"] = alpha_cutoff
        if extras:
            mat["extras"] = extras
        self.doc["materials"].append(mat)
        return len(self.doc["materials"]) - 1

    def add_mesh(self, name, primitives, colors=None):
        """primitives: [(material or None, positions, normals or None, uvs, triangles)]."""
        prims = []
        for material, pos, nrm, uv, tris in primitives:
            attrs = {"POSITION": self._accessor(pos, "VEC3", target=34962, bounds=True)}
            if colors and colors[len(prims)]:
                attrs["COLOR_0"] = self._accessor(colors[len(prims)], "VEC4", target=34962)
            if nrm:
                attrs["NORMAL"] = self._accessor(nrm, "VEC3", target=34962)
            if uv:
                attrs["TEXCOORD_0"] = self._accessor(uv, "VEC2", target=34962)
            flat = [i for t in tris for i in t]
            component = 5123 if len(pos) < 65536 else 5125
            indices = self._accessor(flat, "SCALAR", component, target=34963)
            p = {"attributes": attrs, "indices": indices, "mode": MODE_TRIANGLES}
            if material is not None:
                p["material"] = material
            prims.append(p)
        self.doc["meshes"].append({"name": name, "primitives": prims})
        return len(self.doc["meshes"]) - 1

    def add_light(self, name, kind="point", colour=(1, 1, 1), intensity=1.0, range_=None):
        light = {"name": name, "type": kind, "color": list(colour), "intensity": intensity}
        if range_:
            light["range"] = range_
        self.lights.append(light)
        return len(self.lights) - 1

    def add_node(self, name, mesh=None, translation=None, rotation=None, scale=None, extras=None, light=None):
        node = {"name": name}
        if mesh is not None:
            node["mesh"] = mesh
        if translation:
            node["translation"] = list(translation)
        if rotation:
            node["rotation"] = list(rotation)
        if scale:
            node["scale"] = list(scale)
        if extras:
            node["extras"] = extras
        if light is not None:
            node["extensions"] = {"KHR_lights_punctual": {"light": light}}
        self.doc["nodes"].append(node)
        self.doc["scenes"][0]["nodes"].append(len(self.doc["nodes"]) - 1)
        return len(self.doc["nodes"]) - 1

    def to_bytes(self):
        doc = dict(self.doc)
        for key in ("textures", "images", "samplers", "materials"):
            if not doc[key]:
                del doc[key]
        if self.lights:
            doc["extensionsUsed"] = ["KHR_lights_punctual"]
            doc["extensions"] = {"KHR_lights_punctual": {"lights": self.lights}}
        while len(self.bin) % 4:
            self.bin.append(0)
        doc["buffers"] = [{"byteLength": len(self.bin)}]
        text = json.dumps(doc, separators=(",", ":")).encode("utf-8")
        text += b" " * (-len(text) % 4)
        out = struct.pack("<III", GLB_MAGIC, 2, 12 + 8 + len(text) + 8 + len(self.bin))
        out += struct.pack("<II", len(text), CHUNK_JSON) + text
        out += struct.pack("<II", len(self.bin), CHUNK_BIN) + bytes(self.bin)
        return out

    def write(self, path):
        with open(path, "wb") as f:
            return f.write(self.to_bytes())


def main(argv):
    if len(argv) == 2 and argv[0] == "info":
        g = Gltf.load(argv[1])
        for n in g.nodes():
            extra = f" extras {n['extras']}" if n["extras"] else ""
            pos = mat_point(n["world"], (0, 0, 0))
            print(f"{n['name']:32s} mesh {n['mesh']} light {n['light']} at ({pos[0]:.2f}, {pos[1]:.2f}, {pos[2]:.2f}){extra}")
        for i, m in enumerate(g.json.get("materials", [])):
            print("material", i, m.get("name"), m.get("alphaMode", "OPAQUE"))
        return 0
    print(__doc__)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
