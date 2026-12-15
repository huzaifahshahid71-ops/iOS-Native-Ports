#!/usr/bin/env python3
"""Play as's models, checked for parts that come apart: every animation of ours (Mario's names, "M_...") of
every pick, frame by frame, each drawn part (a group with a shape) against the rest of the body (docs/PLAY_AS.md,
The parity check). A part's gap is how far its outline (front-on, the game's x and y) is from the nearest other
part's; the disc's own animations of the same model say how far each part may be from the rest (a glove that
floats beside a hand, a shell thrown off), and an animation of ours fails where a part goes farther than
that, plus a tolerance. Pure Python on ttyd_anim; needs the disc (the picks' models are made from it).

  anim_attach.py check [--iso ISO] [--disc DIR] [--picks luigi,peach,...] [--tol 1.0] [--frames 12]
      every pick (default), or those named: fails (exit 1) on any part come apart, each named with the frame,
      how far and how far the disc lets it be

ISO: the US disc image (default orig/G8ME01/*.iso of this checkout); DIR: its extracted a/ files, for the
packs' picks (default data/G8ME01/files/a here or in the main checkout beside it).
"""
import argparse
import glob
import json
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)

import ttyd_anim as T  # noqa: E402

# the picks: (model of ours, how it is made: a pack (luigi_pack.CHARS) or a recipe on a disc model)
PICKS = {
    "luigi": ("pack", "luigi"), "peach": ("pack", "peach"), "peach_r": ("pack", "peach_r"),
    "bowser": ("pack", "bowser"),
    # Paper Mario 64's partners on the disc's models of them (pm64_partner_motions.py; the Lab pm64_integration)
    "pm64_goombario": ("recipe", "c_kurio"), "pm64_kooper": ("recipe", "c_kameki"),
    "pm64_bombette": ("recipe", "c_pinky"), "pm64_parakarry": ("recipe", "c_paretta"),
    "pm64_bow": ("recipe", "c_resaresa"), "pm64_watt": ("recipe", "c_akarin"),
    "pm64_sushie": ("recipe", "c_opuku"), "pm64_lakilester": ("recipe", "c_pokopi"),
}


RIGID = 1.0  # (game units: two parts whose places on each other move less than this in the disc are one)

# joints of ours: two top groups of a pick's model that our animations bend apart on purpose; parts under one and
# under the other aren't held together (none now)
BENDS = {}

# findings looked at by eye and meant (pick, animation): why. Each was drawn at its frame (check --sheet) and
# every part is on the body: the pose is one the disc's own animations never make, so the check can't know it.
_SEEN = [
    ("luigi", "M_D_1 M_D_2 M_U_3 M_D_6 M_N_5B M_D_7B M_D_8 M_L_2 M_L_3 M_U_3@b M_D_6@b M_I_S M_I_S@b M_V_1@b "
              "M_H_16@b M_S_3 M_L_4",
     "his glove where his own animations never hold it (to his mouth, on his chest, out as he falls): on his arm"),
    ("luigi", "M_A_6@b M_Z_11@b", "knocked flat: his shoe turned with him, on his leg"),
    ("peach", "M_J_1B M_J_1C M_A_1A M_A_1B M_D_1 M_D_2 M_U_3 M_J_1D@b M_A_3B@b M_H_3B M_H_6B M_H_9B M_N_5B M_F_2 "
              "M_I_6 M_D_8 M_U_3@b M_A_1A@b M_A_1B@b M_A_4@b M_A_5@b M_A_6@b M_Z_11@b M_H_16@b M_H_2B@b M_H_10B@b",
     "her hammer or her arms up, out or lying with her (jumps, the spin hammer, falls): in her hands, on her"),
    ("peach", "M_Y_1 M_Y_2 M_Y_3 M_S_5 M_N_11 M_D_7 M_D_7B M_D_7@b",
     "sat (on Yoshi, on the floor): her skirt spread out round her, as her own poses never sit"),
    ("peach", "M_J_1P M_U_2 M_W_7 M_S_4 M_W_6 M_J_5B M_C_1 M_C_1@b",
     "her arms up over her head (lifting, carrying, the Spring Jump): on her shoulders"),
    ("peach_r", "M_J_1BR M_J_1CR M_J_1PR M_O_2R M_U_2R M_C_1R", "from behind, her arms up or out: on her shoulders"),
]
ALLOW = {(pick, n): why for pick, names, why in _SEEN for n in names.split()}


