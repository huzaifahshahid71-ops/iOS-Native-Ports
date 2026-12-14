"""An alternative Emperor barracks for the Reimagined art pack.

The lion opens its jaws over the soldiers' path. The hall, cloth and
reclining body use the existing Imperial kit. The face is a distance
field with a lower jaw in architectural coordinates so that the paws,
teeth, lining and lights all leave room for the original passage.

Run as reimagined_barracks_emperor_lion_gate.py with a separate --out.
Use --damaged for the matching broken version.
"""

import math
import os
import sys

import bmesh
import bpy
import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import barracks_detail as detail
import heavy_factory_kit as HF
import reimagined_barracks_emperor_lion_gate as G

EB, LG, BC = G.EB, G.LG, G.BC
SD, K, RK = G.SD, G.K, G.RK
AX, DAMAGED = G.AX, G.DAMAGED
# Building space: (forward towards the player, lateral towards the
# east paw, height off the ground), all measured in model pixels.
MOUTH = SD.Kit(SD.Frame((AX, 0, 0), (0, -1, 0), (0, 0, 1)))
SCULPT = LG.gate_lion
SCULPT_DETAIL = G.sculpt_detail
EYE = (8.22, 3.87, 0.31)


def head(field, h, jaw):
    """High zygomatic arch, narrow bridge, a split upper lip over the teeth."""
    field.add(h.E((0, 0, 0), (6.6, 6.72, 5.86)), k=2.3)
    field.add(h.E((4.0, 0, 1.37), (5.00, 5.22, 3.9)), k=1.6)
    field.add(h.E2((3.93, 5.48, -1.32), (4.72, 2.13, 2.61)), k=1.12)
    field.add(h.E2((1.85, 5.45, -4.64), (4.32, 2.35, 3.95)), k=1.45)
    for sign in (-1, 1):
        brow = h.sub(roll=sign * 16, at=(7.11, sign * 3.49, 1.70))
        field.add(brow.E((0, 0.0, 0), (1.66, 2.44, 0.87)), k=0.93)
        field.add(h.C((7.74, 2.05 * sign, 1.38), (5.03, 1.1 * sign, 4.66), 1.0, 0.48), k=0.78)
    field.add(h.E2((7.66, 3.99, -0.75), (1.32, 1.67, 0.57)), k=0.35)
    field.add(h.E2((7.01, 4.86, -2.52), (2.67, 1.71, 1.74)), k=0.87)
    field.add(h.C2((6.82, 5.07, -2.16), (9.27, 4.66, -4.53), 1.35, 1.54), k=0.79)

    bridge = h.sub(pitch=-18, at=(7.6, 0, 1.64))
    field.add(bridge.B((3.06, 0, -1.28), (3.61, 1.82, 1.42), 0.84), k=0.68)
    field.add(h.B((10.18, 0, -3.49), (3.36, 2.63, 2.93), 1.48), k=0.83)
    field.add(h.E2((10.17, 2.29, -2.65), (3.21, 1.87, 2.42)), k=0.57)
    field.add(h.E2((10.41, 4.23, -5.12), (2.31, 2.29, 2.36)), k=0.69)
    field.add(h.E2((11.68, 2.31, -5.22), (2.63, 2.54, 2.72)), k=0.27)
    field.add(h.E2((9.46, 5.89, -6.03), (2.78, 1.73, 2.12)), k=0.55)
    field.add(h.E((13.26, 0, -2.49), (1.03, 2.42, 1.27)), k=0.21)
    field.add(h.C((13.66, 0, -2.28), (13.73, 0, -4.23), 0.99, 0.56), k=0.44)
    field.add(MOUTH.T2([(11.21, 0.1, 27.01), (11.94, 3.71, 27.18), (10.91, 6.06, 27.9),
                         (9.60, 9.44, 27.6), (7.07, 10.96, 23.88)],
                        [1.71, 2.03, 1.82, 2.44, 2.44]), k=1.54)

    # The jaw curves back to the neck above the bracelets, then comes
    # forward between the paws to carry the lower canines.
    field.add(MOUTH.T2([(0.35, 10.1, 29.0), (2.01, 10.47, 21.82), (4.32, 10.09, 16.8),
                         (6.2, 9.37, 12.22), (10.73, 8.86, 6.56)],
                        [3.95, 4.08, 3.0, 2.31, 1.73]), k=1.19)
    field.add(MOUTH.E2((7.42, 9.74, 26.48), (3.03, 3.19, 3.92)), k=1.27)


