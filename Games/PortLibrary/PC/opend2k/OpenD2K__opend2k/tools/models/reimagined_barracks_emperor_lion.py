"""Reimagined EMPEROR barracks, "the lion hall" (round 1 of the owner's 2026-12-09 direction: "the style similar to
what we have now, but with a BIG lion statue"; then: "a really great and detailed building, like the Harkonnen and
Ordos barracks we did, probably even better"). A new building on the wind trap recipe, in the family of the three
houses' barracks - a hall with the house's animal on it (the Atreides eagle, the Harkonnen ram, the Ordos serpent) -
in the Emperor's materials (reimagined_barracks_emperor.py: green-black marble with pale veins, aged gold, amber
windows that glow). That file is this one's kit: its palette, slabs, banners, braziers, flags, surface pass and
damaged run are used from here; its two crowns (the skull, the lion sejant) are the earlier rounds.

THE LION (emperor_lion_couchant.py; sculpted with distance fields from numbers alone): a colossal lion COUCHANT in
aged gold lies across the whole roof, 56 px from its rump to its toes - as long as the hall is wide. It lies
DIAGONALLY (its body heads south-west, 32 deg south of west), the rump in the north-east corner, the forepaws
stretched to the south-west corner's cornice; its head is raised and turned to its left, at the player (it looks
20 deg west of south), the mouth a little open. So the game camera (from the south) sees the whole animal: the
face in three-quarter view, the heavy mane of layered locks, both forelegs coming towards it, the long back, the
round haunch, the tail laid round the flank. Cut red stones for eyes (nodes eye_0 / eye_1), teeth and claws of
pale electrum, a house-colour band with gold edges round each foreleg, a small fire bowl between its paws
(fx_brazier_2). The mane's fine strands are DRAWN on every lock's own coordinates (colour and relief in the normal
map); the gold is dark in its grooves and rubbed bright on its crests.

THE HALL - one great block of marble, the lion's plinth, 55 px wide and 28 px high:
  * a plinth course (8 px) with a gold line, above it bays of marble slabs between PILASTERS with gold bases and
    capitals, corner piers with a house-colour panel on a gilt frame; an entablature - a gold frieze with dark
    lozenges, a flared cornice with a gold lip - broken by the gate; on the roof the lion's PLINTH: two low steps
    with gilt nosings laid diagonally as the lion lies (cut off at the roof's edge), the lower step's tread in the
    house's colour - a band round the lion;
  * the GATE on the soldiers' line: a portal 20.6 px wide and 24.4 px high with splayed corners, a studded gold band
    round it that rises into the frieze, the warm lamp in its keystone, the lit hall behind it with its lit inner
    door; the processional way at ground level between two wings of six ceremonial steps with gold nosings; a gold
    BRAZIER on a carved newel either side of the way (fx_brazier_0 / fx_brazier_1); behind each brazier, at the
    head of the steps, a gilded SENTINEL on a pedestal (our own figure: a cloaked guard, both hands on a sword
    that stands point down, a house-colour crest on its helmet);
  * LIGHT: tall slit windows with deep gold reveals in the bays, the lit gate hall, a small gold-ribbed LANTERN
    (skylight) over the gate hall on the roof's south-east corner, lamps on the roof round the lion, lamp posts on
    the steps; the house's colour: two long banners on the facade, two flags on the roof's east corners (chains of
    strips: nodes flag_K_N), the plinth's tread, the corner piers' panels, the lion's bands, the sentinels' crests;
  * human scale: the service door with its lamp at the west end of the plinth, the unit's number, stores, a
    conduit, louvred vents, a ladder up the back wall to a roof hatch, the extractor (fan_0).

Nothing here is a copy of another game's or a film's building: the idea of a lion for the Emperor's barracks came
from a player (darthskarr8975, YouTube); the design - a naturalistic lion lying diagonally on a pilastered marble
hall - and every number are ours. (Deliberately NOT here: a frontal lion's head as a facade, a mane of stepped
plates, towers behind it.)

The DAMAGED variant (--damaged; the game swaps it in below half health): the same nodes, origins and effect points -
scorched and cracked stone, slabs sprung and missing, rubble, the gate lamp broken, the front flag's pole bent and
its flag torn, the east banner burnt off half way down, the lion's left fang broken, a burn on its shoulder and its
haunch, its gold chipped to the dark core there.

Game constraints - the HARKONNEN BARRACKS' (reimagined_barracks_emperor.py's docstring; its check_plan() runs here
on this building's gate): 2 x 3 cells; what stands lies inside x -30..30, y -15..45 (no fit move); south of y = -16
only the paved way, 0.25 px thin; the soldiers' corridor and the Harkonnen test volume hold no vertex; the portal's
opening holds the Harkonnen gate's clear section.

    blender -b --factory-startup --python tools/models/reimagined_barracks_emperor_lion.py -- --out DIR [--work DIR]
        [--no-bake] [--bake-size 2048] [--lod 0.36] [--weathering 3.0] [--mottle 3.0] [--preview DIR] [--tris]
        [--damaged]
    writes DIR/models/building/EMPEROR_BARRACKS.glb, ..._lod1.glb, DIR/stats/EMPEROR_BARRACKS.json; with --damaged
    (a second run into the same DIR) EMPEROR_BARRACKS_damaged.glb and ..._damaged_lod1.glb.
    D2K_LION_VOXEL=0.4 (the sculpt's voxel, px; default 0.25): a quick build.
    review sheets: tools/models/wind_trap_check/shots_emperor_lion_barracks.sh WORK OUT

Everything is in ORIGINAL SPRITE PIXELS (1 px = 1/32 tile; x east, y north of the cells' centre, z up).
"""
import importlib
import math
import os
import random
import sys

import bmesh
import bpy
import numpy as np
from mathutils import Matrix, Vector

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
DAMAGED = "--damaged" in sys.argv
if DAMAGED:
    sys.argv.remove("--damaged")
# the Emperor hall's kit (fresh for every run: several runs share one Blender - blender_batch.py - and the kit keeps
# lists of what it handed out)
if "reimagined_barracks_emperor" in sys.modules:
    EB = importlib.reload(sys.modules["reimagined_barracks_emperor"])
else:
    import reimagined_barracks_emperor as EB  # noqa: E402
import emperor_lion_couchant as LC  # noqa: E402
import reimagined_kit as RK  # noqa: E402

BC, HS, SD = EB.BC, EB.HS, EB.SD
K, PX = BC.K, BC.PX
V2, V3 = BC.V2, BC.V3
beam, tube, obox, polar = BC.beam, BC.tube, BC.obox, BC.polar
new_obj, rings_solid, unit = BC.new_obj, BC.rings_solid, BC.unit
log = BC.log
Face, Slope, fbox, stones, pave, prism, offset_poly, rect, notched = EB.Face, EB.Slope, EB.fbox, EB.stones, EB.pave, EB.prism, EB.offset_poly, EB.rect, EB.notched

KEY = "EMPEROR_BARRACKS"
EB.DAMAGED = DAMAGED
PLAIN = EB.PLAIN

# ------------------------------------------------------------------------------------------------
# The game's numbers (the kit's: CELLS, PLAN, WALK_Y, SPAWN, PASSAGE, SECTION) and the layout

AX = EB.AX                           # the portal's middle (the soldiers' line runs 3.5 px east of it)
PLAN = EB.PLAN
ROOF = 28.0                          # the hall's roof: what the lion lies on
HALL = dict(x0=-27.3, x1=27.3, y0=-4.6, y1=43.2, lean=0.035)      # the block's foot (the bays' plane); its west, east and north walls lean
PLINTH = dict(z=8.0, out=1.5)        # the plinth course: its height, how far it stands out of the block
PIL = dict(out=1.0, z1=23.8, w=2.3)  # the pilasters: how proud of the bays, their heads' height, their width
ENT = dict(z0=23.8, band=(24.35, 25.55), z1=26.0, arch=1.15, lip=2.4)      # the entablature: frieze block, its gold band, the cornice's foot
ROOF_Z = ROOF + 0.28                 # the roof's slabs' face
# the portal's opening about AX, from its west foot over to its east foot: 20.6 px wide, 24.4 px high, its corners splayed
OPEN = [(-10.3, 0.0), (-10.3, 20.6), (-7.4, 24.4), (7.4, 24.4), (10.3, 20.6), (10.3, 0.0)]
GATE = dict(x=AX, front=HALL["y0"], hall_back=9.5, back=10.3, path_to=-30.0, trim=1.0, lintel=ENT["z1"], half=11.6)
STAIR = dict(y0=-14.8, n=6, x_in=11.9, x_out=24.8, cheek=1.4)
PODIUM = dict(z=PLINTH["z"], y0=HALL["y0"] - PLINTH["out"])       # (the steps' head: the plinth's ledge)
NOTCH = (AX - GATE["half"], AX + GATE["half"], GATE["back"])
# the facade's bays (x): pier | banner | pilaster | windows | jamb pilaster || gate || jamb pilaster | banner | pier
PIER = 3.6                                                         # the corner piers' width
S_PIL = (-17.75,)                                                  # the south facade's free pilaster (its middle)
BANNERS = ((-21.8, 4.4), (21.05, 4.6))                             # the banners: (x, width)
BAN_Z = (22.7, 10.2)
WIN_S = (-15.3, -13.5, -11.7)                                      # the south facade's tall windows (x)
WIN = dict(z0=11.4, h=9.2, w=0.8)                                  # a tall window
# the lion's PLINTH: two steps laid as the lion lies (its own coordinates: x along its body, y to its left), cut off where
# they meet the roof's edge: (how far the step stands out of the rectangle, its top over the roof's paving)
LION_PLINTH = dict(x0=-29.8, x1=31.2, y0=-14.0, y1=17.2, steps=((2.4, 1.2), (0.5, 2.4)))
LION = dict(s=1.0, heading=212.0, cx=0.0, south=-4.9, seat=0.28 + LION_PLINTH["steps"][-1][1] - 0.04, tris=int(os.environ.get("D2K_LION_TRIS", 31000)), yaw=38.0)
VOXEL = float(os.environ.get("D2K_LION_VOXEL", 0.25))
LANTERN = dict(c=(20.6, 0.2), r=3.5)                               # the skylight: in the roof's south-east corner, clear of the lion's plinth
POLE_AT = ((24.4, -4.4), (25.0, 42.4))                             # the flag poles: the roof's two east corners
SENTINEL = dict(dx=13.5, y=-6.9, ped=10.4, k=1.0)                  # the sentinels: about AX, their pedestals' top
ROOF_LAMPS = ((-9.4, -3.6), (9.6, -3.4), (-25.6, 25.0), (-6.5, 41.2))
HATCH, FAN = (-21.8, 36.6), (-13.2, 38.6)
WIND = EB.WIND

if not all(EB._inside([(AX + x, z) for (x, z) in OPEN], EB.SPAWN[0] + x * 0.999, z * 0.999 + 0.005) for (x, z) in EB.SECTION):
    raise SystemExit("the portal's opening does not hold the Harkonnen gate's clear section")
# the kit's builders and checks read these from its own namespace: this building's gate, steps and flags
EB.GATE, EB.OPEN, EB.STAIR, EB.PODIUM = GATE, OPEN, STAIR, dict(EB.PODIUM, z=PODIUM["z"], y0=PODIUM["y0"])
EB.FLAG = dict(h=5.6, strip=1.5, n=5, wave=(7.0, -11.0, -9.0, 8.0, 11.0), rise=5.0)
EB.BENT_POLE = 0
EB.LIGHTS[:] = []
EB.POLES[:] = []
EB.HERO.clear()
EB.SCORCH_HERO[:] = []

