#!/usr/bin/env python3
"""Blooey's battle and field moves (Luigi's partner from chapter 1, the disc's c_lp_gesso) as real animations, and the
tool that writes them into his entry of port/assets/luigi/friend_anims.bin.

The disc draws Blooey as one card: a single quad (4 vertices) with his drawing on it. Everything that card can do is
move, squash or turn the whole drawing, so his moves looked like a sprite being squeezed. Here he gets a body:

- a mesh of his own drawing (pBlooeyMesh): the same texture, the same place and size as the card, cut into a grid
  (MESH_X x MESH_Y vertices, denser through the mask), as a new group beside the card. At rest it is the card
  exactly. The mesh is hidden in the model (visibility 0); every animation here shows it and folds the card to a
  point at its first key (folded, not hidden: the card's child, the soot smoke, still shows in any SOOT_ copy).
  Every animation of his is made here (the disc's S_1/T_1/Z_1/S_2/T_2/Z_2 too, by name, our own motion; the _2 set,
  the game's sooty Blooey, on the darker drawing as the disc has it). BURN_ copies (the darker drawing) and SOOT_
  copies (the soot drawing and the smoke riding the top of his mantle) are made only for the motions in VARIANTS
  (none today: nothing in the game plays them).
- his moves as that mesh's own motion (vertex keys, the game's morphs), from a few body controls that work on parts of
  him, the way a squid moves: the mantle (head) leaning, stretching and filling, the skirt of tentacles fanning out,
  drawing in, trailing and rippling (a wave down them), one tentacle lifting on its own (the front one, his "pen"),
  the mask narrowing. Nothing scales or turns him as a whole except where he really goes over (Torpedo's dash, lying
  sideways to squirt), and even then his body curves and his tentacles trail and ripple.

Model space: x is his front to back (his front is -x: the game turns him to face), y up from his feet; the card spans
x -8..8, y -0.3..17.7, his waist (where the skirt meets the mantle) about y 7.5.

Every frame is the motion functions below, sampled into the game's keys where a straight line (the game's
interpolation) would stray from the motion (pick_keys, KEY_TOL), so a slow loop gets few keys and a quick move many;
two animations of the same bytes are stored once. Size matters (phones): his entry stays near 450 KB. Only our numbers are here:
the disc's model and drawing come from the player's disc (the port merges this pack into it at startup).

  blooey.py --disc ISO_OR_FOLDER [--pack port/assets/luigi/friend_anims.bin] [--out FILE]
            [--sheet OUT.png [--anims A,B] [--frames 6]] [--variants A,B|all] [--check]

--out writes the whole pack (default: --pack, in place); only Blooey's entry changes, the other friends' entries are
copied byte for byte, and so are all of Blooey's animations this file doesn't make. --sheet draws contact sheets of
the merged model (char_sheet.py), no game needed.
"""
import argparse
import math
import os
import struct
import sys
import zlib

HERE = os.path.dirname(os.path.abspath(__file__))
PORT_TOOLS = os.path.dirname(HERE)
REPO = os.path.dirname(os.path.dirname(PORT_TOOLS))
sys.path.insert(0, PORT_TOOLS)

import ttyd_anim as T  # noqa: E402

MODEL = "c_lp_gesso"
PACK = os.path.join(REPO, "port", "assets", "luigi", "friend_anims.bin")
# keys: every frame of a motion is sampled, and a frame becomes a key only where the straight line between keys (the
# game's interpolation) would stray more than KEY_TOL from the motion at some vertex: a slow loop gets a key every
# 6-8 frames, a quick move every 1-3. KEY_TOL is in model units (he is 18 tall: at the battle's ~60 px, 0.12 is
# under half a pixel).
KEY_TOL = 0.15
KEY_DEAD = 1  # a vertex's move of no more than this (1/16 units: a fifth of a pixel at battle size) waits for the next key
KEY_GAP = 8  # the longest gap between keys (frames)

# the mesh: columns and rows (model units), the card's bounds; rows denser through the mask (y 8..11.5)
# (11 x 15: every control below bends him by height alone, straight across x, except the front tentacle (x < -2),
# so the columns are dense only there; the rows stay dense for the ripple down the tentacles and the mask)
MESH_X = [-8.0, -6.5, -5.0, -3.5, -2.0, 0.0, 2.0, 3.5, 5.0, 6.5, 8.0]
MESH_Y = [-0.3, 1.2, 2.7, 4.2, 5.7, 7.0, 8.2, 9.0, 9.8, 10.6, 11.4, 12.6, 14.0, 15.6, 17.7]
U0, U1, V_TOP, V_BOT = -8.0, 8.0, 17.7, -0.3
WAIST = 7.5   # where the skirt meets the mantle
TOP = 17.7
MASK = 9.8    # the mask's middle row
CARD_GROUP = 0  # pPlane1, the disc's card (its visibility id 0)


# ------------------------------------------------------------- easing ----

def clamp(v, lo=0.0, hi=1.0):
    return lo if v < lo else hi if v > hi else v


def smooth(t):
    t = clamp(t)
    return t * t * (3.0 - 2.0 * t)


def ease_out(t):
    t = clamp(t)
    return 1.0 - (1.0 - t) ** 3


def ease_in(t):
    t = clamp(t)
    return t * t * t


def back_out(t, s=1.7):
    """past the end and back: an overshoot that settles"""
    t = clamp(t) - 1.0
    return t * t * ((s + 1.0) * t + s) + 1.0


def curve(pts, f):
    """a value along keyed points [(frame, value, ease)], ease of the segment into that point: "s" smooth (default),
    "o" out (fast start), "i" in (slow start), "b" overshoot, "l" linear"""
    if f <= pts[0][0]:
        return pts[0][1]
    for (t0, v0, *_), (t1, v1, *e) in zip(pts, pts[1:]):
        if f <= t1:
            u = 0.0 if t1 == t0 else (f - t0) / (t1 - t0)
            k = e[0] if e else "s"
            w = {"s": smooth, "o": ease_out, "i": ease_in, "b": back_out, "l": lambda x: x}[k](u)
            return v0 + (v1 - v0) * w
    return pts[-1][1]


# ---------------------------------------------------------- the body ----

REST = dict(lean=0.0, sway=0.0, turn=0.0, dx=0.0, dy=0.0, fill=0.0, tall=0.0, fan=0.0, gather=0.0, trail=0.0,
            wave=0.0, phase=0.0, ripple=1.0, arm=0.0, arm_curl=0.0, arm_len=1.0, squint=0.0, droop=0.0)


