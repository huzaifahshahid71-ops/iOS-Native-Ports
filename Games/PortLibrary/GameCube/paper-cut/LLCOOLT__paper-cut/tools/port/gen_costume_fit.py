#!/usr/bin/env python3
"""Wardrobe costumes on every Play as pick: where each costume is fastened to the wearer's rig
(port/src/common/costume_fit.inc, read by costume_pc.c; docs/COSTUMES.md).

A costume sits on a slot of its wearer: the hat (or head), the body (for a shell or wings: the back) or the whole
figure. Each slot of each wearer's model is fastened to one group of the model's own group tree (a joint): the
slot's middle and size are measured here, in that group's own frame, from the model as the game builds it (the
disc's model, or a Play as pack's merged over it, luigi_pack.py) standing still; in play the costume follows that
group's matrix (its place, its turn in the picture's plane and its squash), so it moves with the part it sits on
in every animation, field and battle alike (Mario's battle model b_mario has slots of its own).

The group is the slot's first named group, or the nearest group above it whose matrix stays usable in every one of
the model's animations (some of Mario's drawings are hidden by squashing them to nothing: a costume on one would
vanish with it); a group above it is still measured in its own frame, so the costume keeps its place.

Each costume's fit on each pick (size, nudge, depth, or not worn) is the FITS table below, written out with the
slots.

  gen_costume_fit.py [--disc DIR]           write port/src/common/costume_fit.inc
  gen_costume_fit.py --check [--disc DIR]   exit 1 if it differs from what this writes
  gen_costume_fit.py --report [--disc DIR]  the table of slots: model, slot, group, middle and size

DIR: the disc's extracted a/ files (default data/G8ME01/files/a here or in the main checkout beside this one).
Needs the disc: the numbers written are measurements of the player's models, not their data.
"""
import argparse
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)

import ttyd_anim as T  # noqa: E402

OUT = os.path.join(REPO, "port", "src", "common", "costume_fit.inc")

HAT, BODY, FIGURE = 0, 1, 2
SLOT_NAMES = ("AT_HAT", "AT_BODY", "AT_FIGURE")

# The wearers' models: (prefix of the file name the game draws, how it's made (a disc file or a pack,
# luigi_pack.CHARS), its standing animation, the hat's groups, the body's groups). The first prefix that fits a
# drawn model is its row (back views before their front ones). Mario's: his hat and body planes, the same in the
# field (a_mario and its emblem copies), from behind (a_mario_r and its copies), in battle (b_mario) and in
# events (e_mario); Luigi's: his cap's and his shirt's planes (his R poses are in the same model); Peach's: her
# face and hair, and her bodice and skirt (from behind: her hair down her back and her skirt); Bowser's: his head
# and mane, and his shell for what he wears on his back (from behind his back's own body plane: the spikes there
# are two sets drawn by turns).
WEARERS = [
    ("a_mario_r", ("disc", "a_mario_r"), "M_S_1R", "boushi", "Body"),
    ("a_mario_lr", ("disc", "a_mario_lr"), "M_S_1R", "boushi", "Body"),
    ("a_mario_wr", ("disc", "a_mario_wr"), "M_S_1R", "boushi", "Body"),
    ("a_mario_wlr", ("disc", "a_mario_wlr"), "M_S_1R", "boushi", "Body"),
    ("a_mario", ("disc", "a_mario"), "M_S_1", "Hat", "Body"),
    ("b_mario", ("disc", "b_mario"), "M_S_1", "Hat", "Body"),
    ("e_mario", ("disc", "e_mario"), "M_S_5", "Hat", "Body"),
    ("c_luigi", ("pack", "luigi"), "S_1", "pPlane4", "pPlane17"),
    ("c_peach_r", ("pack", "peach_r"), "P_S_1R", "pPlane2,pPlane3,pPlane14", "pPlane9,pPlane24"),
    ("c_peach", ("pack", "peach"), "P_S_1", "pPlane7,pPlane3,pPlane5", "pPlane26,pPlane28"),
    ("c_koopa_r", ("pack", "bowser_r"), "KPA_S_1", "head,hear", "body"),
    ("c_koopa", ("pack", "bowser"), "KPA_S_1", "head,hear", "koura1"),
]

