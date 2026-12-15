#!/usr/bin/env python3
"""Remake characters: the animation audit's hard gates (every character x context, remake vs GameCube).

The bar: a remake character is checked against the GameCube one doing the
same thing on the same game frame. Gates first (this tool); a judge then looks at every frame that passed, side by
side. remake_gates.py is the rooms' sibling (rooms, not characters).

Rows come in pairs, the same input with the remake look on and off, each recorded as a step-1 clip with the game
logging where every character stands ($TTYD_ANIM_AUDIT=1, remake_3d_pc.c animAudit):
  ranim_<char>_<context>_{on,off}        the world as shown (for the judge's side-by-side sheets)
  ranim_<char>_<context>_mask_{on,off}   $TTYD_ANIM_MASK=1: no room, stage or backdrop, the characters alone on
                                         black (the silhouettes the gates measure)

  remake_anim_gates.py rows [--out tests/port/testpass] [--only luigi,peach]
        writes the scenario JSONs (group remake_anim) from the table SUBJECTS x CONTEXTS below.
  remake_anim_gates.py check RUN [RUN ...] --out OUTDIR [--only REGEX] [--lag 0]
        OUTDIR/anim_gates.csv (one line per pair: PASS/FAIL, gates tripped, frames), OUTDIR/<pair>_fails.jpg
        (GameCube | remake silhouettes of the failing frames, what tripped in red), OUTDIR/<pair>_sheet.jpg (the
        judge's sheet: the character cropped from the shown clips, GameCube above, remake below, every --every-th
        frame, a frame number on each), OUTDIR/status.md (the status table for REMAKE_ANIM_AUDIT.md).
  remake_anim_gates.py sheet RUN --pair ranim_luigi_field [--every 4] [--from F --to F] --out OUTDIR
        just the judge's sheet of one pair.

Gates (per pair; the subject = the poses whose file matches the row's "subject" regex, the first one seen):
  nolog      no "[animaudit]" line for the subject in one of the pair (a harness fault: FAIL until rerun)
  mix        the remake row drew the subject with the GameCube model on some frames (popping; all or nothing)
  shape      the two silhouettes (each scaled to its own box) differ > 0.10 more than they do standing, >= 3
             frames (a part missing or extra, the wrong clip, an idle pose for a move)
  tpose      the remake silhouette is the same (4 frames apart) for >= 6 frames running while the GameCube's changes
             (a bind pose or a stuck frame: the clip didn't play)
  missing    the remake silhouette's area < 0.70x of what the stand frames' ratio predicts, >= 3 frames running
             (a part not drawn: a hammer, a hand, a parasol); extra: > 1.45x (a part that should be hidden)
  height     the remake standing height / the GameCube's outside 0.90..1.12 (median over frames whose clip is a
             stand/wait one, else over all frames)
  feet       the remake's lowest pixel vs where it stands, against the GameCube's, off by > 6% of the height for
             >= 4 frames running (floating or sinking)
  jitter     the remake's middle jumps frame to frame (second difference) > 4% of its height more than the
             GameCube's does, on >= 3 frames (a pose that pops between frames)
  facing     the remake silhouette matches the GameCube's mirrored image clearly better than the GameCube's own,
             >= 6 frames running (turned the wrong way / the paper flip missing)
  timing     the frame the GameCube silhouette changes most (a hit, a swing's blow) and the remake's are more
             than 4 frames apart in a context that has one (action contexts)
"""
import argparse
import csv
import glob
import json
import os
import re
import subprocess
import sys

try:
    import numpy as np
    from PIL import Image, ImageDraw
except ImportError:  # (check/sheet need them; rows doesn't)
    np = None

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))

