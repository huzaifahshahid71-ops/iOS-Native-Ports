#!/usr/bin/env python3
"""Hayzee's animations (Luigi's partner in Flurrie's slot, the disc's c_lp_pansy): her moves as clips of the
model's own parts keyed over time, written into her LUPK in port/assets/luigi/friend_anims.bin. Our numbers only:
every clip is made from the disc's own rest (Z_1) at build time here, by tools/port/anim_recipe.py's maker, and
written in the game's format; the disc's model is read from the player's disc and never committed.

No whole-model transform is used as animation (no scale pulse, wobble, shake or tilt of the whole unit, no spin
made by flipping the model): her body language is her parts. The rig (c_lp_pansy, 9 groups):

  |locator1 > locator2 > pPlane6 (BODY: the stem and collar; its children follow it)
                                   > pPlane2 (HEAD: the petals and face, the biggest card)
                                       > pPlane3 (MOUTH: its own card; texture slot 1, bind +1 open)
                                   > pPlane5 (ARM_L), pPlane4 (ARM_R): her leaf hands, hidden behind the
                                     petals at rest; brought out in front (OUT_L / OUT_R) to gesture
                       > pPlane8 (FOOT_L), pPlane7 (FOOT_R): planted, unless she kicks or tiptoes

An arm out is given by how far up it points: 0 hangs out and down a little, 40 level, 80 up and out, 120 straight
up, 150 over her head (ARM_L turns by -up, ARM_R by +up, degrees).

  hayzee.py --disc DISC [--pack FILE] [--out FILE] [--sheet DIR]
      DISC: the disc image (.iso) or a folder holding a/c_lp_pansy and a/c_lp_pansy-. Rebuilds c_lp_pansy's LUPK
      in the pack (default: the committed friend_anims.bin) with the clips below in place of the same names (and
      F_5 added); every other animation and every other model's entry stays byte for byte. --out (default: the
      pack itself). --sheet DIR: contact sheets of the clips (char_sheet.py) into DIR.
"""
import argparse
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.dirname(HERE)
REPO = os.path.dirname(os.path.dirname(PORT))
sys.path.insert(0, PORT)

import anim_recipe as R  # noqa: E402
import ttyd_anim as T  # noqa: E402

MODEL = "c_lp_pansy"
PACK = os.path.join(REPO, "port", "assets", "luigi", "friend_anims.bin")

BODY, HEAD, MOUTH, ARM_L, ARM_R, FOOT_L, FOOT_R = ("pPlane6", "pPlane2", "pPlane3", "pPlane5", "pPlane4", "pPlane8",
                                                  "pPlane7")
# an arm brought out in front of the petals (the disc's own talk, T_1, puts them there)
OUT_L = (-3.19, 0.62, 1.0)
OUT_R = (2.62, 0.62, 0.62)
MOUTH_SLOT = 1
WHOLE = ("locator1", "locator2")  # the whole model's groups: never keyed
SCALE_FIELDS = (3, 4, 5)  # sx sy sz: never keyed on any part (her rest has no fixed proportion to exempt)

# a pose's channels and their rest values
NEUTRAL = {"bty": 0.0, "brz": 0.0, "hty": 0.0, "hrz": 0.0, "hsx": 1.0, "hsy": 1.0, "mx": 1.0, "my": 1.0,
           "L": 0.0, "R": 0.0, "out": 0.0, "flx": 0.0, "fly": 0.0, "flr": 0.0, "frx": 0.0, "fry": 0.0, "frr": 0.0}


# the poses below are written small; at battle zoom (about 60 pixels tall, under 4 a unit) they read as standing
# still, so each channel is played this much bigger (parts only: the body, petals, mouth, hands and feet)
GAIN = {"bty": 3.0, "hty": 2.5, "hrz": 1.8, "brz": 1.6, "hs": 2.0, "m": 1.3}


def chans(p):
    """a pose (NEUTRAL's keys) as the recipe's channels: {group: {channel: value}}"""
    q = dict(NEUTRAL)
    q.update(p)
    for k in ("bty", "hty", "hrz", "brz"):
        q[k] *= GAIN[k]
    for k in ("hsx", "hsy"):
        q[k] = 1.0 + (q[k] - 1.0) * GAIN["hs"]
    for k in ("mx", "my"):
        q[k] = 1.0 + (q[k] - 1.0) * GAIN["m"]
    if q["bty"] > 0.5:
        # up on her toes: the feet come up a little under a body that rises
        q["fly"] += (q["bty"] - 0.5) * 0.5
        q["fry"] += (q["bty"] - 0.5) * 0.5
    o = q["out"]
    return {
        BODY: {"ty": q["bty"], "rz": q["brz"]},
        # (no scale on any part: hsx, hsy, mx and my are read but never keyed; the guard below fails a clip that
        # scales anything. The petals' fill is their rise, the mouth's opening its open card)
        HEAD: {"ty": q["hty"] + 0.5 * (q["hsy"] - 1.0) * 8.0, "rz": q["hrz"]},
        ARM_L: {"tx": OUT_L[0] * o, "ty": OUT_L[1] * o, "tz": OUT_L[2] * o, "rz": -q["L"]},
        ARM_R: {"tx": OUT_R[0] * o, "ty": OUT_R[1] * o, "tz": OUT_R[2] * o, "rz": q["R"]},
        FOOT_L: {"tx": q["flx"], "ty": q["fly"], "rz": q["flr"]},
        FOOT_R: {"tx": q["frx"], "ty": q["fry"], "rz": q["frr"]},
    }


