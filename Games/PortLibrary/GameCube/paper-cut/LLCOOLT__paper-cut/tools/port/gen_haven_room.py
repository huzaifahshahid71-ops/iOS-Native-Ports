#!/usr/bin/env python3
"""Star Haven's own room: its map file, made from geometry of ours (no disc data).

Writes port/src/aurora/haven_room_map.inc: the bytes of a map 'd' file (the game's own format, ver1.02:
port/include/port/map_pc.h, port/bedecode/map.spec) for the room "tik_hv" (port/src/aurora/pm64_haven_aurora.c).
It holds only our own vertices, colours, joint and texture names. The textures are images an art recipe makes on
the player's device from their own disc (port/assets/luigi/art/recipes/star_haven.recipe), packed into the room's
texture file there in TEXTURES. order (port/src/aurora/haven_room_aurora.c).

The room, in game units (the map file holds tenths; the game scales maps by 10): a plaza of starred cream tiles
floating on a sea of clouds under a twilight sky, an ellipse 1200 across (x) and 840 deep (z) round (0, -190);
a round dais at its back, (0, -330), two shallow tiers (10 and 20 up) with a gold star inlaid on top, a marble
pedestal on it bearing the great star (map object "hosi", which the room's script turns); a colonnade of six
columns and a scrolled balustrade round its back half; walkways out of both sides (z -50..110) to the exits
w_bero and e_bero (x -/+600), each with a pair of star lamps along its back edge. The front edge is open, clouds below it.

Collision (the hit tree "A"): the floors and the dais's tiers as drawn (their steps are slopes, so nothing to
trip on), walls round the plaza's edge and the walkways (out of sight: the balustrade and the clouds mark them),
round each column, the pedestal and the lamps, and each exit as tik_05's: the exit's plane (attribute 4: rays pass)
and a corridor box beyond it.

Kept clear for the room's script and the bosses' spots: the partners' arc, Rowf and the board (+-330, -150),
the bosses' spots (spm_bosses_aurora.c kBoss / kSpots, pm64_story_aurora.c's Star Haven rows): checked at the end.

usage: gen_haven_room.py [--out FILE] [--obj FILE] [--check]
  --obj    also write a Wavefront OBJ of the drawn room (for a look in a 3D viewer; game units)
  --check  only check that the committed .inc is what this writes
"""
import argparse
import math
import os
import random
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "port", "src", "aurora", "haven_room_map.inc")

# the room's texture slots: the recipe's images (art/haven/<name>.png), in this order in the texture file
TEXTURES = [
    ("hv_floor", 128, 128),
    ("hv_trim", 64, 128),
    ("hv_column", 64, 64),
    ("hv_rail", 128, 64),
    ("hv_star", 64, 64),
    ("hv_sky", 256, 256),
    ("hv_cloud", 128, 128),
    ("hv_rim", 128, 64),
    ("hv_gold", 64, 64),
]
TEX = {n: i for i, (n, _, _) in enumerate(TEXTURES)}

# the plaza
CX, CZ, RX, RZ = 0.0, -190.0, 600.0, 430.0
DAIS = (0.0, -330.0)
WALK_Z0, WALK_Z1 = -50.0, 110.0
BERO_X = 600.0
WALK_END = 820.0
COLUMNS_T = (196, 224, 262, 278, 316, 344)
LAMPS = ((575.0, -38.0), (680.0, -38.0))

POS_FRAC = 6
TEX_FRAC = 9


# ------------------------------------------------------------------ vectors --
def add(a, b):
    return (a[0] + b[0], a[1] + b[1], a[2] + b[2])


def sub(a, b):
    return (a[0] - b[0], a[1] - b[1], a[2] - b[2])


def mul(a, k):
    return (a[0] * k, a[1] * k, a[2] * k)


def dot(a, b):
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]


def cross(a, b):
    return (a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0])


def norm(a):
    n = math.sqrt(dot(a, a))
    return (a[0] / n, a[1] / n, a[2] / n) if n > 1e-12 else (0.0, 1.0, 0.0)


def rim(t, k=1.0):
    """the plaza's edge at angle t (degrees; 90 is the front, +z), k of the way out"""
    a = math.radians(t)
    return (CX + RX * k * math.cos(a), CZ + RZ * k * math.sin(a))


# --------------------------------------------------------------- geometry --
class Part:
    """one material's strips in a joint: each strip a list of vertices (pos, nrm, uv, colour). A strip's first
    triangle runs clockwise as seen from its front (the game's: GX culls back faces, hitdrv's normal faces out)."""

    def __init__(self, mat):
        self.mat = mat
        self.strips = []


class Joint:
    def __init__(self, name, kind="mesh", trans=(0.0, 0.0, 0.0), attr=0, cull=1):
        self.name, self.kind, self.trans, self.attr, self.cull = name, kind, trans, attr, cull
        self.children = []
        self.parts = {}

    def part(self, mat):
        if mat not in self.parts:
            self.parts[mat] = Part(mat)
        return self.parts[mat]


def grid(part, P, us, vs, uv, want, colour, local=(0.0, 0.0, 0.0)):
    """a surface P(u, v) over the parameter lists us x vs, its rows of quads as strips; its front the side `want`
    (a function of a point, giving the way out) says; uv(u, v, p) its texture coordinates; colour(p, n) its vertex
    colour (lit as it stands in the room); local: subtracted from the points (a joint's own origin)"""
    # which way does u run as seen from the front? (du x dv must face `want`)
    u0, u1, v0, v1 = us[0], us[min(1, len(us) - 1)], vs[0], vs[1]
    pa, pb, pc = P(u0, v0), P(u1, v0), P(u0, v1)
    n = cross(sub(pb, pa), sub(pc, pa))
    if dot(n, want(pa)) < 0:
        us = list(reversed(us))
    for j in range(len(vs) - 1):
        strip = []
        for i in range(len(us)):
            for v in (vs[j], vs[j + 1]):
                p = P(us[i], v)
                # the normal: the surface's own at this point
                du = 1e-3 * ((us[-1] - us[0]) or 1.0)
                dv = 1e-3 * ((vs[-1] - vs[0]) or 1.0)
                nn = norm(cross(sub(P(us[i] + du, v), P(us[i] - du, v)), sub(P(us[i], v + dv), P(us[i], v - dv))))
                if dot(nn, want(p)) < 0:
                    nn = mul(nn, -1)
                strip.append((sub(p, local), nn, uv(us[i], v, p), colour(p, nn)))
        part.strips.append(strip)


def tri(part, a, b, c, n, uvs, colour, local=(0.0, 0.0, 0.0)):
    """one triangle, a b c anticlockwise as seen from the front (n its way out)"""
    if dot(cross(sub(b, a), sub(c, a)), n) < 0:
        b, c = c, b
        uvs = (uvs[0], uvs[2], uvs[1])
    # as a strip: a, c, b runs clockwise from the front
    part.strips.append([(sub(p, local), n, t, colour(p, n)) for p, t in ((a, uvs[0]), (c, uvs[2]), (b, uvs[1]))])


def quad(part, a, b, c, d, n, uvs, colour, local=(0.0, 0.0, 0.0)):
    """a quad a b c d anticlockwise from the front (bottom left, bottom right, top right, top left)"""
    if dot(cross(sub(b, a), sub(d, a)), n) < 0:
        a, b, c, d = b, a, d, c
        uvs = (uvs[1], uvs[0], uvs[3], uvs[2])
    # strip: bottom left, top left, bottom right, top right
    part.strips.append([(sub(p, local), n, t, colour(p, n))
                        for p, t in ((a, uvs[0]), (d, uvs[3]), (b, uvs[1]), (c, uvs[2]))])


# ------------------------------------------------------------- the light --
SUN = norm((-0.35, 0.85, 0.45))
GLOW = (0.0, 90.0, -330.0)


def lit(tint, ambient=0.62, diffuse=0.42, glow=0.30):
    """vertex colour: the tint lit by the sky (a soft light from up front left) and the great star's warm glow"""
    def f(p, n):
        k = ambient + diffuse * max(0.0, dot(n, SUN))
        d = math.sqrt(dot(sub(p, GLOW), sub(p, GLOW)))
        g = glow * math.exp(-(d / 320.0) ** 2)
        out = []
        for i, w in enumerate((1.0, 0.86, 0.6)):
            out.append(max(0, min(255, int(round(tint[i] * (k + g * w))))))
        return (out[0], out[1], out[2], 255)
    return f