# ------------------------------------------------------------------------------------------------ rows ---
# subject: who (settings + the file regex of its poses); contexts: what it does (input script and clip)
SUBJECTS = {
    "mario": {"settings": {}, "file": r"^[abe]_mario(_r)?$", "party": "0"},
    "luigi": {"settings": {"playable_luigi": 1}, "file": r"^c_luigi_pc$", "party": "0"},
    "peach": {"settings": {"playable_luigi": 2}, "file": r"^c_peach(_r)?_pc$", "party": "0"},
    "bowser": {"settings": {"playable_luigi": 3}, "file": r"^c_koopa(_r)?_pc$", "party": "0"},
    # partners (Mario plays; the subject is the partner beside him)
    "p_goombella": {"settings": {}, "file": r"^c_pkr$", "party": "1"},
    "p_koops": {"settings": {}, "file": r"^c_pnk$", "party": "2"},
    "p_flurrie": {"settings": {}, "file": r"^c_windy$", "party": "5"},
    "p_yoshi": {"settings": {}, "file": r"^c_babyyoshi\d?$", "party": "4"},
    "p_vivian": {"settings": {}, "file": r"^c_vivian$", "party": "6"},
    "p_bobbery": {"settings": {}, "file": r"^c_bomt_n$", "party": "3"},
    "p_mowz": {"settings": {}, "file": r"^c_tyutyu$", "party": "7"},
    # the others on screen in those contexts: the talk's NPC (the first pose that is no player or partner), the
    # battle's Goombas (battle 4)
    "npc": {"settings": {}, "file": r"^(?!a_mario|b_mario|e_mario|c_pkr|c_pnk|c_windy|c_babyyoshi|c_vivian|c_bomt_n|"
                                    r"c_tyutyu|c_luigi|c_peach|c_koopa)", "party": "0", "contexts": ["talk"]},
    "enemy_goomba": {"settings": {}, "file": r"^c_kuribo$", "party": "1", "contexts": ["battle"]},
    # other fights: "battle" is the entry of the area's table the row gives (bossmusic_* / gm_boss_* rows' entries),
    # on "map" at "story"; bosses with TTYD_GOD so the fight lasts the row. The foe of hei_01's first entry is
    # whoever is no player or partner (the first such pose: check the gates' subject line)
    "enemy_hei01": {"settings": {}, "party": "1", "contexts": ["battle"], "map": "hei_01", "story": "70",
                    "battle": "0",
                    "file": r"^(?!a_mario|b_mario|e_mario|c_pkr|c_pnk|c_windy|c_babyyoshi|c_vivian|c_bomt_n|"
                            r"c_tyutyu|c_luigi|c_peach)"},
    "boss_hooktail": {"settings": {}, "file": r"^c_gonbaba", "party": "1", "contexts": ["battle"], "map": "gon_04",
                      "story": "405", "battle": "20", "env": {"TTYD_AUTO_TEXT": "1", "TTYD_GOD": "1"}},
    # (the bosses open their fights with a line that waits for A: TTYD_AUTO_TEXT, or the first command never comes)
    "boss_bowser_glitz": {"settings": {}, "file": r"^c_koopa$", "party": "1", "contexts": ["battle"],
                          "map": "tou_03", "story": "143", "battle": "24", "env": {"TTYD_AUTO_TEXT": "1", "TTYD_GOD": "1"}},
}
# (a player subject has no partner in the field, so the silhouettes don't overlap; battle needs one: Goombella,
# who stands apart from the player there)

