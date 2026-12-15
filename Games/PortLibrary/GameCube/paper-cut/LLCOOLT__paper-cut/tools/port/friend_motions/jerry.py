#!/usr/bin/env python3
"""Jerry's animations (Luigi's Bob-omb friend, the disc's c_lp_bom, in Bobbery's slot): his clips in
port/assets/luigi/friend_anims.bin, authored here as keyed tracks of his own parts. Our numbers only: each clip is
his model's rest (S_1's first frame) with our tracks on top, made by anim_recipe.make; nothing of the disc is
written but what the pack has always held (each clip's deltas from the model's own values).

Every clip moves his parts: no whole-model squash, stretch, swell, scale pulse, wobble, shake or tilt of the unit.
His body leans and bobs over his feet, the feet step, plant and roll, the fuse sways, quivers and burns down, and
the wind-up key on his back turns about its stem (shown only while he winds himself).

The rig (c_lp_bom, facing left: his front is -x; units are the model's, about 12 high):
  |locator1 > locator2 (the whole model: never keyed here)
    pPlane2  the body (pivot at its bottom middle: a lean turns it over his feet)
      pPlane3  the fuse (pivot at its base; behind the body, so sunk down it burns shorter)
      locator3 > pPlane4  the wind-up key (locator3 hidden at rest; the key turns about its stem: rx)
    locator5 > pPlane6  the foot on the side he faces   locator4 > pPlane5  the foot under his back
  (the locators carry a foot's step, tx ty; the plane its roll, rz about the foot's middle)

The pack: the c_lp_bom entry of friend_anims.bin (an LUFR of LUPKs, luigi_model_pc.c). Only the clips named in
anims() are rebuilt; every other clip of his, and every other friend's entry, stays byte for byte.

  jerry.py --disc ISO_OR_DIR [--pack port/assets/luigi/friend_anims.bin] [--out FILE]
           [--sheet OUT.png [--anims A,B]]
"""
import argparse
import math
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.dirname(HERE)
REPO = os.path.dirname(os.path.dirname(PORT))
sys.path.insert(0, PORT)

import ttyd_anim as T  # noqa: E402

PACK = os.path.join(REPO, "port", "assets", "luigi", "friend_anims.bin")
MODEL = "c_lp_bom"
SIZE, CRC = 6396, 0x1FF2F6C3

BODY, FUSE, KEYL, KEY = "pPlane2", "pPlane3", "locator3", "pPlane4"
# the feet: FRONT the one on the side he faces (-x; drawn behind the body), BACK the one under his back (+x; drawn
# in front of it)
FRONT, BACK = "locator5", "locator4"  # the feet's steps
FRONT_ROLL, BACK_ROLL = "pPlane6", "pPlane5"  # the feet's rolls
KEY_VIS = 5  # locator3's visibility index: on while he winds himself
# clips the pack didn't have: the disc's own stand, talk and idle (ours replace them by name in the merge) and the
# Big Bang build-up's second stage
ADDED = ("S_1", "T_1", "Z_1", "A_2C")
WHOLE = ("locator1", "locator2")  # the whole model's groups: never keyed
SCALE_FIELDS = (3, 4, 5)  # sx sy sz: never keyed on any part


# ------------------------------------------------------------- helpers ----

def put(add, group, chan, pts):
    """a track: [(frame, value[, ease])] added to group's channel (rz etc. in degrees)"""
    add.setdefault(group, {})[chan] = [[round(float(p[0]), 3), round(float(p[1]), 4)] + list(p[2:]) for p in pts]
    return add


def lin(*pts):
    return [(t, v, "linear") for t, v in pts]


def loop(period, n, fn):
    """n samples of fn(u), u = 0..1 over the period, the last the first again (a seamless loop)"""
    pts = [(period * i / n, fn(i / n)) for i in range(n)]
    pts.append((period, fn(0.0)))
    return pts


def quiver(t0, t1, base, amp, every=4):
    """a fuse's fizz: base +/- amp alternating every `every` frames from t0 to t1 (ends on base)"""
    pts, t, s = [], t0, 1
    while t < t1:
        pts.append((t, base + s * amp))
        s = -s
        t += every
    pts.append((t1, base))
    return pts


def spec(end, add, is_loop=False, key=False):
    d = {"from": "S_1", "range": [0, 0], "end": end, "loop": is_loop, "add": add}
    if key:
        d["key"] = True  # (ours: the wind-up key shown; taken off before anim_recipe.make)
    return d


def stance(add, t_end, front=(-0.4, 0.0), back=(0.4, 0.0)):
    """both feet planted where given for the whole clip"""
    put(add, FRONT, "tx", [(0, front[0]), (t_end, front[0])])
    put(add, BACK, "tx", [(0, back[0]), (t_end, back[0])])
    return add