class Clip:
    """keys [(frame, pose, ease)] (a pose: NEUTRAL's keys; what a key leaves out carries on from the key before),
    the mouth [(frame, open)], one-shot or looping (the whole clip)"""

    def __init__(self, end, keys, mouth=(), loop=False):
        self.end, self.loop = float(end), loop
        self.keys, self.mouth = [], list(mouth)
        cur = dict(NEUTRAL)
        for k in keys:
            t, p = k[0], k[1]
            ease = k[2] if len(k) > 2 else "auto"
            cur = dict(cur)
            cur.update(p)
            self.keys.append((float(t), cur, ease))

    def spec(self):
        add = {}
        for t, p, ease in self.keys:
            for g, cs in chans(p).items():
                for c, v in cs.items():
                    add.setdefault(g, {}).setdefault(c, []).append([t, round(v, 4), ease])
        # drop the channels that never leave their rest
        for g in list(add):
            for c in list(add[g]):
                rest = 1.0 if c.startswith("s") else 0.0
                if all(abs(p[1] - rest) < 1e-6 for p in add[g][c]):
                    del add[g][c]
            if not add[g]:
                del add[g]
        # keys where the mouth changes (a flat track at rest: anim_recipe keys every group there)
        if self.mouth:
            add.setdefault(MOUTH, {})["tz"] = [[float(t), 0.0, "linear"] for t, _o in self.mouth] + \
                [[0.0, 0.0, "linear"], [self.end, 0.0, "linear"]]
        return {"from": "Z_1", "range": [0, 0], "end": self.end, "loop": self.loop, "add": add}


def loop(keys_fn, end):
    """a looping clip's keys made to end where they start"""
    ks = keys_fn()
    return ks + [(end, ks[0][1])]


# ---------------------------------------------------------------- poses ----

# the arms come out to a gesture: (they slide out from behind her petals, as the disc's talk brings them)
LOW = {"L": 20.0, "R": 20.0, "out": 1.0}