def hollows(field, h, jaw):
    """Carve the orbits, flared nostrils, lips and ear shells after the mane."""
    for sign in (-1, 1):
        socket = h.sub(yaw=sign * 26, pitch=8, roll=sign * 13, at=(EYE[0], EYE[1] * sign, EYE[2]))
        field.cut(socket.E((0.42, 0, 0), (0.98, 1.46, 0.74)), k=0.27)
        field.cut(h.T([(14.52, sign * 0.74, -3.28), (13.76, sign * 1.45, -3.18),
                       (13.02, sign * 2.19, -2.38)], [0.39, 0.56, 0.39]), k=0.21)
        field.cut(h.T([(12.44, 2.49 * sign, -1.73), (11.54, 2.13 * sign, -1.32),
                       (10.42, 2.06 * sign, -0.57)], [0.24, 0.28, 0.15]), k=0.14)
        ear = h.sub(yaw=sign * 39, pitch=-8, roll=-sign * 15, at=(LG.EARS[0][0], LG.EARS[0][1] * sign, LG.EARS[0][2]))
        field.add(ear.E((0, 0, 0), (1.24, 2.36, 2.17)), k=0.72)
        field.cut(ear.E((1.26, 0.0, 0.32), (0.84, 1.77, 1.52)), k=0.38)
    field.cut(h.C((14.29, 0, -3.66), (13.08, 0, -7.58), 0.25, 0.49), k=0.22)


def lip_and_whiskers(sc):
    """Turn the split lip over the teeth after the rectangular hall cut."""
    gold, relief = sc["fields"]["gold"], sc["relief"]
    field = LG.Pair(gold, relief if relief is not gold else None)
    # The arch has a central notch and two lobes turning up beside
    # the canines. The high ridges carry a bright line over the entry.
    field.add(MOUTH.T2([(11.80, 0.0, 27.94), (12.07, 2.92, 27.15), (11.79, 5.33, 27.26),
                         (10.97, 7.38, 28.63), (10.22, 9.18, 28.51)],
                        [1.32, 1.74, 1.60, 1.08, 1.76]), k=0.76)
    field.add(MOUTH.E2((10.61, 8.76, 27.5), (2.03, 2.35, 2.95)), k=0.85)
    # The recess above the upper lip joins the vertical cleft.
    field.cut(MOUTH.T([(14.89, 0, 30.37), (13.58, 0, 28.85), (12.79, 0, 26.75)],
                      [0.24, 0.29, 0.41]), k=0.19)
    for sign in (-1, 1):
        field.cut(MOUTH.T([(13.37, 0, 27.79), (13.65, sign * 2.73, 26.89),
                           (13.25, sign * 5.44, 27.04), (12.82, sign * 7.89, 28.06)],
                          [0.25, 0.34, 0.32, 0.16]), k=0.18)
    # Shallow, individually placed pits leave the light raking across
    # each pad. Find the surface on the tilted muzzle first.
    face = sc["kits"]["head"]
    for sign in (-1, 1):
        for row in range(2):
            for col in range(4 - row):
                u = 1.15 + 0.82 * col + 0.36 * row
                v = -4.58 - 0.62 * row - 0.16 * col
                p = gold.ray(face.P(17, u * sign, v), face.V(-1, 0, 0), 8)
                if p is not None:
                    d = SD.unit(face.V(1, .22 * sign * u, -.06))
                    spot = SD.Kit(SD.Frame(p, d, (0, 0, 1)))
                    field.cut(spot.E((.07, 0, 0), (.36, .34, .27)), k=.105)


# Tapered flutes echo the stepped crest cast into the gate. The
# coordinates live in a tangent plane across the sloping forehead. Both
# the relief and the oxidised edges follow the same paths.
def flutes(t):
    return ((0.0 * t, -1.66, 2.43, .119),
            (.95 + .24 * t + .052 * t * t, -1.42, 2.08, .137),
            (1.97 + .41 * t + .092 * t * t, -.64, 1.55, .096))