def _rect_gap(a, b):
    dx = max(0.0, max(a[0], b[0]) - min(a[2], b[2]))
    dy = max(0.0, max(a[1], b[1]) - min(a[3], b[3]))
    return (dx * dx + dy * dy) ** 0.5


class Parts:
    """each drawn part's outline at a frame of an animation"""

    def __init__(self, pose):
        self.pose, self.ev, self.geo = pose, T.Evaluator(pose), T.Geometry(pose)
        self.groups = pose.groups()
        self.verts = {}
        for gi, g in enumerate(self.groups):
            if g.shape >= 0:
                idx = set()
                for _di, fan in self.geo.shape_polys(g.shape):
                    idx.update(pi for pi, _c, _uv in fan)
                self.verts[gi] = sorted(idx)
        # each group's top group
        self.root = {}

        def walk(i, top):
            while i >= 0:
                g = self.groups[i]
                self.root[g.name] = top or g.name
                if g.child >= 0:
                    walk(g.child, top or g.name)
                i = g.brother
        kids = {g.child for g in self.groups} | {g.brother for g in self.groups}
        for i in range(len(self.groups)):
            if i not in kids:
                walk(i, None)

    def placements(self, anim, frame):
        """{(p, q): (x, y)}: the middle of part q in part p's own frame, for every two drawn parts (a turn or a move
        of the whole body leaves them as they are; a part leaving another changes them)"""
        node, vis, pos, _tex = self.ev.at_frame(anim, frame)
        mats = self.ev.world_matrices(node, vis)
        mid, inv = {}, {}
        for gi, idx in self.verts.items():
            m = mats[gi]
            if m is None or not idx:
                continue
            c = [0.0, 0.0, 0.0]
            for pi in idx:
                x, y, z = pos[pi]
                for r in range(3):
                    c[r] += m[r][0] * x + m[r][1] * y + m[r][2] * z + m[r][3]
            n = self.groups[gi].name
            mid[n] = [v / len(idx) for v in c]
            # (its own frame: its turn and its squash undone; a paper part turned side-on, flat, is no frame)
            inv[n] = _inverse(m)
        out = {}
        for p, ip in inv.items():
            if ip is None:
                continue
            for q, c in mid.items():
                if q != p:
                    out[(p, q)] = tuple(ip[r][0] * c[0] + ip[r][1] * c[1] + ip[r][2] * c[2] + ip[r][3] for r in range(2))
        return out

    def rects(self, anim, frame):
        node, vis, pos, _tex = self.ev.at_frame(anim, frame)
        mats = self.ev.world_matrices(node, vis)
        out = {}
        for gi, idx in self.verts.items():
            m = mats[gi]
            if m is None or not idx:
                continue
            xs, ys = [], []
            for pi in idx:
                x, y, z = pos[pi]
                xs.append(m[0][0] * x + m[0][1] * y + m[0][2] * z + m[0][3])
                ys.append(m[1][0] * x + m[1][1] * y + m[1][2] * z + m[1][3])
            out[self.groups[gi].name] = (min(xs), min(ys), max(xs), max(ys))
        return out

    def gaps(self, anim, frame):
        r = self.rects(anim, frame)
        out = {}
        for n, a in r.items():
            others = [b for m, b in r.items() if m != n]
            out[n] = min((_rect_gap(a, b) for b in others), default=0.0)
        return out


def _inverse(m):
    """an affine matrix's inverse (rows: 3x3 and a translation), None for one nearly flat (a paper part side-on)"""
    a = [[m[r][c] for c in range(3)] for r in range(3)]
    det = (a[0][0] * (a[1][1] * a[2][2] - a[1][2] * a[2][1]) - a[0][1] * (a[1][0] * a[2][2] - a[1][2] * a[2][0]) +
           a[0][2] * (a[1][0] * a[2][1] - a[1][1] * a[2][0]))
    if abs(det) < FLAT:
        return None
    inv = [[(a[(c + 1) % 3][(r + 1) % 3] * a[(c + 2) % 3][(r + 2) % 3] -
             a[(c + 1) % 3][(r + 2) % 3] * a[(c + 2) % 3][(r + 1) % 3]) / det for c in range(3)] for r in range(3)]
    t = [m[r][3] for r in range(3)]
    return [inv[r] + [-(inv[r][0] * t[0] + inv[r][1] * t[1] + inv[r][2] * t[2])] for r in range(3)]


FLAT = 0.3  # (a part's matrix whose volume scale is under this is too flat to measure from)


