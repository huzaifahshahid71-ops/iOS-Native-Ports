"""Reimagined EMPEROR barracks, "the gate lion" (round 2 of the owner's 2026-12-09 direction: "Foundation is so big
here, probably we can make like the whole lion building with entrance as chest ... I want accent to be on lion").
THE LION IS THE BUILDING: a colossal lion couchant of aged gold lies on a low marble plinth, and the soldiers' gate
is in its chest - as the Ordos barracks is its serpent and the Harkonnen barracks its ram. Round 1 (the lion on a
pilastered hall) is reimagined_barracks_emperor_lion.py; the kit of both - the palette, the braziers, the flags, the
surface pass, the damaged run, the checks - is reimagined_barracks_emperor.py.

THE LION (emperor_lion_gate.py; sculpted with distance fields from numbers alone, our own design): 51 px high, its
forequarters square to the soldiers' way: the forelegs lie either side of the way, the GATE - 14.8 px wide, 24.4 px
high, in a studded gold frame with the warm lamp in its keystone - is in its chest under its chin, the lit hall
behind it inside the body. The head is raised: a long straight muzzle, heavy brows,
deep-set eyes of cut ruby (nodes eye_0 / eye_1), the mouth closed; it is turned 23 deg to its left, away from its
body, and tilted a little - a three-quarter view for the player, watchful. Behind the shoulders the body CURLS round to the
lion's right, as a cat lies: its hindquarters lie west of its forequarters, so the game camera (from the south) sees
the whole animal - the head and the gate on the right, the long back, the round haunch and the caparison on the
left, the tucked hind paw beside the foreleg, the tail lying round the haunch with its tuft by the hind paw.

  * the MANE is carved fur: some 300 small LOCKS - flat pointed tongues with a ridge, their roots sunk, their points
    lifted - laid in tiers like shingles, a dark recess under every point: combed back from the brow and the
    cheeks, a cape over the neck and the shoulders, a beard, and down the chest a fall either side of the gate;
  * it is sculpted as TWO fields of one shape: the mesh is made of the coarser one, in which every lock is one
    smooth body (a thinned mesh holds that); the finer one has the locks' strands. The strands are in the NORMAL
    MAP: at every texel of the lion the map's normal is the fine field's own gradient there (compose below), so
    they are in the light on it whatever the triangle budget;
  * GOLD IN THE DUNES (round 4: "it should be gold but also shouldn't be so polished because it's dusty in
    dunes"), drawn from the same field: a warm yellow gold, MATT - no mirror in it -; a strand's groove browner,
    dark between two locks and in every cleft, brown in the large hollows; DUST the colour of the sand on what
    faces up (the back, the crown; less on the paws), settled in the sheltered hollows beside the locks, sand
    banked against its foot; every crest a little brighter, and POLISHED only where it is touched and catches the
    sun - the brows, the nose -, with the claws and the gate's frame (nothing is taken from the thinned mesh's
    occlusion: no specks);
  * THE BUILDING IN THE BODY: the gate hall; over the hips, to the player, a CAPARISON - a saddle-cloth in the
    house's colour at its full strength, a matt cloth: dust along its top and a few small worn patches (what dust
    covers and what is worn is not tinted: the house mask) -, with a gilt border, a row of lit amber windows on
    either flank and pointed banner tails with gilt weights hanging from its edge over the haunch (the mane's
    last locks lie over its front edge); a house-colour band with gilt edges round each foreleg; claws of pale
    electrum;
  * THE PLINTH: low (3 px) - a foot course and a block of green-black marble with a gilt nosing, cut to the lion
    (its south-west and north-west corners cut off along the tail and the rump), a house-colour band and a gold
    line round its top, lit amber slots in its riser, sand lying on it and blown against it in drifts; the soldiers'
    way runs in at ground level between the paws (the game needs it flat: the "steps" are gold thresholds laid
    across it);
  * by the forepaws: a gold BRAZIER (fx_brazier_0 / fx_brazier_1) and behind it a gilded SENTINEL on a pedestal,
    life size - 6 px against the lion's 51 (our own figure: a cloaked guard, both hands on a sword that stands
    point down);
  * at the rear of the plinth, in its north-east corner behind the left shoulder: the service lodge (door, lamp,
    the unit's number, a louvred vent, the extractor fan_0 on its roof), a hatch, drums, a conduit; a flag mast
    either side at the rear (chains of strips: nodes flag_K_N); lamp posts.

Nothing here is a copy of another game's or a film's building. The idea of a lion for the Emperor's barracks came
from a player (darthskarr8975, YouTube); "the lion is the building, the entrance in its chest" is the owner's. The
expression is ours: a whole naturalistic lion in the round - its body curled round beside it, a mane of carved
locks, a tail round its haunch, a caparison - on a low plinth. (Deliberately NOT here: a frontal lion's head as a
facade, a mane of stepped plates, towers.)

The DAMAGED variant (--damaged; the game swaps it in below half health, while the barracks still works: the head
is on, the gate open) is REAL damage (the owner, round 4: "it looks like just some black dots, so probably it
should be like the broken building ... some holes in the building"). The lion is a hollow cast with the barracks
inside it, and it is broken (emperor_lion_gate.wounds): about a quarter of its mane is out on the player's side -
most of the fall that hangs beside the gate, ragged edges, a hollow in the shoulder behind -, its right ear is
gone, a crack runs across the brow and down the muzzle, three blast holes (a large one in the flank, the rump,
the knee) open into it, its tail is broken - a piece gone, the end lying beyond the stump, both ends hollow -, a
claw is gone. In every hollow stands the cast's skeleton (innards: a dark post, two braces crossing, a rib broken
off short) before what is lit deep inside (dim emission); every broken face shows the cast's bright fracture at
the shell and the dark inside behind it, a crack is dark with a bright lip (sculpt_detail). The caparison is burnt
away to rags over the flank's hole, the plinth's south-west corner is broken off, rubble and broken gold lie
about, the gate lamp is broken, the west mast bent and its flag torn. It BURNS in three places - on the lip of the
mane's bite, at the flank's hole, at the knee's: the effect points fx_fire_0..2, where the engine puts a damaged
building's flames (both models have them, at the same places), a bed of glowing embers under each; scorching
round every break and soot in streaks running UP from the fires and from the rump's hole (_burns). Same nodes,
origins and effect points as the whole model (both sculpts are sampled on the same voxel grid).

Game constraints - the HARKONNEN BARRACKS' (reimagined_barracks_emperor.py's docstring; its check_plan() runs here
on this building's gate): 2 x 3 cells; what stands lies inside x -30..30, y -15..45 (no fit move); south of y = -16
only the paved way, 0.25 px thin; the soldiers' corridor (6.5 px either side of x = 7, up to 20 px) and the Harkonnen
test volume hold no vertex; the gate's opening holds the Harkonnen gate's clear section.

    blender -b --factory-startup --python tools/models/reimagined_barracks_emperor_lion_gate.py -- --out DIR [--work DIR]
        [--no-bake] [--bake-size 2048] [--lod 0.36] [--weathering 3.0] [--mottle 3.0] [--preview DIR] [--tris]
        [--damaged]
    writes DIR/models/building/EMPEROR_BARRACKS.glb, ..._lod1.glb, DIR/stats/EMPEROR_BARRACKS.json; with --damaged
    (a second run into the same DIR) EMPEROR_BARRACKS_damaged.glb and ..._damaged_lod1.glb.
    D2K_LION_VOXEL=0.4 D2K_LION_RELIEF=0.3 (the sculpt's two voxels, px; default 0.3 and 0.2): a quick build.
    D2K_LION_TRIS (41700): the lion's share.
    review sheets: GEN=gate tools/models/wind_trap_check/shots_emperor_lion_barracks.sh WORK OUT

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
from mathutils import Vector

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
import emperor_lion_gate as LG  # noqa: E402
import reimagined_kit as RK  # noqa: E402

BC, HS, SD = EB.BC, EB.HS, EB.SD
K, PX = BC.K, BC.PX
V2, V3 = BC.V2, BC.V3
beam = BC.beam
new_obj, rings_solid = BC.new_obj, BC.rings_solid
log = BC.log
Face, prism, offset_poly = EB.Face, EB.prism, EB.offset_poly

KEY = "EMPEROR_BARRACKS"
EB.DAMAGED = DAMAGED

# ------------------------------------------------------------------------------------------------
# The game's numbers (the kit's: CELLS, PLAN, WALK_Y, SPAWN, PASSAGE, SECTION) and the layout

AX = 7.0                             # the gate's middle IS the soldiers' line
PLAN = EB.PLAN
BASE = 3.0                           # the plinth's top: what the lion lies on
FOOT = dict(z=0.8, out=0.55)         # the plinth's foot course: its height, how far it stands out of the block
# the plinth's block, counter-clockwise from the south-west: cut to the lion - its south-west corner is cut off
# along the tail's tuft, its north-west one behind the rump (the lion reaches x -25.8..27.5, y -13.5..38.1)
BLOCK = [(-23.0, -14.3), (29.4, -14.3), (29.4, 39.6), (-18.0, 39.6), (-27.6, 26.5), (-27.6, -6.5)]
if DAMAGED:                          # its south-west corner is broken off: a ragged break, the pieces lie before it
    BLOCK = [(-19.6, -14.3)] + BLOCK[1:] + [(-26.3, -8.7), (-24.7, -9.3), (-23.9, -11.3), (-21.6, -11.9), (-20.9, -13.5)]
# sand blown against it: (x, y, z over the ground or None = on the plinth, radius, height, how flat, along deg) - in the
# corners its cut-off sides leave inside the cells, against its west side, on it against the tail, the hind leg and the lodge
DRIFTS = ((-25.7, -10.8, 0.0, 3.3, 1.0, 0.45, -59.5), (-23.3, 33.5, 0.0, 3.7, 1.1, 0.45, 53.8), (-28.3, 9.0, 0.0, 3.0, 0.9, 0.38, 90.0),
          (-25.0, 13.0, None, 2.9, 0.7, 0.36, 82.0), (-3.5, 38.4, None, 3.2, 0.8, 0.36, 4.0), (21.7, 35.2, None, 2.3, 0.7, 0.4, 90.0), (27.9, 12.0, None, 2.4, 0.6, 0.45, 90.0),
          (-17.6, -7.6, None, 2.2, 0.6, 0.5, 20.0))
WAY = 7.25                           # the soldiers' way between the paws: its half width
# the gate's opening about AX, from its west foot over to its east foot: 14.8 px wide, 24.4 px high, its corners splayed
OPEN = [(-7.4, 0.0), (-7.4, 21.0), (-4.6, 24.4), (4.6, 24.4), (7.4, 21.0), (7.4, 0.0)]
GATE = dict(x=AX, front=-LG.HOLE["front"] - 0.3, hall_back=9.5, back=10.2, path_to=-30.0, trim=1.05, lintel=26.0, half=8.05)
FRAME = dict(half=8.45, top=25.5)    # the gold frame's outer outline (about AX; a plate: its corners are square)
LION = dict(tris=int(os.environ.get("D2K_LION_TRIS", 41700)))
VOXEL = float(os.environ.get("D2K_LION_VOXEL", 0.3))            # the sculpt's voxel (px): the mesh's field (every tress one smooth body)
RELIEF = float(os.environ.get("D2K_LION_RELIEF", 0.2))          # ... and the relief's (the tresses' strands): the normal map, the gold's age
GUARD = dict(dx=20.3, y=-11.3, k=0.66, sx=20.6, sy=-4.6, ped=1.8, sk=0.62)       # about AX: the braziers; the sentinels, their pedestals, their size
# the caparison over the hips (the rear's coordinates: s along the spine, a deg round it from the top, + = the lion's left)
CLOTH = dict(s0=-13.2, s1=-1.2, a0=102.0, zc=11.0, start=24.0, lift=0.46, tails=4, tail=(20.0, 20.0), win=(62.0, 82.0))
LODGE = dict(x0=21.8, x1=28.4, y0=32.2, y1=37.8, h=6.4, door=25.1)
POLE_AT = ((-22.0, 29.0), (19.4, 31.0))                           # the flag masts: behind the rump, beside the lodge
LAMPS = ((-25.8, -3.5), (12.6, 37.2), (27.9, 19.0))                # lamp posts on the plinth
HATCH, FAN, DRUMS = (15.8, 35.6), (26.0, 35.2), (27.5, 28.2)

if not all(EB._inside([(AX + x, z) for (x, z) in OPEN], EB.SPAWN[0] + x * 0.999, z * 0.999 + 0.005) for (x, z) in EB.SECTION):
    raise SystemExit("the gate's opening does not hold the Harkonnen gate's clear section")
# the kit's builders and checks read these from its own namespace: this building's gate and flags
EB.AX, EB.GATE, EB.OPEN = AX, GATE, OPEN
EB.FLAG = dict(h=5.6, strip=1.5, n=5, wave=(7.0, -11.0, -9.0, 8.0, 11.0), rise=19.0)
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
    fan_0="the extractor's rotor on the service lodge's roof (spins about its local +Y in the glb)",
    flag_0_0="..flag_0_4: the west flag (behind the rump), a chain of five strips (each hinged on its leading edge: its local +Y in the glb)",
    flag_1_0="..flag_1_4: the east flag (beside the service lodge)",
)
ANCHOR_DOC = dict(
    fx_roar_0="between the lion's lips; its local +Y in the glb (Blender's local +Z) looks out of the mouth - the roar's way",
    fx_brazier_0="the west brazier's coals (beside the right forepaw)", fx_brazier_1="the east brazier's coals",
    fx_light_0="the lamp in the gate's keystone (SceneLights' warm lamp; the damaged model: broken - size 0.05)",
    fx_light_1="..: the service door's lamp, the lamp posts on the plinth (the damaged model: the west post is down - fx_light_2's size 0.05)",
    fx_work_0="the signal lamp on the gate's west jamb (runs while the barracks trains)", fx_work_1="the signal lamp on its east jamb",
    fx_vent_0="over the extractor",
    fx_fire_0="..fx_fire_2: where the DAMAGED building burns - the engine's fires (effects_fire.cpp burnPlace): in the bite out of the mane, at the flank's "
              "blast hole, at the knee's",
)

# ------------------------------------------------------------------------------------------------
# Palette: the kit's, with this building's gold and what is fitted on the lion

COL = dict(EB.COL,
           em_gold=(0.870, 0.675, 0.300),    # the lion: GOLD - a warm yellow gold, duller than new (not bronze, not copper)
           em_fang=(0.990, 0.900, 0.640),    # its claws: pale electrum, kept bright
           em_gilt=(0.930, 0.725, 0.325),    # aged gilding: the caparison's border, the sentinels, the bands' edges, the plinth's nosing
           em_polish=(0.990, 0.800, 0.390),  # gilding that hands keep bright: the gate's frame
           # the eyes: cut rubies - brighter than the kit's (they are small and lie deep): five tones, dark beside light
           em_eye_lo=(0.200, 0.012, 0.010), em_eye_dk=(0.420, 0.030, 0.018), em_eye_md=(0.700, 0.070, 0.030), em_eye=(0.920, 0.160, 0.060),
           em_eye_hi=(1.000, 0.640, 0.300),
           em_inlit=(0.300, 0.150, 0.060),   # the damaged model: a lit wall deep inside the hollow cast, seen through a wound (dim)
           )
SPEC = dict(EB.SPEC, em_inlit=(0.0, 0.6, "glass"), em_gold=(0.95, 0.58, "steel"), em_fang=(1.0, 0.24, "steel"), em_gilt=(0.95, 0.50, "steel"), em_polish=(1.0, 0.27, "steel"),
            HOUSE=(0.0, 0.70, "paint"),     # the house's colour here is cloth and old lacquer: matt
            em_eye_lo=(0.3, 0.16, "glass"), em_eye_dk=(0.3, 0.12, "glass"), em_eye_md=(0.3, 0.10, "glass"), em_eye=(0.3, 0.09, "glass"), em_eye_hi=(0.3, 0.06, "glass"))
KIND = dict(EB.KIND, em_fang="polish", em_polish="polish", em_gilt="gilt", em_gold="sculpt")
#              mottle film  soft  cavity wear  chips grime streak dust  sand   (building_common.surface's layers: polished gilding takes little
# of them, aged gilding its share of dust; the SCULPT none of those that are read off the mesh - its occlusion, its edges: on a thinned
# sculpt they are specks and dotted lines - and no run-off, no blotches: on a smooth haunch or a tail they read as flaws. Its age and its
# dust come from its own field: sculpt_detail)
WEAR = dict(EB.WEAR, polish=(0.040, 0.02, 0.04, 0.16, 0.50, 0.00, 0.02, 0.02, 0.02, 0.10), gilt=(0.050, 0.10, 0.06, 0.16, 0.34, 0.00, 0.04, 0.03, 0.16, 0.22),
            sculpt=(0.030, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0))
GRIME_W = dict(EB.GRIME_W, polish=(0.010, 0.03, 0.02, 0.0, 0.0, 0.05), gilt=(0.012, 0.04, 0.03, 0.0, 0.0, 0.09), sculpt=(0.0, 0.0, 0.0, 0.0, 0.0, 0.0))
EB.DUSTING["polish"] = (0.02, 0.10, 0.0)
EB.DUSTING["gilt"] = (0.10, 0.42, 0.0)
EB.DUSTING["sculpt"] = (0.0, 0.0, 0.0)             # (its dust is laid in sculpt_detail)
EB.DUSTING["basalt"] = (0.04, 0.40, 0.76)          # a dustier desert building than the kit's hall: more sand lying on the plinth, banked up it
EB.DUSTING["pave"] = (0.05, 0.50, 0.0)
UV_SCALE = dict(EB.UV_SCALE, em_gold=1.7, em_fang=1.2, em_gilt=1.2, em_polish=1.2, em_ember=1.3, em_coal=0.9, em_sand=0.9, em_inlit=0.6)      # (the small bowls' embers need their texels)
EMIT = dict(em_eye=(0.220, 0.026, 0.009), em_eye_md=(0.120, 0.014, 0.005), em_eye_dk=(0.050, 0.005, 0.003), em_eye_hi=(0.520, 0.200, 0.070),
            em_ember=(1.000, 0.300, 0.040), em_lens=(0.30, 0.15, 0.04), em_window=(1.000, 0.560, 0.170), em_inlit=(0.110, 0.040, 0.008))
if DAMAGED:                              # the eyes at two thirds, half the windows' light
    EMIT = {k: tuple(c * (0.66 if k.startswith("em_eye") else 0.5 if k == "em_window" else 1.0) for c in v) for k, v in EMIT.items()}
EB.NO_DUST = tuple(EB.NO_DUST) + (("em_inlit",) if "em_inlit" not in EB.NO_DUST else ())
# the lion's gold (lion_gold and sculpt_detail below). sRGB like every colour of the palette: the material trees convert
# them (Tree.rgb), sculpt_detail converts them itself (_lin) - until round 4 it took them as linear, which made its
# dust nearly white and its soot grey
G_CLOUD = (0.700, 0.520, 0.215)      # duller clouds in it (the gold is old): still gold
G_SHADE = (0.430, 0.300, 0.115)      # on what faces down and towards the plinth: a dark yellow brown
G_TARNISH = (0.620, 0.480, 0.250)    # in a strand's groove, in a large hollow: browner
G_PATINA = (0.300, 0.230, 0.140)     # between two locks, in a cleft, round an eye: dark
G_RUBBED = (0.975, 0.805, 0.435)     # every crest: a little brighter than the gold round it
G_WORN = (1.000, 0.890, 0.580)       # polished: the brow, the nose - what is touched and what catches the sun
G_DUST = (0.775, 0.645, 0.470)       # the dust that lies on it: Arrakis' own sand - warm, not grey, not white; it dulls the gold it lies on
G_FRESH = (1.000, 0.870, 0.520)      # the damaged model: where the cast is broken - the shell's fresh, bright fracture
G_INNER = (0.130, 0.110, 0.090)      # ... and the dark inside of the hollow cast behind it
HOUSE_DUST = {}                      # the bake's house texels' dust, for the house mask (compose below)
FIRES = []                           # where the damaged building's soot rises from (x, y, z, radius, the level way into the body: ex, ey): the
#                                      fx_fire points and the rump's hole (fires() below)
FIRE_AT = {}                         # the fire places' points (emperor_lion_gate.fire_places): left by the lion's builder
MAT_ID = {}                          # material -> its number in the bake's id map (aux_sockets below)


# ------------------------------------------------------------------------------------------------
# Helpers


def with_way(poly):
    """A plinth outline (its first edge: the south side, west to east) with the soldiers' way cut out of it - the
    channel between the paws, and the gate hall's own place inside the lion."""
    ys, G = poly[0][1], GATE
    h = G["half"] + 0.02
    cut = [(AX - WAY, ys), (AX - WAY, G["front"]), (AX - h, G["front"]), (AX - h, G["back"] + 0.05), (AX + h, G["back"] + 0.05), (AX + h, G["front"]), (AX + WAY, G["front"]),
           (AX + WAY, ys)]
    return [poly[0]] + cut + list(poly[1:])