# The costumes, in costume_pc.c's kCostumes order, and their fit on each pick (Mario, Luigi, Peach,
# Bowser): (hidden, size, x, y, dz). size times the costume's own; x and y moved by (in sizes of
# the slot, x toward the back), dz further from the wearer's middle (away from him on the side it's on). Hidden:
# it can't sit sensibly on them (Bowser's own spiked shell is where another shell would go). Peach's sit a little higher (her skirt is most of her body slot);
# Bowser's back things are on his shell, sized to it.
COSTUMES = ["Koopa shell", "Paratroopa wings", "Spiky Goomba helmet", "Paragoomba wings", "Boo sheet", "X-Naut hood",
            "Bob-omb key", "Buzzy Beetle shell", "Spiny shell"]
_ = None
FITS = {
    #                      Mario              Luigi              Peach                    Bowser
    "Koopa shell":         [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 1.0, 0.0, 0.25, 0.2), (1, 1, 0, 0, 0)],
    "Paratroopa wings":    [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 1.0, 0.0, 0.0, 0.2), (0, 0.6, 0.0, 0.1, 0.4)],
    "Spiky Goomba helmet": [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 1.0, 0.0, 0.15, 0.2), (0, 1.0, 0, 0, 0.6)],
    "Paragoomba wings":    [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 0.85, 0.0, 0.0, 0.2), (0, 0.6, 0.0, 0.1, 0.4)],
    "Boo sheet":           [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 1.0, 0.0, 0.0, 0.2), (0, 1.0, 0, 0, 0.4)],
    "X-Naut hood":         [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 0.85, 0.0, 0.3, 0.2), (0, 1.0, 0, 0, 0.6)],
    "Bob-omb key":         [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 1.0, 0.0, 0.2, 0.2), (0, 0.7, 0.0, 0.0, 0.4)],
    "Buzzy Beetle shell":  [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 1.0, 0.0, 0.25, 0.2), (1, 1, 0, 0, 0)],
    "Spiny shell":         [(0, 1, 0, 0, 0), (0, 1, 0, 0, 0), (0, 1.0, 0.0, 0.25, 0.2), (1, 1, 0, 0, 0)],
}
PICKS = ("Mario", "Luigi", "Peach", "Bowser")

USABLE = 0.5    # a group's matrix is usable while its picture-plane scale stays at least this
FRAMES = 4      # frames looked at per animation for that


def _default_disc_dir():
    for root in (REPO, os.path.join(os.path.dirname(REPO), "ttyd-port")):
        d = os.path.join(root, "data", "G8ME01", "files", "a")
        if os.path.isdir(d):
            return d
    raise SystemExit("gen_costume_fit: no extracted disc (data/G8ME01/files/a); pass --disc")


def load(how, disc):
    kind, what = how
    if kind == "pack":
        import luigi_pack
        res = luigi_pack.merge_files(disc, luigi_pack.CHARS[what])
        if res is None:
            raise SystemExit("gen_costume_fit: the disc's %s isn't the one the pack fits" % what)
        return T.PoseFile.parse(res[0])
    with open(os.path.join(disc, what), "rb") as f:
        return T.PoseFile.parse(f.read())


def _plane(m):
    """a group matrix's picture-plane part: (scale, turn in degrees), the scale signed by its handedness"""
    det = m[0][0] * m[1][1] - m[0][1] * m[1][0]
    return math.copysign(math.sqrt(abs(det)), det), math.degrees(math.atan2(m[1][0], m[0][0]))


def _frames(a):
    if a.end <= a.start:
        return [a.start]
    return [a.start + (a.end - a.start) * i / (FRAMES - 1) for i in range(FRAMES)]