def clips():
    c = {}

    # ===================== field: Big Finish =====================
    # F_6 the song's breath in (tap X): a dip, the leaf hands brought out, up onto the song's first pose
    # F_1 the song: she sings, swaying, the leaf hands rocking in turn like a conductor's, the petals lifting on each
    # phrase, the mouth opening on the words (a 40-frame loop. A loop's range starting past 0 doesn't play its lead-in
    # in the game: animPoseMain holds the range's first frame until then, so the breath in is a clip of its own)
    sing0 = {"L": 60.0, "R": 80.0, "out": 1.0, "brz": -4.0, "hrz": 2.0, "hty": 0.0, "hsy": 1.0, "hsx": 1.0,
             "bty": 0.0, "my": 1.0}
    c["F_6"] = Clip(12, [
        (0, {}),
        (5, {"bty": -0.3, "L": 10.0, "R": 10.0, "out": 0.6, "hty": -0.15}),
        (12, sing0),
    ])
    c["F_1"] = Clip(40, [
        (0, sing0),
        (5, {"bty": -0.2, "hty": 0.35, "hrz": 6.0, "hsy": 1.04, "hsx": 0.98, "my": 1.25, "L": 70.0, "R": 70.0}),
        (10, {"bty": 0.0, "hty": 0.1, "brz": 0.0, "hrz": 0.0, "hsy": 1.01, "hsx": 1.0, "my": 1.1}),
        (15, {"bty": -0.2, "hty": 0.35, "hrz": -2.0, "hsy": 1.04, "hsx": 0.98, "my": 1.25, "L": 80.0, "R": 60.0}),
        (20, {"bty": 0.0, "hty": 0.0, "brz": 4.0, "hrz": -6.0, "hsy": 1.0, "hsx": 1.0, "my": 1.0}),
        (25, {"bty": -0.2, "hty": 0.35, "hrz": -6.0, "hsy": 1.04, "hsx": 0.98, "my": 1.25, "L": 70.0, "R": 70.0}),
        (30, {"bty": 0.0, "hty": 0.1, "brz": 0.0, "hrz": 0.0, "hsy": 1.01, "hsx": 1.0, "my": 1.1}),
        (35, {"bty": -0.2, "hty": 0.35, "hrz": 4.0, "hsy": 1.04, "hsx": 0.98, "my": 1.25, "L": 60.0, "R": 80.0}),
        (40, sing0),
    ], mouth=[(1, True), (13, False), (14, True), (23, False), (24, True), (33, False), (34, True)], loop=True)
    # F_2 the song's last note: the hands thrown up and wide, the petals flared, held, then down to her rest
    c["F_2"] = Clip(30, [
        (0, sing0),
        (4, {"bty": -0.3, "L": 40.0, "R": 40.0, "hty": -0.1, "brz": 0.0, "hrz": 0.0}),
        (9, {"bty": 0.35, "L": 125.0, "R": 125.0, "hty": 0.5, "hsy": 1.07, "hsx": 0.97, "my": 1.4, "mx": 1.2}),
        (18, {"bty": 0.3, "L": 118.0, "R": 118.0, "hty": 0.45, "hsy": 1.06}),
        (24, {"bty": -0.1, "L": 20.0, "R": 20.0, "out": 0.5, "hty": 0.0, "hsy": 1.0, "hsx": 1.0, "my": 1.0,
              "mx": 1.0}),
        (30, {"bty": 0.0, "L": 0.0, "R": 0.0, "out": 0.0}),
    ], mouth=[(0, True), (21, False)])
    # F_5 the belt's breath in (Gale Force's wind-up): a dip, the hands drawn back low, the petals swelling as she
    # fills up, rising onto the belt's first pose
    belt0 = {"bty": 0.3, "L": 115.0, "R": 115.0, "out": 1.0, "hty": 0.5, "hrz": 3.0, "hsy": 1.06, "hsx": 0.97,
             "my": 1.45, "mx": 1.25, "brz": 0.0, "flr": -6.0, "frr": 6.0}
    c["F_5"] = Clip(16, [
        (0, {}),
        (5, {"bty": -0.35, "L": -10.0, "R": -10.0, "out": 0.8, "hty": -0.2, "hsy": 0.98}),
        (11, {"bty": -0.1, "L": 30.0, "R": 30.0, "out": 1.0, "hty": 0.2, "hsy": 1.05, "hsx": 0.98}),
        (16, belt0),
    ], mouth=[(14, True)])
    # F_3 the belt, held: up on her toes, the hands high and wide, the mouth at its widest; a singer's vibrato in
    # the mouth, the hands and the petals, and a slow sway (30-frame loop)
    def belt(t, s, sway):
        return (t, {"L": 115.0 + 12 * s, "R": 115.0 - 12 * s, "my": 1.45 + 0.15 * s, "hrz": 3.0 + 3.0 * s,
                    "hsy": 1.06 + 0.02 * s, "brz": sway, "hty": 0.5 + 0.1 * s})
    c["F_3"] = Clip(30, [
        (0, belt0),
        belt(5, 1, 0.7), belt(10, -1, 1.5), belt(15, 1, 2.0), belt(20, -1, 1.5), belt(25, 1, 0.7),
        (30, dict(belt0)),
    ], mouth=[(0, True)], loop=True)
    # F_4 the wind-down: the note let go, a breath out, the hands drifting down and back behind her petals
    c["F_4"] = Clip(24, [
        (0, belt0),
        (6, {"bty": 0.1, "L": 70.0, "R": 70.0, "hty": 0.2, "hsy": 1.02, "hsx": 1.0, "my": 1.1, "mx": 1.05,
             "flr": 0.0, "frr": 0.0}),
        (14, {"bty": -0.2, "L": 15.0, "R": 15.0, "out": 0.7, "hty": -0.1, "hsy": 0.99, "my": 1.0, "mx": 1.0}),
        (24, {"bty": 0.0, "L": 0.0, "R": 0.0, "out": 0.0, "hty": 0.0, "hsy": 1.0, "hrz": 0.0}),
    ], mouth=[(0, True), (10, False)])

    # ===================== battle =====================
    # --- Lullaby: A_1A the breath (the stage dims), A_1C the sway between beats, A_1B "sleep tight"
    lull0 = {"L": 20.0, "R": 35.0, "out": 1.0, "brz": 5.0, "hrz": 5.0, "hty": 0.1, "hsy": 1.02, "bty": 0.0}
    c["A_1A"] = Clip(24, [
        (0, {}),
        (6, {"bty": -0.2, "L": 0.0, "R": 0.0, "out": 0.7, "hty": -0.1}),
        (16, {"bty": 0.15, "L": 25.0, "R": 30.0, "out": 1.0, "hty": 0.25, "hsy": 1.05, "hrz": 3.0}),
        (24, lull0),
    ])
    c["A_1C"] = Clip(40, [
        (0, lull0),
        (10, {"brz": 0.0, "hrz": 7.0, "hty": 0.25, "L": 30.0, "R": 28.0, "my": 1.15}),
        (20, {"brz": -5.0, "hrz": -5.0, "hty": 0.1, "L": 35.0, "R": 20.0, "my": 1.0}),
        (30, {"brz": 0.0, "hrz": -7.0, "hty": 0.25, "L": 28.0, "R": 30.0, "my": 1.15}),
        (40, lull0),
    ], mouth=[(3, True), (17, False), (23, True), (37, False)], loop=True)
    c["A_1B"] = Clip(40, [
        (0, lull0),
        (10, {"brz": 2.0, "hrz": 9.0, "hty": -0.1, "L": -5.0, "R": -5.0, "bty": -0.1}),
        (24, {"brz": 3.0, "hrz": 12.0, "hty": -0.25, "L": -15.0, "R": -12.0, "bty": -0.15, "hsy": 0.99}),
        (40, {"brz": 3.0, "hrz": 12.0, "hty": -0.25, "L": -15.0, "R": -12.0, "bty": -0.15, "hsy": 0.99}),
    ], mouth=[(0, True), (8, False)])

    # --- Encore: A_2A the leaf flung to Luigi, A_2 the cheer while the gauge swells, A_2B presenting him (landed),
    # A_2C the cheer going out of her (missed)
    cheer0 = {"L": 95.0, "R": 120.0, "out": 1.0, "bty": 0.0, "brz": 0.0, "hrz": 0.0, "hty": 0.1, "my": 1.2}
    c["A_2A"] = Clip(18, [
        (0, {}),
        (4, {"L": 135.0, "R": -10.0, "out": 1.0, "brz": -4.0, "hrz": -3.0, "bty": -0.2}),
        (9, {"L": 15.0, "R": 0.0, "brz": 6.0, "hrz": 7.0, "bty": 0.05, "my": 1.3}),
        (13, {"L": 55.0, "R": 60.0, "brz": 3.0, "hrz": 3.0}),
        (18, cheer0),
    ], mouth=[(8, True)])
    c["A_2"] = Clip(14, [
        (0, cheer0),
        (7, {"L": 125.0, "R": 92.0, "bty": 0.3, "hty": 0.35, "hrz": 3.0, "my": 1.4, "flr": -5.0, "frr": 5.0}),
        (14, cheer0),
    ], mouth=[(0, True)], loop=True)
    c["A_2B"] = Clip(40, [
        (0, cheer0),
        (6, {"L": 40.0, "R": 125.0, "brz": -6.0, "hrz": -8.0, "bty": -0.2, "hty": 0.2, "my": 1.45, "mx": 1.2}),
        (12, {"bty": 0.3, "hty": 0.4, "flr": -6.0, "frr": 6.0}),
        (18, {"bty": 0.0, "hty": 0.25, "flr": 0.0, "frr": 0.0, "R": 115.0}),
        (26, {"bty": 0.2, "hty": 0.35, "R": 125.0, "flr": -4.0, "frr": 4.0}),
        (34, {"bty": 0.0, "hty": 0.25, "R": 118.0, "flr": 0.0, "frr": 0.0}),
        (40, {"bty": 0.0, "hty": 0.25, "R": 118.0, "my": 1.2, "mx": 1.0}),
    ], mouth=[(0, True), (36, False)])
    c["A_2C"] = Clip(30, [
        (0, cheer0),
        (6, {"L": 60.0, "R": 70.0, "bty": 0.05, "hty": 0.05, "my": 1.0}),
        (16, {"L": -15.0, "R": -15.0, "bty": -0.25, "hty": -0.35, "hrz": -8.0, "brz": -3.0, "hsy": 0.97}),
        (30, {"L": -20.0, "R": -18.0, "out": 0.8, "bty": -0.3, "hty": -0.4, "hrz": -9.0, "brz": -3.0,
              "hsy": 0.97}),
    ], mouth=[(0, True), (5, False)])

    # --- Showstopper: A_3A the conductor's wind-up, A_3C conducting while the crowd sings, A_3B the finale
    cond0 = {"L": 140.0, "R": 140.0, "out": 1.0, "bty": 0.1, "hty": 0.35, "hsy": 1.04, "hsx": 0.98, "my": 1.3}
    c["A_3A"] = Clip(20, [
        (0, {}),
        (6, {"L": 25.0, "R": 25.0, "out": 1.0, "bty": -0.3, "hty": -0.15}),
        (14, {"L": 152.0, "R": 152.0, "bty": 0.2, "hty": 0.45, "hsy": 1.05, "hsx": 0.98}),
        (20, cond0),
    ], mouth=[(17, True)])
    c["A_3C"] = Clip(24, [
        (0, cond0),
        (6, {"L": 75.0, "R": 105.0, "bty": -0.2, "hty": 0.2, "hrz": 4.0, "my": 1.5}, "linear"),
        (12, {"L": 125.0, "R": 140.0, "bty": 0.05, "hty": 0.35, "hrz": 0.0, "my": 1.3}),
        (18, {"L": 105.0, "R": 75.0, "bty": -0.2, "hty": 0.2, "hrz": -4.0, "my": 1.5}, "linear"),
        (24, cond0),
    ], mouth=[(0, True)], loop=True)
    c["A_3B"] = Clip(30, [
        (0, cond0),
        (4, {"L": 125.0, "R": 125.0, "bty": 0.4, "hty": 0.6, "hsy": 1.08, "hsx": 0.97, "my": 1.55, "mx": 1.3,
             "flr": -8.0, "frr": 8.0}),
        (8, {"L": 108.0, "R": 108.0}),
        (24, {"L": 112.0, "R": 112.0, "bty": 0.35, "hty": 0.55}),
        (30, {"L": 100.0, "R": 100.0, "bty": 0.2, "hty": 0.4, "hsy": 1.05, "my": 1.3, "mx": 1.1, "flr": -4.0,
              "frr": 4.0}),
    ], mouth=[(0, True)])

    # --- Soft Shoe's heel (A_4): she lands on the foe, a hand out each side for balance, kicks a heel up and taps
    # it down
    c["A_4"] = Clip(24, [
        (0, {"bty": -0.3, "L": 50.0, "R": 50.0, "out": 0.6, "hty": -0.15}),
        (5, {"bty": 0.1, "L": 60.0, "R": 35.0, "out": 1.0, "hty": 0.15, "brz": -5.0,
             "frx": 2.4, "fry": 2.2, "frr": 35.0}),
        (9, {"bty": -0.15, "brz": 3.0, "hrz": 4.0, "frx": 1.4, "fry": 0.0, "frr": -14.0, "my": 1.3}, "linear"),
        (16, {"bty": 0.0, "brz": 0.0, "hrz": 0.0, "L": 40.0, "R": 40.0, "frx": 0.0, "frr": 0.0, "hty": 0.0,
              "my": 1.0}),
        (24, {"L": 35.0, "R": 35.0}),
    ], mouth=[(8, True), (15, False)])

    # --- the jump (the battle's hops, the field's): up with the hands out for balance, the feet trailing; the fall
    # with the hands up, the feet loose
    c["J_1A"] = Clip(8, [
        (0, {"bty": -0.2, "L": 40.0, "R": 40.0, "out": 1.0, "fly": -0.3, "fry": -0.3}),
        (4, {"bty": 0.2, "L": 100.0, "R": 100.0, "hty": 0.3, "fly": -0.6, "fry": -0.6, "flr": 8.0, "frr": -8.0}),
        (8, {"bty": 0.1, "L": 110.0, "R": 105.0, "hty": 0.25}),
    ])
    jb = {"bty": 0.1, "L": 110.0, "R": 105.0, "out": 1.0, "hty": 0.25, "fly": -0.6, "fry": -0.6, "flr": 8.0,
          "frr": -8.0}
    c["J_1B"] = Clip(16, [
        (0, jb),
        (8, {"L": 100.0, "R": 118.0, "hty": 0.15, "flr": 3.0, "frr": -12.0}),
        (16, jb),
    ], loop=True)

    # --- appeal (O_1): a dip, a spring up with the hands swept overhead, jazz hands, a bow, back to her rest
    c["O_1"] = Clip(56, [
        (0, {}),
        (6, {"bty": -0.3, "L": 0.0, "R": 0.0, "out": 1.0, "hty": -0.15}),
        (12, {"bty": 0.35, "L": 150.0, "R": 150.0, "hty": 0.45, "hsy": 1.05, "hsx": 0.98, "my": 1.35,
              "flr": -6.0, "frr": 6.0}),
        (16, {"L": 112.0, "R": 112.0, "bty": 0.25}),
        (19, {"L": 104.0, "R": 120.0}, "linear"),
        (22, {"L": 120.0, "R": 104.0}, "linear"),
        (25, {"L": 106.0, "R": 118.0}, "linear"),
        (28, {"L": 112.0, "R": 112.0, "bty": 0.2}),
        (34, {"L": -10.0, "R": 65.0, "bty": -0.2, "hty": -0.45, "hrz": -10.0, "brz": -3.0, "hsy": 1.0,
              "hsx": 1.0, "my": 1.0, "flr": 0.0, "frr": 0.0}),
        (46, {"L": -8.0, "R": 60.0, "bty": -0.22, "hty": -0.5, "hrz": -11.0}),
        (52, {"L": 10.0, "R": 10.0, "out": 0.6, "bty": 0.0, "hty": 0.0, "hrz": 0.0, "brz": 0.0}),
        (56, {"L": 0.0, "R": 0.0, "out": 0.0}),
    ], mouth=[(10, True), (32, False)])

    # --- pleased (Y_1, after the win's bow): hands up, bouncing on her toes
    y0 = {"L": 100.0, "R": 100.0, "out": 1.0, "bty": 0.0, "hty": 0.15, "my": 1.15}
    c["Y_1"] = Clip(14, [
        (0, y0),
        (7, {"L": 118.0, "R": 118.0, "bty": 0.3, "hty": 0.35, "hrz": 3.0, "flr": -5.0, "frr": 5.0}),
        (14, y0),
    ], mouth=[(0, True)], loop=True)

    # --- dizzy (X_1): her head swims round while her body sways under it, the hands out loose (it shook the
    # whole model side to side)
    def dz(t, a):
        import math
        r = math.radians(a)
        return (t, {"hrz": 12.0 * math.sin(r), "hty": 0.3 * math.cos(r), "brz": -5.0 * math.sin(r),
                    "L": 30.0 + 10.0 * math.cos(r), "R": 30.0 - 10.0 * math.cos(r), "out": 1.0})
    c["X_1"] = Clip(48, [dz(t, t * 7.5) for t in range(0, 48, 6)] + [dz(48, 0.0)], loop=True)

    # --- hurt (D_1): a jolt, the petals squeezed, the hands flung out (it shook the whole model)
    d0 = {"hsy": 0.92, "hsx": 1.06, "hrz": 9.0, "brz": -5.0, "L": 70.0, "R": 75.0, "out": 1.0, "bty": -0.15}
    c["D_1"] = Clip(8, [
        (0, d0),
        (4, {"hsy": 0.95, "hsx": 1.04, "hrz": 6.0, "brz": -3.0, "L": 62.0, "R": 82.0}),
        (8, d0),
    ], loop=True)

    # --- superguard (G_2): ducked behind her hands, then a spring out (it shook the whole model)
    c["G_2"] = Clip(40, [
        (0, {"L": 150.0, "R": 150.0, "out": 1.0, "bty": -0.35, "hty": -0.4, "hsy": 0.96}),
        (6, {"L": 155.0, "R": 155.0, "bty": -0.4, "hty": -0.45}),
        (12, {"L": 70.0, "R": 70.0, "bty": 0.3, "hty": 0.3, "hsy": 1.03, "flr": -5.0, "frr": 5.0}),
        (20, {"L": 50.0, "R": 50.0, "bty": 0.0, "hty": 0.1, "hsy": 1.0, "flr": 0.0, "frr": 0.0}),
        (32, {"L": 10.0, "R": 10.0, "out": 0.6, "hty": 0.0}),
        (40, {"L": 0.0, "R": 0.0, "out": 0.0}),
    ])
    # ===================== round 3: the everyday set =====================
    # --- stand (S_1): calm breathing, the petals filling and settling, the head drifting a little side to side,
    # the weight shifting from foot to foot (it bobbed the body and stem a few hundredths)
    s0 = {"hsy": 1.0, "hsx": 1.0, "hrz": 1.5, "bty": 0.0, "brz": 0.0, "flr": 0.0, "frr": 0.0}
    c["S_1"] = Clip(80, [
        (0, s0),
        (20, {"hsy": 1.03, "hsx": 0.985, "hty": 0.12, "bty": 0.08, "brz": 1.2, "hrz": 3.0, "frr": 3.0}),
        (40, {"hsy": 1.0, "hsx": 1.0, "hty": 0.0, "bty": 0.0, "brz": 0.0, "hrz": -1.5, "frr": 0.0}),
        (60, {"hsy": 1.03, "hsx": 0.985, "hty": 0.12, "bty": 0.08, "brz": -1.2, "hrz": -3.0, "flr": -3.0}),
        (80, dict(s0, hty=0.0)),
    ], loop=True)
    # --- talk (T_1): a hand out to make a point, the head nodding on the words, the mouth opening on them
    t0 = {"L": 35.0, "R": 10.0, "out": 1.0, "hrz": 2.0, "hty": 0.0, "bty": 0.0}
    c["T_1"] = Clip(28, [
        (0, t0),
        (5, {"L": 55.0, "hrz": 5.0, "hty": 0.2, "bty": 0.05, "my": 1.2}),
        (11, {"L": 30.0, "R": 18.0, "hrz": 0.0, "hty": -0.05, "bty": -0.05, "my": 1.0}),
        (18, {"L": 48.0, "R": 12.0, "hrz": -3.0, "hty": 0.15, "bty": 0.03, "my": 1.15}),
        (23, {"L": 38.0, "hrz": 1.0, "hty": 0.0, "bty": 0.0, "my": 1.0}),
        (28, t0),
    ], mouth=[(3, True), (9, False), (15, True), (21, False)], loop=True)

    # --- walk and run: real steps. The feet stride (one forward as the other goes back, lifted as it swings
    # through), the stem dips as a foot lands and rises as the other passes, the petals lag and nod, the leaf hands
    # swing out a little in turn (it was a body bob and a few hundredths of squash)
    def stride(end, reach, lift, dip, swing, out, nod):
        h = end / 2.0
        q = end / 4.0
        return Clip(end, [
            (0, {"flx": reach, "frx": -reach, "fly": 0.0, "fry": 0.0, "flr": -6.0, "frr": 6.0, "bty": -dip,
                 "hty": 0.0, "hrz": nod, "brz": 1.5, "L": swing, "R": -swing * 0.3, "out": out}),
            (q, {"flx": 0.0, "frx": 0.0, "fly": 0.0, "fry": lift, "flr": 0.0, "frr": -10.0, "bty": dip,
                 "hty": 0.12, "hrz": 0.0, "brz": 0.0, "L": swing * 0.35, "R": swing * 0.35}),
            (h, {"flx": -reach, "frx": reach, "fly": 0.0, "fry": 0.0, "flr": 6.0, "frr": -6.0, "bty": -dip,
                 "hty": 0.0, "hrz": -nod, "brz": -1.5, "L": -swing * 0.3, "R": swing}),
            (h + q, {"flx": 0.0, "frx": 0.0, "fly": lift, "fry": 0.0, "flr": -10.0, "frr": 0.0, "bty": dip,
                     "hty": 0.12, "hrz": 0.0, "brz": 0.0, "L": swing * 0.35, "R": swing * 0.35}),
            (end, {"flx": reach, "frx": -reach, "fly": 0.0, "fry": 0.0, "flr": -6.0, "frr": 6.0, "bty": -dip,
                   "hty": 0.0, "hrz": nod, "brz": 1.5, "L": swing, "R": -swing * 0.3}),
        ], loop=True)
    c["W_1"] = stride(40, 2.2, 1.4, 0.1, 25.0, 0.45, 3.0)
    c["W_2"] = stride(40, 1.7, 1.1, 0.08, 15.0, 0.35, 2.0)
    c["R_1"] = stride(20, 3.0, 2.0, 0.15, 50.0, 0.85, 4.0)
    c["R_2"] = stride(20, 2.5, 1.7, 0.12, 40.0, 0.7, 3.0)

    # --- surprised (E_2): a start: down, then up on her toes with the hands flung up and the petals flared, the
    # mouth open; held, then she settles (it hopped the whole model and squashed the stem)
    c["E_2"] = Clip(40, [
        (0, {}),
        (4, {"bty": -0.3, "hty": -0.15, "L": 0.0, "R": 0.0, "out": 0.6}),
        (9, {"bty": 0.4, "hty": 0.5, "L": 125.0, "R": 125.0, "out": 1.0, "hsy": 1.07, "hsx": 0.97, "my": 1.45,
             "mx": 1.2, "flr": -8.0, "frr": 8.0}),
        (12, {"L": 112.0, "R": 112.0}),
        (24, {"bty": 0.35, "hty": 0.45, "L": 115.0, "R": 115.0, "hsy": 1.06}),
        (32, {"bty": 0.0, "hty": 0.05, "L": 30.0, "R": 30.0, "out": 0.8, "hsy": 1.0, "hsx": 1.0, "my": 1.0,
              "mx": 1.0, "flr": 0.0, "frr": 0.0}),
        (40, {"L": 0.0, "R": 0.0, "out": 0.0, "hty": 0.0}),
    ], mouth=[(8, True), (30, False)])
    # --- shiver (Q_1): hunched, the hands tucked in, the petals trembling (it shook the whole model)
    q0 = {"bty": -0.15, "hty": -0.15, "L": -15.0, "R": -15.0, "out": 0.7, "hrz": 2.0}
    c["Q_1"] = Clip(8, [
        (0, q0),
        (2, {"hrz": -2.0, "hsx": 1.02, "L": -10.0, "R": -20.0}, "linear"),
        (4, {"hrz": 2.0, "hsx": 1.0, "L": -15.0, "R": -15.0}, "linear"),
        (6, {"hrz": -2.0, "hsx": 1.02, "L": -20.0, "R": -10.0}, "linear"),
        (8, q0),
    ], loop=True)
    # --- guard (G_1): ducked behind her crossed leaf hands, braced (it had no motion at all)
    g0 = {"L": 150.0, "R": 150.0, "out": 1.0, "bty": -0.3, "hty": -0.35, "hsy": 0.97, "flr": -4.0, "frr": 4.0}
    c["G_1"] = Clip(40, [
        (0, {"L": 40.0, "R": 40.0, "out": 0.8}),
        (4, dict(g0, L=158.0, R=158.0)),
        (8, g0),
        (32, g0),
        (40, {"L": 20.0, "R": 20.0, "out": 0.5, "bty": 0.0, "hty": 0.0, "hsy": 1.0, "flr": 0.0, "frr": 0.0}),
    ])
    # --- a failed run (D_4): she trips: a foot slides out, the stem drops, the petals pitch forward and the hands
    # flail, she catches herself and stands back up (it flipped the whole model head over heels, 360 degrees)
    c["D_4"] = Clip(20, [
        (0, {}),
        (3, {"flx": 2.2, "flr": -20.0, "fly": 0.4, "bty": -0.2, "hrz": -6.0, "L": 60.0, "R": 120.0, "out": 1.0}),
        (7, {"flx": 1.6, "fly": 0.0, "flr": -8.0, "bty": -0.45, "hty": -0.4, "hrz": -16.0, "brz": -6.0,
             "L": 140.0, "R": 70.0, "my": 1.3}),
        (11, {"bty": -0.4, "hrz": -12.0, "L": 90.0, "R": 140.0}),
        (16, {"flx": 0.0, "flr": 0.0, "bty": 0.05, "hty": 0.05, "hrz": 3.0, "brz": 1.0, "L": 30.0, "R": 30.0,
              "out": 0.7, "my": 1.0}),
        (20, {"bty": 0.0, "hty": 0.0, "hrz": 0.0, "brz": 0.0, "L": 0.0, "R": 0.0, "out": 0.0}),
    ], mouth=[(6, True), (14, False)])
    # --- the rest of her set, by parts (each one scaled her petals, D_3 moved the whole model)
    # A_1: the old song pose (Lullaby's fallback): the Lullaby's sway, longer
    c["A_1"] = Clip(48, [
        (0, lull0),
        (12, {"brz": 0.0, "hrz": 7.0, "hty": 0.25, "L": 30.0, "R": 28.0}),
        (24, {"brz": -5.0, "hrz": -5.0, "hty": 0.1, "L": 35.0, "R": 20.0}),
        (36, {"brz": 0.0, "hrz": -7.0, "hty": 0.25, "L": 28.0, "R": 30.0}),
        (48, lull0),
    ], mouth=[(4, True), (20, False), (28, True), (44, False)], loop=True)
    # C_1 waiting for her command: eager, the hands half out, bouncing lightly on her toes
    c0 = {"L": 25.0, "R": 25.0, "out": 0.8, "bty": 0.0, "hty": 0.0, "hrz": 2.0}
    c["C_1"] = Clip(48, [
        (0, c0),
        (12, {"bty": 0.12, "hty": 0.15, "hrz": 4.0, "L": 32.0, "R": 22.0, "flr": -3.0, "frr": 3.0}),
        (24, {"bty": 0.0, "hty": 0.0, "hrz": 0.0, "L": 25.0, "R": 25.0, "flr": 0.0, "frr": 0.0}),
        (36, {"bty": 0.12, "hty": 0.15, "hrz": -2.0, "L": 22.0, "R": 32.0, "flr": -3.0, "frr": 3.0}),
        (48, c0),
    ], loop=True)
    # D_2 hurting for a while (poison, low HP): the petals hung down and to the side, the hands drooping, a slow
    # unsteady sway
    d2 = {"hty": -0.35, "hrz": -8.0, "brz": -2.0, "bty": -0.15, "L": -18.0, "R": -15.0, "out": 0.8}
    c["D_2"] = Clip(92, [
        (0, d2),
        (23, {"hty": -0.25, "hrz": -4.0, "brz": 1.0}),
        (46, {"hty": -0.4, "hrz": -10.0, "brz": -3.0, "bty": -0.2}),
        (69, {"hty": -0.25, "hrz": -5.0, "brz": 0.0, "bty": -0.12}),
        (92, d2),
    ], loop=True)
    # D_3 knocked down: she topples onto her side, her stem and everything on it turning over (about the stem's
    # pivot) while her feet kick out from under her; a little bounce as she lands
    c["D_3"] = Clip(16, [
        (0, {}),
        (3, {"brz": -12.0, "bty": 0.1, "L": 80.0, "R": 100.0, "out": 1.0, "hrz": 8.0, "flx": -0.6, "frx": 0.6}),
        (8, {"brz": -60.0, "bty": 0.9, "hrz": 10.0, "flx": -1.0, "fly": 4.6, "flr": -70.0, "frx": -3.2, "fry": 3.4,
             "frr": -80.0, "L": 120.0, "R": 60.0}),
        (12, {"brz": -96.0 / 1.6, "bty": 1.05, "hrz": 6.0, "flx": -1.0, "fly": 5.2, "flr": -90.0, "frx": -3.4,
              "fry": 4.0, "frr": -92.0, "L": 160.0, "R": 20.0}),
        (14, {"brz": -86.0 / 1.6, "bty": 1.15, "fly": 5.5, "fry": 4.3}),
        (16, {"brz": -90.0 / 1.6, "bty": 1.1, "hrz": 4.0, "fly": 5.4, "fry": 4.2}),
    ])
    # I_1 using an item: both hands up, holding it high
    c["I_1"] = Clip(10, [
        (0, {"L": 30.0, "R": 30.0, "out": 0.8, "bty": -0.15}),
        (5, {"L": 130.0, "R": 130.0, "out": 1.0, "bty": 0.2, "hty": 0.3}),
        (10, {"L": 122.0, "R": 122.0, "bty": 0.15, "hty": 0.25}),
    ], mouth=[(4, True)])
    # N_1 asleep: the petals hung forward, breathing slow and deep
    n0 = {"hty": -0.4, "hrz": 6.0, "bty": -0.15, "brz": 1.0}
    c["N_1"] = Clip(120, [
        (0, n0),
        (60, {"hty": -0.15, "hrz": 4.0, "bty": -0.05}),
        (120, n0),
    ], loop=True)
    # O_2 the win's bow: hands out wide, a deep bow, up again (then Y_1)
    c["O_2"] = Clip(30, [
        (0, {}),
        (6, {"L": 60.0, "R": 60.0, "out": 1.0, "bty": 0.1, "hty": 0.2}),
        (14, {"L": -10.0, "R": 70.0, "bty": -0.25, "hty": -0.5, "hrz": -12.0, "brz": -4.0}),
        (22, {"L": -8.0, "R": 66.0, "bty": -0.25, "hty": -0.5, "hrz": -12.0}),
        (30, {"L": 100.0, "R": 100.0, "bty": 0.0, "hty": 0.15, "hrz": 0.0, "brz": 0.0}),
    ], mouth=[(26, True)])
    return c