def in_hall(p, q):
    """The edge p - q of a notched outline lies inside the lion (the gate hall's sides and back)."""
    return min(p[1], q[1]) >= GATE["front"] - 0.01 and max(abs(p[0] - AX), abs(q[0] - AX)) < GATE["half"] + 0.3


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


def drift(out, name, c, r, h, squash=0.45, ang=0.0, segs=10):
    """Sand blown against a wall or against the lion: a low mound at c (x, y, z), r px long along `ang` (deg) and
    r x squash across it, h high; put its middle on the wall's line - the wall hides half of it. (A small flat top:
    the kit's mound ends in a point, whose faces get no texel of their own.)"""
    ca, sa = math.cos(math.radians(ang)), math.sin(math.radians(ang))
    rings = []
    for (k, f) in ((1.0, 0.0), (0.84, 0.40), (0.56, 0.78), (0.26, 0.97), (0.10, 1.0)):
        ring = []
        for i in range(segs):
            t = 2.0 * math.pi * i / segs
            u, v = r * k * math.cos(t), r * k * squash * math.sin(t)
            ring.append((c[0] + u * ca - v * sa, c[1] + u * sa + v * ca, c[2] + h * f))
        rings.append(ring)
    bm = bmesh.new()
    rings_solid(bm, rings)
    out.append(new_obj(name, bm, "em_sand"))


def ring_pts(c, r, z, n=12):
    return [(c[0] + r * math.cos(a), c[1] + r * math.sin(a), z) for a in np.linspace(0.0, 2 * math.pi, n, endpoint=False)]


def lozenge(name, face, u, v, z, r, material, thick=0.16):
    """A small lozenge (a square on its corner) lying on a face."""
    bm = bmesh.new()
    rings_solid(bm, [[face.P(u + du, vv, z + dz) for (du, dz) in ((-r, 0.0), (0.0, -r), (r, 0.0), (0.0, r))] for vv in (v, v + thick)])
    return new_obj(name, bm, material)


# ------------------------------------------------------------------------------------------------
# The lion


def lion_eye(out, moving, name, F, c, axis, side, r):
    """A cut red stone in the lion's eye socket (a node of its own: the engine's glint), an almond 3.2 r long, its
    table looking along `axis`; a thin gilt lid round it stays on the head."""
    c, axis, side = Vector(c), Vector(axis).normalized(), Vector(side).normalized()
    w = F.ray(tuple(c + axis * 2.4), tuple(-axis), 6.0)
    c = (Vector(w) if w is not None else c) + axis * 0.24
    ru, rv = 1.62 * r, 0.98 * r
    out.append(HS.revolve(f"{name}_lid", c, axis, [(ru + 0.02, -0.2), (ru + 0.15, -0.2), (ru + 0.15, 0.12), (ru + 0.02, 0.08)], "em_gilt", 12, squash=rv / ru, hint=tuple(side)))
    gem = HS.cut_gem(name, (0.0, 0.0, 0.0), axis, ru, rv, 0.7 * r, EB.EYE, hint=tuple(side), tiers=((0.82, 0.55), (0.5, 1.0)), girdle=0.1)
    gem.append(HS.ballast(f"{name}_ballast", -axis * 0.1, axis, 6, min(0.3, r * 0.4), "em_hall"))
    moving.append((gem, name, tuple(c), None))
    return c


