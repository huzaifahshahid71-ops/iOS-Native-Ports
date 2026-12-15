"""The lion that IS the Emperor's barracks (round 2 of tools/models/reimagined_barracks_emperor_lion*.py; the owner,
2026-12-09: "we can make like the whole lion building with entrance as chest ... I want accent to be on lion"): a
colossal lion COUCHANT, sculpted with distance fields (sdf_sculpt.py) from nothing but the numbers below - our own
design. Its sister, the lion on the hall of round 1, is emperor_lion_couchant.py (whose small helpers are used here).

The game decides its build. A trained soldier appears on the line x = 7 and walks south, so the GATE - 14.8 px wide,
24.4 px high - stands on that line in the lion's CHEST, between its forelegs, under its chin: the forelegs lie 14.4 px
apart either side of the paved way (its chest is as broad as the gate asks). What makes it a lion lying there, and
not a head over a door:

  * the forequarters face south, square to the way; behind the shoulders the body CURLS round to the lion's right -
    77 deg, as a cat lies: its hindquarters lie west of its forequarters, its right flank and haunch to the player;
    the right hind leg is tucked beside the foreleg, its paw by the elbow; the TAIL comes out of the rump at the far
    west end and lies round the haunch, its tuft by the hind paw;
  * the HEAD is raised, turned 23 deg to its left - away from its body: the player sees it in three-quarter view -
    and tilted a little: a long, straight, flat-topped muzzle, a wide nose pad, heavy brows
    drawn down in a frown over small, slanted, deep-set eyes, wide cheekbones, plump whisker pads, the mouth closed
    (a line drawn down at its corners, the lips just parted in front), a strong chin, round ears;
  * the MANE is its greatest mass, and it is FUR, carved: some 300 small LOCKS - each a flat, pointed tongue with a
    ridge down its middle (three strands side by side, the middle one proud, running together into one sharp
    point), its root sunk, its point lifted -, laid in tiers like shingles, every tier half a lock beside the one
    before, so each lock's point lies over the roots of the next tiers and a dark recess is left under it. They are
    combed back from the brow and the cheeks, down the neck and the shoulders (the cape), under the jaw (the
    beard), and down the chest in a fall either side of the gate, which they frame.

gate_lion(...) returns a dict: fields = {"gold": Field} (what the mesh is made of), relief (the finer field with
the locks' strands: see Pair), marks = {name: world point or direction} (the eyes, the mouth and where the roar
goes, the head's axes), kits (the forequarters', the trunk's, the rear's, the head's, the jaw's, the hind legs': each
maps its own coordinates into the world), paws (where the hind paws lie in their legs' coordinates), body (the
field before the locks were laid: what a cloth lies on), mane (the mane's volume), tail (its line), holes (the
blast holes' places) and fires (where the damaged building burns) - the same in both models -, and for the damaged
model wounds (the solids broken out of it), cracks (the cracks' tubes), whole (the mesh's field before them) and
tail_gap (the middle of the tail's break).
Everything in ORIGINAL SPRITE PIXELS (x east, y north, z up); a kit's x is the animal's forward there, y its left,
z up. Nothing is copied from any artwork.

Blender is not needed here: tools/models/wind_trap_check/emperor_couchant_preview.py --what gate renders the field
itself (numpy), which is how the shapes were worked out.
"""
import math
import random

import numpy as np

import sdf_sculpt as SD
import emperor_lion_couchant as LC

Frame, Field, Kit = SD.Frame, SD.Field, SD.Kit
like, Inter, _sub = LC.like, LC.Inter, LC._sub

POSE = dict(
    bend=(55.0, 22.0),                   # the trunk's and the hips' turn to the lion's left (deg): the body curls round to its
                                         # right - the hindquarters lie west of the forequarters, the right flank to the player
    trunk_at=(-11.5, 0.0, 0.0),          # where the trunk turns (the forequarters' coordinates)
    rear_at=(-14.0, 0.0, 0.0),           # where the hips turn (the trunk's coordinates)
    hip=(-9.0, 8.0),                     # a hind leg's joint (the rear's coordinates; the left one) ...
    legs=(8.0, -58.0),                   # ... and how far the left and the right hind leg are turned about it (deg): the right
                                         # one, inside the curl, lies beside the foreleg, its paw by the elbow
    leg_k=(1.0, 0.86),                   # the hind legs' size (the right one is tucked under: shorter)
    paw=(13.6, 9.2),                     # where the hind paws lie along their feet (the right one: under the knee, clear of the sentinel)
    head_at=(-6.6, 0.0, 38.6),           # the braincase's middle (the forequarters' coordinates)
    head_yaw=23.0,                       # the head is turned to its left - away from its body, to three-quarters for the player -,
    head_pitch=8.0,                      # raised,
    head_roll=6.0,                       # and tilted a little: watchful, not square
    head_k=1.2,                          # the head's size against its own numbers (1: 22.4 px from the nape to the nose)
    jaw_hinge=(0.5, 0.0, -4.5),          # the lower jaw's hinge (the head's coordinates)
    gape=1.0,                            # the mouth: closed
)
# the hall's hole through the chest (the forequarters' coordinates; heights over the GROUND): its half width, its
# top, where it begins before the chest and ends inside the body
HOLE = dict(half=8.2, top=26.4, front=2.4, back=-10.3, round=2.4, frame=8.8, clear=3.2)      # (frame, clear: the gold frame's own place before it)
WAY = 6.95                           # nothing of the lion stands nearer to the soldiers' line than this, below 20.5 px
# a lock from its root to its point: (how far along it, a strand's radius, how far apart its strands lie) - the last
# two as factors: a flame - broadest a third of the way along, then a long taper to one sharp point
LOCK = ((0.00, 0.78, 0.66), (0.13, 1.00, 0.96), (0.30, 1.00, 1.00), (0.50, 0.94, 0.86), (0.68, 0.80, 0.62), (0.85, 0.60, 0.33), (1.00, 0.36, 0.03))
THIN = 0.30                          # no strand is thinner than this (px): the voxels cannot hold less
# the tail's line after its root (world x, y; z over the plinth): out of the rump at the body's west end, round the
# right haunch, south along the hind leg and AGAINST it (a gap of a px or two between them is a ragged dark line in
# the gold's age); its tuft by the hind paw
TAIL = ((-22.0, 21.6, 7.2), (-23.3, 16.0, 3.6), (-22.9, 9.8, 2.5), (-21.9, 4.2, 2.3), (-21.2, -1.0, 2.2))


