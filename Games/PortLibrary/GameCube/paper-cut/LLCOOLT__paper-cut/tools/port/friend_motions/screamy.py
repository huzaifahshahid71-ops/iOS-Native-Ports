#!/usr/bin/env python3
"""Screamy's animations (Luigi's friend in Vivian's slot, the disc's c_lp_moa): the clips his moves play, authored
as keys on his own parts and written into his pack in port/assets/luigi/friend_anims.bin (luigi_model_pc.c merges
the pack into the disc's model at startup). Our numbers only: every clip starts from a still of his own stand
(the disc's S_1, frame 0) and moves his parts with our tracks (tools/port/anim_recipe.py make). Nothing of the disc
is written into the pack but what the clips' keys are made of.

His rig (c_lp_moa; the minion Smorg c_moa_a has the same tree):
  locator4    everything (its pivot at his base): never keyed (a hop lifts the body, the feet dangling after)
  locator3    the body, about its base (0, 1.6): pPlane5 the body card with its wisp; group1 the eyes,
              pPlane1 the front eye (x -2.7), pPlane3 the back one (x 1.6), each about its own centre;
              pPlane2 the mouth, about its centre (-0.8, 3.7)
  locator2    the front foot (pPlane7), swinging about (-1.0, 3.1)
  locator1    the back foot (pPlane4), swinging about (1.0, 3.1)
He faces -x: rz > 0 leans the body forward (the top toward -x) and swings a foot back.

Only his parts move, and the body card bends by its top corners (vertex keys: the crown and wisp swinging, the body
stretching tall); the unit itself is never scaled, shaken or turned for a pose (the moves' scripts only move him
across the stage and face him), and no part is scaled: eyes and mouth change shape by their own corners. The
script fails if any clip in his set keys the whole model or a scale (guard(); the one exempt rest proportion is
documented there). The clips this writes, and what plays them (luigi_screamy_pc.c):
  A_1A  Swarm wind-up: he draws back, eyes narrowing, mouth set              (one-shot, 12)
  A_1D  Swarm ready: leaning in, feet paddling, between darts and gliding    (loop, 24)   NEW
  A_1B  Swarm dart: he gapes as he lunges and chomps shut on contact       (one-shot, 10)
  A_1C  Swarm recover: rights himself as he floats back, into the ready lean (one-shot, 16)
  A_2A  Scream draw-in: leans back, eyes squeezed, mouth pursed, feet braced (one-shot, 20)
  A_2D  Scream hold: the held breath while the gauge fills                   (loop, 36)   NEW
  A_2B  Scream: thrown forward, eyes huge, the mouth open and fluttering    (loop, 12)
  A_2C  Scream recoil: blown back by it, feet up, blink, and settle          (one-shot, 28)
  A_3   Shade hold: hovering over Luigi, looking down at him, feet tucked   (loop, 40)
  A_3B  Shade settle: feet spread round him, eyes closing, as the smoke goes (one-shot, 14) NEW
  O_3   Appeal: crouch, startled straight up with an "eep", eyes huge, a blink (one-shot, 56) NEW
        (O_1, the battle's appeal pose, plays it too; O_2 is it over 40 frames)
  F_3   Look: eyes searching left, right and up, a blink, weight shifting   (loop, 80)
  F_4   Shade dive (field): crouch, a hop with an "eep", nose-first down     (one-shot, 20)
        (Vivian's exit plays it backwards: he rises nose-first and lands)
  F_5   Shade hidden: the dive's end, eyes peeping open and shut              (loop, 40)
  F_6   Shade unwrap: F_4 the other way round, with a little hop at the end  (one-shot, 24)
  and the rest of his set, authored the same way (they were squashes, swells, whole-model spins and shakes):
  S_1 stand (120 loop), W_1 R_1 walk and run, W_2 R_2 in a pinch, T_1 talk, J_1A J_1B jump and fall, D_1 hurt,
  D_2 pinch, D_3 flattened, D_4 trip on a failed run, D_5 stopped/frozen, N_1 asleep, X_1 dizzy, Q_1 stiff,
  C_1 waiting for a command, G_1 defend, G_2 Superguard shove, I_1 item, O_1 O_2 appeal, Y_1 victory,
  F_1 F_2 Float hover and carry, E_1 Shade fails.
Every other animation in his pack is kept byte for byte.

  friend_motions/screamy.py --disc DIR|ISO [--pack FILE] [--out FILE] [--sheet PNG]
    DIR: a folder holding a/c_lp_moa (and a/c_lp_moa- for --sheet), or the disc image itself.
    --pack: the pack read (default port/assets/luigi/friend_anims.bin); --out: written (default: --pack).
    --sheet: a contact sheet of the clips (tools/port/char_sheet.py) from the pack written.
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

import ttyd_anim as T  # noqa: E402
import anim_recipe  # noqa: E402

MODEL = "c_lp_moa"
PACK = os.path.join(REPO, "port", "assets", "luigi", "friend_anims.bin")

ROOT, BODY, EYES, EYE_F, EYE_B, MOUTH, FOOT_F, FOOT_B = (
    "locator4", "locator3", "group1", "pPlane1", "pPlane3", "pPlane2", "locator2", "locator1")


# ---------------------------------------------------------------- helpers ----

def put(add, group, chan, pts):
    add.setdefault(group, {})[chan] = [list(p) for p in pts]
    return add


def still(end, add, loop=False):
    """his stand's first frame, held `end` frames, with our tracks"""
    return {"from": "S_1", "range": [0, 0], "end": end, "loop": loop, "add": add}


def eyes(add, pts_sx, pts_sy, both=True):
    """the eye cards scaled about their own centres (both, or the front one only)"""
    for g in ((EYE_F, EYE_B) if both else (EYE_F,)):
        put(add, g, "sx", pts_sx)
        put(add, g, "sy", pts_sy)
    return add


def feet(add, chan, pts_front, pts_back):
    put(add, FOOT_F, chan, pts_front)
    put(add, FOOT_B, chan, pts_back)
    return add


def wave(t0, t1, n, lo, hi, phase=0.0):
    """keys of a smooth back-and-forth between lo and hi, n swings over [t0, t1], starting at lo (phase 0) or hi
    (phase 1); the end equals the start, so a loop joins"""
    pts = []
    for i in range(n * 2 + 1):
        t = t0 + (t1 - t0) * i / (n * 2)
        pts.append((round(t, 3), hi if (i + int(phase)) % 2 else lo))
    return pts


def reverse(spec, end, hop=None):
    """the clip `spec` played the other way round over `end` frames; hop: (frame, height) of a hop added at the end"""
    out = {}
    for g, chans in spec["add"].items():
        for c, pts in chans.items():
            span = spec["end"]
            r = sorted(((end - p[0] * end / span, p[1]) + tuple(p[2:]) for p in pts), key=lambda p: p[0])
            out.setdefault(g, {})[c] = [list(p) for p in r]
    if hop is not None:
        t, h = hop
        put(out, ROOT, "ty", [(0, 0.0), (t - 6, 0.0), (t - 3, h), (t, 0.0), (end, 0.0)])
    r = still(end, out)
    if "bend" in spec:
        span = spec["end"]
        r["bend"] = {k: [list(p) for p in sorted(((end - p[0] * end / span, p[1]) for p in pts), key=lambda p: p[0])]
                     for k, pts in spec["bend"].items()}
    return r


# ------------------------------------------------------------------ bends ----
# The body card (pPlane5, a 12 x 13 quad from y 0.77 to 13.77) bends by its top corners (vertex keys, as the game's
# own partners bend by vertex morphs): "shear" moves them along x (the wisp and crown swinging; - is forward),
# "lift" along y (stretching up, or sinking down). The face cards on the body follow the bend at their height.
BODY_CARD = (28, 29, 30, 31)  # (bottom front, bottom back, top front, top back: their pos indices)
TOP = (30, 31)
FACE_AT = ((EYES, 0.37), (MOUTH, 0.225))  # (how far up the card each sits, 0 the base, 1 the top)


def retime(spec, end):
    """the clip `spec` played over `end` frames"""
    k = end / float(spec["end"])
    out = {g: {c: [[p[0] * k] + list(p[1:]) for p in pts] for c, pts in ch.items()} for g, ch in spec["add"].items()}
    r = still(end, out, spec.get("loop", False))
    if "bend" in spec:
        r["bend"] = {c: [[p[0] * k] + list(p[1:]) for p in pts] for c, pts in spec["bend"].items()}
    return r


def bend(spec, shear=None, lift=None):
    spec["bend"] = {"shear": shear or [(0, 0.0), (spec["end"], 0.0)], "lift": lift or [(0, 0.0), (spec["end"], 0.0)]}
    return spec


# ------------------------------------------------------- card shapes ----
# No part is ever scaled (a scale key on any group fails the guard below). The eye and mouth cards change shape by
# their own corners instead (vertex keys, as the game's own partners morph): a lid closing is the card's top and
# bottom corners drawing together, a popped eye its corners spreading. Clips write these as "sx"/"sy" on EYE_F,
# EYE_B and MOUTH for readability; they are taken out of the node tracks and become each card's corner offsets
# about its centre.
CARDS = {MOUTH: range(16, 20), EYE_F: range(20, 24), EYE_B: range(24, 28)}