FIELD = [
    "press_until_control b 900", "give 0x7", "goto -100 27 50", "wait 40", "shot clip_start", "wait 30",
    "stick 45 0 24", "stick 45 0 20", "stick 100 0 24", "wait 30", "goto -100 27 50", "wait 30",
    "press a", "wait 50",
    "press b", "wait 50",
    "give 0xA", "wait 10", "press b", "wait 50",
    "give 0xB", "wait 10", "press b", "wait 50",
    "goto -100 27 50", "wait 30", "hold a 13", "wait 1", "press a", "wait 90",
    "stick 270 0 20", "wait 30", "stick 90 0 20", "wait 30",
    "shot clip_end", "wait 10", "end",
]
# (three A per command: the move, its list (story 405 has more than one), the target. r68_ranim1's two left every
# battle row waiting at the target choice)
BATTLE = [
    "press_until_control b 900", "wait 30", "maxhp 99", "battle 4", "wait_seq 4", "wait_command mario 3600",
    "foe_hp 99", "wait 20", "shot clip_start",
    "press a", "wait 30", "press a", "wait 30", "press a", "wait 90",
    "wait_command partner 3600", "wait 20", "press a", "wait 30", "press a", "wait 30", "press a", "wait 90",
    "wait_command mario 3600", "wait 20",
    "stick 0 90 4", "wait 10", "press a", "wait 30", "press a", "wait 30", "press a", "wait 120",
    # (any: Koops stomped in the enemies' turn is flipped and loses his next one, as in the game)
    "wait_command any 3600", "wait 30",
    "shot clip_end", "wait 10", "end",
]
# the hammer beside a partner (Goombella), facing right then left, each rank: a GameCube
# part kept over a remake model (Luigi's hammer, Peach's parasol) must show in front of what the hand is in front of
HAMMER = [
    "press_until_control b 900", "give 0x7", "goto -100 27 50", "wait 40", "shot clip_start", "wait 20",
    "stick 90 0 20", "wait 40", "press b", "wait 50",
    "give 0xA", "wait 10", "press b", "wait 50",
    "stick 270 0 20", "wait 40", "press b", "wait 50",
    "give 0xB", "wait 10", "press b", "wait 50",
    "stick 90 0 20", "wait 40", "press b", "wait 50",
    "shot clip_end", "wait 10", "end",
]
# the spin hammer (hold B with the Super, then the Ultra Hammer: the wind-up held, the spin, the stop: M_H_3/6/9
# and their A/B), facing right then left, alone (party 0: nothing overlaps the silhouette)
SPIN = [
    "press_until_control b 900", "give 0x7", "give 0xA", "goto -100 27 50", "wait 40", "shot clip_start", "wait 20",
    "stick 90 0 20", "wait 40", "hold b 80", "wait 100",
    "give 0xB", "wait 10", "stick 270 0 20", "wait 40", "hold b 80", "wait 100",
    "shot clip_end", "wait 10", "end",
]
TALK = [
    "press_until_control b 900", "wait 30", "shot clip_start", "walk_to npc 0 400", "wait 10", "press a",
    "wait 240", "press b", "wait 60", "shot clip_end", "wait 10", "end",
]
CONTEXTS = {
    "field": {"map": "hei_00", "input": FIELD, "frames": 6000,
              "shows": "stand, walk, run, jump, hammer, spin jump, turn"},
    "battle": {"map": "hei_00", "input": BATTLE, "frames": 9000,
               "shows": "battle stand, Jump (action command), partner move, Hammer, the enemies' turn (hurt/guard)"},
    "hammer": {"map": "hei_00", "input": HAMMER, "frames": 5000, "party": "1",
               "subjects": ["mario", "luigi", "peach", "bowser"],
               "shows": "the hammer beside a partner, facing right and left, wooden, Super and Ultra"},
    "spin": {"map": "hei_00", "input": SPIN, "frames": 5000,
             "subjects": ["mario", "luigi", "peach", "bowser"],
             "shows": "the spin hammer (hold B), Super then Ultra, facing right and left"},
    # a talk in Rogueport's square (gor_01's NPC 0 stands behind a pillar: the characters-alone rows don't draw it)
    "talk": {"map": "gor_01", "input": TALK, "frames": 5000, "env": {"TTYD_AUTO_TEXT": "1"},
             "shows": "walk up to an NPC, talk: the faces, mouths and turns of both"},
}


def scenario(subj, ctx, remake, mask):
    s, c = SUBJECTS[subj], CONTEXTS[ctx]
    party = s["party"] if s["party"] != "0" or ctx == "field" else "1"
    if "party" in c and s["party"] == "0":
        party = c["party"]
    env = {"TTYD_MAP": s.get("map", c["map"]), "TTYD_STORY": s.get("story", "405"), "TTYD_PARTY": party,
           "TTYD_EXIT_FRAMES": c["frames"], "TTYD_ANIM_AUDIT": "1", "TTYD_P1_PRESS": "a@ac~6",
           "TTYD_REMAKE_ROOT": "{remakedir}"}
    env.update(c.get("env", {}))
    env.update(s.get("env", {}))
    inp = list(c["input"])
    if "battle" in s:
        inp = ["battle " + s["battle"] if i == "battle 4" else i for i in inp]
    if mask:
        env["TTYD_ANIM_MASK"] = "1"
    settings = {"skip_any_scene": 1, "background_input": 1, "ac_guard_assist": 1}
    settings.update(s["settings"])
    if remake:
        env["TTYD_REMAKE_MODELS"] = "1"
        env["TTYD_REMAKE_MODEL_LOG"] = "1"
        settings["remake_models_on"] = 1
        settings["remake_maps_on"] = 1
    else:
        settings["remake_models_on"] = 0
    name = "ranim_%s_%s%s_%s" % (subj, ctx, "_mask" if mask else "", "on" if remake else "off")
    return name, {
        "desc": "Remake animation audit (%s, %s%s): %s; the remake look %s. Pair: the same row _%s. "
                "Gates: tools/port/remake_anim_gates.py check; subject poses /%s/" % (
                    subj, ctx, ", characters alone" if mask else "", c["shows"], "ON" if remake else "OFF",
                    "off" if remake else "on", s["file"]),
        "groups": ["remake_anim", "remake_anim_" + subj] + (["remake_anim_mask"] if mask else []),
        "versions": ["us"],
        "env": env,
        "settings": settings,
        "input": inp,
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 1, "width": 640,
                 "feature": "Remake animation audit: %s %s" % (subj, ctx), "shows": c["shows"]},
        "expect_shots": ["clip_start", "clip_end"],
        "log_must": ["^\\[input\\] end$", "^\\[animaudit\\] f \\d+ p \\d+ "],
        "log_must_not": ["OSPanic"],
        "timeout": 600,
        "new": True,
    }