class Pair:
    """The sculpt as TWO fields of one shape: `lo` is what the mesh is made of - every tress one smooth body, so a
    thinned mesh can hold it -, `hi` is the relief - every tress its strands, on a finer grid -, which the bake
    puts into the normal map and reads the gold's age from. Solids go into both; add(..., low=...) gives the mesh
    its own, simpler solids and klow= its own, softer blend (a crisp crease between two tresses is a zipper of
    crumbs in a thinned mesh). Questions (sample, normal, ray) are answered by `lo`. Without `hi` it is one field."""

    def __init__(self, lo, hi=None):
        self.lo, self.hi = lo, hi

    def add(self, *shapes, k=0.0, low=None, klow=None):
        self.lo.add(*(shapes if low is None else low), k=k if klow is None or self.hi is None else klow)
        if self.hi is not None:
            self.hi.add(*shapes, k=k)
        return self

    def cut(self, *shapes, k=0.0):
        self.lo.cut(*shapes, k=k)
        if self.hi is not None:
            self.hi.cut(*shapes, k=k)
        return self

    def clip(self, *shapes, k=0.0):
        self.lo.clip(*shapes, k=k)
        if self.hi is not None:
            self.hi.clip(*shapes, k=k)
        return self

    def merge(self, other, k=0.0):
        self.lo.merge(other.lo, k=k)
        if self.hi is not None:
            self.hi.merge(other.hi, k=k)
        return self

    def like(self):
        return Pair(like(self.lo), None if self.hi is None else like(self.hi))

    def sample(self, pts):
        return self.lo.sample(pts)

    def normal(self, p):
        return self.lo.normal(p)

    def ray(self, *a, **kw):
        return self.lo.ray(*a, **kw)


def lay_lock(F, M, q0, t0, length, width, k=0.10, sag=0.20, wave=0.45, phase=0.0, curl=0.0, down=(0.0, 0.0, -1.0), tilt=0.30, sink=0.5, ridge=0.18):
    """One lock laid on the mane's volume M from q0 (a point near M's surface) along t0: its line runs over the
    surface, turning towards `down` with every step (sag: hair hangs), swinging a little from side to side (wave, px;
    phase) and curling sideways towards its point (curl, px at the point). The lock is `width` px across at its
    broadest: three strands side by side (four in a broad one), the middle one proud by ridge x width - a ridge down
    a flat tongue -, running together into ONE sharp point (LOCK). It is sunk `sink` px at its root and rises
    `tilt` px for every px of its length: its point stands over the roots of the next tiers, a recess under it.
    In the relief field its strands keep their grooves; in the mesh's field it is one smooth body.
    -> the lock's record: its line (world points), its width."""
    q = np.asarray(q0, np.float64)
    n = 3 if width < 3.7 else 4
    d0 = float(M.sample(q)[0])
    if abs(d0) < 8.0:
        q = q - M.normal(q) * d0
    t = SD.unit(t0)
    dn = np.asarray(down, np.float64)
    pts, nrm, tan = [], [], []
    for i, (f, _, _) in enumerate(LOCK):
        nn = M.normal(q)
        if i:
            t = t + dn * sag
        t = t - nn * float(np.dot(t, nn))
        if np.linalg.norm(t) < 1e-3:
            t = np.cross(nn, (0.0, 1.0, 0.0))
        t = SD.unit(t)
        pts.append(q)
        nrm.append(nn)
        tan.append(t)
        if i + 1 < len(LOCK):
            q2 = q + t * ((LOCK[i + 1][0] - f) * length)
            dist = float(M.sample(q2)[0])
            q = q2 - M.normal(q2) * dist if abs(dist) < 6.0 else q2
    side = [SD.unit(np.cross(nrm[i], tan[i])) for i in range(len(LOCK))]
    sp = width / n                                         # from one strand's middle to the next
    rs = 0.60 * sp
    base = []
    for i, (f, rr, sq) in enumerate(LOCK):
        sw = wave * math.sin(phase + math.pi * 1.3 * f) * min(1.0, 3.0 * f) + curl * f * f
        base.append(pts[i] + side[i] * sw + nrm[i] * (-sink + (sink + tilt * length) * f))
    strands = []
    for j in range(n):
        o = j - (n - 1) / 2.0
        up_ = ridge * width * (1.0 - (2.0 * o / n) ** 2)   # the ridge: the middle strand stands proud
        line = [tuple(base[i] + side[i] * (o * sp * sq) + nrm[i] * (up_ * (0.3 + 0.7 * sq))) for i, (f, rr, sq) in enumerate(LOCK)]
        strands.append(SD.Tube(line, [max(THIN, rs * rr) for (f, rr, sq) in LOCK]))
    F.add(SD.Group(strands, k=0.05), k=k, low=[SD.Group(strands, k=0.55 * sp)] if F.hi is not None else None, klow=0.16)
    return dict(pts=np.array(base), width=float(width))


def ring_dir(fx, u, v, ang, where):
    """The direction at `ang` deg from the axis fx, `where` deg round it from v (towards u)."""
    a, c = math.radians(ang), math.radians(where)
    return fx * math.cos(a) + (v * math.cos(c) + u * math.sin(c)) * math.sin(a)


# the head's ruff: tiers of locks round the face's axis from a0 deg off it (the face's frame) to a1 (the nape), a
# tier every `pitch` px; a lock's width and length; on the crown a tier lies BACK deg further from the face (a
# forehead)
RUFF = dict(a0=50.0, a1=163.0, pitch=2.45, width=3.0, length=7.0, radius=11.0)
BACK = 12.0
EARS = ((0.0, 7.1, 4.3), (0.0, -7.1, 4.3))       # the ears' middles (the head's coordinates): no lock is rooted on them