def _split(spec):
    """spec with (1) the card shapes taken out of its node tracks (spec["cards"]) and (2) a hop of the whole model
    (ROOT ty) put on the body instead, the feet following it two frames late and a little less far (they dangle);
    nothing keys the whole model"""
    add = {g: dict(c) for g, c in spec["add"].items()}
    cards = {}
    for g in CARDS:
        for c in ("sx", "sy"):
            if c in add.get(g, {}):
                cards.setdefault(g, {})[c] = add[g].pop(c)
    root = add.pop(ROOT, {})
    if set(root) - {"ty"}:
        raise ValueError("the whole model moves only by hops here: %s" % ", ".join(root))
    if "ty" in root:
        hop = root["ty"]
        put(add, BODY, "ty", _sum_tracks(add[BODY]["ty"], hop) if "ty" in add.get(BODY, {}) else hop)
        late = [[p[0] + 2.0, p[1] * 0.85] for p in hop if p[0] + 2.0 <= spec["end"]]
        late = [[0.0, hop[0][1] * 0.85]] + late
        if late[-1][0] < spec["end"]:
            late.append([spec["end"], anim_recipe._track(hop)(spec["end"])[0] * 0.85])
        for foot in (FOOT_F, FOOT_B):
            put(add, foot, "ty", _sum_tracks(add[foot]["ty"], late) if "ty" in add.get(foot, {}) else late)
    out = dict(spec)
    out["add"] = add
    out["cards"] = cards
    return out


def _with_bend(spec):
    """spec with the face cards' follow tracks added (sampled every 2 frames, joined linearly), and keys every 2
    frames wherever corners move (they're joined linearly between keys)"""
    end = spec["end"]
    sh = anim_recipe._track(spec["bend"]["shear"]) if "bend" in spec else (lambda t, side=1: (0.0, 0.0))
    li = anim_recipe._track(spec["bend"]["lift"]) if "bend" in spec else (lambda t, side=1: (0.0, 0.0))
    extra = set()
    for g, ch in spec.get("cards", {}).items():
        for pts in ch.values():
            extra |= {float(p[0]) for p in pts}
    if "bend" in spec:
        for pts in spec["bend"].values():
            extra |= {float(p[0]) for p in pts}
    if "bend" not in spec and not spec.get("cards"):
        return spec
    times = sorted({float(t) for t in range(0, int(end) + 1, 2)} | {float(end)} | extra)
    times = [t for t in times if 0 <= t <= end]
    add = {g: dict(c) for g, c in spec["add"].items()}
    for g, frac in FACE_AT:
        for chan, src in (("tx", sh), ("ty", li)):
            old = add.get(g, {}).get(chan)
            of = anim_recipe._track(old) if old else (lambda t, side=1: (0.0, 0.0))
            put(add, g, chan, [(t, round(of(t)[0] + frac * src(t)[0], 4), "linear") for t in times])
    out = dict(spec)
    out["add"] = add
    return out


def _put_verts(pose, anim, spec):
    """the body card's top corners (the bend) and the face cards' corners (their shapes) keyed at every key of
    `anim` (pos deltas, in sixteenths, linear between keys)"""
    rest = [struct.unpack(">3f", r) for r in pose.tables["pos"]]
    flat = lambda t, side=1: (0.0, 0.0)  # noqa: E731
    one = lambda t, side=1: (1.0, 0.0)  # noqa: E731
    sh = anim_recipe._track(spec["bend"]["shear"]) if "bend" in spec else flat
    li = anim_recipe._track(spec["bend"]["lift"]) if "bend" in spec else flat
    shapes = []
    for g, vs in CARDS.items():
        ch = spec.get("cards", {}).get(g)
        if not ch:
            continue
        fx = anim_recipe._track(ch["sx"]) if "sx" in ch else one
        fy = anim_recipe._track(ch["sy"]) if "sy" in ch else one
        cx = sum(rest[v][0] for v in vs) / 4.0
        cy = sum(rest[v][1] for v in vs) / 4.0
        shapes.append((vs, fx, fy, cx, cy))
    if "bend" not in spec and not shapes:
        return anim
    prev = {}
    for k in anim.keys:
        t = k.time
        want = {}
        if "bend" in spec:
            for v in TOP:
                want[v] = (int(round(sh(t)[0] * 16)), int(round(li(t)[0] * 16)), 0)
        for vs, fx, fy, cx, cy in shapes:
            sx, sy = fx(t)[0], fy(t)[0]
            for v in vs:
                want[v] = (int(round((sx - 1.0) * (rest[v][0] - cx) * 16)),
                           int(round((sy - 1.0) * (rest[v][1] - cy) * 16)), 0)
        for v, q in want.items():
            p = prev.get(v, (0, 0, 0))
            d = tuple(q[c] - p[c] for c in range(3))
            if any(d):
                k.pos[v] = d
            elif v in k.pos:
                del k.pos[v]
            prev[v] = q
    import char_motions
    anim.bbox = char_motions.anim_bbox(pose, anim)
    return T.Anim.parse(anim.name, anim.build())


def _make(pose, name, spec):
    return _put_verts(pose, anim_recipe.make(pose, name, _with_bend(spec)), spec)


# ------------------------------------------------------------------ guard ----
# Nothing in his set may move or scale the whole model, nor scale any part (a squash, stretch, swell or pulse as
# animation): the guard reads every animation of the merged model and fails the script on any such key. One exempt
# fixed rest proportion: the disc's own stand (S_1) starts with the body card and both eyes a sixteenth wider than
# the model (sx +1/16 on locator3, pPlane1, pPlane3); every clip starts from that frame and holds it unchanged, so it
# may sit on a clip's first key, at exactly that value, and never change after. The corner offsets (bends, card
# shapes) are vertex keys, not scale.
WHOLE = ("locator4", "locator5")  # (everything above the body and feet)
SCALE_FIELDS = (3, 4, 5)  # (sx sy sz of a node)
REST = {("locator3", 3): 1, ("pPlane1", 3): 1, ("pPlane3", 3): 1}  # (the exempt rest proportion, in sixteenths)


def guard(model_data):
    p = T.PoseFile.parse(model_data)
    bad = []
    for g in p.groups():
        name = g.name.lstrip("|")
        whole = name in WHOLE
        for f in range(24):
            if not whole and f not in SCALE_FIELDS:
                continue
            for x in p.anims:
                for i, k in enumerate(x.keys):
                    n = k.node[g.node + f].n if (g.node + f) in k.node else 0
                    if n and not (i == 0 and n == REST.get((name, f))):
                        bad.append("%s %s.%d" % (x.name, name, f))
                        break
    return sorted(set(bad)), len(p.anims)


# ------------------------------------------------------------ feet stay on ----
# His feet are their own cards beside the body; swung far, or left behind when the body moves, one would float off
# as a separate oval. So each foot goes along with the body's sideways shift, and its swing is cut down (the whole
# clip's, so the motion keeps its shape) until at every frame it sits on the body's outline: its centre inside the
# drawn body (an ellipse in the body card's own space, the bend taken off) grown by a margin. The disc's own walk
# reaches 1.14 on this measure; the clips are held to FEET_LIMIT.
BODY_BLOB = (0.0, 4.9, 5.6, 4.8)  # (centre x, y, radii x, y: the drawn body in the card's space, with the margin)
FEET_LIMIT = 1.12
FEET = ((FOOT_F, "pPlane7", range(8, 12)), (FOOT_B, "pPlane4", range(12, 16)))


def _inv_affine(m):
    a = [r[:3] for r in m[:3]]
    det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
           a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    inv = [[(a[(j + 1) % 3][(i + 1) % 3] * a[(j + 2) % 3][(i + 2) % 3] -
             a[(j + 1) % 3][(i + 2) % 3] * a[(j + 2) % 3][(i + 1) % 3]) / det for j in range(3)] for i in range(3)]
    t = [m[r][3] for r in range(3)]
    return [inv[r] + [-sum(inv[r][c] * t[c] for c in range(3))] for r in range(3)]


def feet_reach(pose, anim):
    """{foot group: the most a foot strays from the body over the clip (1: on the outline)}"""
    ev = T.Evaluator(pose)
    groups = pose.groups()
    gi = {g.name.lstrip("|"): i for i, g in enumerate(groups)}
    rest = [struct.unpack(">3f", r) for r in pose.tables["pos"]]
    cx, cy, rx, ry = BODY_BLOB
    out = {f: 0.0 for f, _c, _v in FEET}
    f = anim.start
    while f <= anim.end + 1e-9:
        node, vis, pos, _tex = ev.at_frame(anim, f)
        mats = ev.world_matrices(node, vis)
        bi = _inv_affine(mats[gi["pPlane5"]])
        sh, li = pos[TOP[0]][0] - rest[TOP[0]][0], pos[TOP[0]][1] - rest[TOP[0]][1]
        for foot, card, vs in FEET:
            m = mats[gi[card]]
            c = [sum(m[r][0] * pos[v][0] + m[r][1] * pos[v][1] + m[r][2] * pos[v][2] + m[r][3] for v in vs) / 4.0
                 for r in range(3)]
            u = sum(bi[0][k] * c[k] for k in range(3)) + bi[0][3]
            w = sum(bi[1][k] * c[k] for k in range(3)) + bi[1][3]
            fr = max(0.0, (w - 0.77) / 13.0)
            u, w = u - sh * fr, w - li * fr
            out[foot] = max(out[foot], ((u - cx) / rx) ** 2 + ((w - cy) / ry) ** 2)
        f += 1.0
    return out


