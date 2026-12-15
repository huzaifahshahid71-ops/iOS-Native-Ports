#!/usr/bin/env python3
"""Character packs (docs/CHARACTER_PACKS.md): the template, and a pack's checks before you share it.

A character pack is a Play as look made by players: a folder (or a zip of it) in the mods folder holding
character.txt, a model in the game's own format (a/<model>) with its texture file (a/<texture>-), and
optionally faces/ and tabs/. Paper Cut ships this tool, the format and the template, and no character art.

  char_pack.py template OUT [--base PARTNER]
      writes the template pack into OUT: a plain paper cut-out (a card body and a round card head, our own
      placeholder shapes and colours, nothing from any game), a handful of Mario's animations of its own
      (stand, idle, walk, run, jump, talk, hurt), faces, and a character.txt that says what each line does.
      Everything else it lacks plays as its base (Mario's model, by default). With --base and a partner
      (goombella, koops, flurrie, yoshi, vivian, bobbery or mowz): a partner's pack instead, worn from that
      partner's Skin row in the Wardrobe, its animations under the partner's names without their prefix
      (S_1, W_1, ...: the partner's own lengths), the rest played from the nearest it has.
  char_pack.py check DIR
      the checks the game makes when it loads the pack (src/driver/animdrv.c's reads; the C side is
      port/src/common/char_pack_pc.c), with the same plain messages; then its animation count
      (anim_parity.py pack). Exit 1 if the game would refuse it.
  char_pack.py zip DIR OUT.zip
      the pack zipped, ready to share (the full game reads zips; unzip it for the headless test build)

Building a pack's model: export a model of your own making with tools/port/character_tool.py (or make one
the way `template` does), animate it under Mario's animation names (M_S_1, M_W_1, ...; "<name>@b" for a
battle one), and pack it with `character_tool.py pack`. Names and lengths: anim_parity.py report.
"""
import argparse
import math
import os
import struct
import sys
import zipfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

import ttyd_anim as T  # noqa: E402
import ttyd_tpl  # noqa: E402

FORMAT = 1
MODEL = "cutout"

# ------------------------------------------------------------ the template ----

PAPER = (244, 238, 222, 255)    # a cream card
EDGE = (92, 84, 74, 255)        # its cut edge
ACCENT = (196, 80, 64, 255)     # a red band, so front and turn read
CLEAR = (0, 0, 0, 0)
TEX_W, TEX_H = 64, 128          # one atlas: the head on top, the body below


def _atlas():
    """the template's one picture: a round head (top 64x64) and a rounded body card (bottom), drawn here"""
    rows = [[CLEAR] * TEX_W for _ in range(TEX_H)]
    for y in range(64):
        for x in range(64):
            d = math.hypot(x - 31.5, y - 31.5)
            if d <= 29:
                rows[y][x] = EDGE if d > 26 else PAPER
    for y in range(64, 128):
        for x in range(64):
            lx, ly = x - 4, y - 66
            inside = 0 <= lx < 56 and 0 <= ly < 60
            if not inside:
                continue
            # rounded corners
            cx = min(lx, 55 - lx)
            cy = min(ly, 59 - ly)
            if cx < 8 and cy < 8 and math.hypot(8 - cx, 8 - cy) > 8:
                continue
            edge = cx < 3 or cy < 3 or (cx < 8 and cy < 8 and math.hypot(8 - cx, 8 - cy) > 5)
            rows[y][x] = EDGE if edge else (ACCENT if 22 <= ly < 30 else PAPER)
    return rows


def _face(size, ring):
    """a face icon: the round card head, ring: its edge's width"""
    rows = [[CLEAR] * size for _ in range(size)]
    c = (size - 1) / 2
    for y in range(size):
        for x in range(size):
            d = math.hypot(x - c, y - c)
            if d <= c - 1:
                rows[y][x] = EDGE if d > c - 1 - ring else PAPER
    return rows


