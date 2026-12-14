#!/usr/bin/env python3
"""Write the showcase level as a .glb, the way a modder would export it from Blender.

    python -I tools/port/scene/make_showcase_glb.py [OUT.glb]

Everything is generated here: the geometry (a double-height hall with stairs up to a
gallery, an office through one doorway and a storeroom through another, columns, crates,
barrels, a table, shelves, lamps), the textures (drawn procedurally into PNGs) and the
lights, actors and routes. The level follows the naming conventions of
docs/modding/levels/new-scene.md ("Making a level in Blender"); tools/port/scene/specs/showcase.json
builds it with gltf_level.py. Coordinates below are Blender's: x east, y north, z up, metres.
"""
import math
import sys
from pathlib import Path

ROOT_DIR = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT_DIR))

from tools.port.scene import glb  # noqa: E402

DEFAULT_OUT = Path(__file__).resolve().parent / "levels" / "showcase.glb"


def b2g(p):
    """Blender (x, y, z up) to glTF (x, y up, z = -y), as Blender's exporter writes it."""
    return (p[0], p[2], -p[1])


# --------------------------------------------------------------------------- textures

def _hash(ix, iy, seed):
    h = (ix * 374761393 + iy * 668265263 + seed * 2147483647) & 0xFFFFFFFF
    h = ((h ^ (h >> 13)) * 1274126177) & 0xFFFFFFFF
    return ((h ^ (h >> 16)) & 0xFFFF) / 65535.0


def value_noise(x, y, period, seed):
    """Tileable value noise in [0, 1] with a lattice of `period` cells over [0, 1)."""
    fx, fy = x * period, y * period
    ix, iy = int(math.floor(fx)), int(math.floor(fy))
    tx, ty = fx - ix, fy - iy
    tx, ty = tx * tx * (3 - 2 * tx), ty * ty * (3 - 2 * ty)
    a = _hash(ix % period, iy % period, seed)
    b = _hash((ix + 1) % period, iy % period, seed)
    c = _hash(ix % period, (iy + 1) % period, seed)
    d = _hash((ix + 1) % period, (iy + 1) % period, seed)
    return a + (b - a) * tx + (c - a) * ty + (a - b - c + d) * tx * ty


def fbm(x, y, seed, octaves=4, base=4):
    total, amp, norm = 0.0, 1.0, 0.0
    for o in range(octaves):
        total += amp * value_noise(x, y, base << o, seed + o)
        norm += amp
        amp *= 0.5
    return total / norm


def image(size, fn):
    px = bytearray()
    for y in range(size):
        for x in range(size):
            r, g, b, a = fn(x / size, y / size, x, y)
            px += bytes((max(0, min(255, int(r))), max(0, min(255, int(g))), max(0, min(255, int(b))),
                         max(0, min(255, int(a)))))
    return bytes(px)


def tex_marble_tiles(size=128):
    """Two-by-two marble tiles, cream and grey-green, with grout."""
    def fn(u, v, x, y):
        tile = (int(u * 2) + int(v * 2)) % 2
        lu, lv = (u * 2) % 1, (v * 2) % 1
        if lu < 0.03 or lv < 0.03:
            return 70, 66, 60, 255
        n = fbm(u, v, 11 + tile, 4, 4)
        vein = abs(math.sin((u * 3 + v * 5 + n * 4) * math.pi))
        vein = 1 - 0.35 * max(0.0, 1 - vein * 6)
        base = (222, 214, 196) if tile == 0 else (150, 160, 150)
        k = (0.85 + 0.25 * n) * vein
        return base[0] * k, base[1] * k, base[2] * k, 255
    return image(size, fn)


def tex_plaster(size=128):
    def fn(u, v, x, y):
        n = fbm(u, v, 3, 5, 4)
        k = 0.82 + 0.3 * n
        return 214 * k, 196 * k, 170 * k, 255
    return image(size, fn)


def tex_planks(size=128):
    """Four planks with grain, warm brown."""
    def fn(u, v, x, y):
        plank = int(v * 4)
        lv = (v * 4) % 1
        if lv < 0.04:
            return 50, 30, 18, 255
        offset = _hash(plank, 0, 5)
        grain = fbm((u + offset) % 1.0, v * 0.25 + plank * 0.25, 7, 4, 4)
        ring = 0.5 + 0.5 * math.sin((u * 16 + grain * 10 + offset * 7) * math.pi)
        k = 0.7 + 0.25 * grain + 0.12 * ring + 0.1 * (offset - 0.5)
        return 150 * k, 98 * k, 58 * k, 255
    return image(size, fn)


def tex_brick(size=128):
    """Red brick in stretcher bond (stored as 16 colours)."""
    def fn(u, v, x, y):
        row = int(v * 8)
        lu = (u * 4 + (0.5 if row % 2 else 0.0)) % 1
        lv = (v * 8) % 1
        if lv < 0.12 or lu < 0.04:
            return 120, 116, 108, 255
        brick = _hash(int(u * 4 + (0.5 if row % 2 else 0.0)), row, 9)
        n = fbm(u, v, 21, 3, 8)
        k = 0.75 + 0.2 * brick + 0.2 * n
        return 150 * k, 70 * k, 50 * k, 255
    return image(size, fn)