def _scaled(pts, k):
    return [[p[0], p[1] * k] + list(p[2:]) for p in pts]


def _sum_tracks(a_pts, b_pts):
    fa, fb = anim_recipe._track(a_pts), anim_recipe._track(b_pts)
    times = sorted(set(fa.times) | set(fb.times))
    return [(t, round(fa(t)[0] + fb(t)[0], 4)) for t in times]


def make_clip(pose, name, spec):
    """the clip, its feet kept on the body (FEET_LIMIT)"""
    spec = _split(spec)
    add = {g: dict(c) for g, c in spec["add"].items()}
    own = {foot: {c: add.get(foot, {}).get(c) for c in ("rz", "tx")} for foot, _c, _v in FEET}
    follow = add.get(BODY, {}).get("tx")
    scale = {foot: 1.0 for foot, _c, _v in FEET}
    tuck = {foot: 0.0 for foot, _c, _v in FEET}  # (drawn in under the body: toward its middle, + for the front foot)
    toward = {FOOT_F: 1.0, FOOT_B: -1.0}

    def build():
        for foot, _c, _v in FEET:
            ch = add.setdefault(foot, {})
            if own[foot]["rz"]:
                ch["rz"] = _scaled(own[foot]["rz"], scale[foot])
            tx = _scaled(own[foot]["tx"], scale[foot]) if own[foot]["tx"] else None
            if follow:
                tx = _sum_tracks(tx, follow) if tx else follow
            if tuck[foot]:
                t_in = [(0, toward[foot] * tuck[foot]), (spec["end"], toward[foot] * tuck[foot])]
                tx = _sum_tracks(tx, t_in) if tx else t_in
            if tx:
                ch["tx"] = tx
        spec["add"] = add
        return _make(pose, name, spec)
    anim = build()
    for _round in range(24):
        reach = feet_reach(pose, anim)
        over = [f for f in reach if reach[f] > FEET_LIMIT]
        if not over:
            break
        for f in over:
            # (the swing cut to half first, then the foot drawn in under him)
            if scale[f] > 0.5:
                scale[f] = max(0.5, scale[f] - 0.08)
            else:
                tuck[f] += 0.25
        anim = build()
    reach = feet_reach(pose, anim)
    if max(reach.values()) > FEET_LIMIT + 0.02:
        raise ValueError("%s: a foot leaves the body (%s)" % (name, reach))
    make_clip.report[name] = (scale, tuck, reach)
    return anim


make_clip.report = {}


# ------------------------------------------------------------------ clips ----
# Sized to read at battle zoom (he's about 60 px tall there): every clip moves the body itself (lean, bend, a hop
# or dip with a held peak), anticipation before the action, overshoot and settle after it.