def body(x, y, p):
    """where the rest vertex (x, y) is (and its depth: the lifted tentacle comes in front of his body) with the controls p (REST's names):
    lean    the mantle's lean about the waist, degrees (+: back, his head toward +x), curving up through it
    sway    the skirt's swing about the waist, degrees (+: forward, the tentacles toward his front, -x)
    turn    all of him about the waist (Torpedo's dash, lying sideways to squirt), degrees (+: head to his front)
    dx, dy  all of him moved (a hop, a recoil), model units
    fill    the mantle filling with water (wider in its middle, its tip rounder), 0..1
    tall    the mantle stretched long (+) or squat (-), fraction
    fan     the tentacles fanned out and lifted (a stroke's open end), 0..1
    gather  the tentacles drawn together and trailing long (a stroke's push, a dash), 0..1
    trail   the tentacles' tips pushed back by the water (+x), units at the tips
    wave    the ripple down the tentacles, units at the tips; phase its travel (radians), ripple its waves
    arm     the front tentacle (his left on screen at rest, -x) lifted about its root, degrees (+: up past his face)
    arm_curl  its tip curled in, degrees; arm_len  it reaching out longer (1 its own length)
    squint  the mask narrowed (eyes set), 0..1
    droop   the mantle tip flopping (a hurt, a tired settle), degrees"""
    # --- the skirt (below the waist): weight 0 at the waist, 1 at the tips
    ws = smooth((WAIST + 0.5 - y) / (WAIST + 0.8))
    # --- the mantle (above the waist): weight 0 at the waist, 1 at the tip
    wm = smooth((y - WAIST) / (TOP - WAIST))
    X, Y, Z = x, y, 0.0
    # tentacles: fanned (wider, tips up) or gathered (narrow, long)
    X = X * (1.0 + 0.45 * p["fan"] * ws) * (1.0 - 0.55 * p["gather"] * ws)
    Y = Y + (1.6 * p["fan"] * ws * ws) - (2.6 * p["gather"] * ws ** 1.5)
    # the ripple travelling down them, and the water pushing the tips back
    X += p["wave"] * ws ** 1.5 * math.sin(p["phase"] - (WAIST - y) * 0.55 * p["ripple"])
    X += p["trail"] * ws ** 2
    # the front tentacle: the skirt's -x side lobe, about its root (-4, 5.2)
    if p["arm"] or p["arm_curl"]:
        wa = smooth((-x - 2.0) / 4.0) * smooth((7.0 - y) / 3.5)
        if wa > 0.0:
            rx, ry = -3.5, 5.6
            a = math.radians(-p["arm"] * wa)
            ox, oy = X - rx, Y - ry
            k = 1.0 + (p["arm_len"] - 1.0) * wa
            ox, oy = ox * k, oy * k
            ox, oy = ox * math.cos(a) - oy * math.sin(a), ox * math.sin(a) + oy * math.cos(a)
            # its tip (farthest from the root) curls further
            d = clamp(math.hypot(x - rx, y - ry) / 6.0)
            c = math.radians(-p["arm_curl"] * wa * d * d)
            ox, oy = ox * math.cos(c) - oy * math.sin(c), ox * math.sin(c) + oy * math.cos(c)
            X, Y = rx + ox, ry + oy
            Z = 0.5 * wa * clamp(abs(p["arm"]) / 30.0)
    # the mantle: filling, stretching, its tip drooping
    if y > WAIST:
        mid = math.sin(math.pi * clamp((y - WAIST) / (TOP - WAIST))) ** 0.8
        X = X * (1.0 + 0.22 * p["fill"] * mid)
        Y = WAIST + (Y - WAIST) * (1.0 + p["tall"] * wm) + 0.6 * p["fill"] * wm
        if p["droop"]:
            a = math.radians(p["droop"]) * wm * wm
            ox, oy = X, Y - (TOP - 3.0)
            if Y > TOP - 3.0:
                X, Y = ox * math.cos(a) - oy * math.sin(a), (TOP - 3.0) + ox * math.sin(a) + oy * math.cos(a)
    # the mask narrowed about its middle row
    if p["squint"]:
        band = smooth(1.0 - abs(y - MASK) / 1.9)
        Y = MASK + (Y - MASK) * (1.0 - 0.38 * p["squint"] * band) if band > 0 else Y
    # the spine: the mantle curves back (lean) and the skirt swings (sway), each bending progressively from the waist
    if p["lean"] and y > WAIST:
        X, Y = _bend(X, Y, -p["lean"], (Y - WAIST) / (TOP - WAIST))
    if p["sway"] and y < WAIST:
        X, Y = _bend(X, Y, -p["sway"], (WAIST - Y) / WAIST)
    # all of him: turned about the waist, then moved
    if p["turn"]:
        a = math.radians(p["turn"])
        ox, oy = X, Y - WAIST
        X, Y = ox * math.cos(a) - oy * math.sin(a), WAIST + ox * math.sin(a) + oy * math.cos(a)
    return X + p["dx"], Y + p["dy"], Z


def _bend(X, Y, deg, k):
    """(X, Y) turned about the waist by deg times k^1.5 (counter-clockwise +): a curve, more at the ends"""
    a = math.radians(deg) * clamp(k) ** 1.5 if k > 0 else 0.0
    ox, oy = X, Y - WAIST
    return ox * math.cos(a) - oy * math.sin(a), WAIST + ox * math.sin(a) + oy * math.cos(a)


def P(**kw):
    p = dict(REST)
    p.update(kw)
    return p


# ------------------------------------------------------------ motions ----
# each: (end frame, loop, f(frame) -> controls); a loop's last frame must be its first

def torpedo_windup():
    """A_1A, held while the stick is held (a loop): he coils back on himself, tentacles drawn up tight under him and
    curling forward, mantle leaning back and squat, the tentacles' tips trembling; the coil tightens and eases on a
    slow breath. (Koops's Shell Toss wind-up is the model: a pull back that keeps working while held.)"""
    def f(t):
        b = 0.5 - 0.5 * math.cos(2 * math.pi * t / 32.0)  # (the breath of the coil)
        return P(lean=26 + 10 * b, sway=34 + 12 * b, tall=-0.16 - 0.08 * b, fan=0.0, gather=0.45 + 0.2 * b,
                 wave=0.7 + 0.3 * b, phase=2 * math.pi * t / 8.0, ripple=1.6, squint=0.8 + 0.2 * b, dy=-0.8 * b)
    return 32, True, f


def torpedo_launch():
    """A_1E (new): the release, once: the coil snaps open, he stretches long and goes over head first (into A_1B)"""
    def f(t):
        return P(lean=curve([(0, 31), (3, -14, "o"), (8, 0)], t),
                 sway=curve([(0, 40), (3, -16, "o"), (8, 0)], t),
                 turn=curve([(0, 0), (2, 0), (8, 90, "o")], t),
                 gather=curve([(0, 0.5), (3, 1.0, "o"), (8, 1.0)], t),
                 tall=curve([(0, -0.15), (3, 0.16, "o"), (8, 0.12)], t),
                 trail=curve([(0, 0), (8, 2.0)], t),
                 squint=0.8, wave=curve([(0, 0.3), (8, 0.5)], t), phase=2 * math.pi * t / 6.0, ripple=1.4)
    return 8, False, f


def torpedo_dash():
    """A_1B, the dash (a loop): head first and level, mantle stretched long, tentacles together and streaming behind,
    a quick ripple running down them"""
    def f(t):
        return P(turn=90, gather=1.0, tall=0.12, trail=2.0, wave=0.55, phase=2 * math.pi * t / 8.0, ripple=1.4,
                 squint=0.8, lean=2.0 * math.sin(2 * math.pi * t / 8.0))
    return 8, True, f


def torpedo_rebound():
    """A_1C, the hit and the rebound (once): squashed into the foe head first, he recoils, swings upright through a
    tumble (his own body righting, the tentacles flung wide and dragging), and settles with a bob"""
    def f(t):
        return P(turn=curve([(0, 90), (3, 96, "o"), (14, -12, "s"), (20, 4, "s"), (24, 0)], t),
                 tall=curve([(0, -0.22), (3, -0.25), (8, 0.08, "o"), (16, -0.06), (24, 0)], t),
                 fill=curve([(0, 0.35), (4, 0.3), (10, 0.0)], t),
                 gather=curve([(0, 1.0), (4, 0.6), (10, 0.0, "o")], t),
                 fan=curve([(0, 0), (6, 0), (12, 1.3, "o"), (18, 0.3), (24, 0)], t),
                 lean=curve([(0, -18), (6, 14), (14, -16), (20, 5), (24, 0)], t),
                 sway=curve([(0, 0), (8, -30), (16, 14), (24, 0)], t),
                 wave=curve([(0, 0.2), (10, 0.9), (24, 0.0)], t), phase=2 * math.pi * t / 10.0,
                 squint=curve([(0, 1.0), (10, 0.6), (24, 0.0)], t))
    return 24, False, f


def ink_breath():
    """A_2A, drawing in water while the gauge is mashed (a loop): the mantle fills in pulls, each pull lifting him a
    little and drawing the tentacles up under him, which then ripple open again; a deep breath held between"""
    def f(t):
        # one pull every 20 frames: a quick gulp (6 frames), then a slower settle
        u = (t % 20) / 20.0
        g = ease_out(u / 0.3) if u < 0.3 else 1.0 - smooth((u - 0.3) / 0.7)
        return P(fill=0.55 + 0.55 * g, tall=0.08 + 0.14 * g, gather=0.1 + 0.7 * g, fan=0.6 * (1 - g),
                 lean=-8.0 + 14.0 * g, dy=1.8 * g, wave=0.6, phase=2 * math.pi * t / 20.0, squint=0.3 + 0.5 * g)
    return 40, True, f