def cmd_rows(a):
    only = set(a.only.split(",")) if a.only else None
    n = 0
    for subj in SUBJECTS:
        if only and subj not in only:
            continue
        for ctx in SUBJECTS[subj].get("contexts", CONTEXTS):
            if "subjects" in CONTEXTS[ctx] and subj not in CONTEXTS[ctx]["subjects"]:
                continue
            for mask in (False, True):
                for remake in (True, False):
                    name, sc = scenario(subj, ctx, remake, mask)
                    with open(os.path.join(a.out, name + ".json"), "w", newline="\n") as f:
                        json.dump(sc, f, indent=1)
                        f.write("\n")
                    n += 1
    print("wrote %d rows to %s" % (n, a.out))


# ------------------------------------------------------------------------------------------------ check ---
AUDIT = re.compile(r"^\[animaudit\] f (\d+) p (\d+) (\S+) (\S+) lf (\S+) (rm|gc) o (\S+) (\S+) t (\S+) (\S+) v (\d+)")
STAND = re.compile(r"(^|_)(S_1|S_2|W_1|N_Wait|Wait|stand|B_1)", re.I)


def file_key(name):
    """a character's front and back files as one ("a_mario_r" / "c_peach_r_pc" -> "a_mario" / "c_peach_pc"): the
    game poses each in a pose of its own (r68: a_mario_r p 2, a_mario p 1), so the subject is the first key seen"""
    return re.sub(r"^[abe]_mario", "mario", re.sub(r"_r(?=_pc$|$)", "", name))  # (field a_, battle b_, e_ Mario)


def read_log(path, subject):
    """frame -> the subject's line: the first matching file's character (front and back files, file_key), on each
    frame the pose of it seen first"""
    rx = re.compile(subject)
    key = None
    order = {}
    out = {}
    if not os.path.exists(path):
        return out
    with open(path, errors="replace") as f:
        for line in f:
            m = AUDIT.match(line)
            if not m or not rx.search(m.group(3)):
                continue
            if key is None:
                key = file_key(m.group(3))
            if file_key(m.group(3)) != key:
                continue
            pid = int(m.group(2))
            order.setdefault(pid, len(order))
            fr = int(m.group(1))
            if fr in out and order[out[fr]["pose"]] <= order[pid]:
                continue
            out[fr] = {"pose": pid, "file": m.group(3), "anim": m.group(4), "lf": float(m.group(5)), "rm": m.group(6) == "rm",
                       "o": (float(m.group(7)), float(m.group(8))), "t": (float(m.group(9)), float(m.group(10))),
                       "v": int(m.group(11))}
    return out


def clip_frames(run, row):
    """(first_frame, step, mp4) of a row's clip"""
    js = os.path.join(run, "gifs", row + ".json")
    if not os.path.exists(js):
        return None
    j = json.load(open(js))
    if not j.get("mp4") or not os.path.exists(j["mp4"]):
        return None
    return j["first_frame"], j.get("step", 1), j["mp4"]


def decode(mp4, width=640):
    p = subprocess.run(["ffprobe", "-v", "error", "-select_streams", "v:0", "-show_entries", "stream=width,height",
                        "-of", "csv=p=0", mp4], capture_output=True, text=True)
    w0, h0 = [int(x) for x in p.stdout.strip().split(",")[:2]]
    h = int(round(h0 * width / w0 / 2)) * 2
    p = subprocess.run(["ffmpeg", "-v", "error", "-i", mp4, "-vf", "scale=%d:%d" % (width, h), "-f", "rawvideo",
                        "-pix_fmt", "rgb24", "-"], capture_output=True)
    a = np.frombuffer(p.stdout, np.uint8)
    n = a.size // (width * h * 3)
    return a[: n * width * h * 3].reshape(n, h, width, 3)


def to_px(pt, shape):
    h, w = shape[:2]
    return (pt[0] + 1) * 0.5 * w, (1 - pt[1]) * 0.5 * h


def box_of(e, shape):
    """the crop around the subject: from its place up its height, wide as it is tall, with a margin"""
    ox, oy = to_px(e["o"], shape)
    tx, ty = to_px(e["t"], shape)
    hgt = max(8.0, abs(oy - ty))
    x0, x1 = ox - hgt * 1.1, ox + hgt * 1.1
    y0, y1 = min(oy, ty) - hgt * 0.6, max(oy, ty) + hgt * 0.35
    h, w = shape[:2]
    return [int(max(0, x0)), int(max(0, y0)), int(min(w, x1)), int(min(h, y1))], (ox, oy), hgt