def _tpl(rows, fmt=6):
    n = 1
    data = bytearray(0xC + 8 * n + 0x24 * n)
    struct.pack_into(">III", data, 0, ttyd_tpl.MAGIC, n, 0xC)
    hoff = 0xC + 8 * n
    struct.pack_into(">II", data, 0xC, hoff, 0)
    data.extend(b"\0" * (-len(data) % 32))
    struct.pack_into(">HHII", data, hoff, len(rows), len(rows[0]), fmt, len(data))
    struct.pack_into(">II", data, hoff + 0xC, 0, 0)  # (wrap: clamp)
    struct.pack_into(">II", data, hoff + 0x14, 1, 1)  # (filters: linear)
    data.extend(ttyd_tpl.encode(rows, fmt))
    return bytes(data)


# the planes: (name, x0, y0, x1, y1 in model units; u0, v0, u1, v1 in the atlas)
PLANES = [
    ("body", -7.0, 0.0, 7.0, 15.0, 0.0, 1.0, 1.0, 0.5),
    ("head", -6.0, 13.0, 6.0, 25.0, 0.0, 0.5, 1.0, 0.0),
]
BODY, HEAD = 0, 1


def template_model(anims):
    """the cut-out: its two card planes under a root, each its own part, every table the game reads filled in"""
    p = T.PoseFile()
    p.set_names(MODEL, MODEL)
    for name, _s, _c in T.TABLES:
        p.tables[name] = []
    t = p.tables
    t["nrm"].append(struct.pack(">3f", 0.0, 0.0, 1.0))  # (both face the camera: the game turns paper)
    for gi, (name, x0, y0, x1, y1, u0, v0, u1, v1) in enumerate(PLANES):
        shape = bytearray(0xA8)
        shape[0:64] = T._pad_name("pPlane_" + name, 64)
        pos0, tex0, clr0 = len(t["pos"]), len(t["texVtx"]), len(t["clr"])
        struct.pack_into(">26i", shape, 0x40, pos0, 4, 0, 1, clr0, 4, tex0, 4, *([tex0, 0] * 7),
                         gi, 1, 0, 3)  # (cull mode 3: both sides drawn; animdrv.c's table makes 0 GX_CULL_BACK,
                                       #  which culled the whole cut-out: Mario invisible, his shadow alone)
        t["shapes"].append(bytes(shape))
        first = len(t["posIdx"])
        t["drawCalls"].append(struct.pack(">2i", first, 4))
        for x, y, u, v in ((x0, y0, u0, v0), (x1, y0, u1, v0), (x1, y1, u1, v1), (x0, y1, u0, v1)):
            t["pos"].append(struct.pack(">3f", x, y, 0.0))
            t["texVtx"].append(struct.pack(">2f", u, v))
            t["clr"].append(b"\xff\xff\xff\xff")
        for k in range(4):
            t["posIdx"].append(struct.pack(">I", k))
            t["nrmIdx"].append(struct.pack(">I", 0))
            t["clrIdx"].append(struct.pack(">I", k))
            t["texIdx0"].append(struct.pack(">I", k))
        dr = bytearray(0x6C)
        struct.pack_into(">i4xi4x8i", dr, 0, 1, 0, 0, -1, -1, -1, -1, -1, -1, -1)
        struct.pack_into(">2i11i", dr, 0x38, gi, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
        # (each draw's indices start at its own: the draw call's first is the index tables' entry)
        struct.pack_into(">i", dr, 0x38, gi)
        t["draws"].append(bytes(dr))
        t["vis"].append(b"\x01")
        t["node"] += [struct.pack(">f", v) for v in [0.0] * 3 + [1.0] * 3 + [0.0] * 18]
    t["texAnim"].append(struct.pack(">B3x5f", 0, 0.0, 0.0, 1.0, 1.0, 0.0))
    t["texData"].append(struct.pack(">2i", 0, 0))
    b = bytearray(0x40)
    struct.pack_into(">Ii", b, 4, 0, 0)
    t["texBinds"].append(bytes(b))
    # the root
    t["vis"].append(b"\x01")
    t["node"] += [struct.pack(">f", v) for v in [0.0] * 3 + [1.0] * 3 + [0.0] * 18]
    n = len(PLANES)
    for gi, plane in enumerate(PLANES):
        g = bytearray(0x58)
        g[0:64] = T._pad_name(plane[0], 64)
        struct.pack_into(">6i", g, 0x40, gi + 1 if gi + 1 < n else -1, -1, gi, gi, gi * 24, 0)
        t["groups"].append(bytes(g))
    root = bytearray(0x58)
    root[0:64] = T._pad_name("root", 64)
    struct.pack_into(">6i", root, 0x40, -1, 0, -1, n, n * 24, 0)
    t["groups"].append(bytes(root))
    # flags: the draw passes it has shapes in (bit 0 the opaque one, as every disc model's 0x1); 0 skipped every
    # pass (animdrv.c animPoseDrawMtx), and the cut-out was never drawn, Mario's shadow alone in his place
    struct.pack_into(">I", p.header, 0xC4, 1)
    struct.pack_into(">6f", p.header, 0xD0, -7.0, 0.0, -1.0, 7.0, 25.0, 1.0)
    struct.pack_into(">ii", p.header, 0xC8, 8, 25)
    p.anims = list(anims)
    return p


def _mario_timing():
    """{name: (loop, end)} of Mario's field and battle animations (anim_parity_set.py: names and lengths)"""
    import anim_parity_set as S
    out = {}
    for f in ("a_mario", "a_mario_r", "e_mario", "b_mario"):
        for n, lp, e in S.FILES[f]:
            out.setdefault(n, (lp, e))
    return out


def _anim(name, timing, moves):
    """an animation of Mario's name, his length and loop: moves {(part, field): [(frame share, value), ...]}
    as the part's value at those shares of his length (0..1), eased"""
    loop, end = timing[name]
    end = max(float(end), 1.0)
    a = T.Anim(name)
    a.exact = False
    a.loop_info = [(1 if loop else 0, 0.0, end)]
    a.value_keys = [(0.0, 0)]
    times = sorted({0.0} | {round(s * end, 3) for track in moves.values() for s, _v in track})
    last = {k: 0 for k in moves}
    for tm in times:
        key = T.Key(tm)
        for (part, field), track in moves.items():
            # the value at this time: the track's, held between its points
            v = 0.0
            for s, val in track:
                if round(s * end, 3) <= tm:
                    v = val
            n = int(round(v * 16)) - last[(part, field)]
            if n:
                key.node[part * T.NODE_SIZE + T.NODE_FIELDS.index(field)] = T.NodeKey(n)
                last[(part, field)] += n
        a.keys.append(key)
    return a


def template_anims():
    tm = _mario_timing()
    bob = [(0.0, 0.0), (0.5, 0.5), (1.0, 0.0)]
    sway = [(0.0, -6.0), (0.5, 6.0), (1.0, -6.0)]
    return [
        _anim("M_S_1", tm, {(HEAD, "ty"): bob}),
        _anim("M_Z_1", tm, {(HEAD, "r1z"): [(0.0, 0.0), (0.5, 8.0), (1.0, 0.0)]}),
        _anim("M_W_1", tm, {(BODY, "r1z"): sway, (HEAD, "r1z"): sway, (HEAD, "ty"): bob}),
        _anim("M_R_1", tm, {(BODY, "r1z"): [(0.0, -12.0), (0.5, 12.0), (1.0, -12.0)],
                            (HEAD, "ty"): [(0.0, 0.0), (0.5, 1.0), (1.0, 0.0)]}),
        _anim("M_J_1A", tm, {(BODY, "sy"): [(0.0, 0.0), (1.0, 0.15)]}),
        _anim("M_J_1B", tm, {(BODY, "sy"): [(0.0, 0.1), (1.0, 0.0)]}),
        _anim("M_I_2", tm, {(HEAD, "r1x"): [(0.0, 0.0), (0.25, 10.0), (0.5, 0.0), (0.75, 10.0), (1.0, 0.0)]}),
        _anim("M_D_1", tm, {(BODY, "r1z"): [(0.0, 0.0), (0.3, -20.0), (1.0, 0.0)]}),
    ]


PARTNER_BASES = ("goombella", "koops", "flurrie", "yoshi", "vivian", "bobbery", "mowz")


def partner_template_anims(base):
    """the template's moves for a partner's pack, under the partner's names without the prefix, the partner's
    lengths and loops (anim_parity_set.py)"""
    import anim_parity as AP
    files, _only = AP.disc_set()
    f = {b: fl for _p, b, fl in AP.PARTNER_FILES}[base]
    tm = {}
    for n, le in files[f].items():
        tm.setdefault(n.split("_", 1)[1] if n.count("_") >= 2 else n, le)  # (Bobbery's have no prefix)
    bob = [(0.0, 0.0), (0.5, 0.5), (1.0, 0.0)]
    sway = [(0.0, -6.0), (0.5, 6.0), (1.0, -6.0)]
    moves = {
        "S_1": {(HEAD, "ty"): bob},
        "Z_1": {(HEAD, "r1z"): [(0.0, 0.0), (0.5, 8.0), (1.0, 0.0)]},
        "W_1": {(BODY, "r1z"): sway, (HEAD, "r1z"): sway, (HEAD, "ty"): bob},
        "R_1": {(BODY, "r1z"): [(0.0, -12.0), (0.5, 12.0), (1.0, -12.0)], (HEAD, "ty"): [(0.0, 0.0), (0.5, 1.0), (1.0, 0.0)]},
        "J_1A": {(BODY, "sy"): [(0.0, 0.0), (1.0, 0.15)]},
        "J_1B": {(BODY, "sy"): [(0.0, 0.1), (1.0, 0.0)]},
        "T_1": {(HEAD, "r1x"): [(0.0, 0.0), (0.25, 10.0), (0.5, 0.0), (0.75, 10.0), (1.0, 0.0)]},
        "D_1": {(BODY, "r1z"): [(0.0, 0.0), (0.3, -20.0), (1.0, 0.0)]},
    }
    return [_anim(n, tm, mv) for n, mv in moves.items() if n in tm]


PARTNER_MANIFEST = """# A Paper Cut character pack for a partner (docs/CHARACTER_PACKS.md, A partner's pack). This one is the
# empty template: a paper cut-out made of plain shapes, to start your own from. Keep the format line; give it
# your own id and name. It is worn from the partner's Skin row in the Wardrobe (Start menu, Mario tab).
format=1
id=example.cutout_%(base)s
name=Cut-out
name.de=Ausschnitt
name.fr=Découpage
name.es=Recorte
name.it=Ritaglio
name.ja=カットアウト
author=Paper Cut template
version=1.0
# the partner it dresses: goombella, koops, flurrie, yoshi, vivian, bobbery or mowz
base=%(base)s
# its model: a/cutout and the texture file it names (a/cutout-)
model=cutout
# its size on top of the partner's height
scale=1.0
# its animations are named as the partner's, with or without their prefix (%(example)s or %(bare)s); where it has
# none of a name, a stand-in of the model's own (else the nearest it has: W_2 plays W_1, and so on):
standin.%(standin)s=S_1
"""


MANIFEST = """# A Paper Cut character pack (docs/CHARACTER_PACKS.md). This one is the empty template: a paper cut-out
# made of plain shapes, to start your own from. Keep the format line; give it your own id and name.
format=1
id=example.cutout
name=Cut-out
name.de=Ausschnitt
name.fr=Découpage
name.es=Recorte
name.it=Ritaglio
name.ja=カットアウト
author=Paper Cut template
version=1.0
# the built-in pick it plays as, and takes what it lacks from: mario, luigi, peach or bowser
base=mario
# its model: a/cutout and the texture file it names (a/cutout-); a back view would be back=<model>
model=cutout
scale=1.0
menu_scale=1.0
pronouns=he
# where a move of Mario's has no animation of the same name in the model, a stand-in of the model's own
# (else its base's model plays it):
standin.M_J_1C=M_J_1B
standin.M_I_3=M_I_2
# plain moves: with plain.stand set, the pack never falls back to its base, playing the nearest of these
# (idle, stand, walk, run, talk, up, down, hurt, attack) instead
#plain.stand=M_S_1
# its sounds and voice, from the game's own (the player's disc): none are shipped with a pack
#sound.step_l=SFX_MARIO_MOVE1L
#voice.SFX_VOICE_MARIO_SURPRISED1=SFX_VOICE_MARIO_SURPRISED1
#voice_pitch=0
"""


def cmd_template(a):
    out = a.out
    base = getattr(a, "base", None) or "mario"
    if base != "mario" and base not in PARTNER_BASES:
        print("char_pack: --base is a partner: %s" % ", ".join(PARTNER_BASES))
        return 1
    os.makedirs(os.path.join(out, "a"), exist_ok=True)
    os.makedirs(os.path.join(out, "faces"), exist_ok=True)
    partner = base in PARTNER_BASES
    model = template_model(partner_template_anims(base) if partner else template_anims()).build()
    open(os.path.join(out, "a", MODEL), "wb").write(model)
    open(os.path.join(out, "a", MODEL + "-"), "wb").write(_tpl(_atlas()))
    with open(os.path.join(out, "character.txt"), "w", encoding="utf-8", newline="\n") as f:
        if partner:
            import anim_parity as AP
            files, _only = AP.disc_set()
            fl = {b: x for _p, b, x in AP.PARTNER_FILES}[base]
            names = list(files[fl])
            bare = lambda n: n.split("_", 1)[1] if n.count("_") >= 2 else n  # noqa: E731
            walk = next(n for n in names if bare(n) == "W_1")
            mine = {an.name for an in partner_template_anims(base)}
            f.write(PARTNER_MANIFEST % {"base": base, "example": walk, "bare": bare(walk),
                                        "standin": next(n for n in names if bare(n) not in mine)})
        else:
            f.write(MANIFEST)
    if partner:
        # (a partner's pack: its HP face on the status bar and the menus' lists alone)
        ttyd_tpl.write_png(os.path.join(out, "faces", "hud.png"), _face(52, 4))
        print("char_pack: the template is in %s (dresses %s)" % (out, base))
        return cmd_check(argparse.Namespace(dir=out))
    ttyd_tpl.write_png(os.path.join(out, "faces", "hud.png"), _face(52, 4))
    ttyd_tpl.write_png(os.path.join(out, "faces", "head.png"), _face(40, 3))
    ttyd_tpl.write_png(os.path.join(out, "faces", "emblem.png"), _face(40, 3))
    print("char_pack: the template is in %s" % out)
    return cmd_check(argparse.Namespace(dir=out))


# ----------------------------------------------------------------- checks ----

def be32(d, o):
    return struct.unpack_from(">I", d, o)[0]


def check_tpl(d):
    """(images, None) or (0, why): char_pack_pc.c portCharPackCheckTpl's checks"""
    if len(d) < 12 or be32(d, 0) != ttyd_tpl.MAGIC:
        return 0, "the texture file isn't a TPL"
    n = be32(d, 4)
    if n == 0 or n > 1024 or be32(d, 8) != 0xC or 12 + 8 * n > len(d):
        return 0, "the texture file's list of pictures is wrong"
    for i in range(n):
        h = be32(d, 12 + 8 * i)
        if h % 4 or h + 0x24 > len(d):
            return 0, "picture %d's header is outside the file" % i
        ht, w, fmt, data = struct.unpack_from(">HHII", d, h)
        if not (0 < w <= 1024 and 0 < ht <= 1024) or fmt not in (0, 1, 2, 3, 4, 5, 6, 8, 9, 14):
            return 0, "picture %d has a size, format or setting packs can't use" % i
        if data % 32 or data + ttyd_tpl.data_size(w, ht, fmt) > len(d):
            return 0, "picture %d's pixels are outside the file" % i
    return n, None


def check_model(d, images):
    """None, or why the game would refuse the model: the main checks of char_pack_pc.c (the game's own run
    is the whole of them: `check` is a quick look before that)"""
    if len(d) < T.HEADER_SIZE:
        return "the model file is too small"
    try:
        p = T.PoseFile.parse(d)
    except Exception as e:  # (a model the game's format reader can't read back)
        return "the model can't be read (%s)" % e
    if not p.anims:
        return "the model has no animations"
    groups = p.groups()
    if not groups:
        return "the model has no parts"
    for i, g in enumerate(groups):
        if not (-1 <= g.brother < len(groups) and -1 <= g.child < len(groups) and -1 <= g.shape < len(p.tables["shapes"])
                and 0 <= g.vis < len(p.tables["vis"]) and 0 <= g.node and g.node + 24 <= len(p.tables["node"])):
            return "the model's part %d is wrong" % i
    for i, r in enumerate(p.tables["texBinds"]):
        if be32(r, 4) >= images:
            return "the model names picture %d, past the texture file's %d" % (be32(r, 4), images)
    # one tree from the root (the last part), each part once
    seen, todo = set(), [len(groups) - 1]
    while todo:
        g = todo.pop()
        while g != -1:
            if g in seen:
                return "the model's parts don't make one tree"
            seen.add(g)
            if groups[g].child != -1:
                todo.append(groups[g].child)
            g = groups[g].brother
    sizes = {"node": len(p.tables["node"]), "pos": len(p.tables["pos"]), "nrm": len(p.tables["nrm"]),
             "vis": len(p.tables["vis"])}
    for a in p.anims:
        if not a.keys or a.keys[0].time > a.start or not a.value_keys:
            return "animation %s has no keys at its start" % a.name
        for k, key in enumerate(a.keys):
            for what in ("node", "pos", "nrm", "vis"):
                if any(i >= sizes[what] for i in getattr(key, what)):
                    return "animation %s: key %d changes something the model doesn't have" % (a.name, k)
    return None


def cmd_check(a):
    d = a.dir
    path = os.path.join(d, "character.txt")
    if not os.path.isfile(path):
        print("char_pack: %s has no character.txt" % d)
        return 1
    import anim_parity as AP
    man = AP.read_manifest(path)
    bad = []
    for k in ("format", "id", "name", "base", "model"):
        if not man.get(k):
            bad.append("character.txt needs %s" % k)
    if man.get("format") and man["format"] != str(FORMAT):
        bad.append("format is %s; this Paper Cut reads %d" % (man["format"], FORMAT))
    if man.get("base") and man["base"] not in ("mario", "luigi", "peach", "bowser") + PARTNER_BASES:
        bad.append("base is mario, luigi, peach or bowser, or a partner: " + ", ".join(PARTNER_BASES))
    if man.get("base") in PARTNER_BASES:
        # (Play as's own keys: the game refuses them in a partner's pack)
        for key in [k for k in man if not k.startswith("_")]:
            if (key in ("back", "front_only", "breath_up", "pronouns", "text", "menu_scale") or
                    key.startswith(("plain.", "plain_back.", "sound.", "voice"))):
                bad.append("a partner's pack has no %s (Play as packs only)" % key)
    for key in ("model", "back"):
        if not man.get(key):
            continue
        mp = os.path.join(d, "a", man[key])
        if not os.path.isfile(mp):
            bad.append("it has no a/%s" % man[key])
            continue
        md = open(mp, "rb").read()
        tex = md[0x44:0x84].split(b"\0")[0].decode("latin-1")
        tp = os.path.join(d, "a", tex + "-")
        if not os.path.isfile(tp):
            bad.append("it has no a/%s-, a/%s's texture file" % (tex, man[key]))
            continue
        images, why = check_tpl(open(tp, "rb").read())
        why = why or check_model(md, images)
        if why:
            bad.append("a/%s: %s" % (man[key], why))
    for b in bad:
        print("char_pack: refused: %s" % b)
    if bad:
        return 1
    print("char_pack: %s reads (the game checks it whole as it loads: look for '[charpack]' in its log)" % man["id"])
    return AP.cmd_pack(argparse.Namespace(dir=d, strict=False, list=False))


def cmd_zip(a):
    with zipfile.ZipFile(a.out, "w", zipfile.ZIP_DEFLATED) as z:
        top = os.path.basename(os.path.normpath(a.dir))
        for root, _dirs, files in os.walk(a.dir):
            for f in sorted(files):
                full = os.path.join(root, f)
                z.write(full, os.path.join(top, os.path.relpath(full, a.dir)).replace(os.sep, "/"))
    print("char_pack: %s written" % a.out)
    return 0


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    t = sub.add_parser("template")
    t.add_argument("out")
    t.add_argument("--base", default="mario", help="a partner's pack: goombella, koops, flurrie, yoshi, vivian, "
                   "bobbery or mowz")
    c = sub.add_parser("check")
    c.add_argument("dir")
    z = sub.add_parser("zip")
    z.add_argument("dir")
    z.add_argument("out")
    a = ap.parse_args(argv)
    return {"template": cmd_template, "check": cmd_check, "zip": cmd_zip}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