def brow_flutes(sc):
    """Cut shallow, tapering grooves into the high resolution casting."""
    field = sc["relief"]
    head = sc["kits"]["head"]
    down = -SD.unit(head.V(.64, 0, .768))
    for k, (_, lo, hi, width) in enumerate(flutes(0)):
        for side in ((1,) if k == 0 else (-1, 1)):
            path, radii = [], []
            for a in range(13):
                t = lo + (hi - lo) * a / 12
                u = flutes(t)[k][0] * side
                centre = head.P(7.0 - .768 * t, u, 4.0 + .64 * t)
                p = sc["fields"]["gold"].ray(centre - down * 5, down, 9)
                if p is None:
                    continue
                path.append(tuple(p - down * .036))
                radii.append(head.s * width * (.55 + .85 * math.sin(math.pi * a / 12)))
            if len(path) >= 3:
                field.cut(SD.Tube(path, radii), k=.065)


def sculpt(*args, **kwargs):
    sc = SCULPT(*args, **kwargs)
    lip_and_whiskers(sc)
    brow_flutes(sc)
    EB.HERO["mane"] = sc["mane"]
    h = sc["kits"]["head"]
    marks = sc["marks"]
    for sign, tag in ((1, "l"), (-1, "r")):
        socket = h.sub(yaw=26 * sign, pitch=8, roll=13 * sign, at=(EYE[0], EYE[1] * sign, EYE[2]))
        marks["eye_" + tag] = socket.P(0.42, 0, 0)
        marks["eye_axis_" + tag] = SD.unit(socket.V(1, 0, 0))
        marks["eye_up_" + tag] = SD.unit(socket.V(0, 0, 1))
    marks.update(
        eye_r_px=0.698 * h.s,
        mouth=MOUTH.P(13.13, 0.0, 20.25),
        roar=SD.unit(MOUTH.V(1, 0, -0.16)),
        nose=h.P(14.4, 0.0, -2.69),
        chin=MOUTH.P(12.1, 0, 0.29),
    )
    return sc


def lion(main, moving, anchors):
    G.hero(main, moving, anchors)
    # At the tips of touching locks the decimator can give two faces the
    # same three vertices. Resolve these before unwrapping and computing
    # normals so the atlas, the editable mesh and the export agree.
    mesh = next(p.data for p in main if p.name == "lion")
    bm = bmesh.new()
    bm.from_mesh(mesh)
    bmesh.ops.triangulate(bm, faces=[f for f in bm.faces if len(f.verts) > 3])
    bm.to_mesh(mesh)
    bm.free()
    mesh.validate()
    mesh.update()


def broken_fang():
    """The remaining outer shell wraps round a jagged, oblique fracture."""
    bm = bmesh.new()
    rims = []
    chips = (-.2, .4, .18, .32, -.3, -.02, .2, -.55, .34, -.07, .08, .67, -.07, .27, -.23, -.46)
    for f, u, z, r, split in ((9.75, 8.68, 28.79, 1.12, 0), (11.22, 8.68, 25.33, 1.71, 0),
                              (11.94, 8.55, 23.64, 1.56, .22), (12.07, 8.50, 22.27, 1.51, 1),
                              (12.07, 8.50, 22.43, 1.24, 1), (12.07, 8.50, 23.51, .87, .33)):
        rim = []
        for j, chip in enumerate(chips):
            theta = math.tau * j / len(chips)
            c, s = math.cos(theta), math.sin(theta)
            rim.append(bm.verts.new((AX - u + r * c, -f - r * s, z + split * (chip + .83 * c - .31 * s))))
        if rims:
            for j in range(len(rim)):
                face = bm.faces.new([rims[-1][j-1], rims[-1][j], rim[j], rim[j-1]])
                face.material_index = int(len(rims) > 3)
        rims.append(rim)
    bm.faces.new(rims[0])
    centre = bm.verts.new((AX - 8.5, -12.07, 23.69))
    for j in range(len(rims[-1])):
        bm.faces.new([rims[-1][j], rims[-1][j-1], centre]).material_index = 1
    bmesh.ops.recalc_face_normals(bm, faces=list(bm.faces))
    obj = G.new_obj("broken_canine", bm, "em_fang")
    obj.data.materials.append(BC.V3.mat("em_gold_dk"))
    return obj


