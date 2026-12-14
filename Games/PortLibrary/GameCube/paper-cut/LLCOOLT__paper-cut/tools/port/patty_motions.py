#!/usr/bin/env python3
"""Patty's animations (Luigi's sixth partner, the disc's unused c_lp_hannya) as an
anim recipe (tools/port/anim_recipe.py; port/include/port/anim_recipe.h): our numbers only. The game makes them
from the player's disc at startup (luigi_model_pc.c): nothing of the disc is in the repository.

Patty's model has the enemy Spania's rig (c_hannya: the same groups, shapes, vertices and nodes; only the texture
binds differ), but only stand, talk and idle. So the moves a partner needs come from two places:
  - the Spania's own animations (walk, run, attack, hurt, sleep, dizzy, cheer), copied onto Patty's rest by
    "from_model", their texture switches mapped by image name ("tex"). The Spania's angry, closed and crossed eyes
    and its darker hurt rings have no image on Patty (his eyes have two frames: the burger set's and the rainbow
    set's), so those switches keep his own; the eyes' looks are done by squashing and turning the eye cards about
    their own centres, as the Spania's own cheer (X_1) does.
  - our tracks over a still of his own stand (S_1's first frame): the spins, the hops, the rings fanning out.

Every motion of ours moves his layers (each locator keyed over time, the top moving most and following, as the
Spania's own walk, hurt and dizzy do), never the whole of him squashed, stretched, shaken or tilted;
the one whole-body channel keyed is the turn of a spin move (his own A_3 is the Spania's spin), and the stack moves
under it. Under every animation, the disc's own too, lies one rest of ours (TALL, SPREAD): he stands about 17.4
units, as tall as the other friends, instead of the disc's 12.

The rig, by group: locator7 the whole body (its pivot at his feet), locator1 the bun top (pPlane4), locator2 the
brows and eyes (pPlane10; pPlane8 his right eye, pPlane9 his left), locator3 the face ring and teeth (pPlane2),
locator4 the patty (pPlane5), locator5 the lettuce (pPlane1), locator6 the bottom bun (pPlane3). The locators turn
about his feet; each card (pPlaneN) about its own centre.

  patty_motions.py [--out port/assets/luigi/art/recipes/patty.anim]
                   [--inc port/src/common/luigi_patty_recipe.inc] [--check]
"""
import argparse
import json
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(REPO, "port", "assets", "luigi", "art", "recipes", "patty.anim")
INC = os.path.join(REPO, "port", "src", "common", "luigi_patty_recipe.inc")
SYMBOL = "kLuigiPattyRecipe"

BODY, BUN, BROWS, FACE, PATTY, LETTUCE, BOTTOM = ("locator7", "locator1", "locator2", "locator3", "locator4",
                                                   "locator5", "locator6")
EYE_R, EYE_L = "pPlane8", "pPlane9"
RINGS = (BUN, PATTY, LETTUCE, BOTTOM)  # (the plain rings; the face and the eyes stay his face)
WHEEL, RADIUS = (0.0, 9.2), 7.0  # (Layer Toss: the rings' wheel about his face, model units)

# the Spania's texture switches Patty has no image for: his own rest (anim_recipe.py "tex")
TEX = {"wa.2": "", "R_me.2": "", "R_me.3": "", "R_me.4": "", "L_me.2": "", "L_me.3": "", "L_me.4": ""}


def spania(name, **kw):
    """the Spania's animation `name` on Patty"""
    d = {"from": name, "from_model": "c_hannya"}
    d.update(kw)
    return d


def still(end, loop=False, add=None, src="S_1"):
    """his own stand's first frame, held `end` frames, with our tracks"""
    d = {"from": src, "range": [0, 0], "end": end, "loop": loop}
    if add:
        d["add"] = add
    return d


def put(add, group, chan, pts):
    add.setdefault(group, {})[chan] = [list(p) for p in pts]
    return add


def lin(*pts):
    """keys joined in straight lines"""
    return [(t, v, "linear") for t, v in pts]


def spin(t0, t1, turns, ease_in=False, ease_out=False):
    """ry turning `turns` times between t0 and t1 (degrees); eased by more keys where asked"""
    deg = 360.0 * turns
    if not ease_in and not ease_out:
        return lin((t0, 0.0), (t1, deg))
    n = 8
    pts = []
    for i in range(n + 1):
        u = i / n
        if ease_in and ease_out:
            w = u * u * (3 - 2 * u)
        elif ease_in:
            w = u * u
        else:
            w = 1 - (1 - u) * (1 - u)
        pts.append((round(t0 + (t1 - t0) * u, 3), round(deg * w, 3), "linear"))
    return pts