def frames_of(anim, n):
    a, b = anim.start, anim.end
    if b <= a:
        return [a]
    k = max(1, min(n, int(b - a) + 1))
    return [a + (b - a) * i / (k - 1) if k > 1 else a for i in range(k)]


def check_model(pose, ours, n_frames, tol, bends=()):
    """[(anim, frame, part, gap, allowed)] of ours whose parts come apart, against the disc's animations"""
    parts = Parts(pose)
    allowed = {}  # each part's farthest from the rest in the disc's
    box = {}      # each two parts' placements in the disc's: (min x, min y, max x, max y)
    for a in pose.anims:
        if a.name in ours or not a.keys:
            continue
        for f in frames_of(a, n_frames):
            for p, g in parts.gaps(a, f).items():
                allowed[p] = max(allowed.get(p, 0.0), g)
            for k, (x, y) in parts.placements(a, f).items():
                b = box.get(k, (x, y, x, y))
                box[k] = (min(b[0], x), min(b[1], y), max(b[2], x), max(b[3], y))
    # the parts the disc keeps together: one's place on the other never moves farther than RIGID
    rigid = {k for k, b in box.items() if max(b[2] - b[0], b[3] - b[1]) <= RIGID and
             (parts.root.get(k[0]), parts.root.get(k[1])) not in bends and
             (parts.root.get(k[1]), parts.root.get(k[0])) not in bends}
    bad = []
    for a in pose.anims:
        if a.name not in ours:
            continue
        worst = None
        for f in frames_of(a, n_frames):
            # (a part left far from the rest, or moved off a part the disc always keeps it on)
            found = [(p, g, allowed.get(p, 0.0) + tol) for p, g in parts.gaps(a, f).items()]
            for k, (x, y) in parts.placements(a, f).items():
                if k in rigid:
                    found.append(("%s on %s" % (k[1], k[0]), _rect_gap((x, y, x, y), box[k]), tol))
            for p, g, lim in found:
                if g > lim and (worst is None or g - lim > worst[3] - worst[4]):
                    worst = (a.name, f, p, g, lim)
        if worst:
            bad.append(worst)
    return bad


def model_of(pick, iso, disc_dir):
    """(the pick's model as the game makes it, the names of ours, its textures' TPL)"""
    kind, what = PICKS[pick]
    if kind == "pack":
        import luigi_pack
        ch = luigi_pack.CHARS[what]
        res = luigi_pack.merge_files(disc_dir, ch, None)
        if res is None:
            raise SystemExit("anim_attach: the disc's %s isn't the one the pack fits" % ch.base)
        pose = T.PoseFile.parse(res[0])
        ours = {a.name for a in pose.anims if a.name.startswith("M_")}
        return pose, ours, res[1]
    import anim_recipe
    with open(os.path.join(REPO, "port", "assets", "luigi", "%s_recipe.json" % pick), encoding="utf-8") as f:
        recipe = json.load(f)
    src = anim_recipe._source(iso)
    pose = T.PoseFile.parse(anim_recipe.make_pick(src.read("a/" + what), recipe, what + "_pc"))
    return pose, set(recipe["anims"]), src.read("a/" + what + "-")


