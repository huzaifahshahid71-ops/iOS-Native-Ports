"""Sardaukar - the light infantry reference (infantry_v1.py, infantry_derive.py) in full dark armour: everything but
the rifle, the boots and the gloves is house colour; a closed helmet with a green visor; no pack.

    blender -b --factory-startup --python tools/models/infantry_sardaukar.py -- --out artpacks/models-infantry-sardaukar
    render_pack.py --models artpacks/models-infantry-sardaukar --out artpacks/rendered-infantry-sardaukar --types SARDAUKAR <RENDER_FLAGS>

How the original was read (DATA.R16 frames 1022-1293, 236 of 272 present; measurements only, infantry_check with
D2K_INF_UNIT=SARDAUKAR):
  * A broad figure (85 opaque px standing against 74), 78 % house colour in the DARK shades of the ramp (mean
    (29, 56, 88) as Atreides against the light infantry's (58, 86, 120)), 15 % black: the rifle (as the light
    infantry's, held the same way, with its navy fore-end), boots and gloves. No skin shows; the only other colour
    is a bright green visor of 2 px on the helmet's front.
  * Rows as the reference: hip fire with the flash in rows 7 / 9 / 11 and 17 / 19 / 21.
  * As TALL as the light infantry (14.9 px standing against 14.6, 15.8 against 15.2 firing), only wider (11.2 px
    against 9.9).
  * Ours: the armour parts thickened (limbs x 1.22, torso x 1.1 against the fitted proportions; since 2026-12-09 also
    the mesh widened about the bones, heavy pauldrons, a cuirass, hip tassets and a lower helmet: BULK_W ... HELM_Z),
    the figure enlarged 5 % like the other types (GROW; it was 14 %, which made it 14 % taller than the others in
    3D), the uniform's tone curve darkened. Check (south camera, 45 deg, 1x px): standing 15.4 px high like the light
    infantry, 11.8 px wide against 9.8, 102 opaque px against 75.
Poses: infantry_sardaukar_poses.json (started from the light infantry's and refitted).
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import infantry_derive as DV  # noqa: E402
from infantry_derive import K, L, Bx, V  # noqa: E402

DARK = 0.5        # the armour's shade against the reference's uniform (the house ramp's dark half)

# Bulk (2026-12-09, players on a co-op stream: in 3D the Sardaukar stood clearly TALLER than the other infantry, a tall
# slim figure). The original's Sardaukar is as tall as the light infantry (15 px standing) and only BROADER (11 px wide
# against 10, 85 opaque px against 74). The figure used to be enlarged 14 % as a whole (GROW 1.14, the light infantry
# 1.04) to reach that pixel count, which in 3D made it 14 % taller. Now it is enlarged like the others and the width
# comes from the armour: the mesh is widened about each bone (the rig, the poses and the animations are unchanged).
BULK_W = 1.16     # chest / pelvis width (about the bone's axis)
BULK_D = 1.07     # chest / pelvis depth (the rifle is held close in front of the chest)
ARM_T = 1.1       # arm thickness
LEG_T = 1.14      # leg thickness: armoured greaves and thigh plates
HELM_Z = 0.8      # the helmet's dome height against the first version (whose crown stood 3 px over the neck)
GROW = 1.05       # the figure enlarged as the other types (light infantry 1.04, trooper 1.07); was 1.14


def parts(P):
    P = DV.drop(P, mats=("pack", "pack_dark", "roll", "pouch"))
    out = []
    for p in P:
        fx = p.get("fx")
        b, m = p["bone"], p["mat"]
        if not fx and b == "head":
            continue                                       # a closed helmet instead
        if not fx and m == "skin":
            p = dict(p, mat="glove")                       # black gloves
        elif not fx and m == "belt":
            if b == "chest":
                continue                                   # no harness, no bedroll straps
            p = dict(p, mat="glove")
        elif not fx and b == "rifle":
            p = V.stretch([p], 1.3, 1.0, 1.25)[0]          # a heavier rifle: 2 px thick in the original
        elif not fx and m in ("HOUSE", "HOUSE_plate"):
            p = dict(p, shade=p.get("shade", V.HOUSE_SHADE[m]) * DARK)
        if not fx:
            if b in ("chest", "pelvis"):
                p = V.stretch([p], BULK_W, BULK_D, 1.0)[0]
            elif b.startswith(("upper_arm.", "forearm.")) and m != "glove":
                p = V.stretch([p], ARM_T, 1.0, ARM_T)[0]
            elif b.startswith(("thigh.", "shin.")):
                p = V.stretch([p], LEG_T, 1.0, LEG_T)[0]
        out.append(p)
    P = out
    tw, td = V.D["torso_w"] * BULK_W, V.D["torso_d"] * BULK_D
    shz = V.B["shoulder"][2] + 0.45
    for sx in (-1.0, 1.0):
        # heavy pauldrons: a second, wider plate over the reference's shoulder plate, reaching past the arm
        tm = V.K.translate([sx * (V.D["sh_w"] * BULK_W + 0.45), 0.0, shz]) @ V.K.rot_y(sx * 24.0) @ V.np.diag([ARM_T, ARM_T, 1.0, 1.0])
        P += [Bx("chest", "HOUSE_plate", (0.0, 0.0, 0.0), (2.6, 2.9, 0.9), n=3.2, tm=tm.tolist(), shade=DARK * 1.05),
              Bx("chest", "HOUSE", (0.0, 0.0, -0.5), (2.8, 3.1, 0.35), n=3.2, tm=tm.tolist(), shade=DARK * 0.6)]
    # a cuirass over the chest: a broad breast plate, and armoured tassets over the hips
    P += [L("chest", "HOUSE_plate", "z", [(1.2, 0, 0.2, 2.2 * tw, 1.35 * td, 3), (3.3, 0, 0.25, 2.75 * tw, 1.6 * td, 3),
                                          (4.4, 0, 0.2, 2.8 * tw, 1.5 * td, 3), (5.0, 0, 0.1, 2.2 * tw, 1.2 * td, 3)], segs=16, shade=DARK * 1.1)]
    for sx in (-1.0, 1.0):
        P += [Bx("pelvis", "HOUSE_plate", (sx * 2.45 * tw, 0.15, -0.55), (0.55, 2.5 * td, 1.7), n=4, shade=DARK * 0.95)]
    h = V.D["head"]
    z = HELM_Z
    P += V.stretch([
        L("head", "HOUSE_plate", "z", [(0.05, 0, 0.1, 1.25, 1.32), (0.6, 0, 0.15, 1.7, 1.8), (1.4 * z + 0.2, 0, 0.1, 1.86, 1.95),
                                       (2.1 * z + 0.1, 0, 0.0, 1.76, 1.84), (2.6 * z, 0, -0.05, 1.36, 1.44), (2.9 * z, 0, -0.05, 0.8, 0.84),
                                       (3.0 * z, 0, -0.05, 0.22, 0.24)], segs=18, shade=DARK * 1.05),
        L("head", "HOUSE", "z", [(-0.4, 0, 0.1, 1.05, 1.05), (0.2, 0, 0.1, 1.4, 1.45)], shade=DARK * 0.6),               # neck guard
        L("head", "HOUSE", "y", [(-1.5, 3.0 * z - 0.12, 0, 0.26, 0.18, 3), (1.1, 3.0 * z - 0.12, 0, 0.26, 0.18, 3)],
          segs=8, shade=DARK * 0.8),                                                                                      # a low crest
        Bx("head", "HOUSE", (0.0, 1.6, 0.75), (1.6, 0.9, 0.9), n=3, shade=DARK * 0.55),                                  # breathing mask
        Bx("head", "visor", (0.0, 1.86, 1.45), (2.2, 0.45, 0.48), n=3)], h, h, h)
    return P


DV.setup(
    "infantry_sardaukar", "SARDAUKAR", "SARDAUKAR", parts=parts,
    classes=dict(glove=1, visor=4),
    col=dict(glove=(0.028, 0.028, 0.03), visor=(0.08, 1.0, 0.12)),
    spec=dict(glove=(0.0, 0.5, "rubber"), visor=(0.0, 0.3, "dark")),
    film=dict(glove=(0.06, 0.06, 0.06)),
    glow=dict(visor=1.2),
    extra=dict(PLAIN=("skin", "eye", "visor"), GROW=GROW,
               # the reference's light and tone curve with the uniform's output shades pulled down to the ramp's dark half
               RENDER_FLAGS=V.RENDER_FLAGS.split("--house-curve")[0] +
               "--house-curve 0:0.07,0.22:0.10,0.42:0.14,0.52:0.20,0.62:0.28,0.76:0.37,0.9:0.46,1:0.58"),
)
DV.finish(__name__)