def ink_squirt():
    """A_2B, the squirt (once): from the breath he rears back, then whips over onto his side, the tentacles' end at
    the foe (his front), and pumps the ink out in three strokes: the mantle squeezing down each time, the tentacles
    flaring open and kicking back; the last stroke the strongest, then he hangs there, spent"""
    def f(t):
        over = curve([(0, 0), (6, 24, "o"), (8, 24), (14, -90, "b")], t)  # (a rear back, then over onto his side, tail first)
        stroke = 0.0
        for s0, k in ((14, 0.9), (24, 0.9), (34, 1.2)):
            if s0 <= t < s0 + 10:
                u = (t - s0) / 10.0
                stroke = k * (ease_out(u / 0.25) if u < 0.25 else 1.0 - smooth((u - 0.25) / 0.75))
        return P(turn=over, lean=curve([(0, 0), (5, -10), (12, 6)], t),
                 fill=curve([(0, 0.7), (12, 0.6), (42, 0.0)], t) - 0.35 * stroke,
                 tall=curve([(0, 0.1), (12, 0.05), (48, 0.0)], t) - 0.08 * stroke,
                 fan=max(0.0, curve([(0, 0.2), (8, 0.0), (12, 0.5)], t) - 0.6 * stroke),
                 gather=curve([(0, 0.3), (8, 0.6), (12, 0.0)], t) + 0.9 * stroke,
                 dx=1.6 * stroke * (1 if over < -45 else 0),
                 wave=0.3 + 0.4 * stroke, phase=2 * math.pi * t / 10.0, squint=curve([(0, 0.5), (12, 0.9), (44, 0.6)], t))
    return 48, False, f


def ink_recover():
    """A_2C (new), righting after the squirt (once): he swims back upright, the tentacles sweeping down under him
    and a last ripple as he settles"""
    def f(t):
        return P(turn=curve([(0, -90), (16, 8, "s"), (22, -3), (26, 0)], t),
                 lean=curve([(0, 6), (10, -12), (20, 8), (26, 0)], t),
                 sway=curve([(0, 0), (8, -22), (18, 14), (26, 0)], t),
                 fan=curve([(0, 0.2), (10, 0.6), (20, 0.35), (26, 0.0)], t),
                 wave=curve([(0, 0.6), (26, 0.0)], t), phase=2 * math.pi * t / 13.0,
                 dy=curve([(0, 0), (12, 1.0), (22, -0.3), (26, 0)], t),
                 squint=curve([(0, 0.6), (26, 0.0)], t))
    return 26, False, f


def hold_lunge():
    """A_3A, the lunge (once): he gathers low, then throws himself forward mantle first, the tentacles flung wide
    open behind it ready to close round the foe (the command's press is as they close: A_3D)"""
    def f(t):
        return P(dx=curve([(0, 0), (5, 2.0), (7, 2.0), (16, -4.5, "o")], t),
                 lean=curve([(0, 0), (5, 24), (7, 24), (12, -26, "o"), (16, -20)], t),
                 tall=curve([(0, 0), (5, -0.22), (7, -0.22), (11, 0.16, "o"), (16, 0.08)], t),
                 gather=curve([(0, 0), (5, 0.6), (7, 0.6), (10, 0.0)], t),
                 fan=curve([(0, 0), (7, 0.0), (12, 1.3, "o"), (16, 1.2)], t),
                 sway=curve([(0, 0), (5, -14), (7, -14), (12, 26), (16, 30)], t),
                 wave=curve([(0, 0.2), (12, 0.6)], t), phase=2 * math.pi * t / 8.0,
                 squint=curve([(0, 0), (5, 0.8)], t))
    return 16, False, f


def hold_squeeze():
    """A_3D, the squeeze (a loop): the tentacles wrapped close round the foe in front of him, squeezing in pulses,
    the mantle straining forward and filling with each one"""
    def f(t):
        u = (t % 15) / 15.0
        q = ease_out(u / 0.35) if u < 0.35 else 1.0 - smooth((u - 0.35) / 0.65)
        return P(dx=-3.5 - 0.8 * q, lean=-18 - 10 * q, sway=36 + 14 * q, gather=0.5 + 0.45 * q, fan=0.0,
                 tall=0.06 - 0.16 * q, fill=0.1 + 0.4 * q, trail=-1.8 - 1.4 * q, wave=0.4 * (1 - q),
                 phase=2 * math.pi * t / 30.0, squint=0.6 + 0.4 * q)
    return 30, True, f


def hold_release():
    """A_3C, letting go (once): the tentacles spring open and he pushes back off the foe, then gathers himself"""
    def f(t):
        return P(dx=curve([(0, -4.0), (8, 1.5, "o"), (12, 1.0), (16, 0)], t),
                 lean=curve([(0, -22), (6, 18, "o"), (12, -5), (16, 0)], t),
                 sway=curve([(0, 40), (6, -24, "o"), (12, 6), (16, 0)], t),
                 gather=curve([(0, 0.8), (4, 0.0, "o")], t),
                 fan=curve([(0, 0), (4, 1.3, "o"), (8, 1.2), (13, 0.1), (16, 0)], t),
                 trail=curve([(0, -2.4), (6, 0.0)], t),
                 wave=curve([(0, 0.2), (8, 0.6), (16, 0.1)], t), phase=2 * math.pi * t / 8.0,
                 squint=curve([(0, 1.0), (16, 0.0)], t))
    return 16, False, f


def read_aim():
    """A_4A, peering at the foe (once, ends held): he leans in, mask narrowed, and lifts his front tentacle up by his
    face like a pen, its tip curling"""
    def f(t):
        return P(arm=curve([(0, 0), (4, -12), (14, 58, "b"), (24, 50)], t),
                 arm_len=curve([(0, 1.0), (14, 1.55, "b"), (24, 1.45)], t),
                 arm_curl=curve([(0, 0), (14, 45), (24, 35)], t),
                 lean=curve([(0, 0), (4, -6), (12, -18, "b"), (24, -15)], t),
                 sway=curve([(0, 0), (12, -8), (24, -6)], t),
                 squint=curve([(0, 0), (12, 0.9), (24, 0.8)], t),
                 wave=0.15, phase=2 * math.pi * t / 24.0)
    return 24, False, f


def read_scribble():
    """A_4B, the scribble (a loop, from where A_4A ends): the pen tentacle dashes off notes in quick strokes, the
    mantle nodding along"""
    def f(t):
        s = math.sin(2 * math.pi * t / 10.0)
        c = math.sin(2 * math.pi * t / 5.0)
        return P(arm=50 + 16 * s, arm_len=1.45 + 0.1 * c, arm_curl=35 + 35 * c, lean=-15 + 6 * math.sin(2 * math.pi * t / 20.0),
                 sway=-6, squint=0.8, dy=0.4 * math.sin(2 * math.pi * t / 20.0), wave=0.15, phase=2 * math.pi * t / 40.0)
    return 40, True, f


def appeal():
    """O_2, his appeal (once): a show-off swirl, mantle thrown back and puffed proud, the tentacles fanned out wide
    and rippling, then a bob as he settles"""
    def f(t):
        return P(lean=curve([(0, 0), (6, -14), (16, 24, "o"), (36, 20), (48, 0)], t),
                 sway=curve([(0, 0), (6, 10), (16, -16, "o"), (36, -12), (48, 0)], t),
                 fill=curve([(0, 0), (6, -0.1), (16, 0.9, "o"), (36, 0.8), (48, 0)], t),
                 fan=curve([(0, 0), (6, 0.2), (16, 1.4, "o"), (36, 1.3), (48, 0)], t),
                 dy=curve([(0, 0), (6, -1.2), (16, 3.0, "o"), (36, 2.6), (44, -0.6), (48, 0)], t),
                 wave=curve([(0, 0.1), (16, 0.8), (40, 0.4), (48, 0)], t), phase=2 * math.pi * t / 12.0,
                 squint=curve([(0, 0), (16, 0.7), (40, 0.7), (48, 0)], t))
    return 48, False, f


