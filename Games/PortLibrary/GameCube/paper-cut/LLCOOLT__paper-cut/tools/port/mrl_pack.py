#!/usr/bin/env python3
"""Mr. L's hammer pack (port/assets/luigi/mrl_anims.bin): Luigi's own battle hammer swings played on Mr. L's model.

Mr. L (the Super Paper Mario boss, port/src/aurora/spm_bosses_aurora.c) is his own model from the player's linked
Super Paper Mario (a/e_dark_luigi): his mask, his cap's upside-down L, his black and green, his scarf, his
proportions. That model has no hammer and no hammer swing, so this pack gives it Play as Luigi's: the same hammer
(Mario's drawings from a_mario-, as Luigi's Hammer_pc) in his front glove, and Luigi's battle animations M_H_1A@b
(wound up behind his head), M_H_1B@b (held) and M_H_1C@b (brought down), frame for frame. Each frame of Luigi's (his
c_luigi_pc as the port makes it, luigi_pack.py, evaluated as the game does at each whole frame) is read off and put on
Mr. L's matching parts:

  Luigi                 Mr. L
  locator2 (all of him) all           moved as Luigi is (in Mr. L's units: he is drawn at 0.95)
  locator3 (hips)       body          the lean
  pPlane14 (head)       head          its nod
  pPlane16 (front arm)  L_joint1      the arm at Luigi's arm's angle in the world (shoulder to fist)
  pPlane15 (back arm)   R_joint1      likewise
  Hammer_pc             Hammer_pc     its angle in the world, its drawing, shown or not; as big on screen as Luigi's
  pPlane12 (open mouth) mouth         shown when Luigi's is

Mr. L's arms are drawn as sleeves whose corners his own animations move one by one (vertex keys). Ours move none:
the pack adds a second drawing of each sleeve (the disc's own, by its shape's index) carried by the arm's shoulder
joint, shown in these animations instead of the first, so the whole arm, sleeve, glove and hammer, turns about the
shoulder as Luigi's does. Nothing of the disc is in the pack: our records name the disc's shapes by index, and the
numbers are Luigi's motion and our measurements of where Mr. L's shoulders and fists are.

At startup the port makes Mr. L's model with the pack (spm_models_pc.c, luigi_model_pc.c portPlayAsPackMerge), byte
for byte what `merge` here makes.

  mrl_pack.py build --spm SPM_FILES_A --ttyd TTYD_FILES_A [--out PACK]
  mrl_pack.py merge --spm SPM_FILES_A --ttyd TTYD_FILES_A --out DIR [--pack PACK]
"""
import argparse
import math
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import luigi_pack as LP  # noqa: E402
import ttyd_anim as T  # noqa: E402

REPO = os.path.dirname(os.path.dirname(HERE))
PACK = os.path.join(REPO, "port", "assets", "luigi", "mrl_anims.bin")

# Mr. L's drawn size against Luigi's (spm_bosses_aurora.c MRL_SCALE; Play as Luigi is drawn at 1)
MRL_SCALE = 0.95
# the animations: Luigi's battle Hammer (Mario's Hammer's three parts), the same names on Mr. L
ANIMS = ["M_H_1A@b", "M_H_1B@b", "M_H_1C@b"]

# Measured on the models at rest (tools/port/char_sheet.py stills, grid of one unit): each arm's shoulder (its
# pivot) and the middle of its fist, in the model's units (x: the back, y: up).
LUIGI_FRONT = ((2.12, 10.63), (2.24, 6.69))   # pPlane16's pivot; the hammer's grip (luigi_pack.LUIGI)
LUIGI_BACK = ((0.78, 10.66), (-3.10, 6.80))   # pPlane15's pivot; the back glove's fist
MRL_FRONT = ((1.65, 10.27), (2.45, 5.85))     # L_joint1; the front glove's fist (his L_hand drawing)
MRL_BACK = ((1.04, 9.51), (-2.90, 5.20))      # R_joint1; the back glove's fist
# the hammer between his body (0.6) and his front sleeve (0.9), as Luigi's is between his body and his arm
HAMMER_Z = 0.75
HAND_AT = (0.01, 0.83, 1.0)  # L_hand's place at rest (its joint's): the grip below is in its own space

MRL = LP.Char("mrl", "e_dark_luigi", 245096, "e_dark_luigi_pc", 133, "L_hand",
              (MRL_FRONT[1][0] - HAND_AT[0], MRL_FRONT[1][1] - HAND_AT[1]), HAMMER_Z - HAND_AT[2],
              1.0 / MRL_SCALE)

SLEEVES = [("L_arm_pc", "L_arm_skin", "L_joint1"), ("R_arm_pc", "R_arm_skin", "R_joint1")]


def _dir(shoulder, fist):
    """the arm's angle from hanging straight down, counter-clockwise seen from the front (toward the back: +)"""
    return math.degrees(math.atan2(fist[0] - shoulder[0], shoulder[1] - fist[1]))