def head(F, H, HJ):
    """The head's masses (its hollows - eyes, nostrils, the mouth's line, the ears' cups - are cut after the mane:
    hollows()). The head's numbers: x along the skull from the braincase's middle out to the nose, y to its left,
    z up; 22.4 from the nape to the nose's tip, 15.6 across the cheekbones, 14.8 from the crown to under the chin:
    a LONG face - the eyes a third of the way down it, the muzzle deep, narrow on top and broad at the whiskers."""
    F.add(H.E((0.0, 0, 0.0), (6.0, 5.8, 5.2)), k=2.4)                              # the brain case
    F.add(H.E((4.6, 0, 1.2), (4.8, 5.4, 3.6)), k=1.8)                              # the forehead: tall, broad, sloping down to the brows
    F.add(H.E2((4.4, 5.9, -1.6), (4.6, 1.9, 2.4)), k=1.1)                          # the cheekbones: wide
    F.add(H.E2((2.4, 5.5, -4.5), (4.3, 2.2, 3.8)), k=1.1)                          # the cheeks: the jaw's muscle
    for sg in (1, -1):                                                             # the brows: a heavy ridge over each eye, its inner end
        BR = H.sub(roll=16.0 * sg, at=(7.5, 3.3 * sg, 1.5))                        # low (a frown), running out into the forehead
        F.add(BR.E((0, 0, 0), (1.8, 2.35, 0.95)), k=0.8)
    NB = H.sub(pitch=-17.0, at=(8.4, 0.0, 1.55))                                   # the muzzle's bridge: long, straight, flat-topped, narrow
    F.add(NB.B((3.9, 0, -1.3), (4.0, 2.0, 1.4), 0.85), k=0.9)
    F.add(H.B((11.8, 0, -3.2), (4.2, 2.6, 2.4), 1.6), k=1.0)                       # the muzzle's core
    F.add(H.E2((11.4, 2.7, -2.3), (4.4, 2.2, 2.5)), k=0.9)                         # ... its flanks, falling outward from the bridge
    F.add(H.E2((9.4, 3.9, -1.9), (3.2, 1.9, 2.3)), k=0.9)                          # ... where it runs into the cheeks under the eyes
    F.add(H.E2((8.3, 3.25, -0.75), (1.15, 1.5, 0.55)), k=0.4)                      # the lower lids
    F.add(H.E2((14.0, 2.1, -3.75), (2.5, 2.1, 2.1)), k=0.4)                        # the whisker pads: the muzzle's broadest
    F.add(H.E((15.95, 0, -1.45), (1.0, 1.8, 1.15)), k=0.3)                         # the nose pad: a wide shield
    F.add(H.E2((10.6, 3.5, -5.5), (3.6, 1.0, 1.1)), k=0.5)                         # the upper lips' hang
    # (the lower jaw's numbers: from its hinge)
    F.add(HJ.B((6.0, 0, -3.1), (6.4, 3.0, 1.5), 1.3), k=0.9)                       # the lower jaw: narrower than the muzzle
    F.add(HJ.E((12.1, 0, -3.4), (2.3, 2.6, 1.75)), k=0.8)                          # the chin: strong
    F.add(HJ.T2([(13.7, 0.0, -1.6), (12.7, 2.2, -1.75), (9.1, 3.3, -2.0)], [0.6, 0.62, 0.55]), k=0.4)      # the lower lip
    F.add(HJ.E2((0.1, 4.4, -1.9), (2.6, 1.6, 2.6)), k=0.8)                         # the jaw's angles


def hollows(F, H, HJ):
    """The face's hollows, cut after the mane (they stay open); the ears, put on after it (they stand out of it)."""
    for sg in (1, -1):
        # the mouth: closed - a line from under the nose round to the corners, drawn down there
        F.cut(H.T([(15.6, 0.0, -5.4), (14.3, 2.35 * sg, -5.6), (11.6, 3.7 * sg, -5.85), (8.2, 4.25 * sg, -6.35), (6.7, 4.1 * sg, -6.95)], [0.46, 0.47, 0.46, 0.44, 0.4]), k=0.3)
        E = H.sub(yaw=24.0 * sg, pitch=6.0, roll=14.0 * sg, at=(8.05, 3.2 * sg, 0.25))        # the eyes: small, deep-set, their outer corners high
        F.cut(E.E((0.25, 0, 0), (1.0, 1.3, 0.7)), k=0.3)
        F.cut(H.C((16.8, 0.75 * sg, -2.15), (16.3, 1.8 * sg, -1.5), 0.4, 0.3), k=0.2)          # the nostrils: slits slanting up and out from the pad's foot
        E = H.sub(yaw=44.0 * sg, pitch=-10.0, roll=-8.0 * sg, at=(EARS[0][0], EARS[0][1] * sg, EARS[0][2]))      # the ears: round
        F.add(E.E((0, 0, 0), (1.25, 2.2, 2.35)), k=0.5)                            # shells, low and far apart, half turned away:
        F.cut(E.E((1.15, 0.0, 0.15), (0.75, 1.45, 1.6)), k=0.45)                   # they stand out of the mane
    F.cut(H.E((15.3, 0, -5.62), (0.9, 1.9, 0.36)), k=0.25)                         # ... the lips just parted in front
    F.cut(H.C((16.85, 0, -2.6), (16.0, 0, -5.4), 0.42, 0.4), k=0.3)                # the cleft of the upper lip