def hero(main, moving, anchors):
    out = []
    sc = LG.gate_lion(ax=AX, base=BASE, voxel=VOXEL, chipped=DAMAGED, detail=RELIEF)
    F, mk, kits = sc["fields"]["gold"], sc["marks"], sc["kits"]
    EB.HERO.update(fields=sc["fields"], relief=sc["relief"], body=sc["body"], marks=mk, roar=tuple(mk["roar"]), kits=kits, holes=sc["holes"], wounds=sc["wounds"],
                   cracks=sc["cracks"], whole=sc["whole"], tail_gap=sc["tail_gap"])
    FQ, R = kits["fore"], kits["rear"]
    v, q = SD.surface_nets(F)
    cen = v[q].mean(1)
    g = LG.HOLE
    under = (v[q][:, :, 2] < BASE + 0.3 * F.h).all(1)      # (its flat underside lies on the plinth: nobody sees it)
    hall = (np.abs(cen[:, 0] - AX) < g["half"] + 0.25) & (cen[:, 1] > -g["front"] + 0.45) & (cen[:, 1] < -g["back"] + 0.6) & (cen[:, 2] < g["top"] + 0.3)
    shell, gone = SD.outer_shell(v, q[~(under | hall)])     # (the gate hall's casing stands in the hole: its walls are not seen)
    o = SD.mesh_object("lion", v, shell, "em_gold", target=LION["tris"] + (4500 if DAMAGED else 0))      # (the damaged one: its wounds' faces too)
    bm = bmesh.new()                                       # (what the thinning left of slivers)
    bm.from_mesh(o.data)
    bmesh.ops.remove_doubles(bm, verts=bm.verts, dist=0.06)
    bmesh.ops.dissolve_degenerate(bm, dist=0.03, edges=bm.edges)
    # every face looks OUT of the sculpt: by the field's gradient at its middle, not by its neighbours (where two
    # tresses touch the mesh is not a manifold, and a face turned the wrong way is a black fleck in every renderer)
    bm.normal_update()
    bm.faces.ensure_lookup_table()
    fc = np.array([f_.calc_center_median()[:] for f_ in bm.faces], np.float64)
    fn = np.array([f_.normal[:] for f_ in bm.faces], np.float64)
    e_ = F.h * 0.75
    grad = np.stack([F.sample(fc + np.eye(3)[a_] * e_) - F.sample(fc - np.eye(3)[a_] * e_) for a_ in range(3)], 1)
    grad /= np.maximum(np.linalg.norm(grad, axis=1, keepdims=True), 1e-9)
    turned = np.nonzero((grad * fn).sum(1) < -0.25)[0]
    for i_ in turned:
        bm.faces[int(i_)].normal_flip()
    bm.to_mesh(o.data)
    bm.free()
    out.append(o)
    # ---- claws of pale electrum: on the forepaws' toes and the hind paws'
    n = 0
    for sg in (1, -1):
        for d in (-3.5, -1.17, 1.17, 3.5):
            if DAMAGED and sg < 0 and d == -1.17:          # (the damaged model: a claw of the right forepaw is broken off)
                n += 1
                continue
            x0, y = 12.55 - 0.22 * abs(d), sg * 12.5 + d
            out.append(EB.tooth_obj(f"claw_f{n}", [tuple(FQ.P(x0, y, 2.55)), tuple(FQ.P(x0 + 0.75, y, 1.95)), tuple(FQ.P(x0 + 1.15, y, 0.95))], [0.52, 0.42, 0.12], "em_fang", 6, 0))
            n += 1
        L = kits["legs"][sg]
        for d in (-2.5, -0.83, 0.83, 2.5):
            x0, y = sc["paws"][sg] + 5.7 - 0.3 * abs(d), sg * 6.1 + d
            out.append(EB.tooth_obj(f"claw_h{n}", [tuple(L.P(x0, y, 2.3)), tuple(L.P(x0 + 0.65, y, 1.75)), tuple(L.P(x0 + 1.0, y, 0.9))], [0.44, 0.36, 0.1], "em_fang", 6, 0))
            n += 1
    eyes = []
    for i, tag in enumerate(("l", "r")):
        side = np.cross(mk[f"eye_up_{tag}"], mk[f"eye_axis_{tag}"])
        # (set on the sculpt as it was before its wounds: a crack beside an eye must not move the eye's node)
        eyes.append(lion_eye(out, moving, f"eye_{i}", sc["whole"] if sc["whole"] is not None else F, mk[f"eye_{tag}"], mk[f"eye_axis_{tag}"], side, mk["eye_r_px"]))
    anchors.append(("fx_roar_0", tuple(mk["mouth"]), 1.0))
    # ---- the house's colour: a band round each foreleg behind the wrist, gilt-edged
    fwd, upv, left = Vector(FQ.V(1, 0, 0)), Vector(FQ.V(0, 0, 1)), Vector(FQ.V(0, 1, 0))
    for sg, tag in ((1, "l"), (-1, "r")):
        c = Vector(FQ.P(4.6, sg * 12.3, 2.6))
        rays = []
        for ang in range(-104, 105, 13):                   # (from the plinth on its inner side over its top down to the plinth on its outer side)
            d = upv * math.cos(math.radians(ang)) + left * (sg * math.sin(math.radians(ang)))
            rays.append((tuple(c + d * 6.4), tuple(-d)))
        EB.band_on(out, f"armlet_{tag}", F, rays, fwd, 2.3, "HOUSE", shade=0.42 if DAMAGED else 0.9)
        for e, dx in enumerate((-1.34, 1.34)):
            EB.band_on(out, f"armlet_{tag}_e{e}", F, [(tuple(Vector(o_) + fwd * dx), d) for (o_, d) in rays], fwd, 0.44, "em_gilt", hi=0.52)
    # the damaged building's fire places (the same points in both models: fires()): on the lower lip of the mane's
    # bite, at the lower rim of the flank's and the knee's blast holes
    FIRE_AT.clear()
    FIRE_AT.update(sc["fires"])
    if DAMAGED:                                            # scorching round every break
        H = kits["head"]
        EB.SCORCH_HERO.append((*FQ.P(2.6, -15.0, 26.0), 8.5))             # (the mane's bite: its upper part ...
        EB.SCORCH_HERO.append((*FQ.P(2.6, -15.0, 15.5), 8.5))             # ... and its lower)
        EB.SCORCH_HERO.append((*H.P(0.3, -7.4, 5.6), 5.5))                # (the ear's stump)
        EB.SCORCH_HERO.append((*H.P(1.2, -3.4, 9.0), 4.2))                # (the crest's break)
        for name, r_, _, _ in LG.HOLES:
            EB.SCORCH_HERO.append((*sc["holes"][name][0], 2.0 * r_ + 2.5))
        EB.SCORCH_HERO.append((*sc["tail_gap"], 5.5))                     # (the tail's break)
    main.extend(out)
    b = F.volume_bounds()
    hd = mk["head_fwd"]
    log(f"lion: {gone} pockets' walls left out, {len(turned)} faces turned to look out of the sculpt; {mk['tresses']:.0f} tresses in its mane; x {b[0][0]:.1f}..{b[0][1]:.1f}, y {b[1][0]:.1f}..{b[1][1]:.1f}, "
        f"z {b[2][0]:.1f}..{b[2][1]:.1f}; it looks {math.degrees(math.atan2(hd[1], hd[0])) % 360:.0f} deg (270 = south), "
        f"{math.degrees(math.asin(max(-1.0, min(1.0, hd[2])))):.0f} deg up; its mouth at ({mk['mouth'][0]:.1f}, {mk['mouth'][1]:.1f}, {mk['mouth'][2]:.1f}), "
        f"its eyes at ({eyes[0].x:.1f}, {eyes[0].y:.1f}, {eyes[0].z:.1f}) and ({eyes[1].x:.1f}, {eyes[1].y:.1f}, {eyes[1].z:.1f})")


# ------------------------------------------------------------------------------------------------
# The caparison: a saddle-cloth over the hips


class Drape:
    """Where a cloth lies on the lion's hips: S(s, a) -> (point, normal), s along the spine (the rear's x), a deg
    round it from the top (+ = the lion's left). The points are where rays towards the spine's line meet the sculpt,
    smoothed a little (a cloth bridges a furrow) and kept outside the gold."""

    def __init__(self, F, R, s0, s1, amax, zc, start, ns=19, na=72):
        self.S_, self.A_ = np.linspace(s0, s1, ns), np.linspace(-amax, amax, na)
        up, left = np.array(R.V(0, 0, 1)), np.array(R.V(0, 1, 0))
        P = np.zeros((ns, na, 3))
        for i, s in enumerate(self.S_):
            c = np.array(R.P(s, 0.0, zc))
            for j, a in enumerate(self.A_):
                d = up * math.cos(math.radians(a)) + left * math.sin(math.radians(a))
                p = F.ray(c + d * start, -d, start - 1.0)
                P[i, j] = p if p is not None else c + d * 3.0
        for _ in range(2):
            Q = P.copy()
            Q[1:-1, 1:-1] = 0.5 * P[1:-1, 1:-1] + 0.125 * (P[:-2, 1:-1] + P[2:, 1:-1] + P[1:-1, :-2] + P[1:-1, 2:])
            P = Q
        flat = P.reshape(-1, 3)
        e = F.h
        g = np.stack([F.sample(flat + np.eye(3)[a_] * e) - F.sample(flat - np.eye(3)[a_] * e) for a_ in range(3)], 1)
        g /= np.maximum(np.linalg.norm(g, axis=1, keepdims=True), 1e-9)
        ds, da = np.gradient(P, axis=0), np.gradient(P, axis=1)       # (the sheet's own normal steadies the field's in a furrow)
        m = np.cross(da.reshape(-1, 3), ds.reshape(-1, 3))
        m /= np.maximum(np.linalg.norm(m, axis=1, keepdims=True), 1e-9)
        m *= np.sign((m * g).sum(1, keepdims=True) + 1e-9)
        n = g * 0.5 + m * 0.5
        n /= np.maximum(np.linalg.norm(n, axis=1, keepdims=True), 1e-9)
        d = F.sample(flat)
        flat = flat + n * np.maximum(0.0, 0.12 - d)[:, None]
        self.P, self.N = flat.reshape(ns, na, 3), n.reshape(ns, na, 3)

    def at(self, s, a, lift=0.0):
        fs = float(np.clip((s - self.S_[0]) / (self.S_[-1] - self.S_[0]) * (len(self.S_) - 1), 0.0, len(self.S_) - 1.001))
        fa = float(np.clip((a - self.A_[0]) / (self.A_[-1] - self.A_[0]) * (len(self.A_) - 1), 0.0, len(self.A_) - 1.001))
        i, j = int(fs), int(fa)
        u, w = fs - i, fa - j

        def mix(G):
            return (G[i, j] * (1 - u) + G[i + 1, j] * u) * (1 - w) + (G[i, j + 1] * (1 - u) + G[i + 1, j + 1] * u) * w
        n = mix(self.N)
        n = n / max(float(np.linalg.norm(n)), 1e-9)
        return mix(self.P) + n * lift, n

    def sheet(self, name, s0, s1, a0, a1, lo, hi, material, ns=2, na=4):
        """An open sheet lying on the lion from s0..s1, a0..a1, hi px proud of it, its rim turned down to lo."""
        bm = bmesh.new()
        top = [[bm.verts.new(tuple(self.at(s0 + (s1 - s0) * i / ns, a0 + (a1 - a0) * j / na, hi)[0])) for j in range(na + 1)] for i in range(ns + 1)]
        rim = {}

        def low(i, j):
            if (i, j) not in rim:
                rim[(i, j)] = bm.verts.new(tuple(self.at(s0 + (s1 - s0) * i / ns, a0 + (a1 - a0) * j / na, lo)[0]))
            return rim[(i, j)]
        for i in range(ns):
            for j in range(na):
                bm.faces.new((top[i][j], top[i + 1][j], top[i + 1][j + 1], top[i][j + 1]))
        for i in range(ns):
            bm.faces.new((top[i][0], top[i + 1][0], low(i + 1, 0), low(i, 0)))
            bm.faces.new((top[i + 1][na], top[i][na], low(i, na), low(i + 1, na)))
        for j in range(na):
            bm.faces.new((top[0][j + 1], top[0][j], low(0, j), low(0, j + 1)))
            bm.faces.new((top[ns][j], top[ns][j + 1], low(ns, j + 1), low(ns, j)))
        o = new_obj(name, bm, material)
        me = o.data
        mid, nrm = self.at((s0 + s1) / 2, (a0 + a1) / 2, hi)   # (an open shell: its face looks out of the lion)
        big = min((p for p in me.polygons if len(p.vertices) == 4), key=lambda p: (Vector(p.center) - Vector(mid)).length)
        if Vector(big.normal).dot(Vector(nrm)) < 0:
            me.flip_normals()
        return o

    def tongue(self, name, s, w, a0, a1, lo, hi, material, n=5):
        """A banner tail lying on the lion from a0 to a1: w px wide at a0, a point at a1."""
        rings = []
        for k in range(n + 1):
            t = k / n
            a = a0 + (a1 - a0) * t
            hw = max(0.07, w / 2 * (1.0 if t < 0.45 else 1.0 - (t - 0.45) / 0.55))
            (p0, n0), (p1, n1) = self.at(s - hw, a), self.at(s + hw, a)
            rings.append([tuple(p0 + n0 * lo), tuple(p1 + n1 * lo), tuple(p1 + n1 * hi), tuple(p0 + n0 * hi)])
        bm = bmesh.new()
        rings_solid(bm, rings)
        return new_obj(name, bm, material)