# ---- round 3: the rest of his set on the body (everything that was still the flat card) ----

def _cyc(t, period):
    """0..1 through a cycle of `period` frames"""
    return (t % period) / float(period)


def _stroke(u):
    """a swim stroke over a cycle 0..1: 1 at the push (quick), back to 0 as he drifts (slow)"""
    return ease_out(u / 0.3) if u < 0.3 else 1.0 - smooth((u - 0.3) / 0.7)


def rest_pose():
    """Z_1 (and Z_2): his still pose, on the body"""
    return 0, False, lambda t: P()


def idle():
    """S_1 (and S_2): hovering in place: a slow bob, the mantle breathing, the tentacles' ends rippling and drifting
    open and closed, a little look about"""
    def f(t):
        w = 2 * math.pi * t / 70.0
        return P(dy=0.35 * math.sin(w), fill=0.12 + 0.12 * math.sin(w + 0.6), fan=0.3 + 0.3 * math.sin(w + 2.2),
                 lean=6.0 * math.sin(w * 2 + 0.5), sway=-6.0 * math.sin(w * 2 + 1.5), wave=0.75, phase=w * 2,
                 tall=0.04 * math.sin(w + 3.0))
    return 70, True, f, 3


def talk():
    """T_1: talking: the mantle nods on the words, the tentacles flick open with each, the mask narrowing as he
    makes a point"""
    def f(t):
        w = 2 * math.pi * t / 14.0
        return P(lean=-9.0 * math.sin(w), sway=6.0 * math.sin(w), fan=0.3 + 0.3 * math.sin(w + 1.2),
                 fill=0.1 + 0.1 * math.sin(w), dy=0.4 * math.sin(w), squint=0.3 + 0.3 * math.sin(w + 0.5),
                 wave=0.4, phase=w)
    return 14, True, f


def talk_lean():
    """T_2: leaning in to say something (once, held): his mantle tips toward his listener and his mask narrows"""
    def f(t):
        return P(lean=curve([(0, 0), (8, 6), (18, -14, "o"), (36, -12)], t),
                 sway=curve([(0, 0), (18, 8), (36, 6)], t), squint=curve([(0, 0), (18, 0.6)], t),
                 dy=curve([(0, 0), (8, -0.4), (18, 0.4), (36, 0.3)], t), wave=0.4, phase=2 * math.pi * t / 18.0)
    return 36, False, f


def swim(period, strength, lean):
    """a swim loop (walk, run, the field's swims): stroke after stroke, each one a push (the tentacles gathered
    and trailing, the mantle long, a lift) and a drift (the tentacles fanning open, sinking back)"""
    def f(t):
        g = _stroke(_cyc(t, period))
        return P(gather=0.75 * strength * g, fan=0.55 * strength * (1.0 - g), tall=0.12 * strength * g,
                 dy=1.6 * strength * g - 0.4 * strength, trail=1.2 * strength * g, lean=lean - 6.0 * strength * g,
                 sway=-8.0 * strength * g, wave=0.5 * strength, phase=2 * math.pi * t / period,
                 fill=0.15 * strength * (1.0 - g))
    return f


def walk():
    """W_1, W_2: unhurried swimming along, two strokes a cycle, head a little forward"""
    return 40, True, swim(20, 1.0, -4.0)


def run():
    """R_1, R_2: hurrying: quicker, harder strokes, head down and forward"""
    return 20, True, swim(10, 1.3, -14.0)


def jump_up():
    """J_1A: a push off: gathered long, the tentacles trailing tight"""
    def f(t):
        return P(gather=curve([(0, 0.3), (3, 1.0, "o"), (8, 0.8)], t), tall=curve([(0, -0.15), (3, 0.18, "o"), (8, 0.12)], t),
                 trail=curve([(0, 0), (4, 1.5)], t), lean=curve([(0, 6), (4, -6), (8, -4)], t),
                 wave=0.4, phase=2 * math.pi * t / 8.0)
    return 8, False, f


def fall():
    """J_1B: coming down (a loop): the tentacles fanned out like a parachute, rippling, the mantle steady"""
    def f(t):
        w = 2 * math.pi * t / 16.0
        return P(fan=0.9 + 0.2 * math.sin(w), lean=3.0 * math.sin(w), wave=0.7, phase=w * 2, tall=-0.04,
                 fill=0.1)
    return 16, True, f


def hurt():
    """D_1: hit (a loop): jolted back, mask squeezed shut, the mantle crumpling, the tentacles flung"""
    def f(t):
        u = _cyc(t, 8)
        j = 1.0 - smooth(u)
        return P(lean=18.0 * j + 6, sway=-20.0 * j, tall=-0.18 * j, fan=0.8 * j + 0.2, squint=1.0, droop=-20.0 * j,
                 dx=1.2 * j, wave=0.6, phase=2 * math.pi * u)
    return 8, True, f


def hurt_long():
    """D_2: badly hurt (a loop): sagging, the mantle drooping over, the tentacles limp and barely stirring, a slow
    wobble as he tries to stay up"""
    def f(t):
        w = 2 * math.pi * t / 92.0
        return P(droop=24.0 + 8.0 * math.sin(w * 2), lean=-8.0 + 5.0 * math.sin(w * 2), tall=-0.12, squint=0.9,
                 gather=0.25, fan=0.0, dy=-0.6 + 0.4 * math.sin(w * 2 + 1.0), wave=0.25, phase=w * 4)
    return 92, True, f, 4


def knocked_over():
    """D_3: knocked over onto his back (once), the tentacles flailing up and settling"""
    def f(t):
        return P(turn=curve([(0, 0), (8, -70, "o"), (12, -88), (14, -82), (16, -85)], t),
                 dy=curve([(0, 0), (5, 2.0, "o"), (12, -2.5), (16, -2.6)], t),
                 fan=curve([(0, 0), (6, 1.2, "o"), (16, 0.4)], t), squint=1.0,
                 tall=curve([(0, 0), (12, -0.1), (14, -0.16), (16, -0.1)], t), wave=0.8, phase=2 * math.pi * t / 8.0)
    return 16, False, f


def get_up():
    """D_4: back up (once): he rolls up off his back, a push of the tentacles, a bob to settle"""
    def f(t):
        return P(turn=curve([(0, -85), (4, -90), (14, 8, "o"), (17, -2), (20, 0)], t),
                 lean=curve([(0, 0), (14, -6), (18, 8), (20, 0)], t),
                 dy=curve([(0, -2.6), (8, 1.4), (16, -0.3), (20, 0)], t),
                 gather=curve([(0, 0.0), (4, 0.8, "o"), (12, 0.0)], t), fan=curve([(0, 0.4), (4, 0), (10, 0.6), (14, 0.5), (20, 0)], t),
                 sway=curve([(0, 0), (4, -12), (10, -18), (16, 6), (20, 0)], t),
                 squint=curve([(0, 1.0), (14, 1.0), (20, 0.0)], t), wave=0.5, phase=2 * math.pi * t / 10.0)
    return 20, False, f


def lying():
    """D_5: flat on his back, out of it"""
    return 0, False, lambda t: P(turn=-85, dy=-2.6, tall=-0.1, fan=0.4, squint=1.0)


def sleep():
    """N_1: asleep (a loop): drooping, eyes shut, slow deep breaths filling the mantle, the tentacles curled in"""
    def f(t):
        w = 2 * math.pi * t / 120.0
        return P(droop=14.0, lean=-6.0, squint=1.0, gather=0.3, fill=0.15 + 0.3 * (0.5 - 0.5 * math.cos(w)),
                 tall=-0.08 + 0.06 * (0.5 - 0.5 * math.cos(w)), dy=-0.8 + 0.5 * math.sin(w), wave=0.2, phase=w * 2)
    return 120, True, f, 4