NODES = dict(
    main="everything that does not move",
    glow="the gate hall's lights (not baked: real emission)",
    eye_0="the lion's left eye: a cut red stone (the engine's eye glint twinkles on it)",
    eye_1="the lion's right eye",
    fan_0="the extractor's rotor on the roof's north-west corner (spins about its local +Y in the glb)",
    flag_0_0="..flag_0_4: the front flag (the roof's south-east corner), a chain of five strips (each hinged on its leading edge: its local +Y in the glb)",
    flag_1_0="..flag_1_4: the rear flag (the north-east corner)",
)
ANCHOR_DOC = dict(
    fx_roar_0="in the lion's mouth; its local +Y in the glb (Blender's local +Z) looks out of the mouth - the roar's way",
    fx_brazier_0="the west brazier's coals (on the newel at the steps' foot)", fx_brazier_1="the east brazier's coals",
    fx_brazier_2="the small fire bowl between the lion's forepaws",      # (not fx_fire*: the engine puts a damaged building's fires there)
    fx_light_0="the lamp in the gate's keystone (SceneLights' warm lamp; the damaged model: broken - size 0.05)",
    fx_light_1="..: the lamp posts at the steps' feet, the service door's lamp, the lantern, the lamps on the roof round the lion",
    fx_work_0="the signal lamp west of the gate (runs while the barracks trains)", fx_work_1="the signal lamp east of the gate",
    fx_vent_0="over the extractor",
)

# ------------------------------------------------------------------------------------------------
# Palette: the kit's, with this building's gold and what is fitted on the lion

COL = dict(EB.COL,
           em_gold=(0.900, 0.685, 0.300),    # the lion: aged gold (a little paler and less orange than the earlier statue's)
           em_fang=(0.990, 0.900, 0.640),    # its teeth: pale electrum
           em_gilt=(0.960, 0.740, 0.320),    # gilding that is kept bright: the sentinels, the lion's bands' edges, the bowl between its paws
           # the eyes: cut rubies - brighter than the kit's (they are small and lie deep): five tones, dark beside light
           em_eye_lo=(0.200, 0.012, 0.010), em_eye_dk=(0.420, 0.030, 0.018), em_eye_md=(0.700, 0.070, 0.030), em_eye=(0.920, 0.160, 0.060),
           em_eye_hi=(1.000, 0.640, 0.300),
           )
SPEC = dict(EB.SPEC, em_gold=(0.96, 0.40, "steel"), em_fang=(1.0, 0.22, "steel"), em_gilt=(1.0, 0.32, "steel"),
            em_eye_lo=(0.3, 0.16, "glass"), em_eye_dk=(0.3, 0.12, "glass"), em_eye_md=(0.3, 0.10, "glass"), em_eye=(0.3, 0.09, "glass"), em_eye_hi=(0.3, 0.06, "glass"))
KIND = dict(EB.KIND, em_fang="gilt", em_gilt="gilt")
#              mottle film  soft  cavity wear  chips grime streak dust  sand   (building_common.surface's layers: a gilt part takes little of them)
WEAR = dict(EB.WEAR, gilt=(0.040, 0.02, 0.04, 0.16, 0.50, 0.00, 0.02, 0.02, 0.02, 0.10))
GRIME_W = dict(EB.GRIME_W, gilt=(0.010, 0.03, 0.02, 0.0, 0.0, 0.05))
EB.DUSTING["gilt"] = (0.02, 0.10, 0.0)
EB.DUSTING["gold"] = (0.03, 0.26, 0.0)             # (sand lies in the lion's lap, between its shoulder blades, in the mane's valleys)
UV_SCALE = dict(EB.UV_SCALE, em_gold=1.5, em_fang=1.2, em_gilt=1.2, em_ember=1.3, em_coal=0.9)      # (the small bowl's embers need their texels)
EMIT = dict(em_eye=(0.220, 0.026, 0.009), em_eye_md=(0.120, 0.014, 0.005), em_eye_dk=(0.050, 0.005, 0.003), em_eye_hi=(0.520, 0.200, 0.070),
            em_ember=(1.000, 0.300, 0.040), em_lens=(0.30, 0.15, 0.04), em_window=(1.000, 0.560, 0.170))
if DAMAGED:                              # the eyes at two thirds, half the windows' light
    EMIT = {k: tuple(c * (0.66 if k.startswith("em_eye") else 0.5 if k == "em_window" else 1.0) for c in v) for k, v in EMIT.items()}
# the lion's gold (lion_gold below)
G_CLOUD = (0.560, 0.410, 0.170)      # dull, browner clouds in it (the gold is old)
G_TARNISH = (0.330, 0.225, 0.095)    # where the wind never rubs it - its hollows, what faces down: brown
G_PATINA = (0.165, 0.108, 0.050)     # deep in its grooves and between the locks: nearly black
G_WORN = (1.000, 0.880, 0.560)       # on its rubbed crowns and crests: bright
G_GROOVE = (0.360, 0.245, 0.100)     # the drawn strands' grooves
HEIGHT = {}                          # material -> the drawn relief (px): into the normal map (aux_sockets below)


# ------------------------------------------------------------------------------------------------
# Helpers


def rect_at(z, d=0.0):
    """The block's outline at the height z (its west, east and north walls lean), moved out by d: counter-clockwise
    from its south-west corner."""
    k = HALL["lean"] * z
    return [(HALL["x0"] + k - d, HALL["y0"] - d), (HALL["x1"] - k + d, HALL["y0"] - d), (HALL["x1"] - k + d, HALL["y1"] - k + d), (HALL["x0"] + k - d, HALL["y1"] - k + d)]


class Wall:
    """One of the block's four walls: P(s, v, z) - s along the wall from its foot line's middle (to the left, seen
    from outside), v out of the bays' plane, z up the (leaning) wall. x(.) / y(.) -> s for a place on the wall."""

    def __init__(self, tag):
        cx, cy = (HALL["x0"] + HALL["x1"]) / 2, (HALL["y0"] + HALL["y1"]) / 2
        self.tag = tag
        c, ang, lean = dict(s=((cx, HALL["y0"]), 270.0, 0.0), n=((cx, HALL["y1"]), 90.0, HALL["lean"]), w=((HALL["x0"], cy), 180.0, HALL["lean"]),
                            e=((HALL["x1"], cy), 0.0, HALL["lean"]))[tag]
        self.c, self.face = c, Face(c, ang, 0.0, lean)
        self.half = (HALL["x1"] - HALL["x0"]) / 2 if tag in "sn" else (HALL["y1"] - HALL["y0"]) / 2
        self.n = self.face.n

    def at(self, q):
        """s of the world x (south / north wall) or y (west / east wall)."""
        return {"s": self.c[0] - q, "n": q - self.c[0], "w": q - self.c[1], "e": self.c[1] - q}[self.tag]

    def P(self, s, v, z):
        return self.face.P(s, v, z)

    def slope(self, s0, s1, z0, z1):
        return Slope(self.P(s0, 0.0, z1), self.P(s1, 0.0, z1), self.P(s0, 0.0, z0), self.P(s1, 0.0, z0), tuple(self.n))


def pier(name, x0, x1, y0, y1, z0, z1, material, lw=0.0, le=0.0, ls=0.0, ln=0.0):
    """A corner pier: a box whose west / east / south / north faces lean in by lw / le / ls / ln px per px of height."""
    h = z1 - z0
    bm = bmesh.new()
    rings_solid(bm, [[(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0)],
                     [(x0 + lw * h, y0 + ls * h, z1), (x1 - le * h, y0 + ls * h, z1), (x1 - le * h, y1 - ln * h, z1), (x0 + lw * h, y1 - ln * h, z1)]])
    return new_obj(name, bm, material)


def window(out, name, face, u, z0, w=0.8, h=9.2, deep=0.72, bar=0.3, sill=True):
    """A slit window with a deep reveal on a wall's face: a gold frame standing `deep` px proud of the slabs, the
    amber pane (lit from inside: emission) far back in it, a gold sill."""
    v0, v1, vp = 0.24, 0.28 + deep, 0.36
    bm = bmesh.new()
    ou = [(u - w / 2 - bar, z0 - bar), (u + w / 2 + bar, z0 - bar), (u + w / 2 + bar, z0 + h + bar), (u - w / 2 - bar, z0 + h + bar)]
    inn = [(u - w / 2, z0), (u + w / 2, z0), (u + w / 2, z0 + h), (u - w / 2, z0 + h)]
    a = [bm.verts.new(face.P(p, v0, z)) for (p, z) in ou]
    b = [bm.verts.new(face.P(p, v1, z)) for (p, z) in ou]
    c = [bm.verts.new(face.P(p, v1, z)) for (p, z) in inn]
    d = [bm.verts.new(face.P(p, vp, z)) for (p, z) in inn]
    for i in range(4):
        j = (i + 1) % 4
        bm.faces.new([a[i], a[j], b[j], b[i]])           # the frame's outer flank
        bm.faces.new([b[i], b[j], c[j], c[i]])           # its face
        bm.faces.new([c[i], c[j], d[j], d[i]])           # the reveal
    o = new_obj(f"{name}_fr", bm, "em_trim")
    big = max(o.data.polygons, key=lambda f_: abs(Vector(f_.normal).dot(face.n)) * f_.area)      # (an open shell: its face looks out of the wall)
    if Vector(big.normal).dot(face.n) < 0:
        o.data.flip_normals()
    out.append(o)
    out.append(fbox(name, face, u - w / 2, u + w / 2, vp - 0.2, vp, z0, z0 + h, "em_window"))
    if sill:
        out.append(fbox(f"{name}_sill", face, u - w / 2 - bar - 0.2, u + w / 2 + bar + 0.2, v0, v1 + 0.2, z0 - bar - 0.3, z0 - bar, "em_gold_dk"))


def pilaster(out, name, wall, s, w=None, z0=None, z1=None, strip=None):
    """A pilaster on a wall at s: a marble shaft, a gold base on a dark foot, a gold capital in two steps under the
    frieze. strip = (z0, z1): a house-colour enamel strip in a gold frame down its face."""
    w = PIL["w"] if w is None else w
    z0 = PLINTH["z"] if z0 is None else z0
    z1 = PIL["z1"] if z1 is None else z1
    f, o = wall.face, PIL["out"]
    out.append(fbox(f"{name}", f, s - w / 2, s + w / 2, -0.2, o, z0, z1, "em_basalt_dk"))
    out.append(fbox(f"{name}_foot", f, s - w / 2 - 0.3, s + w / 2 + 0.3, -0.2, o + 0.32, z0, z0 + 0.7, "em_basalt_b"))
    out.append(fbox(f"{name}_base", f, s - w / 2 - 0.18, s + w / 2 + 0.18, -0.2, o + 0.2, z0 + 0.7, z0 + 1.25, "em_trim"))
    out.append(fbox(f"{name}_neck", f, s - w / 2 - 0.1, s + w / 2 + 0.1, -0.2, o + 0.12, z1 - 2.0, z1 - 1.72, "em_gold_dk"))
    out.append(fbox(f"{name}_cap0", f, s - w / 2 - 0.22, s + w / 2 + 0.22, -0.2, o + 0.26, z1 - 1.45, z1 - 0.8, "em_trim"))
    out.append(fbox(f"{name}_cap1", f, s - w / 2 - 0.5, s + w / 2 + 0.5, -0.2, o + 0.55, z1 - 0.8, z1, "em_trim"))
    if strip:
        out.append(fbox(f"{name}_enf", f, s - 0.72, s + 0.72, o, o + 0.14, strip[0] - 0.3, strip[1] + 0.3, "em_trim"))
        out.append(K.house(fbox(f"{name}_en", f, s - 0.42, s + 0.42, o + 0.1, o + 0.24, strip[0], strip[1], "HOUSE"), 0.5 if DAMAGED else 0.9))
    else:                                                  # an incised gold line down its middle
        out.append(fbox(f"{name}_line", f, s - 0.13, s + 0.13, o, o + 0.1, z0 + 2.0, z1 - 2.6, "em_gold_dk"))