def tex_wallpaper(size=128):
    """Green damask-like stripes."""
    def fn(u, v, x, y):
        stripe = (u * 8) % 1
        motif = 0.5 + 0.5 * math.cos(u * 16 * math.pi) * math.cos(v * 8 * math.pi)
        if stripe < 0.08:
            return 180, 160, 100, 255
        k = 0.8 + 0.15 * motif + 0.1 * fbm(u, v, 31, 3, 4)
        return 60 * k, 100 * k, 80 * k, 255
    return image(size, fn)


def tex_concrete(size=64):
    def fn(u, v, x, y):
        n = fbm(u, v, 41, 4, 4)
        speck = 0.9 if _hash(x, y, 42) > 0.93 else 1.0
        k = (0.7 + 0.35 * n) * speck
        return 160 * k, 158 * k, 152 * k, 255
    return image(size, fn)


def tex_ceiling(size=64):
    def fn(u, v, x, y):
        lu, lv = (u * 2) % 1, (v * 2) % 1
        if lu < 0.05 or lv < 0.05:
            return 120, 118, 112, 255
        k = 0.9 + 0.1 * fbm(u, v, 51, 3, 4)
        return 205 * k, 205 * k, 200 * k, 255
    return image(size, fn)


def tex_grille(size=64):
    """Wrought-iron railing: bars and a scroll band, transparent between (alpha 0)."""
    def fn(u, v, x, y):
        bar = (u * 8) % 1 < 0.18
        rail = v < 0.08 or v > 0.92 or abs(v - 0.5) < 0.04
        cx, cy = (u * 4) % 1 - 0.5, (v * 2) % 1 - 0.5
        ring = abs(math.hypot(cx, cy * 2) - 0.32) < 0.05 and 0.25 < v < 0.75
        if bar or rail or ring:
            k = 0.8 + 0.2 * _hash(x, y, 61)
            return 40 * k, 38 * k, 36 * k, 255
        return 0, 0, 0, 0
    return image(size, fn)


def tex_glass(size=32):
    """Tinted glass with a frosted band, alpha about 0.4."""
    def fn(u, v, x, y):
        frost = 0.25 < v < 0.75
        a = 150 if frost else 90
        return 170, 205, 215, a
    return image(size, fn)


def tex_crate(size=64):
    """Crate side: planks with a dark frame."""
    def fn(u, v, x, y):
        if u < 0.1 or u > 0.9 or v < 0.1 or v > 0.9 or abs(u - v) < 0.07:
            k = 0.55
        else:
            k = 0.85 + 0.15 * fbm(u, v * 0.3, 71, 3, 4)
            if (v * 5) % 1 < 0.05:
                k = 0.5
        return 175 * k, 130 * k, 80 * k, 255
    return image(size, fn)


# --------------------------------------------------------------------------- geometry

