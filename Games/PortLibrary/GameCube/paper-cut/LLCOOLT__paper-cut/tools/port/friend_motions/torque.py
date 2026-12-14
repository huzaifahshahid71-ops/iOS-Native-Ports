#!/usr/bin/env python3
"""Torque's authored battle clips (Luigi's partner in Koops's slot, the disc's c_lp_met), and the tool that puts
them in his LUPK of port/assets/luigi/friend_anims.bin. Our numbers only: every clip is keyed over a still of his own
stand (S_1's first frame), part by part, by tools/port/anim_recipe.py; the game merges the pack into the player's
disc model at startup (port/src/common/luigi_model_pc.c). Nothing of the disc is in the repository.

His rig (c_lp_met; no joints, every part a card turning about its own pivot; his front is -x):
  locator1 > locator2   the whole model: never keyed in any clip of his, and no part's scale is ever keyed (the
                        build refuses a model that does: guard())
  group1 (pPlane13, pPlane11)  his front feet    group2 (pPlane14, pPlane12)  his back feet
  pPlane8   the shell's underside card: the shell, the head and the wrench hang from it (his "hips")
  pPlane9   the shell (child of pPlane8)   pPlane10  the wrench in its top (child of pPlane9, pivot at its foot)
  pPlane3   the head (child of pPlane8; +tx pulls it into the shell)   pPlane2  his eye (child of the head)
  rz: degrees, positive turns a part toward his front (the wrench's head forward and down).

The clips this makes (the rest of his pack stays byte for byte):
  A_2A  Wrench Work, the wrench out: he draws it back over his shell, swings it down in front, braces
  A_2B  Wrench Work, cranking (loop): the wrench goes round a crank's circle, head and shell straining with it
  A_2D  Wrench Work, one hard turn (each right press): yank up, slam down, settle back into the crank
  A_3A  Spike Guard, bracing: a hitch up, then he slams down into his shell, feet planted wide, head in
  A_3B  Spike Guard, braced (loop; his stand and wait while the guard is up): wrench quivering upright, the
        eye peeking out and ducking back, the shell settling on its feet
  A_3C  Spike Guard, the jab (24) (spikes up, and each counter): a crouch, the shell bucks up on his planted feet with
        the wrench (seated in its socket) jabbing about like a spike, then down again into the brace
  F_4   the field shell held out (loop): tucked in, the wrench straining on its foot (no body shake)
  A_1B  the shell's spin (loop; battle pose 50, the field shell): a real turn about his axis (front on, as paper turns), tucked, the
        wrench rattling (was a flip of the body's x scale)
  O_1   the appeal: crouch, a jump with a real twirl, feet tucked, landing through the shell, a wrench flourish
  D_1   hurt (loop), Q_1 shivering (loop), X_1 dazed (loop): the parts' recoil, chatter and loll (the whole-body
        jitters gone)
  F_1   Tune-up under a machine (loop): the crank of A_2B (was a nod with a bob of the whole body)
  A_2C  the wrench twirl: the 12-08 twirl, its body bounce now the hips'
  Y_1, A_1C, G_2  the victory bounce, the pop out of the shell, the Superguard shove: the hips and feet move
        (was the whole model hopping or sliding)
  D_3   flipped onto his back, feet paddling up top; D_4 the tumble, right over on his shell: his parts roll him
        about his middle together (roll()), not the whole model turning
  W_1 R_1 W_2 R_2 J_1A F_3 N_1 G_1  their 12-08 motion with the parts' little squashes dropped
  build and sheet refuse a model any of whose animations keys the whole model or a part's scale (guard())

  torque.py build --disc ISO|DIR [--pack FILE] [--out FILE]
      his LUPK rebuilt from the disc's c_lp_met and the clips above, written into a copy of the pack (default:
      the committed pack, rewritten in place; --out elsewhere for a scratch check)
  torque.py sheet --disc ISO|DIR [--pack FILE] OUT.png [--anims A_3A,...] [--every 2]
      contact sheet of the clips (built in memory), every `every` frames
  torque.py check --disc ISO|DIR [--pack FILE]
      the pack rebuilt with no clips changed is the pack, byte for byte (the writer's own check)
"""
import argparse
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
PORT = os.path.dirname(HERE)
REPO = os.path.dirname(os.path.dirname(PORT))
sys.path.insert(0, PORT)

import anim_recipe as R  # noqa: E402
import luigi_pack as P  # noqa: E402
import ttyd_anim as T  # noqa: E402

PACK = os.path.join(REPO, "port", "assets", "luigi", "friend_anims.bin")
MODEL = "c_lp_met"

FRONT_FEET, BACK_FEET = "group1", "group2"
# rolling over whole (roll()): the middle he turns about, and the pivots of the groups that turn
CENTRE = (0.5, 5.0)  # his middle (model units, from the rig: the shell's centre, half his height)
PIVOTS = {"pPlane8": (0.45, 1.06), "group1": (0.0, 0.0), "group2": (0.0, 0.0)}  # the rolling groups' own pivots
HIPS, SHELL, WRENCH, HEAD, EYE = "pPlane8", "pPlane9", "pPlane10", "pPlane3", "pPlane2"

