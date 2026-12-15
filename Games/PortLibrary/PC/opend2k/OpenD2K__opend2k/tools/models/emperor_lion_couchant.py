"""The great lion of the Reimagined Emperor barracks (tools/models/reimagined_barracks_emperor_lion.py): a lion
COUCHANT - lying on its belly as a sphinx lies, the forelegs stretched out before it, the hind legs folded under the
haunches, the tail laid round one flank - with its head raised, turned to one side and its mouth a little open. Our
own design, sculpted with distance fields (sdf_sculpt.py) from nothing but the numbers below; its sisters are the
two lions of emperor_lion.py (the skull and the lion sejant of the earlier rounds).

What makes it a LION and not a bear or a dog (the earlier statue's face was a toy's):

  * the head: a long, broad, flat-topped MUZZLE whose bridge runs nearly straight from the brow to a big, wide nose
    pad; small, slanted, deep-set eyes under heavy brows drawn down to the nose; a groove from each eye's inner
    corner down the muzzle's flank; plump whisker pads parted by a cleft; a strong round chin; wide cheekbones;
    small round ears set far apart, half buried in the mane;
  * the body: the shoulder blades stand up either side of the spine (a cat lying on its elbows), the back sags a
    little to the loins and rises over the hips; a deep chest between the forelegs; long forearms along the
    ground, big paws with four toes each; round haunches with the knee before them and the hind foot flat on the
    ground under them;
  * the MANE: a heavy mass round the face, over the neck and the shoulders and down the chest to the ground, made of
    large LOCKS laid in tiers like shingles - each a broad, wavy tongue of four strands run together, sunk at its
    root, lifted and curled at its point - that flow away from the face and DOWN (hair hangs).

couchant(frame, ...) returns a dict: fields = {"gold": Field}, teeth = [(name, points, radii, role)] (lofted by the
generator: crisp, a part each - role "fang", "tooth", "claw"), marks = {name: world point or direction} (the eyes,
the mouth and where the roar goes, the head's axes ...), kits, and locks = [dict(pts, side, nrm, half, strands)]:
every lock's line, for the generator's drawn hair (the fine strands are drawn on the locks' own coordinates).

Everything in ORIGINAL SPRITE PIXELS (x east, y north, z up); a frame's x is the animal's forward, y its left, z its
up. s = 1: 56 px from the rump to the toes. Nothing is copied from any artwork.

Blender is not needed here: tools/models/wind_trap_check/emperor_couchant_preview.py renders the field itself
(numpy), which is how the shapes were worked out.
"""
import math

import numpy as np

import sdf_sculpt as SD

Frame, Field, Kit = SD.Frame, SD.Field, SD.Kit

POSE = dict(
    head_yaw=38.0,                       # the head is turned to the animal's LEFT (deg): at the player
    head_pitch=13.0,                     # ... and raised
    gape=13.0,                           # the mouth a little open: the roar's beginning
    head_k=0.84,                         # the head's size against its own numbers below (1 = 19.5 px from the nape to the nose)
    neck_at=(8.6, 0.0, 13.6),            # where the neck leaves the shoulders (the body's coordinates)
    head_at=(4.6, 0.0, 11.8),            # the head's pivot from there (the neck's coordinates): the skull's base
    jaw_hinge=(3.4, 0.0, -1.5),          # the lower jaw's hinge (the head's coordinates)
    tail_side=1.0,                       # the tail lies round the left (1) or the right (-1) flank
)


def _bounds(kits_boxes, pad):
    pts = []
    for K, (x0, x1, y0, y1, z0, z1) in kits_boxes:
        for x in (x0, x1):
            for y in (y0, y1):
                for z in (z0, z1):
                    pts.append(K.P(x, y, z))
    pts = np.array(pts)
    return pts.min(0) - pad, pts.max(0) + pad


def like(F):
    """An empty field on F's own grid."""
    G = Field.__new__(Field)
    G.lo, G.h, G.n = F.lo.copy(), F.h, F.n.copy()
    G.d = np.full(tuple(G.n), SD.BIG, np.float32)
    G.ax = [a.copy() for a in F.ax]
    G.count = 0
    return G


class Inter:
    """What several solids have in common (a wedge between two planes inside an ellipsoid: the open mouth)."""

    def __init__(self, shapes):
        self.s = list(shapes)

    def bounds(self):
        los, his = zip(*(q.bounds() for q in self.s))
        return np.max(los, 0), np.min(his, 0)

    def dist(self, X, Y, Z):
        d = None
        for q in self.s:
            e = q.dist(X, Y, Z)
            d = e if d is None else np.maximum(d, e)
        return d


def tooth(K, name, pts, radii, role="tooth"):
    """A tooth or a claw along the points (the kit's coordinates): (name, world points, world radii, role)."""
    return (name, [K.P(*p) for p in pts], [r * K.s for r in radii], role)