def teeth(main):
    """The two long canines hang clear of the lane, above short lower teeth."""
    def fit(label, row, radii, material, sides=12, smooth=2):
        pts = [tuple(MOUTH.P(*p)) for p in row]
        main.append(EB.tooth_obj(label, pts, radii, material, sides, smooth))

    for sign in (-1, 1):
        def line(label, path, radii, mat, sides=12, side=sign):
            fit(label, [(f, u * side, z) for f, u, z in path], radii, mat, sides)

        fang = ((9.75, 8.68, 28.79), (11.22, 8.68, 25.33), (12.07, 8.50, 22.56),
                (12.17, 7.98, 19.35), (11.68, 7.36, 16.61), (11.01, 7.01, 15.69))
        radii = (1.12, 1.71, 1.51, 1.09, 0.41, 0.08)
        if DAMAGED and sign < 0:
            main.append(broken_fang())
        else:
            line("canine", fang, radii, "em_fang", 16)
        # The short inner teeth follow a shallow arc. The lateral
        # pair is heavier and a little longer beside the large canine.
        for i, (u, r, tip) in enumerate(((.89, .86, 24.44), (2.76, .97, 24.19), (4.96, 1.12, 23.89))):
            f = 11.88 - .17 * i ** 2
            line("incisor", ((f - .31, u, 26.84), (f, u, 25.65),
                             (f - .09, u - .05, tip + .46), (f - .38, u - .16, tip)),
                 (.82 * r, r, .73 * r, .18 * r), "em_fang", 10)
        line("lower_lip", ((5.21, 10.77, 21.01), (6.14, 10.01, 15.38), (8.22, 9.91, 11.02),
                          (10.53, 8.75, 7.24), (12.45, 8.27, 4.12), (13.05, 7.34, 2.8)),
             (0.73, 1.04, 1.18, 1.62, 1.32, 0.55), "em_polish")
        line("lower_canine", ((11.16, 8.53, 6.72), (11.58, 8.45, 9.06), (11.79, 8.04, 11.16), (11.46, 7.72, 12.62)),
             (1.13, 1.33, 0.86, 0.08), "em_fang")


def lining(main):
    """The burnished throat continues into the smaller dark hall."""
    inset = ((-7.11, 0), (-7.11, 19.97), (-6.22, 22.58), (-4.2, 24.39), (0, 24.96),
             (4.2, 24.39), (6.22, 22.58), (7.11, 19.97), (7.11, 0))
    outer = ((-9.17, 0), (-9.17, 20.74), (-8.26, 24.26), (-6.92, 26.59), (0, 27.30),
             (6.92, 26.59), (8.26, 24.26), (9.17, 20.74), (9.17, 0))

    def band(tag, front, back, u0, u1, mat):
        def at(i, f, u):
            x, z = (p + (q - p) * u for p, q in zip(inset[i], outer[i]))
            return (AX + x, -f, z)

        rings = [[at(i, front, u0), at(i, front, u1), at(i, back, u1), at(i, back, u0)] for i in range(len(inset))]
        bm = bmesh.new()
        G.rings_solid(bm, rings)
        main.append(G.new_obj(tag, bm, mat))

    band("throat", 9.81, 1.95, 0, 1, "em_hall")
    band("lip", 10.13, 9.56, 0.04, 0.96, "em_gold_dk")
    for f in (5.24, 8.86):
        band("vault", f + 0.21, f - 0.21, -0.084, 0.34, "em_gold_dk")