def clips():
    a = {}

    # ---- Swarm ----
    # wind-up: he rears back over his feet, the crown curling forward over him (a coiled C), sinking a little, eyes
    # to slits, mouth pressed; held coiled at the end
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (7, -22.0), (9, -20.0), (12, -20.0)])
    put(add, BODY, "tx", [(0, 0.0), (7, 1.2), (12, 1.1)])
    put(add, ROOT, "ty", [(0, 0.0), (6, -0.8), (12, -0.7)])
    feet(add, "rz", [(0, 0.0), (7, -30.0), (12, -26.0)], [(0, 0.0), (7, 18.0), (12, 16.0)])
    feet(add, "tx", [(0, 0.0), (7, -0.6), (12, -0.6)], [(0, 0.0), (7, 0.5), (12, 0.5)])
    eyes(add, [(0, 1.0), (12, 1.1)], [(0, 1.0), (6, 0.4), (12, 0.45)])
    put(add, MOUTH, "sx", [(0, 1.0), (7, 0.6), (12, 0.65)])
    put(add, MOUTH, "sy", [(0, 1.0), (7, 0.5), (12, 0.55)])
    a["A_1A"] = bend(still(12, add), shear=[(0, 0.0), (7, -2.6), (9, -2.2), (12, -2.3)],
                     lift=[(0, 0.0), (7, -1.0), (12, -0.9)])

    # ready: hovering leaned in at the foe, bobbing up and down, the crown swaying behind the bob, the feet paddling
    # in turn
    add = {}
    put(add, BODY, "rz", [(0, 10.0), (6, 16.0), (12, 10.0), (18, 16.0), (24, 10.0)])
    put(add, ROOT, "ty", [(0, 0.0), (6, 1.1), (12, 0.0), (18, 1.1), (24, 0.0)])
    feet(add, "rz", wave(0, 24, 1, 40.0, -10.0), wave(0, 24, 1, -6.0, 44.0))
    feet(add, "ty", [(0, 0.4), (24, 0.4)], [(0, 0.4), (24, 0.4)])
    eyes(add, [(0, 1.08), (24, 1.08)], [(0, 0.55), (24, 0.55)])
    put(add, MOUTH, "sx", [(0, 0.8), (24, 0.8)])
    a["A_1D"] = bend(still(24, add, loop=True), shear=[(0, 1.6), (6, -0.4), (12, 1.6), (18, -0.4), (24, 1.6)],
                     lift=[(0, 0.0), (6, -0.6), (12, 0.0), (18, -0.6), (24, 0.0)])

    # dart: a 1-frame pull back, then he throws himself at the foe, stretched long and leaning hard, the crown and
    # feet trailing; on contact (4: the unit's lunge arrives) the mouth chomps shut, eyes squeezed, the crown still
    # trailing; held there (4-8), the crown whipping on through at the end
    add = {}
    put(add, BODY, "rz", [(0, 10.0), (1, 4.0), (3, 30.0), (4, 36.0), (8, 34.0), (10, 30.0)])
    put(add, BODY, "tx", [(0, 0.0), (1, 0.4), (4, -1.6), (10, -1.4)])
    put(add, ROOT, "ty", [(0, 0.0), (1, -0.3), (4, 0.6), (10, 0.5)])
    feet(add, "rz", [(0, 30.0), (1, 10.0), (4, 70.0), (8, 64.0), (10, 60.0)],
         [(0, 20.0), (1, 6.0), (4, 76.0), (8, 70.0), (10, 66.0)])
    feet(add, "ty", [(0, 0.4), (4, 1.2), (10, 1.1)], [(0, 0.4), (4, 1.3), (10, 1.2)])
    put(add, MOUTH, "sx", [(0, 0.8), (2, 1.3, "linear"), (3, 1.35, "step"), (4, 1.15), (10, 1.1)])
    put(add, MOUTH, "sy", [(0, 1.0), (2, 1.45, "linear"), (3, 1.5, "step"), (4, 0.3), (10, 0.35)])
    eyes(add, [(0, 1.08), (2, 1.3), (4, 1.2), (10, 1.15)],
         [(0, 0.55), (2, 1.2), (3, 1.2, "step"), (4, 0.25), (10, 0.3)])
    a["A_1B"] = bend(still(10, add), shear=[(0, 1.0), (1, -0.6), (3, 2.6), (4, 3.2), (8, 3.0), (10, 1.2)],
                     lift=[(0, 0.0), (1, -0.6), (3, 1.6), (4, 1.0), (8, 1.0), (10, 0.6)])

    # recover: floating back he swings up and over past upright (leaning back, the crown whipping forward), hangs
    # there a beat, and drops into the ready lean with a small overshoot
    add = {}
    put(add, BODY, "rz", [(0, 30.0), (5, -16.0), (8, -14.0), (12, 18.0), (16, 10.0)])
    put(add, BODY, "tx", [(0, -1.4), (6, 0.8), (16, 0.0)])
    put(add, ROOT, "ty", [(0, 0.5), (6, 1.4), (9, 1.3), (16, 0.0)])
    feet(add, "rz", [(0, 60.0), (5, -36.0), (9, -30.0), (13, 46.0), (16, 40.0)],
         [(0, 66.0), (5, -24.0), (9, -20.0), (13, -10.0), (16, -6.0)])
    feet(add, "ty", [(0, 1.1), (16, 0.4)], [(0, 1.2), (16, 0.4)])
    put(add, MOUTH, "sx", [(0, 1.1), (6, 1.0), (16, 0.8)])
    put(add, MOUTH, "sy", [(0, 0.35), (6, 1.1), (16, 1.0)])
    eyes(add, [(0, 1.15), (6, 1.0), (16, 1.08)], [(0, 0.3), (5, 1.05), (10, 0.8), (16, 0.55)])
    a["A_1C"] = bend(still(16, add), shear=[(0, 1.2), (5, -2.4), (8, -2.0), (12, 2.0), (16, 1.6)],
                     lift=[(0, 0.6), (6, 0.8), (16, 0.0)])

    # ---- Scream ----
    # draw-in: a dip, then he rears far back and stretches tall drawing the breath, the crown swept back, eyes
    # squeezed, mouth pursed, feet braced wide; held at the top
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (5, 6.0), (15, -18.0), (20, -16.0)])
    put(add, BODY, "tx", [(0, 0.0), (15, 0.9), (20, 0.8)])
    put(add, ROOT, "ty", [(0, 0.0), (5, -0.7), (15, 0.9), (20, 0.8)])
    feet(add, "tx", [(0, 0.0), (14, -0.4), (20, -0.4)], [(0, 0.0), (14, 0.5), (20, 0.5)])
    feet(add, "rz", [(0, 0.0), (14, -18.0), (20, -16.0)], [(0, 0.0), (14, 16.0), (20, 14.0)])
    eyes(add, [(0, 1.0), (8, 1.15), (20, 1.15)], [(0, 1.0), (8, 0.2), (20, 0.18)])
    put(add, MOUTH, "sx", [(0, 1.0), (10, 0.45), (20, 0.4)])
    put(add, MOUTH, "sy", [(0, 1.0), (10, 0.45), (20, 0.4)])
    a["A_2A"] = bend(still(20, add), shear=[(0, 0.0), (5, -0.8), (15, 1.6), (20, 1.5)],
                     lift=[(0, 0.0), (5, -0.8), (15, 1.8), (20, 1.7)])

    # hold: the held breath swelling him taller and taller back over his heels, then a gulp (a quick dip) and up
    # again; the crown trembling back, feet pressing
    add = {}
    put(add, BODY, "rz", [(0, -16.0), (22, -23.0), (26, -12.0), (36, -16.0)])
    put(add, BODY, "tx", [(0, 0.8), (22, 1.1), (36, 0.8)])
    put(add, ROOT, "ty", [(0, 0.8), (22, 1.2), (26, 0.3), (36, 0.8)])
    feet(add, "tx", [(0, -0.4), (36, -0.4)], [(0, 0.5), (36, 0.5)])
    feet(add, "rz", [(0, -16.0), (22, -26.0), (26, -8.0), (36, -16.0)], [(0, 14.0), (22, 22.0), (36, 14.0)])
    eyes(add, [(0, 1.15), (22, 1.2), (36, 1.15)], [(0, 0.18), (22, 0.12), (36, 0.18)])
    put(add, MOUTH, "sx", [(0, 0.4), (22, 0.35), (25, 0.6), (28, 0.4), (36, 0.4)])
    put(add, MOUTH, "sy", [(0, 0.4), (22, 0.35), (25, 0.25), (28, 0.4), (36, 0.4)])
    a["A_2D"] = bend(still(36, add, loop=True), shear=[(0, 1.5), (22, 2.3), (26, 0.6), (36, 1.5)],
                     lift=[(0, 1.7), (22, 2.3), (26, 0.8), (36, 1.7)])

    # scream: hurled forward over braced feet, the crown thrown out ahead, eyes popped, the mouth open; the crown
    # and body pulsing with the scream
    add = {}
    put(add, BODY, "rz", wave(0, 12, 2, 22.0, 28.0))
    put(add, BODY, "tx", [(0, -1.2), (12, -1.2)])
    put(add, ROOT, "ty", [(0, 0.4), (12, 0.4)])
    feet(add, "rz", [(0, 34.0), (12, 34.0)], [(0, 40.0), (12, 40.0)])
    feet(add, "tx", [(0, 0.3), (12, 0.3)], [(0, 0.4), (12, 0.4)])
    eyes(add, [(0, 1.28), (6, 1.32), (12, 1.28)], [(0, 1.32), (6, 1.36), (12, 1.32)])
    put(add, MOUTH, "sx", wave(0, 12, 3, 1.3, 1.4))
    put(add, MOUTH, "sy", wave(0, 12, 3, 1.6, 1.4))
    put(add, MOUTH, "tx", [(0, -0.3), (12, -0.3)])
    a["A_2B"] = bend(still(12, add, loop=True), shear=wave(0, 12, 2, -2.6, -1.4),
                     lift=wave(0, 12, 2, 1.2, 0.6))

    # recoil: the scream throws him back off his feet (a hop, feet kicking up, held at the top), a blink as the
    # mouth snaps to a small "o"; he tips forward past upright on landing and settles
    add = {}
    put(add, BODY, "rz", [(0, 24.0), (5, -34.0), (11, -30.0), (18, 14.0), (23, -5.0), (28, 0.0)])
    put(add, BODY, "tx", [(0, -1.2), (6, 1.4), (14, 1.0), (28, 0.0)])
    put(add, ROOT, "ty", [(0, 0.4), (5, 2.4), (11, 2.2), (17, 0.0), (20, -0.4), (24, 0.0), (28, 0.0)])
    feet(add, "rz", [(0, 34.0), (5, -56.0), (12, -46.0), (17, 10.0), (22, -6.0), (28, 0.0)],
         [(0, 40.0), (5, -44.0), (12, -36.0), (17, 12.0), (22, -4.0), (28, 0.0)])
    feet(add, "tx", [(0, 0.3), (10, 0.0), (28, 0.0)], [(0, 0.4), (10, 0.0), (28, 0.0)])
    eyes(add, [(0, 1.28), (7, 1.1), (28, 1.0)], [(0, 1.32), (6, 0.15), (10, 0.15), (14, 1.1), (28, 1.0)])
    put(add, MOUTH, "sx", [(0, 1.3), (5, 0.6), (28, 1.0)])
    put(add, MOUTH, "sy", [(0, 1.6), (5, 0.8), (28, 1.0)])
    put(add, MOUTH, "tx", [(0, -0.3), (8, 0.0), (28, 0.0)])
    a["A_2C"] = bend(still(28, add), shear=[(0, -2.0), (5, 2.8), (11, 2.2), (17, -1.6), (22, 0.6), (28, 0.0)],
                     lift=[(0, 1.0), (5, -0.4), (12, 0.4), (17, -0.9), (22, 0.2), (28, 0.0)])

    # ---- Shade (battle) ----
    # hold: hovering over Luigi with a slow rise and fall, bent down to watch him, the crown swaying, the feet
    # dangling and swinging
    add = {}
    put(add, BODY, "rz", [(0, 16.0), (10, 24.0), (20, 16.0), (30, 24.0), (40, 16.0)])
    put(add, ROOT, "ty", [(0, 0.0), (20, 1.4), (40, 0.0)])
    put(add, EYES, "ty", [(0, -0.6), (40, -0.6)])
    put(add, EYES, "tx", [(0, -0.4), (40, -0.4)])
    feet(add, "ty", [(0, 0.8), (40, 0.8)], [(0, 0.8), (40, 0.8)])
    feet(add, "rz", wave(0, 40, 1, -30.0, 20.0), wave(0, 40, 1, 30.0, -16.0))
    eyes(add, [(0, 1.0), (40, 1.0)], [(0, 0.8), (40, 0.8)])
    a["A_3"] = bend(still(40, add, loop=True), shear=[(0, 1.6), (10, -1.0), (20, 1.6), (30, -1.0), (40, 1.6)],
                    lift=[(0, 0.0), (20, 0.5), (40, 0.0)])

    # settle: as the smoke blooms he drops onto Luigi, curling right over him (the crown folding forward), bounces
    # once and settles, the feet swinging out wide round him, eyes closing; held
    add = {}
    put(add, BODY, "rz", [(0, 16.0), (5, 38.0), (9, 30.0), (14, 34.0)])
    put(add, BODY, "tx", [(0, 0.0), (5, -1.0), (14, -0.8)])
    put(add, ROOT, "ty", [(0, 0.0), (4, -1.6), (8, -0.6), (11, -1.2), (14, -1.1)])
    put(add, EYES, "ty", [(0, -0.6), (14, -0.7)])
    put(add, EYES, "tx", [(0, -0.4), (14, -0.4)])
    feet(add, "tx", [(0, 0.0), (5, -0.6), (14, -0.5)], [(0, 0.0), (5, 0.6), (14, 0.5)])
    feet(add, "rz", [(0, -30.0), (5, -58.0), (9, -46.0), (14, -50.0)], [(0, 30.0), (5, 58.0), (9, 46.0), (14, 50.0)])
    feet(add, "ty", [(0, 0.8), (14, 0.5)], [(0, 0.8), (14, 0.5)])
    eyes(add, [(0, 1.0), (14, 1.1)], [(0, 0.8), (8, 0.2), (14, 0.22)])
    put(add, MOUTH, "sx", [(0, 1.0), (14, 1.2)])
    put(add, MOUTH, "sy", [(0, 1.0), (14, 0.6)])
    a["A_3B"] = bend(still(14, add), shear=[(0, 1.6), (5, -3.0), (9, -2.2), (14, -2.6)],
                     lift=[(0, 0.0), (4, -1.2), (8, -0.4), (14, -0.8)])

    # ---- Appeal ----
    # his own: a tiny scream at nothing. A deep crouch, then he startles straight up (the "eep" at 8), stretched
    # tall, eyes popped huge and feet kicking, hangs a beat, lands with a dip, still goggling; a blink and a
    # sheepish bow forward
    add = {}
    put(add, ROOT, "ty", [(0, 0.0), (5, -0.9), (10, 2.8), (13, 2.7), (18, 0.0), (21, -0.5), (25, 0.0), (56, 0.0)])
    put(add, BODY, "rz", [(0, 0.0), (5, 8.0), (10, -20.0), (14, -18.0), (21, -6.0), (40, -6.0), (49, 14.0),
                          (56, 8.0)])
    feet(add, "rz", [(0, 0.0), (5, -8.0), (10, -44.0), (14, -38.0), (18, 0.0), (56, 0.0)],
         [(0, 0.0), (5, 8.0), (10, 46.0), (14, 40.0), (18, 0.0), (56, 0.0)])
    feet(add, "ty", [(0, 0.0), (10, 0.8), (18, 0.0), (56, 0.0)], [(0, 0.0), (10, 0.8), (18, 0.0), (56, 0.0)])
    eyes(add, [(0, 1.0), (5, 1.05), (8, 1.42), (40, 1.36), (50, 1.0), (56, 1.0)],
         [(0, 1.0), (5, 0.6), (8, 1.48), (40, 1.4), (43, 0.12, "linear"), (45, 0.12, "linear"), (48, 0.9),
          (56, 0.95)])
    put(add, MOUTH, "sx", [(0, 1.0), (6, 0.8), (8, 1.25), (24, 1.2), (34, 0.9), (56, 1.0)])
    put(add, MOUTH, "sy", [(0, 1.0), (6, 0.6), (8, 1.45), (24, 1.35), (34, 0.7), (56, 0.9)])
    a["O_3"] = bend(still(56, add), shear=[(0, 0.0), (5, -1.0), (10, 2.4), (14, 2.0), (21, -1.0), (26, 0.4),
                                           (40, 0.4), (49, -1.6), (56, -0.8)],
                    lift=[(0, 0.0), (5, -1.2), (10, 1.8), (14, 1.6), (21, -0.9), (26, 0.0), (56, 0.0)])

    # ---- the field ----
    # Look: his eyes search left, and the body leans after them (the crown swinging the other way), a little step;
    # right, the same; up, stretching tall; a blink
    add = {}
    put(add, EYES, "tx", [(0, 0.0), (6, -0.7), (24, -0.7), (32, 0.6), (50, 0.6), (58, 0.0), (72, 0.0), (80, 0.0)])
    put(add, EYES, "ty", [(0, 0.0), (52, 0.0), (58, 0.6), (72, 0.6), (80, 0.0)])
    put(add, BODY, "rz", [(0, 0.0), (10, 16.0), (14, 13.0), (26, 13.0), (36, -14.0), (40, -11.0), (52, -11.0),
                          (60, -4.0), (74, -4.0), (80, 0.0)])
    put(add, ROOT, "ty", [(0, 0.0), (8, 0.7), (12, 0.0), (34, 0.7), (38, 0.0), (60, 0.0), (64, 0.9), (74, 0.9),
                          (80, 0.0)])
    feet(add, "rz", [(0, 0.0), (8, -26.0), (12, 0.0), (80, 0.0)], [(0, 0.0), (32, 0.0), (35, 28.0), (39, 0.0), (80, 0.0)])
    feet(add, "ty", [(0, 0.0), (8, 0.7), (12, 0.0), (80, 0.0)], [(0, 0.0), (32, 0.0), (35, 0.7), (39, 0.0), (80, 0.0)])
    eyes(add, [(0, 1.15), (80, 1.15)],
         [(0, 1.15), (40, 1.15), (42, 0.1, "linear"), (44, 0.1, "linear"), (47, 1.15), (80, 1.15)])
    a["F_3"] = bend(still(80, add, loop=True), shear=[(0, 0.0), (10, 1.8), (14, 1.2), (26, 1.2), (36, -1.8),
                                                      (40, -1.2), (52, -1.2), (60, 0.0), (80, 0.0)],
                    lift=[(0, 0.0), (60, 0.0), (64, 1.6), (74, 1.4), (80, 0.0)])

    # dive (Shade): a deep crouch, a hop with an "eep" (stretched tall, mouth and eyes wide, a held peak), then
    # nose-first down into the floor, the crown trailing, eyes shut; Vivian's paper sinks him from 6 on. Played
    # backwards (her exit) he rises nose-first and lands
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (4, -10.0), (9, -6.0), (15, 44.0), (20, 50.0)])
    put(add, ROOT, "ty", [(0, 0.0), (4, -0.9), (8, 2.6), (10, 2.5), (15, 0.4), (20, -0.6)])
    feet(add, "rz", [(0, 0.0), (4, -10.0), (9, 30.0), (15, 60.0), (20, 66.0)],
         [(0, 0.0), (4, 10.0), (9, 40.0), (15, 70.0), (20, 76.0)])
    feet(add, "ty", [(0, 0.0), (9, 0.9), (20, 1.1)], [(0, 0.0), (9, 0.9), (20, 1.1)])
    put(add, MOUTH, "sx", [(0, 1.0), (4, 1.0), (7, 1.2), (12, 1.15), (16, 0.6), (20, 0.6)])
    put(add, MOUTH, "sy", [(0, 1.0), (4, 1.0), (7, 1.4), (12, 1.3), (16, 0.5), (20, 0.5)])
    eyes(add, [(0, 1.0), (6, 1.35), (12, 1.3), (16, 1.1), (20, 1.1)],
         [(0, 1.0), (6, 1.4), (12, 1.3), (16, 0.15), (20, 0.15)])
    f4 = bend(still(20, add), shear=[(0, 0.0), (4, -0.8), (8, 0.6), (10, 0.6), (15, 2.8), (20, 3.0)],
              lift=[(0, 0.0), (4, -1.2), (8, 1.8), (10, 1.6), (15, 0.8), (20, 0.6)])
    a["F_4"] = f4

    # hidden: the dive's end, the crown waving and the eyes peeping open now and then
    add = {}
    put(add, BODY, "rz", [(0, 50.0), (40, 50.0)])
    put(add, ROOT, "ty", [(0, -0.6), (40, -0.6)])
    feet(add, "rz", [(0, 66.0), (40, 66.0)], [(0, 76.0), (40, 76.0)])
    feet(add, "ty", [(0, 1.1), (40, 1.1)], [(0, 1.1), (40, 1.1)])
    put(add, MOUTH, "sx", [(0, 0.6), (40, 0.6)])
    put(add, MOUTH, "sy", [(0, 0.5), (40, 0.5)])
    eyes(add, [(0, 1.1), (40, 1.1)], [(0, 0.15), (14, 0.15), (18, 0.9), (26, 0.9), (30, 0.15), (40, 0.15)])
    a["F_5"] = bend(still(40, add, loop=True), shear=[(0, 3.0), (10, 1.6), (20, 3.0), (30, 1.6), (40, 3.0)],
                    lift=[(0, 0.6), (40, 0.6)])

    # unwrap: the dive the other way round, a little hop as he lands
    a["F_6"] = reverse(f4, 24, hop=(22, 1.0))

    # ================= round 3: the rest of his set (the 12-08 clips squashed and scaled his whole body, spun
    # and flipped the whole model, or shook it; these move his parts, bend the body card and hop) =================

    # stand (idle): floating in place, a slow rise and fall, the crown swaying a beat behind it, the feet dangling
    # after the body, one blink
    add = {}
    put(add, ROOT, "ty", [(0, 0.0), (30, 0.7), (60, 0.0), (90, 0.7), (120, 0.0)])
    put(add, BODY, "rz", [(0, 0.0), (30, 3.0), (60, 0.0), (90, -3.0), (120, 0.0)])
    feet(add, "rz", [(0, 0.0), (36, -10.0), (66, 0.0), (96, 8.0), (120, 0.0)],
         [(0, 0.0), (40, 8.0), (70, 0.0), (100, -8.0), (120, 0.0)])
    feet(add, "ty", [(0, 0.0), (36, 0.3), (66, 0.0), (96, 0.3), (120, 0.0)],
         [(0, 0.0), (40, 0.3), (70, 0.0), (100, 0.3), (120, 0.0)])
    eyes(add, [(0, 1.0), (120, 1.0)], [(0, 1.0), (74, 1.0), (77, 0.1, "linear"), (79, 0.1, "linear"), (83, 1.0),
                                       (120, 1.0)])
    a["S_1"] = bend(still(120, add, loop=True), shear=[(0, 0.0), (15, -0.9), (45, 0.9), (75, -0.9), (105, 0.9),
                                                       (120, 0.0)],
                    lift=[(0, 0.0), (30, 0.5), (60, 0.0), (90, 0.5), (120, 0.0)])

    def walk(end, lean, bob, step, sway, droop=0.0, eyes_sy=1.0):
        """a walk or run cycle: two steps (the feet swinging in turn, each lifted as it passes), the body rocking
        onto each step and bobbing up between them, the crown swaying the other way"""
        h = end / 2.0
        q = end / 4.0
        ad = {}
        put(ad, BODY, "rz", [(0, lean + 4.0), (q, lean - 2.0), (h, lean + 4.0), (h + q, lean - 2.0), (end, lean + 4.0)])
        put(ad, ROOT, "ty", [(0, 0.0), (q, bob), (h, 0.0), (h + q, bob), (end, 0.0)])
        feet(ad, "rz", wave(0, end, 1, -step, step), wave(0, end, 1, step, -step))
        feet(ad, "ty", [(0, 0.0), (q, 0.6), (h, 0.0), (end, 0.0)], [(0, 0.0), (h, 0.0), (h + q, 0.6), (end, 0.0)])
        eyes(ad, [(0, 1.0), (end, 1.0)], [(0, eyes_sy), (end, eyes_sy)])
        return bend(still(end, ad, loop=True),
                    shear=[(0, sway), (q, -sway * 0.5), (h, sway), (h + q, -sway * 0.5), (end, sway)],
                    lift=[(0, droop), (q, droop + 0.5), (h, droop), (h + q, droop + 0.5), (end, droop)])

    a["W_1"] = walk(40, 3.0, 0.6, 26.0, 1.0)
    a["R_1"] = walk(20, 12.0, 0.9, 42.0, 1.8, eyes_sy=0.75)
    a["W_2"] = walk(40, 9.0, 0.3, 18.0, 0.6, droop=-0.7, eyes_sy=0.5)  # (in a pinch: slumped, half-lidded)
    a["R_2"] = walk(20, 15.0, 0.5, 30.0, 1.2, droop=-0.5, eyes_sy=0.5)

    # talk: two syllables a cycle, the mouth opening on each, the body stretching up and nodding onto it
    add = {}
    put(add, MOUTH, "sy", [(0, 1.0), (3, 1.4), (7, 0.9), (11, 1.35), (16, 1.0)])
    put(add, MOUTH, "sx", [(0, 1.0), (3, 1.15), (7, 1.0), (11, 1.12), (16, 1.0)])
    put(add, BODY, "rz", [(0, 0.0), (3, -4.0), (7, 3.0), (11, -3.0), (16, 0.0)])
    put(add, ROOT, "ty", [(0, 0.0), (3, 0.4), (8, 0.0), (11, 0.35), (16, 0.0)])
    eyes(add, [(0, 1.0), (16, 1.0)], [(0, 1.0), (3, 1.1), (8, 0.95), (16, 1.0)])
    a["T_1"] = bend(still(16, add, loop=True), shear=[(0, 0.0), (3, 0.9), (7, -0.7), (11, 0.7), (16, 0.0)],
                    lift=[(0, 0.0), (3, 0.6), (8, -0.2), (11, 0.5), (16, 0.0)])

    # jump up: stretched tall off the ground, the feet trailing down, eyes wide
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (4, -4.0), (8, -2.0)])
    feet(add, "rz", [(0, 0.0), (4, 12.0), (8, 8.0)], [(0, 0.0), (4, -10.0), (8, -6.0)])
    feet(add, "ty", [(0, 0.0), (4, -0.3), (8, -0.2)], [(0, 0.0), (4, -0.3), (8, -0.2)])
    eyes(add, [(0, 1.0), (4, 1.15), (8, 1.1)], [(0, 1.0), (4, 1.2), (8, 1.15)])
    a["J_1A"] = bend(still(8, add), shear=[(0, 0.0), (4, 1.4), (8, 1.0)], lift=[(0, -0.8), (3, 1.8), (8, 1.4)])

    # falling: the crown blown up and back, feet paddling under him
    add = {}
    put(add, BODY, "rz", [(0, 4.0), (8, 7.0), (16, 4.0)])
    feet(add, "rz", wave(0, 16, 1, -24.0, 16.0), wave(0, 16, 1, 16.0, -24.0))
    feet(add, "ty", [(0, 0.6), (16, 0.6)], [(0, 0.6), (16, 0.6)])
    eyes(add, [(0, 1.1), (16, 1.1)], [(0, 1.2), (16, 1.2)])
    put(add, MOUTH, "sy", [(0, 1.3), (16, 1.3)])
    a["J_1B"] = bend(still(16, add, loop=True), shear=[(0, 2.0), (8, 1.4), (16, 2.0)],
                     lift=[(0, 1.0), (8, 1.4), (16, 1.0)])

    # hurt: knocked back, eyes squeezed, the crown whipping and quivering, feet kicked forward
    add = {}
    put(add, BODY, "rz", [(0, -12.0), (4, -8.0), (8, -12.0)])
    put(add, BODY, "tx", [(0, 0.6), (8, 0.6)])
    feet(add, "rz", [(0, -30.0), (4, -20.0), (8, -30.0)], [(0, -18.0), (4, -10.0), (8, -18.0)])
    feet(add, "ty", [(0, 0.5), (8, 0.5)], [(0, 0.5), (8, 0.5)])
    eyes(add, [(0, 1.15), (8, 1.15)], [(0, 0.15), (8, 0.15)])
    put(add, MOUTH, "sx", [(0, 0.7), (8, 0.7)])
    put(add, MOUTH, "sy", [(0, 1.4), (8, 1.4)])
    a["D_1"] = bend(still(8, add, loop=True), shear=[(0, 1.8), (4, 1.0), (8, 1.8)], lift=[(0, -0.6), (4, -0.2), (8, -0.6)])

    # in a pinch: slumped forward, sagging and heaving slow breaths, eyes half shut, feet slack
    add = {}
    put(add, BODY, "rz", [(0, 10.0), (46, 6.0), (92, 10.0)])
    put(add, ROOT, "ty", [(0, -0.2), (46, 0.2), (92, -0.2)])
    feet(add, "rz", [(0, 6.0), (46, 2.0), (92, 6.0)], [(0, -4.0), (46, 0.0), (92, -4.0)])
    eyes(add, [(0, 1.0), (92, 1.0)], [(0, 0.45), (40, 0.5), (60, 0.1), (64, 0.45), (92, 0.45)])
    put(add, EYES, "ty", [(0, -0.3), (92, -0.3)])
    a["D_2"] = bend(still(92, add, loop=True), shear=[(0, -1.2), (46, -0.6), (92, -1.2)],
                    lift=[(0, -1.0), (46, -0.3), (92, -1.0)])

    # flattened (stomped): knocked down onto his base, the crown thrown forward, eyes shut, then pushing back up
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (3, 12.0), (10, -6.0), (16, 0.0)])
    put(add, ROOT, "ty", [(0, 0.0), (3, -0.8), (9, 0.4), (16, 0.0)])
    feet(add, "rz", [(0, 0.0), (3, -30.0), (10, 10.0), (16, 0.0)], [(0, 0.0), (3, 30.0), (10, -10.0), (16, 0.0)])
    eyes(add, [(0, 1.2), (16, 1.1)], [(0, 0.15), (10, 0.2), (16, 0.6)])
    a["D_3"] = bend(still(16, add), shear=[(0, 0.0), (3, -2.8), (10, 1.4), (16, 0.0)],
                    lift=[(0, 0.0), (3, -2.2), (10, 0.8), (16, 0.0)])

    # running away and failing: he trips over his feet and falls flat on his face, feet up (it was a whole-model spin)
    add = {}
    put(add, BODY, "rz", [(0, 8.0), (6, -6.0), (12, 36.0), (16, 32.0), (20, 34.0)])
    put(add, BODY, "tx", [(0, 0.0), (12, -1.5), (20, -1.4)])
    put(add, ROOT, "ty", [(0, 0.0), (6, 1.2), (12, -0.4), (15, 0.2), (20, -0.3)])
    feet(add, "rz", [(0, 0.0), (6, -30.0), (12, 44.0), (20, 40.0)], [(0, 0.0), (6, 20.0), (12, 50.0), (20, 46.0)])
    feet(add, "ty", [(0, 0.0), (12, 1.0), (20, 0.9)], [(0, 0.0), (12, 1.0), (20, 0.9)])
    eyes(add, [(0, 1.0), (6, 1.3), (12, 1.1), (20, 1.1)], [(0, 1.0), (6, 1.35), (12, 0.12), (20, 0.12)])
    a["D_4"] = bend(still(20, add), shear=[(0, 0.0), (6, 1.4), (12, 2.4), (20, 2.0)],
                    lift=[(0, 0.0), (6, 0.8), (12, -1.0), (20, -0.8)])

    # asleep: slumped, eyes shut, the body card rising and falling with slow breaths, the crown nodding
    add = {}
    put(add, BODY, "rz", [(0, 8.0), (60, 12.0), (120, 8.0)])
    put(add, ROOT, "ty", [(0, -0.2), (120, -0.2)])
    feet(add, "rz", [(0, 4.0), (120, 4.0)], [(0, -4.0), (120, -4.0)])
    eyes(add, [(0, 1.1), (120, 1.1)], [(0, 0.1), (120, 0.1)])
    put(add, MOUTH, "sx", [(0, 0.7), (60, 0.8), (120, 0.7)])
    a["N_1"] = bend(still(120, add, loop=True), shear=[(0, -0.6), (60, -1.8), (120, -0.6)],
                    lift=[(0, -0.4), (60, 0.6), (120, -0.4)])

    # dizzy (confused): the crown going round and round, the body wobbling after it, the eyes rolling (one up as the
    # other goes down), feet stumbling
    add = {}
    put(add, BODY, "rz", [(0, 8.0), (12, 0.0), (24, -8.0), (36, 0.0), (48, 8.0)])
    put(add, EYE_F, "ty", [(0, 0.4), (12, 0.0), (24, -0.4), (36, 0.0), (48, 0.4)])
    put(add, EYE_B, "ty", [(0, -0.4), (12, 0.0), (24, 0.4), (36, 0.0), (48, -0.4)])
    feet(add, "rz", wave(0, 48, 2, -16.0, 14.0), wave(0, 48, 2, 14.0, -16.0))
    feet(add, "ty", wave(0, 48, 2, 0.0, 0.4), wave(0, 48, 2, 0.4, 0.0))
    put(add, MOUTH, "sx", [(0, 1.1), (48, 1.1)])
    a["X_1"] = bend(still(48, add, loop=True), shear=[(0, 0.0), (12, 1.8), (24, 0.0), (36, -1.8), (48, 0.0)],
                    lift=[(0, 0.6), (12, 0.0), (24, -0.6), (36, 0.0), (48, 0.6)])

    # stopped (frozen stiff): caught mid-startle, eyes wide, mouth an "o", feet splayed; still
    add = {}
    put(add, BODY, "rz", [(0, -6.0), (8, -6.0)])
    feet(add, "rz", [(0, -18.0), (8, -18.0)], [(0, 18.0), (8, 18.0)])
    eyes(add, [(0, 1.25), (8, 1.25)], [(0, 1.3), (8, 1.3)])
    put(add, MOUTH, "sx", [(0, 0.7), (8, 0.7)])
    put(add, MOUTH, "sy", [(0, 1.3), (8, 1.3)])
    a["Q_1"] = bend(still(8, add, loop=True), shear=[(0, 1.2), (8, 1.2)], lift=[(0, 0.8), (8, 0.8)])

    # waiting for his command: an eager bounce on the spot, leaning in, feet paddling
    add = {}
    put(add, ROOT, "ty", [(0, 0.0), (12, 0.7), (24, 0.0), (36, 0.7), (48, 0.0)])
    put(add, BODY, "rz", [(0, 4.0), (12, 8.0), (24, 4.0), (36, 8.0), (48, 4.0)])
    feet(add, "rz", wave(0, 48, 2, -14.0, 12.0), wave(0, 48, 2, 12.0, -14.0))
    eyes(add, [(0, 1.05), (48, 1.05)], [(0, 1.05), (48, 1.05)])
    a["C_1"] = bend(still(48, add, loop=True), shear=[(0, 0.8), (12, -0.6), (24, 0.8), (36, -0.6), (48, 0.8)],
                    lift=[(0, 0.0), (12, 0.6), (24, 0.0), (36, 0.6), (48, 0.0)])

    # defending (G_1): he hunkers down, the crown tucked forward over him, eyes squeezed, feet drawn in; held
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (6, 10.0), (40, 10.0)])
    put(add, ROOT, "ty", [(0, 0.0), (6, -0.6), (40, -0.6)])
    feet(add, "rz", [(0, 0.0), (6, 12.0), (40, 12.0)], [(0, 0.0), (6, -12.0), (40, -12.0)])
    eyes(add, [(0, 1.0), (6, 1.15), (40, 1.15)], [(0, 1.0), (6, 0.2), (40, 0.2)])
    put(add, MOUTH, "sx", [(0, 1.0), (6, 0.6), (40, 0.6)])
    a["G_1"] = bend(still(40, add), shear=[(0, 0.0), (6, -2.4), (40, -2.2)], lift=[(0, 0.0), (6, -1.4), (40, -1.3)])

    # the Superguard (G_2): braced low, then a shove forward off the back foot, the crown snapping forward, settling
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (6, -6.0), (12, 18.0), (16, 22.0), (28, 10.0), (40, 6.0)])
    put(add, BODY, "tx", [(0, 0.0), (6, 0.4), (12, -1.0), (16, -1.2), (40, -0.8)])
    put(add, ROOT, "ty", [(0, 0.0), (6, -0.6), (12, 0.3), (20, 0.0), (40, 0.0)])
    feet(add, "rz", [(0, 0.0), (6, 10.0), (12, -22.0), (16, -26.0), (40, -10.0)],
         [(0, 0.0), (6, -8.0), (12, 30.0), (16, 34.0), (40, 12.0)])
    eyes(add, [(0, 1.0), (6, 1.1), (12, 1.2), (40, 1.1)], [(0, 1.0), (6, 0.3), (12, 1.0), (40, 0.9)])
    put(add, MOUTH, "sx", [(0, 1.0), (6, 0.6), (12, 1.3), (20, 1.2), (40, 1.1)])
    a["G_2"] = bend(still(40, add), shear=[(0, 0.0), (6, 1.0), (12, -2.6), (16, -2.9), (28, -1.4), (40, -1.0)],
                    lift=[(0, 0.0), (6, -1.2), (12, 0.8), (16, 0.6), (40, 0.2)])

    # stopped or frozen in a status (D_5): caught mid-step, stiff, eyes and mouth popped; held still (the status
    # holds it)
    add = {}
    put(add, BODY, "rz", [(0, 6.0), (8, 6.0)])
    feet(add, "rz", [(0, 16.0), (8, 16.0)], [(0, -10.0), (8, -10.0)])
    eyes(add, [(0, 1.2), (8, 1.2)], [(0, 1.25), (8, 1.25)])
    put(add, MOUTH, "sx", [(0, 1.25), (8, 1.25)])
    put(add, MOUTH, "sy", [(0, 1.2), (8, 1.2)])
    a["D_5"] = bend(still(8, add, loop=True), shear=[(0, -1.4), (8, -1.4)], lift=[(0, 0.4), (8, 0.4)])

    # using an item: a little hop of delight, stretched tall, eyes wide
    add = {}
    put(add, ROOT, "ty", [(0, 0.0), (2, -0.4), (6, 1.4), (10, 0.6)])
    put(add, BODY, "rz", [(0, 0.0), (2, 5.0), (6, -8.0), (10, -4.0)])
    feet(add, "rz", [(0, 0.0), (6, -20.0), (10, -10.0)], [(0, 0.0), (6, 20.0), (10, 10.0)])
    eyes(add, [(0, 1.0), (6, 1.25), (10, 1.2)], [(0, 1.0), (6, 1.3), (10, 1.25)])
    put(add, MOUTH, "sy", [(0, 1.0), (6, 1.35), (10, 1.3)])
    a["I_1"] = bend(still(10, add), shear=[(0, 0.0), (2, -0.8), (6, 1.4), (10, 0.8)],
                    lift=[(0, 0.0), (2, -0.8), (6, 1.4), (10, 0.8)])

    # the appeals: his startled "eep" (O_3) on the battle's own appeal pose too, and on O_2 at its 40 frames (O_2
    # was the same jump with the model maker's eye grow, now retired)
    a["O_1"] = dict(a["O_3"])
    a["O_2"] = retime(a["O_3"], 40)

    # victory: happy hops, the crown flicking, feet kicking, eyes squeezed in a grin
    add = {}
    put(add, ROOT, "ty", [(0, 0.0), (4, 1.6), (7, 1.7), (11, 0.0), (14, 0.0)])
    put(add, BODY, "rz", [(0, 4.0), (5, -8.0), (11, 6.0), (14, 4.0)])
    feet(add, "rz", [(0, 0.0), (5, -26.0), (11, 8.0), (14, 0.0)], [(0, 0.0), (5, 26.0), (11, -8.0), (14, 0.0)])
    eyes(add, [(0, 1.15), (14, 1.15)], [(0, 0.3), (14, 0.3)])
    put(add, EYES, "ty", [(0, 0.2), (14, 0.2)])
    put(add, MOUTH, "sx", [(0, 1.25), (14, 1.25)])
    a["Y_1"] = bend(still(14, add, loop=True), shear=[(0, -0.8), (5, 1.8), (11, -1.2), (14, -0.8)],
                    lift=[(0, -0.6), (5, 1.4), (11, -0.8), (14, -0.6)])

    # Float: hovering, Luigi hanging on below (F_1: the slow bob, crown swaying, feet dangling), and drifting
    # across with him (F_2: straining, stretched up, eyes squeezed, feet paddling)
    add = {}
    put(add, ROOT, "ty", [(0, 0.0), (30, 0.9), (60, 0.0)])
    put(add, BODY, "rz", [(0, 2.0), (30, -2.0), (60, 2.0)])
    feet(add, "rz", wave(0, 60, 1, -14.0, 10.0), wave(0, 60, 1, 10.0, -14.0))
    feet(add, "ty", [(0, 0.4), (60, 0.4)], [(0, 0.4), (60, 0.4)])
    a["F_1"] = bend(still(60, add, loop=True), shear=[(0, -0.8), (30, 0.8), (60, -0.8)],
                    lift=[(0, 0.4), (30, 0.8), (60, 0.4)])
    add = {}
    put(add, ROOT, "ty", [(0, 0.0), (15, 0.5), (30, 0.0)])
    put(add, BODY, "rz", [(0, -6.0), (15, -10.0), (30, -6.0)])
    feet(add, "rz", wave(0, 30, 2, -30.0, 20.0), wave(0, 30, 2, 20.0, -30.0))
    feet(add, "ty", [(0, 0.6), (30, 0.6)], [(0, 0.6), (30, 0.6)])
    eyes(add, [(0, 1.1), (30, 1.1)], [(0, 0.25), (30, 0.25)])
    a["F_2"] = bend(still(30, add, loop=True), shear=[(0, 1.4), (15, 2.0), (30, 1.4)],
                    lift=[(0, 1.4), (15, 1.8), (30, 1.4)])

    # Shade failed: he tries (stretching up, eyes squeezed), it fizzles: he sags forward with a sigh, eyes sad
    add = {}
    put(add, BODY, "rz", [(0, 0.0), (10, -8.0), (22, 12.0), (40, 10.0)])
    put(add, ROOT, "ty", [(0, 0.0), (10, 0.6), (22, -0.4), (40, -0.3)])
    feet(add, "rz", [(0, 0.0), (10, -10.0), (22, 6.0), (40, 4.0)], [(0, 0.0), (10, 10.0), (22, -6.0), (40, -4.0)])
    eyes(add, [(0, 1.0), (10, 1.15), (40, 1.0)], [(0, 1.0), (10, 0.15), (24, 0.5), (40, 0.45)])
    put(add, EYES, "ty", [(0, 0.0), (24, -0.35), (40, -0.35)])
    put(add, MOUTH, "sx", [(0, 1.0), (10, 0.5), (24, 1.1), (40, 1.0)])
    a["E_1"] = bend(still(40, add), shear=[(0, 0.0), (10, 1.4), (22, -1.6), (40, -1.3)],
                    lift=[(0, 0.0), (10, 1.6), (22, -1.2), (40, -1.0)])
    return a