def _sub(K, yaw=0.0, pitch=0.0, roll=0.0, at=(0.0, 0.0, 0.0), k=1.0):
    """K.sub with a size of its own: the kit on K's frame turned about `at`, its numbers x k."""
    return Kit(K.f.turned(yaw, pitch, roll, K._v(at)), K.s * k)


# ------------------------------------------------------------------------------------------------
# The mane's locks

# a lock from its root to its point: (how far along it, a strand's radius, how far apart its strands lie, how high
# it stands off the mane) - the last three as factors: sunk at its root, proud in its middle, lifted at its point
LOCK = ((0.0, 0.55, 0.80, -0.90), (0.12, 0.90, 1.0, -0.25), (0.30, 1.0, 1.0, 0.35), (0.50, 0.94, 0.90, 0.65), (0.68, 0.78, 0.70, 0.85),
        (0.84, 0.56, 0.42, 1.08), (1.0, 0.40, 0.10, 1.30))
NSTRAND = 3
THIN = 0.42                          # no strand is thinner than this (px): the voxels - and the thinned mesh - cannot hold less


def lay_lock(F, M, q0, t0, length, r, k=0.10, sag=0.20, wave=0.9, phase=0.0, curl=0.0, down=(0.0, 0.0, -1.0), lift=1.0, twist=0.0):
    """One lock laid on the mane's volume M from q0 (a point near M's surface) along t0: its line runs over the
    surface, turning towards `down` with every step (sag: hair hangs), swinging from side to side (wave, px; phase)
    and curling sideways towards its point (curl, px at the point). The lock is a tongue of NSTRAND strands of radius
    r run together - unequal (the middle one fatter and prouder), turning a little round each other along it
    (twist, deg) - with a shallow valley between two; it is sunk at its root and lifted at its point, so it lies
    OVER the next tier's roots; it is joined to the rest sharply (k): it keeps its edge. -> the lock's record (its
    line, its side and normal vectors, its half width) for the drawn strands."""
    q = np.asarray(q0, np.float64)
    d0 = float(M.sample(q)[0])
    if abs(d0) < 8.0:
        q = q - M.normal(q) * d0
    t = SD.unit(t0)
    dn = np.asarray(down, np.float64)
    pts, nrm, tan = [], [], []
    for i, (f, _, _, _) in enumerate(LOCK):
        n = M.normal(q)
        if i:
            t = t + dn * sag
        t = t - n * float(np.dot(t, n))
        if np.linalg.norm(t) < 1e-3:
            t = np.cross(n, (0.0, 1.0, 0.0))
        t = SD.unit(t)
        pts.append(q)
        nrm.append(n)
        tan.append(t)
        if i + 1 < len(LOCK):
            q2 = q + t * ((LOCK[i + 1][0] - f) * length)
            dist = float(M.sample(q2)[0])
            q = q2 - M.normal(q2) * dist if abs(dist) < 6.0 else q2
    side = [SD.unit(np.cross(nrm[i], tan[i])) for i in range(len(LOCK))]
    base = []
    for i, (f, rr, sp, lf) in enumerate(LOCK):
        sw = wave * math.sin(phase + math.pi * 1.35 * f) * min(1.0, 3.0 * f) + curl * f * f
        base.append(pts[i] + side[i] * sw + nrm[i] * (lf * r * lift))
    strands = []
    fats = (0.84, 1.12, 0.96) if phase % 2.0 < 1.0 else (0.96, 1.12, 0.84)      # (no two locks' sections alike)
    for j in range(NSTRAND):
        o = (j - (NSTRAND - 1) / 2.0) * 1.22
        fat, proud = fats[j], (0.24 if j == 1 else 0.0)
        line = []
        for i, (f, rr, sp, lf) in enumerate(LOCK):
            tw = math.radians(twist * (f - 0.5) * 2.0)
            line.append(tuple(base[i] + side[i] * (o * r * sp * math.cos(tw)) + nrm[i] * (proud * r * rr + o * r * sp * math.sin(tw) * 0.6)))
        strands.append(SD.Tube(line, [max(THIN, r * rr * fat) for (f, rr, sp, lf) in LOCK]))
    F.add(SD.Group(strands, k=0.26 * r), k=k)
    half = [0.5 * (NSTRAND - 1) * 1.22 * r * sp + 0.9 * r * rr for (f, rr, sp, lf) in LOCK]
    return dict(pts=np.array(base), side=np.array(side), nrm=np.array(nrm), half=np.array(half), r=float(r))


def ring_dir(fx, u, v, ang, where):
    """The direction at `ang` deg from the axis fx, `where` deg round it from v (towards u)."""
    a, c = math.radians(ang), math.radians(where)
    return fx * math.cos(a) + (v * math.cos(c) + u * math.sin(c)) * math.sin(a)