def caparison(main, moving, anchors):
    """The saddle-cloth over the lion's hips: the house's colour in a gilt border, a gilt band with three bosses
    along the spine; on either flank a row of three lit amber windows on gilt plates over a gilt sill; pointed
    banner tails with gilt weights hang from its edge over the haunches. The damaged model: its right side's rear
    half is burnt away to rags over the flank's blast hole (two windows, the border and two tails gone with it)."""
    F, R = EB.HERO["body"], EB.HERO["kits"]["rear"]        # (the body before the locks were laid: the mane's last locks lie OVER the cloth)
    C = CLOTH
    s0, s1, a0, lift = C["s0"], C["s1"], C["a0"], C["lift"]
    D = Drape(F, R, s0 - 0.8, s1 + 0.8, a0 + max(C["tail"]) + 4.0, C["zc"], C["start"])
    shade = 0.46 if DAMAGED else 0.9
    out = []
    b = 4.0                                                # the border's width (deg; 1 deg is about 0.27 px)
    if DAMAGED:
        # burnt away: on its right - the player's - side the rear half hangs in rags over the flank's blast hole (a
        # fringe of pointed strips, no border under them); the rest is whole
        st = s0 + (s1 - s0) * 0.52
        out.append(K.house(D.sheet("cloth", st, s1, -a0, a0, -0.3, lift, "HOUSE", ns=4, na=28), shade))
        out.append(K.house(D.sheet("cloth_r", s0, st, -30.0, a0, -0.3, lift, "HOUSE", ns=4, na=18), shade))
        ends = (58.0, 45.0, 38.0, 47.0, 60.0, 50.0)        # (the rags: pointed strips of unequal length, the shortest over the blast hole)
        for k, a_end in enumerate(ends):
            o = D.tongue(f"cloth_rag{k}", s0 + (st - s0) * (k + 0.5) / len(ends), (st - s0) / len(ends) + 0.3, -29.0, -a_end, -0.2, lift - 0.05, "HOUSE", n=5)
            out.append(K.house(o, shade * (0.8 if k % 2 else 1.0)))
        out.append(D.sheet("cloth_hem-1", st - 0.1, s1 + 0.1, -(a0 + 0.5), -(a0 - b), 0.1, lift + 0.26, "em_gilt", ns=4, na=1))
        out.append(D.sheet("cloth_hem1", s0 - 0.1, s1 + 0.1, a0 - b, a0 + 0.5, 0.1, lift + 0.26, "em_gilt", ns=8, na=1))
    else:
        out.append(K.house(D.sheet("cloth", s0, s1, -a0, a0, -0.3, lift, "HOUSE", ns=8, na=28), shade))
    for sg in (() if DAMAGED else (-1, 1)):                # the gilt border along its two hanging edges ...
        out.append(D.sheet(f"cloth_hem{sg}", s0 - 0.1, s1 + 0.1, sg * (a0 - b), sg * (a0 + 0.5), 0.1, lift + 0.26, "em_gilt", ns=8, na=1))
    for k, s in enumerate((s0, s1)):                       # ... and across the back at its two ends
        sa, sb = (s - 0.1, s + 1.05) if k == 0 else (s - 1.05, s + 0.1)
        a_lo = -30.0 if DAMAGED and k == 0 else -a0 + b    # (the torn corner has lost its border)
        out.append(D.sheet(f"cloth_end{k}", sa, sb, a_lo, a0 - b, 0.1, lift + 0.26, "em_gilt", ns=1, na=26))
    # the spine's band: a gilt strip along the back with three bosses
    out.append(D.sheet("cloth_spine", s0 + 1.0, s1 - 1.0, -3.4, 3.4, 0.2, lift + 0.2, "em_gilt", ns=6, na=2))
    for k, f in enumerate((0.2, 0.5, 0.8)):
        p, n = D.at(s0 + (s1 - s0) * f, 0.0, lift + 0.2)
        out.append(HS.revolve(f"cloth_boss{k}", tuple(p), tuple(n), [(0.0, 0.0), (1.15, 0.0), (1.0, 0.3), (0.5, 0.62), (0.0, 0.72)], "em_gilt", 8))
    for sg in (-1, 1):
        # the lit windows: three tall amber panes a side, each on a gilt plate (its frame), a gilt sill under the row
        w0, w1 = sg * C["win"][0], sg * C["win"][1]
        sm, pitch, pw = (s0 + s1) / 2, 3.3, 1.35
        for k in (-1, 0, 1):
            if DAMAGED and sg < 0 and k < 1:               # (the torn side has lost two of its windows)
                continue
            c = sm + k * pitch
            out.append(D.sheet(f"cloth_winfr{sg}{k}", c - pw / 2 - 0.34, c + pw / 2 + 0.34, w0 - sg * 1.3, w1 + sg * 1.3, 0.2, lift + 0.2, "em_gilt", ns=1, na=4))
            out.append(D.sheet(f"cloth_win{sg}{k}", c - pw / 2, c + pw / 2, w0, w1, lift + 0.1, lift + 0.32, "em_window", ns=1, na=4))
        if not (DAMAGED and sg < 0):
            out.append(D.sheet(f"cloth_sill{sg}", sm - pitch - pw / 2 - 0.9, sm + pitch + pw / 2 + 0.9, w1 + sg * 1.5, w1 + sg * 3.1, 0.2, lift + 0.3, "em_gilt", ns=5, na=1))
        # the banner tails
        nt = C["tails"]
        reach = C["tail"][0] if sg > 0 else C["tail"][1]
        for k in range(nt):
            s = s0 + (s1 - s0) * (k + 0.5) / nt
            if DAMAGED and sg < 0 and k < 2:               # (under the rags: gone)
                continue
            torn = DAMAGED and sg < 0 and k == 2
            a_end = sg * (a0 + (reach * 0.3 if torn else reach))
            o = D.tongue(f"cloth_tail{sg}{k}", s, 2.5, sg * (a0 - 0.6), a_end, 0.02, 0.3, "HOUSE", n=4)
            out.append(K.house(o, (0.5 if DAMAGED else 1.0) * (0.92 if k % 2 else 0.74)))
            if not torn:
                p, n = D.at(s, a_end, 0.34)
                out.append(K.ball(f"cloth_weight{sg}{k}", tuple(p), 0.4, "em_gilt", 5))
    main.extend(out)
    p0, _ = D.at(s0, 0.0)
    p1, _ = D.at(s1, 0.0)
    pw, _ = D.at((s0 + s1) / 2, -(C["win"][0] + C["win"][1]) / 2)
    log(f"caparison: over the hips from ({p0[0]:.1f}, {p0[1]:.1f}, {p0[2]:.1f}) to ({p1[0]:.1f}, {p1[1]:.1f}, {p1[2]:.1f}); its right windows at "
        f"({pw[0]:.1f}, {pw[1]:.1f}, {pw[2]:.1f})")


# ------------------------------------------------------------------------------------------------
# The plinth


def plinth(main, moving, anchors):
    """A foot course and a block of marble cut to the lion: a gilt nosing along the block's edge, a house-colour
    band and a gold line round its top, lit amber slots in its riser."""
    out = []
    block, foot = with_way(BLOCK), with_way(offset_poly(BLOCK, FOOT["out"]))
    out.append(prism("plinth_foot", foot, 0.0, FOOT["z"], "em_basalt_dk"))
    out.append(prism("plinth", block, FOOT["z"] - 0.1, BASE, "em_basalt_b"))
    for i in range(len(block)):                            # the nosing (not inside the lion)
        a, b = block[i], block[(i + 1) % len(block)]
        if in_hall(a, b):
            continue
        out.append(beam(f"plinth_nose{i}", (a[0], a[1], BASE - 0.14), (b[0], b[1], BASE - 0.14), 0.36, 0.3, "em_gilt"))
    line = offset_poly(BLOCK, FOOT["out"] - 0.13)          # a dark gold line along the foot course's edge
    for i in range(len(line)):
        a, b = line[i], line[(i + 1) % len(line)]
        for k, (f0, f1) in enumerate(((0.0, (AX - WAY - a[0]) / (b[0] - a[0])), ((AX + WAY - a[0]) / (b[0] - a[0]), 1.0)) if i == 0 else ((0.0, 1.0),)):
            out.append(beam(f"plinth_line{i}_{k}", (a[0] + (b[0] - a[0]) * f0, a[1] + (b[1] - a[1]) * f0, FOOT["z"] - 0.1),
                            (a[0] + (b[0] - a[0]) * f1, a[1] + (b[1] - a[1]) * f1, FOOT["z"] - 0.1), 0.22, 0.18, "em_gold_dk"))
    # the band round its top: the house's colour between the nosing and a gold line (what the lion covers of it is not seen)
    o1, o2, o3 = offset_poly(BLOCK, -0.32), offset_poly(BLOCK, -1.36), offset_poly(BLOCK, -1.7)
    n = len(BLOCK)
    for i in range(n):
        j = (i + 1) % n
        spans = [(0.0, 1.0)]
        if i == 0:                                         # (the south side: broken by the way)
            x0, x1 = o1[0][0], o1[1][0]
            spans = [(0.0, (AX - WAY - 0.5 - x0) / (x1 - x0)), ((AX + WAY + 0.5 - x0) / (x1 - x0), 1.0)]
        for k, (f0, f1) in enumerate(spans):
            def L(P_, f):
                return (P_[i][0] + (P_[j][0] - P_[i][0]) * f, P_[i][1] + (P_[j][1] - P_[i][1]) * f)
            out.append(K.house(prism(f"plinth_band{i}_{k}", [L(o1, f0), L(o1, f1), L(o2, f1), L(o2, f0)], BASE - 0.06, BASE + 0.07, "HOUSE"), 0.5 if DAMAGED else 0.84))
            out.append(prism(f"plinth_inlay{i}_{k}", [L(o2, f0), L(o2, f1), L(o3, f1), L(o3, f0)], BASE - 0.06, BASE + 0.1, "em_gilt"))
    # the lit slots in the block's riser
    nslot = 0
    for i in range(n):
        a, b = BLOCK[i], BLOCK[(i + 1) % n]
        ln = math.hypot(b[0] - a[0], b[1] - a[1])
        if ln < 6.0:
            continue
        e = ((b[0] - a[0]) / ln, (b[1] - a[1]) / ln)
        f = Face(((a[0] + b[0]) / 2, (a[1] + b[1]) / 2), math.degrees(math.atan2(-e[0], e[1])))
        m = max(1, int(round(ln / 9.0)))
        for k in range(m):
            t = (k + 0.5) / m
            x = a[0] + (b[0] - a[0]) * t
            if i == 0 and abs(x - AX) < WAY + 2.6:
                continue
            EB.slit(out, f"slot{i}_{k}", f, ln * (0.5 - t), 1.42, 2.5, 0.86)
            nslot += 1
    for i, (x, y, z, r, h, sq, ang) in enumerate(DRIFTS):   # sand blown against it and against the lion
        if DAMAGED and i == 0:                             # (the broken corner's place: its rubble lies there)
            continue
        drift(out, f"drift{i}", (x, y, (BASE if z is None else z) - 0.05), r, h + 0.05, sq, ang)
    main.extend(out)
    log(f"the plinth: {BASE} px high, x {min(p[0] for p in foot):.2f}..{max(p[0] for p in foot):.2f}, y {min(p[1] for p in foot):.2f}..{max(p[1] for p in foot):.2f}; {nslot} lit slots")


# ------------------------------------------------------------------------------------------------
# The gate in the chest: the gold frame, the lit hall inside the lion, the soldiers' way between the paws