def dizzy():
    """X_1: dizzy (a loop): the mantle reeling round in circles over a skirt swinging the other way"""
    def f(t):
        w = 2 * math.pi * t / 48.0
        return P(lean=16.0 * math.sin(w), sway=12.0 * math.sin(w + math.pi), droop=10.0 * math.cos(w),
                 dx=0.8 * math.cos(w), squint=0.7, fan=0.3 + 0.2 * math.sin(w * 2), wave=0.5, phase=w * 2)
    return 48, True, f, 3


def puzzled():
    """Q_1: puzzled (held, a loop): his mantle tipped over to one side, the front tentacle up at his chin"""
    def f(t):
        return P(lean=-10.0, droop=-18.0, arm=40 + 4 * math.sin(2 * math.pi * t / 8.0), arm_len=1.3, arm_curl=50,
                 squint=0.4, wave=0.2, phase=2 * math.pi * t / 8.0)
    return 8, True, f


def brace():
    """C_1: waiting for his command (a loop): ready, coiled a little, tentacles working, bobbing on the spot"""
    def f(t):
        w = 2 * math.pi * t / 48.0
        return P(lean=8.0 + 4.0 * math.sin(w * 2), sway=10.0 + 4.0 * math.sin(w * 2), tall=-0.08 + 0.04 * math.sin(w * 2),
                 dy=0.6 * math.sin(w * 2), gather=0.2, squint=0.4, wave=0.7, phase=w * 4, fan=0.2 + 0.15 * math.sin(w * 2 + 1))
    return 48, True, f, 3


def guard():
    """G_1: guarding (once): he balls up, the tentacles drawn tight up under him, mantle squat and down, held, then
    unrolls"""
    def f(t):
        return P(tall=curve([(0, 0), (4, -0.28, "o"), (32, -0.26), (40, 0)], t),
                 gather=curve([(0, 0), (4, 0.9, "o"), (32, 0.85), (40, 0)], t),
                 lean=curve([(0, 0), (4, -12, "o"), (32, -10), (40, 0)], t),
                 sway=curve([(0, 0), (4, 24, "o"), (32, 22), (40, 0)], t),
                 dy=curve([(0, 0), (4, -1.2), (32, -1.0), (40, 0)], t), squint=curve([(0, 0), (4, 1.0), (32, 1.0), (40, 0)], t))
    return 40, False, f


def superguard():
    """G_2: the superguard (once): balled up, then he bursts open, tentacles flung wide and mantle thrust, and settles"""
    def f(t):
        return P(tall=curve([(0, -0.26), (4, -0.3), (8, 0.18, "o"), (16, -0.05), (24, 0)], t),
                 gather=curve([(0, 0.85), (4, 0.9), (7, 0.0, "o")], t),
                 fan=curve([(0, 0), (6, 0), (9, 1.4, "o"), (18, 0.3), (28, 0)], t),
                 lean=curve([(0, -10), (4, -12), (9, 14, "o"), (18, -4), (26, 0)], t),
                 dx=curve([(0, 0), (4, 0.6), (9, -2.0, "o"), (20, 0)], t),
                 dy=curve([(0, -1.0), (9, 1.6, "o"), (22, 0)], t), squint=curve([(0, 1.0), (9, 0.8), (30, 0)], t),
                 wave=curve([(0, 0), (9, 0.9), (40, 0)], t), phase=2 * math.pi * t / 10.0)
    return 40, False, f


def use_item():
    """I_1: using an item (once): the front tentacle lifts it up to him, mantle leaning to it"""
    def f(t):
        return P(arm=curve([(0, 0), (6, 62, "o"), (10, 56)], t), arm_len=curve([(0, 1.0), (6, 1.4)], t),
                 arm_curl=curve([(0, 0), (6, 40)], t), lean=curve([(0, 0), (6, -10)], t),
                 dy=curve([(0, 0), (5, 0.8), (10, 0.5)], t))
    return 10, False, f


def appeal_wave():
    """O_1: the other appeal (once): he puffs up proud and waves the front tentacle to the crowd, the others fanned,
    then settles with a bob"""
    def f(t):
        wav = math.sin(2 * math.pi * clamp((t - 12) / 28.0) * 2) if 12 <= t <= 40 else 0.0
        return P(fill=curve([(0, 0), (8, -0.1), (16, 0.7, "o"), (40, 0.6), (56, 0)], t),
                 lean=curve([(0, 0), (8, -8), (16, 14, "o"), (40, 12), (56, 0)], t),
                 fan=curve([(0, 0), (16, 1.0, "o"), (40, 0.9), (56, 0)], t),
                 arm=curve([(0, 0), (12, 70, "o"), (40, 70), (50, 0)], t) + 22.0 * wav,
                 arm_len=curve([(0, 1.0), (12, 1.5), (40, 1.5), (50, 1.0)], t), arm_curl=curve([(0, 0), (12, 20), (50, 0)], t),
                 dy=curve([(0, 0), (8, -1.0), (16, 2.4, "o"), (40, 2.0), (50, -0.5), (56, 0)], t),
                 squint=curve([(0, 0), (16, 0.8), (44, 0.8), (56, 0)], t), wave=0.6, phase=2 * math.pi * t / 14.0)
    return 56, False, f


def cheer():
    """Y_1: cheering (a loop): happy hops, the tentacles flaring at the top of each, eyes squeezed in a grin"""
    def f(t):
        u = _cyc(t, 14)
        h = math.sin(math.pi * u)
        return P(dy=2.6 * h, fan=0.2 + 1.0 * h, gather=0.6 * (1 - h) * (1 - h), tall=0.1 * h - 0.16 * (1 - h) ** 2,
                 lean=-6.0 * h, squint=0.9, wave=0.6, phase=2 * math.pi * u)
    return 14, True, f


def field_swim():
    """F_1: the field's swim (a loop): slow strokes"""
    return 40, True, swim(20, 0.9, -2.0), 3


def flip_rise():
    """F_2: he rises and rolls over onto his back (once): a push up, the body turning over through a curve"""
    def f(t):
        return P(turn=curve([(0, 0), (6, 10), (22, -180, "o"), (30, -180)], t),
                 dy=curve([(0, 0), (6, -0.8), (13, 6.0, "o"), (22, -1.0), (30, -1.2)], t),
                 gather=curve([(0, 0), (6, 0.9, "o"), (14, 0.2), (22, 0.0)], t),
                 fan=curve([(0, 0), (12, 0.6), (22, 0.8), (30, 0.4)], t), wave=0.6, phase=2 * math.pi * t / 10.0,
                 lean=curve([(0, 0), (10, -20), (16, 20), (22, 0)], t), sway=curve([(0, 0), (12, 18), (18, -12), (24, 0)], t))
    return 30, False, f


def drop_land():
    """F_3: dropping back down (once): falling in, landing with a squash of the tentacles and a bob"""
    def f(t):
        return P(dy=curve([(0, -8.0), (12, 0.3, "o"), (16, -0.6), (22, 0.2), (26, 0)], t),
                 fan=curve([(0, 1.0), (12, 1.2), (16, 0.6), (26, 0)], t),
                 tall=curve([(0, 0.1), (12, -0.16), (18, 0.05), (26, 0)], t), wave=curve([(0, 0.7), (30, 0.1)], t),
                 phase=2 * math.pi * t / 10.0)
    return 30, False, f


def swim_carry():
    """F_4: carrying Luigi across the water (a loop): low and flat under him, strong steady strokes, the mantle
    held level"""
    def f(t):
        g = _stroke(_cyc(t, 20))
        return P(tall=-0.18 + 0.05 * g, gather=0.6 * g, fan=0.6 * (1 - g), trail=1.8 * g, sway=-10.0 * g,
                 dy=0.5 * g, wave=0.6, phase=2 * math.pi * t / 20.0, squint=0.4)
    return 40, True, f, 2