def walk(period, stride, lift, bob, lean, rock, sway, roll=10.0, quiv=0.0, n=16):
    """a step cycle: each foot plants ahead and is carried back under him, then lifts and swings forward (the
    other half a cycle later); the body dips as a foot lands and rises as the other passes, leaning `lean` into
    the walk and rocking onto the planted foot; the fuse trails and sways a beat behind"""
    add = {}

    def foot(u):
        u %= 1.0
        if u < 0.5:
            return -stride + 4.0 * stride * u, 0.0, 0.0
        v = (u - 0.5) * 2.0
        return stride - 2.0 * stride * v, lift * math.sin(math.pi * v), -roll * math.sin(math.pi * v)
    for g, r, ph in ((FRONT, FRONT_ROLL, 0.0), (BACK, BACK_ROLL, 0.5)):
        put(add, g, "tx", loop(period, n, lambda u, ph=ph: foot(u + ph)[0]))
        put(add, g, "ty", loop(period, n, lambda u, ph=ph: foot(u + ph)[1]))
        put(add, r, "rz", loop(period, n, lambda u, ph=ph: foot(u + ph)[2]))
    put(add, BODY, "ty", loop(period, n, lambda u: bob * (0.35 - math.cos(4 * math.pi * u) * 0.65)))
    put(add, BODY, "rz", loop(period, n, lambda u: lean + rock * math.sin(2 * math.pi * u)))
    if quiv:
        put(add, FUSE, "rz", loop(period, n, lambda u: -0.6 * lean + sway * math.sin(2 * math.pi * u - 0.9)
                                  + quiv * (1 if int(u * n) % 2 == 0 else -1)))
    else:
        put(add, FUSE, "rz", loop(period, n, lambda u: -0.6 * lean + sway * math.sin(2 * math.pi * u - 0.9)))
    return add


def key_turn(add, period, turns):
    """the wind-up key turning about its stem, `turns` times a period (linear: a steady crank)"""
    return put(add, KEY, "rx", lin((0, 0.0), (period, 360.0 * turns)))


# ---------------------------------------------------------------- clips ----