def flat(c):
    return lambda p, n: c


def sky_colour(p, n):
    """the twilight sky: rose at the horizon (below the plaza too), violet above, deep blue overhead"""
    stops = ((-1200.0, (255, 214, 230)), (-100.0, (255, 224, 236)), (200.0, (255, 214, 238)),
             (500.0, (232, 196, 244)), (900.0, (180, 168, 240)), (1400.0, (112, 110, 206)), (1800.0, (70, 68, 160)))
    y = p[1]
    for (y0, c0), (y1, c1) in zip(stops, stops[1:]):
        if y <= y1:
            f = max(0.0, (y - y0) / (y1 - y0))
            return tuple(int(round(c0[i] * (1 - f) + c1[i] * f)) for i in range(3)) + (255,)
    return stops[-1][1] + (255,)


# --------------------------------------------------------------- the room --
def up(_p):
    return (0.0, 1.0, 0.0)


def floor_uv(u, v, p):
    return (p[0] / 120.0, p[2] / 120.0)


def build():
    root = Joint("world_root", "null")
    hit = Joint("A", "null")
    smap = Joint("S", "null")
    root.children = [hit, smap]

    cream = (236, 230, 214)
    white = (240, 236, 228)
    gold = (246, 226, 170)

    # --- the sky: a cylinder round everything, and its top
    sky = Joint("s_sora", cull=1)
    R, ys = 1750.0, (-1200.0, -600.0, -150.0, 250.0, 700.0, 1300.0, 1800.0)
    angles = [i * 360.0 / 40 for i in range(41)]
    grid(sky.part("sky"), lambda t, y: (R * math.cos(math.radians(t)), y, -150.0 + R * math.sin(math.radians(t))),
         angles, ys, lambda t, y, p: (t / 45.0, y / 420.0),
         lambda p: (-p[0], 0.0, -(p[2] + 150.0)), sky_colour)
    rings = (0.0, 0.5, 1.0)
    for j in range(len(rings) - 1):
        grid(sky.part("sky"),
             lambda t, r: (R * r * math.cos(math.radians(t)), 1800.0, -150.0 + R * r * math.sin(math.radians(t))),
             angles, [max(0.02, rings[j]), rings[j + 1]], lambda t, r, p: (p[0] / 420.0, p[2] / 420.0),
             lambda p: (0.0, -1.0, 0.0), sky_colour)
    smap.children.append(sky)

    # --- the sea of clouds far below, and its puffs
    sea = Joint("s_kumo_umi")
    def sea_colour(p, n):
        d = math.hypot(p[0], p[2] + 150.0) / 1700.0
        c0, c1 = (255, 236, 242), (240, 196, 222)
        return tuple(int(round(c0[i] * (1 - d) + c1[i] * d)) for i in range(3)) + (255,)
    grid(sea.part("cloudsea"),
         lambda t, r: (1700.0 * r * math.cos(math.radians(t)), -260.0, -150.0 + 1700.0 * r * math.sin(math.radians(t))),
         angles, [0.02, 0.35, 0.7, 1.0], lambda t, r, p: (0.0, 0.0), up, sea_colour)
    smap.children.append(sea)

    puffs = Joint("s_kumo", cull=3)
    rnd = random.Random(1129)
    def puff(x, y, z, w, h, face, tint):
        # a card of clouds facing `face` (a unit vector in xz)
        side = (face[2], 0.0, -face[0])
        a = add((x, y, z), mul(side, -w / 2))
        b = add((x, y, z), mul(side, w / 2))
        flip = rnd.random() < 0.5
        uvs = ((1, 1), (0, 1), (0, 0), (1, 0)) if flip else ((0, 1), (1, 1), (1, 0), (0, 0))
        quad(puffs.part("cloud"), a, b, add(b, (0, h, 0)), add(a, (0, h, 0)), face, uvs, flat(tint + (255,)))
    # under the open front edge and round the sides: low, facing the camera's way
    for i in range(14):
        t = 40 + i * 100 / 13 + rnd.uniform(-3, 3)
        x, z = rim(t, 1.08 + rnd.uniform(0, 0.12))
        w = rnd.uniform(260, 380)
        puff(x, -24 - w * 0.55 - rnd.uniform(0, 40), z, w, w * 0.55, (0.0, 0.0, 1.0),
             (255, 250 - rnd.randint(0, 20), 252))
    # a ring further out, all round, higher at the back
    for i in range(26):
        t = i * 360 / 26 + rnd.uniform(-5, 5)
        k = rnd.uniform(1.7, 2.3)
        x, z = rim(t, k)
        back = math.sin(math.radians(t)) < 0
        w = rnd.uniform(420, 640)
        y = (rnd.uniform(-260, -130) if back else rnd.uniform(-280, -200))
        face = norm((CX - x, 0.0, CZ - z))
        tint = (255, 236 - rnd.randint(0, 24), 246 - rnd.randint(0, 16))
        puff(x, y, z, w, w * 0.5, face, tint)
    # the walkways' far ends sink into clouds
    for s in (-1, 1):
        for k in range(3):
            puff(s * (805 + k * 50), -60 + k * 10, 30 + rnd.uniform(-90, 90), 200, 130, (0.0, 0.0, 1.0),
                 (255, 248, 252))
    smap.children.append(puffs)

    # --- the plaza's floor
    yuka = Joint("s_yuka")
    tl = [i * 360.0 / 64 for i in range(65)]
    rl = [0.06, 0.2, 0.35, 0.5, 0.65, 0.8, 0.9, 1.0]
    base_lit = lit(cream)
    def floor_lit(p, n):
        c = base_lit(p, n)
        e = ((p[0] - CX) / RX) ** 2 + ((p[2] - CZ) / RZ) ** 2
        k = 1.0 - 0.14 * min(1.0, e) ** 1.5
        return (int(c[0] * k), int(c[1] * k), int(c[2] * k), 255)
    def P_floor(t, r):
        x, z = rim(t, r)
        return (x, 0.0, z)
    grid(yuka.part("floor"), P_floor, tl, rl, floor_uv, up, floor_lit)
    for i in range(64):  # (the middle: a fan of triangles)
        a, b = P_floor(tl[i], 0.06), P_floor(tl[i + 1], 0.06)
        c = (CX, 0.0, CZ)
        tri(yuka.part("floor"), a, b, c, (0, 1, 0), [floor_uv(0, 0, q) for q in (a, b, c)], floor_lit)
    # a gold ring inlaid where the partners wait, round the dais
    grid(yuka.part("trim"), lambda t, r: (DAIS[0] + r * math.cos(math.radians(t)), 0.4,
                                          DAIS[1] + r * math.sin(math.radians(t))),
         [i * 360.0 / 64 for i in range(65)], [234.0, 246.0], lambda t, r, p: (t / 6.0, 0.1 + (r - 234.0) / 12 * 0.8),
         up, lit(gold))
    # a gold lip round the edge
    grid(yuka.part("trim"), lambda t, r: (rim(t, r)[0], 0.6, rim(t, r)[1]), tl, [0.975, 1.0],
         lambda t, r, p: (t / 8.0, (1.0 - r) * 40.0 + 0.1), up, lit(gold))
    # the edge's face, down into the clouds
    def P_edge(t, y):
        x, z = rim(t)
        return (x, y, z)
    grid(yuka.part("rim"), P_edge, tl, [-46.0, 0.0],
         lambda t, y, p: (t * 2 * math.pi * 510 / 360 / 110.0, -y / 46.0),
         lambda p: (p[0] - CX, 0.0, (p[2] - CZ) * (RX / RZ) ** 2), lit(white, ambient=0.55))
    # its underside
    grid(yuka.part("rim"), lambda t, r: (rim(t, r)[0], -46.0, rim(t, r)[1]), tl, [0.4, 1.0],
         lambda t, r, p: (p[0] / 200.0, p[2] / 200.0), lambda p: (0, -1, 0), lit(white, ambient=0.45, diffuse=0))
    smap.children.append(yuka)

    # --- the walkways
    michi = Joint("s_michi")
    for s in (-1, 1):
        fs = [i / 6.0 for i in range(7)]
        zs = [WALK_Z0 + i * (WALK_Z1 - WALK_Z0) / 4 for i in range(5)]
        def wx(f, z):  # f of the way from the plaza's edge (at this z) out to the walkway's end
            x0 = RX * math.sqrt(max(0.0, 1.0 - ((z - CZ) / RZ) ** 2)) - 2.0
            return s * (x0 + (WALK_END - x0) * f)
        grid(michi.part("floor"), lambda f, z: (wx(f, z), 0.0, z), fs, zs, floor_uv, up, floor_lit)
        for z, out in ((WALK_Z0, -1.0), (WALK_Z1, 1.0)):
            zi = z - out * 6.0
            grid(michi.part("rim"), lambda f, y: (wx(f, z), y, z), fs, [-30.0, 0.0],
                 lambda f, y, p: (p[0] / 110.0, -y / 46.0), lambda p, o=out: (0.0, 0.0, o), lit(white, ambient=0.55))
            grid(michi.part("trim"), lambda f, w: (wx(f, z + (zi - z) * w), 0.6, z + (zi - z) * w), fs, [0.0, 1.0],
                 lambda f, w, p: (p[0] / 80.0, w * 0.9 + 0.05), up, lit(gold))
        grid(michi.part("rim"), lambda f, z: (wx(f, z), -30.0, z), fs, [WALK_Z0, WALK_Z1],
             lambda f, z, p: (p[0] / 200.0, z / 200.0), lambda p: (0, -1, 0), lit(white, ambient=0.45, diffuse=0))
    smap.children.append(michi)

    # --- the dais: two shallow tiers, their steps slopes of gold
    dai = Joint("s_dai")
    dx, dz = DAIS
    tiers = ((178.0, 160.0, 0.0, 10.0), (132.0, 114.0, 10.0, 20.0))  # slope from r0 (y0) up to r1 (y1)
    tdl = [i * 360.0 / 48 for i in range(49)]
    def ring(r, y, t):
        a = math.radians(t)
        return (dx + r * math.cos(a), y, dz + r * math.sin(a))
    for r0, r1, y0, y1 in tiers:
        grid(dai.part("trim"), lambda t, f: ring(r0 + (r1 - r0) * f, y0 + (y1 - y0) * f, t), tdl, [0.0, 1.0],
             lambda t, f, p: (t / 15.0, 0.12 + 0.76 * f), up, lit(gold))
    grid(dai.part("floor"), lambda t, r: ring(r, 10.0, t), tdl, [132.0, 160.0], floor_uv, up, floor_lit)
    grid(dai.part("floor"), lambda t, r: ring(r, 20.0, t), tdl, [30.0, 114.0], floor_uv, up, floor_lit)
    # the gold star inlaid in the top, round the pedestal (a square card over the floor, cut out)
    sr = 92.0
    quad(dai.part("star"), (dx - sr, 20.5, dz + sr), (dx + sr, 20.5, dz + sr), (dx + sr, 20.5, dz - sr),
         (dx - sr, 20.5, dz - sr), (0, 1, 0), ((0, 1), (1, 1), (1, 0), (0, 0)), lit((255, 250, 235)))
    smap.children.append(dai)

    # --- the pedestal and the great star
    daiza = Joint("s_daiza")
    def cyl(part, cx, cz, r, y0, y1, uv_v, tint, n=16, urep=2.0, cap=False):
        ts = [i * 360.0 / n for i in range(n + 1)]
        grid(part, lambda t, y: (cx + r * math.cos(math.radians(t)), y, cz + r * math.sin(math.radians(t))),
             ts, [y0, y1], lambda t, y, p: (t / 360.0 * urep, uv_v(y)), lambda p: (p[0] - cx, 0.0, p[2] - cz),
             lit(tint))
        if cap:
            for i in range(n):
                a = (cx + r * math.cos(math.radians(ts[i])), y1, cz + r * math.sin(math.radians(ts[i])))
                b = (cx + r * math.cos(math.radians(ts[i + 1])), y1, cz + r * math.sin(math.radians(ts[i + 1])))
                c = (cx, y1, cz)
                tri(part, a, b, c, (0, 1, 0), [(q[0] / 60.0, q[2] / 60.0) for q in (a, b, c)], lit(tint))
    cyl(daiza.part("trim"), dx, dz, 34.0, 20.0, 32.0, lambda y: 0.15 + (y - 20) / 12 * 0.7, gold, cap=True)
    cyl(daiza.part("column"), dx, dz, 24.0, 32.0, 104.0, lambda y: (y - 32) / 64.0, white)
    cyl(daiza.part("trim"), dx, dz, 33.0, 104.0, 114.0, lambda y: 0.15 + (y - 104) / 10 * 0.7, gold, cap=True)
    smap.children.append(daiza)

    star_c = (dx, 178.0, dz)
    hosi = Joint("hosi", trans=star_c)
    def star(j, c, R_out, r_in, th, face_mat, side_mat, tint, uvR, origin=None):
        loc = origin if origin is not None else (0.0, 0.0, 0.0)
        pts = []
        for k in range(10):
            a = math.radians(90 + k * 36)
            rr = R_out if k % 2 == 0 else r_in
            pts.append((c[0] + rr * math.cos(a), c[1] + rr * math.sin(a)))
        for zsign in (1, -1):
            zf = c[2] + zsign * th / 2
            n = (0.0, 0.0, float(zsign))
            for k in range(10):
                a = (pts[k][0], pts[k][1], zf)
                b = (pts[(k + 1) % 10][0], pts[(k + 1) % 10][1], zf)
                m = (c[0], c[1], zf + zsign * th * 0.35)  # (a little domed)
                uvf = lambda q: (0.5 + (q[0] - c[0]) / uvR, 0.5 - (q[1] - c[1]) / uvR)
                nn = norm(add(n, mul(norm(cross(sub(b, a), sub(m, a))), 0.0)))
                tri(j.part(face_mat), a, b, m, nn, [uvf(q) for q in (a, b, m)], lit(tint, ambient=0.8, glow=0.1),
                    local=loc)
        for k in range(10):
            p0, p1 = pts[k], pts[(k + 1) % 10]
            a, b = (p0[0], p0[1], c[2] + th / 2), (p1[0], p1[1], c[2] + th / 2)
            d, e = (p0[0], p0[1], c[2] - th / 2), (p1[0], p1[1], c[2] - th / 2)
            out = norm(cross(sub(b, a), (0.0, 0.0, -1.0)))
            if dot(out, sub(((p0[0] + p1[0]) / 2, (p0[1] + p1[1]) / 2, 0), (c[0], c[1], 0))) < 0:
                out = mul(out, -1)
            quad(j.part(side_mat), d, e, b, a, out, ((0, 0.9), (1, 0.9), (1, 0.1), (0, 0.1)),
                 lit(tint, ambient=0.7, glow=0.1), local=loc)
    star(hosi, star_c, 58.0, 25.0, 16.0, "gold", "trim", (255, 244, 200), 116.0, origin=star_c)
    smap.children.append(hosi)

    # --- the colonnade and the balustrade
    hasira = Joint("s_hasira")
    for t in COLUMNS_T:
        x, z = rim(t, 0.95)
        cyl(hasira.part("trim"), x, z, 30.0, 0.0, 14.0, lambda y: 0.15 + y / 14 * 0.7, gold, n=12, cap=True)
        cyl(hasira.part("column"), x, z, 20.0, 14.0, 236.0, lambda y: (y - 14) / 64.0, white, n=12)
        cyl(hasira.part("trim"), x, z, 30.0, 236.0, 250.0, lambda y: 0.15 + (y - 236) / 14 * 0.7, gold, n=12,
            cap=True)
        # a star on each
        star(hasira, (x, 276.0, z), 22.0, 9.5, 7.0, "gold", "trim", (255, 244, 200), 44.0)
    smap.children.append(hasira)

    saku = Joint("s_saku", cull=3)
    def rail_arc(t0, t1):
        n = max(2, int(abs(t1 - t0) / 4))
        ts = [t0 + (t1 - t0) * i / n for i in range(n + 1)]
        L = 0.0
        prev = None
        for i in range(n):
            a2, b2 = rim(ts[i], 0.985), rim(ts[i + 1], 0.985)
            a, b = (a2[0], 0.0, a2[1]), (b2[0], 0.0, b2[1])
            seg = math.dist(a, b)
            inward = norm(cross((0.0, 1.0, 0.0), sub(b, a)))
            if dot(inward, sub((CX, 0, CZ), a)) < 0:
                inward = mul(inward, -1)
            u0, u1 = L / 96.0, (L + seg) / 96.0
            quad(saku.part("rail"), a, b, add(b, (0, 46, 0)), add(a, (0, 46, 0)), inward,
                 ((u0, 1), (u1, 1), (u1, 0), (u0, 0)), lit(white, ambient=0.7))
            # the handrail on top
            quad(saku.part("trim"), add(a, (0, 46, 0)), add(b, (0, 46, 0)), add(b, (0, 50, 0)), add(a, (0, 50, 0)),
                 inward, ((u0, 0.8), (u1, 0.8), (u1, 0.2), (u0, 0.2)), lit(gold))
            L += seg
    rail_arc(160.5, 379.5)
    smap.children.append(saku)

    # --- the star lamps by the exits
    tourou = Joint("s_tourou")
    for s in (-1, 1):
        for lx, lz in LAMPS:
            x = s * lx
            cyl(tourou.part("trim"), x, lz, 9.0, 0.0, 8.0, lambda y: 0.2 + y / 8 * 0.6, gold, n=10, cap=True)
            cyl(tourou.part("trim"), x, lz, 4.5, 8.0, 104.0, lambda y: 0.5, gold, n=8)
            star(tourou, (x, 122.0, lz), 17.0, 7.5, 6.0, "gold", "trim", (255, 250, 220), 34.0)
    smap.children.append(tourou)

    # ------------------------------------------------------- collision --
    hm = "hit"
    yuka_h = Joint("a_yuka")
    tlh = [i * 360.0 / 48 for i in range(49)]
    grid(yuka_h.part(hm), P_floor, tlh, [0.08, 0.4, 0.75, 1.0], floor_uv, up, flat((0, 0, 0, 255)))
    for i in range(48):
        a, b = P_floor(tlh[i], 0.08), P_floor(tlh[i + 1], 0.08)
        tri(yuka_h.part(hm), a, b, (CX, 0.0, CZ), (0, 1, 0), [(0, 0)] * 3, flat((0, 0, 0, 255)))
    for s in (-1, 1):
        xs = [s * 380.0, s * 600.0, s * WALK_END]
        grid(yuka_h.part(hm), lambda x, z: (x, 0.0, z), xs, [WALK_Z0, WALK_Z1], floor_uv, up, flat((0, 0, 0, 255)))
    hit.children.append(yuka_h)

    dai_h = Joint("a_dai")
    tdh = [i * 360.0 / 32 for i in range(33)]
    for r0, r1, y0, y1 in tiers:
        grid(dai_h.part(hm), lambda t, f: ring(r0 + (r1 - r0) * f, y0 + (y1 - y0) * f, t), tdh, [0.0, 1.0],
             floor_uv, up, flat((0, 0, 0, 255)))
    grid(dai_h.part(hm), lambda t, r: ring(r, 10.0, t), tdh, [132.0, 160.0], floor_uv, up, flat((0, 0, 0, 255)))
    grid(dai_h.part(hm), lambda t, r: ring(r, 20.0, t), tdh, [10.0, 114.0], floor_uv, up, flat((0, 0, 0, 255)))
    for i in range(32):
        a, b = ring(10.0, 20.0, tdh[i]), ring(10.0, 20.0, tdh[i + 1])
        tri(dai_h.part(hm), a, b, (dx, 20.0, dz), (0, 1, 0), [(0, 0)] * 3, flat((0, 0, 0, 255)))
    hit.children.append(dai_h)

    kabe_h = Joint("a_kabe")
    def wall(a, b, y0=-20.0, y1=320.0):
        # both ways: a wall Mario meets from either side
        for n in (1, -1):
            nn = mul(norm(cross((0.0, 1.0, 0.0), (b[0] - a[0], 0.0, b[1] - a[1]))), n)
            quad(kabe_h.part(hm), (a[0], y0, a[1]), (b[0], y0, b[1]), (b[0], y1, b[1]), (a[0], y1, a[1]), nn,
                 [(0, 0)] * 4, flat((0, 0, 0, 255)))
    def arc_wall(t0, t1):
        n = max(2, int(abs(t1 - t0) / 5))
        for i in range(n):
            wall(rim(t0 + (t1 - t0) * i / n), rim(t0 + (t1 - t0) * (i + 1) / n))
    te0 = math.degrees(math.asin((WALK_Z0 - CZ) / RZ))  # the east gap's ends (the west's mirror them)
    te1 = math.degrees(math.asin((WALK_Z1 - CZ) / RZ))
    arc_wall(te1, 180 - te1)                 # the open front
    arc_wall(180 - te0, 360 + te0)           # round the back
    for s in (-1, 1):
        wall((s * rim(te0)[0], WALK_Z0), (s * BERO_X, WALK_Z0))
        wall((s * rim(te1)[0], WALK_Z1), (s * BERO_X, WALK_Z1))
    def post(cx, cz, r, y0, y1, n=12):
        for i in range(n):
            a0, a1 = math.radians(i * 360 / n), math.radians((i + 1) * 360 / n)
            a = (cx + r * math.cos(a0), cz + r * math.sin(a0))
            b = (cx + r * math.cos(a1), cz + r * math.sin(a1))
            nn = norm((math.cos((a0 + a1) / 2), 0.0, math.sin((a0 + a1) / 2)))
            quad(kabe_h.part(hm), (a[0], y0, a[1]), (b[0], y0, b[1]), (b[0], y1, b[1]), (a[0], y1, a[1]), nn,
                 [(0, 0)] * 4, flat((0, 0, 0, 255)))
            # (a lid: something to stand on, no hole to fall into)
            tri(kabe_h.part(hm), (a[0], y1, a[1]), (b[0], y1, b[1]), (cx, y1, cz), (0, 1, 0), [(0, 0)] * 3,
                flat((0, 0, 0, 255)))
    post(dx, dz, 34.0, 20.0, 114.0)
    for t in COLUMNS_T:
        x, z = rim(t, 0.95)
        post(x, z, 30.0, 0.0, 300.0)
    for s in (-1, 1):
        for lx, lz in LAMPS:
            post(s * lx, lz, 11.0, 0.0, 140.0, n=8)
    hit.children.append(kabe_h)

    # the exits, as tik_05's: the exit's plane (rays pass) facing the room, and a corridor box beyond it
    for s, name in ((-1, "w"), (1, "e")):
        bero = Joint(name + "_bero", attr=4)
        x = s * BERO_X
        zc0, zc1 = WALK_Z0 + 20, WALK_Z1 - 20
        quad(bero.part(hm), (x, 0.0, zc0), (x, 0.0, zc1), (x, 70.0, zc1), (x, 70.0, zc0), (-float(s), 0.0, 0.0),
             [(0, 0)] * 4, flat((0, 0, 0, 255)))
        hit.children.append(bero)
        box = Joint(name + "_yuka")
        x0, x1 = x, s * (BERO_X + 200.0)
        lo, hi = (min(x0, x1), max(x0, x1))
        # inward faces: floor, the far end, both sides, the ceiling
        quad(box.part(hm), (lo, 0.0, WALK_Z0), (hi, 0.0, WALK_Z0), (hi, 0.0, WALK_Z1), (lo, 0.0, WALK_Z1),
             (0, 1, 0), [(0, 0)] * 4, flat((0, 0, 0, 255)))
        quad(box.part(hm), (x1, 0.0, WALK_Z0), (x1, 0.0, WALK_Z1), (x1, 120.0, WALK_Z1), (x1, 120.0, WALK_Z0),
             (-float(s), 0, 0), [(0, 0)] * 4, flat((0, 0, 0, 255)))
        for z, n in ((WALK_Z0, 1.0), (WALK_Z1, -1.0)):
            quad(box.part(hm), (lo, 0.0, z), (hi, 0.0, z), (hi, 120.0, z), (lo, 120.0, z), (0, 0, n),
                 [(0, 0)] * 4, flat((0, 0, 0, 255)))
        quad(box.part(hm), (lo, 120.0, WALK_Z0), (hi, 120.0, WALK_Z0), (hi, 120.0, WALK_Z1), (lo, 120.0, WALK_Z1),
             (0, -1, 0), [(0, 0)] * 4, flat((0, 0, 0, 255)))
        hit.children.append(box)
    return root