def turn(add, pts, end, loop=False, lag=1.5, lagdeg=18.0):
    """a spin of his: every layer turns about his feet (ry), the bottom first. A one-shot: each layer's keys later by
    lag * its height (frames, kept inside the clip); a loop: each layer behind by lagdeg * its height (degrees, the
    loop still whole turns), so the stack twists as it spins instead of turning as one card"""
    for g, h in LAYERS:
        if loop:
            rows = [(t, round(v - lagdeg * h, 3)) + tuple(e) for t, v, *e in pts]
        else:
            rows = []
            for t, v, *e in pts:
                row = (round(min(t + lag * h, end), 3), v) + tuple(e)
                if rows and rows[-1][0] == row[0]:
                    rows[-1] = row
                else:
                    rows.append(row)
        put(add, g, "ry", rows)
    return add


def eyes(add, pts_sx, pts_sy, rz=None):
    """both eye cards narrowed or shut (and turned, his right one by rz and his left the other way) about their
    centres. Never scaled (round 3: no scale keys at all): an eye card tips back about its own middle (rx) until it
    shows as tall as the height asked, `pts_sy` (1 open .. 0.25 a slit); pts_sx, how wide, kept for the curves'
    sake and not drawn (a card that only turns can't widen)"""
    (pts_sx)
    tip = [(t, round(math.degrees(math.acos(max(0.0, min(1.0, v)))), 2)) + tuple(e) for t, v, *e in pts_sy]
    for g, sign in ((EYE_R, 1), (EYE_L, -1)):
        put(add, g, "rx", tip)
        if rz is not None:
            put(add, g, "rz", [(t, sign * v) + tuple(e) for t, v, *e in rz])
    return add


def closed_eyes(add, end):
    """the Spania's cheer's closed eyes (its X_1: the cards 1.56 wide, a quarter high)"""
    return eyes(add, [(0, 1.56), (end, 1.56)], [(0, 0.25), (end, 0.25)])


# ---- his height: a rest of our own under every animation ("Patty is too short") ----
# The disc's c_lp_hannya stands 12 units, the other friends 14-18 (Hayzee 16.4, Blooey 17.7). Every animation he
# has (the disc's own stand, talk and idle too, remade from themselves) gets the same rest under its keys: the stack
# drawn 1.2 times as tall and its layers opened up a little, the bun highest, so he stands about 17.4. A rest, held
# the whole clip (never keyed over time); the motion is in each clip's own layer keys over it.
TALL = 1.2
SPREAD = {BUN: 3.0, BROWS: 2.2, FACE: 2.2, PATTY: 1.4, LETTUCE: 0.7}
REST = [(BODY, "sy", TALL)] + [(g, "ty", v) for g, v in SPREAD.items()]
DISC_OWN = ("Z_1", "S_1", "T_1", "Z_2", "S_2", "T_2")

# the layers bottom to top, each with its height in the stack (0 his feet .. 1 the bun): the motion of a layer is
# scaled by it (the top moves most) and lagged by it (the top follows), the overlap that makes a stack read as one
# body instead of one card
LAYERS = ((BOTTOM, 0.0), (LETTUCE, 0.2), (PATTY, 0.4), (FACE, 0.6), (BROWS, 0.65), (BUN, 1.0))
UPPER = tuple(x for x in LAYERS if x[1] > 0.0)
# (the card centres in the disc's stand, for a layer put somewhere absolute: the pile he falls into)
CENTRE = {BUN: 10.26, BROWS: 7.0, FACE: 6.2, PATTY: 4.61, LETTUCE: 3.17, BOTTOM: 1.72}


def with_rest(spec):
    """the rest (TALL, SPREAD) under one animation's own keys: a multiplied channel's values times it, an added
    one's plus it, or a key of it alone"""
    add = spec.setdefault("add", {})
    for g, c, v in REST:
        pts = add.setdefault(g, {}).get(c)
        if pts is None:
            add[g][c] = [[0, v]]
        else:
            add[g][c] = [[p[0], round(p[1] * v if c[0] == "s" else p[1] + v, 4)] + list(p[2:]) for p in pts]
    return spec


def stack(add, chan, keys, lag=0.0, scaled=True, layers=UPPER, end=None):
    """chan on every layer from one curve `keys` [(frame, value)]: times the layer's height when scaled, its keys
    later by lag * height frames (kept inside the clip)"""
    for g, h in layers:
        pts = []
        for t, v in keys:
            tt = t + lag * h
            if end is not None:
                tt = min(tt, end)
            pts.append((round(tt, 3), round(v * (h if scaled else 1.0), 4)))
        dedup = []
        for p in pts:
            if dedup and dedup[-1][0] == p[0]:
                dedup[-1] = p
            else:
                dedup.append(p)
        put(add, g, chan, dedup)
    return add