class Model:
    def __init__(self, pose):
        self.pose, self.ev, self.geo = pose, T.Evaluator(pose), T.Geometry(pose)
        self.groups = pose.groups()
        self.names = [g.name for g in self.groups]
        self.parent = {}
        for i, g in enumerate(self.groups):
            c = g.child
            while c >= 0:
                self.parent[c] = i
                c = self.groups[c].brother
        self._worst = None

    def at(self, anim, frame):
        node, vis, pos, _tex = self.ev.at_frame(anim, frame)
        return self.ev.world_matrices(node, vis), pos

    def box(self, mats, pos, names):
        """the box (x0, y0, z0, x1, y1, z1) round the named groups' drawings, None if none is drawn"""
        pts = []
        for n in names:
            gi = self.names.index(n)
            g, m = self.groups[gi], mats[gi]
            if m is None or g.shape < 0:
                continue
            a, cnt = self.geo.shapes[g.shape]["pos"]
            for pi in range(a, a + cnt):
                x, y, z = pos[pi]
                pts.append([m[r][0] * x + m[r][1] * y + m[r][2] * z + m[r][3] for r in range(3)])
        if not pts:
            return None
        return tuple(min(p[c] for p in pts) for c in range(3)) + tuple(max(p[c] for p in pts) for c in range(3))

    def worst(self):
        """each group's smallest picture-plane scale over every animation (handedness signed: < 0 a mirror)"""
        if self._worst is None:
            w = [None] * len(self.groups)
            for a in self.pose.anims:
                if not a.keys:
                    continue
                for f in _frames(a):
                    mats, _pos = self.at(a, f)
                    for gi, m in enumerate(mats):
                        s = 0.0 if m is None else _plane(m)[0]
                        w[gi] = s if w[gi] is None else min(w[gi], s)
            self._worst = w
        return self._worst

    def joint(self, first):
        """the group a slot is fastened to: its first group or the nearest above whose matrix stays usable"""
        gi = self.names.index(first)
        w = self.worst()
        while True:
            if w[gi] is not None and w[gi] >= USABLE:
                return gi
            if gi not in self.parent:
                return gi  # (the top: always as usable as the model itself)
            gi = self.parent[gi]


def measure(prefix, how, rest, hat, body, disc, cache):
    key = how
    if key not in cache:
        cache[key] = Model(load(how, disc))
    md = cache[key]
    anim = md.pose.anim(rest)
    mats, pos = md.at(anim, anim.start)
    out = []
    for slot, names in ((HAT, hat.split(",")), (BODY, body.split(",")), (FIGURE, (hat + "," + body).split(","))):
        for n in names:
            if n not in md.names:
                raise SystemExit("gen_costume_fit: %s has no group %s" % (prefix, n))
        b = md.box(mats, pos, names)
        if b is None:
            raise SystemExit("gen_costume_fit: %s's %s groups aren't drawn standing" % (prefix, SLOT_NAMES[slot]))
        # (the figure: fastened as the body is, the hat and body measured together)
        first = md.names.index((body if slot == FIGURE else ",".join(names)).split(",")[0])
        row = {"slot": slot}
        for tag, gi in (("", first), ("2", md.joint(md.names[first]))):
            m = mats[gi]
            s, turn = _plane(m)
            # the slot's middle in the group's own frame (its picture plane: the costume's depth is the wearer's)
            cx, cy = (b[0] + b[3]) * 0.5 - m[0][3], (b[1] + b[4]) * 0.5 - m[1][3]
            r = math.radians(turn)
            row.update({"group" + tag: md.names[gi], "x" + tag: (math.cos(r) * cx + math.sin(r) * cy) / s,
                        "y" + tag: (-math.sin(r) * cx + math.cos(r) * cy) / s, "scale" + tag: s, "turn" + tag: turn,
                        "worst" + tag: md.worst()[gi]})
        row.update({"w": b[3] - b[0], "h": b[4] - b[1], "z0": b[2], "z1": b[5]})
        out.append(row)
    return out


def _f(v):
    s = "%.3f" % v
    s = s.rstrip("0").rstrip(".") if "." in s else s
    if s in ("-0", ""):
        s = "0"
    return s + ("f" if "." in s else ".0f")