def lozenge(name, face, u, v, z, r, material, thick=0.16):
    """A small lozenge (a square on its corner) lying on a face."""
    bm = bmesh.new()
    rings_solid(bm, [[face.P(u + du, vv, z + dz) for (du, dz) in ((-r, 0.0), (0.0, -r), (r, 0.0), (0.0, r))] for vv in (v, v + thick)])
    return new_obj(name, bm, material)


STEPS = []                           # the lion's plinth as built: [(a step's outline on the roof, its top's height)]


def clip_rect(poly, lim):
    """The convex polygon poly cut to the rectangle lim = (x0, x1, y0, y1) (Sutherland - Hodgman)."""
    for axis, bound, less in ((0, lim[0], False), (0, lim[1], True), (1, lim[2], False), (1, lim[3], True)):
        nxt = []
        for i in range(len(poly)):
            a, b = poly[i], poly[(i + 1) % len(poly)]
            ia = (a[axis] <= bound) if less else (a[axis] >= bound)
            ib = (b[axis] <= bound) if less else (b[axis] >= bound)
            if ia:
                nxt.append(a)
            if ia != ib:
                t = (bound - a[axis]) / (b[axis] - a[axis])
                nxt.append((a[0] + (b[0] - a[0]) * t, a[1] + (b[1] - a[1]) * t))
        poly = nxt
    return poly


def roof_z(x, y):
    """What stands at (x, y) on the roof stands on this height: the paving, or a step of the lion's plinth."""
    z = ROOF_Z
    for poly, top in STEPS:
        if EB._inside(poly, x, y):
            z = max(z, top)
    return z


def on_paving(what, c, r):
    """The round fitting at c stands on the roof's paving, clear of the lion's plinth - or the build stops."""
    if any(roof_z(c[0] + r * math.cos(a), c[1] + r * math.sin(a)) > ROOF_Z + 1e-6 for a in np.linspace(0.0, 6.28, 24)):
        raise SystemExit(f"{what} at ({c[0]:.1f}, {c[1]:.1f}) stands on the lion's plinth")


def clear_of_lion(what, pts, need):
    """How near the points come to the lion (its field's distance, px); the build stops under `need`."""
    near = 1e9
    for fld in EB.HERO.get("fields", {}).values():
        q = EB.inside_box(fld, pts)
        if q:
            near = min(near, float(min(fld.sample(q))))
    if near < need:
        raise SystemExit(f"{what} comes within {near:.1f} px of the lion (it needs {need})")
    return near


# ------------------------------------------------------------------------------------------------
# The gate: the portal in the facade, the lit hall behind it, the processional way, the braziers


def gate(main, moving, anchors):
    G = GATE
    cx, yf, yb, zl, half = G["x"], G["front"], G["hall_back"], G["lintel"], G["half"]
    inner, outer = EB.open_outlines()
    ow = inner[0][0]                                       # the opening's half width
    out = []
    # ---- the hall's casing in the block's notch (open underneath) up to the cornice's foot
    body = [(-half, 0.0), (-half, zl), (half, zl), (half, 0.0)]
    bore = offset_poly(inner, 0.15)
    bore[0], bore[-1] = (inner[0][0] + 0.15, 0.0), (inner[-1][0] - 0.15, 0.0)
    bm = bmesh.new()
    rings_solid(bm, [[(cx + dx, y, z) for (dx, z) in bore[::-1] + body[::-1]] for y in (yf, G["back"])])
    out.append(new_obj("gate_block", bm, "em_basalt_dk"))
    lin = offset_poly(inner, 0.3)
    lin[0], lin[-1] = (inner[0][0] + 0.3, 0.0), (inner[-1][0] - 0.3, 0.0)
    bm = bmesh.new()
    rings_solid(bm, [[(cx + dx, y, z) for (dx, z) in inner[::-1] + lin] for y in (yf + 0.8, yb + 0.2)])
    out.append(new_obj("gate_lining", bm, "em_hall"))
    out.append(K.box("gate_hall_back", cx - half, cx + half, yb, yb + 0.6, 0.0, inner[2][1] + 0.6, "em_hall"))
    out.append(K.box("gate_floor", cx - ow, cx + ow, yf, yb, 0.0, 0.25, "em_path"))
    # ---- the facade over the opening: a corbel stone in each splayed corner, a dark head under the cornice
    xj, zj = outer[1]
    xh, zh = outer[2]
    z_at = zj + (xj - half) / (xj - xh) * (zh - zj)
    for s in (-1, 1):
        pts = [(half, z_at), (half, zh), (xh, zh)] if s > 0 else [(-xh, zh), (-half, zh), (-half, z_at)]
        out.append(EB.face_poly(f"gate_corbel{s}", [(cx + x, z) for (x, z) in pts], yf, EB.TONES[(s * 3 + 5) % len(EB.TONES)], gap=0.3))
    out.append(K.box("gate_head", cx - half, cx + half, yf - 0.62, yf + 0.3, zh - 0.02, zl, "em_basalt_dk"))
    # ---- the gold band round the opening (it rises into the frieze), studs on it
    bm = bmesh.new()
    rings_solid(bm, [[(cx + xi, yf - 0.55, zi), (cx + xo, yf - 0.55, zo), (cx + xo, yf + 0.3, zo), (cx + xi, yf + 0.3, zi)]
                     for (xi, zi), (xo, zo) in zip(inner, outer)])
    out.append(new_obj("gate_band", bm, "em_trim"))
    mid = [((a[0] + b[0]) / 2, (a[1] + b[1]) / 2) for a, b in zip(inner, outer)]
    studs = [(mid[0][0], z) for z in (3.4, 7.6, 11.8, 16.0, 19.6)] + [(mid[-1][0], z) for z in (3.4, 7.6, 11.8, 16.0, 19.6)]
    studs += [((mid[1][0] + mid[2][0]) / 2, (mid[1][1] + mid[2][1]) / 2), ((mid[3][0] + mid[4][0]) / 2, (mid[3][1] + mid[4][1]) / 2), (-4.4, mid[2][1]), (4.4, mid[2][1])]
    for i, (dx, z) in enumerate(studs):
        out.append(BC.bolt(f"gate_stud{i}", Vector((cx + dx, yf - 0.55, z)), (0.0, -1.0, 0.0), 0.44, 0.26, "em_gold_dk"))
    # the keystone: a gold cartouche on the band's crown, the warm lamp in it
    zk = mid[2][1] + 0.1
    out.append(K.box("gate_key", cx - 1.8, cx + 1.8, yf - 0.8, yf - 0.1, zk - 1.05, zk + 1.05, "em_trim", 0.12))
    lp = (cx, yf - 0.85, zk)
    if DAMAGED:                                            # broken: a dark stub, a shard of its globe; its effect point stays, tiny
        out.append(K.cyl("gate_lamp", (lp[0], lp[1] + 0.2), 0.34, lp[2] - 0.4, lp[2] + 0.1, "em_basalt_dk", 6))
        out.append(beam("gate_lamp_shard", (lp[0] - 0.4, lp[1] - 0.1, lp[2] - 0.3), (lp[0] + 0.1, lp[1] - 0.3, lp[2] + 0.25), 0.3, 0.12, "em_lens"))
    else:
        out.append(K.ball("gate_lamp", lp, 0.55, "lamp", 8))
    anchors.append(("fx_light_0", (lp[0], lp[1] - 0.3, lp[2]), 0.05 if DAMAGED else 1.0))
    # the signal lamps on the jamb pilasters' faces, over the sentinels' heads (fx_work: they run while the barracks trains)
    yp = yf - PIL["out"]
    for i, s in enumerate((-1, 1)):
        p = (cx + s * (half + PIL["w"] / 2), yp - 0.45, 21.3)
        out.append(K.box(f"work{i}_socket", p[0] - 0.62, p[0] + 0.62, yp - 0.5, yp - 0.05, p[2] - 0.95, p[2] + 0.95, "em_gold_dk", 0.06))
        out.append(K.ball(f"work{i}_lens", (p[0], yp - 0.55, p[2]), 0.45, "em_lens", 8))
        anchors.append((f"fx_work_{i}", p, 0.8))
    # ---- the processional way: at ground level from the hall out over the walkable row (0.25 px thin: infantry get
    # no deck), a gold threshold, joints, a gold line along either edge
    out.append(K.box("gate_sill", cx - ow, cx + ow, yf - 0.6, yf + 0.5, 0.0, 0.3, "em_trim"))
    out.append(K.box("path", cx - ow, cx + ow, G["path_to"], yf - 0.6, 0.0, 0.25, "em_path"))
    for s in (-1, 1):
        xk = cx + s * (ow + 0.3)
        out.append(K.box(f"kerb{s}", xk - 0.3, xk + 0.3, G["path_to"], PLAN[2], 0.0, 0.4, "em_basalt_dk"))
        xg = cx + s * (ow - 1.6)
        out.append(K.box(f"path_gold{s}", xg - 0.13, xg + 0.13, G["path_to"] + 0.4, yf - 0.6, 0.2, 0.3, "em_trim"))
    nj = max(1, int((yb - G["path_to"]) / 3.6))
    for i in range(1, nj):
        y = yb - (yb - G["path_to"]) * i / nj
        out.append(K.box(f"path_joint{i}", cx - ow + 0.1, cx + ow - 0.1, y - 0.07, y + 0.07, 0.2, 0.3, "em_basalt_dk"))
    # ---- the way's cheek walls between the steps (their tops rise with the steps), a carved newel at each one's foot
    # with a gold brazier on it
    for i, s in enumerate((-1, 1)):
        xa, xb = sorted((cx + s * ow, cx + s * STAIR["x_in"]))
        yn = PLAN[2] + 6.0
        zn = 2.4 + 6.8 * (yn - PLAN[2]) / (yf - PLAN[2])
        sec = [(yn, 0.0), (yf, 0.0), (yf, 9.2), (yn, zn)]
        bm = bmesh.new()
        rings_solid(bm, [[(x, y, z) for (y, z) in sec] for x in (xa, xb)])
        out.append(new_obj(f"cheek{i}", bm, "em_basalt_a"))
        xm = (xa + xb) / 2
        out.append(beam(f"cheek{i}_cope", (xm, yn, zn + 0.15), (xm, yf, 9.35), xb - xa + 0.3, 0.3, "em_basalt_dk"))
        out.append(beam(f"cheek{i}_line", (xm, yn, zn + 0.38), (xm, yf, 9.58), 0.5, 0.2, "em_trim"))
        na, nb = sorted((cx + s * ow, cx + s * (ow + 6.2)))
        y0, y1 = PLAN[2] + 0.35, PLAN[2] + 6.2             # (its carved south face stands 0.26 px proud: inside the plan)
        out.append(K.box(f"newel{i}", na, nb, y0, y1, 0.0, 4.2, "em_basalt_dk", 0.08))
        out.append(K.box(f"newel{i}_foot", na - 0.0, nb + 0.0, y0, y1, 0.0, 0.7, "em_basalt_b"))
        out.append(K.box(f"newel{i}_gold", na + 0.12, nb - 0.12, y0 + 0.12, y1 - 0.12, 4.2, 4.5, "em_trim"))
        # carved: a sunk panel with a gold lozenge on its south face and on its face to the way, gold beads up its corners
        fs = Face(((na + nb) / 2, y0), 270.0)
        out.append(fbox(f"newel{i}_pan", fs, -2.1, 2.1, -0.02, 0.1, 1.2, 3.6, "em_basalt_b"))
        out.append(lozenge(f"newel{i}_loz", fs, 0.0, 0.1, 2.4, 0.95, "em_gilt"))
        for j, (xx, yy) in enumerate(((na + 0.1, y0 + 0.1), (nb - 0.1, y0 + 0.1))):
            out.append(beam(f"newel{i}_bead{j}", (xx, yy, 0.7), (xx, yy, 4.2), 0.34, 0.34, "em_gold_dk"))
        EB.brazier(out, anchors, f"brazier{i}", (cx + s * (ow + 3.1), PLAN[2] + 3.1), 4.5, f"fx_brazier_{i}")
    # ---- the hall's light (the "glow" node): a warm strip under the vault's crown, a tall lit door on the back wall,
    # a sconce on either side wall - all outside the soldiers' way
    import heavy_factory_kit as HF
    zc = inner[2][1]
    lit = [(K.box("glow_hall_strip", cx - 2.6, cx + 2.6, yb - 5.0, yb - 3.4, zc - 0.5, zc - 0.1, "em_hall"), "GLOW_bay", EB.LAMP_RGB, 2.5),
           (K.box("glow_hall_panel", cx - 4.6, cx + 4.6, yb - 0.2, yb + 0.06, 1.6, 15.0, "em_hall"), "GLOW_window", EB.WARM_RGB, 1.2)]
    for s in (-1, 1):
        lit.append((K.box(f"glow_hall_sconce{s}", cx + s * (ow - 0.18), cx + s * (ow + 0.06), yf + 6.0, yf + 8.4, 4.0, 7.6, "em_hall"), "GLOW_window", EB.WARM_RGB, 1.2))
    lit.append((HS.ballast("glow_ballast", (cx, yb + 0.9, 4.0), (0.0, 1.0, 0.0), 8, 0.5, "em_hall"), "GLOW_window", EB.WARM_RGB, 1.2))
    for i, (x0_, x1_, z0_, z1_) in enumerate(((-5.0, -4.4, 1.2, 15.6), (4.4, 5.0, 1.2, 15.6), (-5.0, 5.0, 15.0, 15.6), (-1.75, -1.35, 1.6, 15.0), (1.35, 1.75, 1.6, 15.0),
                                              (-4.4, 4.4, 10.3, 10.7))):
        out.append(K.box(f"hall_door{i}", cx + x0_, cx + x1_, yb - 0.38, yb - 0.19, z0_, z1_, "em_gold_dk"))
    glow = []
    for o, mat, rgb, k_ in lit:
        o.data.materials.clear()
        o.data.materials.append(HF.glow_material(mat, rgb, k_))
        glow.append(o)
    moving.append((glow, "glow", (0.0, 0.0, 0.0), None))
    main.extend(out)