# ----------------------------------------------------------------- make ----

def make_anim(pose, name, clip):
    a = R.make(pose, name, clip.spec())
    if clip.mouth:
        by_t = {round(k.time, 3): k for k in a.keys}
        state = False
        for t, want in sorted(clip.mouth):
            if want == state:
                continue
            k = by_t.get(round(float(t), 3))
            if k is None:
                raise ValueError("%s: no key at %s for the mouth" % (name, t))
            k.tex = [kt for kt in k.tex if False] + [(MOUTH_SLOT, 1 if want else 0xFF, 0.0, 0.0, 0)]
            state = want
    return T.Anim.parse(name, a.build())


def read_disc(src):
    if os.path.isdir(src):
        def rd(n):
            for p in (os.path.join(src, "a", n), os.path.join(src, n), os.path.join(src, "files", "a", n)):
                if os.path.exists(p):
                    return open(p, "rb").read()
            raise FileNotFoundError(n)
        return rd
    import gcdisc
    d = gcdisc.Disc(src)
    return lambda n: d.read("a/" + n)


def lufr_entries(fr):
    if fr[:4] != b"LUFR":
        raise ValueError("not the friends' pack")
    n = struct.unpack_from(">I", fr, 8)[0]
    out = []
    for i in range(n):
        e = fr[12 + 0x28 * i:12 + 0x28 * (i + 1)]
        off, size = struct.unpack_from(">II", e, 32)
        out.append((e[:32], fr[off:off + size]))
    return out