# the braced pose Spike Guard holds (A_3A ends in it, A_3B and A_3C start and end in it)
BRACE = {
    HIPS: {"ty": -0.3},
    HEAD: {"tx": 1.7, "ty": -0.3},
    FRONT_FEET: {"tx": -0.9, "ty": 0.0},
    BACK_FEET: {"tx": 0.9, "ty": 0.0},
    WRENCH: {"rz": 0.0, "ty": 0.0},
}
# the wrench held out in front for Wrench Work (A_2A's 12-08 end, kept: the code's A_2C twirl starts there)
OUT = {"tx": -5.6, "ty": -3.8, "rz": 70.0}


def still(end, add, loop=False):
    """his stand's first frame held `end` frames, our tracks on it"""
    return {"from": "S_1", "range": [0, 0], "end": end, "loop": loop, "add": add}


def put(add, group, chan, pts):
    add.setdefault(group, {})[chan] = [list(p) for p in pts]


def held(add, pose, t0, t1):
    """every channel of `pose` keyed at t0 and t1 (a pose held, for the tracks another call doesn't key)"""
    for g, chans in pose.items():
        for c, v in chans.items():
            if c not in add.get(g, {}):
                put(add, g, c, [(t0, v), (t1, v)])


def half_turns(t0, t1, n):
    """his body turning about his axis n half-turns between t0 and t1, front on: each half-turn comes round to
    nearly edge-on (82: a sliver stays) and goes on from the other edge (-82) back to facing out, as a paper card does (a full 180 would
    show the shell's underside card in front of it)"""
    pts, step = [], (t1 - t0) / float(n)
    for k in range(n):
        a = t0 + k * step
        pts += [(a, 0.0, "linear"), (a + step / 2, 82.0, "step"), (a + step / 2 + 0.01, -82.0, "linear")]
    return pts + [(t1, 0.0, "linear")]


def roll(add, pts, lift=(), shift=(), wiggle=0.0):
    """him rolling over whole about his middle (CENTRE) by the parts: the hips (shell, head, wrench hang from them)
    and both pairs of feet each turn by the same angle about their own pivot and slide so that, together, they turn
    about CENTRE as one body. pts [(frame, degrees)] (positive: forward, over his front), sampled every frame;
    lift/shift [(frame, units)]: the arc and the travel added to all three (a hop, a slide, model units);
    wiggle: the feet paddling (degrees) on top of the roll"""
    import math

    def at(curve, t):
        if not curve:
            return 0.0
        for (t0, v0), (t1, v1) in zip(curve, curve[1:]):
            if t0 <= t <= t1:
                u = (t - t0) / float(t1 - t0)
                return v0 + (v1 - v0) * (3 * u * u - 2 * u * u * u)
        return curve[-1][1] if t > curve[-1][0] else curve[0][1]

    t0, t1 = pts[0][0], pts[-1][0]
    keys = {g: {"rz": [], "tx": [], "ty": []} for g in PIVOTS}
    for t in range(t0, t1 + 1):
        deg = at(pts, t)
        c, sn = math.cos(math.radians(deg)), math.sin(math.radians(deg))
        for g, (px, py) in PIVOTS.items():
            dx, dy = px - CENTRE[0], py - CENTRE[1]
            tx = c * dx - sn * dy + CENTRE[0] - px + at(shift, t)
            ty = sn * dx + c * dy + CENTRE[1] - py + at(lift, t)
            w = wiggle * math.sin(t * 1.6 + (0 if g == FRONT_FEET else 2.0)) if g != HIPS and wiggle else 0.0
            keys[g]["rz"].append((t, deg + w, "linear"))
            keys[g]["tx"].append((t, tx, "linear"))
            keys[g]["ty"].append((t, ty, "linear"))
    for g, ch in keys.items():
        for c_, k in ch.items():
            put(add, g, c_, k)
    return add


def brace(c, g, default=0.0):
    return BRACE.get(g, {}).get(c, default)