FRONT_TURN = _dir(*LUIGI_FRONT) - _dir(*MRL_FRONT)
BACK_TURN = _dir(*LUIGI_BACK) - _dir(*MRL_BACK)


def _index(pose):
    return {g.name.lstrip("|"): i for i, g in enumerate(pose.groups())}


def _sleeves(base, recs, patches):
    """Char.extra: each sleeve drawn again, carried by its shoulder joint, hidden unless our animations show it"""
    ev = T.Evaluator(base)
    groups = base.groups()
    idx = _index(base)
    world = ev.world_matrices(ev.base_node, [1] * len(ev.base_vis))
    vis_i = len(base.tables["vis"]) + len(recs["vis"])
    node_i = len(base.tables["node"]) + len(recs["node"])
    first = len(groups) - 1 + len(recs["groups"])  # (the hammer's group is before these, the root after)
    for k, (name, skin, joint) in enumerate(SLEEVES):
        j, s = world[idx[joint]], world[idx[skin]]
        # (the joint and the sleeve at rest are moved only: the sleeve's corners are where it's drawn)
        for m in (j, s):
            if any(abs(m[r][c] - (1.0 if r == c else 0.0)) > 1e-6 for r in range(3) for c in range(3)):
                raise ValueError("%s isn't only moved at rest" % joint)
        t = [s[r][3] - j[r][3] for r in range(3)]
        recs["vis"].append(b"\x00")
        recs["node"] += [struct.pack(">f", v) for v in t + [1.0, 1.0, 1.0] + [0.0] * 18]
        g = bytearray(0x58)
        g[0:64] = T._pad_name(name, 64)
        struct.pack_into(">6i", g, 0x40, groups[idx[joint]].child, -1, groups[idx[skin]].shape, vis_i + k,
                         node_i + 24 * k, 0)
        recs["groups"].append(bytes(g))
        patches.append((idx[joint], 0x44, first + k))


MRL.extra = _sleeves


def luigi_frames(luigi, name):
    """Luigi's animation at each whole frame: [{part: value}] (rotations in degrees, the hammer's in the world)"""
    ev = T.Evaluator(luigi)
    geo = T.Geometry(luigi)
    groups = luigi.groups()
    idx = _index(luigi)
    a = luigi.anim(name)
    ham = groups[idx["Hammer_pc"]]
    slot = geo.draws[geo.shapes[ham.shape]["draw_start"]]["tex_data"][0]
    base = ev.base_node
    out = []
    for f in range(int(a.end) + 1):
        node, vis, _pos, tex = ev.at_frame(a, a.local_frame(f))
        w = ev.world_matrices(node, [1] * len(vis))

        def d(g, c):
            n = groups[idx[g]].node + c
            return (node[n] - base[n]) * (2.0 if c >= 6 else 1.0)
        m = w[idx["Hammer_pc"]]
        out.append({
            "t": (d("locator2", 0), d("locator2", 1), d("locator2", 2)),
            "lean": d("locator3", 8), "head": d("pPlane14", 8),
            "front": d("pPlane16", 8), "back": d("pPlane15", 8),
            "hw": math.degrees(math.atan2(m[1][0], m[0][0])),
            "hshow": vis[ham.vis], "htex": tex[slot][0],
            "mouth": vis[groups[idx["pPlane12"]].vis],
        })
    return a, out


def _unwrap(prev, a):
    while a - prev > 180.0:
        a -= 360.0
    while prev - a > 180.0:
        a += 360.0
    return a