class Mesh:
    """Triangles per material, in Blender space."""

    def __init__(self):
        self.parts = {}

    def _part(self, material):
        return self.parts.setdefault(material, ([], [], []))

    def quad(self, material, p0, p1, p2, p3, uv):
        pos, uvs, tris = self._part(material)
        base = len(pos)
        pos += [b2g(p) for p in (p0, p1, p2, p3)]
        uvs += list(uv)
        tris += [(base, base + 1, base + 2), (base, base + 2, base + 3)]

    def tri(self, material, p0, p1, p2, uv):
        pos, uvs, tris = self._part(material)
        base = len(pos)
        pos += [b2g(p) for p in (p0, p1, p2)]
        uvs += list(uv)
        tris.append((base, base + 1, base + 2))

    def rect(self, material, origin, du, dv, u0, u1, v0, v1, tile=1.0, cell=1.0, uv_origin=(0.0, 0.0), flip_v=True,
             back=False):
        """A rectangle origin + du * u + dv * v for u in u0..u1, v in v0..v1 (du, dv unit),
        split into cells of about `cell` metres; UVs are u / tile and (top - v) / tile. It
        faces du x dv (counter-clockwise from the front, as glTF), or the other way if back."""
        nu = max(1, int(round((u1 - u0) / cell)))
        nv = max(1, int(round((v1 - v0) / cell)))
        for i in range(nu):
            for j in range(nv):
                ua, ub = u0 + (u1 - u0) * i / nu, u0 + (u1 - u0) * (i + 1) / nu
                va, vb = v0 + (v1 - v0) * j / nv, v0 + (v1 - v0) * (j + 1) / nv

                def p(u, v):
                    return tuple(origin[k] + du[k] * u + dv[k] * v for k in range(3))

                def t(u, v):
                    return ((u + uv_origin[0]) / tile, ((-v if flip_v else v) + uv_origin[1]) / tile)
                corners = [p(ua, va), p(ub, va), p(ub, vb), p(ua, vb)]
                uv = [t(ua, va), t(ub, va), t(ub, vb), t(ua, vb)]
                if back:
                    corners.reverse()
                    uv.reverse()
                self.quad(material, *corners, uv)

    def box(self, material, lo, hi, tile=1.0, faces="nsewtb", cell=1.0, whole=False):
        """An axis-aligned box. whole=True maps the texture once on each face."""
        x0, y0, z0 = lo
        x1, y1, z1 = hi

        def face(origin, du, dv, lu, lv):
            if whole:
                p = [tuple(origin[k] + du[k] * a * lu + dv[k] * b * lv for k in range(3))
                     for a, b in ((0, 0), (1, 0), (1, 1), (0, 1))]
                self.quad(material, *p, ((0, 1), (1, 1), (1, 0), (0, 0)))
            else:
                self.rect(material, origin, du, dv, 0, lu, 0, lv, tile=tile, cell=cell)
        if "s" in faces:
            face((x0, y0, z0), (1, 0, 0), (0, 0, 1), x1 - x0, z1 - z0)
        if "n" in faces:
            face((x1, y1, z0), (-1, 0, 0), (0, 0, 1), x1 - x0, z1 - z0)
        if "w" in faces:
            face((x0, y1, z0), (0, -1, 0), (0, 0, 1), y1 - y0, z1 - z0)
        if "e" in faces:
            face((x1, y0, z0), (0, 1, 0), (0, 0, 1), y1 - y0, z1 - z0)
        if "t" in faces:
            face((x0, y0, z1), (1, 0, 0), (0, 1, 0), x1 - x0, y1 - y0)
        if "b" in faces:
            face((x0, y1, z0), (1, 0, 0), (0, -1, 0), x1 - x0, y1 - y0)

    def prism(self, material, centre, radius, z0, z1, sides=8, tile=1.0, caps=True, phase=0.0):
        """A vertical prism (octagonal column, cylinder) with planar-wrapped UVs."""
        cx, cy = centre
        ring = [(cx + radius * math.cos(phase + 2 * math.pi * k / sides), cy + radius * math.sin(phase + 2 * math.pi * k / sides))
                for k in range(sides + 1)]
        circumference = 2 * math.pi * radius
        for k in range(sides):
            (ax, ay), (bx, by) = ring[k], ring[k + 1]
            ua, ub = circumference * k / sides / tile, circumference * (k + 1) / sides / tile
            self.quad(material, (ax, ay, z0), (bx, by, z0), (bx, by, z1), (ax, ay, z1),
                      ((ua, 0), (ub, 0), (ub, -(z1 - z0) / tile), (ua, -(z1 - z0) / tile)))
        if caps:
            for z in (z0, z1):
                for k in range(sides):
                    (ax, ay), (bx, by) = ring[k], ring[k + 1]
                    if z == z0:
                        (ax, ay), (bx, by) = (bx, by), (ax, ay)
                    self.tri(material, (cx, cy, z), (ax, ay, z), (bx, by, z),
                             ((0.5, 0.5), (0.5 + 0.5 * math.cos(2 * math.pi * k / sides), 0.5 + 0.5 * math.sin(2 * math.pi * k / sides)),
                              (0.5 + 0.5 * math.cos(2 * math.pi * (k + 1) / sides), 0.5 + 0.5 * math.sin(2 * math.pi * (k + 1) / sides))))

    def sphere(self, material, centre, radius, rings=8, segments=12):
        def p(i, j):
            th = math.pi * i / rings
            ph = 2 * math.pi * j / segments
            return (centre[0] + radius * math.sin(th) * math.cos(ph), centre[1] + radius * math.sin(th) * math.sin(ph),
                    centre[2] + radius * math.cos(th))
        for i in range(rings):
            for j in range(segments):
                uv = ((j / segments, i / rings), ((j + 1) / segments, i / rings), ((j + 1) / segments, (i + 1) / rings),
                      (j / segments, (i + 1) / rings))
                self.quad(material, p(i, j), p(i, j + 1), p(i + 1, j + 1), p(i + 1, j), uv)


def wall(mesh, material, a, b, z0, z1, openings=(), tile=2.0, cell=1.0):
    """A vertical wall face from a to b (Blender (x, y)) between z0 and z1, with door
    openings (s0, s1, top) in metres along the wall, cut out. Walls run counter-clockwise
    round a room seen from above, so the face looks into the room."""
    length = math.hypot(b[0] - a[0], b[1] - a[1])
    du = ((b[0] - a[0]) / length, (b[1] - a[1]) / length, 0.0)
    origin = (a[0], a[1], z0)
    uv_origin = (a[0] * du[0] + a[1] * du[1], z1 - z0)   # world-aligned U, top of the wall at V 0
    s = 0.0
    for s0, s1, top in sorted(openings):
        if s0 > s:
            mesh.rect(material, origin, du, (0, 0, 1), s, s0, 0, z1 - z0, tile, cell, uv_origin, back=True)
        if top < z1 - z0:
            mesh.rect(material, origin, du, (0, 0, 1), s0, s1, top, z1 - z0, tile, cell, uv_origin, back=True)
        s = s1
    if s < length:
        mesh.rect(material, origin, du, (0, 0, 1), s, length, 0, z1 - z0, tile, cell, uv_origin, back=True)