def components(c):
    """4-connected parts of a mask: a label array (0 = none) and each label's area"""
    h, w = c.shape
    on = c.ravel().tolist()
    lab = [0] * (h * w)
    areas = [0]
    for i0 in np.flatnonzero(c).tolist():
        if lab[i0]:
            continue
        n = len(areas)
        lab[i0] = n
        stack, area = [i0], 0
        while stack:
            i = stack.pop()
            area += 1
            x = i % w
            for j in (i - w, i + w, i - 1 if x > 0 else -1, i + 1 if x < w - 1 else -1):
                if 0 <= j < h * w and on[j] and not lab[j]:
                    lab[j] = n
                    stack.append(j)
        areas.append(area)
    return np.array(lab, np.int32).reshape(h, w), areas


def silhouette(img, box, thr=18, keep=0.25):
    x0, y0, x1, y1 = box
    c = img[y0:y1, x0:x1].max(axis=2) > thr
    if c.size == 0:
        return c
    # the character, not the effects the mask still draws (the run's dust, the swing's trail, sparkles: r68's first
    # Mario pairs failed shape/missing/facing on the GameCube's dust, which the remake draws apart): the biggest part
    # and any part at least `keep` of its size (a held hammer is part of the hand's)
    if c.any() and keep > 0:
        lab, areas = components(c)
        big = max(areas)
        c = np.isin(lab, [i for i, a in enumerate(areas) if i and a >= keep * big])
    # fill holes row-wise (dark outlines and eyes inside the body count as body)
    out = c.copy()
    for r in range(c.shape[0]):
        xs = np.flatnonzero(c[r])
        if xs.size >= 2:
            out[r, xs[0]: xs[-1] + 1] = True
    return out


def measure(sil, box, origin):
    if sil.size == 0 or not sil.any():
        return None
    ys, xs = np.nonzero(sil)
    x0, y0 = box[0], box[1]
    return {"area": float(sil.sum()), "top": y0 + ys.min(), "bottom": y0 + ys.max(), "cx": x0 + xs.mean(),
            "cy": y0 + ys.mean(), "h": float(ys.max() - ys.min() + 1), "feet": y0 + ys.max() - origin[1]}


def runs(flags, n):
    """the stretches of >= n consecutive True"""
    out, start = [], None
    for i, f in enumerate(flags + [False]):
        if f and start is None:
            start = i
        elif not f and start is not None:
            if i - start >= n:
                out.append((start, i - 1))
            start = None
    return out


def norm_sil(sil, size=48):
    if sil is None or sil.size == 0 or not sil.any():
        return None
    ys, xs = np.nonzero(sil)
    c = sil[ys.min(): ys.max() + 1, xs.min(): xs.max() + 1]
    return np.asarray(Image.fromarray(c.astype(np.uint8) * 255).resize((size, size))) > 127