def mrl_anim(merged, name, la, frames):
    """Mr. L's animation `name` from Luigi's frames, a key at each"""
    ev = T.Evaluator(merged)
    geo = T.Geometry(merged)
    groups = merged.groups()
    idx = _index(merged)
    base = list(ev.base_node)
    ham = groups[idx["Hammer_pc"]]
    slot = geo.draws[geo.shapes[ham.shape]["draw_start"]]["tex_data"][0]
    node_of = lambda g, c: groups[idx[g]].node + c  # noqa: E731
    a = T.Anim(name)
    a.loop_info = list(la.loop_info)
    a.value_keys = list(la.value_keys)
    a.exact = False
    cur_node = {}
    cur_vis = {}
    cur_tex = 0
    hw_prev = None
    lo, hi = [1e9] * 3, [-1e9] * 3
    for f, L in enumerate(frames):
        want = {}
        for c in range(3):
            want[node_of("all", c)] = base[node_of("all", c)] + L["t"][c] / MRL_SCALE
        want[node_of("body", 8)] = base[node_of("body", 8)] + L["lean"] / 2.0
        want[node_of("head", 8)] = base[node_of("head", 8)] + L["head"] / 2.0
        want[node_of("L_joint1", 8)] = base[node_of("L_joint1", 8)] + (L["front"] + FRONT_TURN) / 2.0
        want[node_of("R_joint1", 8)] = base[node_of("R_joint1", 8)] + (L["back"] + BACK_TURN) / 2.0
        # the hammer: its angle in the world Luigi's, less the turn of the hand that carries it
        trial = list(base)
        for i, v in want.items():
            trial[i] = v
        w = ev.world_matrices(trial, [1] * len(ev.base_vis))
        hm = w[idx["L_hand"]]
        hand = math.degrees(math.atan2(hm[1][0], hm[0][0]))
        hw = L["hw"] if hw_prev is None else _unwrap(hw_prev, L["hw"])
        hw_prev = hw
        local = hw - hand
        if f:
            local = _unwrap((cur_node.get(node_of("Hammer_pc", 8), base[node_of("Hammer_pc", 8)]) -
                             base[node_of("Hammer_pc", 8)]) * 2.0, local)
        want[node_of("Hammer_pc", 8)] = base[node_of("Hammer_pc", 8)] + local / 2.0
        vis_want = {groups[idx["Hammer_pc"]].vis: L["hshow"], groups[idx["mouth"]].vis: L["mouth"]}
        for name_pc, skin, _j in SLEEVES:
            vis_want[groups[idx[name_pc]].vis] = 1
            vis_want[groups[idx[skin]].vis] = 0
        key = T.Key(float(f))
        for i, v in sorted(want.items()):
            have = cur_node.get(i, base[i])
            n = int(round((v - have) * 16.0))
            if n or f == 0:
                slope = n / 16.0
                key.node[i] = T.NodeKey(n, slope, slope)
                cur_node[i] = have + n / 16.0
        for i, v in sorted(vis_want.items()):
            have = cur_vis.get(i, ev.base_vis[i])
            if v != have:
                key.vis[i] = v - have
                cur_vis[i] = v
        if L["htex"] != cur_tex:
            key.tex.append((slot, (L["htex"] - cur_tex) & 0xFF, 0.0, 0.0))
            cur_tex = L["htex"]
        a.keys.append(key)
        # (its box: every corner drawn at this frame)
        node = list(base)
        for i, v in cur_node.items():
            node[i] = v
        vis = list(ev.base_vis)
        for i, v in cur_vis.items():
            vis[i] = v
        wm = ev.world_matrices(node, vis)
        for gi, g in enumerate(groups):
            if g.shape < 0 or wm[gi] is None:
                continue
            for _di, fan in geo.shape_polys(g.shape):
                for pi, _c, _uv in fan:
                    p = ev.base_pos[pi]
                    m = wm[gi]
                    q = [m[r][0] * p[0] + m[r][1] * p[1] + m[r][2] * p[2] + m[r][3] for r in range(3)]
                    lo = [min(x, y) for x, y in zip(lo, q)]
                    hi = [max(x, y) for x, y in zip(hi, q)]
    a.bbox = tuple(lo + hi)
    return a


def _rd(folder, name):
    with open(os.path.join(folder, name), "rb") as f:
        return f.read()


def build(spm, ttyd, out=PACK):
    base_data = _rd(spm, MRL.base)
    base = T.PoseFile.parse(base_data)
    luigi = T.PoseFile.parse(LP.merge_files(ttyd, LP.LUIGI)[0])
    tmp = LP.write_pack(out, [], base, MRL)
    merged = T.PoseFile.parse(LP.merge(base_data, _rd(spm, MRL.base + "-"), _rd(ttyd, "a_mario-"), tmp, MRL)[0])
    anims = []
    for name in ANIMS:
        la, frames = luigi_frames(luigi, name)
        anims.append(mrl_anim(merged, name, la, frames))
    data = LP.write_pack(out, anims, base, MRL)
    print("%s: %d bytes, %d animations (front arm turned %.1f, back %.1f)" % (out, len(data), len(anims), FRONT_TURN,
                                                                           BACK_TURN))
    return data


def merge(spm, ttyd, pack=PACK):
    with open(pack, "rb") as f:
        pk = f.read()
    return LP.merge(_rd(spm, MRL.base), _rd(spm, MRL.base + "-"), _rd(ttyd, "a_mario-"), pk, MRL)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", choices=["build", "merge"])
    ap.add_argument("--spm", required=True, help="Super Paper Mario's a/ folder")
    ap.add_argument("--ttyd", required=True, help="TTYD's a/ folder")
    ap.add_argument("--pack", default=PACK)
    ap.add_argument("--out")
    a = ap.parse_args(argv)
    if a.cmd == "build":
        build(a.spm, a.ttyd, a.out or a.pack)
        return 0
    res = merge(a.spm, a.ttyd, a.pack)
    if res is None:
        print("%s isn't the model the pack was made for" % MRL.base)
        return 1
    os.makedirs(a.out, exist_ok=True)
    for name, blob in zip((MRL.model_name, MRL.model_name + "-"), res):
        with open(os.path.join(a.out, name), "wb") as f:
            f.write(blob)
    print("%s: %d bytes, %s-: %d bytes" % (MRL.model_name, len(res[0]), MRL.model_name, len(res[1])))
    return 0


if __name__ == "__main__":
    sys.exit(main())