def wave(add, chan, period, amp, cycles=1, phase=0.9, base=0.0, step=2, shape="sin", layers=UPPER, scaled=True,
         offset=0.0):
    """a looping wave up the stack (a clip of `period` * `cycles` frames): each layer `amp` (times its height when
    scaled) about `base`, later up the stack by `phase` (radians a unit of height); seamless at the loop"""
    end = period * cycles
    for g, h in layers:
        pts = []
        for t in range(0, end + 1, step):
            x = 2 * math.pi * t / period - phase * h + offset
            s = math.sin(x) if shape == "sin" else abs(math.sin(x / 2))
            pts.append((t, round(base * (h if scaled else 1.0) + amp * (h if scaled else 1.0) * s, 4)))
        put(add, g, chan, pts)
    return add


def own_moves(a):
    """his own walk, run, hurt, dizzy, sleep, peril and wind-up: his layers keyed over his stand (round 3: the
    Spania's clips, made for its spiked shell and its own height, are no longer his)"""
    # W_1 walk: two waddling steps a loop, the bottom ring rocking like feet, the stack swaying side to side and
    # bobbing each step, the top following; leaning a little into the walk
    add = {}
    wave(add, "ty", 20, 1.4, cycles=2, phase=0.8, shape="bounce")
    wave(add, "tx", 40, 2.0, phase=1.0)
    wave(add, "rz", 40, 6.0, layers=((BOTTOM, 1.0),), scaled=False)
    wave(add, "rz", 40, 3.0, phase=1.5)
    stack(add, "rx", [(0, 4.0), (40, 4.0)])
    a["W_1"] = still(40, loop=True, add=add)
    # R_1 run: the same, faster and bigger, leaning hard forward
    add = {}
    wave(add, "ty", 10, 1.8, cycles=2, phase=0.8, step=1, shape="bounce")
    wave(add, "tx", 20, 2.0, phase=1.0, step=1)
    wave(add, "rz", 20, 10.0, step=1, layers=((BOTTOM, 1.0),), scaled=False)
    wave(add, "rz", 20, 5.0, phase=1.5, step=1)
    stack(add, "rx", [(0, 10.0), (20, 10.0)])
    eyes(add, [(0, 1.05), (20, 1.05)], [(0, 0.9), (20, 0.9)])
    a["R_1"] = still(20, loop=True, add=add)
    a["W_2"] = json.loads(json.dumps(a["W_1"]))
    a["R_2"] = json.loads(json.dumps(a["R_1"]))
    # D_1 hurt: knocked apart, the layers flung up and back off each other, rattling; eyes squeezed shut
    add = eyes({}, [(0, 1.3), (12, 1.3)], [(0, 0.35), (12, 0.35)])
    wave(add, "ty", 6, 0.5, cycles=2, base=4.0, phase=2.0, step=1)
    stack(add, "tx", [(0, -2.0), (12, -2.0)])
    wave(add, "rz", 6, 9.0, cycles=2, phase=2.0, step=1)
    a["D_1"] = still(12, loop=True, add=add)
    # Q_1 frozen stiff: crouched, shivering
    add = eyes({}, [(0, 1.3), (16, 1.3)], [(0, 0.35), (16, 0.35)])
    stack(add, "ty", [(0, -1.2), (16, -1.2)])
    wave(add, "tx", 4, 0.4, cycles=4, phase=2.5, step=1)
    a["Q_1"] = still(16, loop=True, add=add)
    # K_1 dizzy: the stack swirls, each layer circling a little later than the one under it; eyes spinning
    def swirl(add, period, cycles=1):
        wave(add, "tx", period, 2.0, cycles=cycles, phase=1.4)
        wave(add, "ty", period, 0.8, cycles=cycles, phase=1.4, offset=math.pi / 2)
        wave(add, "rz", period, 10.0, cycles=cycles, phase=1.4)
        return add
    add = swirl({}, 40)
    eyes(add, [(0, 1.0), (40, 1.0)], [(0, 1.0), (40, 1.0)], [(0, 0.0, "linear"), (40, 360.0, "linear")])
    a["K_1"] = still(40, loop=True, add=add)
    # D_2 long hurt: the same swirl, slower, eyes squeezed
    add = swirl({}, 46, cycles=2)
    eyes(add, [(0, 1.3), (92, 1.3)], [(0, 0.35), (92, 0.35)])
    a["D_2"] = still(92, loop=True, add=add)
    # N_1 asleep: slow breaths, the stack settling down and rising, the bun lifting last like a lid; leaning over
    add = closed_eyes({}, 100)
    wave(add, "ty", 50, 1.4, cycles=2, base=-0.8, phase=0.6, step=4)
    stack(add, "rz", [(0, 5.0), (100, 5.0)])
    a["N_1"] = still(100, loop=True, add=add)
    # X_1 in peril: a worried sway, the stack rocking slowly side to side, brows up
    add = {}
    wave(add, "rz", 25, 10.0, cycles=4, phase=1.2)
    wave(add, "tx", 50, 1.4, cycles=2, phase=1.0, step=4)
    eyes(add, [(0, 1.0), (100, 1.0)], [(0, 0.8), (100, 0.8)], [(0, 14.0), (100, 14.0)])
    a["X_1"] = still(100, loop=True, add=add)
    # A_1 wind-up: crouched, leaning in, eyes narrowed
    add = {}
    stack(add, "ty", [(0, 0.0), (4, -2.9), (6, -2.6), (8, -2.7)], lag=1.0, end=8)
    stack(add, "rx", [(0, 0.0), (6, 8.0), (8, 8.0)], lag=1.0, end=8)
    eyes(add, [(0, 1.0), (6, 1.1)], [(0, 1.0), (6, 0.7)], [(0, 0.0), (6, -18.0)])
    a["A_1"] = still(8, add=add)
    # A_2 (the disc's name for the Spania's lunge; none of his moves plays it): the wind-up sprung, the stack
    # thrown forward off the bottom ring and back; A_3 (its spin): his spin, the stack twisting
    add = {}
    stack(add, "ty", [(0, -2.7), (3, 1.6), (6, 0.0)], lag=1.0, end=8)
    stack(add, "rx", [(0, 8.0), (3, -10.0), (8, 0.0)], lag=1.0, end=8)
    a["A_2"] = still(8, add=add)
    add = {}
    turn(add, lin((0, 0.0), (6, 360.0)), 6, loop=True, lagdeg=24.0)
    stack(add, "ty", [(0, -1.0), (6, -1.0)])
    a["A_3"] = still(6, loop=True, add=add)