def mane(F, FQ, T, H, HJ, rnd, with_locks=True):
    """The mane: its volume (round the head behind the face, the beard, the neck, a cape over the shoulders, a crest
    down the back, and the two FALLS down the chest either side of the gate), merged into the sculpt, then its
    locks, tier by tier. -> (the volume's field, the locks' records)."""
    M = F.like()
    M.add(H.E((-2.8, 0, -2.0), (7.0, 10.7, 10.6)))                       # round the head, behind the face
    M.add(H.E((-1.8, 0, 4.8), (5.0, 5.2, 3.4)), k=2.5)                   # the crest between the ears
    M.add(HJ.E((5.1, 0, -4.6), (5.4, 4.5, 2.3)), k=2.5)                  # the beard under the jaw
    for e in EARS:                                                       # (the ears stand in hollows of the ruff)
        M.cut(H.E((e[0] + 0.8, e[1], e[2] + 0.2), (2.4, 2.6, 2.8)), k=0.8)
    M.add(FQ.E((-11.0, 0, 28.0), (9.6, 12.0, 9.6)), k=3.0)               # the neck
    M.add(FQ.E2((-9.5, 11.6, 21.0), (8.6, 5.3, 8.8)), k=3.0)             # the cape over the shoulders
    M.add(FQ.E2((-1.8, 12.9, 26.5), (4.2, 3.5, 8.5)), k=2.5)             # the falls down the chest, either side of the gate:
    M.add(FQ.E2((-2.2, 14.2, 14.0), (4.6, 4.7, 10.5)), k=2.5)            # ... wider towards the forelegs
    M.add(FQ.E((-4.2, 0, 29.3), (4.8, 8.8, 3.4)), k=2.5)                 # the throat over the gate
    M.add(SD.Tube([tuple(FQ.P(-9.0, 0, 32.4)), tuple(T.P(-2.5, 0, 31.0)), tuple(T.P(-7.0, 0, 29.2)), tuple(T.P(-12.0, 0, 27.2))], [4.4, 3.6, 2.6, 1.5]), k=2.5)     # a crest down the back
    M.clip(SD.Plane((0, 0, -1), (0, 0, 0.0), FQ.f))
    F.merge(M, k=1.8)
    recs = []
    M.body = like(F.lo)                                                  # the body and the mane's volume before the locks: what a cloth lies on
    M.body.d = F.lo.d.copy()
    if not with_locks:
        return M, recs
    hx = SD.unit(H.V(1, 0, 0))
    up = np.array((0.0, 0.0, 1.0))
    u = SD.unit(np.cross(up, hx))                                        # the head's left
    v = np.cross(hx, u)                                                  # ... and its up, square to the face's axis
    centre = H.P(-1.4, 0, 0.4)
    ears = [H.P(*e) for e in EARS]
    fx, fy = SD.unit(FQ.V(1, 0, 0)), SD.unit(FQ.V(0, 1, 0))
    z0 = float(FQ.f.o[2])

    def jit(a):                                                          # (no two locks alike)
        return 1.0 + rnd.uniform(-a, a)

    def lock(q, t0, length, width, **kw):
        kw.setdefault("phase", rnd.uniform(0.0, 6.28))
        kw.setdefault("curl", rnd.uniform(-0.7, 0.7))
        recs.append(lay_lock(F, M, np.asarray(q, np.float64), t0, length * jit(0.14), width * jit(0.07), **kw))
    # ---- round the head: tiers from the face's frame back to the nape, every tier half a lock beside the one
    # before; the locks are combed BACK from the face (the further back the tier, the more) and hang at the cheeks
    Rf = RUFF
    ang, ti = Rf["a0"], 0
    step = math.degrees(Rf["pitch"] / Rf["radius"])
    while ang <= Rf["a1"]:
        f = (ang - Rf["a0"]) / (Rf["a1"] - Rf["a0"])
        count = max(5, int(round(2.0 * math.pi * Rf["radius"] * math.sin(math.radians(ang)) / (Rf["width"] * 0.94))))
        outw = 0.62 - 0.4 * f
        for i in range(count):
            where = 360.0 * (i + (0.5 if ti % 2 else 0.0) + rnd.uniform(-0.16, 0.16)) / count
            top = max(0.0, math.cos(math.radians(where)))               # 1 on the crown
            d = ring_dir(hx, u, v, ang + BACK * top + rnd.uniform(-2.0, 2.0), where)
            q = M.ray(centre, d, 44.0, inside=True)
            if q is None:
                continue
            q = np.asarray(q, np.float64)
            if q[2] < z0 + 9.0 or min(float(np.linalg.norm(q - e)) for e in ears) < 4.3:
                continue
            rad = SD.unit(d - hx * float(np.dot(d, hx)))
            low = max(0.0, -float(np.dot(rad, v)))                       # 1 under the chin
            if low > 0.72 and ang < 104.0:                               # (under the chin the beard hangs: laid below)
                continue
            flank = 1.0 - abs(float(np.dot(rad, v)))                     # 1 at the cheeks
            big = 1.0 if (i + ti) % 2 else 0.86                          # (a larger lock beside a smaller one)
            lock(q, rad * outw - hx * (1.0 - 0.5 * outw), Rf["length"] * (0.92 + 0.16 * big), Rf["width"] * big,
                 sag=0.18 + 0.20 * flank, tilt=0.22 if ti < 2 else 0.28)      # (the face's frame lies close: no ray-crown)
        ang += step
        ti += 1
    # ---- the cape over the neck and the shoulders: rows across the mane, every lock lying back and down
    for ri, x in enumerate((-5.5, -8.3, -11.1, -13.9, -16.7, -19.5, -22.3)):
        spread = 108.0 - 4.0 * ri
        count = 8 if ri < 5 else 6
        for sg in (1, -1):
            for i in range(count):
                a = math.radians(spread * (i + (0.75 if ri % 2 else 0.25) + rnd.uniform(-0.15, 0.15)) / count)
                q = M.ray(FQ.P(x, 0.0, 21.0), up * math.cos(a) + fy * (sg * math.sin(a)), 34.0, inside=True)
                if q is None or q[2] < z0 + 8.0:
                    continue
                lock(q, -fx * 0.8 + fy * (sg * 0.36 * math.sin(a)) - up * 0.42, 7.6, 3.2 * (1.0 if (i + ri) % 2 else 0.88), sag=0.24, curl=sg * rnd.uniform(0.0, 0.8))
    # ---- the falls down the chest, either side of the gate: locks hanging straight down, tier under tier, the
    # lowest lying on the forelegs
    for ti, z in enumerate((35.4, 32.5, 29.6, 26.7, 23.8, 20.9, 18.0, 15.1, 12.2)):
        ys = (11.5, 14.5, 17.5) if ti % 2 else (10.9, 13.2, 16.0, 18.8)
        for sg in (1, -1):
            for y in ys:
                q = M.ray(FQ.P(-4.5, sg * (y + rnd.uniform(-0.3, 0.3)), z + rnd.uniform(-0.3, 0.3)), fx + fy * (sg * 0.12), 26.0, inside=True)
                if q is None or abs(float(np.dot(np.asarray(q) - FQ.f.o, fy))) < HOLE["frame"] + 1.5:
                    continue
                lock(q, -up + fx * 0.2 + fy * (sg * 0.06), 7.4, 3.0 * (1.0 if ti % 2 else 0.9), sag=0.30, tilt=0.26)
    # ---- the throat over the gate: two short rows hanging to the gate's crown
    for z, ys in ((34.4, (-4.8, -1.6, 1.6, 4.8)), (31.6, (-6.4, -3.2, 0.0, 3.2, 6.4))):
        for y in ys:
            q = M.ray(FQ.P(-6.0, y, z), fx, 20.0, inside=True)
            if q is not None:
                lock(q, -up + fx * 0.3, 4.8, 2.8, sag=0.3, tilt=0.24, wave=0.3)
    # ---- the beard: short locks under the jaw, hanging, the longest in the middle
    jx, jz = SD.unit(HJ.V(1, 0, 0)), SD.unit(HJ.V(0, 0, 1))
    for x, ys, length in ((11.2, (-1.2, 1.2), 4.4), (8.8, (-2.4, 0.0, 2.4), 5.4), (6.4, (-2.6, 0.0, 2.6), 5.8), (4.0, (-1.3, 1.3), 5.6), (1.6, (-2.4, 0.0, 2.4), 5.2)):
        # (none by the mouth's corners: a lock there reads as a tusk)
        for y in ys:
            q = M.ray(HJ.P(x, y, -4.0), -jz, 12.0, inside=True)
            if q is not None:
                lock(q, -up * 0.9 - jx * 0.3, length, 2.6, sag=0.34, tilt=0.26, wave=0.3)
    return M, recs


# ------------------------------------------------------------------------------------------------
# The damaged model's wounds (gate_lion(chipped=True)): the lion is a hollow cast - what breaks shows its thick
# shell and the dark inside of it