def as_played(pick, pose, tpl, disc_dir):
    """the model and its textures as the game draws them in play: Peach's hammer drawings are her parasol's
    cards (art/recipes/peach_parasol.recipe, made from the disc; luigi_model_pc.c portPlayAsHammerCards), Bowser's
    hammer plane isn't drawn (his fire breath is, fire_breath_pc.c); Luigi swings Mario's hammer"""
    images = [(w, h, rows) for w, h, rows, _s, _t in T.tpl_images(tpl)]
    kind, what = PICKS[pick]
    if kind != "pack" or what not in ("peach", "peach_r", "bowser"):
        return pose, images
    import luigi_pack
    ch = luigi_pack.CHARS[what]
    if what == "bowser":
        for i, raw in enumerate(pose.tables["groups"]):
            g = T.Group(raw)
            if g.name == "Hammer_pc":
                g.set(shape=-1)
                pose.tables["groups"][i] = bytes(g.raw)
        return pose, images
    # the cards, in the hammer drawings' places: the twelve closed (three hammers, four angles), the three open
    sys.path.insert(0, os.path.join(REPO, "port", "assets", "luigi", "art", "tools"))
    import recipes as RC
    with open(os.path.join(REPO, "port", "assets", "luigi", "art", "recipes", "peach_parasol.recipe"),
              encoding="utf-8") as f:
        text = f.read()
    run = RC.Runner(RC.Disc(os.path.dirname(os.path.dirname(disc_dir))))
    names = ["art/parasol/peach_%d_%d.png" % (1 + i // 4, i % 4) for i in range(12)] + \
            ["art/parasol/peach_%d_open.png" % (1 + i) for i in range(3)]
    with open(os.path.join(disc_dir, ch.base + "-"), "rb") as f:
        first = len(T.tpl_images(f.read()))  # (the model's own drawings come first, then the hammer's)
    for j, n in enumerate(names):
        img = run.make(text, n)
        images[first + j] = (img.w, img.h, [[tuple(img.px[y * img.w + x]) for x in range(img.w)]
                                            for y in range(img.h)])
    return pose, images


def flagged_sheet(pose, images, bad, out, scale=4.0, cols=6):
    """each finding's animation at its frame, a cell each, numbered as listed (for looking at by eye), drawn as
    in play (as_played)"""
    import char_sheet as CS
    ev, geo = T.Evaluator(pose), T.Geometry(pose)
    lo = pose.bbox
    half = max(abs(lo[0]), abs(lo[3])) + 4
    cw, ch = int(half * 2 * scale) + 6, int((lo[4] - min(lo[1], 0) + 14) * scale * 1.3)
    rows = (len(bad) + cols - 1) // cols
    W, H = cw * min(cols, len(bad)), ch * rows
    img = [[[250, 250, 250, 255] if ((x // cw + y // ch) % 2) else [228, 228, 232, 255] for x in range(W)]
           for y in range(H)]
    for i, (name, f, _p, _g, _l) in enumerate(bad):
        cx, cy = (i % cols) * cw, (i // cols) * ch
        ox, oy = cx + cw / 2, cy + ch - 0.25 * ch
        CS._gridlines(img, W, H, ox, oy, scale, 4, -half, half, -0.25 * ch / scale, 0.75 * ch / scale)
        CS.draw_pose(pose, images, pose.anim(name), f, scale, img, ox, oy, W, H, ev, geo)
    T.write_png(out, [[tuple(p) for p in r] for r in img])


def _default_disc_dir():
    for root in (REPO, os.path.join(os.path.dirname(REPO), "ttyd-port")):
        d = os.path.join(root, "data", "G8ME01", "files", "a")
        if os.path.isdir(d):
            return d
    return None


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check")
    c.add_argument("--iso")
    c.add_argument("--disc")
    c.add_argument("--picks", default=",".join(PICKS))
    c.add_argument("--tol", type=float, default=1.0, help="game units past the disc's own gap (default 1)")
    c.add_argument("--frames", type=int, default=12, help="frames looked at per animation (default 12)")
    c.add_argument("--sheet", help="also draw each pick's findings, a cell each, into DIR/<pick>_flagged.png")
    a = ap.parse_args(argv)
    iso = a.iso or (glob.glob(os.path.join(REPO, "orig", "G8ME01", "*.iso")) or [None])[0]
    disc_dir = a.disc or _default_disc_dir()
    total = 0
    for pick in a.picks.split(","):
        pose, ours, tpl = model_of(pick, iso, disc_dir)
        found = check_model(pose, ours, a.frames, a.tol, BENDS.get(pick, ()))
        allowed = [b for b in found if (pick, b[0]) in ALLOW]
        stale = sorted(n for p, n in ALLOW if p == pick and n not in {b[0] for b in found})
        if stale:  # (an allowed finding no longer found: the list stays exact)
            print("  stale in ALLOW: %s" % " ".join(stale))
            total += len(stale)
        bad = [b for b in found if (pick, b[0]) not in ALLOW]
        total += len(bad)
        print("%s: %d animations of ours, %d with a part come apart (%d allowed)" % (pick, len(ours), len(bad),
                                                                                 len(allowed)))
        for k, (name, f, part, g, lim) in enumerate(bad):
            print("  %d. %s frame %.1f: %s %.2f off (the disc lets it %.2f)" % (k + 1, name, f, part, g, lim))
        if a.sheet and found:
            os.makedirs(a.sheet, exist_ok=True)
            shown, images = as_played(pick, pose, tpl, disc_dir)
            flagged_sheet(shown, images, bad + allowed, os.path.join(a.sheet, "%s_flagged.png" % pick))
            for k, (name, f, part, g, lim) in enumerate(allowed):
                print("  %d. (allowed) %s frame %.1f: %s: %s" % (len(bad) + k + 1, name, f, part, ALLOW[(pick, name)]))
    print("anim_attach: %d problems" % total)
    return 1 if total else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