def hold_squeeze_b():
    """A_3B: the hold's grip, a slower squeeze (a loop)"""
    def f(t):
        q = _stroke(_cyc(t, 20))
        return P(dx=-3.5 - 0.6 * q, lean=-18 - 8 * q, sway=36 + 10 * q, gather=0.5 + 0.35 * q, tall=0.06 - 0.12 * q,
                 fill=0.1 + 0.3 * q, trail=-1.8 - 1.0 * q, squint=0.7 + 0.3 * q, wave=0.3 * (1 - q), phase=2 * math.pi * t / 20.0)
    return 20, True, f


MOTIONS = {
    "A_1A": torpedo_windup, "A_1E": torpedo_launch, "A_1B": torpedo_dash, "A_1C": torpedo_rebound,
    "A_2A": ink_breath, "A_2B": ink_squirt, "A_2C": ink_recover,
    "A_3A": hold_lunge, "A_3B": hold_squeeze_b, "A_3D": hold_squeeze, "A_3C": hold_release,
    "A_4A": read_aim, "A_4B": read_scribble,
    "O_2": appeal, "O_1": appeal_wave, "Y_1": cheer,
    "Z_1": rest_pose, "S_1": idle, "T_1": talk, "T_2": talk_lean, "Z_2": rest_pose, "S_2": idle,
    "W_1": walk, "W_2": walk, "R_1": run, "R_2": run, "J_1A": jump_up, "J_1B": fall,
    "D_1": hurt, "D_2": hurt_long, "D_3": knocked_over, "D_4": get_up, "D_5": lying,
    "N_1": sleep, "X_1": dizzy, "Q_1": puzzled, "C_1": brace, "G_1": guard, "G_2": superguard, "I_1": use_item,
    "F_1": field_swim, "F_2": flip_rise, "F_3": drop_land, "F_4": swim_carry,
}
# BURN_/SOOT_ copies (the darker / soot drawing, the soot smoke): made only for the motions named here. Nothing in
# the game asks for a BURN_ or SOOT_ animation today (a burned partner is drawn black by the battle; the game's sooty
# Blooey, the NPC キック２, plays the _2 set), so none are made: each copy would cost as much as its motion. Name a
# motion here (or pass --variants) when something plays its copy.
VARIANTS = ()
DARK = ("S_2", "Z_2", "T_2")  # the disc's sooty NPC set on the darker drawing, as the disc has them
CARD_REST = [(-8.0, -0.3), (8.0, -0.3), (-8.0, 17.7), (8.0, 17.7)]  # (the card's corners, its pos order)


def all_names():
    for n in MOTIONS:
        yield n
        if n in VARIANTS and n not in DARK:
            yield "BURN_" + n
            yield "SOOT_" + n


def base_name(n):
    for pre in ("BURN_", "SOOT_"):
        if n.startswith(pre):
            return n[len(pre):]
    return n


# ------------------------------------------------------- the mesh records ----

def _f(*v):
    return struct.pack(">%df" % len(v), *v)


def _i(*v):
    return struct.pack(">%di" % len(v), *v)


def mesh_rest():
    return [(x, y) for y in MESH_Y for x in MESH_X]


def mesh_records(base, old):
    """the mesh's records appended after the pack's own (old: the existing pack's tables, kept first), and its group
    index, visibility index and first vertex in the merged model"""
    t = {k: list(v) for k, v in old.items()}
    nb = {k: len(base.tables[k]) for k in base.tables}
    no = {k: len(t[k]) for k in t}
    first = lambda k: nb[k] + no[k]  # noqa: E731
    nx, ny = len(MESH_X), len(MESH_Y)
    verts = mesh_rest()
    pos0, nrm0, clr0, tvx0 = first("pos"), first("nrm"), first("clr"), first("texVtx")
    pidx0, nidx0, cidx0, tidx0 = first("posIdx"), first("nrmIdx"), first("clrIdx"), first("texIdx0")
    dc0, draw0, shape0 = first("drawCalls"), first("draws"), first("shapes")
    vis0, node0 = first("vis"), first("node")
    for x, y in verts:
        t["pos"].append(_f(x, y, 0.0))
        t["nrm"].append(_f(0.0, 0.0, 1.0))
        t["clr"].append(b"\xff\xff\xff\xff")
        t["texVtx"].append(_f((x - U0) / (U1 - U0), (V_TOP - y) / (V_TOP - V_BOT)))
    calls = 0
    for j in range(ny - 1):
        for i in range(nx - 1):
            bl, br = j * nx + i, j * nx + i + 1
            tl, tr = bl + nx, br + nx
            for v in (bl, br, tr, tl):  # (the card's own fan order)
                t["posIdx"].append(_i(v))
                t["nrmIdx"].append(_i(nrm0 + v))
                t["clrIdx"].append(_i(clr0 + v))
                t["texIdx0"].append(_i(v))
            t["drawCalls"].append(_i(4 * calls, 4))
            calls += 1
    # the shape: the card's, its ranges ours
    sh = bytearray(base.tables["shapes"][0])
    sh[0:64] = T._pad_name("pBlooeyMeshShape", 64)
    ranges = [pos0, len(verts), 0, 0, 0, 0, tvx0, len(verts)] + [tvx0 + len(verts), 0] * 7
    struct.pack_into(">22i", sh, 0x40, *ranges)
    struct.pack_into(">2i", sh, 0x98, draw0, 1)
    t["shapes"].append(bytes(sh))
    # the draw: the card's (its texture slot 0, so the BURN_/SOOT_ drawings switch it too), its calls and indices ours
    dr = bytearray(base.tables["draws"][0])
    struct.pack_into(">2i", dr, 0x38, dc0, calls)
    struct.pack_into(">3i", dr, 0x40, pidx0, nidx0, cidx0)
    struct.pack_into(">i", dr, 0x4C, tidx0)
    t["draws"].append(bytes(dr))
    t["vis"].append(b"\x00")  # (hidden, but in our animations)
    rest_node = base.tables["node"][0:24]  # (the card's own rest: its pivots at its middle)
    t["node"].extend(rest_node)
    g = bytearray(0x58)
    g[0:64] = T._pad_name("pBlooeyMesh", 64)
    struct.pack_into(">6i", g, 0x40, -1, -1, shape0, vis0, node0, 0)
    t["groups"].append(bytes(g))
    group = nb["groups"] - 1 + no["groups"]  # (the merge puts the pack's groups before the root)
    return t, group, vis0, pos0


# ---------------------------------------------------------- animations ----

SMOKE_NODE = 72  # the soot smoke card's node (the pack's own group, after the disc's three): tx 72, ty 73, sy 76, rz 80
SMOKE_VIS = 3
SMOKE_AT = (0.0, 15.6)  # the mesh point the smoke rises from (the top of his mantle, under the smoke card)
CARD_POS = 0  # the card's four vertices (its shape's)


def _variant_tex(name):
    """(the texture slot 0's drawing added, whether the soot smoke shows) for an animation's name: BURN_ the darker
    drawing (+1), SOOT_ the soot drawing (+2) and the smoke, DARK (the disc's sooty NPC's S_2/Z_2/T_2) the darker one"""
    if name.startswith("BURN_"):
        return 1, False
    if name.startswith("SOOT_"):
        return 2, True
    if name in DARK:
        return 1, False
    return 0, False