def gate(main, moving, anchors):
    G = GATE
    cx, yf, yb, zl, half = G["x"], G["front"], G["hall_back"], G["lintel"], G["half"]
    inner, _ = EB.open_outlines()                          # (counter-clockwise seen from the south, from its east foot)
    ow = inner[0][0]                                       # the opening's half width
    out = []
    # ---- the hall's casing in the lion's chest (open underneath)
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
    # ---- the gold frame: a plate round the opening (square outside: a spandrel in each splayed corner), studs on it
    fh, ft = FRAME["half"], FRAME["top"]
    outer = [(fh, 0.0), (fh, inner[1][1]), (fh, ft), (-fh, ft), (-fh, inner[4][1]), (-fh, 0.0)]
    bm = bmesh.new()
    rings_solid(bm, [[(cx + xi, yf - 0.6, zi), (cx + xo, yf - 0.6, zo), (cx + xo, yf + 0.3, zo), (cx + xi, yf + 0.3, zi)] for (xi, zi), (xo, zo) in zip(inner, outer)])
    out.append(new_obj("gate_frame", bm, "em_polish"))
    xm = (ow + fh) / 2
    studs = [(s * xm, z) for s in (-1, 1) for z in (2.6, 6.4, 10.2, 14.0, 17.8)] + [(s * x, (inner[2][1] + ft) / 2) for s in (-1, 1) for x in (1.9, 5.0)]
    for i, (dx, z) in enumerate(studs):
        out.append(BC.bolt(f"gate_stud{i}", Vector((cx + dx, yf - 0.6, z)), (0.0, -1.0, 0.0), 0.42, 0.24, "em_gold_dk"))
    # a gold cornice over it: the lion's throat ends on it
    out.append(K.box("gate_cornice0", cx - fh - 0.5, cx + fh + 0.5, yf - 1.05, yf + 0.7, ft - 0.1, ft + 0.5, "em_polish"))
    out.append(K.box("gate_cornice1", cx - fh - 0.25, cx + fh + 0.25, yf - 0.8, yf + 0.7, ft + 0.5, ft + 1.25, "em_gold_dk"))
    for i, s in enumerate((-1, 1)):                        # a house-colour lozenge in each spandrel
        f = Face((cx + s * 6.75, yf - 0.6), 270.0)
        out.append(K.house(lozenge(f"gate_loz{i}", f, 0.0, 0.0, 23.55, 0.7, "HOUSE", 0.14), 0.5 if DAMAGED else 0.9))
    # the keystone: a gold cartouche on the frame's crown, the warm lamp in it
    zk = (inner[2][1] + ft) / 2
    out.append(K.box("gate_key", cx - 1.5, cx + 1.5, yf - 1.3, yf - 0.1, zk - 0.72, zk + 0.6, "em_polish", 0.1))
    lp = (cx, yf - 1.34, zk)
    if DAMAGED:                                            # broken: a dark stub, a shard of its globe; its effect point stays, tiny
        out.append(K.cyl("gate_lamp", (lp[0], lp[1] + 0.2), 0.3, lp[2] - 0.36, lp[2] + 0.1, "em_basalt_dk", 6))
        out.append(beam("gate_lamp_shard", (lp[0] - 0.36, lp[1] - 0.1, lp[2] - 0.28), (lp[0] + 0.1, lp[1] - 0.3, lp[2] + 0.22), 0.28, 0.12, "em_lens"))
    else:
        out.append(K.ball("gate_lamp", lp, 0.5, "lamp", 8))
    anchors.append(("fx_light_0", (lp[0], lp[1] - 0.3, lp[2]), 0.05 if DAMAGED else 1.0))
    # the signal lamps on the jambs (fx_work: they run while the barracks trains)
    for i, s in enumerate((-1, 1)):
        p = (cx + s * xm, yf - 1.02, 21.4)
        out.append(K.box(f"work{i}_socket", p[0] - 0.44, p[0] + 0.44, yf - 0.95, yf - 0.5, p[2] - 0.8, p[2] + 0.8, "em_gold_dk", 0.06))
        out.append(K.ball(f"work{i}_lens", (p[0], yf - 1.0, p[2]), 0.38, "em_lens", 8))
        anchors.append((f"fx_work_{i}", p, 0.8))
    # ---- the soldiers' way: at ground level from the hall out between the paws and over the walkable row (0.25 px
    # thin: infantry get no deck), a gold threshold at the gate, gold thresholds across it between the paws (the
    # "steps": the game needs the way flat), joints, a gold line along either edge
    ys = BLOCK[0][1] - FOOT["out"]
    out.append(K.box("gate_sill", cx - ow, cx + ow, yf - 0.6, yf + 0.5, 0.0, 0.3, "em_trim"))
    out.append(K.box("path", cx - WAY, cx + WAY, G["path_to"], yf - 0.6, 0.0, 0.25, "em_path"))
    for k, y in enumerate((ys + 0.3, ys + 4.3, ys + 8.3)):
        out.append(K.box(f"way_step{k}", cx - WAY + 0.1, cx + WAY - 0.1, y - 0.22, y + 0.22, 0.2, 0.33, "em_trim"))
    for s in (-1, 1):
        xk = cx + s * (WAY + 0.3)
        out.append(K.box(f"kerb{s}", xk - 0.3, xk + 0.3, G["path_to"], ys, 0.0, 0.4, "em_basalt_dk"))
        xg = cx + s * (WAY - 1.5)
        out.append(K.box(f"path_gold{s}", xg - 0.13, xg + 0.13, G["path_to"] + 0.4, ys - 0.3, 0.2, 0.3, "em_trim"))
    nj = max(1, int((ys - G["path_to"]) / 3.6))
    for i in range(1, nj):
        y = ys - (ys - G["path_to"]) * i / nj
        out.append(K.box(f"path_joint{i}", cx - WAY + 0.1, cx + WAY - 0.1, y - 0.07, y + 0.07, 0.2, 0.3, "em_basalt_dk"))
    # ---- the hall's light (the "glow" node): a warm strip under the vault's crown, a tall lit door on the back wall,
    # a sconce on either side wall - all outside the soldiers' way
    import heavy_factory_kit as HF
    zc = inner[2][1]
    lit = [(K.box("glow_hall_strip", cx - 2.6, cx + 2.6, yb - 5.0, yb - 3.4, zc - 0.5, zc - 0.1, "em_hall"), "GLOW_bay", EB.LAMP_RGB, 2.5),
           (K.box("glow_hall_panel", cx - 4.6, cx + 4.6, yb - 0.2, yb + 0.06, 1.6, 15.0, "em_hall"), "GLOW_window", EB.WARM_RGB, 1.2)]
    for s in (-1, 1):
        lit.append((K.box(f"glow_hall_sconce{s}", cx + s * (ow - 0.18), cx + s * (ow + 0.06), yf + 5.0, yf + 7.4, 4.0, 7.6, "em_hall"), "GLOW_window", EB.WARM_RGB, 1.2))
    lit.append((HS.ballast("glow_ballast", (cx, yb + 0.9, 4.0), (0.0, 1.0, 0.0), 6, 0.5, "em_hall"), "GLOW_window", EB.WARM_RGB, 1.2))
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
# By the paws: the braziers, the sentinels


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


def guards(main, moving, anchors):
    """Beside either forepaw: a gold brazier on the plinth's edge, behind it a gilded sentinel on a marble pedestal
    with a gold cap and a house-colour lozenge - life size beside the lion."""
    S = GUARD
    out = []
    near = 1e9
    for i, s in enumerate((-1, 1)):
        bx = AX + s * S["dx"]
        EB.brazier(out, anchors, f"brazier{i}", (bx, S["y"]), BASE - 0.02, f"fx_brazier_{i}", S["k"])
        near = min(near, clear_of_lion(f"brazier {i}", ring_pts((bx, S["y"]), 2.95 * S["k"], BASE + 3.4 * S["k"]) + ring_pts((bx, S["y"]), 1.6 * S["k"], BASE + 1.0), 0.3))
        x, y, zp, k = AX + s * S["sx"], S["sy"], BASE + S["ped"], S["sk"]
        out.append(K.box(f"sent{i}_ped", x - 1.15, x + 1.15, y - 1.0, y + 1.1, BASE - 0.05, zp - 0.3, "em_basalt_dk", 0.05))
        out.append(K.box(f"sent{i}_cap", x - 1.3, x + 1.3, y - 1.15, y + 1.2, zp - 0.3, zp, "em_trim"))
        out.append(K.house(lozenge(f"sent{i}_loz", Face((x, y - 1.0), 270.0), 0.0, 0.0, BASE + (S["ped"] - 0.3) / 2, 0.52, "HOUSE", 0.12), 0.5 if DAMAGED else 0.9))
        sentinel(out, f"sent{i}", x, y, zp, k)
        near = min(near, clear_of_lion(f"sentinel {i}", [(x + dx, y + dy, zp + dz) for dx in (-1.3 * k, 1.3 * k) for dy in (-1.1 * k, 1.0 * k) for dz in (0.5, 4.0 * k, 8.0 * k)], 0.3))
    main.extend(out)
    log(f"guards: the braziers and the sentinels keep {min(near, 99.0):.1f} px clear of the lion")


# ------------------------------------------------------------------------------------------------
# The rear: the service lodge, the hatch, the stores, the masts, the lamp posts


def service(main, moving, anchors):
    out = []
    L = LODGE
    x0, x1, y0, y1, zt = L["x0"], L["x1"], L["y0"], L["y1"], BASE + L["h"]
    out.append(K.box("lodge", x0, x1, y0, y1, BASE - 0.05, zt, "em_basalt_dk", 0.06))
    out.append(K.box("lodge_foot", x0 - 0.2, x1 + 0.2, y0 - 0.2, y1 + 0.2, BASE - 0.05, BASE + 0.6, "em_basalt_b"))
    out.append(K.box("lodge_cap", x0 - 0.25, x1 + 0.25, y0 - 0.25, y1 + 0.25, zt, zt + 0.36, "em_trim"))
    out.append(K.box("lodge_roof", x0 + 0.3, x1 - 0.3, y0 + 0.3, y1 - 0.3, zt + 0.36, zt + 0.6, "em_basalt_b"))
    lamp = BC.door(out, "svc", (L["door"], y0), 270.0, BASE, 2.5, 4.9)
    anchors.append((EB.next_light(), lamp, 0.6))
    fw, fe = Face((x0, (y0 + y1) / 2), 180.0, BASE), Face((x1, (y0 + y1) / 2), 0.0, BASE)
    EB.number(out, fw, -1.7, BASE + 1.9, "01", 1.4, 2.4)
    EB.vent(out, "lodge_vent", fe, 0.0, BASE + 2.2, 1.5, 2.4)
    EB.slit(out, "lodge_win", Face(((x0 + L["door"] - 1.25) / 2 - 0.1, y0), 270.0, BASE), 0.0, BASE + 2.4, 0.6, 2.6)
    EB.fan(out, moving, anchors, FAN, zt + 0.6, 1.4)
    EB.conduit(out, "conduit", [(x0 - 0.1, y0 + 2.8, BASE + 2.4), (x0 - 1.0, y0 + 2.8, BASE + 2.4), (x0 - 1.0, y0 + 2.8, BASE + 0.1)])
    EB.hatch(out, "hatch", HATCH, BASE)
    EB.stores(out, "stores", DRUMS, BASE, 270.0, 2, False)
    near = min(clear_of_lion("the service lodge", [(x, y, BASE + dz) for x in (x0, x1) for y in (y0, y1) for dz in (0.5, 3.0, 6.0)], 1.0),
               clear_of_lion("the hatch", ring_pts(HATCH, 1.9, BASE + 0.6), 0.5),
               clear_of_lion("the drums", ring_pts(DRUMS, 1.2, BASE + 1.2) + ring_pts((DRUMS[0], DRUMS[1] - 2.3), 1.2, BASE + 1.2), 0.5))
    for i, (x, y) in enumerate(LAMPS):
        if DAMAGED and i == 0:
            # the west lamp post: knocked down - the broken tail's end lies where it stood. Its effect point stays
            # at its place, tiny (as the broken gate lamp's); the post lies along the plinth's edge north of it
            anchors.append((EB.next_light(), (x, y, BASE - 0.02 + 4.4 + 0.25), 0.05))
            out.append(beam("lamp0_post", (x - 1.0, y + 3.6, BASE + 0.2), (x - 0.75, y + 7.4, BASE + 0.2), 0.4, 0.4, "em_bronze"))
            out.append(K.cyl("lamp0_cap", (x - 0.7, y + 8.1), 0.4, BASE, BASE + 0.24, "em_trim", 8))
            continue
        near = min(near, clear_of_lion(f"lamp post {i}", ring_pts((x, y), 0.7, BASE + 0.5) + ring_pts((x, y), 0.7, BASE + 4.0), 0.5))
        EB.lamp_post(out, anchors, f"lamp{i}", (x, y), BASE - 0.02, 4.4, EB.next_light())
    for (x, y) in POLE_AT:
        near = min(near, clear_of_lion("a flag mast", [(x + dx, y + dy, BASE + dz) for dx in (-0.8, 0.8) for dy in (-0.8, 0.8) for dz in (0.3, 8.0, 16.0)], 0.6))
        out.append(K.box(f"mast_base{x:.0f}", x - 1.1, x + 1.1, y - 1.1, y + 1.1, BASE - 0.05, BASE + 0.9, "em_basalt_dk", 0.06))
        EB.POLES.append((x, y, BASE + 0.9))
    main.extend(out)
    log(f"the rear: the lodge, the hatch, the drums, the lamp posts and the masts keep {min(near, 99.0):.1f} px clear of the lion")


# ------------------------------------------------------------------------------------------------
# The damaged building's fires


def fires(main, moving, anchors):
    """Where the damaged building burns: the effect points fx_fire_0..2 - on the lower lip of the bite out of the
    mane, at the lower rim of the flank's blast hole and of the knee's. The engine burns a damaged building's fires
    at its model's fx_fire points (render/effects_fire.cpp burnPlace: animated flames, smoke, their light), so both
    models have them at the same places - nothing burns at them while the building is whole -; the damaged model
    has a bed of glowing embers with a coal or two under each (emission: they glow at night too), and its soot is
    drawn round them and in streaks running up from them (FIRES: sculpt_detail, cloth_detail). The rump's hole
    only smokes: soot above it, no fire."""
    out = []
    FIRES[:] = []
    rnd = random.Random(71)
    F = EB.HERO["fields"]["gold"]
    for i, (key, r) in enumerate((("mane", 5.2), ("flank", 5.0), ("knee", 3.6))):
        x, y, z, ex, ey = FIRE_AT[key]
        anchors.append((f"fx_fire_{i}", (x, y, z + 0.5), 1.0))
        FIRES.append((x, y, z, r, ex, ey))
        if DAMAGED:
            q = F.ray((x, y, z + 2.0), (0.0, 0.0, -1.0), 7.0)             # the embers lie on the wound's floor under the point
            zf = float(q[2]) if q is not None else z - 0.5
            out.append(K.lathe(f"embers{i}", (x, y), [(1.25, zf - 0.3), (1.0, zf + 0.26), (0.45, zf + 0.5), (0.03, zf + 0.56)], "em_ember", 7))
            for k in range(2):
                a, d = rnd.uniform(0.0, 6.28), rnd.uniform(0.3, 0.8)
                out.append(K.ball(f"embers{i}_coal{k}", (x + d * math.cos(a), y + d * math.sin(a), zf + 0.46 - 0.15 * d), rnd.uniform(0.34, 0.46), "em_coal", 4))
    if DAMAGED:
        p, to = EB.HERO["holes"]["rump"]
        n = SD.unit(to - p)
        e = SD.unit(np.array((n[0], n[1], 0.0)))
        FIRES.append((float(p[0]), float(p[1]), float(p[2]), 3.0, float(e[0]), float(e[1])))
    main.extend(out)
    log("fire places (fx_fire): " + "; ".join(f"{k} ({q[0]:.1f}, {q[1]:.1f}, {q[2]:.1f})" for k, q in FIRE_AT.items()))


