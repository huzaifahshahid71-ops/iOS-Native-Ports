#!/usr/bin/env python3
"""Animations made by others for the Paper Mario 64 partners' TTYD models (the setting "TTYD look"): the numbers of
their animations only, applied at startup to the model the game makes from the player's own disc
(port/src/common/pm64_models_pc.c), in place of our animations of the same name; ours stay for every other.

Someone who edits a partner's model the game made (a/c_kurio_pc .. a/c_resaresa_pc, its rows PF00.., PB00.. and the
base animations Z_1, S_1, ...) sends the model file and its textures. This tool takes out of it what is animation
and nothing else: each animation's loop, keyframe times and its keys' node values (the joints' places, turns and
sizes as the format stores them), group visibility and texture-slot switches. Their texture pixels are never taken. A texture switch is kept as a switch to one
of the model's images (by its index). Images past the disc's (their new faces) are made on the player's device:
from the disc by port/assets/luigi/art/recipes/pm64_faces.recipe, or community-made drawings and lines
(port/assets/luigi/art/pm64/community/); the file's "textures" says how many images the model has, which image each
texture bind shows (their binds, each named as one of the disc's) and the slots' first binds, and keeps the few card
corners they moved to fit a bigger image ("pos": numbers only). A switch to an image the model can't have is left at
the slot's own image and listed in the file's "_lost". A change of the model's group tree (which joint a part hangs
from) is kept as names. Vertex morphs are refused.

  pm64_community_anims.py extract NAME MODEL_PC [TEXTURES] [--disc DISC]
        port/assets/luigi/pm64_<name>_anims.json from their model file: every animation that differs from the one
        the game makes (needs the disc and the Paper Mario 64 ROM, as pm64_poses.py does), then the .inc. Prints
        what else differs (geometry, textures), which isn't taken. TEXTURES (their a/<model>- file): its images
        are compared with the disc's (none is taken either way).
  pm64_community_anims.py cinc
        port/src/common/pm64_community_anims.inc from every pm64_<name>_anims.json (the game's tables)
  pm64_community_anims.py check NAME [MODEL_PC] [--disc DISC] [--out FILE]
        the model as the game makes it with the file applied (Python, the same steps as the C), checked
        (ttyd_anim.check_model); with MODEL_PC, compared animation by animation with it (bytes; texture switches
        to images the disc lacks aside). --out writes the made model (outside the repository: the disc's bytes).

The file: {"_help", "partner", "model", "groups": {group: {"brother": name|null, "child": name|null}},
"anims": {name: {"loop": [[loop, start, end], ...], "bbox": [6 floats], "values": [[t, v], ...],
"keys": [{"t": time, "node": [[step, value, tan_a, tan_b], ...], "vis": [[step, add], ...],
"tex": [[slot step, bind add, pad, s offset, t offset], ...]}], "vis_pad": [a, b] (optional),
"ptrs": {section: offset} (optional: an empty section's pointer as their file holds it)}},
"textures": {"images": count, "tex_data": [each slot's first bind], "tex_binds": [[image, the disc's bind it is
named as], ...], "pos": [[index, x, y, z], ...]} (optional), "_lost": [...]}.
The keys are the format's own records (ttyd_anim.py), so the game writes each animation byte for byte as theirs.
"""
import argparse
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)

import ttyd_anim as T  # noqa: E402

PARTNERS = {
    "goombario": (1, "c_kurio", "Goombario"),
    "kooper": (2, "c_kameki", "Kooper"),
    "bombette": (3, "c_pinky", "Bombette"),
    "parakarry": (4, "c_paretta", "Parakarry"),
    "watt": (5, "c_akarin", "Watt"),
    "sushie": (6, "c_opuku", "Sushie"),
    "lakilester": (7, "c_pokopi", "Lakilester"),
    "bow": (8, "c_resaresa", "Bow"),
}
CREDIT = {n: "community-made" for n in PARTNERS}
INC = os.path.join(REPO, "port", "src", "common", "pm64_community_anims.inc")
T_TEXDATA, T_TEXANIM, T_TEXBINDS, T_GROUPS = 18, 17, 19, 23  # (TABLES indices)
SECTIONS = ("loop", "key", "pos", "nrm", "tex", "vis", "node", "val")


def json_path(name):
    return os.path.join(REPO, "port", "assets", "luigi", "pm64_%s_anims.json" % name)


def _align4(n):
    return (n + 3) & ~3


# ------------------------------------------------------------ the files, raw ----

def tables(data):
    """(counts, ptrs, {table name: [records]}, [(anim name, name field, AnimData offset)]) of a model file"""
    counts = struct.unpack_from(">25I", data, 0xE8)
    ptrs = struct.unpack_from(">25I", data, 0x14C)
    tabs = {}
    for i, (name, size, ci) in enumerate(T.TABLES):
        tabs[name] = [bytes(data[ptrs[i] + j * size:ptrs[i] + (j + 1) * size]) for j in range(counts[ci])]
    anims = []
    for j in range(counts[24]):
        rec = data[ptrs[24] + j * 0x40:ptrs[24] + (j + 1) * 0x40]
        anims.append((T._cstr(rec[:0x3C]), bytes(rec[:0x3C]), struct.unpack_from(">I", rec, 0x3C)[0]))
    return counts, ptrs, tabs, anims


def anim_blob(data, off):
    return bytes(data[off:off + struct.unpack_from(">I", data, off)[0]])