# ------------------------------------------------------------------------------------------------
# The sentinels, the lantern


def sentinel(out, name, x, y, z0, k=1.0):
    """A gilded guard, about 9.6 k px tall, looking south (our own figure): a long robe under a belt, a broad chest,
    round shoulder pieces, a tall helmet with a dark eye slit and a house-colour crest, a cloak down its back, both
    hands on the pommel of a sword that stands point down before it."""
    def B(n, x0, x1, y0, y1, a, b, m, top=1.0):
        return K.box(f"{name}_{n}", x + x0 * k, x + x1 * k, y + y0 * k, y + y1 * k, z0 + a * k, z0 + b * k, m, 0.0, top)
    out.append(B("foot", -1.3, 1.3, -1.0, 1.0, 0.0, 0.35, "em_gold_dk"))
    out.append(B("robe", -1.05, 1.05, -0.72, 0.72, 0.35, 4.3, "em_gilt", 0.84))
    out.append(B("belt", -0.95, 0.95, -0.7, 0.7, 4.2, 4.62, "em_gold_dk"))
    bm = bmesh.new()                                       # the chest: widening to the shoulders
    rings_solid(bm, [[(x + sx * 0.86 * k, y + sy * 0.6 * k, z0 + 4.62 * k) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))],
                     [(x + sx * 1.22 * k, y + sy * 0.68 * k, z0 + 6.5 * k) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))],
                     [(x + sx * 0.7 * k, y + sy * 0.5 * k, z0 + 6.9 * k) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]])
    out.append(new_obj(f"{name}_chest", bm, "em_gilt"))
    out.append(B("cloak", -1.3, 1.3, 0.55, 0.95, 0.35, 6.6, "em_gold_dk", 0.88))
    for i, sx in enumerate((-1, 1)):
        out.append(K.ball(f"{name}_shoulder{i}", (x + sx * 1.32 * k, y, z0 + 6.45 * k), 0.6 * k, "em_gold_dk", 6))
        out.append(beam(f"{name}_arm{i}", (x + sx * 1.3 * k, y - 0.1 * k, z0 + 6.2 * k), (x + sx * 1.0 * k, y - 0.72 * k, z0 + 5.0 * k), 0.5 * k, 0.5 * k, "em_gilt"))
        out.append(beam(f"{name}_fore{i}", (x + sx * 1.0 * k, y - 0.72 * k, z0 + 5.0 * k), (x + sx * 0.2 * k, y - 1.0 * k, z0 + 5.15 * k), 0.46 * k, 0.46 * k, "em_gilt"))
    out.append(K.ball(f"{name}_hands", (x, y - 1.02 * k, z0 + 5.15 * k), 0.42 * k, "em_gold_dk", 6))
    out.append(beam(f"{name}_blade", (x, y - 1.04 * k, z0 + 4.7 * k), (x, y - 1.04 * k, z0 + 0.5 * k), 0.52 * k, 0.16 * k, "em_fang"))
    out.append(beam(f"{name}_guard", (x - 0.85 * k, y - 1.04 * k, z0 + 4.72 * k), (x + 0.85 * k, y - 1.04 * k, z0 + 4.72 * k), 0.26 * k, 0.26 * k, "em_gold_dk"))
    out.append(K.lathe(f"{name}_helm", (x, y), [(0.48 * k, z0 + 6.8 * k), (0.74 * k, z0 + 7.05 * k), (0.8 * k, z0 + 7.9 * k), (0.62 * k, z0 + 8.5 * k), (0.06 * k, z0 + 8.9 * k)], "em_gilt", 10))
    out.append(B("slit", -0.52, 0.52, -0.86, -0.6, 7.5, 7.76, "em_core"))
    out.append(K.house(B("crest", -0.15, 0.15, -0.6, 0.85, 8.35, 9.6, "HOUSE"), 0.5 if DAMAGED else 0.92))


def sentinels(main, moving, anchors):
    """The two sentinels at the heads of the steps, either side of the gate: each on a marble pedestal with a gold
    cap and a house-colour lozenge."""
    S = SENTINEL
    out = []
    for i, s in enumerate((-1, 1)):
        x, y, zp = AX + s * S["dx"], S["y"], S["ped"]
        out.append(K.box(f"sent{i}_ped", x - 1.7, x + 1.7, y - 1.45, y + 1.75, 5.0, zp - 0.4, "em_basalt_dk", 0.06))
        out.append(K.box(f"sent{i}_cap", x - 1.9, x + 1.9, y - 1.65, y + 1.75, zp - 0.4, zp, "em_trim"))
        f = Face((x, y - 1.45), 270.0)
        out.append(lozenge(f"sent{i}_loz", f, 0.0, 0.0, 8.6, 0.75, "em_gilt"))
        sentinel(out, f"sent{i}", x, y, zp, S["k"])
    main.extend(out)


def lantern(out, anchors):
    """The skylight over the gate hall: an eight-sided lantern of amber glass (lit from inside) between gold
    mullions on a marble kerb, a gold cornice, a low marble dome with eight gold ribs and a gold finial."""
    c, r = LANTERN["c"], LANTERN["r"]
    on_paving("the lantern", c, r + 0.6)
    z0 = ROOF_Z
    a0 = math.radians(22.5)
    def P(rr, i, z):
        a = a0 + math.pi / 4 * i
        return (c[0] + rr * math.cos(a), c[1] + rr * math.sin(a), z)
    def ring(rr, z):
        return [P(rr, i, z) for i in range(8)]
    bm = bmesh.new()
    rings_solid(bm, [ring(r + 0.55, z0 - 0.2), ring(r + 0.55, z0 + 0.75)])
    out.append(new_obj("lant_kerb", bm, "em_basalt_dk"))
    bm = bmesh.new()
    rings_solid(bm, [ring(r - 0.18, z0 + 0.75), ring(r - 0.18, z0 + 3.3)])
    out.append(new_obj("lant_glass", bm, "em_window"))
    for i in range(8):
        out.append(beam(f"lant_mull{i}", P(r, i, z0 + 0.75), P(r, i, z0 + 3.3), 0.46, 0.46, "em_trim"))
        out.append(beam(f"lant_bar{i}", P(r - 0.1, i, z0 + 2.05), P(r - 0.1, i + 1, z0 + 2.05), 0.2, 0.2, "em_gold_dk"))
    bm = bmesh.new()
    rings_solid(bm, [ring(r + 0.5, z0 + 3.3), ring(r + 0.5, z0 + 3.8)])
    out.append(new_obj("lant_cornice", bm, "em_trim"))
    prof = [(r + 0.15, z0 + 3.8), (r * 0.86, z0 + 4.9), (r * 0.56, z0 + 5.75), (r * 0.2, z0 + 6.2)]
    bm = bmesh.new()
    rings_solid(bm, [ring(rr, z) for (rr, z) in prof])
    out.append(new_obj("lant_dome", bm, "em_basalt_b"))
    for i in range(8):
        for j, ((ra, za), (rb, zb)) in enumerate(zip(prof[:-1], prof[1:])):
            out.append(beam(f"lant_rib{i}_{j}", P(ra + 0.1, i, za + 0.08), P(rb + 0.1, i, zb + 0.08), 0.36, 0.3, "em_trim"))
    out.append(K.cyl("lant_collar", c, r * 0.26, z0 + 6.15, z0 + 6.6, "em_gold_dk", 8))
    out.append(K.ball("lant_ball", (c[0], c[1], z0 + 7.05), 0.6, "em_trim", 8))
    out.append(K.cyl("lant_spike", c, 0.2, z0 + 7.5, z0 + 8.9, "em_trim", 6, 0.03))
    anchors.append((EB.next_light(), (c[0], c[1] - r - 0.2, z0 + 2.0), 0.8))
    near = clear_of_lion("the lantern", [(c[0] + (r + 0.6) * math.cos(a), c[1] + (r + 0.6) * math.sin(a), z0 + dz) for a in np.linspace(0, 6.28, 16) for dz in (0.4, 2.0, 4.0)], 0.6)
    log(f"lantern at ({c[0]:.1f}, {c[1]:.1f}): {min(near, 99.0):.1f} px clear of the lion")


# ------------------------------------------------------------------------------------------------
# The hall