# ------------------------------------------------------------------ packs ----

LUPK_HEADER = 0xE8


def read_lufr(data):
    if data[:4] != b"LUFR":
        raise ValueError("not a friends pack")
    ver, n = struct.unpack_from(">II", data, 4)
    out = []
    for i in range(n):
        e = data[12 + 0x28 * i:12 + 0x28 * (i + 1)]
        name = e[:32].split(b"\0")[0].decode()
        off, size = struct.unpack_from(">II", e, 32)
        out.append((name, data[off:off + size]))
    return ver, out


def write_lufr(ver, entries):
    head = bytearray(12 + 0x28 * len(entries))
    head[0:4] = b"LUFR"
    struct.pack_into(">II", head, 4, ver, len(entries))
    body = bytearray()
    for i, (name, blob) in enumerate(entries):
        body.extend(bytes(-(len(head) + len(body)) % 4))
        off = len(head) + len(body)
        body.extend(blob)
        e = bytearray(0x28)
        e[0:32] = T._pad_name(name, 32)
        struct.pack_into(">II", e, 32, off, len(blob))
        head[12 + 0x28 * i:12 + 0x28 * (i + 1)] = e
    return bytes(head) + bytes(body)


def read_lupk_anims(pk):
    """(header, [(name, blob)]) of an animation-only pack (no records, fields or textures)"""
    if pk[:4] != b"LUPK":
        raise ValueError("not an animation pack")
    for i in range(24):
        if struct.unpack_from(">II", pk, 0x10 + 8 * i)[1]:
            raise ValueError("the pack has records: not an animation-only pack")
    for at in (0xD0, 0xD8):
        if struct.unpack_from(">I", pk, at)[0]:
            raise ValueError("the pack has fields or textures: not an animation-only pack")
    na, aoff = struct.unpack_from(">II", pk, 0xE0)
    anims = []
    for j in range(na):
        e = pk[aoff + 0x48 * j:aoff + 0x48 * (j + 1)]
        name = e[:60].split(b"\0")[0].decode()
        off, sz = struct.unpack_from(">II", e, 60)
        anims.append((name, pk[off:off + sz]))
    return pk[:16], anims