# materials: texture (or None), alpha-tested, wraps
MATERIALS = {
    "sky": ("hv_sky", False),
    "cloudsea": (None, False),
    "cloud": ("hv_cloud", True),
    "floor": ("hv_floor", False),
    "trim": ("hv_trim", False),
    "rim": ("hv_rim", False),
    "star": ("hv_star", True),
    "column": ("hv_column", False),
    "gold": ("hv_gold", False),
    "rail": ("hv_rail", True),
    "hit": (None, False),
}


# ----------------------------------------------------------------- writer --
class Writer:
    def __init__(self):
        self.b = bytearray()
        self.relocs = []
        self.strings = {}

    def align(self, a):
        while len(self.b) % a:
            self.b.append(0)

    def alloc(self, size, a=4):
        self.align(a)
        at = len(self.b)
        self.b += bytes(size)
        return at

    def u32(self, at, v):
        struct.pack_into(">I", self.b, at, v & 0xFFFFFFFF)

    def ptr(self, at, target):
        """a pointer word at `at` to data offset `target` (None: NULL, not relocated)"""
        if target is None:
            self.u32(at, 0)
            return
        self.u32(at, target)
        self.relocs.append(at)

    def string(self, s):
        if s not in self.strings:
            at = self.alloc(len(s) + 1, 1)
            self.b[at:at + len(s)] = s.encode("ascii")
            self.strings[s] = at
        return self.strings[s]