def check_pair(run_on, run_off, base, subject, lag=0):
    """gates for one pair; base = 'ranim_x_y' (the mask rows are base_mask_on/off)"""
    res = {"pair": base, "gates": [], "notes": [], "frames": 0}
    mon, moff = base + "_mask_on", base + "_mask_off"
    lon = read_log(os.path.join(run_on, mon, "us", "log.txt"), subject)
    loff = read_log(os.path.join(run_off, moff, "us", "log.txt"), subject)
    if not lon or not loff:
        res["gates"].append(("nolog", "on %d / off %d frames logged" % (len(lon), len(loff))))
        return res, []
    gc_in_on = sorted(f for f, e in lon.items() if not e["rm"])
    if gc_in_on:
        res["gates"].append(("mix", "%d frames drew the GameCube model (first %d: %s)" % (
            len(gc_in_on), gc_in_on[0], lon[gc_in_on[0]]["anim"])))
    con, coff = clip_frames(run_on, mon), clip_frames(run_off, moff)
    if con is None or coff is None:
        res["gates"].append(("nolog", "no mask clip (on %s, off %s)" % (con is not None, coff is not None)))
        return res, []
    von, voff = decode(con[2]), decode(coff[2])
    rows = []
    for i in range(len(voff)):
        f = coff[0] + i * coff[1]
        j = (f - con[0]) // con[1] + lag
        if f not in loff or f not in lon or j < 0 or j >= len(von):
            continue
        eg, er = loff[f], lon[f]
        bg, og, hg = box_of(eg, voff[i].shape)
        br, orr, hr = box_of(er, von[j].shape)
        sg, sr = silhouette(voff[i], bg), silhouette(von[j], br)
        mg, mr = measure(sg, bg, og), measure(sr, br, orr)
        if mg is None or mr is None:
            continue
        rows.append({"f": f, "gc": mg, "rm": mr, "sg": sg, "sr": sr, "eg": eg, "er": er, "i": i, "j": j,
                     "bg": bg, "br": br})
    res["frames"] = len(rows)
    if len(rows) < 10:
        res["gates"].append(("nolog", "only %d frames with both silhouettes" % len(rows)))
        return res, rows
    # height: stand frames (by the GameCube clip's name), else all
    st = [r for r in rows if STAND.search(r["eg"]["anim"])] or rows
    ratio = float(np.median([r["rm"]["h"] / r["gc"]["h"] for r in st]))
    aratio = float(np.median([r["rm"]["area"] / r["gc"]["area"] for r in st]))
    res["notes"].append("height %.2f (stand frames %d), area %.2f" % (ratio, len(st), aratio))
    if not 0.90 <= ratio <= 1.12:
        res["gates"].append(("height", "%.2f of the GameCube's standing height" % ratio))
    fails = []
    # missing / extra parts
    rel = [(r["rm"]["area"] / r["gc"]["area"]) / aratio for r in rows]
    for name, flag in (("missing", [x < 0.70 for x in rel]), ("extra", [x > 1.45 for x in rel])):
        for a, b in runs(flag, 3):
            res["gates"].append((name, "frames %d..%d (%s): area %.2fx" % (
                rows[a]["f"], rows[b]["f"], rows[a]["eg"]["anim"], rel[a])))
            fails += [(rows[k], name) for k in range(a, b + 1)]
    # shape: the silhouettes, each scaled to its own box, differ far more than they do standing (a part missing or
    # extra, the wrong clip, an idle pose for a move)
    xs = []
    for r in rows:
        ng, nr = norm_sil(r["sg"]), norm_sil(r["sr"])
        xs.append(1.0 if ng is None or nr is None else float((ng ^ nr).mean()))
    base = float(np.median([xs[k] for k, r in enumerate(rows) if STAND.search(r["eg"]["anim"])] or [np.median(xs)]))
    res["notes"].append("shape base %.3f" % base)
    for a, b in runs([x > base + 0.10 for x in xs], 3):
        res["gates"].append(("shape", "frames %d..%d (%s): the silhouettes differ %.2f (standing %.2f)" % (
            rows[a]["f"], rows[b]["f"], rows[a]["eg"]["anim"], max(xs[a:b + 1]), base)))
        fails += [(rows[k], "shape") for k in range(a, b + 1)]
    # stuck pose / bind pose
    def changed(s0, s1):
        n0, n1 = norm_sil(s0), norm_sil(s1)
        if n0 is None or n1 is None:
            return 1.0
        return float((n0 ^ n1).mean())
    # (over 4 frames: at 60 fps one frame to the next moves little)
    same = [False] * min(4, len(rows))
    for k in range(4, len(rows)):
        same.append(changed(rows[k - 4]["sr"], rows[k]["sr"]) < 0.006 and
                    changed(rows[k - 4]["sg"], rows[k]["sg"]) > 0.02)
    for a, b in runs(same, 6):
        res["gates"].append(("tpose", "frames %d..%d (%s): the remake doesn't move, the GameCube does" % (
            rows[a]["f"], rows[b]["f"], rows[a]["eg"]["anim"])))
        fails += [(rows[k], "tpose") for k in range(a, b + 1)]
    # feet (only where the GameCube stands on its place: its feet within 3% of it)
    feet = []
    for r in rows:
        hgc = r["gc"]["h"]
        on_floor = abs(r["gc"]["feet"]) < 0.03 * hgc
        feet.append(on_floor and abs(r["rm"]["feet"] - r["gc"]["feet"]) > 0.06 * hgc)
    for a, b in runs(feet, 4):
        res["gates"].append(("feet", "frames %d..%d (%s): feet %+.0f px vs the GameCube's %+.0f" % (
            rows[a]["f"], rows[b]["f"], rows[a]["eg"]["anim"], rows[a]["rm"]["feet"], rows[a]["gc"]["feet"])))
        fails += [(rows[k], "feet") for k in range(a, b + 1)]
    # jitter
    jit = [False, False]
    for k in range(2, len(rows)):
        if rows[k]["f"] - rows[k - 2]["f"] != 2:
            jit.append(False)
            continue
        def d2(side, key):
            return abs(rows[k][side][key] - 2 * rows[k - 1][side][key] + rows[k - 2][side][key])
        hh = rows[k]["gc"]["h"]
        jit.append(max(d2("rm", "cx") - d2("gc", "cx"), d2("rm", "top") - d2("gc", "top")) > 0.04 * hh)
    if sum(jit) >= 3:
        ks = [k for k, x in enumerate(jit) if x]
        res["gates"].append(("jitter", "%d frames, first %d (%s)" % (len(ks), rows[ks[0]]["f"],
                                                                    rows[ks[0]]["eg"]["anim"])))
        fails += [(rows[k], "jitter") for k in ks[:12]]
    # facing
    flip = []
    for r in rows:
        ng, nr = norm_sil(r["sg"]), norm_sil(r["sr"])
        if ng is None or nr is None:
            flip.append(False)
            continue
        own = float((ng ^ nr).mean())
        mir = float((ng[:, ::-1] ^ nr).mean())
        flip.append(mir + 0.06 < own)
    for a, b in runs(flip, 6):
        res["gates"].append(("facing", "frames %d..%d (%s): the remake matches the GameCube mirrored" % (
            rows[a]["f"], rows[b]["f"], rows[a]["eg"]["anim"])))
        fails += [(rows[k], "facing") for k in range(a, b + 1)]
    # timing: the biggest silhouette change of each action stretch (by the GameCube clip name)
    acts = {}
    for k in range(1, len(rows)):
        an = rows[k]["eg"]["anim"]
        if STAND.search(an):
            continue
        dg = changed(rows[k - 1]["sg"], rows[k]["sg"])
        dr = changed(rows[k - 1]["sr"], rows[k]["sr"])
        acts.setdefault(an, []).append((rows[k]["f"], dg, dr))
    for an, lst in acts.items():
        if len(lst) < 6:
            continue
        fg = max(lst, key=lambda x: x[1])
        fr = max(lst, key=lambda x: x[2])
        if fg[1] > 0.08 and abs(fg[0] - fr[0]) > 4:
            res["gates"].append(("timing", "%s: GameCube's biggest change at %d, the remake's at %d" % (
                an, fg[0], fr[0])))
    return res, fails