# The head's ruff: tiers round the face's axis. (angle from the face's axis at the cheeks - on the crown the tier
# lies `back` deg further from the face: a forehead -; how many locks round it; where the first one lies, deg from
# the crown; length; a strand's radius; sag; wave; how far outward its line starts (the rest: back); lift)
RUFF = (
    (52.0, 13, 13.8, 7.4, 0.98, 0.16, 0.5, 0.90, 1.25),      # the face's frame: standing off the brow and the cheeks, flaring
    (68.0, 14, 0.0, 9.4, 1.10, 0.20, 0.8, 0.60, 1.0),
    (85.0, 15, 12.0, 10.8, 1.18, 0.24, 1.0, 0.48, 1.0),
    (102.0, 14, 0.0, 11.4, 1.20, 0.28, 1.0, 0.40, 1.0),
    (120.0, 12, 15.0, 11.0, 1.18, 0.30, 0.9, 0.34, 1.0),
    (139.0, 9, 0.0, 9.8, 1.12, 0.32, 0.8, 0.30, 1.0),
    (158.0, 5, 36.0, 8.4, 1.04, 0.34, 0.6, 0.26, 1.0),
)
BACK = 11.0                                      # the hairline on the crown: this many deg further from the face than at the cheeks
EARS = ((3.7, 6.3, 6.0), (3.7, -6.3, 6.0))       # the ears' middles (the head's coordinates): no lock is rooted on them