def write_lupk(head16, anims):
    """an animation-only pack, laid out as luigi_pack.write_pack lays one out"""
    head = bytearray(LUPK_HEADER)
    head[0:16] = head16
    body = bytearray()

    def put(blob):
        body.extend(bytes(-len(body) % 4))
        off = LUPK_HEADER + len(body)
        body.extend(blob)
        return off
    struct.pack_into(">II", head, 0xD0, 0, put(b""))
    struct.pack_into(">II", head, 0xD8, 0, put(b""))
    toff = put(bytes(0x48 * len(anims)))
    for j, (name, blob) in enumerate(anims):
        e = bytearray(0x48)
        e[0:60] = T._pad_name(name, 60)
        struct.pack_into(">II", e, 60, put(blob), len(blob))
        body[toff - LUPK_HEADER + 0x48 * j:toff - LUPK_HEADER + 0x48 * (j + 1)] = e
    struct.pack_into(">II", head, 0xE0, len(anims), toff)
    return bytes(head) + bytes(body)


def disc_file(src, name):
    if os.path.isdir(src):
        for p in (os.path.join(src, "a", name), os.path.join(src, name)):
            if os.path.exists(p):
                return open(p, "rb").read()
        raise FileNotFoundError("%s: no a/%s" % (src, name))
    import gcdisc
    return gcdisc.Disc(src).read("a/" + name)