def clips():
    a = {}

    # ---- Wrench Work ----
    # A_2A: wrench out (18). Anticipation: he draws the wrench up and back over the shell, head ducking; then
    # swings it down in front of him, head leaning into it, overshoots and settles at OUT.
    add = {}
    put(add, WRENCH, "rz", [(0, 0.0), (5, -28.0), (11, OUT["rz"] + 10.0), (14, OUT["rz"] - 4.0), (18, OUT["rz"])])
    put(add, WRENCH, "tx", [(0, 0.0), (5, 0.8), (11, OUT["tx"]), (18, OUT["tx"])])
    put(add, WRENCH, "ty", [(0, 0.0), (5, 0.3), (11, OUT["ty"] - 0.4), (14, OUT["ty"] + 0.2), (18, OUT["ty"])])
    put(add, HEAD, "tx", [(0, 0.0), (5, 0.6), (11, -0.7), (18, -0.4)])
    put(add, HEAD, "rz", [(0, 0.0), (5, 6.0), (11, -12.0), (18, -6.0)])
    put(add, HIPS, "ty", [(0, 0.0), (5, 0.5), (11, -0.5), (14, -0.2), (18, -0.3)])
    put(add, FRONT_FEET, "tx", [(0, 0.0), (11, -0.6), (18, -0.6)])
    put(add, BACK_FEET, "tx", [(0, 0.0), (11, 0.5), (18, 0.5)])
    a["A_2A"] = still(18, add)

    # A_2B: cranking (24, loop). The wrench goes round a crank: up and back (pull), over, down and forward (push),
    # its foot circling wide with it; the head strains forward on the push, the shell dips with the effort, the
    # feet dig in by turns.
    add = {}
    put(add, WRENCH, "rz", [(0, OUT["rz"]), (6, OUT["rz"] - 45.0), (12, OUT["rz"] - 20.0), (18, OUT["rz"] + 30.0),
                            (24, OUT["rz"])])
    put(add, WRENCH, "tx", [(0, OUT["tx"]), (6, OUT["tx"] + 1.8), (12, OUT["tx"] + 0.4), (18, OUT["tx"] - 1.6),
                            (24, OUT["tx"])])
    put(add, WRENCH, "ty", [(0, OUT["ty"]), (6, OUT["ty"] + 1.0), (12, OUT["ty"] + 2.2), (18, OUT["ty"] + 0.6),
                            (24, OUT["ty"])])
    put(add, HEAD, "tx", [(0, -0.4), (6, 0.6), (12, -0.2), (18, -1.6), (24, -0.4)])
    put(add, HEAD, "rz", [(0, -6.0), (6, 8.0), (12, -2.0), (18, -18.0), (24, -6.0)])
    put(add, HIPS, "ty", [(0, -0.3), (6, 0.6), (12, 0.3), (18, -0.9), (24, -0.3)])
    put(add, FRONT_FEET, "tx", [(0, -0.6), (6, -0.3), (12, -0.6), (18, -1.3), (24, -0.6)])
    put(add, BACK_FEET, "tx", [(0, 0.5), (6, 1.2), (12, 0.6), (18, 0.4), (24, 0.5)])
    put(add, BACK_FEET, "ty", [(0, 0.0), (6, 0.8), (10, 0.0), (24, 0.0)])
    put(add, FRONT_FEET, "ty", [(0, 0.0), (14, 0.0), (18, 0.8), (22, 0.0), (24, 0.0)])
    a["A_2B"] = still(24, add, loop=True)

    # A_2D: one hard turn (14): yank the wrench up and back over his shell, slam it down past the crank, settle at
    # OUT; the head jerks with it and the shell bucks up then drops
    add = {}
    put(add, WRENCH, "rz", [(0, OUT["rz"]), (3, OUT["rz"] - 75.0), (7, OUT["rz"] + 35.0), (10, OUT["rz"] - 8.0),
                            (14, OUT["rz"])])
    put(add, WRENCH, "ty", [(0, OUT["ty"]), (3, OUT["ty"] + 2.6), (7, OUT["ty"] - 0.8), (14, OUT["ty"])])
    put(add, WRENCH, "tx", [(0, OUT["tx"]), (3, OUT["tx"] + 2.4), (7, OUT["tx"] - 1.2), (14, OUT["tx"])])
    put(add, HEAD, "tx", [(0, -0.4), (3, 0.8), (7, -1.6), (14, -0.4)])
    put(add, HEAD, "rz", [(0, -6.0), (3, 14.0), (7, -20.0), (14, -6.0)])
    put(add, HIPS, "ty", [(0, -0.3), (3, 1.2), (7, -1.0), (10, -0.1), (14, -0.3)])
    put(add, FRONT_FEET, "tx", [(0, -0.6), (7, -1.4), (14, -0.6)])
    put(add, BACK_FEET, "tx", [(0, 0.5), (3, 1.2), (7, 0.9), (14, 0.5)])
    put(add, BACK_FEET, "ty", [(0, 0.0), (3, 0.6), (6, 0.0), (14, 0.0)])
    a["A_2D"] = still(14, add)

    # ---- Spike Guard ----
    # A_3A: bracing (20). A hitch up (the shell rises, head out looking up, wrench tipped back), then he slams down
    # into the shell: head in, feet planted wide, the wrench snapping upright; a small rebound and he holds.
    add = {}
    put(add, HIPS, "ty", [(0, 0.0), (5, 0.9), (9, brace("ty", HIPS) - 0.4), (12, brace("ty", HIPS) + 0.2),
                          (20, brace("ty", HIPS))])
    put(add, HEAD, "tx", [(0, 0.0), (5, -0.5), (9, brace("tx", HEAD) + 0.2), (20, brace("tx", HEAD))])
    put(add, HEAD, "ty", [(0, 0.0), (5, 0.3), (9, brace("ty", HEAD)), (20, brace("ty", HEAD))])
    put(add, HEAD, "rz", [(0, 0.0), (5, 10.0), (9, 0.0), (20, 0.0)])
    put(add, FRONT_FEET, "tx", [(0, 0.0), (5, 0.3), (9, brace("tx", FRONT_FEET) - 0.2), (20, brace("tx", FRONT_FEET))])
    put(add, BACK_FEET, "tx", [(0, 0.0), (5, -0.3), (9, brace("tx", BACK_FEET) + 0.2), (20, brace("tx", BACK_FEET))])
    put(add, FRONT_FEET, "ty", [(0, 0.0), (5, 0.5), (8, 0.0), (20, 0.0)])
    put(add, BACK_FEET, "ty", [(0, 0.0), (5, 0.5), (8, 0.0), (20, 0.0)])
    put(add, WRENCH, "rz", [(0, 0.0), (5, -24.0), (9, 12.0), (13, -5.0), (20, brace("rz", WRENCH))])
    put(add, WRENCH, "ty", [(0, 0.0), (5, -0.2), (9, 0.3), (20, brace("ty", WRENCH))])
    a["A_3A"] = still(20, add)

    # A_3B: braced (40, loop): his head pokes right out (eye showing), looks about and ducks back in; the wrench
    # quivers hard upright; the shell breathes up and down on its planted feet (parts, not scale)
    add = {}
    put(add, HEAD, "tx", [(0, brace("tx", HEAD)), (6, -0.8), (16, -0.8), (21, brace("tx", HEAD)),
                          (40, brace("tx", HEAD))])
    put(add, HEAD, "ty", [(0, brace("ty", HEAD)), (6, 0.2), (16, 0.2), (21, brace("ty", HEAD)), (40, brace("ty", HEAD))])
    put(add, HEAD, "rz", [(0, 0.0), (6, 6.0), (10, 14.0), (14, -10.0), (18, 0.0), (40, 0.0)])
    put(add, WRENCH, "rz", [(0, 0.0), (3, 14.0), (6, -12.0), (9, 10.0), (12, -6.0), (16, 0.0), (24, 0.0),
                            (27, 12.0), (30, -12.0), (33, 8.0), (36, -4.0), (40, 0.0)])
    put(add, WRENCH, "ty", [(0, brace("ty", WRENCH)), (20, brace("ty", WRENCH) + 0.3), (40, brace("ty", WRENCH))])
    put(add, HIPS, "ty", [(0, brace("ty", HIPS)), (20, brace("ty", HIPS) + 0.9), (40, brace("ty", HIPS))])
    put(add, FRONT_FEET, "tx", [(0, brace("tx", FRONT_FEET)), (20, brace("tx", FRONT_FEET) + 0.3),
                                (40, brace("tx", FRONT_FEET))])
    put(add, BACK_FEET, "tx", [(0, brace("tx", BACK_FEET)), (20, brace("tx", BACK_FEET) - 0.3),
                               (40, brace("tx", BACK_FEET))])
    a["A_3B"] = still(40, add, loop=True)

    # A_3C: the jab (24): a deep crouch (shell right down, feet splayed), then an explosive buck: the shell shoots up
    # clear of his feet with the wrench, seated in its socket, jabbing like a spike, held a beat at the top, then it drops
    # past the brace and settles
    add = {}
    put(add, HIPS, "ty", [(0, brace("ty", HIPS)), (5, -1.3), (8, 3.4, "linear"), (9, 3.8), (12, 3.6), (17, -1.0),
                          (20, -0.1), (24, brace("ty", HIPS))])
    put(add, WRENCH, "ty", [(0, brace("ty", WRENCH)), (5, -0.3), (8, 0.3, "linear"), (13, 0.3), (17, 0.0),
                            (24, brace("ty", WRENCH))])
    put(add, WRENCH, "rz", [(0, 0.0), (5, -22.0), (8, 20.0), (10, -14.0), (12, 8.0), (14, -3.0), (17, 0.0), (24, 0.0)])
    put(add, HEAD, "tx", [(0, brace("tx", HEAD)), (5, 2.1), (17, 2.1), (24, brace("tx", HEAD))])
    put(add, HEAD, "ty", [(0, brace("ty", HEAD)), (24, brace("ty", HEAD))])
    put(add, FRONT_FEET, "tx", [(0, brace("tx", FRONT_FEET)), (5, -2.0), (9, -1.2), (17, -1.6),
                                (24, brace("tx", FRONT_FEET))])
    put(add, BACK_FEET, "tx", [(0, brace("tx", BACK_FEET)), (5, 2.0), (9, 1.2), (17, 1.6),
                               (24, brace("tx", BACK_FEET))])
    a["A_3C"] = still(24, add)

    # ---- the field shell ----
    # F_4: braced in the shell, held out (loop 30; X held, a held switch): the 12-08 clip nudged the whole body
    # side to side; now he's still in his shell (F_3's tucked end) and only the wrench strains, rocking on its foot
    # and pressing down
    add = {}
    put(add, WRENCH, "rz", [(0, 30.0), (8, 58.0), (15, 8.0), (22, 52.0), (30, 30.0)])
    put(add, WRENCH, "ty", [(0, 0.2), (8, 0.0), (15, 0.3), (22, 0.0), (30, 0.2)])
    a["F_4"] = {"from": "F_3", "range": [18, 18], "end": 30, "loop": True, "add": add}
    # ---- 12-08 clips that faked a move with the whole body ----
    # A_1B: the shell's spin (8, loop; battle pose 50, the field shell, Koops's PNK_A_1). Was a flip of the whole
    # body's x scale; now the shell itself turns about its axis (the hips: everything he shows when tucked hangs
    # from it), front on as paper turns, the wrench rattling in its socket
    add = {}
    put(add, HIPS, "ry", half_turns(0, 8, 2))
    put(add, WRENCH, "rz", [(0, 6.0), (2, -6.0), (4, 6.0), (6, -6.0), (8, 6.0)])
    a["A_1B"] = {"from": "A_1A", "range": [12, 12], "end": 8, "loop": True, "add": add}

    # O_1: the appeal (56). Was a hop with the whole body's x scale flipped; now: a crouch, he pops up off his feet
    # (the shell first, the feet tucking up after it), the shell twirls round over them, he drops back on his
    # feet giving through the shell, a wrench flourish and a proud hold
    add = {}
    put(add, HIPS, "ty", [(0, 0.0), (8, -0.8), (13, 2.4), (18, 2.8), (24, 0.0), (27, -0.8), (31, 0.2), (34, 0.0),
                          (56, 0.0)])
    put(add, HIPS, "ry", [(0, 0.0), (12, 0.0)] + half_turns(13, 23, 2) + [(56, 0.0)])
    for g, dx in ((FRONT_FEET, -0.8), (BACK_FEET, 0.8)):
        put(add, g, "tx", [(0, 0.0), (8, dx), (12, 0.0), (24, 0.0), (27, dx), (32, 0.0), (56, 0.0)])
        put(add, g, "ty", [(0, 0.0), (12, 0.0), (15, 1.6), (20, 2.2), (24, 0.0), (56, 0.0)])
    put(add, HEAD, "rz", [(0, 0.0), (8, -6.0), (14, 8.0), (24, 0.0), (36, -8.0), (44, 6.0), (56, 0.0)])
    put(add, HEAD, "tx", [(0, 0.0), (8, 0.4), (14, -0.3), (27, 0.3), (36, -0.6), (50, -0.6), (56, 0.0)])
    put(add, WRENCH, "rz", [(0, 0.0), (8, -14.0), (14, 10.0), (24, 0.0), (30, -35.0), (34, 25.0), (38, -12.0),
                            (42, 6.0), (46, 0.0), (56, 0.0)])
    a["O_1"] = still(56, add)

    # D_1: hurt (8, loop). Was the 12-08 recoil plus a side-to-side jitter of the whole body; the jitter is gone,
    # the recoil is the parts': head snapping back and forth, the wrench whipping, the shell and feet jolting
    add = {}
    put(add, HEAD, "tx", [(0, 1.0), (4, 0.2), (8, 1.0)])
    put(add, HEAD, "rz", [(0, -10.0), (4, 6.0), (8, -10.0)])
    put(add, WRENCH, "rz", [(0, 26.0), (4, -18.0), (8, 26.0)])
    put(add, SHELL, "rz", [(0, -7.0), (4, 5.0), (8, -7.0)])
    put(add, HIPS, "ty", [(0, 0.5), (4, -0.2), (8, 0.5)])
    for g in (FRONT_FEET, BACK_FEET):
        put(add, g, "rz", [(0, 12.0), (4, -10.0), (8, 12.0)])
    a["D_1"] = still(8, add, loop=True)

    # Q_1: frozen/shivering (8, loop): tucked, teeth-chattering: the wrench chatters, the head shivers in and out,
    # the feet patter (was a body jitter)
    add = {}
    put(add, HIPS, "ty", [(0, -0.4), (4, -0.2), (8, -0.4)])
    put(add, HEAD, "tx", [(0, 1.8), (2, 1.4), (4, 1.8), (6, 1.4), (8, 1.8)])
    put(add, HEAD, "ty", [(0, -0.3), (8, -0.3)])
    put(add, WRENCH, "rz", [(0, 10.0), (2, -10.0), (4, 10.0), (6, -10.0), (8, 10.0)])
    put(add, FRONT_FEET, "ty", [(0, 0.5), (2, 0.2), (4, 0.5), (6, 0.5), (8, 0.5)])
    put(add, BACK_FEET, "ty", [(0, 0.5), (4, 0.5), (6, 0.2), (8, 0.5)])
    a["Q_1"] = still(8, add, loop=True)

    # X_1: dazed (48, loop): his head lolls round, the wrench sways the other way, the feet shuffle under him (was
    # the whole body sliding side to side)
    add = {}
    put(add, HEAD, "rz", [(0, 12.0), (12, 0.0), (24, -12.0), (36, 0.0), (48, 12.0)])
    put(add, HEAD, "tx", [(0, 0.0), (12, -0.6), (24, 0.0), (36, 0.5), (48, 0.0)])
    put(add, HEAD, "ty", [(0, -0.2), (12, 0.1), (24, -0.2), (36, 0.1), (48, -0.2)])
    put(add, WRENCH, "rz", [(0, -32.0), (12, 0.0), (24, 32.0), (36, 0.0), (48, -32.0)])
    put(add, HIPS, "ty", [(0, -0.3), (12, 0.1), (24, -0.3), (36, 0.1), (48, -0.3)])
    put(add, FRONT_FEET, "tx", [(0, -0.4), (24, 0.3), (48, -0.4)])
    put(add, BACK_FEET, "tx", [(0, 0.4), (24, -0.3), (48, 0.4)])
    a["X_1"] = still(48, add, loop=True)

    # F_1: Tune-up, under the machine with the wrench (24, loop). Was A_2B's 12-08 nod with a bob of the whole
    # body; now the crank (A_2B's motion, the effort in the hips, not the body)
    f1 = dict(a["A_2B"])
    a["F_1"] = f1

    # A_2C: the wrench twirl (36): the 12-08 twirl's parts, the whole body's little bounce now the hips'
    add = {}
    put(add, WRENCH, "rz", [(0, OUT["rz"]), (6, 40.0), (11, 170.0), (17, 300.0), (23, 430.0), (36, 430.0)])
    put(add, WRENCH, "tx", [(0, OUT["tx"]), (36, OUT["tx"])])
    put(add, WRENCH, "ty", [(0, OUT["ty"]), (6, OUT["ty"]), (11, -1.4), (17, -0.8), (23, OUT["ty"]), (36, OUT["ty"])])
    put(add, HEAD, "rz", [(0, -4.0), (6, 4.0), (11, -10.0), (17, -12.0), (23, 4.0), (29, -6.0), (36, -4.0)])
    put(add, HEAD, "ty", [(0, 0.0), (6, -0.2), (11, 0.0), (23, -0.3), (29, 0.0), (36, 0.0)])
    put(add, HIPS, "ty", [(0, 0.0), (6, -0.2), (11, 0.3), (17, 0.0), (23, -0.3), (29, 0.6), (36, 0.0)])
    a["A_2C"] = still(36, add)

    # ---- the rest of the 12-08 set, without whole-model or scale keys ----
    # walk, run, jump up, curl in, asleep, guard: their 12-08 motion kept, only the hips' and the shell's little
    # squashes dropped (the hips' own bob stays)
    for n in ("W_1", "R_1", "W_2", "R_2", "J_1A", "F_3", "N_1", "G_1"):
        a[n] = {"from": n, "strip": True}

    # Y_1: the victory bounce (14, loop): the 12-08 hop was the whole model's; now the shell springs up first and
    # the feet leave the ground after it and land before it (the hips' and the feet's own heights)
    add = {}
    put(add, HIPS, "ty", [(0, -0.4), (3, 0.4), (6, 2.6), (10, 0.8), (12, -0.5), (14, -0.4)])
    for g in (FRONT_FEET, BACK_FEET):
        put(add, g, "ty", [(0, 0.0), (4, 0.0), (7, 2.0), (10, 0.0), (14, 0.0)])
    a["Y_1"] = {"from": "Y_1", "strip": True, "add": add}

    # A_1C: popping out of the shell (20): the shell hops off the ground as he pops out, the feet come out
    # under it and land first; then it gives on them
    add = {}
    put(add, HIPS, "ty", [(0, 0.0), (2, 2.0), (6, 0.6), (8, -0.6), (12, -0.2), (14, 0.0), (20, 0.0)])
    for g in (FRONT_FEET, BACK_FEET):
        put(add, g, "ty", [(0, 0.0), (2, 1.4), (6, 0.0), (20, 0.0)])
    a["A_1C"] = {"from": "A_1C", "strip": True, "add": add}

    # G_2: the Superguard (40): was the whole model sliding back; now the hit shoves his shell back over his
    # planted feet, the back feet skidding a little, and he leans back into place
    add = {}
    put(add, HIPS, "tx", [(0, 1.4), (10, 0.7), (22, -0.2), (30, 0.0), (40, 0.0)])
    put(add, BACK_FEET, "tx", [(0, 0.7), (10, 0.4), (24, 0.0), (40, 0.0)])
    put(add, FRONT_FEET, "tx", [(0, 0.3), (10, 0.2), (24, 0.0), (40, 0.0)])
    a["G_2"] = {"from": "G_2", "strip": True, "add": add}

    # D_3: flipped onto his back (16; a Buzzy's weak spot). Was the whole model turned over; now his parts roll
    # him over backwards together about his middle, with a little bounce, onto his dome; the feet paddle the air
    # up top and the wrench, its socket now at the floor, swings out to lie beside him
    add = {}
    roll(add, [(0, 0.0), (11, -180.0), (16, -180.0)], lift=[(0, 0.0), (6, 3.0), (11, 0.0), (13, 0.6), (16, 0.0)],
         wiggle=14.0)
    put(add, WRENCH, "rz", [(0, 0.0), (6, 40.0), (11, 100.0), (13, 84.0), (16, 90.0)])
    put(add, HEAD, "rz", [(0, 0.0), (6, 6.0), (11, 10.0), (16, 10.0)])
    a["D_3"] = still(16, add)

    # D_4: the tumble (20; a failed run, a failed Spike Guard): he trips forward and rolls right over on his shell
    # (his parts, about his middle), comes up on his feet a step on and bumps down
    add = {}
    roll(add, [(0, 0.0), (3, 18.0), (14, 360.0), (20, 360.0)],
         lift=[(0, 0.0), (3, 0.4), (8, 3.6), (14, 0.0), (16, 0.6), (18, 0.0), (20, 0.0)],
         shift=[(0, 0.0), (14, -2.4), (20, -2.4)])
    put(add, HEAD, "tx", [(0, 0.0), (4, 1.2), (14, 1.2), (18, -0.4), (20, 0.0)])
    put(add, WRENCH, "rz", [(0, 0.0), (4, -20.0), (14, 10.0), (17, -8.0), (20, 0.0)])
    a["D_4"] = still(20, add)
    return a