def hall(main, moving, anchors):
    out = []
    n0, n1, nt = NOTCH
    x0, x1, y0, y1, lean = HALL["x0"], HALL["x1"], HALL["y0"], HALL["y1"], HALL["lean"]
    zp, po = PLINTH["z"], PLINTH["out"]
    walls = {t: Wall(t) for t in "snwe"}
    WS, WN, WW, WE = walls["s"], walls["n"], walls["w"], walls["e"]
    # ---- the block's core (its slabs are put on bay by bay), the plinth course round it (its south face: only its
    # west end shows, the rest stands behind the steps)
    EB.tier(out, "hall", notched(x0, x1, y0, y1, n0, n1, nt), 0.0, ROOF, lean, hidden=tuple(range(8)), plumb=(0, 1, 2, 3, 4), coping=False)
    px0, px1, py0, py1 = x0 - po, x1 + po, y0 - po, y1 + po
    wing = AX - STAIR["x_out"] - STAIR["cheek"]            # the west wing's outer face
    def behind_steps(a0, a1, t0, t1):
        return px0 + a0 * (n0 - px0) > wing - 0.4
    EB.tier(out, "plinth", notched(px0, px1, py0, py1, n0, n1, nt), 0.0, zp, 0.0, course=4.0, block=8.6, hidden=(1, 2, 3, 4), plumb=tuple(range(8)), cheap=(6,),
            tone=1, holes={0: behind_steps})
    for i, (xa, xb, ya, yb) in enumerate(((px0, x0 + 0.2, py0, py1), (x1 - 0.2, px1, py0, py1), (x0, x1, y1 - 0.2, py1), (x0, n0, py0, y0 + 0.2), (n1, x1, py0, y0 + 0.2))):
        out.append(K.box(f"plinth_ledge{i}", xa, xb, ya, yb, zp - 0.3, zp + 0.02, "em_basalt_dk"))        # (its top: a dark ledge)
    # ---- the corner piers, the pilasters between them
    P_ = PIL["out"]
    z1 = PIL["z1"]
    kz = lean * zp                                         # (how far the leaning walls stand in at the plinth's top)
    wx0, wx1, wy1 = x0 + kz - P_, x1 - kz + P_, y1 - kz + P_      # the pilasters' plane on the west, east and north walls there
    for i, (sx, sy) in enumerate(((-1, -1), (1, -1), (1, 1), (-1, 1))):
        xa, xb = (wx0, wx0 + PIER) if sx < 0 else (wx1 - PIER, wx1)
        ya, yb = (y0 - P_, y0 - P_ + PIER + 0.4) if sy < 0 else (wy1 - PIER - 0.4, wy1)
        kw = dict(lw=lean if sx < 0 else 0.0, le=lean if sx > 0 else 0.0, ln=lean if sy > 0 else 0.0)
        out.append(pier(f"pier{i}", xa, xb, ya, yb, zp, z1, "em_basalt_dk", **kw))
        out.append(pier(f"pier{i}_foot", xa - 0.3 * (sx < 0), xb + 0.3 * (sx > 0), ya - 0.3 * (sy < 0), yb + 0.3 * (sy > 0), zp, zp + 0.7, "em_basalt_b", **kw))
        out.append(pier(f"pier{i}_base", xa - 0.18 * (sx < 0), xb + 0.18 * (sx > 0), ya - 0.18 * (sy < 0), yb + 0.18 * (sy > 0), zp + 0.7, zp + 1.25, "em_trim", **kw))
        k = lean * (z1 - 1.45 - zp)
        qa, qb = xa + (k if sx < 0 else 0.0), xb - (k if sx > 0 else 0.0)
        ra, rb = ya, yb - (k if sy > 0 else 0.0)
        out.append(K.box(f"pier{i}_cap0", qa - 0.22, qb + 0.22, ra - 0.22, rb + 0.22, z1 - 1.45, z1 - 0.8, "em_trim"))
        out.append(K.box(f"pier{i}_cap1", qa - 0.5, qb + 0.5, ra - 0.5, rb + 0.5, z1 - 0.8, z1, "em_trim"))
        if sy < 0:                                         # the south piers: an inlaid house-colour panel in a gold frame, a gold lozenge on it
            f = Face(((xa + xb) / 2, ya), 270.0)       # (the enamel stands proud of its gilt frame: let INTO a frame it is all corner - grime, no colour)
            out.append(fbox(f"pier{i}_panel_fr", f, -1.32, 1.32, 0.0, 0.2, 12.3, 21.5, "em_gilt"))
            out.append(K.house(fbox(f"pier{i}_panel", f, -1.0, 1.0, 0.15, 0.5, 12.62, 21.18, "HOUSE"), 0.5 if DAMAGED else 0.9))
            out.append(lozenge(f"pier{i}_loz", f, 0.0, 0.5, 16.9, 0.66, "em_gilt", 0.14))
    for i, x in enumerate(S_PIL):
        pilaster(out, f"pil_s{i}", WS, WS.at(x))
    for i, s in enumerate((-1, 1)):                         # the gate's jamb pilasters
        pilaster(out, f"pil_j{i}", WS, WS.at(AX + s * (GATE["half"] + PIL["w"] / 2)))
    side_y = (6.0, 14.8, 23.5, 32.3)
    for tag, W in (("w", WW), ("e", WE)):
        for i, y in enumerate(side_y):
            pilaster(out, f"pil_{tag}{i}", W, W.at(y))
    north_x = (-16.2, -5.4, 5.4, 16.2)
    for i, x in enumerate(north_x):
        pilaster(out, f"pil_n{i}", WN, WN.at(x))
    # ---- the bays: slabs of marble, the tall windows in their deep gold reveals
    def bay(name, W, qa, qb, tone, course=4.0, block=3.4, wins=(), cheap=False):
        sa, sb = sorted((W.at(qa), W.at(qb)))
        stones(out, name, W.slope(sa, sb, zp, ENT["z0"]), course, block * (2.2 if cheap else 1.0), tone)
        for k, q in enumerate(wins):
            window(out, f"win_{name}_{k}", W.face, W.at(q), WIN["z0"], WIN["w"], WIN["h"])
    hw = PIL["w"] / 2
    bay("bay_sa", WS, wx0 + PIER, S_PIL[0] - hw, 2)                                         # (behind the west banner)
    bay("bay_sb", WS, S_PIL[0] + hw, n0 - PIL["w"], 5, wins=WIN_S)
    bay("bay_sc", WS, n1 + PIL["w"], wx1 - PIER, 8)                                         # (behind the east banner)
    ys = [y0 - P_ + PIER + 0.4] + [v for y in side_y for v in (y - hw, y + hw)] + [wy1 - PIER - 0.4]
    for tag, W in (("w", WW), ("e", WE)):
        for i in range(0, len(ys), 2):
            m = (ys[i] + ys[i + 1]) / 2
            ladder_bay = tag == "w" and i == len(ys) - 2                                    # (the ladder stands before the west wall's last bay)
            bay(f"bay_{tag}{i // 2}", W, ys[i], ys[i + 1], 11 + i + (4 if tag == "e" else 0), wins=() if ladder_bay else (m - 1.5, m + 1.5))
    xs = [wx0 + PIER] + [v for x in north_x for v in (x - hw, x + hw)] + [wx1 - PIER]
    for i in range(0, len(xs), 2):
        m = (xs[i] + xs[i + 1]) / 2
        bay(f"bay_n{i // 2}", WN, xs[i], xs[i + 1], 21 + i, cheap=True, wins=(m - 1.6, m + 1.6))
    # ---- the entablature: the frieze block (broken by the gate), its gold band with dark lozenges, the flared
    # cornice with its gold lip - the roof's rim
    ez0, ez1, ea = ENT["z0"], ENT["z1"], ENT["arch"]
    zb0, zb1 = ENT["band"]
    r = rect_at((ez0 + ez1) / 2)
    out.append(prism("ent_block", [(r[0][0] - ea, y0 + 0.25), (r[1][0] + ea, y0 + 0.25), (r[2][0] + ea, r[2][1] + ea), (r[3][0] - ea, r[3][1] + ea)], ez0, ez1, "em_basalt_dk"))
    for i, (xa, xb) in enumerate(((r[0][0] - ea, n0), (n1, r[1][0] + ea))):
        out.append(K.box(f"ent_s{i}", xa, xb, y0 - ea, y0 + 0.3, ez0, ez1, "em_basalt_dk"))
        out.append(K.box(f"ent_band_s{i}", xa - (0.2 if i == 0 else -0.25), xb + (0.2 if i else -0.25), y0 - ea - 0.2, y0 - ea + 0.1, zb0, zb1, "em_trim"))
        f = Face((0.0, y0 - ea - 0.2), 270.0)
        n = max(1, int((xb - xa - 1.6) / 2.5))
        for k in range(n + 1):
            x = xa + 0.9 + (xb - xa - 1.8) * k / n
            out.append(lozenge(f"ent_loz_s{i}_{k}", f, -x, 0.0, (zb0 + zb1) / 2, 0.42, "em_basalt_dk"))
    for tag, (a, b) in (("e", (r[1], r[2])), ("n", (r[2], r[3])), ("w", (r[3], r[0]))):
        e = EB.norm2(EB.sub(b, a))
        o = (e[1] * (ea + 0.05), -e[0] * (ea + 0.05))
        pa, pb = (a[0] + o[0] - e[0] * ea, a[1] + o[1] - e[1] * ea), (b[0] + o[0] + e[0] * ea, b[1] + o[1] + e[1] * ea)
        out.append(beam(f"ent_band_{tag}", (pa[0], pa[1], (zb0 + zb1) / 2), (pb[0], pb[1], (zb0 + zb1) / 2), 0.3, zb1 - zb0, "em_trim"))
        if tag != "n":
            ln = math.hypot(pb[0] - pa[0], pb[1] - pa[1])
            n = int(ln / 2.5)
            fo = Face(((pa[0] + pb[0]) / 2 + o[0] / (ea + 0.05) * 0.15, (pa[1] + pb[1]) / 2 + o[1] / (ea + 0.05) * 0.15), 0.0 if tag == "e" else 180.0)
            for k in range(n + 1):
                out.append(lozenge(f"ent_loz_{tag}{k}", fo, -ln / 2 + 1.0 + (ln - 2.0) * k / n, 0.0, (zb0 + zb1) / 2, 0.42, "em_basalt_dk"))
    bm = bmesh.new()
    rings_solid(bm, [[(x, y, z) for (x, y) in rect_at(z, d)] for z, d in ((ez1, 1.2), (ez1 + 0.45, 1.5), (ez1 + 1.2, 2.2), (ROOF - 0.5, ENT["lip"]), (ROOF, ENT["lip"]))])
    out.append(new_obj("cornice", bm, "em_basalt_dk"))
    out.append(prism("cornice_lip", rect_at(ROOF, ENT["lip"] + 0.14), ROOF - 0.44, ROOF - 0.16, "em_trim"))
    out.append(prism("cornice_bead", rect_at(ez1, 1.32), ez1 - 0.02, ez1 + 0.24, "em_gold_dk"))
    # ---- the roof: paving, its border in the house's colour between two gold lines
    rr = rect_at(ROOF, ENT["lip"] - 0.35)
    rx0, rx1, ry0, ry1 = rr[0][0], rr[1][0], rr[0][1], rr[2][1]
    pave(out, "roof", rx0, rx1, ry0, ry1, ROOF, 7.6, 5.8, 31)
    bi, gl = 1.7, 0.3                                      # a gold line inlaid along the roof's edge: how far in, its width
    zr = ROOF_Z
    X0, X1, Y0, Y1 = rx0 + bi, rx1 - bi, ry0 + bi, ry1 - bi
    for i, (xa, xb, ya, yb) in enumerate(((X0, X1, Y0, Y0 + gl), (X0, X1, Y1 - gl, Y1), (X0, X0 + gl, Y0 + gl, Y1 - gl), (X1 - gl, X1, Y0 + gl, Y1 - gl))):
        out.append(K.box(f"roof_line{i}", xa, xb, ya, yb, zr - 0.02, zr + 0.12, "em_trim"))
    # ---- the banners down the facade, the unit's number on the west pier
    for i, (x, w) in enumerate(BANNERS):
        EB.banner(out, f"banner{i}", x, y0 - 0.28, BAN_Z[0], BAN_Z[1], w, torn=DAMAGED and i == 1)
    EB.number(out, Face((0.0, y0 - P_), 270.0), -(wx0 + 0.55), 9.65, w=1.0, h=1.8)
    # ---- the steps (the kit's: two wings, gold nosings, cheek walls, a lamp post at each one's foot)
    EB.steps(out, anchors)
    # ---- human scale. The service door in the plinth's west end with its lamp, stores before it, a conduit from its
    # gland box round to the steps' wall; a louvred vent under the facade's windows and one in either flank
    xd = (px0 + wing) / 2 - 0.1
    anchors.append((EB.next_light(), BC.door(out, "sdoor", (xd, py0 - 0.3), 270.0, 0.0, 2.5, 4.9), 0.6))
    out.append(K.box("gland", xd + 1.95, xd + 2.6, py0 - 0.85, py0 + 0.2, 0.9, 2.3, "door_fr"))
    EB.conduit(out, "conduit", [(xd + 2.28, py0 - 0.75, 1.6), (xd + 2.28, py0 - 1.2, 0.42), (wing - 0.5, py0 - 1.2, 0.42), (wing - 0.5, py0 - 4.2, 0.42), (wing - 0.5, py0 - 4.2, 2.3),
                                (wing + 0.1, py0 - 4.2, 2.3)])
    EB.stores(out, "stores", (px0 + 0.5, -11.3), 0.0, -90.0, 2, True)
    EB.vent(out, "vent_s", Face((0.0, y0 - 0.28), 270.0), 13.5, 8.75, 2.3, 1.5)
    for tag, W in (("w", WW), ("e", WE)):
        fpl = Face((px0 if tag == "w" else px1, (y0 + y1) / 2), 180.0 if tag == "w" else 0.0)
        for k, y in enumerate((3.4, 31.4)):
            EB.vent(out, f"vent_{tag}{k}", fpl, W.at(y), 3.0, 1.7, 2.4)
    # a ladder up the west wall's last bay and over the cornice to the roof (it stands off the wall: on the plinth's
    # edge, against the cornice), the hatch by its head, the extractor beside it
    ly = (ys[-2] + ys[-1]) / 2
    f = WW.face
    pa, pb = [], []
    for du, lst in ((-0.75, pa), (0.75, pb)):
        u = WW.at(ly) + du
        lst.append(f.P(u, po + 0.72, 0.0))
        lst.append(f.P(u, ENT["lip"] + 0.34, ROOF + 0.4))
        lst.append(f.P(u, 1.2, ROOF + 2.1))
        lst.append(f.P(u, -0.5, ROOF + 0.3))
    BC.ladder(out, "ladder", pa, pb)
    for k, z in enumerate((9.0, 17.0, 24.6)):               # its stays
        for du in (-0.75, 0.75):
            u = WW.at(ly) + du
            v = po + 0.72 + (ENT["lip"] + 0.34 - po - 0.72) * z / (ROOF + 0.4)
            out.append(beam(f"ladder_stay{k}{du > 0}", f.P(u, v, z), f.P(u, 0.2 if z < ENT["z0"] else ENT["arch"], z), 0.2, 0.2, "rail"))
    on_paving("the roof hatch", HATCH, 2.0)
    on_paving("the extractor", FAN, 3.0)
    EB.hatch(out, "hatch", HATCH, ROOF_Z)
    EB.fan(out, moving, anchors, FAN, ROOF_Z, 1.9)
    # ---- the roof's fittings: the lantern over the gate hall, low lamps round the lion (their light is on it at
    # night), the flag poles' places
    lantern(out, anchors)
    for i, (x, y) in enumerate(ROOF_LAMPS):
        zl = max(roof_z(x + dx, y + dy) for dx in (-0.85, 0.0, 0.85) for dy in (-0.85, 0.0, 0.85))      # (on the paving, or on a step of the plinth)
        clear_of_lion(f"roof lamp {i}", [(x + dx, y + dy, zl + dz) for dx in (-0.8, 0.0, 0.8) for dy in (-0.8, 0.0, 0.8) for dz in (0.3, 1.2)], 0.3)
        out.append(K.cyl(f"rlamp{i}_base", (x, y), 0.85, zr - 0.1, zl + 0.45, "em_bronze", 8, 0.7))
        out.extend(K.lamp(f"rlamp{i}", (x, y, zl + 0.95), 0.5))
        out.append(K.cyl(f"rlamp{i}_hood", (x, y), 0.62, zl + 1.55, zl + 1.75, "em_trim", 8, 0.3))
        anchors.append((EB.next_light(), (x, y, zl + 1.15), 0.9))
    for (x, y) in POLE_AT:
        EB.POLES.append((x, y, max(roof_z(x + dx, y + dy) for dx in (-0.8, 0.8) for dy in (-0.8, 0.8))))
    near = min(clear_of_lion("the roof hatch", [(HATCH[0] + dx, HATCH[1] + dy, zr + 0.6) for dx in (-1.8, 0, 1.8) for dy in (-1.8, 0, 1.8)], 0.4),
               clear_of_lion("the extractor", [(FAN[0] + dx, FAN[1] + dy, zr + 0.8) for dx in (-2.8, 0, 2.8) for dy in (-2.8, 0, 2.8)], 0.4))
    log(f"roof fittings: the hatch and the extractor keep {min(near, 99.0):.1f} px clear of the lion")
    # ---- sand blown against the walls and into the roof's corners
    # (the plinth stands 1.2 px inside the plan on the west and the east, 0.3 px on the north: the banks are flat there)
    for i, (x, y, z, rr_, h, sq, a) in enumerate(((px0 - 0.05, 8.0, 0.0, 3.2, 1.1, 0.32, 90.0), (px0 - 0.05, 29.0, 0.0, 3.4, 1.2, 0.30, 90.0), (px1 + 0.05, 20.0, 0.0, 3.2, 1.1, 0.32, 90.0),
                                                   (px0 + 2.4, py0 - 0.1, 0.0, 2.0, 0.8, 0.5, 0.0), (wing - 0.1, -10.5, 0.0, 2.2, 0.9, 0.4, 90.0),
                                                   (rx1 - 2.6, ry1 - 2.2, zr, 2.4, 0.55, 0.5, 45.0), (rx0 + 3.0, ry1 - 2.6, zr, 2.6, 0.6, 0.5, 135.0))):
        EB.drift(out, f"drift{i}", (x, y, z), rr_, h, sq, a)
    main.extend(out)