def build(base_data, pack_data):
    """the friends pack with Screamy's clips made and put in his entry; (pack bytes, names made)"""
    ver, entries = read_lufr(pack_data)
    k = [n for n, _b in entries].index(MODEL)
    head16, anims = read_lupk_anims(entries[k][1])
    size, crc = struct.unpack_from(">II", head16, 8)
    if len(base_data) != size or zlib.crc32(base_data) & 0xFFFFFFFF != crc:
        raise ValueError("the disc's %s isn't the model the pack fits" % MODEL)
    pose = T.PoseFile.parse(base_data)
    made = {}
    for name, spec in clips().items():
        made[name] = make_clip(pose, name, spec).build()
    out, seen = [], set()
    for name, blob in anims:
        out.append((name, made.get(name, blob)))
        seen.add(name)
    for name in made:
        if name not in seen:
            out.append((name, made[name]))
    entries[k] = (MODEL, write_lupk(head16, out))
    return write_lufr(ver, entries), list(made)


def merged_model(base_data, pack_data):
    """the model as the port makes it (luigi_model_pc.c mergeModel): the pack's animations over the disc's"""
    _v, entries = read_lufr(pack_data)
    _h, anims = read_lupk_anims(dict(entries)[MODEL])
    p = T.PoseFile.parse(base_data)
    by = {a.name: i for i, a in enumerate(p.anims)}
    for name, blob in anims:
        a = T.Anim.parse(name, blob)
        a.build = lambda exact=None, b=bytes(blob): b
        if name in by:
            p.anims[by[name]] = a
        else:
            p.anims.append(a)
    for a in p.anims:
        a.table_tail = None
    return p.build()


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--disc", required=True)
    ap.add_argument("--pack", default=PACK)
    ap.add_argument("--out")
    ap.add_argument("--sheet")
    a = ap.parse_args(argv)
    base = disc_file(a.disc, MODEL)
    data, names = build(base, open(a.pack, "rb").read())
    # the round trip: our pack read back, every other friend's entry byte for byte
    _v, before = read_lufr(open(a.pack, "rb").read())
    _v, after = read_lufr(data)
    for (n0, b0), (n1, b1) in zip(before, after):
        assert n0 == n1 and (n0 == MODEL or b0 == b1), n0
    made = set(names)
    ok, why = T.check_model(merged_model(base, data), lambda n: n in made)
    if not ok:
        sys.exit("screamy: the merged model fails the game's check: %s" % why)
    bad, count = guard(merged_model(base, data))
    if bad:
        sys.exit("screamy: whole-model or scale keys: %s" % ", ".join(bad))
    with open(a.out or a.pack, "wb") as f:
        f.write(data)
    print("screamy: %d clips made (%s) into %s; no whole-model or scale keys in any of his %d" % (
        len(names), " ".join(names), a.out or a.pack, count))
    for n, (sc, tk, reach) in make_clip.report.items():
        cut = ", ".join(["%s swing x%.2f" % (f, k) for f, k in sc.items() if k < 1.0] +
                        ["%s in %.2f" % (f, k) for f, k in tk.items() if k])
        print("  %s: feet on the body (%s)%s" % (n, " ".join("%.2f" % r for r in reach.values()),
                                                 "; " + cut if cut else ""))
    if a.sheet:
        import tempfile
        import char_sheet
        tmp = tempfile.mkdtemp()
        mp, tp = os.path.join(tmp, MODEL), os.path.join(tmp, MODEL + "-")
        open(mp, "wb").write(merged_model(base, data))
        open(tp, "wb").write(disc_file(a.disc, MODEL + "-"))
        char_sheet.main([mp, tp, a.sheet, "--anims", ",".join(names), "--frames", "6", "--scale", "8",
                         "--cols", "2"])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