def q(v, frac, lo=-32768, hi=32767):
    x = int(round(v * (1 << frac)))
    if not lo <= x <= hi:
        raise SystemExit(f"gen_haven_room: {v} out of range at {frac} fraction bits")
    return x


def write(root):
    w = Writer()
    # pools: file units are game units / 10
    pos, nrm, col, uv = {}, {}, {}, {}

    def idx(pool, key):
        if key not in pool:
            pool[key] = len(pool)
        return pool[key]

    joints = []

    def collect(j):
        joints.append(j)
        for c in j.children:
            collect(c)
    collect(root)

    # vertex records per part
    lists = {}
    for j in joints:
        for name, part in j.parts.items():
            tex, _ = MATERIALS[name]
            out = []
            for strip in part.strips:
                recs = []
                for p, n, t, c in strip:
                    rec = [idx(pos, tuple(q(v / 10.0, POS_FRAC) for v in p)),
                           idx(nrm, tuple(max(-64, min(64, int(round(v * 64)))) for v in n))]
                    if name != "hit":
                        rec.append(idx(col, tuple(c)))
                        if tex is not None:
                            rec.append(idx(uv, (q(t[0], TEX_FRAC), q(t[1], TEX_FRAC))))
                    recs.append(rec)
                out.append(recs)
            lists[(j.name, name)] = out
    for pool, nm in ((pos, "positions"), (nrm, "normals"), (col, "colours"), (uv, "tex coords")):
        if len(pool) > 0xFFFF:
            raise SystemExit(f"gen_haven_room: {len(pool)} {nm}: more than 16-bit indices")

    def array(pool, fmt):
        items = sorted(pool, key=pool.get)
        at = w.alloc(4 + struct.calcsize(fmt) * len(items) + 32, 32)
        w.u32(at, len(items))
        o = at + 4
        for it in items:
            struct.pack_into(fmt, w.b, o, *it)
            o += struct.calcsize(fmt)
        return at

    # chunk: information (first, at 0)
    info = w.alloc(0x14, 4)
    # vertex arrays and the vcd table
    pos_at, nrm_at = array(pos, ">hhh"), array(nrm, ">bbb")
    col_at, uv_at = array(col, ">BBBB"), array(uv, ">hh")
    vcd = w.alloc(0x68, 4)
    w.ptr(vcd + 0x0, pos_at)
    w.ptr(vcd + 0x4, nrm_at)
    w.u32(vcd + 0x8, 1)
    w.ptr(vcd + 0xC, col_at)
    w.u32(vcd + 0x14, 1)
    w.ptr(vcd + 0x18, uv_at)
    w.u32(vcd + 0x44, POS_FRAC)
    w.u32(vcd + 0x48, TEX_FRAC)

    # textures, samplers, materials
    tev = w.alloc(16, 4)
    texinfo = {}
    for name, tw, th in TEXTURES:
        at = w.alloc(0x10, 4)
        w.ptr(at, w.string(name))
        w.b[at + 4] = 2  # (the texture file's own format is what's drawn)
        struct.pack_into(">HH", w.b, at + 8, tw, th)
        texinfo[name] = at
    mats = {}
    for name, (tex, alpha) in MATERIALS.items():
        at = w.alloc(0x114, 4)
        mname = "hv_" + name + ("_v" if name != "hit" else "")
        w.ptr(at, w.string(mname))
        w.b[at + 4:at + 8] = bytes((0xCC, 0xCC, 0xCC, 0xFF))
        w.b[at + 8] = 1  # lightMode: the vertex colours
        w.b[at + 9] = 1
        w.b[at + 0xA] = 0
        if tex is not None:
            s = w.alloc(0xC, 4)
            w.ptr(s, texinfo[tex])
            w.b[s + 8] = 1  # wrap S: repeat
            w.b[s + 9] = 1  # wrap T: repeat
            w.b[s + 0xA] = 1 if alpha else 0
            w.b[at + 0xB] = 1
            w.ptr(at + 0xC, s)
        for k in range(8):
            struct.pack_into(">7f", w.b, at + 0x2C + k * 0x1C, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0, 0.0)
        w.b[at + 0x10C:at + 0x110] = b"\xff\xff\xff\xff"
        w.ptr(at + 0x110, tev)
        mats[name] = (at, mname)

    # meshes and their display lists
    def mesh(jname, pname):
        recs = lists[(jname, pname)]
        tex, _ = MATERIALS[pname]
        mask = 0x3 if pname == "hit" else (0x17 if tex is not None else 0x7)
        stride = 2 * bin(mask).count("1")
        dls = []
        for strip in recs:
            size = 3 + stride * len(strip)
            size = (size + 31) & ~31
            at = w.alloc(size, 32)
            w.b[at] = 0x98
            struct.pack_into(">H", w.b, at + 1, len(strip))
            o = at + 3
            for r in strip:
                for v in r:
                    struct.pack_into(">H", w.b, o, v)
                    o += 2
            dls.append((at, size))
        m = w.alloc(0x10 + 8 * len(dls), 4)
        w.b[m] = 1
        w.b[m + 3] = 1
        w.u32(m + 4, len(dls))
        w.u32(m + 8, mask)
        w.ptr(m + 0xC, vcd)
        for k, (at, size) in enumerate(dls):
            w.ptr(m + 0x10 + 8 * k, at)
            w.u32(m + 0x14 + 8 * k, size)
        return m

    # bounding boxes (local, file units)
    def bbox(j):
        pts = []
        for part in j.parts.values():
            for strip in part.strips:
                pts += [p for p, _, _, _ in strip]
        for c in j.children:
            mn, mx = bbox(c)
            if mn is not None:
                for x in (mn[0], mx[0]):
                    for y in (mn[1], mx[1]):
                        for z in (mn[2], mx[2]):
                            pts.append((x * 10 + c.trans[0], y * 10 + c.trans[1], z * 10 + c.trans[2]))
        if not pts:
            return None, None
        return (tuple(min(p[i] for p in pts) / 10.0 for i in range(3)),
                tuple(max(p[i] for p in pts) / 10.0 for i in range(3)))

    joint_at = {}

    def emit(j, parent):
        parts = list(j.parts.keys())
        if len(parts) > 8:
            raise SystemExit(f"gen_haven_room: {j.name} has {len(parts)} parts (8 at most)")
        at = w.alloc(0x60 + 8 * len(parts), 4)
        joint_at[j.name] = at
        w.ptr(at, w.string(j.name))
        w.ptr(at + 4, w.string(j.kind if parts else "null"))
        w.ptr(at + 8, parent)
        struct.pack_into(">3f", w.b, at + 0x18, 1.0, 1.0, 1.0)
        struct.pack_into(">3f", w.b, at + 0x24, 0.0, 0.0, 0.0)
        struct.pack_into(">3f", w.b, at + 0x30, j.trans[0] / 10.0, j.trans[1] / 10.0, j.trans[2] / 10.0)
        mn, mx = bbox(j)
        if mn is None:
            mn = mx = (0.0, 0.0, 0.0)
        struct.pack_into(">3f", w.b, at + 0x3C, *mn)
        struct.pack_into(">3f", w.b, at + 0x48, *mx)
        dm = w.alloc(0x10, 4)
        w.b[dm + 1] = j.cull
        struct.pack_into(">i", w.b, dm + 8, j.attr)
        w.ptr(at + 0x58, dm)
        w.u32(at + 0x5C, len(parts))
        for k, pname in enumerate(parts):
            w.ptr(at + 0x60 + 8 * k, mats[pname][0])
            w.ptr(at + 0x64 + 8 * k, mesh(j.name, pname))
        prev = None
        kids = []
        for c in j.children:
            ca = emit(c, at)
            kids.append(ca)
        for k, ca in enumerate(kids):
            w.ptr(ca + 0x14, kids[k - 1] if k > 0 else None)
            w.ptr(ca + 0x10, kids[k + 1] if k + 1 < len(kids) else None)
        w.ptr(at + 0xC, kids[0] if kids else None)
        return at

    top = emit(root, None)
    w.ptr(info + 0, w.string("ver1.02"))
    w.ptr(info + 4, top)
    w.ptr(info + 8, w.string("S"))
    w.ptr(info + 0xC, w.string("A"))
    w.ptr(info + 0x10, w.string("--/--/-- --:--:--"))

    # the other chunks
    textab = w.alloc(4 + 4 * len(TEXTURES), 4)
    w.u32(textab, len(TEXTURES))
    for k, (name, _, _) in enumerate(TEXTURES):
        w.ptr(textab + 4 + 4 * k, w.string(name))
    matnames = w.alloc(4 + 8 * len(mats), 4)
    w.u32(matnames, len(mats))
    for k, (at, mname) in enumerate(mats.values()):
        w.ptr(matnames + 4 + 8 * k, w.string(mname))
        w.ptr(matnames + 8 + 8 * k, at)
    lights = w.alloc(4, 4)
    fog = w.alloc(0x14, 4)
    struct.pack_into(">ii", w.b, fog, 0, 0)
    struct.pack_into(">ff", w.b, fog + 8, 300.0, 2200.0)
    w.b[fog + 0x10:fog + 0x14] = b"\x00\x00\x00\xff"
    w.align(4)

    chunks = [("information", info), ("vcd_table", vcd), ("texture_table", textab),
              ("material_name_table", matnames), ("light_table", lights), ("fog_table", fog)]
    data = bytes(w.b)
    rel = sorted(w.relocs)
    names = bytearray()
    name_at = []
    for n, _ in chunks:
        name_at.append(len(names))
        names += n.encode("ascii") + b"\0"
    body = bytearray()
    body += data
    body += b"".join(struct.pack(">I", r) for r in rel)
    body += b"".join(struct.pack(">II", o, s) for (_, o), s in zip(chunks, name_at))
    body += names
    size = 0x20 + len(body)
    head = struct.pack(">5i", size, len(data), len(rel), len(chunks), 0) + bytes(0xC)
    stats = dict(positions=len(pos), normals=len(nrm), colours=len(col), uvs=len(uv), joints=len(joints))
    return head + bytes(body), stats