def floor(mesh, material, x0, y0, x1, y1, z, tile=1.2, cell=1.0, down=False):
    if down:
        mesh.rect(material, (x0, y1, z), (1, 0, 0), (0, -1, 0), 0, x1 - x0, 0, y1 - y0, tile, cell, (x0, y1), flip_v=False)
    else:
        mesh.rect(material, (x0, y0, z), (1, 0, 0), (0, 1, 0), 0, x1 - x0, 0, y1 - y0, tile, cell, (x0, -y0))


def doorway_reveal(mesh, material, axis, plane, s0, s1, t0, t1, top):
    """The jambs, soffit and threshold of a door through a wall slab from t0 to t1 across it
    (each room's floor stops at its own wall face)."""
    if axis == "x":            # wall at x in t0..t1, door spans y s0..s1
        for y, back in ((s0, True), (s1, False)):
            mesh.rect(material, (t0, y, 0), (1, 0, 0), (0, 0, 1), 0, t1 - t0, 0, top, 1.0, 2.0, back=back)
        mesh.rect(material, (t0, s0, top), (1, 0, 0), (0, 1, 0), 0, t1 - t0, 0, s1 - s0, 1.0, 2.0, back=True)
        mesh.rect(material, (t0, s0, 0.0), (1, 0, 0), (0, 1, 0), 0, t1 - t0, 0, s1 - s0, 1.0, 2.0)    # threshold
    else:                      # wall at y in t0..t1, door spans x s0..s1
        for x, back in ((s0, False), (s1, True)):
            mesh.rect(material, (x, t0, 0), (0, 1, 0), (0, 0, 1), 0, t1 - t0, 0, top, 1.0, 2.0, back=back)
        mesh.rect(material, (s0, t0, top), (1, 0, 0), (0, 1, 0), 0, s1 - s0, 0, t1 - t0, 1.0, 2.0, back=True)
        mesh.rect(material, (s0, t0, 0.0), (1, 0, 0), (0, 1, 0), 0, s1 - s0, 0, t1 - t0, 1.0, 2.0)    # threshold


# --------------------------------------------------------------------------- navigation

def nav_mesh(includes, excludes=(), height=lambda x, y: 0.0):
    """Walkable triangles: the union of `includes` rectangles minus `excludes`, cut on every
    rectangle edge (one conforming grid), with a height function."""
    xs = sorted({v for r in list(includes) + list(excludes) for v in (r[0], r[2])})
    ys = sorted({v for r in list(includes) + list(excludes) for v in (r[1], r[3])})
    pos, tris = [], []
    index = {}

    def vid(x, y):
        key = (round(x, 4), round(y, 4))
        if key not in index:
            index[key] = len(pos)
            pos.append(b2g((x, y, height(x, y))))
        return index[key]
    for i in range(len(xs) - 1):
        for j in range(len(ys) - 1):
            cx, cy = (xs[i] + xs[i + 1]) / 2, (ys[j] + ys[j + 1]) / 2
            inside = any(r[0] <= cx <= r[2] and r[1] <= cy <= r[3] for r in includes)
            blocked = any(r[0] <= cx <= r[2] and r[1] <= cy <= r[3] for r in excludes)
            if inside and not blocked:
                a, b, c, d = vid(xs[i], ys[j]), vid(xs[i + 1], ys[j]), vid(xs[i + 1], ys[j + 1]), vid(xs[i], ys[j + 1])
                tris += [(a, b, c), (a, c, d)]
    return pos, tris


# --------------------------------------------------------------------------- the level

HALL = (-7.0, -6.0, 7.0, 6.0, 6.5)          # outer x0, y0, x1, y1 and ceiling height
OFFICE = (7.0, -4.0, 14.0, 4.0, 3.5)
STORE = (-7.0, -11.0, 2.0, -6.0, 3.5)
T = 0.1                                     # half wall thickness
GALLERY_Z, GALLERY_Y = 2.6, 3.0             # gallery floor height and its front edge
STAIR_X = (-6.9, -4.3)                      # stairs between the west wall and x = -4.3
STEPS, RISE, RUN = 13, 0.2, 0.3
STAIR_Y0 = GALLERY_Y - STEPS * RUN          # -0.9: front of the first riser
OFFICE_DOOR = (-1.0, 1.5, 2.6)              # y range and height in the wall x = 7
STORE_DOOR = (-3.0, -0.6, 2.6)              # x range and height in the wall y = -6


def stairs_height(x, y):
    """The stairs' walking slope: through every step's nosing, from the floor 0.3 m in front
    of the first riser to the gallery."""
    y_foot = STAIR_Y0 - RUN
    return max(0.0, min(GALLERY_Z, (y - y_foot) * RISE / RUN))