# ------------------------------------------------------------------ the pack ----

def read_disc(src, name):
    if os.path.isdir(src):
        with open(os.path.join(src, name.split("/")[-1]), "rb") as f:
            return f.read()
    import gcdisc
    return gcdisc.Disc(src).read(name)


def lufr_entries(data):
    if data[:4] != b"LUFR":
        raise ValueError("not the friends' pack")
    n = struct.unpack_from(">I", data, 8)[0]
    out = []
    for i in range(n):
        e = data[12 + 0x28 * i:12 + 0x28 * (i + 1)]
        name = e[:32].split(b"\0")[0].decode()
        off, size = struct.unpack_from(">II", e, 32)
        out.append((name, data[off:off + size]))
    return out


def lufr_build(head, entries):
    """the LUFR file: its 8-byte head ("LUFR", version), the entries' table, the blobs back to back (4-aligned)"""
    table = bytearray(4 + 0x28 * len(entries))
    struct.pack_into(">I", table, 0, len(entries))
    body = bytearray()
    start = 8 + len(table)
    for i, (name, blob) in enumerate(entries):
        body.extend(bytes(-len(body) % 4))
        e = bytearray(0x28)
        e[0:32] = name.encode().ljust(32, b"\0")
        struct.pack_into(">II", e, 32, start + len(body), len(blob))
        table[4 + 0x28 * i:4 + 0x28 * (i + 1)] = e
        body.extend(blob)
    return bytes(head[:8]) + bytes(table) + bytes(body)