# ------------------------------------------------------------------ checks --
def floors(root):
    """every collision triangle (game units), as the game reads them"""
    tris = []

    def walk(j, off, in_hit):
        off = add(off, j.trans)
        in_hit = in_hit or j.name == "A"
        if in_hit:
            for part in j.parts.values():
                for strip in part.strips:
                    vs = [add(p, off) for p, _, _, _ in strip]
                    for k in range(len(vs) - 2):
                        a, b, c = (vs[k], vs[k + 2], vs[k + 1]) if k % 2 == 0 else (vs[k], vs[k + 1], vs[k + 2])
                        tris.append((j.name, j.attr, a, b, c))
        for c in j.children:
            walk(c, off, in_hit)
    walk(root, (0.0, 0.0, 0.0), False)
    return tris


def game_normal(a, b, c):
    return cross(sub(c, a), sub(a, b))


def floor_at(tris, x, z):
    best = None
    for name, attr, a, b, c in tris:
        if attr & 4:
            continue
        n = game_normal(a, b, c)
        ln = math.sqrt(dot(n, n))
        if ln < 1e-9 or n[1] / ln < 0.5:
            continue
        d = (b[2] - c[2]) * (a[0] - c[0]) + (c[0] - b[0]) * (a[2] - c[2])
        if abs(d) < 1e-9:
            continue
        l1 = ((b[2] - c[2]) * (x - c[0]) + (c[0] - b[0]) * (z - c[2])) / d
        l2 = ((c[2] - a[2]) * (x - c[0]) + (a[0] - c[0]) * (z - c[2])) / d
        if l1 >= -1e-6 and l2 >= -1e-6 and 1 - l1 - l2 >= -1e-6:
            y = l1 * a[1] + l2 * b[1] + (1 - l1 - l2) * c[1]
            best = y if best is None else max(best, y)
    return best