# ------------------------------------------------------------------------------------------------
# The lion


def lion_eye(out, moving, name, F, c, axis, side, r):
    """A cut red stone in the lion's eye socket (a node of its own: the engine's glint), an almond 2.9 r long, its
    table looking along `axis`; a thin gold lid round it stays on the head."""
    c, axis, side = Vector(c), Vector(axis).normalized(), Vector(side).normalized()
    w = F.ray(tuple(c + axis * 2.2), tuple(-axis), 6.0)
    c = (Vector(w) if w is not None else c) + axis * 0.22
    ru, rv = 1.62 * r, 0.98 * r
    out.append(HS.revolve(f"{name}_lid", c, axis, [(ru + 0.02, -0.2), (ru + 0.15, -0.2), (ru + 0.15, 0.12), (ru + 0.02, 0.08)], "em_gilt", 12, squash=rv / ru, hint=tuple(side)))
    gem = HS.cut_gem(name, (0.0, 0.0, 0.0), axis, ru, rv, 0.7 * r, EB.EYE, hint=tuple(side), tiers=((0.82, 0.55), (0.5, 1.0)), girdle=0.1)
    gem.append(HS.ballast(f"{name}_ballast", -axis * 0.1, axis, 9, min(0.3, r * 0.4), "em_hall"))
    moving.append((gem, name, tuple(c), None))
    return c


def mane_coords(o, locks):
    """The drawn strands' coordinates on the lion's mesh - the attribute "mane_p" = (u, v, w) at every vertex: u =
    how far across its lock it lies, in strand radii, v = how far along it (0 the root, 1 the point), w = 1 on a
    lock's crown, falling to 0 at its edges and on the body (the strands are drawn on the crowns only: in the
    valleys between two locks the coordinates of both meet)."""
    me = o.data
    n = len(me.vertices)
    co = np.empty(n * 3, np.float64)
    me.vertices.foreach_get("co", co)
    co = co.reshape(n, 3)
    best = np.full(n, 1e9)
    U, Vv, E = np.zeros(n), np.zeros(n), np.zeros(n)
    fs = [q[0] for q in LC.LOCK]
    for L in locks:
        P, S, half, r = L["pts"], L["side"], L["half"], L["r"]
        lo, hi = P.min(0) - 3.4 * r, P.max(0) + 3.4 * r
        idx = np.nonzero(np.all((co >= lo) & (co <= hi), axis=1))[0]
        if not len(idx):
            continue
        q = co[idx]
        for i in range(len(P) - 1):
            a, ab = P[i], P[i + 1] - P[i]
            t = np.clip(((q - a) @ ab) / max(float(ab @ ab), 1e-9), 0.0, 1.0)
            d = q - (a + t[:, None] * ab)
            side = S[i] * (1.0 - t)[:, None] + S[i + 1] * t[:, None]
            off = (d * side).sum(1)
            hw = half[i] * (1.0 - t) + half[i + 1] * t
            score = np.linalg.norm(d, axis=1) / np.maximum(hw + 0.7 * r, 1e-3)
            better = score < best[idx]
            sel = idx[better]
            best[sel] = score[better]
            U[sel] = off[better] / r
            Vv[sel] = fs[i] * (1.0 - t[better]) + fs[i + 1] * t[better]
            E[sel] = np.abs(off[better]) / np.maximum(hw[better], 1e-3)
    W = np.clip((1.15 - best) / 0.3, 0.0, 1.0) * np.clip((1.0 - E) / 0.4, 0.0, 1.0)
    at = me.attributes.new("mane_p", "FLOAT_VECTOR", "POINT")
    at.data.foreach_set("vector", np.stack((U, Vv, W), 1).ravel())
    return float((W > 0.5).mean())