def mane(F, B, N, H, HJ, s, rnd, with_locks=True):
    """The mane: its volume (round the head behind the face, the throat, the neck, the chest down to the ground
    between the forelegs, the shoulders, a crest along the back), merged into the sculpt, then the locks on it
    (with_locks=False: the volume alone - a quick look at the masses). -> (the volume's field, the locks' records)."""
    M = like(F)
    M.add(H.E((-1.2, 0, -1.0), (7.4, 11.0, 10.2)))                       # round the head, behind the face
    M.add(H.E((-0.4, 0, 5.4), (4.6, 5.0, 3.2)), k=2.5)                   # the crest between the ears
    M.add(HJ.E((3.4, 0, -5.4), (5.6, 6.4, 4.4)), k=3.0)                  # the beard under the jaw
    M.add(N.E((1.6, 0, 3.4), (8.2, 9.4, 10.0)), k=3.0)                   # the neck
    M.add(B.E((13.2, 0, 8.6), (5.8, 7.6, 8.8)), k=3.0)                   # the chest: a bib down to the ground
    M.add(B.E((15.4, 0, 3.6), (3.6, 5.0, 4.0)), k=2.0)
    M.add(B.E2((5.4, 6.2, 11.6), (7.2, 4.4, 7.6)), k=3.0)                # over the shoulders
    M.add(B.T([(8.0, 0, 18.0), (0.0, 0, 16.2), (-6.0, 0, 14.6)], [4.0, 2.8, 1.6]), k=2.5)      # along the back
    M.add(B.E2((3.2, 8.0, 5.2), (4.4, 2.2, 3.6)), k=1.6)                 # the elbows' tufts
    M.clip(SD.Plane((0, 0, -1), (0, 0, 0.0), B.f))
    F.merge(M, k=1.8 * s)

    locks = []
    if not with_locks:
        return M, locks
    hx = SD.unit(H.V(1, 0, 0))
    up = np.array((0.0, 0.0, 1.0))
    u = SD.unit(np.cross(up, hx))                                        # the head's left
    v = np.cross(hx, u)                                                  # ... and its up, square to the face's axis
    centre = H.P(0.5, 0, 0.6)
    ears = [H.P(*e) for e in EARS]
    hs = H.s
    n = 0

    def jit(a):                                                          # (no two locks alike)
        return 1.0 + rnd.uniform(-a, a)
    # ---- round the head: from the tier nearest to the back FORWARD, so that each tier's points lie over the roots
    # of the tier behind it (the face's frame is laid last: it lies on top)
    for ti, (ang, count, first, length, r, sag, wave, outw, lift) in enumerate(RUFF[::-1]):
        for i in range(count):
            where = first + 360.0 * (i + rnd.uniform(-0.22, 0.22)) / count
            top = max(0.0, math.cos(math.radians(where)))               # 1 on the crown
            d = ring_dir(hx, u, v, ang + BACK * top + rnd.uniform(-3.0, 3.0), where)
            q = M.ray(centre, d, 40.0 * s, inside=True)
            if q is None:
                continue
            q = np.asarray(q, np.float64)
            if q[2] < B.f.o[2] + 1.6 * s or min(float(np.linalg.norm(q - e)) for e in ears) < 3.4 * hs:
                continue
            # away from the face: outward from the axis and back; at the cheeks it hangs, under the chin the beard hangs
            rad = SD.unit(d - hx * float(np.dot(d, hx)))
            t0 = rad * outw - hx * (1.0 - 0.5 * outw)
            low = max(0.0, -float(np.dot(rad, v)))                       # 1 under the chin
            flank = 1.0 - abs(float(np.dot(rad, v)))                     # 1 at the cheeks
            big = 1.0 if (i + ti) % 2 else 0.84                          # (a large lock beside a smaller one)
            ln = length * jit(0.18) * (1.0 + 0.30 * low) * (0.9 + 0.2 * big)
            locks.append(lay_lock(F, M, q, t0, ln * s, r * s * big * jit(0.08), k=0.10 * s, sag=sag + 0.10 * low + 0.10 * flank, wave=wave * s * jit(0.3),
                                  phase=rnd.uniform(0.0, 6.28), curl=rnd.uniform(-1.0, 1.0) * s, lift=lift, twist=rnd.uniform(-30.0, 30.0)))
            n += 1
    # ---- the neck and the shoulders: rows across the mane, each lock hanging back and down
    bx, by = SD.unit(B.V(1, 0, 0)), SD.unit(B.V(0, 1, 0))
    rows = (                                                             # (x along the body, how many across one side, length, radius, the spread in deg from the spine)
        (3.4, 4, 9.0, 1.10, 66.0), (7.6, 5, 10.4, 1.16, 90.0), (11.4, 5, 10.8, 1.16, 104.0),
    )
    for (x, count, length, r, spread) in rows:
        for sg in (1, -1):
            for i in range(count):
                a = math.radians(spread * (i + 0.5 + rnd.uniform(-0.2, 0.2)) / count)
                o = B.P(x, 0.0, 9.5)
                d = up * math.cos(a) + by * (sg * math.sin(a))
                q = M.ray(o, d, 30.0 * s, inside=True)
                if q is None:
                    continue
                t0 = -bx * 0.9 + by * (sg * 0.35) - up * 0.25
                locks.append(lay_lock(F, M, np.asarray(q), t0, length * s * jit(0.18), r * s * jit(0.12), k=0.10 * s, sag=0.24, wave=1.0 * s * jit(0.3),
                                      phase=rnd.uniform(0.0, 6.28), curl=sg * rnd.uniform(0.0, 1.0) * s, twist=rnd.uniform(-30.0, 30.0), lift=0.7 if x < 5.0 else 0.9))
                n += 1
    # ---- the chest: long locks hanging straight down to the ground between the forelegs, in four tiers
    for (z, ys, length, r) in ((16.4, (-5.2, -2.7, 0.0, 2.7, 5.2), 8.6, 1.14), (12.6, (-6.0, -3.6, -1.2, 1.2, 3.6, 6.0), 8.8, 1.16),
                               (8.6, (-5.6, -2.8, 0.0, 2.8, 5.6), 8.2, 1.14), (4.8, (-4.4, -1.5, 1.5, 4.4), 5.4, 1.04)):
        for y in ys:
            o = B.P(9.0, y + rnd.uniform(-0.5, 0.5), z)
            q = M.ray(o, bx + by * (0.04 * y), 22.0 * s, inside=True)
            if q is None:
                continue
            locks.append(lay_lock(F, M, np.asarray(q), -up + bx * 0.25 + by * (0.03 * y), length * s * jit(0.2), r * s * jit(0.12), k=0.10 * s, sag=0.30, wave=0.9 * s * jit(0.3),
                                  phase=rnd.uniform(0.0, 6.28), curl=rnd.uniform(-0.9, 0.9) * s, twist=rnd.uniform(-30.0, 30.0)))
            n += 1
    # ---- wisps: short thin locks scattered over the ruff and the neck, between the large ones
    for i in range(44):
        if i < 30:
            d = ring_dir(hx, u, v, rnd.uniform(64.0, 150.0), rnd.uniform(38.0, 322.0))             # (none on the crown)
            q = M.ray(centre, d, 40.0 * s, inside=True)
            rad = SD.unit(d - hx * float(np.dot(d, hx)))
            t0 = rad * 0.45 - hx * 0.8
        else:
            sg = 1 if i % 2 else -1
            a = math.radians(rnd.uniform(10.0, 95.0))
            q = M.ray(B.P(rnd.uniform(2.0, 12.0), 0.0, 9.5), up * math.cos(a) + by * (sg * math.sin(a)), 30.0 * s, inside=True)
            t0 = -bx * 0.9 + by * (sg * 0.3) - up * 0.3
        if q is None:
            continue
        q = np.asarray(q, np.float64)
        if q[2] < B.f.o[2] + 2.0 * s or min(float(np.linalg.norm(q - e)) for e in ears) < 3.6 * hs:
            continue
        locks.append(lay_lock(F, M, q, t0, rnd.uniform(4.6, 7.0) * s, rnd.uniform(0.58, 0.76) * s, k=0.08 * s, sag=0.28, wave=0.7 * s, phase=rnd.uniform(0.0, 6.28),
                              curl=rnd.uniform(-1.0, 1.0) * s, lift=1.1, twist=rnd.uniform(-30.0, 30.0)))
        n += 1
    return M, locks