def wall_near(tris, x, z, r, y=10.0):
    """the nearest wall (from y up) within r of (x, z), or None"""
    near = None
    for name, attr, a, b, c in tris:
        if attr & 4:
            continue
        n = game_normal(a, b, c)
        ln = math.sqrt(dot(n, n))
        if ln < 1e-9 or abs(n[1]) / ln > 0.5:
            continue
        if max(a[1], b[1], c[1]) < y or min(a[1], b[1], c[1]) > y + 40:
            continue
        for p, q2 in ((a, b), (b, c), (c, a)):
            px, pz, qx, qz = p[0], p[2], q2[0], q2[2]
            L = (qx - px) ** 2 + (qz - pz) ** 2
            f = 0.0 if L < 1e-9 else max(0.0, min(1.0, ((x - px) * (qx - px) + (z - pz) * (qz - pz)) / L))
            d = math.hypot(x - (px + f * (qx - px)), z - (pz + f * (qz - pz)))
            if d < r and (near is None or d < near[0]):
                near = (d, name)
    return near


# where the room's script and others put things (pm64_haven_aurora.c, spm_bosses_aurora.c, pm64_story_aurora.c)
SPOTS = {
    "arrival": (490, 30), "rowf": (380, 100), "board": (-330, -150),
    # (by game, so each reads as one group from the room's camera, every boss and every shared spot in its game's part
    # (group_check): Super Paper Mario's on the west side, Paper Mario 64's on the east (the two
    # biggest deepest), Sticker Star's round the back of the dais west of x 140, Petey in the middle; within each group
    # each boss clear of the others by its size as drawn (WIDE), and none hiding another's head from the room's camera
    # (view_check). Fitted (a search over the open floor) after the owner's still of 0.7.0: Super Paper Mario's a pile
    # on the west, Paper Mario 64's a crowd by the east way in)
    "spm O'Chunks": (-360, -380), "spm Mimi": (-320, -80), "spm Dimentio": (-400, -110), "spm Fracktail": (-450, -220),
    "spm Francis": (-290, -320), "spm Mr. L": (-270, -150), "spm Bonechill": (-550, -130), "spm Bleck": (-210, -370),
    "spm spot 1": (-200, -90), "spm spot 2": (-310, -230),
    # (the Koopa Bros.' one figure for both their fights: their rematch's row never stands)
    "pm64 Jr. Troopa": (270, -150), "pm64 Koopa Bros.": (360, -90), "pm64 Tubba Blubba": (530, -210),
    "pm64 Tutankoopa": (550, -120), "pm64 Lava Piranha": (310, -250), "pm64 General Guy": (200, -80),
    "pm64 Huff N. Puff": (430, -340), "pm64 Bowser": (260, -390), "pm64 Crystal King": (380, -190),
    "pm64 Kammy Koopa": (450, -130),
    # (ss_bosses_aurora.c kBoss / kSpots: Sticker Star's bosses)
    "ss Goomba": (-140, -570), "ss Pokey": (-230, -550), "ss Blooper": (-280, -480), "ss Petey": (-10, -580),
    "ss Blizzard": (130, -490), "ss Kamek": (-150, -480), "ss Jr.": (-70, -520), "ss Bowser": (60, -530),
    "ss spot 1": (-460, -410),
    # (ss_things_aurora.c kSpots: Sticker Star's Thing collector)
    "ss things 1": (240, 130), "ss things 2": (100, 150), "ss things 3": (-30, 150),
    # (pm64_dojo_aurora.c kNpc: the PM64 dojo, front-west)
    "dojo Chan": (-300, 110), "dojo Lee": (-225, 110), "dojo Master": (-150, 110),
}
# the partners' arc (pm64_haven_aurora.c kAt): round the dais, 240 out, from the west round the front to the east
ARC = [(round(DAIS[0] + 240 * math.cos(math.radians(a))), round(DAIS[1] + 240 * math.sin(math.radians(a))))
       for a in (157.8, 138.4, 119.0, 99.6, 80.2, 60.8, 41.4, 22.0)]