def generate(disc):
    cache = {}
    rows = []
    for prefix, how, rest, hat, body in WEARERS:
        rows.append((prefix, measure(prefix, how, rest, hat, body, disc, cache)))
    lines = [
        "/* Generated by tools/port/gen_costume_fit.py: do not edit. Each wearer model's costume slots, fastened to",
        " * a group of its own rig (measured standing: the slot's middle in the group's own frame, its size and depth in",
        " * the model's, the group's picture-plane scale and turn then), and each costume's fit on each Play as pick",
        " * (costume_pc.c). */",
        "",
        "static const struct Slot {",
        "    const char* prefix; /* the drawn model's file name starts with it (the first row that fits) */",
        "    int on;             /* AT_* */",
        "    const char* group;  /* the group it's fastened to */",
        "    float x, y;         /* its middle in that group's frame */",
        "    float w, h, z0, z1; /* its size and its drawings' nearest and furthest depth in the model, standing */",
        "    float scale, turn;  /* the group's picture-plane scale and turn (degrees) standing */",
        "    /* the group above it it's fastened to while that one is squashed to nothing or hidden (the first again",
        "     * if it never is), and the slot's middle, the group's scale and turn standing, in that one's frame */",
        "    const char* group2;",
        "    float x2, y2, scale2, turn2;",
        "} kSlots[] = {",
    ]
    for prefix, slots in rows:
        for s in slots:
            lines.append("    {\"%s\", %s, \"%s\", %s, %s, %s, %s, %s, %s, %s, %s, \"%s\", %s, %s, %s, %s}," % (
                prefix, SLOT_NAMES[s["slot"]], s["group"], _f(s["x"]), _f(s["y"]), _f(s["w"]), _f(s["h"]),
                _f(s["z0"]), _f(s["z1"]),
                _f(s["scale"]), _f(s["turn"]), s["group2"], _f(s["x2"]), _f(s["y2"]), _f(s["scale2"]),
                _f(s["turn2"])))
    lines += ["};", "", "/* " + ", ".join(PICKS) + " */",
              "static const struct Fit kFits[COSTUMES][PORT_PLAY_AS_COUNT] = {"]
    for c in COSTUMES:
        cells = ["{%d, %s, %s, %s, %s}" % (h, _f(sz), _f(x), _f(y), _f(dz)) for h, sz, x, y, dz in FITS[c]]
        lines.append("    {" + ", ".join(cells) + "}, /* " + c + " */")
    lines += ["};", ""]
    return "\n".join(lines), rows


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--disc")
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--report", action="store_true")
    a = ap.parse_args(argv)
    for c in COSTUMES:
        if len(FITS[c]) != len(PICKS):
            raise SystemExit("gen_costume_fit: %s has %d fits, not %d" % (c, len(FITS[c]), len(PICKS)))
    text, rows = generate(a.disc or _default_disc_dir())
    if a.report:
        print("%-12s %-9s %-10s %7s %7s %6s %6s %5s %6s %6s  %-14s %7s %7s" % (
            "model", "slot", "group", "x", "y", "w", "h", "scale", "turn", "worst", "else", "x", "y"))
        for prefix, slots in rows:
            for s in slots:
                print("%-12s %-9s %-10s %7.2f %7.2f %6.2f %6.2f %5.2f %6.1f %6.2f  %-14s %7.2f %7.2f" % (
                    prefix, SLOT_NAMES[s["slot"]], s["group"], s["x"], s["y"], s["w"], s["h"], s["scale"],
                    s["turn"], s["worst"], s["group2"], s["x2"], s["y2"]))
        return 0
    old = open(OUT, encoding="utf-8", newline="").read().replace("\r\n", "\n") if os.path.exists(OUT) else None
    if a.check:
        if old != text:
            print("gen_costume_fit: %s differs from what it writes (run it)" % os.path.relpath(OUT, REPO))
            return 1
        print("gen_costume_fit: as written")
        return 0
    if old != text:
        open(OUT, "w", encoding="utf-8", newline="\n").write(text)
    print("gen_costume_fit: %d slots, %d costumes x %d picks" % (sum(len(s) for _p, s in rows), len(COSTUMES),
                                                               len(PICKS)))
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