def read_anim(d):
    """an AnimData's records as numbers (the file's "anims" entry); ValueError on what it can't take"""
    h = struct.unpack_from(">9I8I6f", d, 0)
    n_loop, n_key, n_pos, n_nrm, n_tex, n_vis, n_node, n_val = h[1:9]
    p = h[9:17]
    if p[0] != T.ANIM_HEADER_SIZE:
        raise ValueError("an older animation header (0x%X)" % p[0])
    if n_pos or n_nrm:
        raise ValueError("vertex morphs (%d vertices, %d normals): geometry, not taken" % (n_pos, n_nrm))
    a = {"loop": [list(struct.unpack_from(">iff", d, p[0] + 12 * i)) for i in range(n_loop)],
         "bbox": list(h[17:23]),
         "values": [list(struct.unpack_from(">fi", d, p[7] + 8 * i)) for i in range(n_val)],
         "keys": []}
    for k in range(n_key):
        kf = struct.unpack_from(">f10i", d, p[1] + 0x2C * k)
        if kf[2] or kf[4]:
            raise ValueError("vertex morphs: geometry, not taken")
        a["keys"].append({
            "t": kf[0],
            "node": [list(struct.unpack_from(">Bbbb", d, p[6] + 4 * j)) for j in range(kf[9], kf[9] + kf[10])],
            "vis": [list(struct.unpack_from(">Bb", d, p[5] + 2 * j)) for j in range(kf[7], kf[7] + kf[8])],
            "tex": [list(struct.unpack_from(">BBHff", d, p[4] + 12 * j)) for j in range(kf[5], kf[5] + kf[6])],
        })
        # (each key's records follow the last's in each section: the layout write_anim gives)
    if n_vis % 2:
        a["vis_pad"] = list(d[p[5] + 2 * n_vis:p[5] + 2 * n_vis + 2])
    natural = _offsets(a)[1]
    counts = (n_loop, n_key, n_pos, n_nrm, n_tex, n_vis, n_node, n_val)
    ptrs = {str(i): p[i] for i in range(8) if counts[i] == 0 and p[i] != natural[i]}
    if ptrs:
        a["ptrs"] = ptrs
    if write_anim(a) != bytes(d):
        raise ValueError("its records aren't laid out as the format's writer lays them")
    return a


def _offsets(a):
    """(size, section offsets, counts) of write_anim's layout"""
    nk = len(a["keys"])
    n_tex = sum(len(k["tex"]) for k in a["keys"])
    n_vis = sum(len(k["vis"]) for k in a["keys"])
    n_node = sum(len(k["node"]) for k in a["keys"])
    at = T.ANIM_HEADER_SIZE
    offs = [at]
    at += 12 * len(a["loop"])
    offs.append(at)
    at += 0x2C * nk
    at = _align4(at)
    offs.append(at)  # pos
    offs.append(at)  # nrm
    offs.append(at)  # tex
    at += 12 * n_tex
    at = _align4(at)
    offs.append(at)  # vis
    at += 2 * n_vis + (2 if n_vis % 2 and len(a.get("vis_pad") or ()) == 2 else 0)
    at = _align4(at)
    offs.append(at)  # node
    at += 4 * n_node
    at = _align4(at)
    offs.append(at)  # values
    at += 8 * len(a["values"])
    counts = [len(a["loop"]), nk, 0, 0, n_tex, n_vis, n_node, len(a["values"])]
    return at, offs, counts


def write_anim(a):
    """the AnimData of an "anims" entry (ttyd_anim.Anim.build's layout; pm64_models_pc.c commWrite the same)"""
    size, offs, counts = _offsets(a)
    out = bytearray(size)
    ptrs = list(offs)
    for i, v in (a.get("ptrs") or {}).items():
        ptrs[int(i)] = v
    struct.pack_into(">9I8I6f", out, 0, size, *counts, *ptrs, *a["bbox"])
    for i, l in enumerate(a["loop"]):
        struct.pack_into(">iff", out, offs[0] + 12 * i, *l)
    nt = nv = nn = 0
    for k, key in enumerate(a["keys"]):
        struct.pack_into(">f10i", out, offs[1] + 0x2C * k, key["t"], 0, 0, 0, 0, nt, len(key["tex"]), nv,
                         len(key["vis"]), nn, len(key["node"]))
        for r in key["tex"]:
            struct.pack_into(">BBHff", out, offs[4] + 12 * nt, *r)
            nt += 1
        for r in key["vis"]:
            struct.pack_into(">Bb", out, offs[5] + 2 * nv, *r)
            nv += 1
        for r in key["node"]:
            struct.pack_into(">Bbbb", out, offs[6] + 4 * nn, *r)
            nn += 1
    if nv % 2 and len(a.get("vis_pad") or ()) == 2:
        out[offs[5] + 2 * nv:offs[5] + 2 * nv + 2] = bytes(a["vis_pad"])
    for i, v in enumerate(a["values"]):
        struct.pack_into(">fi", out, offs[7] + 8 * i, *v)
    return bytes(out)


def _rebuild_tables(model, tabs, entries):
    """rebuild a model's 24 tables in T.TABLES order after any table grew/shrank; anim pointers shifted."""
    counts, ptrs, _, _ = tables(model)
    old_end = ptrs[24]
    out = bytearray(model[:T.HEADER_SIZE])
    new_ptrs = [0] * 25
    for name, rsize, ci in T.TABLES:
        while len(out) % 4:
            out.append(0)
        new_ptrs[ci] = len(out)
        recs = tabs[name]
        struct.pack_into(">I", out, 0xE8 + 4 * ci, len(recs))
        out.extend(b"".join(recs))
    while len(out) % 4:
        out.append(0)
    new_end = len(out)
    new_ptrs[24] = new_end
    delta = new_end - old_end
    for i in range(25):
        struct.pack_into(">I", out, 0x14C + 4 * i, new_ptrs[i])
    tail = bytearray(model[old_end:])
    for j in range(counts[24]):
        q = struct.unpack_from(">I", tail, 0x40 * j + 0x3C)[0]
        if q >= old_end:
            struct.pack_into(">I", tail, 0x40 * j + 0x3C, q + delta)
    out.extend(tail)
    struct.pack_into(">I", out, 0, len(out))
    return bytes(out)