def threshold(main):
    """The lower jaw continues across the path in flush concentric bands."""
    for i, (start, width, material) in enumerate(((0.0, .39, "em_gold_dk"), (.51, .62, "em_trim"),
                                                    (1.43, .22, "em_gold_dk"))):
        rings = []
        for j in range(17):
            t = (j - 8) / 8.0
            x = AX + t * 7.24
            y = -16.04 + t * t * 3.06 + start
            rings.append([(x, y + dy, z) for dy, z in ((0, .11), (width, .11), (width, .29), (0, .29))])
        bm = bmesh.new()
        G.rings_solid(bm, rings)
        main.append(G.new_obj(f"threshold_{i}", bm, material))


def sun_door(main, glow):
    """Narrow columns of light pick out the central seam in the dark hall."""
    for sign in (-1, 1):
        cx = AX + sign * .45
        main.append(K.box("door_leaf", cx - .32, cx + .32, 9.16, 9.61, .31, 14.51, "em_gold_dk"))
        for i in range(4):
            if DAMAGED and i % 2:
                continue
            u = 1.02 + i * .79
            x = AX + sign * u
            z = 9.13 - .63 * i
            h = 2.64 - .39 * i
            main.append(K.box("ember_frame", x - .33, x + .33, 9.23, 9.63, z - h - .25, z + h + .25, "em_gold_dk"))
            slot = K.box("ember", x - .14, x + .14, 9.15, 9.46, z - h, z + h, "em_lens")
            slot.data.materials[0] = HF.glow_material("GLOW_ember", (1.0, .39, .09), .46)
            glow.append(slot)
    # Back the small recessed lamp with the gold of the vault.
    main.append(K.box("lamp_socket", AX - .84, AX + .84, -5.8, -4.74, 24.14, 24.97, "em_gold_dk"))
    main.append(K.ball("lamp_glass", (AX, -5.32, 24.12), .43, "em_lens", 8))


def gate(main, moving, anchors):
    inner, lamps = [], []
    G.gate(inner, moving, lamps)
    # Bring the lower lip up out of the flat pavement on either side.
    # The interior has a smaller bronze door behind the open mouth.
    for o in inner:
        if o.name.startswith(("gate_cornice", "gate_stud", "gate_loz", "gate_key", "gate_lamp", "work", "hall_door")):
            bpy.data.objects.remove(o, do_unlink=True)
            continue
        if o.name.startswith(("gate_floor", "gate_sill", "way_step")) or o.name == "path":
            o.data.materials[0] = BC.V3.mat(detail.PAVING)
        if o.name.startswith("gate_frame"):
            o.data.materials[0] = BC.V3.mat("em_gold_dk")
        main.append(o)
    glow = next(parts for parts, node, *_ in moving if node == "glow")
    for part in list(glow):
        if part.name.startswith(("glow_hall_panel", "glow_hall_strip")):
            glow.remove(part)
            bpy.data.objects.remove(part, do_unlink=True)
    sun_door(main, glow)
    threshold(main)
    for i, sign in enumerate((-1, 1)):
        x = AX + 6.84 * sign
        for j in range(4):
            y = -8.51 + 4.89 * j
            main.append(K.box("step_trim", x - 0.13, x + 0.13, y, y + 3.4, 0.20, 0.35, "em_polish"))
        p = (x, -9.92, 13.45)
        main.append(K.ball("work_lens", p, 0.30, "em_lens", 8))
        anchors.append((f"fx_work_{i}", p, 0.80))
    teeth(main)
    lining(main)
    anchors.append(("fx_light_0", (AX, -5.32, 23.94), 0.08 if DAMAGED else 0.55))
    anchors.append(("fx_lintel_0", (AX, -12.56, 23.48), 6.74))


def surface(tree, name, kind, ctx, cur, rough, metal, weather):
    if name == detail.PAVING:
        open_air = tree.remap(ctx["pos"].outputs["Y"], -15.0 * G.PX, -9.4 * G.PX, 1.0, 0.0)
        interior = detail.in_shadow(tree, ctx, cur, -10.8)
        return tree.mix(open_air, interior, tree.rgb((0.294, 0.256, 0.233))), rough, metal
    return G.surface_extra(tree, name, kind, ctx, cur, rough, metal, weather)