def innards(main, moving, anchors):
    """The damaged model: what shows through its wounds - the lion is a hollow cast with the barracks inside it.
    In every hollow (behind each blast hole, in the bite out of the mane): the cast's skeleton - a dark post, two
    braces crossing before it, one rib broken off short - and deep behind it what is lit inside (dim emission): a
    room's glow low down, two slits over a floor's edge; broken gold lies in the tail's gap."""
    if not DAMAGED:
        return
    out = []

    def bar(name, a, b, w=0.6, mat="steel_dk"):
        out.append(beam(name, tuple(a), tuple(b), w, w, mat))

    def fit(name, c, n, R, back):
        """c = the hollow's middle, n = the way one looks into it, R = its radius, back = how deep its far wall
        lies (in R): what is lit is set on it."""
        c, n = np.asarray(c, np.float64), SD.unit(np.asarray(n, np.float64))
        v = np.array((0.0, 0.0, 1.0)) - n * float(n[2])    # "up" across the way in
        v = SD.unit(v) if np.linalg.norm(v) > 0.2 else SD.unit(np.cross(n, (1.0, 0.0, 0.0)))
        u = np.cross(v, n)

        def q(a, b, d=0.0):
            return c + u * (a * R) + v * (b * R) + n * (d * R)
        # what is lit deep inside: a room's glow low down, two slits over it
        for k, (u0, u1, v0, v1) in enumerate(((-0.62, 0.50, -0.66, -0.14), (-0.56, -0.16, 0.12, 0.30), (0.06, 0.52, 0.18, 0.36))):
            bm = bmesh.new()
            rings_solid(bm, [[tuple(q(a_, b_, back + dn)) for a_, b_ in ((u0, v0), (u1, v0), (u1, v1), (u0, v1))] for dn in (0.0, 0.05)])
            out.append(new_obj(f"lit_{name}_{k}", bm, "em_inlit"))
        bar(f"floor_{name}", q(-0.80, -0.08, back - 0.07), q(0.80, -0.04, back - 0.07), 0.5, "em_core")
        # the skeleton before it: a post, two braces crossing - and one rib broken off short
        bar(f"rib_{name}_p", q(-0.30, -0.96, 0.02), q(-0.36, 0.96, 0.08), 0.7)
        bar(f"rib_{name}_a", q(-0.92, -0.70, 0.14), q(0.88, 0.62, 0.08), 0.56)
        bar(f"rib_{name}_b", q(-0.88, 0.66, 0.22), q(0.92, -0.76, 0.16), 0.5)
        bar(f"rib_{name}_x", q(0.70, -0.86, -0.06), q(0.46, 0.10, -0.40), 0.6)           # broken off short: its end stands towards the wound

    for name, r, deep, pocket in LG.HOLES:
        p, to = EB.HERO["holes"][name]
        n = SD.unit(to - p)
        fit(name, p + n * (deep - 0.30 * pocket), n, 0.95 * pocket, 0.90)
    FQ = EB.HERO["kits"]["fore"]
    c, n, R = LG.BITE_VIEW
    fit("bite", FQ.P(*c), FQ.V(*n), R, 0.66)
    g = EB.HERO.get("tail_gap")                            # what is left of the tail's missing piece
    if g is not None:
        rnd = random.Random(53)
        for k in range(3):
            a, d = rnd.uniform(0.0, 6.28), rnd.uniform(0.2, 1.5)
            sz = rnd.uniform(0.5, 0.9)
            out.append(K.box(f"tail_bit{k}", g[0] + d * math.cos(a) - sz, g[0] + d * math.cos(a) + sz, g[1] + d * math.sin(a) - 0.7 * sz, g[1] + d * math.sin(a) + 0.7 * sz,
                             BASE, BASE + 0.9 * sz, "em_gilt"))
    main.extend(out)


# ------------------------------------------------------------------------------------------------
# The damaged variant (--damaged): where it burnt, what lies about. The kit's wreck() and damage() read these (no
# slab of this building is a stone of its own: nothing springs out of its seat).

EB.SCORCH = ((-23.8, -11.4, 1.5, 7.5), (25.0, 33.0, BASE + 3.0, 6.0), (AX + 7.5, -3.2, 15.0, 5.0), (26.0, 2.0, BASE, 5.5), (12.0, -19.0, 0.2, 5.0), (-19.0, 36.0, BASE, 4.5),
             (AX - 8.0, -3.2, 6.0, 4.0))
EB.SPRUNG, EB.GONE = (), ()
EB.RUBBLE = ((-24.9, -12.6, 0.0, 1.7, "em_basalt_b"), (-22.3, -13.6, 0.0, 1.3, "em_basalt_a"), (-26.8, -10.4, 0.0, 1.2, "em_basalt_d"), (-22.9, -12.0, 0.0, 0.8, "em_basalt_dk"),
             (-20.6, -12.9, BASE, 0.7, "em_basalt_b"),
             (27.6, 4.6, BASE, 1.1, "em_basalt_b"), (26.7, 1.2, BASE, 0.8, "em_basalt_d"), (13.0, 30.2, BASE, 1.3, "em_basalt_a"), (16.8, 27.6, BASE, 0.9, "em_basalt_b"),
             (-20.2, 35.2, BASE, 1.0, "em_basalt_d"), (-28.6, 34.0, 0.0, 1.0, "em_basalt_a"), (-26.4, 31.6, 0.0, 0.7, "em_basalt_d"),
             # broken gold: what fell out of the mane and the flank
             (-11.6, -1.4, BASE, 1.0, "em_gilt"), (-11.9, -8.6, BASE, 1.3, "em_gilt"), (-16.9, -9.6, BASE, 1.5, "em_gilt"), (-18.6, -12.4, BASE, 0.9, "em_gilt"),
             (-17.4, -13.2, BASE, 0.7, "em_gold_dk"), (-25.9, 1.6, BASE, 1.2, "em_gilt"), (-26.2, 5.4, BASE, 0.8, "em_gold_dk"), (-26.0, 12.6, BASE, 1.0, "em_gilt"),
             (-29.0, 3.0, 0.0, 1.1, "em_gilt"), (-29.2, -2.6, 0.0, 0.8, "em_gold_dk"),
             (1.2, -17.6, 0.25, 0.3, "em_basalt_dk"), (11.6, -20.4, 0.25, 0.3, "em_basalt_b"), (2.6, -24.0, 0.25, 0.3, "em_basalt_d"))


# ------------------------------------------------------------------------------------------------
# The lion's gold: its broad tones in the material (over building_common's shared layers, under the kit's dust and
# sand); its fine age - the grooves, the crests - from the distance field, after the bake (sculpt_detail)


def lion_gold(T, name, ctx, cur, rough_s, metal_s, W):
    """Gold on a sculpt that stands in the dunes, the broad part: MATT - sand has scoured it, there is no mirror in
    it -; wide, soft clouds of a duller gold; a dark yellow brown on what faces down and, in a long gradient, towards
    the plinth; a low, ragged bank of sand against its foot. (Nothing small and patchy, nothing from the mesh's
    occlusion - on a smooth haunch or a tail that reads as blotches; the hollows, the dust and what is polished come
    from the sculpt's field: sculpt_detail.)"""
    k = min(1.0, W / 2.0)
    remap, mix, mixf, mul, noise, op = T.remap, T.mix, T.mixf, T.mul, T.noise, T.op
    z, nz = ctx["pos"].outputs["Z"], ctx["nrm"].outputs["Z"]
    cloud = mul(remap(noise(1.7, 2.0, offset=85.0), 0.34, 0.66, 0.0, 1.0), 0.45 * k)
    cur = mix(cloud, cur, T.rgb(G_CLOUD))
    rough_s = mixf(cloud, rough_s, 0.60)
    under = remap(nz, 0.10, -0.70, 0.0, 1.0)
    cur = mix(mul(under, 0.60 * k), cur, T.rgb(G_SHADE))
    rough_s = mixf(mul(under, 0.7), rough_s, 0.66)
    low = remap(z, (BASE + 11.0) * PX, (BASE + 0.5) * PX, 0.0, 1.0)      # ... and towards the plinth, where the sand scours it dull
    cur = mix(mul(low, 0.20 * k), cur, T.rgb(G_SHADE))
    rough_s = mixf(mul(low, 0.5), rough_s, 0.62)
    top = remap(noise(2.1, 2.0, offset=107.0), 0.30, 0.70, 0.3 * PX, 1.5 * PX)            # how high the sand stands against it here
    mr = T.nodes.new("ShaderNodeMapRange")
    T.links.new(z, mr.inputs["Value"])
    T.links.new(T.opf("ADD", top, BASE * PX), mr.inputs["From Min"])
    T.links.new(T.opf("ADD", T.opf("SUBTRACT", top, 1.0 * PX), BASE * PX), mr.inputs["From Max"])
    mr.inputs["To Min"].default_value = 0.0
    mr.inputs["To Max"].default_value = 1.0
    bank = mul(mul(mr.outputs[0], remap(noise(8.0, 3.0, offset=109.0), 0.22, 0.60, 0.5, 1.0)), 0.55 * k)
    cur = mix(bank, cur, T.rgb(G_DUST))
    rough_s = mixf(bank, rough_s, 0.95)
    metal_s = mixf(bank, metal_s, 0.0)
    rough_s = op("ADD", rough_s, remap(noise(60.0, 2.0, mapping=(1.0, 1.0, 0.08), offset=83.0), 0.3, 0.7, -0.04, 0.06))
    return cur, rough_s, metal_s


def gilt(T, name, ctx, cur, rough_s, metal_s, W, bright=False):
    """Small gilded parts. bright (the gate's frame, the claws): gilding that hands keep polished - a little brown
    in its tightest corners, a dull cloud here and there, its edges rubbed bright. Else (the caparison's borders,
    the sentinels, the bands' edges, the plinth's nosing) it is as old as the lion: browner in its corners, duller
    clouds, only its edges a little brighter; the kit's dust lies on it."""
    k = min(1.0, W / 2.0)
    remap, mix, mixf, mul, noise = T.remap, T.mix, T.mixf, T.mul, T.noise
    tight = EB.hollows(T, 0.022, 0.40, 0.85)
    cur = mix(mul(tight, (0.55 if bright else 0.72) * k), cur, T.rgb(G_SHADE))
    rough_s = mixf(mul(tight, 0.6), rough_s, 0.62)
    cloud = mul(remap(noise(6.0, 3.0, offset=85.0), 0.42, 0.68, 0.0, 1.0), (0.25 if bright else 0.45) * k)
    cur = mix(cloud, cur, T.rgb(G_CLOUD))
    crest = mul(EB.edges(T, 0.016), remap(noise(15.0, 3.0, offset=87.0), 0.25, 0.7, 0.5, 1.0))
    cur = mix(mul(crest, (0.7 if bright else 0.45) * k), cur, T.rgb(G_WORN if bright else G_RUBBED))
    rough_s = mixf(mul(crest, 0.8), rough_s, 0.18 if bright else 0.34)
    return cur, rough_s, metal_s


def surface_extra(T, name, kind, ctx, cur, rough_s, metal_s, W):
    if name != "em_gold" and kind not in ("gilt", "polish"):
        return EB.surface_extra(T, name, kind, ctx, cur, rough_s, metal_s, W)
    if name == "em_gold":
        cur, rough_s, metal_s = lion_gold(T, name, ctx, cur, rough_s, metal_s, W)
    else:
        cur, rough_s, metal_s = gilt(T, name, ctx, cur, rough_s, metal_s, W, bright=kind == "polish")
    cur, rough_s, metal_s = EB.dust_and_sand(T, name, kind, ctx, cur, rough_s, metal_s, W)
    if DAMAGED and name != "em_gold":
        # the kit's burns on the small gilding, WITHOUT its "chipped gold" (flecks of dark core round every burn: on
        # this building they were the "black dots" of round 3). The lion's own burns are laid in sculpt_detail.
        cur, rough_s, metal_s = EB.damage(T, name, "gilt", ctx, cur, rough_s, metal_s)
    return cur, rough_s, metal_s


# ---- the bake: on the lion the normal map and the gold's fine age come from the sculpt's distance field