# ------------------------------------------------------------- the guard ----
# The rule (owner 12-11): no whole-model transform used as animation. Every clip here is checked as it's made, and
# the tool fails on any:
#  - node key on a group of his (the root |locator1, locator2, the card pPlane1, the mesh pBlooeyMesh): only the soot
#    smoke card's own node (a prop, not his body) may be keyed, and never a scale channel of anything (sx sy sz);
#  - frame where his body has moved only as a whole: the best fit of one rotation, uniform scale and move from his
#    rest to that frame (all his mesh's vertices) leaves less than GUARD_PARTS of part motion while that fit isn't
#    the identity (a turn of GUARD_TURN, a move of GUARD_MOVE, a scale of GUARD_SCALE or more): a rigid turn, a
#    hop or a squash of the whole drawing with nothing of his own moving.
# No fixed rest proportion is exempted (his rest is the card exactly).
GUARD_PARTS = 0.25   # model units of part motion (RMS) a frame needs when he also moves as a whole
GUARD_TURN = 3.0     # degrees
GUARD_MOVE = 0.4     # model units
GUARD_SCALE = 0.03   # fraction
SCALE_FIELDS = (3, 4, 5)


def _fit_whole(rest, now):
    """(degrees, move, scale, residual RMS): the similarity transform that best takes rest to now (2D Procrustes)"""
    n = float(len(rest))
    ax = sum(p[0] for p in rest) / n
    ay = sum(p[1] for p in rest) / n
    bx = sum(p[0] for p in now) / n
    by = sum(p[1] for p in now) / n
    sxx = sxy = 0.0
    var = 0.0
    for (x, y), (X, Y) in zip(rest, now):
        x, y, X, Y = x - ax, y - ay, X - bx, Y - by
        sxx += x * X + y * Y
        sxy += x * Y - y * X
        var += x * x + y * y
    ang = math.atan2(sxy, sxx)
    sc = math.hypot(sxx, sxy) / var
    c, s_ = math.cos(ang) * sc, math.sin(ang) * sc
    res = 0.0
    for (x, y), (X, Y) in zip(rest, now):
        px = c * (x - ax) - s_ * (y - ay) + bx
        py = s_ * (x - ax) + c * (y - ay) + by
        res += (px - X) ** 2 + (py - Y) ** 2
    return math.degrees(ang), math.hypot(bx - ax, by - ay), sc, math.sqrt(res / n)


def guard(name, frames_xy, rest, node_keys):
    """the reasons clip `name` breaks the rule (empty: it doesn't)"""
    bad = []
    for t, idx in node_keys:
        f = (idx - SMOKE_NODE) if SMOKE_NODE <= idx < SMOKE_NODE + 24 else None
        if f is None:
            bad.append("frame %g keys node %d (a group of his body, not the smoke)" % (t, idx))
        elif f in SCALE_FIELDS:
            bad.append("frame %g keys a scale channel (node %d)" % (t, idx))
    for t, now in frames_xy:
        ang, mv, sc, res = _fit_whole(rest, now)
        whole = abs(ang) >= GUARD_TURN or mv >= GUARD_MOVE or abs(sc - 1.0) >= GUARD_SCALE
        if whole and res < GUARD_PARTS:
            bad.append("frame %g moves him only as a whole (turn %.1f, move %.2f, scale %.3f; parts %.2f)" %
                       (t, ang, mv, sc, res))
    return bad


GUARD_FAILS = []


def _q(v):
    return int(round(v * 16))


KEYS = [0]


def pick_keys(every, rest):
    """the frames made keys: from each key, the farthest frame (up to KEY_GAP on) whose straight line from it keeps
    every vertex of every frame between within KEY_TOL of the motion (the keys' values as the game stores them, in
    1/16 units)"""
    end = len(every) - 1
    tol = KEY_TOL * 16

    def fits(i, j):
        a, b = every[i], every[j]
        for fr in range(i + 1, j):
            t = (fr - i) / float(j - i)
            for v in range(len(rest)):
                for c in range(3):
                    qa, qb = _q(a[v][c] - (rest[v][c] if c < 2 else 0.0)), _q(b[v][c] - (rest[v][c] if c < 2 else 0.0))
                    want = (every[fr][v][c] - (rest[v][c] if c < 2 else 0.0)) * 16
                    if abs(qa + (qb - qa) * t - want) > tol:
                        return False
        return True
    keys, i = [0], 0
    while i < end:
        j = i + 1
        while j + 1 <= min(end, i + KEY_GAP) and fits(i, j + 1):
            j += 1
        keys.append(j)
        i = j
    KEYS[0] += len(keys)
    return keys


def make_anim(name, motion, pos0, mesh_vis):
    m = motion()
    end, loop, f = m[:3]
    tex, smoke = _variant_tex(name)
    rest = mesh_rest()
    every = [[body(x, y, f(fr)) for (x, y) in rest] for fr in range(end + 1)]
    frames = pick_keys(every, rest)
    frames_xy = [(fr, [(X, Y) for X, Y, _Z in every[fr]]) for fr in range(end + 1)]
    a = T.Anim(name)
    a.loop_info = [(1 if loop else 0, 0.0, float(end))]
    last = [(0, 0, 0)] * len(rest)
    last_smoke = {}
    lo, hi = [1e9, 1e9], [-1e9, -1e9]
    prev_t = 0.0
    node_keys = []
    for k, fr in enumerate(frames):
        p = f(fr)
        key = T.Key(float(fr))
        if k == 0:
            # the mesh shown; the card folded to a point (not hidden: its child, the soot smoke, still shows)
            key.vis = {mesh_vis: 1}
            for ci, r in enumerate(CARD_REST):
                key.pos[CARD_POS + ci] = (int(round((0.0 - r[0]) * 16)), int(round((WAIST - r[1]) * 16)), 0)
            if tex:
                key.tex = [(0, tex, 0.0, 0.0, 0)]
            if smoke:
                key.vis[SMOKE_VIS] = 1
        for vi, (x, y) in enumerate(rest):
            X, Y, Z = body(x, y, p)
            lo[0], lo[1] = min(lo[0], X), min(lo[1], Y)
            hi[0], hi[1] = max(hi[0], X), max(hi[1], Y)
            q = (int(round((X - x) * 16)), int(round((Y - y) * 16)), int(round(Z * 16)))
            d = (q[0] - last[vi][0], q[1] - last[vi][1], q[2] - last[vi][2])
            if max(abs(d[0]), abs(d[1]), abs(d[2])) > (KEY_DEAD if 0 < k < len(frames) - 1 else 0):
                key.pos[pos0 + vi] = d
                last[vi] = q
        if smoke:
            # the smoke rides the top of his mantle wherever his body takes it, and wafts (a bob, a sway; no scale)
            sx, sy, _sz = body(SMOKE_AT[0], SMOKE_AT[1], p)
            turns = max(1, int(round(end / 40.0))) if loop else 1
            w = 2 * math.pi * turns * fr / max(1, end)
            vals = {SMOKE_NODE + 0: sx - SMOKE_AT[0], SMOKE_NODE + 1: sy - SMOKE_AT[1] + 0.4 * math.sin(w),
                    SMOKE_NODE + 8: 3.0 * math.sin(w + 2.0)}
            dt = fr - prev_t
            for idx, v in vals.items():
                q = int(round(v * 16))
                n = q - last_smoke.get(idx, 0)
                if n:
                    s = (n / 16.0) / dt if dt > 0 else 0.0
                    key.node[idx] = T.NodeKey(n, s, s)
                last_smoke[idx] = q
        prev_t = fr
        node_keys.extend((fr, i) for i in key.node)
        a.keys.append(key)
    a.bbox = (lo[0] - 1, lo[1] - 1, -2.0, hi[0] + 1, max(hi[1] + 1, 27.0 if smoke else 0.0), 2.0)
    GUARD_FAILS.extend("%s: %s" % (name, why) for why in guard(name, frames_xy, rest, node_keys))
    return a


# ---------------------------------------------------------------- packs ----

def read_lufr(data):
    if data[:4] != b"LUFR":
        raise ValueError("not a friends pack")
    n = struct.unpack_from(">I", data, 8)[0]
    out = []
    for i in range(n):
        e = data[12 + 0x28 * i:12 + 0x28 * (i + 1)]
        off, size = struct.unpack_from(">II", e, 32)
        out.append((e[:32], data[off:off + size]))
    return data[:12], out