# a quarter of the mane broken out on the side the player sees - most of the fall that hangs over the right shoulder
# beside the gate (a strip of it is left along the gate's frame, its tips over the forearm): boxes turned every way (a
# ragged edge), each (where: the forequarters' coordinates - x south, y east, z up -; its half sizes; yaw, pitch,
# roll), and the hollow behind them in the shoulder
BITE = (((2.0, -15.0, 22.5), (4.5, 4.2, 5.5), 14.0, -8.0, 10.0), ((2.2, -13.2, 17.0), (4.2, 2.4, 4.0), -16.0, 10.0, -9.0),
        ((1.0, -18.0, 17.5), (4.0, 2.4, 3.8), 24.0, 12.0, 6.0), ((2.0, -13.6, 27.0), (4.0, 2.8, 2.6), -10.0, -14.0, 16.0),
        ((2.8, -16.5, 12.6), (3.2, 2.6, 2.4), 20.0, 6.0, -14.0), ((-1.0, -17.3, 28.6), (4.2, 2.8, 3.0), 18.0, -6.0, -12.0),
        ((3.2, -13.4, 9.8), (3.0, 2.5, 2.3), -12.0, 8.0, 10.0), ((0.4, -14.4, 31.6), (3.4, 2.6, 2.0), 8.0, 12.0, -20.0))
BITE_POCKET = ((-0.3, -14.6, 21.0), (5.0, 5.2, 8.4))
BITE_VIEW = ((-1.2, -14.6, 19.5), (-0.62, 0.0, -0.5), 5.0)       # the hollow's middle, the way one looks into it, its radius (what is fitted in it)
# the blast holes: (its name, the hole's radius, how deep its pocket's middle lies, the pocket's radius)
HOLES = (("flank", 4.4, 6.8, 4.2), ("rump", 2.8, 4.4, 3.2), ("knee", 2.5, 3.8, 3.0))
# the crack: from the right temple across the brow, between the eyes and down the muzzle's left side to the lip (the
# head's y, z), and a branch off it up over the forehead; a tube's radius, how far under the skin its middle runs
CRACK = ((-6.6, 5.4), (-5.3, 5.3), (-4.6, 4.2), (-3.2, 4.1), (-2.5, 3.0), (-1.2, 2.7), (-0.7, 1.5), (0.6, 0.9), (0.1, -0.6), (1.1, -1.5), (0.6, -2.9), (1.6, -3.7), (1.4, -5.0))
CRACK_BRANCH = ((-2.5, 3.0), (-1.4, 4.6), (-2.3, 5.9), (-1.3, 7.0), (-1.9, 8.3))
CRACK_R, CRACK_IN = (0.40, 0.74), 0.30
# the right ear broken off at its root: two boxes that meet in a ragged ridge (the head's coordinates; half; yaw, pitch, roll)
EAR_BREAK = (((0.3, -7.7, 5.7), (2.9, 2.7, 2.7), 20.0, 10.0, 34.0), ((-0.7, -6.2, 6.5), (2.5, 2.2, 2.5), -16.0, -12.0, -10.0))
TAIL_BREAK = dict(at=0.56, gone=4, turn=-7.0, shift=(-0.9, -0.5))  # where the tail is broken, how many of its line's points are gone; how its end lies turned and moved
# where the damaged building burns (the fx_fire points: the same in both models): in the mane's bite, on its lower
# lip (the forequarters' coordinates, and the level way into the body there); the others at their holes (fire_places)
FIRE_BITE = ((2.4, -15.2, 7.5), (-1.0, 0.0, 0.0))


def blast(F, cuts, rw, p, to, r, deep, pocket):
    """A blast hole at the surface point p, driven towards `to`: a round hole r px through the shell with ragged
    teeth round its rim, and behind it a pocket - a sphere `pocket` px in radius, its middle `deep` px in."""
    p = np.asarray(p, np.float64)
    n = SD.unit(np.asarray(to, np.float64) - p)
    u = SD.unit(np.cross(n, (0.0, 0.0, 1.0)) if abs(n[2]) < 0.9 else np.cross(n, (1.0, 0.0, 0.0)))
    v = np.cross(n, u)
    shapes = [SD.Capsule(tuple(p - n * 3.0), tuple(p + n * deep), r, r * 0.85), SD.Ellipsoid(tuple(p + n * deep), (pocket, pocket, pocket))]
    for k in range(8):
        a = 2.0 * math.pi * (k + rw.uniform(-0.3, 0.3)) / 8
        e = u * math.cos(a) + v * math.sin(a)
        t = SD.unit(e * math.cos(0.7) + np.cross(n, e) * (math.sin(0.7) * rw.choice((-1.0, 1.0))))
        shapes.append(SD.Box((0.0, 0.0, 0.0), (r * rw.uniform(0.30, 0.52), r * rw.uniform(0.16, 0.30), 1.8), Frame(tuple(p + e * (r * rw.uniform(0.86, 1.12)) + n * 0.3), tuple(t), tuple(n)), 0.0))
    for sh in shapes:
        F.cut(sh)
    cuts.extend(shapes)


def hole_places(body, R, legs):
    """Where the blast holes are (on the body as it is before the locks and the wounds - the same places in the whole
    and in the damaged model): name -> (the point on the surface, the point the blast is driven towards)."""
    up, left = np.array(R.V(0, 0, 1)), np.array(R.V(0, 1, 0))
    out = {}
    for name, s, zc, a in (("flank", -11.0, 11.0, -64.0), ("rump", -15.3, 9.0, -30.0)):      # round the hips' line: s along it, a deg from the top
        c = np.array(R.P(s, 0.0, zc))
        d = up * math.cos(math.radians(a)) + left * math.sin(math.radians(a))
        q = body.ray(c + d * 24.0, -d, 23.0)
        out[name] = (np.asarray(q if q is not None else c + d * 12.0, np.float64), c)
    L = legs[-1]                                                                          # the right knee's front
    o, d = np.array(L.P(10.5, -14.0, 9.2)), np.array(L.V(0, 1, 0))
    q = body.ray(o, d, 16.0)
    q = np.asarray(q if q is not None else o + d * 6.0, np.float64)
    out["knee"] = (q, q + d * 10.0)
    return out


def fire_places(FQ, places):
    """Where the damaged building burns: name -> (x, y, z, and the level way into the body there: ex, ey). The same
    points in the whole and in the damaged model (they come from the sculpt before its wounds)."""
    c, e = np.array(FQ.P(*FIRE_BITE[0])), SD.unit(np.array(FQ.V(*FIRE_BITE[1])) * np.array((1.0, 1.0, 0.0)))
    out = dict(mane=(float(c[0]), float(c[1]), float(c[2]), float(e[0]), float(e[1])))
    for name, r, _, _ in HOLES:
        if name == "rump":
            continue
        p, to = places[name]
        n = SD.unit(to - p)
        dn = SD.unit(np.array((0.0, 0.0, -1.0)) + n * float(n[2]))                 # down the surface
        c = p + dn * (0.78 * r) + n * 1.4
        e = SD.unit(np.array((n[0], n[1], 0.0)))
        out[name] = (float(c[0]), float(c[1]), float(c[2]), float(e[0]), float(e[1]))
    return out