def lupk_build(pk, anims):
    """a LUPK as luigi_pack.write_pack lays one out: pk's header numbers, tables, patches and texture list, then
    `anims` [(name, blob)]"""
    body = bytearray()
    head = bytearray(P.HEADER)
    head[0:4] = P.MAGIC
    struct.pack_into(">III", head, 4, pk["version"], pk["size"], pk["crc"])

    def put(blob):
        body.extend(bytes(-len(body) % 4))
        off = P.HEADER + len(body)
        body.extend(blob)
        return off
    for i, (name, _size, _c) in enumerate(T.TABLES):
        r = pk["tables"][name]
        struct.pack_into(">II", head, 0x10 + 8 * i, put(b"".join(r)) if r else 0, len(r))
    struct.pack_into(">II", head, 0xD0, len(pk["patches"]),
                     put(b"".join(struct.pack(">IIi", *p) for p in pk["patches"])))
    struct.pack_into(">II", head, 0xD8, len(pk["textures"]), put(b"".join(struct.pack(">I", x) for x in pk["textures"])))
    toff = put(bytes(0x48 * len(anims)))
    for j, (name, blob) in enumerate(anims):
        e = bytearray(0x48)
        e[0:60] = T._pad_name(name, 60)
        struct.pack_into(">II", e, 60, put(blob), len(blob))
        body[toff - P.HEADER + 0x48 * j:toff - P.HEADER + 0x48 * (j + 1)] = e
    struct.pack_into(">II", head, 0xE0, len(anims), toff)
    return bytes(head) + bytes(body)


