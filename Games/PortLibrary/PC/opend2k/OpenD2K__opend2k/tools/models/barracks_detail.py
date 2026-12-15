"""Small fittings shared by the alternate Reimagined barracks generators."""

import math

import building_common as BC
import heavy_factory_kit as HF
from mathutils import Vector


class GateFace:
    """An oblique entrance serving a straight passage directed south.

    Widths on the front are specified in east-west projection. This keeps
    both jambs out of the walk lane regardless of the face's bearing.
    The trim and its fixtures project along the outward normal.
    """

    def __init__(self, x, y, angle):
        self.x, self.y = x, y
        self.slope = math.tan(angle)
        self.normal = Vector((math.sin(angle), -math.cos(angle), 0.0))
        self.across = Vector((math.cos(angle), math.sin(angle), 0.0))

    def front(self, x):
        return self.y + self.slope * (x - self.x)

    def point(self, x, relief, z):
        return Vector((x, self.front(x), z)) + relief * self.normal

    def mount(self, part, x, old_y, relief=0):
        """Rotate an existing fitting about its seat without shearing it."""
        origin = self.point(x, relief, 0)
        for v in part.data.vertices:
            u, y, z = v.co
            v.co = origin + (u - x) * self.across + (old_y - y) * self.normal + Vector((0, 0, z))
        part.data.update()


PAVING = "covered_paving"


def covered_paving():
    """Basalt inside a door, beyond the layer of sand on exterior paths."""
    BC.V3.COL[PAVING] = (0.193, 0.177, 0.172)
    BC.V3.SPEC[PAVING] = (0.08, 0.79, "paint")
    BC.KIND[PAVING] = "sheltered"
    BC.WEAR["sheltered"] = (0.07, 0.01, 0.11, 0.48, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0)


def in_shadow(T, ctx, cur, front, slope=0.0):
    """Fade windblown dust with distance from the edge of the vault."""
    x, y = ctx["pos"].outputs["X"], ctx["pos"].outputs["Y"]
    depth = T.opf("SUBTRACT", y, T.opf("MULTIPLY", x, slope))
    sand = T.remap(depth, (front - 1.3) * BC.PX, (front + 4.1) * BC.PX, 0.72, 0.0)
    drift = T.remap(T.noise(11.0, 3.0, offset=29.0), 0.32, 0.69, 0.28, 1.0)
    return T.mix(T.mul(sand, drift), cur, T.rgb((0.508, 0.43, 0.31)))


def lighting(main, moving, glow_materials):
    """Keep the light sources themselves in the non-baked emissive node.

    The game places pools of light via the fx anchors. The apertures need
    a separate emissive material so they stay readable after sunset.
    """
    glow = next(parts for parts, node, *_ in moving if node == "glow")
    keep = []
    for part in main:
        materials = part.data.materials
        mat = materials[0] if len(materials) == 1 else None
        if mat is None or mat.name not in glow_materials:
            keep.append(part)
            continue
        materials[0] = HF.glow_material(*glow_materials[mat.name])
        glow.append(part)
    main[:] = keep


def lamp_radii(anchors, steady, working):
    """Limit the overlap of adjacent light pools without dimming the lamps."""
    for i, (name, p, size, *extra) in enumerate(anchors):
        if name.startswith("fx_light_"):
            anchors[i] = (name, p, size * steady, *extra)
        elif name.startswith("fx_work_"):
            anchors[i] = (name, p, size * working, *extra)


def fire_points(main, moving, anchors, points, damaged, char, ember):
    """Identical fire positions in both life states. The damaged shell
    carries a bed of coals under the moving flames and smoke of the engine.
    """
    glow = next(parts for parts, node, *_ in moving if node == "glow")
    for i, p in enumerate(points):
        anchors.append((f"fx_fire_{i}", p, 0.76))
        if not damaged:
            continue
        for j in range(6):
            a = 2.4 * j + 0.93 * i
            radial = Vector((math.cos(a), math.sin(a), 0.0))
            cross = Vector((-radial.y, radial.x, 0.0))
            v = Vector(p) + 0.6 * math.sqrt(j) * radial
            v.z -= 0.13
            main.append(BC.tube("char", v - 0.8 * cross, v + 0.9 * cross, 0.61 - 0.022 * j, char, 5, 0.32))
            v.z += 0.35 - 0.015 * j
            tip = v + 0.78 * radial + Vector((0, 0, 0.24 * (j % 3)))
            coal = BC.tube("ember", v, tip, 0.19 - 0.012 * j, ember, 5, 0.061)
            coal.data.materials[0] = HF.glow_material("GLOW_coal", (1.0, 0.283, 0.049), 2.1)
            glow.append(coal)


def retain(parts, prefixes, names=()):
    """Mark the small overlays which would otherwise collapse into their backing."""
    for part in parts:
        if part.name in names or part.name.startswith(prefixes):
            group = part.vertex_groups.new(name="lod_keep")
            group.add([v.index for v in part.data.vertices], 1.0, "REPLACE")


def export_lod(export, root, path, ratio):
    """Collapse the body around the reserved pieces, inside the same triangle budget.

    The parts share the main mesh and atlas. Blender joins their groups by
    name. A zero collapse weight keeps both sides of each raised seam.
    """
    main = next(o for o in root.children if o.name == "main")
    keep = main.vertex_groups["lod_keep"]
    modifier = main.modifiers.new("body_collapse", "DECIMATE")
    try:
        modifier.decimate_type = "COLLAPSE"
        modifier.ratio = ratio
        modifier.vertex_group = keep.name
        modifier.invert_vertex_group = True
        modifier.vertex_group_factor = 0.01
        modifier.use_collapse_triangulate = True
        # The kit still rebuilds the sharp edges and weighted normals.
        # All reduction is already in the first modifier.
        return export(root, path, 1.0, whole=3500)
    finally:
        main.modifiers.remove(modifier)


def compact_lod(path):
    """Retain the base-colour texture binding used by geometryOnly.

    The engine reads the real maps from the full model. Single-texel PNGs
    keep the same slots valid for glTF readers without duplicating atlases.
    """
    import struct
    import zlib

    import reimagined_kit as kit

    def chunk(tag, data):
        return struct.pack(">I", len(data)) + tag + data + struct.pack(">I", zlib.crc32(tag + data))

    def pixel(rgb):
        header = struct.pack(">2I5B", 1, 1, 8, 2, 0, 0, 0)
        return b"\x89PNG\r\n\x1a\n" + chunk(b"IHDR", header) + chunk(b"IDAT", zlib.compress(bytes((0, *rgb)))) + chunk(b"IEND", b"")

    doc, data = kit.read_glb(path)
    views = [data[v.get("byteOffset", 0) : v.get("byteOffset", 0) + v["byteLength"]] for v in doc["bufferViews"]]
    colors = {"tank_emit": (0, 0, 0), "tank_mr": (255, 202, 0)}
    for image in doc.get("images", ()):
        if "bufferView" in image:
            views[image["bufferView"]] = pixel(colors.get(image.get("name"), (166, 155, 136)))
            image["mimeType"] = "image/png"
    kit.write_glb(path, doc, views)