if not hasattr(RK, "_el_aux0"):      # (several runs in one Blender: wrap the originals once)
    RK._el_aux0 = RK.aux_sockets
if not hasattr(RK, "_el_compose0"):
    RK._el_compose0 = RK.compose


def aux_sockets(pr, mat_id, bevel_r):
    RK._el_aux0(pr, mat_id, bevel_r)
    MAT_ID[pr["mat"].name.split(".")[0]] = mat_id


def _noise(P, cell, salt):
    """Value noise 0..1 at the points P (N, 3)."""
    q = P / cell
    i0 = np.floor(q).astype(np.int64)
    f = q - i0
    u = f * f * (3 - 2 * f)
    acc = np.zeros(len(P), np.float64)
    for dx in (0, 1):
        for dy in (0, 1):
            for dz in (0, 1):
                w = (u[:, 0] if dx else 1 - u[:, 0]) * (u[:, 1] if dy else 1 - u[:, 1]) * (u[:, 2] if dz else 1 - u[:, 2])
                acc += w * RK._hash(i0[:, 0] + dx, i0[:, 1] + dy, i0[:, 2] + dz, np.full(len(P), salt, np.int64))
    return acc


def _noise1(t, salt):
    """Value noise of one number (0..1)."""
    i = np.floor(t)
    f = t - i
    f = f * f * (3.0 - 2.0 * f)

    def h(n):
        v = np.sin(n * 127.1 + salt * 311.7) * 43758.5453
        return v - np.floor(v)
    return h(i) * (1.0 - f) + h(i + 1.0) * f


def _burns(P, points, fires=(), breaks=()):
    """How burnt the points P are by the damaged model's scorch `points` (x, y, z, radius): (the burn, its sooty
    heart), each 0..1 - a halo that fades out smoothly, its edge wandering a little (no blots). breaks: the
    same for the lion's own wounds (SCORCH_HERO), burnt harder - a wound's rim lies about 0.4 radii out: soot
    black to just beyond it, burnt brown to the radius. fires (x, y, z,
    radius, and the level way into the body there): from each of them soot runs UP the surface in STREAKS - what
    the smoke has blackened above the flames -, 5.5 radii high, a little wider as it rises. A streak is a band of
    one place ACROSS the fire (seen from before it), so it follows the surface as that leans back into the body."""
    burn, soot = np.zeros(len(P)), np.zeros(len(P))
    rag = _noise(P, 1.7, 231) - 0.5
    lobe = _noise(P, 5.0, 237) - 0.5

    def smooth(t):
        t = np.clip(t, 0.0, 1.0)
        return t * t * (3.0 - 2.0 * t)
    for k, group in enumerate((points, breaks)):
        b1, b0, s1, s0 = ((1.0, 0.45, 0.62, 0.22), (1.2, 0.8, 0.9, 0.55))[k]         # (in radii: where the burn and the soot end, and where they are full)
        for (x, y, z, r) in group:
            d = np.linalg.norm(P - np.array((x, y, z)), axis=1) + lobe * (0.22 * r) + rag * (0.05 * r)
            burn = np.maximum(burn, smooth((b1 * r - d) / ((b1 - b0) * r)))
            soot = np.maximum(soot, smooth((s1 * r - d) / ((s1 - s0) * r)))
    for k, (x, y, z, r, ex, ey) in enumerate(fires):
        dz = P[:, 2] - z
        ox, oy = P[:, 0] - x, P[:, 1] - y
        along, across = ox * ex + oy * ey, -ox * ey + oy * ex
        streak = 0.18 + 0.82 * _step(_noise1(across / 0.8 + 0.10 * dz, 7.0 + k), 0.30, 0.60)
        wide = r * (0.42 + 0.08 * np.clip(dz / r, 0.0, 5.5))
        col = np.clip(1.0 - (np.abs(across) + lobe * (0.16 * r)) / wide, 0.0, 1.0)
        reach = _step(along, -1.0 * r, -0.45 * r) * (1.0 - _step(along, 0.9 * r + 0.9 * dz, 1.7 * r + 0.9 * dz))       # (not the body's far side)
        rise = np.clip(1.0 - dz / (5.5 * r), 0.0, 1.0) ** 0.8 * (dz > -0.35 * r)
        plume = col ** 0.6 * reach * rise * streak
        burn = np.maximum(burn, np.clip(1.8 * plume, 0.0, 1.0))
        soot = np.maximum(soot, 0.95 * plume)
    return burn, soot


def _lin(c):
    """A palette colour (sRGB) as linear RGB."""
    return RK.srgb_to_lin(np.asarray(c, np.float64))


def _step(v, lo, hi):
    t = np.clip((v - lo) / (hi - lo), 0.0, 1.0)
    return t * t * (3.0 - 2.0 * t)


def sculpt_detail(maps, base):
    """At every texel of the lion: (1) the normal the map is made of is the relief field's gradient at that place on
    the sculpt - the locks' strands, which the mesh does not have; (2) the gold's age and its dust from the field's
    shape there:
      * a strand's groove browner; brown grime in a large hollow (under the chin, between the legs); nearly black
        between two locks, in a cleft, round an eye;
      * DUST - pale, matt, no metal - on what faces up (the back, the paws, the crown, the locks' upper sides: in
        broad soft patches, the wind sweeps it), settled in what is sheltered but not shut (the hollows beside the
        locks, the strands' grooves that face up), a breath of it everywhere; none in the deepest gaps (they stay dark);
      * every crest a little brighter than the old gold round it, and POLISHED only where it is touched and catches
        the sun: the brows, the nose's bridge and its pad (the gate's frame and the claws are polished parts)."""
    F, gid = EB.HERO.get("relief"), MAT_ID.get("em_gold")
    if F is None or gid is None:
        return
    sel = maps["id"] == gid
    if not sel.any():
        return
    E3 = np.eye(3)

    def grad(Q, e):
        g = np.stack([F.sample(Q + E3[a] * e) - F.sample(Q - E3[a] * e) for a in range(3)], 1)
        return g / np.maximum(np.linalg.norm(g, axis=1, keepdims=True), 1e-9)

    def lap(Q, e):                                         # the surface's bend at the scale e (1 / px): + on a crest, - in a groove
        return (sum(F.sample(Q + E3[a] * e) + F.sample(Q - E3[a] * e) for a in range(3)) - 6.0 * F.sample(Q)) / (e * e)
    P = maps["pos"][sel].astype(np.float64) / PX
    N = maps["nrm"][sel].astype(np.float64)
    N /= np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
    d0 = F.sample(P)
    near = np.abs(d0) < 1.6                                 # (a texel of the bake's margin may lie off the sculpt)
    for lim in (1.6, 0.6):                                  # from the mesh onto the relief's own surface
        P = P - grad(P, F.h) * np.clip(F.sample(P), -lim, lim)[:, None]
    g = grad(P, 0.7 * F.h)
    ok = near & ((g * N).sum(1) > 0.1)
    bev = maps["bev"][sel]
    bev[ok] = g[ok]
    maps["bev"][sel] = bev
    fine = np.clip(lap(P, 1.4 * F.h) / 1.6, -1.0, 1.0)      # the strands: + ridge, - groove
    crown = np.clip(lap(P, 4.5 * F.h) / 0.45, 0.0, 1.0)

    def hollow(r):                                         # 1 where the sculpt closes in within r px over the surface
        return np.clip(1.0 - F.sample(P + g * r) / r, 0.0, 1.0)
    h14 = hollow(1.4)
    gap, big = _step(h14, 0.30, 0.78), _step(hollow(4.0), 0.36, 0.86)
    up = np.clip(g[:, 2], 0.0, 1.0)
    groove, ridge = np.maximum(0.0, -fine), np.maximum(0.0, fine)
    n1, n2, n3 = _noise(P, 2.4, 211), _noise(P, 0.9, 223), _noise(P, 7.0, 241)
    # the dust
    lie = _step(up, 0.50, 0.94) * (0.16 + 0.84 * _step(n3, 0.30, 0.64))       # (in patches: between them the gold shows through a thin veil)
    lie = lie * (0.55 + 0.45 * _step(P[:, 2] - BASE, 4.0, 12.0))              # (less on what lies low - the paws' tops: no white socks)
    shelter = _step(h14, 0.08, 0.36) * (1.0 - _step(h14, 0.74, 0.96)) * (0.45 + 0.55 * up)       # the valleys between the locks, the folds
    dust = np.clip(0.10 + 0.88 * lie + 0.95 * shelter + 0.52 * groove * up, 0.0, 0.92) * (1.0 - 0.72 * gap) * (0.80 + 0.20 * n2)
    # what is polished: round the brows, along the nose's bridge, on its pad
    H = EB.HERO["kits"]["head"]
    spot = np.zeros(len(P))
    for c, r in ((H.P(7.6, 3.3, 2.0), 3.0), (H.P(7.6, -3.3, 2.0), 3.0), (H.P(10.5, 0.0, 1.2), 3.2), (H.P(13.4, 0.0, 0.0), 3.0), (H.P(16.0, 0.0, -1.3), 2.8)):
        spot = np.maximum(spot, np.exp(-(np.linalg.norm(P - np.asarray(c), axis=1) / (r * H.s)) ** 2))
    crest = np.clip(0.6 * ridge + crown, 0.0, 1.0)
    rub = 0.38 * crest * (1.0 - gap) * (1.0 - 0.5 * big) * (0.6 + 0.4 * n1)
    pol = np.clip((spot - 0.18) / 0.82, 0.0, 1.0) * (0.26 + 0.50 * crest + 0.20 * up)
    pol = np.clip(pol, 0.0, 0.74) * (1.0 - gap)
    face = np.exp(-(np.linalg.norm(P - np.asarray(H.P(9.0, 0.0, -1.0)), axis=1) / (10.5 * H.s)) ** 2)      # (the face is kept readable: half the dust)
    dust = dust * (1.0 - 0.9 * pol) * (1.0 - 0.5 * rub) * (1.0 - 0.38 * face)
    burn, soot = _burns(P, EB.SCORCH, FIRES, EB.SCORCH_HERO) if DAMAGED else (np.zeros(len(P)), np.zeros(len(P)))
    # the damaged model's wounds: a face that lies on one of the solids broken out of the sculpt is BROKEN - the
    # cast's fresh, bright fracture where it lies in the shell (within about 2 px of the old surface), the dark inside
    # of the hollow cast deeper in; a crack is dark all the way, with a thin bright lip
    fresh, inner = np.zeros(len(P)), np.zeros(len(P))
    cuts, cracks, whole = EB.HERO.get("wounds") or (), EB.HERO.get("cracks") or (), EB.HERO.get("whole")
    if DAMAGED and cuts and whole is not None:
        X, Y, Z = (P[:, a].astype(np.float32) for a in range(3))

        def how_far(shapes):                                                   # every texel's distance to the nearest of the solids (px; 9 = far)
            wd = np.full(len(P), 9.0, np.float32)
            for sh in shapes:
                lo_, hi_ = sh.bounds()
                m = np.all((P >= np.asarray(lo_) - 1.2) & (P <= np.asarray(hi_) + 1.2), axis=1)
                if m.any():
                    wd[m] = np.minimum(wd[m], np.asarray(sh.dist(X[m], Y[m], Z[m]), np.float32))
            return wd
        cut = np.clip(1.0 - how_far(cuts) / 0.55, 0.0, 1.0)
        deep = _step(-whole.sample(P), 0.9, 2.4)
        fresh, inner = cut * (1.0 - deep) * (0.75 + 0.25 * n2), cut * deep
        if cracks:
            wc = how_far(cracks)
            dark = np.clip((0.06 - wc) / 0.22, 0.0, 1.0)                       # inside the crack
            lip = np.clip(1.0 - np.abs(wc - 0.26) / 0.22, 0.0, 1.0)            # ... and along its edges
            inner = np.maximum(inner, dark)
            fresh = np.maximum(fresh * (1.0 - dark), 0.7 * lip * (1.0 - dark))
            cut = np.maximum(cut, np.maximum(dark, 0.6 * lip))
        dust, rub, pol = dust * (1.0 - cut), rub * (1.0 - cut), pol * (1.0 - cut)
        burn, soot = burn * (1.0 - 0.55 * fresh), soot * (1.0 - 0.7 * fresh)
    #    colour      how much                                   roughness  metal
    w = [(G_TARNISH, 0.55 * groove * (1.0 - gap), 0.66, None),
         (G_TARNISH, 0.62 * big * (0.7 + 0.3 * n1), 0.70, 0.8),
         (G_PATINA, 0.90 * gap * (0.82 + 0.18 * n2) * (1.0 - 0.45 * shelter), 0.80, 0.55),
         (G_RUBBED, rub * (1.0 - burn), 0.40, 0.95),
         (G_DUST, dust, 0.93, 0.0),
         (G_WORN, pol * (1.0 - burn), 0.22, 1.0),
         (G_FRESH, 0.92 * fresh, 0.50, 1.0), (G_INNER, 0.95 * inner, 0.90, 0.3),
         (EB.BURNT, 0.86 * burn, 0.95, 0.3), (EB.SOOT_RGB, 0.96 * soot, 0.95, 0.05)]       # (mixed in linear light: less would leave the gold shining through)
    col = RK.srgb_to_lin(base["color"][sel].astype(np.float64))
    r, m = base["rough"][sel].astype(np.float64), base["metal"][sel].astype(np.float64)
    for rgb, k, rough, metal in w:
        k = np.where(near, k, 0.0)
        col = col + (_lin(rgb) - col) * k[:, None]
        r = r + (rough - r) * k
        if metal is not None:
            m = m + (metal - m) * k
    base["color"][sel] = RK.lin_to_srgb(np.clip(col, 0.0, 1.0)).astype(base["color"].dtype)
    base["rough"][sel], base["metal"][sel] = r.astype(base["rough"].dtype), m.astype(base["metal"].dtype)
    log(f"  the lion's texels: {int(sel.sum())} ({100.0 * sel.mean():.0f} % of the atlas), the relief's normal on {100.0 * ok.mean():.0f} % of them; "
        f"strand grooves {groove.mean():.3f}, gaps {gap.mean():.3f}, hollows {big.mean():.3f}, dust {dust.mean():.3f}, rubbed {rub.mean():.3f}, polished {pol.mean():.3f}")