# --- the view check: from the room's camera, does any Sticker Star boss hide another's head, or Rowf's, the board's
# or the collector's? (Then the whole room's, every game's bosses: room_view_check.) A head: the top HEAD of its box;
# before every game's bosses shared the view this held each Sticker Star boss's whole box to 5% hidden, which with
# Paper Mario 64's and Super Paper Mario's spread out by size (0.7.0) it can't keep without hiding one behind them.
# Each is a box (width, height) standing on its spot, as drawn in the room (full size measured off the room's stills,
# times ss_bosses_aurora.c's kFieldScale: 0.6 for the giants). The camera: the road's, 596 behind Mario and 125 up,
# 8 degrees down, 25 degrees tall, 16:9 (fitted to the stills). Cameras: Mario on his way in (the east way, 490 30)
# and walking on along the plaza's front, and Mario set beside each boss as $TTYD_SSB_TEST sets him.
SS_SIZE = {
    "ss Goomba": (83, 71), "ss Pokey": (31, 103), "ss Blooper": (42, 78), "ss Petey": (71, 95),
    "ss Blizzard": (52, 63), "ss Kamek": (32, 36), "ss Jr.": (43, 52), "ss Bowser": (74, 64),
}
CAM_BACK, CAM_UP, CAM_PITCH, CAM_HALF_FOV = 596.0, 125.0, 8.0, 12.5
HIDE_MAX = 0.2  # of a Sticker Star boss's head another may cover (view_check)
# Every game's bosses as drawn in the room: the width (each one's visible pixels or its model's box, as the row
# place_haven_groups logs it: "[haven] boss ... N wide"; the shared spots a middling 50), what spotCheck spaces them
# by; and the box seen from the camera (width, height; measured off the room's stills where the drawn width isn't
# what shows: Fracktail's 170 is its long body, mostly coiled out of sight; Huff N. Puff's height takes in how
# high he floats). Sticker Star's boxes: SS_SIZE.
WIDE = {
    "pm64 Jr. Troopa": 25, "pm64 Koopa Bros.": 34, "pm64 Huff N. Puff": 162, "pm64 Tutankoopa": 38,
    "pm64 Tubba Blubba": 100, "pm64 Lava Piranha": 64, "pm64 General Guy": 28,
    "pm64 Crystal King": 57, "pm64 Kammy Koopa": 77, "pm64 Bowser": 149,
    "spm O'Chunks": 46, "spm Mimi": 25, "spm Dimentio": 27, "spm Fracktail": 170, "spm Francis": 79, "spm Mr. L": 25,
    "spm Bonechill": 50, "spm Bleck": 33,
    "ss Goomba": 38, "ss Pokey": 25, "ss Blooper": 102, "ss Petey": 40, "ss Blizzard": 27, "ss Kamek": 25, "ss Jr.": 26,
    "ss Bowser": 39,
    "spm spot 1": 50, "spm spot 2": 50, "ss spot 1": 50,
}
BOX = {
    "pm64 Jr. Troopa": (25, 38), "pm64 Koopa Bros.": (34, 42), "pm64 Huff N. Puff": (162, 175),
    "pm64 Tutankoopa": (38, 56), "pm64 Tubba Blubba": (100, 120), "pm64 Lava Piranha": (64, 80),
    "pm64 General Guy": (28, 55), "pm64 Crystal King": (57, 70),
    "pm64 Kammy Koopa": (77, 55), "pm64 Bowser": (149, 150),
    "spm O'Chunks": (75, 88), "spm Mimi": (25, 35), "spm Dimentio": (40, 57), "spm Fracktail": (120, 130),
    "spm Francis": (79, 45), "spm Mr. L": (30, 42), "spm Bonechill": (90, 100), "spm Bleck": (40, 60),
    **SS_SIZE,
}
# the whole room's view: from Mario walking in along the plaza's front from either way, standing where the row
# place_haven_groups' stills and the wide stills (teaser_haven_wide: the plaza's middle, 0 0 150, and its sides)
# stand him, no boss hides more than HEAD_HIDE_MAX of another's upper part (its head and shoulders, the top HEAD of
# its box: what tells who it is; with every game linked the room holds more than its width can show side by side, so
# the lower parts may overlap; the owner, 0.7.0: about 15%), nor more than PROP_HIDE_MAX of Rowf's, the board's, the
# collector's or the dojo's. Just in from a way in (x +-490) Mario stands beside its group, the others' heads in a
# row behind it: there WAY_IN_HIDE_MAX (Fracktail's coils over O'Chunks from the west way's mouth)
HEAD, HEAD_HIDE_MAX, PROP_HIDE_MAX, WAY_IN_HIDE_MAX = 0.6, 0.15, 0.25, 0.55
ROOM_CAMS = [(f"walking in at x {x}", x, 30) for x in (490, 300, 100, -100, -300, -490)] + \
    [("the row's east still", 330, -40), ("the row's middle still", 0, -180), ("the row's west still", -330, -40),
     ("the wide still's middle", 0, 150), ("the wide still, further back", 0, 230),
     ("the wide still's west", -330, 120), ("the wide still's east", 330, 120)]


def view_boxes():
    boxes = {n: (SPOTS[n], SS_SIZE[n]) for n in SS_SIZE}
    for n, p in SPOTS.items():
        if n in ("rowf", "board") or n.startswith("ss things"):
            boxes[n] = (p, (35, 45))
    return boxes


def view_cams():
    cams = [(f"walking in at x {x}", x, 30) for x in (490, 300, 100)]
    for n, ((x, z), (w, _)) in ((n, (SPOTS[n], SS_SIZE[n])) for n in SS_SIZE):
        side = -1 if x > 0 else 1  # (the test sets Mario beside it, the pedestal's side first, a little forward)
        cams.append((f"beside {n[3:]}", x + side * (30 + w * 0.4), z + 15))
    return cams


def view_box(mx, mz, p, wh):
    f = 240 / math.tan(math.radians(CAM_HALF_FOV))
    c, s = math.cos(math.radians(CAM_PITCH)), math.sin(math.radians(CAM_PITCH))

    def proj(x, y, z):
        dx, dy, dz = x - mx, y - CAM_UP, mz + CAM_BACK - z
        d = dz * c - dy * s
        return f * dx / d, -f * (dy * c + dz * s) / d, d
    (x, z), (w, h) = p, wh
    w *= 1.15  # (a margin: the sizes are estimates)
    l, b, d = proj(x - w / 2, 0, z)
    r, t, _ = proj(x + w / 2, h, z)
    return l, t, r, b, d


def view_check():
    boxes = view_boxes()
    bad = 0
    for cam, mx, mz in view_cams():
        R = {n: view_box(mx, mz, p, wh) for n, (p, wh) in boxes.items()}
        for a in SS_SIZE:
            for o in R:
                if o == a or (o in SS_SIZE and o < a):
                    continue
                front, back = (R[a], R[o]) if R[a][4] < R[o][4] else (R[o], R[a])
                hid = head_hidden(front, back)
                if hid > HIDE_MAX:
                    bad += 1
                    who = (a, o) if front is R[a] else (o, a)
                    print(f"  {cam}: {who[0]} hides {hid:.0%} of {who[1]}  <-- not clear")
    if not bad:
        print(f"  view: no Sticker Star boss hides another, Rowf, the board or the collector, from "
              f"{len(view_cams())} cameras")
    return bad + room_view_check()


def head_hidden(front, back):
    """how much of back's upper part (HEAD of its box) front covers, from one camera (view_box's)"""
    if max(front[0], back[0]) > 427 or min(front[2], back[2]) < -427:
        return 0.0  # (off the screen's sides: 854 wide)
    top, bottom = back[1], back[1] + (back[3] - back[1]) * HEAD
    ix = max(0.0, min(front[2], back[2]) - max(front[0], back[0]))
    iy = max(0.0, min(front[3], bottom) - max(front[1], top))
    return ix * iy / ((back[2] - back[0]) * (bottom - top))