def write_lufr(head, entries):
    n = len(entries)
    off = 12 + 0x28 * n
    table, body = bytearray(), bytearray()
    for name, blob in entries:
        table += name + struct.pack(">II", off + len(body), len(blob))
        body += blob
    return bytes(head[:8]) + struct.pack(">I", n) + bytes(table) + bytes(body)


def build_lupk(base_data, old_lupk):
    import luigi_pack as LP
    base = T.PoseFile.parse(base_data)
    pk = LP.read_pack(old_lupk)
    tables, group, mesh_vis, pos0 = mesh_records(base, pk["tables"])
    # the card's brother is the mesh: both under locator2 (the card's own child, the soot smoke, stays its child)
    patches = list(pk["patches"]) + [LP.field("groups", CARD_GROUP, 0x40, group)]
    made = {}
    for name in all_names():
        made[name] = make_anim(name, MOTIONS[base_name(name)], pos0, mesh_vis).build(False)
    anims = []
    for name, blob in pk["anims"]:
        if name not in made and name != base_name(name) and base_name(name) in MOTIONS:
            continue  # (a BURN_/SOOT_ copy of ours no longer made: VARIANTS)
        anims.append((name, made.pop(name, blob)))
    anims.extend(made.items())
    # the pack (luigi_pack's layout)
    head = bytearray(LP.HEADER)
    head[0:4] = LP.MAGIC
    struct.pack_into(">III", head, 4, pk["version"], len(base_data), zlib.crc32(base_data) & 0xFFFFFFFF)
    body = bytearray()

    def put(blob):
        body.extend(bytes(-len(body) % 4))
        off = LP.HEADER + len(body)
        body.extend(blob)
        return off
    for i, (tname, _s, _c) in enumerate(T.TABLES):
        r = tables[tname]
        struct.pack_into(">II", head, 0x10 + 8 * i, put(b"".join(r)) if r else 0, len(r))
    struct.pack_into(">II", head, 0xD0, len(patches), put(b"".join(struct.pack(">IIi", *p) for p in patches)))
    struct.pack_into(">II", head, 0xD8, len(pk["textures"]), put(b"".join(struct.pack(">I", x) for x in pk["textures"])))
    toff = put(bytes(0x48 * len(anims)))
    at = {}  # (two animations the same bytes, W_1 and W_2: one copy, both entries pointing at it; the port's merge
    #          keeps them one, as the disc's own models share animations)
    for j, (name, blob) in enumerate(anims):
        e = bytearray(0x48)
        e[0:60] = T._pad_name(name, 60)
        if blob not in at:
            at[blob] = put(blob)
        struct.pack_into(">II", e, 60, at[blob], len(blob))
        body[toff - LP.HEADER + 0x48 * j:toff - LP.HEADER + 0x48 * (j + 1)] = e
    struct.pack_into(">II", head, 0xE0, len(anims), toff)
    return bytes(head) + bytes(body)


def strip_ours(old_lupk, base_data):
    """the pack as it was before this tool (our mesh's records and patch taken off), so a rerun starts from the same
    place; the animations stay (ours are remade by name)"""
    import luigi_pack as LP
    pk = LP.read_pack(old_lupk)
    names = [T._cstr(g[:64]) for g in pk["tables"]["groups"]]
    if "pBlooeyMesh" not in names:
        return old_lupk
    base = T.PoseFile.parse(base_data)
    nb = {k: len(base.tables[k]) for k in base.tables}
    # ours are last in every table: as many as mesh_records adds
    probe, _g, _v, _p = mesh_records(base, {k: [] for k in pk["tables"]})
    keep = {k: pk["tables"][k][:len(pk["tables"][k]) - len(probe[k])] for k in pk["tables"]}
    del nb
    pk_patches = [p for p in pk["patches"] if not (p[0] == CARD_GROUP and p[1] == 0x40)]
    # rebuilt with the old animations (ours remade later by name)
    head = bytearray(old_lupk[:LP.HEADER])
    body = bytearray()

    def put(blob):
        body.extend(bytes(-len(body) % 4))
        off = LP.HEADER + len(body)
        body.extend(blob)
        return off
    for i, (tname, _s, _c) in enumerate(T.TABLES):
        r = keep[tname]
        struct.pack_into(">II", head, 0x10 + 8 * i, put(b"".join(r)) if r else 0, len(r))
    struct.pack_into(">II", head, 0xD0, len(pk_patches), put(b"".join(struct.pack(">IIi", *p) for p in pk_patches)))
    struct.pack_into(">II", head, 0xD8, len(pk["textures"]), put(b"".join(struct.pack(">I", x) for x in pk["textures"])))
    toff = put(bytes(0x48 * len(pk["anims"])))
    for j, (name, blob) in enumerate(pk["anims"]):
        e = bytearray(0x48)
        e[0:60] = T._pad_name(name, 60)
        struct.pack_into(">II", e, 60, put(blob), len(blob))
        body[toff - LP.HEADER + 0x48 * j:toff - LP.HEADER + 0x48 * (j + 1)] = e
    struct.pack_into(">II", head, 0xE0, len(pk["anims"]), toff)
    return bytes(head) + bytes(body)


class _Ch:
    model_name = MODEL


def merged(base_data, base_tpl, lupk):
    import luigi_pack as LP
    return LP.merge(base_data, base_tpl, base_tpl, lupk, _Ch)


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--disc", required=True, help="the disc image, or a folder of its files")
    ap.add_argument("--pack", default=PACK)
    ap.add_argument("--out", help="the pack written (default: --pack, in place)")
    ap.add_argument("--sheet", help="a contact sheet of the merged model to this PNG")
    ap.add_argument("--anims", help="(--sheet) these animations (default: ours)")
    ap.add_argument("--frames", type=int, default=6)
    ap.add_argument("--scale", type=float, default=4.0)
    ap.add_argument("--check", action="store_true", help="the pack is what this tool makes (1 if not)")
    ap.add_argument("--variants", help="BURN_/SOOT_ copies of these motions too (A,B or all; default: VARIANTS)")
    a = ap.parse_args(argv)
    global VARIANTS
    if a.variants:
        VARIANTS = tuple(MOTIONS) if a.variants == "all" else tuple(a.variants.split(","))
    import character_tool as C
    src = C.open_source(a.disc)
    base_data = src.read("a/" + MODEL)
    head, entries = read_lufr(open(a.pack, "rb").read())
    idx = [i for i, (n, _b) in enumerate(entries) if T._cstr(n) == MODEL][0]
    old = entries[idx][1]
    lupk = build_lupk(base_data, strip_ours(old, base_data))
    if GUARD_FAILS:
        print("blooey: %d frames break the rule (no whole-model transform as animation):" % len(GUARD_FAILS))
        for why in GUARD_FAILS[:60]:
            print("  " + why)
        return 2
    if a.check:
        same = lupk == old
        print("blooey: the pack is %s" % ("up to date" if same else "out of date: run friend_motions/blooey.py"))
        return 0 if same else 1
    entries[idx] = (entries[idx][0], lupk)
    out = a.out or a.pack
    data = write_lufr(head, entries)
    with open(out, "wb") as fo:
        fo.write(data)
    print("blooey: %d animations made (%d motions, %d BURN_/SOOT_ copies), %d keys; his entry %d -> %d bytes; %s" % (
        len(list(all_names())), len(MOTIONS), len(list(all_names())) - len(MOTIONS), KEYS[0], len(old), len(lupk), out))
    if a.sheet:
        import char_sheet
        model, tex = merged(base_data, src.read("a/" + MODEL + "-"), lupk)
        pose = T.PoseFile.parse(model)
        names_all = set(all_names())
        ok, why = T.check_model(model, lambda n: n in names_all)
        print("merged model check: %s" % ("ok" if ok else why))
        images = [(w, h, rows) for w, h, rows, _s, _t in T.tpl_images(tex)]
        names = a.anims.split(",") if a.anims else list(MOTIONS)
        char_sheet.sheet(pose, images, names, a.sheet, a.frames, a.scale, 1, None, None, 6.0)
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