def cloth_detail(maps, base, house_ids):
    """The house's colour on this building is cloth and old lacquer (the caparison, the bands, the flags): matt, and
    at its full strength but for DUST along what faces up (the caparison's top along the spine; less of it on the
    plinth's band) and a few small WORN patches, duller and browner. -> how much of the house's tint is left at
    every texel (for the house mask: dust and wear are not tinted). The damaged model: soot round its burns."""
    sel = np.isin(maps["id"], list(house_ids))
    HOUSE_DUST.clear()
    if not sel.any():
        return
    P = maps["pos"][sel].astype(np.float64) / PX
    N = maps["nrm"][sel].astype(np.float64)
    N /= np.maximum(np.linalg.norm(N, axis=1, keepdims=True), 1e-9)
    up = np.clip(N[:, 2], 0.0, 1.0)
    n1, n2, n3 = _noise(P, 5.5, 251), _noise(P, 1.5, 253), _noise(P, 2.6, 257)
    high = 0.55 + 0.45 * _step(P[:, 2] - BASE, 3.0, 14.0)                 # (the plinth's band lies low: it keeps more of its colour)
    dust = np.clip(_step(up, 0.78, 0.98) * (0.14 + 0.46 * _step(n1, 0.40, 0.72)) * high, 0.0, 0.60) * (0.85 + 0.15 * n2)
    worn = 0.42 * _step(n3, 0.70, 0.86)                                    # a few small patches
    col = RK.srgb_to_lin(base["color"][sel].astype(np.float64))
    lum = col @ np.array((0.2126, 0.7152, 0.0722))
    dull = np.clip(lum[:, None] * np.array((0.84, 0.76, 0.64)), 0.0, 1.0)
    col = col + (dull - col) * worn[:, None]
    col = col + (_lin(G_DUST) - col) * dust[:, None]
    r = base["rough"][sel].astype(np.float64)
    r = np.maximum(r, 0.66)
    r = r + (0.93 - r) * dust
    keep = (1.0 - 0.92 * dust) * (1.0 - 0.6 * worn)
    if DAMAGED:
        burn, soot = _burns(P, EB.SCORCH, FIRES, EB.SCORCH_HERO)
        col = col + (_lin(EB.BURNT) - col) * (0.80 * burn)[:, None]
        col = col + (_lin(EB.SOOT_RGB) - col) * (0.90 * soot)[:, None]
        r = r + (0.95 - r) * burn
        keep = keep * (1.0 - 0.9 * burn)
    base["color"][sel] = RK.lin_to_srgb(np.clip(col, 0.0, 1.0)).astype(base["color"].dtype)
    base["rough"][sel] = r.astype(base["rough"].dtype)
    HOUSE_DUST.update(sel=sel, keep=keep)
    log(f"  the house's colour: {int(sel.sum())} texels, dust {dust.mean():.3f}, worn {worn.mean():.3f}; {100.0 * keep.mean():.0f} % of its tint is left")


def compose(maps, base, kinds, house_ids, house_col, det):
    sculpt_detail(maps, base)
    cloth_detail(maps, base, house_ids)
    albedo, orm, nrm, stats = RK._el_compose0(maps, base, kinds, house_ids, house_col, det)
    if HOUSE_DUST:                                         # the house mask: what dust covers and what has faded is not tinted
        a = orm[..., 3]
        a[HOUSE_DUST["sel"]] = a[HOUSE_DUST["sel"]] * HOUSE_DUST["keep"]
        stats["house"] = float(a.mean())
    return albedo, orm, nrm, stats


RK.aux_sockets, RK.compose = aux_sockets, compose

# ---- the unwrap: the sculpt's crumbs joined to the islands beside them


def join_crumbs(o, small=10):
    """The lion's faces after their own projection: a thinned sculpt has hundreds of crumbs - a face or a few whose
    normal looks another way than its neighbours' - and each is an island of its own (a speck in the bake, a share
    of the atlas lost to its margin). Every crumb is unfolded about the edge it shares with an island that is not
    one (and then the crumbs beside it, and so on): it lies beside that island's face, in its scale. -> (islands
    before, crumbs' faces joined, islands after)."""
    me = o.data
    gold = {i for i, m in enumerate(me.materials) if m is not None and m.name.split(".")[0] == "em_gold"}
    bm = bmesh.new()
    bm.from_mesh(me)
    uv = bm.loops.layers.uv.active
    bm.faces.ensure_lookup_table()
    faces = [f for f in bm.faces if f.material_index in gold]
    if not faces:
        bm.free()
        return 0, 0, 0
    on = {f.index for f in faces}
    parent = {f.index: f.index for f in faces}

    def find(a):
        while parent[a] != a:
            parent[a] = parent[parent[a]]
            a = parent[a]
        return a

    def loop_of(f, v):
        return next(l for l in f.loops if l.vert is v)

    def joined(f, g, e):                                   # the two faces' UVs agree along their edge
        return all((loop_of(f, v)[uv].uv - loop_of(g, v)[uv].uv).length < 1e-5 for v in e.verts)

    def islands():
        for k in parent:
            parent[k] = k
        for f in faces:
            for e in f.edges:
                for g in e.link_faces:
                    if g.index > f.index and g.index in on and joined(f, g, e):
                        ra, rb = find(f.index), find(g.index)
                        if ra != rb:
                            parent[ra] = rb
        size = {}
        for f in faces:
            r = find(f.index)
            size[r] = size.get(r, 0) + 1
        return size
    size = islands()
    n0 = len(size)
    done = {f.index for f in faces if size[find(f.index)] > small}
    front = [f for f in faces if f.index in done]
    moved = 0
    while front:
        nxt = []
        for g in front:
            for e in g.edges:
                for f in e.link_faces:
                    if f.index in done or f.index not in on or len(f.verts) != 3 or len(g.verts) != 3:
                        continue
                    a, b = e.verts
                    c = next(v for v in f.verts if v is not a and v is not b)
                    cg = next(v for v in g.verts if v is not a and v is not b)
                    ua, ub, ug = loop_of(g, a)[uv].uv.copy(), loop_of(g, b)[uv].uv.copy(), loop_of(g, cg)[uv].uv.copy()
                    ed, eu = b.co - a.co, ub - ua
                    if ed.length < 1e-9 or eu.length < 1e-12:
                        continue
                    k = eu.length / ed.length              # the island's scale along this edge
                    t = (c.co - a.co).dot(ed) / ed.length_squared
                    h = ((c.co - a.co) - ed * t).length * k
                    nu = Vector((-eu.y, eu.x)) / eu.length
                    if (ug - ua).dot(nu) > 0:               # (the crumb lies on the other side of the edge than the island's face)
                        nu = -nu
                    loop_of(f, a)[uv].uv, loop_of(f, b)[uv].uv, loop_of(f, c)[uv].uv = ua, ub, ua + eu * t + nu * h
                    done.add(f.index)
                    nxt.append(f)
                    moved += 1
        front = nxt
    n1 = len(islands())
    bm.to_mesh(me)
    bm.free()
    return n0, moved, n1


def uv_unwrap(objs, margin=0.003):
    """The kit's unwrap (combat_tank_v3's, with a second, flatter projection for the sculpt), and between that
    projection and the packing the sculpt's crumbs are joined to the islands beside them (join_crumbs)."""
    bpy.ops.object.select_all(action="DESELECT")
    for o in objs:
        o.select_set(True)
    bpy.context.view_layer.objects.active = objs[0]
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.smart_project(angle_limit=math.radians(60), island_margin=margin, scale_to_bounds=False)
    bpy.ops.mesh.select_mode(type="FACE")
    bpy.ops.mesh.select_all(action="DESELECT")
    bpy.ops.object.mode_set(mode="OBJECT")
    n = 0
    for o in objs:
        me = o.data
        idx = {i for i, m in enumerate(me.materials) if m is not None and m.name.split(".")[0] == "em_gold"}
        for p in me.polygons:
            p.select = p.material_index in idx
            n += p.select
    if n:
        bpy.ops.object.mode_set(mode="EDIT")
        bpy.ops.uv.smart_project(angle_limit=math.radians(86), island_margin=margin, scale_to_bounds=False)
        bpy.ops.object.mode_set(mode="OBJECT")
        for o in objs:
            n0, moved, n1 = join_crumbs(o)
            if n0:
                log(f"  unwrap: the sculpt's {n} faces in their own projection: {n0} islands; {moved} crumbs' faces joined to the island beside them: {n1} islands")
    for o in objs:
        me = o.data
        uvl = me.uv_layers.active.data
        for poly in me.polygons:
            k = V3.UV_SCALE.get(me.materials[poly.material_index].name, 1.0)
            if k != 1.0:
                for li in poly.loop_indices:
                    uvl[li].uv = uvl[li].uv * k
    bpy.ops.object.mode_set(mode="EDIT")
    bpy.ops.mesh.select_all(action="SELECT")
    bpy.ops.uv.pack_islands(margin=margin, rotate=True, scale=True)
    bpy.ops.object.mode_set(mode="OBJECT")


V3.uv_unwrap = uv_unwrap

# ---- the sculpt's shading: the field's own normals


def sculpt_normals(o):
    """The lion's shading normals are the distance field's gradient at its vertices - not the thinned mesh's.
    (finish_node's normals - sharp over 32 deg, weighted - are for built parts: on a thinned sculpt they scatter
    hard edges.) The other parts' normals stay as they are."""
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
    e = 1.6 * F.h                                           # (a little broader than the texels' normal: the map carries the fine relief)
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

PREVIEW_VIEWS = ((-70, 28, 4.6, (0.0, 0.4, 0.8)), (-120, 26, 4.8, (-0.1, 0.4, 0.8)), (-90, 45, 6.2, (0.0, 0.45, 0.75)),
                 (-104, 16, 2.3, (0.2, -0.2, 1.3)), (-150, 22, 2.6, (0.1, 0.0, 1.2)), (-90, 45, 3.0, (0.2, -0.1, 1.2)), (150, 28, 4.8, (-0.1, 0.8, 0.8)))
REVIEW = dict(dist=8.2, target=(0.0, 0.4, 0.8),
              closeups=[("closeup_front", -105, 24, 4.4, 70, (0.2, 0.0, 1.0)), ("closeup_game", -90, 45, 6.0, 60, (0.0, 0.5, 0.7))])

PARTS = [("lion", hero), ("caparison", caparison), ("plinth", plinth), ("gate", gate), ("guards", guards), ("rear", service), ("fires", fires), ("innards", innards),
         ("flags", EB.flags), ("damage", EB.wreck), ("checks", EB.check_plan)]

BC.setup(KEY, PARTS,
         col=COL, spec=SPEC, emit=EMIT, uv_scale=UV_SCALE, kind=KIND, wear=WEAR, grime_w=GRIME_W,
         NODES=NODES, ANCHOR_DOC=ANCHOR_DOC, SHELL_MATS=(), SHELL_STREAKS=None, FLUE_TOP=None, POLISH=("steel", "gold", "trim", "gilt", "polish", "sculpt"),
         STAIN=EB.STAIN, RUNOFF=EB.RUNOFF, LOW=EB.LOW, DUST=EB.DUST, SAND=EB.SAND, CAVITY=EB.CAVITY, GRIME=EB.GRIME, SURFACE_EXTRA=surface_extra,
         DETAIL=EB.DETAIL, REVIEW=REVIEW, PREVIEW_VIEWS=PREVIEW_VIEWS, PREVIEW_DIST=7.4)
BC.WEATHERING, BC.MOTTLE = 3.0, 3.0                 # the Ordos barracks v3's level: a desert building


if __name__ == "__main__":
    log("the gate lion" + (", damaged" if DAMAGED else ""))
    if DAMAGED:
        EB.KEY = KEY
        EB.run_damaged()
    else:
        BC.main()