def apply_tables(model, doc):
    """the made model with the file's "parts", "node_edits", "vis_edits", and "textures" (pm64_models_pc.c commTables,
    step for step): added quad/joint parts before |locator1, node/vis rest edits, texture binds replaced, slots' first
    binds, moved corners, and its textures' file named as the model (a/<model>_pc)."""
    parts = doc.get("parts") or []
    node_edits = doc.get("node_edits") or []
    vis_edits = doc.get("vis_edits") or []
    tx = doc.get("textures")
    if not parts and not node_edits and not vis_edits and not tx:
        return model
    counts, ptrs, tabs, entries = tables(model)
    if parts:
        # Append 1 normal (0,0,1) and 1 white color (255,255,255,255) for new quads
        nrm_idx = len(tabs["nrm"])
        tabs["nrm"].append(struct.pack(">3f", 0.0, 0.0, 1.0))
        clr_idx = len(tabs["clr"])
        tabs["clr"].append(bytes([255, 255, 255, 255]))
        # Insert new groups right before the last group (|locator1)
        loc_group = tabs["groups"].pop()
        n_old_groups = len(tabs["groups"]) + 1  # |locator1 keeps vis=n_old_groups-1, node=(n_old_groups-1)*24
        for j, part in enumerate(parts):
            g_vis = n_old_groups + j
            g_node = g_vis * 24
            if part.get("has_shape"):
                s = len(tabs["shapes"])
                dc = len(tabs["drawCalls"])
                ta = len(tabs["texAnim"])
                td = len(tabs["texData"])
                dr = len(tabs["draws"])
                p0 = len(tabs["pos"])
                for xyz in part["pos"]:
                    tabs["pos"].append(struct.pack(">3f", *xyz))
                    tabs["posIdx"].append(struct.pack(">i", len(tabs["pos"]) - 1))
                    tabs["nrmIdx"].append(struct.pack(">i", nrm_idx))
                    tabs["clrIdx"].append(struct.pack(">i", clr_idx))
                    tabs["texIdx0"].append(struct.pack(">i", len(tabs["pos"]) - 1))
                for uv in part["uv"]:
                    tabs["texVtx"].append(struct.pack(">2f", *uv))
                tabs["drawCalls"].append(struct.pack(">2i", 0, 4))
                tabs["texAnim"].append(struct.pack(">3i2fi", 0, 0, 0, 1.0, 1.0, 0))
                tabs["texData"].append(struct.pack(">2i", part["tex_data"], 0))
                tabs["draws"].append(struct.pack(
                    ">12iI14i", 1, 1, 0, 0, ta, -1, -1, -1, -1, -1, -1, -1, 0xFFFFFF, -1,
                    dc, 1, p0, p0, p0, p0, 0, 0, 0, 0, 0, 0, 0))
                sh_rec = bytearray(0xA8)
                sh_rec[:64] = T._pad_name("Shape_" + part["name"], 64)
                struct.pack_into(">26i", sh_rec, 64, p0, 4, nrm_idx, 0, clr_idx, 0, p0, 4,
                                 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, dc, 1, 0, 3)
                tabs["shapes"].append(bytes(sh_rec))
            else:
                s = -1
            tabs["vis"].append(bytes([part["vis"] & 0xFF]))
            for v in part["node"]:
                tabs["node"].append(struct.pack(">f", v))
            gr = bytearray(0x58)
            gr[:64] = T._pad_name(part["name"], 64)
            struct.pack_into(">6i", gr, 0x40, -1, -1, s, g_vis, g_node, 0)
            tabs["groups"].append(bytes(gr))
        tabs["groups"].append(loc_group)
    for idx, val in node_edits:
        tabs["node"][idx] = struct.pack(">f", val)
    for idx, val in vis_edits:
        tabs["vis"][idx] = bytes([val & 0xFF])
    if tx:
        old = list(tabs["texBinds"])
        binds = []
        for img, like in tx["tex_binds"]:
            rec = bytearray(old[like])
            struct.pack_into(">I", rec, 4, img)
            binds.append(bytes(rec))
        tabs["texBinds"] = binds
        for slot, first in enumerate(tx["tex_data"]):
            rec = bytearray(tabs["texData"][slot])
            struct.pack_into(">i", rec, 0, first)
            tabs["texData"][slot] = bytes(rec)
        for idx, x, y, z in tx.get("pos", []):
            tabs["pos"][idx] = struct.pack(">3f", x, y, z)
    out = _rebuild_tables(model, tabs, entries)
    if tx:
        ba = bytearray(out)
        name = T._cstr(ba[0x44:0x84]) + "_pc"
        ba[0x44:0x84] = T._pad_name(name, 64)
        out = bytes(ba)
    return out


def apply(model, doc):
    """the made model (bytes) with the file's animations and group tree (pm64_models_pc.c commApply, step for
    step): its animations of those names replaced, any new ones after, the rest as they were"""
    model = apply_tables(model, doc)
    counts, ptrs, tabs, entries = tables(model)
    head = bytearray(model[:ptrs[24]])
    names = [g[:64].rstrip(b"\0").decode("latin-1") for g in tabs["groups"]]
    for gname, edit in (doc.get("groups") or {}).items():
        i = names.index(gname)
        at = ptrs[T_GROUPS] + 0x58 * i
        for field, off in (("brother", 0x40), ("child", 0x44)):
            if field in edit:
                struct.pack_into(">i", head, at + off, -1 if edit[field] is None else names.index(edit[field]))
    comm = doc["anims"]
    table_end = ptrs[24] + 0x40 * len(entries)
    rows = [(n, field, off) for n, field, off in entries]
    have = {n for n, _, _ in entries}
    rows += [(n, None, None) for n in comm if n not in have]
    out = head
    tab = len(out)
    out.extend(bytes(0x40 * len(rows)))
    out.extend(bytes(_align4(len(out)) - len(out)))
    struct.pack_into(">I", out, 0, len(out))
    struct.pack_into(">I", out, 0xE8 + 4 * 24, len(rows))
    written = {}
    for j, (n, field, off) in enumerate(rows):
        if n in comm:
            blob, at = write_anim(comm[n]), None
        elif off < table_end:
            blob, at = None, off  # (an entry into the model's own tables: kept)
        else:
            blob, at = anim_blob(model, off), written.get(off)
        if blob is not None and at is None:
            out.extend(bytes(_align4(len(out)) - len(out)))
            at = len(out)
            if n not in comm:
                written[off] = at
            out.extend(blob)
        rec = bytearray(0x40)
        if field is not None:
            rec[:0x3C] = field
        else:
            rec[:len(n)] = n.encode("latin-1")
        struct.pack_into(">I", rec, 0x3C, at)
        out[tab + 0x40 * j:tab + 0x40 * (j + 1)] = rec
    return bytes(out) + bytes(-len(out) % 32)


# ------------------------------------------------------------- the game's model ----

def made_model(name, disc_path=None):
    """the model as the game makes it from the disc before any file of this tool (pm64_poses.py bake's steps)"""
    import anim_recipe
    import pm64_poses as P
    p, model, _ = PARTNERS[name]
    disc = P.Disc(disc_path or P.default_disc())
    rows = P.c_rows()[p]
    motions = json.load(open(os.path.join(REPO, "port", "assets", "luigi", "pm64_%s_recipe.json" % name),
                             encoding="utf-8"))
    anim_recipe.LOADER = disc.read
    one = anim_recipe.make_pick(disc.read(model), motions, model + "_pc")
    doc = P.load(name)
    if doc is None:
        return one, disc
    rep = P.Report(name)
    info = P.check_doc(name, doc, rows, disc, rep)
    if rep.errors:
        raise SystemExit("%s: the poses don't check (pm64_poses.py check %s)" % (name, name))
    recipe, _ = P.recipe_of(doc, rows, info)
    return anim_recipe.make_pick(one, recipe, model + "_pc"), disc