def merged_pose(base, pk):
    """the model the game makes: the disc's with the pack's animations (one of the same name replaced)"""
    if len(base) != pk["size"] or zlib.crc32(base) & 0xFFFFFFFF != pk["crc"]:
        raise ValueError("this disc's %s isn't the one the pack fits" % MODEL)
    p = T.PoseFile.parse(base)
    by = {a.name: i for i, a in enumerate(p.anims)}
    for name, blob in pk["anims"]:
        a = T.Anim.parse(name, blob)
        if name in by:
            p.anims[by[name]] = a
        else:
            p.anims.append(a)
    return T.PoseFile.parse(P._pad32(p.build()))


WHOLE = ("locator1", "locator2")  # the whole model's groups: never keyed in any clip of his
SCALE_FIELDS = (3, 4, 5)  # sx sy sz: never keyed on any part (no squash, stretch, swell or pulse)


def forbidden(pose):
    """[(group, node float)] a clip of his may never key: the whole model's every channel, every part's scale"""
    out = []
    for g in pose.groups():
        for f in range(24):
            if g.name.lstrip("|") in WHOLE or f in SCALE_FIELDS:
                out.append((g.name.lstrip("|"), g.node + f))
    return out


def stripped(anim, idx):
    """`anim` with every key of the node floats `idx` dropped (those channels held at rest), in place"""
    for k in anim.keys:
        for i in idx:
            k.node.pop(i, None)
    return anim