def anims():
    a = {}
    # ---- the disc's own (his stand, talk, idle) and the Spania's (the same rig), on his rest ----
    for n in DISC_OWN:
        a[n] = {"from": n}
    own_moves(a)

    # ---- the friends' standard set: the layers keyed, never the whole of him ----
    # J_1A jump up: crouched, then the stack springs open from the bottom, the bun last
    add = {}
    stack(add, "ty", [(0, -2.0), (3, 3.6), (5, 3.4), (8, 2.4)], lag=1.5, end=8)
    stack(add, "rx", [(0, 7.0), (4, -5.0), (8, 0.0)], lag=1.0, end=8)
    eyes(add, [(0, 1.0), (3, 1.08), (8, 1.0)], [(0, 1.0), (3, 1.12), (8, 1.05)])
    a["J_1A"] = still(8, add=add)
    # J_1B falling: the layers drift apart and sway in a wave up the stack
    add = {}
    wave(add, "ty", 16, 0.7, base=2.2)
    wave(add, "rz", 16, 7.0, phase=1.2)
    a["J_1B"] = still(16, loop=True, add=add)
    # D_3 knocked over: the stack topples backwards, the top furthest and last, each layer turning as it goes,
    # into a pile on the floor (D_5); D_4 he stacks himself back up, the bottom first
    pile = {}
    for g, h in LAYERS:
        if h == 0.0:
            continue
        fx = -10.0 * h
        rest_y = CENTRE[g] * TALL + SPREAD.get(g, 0.0) * TALL
        fy = round((2.6 + 0.3 * h - rest_y) / TALL - SPREAD.get(g, 0.0), 3)  # (before with_rest adds SPREAD)
        pile[g] = (fx, fy, -14.0 * h if g not in (FACE, BROWS) else -6.0)
    add = eyes({}, [(0, 1.3), (16, 1.3)], [(0, 0.35), (16, 0.35)])
    for g, h in LAYERS:
        if g not in pile:
            continue
        fx, fy, frz = pile[g]
        t1 = 9 + 4 * h
        put(add, g, "tx", [(0, 0.0), (3, 0.6 * h), (t1, fx)])
        put(add, g, "ty", [(0, 0.0), (3, 0.9 * h), (t1, fy), (min(t1 + 2, 16), round(fy + 0.5, 3)), (16, fy)])
        put(add, g, "rz", [(0, 0.0), (3, 8.0 * h), (t1 - 2, round(frz - 20.0 * h, 3)), (16, frz)])
    a["D_3"] = still(16, add=add)
    add = eyes({}, [(0, 1.3), (14, 1.3), (20, 1.0)], [(0, 0.35), (14, 0.35), (20, 1.0)])
    for g, h in LAYERS:
        if g not in pile:
            continue
        fx, fy, frz = pile[g]
        t0 = 1 + 10 * h
        t1 = min(t0 + 7, 20)
        put(add, g, "tx", [(0, fx), (t0, fx), (t1, 0.0)])
        put(add, g, "ty", [(0, fy), (t0, fy), (round((t0 + t1) / 2, 2), 1.5 * h + 0.6), (t1, 0.0)])
        put(add, g, "rz", [(0, frz), (t0, frz), (t1, 0.0)])
    a["D_4"] = still(20, add=add)
    add = eyes({}, [(0, 1.56)], [(0, 0.25)])
    for g, (fx, fy, frz) in pile.items():
        put(add, g, "tx", [(0, fx)])
        put(add, g, "ty", [(0, fy)])
        put(add, g, "rz", [(0, frz)])
    a["D_5"] = still(0, add=add)
    # C_1 bracing: his wind-up crouch held, the bun rattling on the stack like a lid on a boiling pot, the face and
    # patty chattering under it (sized to read at battle zoom: the bun hops a unit and a half)
    add = eyes({}, [(0, 1.1), (48, 1.1)], [(0, 0.7), (48, 0.7)], [(0, -18.0), (48, -18.0)])
    below = tuple(x for x in UPPER if x[0] != BUN)
    stack(add, "ty", [(0, -2.7), (48, -2.7)], layers=below)
    stack(add, "rx", [(0, 8.0), (48, 8.0)])
    wave(add, "ty", 6, 1.5, cycles=8, base=-2.7, step=1, shape="bounce", layers=((BUN, 1.0),), scaled=False)
    wave(add, "rz", 12, 9.0, cycles=4, step=1, layers=((BUN, 1.0),), scaled=False)
    wave(add, "rz", 4, 6.0, cycles=12, phase=2.0, step=1, layers=((PATTY, 0.4), (FACE, 0.6), (BROWS, 0.65)),
         scaled=False)
    a["C_1"] = still(48, loop=True, add=add)
    # G_1 guard: the stack clamps down on itself, the bun pressed on like a lid, leaning into the hit
    add = eyes({}, [(0, 1.0), (4, 1.3), (32, 1.3), (40, 1.0)], [(0, 1.0), (4, 0.4), (32, 0.4), (40, 1.0)])
    stack(add, "ty", [(0, 0.0), (3, -3.2), (6, -2.7), (32, -2.8), (37, 0.6), (40, 0.0)], lag=1.0, end=40)
    stack(add, "rx", [(0, 0.0), (4, 10.0), (32, 10.0), (40, 0.0)], lag=1.0, end=40)
    a["G_1"] = still(40, add=add)
    # G_2 superguard: clamped, then the stack springs open bottom to top and the bun flips over once
    add = eyes({}, [(0, 1.3), (6, 1.3), (10, 1.0)], [(0, 0.4), (6, 0.4), (10, 1.0)])
    stack(add, "ty", [(0, -2.8), (3, -3.0), (8, 4.0), (11, 3.8), (16, -0.6), (20, 0.0)], lag=1.5, end=40,
          layers=tuple(x for x in UPPER if x[0] != BUN))
    put(add, BUN, "ty", [(0, -3.2), (4, -3.2), (10, 6.5), (16, 6.0), (21, 0.0), (23, -0.8), (26, 0.0)])
    put(add, BUN, "ry", spin(8, 22, 1, ease_in=True, ease_out=True))
    a["G_2"] = still(40, add=add)
    a["I_1"] = {"from": "T_1", "range": [0, 10], "end": 10, "loop": False}
    # O_1 appeal: a dip, then he tips his bun like a hat: it lifts off, turns over twice in the air and lands back,
    # a ripple running up the stack under it; eyes shut, pleased
    add = {}
    stack(add, "ty", [(0, 0.0), (5, -2.2), (10, 1.4), (16, 0.0)], lag=2.0, end=56,
          layers=tuple(x for x in UPPER if x[0] != BUN))
    stack(add, "tx", [(10, 0.0), (18, 1.8), (26, -1.8), (34, 1.1), (42, 0.0)], lag=3.0, end=56,
          layers=tuple(x for x in UPPER if x[0] != BUN))
    put(add, BUN, "ty", [(0, 0.0), (5, -1.2), (12, 3.0), (18, 6.0), (34, 6.2), (42, 0.0), (45, -0.6), (49, 0.0)])
    put(add, BUN, "ry", spin(12, 40, 2, ease_in=True, ease_out=True))
    put(add, BUN, "rz", [(0, 0.0), (14, -16.0), (24, 10.0), (34, -6.0), (42, 0.0)])
    closed = [(0, 1.0), (40, 1.0), (44, 1.56), (52, 1.56), (56, 1.0)]
    eyes(add, closed, [(t, 1.0 if v == 1.0 else 0.25) for t, v in closed])
    a["O_1"] = still(56, add=add)
    # Y_1 pleased: a happy bounce rippling up the stack, eyes shut
    add = closed_eyes({}, 14)
    wave(add, "ty", 14, 2.6, shape="bounce", phase=1.0, step=1)
    a["Y_1"] = still(14, loop=True, add=add)

    # ---- Spin Hop (A_1A spin-up, A_1B hop, A_1C bounce back, A_1D landing on a foe, A_1E the Stylish) ----
    # (a spin is his move: the turn is about his feet, but the stack moves under it, crouching and flaring out)
    add = {}
    turn(add, spin(0, 24, 2, ease_in=True), 24)
    stack(add, "ty", [(0, 0.0), (6, -2.8), (10, -2.6), (18, -1.6), (24, -1.8)], lag=1.5, end=24)
    stack(add, "tx", [(0, 0.0), (8, 0.0), (24, 1.6)], lag=2.0, end=24)
    eyes(add, [(0, 1.0), (6, 1.1), (24, 1.1)], [(0, 1.0), (6, 0.7), (24, 0.7)], [(0, 0.0), (6, -18.0), (24, -18.0)])
    a["A_1A"] = still(24, add=add)
    add = {}
    turn(add, lin((0, 0.0), (8, 360.0)), 8, loop=True)
    wave(add, "ty", 8, 0.6, base=2.4)
    a["A_1B"] = still(8, loop=True, add=add)
    # A_1C: back on the floor, the bottom stops first and the layers pile down on it, spring and settle; the spin
    # runs down
    add = {}
    turn(add, spin(0, 18, 1, ease_out=True), 20)
    stack(add, "ty", [(0, 1.8), (3, -3.2), (5, -3.0), (10, 1.6), (15, -0.4), (18, 0.0)], lag=2.0, end=20)
    stack(add, "rz", [(0, 0.0), (4, 6.0), (10, -4.0), (16, 0.0)], lag=2.0, end=20)
    a["A_1C"] = still(20, add=add)
    add = {}
    stack(add, "ty", [(0, 1.4), (2, -3.2), (4, -3.0), (7, 1.2), (10, -0.3), (12, 0.0)], lag=1.0, end=12)
    eyes(add, [(0, 1.1), (2, 1.3), (7, 1.1)], [(0, 0.7), (2, 0.4), (7, 0.7)], [(0, -18.0), (12, -18.0)])
    a["A_1D"] = still(12, add=add)
    add = {}
    stack(add, "ty", [(0, 0.0), (4, -2.2), (9, 2.4), (16, 0.0)], lag=2.0, end=30,
          layers=tuple(x for x in UPPER if x[0] != BUN))
    put(add, BUN, "ty", [(0, 0.0), (4, -1.2), (10, 4.5), (18, 5.0), (24, 0.0), (26, -0.5), (30, 0.0)])
    put(add, BUN, "ry", spin(8, 24, 1, ease_in=True, ease_out=True))
    closed = [(0, 1.0), (8, 1.0), (10, 1.56), (26, 1.56), (30, 1.0)]
    eyes(add, closed, [(t, 1.0 if v == 1.0 else 0.25) for t, v in closed])
    a["A_1E"] = still(30, add=add)

    # ---- Top Spin (A_2A rev, A_2B whirl across, A_2C wobble stop) ----
    # (the move turns the unit faster and faster while it revs and whirls: his pose under it crouches, shivers up the
    # stack and, in the whirl, bends back, the top trailing)
    add = {}
    wave(add, "rz", 4, 8.0, cycles=2, phase=1.6, step=1)
    wave(add, "tx", 8, 1.2, phase=1.2, step=1)
    wave(add, "ty", 4, 0.6, cycles=2, phase=1.0, step=1, base=-2.0)  # (crouched, juddering)
    eyes(add, [(0, 1.1), (8, 1.1)], [(0, 0.7), (8, 0.7)], [(0, -18.0), (8, -18.0)])
    a["A_2A"] = still(8, loop=True, add=add)
    add = {}
    stack(add, "tx", [(0, -3.0), (6, -3.0)])
    stack(add, "rz", [(0, -14.0), (6, -14.0)])
    wave(add, "ty", 6, 0.8, phase=1.4, step=1)
    eyes(add, [(0, 1.1), (6, 1.1)], [(0, 0.7), (6, 0.7)], [(0, -18.0), (6, -18.0)])
    a["A_2B"] = still(6, loop=True, add=add)
    add = {}
    turn(add, spin(0, 24, 1, ease_out=True), 30)  # (starts at the rev's top speed, 30 a frame)
    stack(add, "rz", [(0, -18.0), (6, 15.0), (12, -10.0), (18, 6.0), (24, -3.0), (30, 0.0)], lag=2.0, end=30)
    stack(add, "rx", [(0, 9.0), (6, -9.0), (12, 6.0), (18, -3.0), (24, 1.5), (30, 0.0)], lag=2.0, end=30)
    stack(add, "tx", [(0, -3.0), (8, 0.8), (16, 0.0)], lag=1.0, end=30)
    eyes(add, [(0, 1.0), (30, 1.0)], [(0, 1.0), (30, 1.0)], [(0, 0.0), (6, 16.0), (12, -12.0), (18, 8.0), (24, -4.0),
                                                              (30, 0.0)])
    a["A_2C"] = still(30, add=add)

    # ---- Layer Toss (A_3A rings fan out, A_3B fling, A_3C rings back) ----
    # the rings fanned out in a wheel about his face (centre WHEEL, radius RADIUS): each ring's place on it (degrees,
    # 0 to his left on screen, counter-clockwise) and its card's centre in the stack (the cards' pivots)
    wheel_at = {BUN: 90.0, LETTUCE: 0.0, BOTTOM: 270.0, PATTY: 180.0}
    home = {BUN: (0.0, 10.26), PATTY: (0.0, 4.61), LETTUCE: (0.0, 3.17), BOTTOM: (0.0, 1.72)}

    def wheel(g, deg):
        """(tx, ty, rz) putting ring g at `deg` on the wheel"""
        r = math.radians(deg)
        x, y = WHEEL[0] + RADIUS * math.cos(r), WHEEL[1] + RADIUS * math.sin(r)
        rz = 10.0 * math.cos(r)  # (kept level as on a Ferris wheel, the side ones banked a little)
        # (the locator turns the card about his feet, then moves it: the card's centre turned, taken off)
        q = math.radians(rz)
        cx, cy = home[g]
        return (round(x - (cx * math.cos(q) - cy * math.sin(q)), 3), round(y - (cx * math.sin(q) + cy * math.cos(q)), 3),
                round(rz, 3))

    def rings_wheel(add, pts):
        """the rings on the wheel: pts [(frame, how far out 0..1, the wheel turned by degrees)]"""
        for g in RINGS:
            rows = {"tx": [], "ty": [], "rz": []}
            for t, k, turn in pts:
                x, y, rz = wheel(g, wheel_at[g] + turn)
                rows["tx"].append((t, round(x * k, 3)))
                rows["ty"].append((t, round((y - SPREAD.get(g, 0.0)) * k, 3)))
                rows["rz"].append((t, round(rz * k, 3)))
            for c, p in rows.items():
                put(add, g, c, p)
    add = {}
    rings_wheel(add, [(0, 0.0, 0.0), (6, 0.45, 20.0), (14, 1.08, 50.0), (20, 1.0, 60.0)])
    stack(add, "ty", [(0, 0.0), (5, -1.8), (12, 1.0), (20, 0.0)], lag=1.0, end=20, layers=((FACE, 0.6), (BROWS, 0.65)))
    eyes(add, [(0, 1.0), (8, 1.1), (20, 1.1)], [(0, 1.0), (8, 0.75), (20, 0.75)], [(0, 0.0), (8, -14.0), (20, -14.0)])
    a["A_3A"] = still(20, add=add)
    add = {}
    # (the wheel whirls one whole turn about his face as a ring flies: it ends as it began)
    rings_wheel(add, [(t, 1.0, 60.0 + 360.0 * (1 - (1 - t / 16.0) ** 2)) for t in range(0, 17, 2)])
    put(add, FACE, "rz", [(0, 0.0), (4, 12.0), (8, -10.0), (14, 0.0)])
    put(add, BROWS, "rz", [(0, 0.0), (4, 14.0), (8, -12.0), (14, 0.0)])
    stack(add, "ty", [(0, 0.0), (3, -1.3), (6, 1.8), (8, 1.6), (12, 0.0)], lag=1.0, end=16, layers=((FACE, 0.6), (BROWS, 0.65)))
    eyes(add, [(0, 1.1), (16, 1.1)], [(0, 0.75), (4, 0.5), (10, 0.75), (16, 0.75)], [(0, -14.0), (16, -14.0)])
    a["A_3B"] = still(16, add=add)
    # A_3D the aim, held while the sight is steered and between shots: the wheel rocks a little either side of
    # where A_3A leaves it and A_3B ends (60), +-15, breathing out and in, so no change of pose jumps
    add = {}
    rings_wheel(add, [(0, 1.0, 60.0), (16, 1.1, 75.0), (32, 1.0, 60.0), (48, 1.1, 45.0), (64, 1.0, 60.0)])
    wave(add, "ty", 32, 0.8, cycles=2, phase=0.6, step=4, layers=((FACE, 0.6), (BROWS, 0.65)), scaled=False)
    eyes(add, [(0, 1.1), (64, 1.1)], [(0, 0.75), (28, 0.75), (30, 0.3), (33, 0.75), (64, 0.75)],
         [(0, -14.0), (64, -14.0)])
    a["A_3D"] = still(64, loop=True, add=add)
    add = {}
    rings_wheel(add, [(0, 1.0, 60.0), (6, 1.06, 40.0), (16, 0.0, 0.0), (20, 0.0, 0.0)])
    stack(add, "ty", [(0, 0.0), (14, 0.0), (16, -1.8), (18, 0.4), (20, 0.0)], lag=1.0, end=20, layers=((FACE, 0.6), (BROWS, 0.65)))
    eyes(add, [(0, 1.1), (12, 1.1), (20, 1.0)], [(0, 0.75), (12, 0.75), (20, 1.0)], [(0, -14.0), (12, -14.0),
                                                                                       (20, 0.0)])
    a["A_3C"] = still(20, add=add)

    # ---- Spin Ride (field: F_1 spin-up, F_2 the ride, F_3 the hover) ----
    add = {}
    turn(add, spin(0, 20, 2, ease_in=True), 20)
    # (Luigi hops on: the stack gives under him, the top most, and holds a little low)
    stack(add, "ty", [(0, 0.0), (5, -3.0), (8, -2.8), (13, -1.0), (20, -1.5)], lag=1.5, end=20)
    stack(add, "tx", [(0, 0.0), (8, 0.0), (20, 0.5)], lag=2.0, end=20)
    a["F_1"] = still(20, add=add)
    add = {}
    turn(add, spin(0, 12, 1), 12, loop=True)
    wave(add, "ty", 12, 0.7, base=-1.5, phase=1.0, step=1)
    stack(add, "tx", [(0, 0.5), (12, 0.5)])
    a["F_2"] = still(12, loop=True, add=add)
    add = {}
    turn(add, spin(0, 8, 1), 8, loop=True, lagdeg=30.0)
    # (the hover: the lower rings hang down off him and fan out, flung by the spin)
    for g, dy, dx in ((PATTY, -0.5, 0.4), (LETTUCE, -1.2, 0.8), (BOTTOM, -2.0, 1.2)):
        put(add, g, "ty", [(0, dy), (4, round(dy * 1.4, 3)), (8, dy)])
        put(add, g, "tx", [(0, dx), (4, round(dx * 1.5, 3)), (8, dx)])
    eyes(add, [(0, 1.1), (8, 1.1)], [(0, 0.7), (8, 0.7)])
    a["F_3"] = still(8, loop=True, add=add)
    return a