def build(out, extra_actors=None, extra_empties=(), generator="tools/port/scene/make_showcase_glb.py"):
    """Writes the level. extra_actors ({name: (custom properties, [route points])}) and
    extra_empties ([(name, Blender position, facing)]) let another generator add to it
    (tools/port/scene/examples/gallery_contract); without them the file is the showcase's."""
    w = glb.GltfWriter(generator)
    textures = {
        "marble_tiles": (128, tex_marble_tiles(), {}),
        "plaster": (128, tex_plaster(), {}),
        "planks": (128, tex_planks(), {}),
        "brick": (128, tex_brick(), {"format": "p4"}),
        "wallpaper": (128, tex_wallpaper(), {}),
        "concrete": (64, tex_concrete(), {}),
        "ceiling": (64, tex_ceiling(), {}),
        "grille": (64, tex_grille(), {}),
        "glass": (32, tex_glass(), {}),
        "crate": (64, tex_crate(), {}),
    }
    tex_ids = {name: w.add_texture(name, size, size, px) for name, (size, px, _) in textures.items()}
    mats = {}

    def material(name, texture=None, colour=(1, 1, 1, 1), **kw):
        extras = dict(textures[texture][2]) if texture else {}
        mats[name] = w.add_material(name, tex_ids[texture] if texture else None, colour, extras=extras or None, **kw)

    material("floor_marble", "marble_tiles")
    material("plaster", "plaster")
    material("planks", "planks")
    material("brick", "brick")
    material("wallpaper", "wallpaper")
    material("concrete", "concrete")
    material("ceiling", "ceiling")
    material("crate", "crate")
    material("railing", "grille", alpha_mode="MASK", alpha_cutoff=0.5)
    material("glass", "glass", alpha_mode="BLEND")
    material("dark_wood", "planks", (0.45, 0.35, 0.3, 1))
    material("barrel", None, (0.45, 0.12, 0.08, 1))
    i = w.add_material("lamp_glow", None, (1.0, 0.95, 0.8, 1))
    w.doc["materials"][i]["emissiveFactor"] = [1.0, 0.9, 0.7]
    mats["lamp_glow"] = i

    def emit(name, mesh, extras=None):
        prims = [(mats[m], pos, None, uv, tris) for m, (pos, uv, tris) in mesh.parts.items()]
        w.add_node(name, w.add_mesh(name, prims), extras=extras)

    # ---- shell: floors, ceilings and walls, each face on the side of the room it faces.
    hx0, hy0, hx1, hy1, hh = HALL
    shell = Mesh()
    floor(shell, "floor_marble", hx0 + T, hy0 + T, hx1 - T, hy1 - T, 0.0)
    floor(shell, "ceiling", hx0 + T, hy0 + T, hx1 - T, hy1 - T, hh, tile=2.0, down=True)
    wall(shell, "plaster", (hx0 + T, hy1 - T), (hx0 + T, hy0 + T), 0, hh)                       # west
    wall(shell, "plaster", (hx1 - T, hy0 + T), (hx1 - T, hy1 - T), 0, hh,                        # east, office door
         [(OFFICE_DOOR[0] - (hy0 + T), OFFICE_DOOR[1] - (hy0 + T), OFFICE_DOOR[2])])
    wall(shell, "plaster", (hx0 + T, hy0 + T), (hx1 - T, hy0 + T), 0, hh,                        # south, store door
         [(STORE_DOOR[0] - (hx0 + T), STORE_DOOR[1] - (hx0 + T), STORE_DOOR[2])])
    wall(shell, "plaster", (hx1 - T, hy1 - T), (hx0 + T, hy1 - T), GALLERY_Z, hh)              # north, above the gallery
    ox0, oy0, ox1, oy1, oh = OFFICE
    floor(shell, "planks", ox0 + T, oy0 + T, ox1 - T, oy1 - T, 0.0, tile=2.0)
    floor(shell, "ceiling", ox0 + T, oy0 + T, ox1 - T, oy1 - T, oh, tile=2.0, down=True)
    wall(shell, "wallpaper", (ox0 + T, oy1 - T), (ox0 + T, oy0 + T), 0, oh, [(oy1 - T - OFFICE_DOOR[1], oy1 - T - OFFICE_DOOR[0], OFFICE_DOOR[2])], tile=1.5)
    wall(shell, "wallpaper", (ox0 + T, oy0 + T), (ox1 - T, oy0 + T), 0, oh, tile=1.5)
    wall(shell, "wallpaper", (ox1 - T, oy0 + T), (ox1 - T, oy1 - T), 0, oh, tile=1.5)
    wall(shell, "wallpaper", (ox1 - T, oy1 - T), (ox0 + T, oy1 - T), 0, oh, tile=1.5)
    sx0, sy0, sx1, sy1, sh = STORE
    floor(shell, "concrete", sx0 + T, sy0 + T, sx1 - T, sy1 - T, 0.0, tile=1.5)
    floor(shell, "ceiling", sx0 + T, sy0 + T, sx1 - T, sy1 - T, sh, tile=2.0, down=True)
    wall(shell, "brick", (sx0 + T, sy1 - T), (sx0 + T, sy0 + T), 0, sh, tile=1.5)
    wall(shell, "brick", (sx0 + T, sy0 + T), (sx1 - T, sy0 + T), 0, sh, tile=1.5)
    wall(shell, "brick", (sx1 - T, sy0 + T), (sx1 - T, sy1 - T), 0, sh, tile=1.5)
    wall(shell, "brick", (sx1 - T, sy1 - T), (sx0 + T, sy1 - T), 0, sh, [(sx1 - T - STORE_DOOR[1], sx1 - T - STORE_DOOR[0], STORE_DOOR[2])], tile=1.5)
    doorway_reveal(shell, "concrete", "x", 7.0, OFFICE_DOOR[0], OFFICE_DOOR[1], hx1 - T, ox0 + T, OFFICE_DOOR[2])
    doorway_reveal(shell, "concrete", "y", -6.0, STORE_DOOR[0], STORE_DOOR[1], sy1 - T, hy0 + T, STORE_DOOR[2])
    emit("Shell", shell)

    # ---- the gallery: a raised floor on a panelled plinth, with an iron railing.
    gallery = Mesh()
    floor(gallery, "floor_marble", hx0 + T, GALLERY_Y, hx1 - T, hy1 - T, GALLERY_Z)
    gallery.rect("dark_wood", (STAIR_X[1], GALLERY_Y, 0), (1, 0, 0), (0, 0, 1), 0, hx1 - T - STAIR_X[1], 0, GALLERY_Z,
                 tile=1.3, cell=1.0, uv_origin=(0, 0))
    gallery.rect("concrete", (STAIR_X[1], GALLERY_Y - 0.06, GALLERY_Z - 0.18), (1, 0, 0), (0, 0, 1), 0,
                 hx1 - T - STAIR_X[1], 0, 0.18, tile=1.0, cell=2.0)
    emit("Gallery", gallery)
    railing = Mesh()
    railing.rect("railing", (STAIR_X[1], GALLERY_Y + 0.02, GALLERY_Z), (1, 0, 0), (0, 0, 1), 0, hx1 - T - STAIR_X[1],
                 0, 1.0, tile=1.0, cell=1.0, uv_origin=(0, 1.0))
    # Along the stairs' open side: a parallelogram that follows the nosings.
    for k in range(STEPS):
        y0, y1 = STAIR_Y0 + k * RUN, STAIR_Y0 + (k + 1) * RUN
        z0, z1 = (k + 1) * RISE, (k + 1) * RISE + (RISE if k + 1 < STEPS else 0)
        u0, u1 = (y0 - STAIR_Y0), (y1 - STAIR_Y0)
        railing.quad("railing", (STAIR_X[1] + 0.02, y0, z0), (STAIR_X[1] + 0.02, y1, z1), (STAIR_X[1] + 0.02, y1, z1 + 1.0),
                     (STAIR_X[1] + 0.02, y0, z0 + 1.0), ((u0, 1), (u1, 1), (u1, 0), (u0, 0)))
    emit("Railing", railing)
    rail_top = Mesh()
    rail_top.box("dark_wood", (STAIR_X[1], GALLERY_Y - 0.03, GALLERY_Z + 1.0), (hx1 - T, GALLERY_Y + 0.07, GALLERY_Z + 1.08), tile=1.0)
    emit("RailTop", rail_top)

    # ---- stairs: solid steps that only draw, and a collision slope through the nosings.
    stairs = Mesh()
    for k in range(STEPS):
        y0, y1 = STAIR_Y0 + k * RUN, STAIR_Y0 + (k + 1) * RUN
        z = (k + 1) * RISE
        stairs.rect("concrete", (STAIR_X[0], y0, z), (1, 0, 0), (0, 1, 0), 0, STAIR_X[1] - STAIR_X[0], 0, RUN, tile=1.0,
                    cell=3.0, uv_origin=(0, -y0))
        stairs.rect("dark_wood", (STAIR_X[0], y0, z - RISE), (1, 0, 0), (0, 0, 1), 0, STAIR_X[1] - STAIR_X[0], 0, RISE,
                    tile=1.0, cell=3.0)
        stairs.rect("plaster", (STAIR_X[1], y0, 0), (0, 1, 0), (0, 0, 1), 0, RUN, 0, z, tile=2.0, cell=3.0,
                    uv_origin=(y0, z))
    emit("Stairs", stairs, {"collide": False})
    ramp_pos = [b2g(p) for p in ((STAIR_X[0], STAIR_Y0 - RUN, 0.0), (STAIR_X[1], STAIR_Y0 - RUN, 0.0),
                                 (STAIR_X[1], GALLERY_Y - RUN, GALLERY_Z), (STAIR_X[0], GALLERY_Y - RUN, GALLERY_Z),
                                 (STAIR_X[1], GALLERY_Y, GALLERY_Z), (STAIR_X[0], GALLERY_Y, GALLERY_Z))]
    w.add_node("col_StairSlope", w.add_mesh("col_StairSlope", [(None, ramp_pos, None, None, [(0, 1, 2), (0, 2, 3), (3, 2, 4), (3, 4, 5)])]))

    # ---- props
    props = Mesh()
    for cx in (1.5, 4.5):                           # octagonal columns with bases and capitals
        props.prism("concrete", (cx, -1.5), 0.42, 0.0, 0.3, 8, tile=1.0, phase=math.pi / 8)
        props.prism("plaster", (cx, -1.5), 0.32, 0.3, hh - 0.4, 8, tile=1.5, caps=False, phase=math.pi / 8)
        props.prism("concrete", (cx, -1.5), 0.45, hh - 0.4, hh, 8, tile=1.0, phase=math.pi / 8)
    for lo, hi in (((5.0, -5.9, 0.0), (6.0, -4.9, 1.0)), ((6.0, -5.9, 0.0), (6.9, -5.0, 0.9)),
                   ((5.2, -5.7, 1.0), (5.9, -5.0, 1.7)), ((-6.9, -10.9, 0.0), (-5.7, -9.7, 1.2)),
                   ((-5.7, -10.9, 0.0), (-4.9, -10.1, 0.8)), ((-6.7, -10.7, 1.2), (-5.9, -9.9, 2.0))):
        props.box("crate", lo, hi, whole=True)
    for bx, by in ((0.6, -10.3), (1.3, -10.3), (1.0, -9.6)):
        props.prism("barrel", (bx, by), 0.3, 0.0, 0.9, 12)
    # office: a table, two chairs and a bookshelf
    props.box("planks", (9.7, -0.5, 0.72), (11.3, 0.5, 0.78), tile=1.0)
    for lx, ly in ((9.8, -0.4), (11.1, -0.4), (9.8, 0.3), (11.1, 0.3)):
        props.box("dark_wood", (lx, ly, 0.0), (lx + 0.1, ly + 0.1, 0.72), tile=1.0, faces="nsew")
    for cx in (9.2, 11.8):
        props.box("dark_wood", (cx - 0.22, -0.22, 0.0), (cx + 0.22, 0.22, 0.45), tile=1.0)
    props.box("dark_wood", (13.45, 1.0, 0.0), (13.9, 3.0, 2.2), tile=1.0, faces="nswt")
    for z in (0.5, 1.0, 1.5):
        props.box("planks", (13.42, 1.0, z), (13.9, 3.0, z + 0.04), tile=1.0, faces="wt")
    emit("Props", props)
    glass = Mesh()                                   # a glazed screen in the office
    glass.rect("glass", (8.2, 2.0, 0.0), (1, 0, 0), (0, 0, 1), 0, 1.6, 0, 2.2, tile=1.0, cell=1.0, uv_origin=(-8.2, 2.2))
    emit("nocol_GlassScreen", glass)
    frame = Mesh()
    frame.box("dark_wood", (8.15, 1.97, 0.0), (8.2, 2.03, 2.25))
    frame.box("dark_wood", (9.8, 1.97, 0.0), (9.85, 2.03, 2.25))
    frame.box("dark_wood", (8.15, 1.97, 2.2), (9.85, 2.03, 2.25))
    emit("ScreenFrame", frame)

    # ---- lights and lamps (spheres that glow: emissive material)
    lamps = Mesh()
    for name, pos, colour, intensity, reach in (
            ("HallLamp1", (-2.0, -2.5, 5.4), (1.0, 0.92, 0.8), 60.0, 12.0),
            ("HallLamp2", (3.0, 0.5, 5.4), (1.0, 0.92, 0.8), 55.0, 12.0),
            ("GalleryLamp", (1.0, 4.6, 4.9), (1.0, 0.85, 0.65), 40.0, 7.0),
            ("OfficeLamp", (10.5, 0.0, 3.0), (1.0, 0.95, 0.85), 55.0, 9.0),
            ("StoreLamp", (-2.5, -8.5, 3.0), (0.8, 0.9, 1.0), 45.0, 8.0)):
        light = w.add_light(name, "point", colour, intensity, reach)
        w.add_node(name, translation=b2g(pos), light=light)
        lamps.sphere("lamp_glow", pos, 0.18)
        top = HALL[4] if pos[1] > -6 and pos[0] < 7 else 3.5
        lamps.box("dark_wood", (pos[0] - 0.015, pos[1] - 0.015, pos[2] + 0.15), (pos[0] + 0.015, pos[1] + 0.015, top),
                  faces="nsew", cell=5.0)
    emit("nocol_Lamps", lamps)

    # ---- rooms (volumes) and portals (quads in the doorways)
    for name, (x0, y0, x1, y1, h), extras in (("Hall", HALL, {"ambient": [0.30, 0.29, 0.28]}),
                                               ("Office", OFFICE, {"ambient": [0.30, 0.30, 0.28]}),
                                               ("Storage", STORE, {"ambient": [0.24, 0.26, 0.30]})):
        vol = Mesh()
        vol.box("concrete", (x0, y0, 0.0), (x1, y1, h + 0.1), cell=100.0)
        pos, uv, tris = vol.parts["concrete"]
        w.add_node(f"room_{name}", w.add_mesh(f"room_{name}", [(None, pos, None, None, tris)]), extras=extras)
    for name, quad in (("portal_Hall_Office", ((7.0, OFFICE_DOOR[0], 0.0), (7.0, OFFICE_DOOR[1], 0.0),
                                                (7.0, OFFICE_DOOR[1], OFFICE_DOOR[2]), (7.0, OFFICE_DOOR[0], OFFICE_DOOR[2]))),
                       ("portal_Hall_Storage", ((STORE_DOOR[0], -6.0, 0.0), (STORE_DOOR[1], -6.0, 0.0),
                                                 (STORE_DOOR[1], -6.0, STORE_DOOR[2]), (STORE_DOOR[0], -6.0, STORE_DOOR[2])))):
        w.add_node(name, w.add_mesh(name, [(None, [b2g(p) for p in quad], None, None, [(0, 1, 2), (0, 2, 3)])]))

    # ---- navigation: inset 0.4 m from walls and props
    m = 0.4
    nav = {
        "nav_Hall": nav_mesh(
            [(hx0 + T + m, hy0 + T + m, hx1 - T - m, GALLERY_Y - m),
             (hx1 - T - m, OFFICE_DOOR[0] + m, ox0 + T + m, OFFICE_DOOR[1] - m),          # into the office
             (STORE_DOOR[0] + m, sy1 - T - m, STORE_DOOR[1] - m, hy0 + T + m)],          # into the storeroom
            [(hx0, STAIR_Y0 - RUN, STAIR_X[1] + m, GALLERY_Y),                            # the stairs
             (1.5 - 0.8, -1.5 - 0.8, 1.5 + 0.8, -1.5 + 0.8), (4.5 - 0.8, -1.5 - 0.8, 4.5 + 0.8, -1.5 + 0.8),
             (5.0 - m, hy0, hx1, -4.9 + m)]),                                             # crates
        "nav_Office": nav_mesh(
            [(ox0 + T + m, oy0 + T + m, ox1 - T - m, oy1 - T - m)],
            [(9.2 - 0.22 - m, -0.5 - m, 11.8 + 0.22 + m, 0.5 + m), (13.45 - m, 1.0 - m, ox1, 3.0 + m),
             (8.15 - m, 2.0 - m, 9.85 + m, 2.0 + m)]),
        "nav_Storage": nav_mesh(
            [(sx0 + T + m, sy0 + T + m, sx1 - T - m, sy1 - T - m)],
            [(sx0, sy0, -4.9 + m, -9.7 + m), (0.3 - m, sy0, sx1, -9.3 + m)]),
        "nav_Stairs": nav_mesh([(STAIR_X[0] + m, STAIR_Y0 - RUN, STAIR_X[1] - m, GALLERY_Y - RUN)], (),
                               stairs_height),
        "nav_Gallery": nav_mesh([(hx0 + T + m, GALLERY_Y + 0.4, hx1 - T - m, hy1 - T - m),
                                 (STAIR_X[0] + m, GALLERY_Y - RUN, STAIR_X[1] - m, GALLERY_Y + 0.4)], (),
                                lambda x, y: GALLERY_Z),
    }
    for name, (pos, tris) in nav.items():
        w.add_node(name, w.add_mesh(name, [(None, pos, None, None, tris)]))

    # ---- 47, the actors and their routes, the mission objects
    def empty(name, at, facing=0.0, extras=None):
        """An empty at a Blender position, turned `facing` degrees from +Y toward +X... as a
        rotation about Blender's Z (glTF Y): Blender's yaw is counter-clockwise from above."""
        a = math.radians(-facing) / 2
        w.add_node(name, translation=b2g(at), rotation=(0.0, math.sin(a), 0.0, math.cos(a)), extras=extras)

    empty("start", (-5.6, -4.6, 0.0), 0.0)
    actors = {
        "GuardStairs": ({"type": "guard_patrol", "route": "PINGPONG"},
                        [(3.0, -3.6, 0), (-5.6, -2.0, 0), (-5.6, 3.1, GALLERY_Z), (4.5, 4.4, GALLERY_Z)]),
        "GuardOffice": ({"type": "guard_hallway", "route": "PINGPONG"}, [(8.0, -2.9, 0), (12.9, -2.9, 0), (12.9, -1.4, 0)]),
        "Worker": ({"type": "worker", "route": "PINGPONG"}, [(-3.5, -8.2, 0), (-1.8, -4.6, 0), (2.5, -4.4, 0)]),
        "Don": ({"type": "target_don", "route": "PINGPONG"}, [(8.4, 3.0, 0), (12.5, 3.2, 0)]),
        "DonSon": ({"type": "target_son", "route": "PINGPONG"}, [(-1.0, 4.6, GALLERY_Z), (5.8, 4.6, GALLERY_Z)]),
    }
    actors.update(extra_actors or {})
    for name, (extras, route) in actors.items():
        empty(f"actor_{name}", route[0], 90.0, extras)
        for k, p in enumerate(route, 1):
            empty(f"route_{name}_{k}", p)
    # Other places to start 47 for test runs (spec "start_from"); the build ignores them otherwise.
    empty("view_Gallery", (0.0, 4.6, GALLERY_Z), 180.0)
    empty("view_Office", (10.6, -2.6, 0.0), 0.0)
    empty("view_Storage", (-1.2, -7.6, 0.0), 225.0)
    empty("view_HallEast", (5.6, 1.8, 0.0), 250.0)
    empty("object_Quarters", (-3.0, -7.4, 0.0))
    empty("object_Exit", (-6.2, -7.0, 0.0), -90.0)
    for name, at, facing in extra_empties:
        empty(name, at, facing)
    size = w.write(out)
    return size


def main(argv):
    out = Path(argv[0]) if argv else DEFAULT_OUT
    out.parent.mkdir(parents=True, exist_ok=True)
    size = build(out)
    print(f"wrote {out} ({size} bytes)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