def sil_img(r, side, size=96):
    s = r["sg"] if side == "gc" else r["sr"]
    im = Image.fromarray((s * 255).astype(np.uint8)).convert("RGB")
    im.thumbnail((size, size))
    out = Image.new("RGB", (size, size))
    out.paste(im, ((size - im.width) // 2, (size - im.height) // 2))
    return out


def fail_sheet(fails, path, cols=12):
    if not fails:
        return
    fails = fails[:cols * 6]
    rows_n = (len(fails) + cols - 1) // cols
    S = 96
    W = Image.new("RGB", (cols * S, rows_n * (2 * S + 14)), (40, 0, 0))
    d = ImageDraw.Draw(W)
    for k, (r, why) in enumerate(fails):
        x, y = (k % cols) * S, (k // cols) * (2 * S + 14)
        W.paste(sil_img(r, "gc", S), (x, y))
        W.paste(sil_img(r, "rm", S), (x, y + S))
        d.text((x + 2, y + 2 * S), "%d %s" % (r["f"], why), fill=(255, 64, 64))
    W.save(path, quality=85)


def judge_sheet(run_on, run_off, base, subject, path, every=4, f0=None, f1=None, cell=160, cols=10):
    """the character cropped from the shown clips: GameCube above, remake below, a frame number each (the
    characters-alone clips when the shown pair wasn't run)"""
    if not os.path.isdir(os.path.join(run_on, base + "_on")) and os.path.isdir(os.path.join(run_on, base + "_mask_on")):
        base += "_mask"
    lon = read_log(os.path.join(run_on, base + "_on", "us", "log.txt"), subject)
    loff = read_log(os.path.join(run_off, base + "_off", "us", "log.txt"), subject)
    con, coff = clip_frames(run_on, base + "_on"), clip_frames(run_off, base + "_off")
    if not lon or not loff or con is None or coff is None:
        print("sheet %s: missing log or clip" % base)
        return 0
    von, voff = decode(con[2]), decode(coff[2])
    cells = []
    for i in range(0, len(voff)):
        f = coff[0] + i * coff[1]
        if (f - coff[0]) % every or (f0 is not None and f < f0) or (f1 is not None and f > f1):
            continue
        j = (f - con[0]) // con[1]
        if f not in lon or f not in loff or j < 0 or j >= len(von):
            continue
        bg, _, _ = box_of(loff[f], voff[i].shape)
        br, _, _ = box_of(lon[f], von[j].shape)
        a = Image.fromarray(voff[i][bg[1]:bg[3], bg[0]:bg[2]])
        b = Image.fromarray(von[j][br[1]:br[3], br[0]:br[2]])
        cells.append((f, lon[f]["anim"], a, b))
    if not cells:
        return 0
    n = len(cells)
    rows_n = (n + cols - 1) // cols
    W = Image.new("RGB", (cols * cell, rows_n * (2 * cell + 14)), (20, 20, 20))
    d = ImageDraw.Draw(W)
    for k, (f, an, a, b) in enumerate(cells):
        x, y = (k % cols) * cell, (k // cols) * (2 * cell + 14)
        for img, yy in ((a, y), (b, y + cell)):
            if img.width and img.height:
                img = img.copy()
                img.thumbnail((cell, cell))
                W.paste(img, (x + (cell - img.width) // 2, yy + (cell - img.height) // 2))
        d.text((x + 2, y + 2 * cell), "%d %s" % (f, an[:18]), fill=(255, 255, 0))
    W.save(path, quality=85)
    return n


def pairs_in(run):
    out = set()
    for d in glob.glob(os.path.join(run, "ranim_*_mask_on")):
        out.add(os.path.basename(d)[: -len("_mask_on")])
    return sorted(out)


def subject_of(base):
    """the subject's file regex, by the row's name (ranim_<who>_<context>)"""
    subj = base[len("ranim_"):].rsplit("_", 1)[0]
    return SUBJECTS.get(subj, {}).get("file", ".")


def cmd_check(a):
    os.makedirs(a.out, exist_ok=True)
    found = {}
    for run in a.runs:  # newer runs win
        for b in pairs_in(run):
            found[b] = run
    out = []
    for base, run in sorted(found.items()):
        if a.only and not re.search(a.only, base):
            continue
        res, fails = check_pair(run, run, base, subject_of(base), a.lag)
        verdict = "FAIL" if res["gates"] else "PASS"
        fail_sheet(fails, os.path.join(a.out, base + "_fails.jpg"))
        if a.sheets:
            judge_sheet(run, run, base, subject_of(base), os.path.join(a.out, base + "_sheet.jpg"), a.every)
        out.append((base, verdict, res))
        print("%s %s (%d frames) %s | %s" % (verdict, base, res["frames"],
                                              "; ".join("%s: %s" % g for g in res["gates"]),
                                              "; ".join(res["notes"])))
    with open(os.path.join(a.out, "anim_gates.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["pair", "verdict", "frames", "gates", "notes"])
        for base, v, r in out:
            w.writerow([base, v, r["frames"], " | ".join("%s: %s" % g for g in r["gates"]), "; ".join(r["notes"])])
    with open(os.path.join(a.out, "status.md"), "w", newline="\n") as f:
        f.write("| pair | verdict | gates |\n|---|---|---|\n")
        for base, v, r in out:
            f.write("| %s | %s | %s |\n" % (base[6:], v, "; ".join(g[0] for g in r["gates"]) or "-"))


def cmd_sheet(a):
    os.makedirs(a.out, exist_ok=True)
    n = judge_sheet(a.run, a.run, a.pair, a.subject or subject_of(a.pair),
                    os.path.join(a.out, a.pair + "_sheet.jpg"), a.every, a.f0, a.f1, a.cell, a.cols)
    print("%d frames" % n)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = p.add_subparsers(dest="cmd", required=True)
    r = sp.add_parser("rows")
    r.add_argument("--out", default=os.path.join(ROOT, "tests", "port", "testpass"))
    r.add_argument("--only")
    c = sp.add_parser("check")
    c.add_argument("runs", nargs="+")
    c.add_argument("--out", required=True)
    c.add_argument("--only")
    c.add_argument("--lag", type=int, default=0)
    c.add_argument("--sheets", action="store_true")
    c.add_argument("--every", type=int, default=4)
    s = sp.add_parser("sheet")
    s.add_argument("run")
    s.add_argument("--pair", required=True)
    s.add_argument("--subject")
    s.add_argument("--every", type=int, default=4)
    s.add_argument("--from", dest="f0", type=int)
    s.add_argument("--to", dest="f1", type=int)
    s.add_argument("--cell", type=int, default=160)
    s.add_argument("--cols", type=int, default=10)
    s.add_argument("--out", required=True)
    a = p.parse_args()
    {"rows": cmd_rows, "check": cmd_check, "sheet": cmd_sheet}[a.cmd](a)


if __name__ == "__main__":
    main()