def lufr_build(head, entries):
    out = bytearray(head[:12])
    struct.pack_into(">I", out, 8, len(entries))
    out.extend(bytes(0x28 * len(entries)))
    for i, (name, blob) in enumerate(entries):
        out.extend(bytes(-len(out) % 4))
        e = bytearray(name) + struct.pack(">II", len(out), len(blob))
        out[12 + 0x28 * i:12 + 0x28 * (i + 1)] = e
        out.extend(blob)
    return bytes(out)


def lupk_with(pk, anims):
    """the LUPK pk with its animations: an (name, blob) of `anims` replaces the same name; new names after"""
    na, aoff = struct.unpack_from(">II", pk, 0xE0)
    old = []
    for j in range(na):
        e = pk[aoff + 0x48 * j:aoff + 0x48 * (j + 1)]
        off, size = struct.unpack_from(">II", e, 60)
        old.append((T._cstr(e[:60]), pk[off:off + size]))
    names = [n for n, _b in old]
    mine = dict(anims)
    final = [(n, mine.get(n, b)) for n, b in old] + [(n, b) for n, b in anims if n not in names]
    head = bytearray(pk[:aoff])  # (header, tables, patches, textures: all before the animation table here)
    body = bytearray(head)
    body.extend(bytes(0x48 * len(final)))
    for j, (n, blob) in enumerate(final):
        body.extend(bytes(-len(body) % 4))
        e = bytearray(0x48)
        e[0:60] = T._pad_name(n, 60)
        struct.pack_into(">II", e, 60, len(body), len(blob))
        body[aoff + 0x48 * j:aoff + 0x48 * (j + 1)] = e
        body.extend(blob)
    struct.pack_into(">II", body, 0xE0, len(final), aoff)
    return bytes(body)


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--disc", required=True)
    ap.add_argument("--pack", default=PACK)
    ap.add_argument("--out")
    ap.add_argument("--sheet")
    a = ap.parse_args(argv)
    rd = read_disc(a.disc)
    base = rd(MODEL)
    pose = T.PoseFile.parse(base)
    fr = open(a.pack, "rb").read()
    ents = lufr_entries(fr)
    idx = [i for i, (n, _b) in enumerate(ents) if n.rstrip(b"\0") == MODEL.encode()]
    if len(idx) != 1:
        raise SystemExit("the pack has no single %s entry" % MODEL)
    pk = ents[idx[0]][1]
    # (the check: the pack rebuilt with nothing changed is the same bytes)
    if lufr_build(fr, [(n, lupk_with(b, []) if k == idx[0] else b) for k, (n, b) in enumerate(ents)]) != fr:
        raise SystemExit("rebuilding the pack unchanged doesn't give its bytes: the layout isn't understood")
    import luigi_pack as P
    cur = P.read_pack(pk)
    # the clips are made on the model as the game has it: the disc's, with the pack's animations merged
    for n, blob in cur["anims"]:
        an = T.Anim.parse(n, blob)
        for j, b in enumerate(pose.anims):
            if b.name == n:
                pose.anims[j] = an
                break
        else:
            pose.anims.append(an)
    made = []
    for name, clip in clips().items():
        an = make_anim(pose, name, clip)
        made.append((name, an.build()))
        for j, b in enumerate(pose.anims):
            if b.name == name:
                pose.anims[j] = an
                break
        else:
            pose.anims.append(an)
    # the guard: no clip of hers keys the whole model (its locators) or scales any part (squash, swell, pulse), the
    # disc's own three (Z_1, S_1, T_1, replaced above but for Z_1, which has none) and the pack's kept clips included
    bad = []
    for g in pose.groups():
        whole = g.name.lstrip("|") in WHOLE
        for f in range(T.NODE_SIZE):
            if not whole and f not in SCALE_FIELDS:
                continue
            for x in pose.anims:
                if any((g.node + f) in k.node and k.node[g.node + f].n for k in x.keys):
                    bad.append("%s %s.%d" % (x.name, g.name, f))
    if bad:
        raise SystemExit("whole-model or scale keys: %s" % ", ".join(sorted(set(bad))))
    new_pk = lupk_with(pk, made)
    out = lufr_build(fr, [(n, new_pk if k == idx[0] else b) for k, (n, b) in enumerate(ents)])
    dst = a.out or a.pack
    open(dst, "wb").write(out)
    print("hayzee: %d clips (%s) into %s" % (len(made), " ".join(n for n, _b in made), dst))
    if a.sheet:
        import char_sheet as C
        os.makedirs(a.sheet, exist_ok=True)
        tpl = rd(MODEL + "-")
        images = [(w, h, rows) for w, h, rows, _s, _t in T.tpl_images(tpl)]
        groups = [["F_6", "F_1", "F_2", "F_5", "F_3", "F_4"], ["A_1A", "A_1C", "A_1B", "A_2A", "A_2", "A_2B", "A_2C"],
                  ["A_3A", "A_3C", "A_3B", "A_4", "J_1A", "J_1B"], ["O_1", "Y_1", "X_1", "D_1", "G_2"],
                  ["S_1", "T_1", "W_1", "W_2", "R_1", "R_2"], ["E_2", "Q_1", "G_1", "D_4"],
                  ["A_1", "C_1", "D_2", "D_3", "I_1", "N_1", "O_2"]]
        for gi, names in enumerate(groups):
            # (at the battle's size: about 60 pixels tall, 3.6 a unit)
            C.sheet(pose, images, names, os.path.join(a.sheet, "hayzee_%d.png" % gi), frames=9, scale=3.6,
                    cols=1)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