def guard(pose):
    """refuse a model any of whose animations keys the whole model or scales a part (the disc's own included)"""
    hits = sorted({"%s %s.%d" % (a.name, g, i % 24) for a in pose.anims for g, i in forbidden(pose)
                   if any(i in k.node and k.node[i].n for k in a.keys)})
    if hits:
        raise SystemExit("whole-model or scale keys: %s" % ", ".join(hits))


def rebuild(pack, base, specs, check=True):
    """(the new pack, the merged pose with the clips): his LUPK's animations with `specs` made and put in (same
    name: in its place; new: at the end); every other entry and animation byte for byte. A spec with "strip": its
    source animation's whole-model and scale keys dropped first (the rest of its motion kept, our tracks added).
    check: the result guarded (no animation of his keys the whole model or a part's scale)"""
    entries = lufr_entries(pack)
    k = [n for n, _b in entries].index(MODEL)
    pk = P.read_pack(entries[k][1])
    pose = merged_pose(base, pk)
    idx = [i for _g, i in forbidden(pose)]
    for n in {spec["from"] for spec in specs.values() if spec.get("strip")}:
        stripped(pose.anim(n), idx)
    made = {name: R.make(pose, name, {c: v for c, v in spec.items() if c != "strip"}).build()
            for name, spec in specs.items()}
    anims = []
    for name, blob in pk["anims"]:
        anims.append((name, made.pop(name, blob)))
    anims += [(n, made[n]) for n in specs if n in made]
    entries[k] = (MODEL, lupk_build(pk, anims))
    new = lufr_build(pack, entries)
    pk2 = P.read_pack(entries[k][1])
    out = merged_pose(base, pk2)
    if check:
        guard(out)
    return new, out