def anims():
    a = clips_main()
    # ---- his own stand, talk and idle (the disc's were near-still: a quarter of a unit) ----
    # S_1: standing ready: breathing up and down over his feet, rocking a little from foot to foot, the fuse swaying
    add = {}
    put(add, BODY, "ty", loop(40, 8, lambda u: 0.3 - 0.3 * math.cos(2 * math.pi * u)))
    put(add, BODY, "rz", loop(40, 8, lambda u: 2.0 * math.sin(2 * math.pi * u)))
    put(add, FRONT_ROLL, "rz", loop(40, 8, lambda u: -4.0 * math.sin(2 * math.pi * u)))
    put(add, BACK_ROLL, "rz", loop(40, 8, lambda u: 4.0 * math.sin(2 * math.pi * u)))
    put(add, FUSE, "rz", loop(40, 8, lambda u: -8.0 * math.sin(2 * math.pi * u - 1.0)))
    a["S_1"] = spec(40, add, True)
    # T_1: talking: a nod back and up on every phrase, a little bounce on his feet, the fuse flicking
    add = {}
    put(add, BODY, "ty", [(0, 0.0), (4, 0.8), (7, 0.8), (11, -0.2), (14, 0.0)])
    put(add, BODY, "rz", [(0, 0.0), (4, -6.0), (7, -6.0), (11, 2.0), (14, 0.0)])
    put(add, FRONT, "ty", [(0, 0.0), (3, 0.6), (6, 0.0), (14, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (4, 14.0), (7, 10.0), (11, -6.0), (14, 0.0)])
    a["T_1"] = spec(14, add, True)
    # Z_1: idle a while (as the enemy Bob-omb's 70-frame idle): he leans back to look up, taps his front foot
    # twice and settles, the fuse following
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (10, -10.0), (24, -10.0), (32, 2.0), (36, 0.0), (70, 0.0)])
    put(add, BODY, "ty", [(0, 0.0), (10, 0.5), (24, 0.5), (32, -0.3), (38, 0.0), (44, -0.25), (48, 0.0),
                          (52, -0.25), (56, 0.0), (70, 0.0)])
    put(add, FRONT, "ty", [(0, 0.0), (40, 0.0), (43, 1.4), (45, 0.0), (48, 0.0), (51, 1.4), (53, 0.0), (70, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (40, 0.0), (43, -20.0), (45, 0.0), (48, 0.0), (51, -20.0), (53, 0.0),
                                (70, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (10, -16.0), (24, -14.0), (32, 10.0), (38, -4.0), (44, 0.0), (70, 0.0)])
    a["Z_1"] = spec(70, add)
    return a


def clips_main():
    """every clip; sized for battle zoom (he is ~60 px tall there, ~4 px a model unit): bobs of a unit or more,
    leans of 8-30 degrees, feet lifting two units, the fuse swinging 15-35 degrees, peaks held a few frames"""
    a = {}
    # ---- getting about ----
    a["W_1"] = spec(40, walk(40, 1.4, 1.8, 0.8, 4.0, 5.0, 12.0, roll=16.0), True)
    a["W_2"] = a["W_1"]
    a["R_1"] = spec(20, walk(20, 2.0, 2.4, 1.0, 12.0, 5.0, 14.0, roll=22.0, n=12), True)
    a["R_2"] = a["R_1"]

    # ---- lit: stance and the determined march (Lit Fuse's walk, the first strike's, the field's carry) ----
    # L_1: feet planted wide, leaning in, the front foot stamping twice as the fuse fizzes
    add = stance({}, 36, (-1.0, 0), (1.0, 0))
    put(add, FRONT, "ty", [(0, 0.0), (2, 0.0), (6, 1.8), (8, 1.8), (10, 0.0), (20, 0.0), (24, 1.8), (26, 1.8),
                           (28, 0.0), (36, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (2, 0.0), (6, -22.0), (8, -22.0), (10, 4.0), (13, 0.0), (20, 0.0),
                                (24, -22.0), (26, -22.0), (28, 4.0), (31, 0.0), (36, 0.0)])
    put(add, BODY, "ty", [(0, -0.5), (6, 0.2), (8, 0.2), (11, -1.0), (15, -0.5), (24, 0.2), (26, 0.2), (29, -1.0),
                          (33, -0.5), (36, -0.5)])
    put(add, BODY, "rz", [(0, 8.0), (6, 5.0), (8, 5.0), (11, 11.0), (17, 8.0), (24, 5.0), (26, 5.0), (29, 11.0),
                          (35, 8.0), (36, 8.0)])
    put(add, FUSE, "rz", quiver(0, 36, -8.0, 5.0))
    a["L_1"] = spec(36, add, True)
    # L_2: the march: brisk high-kneed steps, leaning into it, the fuse streaming back and fizzing
    a["L_2"] = spec(32, walk(32, 1.5, 2.2, 0.9, 12.0, 4.0, 10.0, roll=22.0, quiv=4.0), True)

    # ---- A_3: the last of the fuse (Lit Fuse at the foe, the first strike, the field's last 40 frames) ----
    # he sets his feet and sinks low (anticipation, held), springs up tall on his toes past his height and settles
    # there straining, the fuse standing straight up, spitting, and burning down into him
    add = {}
    put(add, FRONT, "tx", [(0, -0.6), (7, -1.4), (14, -1.4), (18, -0.9), (40, -0.9)])
    put(add, BACK, "tx", [(0, 0.6), (7, 1.4), (14, 1.4), (18, 0.9), (40, 0.9)])
    for r, s in ((FRONT_ROLL, -1), (BACK_ROLL, 1)):
        put(add, r, "rz", [(0, 0.0), (11, 0.0), (17, s * 16.0), (40, s * 16.0)])
    put(add, BODY, "ty", [(0, 0.0), (7, -1.8), (11, -1.8), (17, 1.7), (21, 1.1), (26, 1.3), (40, 1.6)])
    put(add, BODY, "rz", [(0, 5.0), (7, -6.0), (11, -6.0), (17, 4.0), (22, -1.0), (27, 0.0), (40, 0.0)])
    put(add, FUSE, "rz", [(0, -6.0), (7, -20.0), (11, -20.0), (17, 30.0)] + quiver(21, 40, 22.0, 5.0))
    put(add, FUSE, "ty", [(0, 0.0), (12, 0.0), (40, -3.0)])
    a["A_3"] = spec(40, add)

    # ---- the old wind-up names (the scripts no longer use them): his lit stance and march, no throw pose ----
    a["A_1A"] = a["L_1"]
    a["A_1B"] = a["L_2"]
    # A_1C: back from the lit stance to his stand
    add = {}
    put(add, FRONT, "tx", [(0, -1.0), (10, 0.0)])
    put(add, BACK, "tx", [(0, 1.0), (10, 0.0)])
    put(add, BODY, "ty", [(0, -0.5), (6, 0.6), (12, -0.15), (20, 0.0)])
    put(add, BODY, "rz", [(0, 8.0), (8, -3.0), (14, 1.0), (20, 0.0)])
    put(add, FUSE, "rz", [(0, -8.0), (8, 12.0), (14, -4.0), (20, 0.0)])
    a["A_1C"] = spec(20, add)

    # ---- Big Bang: A_2A he winds himself up hard (the key cranking round, a stamp on every half turn, the fuse
    # spitting), A_2B the burst's crouch and spring (he's gone in the blast after its first frames) ----
    add = {}
    key_turn(add, 16, 1)
    put(add, FRONT, "tx", [(0, -1.4), (16, -1.4)])
    put(add, BACK, "tx", [(0, 1.4), (16, 1.4)])
    put(add, FRONT, "ty", [(0, 0.0), (3, 1.8), (5, 1.8), (7, 0.0), (16, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (8, 0.0), (11, 1.8), (13, 1.8), (15, 0.0), (16, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (3, -22.0), (5, -22.0), (7, 4.0), (8, 0.0), (16, 0.0)])
    put(add, BACK_ROLL, "rz", [(0, 0.0), (8, 0.0), (11, 22.0), (13, 22.0), (15, -4.0), (16, 0.0)])
    put(add, BODY, "ty", [(0, -0.8), (4, -0.2), (7, -1.4), (8, -0.8), (12, -0.2), (15, -1.4), (16, -0.8)])
    put(add, BODY, "rz", [(0, 8.0), (4, 3.0), (8, 8.0), (12, 13.0), (16, 8.0)])
    put(add, FUSE, "rz", quiver(0, 16, 6.0, 7.0, 2))
    a["A_2A"] = spec(16, add, True, key=True)
    # A_2C: the gauge near full: cranking twice as fast, stamping on every quarter turn, lower and leaning harder,
    # the fuse spitting wildly (the script switches to it once the gauge is nearly full)
    add = {}
    key_turn(add, 16, 2)
    put(add, FRONT, "tx", [(0, -1.6), (16, -1.6)])
    put(add, BACK, "tx", [(0, 1.6), (16, 1.6)])
    put(add, FRONT, "ty", [(0, 0.0), (2, 2.0), (3, 2.0), (4, 0.0), (8, 0.0), (10, 2.0), (11, 2.0), (12, 0.0), (16, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (4, 0.0), (6, 2.0), (7, 2.0), (8, 0.0), (12, 0.0), (14, 2.0), (15, 2.0),
                          (16, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (2, -24.0), (3, -24.0), (4, 0.0), (8, 0.0), (10, -24.0), (11, -24.0),
                                (12, 0.0), (16, 0.0)])
    put(add, BACK_ROLL, "rz", [(0, 0.0), (4, 0.0), (6, 24.0), (7, 24.0), (8, 0.0), (12, 0.0), (14, 24.0),
                               (15, 24.0), (16, 0.0)])
    put(add, BODY, "ty", [(t, -1.6 if t % 4 == 0 else -0.9) for t in range(0, 17, 2)])
    put(add, BODY, "rz", [(0, 14.0), (4, 9.0), (8, 14.0), (12, 18.0), (16, 14.0)])
    put(add, FUSE, "rz", quiver(0, 16, 10.0, 11.0, 2))
    a["A_2C"] = spec(16, add, True, key=True)
    add = {}
    put(add, FRONT, "tx", [(0, -1.4), (4, -2.0), (10, -0.8), (30, -0.8)])
    put(add, BACK, "tx", [(0, 1.4), (4, 2.0), (10, 0.8), (30, 0.8)])
    put(add, FRONT, "ty", [(0, 0.0), (4, 0.0), (10, 2.6), (30, 2.6)])
    put(add, BACK, "ty", [(0, 0.0), (4, 0.0), (10, 2.6), (30, 2.6)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (4, 0.0), (10, 26.0), (30, 26.0)])
    put(add, BACK_ROLL, "rz", [(0, 0.0), (4, 0.0), (10, -26.0), (30, -26.0)])
    put(add, BODY, "ty", [(0, -0.8), (3, -2.0), (5, -2.0), (10, 3.5), (30, 3.8)])
    put(add, BODY, "rz", [(0, 8.0), (4, 12.0), (10, 0.0), (30, 0.0)])
    put(add, FUSE, "rz", [(0, 6.0), (4, -20.0), (10, 30.0), (16, 12.0), (30, 16.0)])
    a["A_2B"] = spec(30, add)

    # ---- Short Fuse: A_3A hunkered down, winding his key with the stick (two turns a loop, a heave on each),
    # A_3B springing up charged ----
    add = {}
    key_turn(add, 32, 2)
    put(add, FRONT, "tx", [(0, -1.6), (32, -1.6)])
    put(add, BACK, "tx", [(0, 1.6), (32, 1.6)])
    for r, s in ((FRONT_ROLL, -1), (BACK_ROLL, 1)):
        put(add, r, "rz", loop(32, 8, lambda u, s=s: s * (8.0 + 6.0 * math.sin(4 * math.pi * u))))
    put(add, BODY, "ty", loop(32, 8, lambda u: -1.8 + 0.5 * math.sin(4 * math.pi * u)))
    put(add, BODY, "rz", loop(32, 8, lambda u: -6.0 + 6.0 * math.sin(4 * math.pi * u + 0.6)))
    put(add, FUSE, "rz", quiver(0, 32, -16.0, 4.0))
    a["A_3A"] = spec(32, add, True, key=True)
    add = {}
    put(add, FRONT, "tx", [(0, -1.6), (4, -1.8), (12, -0.5), (20, -0.8), (26, -0.6)])
    put(add, BACK, "tx", [(0, 1.6), (4, 1.8), (12, 0.5), (20, 0.8), (26, 0.6)])
    put(add, FRONT, "ty", [(0, 0.0), (5, 0.0), (10, 2.8), (13, 3.0), (18, 0.0), (26, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (6, 0.0), (11, 2.6), (14, 2.8), (18, 0.0), (26, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, -8.0), (5, -8.0), (10, 24.0), (15, 0.0), (26, 0.0)])
    put(add, BACK_ROLL, "rz", [(0, 8.0), (5, 8.0), (10, -24.0), (15, 0.0), (26, 0.0)])
    put(add, BODY, "ty", [(0, -1.8), (3, -2.2), (5, -2.2), (10, 4.0), (13, 4.2), (18, -1.0), (22, 0.3), (26, 0.0)])
    put(add, BODY, "rz", [(0, -6.0), (5, 4.0), (11, -4.0), (18, 8.0), (22, -2.0), (26, 0.0)])
    put(add, FUSE, "rz", [(0, -16.0), (5, -26.0), (11, 32.0), (18, -14.0), (22, 6.0), (26, 0.0)])
    a["A_3B"] = spec(26, add)

    # ---- in the air: up (feet tucked, the fuse dragged down) and down (feet reaching, the fuse streaming up) ----
    add = {}
    for g, r, s in ((FRONT, FRONT_ROLL, -1), (BACK, BACK_ROLL, 1)):
        put(add, g, "ty", [(0, 0.0), (4, 1.8), (8, 2.0)])
        put(add, g, "tx", [(0, 0.0), (5, s * -0.6), (8, s * -0.6)])
        put(add, r, "rz", [(0, 0.0), (4, s * -24.0), (8, s * -26.0)])
    put(add, BODY, "ty", [(0, 0.0), (4, 0.8), (8, 0.9)])
    put(add, FUSE, "rz", [(0, 0.0), (3, -26.0), (8, -20.0)])
    a["J_1A"] = spec(8, add)
    add = {}
    put(add, FRONT, "ty", loop(16, 4, lambda u: -0.6 + 0.4 * math.sin(2 * math.pi * u)))
    put(add, BACK, "ty", loop(16, 4, lambda u: -0.6 - 0.4 * math.sin(2 * math.pi * u)))
    put(add, FRONT_ROLL, "rz", loop(16, 4, lambda u: 16.0 * math.sin(2 * math.pi * u)))
    put(add, BACK_ROLL, "rz", loop(16, 4, lambda u: -16.0 * math.sin(2 * math.pi * u)))
    put(add, FUSE, "rz", loop(16, 4, lambda u: 16.0 + 8.0 * math.sin(2 * math.pi * u + 1.0)))
    a["J_1B"] = spec(16, add, True)

    # ---- F_1: a hard landing (the field's drop back by Luigi): his weight drives him down between his feet (held),
    # he bounces back up, settles and shakes his fuse straight with a stamp ----
    add = {}
    put(add, FRONT, "tx", [(0, 0.0), (3, -2.0), (7, -2.0), (14, -0.6), (22, 0.0), (48, 0.0)])
    put(add, BACK, "tx", [(0, 0.0), (3, 2.0), (7, 2.0), (14, 0.6), (22, 0.0), (48, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (3, 18.0), (7, 18.0), (12, -5.0), (18, 0.0), (48, 0.0)])
    put(add, BACK_ROLL, "rz", [(0, 0.0), (3, -18.0), (7, -18.0), (12, 5.0), (18, 0.0), (48, 0.0)])
    put(add, BODY, "ty", [(0, 0.0), (3, -2.2), (7, -2.1), (13, 1.0), (19, -0.4), (25, 0.1), (30, 0.0), (48, 0.0)])
    put(add, BODY, "rz", [(0, 0.0), (3, 8.0), (7, 8.0), (13, -6.0), (20, 2.0), (27, 0.0), (48, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (3, -34.0), (7, -30.0), (12, 22.0), (17, -12.0), (22, 6.0), (27, 0.0), (33, 0.0),
                          (36, 16.0), (40, -6.0), (44, 2.0), (48, 0.0)])
    put(add, FRONT, "ty", [(0, 0.0), (31, 0.0), (35, 1.4), (37, 1.4), (39, 0.0), (48, 0.0)])
    a["F_1"] = spec(48, add)

    # ---- wins and the appeal ----
    # Y_1: a hop for joy, feet kicking up, the fuse flicking
    add = {}
    put(add, BODY, "ty", [(0, 0.0), (3, -1.0), (7, 3.0), (11, 0.2), (14, 0.0)])
    put(add, FRONT, "ty", [(0, 0.0), (4, 0.0), (8, 2.6), (11, 0.0), (14, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (4, 0.0), (8, 2.6), (11, 0.0), (14, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (4, 0.0), (8, 22.0), (11, 0.0), (14, 0.0)])
    put(add, BACK_ROLL, "rz", [(0, 0.0), (4, 0.0), (8, -22.0), (11, 0.0), (14, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (3, -16.0), (7, 22.0), (11, -8.0), (14, 0.0)])
    a["Y_1"] = spec(14, add, True)
    # O_2: his appeal, a soldier's salute: a hop to attention, the front foot raised smartly (held) and stamped,
    # the fuse standing proud
    add = {}
    put(add, BODY, "ty", [(0, 0.0), (5, -1.0), (11, 3.0), (16, -0.8), (20, 0.0), (48, 0.0)])
    put(add, BODY, "rz", [(0, 0.0), (5, 6.0), (11, -3.0), (20, 0.0), (25, -9.0), (38, -9.0), (42, 3.0), (46, -1.0),
                          (48, 0.0)])
    put(add, FRONT, "ty", [(0, 0.0), (6, 0.0), (11, 2.6), (15, 0.0), (21, 0.0), (25, 3.0), (38, 3.0), (40, 0.0),
                           (48, 0.0)])
    put(add, FRONT, "tx", [(0, 0.0), (21, 0.0), (25, -1.4), (38, -1.4), (40, -0.6), (48, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (21, 0.0), (25, -36.0), (38, -36.0), (40, 5.0), (43, 0.0), (48, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (6, 0.0), (11, 2.6), (15, 0.0), (48, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (5, -16.0), (11, 18.0), (16, -10.0), (22, 0.0), (26, 28.0), (38, 26.0),
                          (41, 6.0), (44, -3.0), (48, 0.0)])
    a["O_2"] = spec(48, add)
    # O_1: a bow to the crowd: he leans well forward over his feet, fuse dipping, holds, and comes up
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (10, 28.0), (30, 28.0), (39, -7.0), (46, 2.0), (56, 0.0)])
    put(add, BODY, "ty", [(0, 0.0), (10, -0.6), (30, -0.6), (39, 0.5), (56, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (8, 0.0), (12, 1.2), (28, 1.2), (34, 0.0), (56, 0.0)])
    put(add, BACK_ROLL, "rz", [(0, 0.0), (12, 20.0), (28, 20.0), (34, 0.0), (56, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (10, 26.0), (14, 34.0), (30, 30.0), (39, -16.0), (46, 6.0), (56, 0.0)])
    a["O_1"] = spec(56, add)

    # ---- battle stances ----
    # C_1: waiting for orders: shifting from foot to foot, the fuse swaying
    add = {}
    put(add, FRONT, "ty", [(0, 0.0), (5, 1.0), (8, 1.0), (13, 0.0), (48, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (24, 0.0), (29, 1.0), (32, 1.0), (37, 0.0), (48, 0.0)])
    put(add, BODY, "rz", loop(48, 8, lambda u: 4.0 * math.sin(2 * math.pi * u)))
    put(add, BODY, "ty", loop(48, 8, lambda u: -0.2 + 0.3 * math.cos(4 * math.pi * u)))
    put(add, FUSE, "rz", loop(48, 8, lambda u: -10.0 * math.sin(2 * math.pi * u - 0.8)))
    a["C_1"] = spec(48, add, True)
    # G_1: guarding: braced low, leaning into it, the fuse flattened back
    add = {}
    put(add, FRONT, "tx", [(0, 0.0), (4, -1.6), (32, -1.6), (40, 0.0)])
    put(add, BACK, "tx", [(0, 0.0), (4, 1.6), (32, 1.6), (40, 0.0)])
    put(add, BODY, "ty", [(0, 0.0), (4, -1.6), (32, -1.5), (36, 0.3), (40, 0.0)])
    put(add, BODY, "rz", [(0, 0.0), (4, 14.0), (32, 13.0), (37, -3.0), (40, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (4, -36.0), (32, -34.0), (37, 8.0), (40, 0.0)])
    a["G_1"] = spec(40, add)
    # G_2: the Superguard: braced, then a shove forward off the back foot, the front foot kicking out
    add = {}
    put(add, FRONT, "tx", [(0, -1.6), (3, -1.8), (9, -3.0), (12, -3.0), (20, -0.8), (40, 0.0)])
    put(add, FRONT, "ty", [(0, 0.0), (3, 0.0), (9, 2.0), (12, 2.0), (17, 0.0), (40, 0.0)])
    put(add, FRONT_ROLL, "rz", [(0, 0.0), (3, 0.0), (9, -30.0), (12, -30.0), (17, 0.0), (40, 0.0)])
    put(add, BACK, "tx", [(0, 1.6), (9, 2.0), (20, 0.8), (40, 0.0)])
    put(add, BODY, "ty", [(0, -1.6), (3, -1.8), (9, 1.2), (12, 1.2), (17, -0.4), (24, 0.0), (40, 0.0)])
    put(add, BODY, "rz", [(0, 14.0), (3, 10.0), (9, 20.0), (12, 20.0), (19, -5.0), (26, 0.0), (40, 0.0)])
    put(add, FUSE, "rz", [(0, -34.0), (9, -24.0), (16, 18.0), (24, -6.0), (32, 0.0), (40, 0.0)])
    a["G_2"] = spec(40, add)
    # I_1: using an item: a little bob, fuse up
    add = {}
    put(add, BODY, "ty", [(0, 0.0), (3, -0.8), (7, 1.0), (10, 0.0)])
    put(add, FUSE, "rz", [(0, 0.0), (3, -12.0), (7, 14.0), (10, 0.0)])
    a["I_1"] = spec(10, add)

    # ---- hurt ----
    # D_1: struck: knocked back on his heels, the fuse whipped forward
    add = {}
    put(add, BODY, "rz", [(0, -20.0), (4, -23.0), (8, -20.0)])
    put(add, BODY, "ty", [(0, 0.6), (4, 0.8), (8, 0.6)])
    put(add, FRONT, "tx", [(0, -1.2), (8, -1.2)])
    put(add, FRONT, "ty", [(0, 1.4), (4, 1.6), (8, 1.4)])
    put(add, FRONT_ROLL, "rz", [(0, -24.0), (8, -24.0)])
    put(add, FUSE, "rz", [(0, 34.0), (4, 38.0), (8, 34.0)])
    a["D_1"] = spec(8, add, True)
    # D_2: worn out (peril, danger): swaying slowly, the fuse drooping
    add = {}
    put(add, BODY, "rz", loop(92, 8, lambda u: 9.0 * math.sin(2 * math.pi * u)))
    put(add, BODY, "ty", loop(92, 8, lambda u: -0.8 + 0.3 * math.cos(4 * math.pi * u)))
    put(add, FRONT, "tx", loop(92, 8, lambda u: -0.3 + 0.5 * math.sin(2 * math.pi * u)))
    put(add, BACK, "tx", loop(92, 8, lambda u: 0.3 + 0.5 * math.sin(2 * math.pi * u)))
    put(add, FUSE, "rz", loop(92, 8, lambda u: -32.0 + 10.0 * math.sin(2 * math.pi * u - 1.0)))
    a["D_2"] = spec(92, add, True)
    # D_3: bowled over onto his back, feet up; D_5 lying there; D_4 rocking back up onto his feet
    # (down: the body turned onto its back about its bottom, lifted so it rests on the floor, the feet with it,
    # soles to the front, kicking up)
    down = {"body_rz": -84.0, "body_ty": 2.4, "feet_rz": -80.0, FRONT: (0.6, 2.4), BACK: (-1.0, 1.8)}

    def lying(add, pts_u):
        """the down pose's share (0 standing .. 1 down) over keys (frame, share)"""
        put(add, BODY, "rz", [(t, down["body_rz"] * u) for t, u in pts_u])
        put(add, BODY, "ty", [(t, down["body_ty"] * u) for t, u in pts_u])
        for g, r in ((FRONT, FRONT_ROLL), (BACK, BACK_ROLL)):
            put(add, g, "tx", [(t, down[g][0] * u) for t, u in pts_u])
            put(add, g, "ty", [(t, down[g][1] * u) for t, u in pts_u])
            put(add, r, "rz", [(t, down["feet_rz"] * u) for t, u in pts_u])
        return add
    add = lying({}, [(0, 0.0), (4, 0.25), (11, 1.05), (14, 0.97), (16, 1.0)])
    put(add, FUSE, "rz", [(0, 0.0), (6, -14.0), (12, 40.0), (16, 32.0)])
    a["D_3"] = spec(16, add)
    add = lying({}, [(0, 1.0)])
    put(add, FUSE, "rz", [(0, 32.0)])
    a["D_5"] = spec(0, add)
    add = lying({}, [(0, 1.0), (4, 1.05), (12, -0.1), (16, 0.04), (20, 0.0)])
    put(add, FUSE, "rz", [(0, 32.0), (8, 20.0), (13, -18.0), (17, 6.0), (20, 0.0)])
    a["D_4"] = spec(20, add)
    # N_1: asleep: slumped forward, breathing slow and deep (the body rising and settling), the fuse drooped back
    add = {}
    put(add, BODY, "rz", loop(120, 4, lambda u: 12.0 + 2.5 * math.sin(2 * math.pi * u)))
    put(add, BODY, "ty", loop(120, 4, lambda u: -0.9 + 0.6 * math.sin(2 * math.pi * u)))
    put(add, FUSE, "rz", loop(120, 4, lambda u: -40.0 - 5.0 * math.sin(2 * math.pi * u - 0.5)))
    put(add, FRONT_ROLL, "rz", [(0, 6.0), (120, 6.0)])
    a["N_1"] = spec(120, add, True)
    # X_1: dizzy: the body circling over his feet, the fuse lolling the other way, feet shuffling to keep up
    add = {}
    put(add, BODY, "rz", loop(48, 8, lambda u: 12.0 * math.sin(2 * math.pi * u)))
    put(add, BODY, "tx", loop(48, 8, lambda u: 1.0 * math.cos(2 * math.pi * u)))
    put(add, FUSE, "rz", loop(48, 8, lambda u: -24.0 * math.sin(2 * math.pi * u - 0.7)))
    put(add, FRONT, "ty", [(0, 0.0), (8, 0.8), (14, 0.0), (48, 0.0)])
    put(add, BACK, "ty", [(0, 0.0), (32, 0.0), (38, 0.8), (44, 0.0), (48, 0.0)])
    a["X_1"] = spec(48, add, True)
    # Q_1: startled: up on his feet, the fuse bolt upright
    add = {}
    put(add, BODY, "ty", [(0, 1.2), (4, 1.5), (8, 1.2)])
    put(add, FRONT, "ty", [(0, 0.8), (4, 0.0), (8, 0.8)])
    put(add, BACK, "ty", [(0, 0.0), (4, 0.8), (8, 0.0)])
    put(add, FUSE, "rz", [(0, 32.0), (4, 26.0), (8, 32.0)])
    a["Q_1"] = spec(8, add, True)
    return a


# ---------------------------------------------------------------- build ----

def read_disc(src):
    """c_lp_bom's bytes from a disc image or a folder (DIR/a/c_lp_bom or DIR/c_lp_bom)"""
    if os.path.isdir(src):
        for p in (os.path.join(src, "a", MODEL), os.path.join(src, MODEL), os.path.join(src, "files", "a", MODEL)):
            if os.path.exists(p):
                return open(p, "rb").read()
        raise SystemExit("%s: no %s in it" % (src, MODEL))
    import gcdisc
    return gcdisc.Disc(src).read("a/" + MODEL)


def make_clips(pose):
    """{name: Anim} for every clip of anims(), made on the model's rest"""
    import anim_recipe
    out = {}
    for name, sp in anims().items():
        sp = dict(sp)
        key = sp.pop("key", False)
        a = anim_recipe.make(pose, name, sp)
        if key:
            # the wind-up key shown from the clip's first key (its locator hidden at rest)
            a.keys[0].vis[KEY_VIS] = 1
            import char_motions
            a.bbox = char_motions.anim_bbox(pose, a)
            a = T.Anim.parse(name, a.build())
        out[name] = a
    return out


def lufr_entries(data):
    if data[:4] != b"LUFR":
        raise SystemExit("not a friends' pack")
    ver, n = struct.unpack_from(">II", data, 4)
    ents = []
    for i in range(n):
        e = data[12 + 0x28 * i:12 + 0x28 * (i + 1)]
        name = e[:32].rstrip(b"\0").decode()
        off, size = struct.unpack_from(">II", e, 32)
        ents.append([name, data[off:off + size]])
    return ver, ents


def lufr_build(ver, ents):
    head = bytearray(b"LUFR" + struct.pack(">II", ver, len(ents)))
    body = bytearray()
    at = 12 + 0x28 * len(ents)
    table = bytearray()
    for name, blob in ents:
        off = at + len(body)
        table += name.encode().ljust(32, b"\0") + struct.pack(">II", off, len(blob))
        body += blob
        body += bytes(-len(body) % 4)
    return bytes(head + table + body)


def lupk_anims(data):
    na, aoff = struct.unpack_from(">II", data, 0xE0)
    out = []
    for j in range(na):
        e = data[aoff + 0x48 * j:aoff + 0x48 * (j + 1)]
        name = e[:60].split(b"\0")[0].decode("latin-1")
        off, sz = struct.unpack_from(">II", e, 60)
        out.append((name, data[off:off + sz]))
    return out


def lupk_build(old, anims_):
    """the pack `old` with its animations `anims_` [(name, bytes)]: the header's fit and empty tables kept, the
    animations laid out after them as luigi_pack.write_pack does"""
    na, aoff = struct.unpack_from(">II", old, 0xE0)
    head = bytearray(old[:0xE8])
    body = bytearray(old[0xE8:aoff])  # (the tables, patches and texture lists before the animation table)
    toff = 0xE8 + len(body)
    body += bytes(0x48 * len(anims_))
    for j, (name, blob) in enumerate(anims_):
        body += bytes(-len(body) % 4)
        off = 0xE8 + len(body)
        body += blob
        e = bytearray(0x48)
        e[0:60] = T._pad_name(name, 60)
        struct.pack_into(">II", e, 60, off, len(blob))
        body[toff - 0xE8 + 0x48 * j:toff - 0xE8 + 0x48 * (j + 1)] = e
    struct.pack_into(">II", head, 0xE0, len(anims_), toff)
    return bytes(head + body)


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--disc", required=True, help="the disc image, or a folder of its a/ files")
    ap.add_argument("--pack", default=PACK)
    ap.add_argument("--out", help="where the pack goes (default: --pack, in place)")
    ap.add_argument("--sheet", help="also a contact sheet of the clips (char_sheet.py) to this PNG")
    ap.add_argument("--anims", help="(--sheet) these clips only")
    ap.add_argument("--frames", type=int, default=8)
    a = ap.parse_args(argv)
    base = read_disc(a.disc)
    if len(base) != SIZE or zlib.crc32(base) & 0xFFFFFFFF != CRC:
        raise SystemExit("%s isn't the c_lp_bom the pack fits" % MODEL)
    pose = T.PoseFile.parse(base)
    data = open(a.pack, "rb").read()
    # (the layout written back unchanged is the same bytes: checked before anything is replaced)
    ver, ents = lufr_entries(data)
    if lufr_build(ver, ents) != data:
        raise SystemExit("the friends' pack doesn't round-trip: not touching it")
    idx = [i for i, (n, b) in enumerate(ents) if n == MODEL and b[:4] == b"LUPK"]
    if len(idx) != 1:
        raise SystemExit("no single %s entry in the pack" % MODEL)
    old = ents[idx[0]][1]
    have = lupk_anims(old)
    if lupk_build(old, have) != old:
        raise SystemExit("%s's entry doesn't round-trip: not touching it" % MODEL)
    clips = make_clips(pose)
    names = [n for n, _ in have]
    missing = [n for n in clips if n not in names and n not in ADDED]
    if missing:
        raise SystemExit("not in his pack (the code doesn't know them): %s" % " ".join(missing))
    new = [(n, clips[n].build() if n in clips else b) for n, b in have]
    # (the disc's own S_1, T_1 and Z_1 replaced by ours by name, as the merge does; A_2C new: after the rest)
    new += [(n, clips[n].build()) for n in clips if n not in names]
    ents[idx[0]][1] = lupk_build(old, new)
    out = lufr_build(ver, ents)
    # every clip checked as the game checks a model (anim_check.h): the merged model, strictly
    merged = T.PoseFile.parse(base)
    by = {x.name: i for i, x in enumerate(merged.anims)}
    for n, b in new:
        an = T.Anim.parse(n, b)
        if n in by:
            merged.anims[by[n]] = an
        else:
            merged.anims.append(an)
    for x in merged.anims:
        x.table_tail = None
    mdata = merged.build()
    ok, why = T.check_model(mdata, strict=lambda n: n in clips)
    # no clip of his moves or scales the whole model, nor scales any part (squash, swell, pulse)
    bad = []
    all_anims = T.PoseFile.parse(mdata).anims
    for g in merged.groups():
        for f in range(24):
            whole = g.name.lstrip("|") in WHOLE
            if not whole and f not in SCALE_FIELDS:
                continue
            for x in all_anims:
                if any((g.node + f) in k.node and k.node[g.node + f].n for k in x.keys):
                    bad.append("%s %s.%d" % (x.name, g.name, f))
    if bad:
        raise SystemExit("whole-model or scale keys: %s" % ", ".join(sorted(set(bad))))
    if not ok:
        raise SystemExit("the merged model fails its check: %s" % why)
    with open(a.out or a.pack, "wb") as f:
        f.write(out)
    print("jerry: %d clips made (%s), %d kept as they were; no whole-model or scale keys in any of his %d" % (
        len(clips), " ".join(clips), len(new) - len(clips), len(merged.anims)))
    if a.sheet:
        tmp = a.sheet + ".model"
        open(tmp, "wb").write(mdata)
        tex = (os.path.join(a.disc, "a", MODEL + "-") if os.path.isdir(a.disc) else None)
        if tex is None or not os.path.exists(tex):
            import gcdisc
            tex = a.sheet + ".tpl"
            open(tex, "wb").write(gcdisc.Disc(a.disc).read("a/" + MODEL + "-") if not os.path.isdir(a.disc)
                                  else open(os.path.join(a.disc, MODEL + "-"), "rb").read())
        import char_sheet
        char_sheet.main([tmp, tex, a.sheet, "--anims", a.anims or ",".join(clips), "--frames", str(a.frames),
                         "--scale", "4", "--cols", "1"])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