def aged_mane(maps, base, gold):
    """Cool the recesses of the mane and let raised strands catch the sun."""
    # The bare casting is the body field before the sculptor lays the
    # tresses on top. Their roots stay darker and rougher than their tips.
    ids = gold & (maps["pos"][:, :, 2] > 9.0 * G.PX)
    p = maps["pos"][ids] / G.PX
    raised = EB.HERO["body"].sample(p)
    volume = EB.HERO["mane"].sample(p)
    locks = G._step(raised, .03, .52) * (1 - G._step(volume, 2.8, 4.2))
    field = EB.HERO["relief"]
    n = maps["bev"][ids]
    depth = field.sample(p)
    hollow = G._step(1 - (field.sample(p + 1.72 * n) - depth) / 1.72, .03, .69)
    patina = locks * (.58 + .28 * hollow - .24 * G._step(raised, .88, 2.32))
    base["color"][ids] *= 1.0 - patina[:, None] * np.array([.213, .414, .504])
    base["rough"][ids] += patina * (.71 - base["rough"][ids])


def face_detail(maps, base):
    """Patinated bronze on the nose pad, worn back to gold at its edges."""
    SCULPT_DETAIL(maps, base)
    gid = G.MAT_ID.get("em_gold")
    if gid is None:
        return
    head = EB.HERO["kits"]["head"]
    pos = maps["pos"]
    gold = maps["id"] == gid
    aged_mane(maps, base, gold)
    where = gold & (pos[:, :, 1] < -7.0 * G.PX) & (pos[:, :, 2] > 28.0 * G.PX)
    p = pos[where] / G.PX - head.P(13.45, 0, -2.94)
    basis = np.array([SD.unit(head.V(*axis)) for axis in np.eye(3)])
    f, u, z = (p @ basis.T / head.s).T
    # A shield tapers down to the split between the whisker pads.
    span = 2.45 - .86 * np.maximum(.3 - z, 0.0)
    d = np.minimum.reduce([span - np.abs(u), 1.38 - z - .084 * u ** 2, z + 1.68, f + .68])
    tint = G._step(d, -.26, .18)
    color = base["color"][where]
    color *= 1.0 - tint[:, None] * np.array([.312, .421, .489])
    base["color"][where] = color
    base["rough"][where] *= 1.0 - tint * .20
    # A thin darker edge remains in each flute, even in flat daylight.
    ids = gold & (pos[:, :, 2] > 34.0 * G.PX)
    f, u, z = ((pos[ids] / G.PX - head.P(7, 0, 4)) @ basis.T / head.s).T
    t = .64 * z - .768 * f
    tone = np.zeros_like(t)
    for at, lo, hi, width in flutes(t):
        span = G._step(t, lo - .1, lo + .39) * (1 - G._step(t, hi - .37, hi + .06))
        edge = np.abs(np.abs(u) - at)
        tone = np.maximum(tone, span * (1 - G._step(edge, .49 * width, 1.96 * width)))
    tone *= 1 - G._step(np.abs(.64 * f + .768 * z), .9, 1.73)
    base["color"][ids] *= 1.0 - tone[:, None] * np.array([.36, .51, .55])
    base["rough"][ids] += tone * (.62 - base["rough"][ids])


def configure():
    LG.POSE.update(head_at=(-6.94, -1.83, 33.25), head_yaw=7.21, head_pitch=5.9, head_roll=-2.64, head_k=1.40)
    LG.EARS = ((0.72, 7.82, 3.70), (0.72, -7.82, 3.70))
    LG.HOLE.update(front=10.22, top=26.23, half=8.23, frame=8.65, clear=4.8, round=1.47)
    LG.head, LG.hollows, LG.gate_lion = head, hollows, sculpt
    G.sculpt_detail = face_detail
    detail.covered_paving()
    changes = {G.hero: lion, G.gate: gate}
    parts = [(label, changes.get(fn, fn)) for label, fn in G.PARTS]
    BC.setup(
        G.KEY,
        parts,
        ANCHOR_DOC=dict(G.ANCHOR_DOC, fx_lintel_0="half width and last covered step at the canines"),
        SURFACE_EXTRA=surface,
    )


if __name__ == "__main__":
    configure()
    RK.strip_images = detail.compact_lod
    if DAMAGED:
        EB.KEY = G.KEY
        EB.run_damaged()
    else:
        BC.main()