def room_view_check():
    boxes = {n: (SPOTS[n], BOX[n]) for n in BOX}
    for n, p in SPOTS.items():
        if n in ("rowf", "board") or n.startswith(("ss things", "dojo")):
            boxes[n] = (p, (35, 45))
    bad = worst = 0
    for cam, mx, mz in ROOM_CAMS:
        R = {n: view_box(mx, mz, p, wh) for n, (p, wh) in boxes.items()}
        names = sorted(R)
        for i, a in enumerate(names):
            for o in names[i + 1:]:
                if a not in BOX and o not in BOX:
                    continue
                front, back = (R[a], R[o]) if R[a][4] < R[o][4] else (R[o], R[a])
                hid = head_hidden(front, back)
                most = (PROP_HIDE_MAX if a not in BOX or o not in BOX
                        else WAY_IN_HIDE_MAX if abs(mx) >= 490 else HEAD_HIDE_MAX)
                worst = max(worst, hid) if most == HEAD_HIDE_MAX else worst
                if hid > most:
                    bad += 1
                    who = (a, o) if front is R[a] else (o, a)
                    print(f"  {cam}: {who[0]} hides {hid:.0%} of {who[1]}'s head  <-- not clear")
    if not bad:
        print(f"  room view: no boss hides more than {worst:.0%} of another's head from {len(ROOM_CAMS)} cameras "
              f"({WAY_IN_HIDE_MAX:.0%} just in from a way in; Rowf's, the board's, the collector's, the dojo's "
              f"{PROP_HIDE_MAX:.0%})")
    return bad


# --- the group check: each game's bosses (their own spots and their shared ones) in their own part of the plaza, as
# pm64_haven_aurora.c's spotCheck holds them in the game: Sticker Star's the back (z -395 and further back), Super
# Paper Mario's the west and Paper Mario 64's the east (x 140 or more out, the corner behind it too: the owner's wide
# view, 0.7.0, where they still piled up at its right; Sticker Star's back west of x 140), and no boss nearer
# than GROUP_GAP to another game's. (A playtest found Mizzter Blizzard among Super Paper Mario's on the west.) Within
# a group (and from any other boss), each clear by its size as drawn: half its width (WIDE) each and IN_GAP between;
# from the room's other NPCs (Rowf, the collector, the dojo, the partners' arc: 30 wide) half widths and NPC_GAP; each
# ARRIVE_CLEAR or more from where Mario (and Kersti) come in by either way, and out of the walkways' lane (nothing
# reaching forward of WALK_Z0 outside the middle). And SPOT_CLEAR (80) from each other: the Super Paper Mario and
# Sticker Star bosses' own spots are only taken when that clear of every NPC (spm_bosses_aurora.c's and
# ss_bosses_aurora.c's spotClear). (The owner's still, 0.7.0: Super Paper Mario's in a pile on the west, Paper Mario
# 64's crowding the east way in.)
GROUP_BACK_Z, GROUP_SIDE_X, GROUP_GAP = -395, 140, 100
IN_GAP, NPC_GAP, ARRIVE_CLEAR, WALK_X, SPOT_CLEAR = 15, 15, 150, 140, 80
GROUPS = {"ss": ("the back", lambda x, z: z <= GROUP_BACK_Z and x < GROUP_SIDE_X),
          "spm": ("the west", lambda x, z: x <= -GROUP_SIDE_X and z > GROUP_BACK_Z),
          "pm64": ("the east", lambda x, z: x >= GROUP_SIDE_X)}


def group_check():
    bad = 0
    bosses = [(n, n.split()[0], p) for n, p in SPOTS.items()
              if n.split()[0] in GROUPS and not n.startswith("ss things")]
    for n, game, (x, z) in bosses:
        part, inside = GROUPS[game]
        if not inside(x, z):
            print(f"  {n} ({x}, {z}) is not in {part}  <-- stray")
            bad += 1
        half = WIDE[n] / 2
        for m, other, q in bosses:
            d = math.dist((x, z), q)
            if n >= m:
                continue
            if other != game and d < GROUP_GAP:
                print(f"  {n} and {m}: {d:.0f} apart, two games' groups  <-- too near")
                bad += 1
            elif d < max(half + WIDE[m] / 2 + IN_GAP, SPOT_CLEAR):
                print(f"  {n} and {m}: {d:.0f} apart, {max(half + WIDE[m] / 2 + IN_GAP, SPOT_CLEAR):.0f} the least "
                      f"as drawn  <-- crowded")
                bad += 1
        others = [(o, SPOTS[o]) for o in SPOTS if o in ("rowf",) or o.startswith(("ss things", "dojo"))]
        for o, q in others + [(f"partner {i + 1}", p) for i, p in enumerate(ARC)]:
            if math.dist((x, z), q) < half + 15 + NPC_GAP:
                print(f"  {n} and {o}: {math.dist((x, z), q):.0f} apart  <-- crowded")
                bad += 1
        for way in ((490, 30), (-490, 30)):
            if math.dist((x, z), way) < ARRIVE_CLEAR:
                print(f"  {n}: {math.dist((x, z), way):.0f} from the way in at {way}  <-- in the way in")
                bad += 1
        if abs(x) >= WALK_X and z + half > WALK_Z0:
            print(f"  {n}: reaches z {z + half:.0f}, the walkways' lane  <-- in the way in")
            bad += 1
    if not bad:
        print(f"  groups: {', '.join(f'{g} in {p}' for g, (p, _) in GROUPS.items())}, {GROUP_GAP} or more apart; "
              f"each clear of the others by its size as drawn and {IN_GAP}, of the ways in by {ARRIVE_CLEAR}")
    return bad


def check(root):
    tris = floors(root)
    bad = group_check()
    for name, (x, z) in list(SPOTS.items()) + [(f"partner {i + 1}", p) for i, p in enumerate(ARC)]:
        y = floor_at(tris, x, z)
        r = WIDE.get(name, 0) / 2
        wn = wall_near(tris, x, z, max(34.0, r))  # (a big one: its half width clear, as spotCheck's rays)
        # (and floor all round its feet, the ground's: not up the dais's slope nor over the edge)
        rim_ok = all((fy := floor_at(tris, x + r * math.cos(k * math.pi / 4), z + r * math.sin(k * math.pi / 4)))
                     is not None and fy < 1.0 for k in range(8)) if name in WIDE else True
        ok = y is not None and y < 1.0 and wn is None and rim_ok
        if not ok:
            bad += 1
        print(f"  {name:16s} ({x:5.0f}, {z:5.0f}): floor {y if y is None else round(y, 1)}"
              f"{'' if wn is None else f', wall {wn[1]} {wn[0]:.0f} away'}{'' if ok else '  <-- not clear'}")
    # the exits' walks: floor from the plaza out past each exit
    for s in (-1, 1):
        for x in range(0, int(WALK_END) - 20, 20):
            if floor_at(tris, s * x, 30) is None:
                print(f"  no floor at ({s * x}, 30) on the way out")
                bad += 1
    return bad + view_check()


def write_obj(root, path):
    with open(path, "w") as f:
        n = 1

        def walk(j, off):
            nonlocal n
            off = add(off, j.trans)
            f.write(f"o {j.name}\n")
            for pname, part in j.parts.items():
                f.write(f"g {j.name}_{pname}\n")
                for strip in part.strips:
                    for p, _, _, _ in strip:
                        p = add(p, off)
                        f.write(f"v {p[0]:.2f} {p[1]:.2f} {p[2]:.2f}\n")
                    for k in range(len(strip) - 2):
                        a, b, c = (n + k, n + k + 2, n + k + 1) if k % 2 == 0 else (n + k, n + k + 1, n + k + 2)
                        f.write(f"f {a} {b} {c}\n")
                    n += len(strip)
            for c in j.children:
                walk(c, off)
        walk(root, (0.0, 0.0, 0.0))


def as_inc(data):
    lines = ["/* Star Haven's room: its map file, written by tools/port/gen_haven_room.py (geometry of ours; no disc",
             " * data). Don't edit: run the tool. */"]
    for i in range(0, len(data), 24):
        lines.append(", ".join(f"0x{b:02x}" for b in data[i:i + 24]) + ",")
    return "\n".join(lines) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=OUT)
    ap.add_argument("--obj", default="")
    ap.add_argument("--bin", default="", help="also write the map file's bytes")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    root = build()
    data, stats = write(root)
    text = as_inc(data)
    if a.check:
        with open(a.out) as f:
            same = f.read() == text
        print("haven_room_map.inc is " + ("up to date" if same else "OUT OF DATE: run tools/port/gen_haven_room.py"))
        return 0 if same else 1
    print(f"the room's map file: {len(data)} bytes; {stats}")
    print("spots:")
    bad = check(root)
    if bad:
        print(f"gen_haven_room: {bad} spots not clear")
        return 1
    with open(a.out, "w", newline="\n") as f:
        f.write(text)
    if a.obj:
        write_obj(root, a.obj)
    if a.bin:
        with open(a.bin, "wb") as f:
            f.write(data)
    return 0


if __name__ == "__main__":
    sys.exit(main())