def hero(main, moving, anchors):
    L = LION
    out = []
    a = math.radians(L["heading"])
    fr = SD.Frame((0.0, 18.0, ROOF + L["seat"]), (math.cos(a), math.sin(a), 0.0), (0.0, 0.0, 1.0))
    sc = LC.couchant(fr, s=L["s"], voxel=VOXEL, head_yaw=L["yaw"], chipped=DAMAGED)
    F = sc["fields"]["gold"]
    b = F.volume_bounds()
    LC.shift(sc, (L["cx"] - (b[0][0] + b[0][1]) / 2, L["south"] - b[1][0], 0.0))
    mk = sc["marks"]
    EB.HERO.update(fields=sc["fields"], marks=mk, roar=tuple(mk["roar"]), kits=sc["kits"])
    B, H = sc["kits"]["body"], sc["kits"]["head"]
    v, q = SD.surface_nets(F)
    zb = ROOF + L["seat"]
    keep = ~(v[q][:, :, 2] < zb + 0.62 * F.h).all(1)       # (its flat underside lies on the roof: nobody sees it)
    o = SD.mesh_object("lion", v, q[keep], "em_gold", target=L["tris"])
    bm = bmesh.new()                                       # (what the thinning left of slivers)
    bm.from_mesh(o.data)
    bmesh.ops.dissolve_degenerate(bm, dist=0.03, edges=bm.edges)
    # every face looks OUT of the sculpt: by the field's gradient at its middle, not by its neighbours (where two
    # locks touch the mesh is not a manifold, and a face turned the wrong way is a black fleck in every renderer)
    bm.normal_update()
    bm.faces.ensure_lookup_table()
    cen = np.array([f_.calc_center_median()[:] for f_ in bm.faces], np.float64)
    nor = np.array([f_.normal[:] for f_ in bm.faces], np.float64)
    e_ = F.h * 0.75
    grad = np.stack([F.sample(cen + np.eye(3)[a_] * e_) - F.sample(cen - np.eye(3)[a_] * e_) for a_ in range(3)], 1)
    turned = np.nonzero((grad * nor).sum(1) < 0.0)[0]
    for i_ in turned:
        bm.faces[int(i_)].normal_flip()
    bm.to_mesh(o.data)
    bm.free()
    log(f"lion: {len(turned)} faces turned to look out of the sculpt")
    share = mane_coords(o, sc["locks"])
    out.append(o)
    for (name, pts, radii, role) in sc["teeth"]:
        fang = role == "fang"
        out.append(EB.tooth_obj(f"lion_{name}", pts, radii, "em_gold_dk" if role == "claw" else "em_fang", 8 if fang else 6, 3 if fang else 0))
    eyes = []
    for i, tag in enumerate(("l", "r")):
        side = np.cross(mk[f"eye_up_{tag}"], mk[f"eye_axis_{tag}"])
        eyes.append(lion_eye(out, moving, f"eye_{i}", F, mk[f"eye_{tag}"], mk[f"eye_axis_{tag}"], side, mk["eye_r_px"]))
    anchors.append(("fx_roar_0", tuple(mk["mouth"]), 1.0))
    # ---- the house's colour: a band round each foreleg above the wrist, gold-edged
    fwd, upv, left = Vector(B.V(1, 0, 0)), Vector(B.V(0, 0, 1)), Vector(B.V(0, 1, 0))
    for sg, tag in ((1, "l"), (-1, "r")):
        c = Vector(B.P(17.3, sg * 6.4, 2.8))
        rays = []
        for ang in range(-28, 109, 12):                    # (from its top round its outer side down to the roof)
            d = upv * math.cos(math.radians(ang)) + left * (sg * math.sin(math.radians(ang)))
            rays.append((tuple(c + d * (5.6 * L["s"])), tuple(-d)))
        EB.band_on(out, f"armlet_{tag}", F, rays, fwd, 2.4 * L["s"], "HOUSE", shade=0.42 if DAMAGED else 0.9)
        for e, dx in enumerate((-1.37 * L["s"], 1.37 * L["s"])):
            EB.band_on(out, f"armlet_{tag}_e{e}", F, [(tuple(Vector(o_) + fwd * dx), d) for (o_, d) in rays], fwd, 0.44, "em_gilt", hi=0.52)
    # ---- the fire bowl between its forepaws (fx_brazier_2): its light is on the chest and the face at night
    pb = B.P(22.6, 0.0, 0.0)
    n0 = len(out)
    EB.brazier(out, anchors, "paw_brazier", (float(pb[0]), float(pb[1])), ROOF + L["seat"] - 0.02, "fx_brazier_2", 0.6)
    for o_ in out[n0:]:                                    # (between the paws everything is a hollow: its gold is kept bright)
        if o_.data.materials and o_.data.materials[0].name.split(".")[0] in ("em_trim", "em_gold_dk"):
            o_.data.materials[0] = V3.mat("em_gilt")
    if DAMAGED:                                            # burns on its left shoulder and its haunch (the sides the player sees)
        EB.SCORCH_HERO.append((*B.P(6.5, 7.5, 11.0), 6.5 * L["s"]))
        EB.SCORCH_HERO.append((*B.P(-15.0, 8.5, 8.0), 6.0 * L["s"]))
    main.extend(out)
    b = F.volume_bounds()
    hd = mk["head_fwd"]
    log(f"lion: heading {L['heading']:.0f} deg, {mk['locks']:.0f} locks in its mane ({100 * share:.0f} % of its vertices lie on one); x {b[0][0]:.1f}..{b[0][1]:.1f}, "
        f"y {b[1][0]:.1f}..{b[1][1]:.1f}, z {b[2][0]:.1f}..{b[2][1]:.1f}; it looks {math.degrees(math.atan2(hd[1], hd[0])) % 360:.0f} deg (270 = south), "
        f"{math.degrees(math.asin(max(-1.0, min(1.0, hd[2])))):.0f} deg up; its mouth at ({mk['mouth'][0]:.1f}, {mk['mouth'][1]:.1f}, {mk['mouth'][2]:.1f}), "
        f"its eyes at ({eyes[0].x:.1f}, {eyes[0].y:.1f}, {eyes[0].z:.1f}) and ({eyes[1].x:.1f}, {eyes[1].y:.1f}, {eyes[1].z:.1f})")


def plinth(main, moving, anchors):
    """The lion's plinth on the roof: two low steps of dark marble with gilt nosings, laid diagonally as the lion
    lies and cut off at the roof's edge; the lower step's tread is the house's colour - a band round the lion."""
    B = EB.HERO["kits"]["body"]
    P = LION_PLINTH
    rr = rect_at(ROOF, ENT["lip"] - 0.35)
    lim = (rr[0][0] + 0.3, rr[1][0] - 0.3, rr[0][1] + 0.3, rr[2][1] - 0.3)
    out = []
    STEPS[:] = []

    def edge(p):                                           # which of the roof's edges the point lies on (-1: none)
        for k, (axis, bound) in enumerate(((0, lim[0]), (0, lim[1]), (1, lim[2]), (1, lim[3]))):
            if abs(p[axis] - bound) < 1e-4:
                return k
        return -1
    for k, (d, top) in enumerate(P["steps"]):
        loc = [(P["x0"] - d, P["y0"] - d), (P["x1"] + d, P["y0"] - d), (P["x1"] + d, P["y1"] + d), (P["x0"] - d, P["y1"] + d)]
        poly = clip_rect([tuple(float(c) for c in B.P(x, y, 0.0)[:2]) for (x, y) in loc], lim)
        z1 = ROOF_Z + top
        STEPS.append((poly, z1))
        out.append(prism(f"lion_step{k}", poly, ROOF_Z - 0.2, z1, "em_basalt_dk" if k == 0 else "em_basalt_b"))
        for i in range(len(poly)):                         # a gilt nosing along its free edges
            a, b = poly[i], poly[(i + 1) % len(poly)]
            if edge(a) >= 0 and edge(a) == edge(b) or math.hypot(b[0] - a[0], b[1] - a[1]) < 0.5:
                continue
            out.append(beam(f"lion_step{k}_nose{i}", (a[0], a[1], z1 - 0.13), (b[0], b[1], z1 - 0.13), 0.34, 0.3, "em_gilt"))
    poly0, z0 = STEPS[0]
    out.append(K.house(prism("lion_tread", offset_poly(poly0, -0.36), z0 - 0.02, z0 + 0.1, "HOUSE"), 0.5 if DAMAGED else 0.84))
    main.extend(out)
    log("the lion's plinth: " + "; ".join(f"step {k} to {top - ROOF_Z:.1f} px over the paving, corners {[(round(x, 1), round(y, 1)) for (x, y) in poly]}" for k, (poly, top) in enumerate(STEPS)))


# ------------------------------------------------------------------------------------------------
# The damaged variant (--damaged): where it burnt, which slabs sprang, what lies about. The kit's wreck() and
# damage() read these.

EB.SCORCH = ((-21.8, -5.0, 17.0, 7.5), (21.0, -5.0, 14.0, 7.0), (AX + 2.5, -5.0, 25.0, 5.5), (-28.0, 14.0, 14.0, 7.5), (28.0, 28.0, 15.0, 7.0), (12.0, -19.0, 0.2, 5.0),
             (16.0, 6.0, ROOF, 6.0), (-20.0, 34.0, ROOF, 6.0))
EB.SPRUNG = ((-14.5, -4.9, 20.0), (-21.5, -4.9, 12.0), (20.5, -4.9, 18.0), (-27.6, 13.0, 18.0), (27.6, 22.0, 12.0), (27.6, 31.0, 20.0), (12.0, -3.0, ROOF_Z), (-18.0, 30.0, ROOF_Z))
EB.GONE = ((-13.0, -4.9, 10.0), (21.5, -4.9, 21.0), (-27.6, 22.0, 12.0))
EB.RUBBLE = ((-19.0, -6.6, 8.02, 1.3, "em_basalt_b"), (-16.4, -6.9, 8.02, 0.9, "em_basalt_d"), (22.6, -6.6, 8.02, 1.2, "em_basalt_a"), (-29.2, 16.0, 0.0, 1.5, "em_basalt_b"),
             (-29.4, 19.4, 0.0, 1.0, "em_basalt_d"), (29.2, 24.0, 0.0, 1.3, "em_basalt_a"), (14.0, -1.6, ROOF_Z, 1.1, "em_basalt_b"), (16.4, -3.2, ROOF_Z, 0.7, "em_basalt_d"),
             (-19.0, 31.4, ROOF_Z, 1.0, "em_basalt_a"), (-25.0, -9.6, 0.0, 0.9, "em_basalt_d"),
             (1.2, -17.6, 0.25, 0.3, "em_basalt_dk"), (11.6, -20.4, 0.25, 0.3, "em_basalt_b"), (2.6, -24.0, 0.25, 0.3, "em_basalt_d"))


# ------------------------------------------------------------------------------------------------
# The lion's gold, over building_common's shared layers and under the kit's dust and sand


def _attr(T, name):
    a = T.nodes.new("ShaderNodeAttribute")
    a.attribute_name = name
    s = T.nodes.new("ShaderNodeSeparateXYZ")
    T.links.new(a.outputs["Vector"], s.inputs[0])
    return s.outputs["X"], s.outputs["Y"], s.outputs["Z"]