def wounds(F, FQ, R, H, places, rw, tail_break=()):
    """Cuts the damaged model's wounds out of the sculpt F; -> (the solids broken out of it, the cracks' tubes) -
    the bake finds the broken faces by them: the bite out of the mane and the hollow behind it, the right ear broken
    off at its root, a notch out of the crest, the blast holes with their pockets, the hollow in each end of the
    broken tail (tail_break: each end's (middle, the way out of it, radius)); the crack across the brow and down the
    muzzle with its branch."""
    cuts, cracks = [], []
    for (at, half, yw, pt, rl) in BITE:
        cuts.append(FQ.sub(yaw=yw, pitch=pt, roll=rl, at=at).B((0.0, 0.0, 0.0), half, 0.0))
    cuts.append(FQ.E(*BITE_POCKET))
    for (at, half, yw, pt, rl) in EAR_BREAK:
        cuts.append(H.sub(yaw=yw, pitch=pt, roll=rl, at=at).B((0.0, 0.0, 0.0), half, 0.0))
    cuts.append(H.sub(yaw=28.0, pitch=24.0, roll=14.0, at=(1.2, -3.4, 9.9)).B((0.0, 0.0, 0.0), (2.4, 2.0, 1.7), 0.0))
    hx = np.array(H.V(1, 0, 0))
    for k_, pts in enumerate((CRACK, CRACK_BRANCH)):
        line = []
        for (y, z) in pts:
            q = F.ray(H.P(26.0, y, z), -hx, 42.0)
            if q is not None:
                line.append(tuple(np.asarray(q) - hx * CRACK_IN))
        if len(line) > 2:
            r0, r1 = CRACK_R if k_ == 0 else (0.34, 0.52)
            cracks.append(SD.Tube(line, [r0 + (r1 - r0) * math.sin(1.7 * i + 0.4) ** 2 for i in range(len(line))]))
    for (o, n, r) in tail_break:                                                   # the tail is hollow too: a hole in each broken end
        cuts.append(SD.Capsule(tuple(o + n * 0.6), tuple(o - n * 2.8), 0.56 * r, 0.44 * r))
    for sh in cuts + cracks:
        F.cut(sh)
    for (o, n, r) in tail_break:                                                   # (its broken ends' faces: marked for the bake, nothing to cut)
        cuts.append(SD.Box((0.9, 0.0, 0.0), (0.9, r + 0.6, r + 0.6), Frame(tuple(o), tuple(n), (0.0, 0.0, 1.0)), 0.0))
    for (name, r, deep, pocket) in HOLES:
        p, to = places[name]
        blast(F, cuts, rw, p, to, r, deep, pocket)
    return cuts, cracks


def _smooth(pts, n):
    """The points of a smooth line through `pts` (Catmull-Rom): n to every span, the last point too."""
    p = [np.asarray(q, np.float64) for q in pts]
    p = [p[0] * 2 - p[1]] + p + [p[-1] * 2 - p[-2]]
    out = []
    for i in range(1, len(p) - 2):
        for j in range(n):
            t = j / n
            out.append(tuple(0.5 * ((2 * p[i]) + (p[i + 1] - p[i - 1]) * t + (2 * p[i - 1] - 5 * p[i] + 4 * p[i + 1] - p[i + 2]) * t * t
                                    + (3 * p[i] - p[i - 1] - 3 * p[i + 1] + p[i + 2]) * t ** 3)))
    out.append(tuple(p[-2]))
    return out


def _spread(vals, n):
    """`vals` (one to a point of a line) for the line _smooth(pts, n) makes of it."""
    out = []
    for i in range(len(vals) - 1):
        out += [vals[i] + (vals[i + 1] - vals[i]) * j / n for j in range(n)]
    return out + [vals[-1]]