WHOLE = (BODY, "|locator8")  # the root and the group that holds it: the whole of him, never keyed
SCALES = ("sx", "sy", "sz")


def guard(recipe):
    """no clip keys the whole model or uses a scale as animation (owner 12-11): the one exception, the fixed rest
    proportion (REST: the root's sy, one key, TALL), is the same in every clip. Raises with the offenders"""
    bad = []
    rest = {(g, c): [[0, v]] for g, c, v in REST if c in SCALES}
    for name, spec in recipe["anims"].items():
        if spec.get("from_model"):
            bad.append("%s: another model's clip (its own whole-body keys)" % name)
        for g, chans in (spec.get("add") or {}).items():
            for c, pts in chans.items():
                if (g, c) in rest and [list(p[:2]) for p in pts] == rest[(g, c)]:
                    continue
                if g in WHOLE or g.lstrip("|") in WHOLE:
                    bad.append("%s: %s %s (the whole model)" % (name, g, c))
                elif c in SCALES:
                    bad.append("%s: %s %s (a scale as animation)" % (name, g, c))
    if bad:
        raise SystemExit("patty_motions: whole-model or scale keys:\n  " + "\n  ".join(bad))


def recipe():
    return {
        "_help": "Patty (Luigi's sixth partner) on the disc's own model of him, c_lp_hannya: the moves a partner "
                 "needs, made at startup from his own stand and the Spania's (c_hannya, the same rig) animations by "
                 "tools/port/anim_recipe.py. Our numbers only. Made by tools/port/patty_motions.py: don't edit.",
        "model": "c_lp_hannya",
        "tex": TEX,
        "anims": {n: with_rest(s) for n, s in anims().items()},
    }


def checked_recipe():
    r = recipe()
    guard(r)
    return r


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=OUT)
    ap.add_argument("--inc", default=INC)
    ap.add_argument("--check", action="store_true", help="the files are up to date (1 if not)")
    a = ap.parse_args(argv)
    sys.path.insert(0, HERE)
    import anim_recipe
    r = checked_recipe()  # (fails on a whole-model or scale key: guard)
    text = json.dumps(r, indent=1) + "\n"
    rel = os.path.relpath(a.out, REPO).replace(os.sep, "/")
    inc = anim_recipe.cinc_text(r, SYMBOL, rel)
    bad = 0
    for path, want in ((a.out, text), (a.inc, inc)):
        try:
            old = open(path, encoding="utf-8").read()
        except OSError:
            old = None
        if a.check:
            if old != want:
                print("%s: out of date (run patty_motions.py)" % path)
                bad = 1
            continue
        if old != want:
            os.makedirs(os.path.dirname(os.path.abspath(path)), exist_ok=True)
            open(path, "w", encoding="utf-8", newline="\n").write(want)
    print("patty: %d animations (%s)" % (len(r["anims"]), " ".join(r["anims"])))
    return bad


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