def lion_gold(T, name, ctx, cur, rough_s, metal_s, W):
    """Aged gold on a sculpt - it is the contrast that makes it metal at the game's size: dull, browner clouds in
    it; brown in its hollows and on what faces down; nearly black deep in its grooves and between the locks; rubbed
    bright and smooth along every crest and on its back, where the wind and the sand polish it. The mane's STRANDS
    are drawn on the crown of every lock, on the lock's own coordinates ("mane_p": mane_coords): shallow grooves in
    colour and gloss, and as relief in the normal map (HEIGHT); the body is chased - fine streaks in the gloss."""
    k = min(1.0, W / 2.0)
    remap, mix, mixf, mul, noise, opf, op = T.remap, T.mix, T.mixf, T.mul, T.noise, T.opf, T.op
    nz = ctx["nrm"].outputs["Z"]
    u, v, w = _attr(T, "mane_p")
    deep = EB.hollows(T, 0.050, 0.46, 0.90)                 # in the mouth, the sockets, between the toes, under a lock's point
    mid = EB.hollows(T, 0.105, 0.52, 0.93)                  # the valleys between the locks, the ribs' furrows
    soft = EB.hollows(T, 0.22, 0.50, 0.97)                  # the lap, under the chin, behind the forelegs
    under = remap(nz, 0.15, -0.60, 0.0, 1.0)
    up = ctx["upright"]
    # 1. dull clouds, and streaks down its flanks where the rare rain has run
    cloud = mul(op("MAXIMUM", remap(noise(4.2, 4.0, offset=85.0), 0.34, 0.64, 0.0, 1.0), remap(noise(13.0, 3.0, offset=97.0), 0.52, 0.72, 0.0, 0.7)), 0.62 * k)
    cur = mix(cloud, cur, T.rgb(G_CLOUD))
    rough_s = mixf(cloud, rough_s, 0.62)
    run = mul(mul(remap(noise(30.0, 2.0, mapping=(1.0, 1.0, 0.05), offset=99.0), 0.54, 0.74, 0.0, 1.0), up), 0.26 * k)       # (faint: on the tail they are blotches)
    cur = mix(run, cur, T.rgb(G_TARNISH))
    rough_s = mixf(run, rough_s, 0.68)
    # 2. brown in the hollows, in the mane's valleys and underneath
    tar = mul(op("MAXIMUM", op("MAXIMUM", soft, mid), mul(under, 0.8)), remap(noise(7.0, 3.0, offset=91.0), 0.25, 0.70, 0.65, 1.0))
    cur = mix(mul(tar, 0.82 * k), cur, T.rgb(G_TARNISH))
    rough_s = mixf(mul(tar, 0.9), rough_s, 0.66)
    metal_s = mixf(mul(tar, 0.6), metal_s, 0.75)
    # 3. nearly black in the grooves
    pat = mul(op("MAXIMUM", deep, mul(mid, 0.45)), remap(noise(11.0, 3.0, offset=81.0), 0.25, 0.70, 0.75, 1.0))
    cur = mix(mul(pat, 0.84 * k), cur, T.rgb(G_PATINA))
    rough_s = mixf(mul(pat, 0.9), rough_s, 0.74)
    metal_s = mixf(mul(pat, 0.9), metal_s, 0.5)
    # 4. the drawn strands on the locks' crowns: a groove at every whole u; they wander a little
    wob = opf("MULTIPLY", opf("SUBTRACT", noise(7.0, 2.0, offset=141.0), 0.5), 0.5)
    s1 = opf("SINE", opf("MULTIPLY", opf("ADD", opf("MULTIPLY", u, 1.12), wob), math.tau))
    fade = mul(w, remap(v, 0.0, 0.12, 0.3, 1.0))            # (fainter at the root, where the lock comes out from under the next one)
    groove = mul(remap(s1, -0.35, -0.95, 0.0, 1.0), fade)
    cur = mix(mul(groove, 0.60 * k), cur, T.rgb(G_GROOVE))
    rough_s = mixf(mul(groove, 0.7), rough_s, 0.66)
    # the relief (px): the strands on the mane; on the body the cast's own unevenness (a cast is not a mirror)
    cast = opf("ADD", opf("MULTIPLY", opf("SUBTRACT", noise(26.0, 2.0, offset=151.0), 0.5), 0.05), opf("MULTIPLY", opf("SUBTRACT", noise(8.0, 2.0, offset=153.0), 0.5), 0.07))
    HEIGHT[name] = opf("ADD", opf("MULTIPLY", opf("MULTIPLY", s1, 0.050), fade), opf("MULTIPLY", cast, opf("SUBTRACT", 1.0, w)))
    # 5. rubbed bright: along the crests, on the strands' ridges, on what faces up and stands free
    free = mul(remap(soft, 0.35, 0.0, 0.0, 1.0), remap(mid, 0.3, 0.0, 0.0, 1.0))
    crest = mul(mul(EB.edges(T, 0.040), remap(deep, 0.30, 0.0, 0.0, 1.0)), remap(noise(15.0, 3.0, offset=87.0), 0.25, 0.7, 0.55, 1.0))
    ridge = mul(mul(remap(s1, 0.35, 0.95, 0.0, 1.0), fade), free)
    top = mul(mul(remap(nz, 0.45, 0.92, 0.0, 1.0), free), remap(noise(3.1, 3.0, offset=95.0), 0.30, 0.66, 0.25, 1.0))
    hi = op("MAXIMUM", op("MAXIMUM", crest, mul(ridge, 0.6)), mul(top, 0.55))
    cur = mix(mul(hi, 0.80 * k), cur, T.rgb(G_WORN))
    rough_s = mixf(mul(hi, 0.85), rough_s, 0.20)
    metal_s = mixf(hi, metal_s, 1.0)
    # 6. cast and chased, not mirror-polished: fine streaks in the gloss
    rough_s = op("ADD", rough_s, remap(noise(60.0, 2.0, mapping=(1.0, 1.0, 0.08), offset=83.0), 0.3, 0.7, -0.07, 0.09))
    return cur, rough_s, metal_s


def gilt(T, name, ctx, cur, rough_s, metal_s, W):
    """Gilding that is kept bright (the sentinels, the fangs, the bands' edges): only a little brown in its tightest
    corners, a dull cloud here and there, its edges rubbed bright."""
    k = min(1.0, W / 2.0)
    remap, mix, mixf, mul, noise = T.remap, T.mix, T.mixf, T.mul, T.noise
    tight = EB.hollows(T, 0.022, 0.40, 0.85)
    cur = mix(mul(tight, 0.55 * k), cur, T.rgb(G_TARNISH))
    rough_s = mixf(mul(tight, 0.6), rough_s, 0.6)
    cloud = mul(remap(noise(6.0, 3.0, offset=85.0), 0.42, 0.68, 0.0, 1.0), 0.25 * k)
    cur = mix(cloud, cur, T.rgb(G_CLOUD))
    crest = mul(EB.edges(T, 0.016), remap(noise(15.0, 3.0, offset=87.0), 0.25, 0.7, 0.5, 1.0))
    cur = mix(mul(crest, 0.7 * k), cur, T.rgb(G_WORN))
    rough_s = mixf(mul(crest, 0.8), rough_s, 0.18)
    return cur, rough_s, metal_s


def surface_extra(T, name, kind, ctx, cur, rough_s, metal_s, W):
    if name != "em_gold" and kind != "gilt":
        return EB.surface_extra(T, name, kind, ctx, cur, rough_s, metal_s, W)
    cur, rough_s, metal_s = (lion_gold if name == "em_gold" else gilt)(T, name, ctx, cur, rough_s, metal_s, W)
    cur, rough_s, metal_s = EB.dust_and_sand(T, name, kind, ctx, cur, rough_s, metal_s, W)
    if DAMAGED:
        cur, rough_s, metal_s = EB.damage(T, name, "gold" if name == "em_gold" else "trim", ctx, cur, rough_s, metal_s)
    return cur, rough_s, metal_s


# ---- the bake: the drawn relief goes into the normal map (as reimagined_harkonnen_ram.py's horns)

if not hasattr(RK, "_el_aux0"):      # (several runs in one Blender: wrap the original once)
    RK._el_aux0 = RK.aux_sockets


def aux_sockets(pr, mat_id, bevel_r):
    """As reimagined_kit's - and for a material with drawn relief (HEIGHT: px) the "bevel normal", which the normal
    map is made of, is that normal bumped by the relief."""
    RK._el_aux0(pr, mat_id, bevel_r)
    h = HEIGHT.get(pr["mat"].name.split(".")[0])
    if h is None:
        return
    nt = pr["mat"].node_tree
    bev = nt.nodes.new("ShaderNodeBevel")
    bev.samples = 16
    bev.inputs["Radius"].default_value = bevel_r
    bump = nt.nodes.new("ShaderNodeBump")
    bump.inputs["Strength"].default_value = 1.0
    bump.inputs["Distance"].default_value = PX
    nt.links.new(h, bump.inputs["Height"])
    nt.links.new(bev.outputs["Normal"], bump.inputs["Normal"])
    enc = nt.nodes.new("ShaderNodeVectorMath")
    enc.operation = "MULTIPLY_ADD"
    enc.inputs[1].default_value = (0.5, 0.5, 0.5)
    enc.inputs[2].default_value = (0.5, 0.5, 0.5)
    nt.links.new(bump.outputs["Normal"], enc.inputs[0])
    pr["aux"]["bev"] = enc.outputs[0]


RK.aux_sockets = aux_sockets

# ---- the sculpt's shading: the field's own normals


def sculpt_normals(o):
    """The lion's shading normals are the distance field's gradient at its vertices - not the thinned mesh's: what
    the triangles lost (a lock's ridges, the lids, the toes' clefts) is still in the light on it. (finish_node's
    normals - sharp over 32 deg, weighted - are for built parts: on a thinned sculpt they scatter hard edges.) The
    other parts' normals stay as they are."""
    F = EB.HERO.get("fields", {}).get("gold")
    me = o.data
    idx = [i for i, m in enumerate(me.materials) if m is not None and m.name.split(".")[0] == "em_gold"]
    if F is None or not idx:
        return 0
    nl, nv, npoly = len(me.loops), len(me.vertices), len(me.polygons)
    cur = np.empty(nl * 3, np.float32)
    me.corner_normals.foreach_get("vector", cur)
    cur = cur.reshape(nl, 3)
    co = np.empty(nv * 3, np.float64)
    me.vertices.foreach_get("co", co)
    co = co.reshape(nv, 3) / PX
    lv = np.empty(nl, np.int32)
    me.loops.foreach_get("vertex_index", lv)
    pm, lt = np.empty(npoly, np.int32), np.empty(npoly, np.int32)
    me.polygons.foreach_get("material_index", pm)
    me.polygons.foreach_get("loop_total", lt)
    on = np.isin(np.repeat(pm, lt), idx)
    verts = np.unique(lv[on])
    P = co[verts]
    e = F.h
    g = np.stack([F.sample(P + np.eye(3)[a_] * e) - F.sample(P - np.eye(3)[a_] * e) for a_ in range(3)], 1).astype(np.float64)
    g /= np.maximum(np.linalg.norm(g, axis=1, keepdims=True), 1e-9)
    mn = np.empty(nv * 3, np.float32)                       # (where the field's gradient and the mesh disagree - a thin cleft - the mesh's own)
    me.vertex_normals.foreach_get("vector", mn)
    mn = mn.reshape(nv, 3)[verts]
    bad = (g * mn).sum(1) < 0.25
    g[bad] = mn[bad]
    vn = np.zeros((nv, 3), np.float32)
    vn[verts] = g
    cur[on] = vn[lv[on]]
    me.normals_split_custom_set(cur.tolist())
    me.update()
    return int(len(verts))


_KIT_BUILD = BC.build                # (the kit's: it turns the roar's effect point)


def build(tris=False):
    root, nodes, anchors = _KIT_BUILD(tris)
    n = sculpt_normals(nodes["main"])
    log(f"  the lion's shading normals: the field's gradient at {n} vertices")
    return root, nodes, anchors


BC.build = build

# ------------------------------------------------------------------------------------------------

PREVIEW_VIEWS = ((-70, 28, 4.6, (0.0, 0.5, 0.8)), (-120, 26, 4.8, (-0.1, 0.6, 0.8)), (-90, 45, 6.2, (0.0, 0.55, 0.75)),
                 (-104, 16, 2.3, (-0.42, 0.1, 1.72)), (-150, 22, 2.6, (-0.45, 0.15, 1.6)), (-90, 45, 3.0, (-0.4, 0.1, 1.6)), (150, 28, 4.8, (-0.1, 0.9, 0.8)))
REVIEW = dict(dist=8.2, target=(0.0, 0.5, 1.0),
              closeups=[("closeup_front", -105, 24, 4.4, 70, (-0.3, 0.2, 1.3)), ("closeup_game", -90, 45, 6.0, 60, (0.0, 0.5, 0.7))])

PARTS = [("lion", hero), ("plinth", plinth), ("gate", gate), ("hall", hall), ("sentinels", sentinels), ("flags", EB.flags), ("damage", EB.wreck), ("checks", EB.check_plan)]

BC.setup(KEY, PARTS,
         col=COL, spec=SPEC, emit=EMIT, uv_scale=UV_SCALE, kind=KIND, wear=WEAR, grime_w=GRIME_W,
         NODES=NODES, ANCHOR_DOC=ANCHOR_DOC, SHELL_MATS=(), SHELL_STREAKS=None, FLUE_TOP=None, POLISH=("steel", "gold", "trim", "gilt"),
         STAIN=EB.STAIN, RUNOFF=EB.RUNOFF, LOW=EB.LOW, DUST=EB.DUST, SAND=EB.SAND, CAVITY=EB.CAVITY, GRIME=EB.GRIME, SURFACE_EXTRA=surface_extra,
         DETAIL=EB.DETAIL, REVIEW=REVIEW, PREVIEW_VIEWS=PREVIEW_VIEWS, PREVIEW_DIST=7.4)
BC.WEATHERING, BC.MOTTLE = 3.0, 3.0                 # the Ordos barracks v3's level: a desert building


if __name__ == "__main__":
    log("the lion hall" + (", damaged" if DAMAGED else ""))
    if DAMAGED:
        EB.KEY = KEY
        EB.run_damaged()
    else:
        BC.main()