def gate_lion(ax=7.0, base=3.0, voxel=0.3, head_yaw=None, head_pitch=None, bend=None, chipped=False, locks=True, seed=23, detail=None, head_roll=None):
    """The lion on its plinth: the gate's axis at x = ax, the plinth's top (what it lies on) at z = base. Its toes
    reach y = -13.1; its body curls round to the west. chipped (the damaged model): REAL damage - a quarter of the
    mane broken out on the player's side (the fall beside the gate), the right ear gone, a crack across the brow and
    down the muzzle, three blast holes (flank, rump, knee) into the hollow cast, the tail broken, a piece of it gone
    and its end lying beyond the stump (wounds). locks=False: the mane's volume without its locks (a quick look at the
    masses). detail = the relief field's voxel (px): then fields["gold"] is the mesh's field (voxel; every lock one
    smooth body) and "relief" the finer one with the locks' strands (Pair); without it the one field has them."""
    P = POSE
    b1, b2 = P["bend"] if bend is None else bend
    yaw = P["head_yaw"] if head_yaw is None else head_yaw
    pitch = P["head_pitch"] if head_pitch is None else head_pitch
    roll = P.get("head_roll", 0.0) if head_roll is None else head_roll
    rnd = random.Random(seed)
    FQ = Kit(Frame((ax, 0.0, base), (0.0, -1.0, 0.0), (0.0, 0.0, 1.0)), 1.0)       # the forequarters: square to the way, looking south
    T = FQ.sub(yaw=b1, at=P["trunk_at"])                                           # the trunk
    R = T.sub(yaw=b2, at=P["rear_at"])                                             # the hips
    H = _sub(FQ, yaw=yaw, pitch=pitch, roll=roll, at=P["head_at"], k=P["head_k"])  # the head
    HJ = H.sub(pitch=-P["gape"], at=P["jaw_hinge"])                                # its lower jaw
    hp = P["hip"]
    legs = {sg: _sub(R, yaw=turn, at=(hp[0], sg * hp[1], 0.0), k=k_) for sg, turn, k_ in ((1, P["legs"][0], P["leg_k"][0]), (-1, P["legs"][1], P["leg_k"][1]))}
    tail = [tuple(R.P(-15.6, 0.0, 10.8))] + [(x, y, base + z) for (x, y, z) in TAIL]
    lo, hi = LC._bounds([(FQ, (-22.0, 15.5, -21.5, 21.5, -0.6, 53.0)), (T, (-16.0, 6.0, -15.0, 15.0, -0.6, 32.0)), (R, (-21.0, 12.0, -19.5, 19.5, -0.6, 27.0))], 1.2)
    more = [np.asarray(q)[:2] for q in tail] + [np.asarray(L.P(P["paw"][0 if sg > 0 else 1] + 7.4, sg * 6.1 + d, 2.0))[:2] for sg, L in legs.items() for d in (-5.0, 5.0)]
    more = np.array(more)
    lo = np.minimum(lo, np.append(more.min(0) - np.array((5.0, 11.0)), lo[2]))
    hi = np.maximum(hi, np.append(more.max(0) + 5.0, hi[2]))
    if chipped:                    # (room for the broken tail's end. 3 px = whole voxels of both fields: the two models' grids - and so their effect points - are the same)
        lo = lo - np.array((3.0, 3.0, 0.0))
    F = Pair(Field(lo, hi, voxel), Field(lo, hi, detail)) if detail else Pair(Field(lo, hi, voxel))

    # ---- the forelegs: the big paws either side of the way, the forearms back to the elbows beside the chest, the
    # upper arms up to the shoulders
    toes = (-3.5, -1.17, 1.17, 3.5)
    F.add(FQ.E2((8.0, 12.5, 2.9), (4.4, 5.2, 3.0)))                                # the paws
    F.add(FQ.E2((9.0, 12.5, 4.2), (2.9, 4.5, 2.05)), k=0.7)                        # ... their knuckles
    for sg in (1, -1):
        for d in toes:
            F.add(FQ.E((10.9 - 0.22 * abs(d), sg * 12.5 + d, 2.15), (2.1, 1.42, 2.15)), k=0.4)
        for g in (-2.33, 0.0, 2.33):                                               # the clefts between the toes
            F.cut(FQ.C((10.2, sg * 12.5 + g, 4.1), (13.6, sg * 12.5 + g * 1.04, 0.3), 0.5, 0.46), k=0.4)
    F.add(FQ.E2((3.2, 12.3, 3.5), (3.1, 4.3, 3.35)), k=0.8)                        # the wrists
    F.add(FQ.C2((3.6, 12.2, 3.9), (-10.0, 13.6, 4.5), 4.2, 4.9), k=1.0)            # the forearms
    F.add(FQ.E2((-3.0, 13.4, 5.3), (5.6, 4.0, 4.3)), k=1.1)                        # ... their muscle
    F.add(FQ.E2((-11.5, 14.2, 4.3), (4.3, 4.3, 4.3)), k=0.9)                       # the elbows
    F.add(FQ.C2((-10.5, 14.2, 5.0), (-4.5, 13.2, 17.5), 5.3, 5.4), k=1.6)          # the upper arms
    F.add(FQ.E2((-5.5, 12.0, 17.5), (7.6, 5.6, 8.4)), k=2.0)                       # the shoulders
    F.add(FQ.E2((-10.0, 7.0, 27.8), (5.4, 3.8, 3.0)), k=2.2)                       # the shoulder blades' tops
    # ---- the chest and the trunk, curling round to the west
    F.add(FQ.E((-9.5, 0, 15.5), (12.0, 14.2, 15.0)), k=3.0)                        # the rib cage
    F.add(FQ.E((-2.2, 0, 20.5), (5.6, 11.2, 9.4)), k=3.0)                          # the chest's front, over the gate
    F.add(FQ.C((-7.5, 0, 26.0), (-3.6, 0, 34.2), 9.0, 7.4), k=3.0)                 # the neck
    F.add(T.E((-6.5, 0, 13.2), (11.0, 12.4, 13.2)), k=4.0)                         # the belly and the loins
    F.add(R.E((-7.0, 0, 12.0), (9.4, 11.0, 12.0)), k=4.0)                          # the hips
    F.add(R.E((-13.4, 0, 9.8), (4.8, 8.2, 9.2)), k=3.0)                            # the rump
    F.add(SD.Tube(_smooth([FQ.P(-13.5, 0, 29.2), T.P(-6.5, 0, 27.4), R.P(-2.6, 0, 24.8), R.P(-10.4, 0, 22.0), R.P(-16.4, 0, 14.0)], 4),
                  _spread([2.6, 2.8, 2.9, 2.7, 2.0], 4)), k=3.0)                   # the spine
    for i in range(4):                                                             # the ribs: low ridges down the flanks, slanting back
        x0 = 3.0 - 3.6 * i
        F.add(T.T2([(x0, 7.2, 23.0), (x0 - 1.2, 11.0, 18.0), (x0 - 2.6, 12.2, 11.6), (x0 - 3.8, 10.8, 5.2)], [0.5, 0.8, 0.85, 0.5]), k=1.8)
    # ---- the hindquarters: the round haunch, the knee before it, the hind foot flat on the plinth, its paw before the knee
    paws = {1: P["paw"][0], -1: P["paw"][1]}
    for sg, L in legs.items():                                                     # (a leg's numbers: from its joint)
        px = paws[sg]
        F.add(L.E((3.6, sg * 2.2, 9.8), (9.4, 4.7, 9.6)), k=1.8)                   # the haunch
        F.add(L.E((5.8, sg * 4.4, 10.8), (6.0, 2.4, 5.8)), k=1.2)                  # ... its great muscle
        F.add(L.E((12.2, sg * 3.8, 6.4), (4.2, 3.5, 5.3)), k=1.2)                  # the knee
        F.add(L.C((11.4, sg * 4.4, 4.5), (-2.4, sg * 4.0, 4.1), 3.5, 3.0), k=1.0)  # the shank, back to the hock
        F.add(L.E((-3.4, sg * 3.8, 3.9), (3.0, 2.8, 3.5)), k=0.8)                  # the hock
        F.add(L.C((-3.0, sg * 5.5, 2.7), (px - 3.4, sg * 6.1, 2.6), 2.7, 2.8), k=0.8)          # the hind foot
        F.add(L.E((px, sg * 6.1, 2.8), (4.8, 3.9, 2.9)), k=0.8)                    # the hind paw
        for d in (-2.5, -0.83, 0.83, 2.5):
            F.add(L.E((px + 4.1 - 0.3 * abs(d), sg * 6.1 + d, 2.0), (2.1, 1.12, 1.95)), k=0.35)
        for g in (-1.67, 0.0, 1.67):
            F.cut(L.C((px + 3.2, sg * 6.1 + g, 3.7), (px + 6.6, sg * 6.1 + g, 0.3), 0.46, 0.42), k=0.35)
    # ---- the tail: out of the rump at the west end, round the right haunch and south along it on the plinth
    tl = _smooth(tail, 5)
    tr = _spread([3.3, 2.9, 2.5, 2.25, 2.1, 2.0], 5)
    cuts, cracks = [], []                                                          # (the damaged model's wounds: the solids broken out of it, its cracks)
    tail_gap, tail_break = None, ()
    if chipped:                                                                    # broken: a piece of it gone, its end lies beyond the stump, turned a little
        B = TAIL_BREAK
        k, j = int(len(tl) * B["at"]), B["gone"]
        piv, a = np.array(tl[k + j]), math.radians(B["turn"])
        rot = np.array(((math.cos(a), -math.sin(a), 0.0), (math.sin(a), math.cos(a), 0.0), (0.0, 0.0, 1.0)))

        def mv(q):
            return tuple(piv + rot @ (np.array(q) - piv) + np.array((B["shift"][0], B["shift"][1], 0.0)))
        end = [mv(q) for q in tl[k + j:]]
        d1 = SD.unit(np.array(tl[k + 1]) - np.array(tl[k - 1]))                    # along the tail at the stump's end
        d2 = SD.unit(np.array(end[0]) - np.array(end[1]))                          # ... and back along its lying end
        n1 = SD.unit(np.array(Kit(Frame((0.0, 0.0, 0.0), tuple(d1), (0.0, 0.0, 1.0))).sub(yaw=16.0, pitch=10.0).V(1.0, 0.0, 0.0)))
        n2 = SD.unit(np.array(Kit(Frame((0.0, 0.0, 0.0), tuple(d2), (0.0, 0.0, 1.0))).sub(yaw=-19.0, pitch=8.0).V(1.0, 0.0, 0.0)))
        # (each piece ends flat on a tilted plane: the break cuts the tail alone, not the leg it lies against)
        F.add(Inter([SD.Tube(tl[:k + 3], tr[:k + 3]), SD.Plane(tuple(n1), tl[k])]), k=1.2)
        F.add(Inter([SD.Tube([mv(tl[k + j - 2]), mv(tl[k + j - 1])] + end, [tr[k + j]] * 2 + tr[k + j:]), SD.Plane(tuple(n2), end[0])]), k=0.6)
        tail_break = ((np.array(tl[k]), n1, tr[k]), (np.array(end[0]), n2, tr[k + j]))
        tail_gap = (np.array(tl[k]) + np.array(end[0])) / 2
        tl = tl[:k + 1] + end
    else:
        F.add(SD.Tube(tl, tr), k=1.2)
    tx, ty, tz = tl[-1]
    dx, dy = SD.unit(np.array(tl[-1]) - np.array(tl[-3]))[:2]
    TK = Kit(Frame((tx, ty, tz), (dx, dy, 0.0), (0.0, 0.0, 1.0)), 1.0)             # the tuft: a drop of long hair, its own locks
    TM = F.like()
    TM.add(TK.E((3.2, 0, 0.4), (4.2, 2.6, 2.8)))
    TM.add(TK.E((6.6, 0, -0.1), (3.2, 1.7, 1.9)), k=1.5)
    TM.clip(SD.Plane((0, 0, -1), (0, 0, 0), FQ.f))
    F.merge(TM, k=0.9)
    if locks:
        for (a, x0, ln, w) in ((58.0, 0.4, 8.2, 2.6), (-58.0, 0.4, 8.2, 2.6), (16.0, 0.0, 9.0, 2.8), (-16.0, 0.0, 9.0, 2.8), (104.0, 1.4, 7.0, 2.4), (-104.0, 1.4, 7.0, 2.4),
                           (0.0, 3.4, 6.6, 2.6), (40.0, 3.6, 6.0, 2.4), (-40.0, 3.6, 6.0, 2.4)):
            d = TK.V(0.0, math.sin(math.radians(a)), math.cos(math.radians(a)))
            q = TM.ray(TK.P(x0 + 1.4, 0.0, 0.6), d, 8.0, inside=True)
            if q is not None:
                lay_lock(F, TM, np.asarray(q), TK.V(1.0, 0.0, 0.0), ln, w, sag=0.05, wave=0.4, phase=rnd.uniform(0.0, 6.28), curl=rnd.uniform(-0.4, 0.4), tilt=0.10, sink=0.3)

    # ---- the head, the mane; then the face's hollows and the ears
    head(F, H, HJ)
    M, recs = mane(F, FQ, T, H, HJ, rnd, with_locks=locks)
    hollows(F, H, HJ)
    places = hole_places(M.body, R, legs)                                          # (the same in the whole model: its fire places)
    whole = None
    if chipped:                                                                    # the damaged model's wounds
        whole = like(F.lo)                                                         # (the sculpt before them: the bake reads how deep a broken face lies)
        whole.d = F.lo.d.copy()
        more, cracks = wounds(F, FQ, R, H, places, random.Random(1907), tail_break)
        cuts += more

    # ---- the gate's hole through the chest (the generator sets the hall's casing in it), the frame's place before
    # it, the soldiers' way between the forelegs, the flat underside
    g = HOLE
    zt = g["top"] - base
    xm, xh = (g["front"] + g["back"]) / 2, (g["front"] - g["back"]) / 2
    hole = SD.Box((xm, 0.0, (zt - 6.0) / 2), (xh, g["half"], (zt + 6.0) / 2), FQ.f, g["round"])
    F.cut(hole, k=0.3)
    M.cut(hole)
    F.cut(SD.Box((g["front"] + g["clear"] / 2, 0.0, (zt - 5.7) / 2), (g["clear"] / 2, g["frame"], (zt + 6.3) / 2), FQ.f, 0.2), k=0.2)
    F.cut(SD.Box((13.0, 0.0, 9.0 - base / 2), (13.6, WAY, 11.5 + base / 2), FQ.f, 0.0))
    F.clip(SD.Plane((0, 0, -1), (0, 0, 0), FQ.f))

    mouth = H.P(15.4, 0, -5.7)
    marks = dict(
        eye_l=H.P(8.3, 3.2, 0.25), eye_r=H.P(8.3, -3.2, 0.25),
        eye_axis_l=SD.unit(H.sub(yaw=24.0, pitch=6.0).V(1, 0, 0)), eye_axis_r=SD.unit(H.sub(yaw=-24.0, pitch=6.0).V(1, 0, 0)),
        eye_up_l=SD.unit(H.sub(yaw=24.0, pitch=6.0, roll=14.0).V(0, 0, 1)), eye_up_r=SD.unit(H.sub(yaw=-24.0, pitch=6.0, roll=-14.0).V(0, 0, 1)),
        eye_r_px=0.62 * H.s,
        mouth=mouth, roar=SD.unit(H.V(1, 0, 0)), head=H.P(5.0, 0, 0.0), head_fwd=H.V(1, 0, 0), head_up=H.V(0, 0, 1), head_left=H.V(0, 1, 0),
        nose=H.P(17.0, 0, -1.4), crown=H.P(-1.0, 0, 9.2), chin=HJ.P(13.1, 0, -5.3), tail_tip=np.array((tx + dx * 6.0, ty + dy * 6.0, tz)), tail_dir=np.array((dx, dy, 0.0)),
        tresses=float(len(recs)))
    return dict(fields=dict(gold=F.lo), relief=F.hi if F.hi is not None else F.lo, body=M.body, marks=marks, kits=dict(fore=FQ, trunk=T, rear=R, head=H, jaw=HJ, legs=legs),
                paws=paws, mane=M.lo, tresses=recs, tail=tl, holes=places, fires=fire_places(FQ, places), wounds=cuts, cracks=cracks, whole=whole, tail_gap=tail_gap)