def cmd_build(a):
    pack = open(a.pack, "rb").read()
    new, _pose = rebuild(pack, read_disc(a.disc, "a/" + MODEL), clips())
    with open(a.out or a.pack, "wb") as f:
        f.write(new)
    print("%s: %d bytes (was %d), %s's clips: %s" % (a.out or a.pack, len(new), len(pack), MODEL,
                                                     ", ".join(sorted(clips()))))


def cmd_check(a):
    pack = open(a.pack, "rb").read()
    new, _pose = rebuild(pack, read_disc(a.disc, "a/" + MODEL), {}, check=False)
    print("rebuilt with no clips changed: %s" % ("the same bytes" if new == pack else "DIFFERENT"))
    return 0 if new == pack else 1


def cmd_sheet(a):
    import char_sheet as C
    pack = open(a.pack, "rb").read()
    _new, pose = rebuild(pack, read_disc(a.disc, "a/" + MODEL), clips())
    tpl = read_disc(a.disc, "a/" + MODEL + "-")
    images = [(w, h, rows) for w, h, rows, _s, _t in T.tpl_images(tpl)]
    names = a.anims.split(",") if a.anims else sorted(clips())
    longest = max(pose.anim(n).end for n in names)
    at = [float(f) for f in range(0, int(longest) + 1, a.every)]
    C.sheet(pose, images, names, a.out, scale=a.scale, cols=1, at=at)
    print(a.out, ", ".join(names), "frames", at)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    for n in ("build", "check", "sheet"):
        s = sub.add_parser(n)
        s.add_argument("--disc", required=True)
        s.add_argument("--pack", default=PACK)
        if n == "build":
            s.add_argument("--out")
        if n == "sheet":
            s.add_argument("out")
            s.add_argument("--anims")
            s.add_argument("--every", type=int, default=2)
            s.add_argument("--scale", type=float, default=3.0)
    a = ap.parse_args(argv)
    return {"build": cmd_build, "check": cmd_check, "sheet": cmd_sheet}[a.cmd](a) or 0


if __name__ == "__main__":
    sys.exit(main())