def _tex_image(tabs, slot, idx):
    """the texture image (its index in the model's texture file) a texture slot shows at bind step idx"""
    bind = struct.unpack_from(">i", tabs["texData"][slot])[0] + idx
    if bind < 0 or bind >= len(tabs["texBinds"]):
        return None
    return struct.unpack_from(">I", tabs["texBinds"][bind], 4)[0]


_BLOCKS = {0: (8, 8, 4), 1: (8, 4, 8), 2: (8, 4, 8), 3: (4, 4, 16), 4: (4, 4, 16), 5: (4, 4, 16), 6: (4, 4, 32),
           8: (8, 8, 4), 9: (8, 4, 8), 10: (4, 4, 16), 14: (8, 8, 4)}


def tpl_raw(data):
    """[(w, h, format, the image's encoded bytes)] of a texture file (no decoding: for finding the same image)"""
    out = []
    magic, n, tab = struct.unpack_from(">III", data, 0)
    if magic != 0x0020AF30:
        return out
    for i in range(n):
        th = struct.unpack_from(">I", data, tab + 8 * i)[0]
        h, w, fmt, off = struct.unpack_from(">HHII", data, th)
        bw, bh, bpp = _BLOCKS.get(fmt, (4, 4, 32))
        size = ((w + bw - 1) // bw) * ((h + bh - 1) // bh) * bw * bh * bpp // 8
        out.append((w, h, fmt, bytes(data[off:off + size])))
    return out


def disc_images(disc, want):
    """{index in their file: "a/<file>- image N"} for their images that are another of the disc's texture files'
    images, byte for byte"""
    found = {}
    for name in sorted(disc.src.names()):
        if not name.endswith("-"):
            continue
        try:
            ims = tpl_raw(disc.src.read("a/" + name))
        except (struct.error, KeyError):
            continue
        for j, im in enumerate(ims):
            for i, w in want.items():
                if i not in found and im == w:
                    found[i] = "a/%s image %d" % (name, j)
    return found


def translate_tex(an, a, theirs, ours, lost, where=None):
    """their texture switches as switches to the same images on our model; one to an image no bind of the slot's
    shows on ours holds the slot's own image instead, listed in lost"""
    base = [r[0] for r in ours["texAnim"]]
    cur_t, cur_o = list(base), list(base)
    for key in a["keys"]:
        slot = 0
        for r in key["tex"]:
            slot += r[0]
            cur_t[slot] = (cur_t[slot] + r[1]) & 0xFF
            img = _tex_image(theirs, slot, cur_t[slot])
            want = None
            if img is not None:
                if _tex_image(ours, slot, cur_t[slot]) == img:
                    want = cur_t[slot]
                else:
                    for idx in range(256):
                        if _tex_image(ours, slot, idx) == img:
                            want = idx
                            break
            if want is None:
                want = base[slot]
                lost.append("%s at frame %g: texture slot %d to their image %s (%s)" % (
                    an, key["t"], slot, img, (where or {}).get(img) and "the disc's " + where[img] +
                    ", not in this model's textures" or "not the disc's"))
            r[1] = (want - cur_o[slot]) & 0xFF
            cur_o[slot] = want


def parts_of(tt, to):
    """added groups/quads inserted before |locator1, plus rest node/vis edits in the common prefix."""
    gn_t = [T._cstr(g[:64]) for g in tt["groups"]]
    gn_o = [T._cstr(g[:64]) for g in to["groups"]]
    parts = []
    if len(gn_t) > len(gn_o):
        if gn_t[:len(gn_o) - 1] != gn_o[:-1] or gn_t[-1] != gn_o[-1]:
            raise SystemExit("their groups aren't ours with new parts before %s (%s)" % (gn_o[-1], gn_t))
        for gi in range(len(gn_o) - 1, len(gn_t) - 1):
            g = tt["groups"][gi]
            _, _, sh, vi, nd = struct.unpack_from(">iiiii", g, 0x40)
            vis_val = tt["vis"][vi][0]
            node_vals = [struct.unpack(">f", tt["node"][nd + k])[0] for k in range(24)]
            part = {"name": gn_t[gi], "has_shape": sh >= 0, "vis": vis_val, "node": node_vals}
            if sh >= 0:
                s_rec = tt["shapes"][sh]
                p0, n_p = struct.unpack_from(">2i", s_rec, 64)
                if n_p != 4:
                    raise SystemExit("new part %s has %d vertices (expected 4)" % (gn_t[gi], n_p))
                d_rec = tt["draws"][sh]
                ta_idx = struct.unpack_from(">i", d_rec, 16)[0]
                td_first = struct.unpack_from(">i", tt["texData"][ta_idx], 0)[0]
                part["tex_data"] = td_first
                part["pos"] = [list(struct.unpack(">3f", tt["pos"][p0 + k])) for k in range(4)]
                part["uv"] = [list(struct.unpack(">2f", tt["texVtx"][p0 + k])) for k in range(4)]
            parts.append(part)
    node_edits = [[i, struct.unpack(">f", tt["node"][i])[0]]
                  for i in range(len(to["node"])) if tt["node"][i] != to["node"][i]]
    vis_edits = [[i, tt["vis"][i][0]]
                 for i in range(len(to["vis"])) if tt["vis"][i] != to["vis"][i]]
    return parts, node_edits, vis_edits


def textures_of(tt, to, images):
    """their texture binds as images and the disc's bind each is named as, the slots' first binds, and the card
    corners they moved (numbers only)"""
    rest = [b[:4] + b[8:] for b in to["texBinds"]]
    hdrs = [b[:4] + b[8:12] for b in to["texBinds"]]
    binds = []
    for b in tt["texBinds"]:
        key = b[:4] + b[8:]
        if key in rest:
            binds.append([struct.unpack_from(">I", b, 4)[0], rest.index(key)])
        elif b[:4] + b[8:12] in hdrs:
            binds.append([struct.unpack_from(">I", b, 4)[0], hdrs.index(b[:4] + b[8:12])])
        else:
            raise SystemExit("a texture bind of theirs isn't one of the disc's but for its image")
    if [x[4:] for x in tt["texData"][:len(to["texData"])]] != [x[4:] for x in to["texData"]]:
        raise SystemExit("their texture slots differ past their first binds")
    pos = [[i] + list(struct.unpack(">3f", x)) for i, (x, y) in enumerate(zip(tt["pos"][:len(to["pos"])], to["pos"])) if x != y]
    return {"images": len(images), "tex_data": [struct.unpack_from(">i", x)[0] for x in tt["texData"]],
            "tex_binds": binds, "pos": pos}


def cmd_extract(a):
    name = a.name
    if name not in PARTNERS:
        raise SystemExit("%s: not a partner (%s)" % (name, ", ".join(PARTNERS)))
    p, model, english = PARTNERS[name]
    theirs_data = open(a.model_pc, "rb").read()
    ours_data, disc = made_model(name, a.disc)
    _, _, tt, te = tables(theirs_data)
    _, _, to, oe = tables(ours_data)
    print("%s (%s): theirs %d animations, the game's %d" % (english, model, len(te), len(oe)))
    parts, node_edits, vis_edits = parts_of(tt, to)
    textures = None
    if a.textures and (tt["texBinds"] != to["texBinds"] or tt["texData"] != to["texData"] or parts):
        textures = textures_of(tt, to, tpl_raw(open(a.textures, "rb").read()))
    if parts or node_edits or vis_edits or textures:
        ours_data = apply_tables(ours_data, {"parts": parts, "node_edits": node_edits,
                                             "vis_edits": vis_edits, "textures": textures})
        _, _, to, oe = tables(ours_data)
        if parts:
            print("  taken: %d added part(s) (%s)" % (len(parts), ", ".join(q["name"] for q in parts)))
        if textures:
            print("  taken: %d images, %d texture binds, %d moved corners" % (
                textures["images"], len(textures["tex_binds"]), len(textures["pos"])))
    # what isn't taken: the model's own tables
    for tname, _, _ in T.TABLES:
        if tt[tname] != to[tname] and tname != "groups":
            n = sum(1 for x, y in zip(tt[tname], to[tname]) if x != y)
            print("  not taken: their %s table differs (%d of %d records changed, %d -> %d records)" % (
                tname, n, len(to[tname]), len(to[tname]), len(tt[tname])))
    if [r[0] for r in tt["texAnim"]] != [r[0] for r in to["texAnim"]]:
        raise SystemExit("their texture slots' own steps differ: the switches can't be put on the disc's model")
    for slot, r in enumerate(to["texAnim"]):
        it, io = _tex_image(tt, slot, r[0]), _tex_image(to, slot, r[0])
        if it != io:
            print("  not taken: texture slot %d at rest shows their image %s, the disc's model its image %s" % (
                slot, it, io))
    groups = {}
    gn_t = [g[:64].rstrip(b"\0").decode("latin-1") for g in tt["groups"]]
    gn_o = [g[:64].rstrip(b"\0").decode("latin-1") for g in to["groups"]]
    if gn_t != gn_o:
        raise SystemExit("their groups aren't the model's (%s)" % gn_t)
    for i, (x, y) in enumerate(zip(tt["groups"], to["groups"])):
        if x == y:
            continue
        if x[:0x40] != y[:0x40] or x[0x48:] != y[0x48:]:
            raise SystemExit("their group %s differs past its tree links: geometry, not taken" % gn_o[i])
        bt, ct = struct.unpack_from(">ii", x, 0x40)
        groups[gn_o[i]] = {"brother": gn_o[bt] if bt >= 0 else None, "child": gn_o[ct] if ct >= 0 else None}
        print("  taken: group %s hangs %s" % (gn_o[i], groups[gn_o[i]]))
    where = {}
    if a.textures:
        traw, oraw = tpl_raw(open(a.textures, "rb").read()), tpl_raw(disc.src.read("a/%s-" % model))
        where = disc_images(disc, {i: im for i, im in enumerate(traw) if i >= len(oraw) or im != oraw[i]})
    ours_blobs = {n: anim_blob(ours_data, off) for n, _, off in oe}
    anims, lost, same = {}, [], []
    for n, _, off in te:
        an = read_anim(anim_blob(theirs_data, off))
        translate_tex(n, an, tt, to, lost, where)
        if ours_blobs.get(n) == write_anim(an):
            same.append(n)
            continue
        anims[n] = an
    print("  the same as the game's: %s" % (", ".join(same) or "none"))
    print("  taken: %s" % ", ".join(anims))
    # (names the game's model lacks are taken as new animations: the fall and the get-up rows play from them)
    for n in ("PB_FALL", "PB_DOWN", "PB_GETUP"):
        print("  %s: %s" % (n, "taken" if n in anims else "not in their model" if n not in {x for x, _, _ in te}
                            else "the same as the game's"))
    only = [n for n in ours_blobs if n not in {x for x, _, _ in te}]
    if only:
        print("  theirs lacks (the game's stay): %s" % ", ".join(only))
    for l in lost:
        print("  lost: " + l)
    if a.textures:
        ti = T.tpl_images(open(a.textures, "rb").read())
        oi = T.tpl_images(disc.src.read("a/%s-" % model))
        for i, im in enumerate(ti):
            if i < len(oi) and im[:3] == oi[i][:3]:
                continue
            print("  not taken: their texture image %d (%dx%d) %s" % (
                i, im[0], im[1], "edited (the disc's is %dx%d)" % oi[i][:2] if i < len(oi)
                else "the disc's " + where[i] if i in where else "new"))
    who = CREDIT.get(name)
    doc = {
        "_help": "%s's animations for the TTYD look (%s, the model the game makes from the player's disc): "
                 "%s animations. Their numbers only (keyframes, timings, visibility, texture switches to the "
                 "model's images: the disc's, and new faces made on the player's device from the disc or "
                 "community-made art, port/assets/luigi/art/pm64/community/), applied at startup in place of ours "
                 "of the same name (port/src/common/pm64_models_pc.c). Made by tools/port/pm64_community_anims.py "
                 "extract: don't edit." % (english, model, who or "community-made"),
        "partner": name,
        "model": model,
        "groups": groups,
        "anims": anims,
        "_lost": lost,
    }
    if parts:
        doc["parts"] = parts
    if node_edits:
        doc["node_edits"] = node_edits
    if vis_edits:
        doc["vis_edits"] = vis_edits
    if textures:
        doc["textures"] = textures
    with open(json_path(name), "w", encoding="utf-8", newline="\n") as f:
        f.write(_dump(doc))
    print("wrote " + json_path(name))
    return cmd_cinc(a)


def _dump(doc):
    """one animation key a line: the file stays readable and diffs small"""
    out = ["{"]
    items = list(doc.items())
    for i, (k, v) in enumerate(items):
        end = "," if i + 1 < len(items) else ""
        if k == "anims":
            out.append(' "anims": {')
            names = list(v)
            for j, n in enumerate(names):
                a = v[n]
                out.append('  %s: {' % json.dumps(n))
                parts = []
                for f in ("loop", "bbox", "values", "vis_pad", "ptrs"):
                    if f in a:
                        parts.append('   %s: %s' % (json.dumps(f), json.dumps(a[f])))
                keys = ",\n".join("    " + json.dumps(key) for key in a["keys"])
                parts.append('   "keys": [\n%s\n   ]' % keys)
                out.append(",\n".join(parts))
                out.append("  }" + ("," if j + 1 < len(names) else ""))
            out.append(" }" + end)
        else:
            out.append(" %s: %s%s" % (json.dumps(k), json.dumps(v, ensure_ascii=False), end))
    out.append("}")
    return "\n".join(out) + "\n"


def _cf(x):
    r = repr(float(x))
    return (r if ("." in r or "e" in r) else r + ".0") + "f"


def cinc_text():
    parts = {n: json.load(open(json_path(n), encoding="utf-8")) for n in PARTNERS if os.path.isfile(json_path(n))}
    loops, keys, nodes, vis, tex, vals, anims, groups = [], [], [], [], [], [], [], []
    tdata, tbinds, tpos = [], [], []
    cparts, cnedits, cvedits = [], [], []
    table = []
    for name, (p, model, _) in PARTNERS.items():
        doc = parts.get(name)
        if doc is None:
            table.append("    {NULL, 0, NULL, 0, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0, NULL, 0}, /* %s */" % name)
            continue
        if doc["model"] != model:
            raise SystemExit("%s: the file is for %s, not %s" % (json_path(name), doc["model"], model))
        fa = len(anims)
        for an, a in doc["anims"].items():
            fl, fk, fv = len(loops), len(keys), len(vals)
            loops += [a_ for a_ in a["loop"]]
            for k in a["keys"]:
                keys.append((k["t"], len(nodes), len(k["node"]), len(vis), len(k["vis"]), len(tex), len(k["tex"])))
                nodes += k["node"]
                vis += k["vis"]
                tex += k["tex"]
            vals += a["values"]
            ptrs = [-1] * 8
            for i, v in (a.get("ptrs") or {}).items():
                ptrs[int(i)] = v
            pad = a.get("vis_pad")
            anims.append('    {"%s", %d, %d, %d, %d, %d, %d, %d, {%s}, {%s}},' % (
                an, fl, len(a["loop"]), fk, len(a["keys"]), fv, len(a["values"]),
                (pad[0] << 8 | pad[1]) if pad else -1, ", ".join(_cf(b) for b in a["bbox"]),
                ", ".join(str(x) for x in ptrs)))
        fg = len(groups)
        for g, e in (doc.get("groups") or {}).items():
            groups.append('    {"%s", %d, %s, %d, %s},' % (
                g, "brother" in e, '"%s"' % e["brother"] if e.get("brother") else "NULL",
                "child" in e, '"%s"' % e["child"] if e.get("child") else "NULL"))
        tx = doc.get("textures") or {"images": 0, "tex_data": [], "tex_binds": [], "pos": []}
        fd, fb, fp = len(tdata), len(tbinds), len(tpos)
        tdata += tx["tex_data"]
        tbinds += tx["tex_binds"]
        tpos += tx["pos"]
        fpt, fne, fve = len(cparts), len(cnedits), len(cvedits)
        for pt in (doc.get("parts") or []):
            pos_s = ", ".join("{%s}" % ", ".join(_cf(c) for c in xyz) for xyz in pt.get("pos", [[0,0,0]]*4))
            uv_s = ", ".join("{%s}" % ", ".join(_cf(c) for c in uv) for uv in pt.get("uv", [[0,0]]*4))
            node_s = ", ".join(_cf(v) for v in pt["node"])
            cparts.append('    {"%s", %d, %d, %d, {%s}, {%s}, {%s}},' % (
                pt["name"], 1 if pt.get("has_shape") else 0, pt.get("tex_data", 0), pt["vis"], pos_s, uv_s, node_s))
        for ni, nv in (doc.get("node_edits") or []):
            cnedits.append("    {%d, %s}," % (ni, _cf(nv)))
        for vi, vv in (doc.get("vis_edits") or []):
            cvedits.append("    {%d, %d}," % (vi, vv))
        table.append("    {kCommAnims + %d, %d, kCommGroups + %d, %d, %d, kCommTexData + %d, %d, kCommTexBinds + %d, %d, "
                     "kCommPos + %d, %d, kCommParts + %d, %d, kCommNodeEdits + %d, %d, kCommVisEdits + %d, %d}, /* %s */" % (
                         fa, len(anims) - fa, fg, len(groups) - fg, tx["images"], fd, len(tdata) - fd, fb,
                         len(tbinds) - fb, fp, len(tpos) - fp, fpt, len(cparts) - fpt,
                         fne, len(cnedits) - fne, fve, len(cvedits) - fve, name))
    out = ["/* Made by tools/port/pm64_community_anims.py cinc from port/assets/luigi/pm64_<name>_anims.json: don't",
           " * edit. Community-made animations for the partners' TTYD models (their numbers only: keyframes, timings,",
           " * visibility, texture switches; the models' texture binds, added quad parts and corners moved for the",
           " * new faces), applied to the model made from the player's disc (pm64_models_pc.c commApply). */", ""]
    out.append("static const CommLoop kCommLoops[] = {")
    out += ["    {%d, %s, %s}," % (l[0], _cf(l[1]), _cf(l[2])) for l in loops] or ["    {0, 0.0f, 0.0f},"]
    out.append("};")
    out.append("static const CommKey kCommKeys[] = {")
    out += ["    {%s, %d, %d, %d, %d, %d, %d}," % ((_cf(k[0]),) + k[1:]) for k in keys] or ["    {0.0f, 0, 0, 0, 0, 0, 0},"]
    out.append("};")
    out.append("static const signed short kCommNodes[][4] = {")
    out += ["    {%d, %d, %d, %d}," % tuple(n) for n in nodes] or ["    {0, 0, 0, 0},"]
    out.append("};")
    out.append("static const signed short kCommVis[][2] = {")
    out += ["    {%d, %d}," % tuple(v) for v in vis] or ["    {0, 0},"]
    out.append("};")
    out.append("static const CommTex kCommTex[] = {")
    out += ["    {%d, %d, %d, %s, %s}," % (t[0], t[1], t[2], _cf(t[3]), _cf(t[4])) for t in tex] or \
        ["    {0, 0, 0, 0.0f, 0.0f},"]
    out.append("};")
    out.append("static const CommValue kCommValues[] = {")
    out += ["    {%s, %d}," % (_cf(v[0]), v[1]) for v in vals] or ["    {0.0f, 0},"]
    out.append("};")
    out.append("static const CommAnim kCommAnims[] = {")
    out += anims or ['    {"", 0, 0, 0, 0, 0, 0, -1, {0}, {0}},']
    out.append("};")
    out.append("static const CommGroup kCommGroups[] = {")
    out += groups or ['    {"", 0, NULL, 0, NULL},']
    out.append("};")
    out.append("static const int kCommTexData[] = {")
    out += ["    %d," % d for d in tdata] or ["    0,"]
    out.append("};")
    out.append("static const int kCommTexBinds[][2] = {")
    out += ["    {%d, %d}," % tuple(b) for b in tbinds] or ["    {0, 0},"]
    out.append("};")
    out.append("static const CommPos kCommPos[] = {")
    out += ["    {%d, %s, %s, %s}," % (q[0], _cf(q[1]), _cf(q[2]), _cf(q[3])) for q in tpos] or \
        ["    {0, 0.0f, 0.0f, 0.0f},"]
    out.append("};")
    out.append("static const CommPart kCommParts[] = {")
    out += cparts or ['    {"", 0, 0, 0, {{0}}, {{0}}, {0}},']
    out.append("};")
    out.append("static const CommNodeEdit kCommNodeEdits[] = {")
    out += cnedits or ["    {0, 0.0f},"]
    out.append("};")
    out.append("static const CommVisEdit kCommVisEdits[] = {")
    out += cvedits or ["    {0, 0},"]
    out.append("};")
    out.append("/* by PM64 partner number - 1 (Goombario .. Bow) */")
    out.append("static const CommModel kCommModels[8] = {")
    out += table
    out.append("};")
    return "\n".join(out) + "\n"


def cmd_cinc(a):
    text = cinc_text()
    old = open(INC, encoding="utf-8").read() if os.path.isfile(INC) else None
    if old != text:
        open(INC, "w", encoding="utf-8", newline="\n").write(text)
        print("wrote " + INC)
    return 0


def cmd_check(a):
    name = a.name
    p, model, english = PARTNERS[name]
    doc = json.load(open(json_path(name), encoding="utf-8"))
    ours, _ = made_model(name, a.disc)
    made = apply(ours, doc)
    ok, why = T.check_model(made, lambda n: True)
    print("%s: the made model %s" % (english, "checks" if ok else "fails its check: %s" % why))
    bad = 0 if ok else 1
    if a.model_pc:
        theirs = open(a.model_pc, "rb").read()
        _, _, tm, em = tables(made)
        _, _, tt, et = tables(theirs)
        mb = {n: anim_blob(made, off) for n, _, off in em}
        lost = {l.split(" at ")[0] for l in doc.get("_lost", [])}
        exact, texonly, differ = [], [], []
        for n, _, off in et:
            tb = anim_blob(theirs, off)
            if mb.get(n) == tb:
                exact.append(n)
                continue
            x, y = read_anim(tb), read_anim(mb[n]) if n in mb else None
            if y is not None:
                for k in x["keys"] + y["keys"]:
                    for r in k["tex"]:
                        r[1] = 0
            if y is not None and n in lost and write_anim(x) == write_anim(y):
                texonly.append(n)
            else:
                differ.append(n)
        print("  byte for byte theirs: %d (%s)" % (len(exact), ", ".join(exact)))
        if texonly:
            print("  theirs but for texture switches to images the disc lacks: %d (%s)" % (
                len(texonly), ", ".join(texonly)))
        if differ:
            print("  DIFFER: %s" % ", ".join(differ))
            bad = 1
        print("  model order: %s" % ("the same" if [n for n, _, _ in em] == [n for n, _, _ in et] else "differs"))
        if [g[0x40:0x48] for g in tm["groups"]] != [g[0x40:0x48] for g in tt["groups"]]:
            print("  group tree: DIFFERS")
            bad = 1
    if a.out:
        if os.path.abspath(a.out).startswith(os.path.abspath(REPO) + os.sep):
            raise SystemExit("check --out: outside the repository (the model holds the disc's bytes)")
        open(a.out, "wb").write(made)
        print("wrote " + a.out)
    return bad


class _GeoPose:
    def __init__(self, tabs):
        self.tables = tabs


def _shape_normals(tabs, geo, si):
    sh = geo.shapes[si]
    nrm = [struct.unpack(">3f", r) for r in tabs["nrm"]]
    nrmidx = [struct.unpack(">I", r)[0] & 0xFFFF for r in tabs["nrmIdx"]]
    out = []
    for di in range(sh["draw_start"], sh["draw_start"] + sh["draw_count"]):
        dr = geo.draws[di]
        for ci in range(dr["first_call"], dr["first_call"] + dr["call_count"]):
            first, count = geo.drawcalls[ci]
            fan = []
            for k in range(count):
                ni = nrmidx[first + dr["first_nrm"] + k] + sh["nrm"][0]
                fan.append(nrm[ni])
            out.append((di, fan))
    return out


def cmd_exact(a):
    name = a.name
    if name not in PARTNERS:
        raise SystemExit("%s: not a partner (%s)" % (name, ", ".join(PARTNERS)))
    _, model, english = PARTNERS[name]
    ours_path = os.path.join(a.dump, model + "_pc")
    theirs_path = a.model_pc
    if not os.path.isfile(ours_path):
        raise SystemExit("%s: missing dumped model %s" % (english, ours_path))
    if not os.path.isfile(theirs_path):
        raise SystemExit("%s: missing community model %s" % (english, theirs_path))
    ours = open(ours_path, "rb").read()
    theirs = open(theirs_path, "rb").read()
    bad = 0
    fails = []
    print("%s (%s):" % (english, model))
    _, _, tm, em = tables(ours)
    _, _, tt, et = tables(theirs)

    # 1. Geometry & normals (as drawn by the engine)
    gm = T.Geometry(_GeoPose(tm))
    gt = T.Geometry(_GeoPose(tt))
    if len(gm.shapes) != len(gt.shapes):
        fails.append("shapes count: ours=%d theirs=%d" % (len(gm.shapes), len(gt.shapes)))
    else:
        for si in range(len(gt.shapes)):
            sm, st = gm.shapes[si], gt.shapes[si]
            keys = ("name", "draw_start", "draw_count", "disp_mode", "cull")
            if any(sm[k] != st[k] for k in keys):
                fails.append("shape[%d] (%s) meta differs" % (si, st["name"]))
                continue
            try:
                pm = [(di, [(gm.pos[pi], c, uv) for pi, c, uv in fan]) for di, fan in gm.shape_polys(si)]
                pt = [(di, [(gt.pos[pi], c, uv) for pi, c, uv in fan]) for di, fan in gt.shape_polys(si)]
            except Exception as e:
                fails.append("shape[%d] (%s) poly error: %s" % (si, st["name"], e))
                continue
            if pm != pt:
                fails.append("shape[%d] (%s) resolved geometry differs" % (si, st["name"]))
                continue
            try:
                nm = _shape_normals(tm, gm, si)
                nt = _shape_normals(tt, gt, si)
            except Exception as e:
                fails.append("shape[%d] (%s) normal error: %s" % (si, st["name"], e))
                continue
            if len(nm) != len(nt) or any(
                dm != dt or len(fm) != len(ft) or any(abs(a - b) > 1e-6 for va, vb in zip(fm, ft) for a, b in zip(va, vb))
                for (dm, fm), (dt, ft) in zip(nm, nt)
            ):
                fails.append("shape[%d] (%s) resolved normals differ" % (si, st["name"]))

    # 2. Exact-byte tables: vis, node, groups, texAnim, texData
    for tname in ("vis", "node", "groups", "texAnim", "texData"):
        if tm[tname] != tt[tname]:
            first = next((i for i in range(min(len(tm[tname]), len(tt[tname]))) if tm[tname][i] != tt[tname][i]),
                         min(len(tm[tname]), len(tt[tname])))
            fails.append("%s differs (ours=%d, theirs=%d, first=%d)" % (tname, len(tm[tname]), len(tt[tname]), first))

    # 3. texBinds bytes 0..8 (flags + image index)
    if len(tm["texBinds"]) != len(tt["texBinds"]):
        fails.append("texBinds count: ours=%d theirs=%d" % (len(tm["texBinds"]), len(tt["texBinds"])))
    else:
        for i, (bm, bt) in enumerate(zip(tm["texBinds"], tt["texBinds"])):
            if bm[:8] != bt[:8]:
                fails.append("texBinds[%d] header differs (ours=%s theirs=%s)" % (i, bm[:8].hex(), bt[:8].hex()))

    # 4. Animations: byte for byte
    mb = {n: anim_blob(ours, off) for n, _, off in em}
    exact_anims, differ_anims = [], []
    for n, _, off in et:
        tb = anim_blob(theirs, off)
        if mb.get(n) == tb:
            exact_anims.append(n)
        else:
            differ_anims.append(n)
    if differ_anims:
        fails.append("anims differ: %d (%s)" % (len(differ_anims), ", ".join(differ_anims)))
    if [n for n, _, _ in em] != [n for n, _, _ in et]:
        fails.append("anim order differs")

    # 5. Textures: compare every image index their model can show (alpha==0 pixels equal)
    theirs_tpl_path = (theirs_path[:-3] if theirs_path.endswith("_pc") else theirs_path) + "-"
    ours_tpl_path = ours_path + "-" if os.path.isfile(ours_path + "-") else (ours_path[:-3] + "-")
    if not os.path.isfile(ours_tpl_path):
        fails.append("missing dumped TPL %s" % ours_tpl_path)
        used = set()
    elif not os.path.isfile(theirs_tpl_path):
        fails.append("missing community TPL %s" % theirs_tpl_path)
        used = set()
    else:
        ours_imgs = T.tpl_images(open(ours_tpl_path, "rb").read())
        theirs_imgs = T.tpl_images(open(theirs_tpl_path, "rb").read())
        used = {struct.unpack_from(">I", b, 4)[0] for b in tt["texBinds"]}
        for _, _, off in et:
            an = read_anim(anim_blob(theirs, off))
            cur = [0] * len(tt["texData"])
            for k in an["keys"]:
                slot = 0
                for r in k["tex"]:
                    slot += r[0]
                    if 0 <= slot < len(cur):
                        cur[slot] = (cur[slot] + r[1]) & 0xFF
                        im_idx = _tex_image(tt, slot, cur[slot])
                        if im_idx is not None:
                            used.add(im_idx)
        for idx in sorted(used):
            if idx >= len(theirs_imgs):
                fails.append("image[%d] out of range in theirs (%d)" % (idx, len(theirs_imgs)))
                continue
            if idx >= len(ours_imgs):
                fails.append("image[%d] missing in ours (%d)" % (idx, len(ours_imgs)))
                continue
            ow, oh, orows, _, _ = ours_imgs[idx]
            tw, th, trows, _, _ = theirs_imgs[idx]
            if (ow, oh) != (tw, th):
                blank = (ow, oh) == (4, 4) and all(px[3] == 0 for row in orows for px in row)
                fails.append("image[%d] size ours=%dx%d%s theirs=%dx%d" % (
                    idx, ow, oh, " (4x4 blank)" if blank else "", tw, th))
            else:
                px_diff = sum(
                    1 for y in range(oh) for x in range(ow)
                    if not (orows[y][x][3] == 0 and trows[y][x][3] == 0) and orows[y][x] != trows[y][x]
                )
                if px_diff:
                    fails.append("image[%d] %dx%d: %d pixels differ" % (idx, tw, th, px_diff))

    if not fails:
        print("  EXACT (as drawn): %d anims byte-for-byte, %d images identical" % (len(exact_anims), len(used)))
        return 0
    bad = 1
    print("  FAILS (%d):" % len(fails))
    for f in fails:
        print("    " + f)
    return bad


def main(argv):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    e = sub.add_parser("extract")
    e.add_argument("name")
    e.add_argument("model_pc")
    e.add_argument("textures", nargs="?")
    e.add_argument("--disc")
    sub.add_parser("cinc")
    c = sub.add_parser("check")
    c.add_argument("name")
    c.add_argument("model_pc", nargs="?")
    c.add_argument("--disc")
    c.add_argument("--out")
    x = sub.add_parser("exact")
    x.add_argument("name")
    x.add_argument("model_pc")
    x.add_argument("--dump", required=True)
    a = ap.parse_args(argv)
    return {"extract": cmd_extract, "cinc": cmd_cinc, "check": cmd_check, "exact": cmd_exact}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