# ------------------------------------------------------------------------------------------------
# The lion


def couchant(frame, s=1.0, voxel=0.3, head_yaw=None, head_pitch=None, gape=None, chipped=False, locks=True, seed=11):
    """The lion in `frame` (x = the way its body heads, z up; the origin on its plinth under the body's middle),
    s = its size (1: 56 px from the rump to the forepaws' toes, about 26 px across with the tail, about 36 px to the
    crown of its mane). head_yaw: to its left (deg). chipped (the damaged model): a fang broken off.
    locks=False: the mane's volume without its locks (a quick look at the masses)."""
    import random
    P = POSE
    head_yaw = P["head_yaw"] if head_yaw is None else head_yaw
    head_pitch = P["head_pitch"] if head_pitch is None else head_pitch
    gape = P["gape"] if gape is None else gape
    rnd = random.Random(seed)
    B = Kit(frame, s)                                        # the body
    N = B.sub(yaw=0.42 * head_yaw, at=P["neck_at"])          # the neck: turned half way
    H = _sub(N, yaw=0.58 * head_yaw, pitch=head_pitch, at=P["head_at"], k=P["head_k"])       # the head
    HJ = H.sub(pitch=-gape, at=P["jaw_hinge"])               # its lower jaw
    ts = P["tail_side"]
    lo, hi = _bounds([(B, (-30.5, 31.0, -16.5, 16.5, -0.6, 21.0)), (N, (-12.0, 13.0, -13.5, 13.5, -10.0, 17.0)), (H, (-10.0, 21.0, -14.5, 14.5, -15.5, 15.5))], 1.2 * s)
    lo[2] = min(lo[2], frame.o[2] - 1.0 * s)
    F = Field(lo, hi, voxel)

    # ---- the trunk: a deep chest, the loins a little narrower, the hips
    F.add(B.E((5.0, 0, 8.4), (10.6, 7.4, 8.2)))                                    # the rib cage
    F.add(B.E((-7.5, 0, 7.3), (8.8, 6.7, 7.0)), k=3.0)                             # the loins and the belly
    F.add(B.E((-17.0, 0, 7.7), (8.2, 7.3, 7.5)), k=3.0)                            # the hips
    F.add(B.E((-23.6, 0, 6.5), (4.4, 5.6, 5.9)), k=2.5)                            # the rump
    F.add(B.T([(-25.6, 0, 9.4), (-19.0, 0, 14.5), (-9.0, 0, 13.7), (1.0, 0, 15.2), (7.0, 0, 16.4)], [1.6, 2.2, 2.2, 2.4, 2.6]), k=2.2)   # the spine
    F.add(B.E2((-20.4, 4.4, 13.0), (3.4, 2.2, 2.4)), k=1.6)                        # the hips' points
    for i in range(5):                                                             # the ribs: low ridges down the flank, slanting back
        x0 = 9.4 - 2.9 * i
        F.add(B.T2([(x0, 4.6, 14.4), (x0 - 0.9, 6.95, 11.2), (x0 - 2.0, 7.5, 7.4), (x0 - 2.9, 6.5, 3.6)], [0.55, 1.0, 1.05, 0.55]), k=0.8)
    # ---- the forequarters: the shoulder blades up either side of the spine, the elbows on the ground, the forearms
    # and the big paws stretched out
    F.add(B.E2((6.8, 6.0, 11.4), (5.2, 3.1, 6.2)), k=1.6)                          # the shoulders
    F.add(B.E2((5.6, 4.5, 16.5), (3.5, 1.9, 2.3)), k=1.2)                          # the shoulder blades' tops
    F.add(B.C2((9.6, 6.9, 9.6), (3.4, 7.9, 3.5), 3.7, 3.3), k=1.4)                 # the upper arms
    F.add(B.E2((2.4, 8.1, 3.1), (3.0, 2.6, 3.0)), k=0.8)                           # the elbows
    F.add(B.C2((3.4, 7.6, 3.2), (18.6, 6.3, 2.7), 3.3, 2.6), k=0.9)                # the forearms
    F.add(B.E2((7.4, 7.5, 4.0), (4.4, 3.0, 3.3)), k=1.0)                           # ... their muscle
    F.add(B.E2((18.8, 6.3, 2.9), (2.6, 2.8, 2.5)), k=0.6)                          # the wrists
    F.add(B.E2((23.4, 6.2, 2.3), (5.0, 3.8, 2.5)), k=0.8)                          # the paws
    F.add(B.E2((24.8, 6.2, 3.3), (2.8, 3.4, 1.8)), k=0.7)                          # ... their knuckles
    toes_f = (-2.55, -0.85, 0.85, 2.55)
    for sg in (1, -1):
        for dy in toes_f:
            F.add(B.E((27.5 - 0.34 * abs(dy), sg * 6.2 + dy, 1.75), (2.15, 1.08, 1.75)), k=0.35)
        for g in (-1.7, 0.0, 1.7):                                                 # the clefts between the toes
            F.cut(B.C((27.0, sg * 6.2 + g, 3.3), (30.4, sg * 6.2 + g * 1.05, 0.3), 0.44, 0.42), k=0.35)
    # ---- the hindquarters: the round haunch, the knee before it, the hind foot flat on the ground, its paw by the belly
    F.add(B.E2((-15.0, 6.9, 7.0), (8.4, 3.7, 6.9)), k=1.4)                         # the haunches
    F.add(B.E2((-13.2, 8.5, 8.0), (5.2, 1.9, 4.4)), k=1.0)                         # ... their great muscle
    F.add(B.E2((-7.6, 8.3, 4.7), (3.4, 2.7, 3.9)), k=1.0)                          # the knees
    F.add(B.C2((-8.2, 8.7, 3.4), (-20.6, 8.5, 3.2), 2.7, 2.3), k=0.8)              # the shanks, back to the hocks
    F.add(B.E2((-21.6, 8.4, 3.0), (2.5, 2.2, 2.7)), k=0.6)                         # the hocks
    F.add(B.C2((-21.0, 9.4, 2.0), (-9.6, 9.9, 1.95), 2.0, 2.15), k=0.6)            # the hind feet
    F.add(B.E2((-7.0, 9.9, 2.1), (3.8, 3.0, 2.25)), k=0.6)                         # the hind paws
    toes_h = (-1.9, -0.63, 0.63, 1.9)
    for sg in (1, -1):
        for dy in toes_h:
            F.add(B.E((-3.7 - 0.3 * abs(dy), sg * 9.9 + dy, 1.5), (1.75, 0.9, 1.5)), k=0.3)
        for g in (-1.27, 0.0, 1.27):
            F.cut(B.C((-4.2, sg * 9.9 + g, 2.8), (-1.4, sg * 9.9 + g, 0.3), 0.42, 0.4), k=0.3)
    # ---- the tail: out of the rump, down and round the flank, its tuft by the hind paw
    tail = [(-26.4, 0.0, 8.7), (-28.9, 2.6 * ts, 4.8), (-28.2, 7.4 * ts, 2.0), (-24.0, 12.6 * ts, 1.55), (-16.5, 13.9 * ts, 1.45), (-9.6, 14.0 * ts, 1.45)]
    F.add(B.T(tail, [2.0, 1.75, 1.5, 1.38, 1.26, 1.2]), k=0.9)
    F.add(B.E((-5.6, 14.0 * ts, 2.1), (3.9, 2.0, 2.15)), k=0.7)                    # the tuft
    for (dx, dy, dz) in ((4.6, 0.9, 0.4), (5.0, -0.2, -0.3), (4.2, -1.0, 0.5), (3.6, 0.3, 1.1)):
        F.add(B.C((-5.0, (14.0 + 0.5 * dy) * ts, 2.0 + 0.5 * dz), (-5.0 + dx, (14.0 + dy) * ts, 1.3 + dz), 1.15, 0.46), k=0.4)

    # ---- the neck and the head (the head's numbers: 20 from the nape to the nose's tip; its x looks out of the face)
    F.add(N.C((-0.6, 0, -0.6), P["head_at"], 5.7, 4.9), k=2.6)
    F.add(H.E((2.6, 0, 2.4), (5.2, 5.2, 4.6)), k=1.6)                              # the brain case
    F.add(H.E((7.0, 0, 3.4), (3.6, 4.7, 2.6)), k=1.5)                              # the forehead: broad, sloping down to the brows
    F.add(H.E2((6.8, 4.9, 1.0), (3.5, 1.75, 2.3)), k=1.0)                          # the cheekbones: wide
    F.add(H.E2((5.0, 4.6, -1.9), (3.6, 2.0, 3.0)), k=1.0)                          # the cheeks, the jaw's muscle
    F.add(H.E2((10.0, 2.35, 4.42), (1.25, 1.25, 0.9)), k=0.8)                       # the brows: a knob over each eye's inner corner (a frown),
    F.add(H.E2((9.2, 3.9, 4.78), (1.5, 1.75, 0.85)), k=0.8)                        # ... the ridge rising outward from it
    NB = H.sub(pitch=-17.0, at=(10.6, 0.0, 4.2))                                   # the muzzle's bridge: long, broad, flat, nearly straight
    F.add(NB.B((3.2, 0, -1.3), (3.4, 2.55, 1.35), 1.1), k=1.1)
    F.add(H.B((13.6, 0, -0.25), (3.35, 3.6, 2.5), 1.9), k=1.0)                     # the muzzle: deep and square
    F.add(H.E2((11.3, 3.5, 0.5), (2.9, 1.9, 2.3)), k=0.9)                          # ... where it runs into the cheeks under the eyes
    F.add(H.E2((15.0, 2.25, -0.9), (2.35, 2.15, 1.95)), k=0.45)                    # the whisker pads: plump
    F.add(H.E((16.95, 0, 1.72), (0.95, 1.85, 1.15)), k=0.3)                        # the nose pad: big, wide at its top
    F.add(H.E((17.05, 0, 0.8), (0.75, 1.05, 0.75)), k=0.3)
    F.add(H.E2((13.4, 3.35, -2.45), (3.1, 0.95, 1.15)), k=0.5)                     # the upper lips' hang
    F.add(HJ.B((6.0, 0, -2.2), (6.0, 3.0, 1.5), 1.3), k=0.9)                       # the lower jaw
    F.add(HJ.E((10.6, 0, -2.25), (1.8, 2.3, 1.65)), k=0.8)                         # the chin: strong and round
    F.add(HJ.T2([(12.1, 0.0, -0.95), (11.2, 2.1, -0.9), (8.2, 2.95, -0.85)], [0.6, 0.62, 0.56]), k=0.4)      # the lower lip
    F.add(HJ.E2((0.4, 3.7, -2.0), (2.2, 1.4, 2.4)), k=0.8)                         # the jaw's angles

    M, lock_recs = mane(F, B, N, H, HJ, s, rnd, with_locks=locks)

    # ---- the face's hollows (after the mane: they stay open): the mouth - a wedge between the upper lip and the
    # dropped jaw -, the eyes, the grooves down the muzzle, the nostrils, the cleft of the lip, the ears' cups
    wedge = Inter([SD.Plane((0, 0, 1), (0, 0, -2.35 * H.s), H.f), SD.Plane((0, 0, -1), (0, 0, -0.62 * H.s), HJ.f), H.E((13.4, 0, -3.4), (5.2, 2.75, 5.0))])
    F.cut(wedge, k=0.3 * s)
    F.cut(Inter([SD.Plane((0, 0, 1), (0, 0, -2.6 * H.s), H.f), SD.Plane((0, 0, -1), (0, 0, -0.5 * H.s), HJ.f), H.E((10.6, 0, -3.2), (2.6, 3.7, 4.0))]), k=0.3 * s)   # the corners, drawn back
    F.add(HJ.E((7.9, 0, -0.62), (3.6, 1.7, 0.6)), k=0.3)                           # the tongue
    for sg in (1, -1):
        E = H.sub(yaw=27.0 * sg, pitch=8.0, roll=-13.0 * sg, at=(10.3, 3.3 * sg, 3.6))      # the eyes: small, slanted, deep-set
        F.cut(E.E((0.2, 0, 0), (0.95, 1.4, 0.72)), k=0.3)
        # (no furrow is cut from the eye down the muzzle: in aged gold it fills with patina and the lion weeps black)
        F.cut(H.E((17.45, 1.22 * sg, 1.45), (0.95, 0.72, 0.58)), k=0.25)           # the nostrils
        E = H.sub(yaw=30.0 * sg, pitch=-6.0, at=(EARS[0][0], EARS[0][1] * sg, EARS[0][2]))      # the ears: round shells, far apart, turned to
        F.add(E.E((0, 0, 0), (1.4, 2.5, 2.7)), k=0.35)                             # the front - put on after the locks: they stand out of the mane
        F.cut(E.E((1.15, 0.0, 0.1), (0.75, 1.7, 1.9)), k=0.35)
        F.add(E.E((0.55, 0.0, -0.9), (0.55, 0.9, 1.0)), k=0.3)                     # (the tuft in the cup)
    F.cut(H.C((17.9, 0, 0.35), (17.3, 0, -2.3), 0.48, 0.44), k=0.3)                # the cleft of the upper lip
    F.cut(H.E((9.6, 0, 5.3), (1.7, 0.75, 0.7)), k=0.9)                             # a shallow furrow between the brows

    F.clip(SD.Plane((0, 0, -1), (0, 0, 0), B.f))             # it lies on its plinth: flat underneath

    # ---- teeth and claws (parts of their own)
    teeth = []
    for sg, tag in ((1, "l"), (-1, "r")):
        up_ = [(15.2, 2.6 * sg, -1.8), (15.4, 2.72 * sg, -3.3), (15.0, 2.76 * sg, -4.9)]
        if chipped and tag == "l":
            up_ = up_[:2]
        teeth.append(tooth(H, f"fang_u{tag}", up_, [0.86, 0.7, 0.12][:len(up_)], "fang"))
        teeth.append(tooth(HJ, f"fang_l{tag}", [(10.1, 2.2 * sg, -1.0), (10.4, 2.3 * sg, 0.6), (10.0, 2.35 * sg, 2.3)], [0.84, 0.7, 0.11], "fang"))
        for i, y in enumerate((0.5, 1.4)):
            teeth.append(tooth(H, f"inc_u{tag}{i}", [(17.05 - 0.3 * i, y * sg, -2.2), (17.1 - 0.3 * i, y * sg, -2.9)], [0.34, 0.16]))
            teeth.append(tooth(HJ, f"inc_l{tag}{i}", [(11.95 - 0.3 * i, y * 0.9 * sg, -0.75), (12.0 - 0.3 * i, y * 0.9 * sg, -0.1)], [0.3, 0.15]))
        for i, dy in enumerate(toes_f):                                            # the forepaws' claws
            x = 29.2 - 0.34 * abs(dy)
            teeth.append(tooth(B, f"claw_f{tag}{i}", [(x - 0.9, sg * 6.2 + dy, 1.9), (x + 0.35, sg * 6.2 + dy, 1.25), (x + 0.95, sg * 6.2 + dy, 0.3)], [0.5, 0.4, 0.08], "claw"))
        for i, dy in enumerate(toes_h):
            x = -2.45 - 0.3 * abs(dy)
            teeth.append(tooth(B, f"claw_h{tag}{i}", [(x - 0.7, sg * 9.9 + dy, 1.6), (x + 0.3, sg * 9.9 + dy, 1.05), (x + 0.75, sg * 9.9 + dy, 0.25)], [0.42, 0.33, 0.07], "claw"))
    mouth = (H.P(13.0, 0, -2.6) + HJ.P(9.4, 0, -0.4)) / 2
    marks = dict(
        eye_l=H.P(10.32, 3.3, 3.6), eye_r=H.P(10.32, -3.3, 3.6),
        eye_axis_l=SD.unit(H.sub(yaw=27.0, pitch=8.0).V(1, 0, 0)), eye_axis_r=SD.unit(H.sub(yaw=-27.0, pitch=8.0).V(1, 0, 0)),
        eye_up_l=SD.unit(H.sub(yaw=27.0, pitch=8.0, roll=-13.0).V(0, 0, 1)), eye_up_r=SD.unit(H.sub(yaw=-27.0, pitch=8.0, roll=13.0).V(0, 0, 1)),
        eye_r_px=0.72 * H.s,
        mouth=mouth, roar=SD.unit(H.V(1, 0, 0) + HJ.V(1, 0, 0)), forward=B.V(1, 0, 0), up=B.V(0, 0, 1), left=B.V(0, 1, 0),
        head=H.P(6.0, 0, 1.5), head_fwd=H.V(1, 0, 0), head_up=H.V(0, 0, 1), head_left=H.V(0, 1, 0), nose=H.P(17.9, 0, 1.6), crown=H.P(2.0, 0, 9.2),
        brow=H.P(8.6, 0, 5.6), chin=HJ.P(12.6, 0, -2.6), locks=float(len(lock_recs)), length=56.0 * s)
    return dict(fields=dict(gold=F), teeth=teeth, marks=marks, kits=dict(body=B, neck=N, head=H, jaw=HJ), locks=lock_recs, mane=M)


POINTS = ("eye_l", "eye_r", "mouth", "head", "nose", "crown", "brow", "chin")


def shift(sc, delta):
    """Moves a finished sculpt (its fields, teeth, marks, kits and locks) by delta px."""
    d = np.asarray(delta, np.float64)
    for F in list(sc["fields"].values()) + ([sc["mane"]] if sc.get("mane") is not None else []):
        F.lo = F.lo + d
        F.ax = [F.ax[i] + d[i] for i in range(3)]
    sc["teeth"] = [(n, [np.asarray(p) + d for p in pts], r, role) for (n, pts, r, role) in sc["teeth"]]
    for k in POINTS:
        if k in sc["marks"]:
            sc["marks"][k] = np.asarray(sc["marks"][k]) + d
    for kit in sc["kits"].values():
        if isinstance(kit, Kit):
            kit.f.o = kit.f.o + d
    for L in sc["locks"]:
        L["pts"] = L["pts"] + d
    return sc
