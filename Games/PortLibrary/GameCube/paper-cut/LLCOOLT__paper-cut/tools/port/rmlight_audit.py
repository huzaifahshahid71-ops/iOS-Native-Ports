#!/usr/bin/env python3
"""The remake look's lighting review set: the same ~45 shots every round (tools/port/rmlight_audit_rows.json),
each with the remake look On at Full and with the GameCube look, measured region by region.

  rmlight_audit.py rows [--dir DIR]
        writes the set as test pass scenarios (rmla_<row>__rm.json / __gc.json, group "rmlight_audit") into DIR
        (default local-docs/rmlight_audit_rows/, not committed); run them with
          TESTPASS_EXTRA_SCENARIOS=DIR tools/port/testpass.py run rmlight_audit --run NAME --versions us
  rmlight_audit.py judge RUN [--out DIR] [--base BASERUN] [--notes NOTES.json]
        RUN: the test pass run's folder (local-docs/testpass/NAME); the stills are the pictures as presented
        ($TTYD_SHOT_FINAL: NAME_final.png, post-effects and all, 1280x720). --base: the remake rows' run on an
        earlier build (group rmlight_audit_rm), each hit then REGRESSION or PRE-EXISTING against it and the sheets
        GC | before | now; --notes: hits judged by eye, boxed on the flagged sheet with the rule hits.
        DIR/metrics.json + metrics.csv: per shot and per
        region (3x3: top/mid/bottom x left/centre/right) the mean luma (0..255, BT.601), the share of crushed pixels
        (luma < 16) and of blown ones (luma > 245), the mean chroma (b-y, r-y: + is blue / red), the remake's mean
        against the GameCube's in the same region, and the change between the row's two frames (10 frames apart:
        the share of pixels whose luma moved more than 24, and the 16x16 cell that moved most); DIR/flags.csv the
        rule hits (below); DIR/sheet_all.jpg (every row: GameCube | remake) and DIR/sheet_flagged.jpg (flagged rows
        only, each hit region boxed in red with its rule).

Rules (ours, tuned by eye on the 11-26 set): crush (a region > 35% crushed where the GameCube's is < 15%),
dark (a region's mean under 0.5x the GameCube's, the GameCube's over 40), blown (> 8% blown where the GameCube's
< 2%), bright (a region's mean over 1.6x the GameCube's and over 200), cast (the frame's chroma differs from the
GameCube's by more than 12 in b-y or r-y: a lost or wrong cast), pop (> 3% of pixels change by > 24 between the
two frames, the GameCube's < 1%).
"""
import argparse
import csv
import glob
import json
import os
import sys

import numpy as np
from PIL import Image, ImageDraw, ImageFont

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
ROWS = os.path.join(ROOT, "tools", "port", "rmlight_audit_rows.json")
SIZE = "1280x720"
BASE_SET = {"widescreen": 1, "aspect_ratio": 6, "skip_scenes": 1, "skip_any_scene": 1, "msaa": 0}
LOOK = {
    # (remake_look / remake_rooms in the old numbers the test rows use: 1 = On; the game maps them to On, On)
    "rm": {"remake_look": 1, "remake_rooms": 1, "remake_menus": 1, "remake_r_light": 0, "remake_c_detail": 0},
    "gc": {"remake_look": 0, "remake_rooms": 0, "remake_menus": 0},
}
GAP = 10  # frames between a row's two stills


def two(name):
    return [f"shot {name}_a", f"wait {GAP}", f"shot {name}_b"]


def inputs(r):
    kind = r.get("input", "room")
    m = r.get("map")
    if kind == "room":
        return [f"wait_map {m} 900", "wait 200"] + two("s") + ["wait 5", "end"]
    if kind.startswith("door:"):
        hit = kind[5:]
        return [f"wait_map {m} 900", "wait 120", f"goto {hit}", "wait 20", "stick 0 60 4", "wait 2", "press a",
                "wait 150", "press_until_control b 300", "wait 90"] + two("s") + ["wait 5", "end"]
    if kind.startswith("battle"):
        aud = kind.endswith(":audience")
        return ([f"wait_map {m} 900", "wait 160", "press_until_control b 900", "wait 30"] +
                (["stars 0xff", "audience 150"] if aud else []) +
                ["battle 0", "wait_seq 4 1500", "wait 300"] + two("s") + ["wait 5", "end"])
    if kind == "levelup":
        return [f"wait_map {m} 900", "wait 160", "press_until_control b 1500", "wait 30", "starpoints 99",
                "battle 0", "wait_seq 4 1500", "dev until lvend 30000", "dev wait 60",
                "dev mash key right lvup 900", "dev wait 30"] + two("s") + ["wait 5", "end"]
    if kind.startswith("event:"):
        _, _, frames = kind.split(":")
        out, t = [], 0
        for k, f in enumerate(int(x) for x in frames.split(",")):
            out += [f"wait {f - t}"] + two(f"s{k}")
            t = f + GAP
        return out + ["wait 5", "end"]
    raise SystemExit(f"{r['name']}: unknown input {kind}")


def shots_of(r):
    kind = r.get("input", "room")
    if kind.startswith("event:"):
        n = len(kind.split(":")[2].split(","))
        return [f"s{k}_{ab}" for k in range(n) for ab in "ab"]
    return ["s_a", "s_b"]


def scenario(r, look):
    env = {"TTYD_WINDOW_SIZE": SIZE, "TTYD_SHOT_FINAL": "1", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 40000, "TTYD_AUTO_TEXT": "1"}
    kind = r.get("input", "room")
    if kind.startswith("event:"):
        env["TTYD_EVENT"] = int(kind.split(":")[1])
    else:
        env["TTYD_MAP"] = r["map"]
        env["TTYD_STORY"] = str(r.get("story", 405))
    if kind == "levelup":
        env.update({"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_GOD": "1",
                    "TTYD_GOD_POWER": "10", "TTYD_AUTO_LVUP_OFF": "1"})
    if look == "rm":
        env.update({"TTYD_REMAKE_ROOT": "{remakedir}", "TTYD_REMAKE_QUALITY": "high"})
    env.update(r.get("env", {}))
    return {
        "desc": f"Remake light review set ({r['kind']}): {r['name']}, {'remake look Full' if look == 'rm' else 'GameCube look'}; "
                f"should read as: {r['want']} (tools/port/rmlight_audit.py)",
        "groups": ["rmlight_audit", f"rmlight_audit_{look}"],
        "versions": ["us"],
        "backend": "offscreen",
        "new": True,
        "env": env,
        "settings": dict(BASE_SET, **LOOK[look], **r.get("settings", {})),
        "input": inputs(r),
        "expect_shots": shots_of(r),
        "exit": "any",
        "timeout": 600,
        "log_must": ["^\\[input\\] end$"],
    }


def cmd_rows(a):
    rows = json.load(open(ROWS, encoding="utf-8"))["rows"]
    os.makedirs(a.dir, exist_ok=True)
    for f in glob.glob(os.path.join(a.dir, "rmla_*.json")):
        os.remove(f)
    for r in rows:
        for look in LOOK:
            with open(os.path.join(a.dir, f"rmla_{r['name']}__{look}.json"), "w", encoding="utf-8") as f:
                json.dump(scenario(r, look), f, indent=1)
    print(f"{len(rows)} rows, {2 * len(rows)} scenarios in {a.dir}")


# ------------------------------------------------------------------------------------------------ judge ---
RN = ["top", "mid", "bottom"]
CN = ["left", "centre", "right"]


def ycc(path):
    im = np.asarray(Image.open(path).convert("RGB"), dtype=np.float32)
    r, g, b = im[..., 0], im[..., 1], im[..., 2]
    y = 0.299 * r + 0.587 * g + 0.114 * b
    return y, b - y, r - y


def regions(y, cb, cr):
    h, w = y.shape
    out = {}
    for i in range(3):
        for j in range(3):
            sl = (slice(i * h // 3, (i + 1) * h // 3), slice(j * w // 3, (j + 1) * w // 3))
            yy = y[sl]
            out[f"{RN[i]}-{CN[j]}"] = {"mean": round(float(yy.mean()), 1),
                                      "crush": round(float((yy < 16).mean()) * 100, 1),
                                      "blown": round(float((yy > 245).mean()) * 100, 1),
                                      "cb": round(float(cb[sl].mean()), 1), "cr": round(float(cr[sl].mean()), 1)}
    return out


def change(y0, y1):
    d = np.abs(y0 - y1)
    pct = float((d > 24).mean()) * 100
    h, w = d.shape
    c = 16
    cells = d[:h // c * c, :w // c * c].reshape(h // c, c, w // c, c).mean(axis=(1, 3))
    k = np.unravel_index(np.argmax(cells), cells.shape)
    return round(pct, 2), [int(k[1] * c), int(k[0] * c), round(float(cells[k]), 1)]


def find_shot(run, scen, name):
    """the still as presented (NAME_final.png: post-effects and all, the window's size; $TTYD_SHOT_FINAL), never
    the 640x480 EFB copy beside it, which is before the remake's grading and bloom"""
    for n in (name + "_final",):
        hits = glob.glob(os.path.join(run, scen, "us", "shots", n + ".png")) + \
            glob.glob(os.path.join(run, scen, "us", "shots", "*__" + n + ".png")) + \
            glob.glob(os.path.join(run, scen, "*", "shots", n + ".png"))
        if hits:
            return hits[0]
    return None


def judge_pair(rm, gc, rmch, gcch):
    flags = []
    for k, v in rm["regions"].items():
        g = gc["regions"][k]
        if v["crush"] > 35 and g["crush"] < 15:
            flags.append(("crush", k, f"crushed {v['crush']}% (GC {g['crush']}%), mean {v['mean']} (GC {g['mean']})"))
        elif g["mean"] > 40 and v["mean"] < 0.5 * g["mean"]:
            flags.append(("dark", k, f"mean {v['mean']} vs GC {g['mean']} ({v['mean'] / g['mean']:.2f}x), crushed {v['crush']}%"))
        if v["blown"] > 8 and g["blown"] < 2:
            flags.append(("blown", k, f"blown {v['blown']}% (GC {g['blown']}%), mean {v['mean']} (GC {g['mean']})"))
        elif v["mean"] > 200 and g["mean"] > 0 and v["mean"] > 1.6 * g["mean"]:
            flags.append(("bright", k, f"mean {v['mean']} vs GC {g['mean']} ({v['mean'] / g['mean']:.2f}x)"))
    for ch, nm in (("cb", "blue(+)/yellow(-)"), ("cr", "red(+)/cyan(-)")):
        if abs(rm["frame"][ch] - gc["frame"][ch]) > 12:
            flags.append(("cast", "frame", f"{nm} {rm['frame'][ch]} vs GC {gc['frame'][ch]}"))
    if rmch[0] > 3 and gcch[0] < 1:
        flags.append(("pop", "cell", f"{rmch[0]}% of pixels moved >24 in {GAP} frames (GC {gcch[0]}%), worst 16px cell at {rmch[1][:2]} by {rmch[1][2]}"))
    return flags


def measure(pa, pb):
    y, cb, cr = ycc(pa)
    m = {"path": pa, "path_b": pb, "regions": regions(y, cb, cr),
         "frame": {"mean": round(float(y.mean()), 1), "crush": round(float((y < 16).mean()) * 100, 1),
                   "cb": round(float(cb.mean()), 1), "cr": round(float(cr.mean()), 1)}}
    m["change"] = change(y, ycc(pb)[0]) if pb else [0.0, [0, 0, 0]]
    return m


def box_stats(m, box):
    """mean luma and crushed share inside a box (fractions of the frame) of a measured still"""
    y = ycc(m["path"])[0]
    h, w = y.shape
    yy = y[int(box[1] * h):int(box[3] * h), int(box[0] * w):int(box[2] * w)]
    return round(float(yy.mean()), 1), round(float((yy < 16).mean()) * 100, 1)


def status(ent, f):
    """REGRESSION: the hit is worse now than in the baseline run (--base: the build before the change) by our
    margins; PRE-EXISTING: about the same there; "?" with no baseline still. A note's box (judged by eye) gets its
    mean luma / crushed share now and in the baseline: "moved" when they differ by over 15% or 10 points (the eye
    decides which way), else PRE-EXISTING"""
    b, rm = ent.get("base"), ent.get("rm")
    if not b or not rm:
        return "?"
    rule, reg = f[0], f[1]
    if reg.startswith("box:"):
        box = [float(v) for v in reg[4:].split(",")]
        (m1, c1), (m0, c0) = box_stats(rm, box), box_stats(b, box)
        moved = abs(m1 - m0) > 0.15 * max(m0, 8) or abs(c1 - c0) > 10
        return ("moved" if moved else "PRE-EXISTING") + f" (box mean {m1}, crushed {c1}%; base {m0}, {c0}%)"
    if rule == "cast":
        ch = "cb" if f[2].startswith("blue") else "cr"
        g = ent["gc"]["frame"][ch]
        d1, d0 = abs(rm["frame"][ch] - g), abs(b["frame"][ch] - g)
        return ("REGRESSION" if d1 - d0 > 6 else "PRE-EXISTING") + f" (base {b['frame'][ch]})"
    if rule == "pop":
        return ("REGRESSION" if rm["change"][0] > 2 * b["change"][0] + 1 else "PRE-EXISTING") + f" (base {b['change'][0]}%)"
    v, v0 = rm["regions"].get(reg), b["regions"].get(reg)
    if not v or not v0:
        return "?"
    worse = {"crush": v["crush"] - v0["crush"] > 10, "dark": v["mean"] < 0.8 * v0["mean"],
             "blown": v["blown"] - v0["blown"] > 5, "bright": v["mean"] > 1.15 * v0["mean"]}.get(rule, False)
    return ("REGRESSION" if worse else "PRE-EXISTING") + \
        f" (base mean {v0['mean']}, crushed {v0['crush']}%, blown {v0['blown']}%)"


def cmd_judge(a):
    rows = json.load(open(ROWS, encoding="utf-8"))["rows"]
    notes = json.load(open(a.notes, encoding="utf-8")) if a.notes else []
    out = a.out or os.path.join(a.run, "rmlight_audit")
    os.makedirs(out, exist_ok=True)
    res, allflags = [], []
    for r in rows:
        for s in shots_of(r)[::2]:
            base = s[:-2]
            ent = {"row": r["name"], "kind": r["kind"], "want": r["want"], "shot": base}
            ok = True
            for look in LOOK:
                pa = find_shot(a.run, f"rmla_{r['name']}__{look}", base + "_a")
                pb = find_shot(a.run, f"rmla_{r['name']}__{look}", base + "_b")
                if not pa:
                    ent[look] = None
                    ok = False
                    continue
                ent[look] = measure(pa, pb)
            if a.base:
                pa = find_shot(a.base, f"rmla_{r['name']}__rm", base + "_a")
                pb = find_shot(a.base, f"rmla_{r['name']}__rm", base + "_b")
                ent["base"] = measure(pa, pb) if pa else None
            ent["flags"] = judge_pair(ent["rm"], ent["gc"], ent["rm"]["change"], ent["gc"]["change"]) if ok else \
                [("nocapture", "frame", "a still missing: " + ", ".join(k for k in LOOK if not ent.get(k)))]
            for n in notes:
                if n["row"] == r["name"] and n.get("shot", "s") == base:
                    ent["flags"].append((n["rule"], "box:" + ",".join(str(v) for v in n["box"]), n["what"]))
            ent["flags"] = [tuple(f) + (status(ent, f),) for f in ent["flags"]]
            for f in ent["flags"]:
                allflags.append([r["name"], base, r["kind"], *f])
            res.append(ent)
    json.dump(res, open(os.path.join(out, "metrics.json"), "w"), indent=1)
    with open(os.path.join(out, "metrics.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["row", "shot", "look", "region", "mean", "crush%", "blown%", "cb", "cr", "gc_mean", "rm/gc"])
        for e in res:
            if not (e.get("rm") and e.get("gc")):
                continue
            for k, v in e["rm"]["regions"].items():
                g = e["gc"]["regions"][k]
                w.writerow([e["row"], e["shot"], "rm", k, v["mean"], v["crush"], v["blown"], v["cb"], v["cr"], g["mean"],
                            round(v["mean"] / g["mean"], 2) if g["mean"] else ""])
    with open(os.path.join(out, "flags.csv"), "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["row", "shot", "kind", "rule", "region", "numbers", "vs baseline"])
        w.writerows(allflags)
    sheets(res, out)
    print(f"{len(res)} shots, {len(allflags)} rule hits -> {out}")


def box_of(region, w, h):
    if region.startswith("box:"):
        b = [float(v) for v in region[4:].split(",")]
        return (int(b[0] * w), int(b[1] * h), int(b[2] * w), int(b[3] * h))
    if region in ("frame", "cell"):
        return None
    i, j = RN.index(region.split("-")[0]), CN.index(region.split("-")[1])
    return (j * w // 3, i * h // 3, (j + 1) * w // 3 - 1, (i + 1) * h // 3 - 1)


def sheets(res, out, tw=480):
    th = tw * 9 // 16
    try:
        font = ImageFont.truetype("arial.ttf", 14)
    except OSError:
        font = ImageFont.load_default()

    def tile(e, look, marks):
        p = e.get(look) and e[look]["path"]
        im = Image.open(p).convert("RGB").resize((tw, th)) if p else Image.new("RGB", (tw, th), (60, 0, 60))
        d = ImageDraw.Draw(im)
        for rule, reg, *_ in marks:
            b = box_of(reg, tw, th)
            if b:
                d.rectangle(b, outline=(255, 0, 0), width=3)
                d.text((b[0] + 4, b[1] + 3), rule, fill=(255, 40, 40), font=font)
            elif reg == "cell" and e.get(look):
                x, y = e[look]["change"][1][:2]
                sx, sy = tw / 1280, th / 720
                d.ellipse((x * sx - 18, y * sy - 18, x * sx + 34, y * sy + 34), outline=(255, 0, 0), width=3)
            else:
                d.rectangle((1, 1, tw - 2, th - 2), outline=(255, 160, 0), width=3)
                d.text((6, th - 20), rule, fill=(255, 160, 0), font=font)
        return im

    def sheet(ents, path, flagged):
        three = any(e.get("base") for e in ents)
        k = 3 if three else 2
        cols, lab = 2, 22
        img = Image.new("RGB", (cols * tw * k + 10, len(ents) * (th + lab)), (20, 20, 20))
        for n, e in enumerate(ents):
            x0 = (n % cols) * (tw * k + 10)
            y0 = (n // cols) * (th + lab)
            ImageDraw.Draw(img).text((x0 + 4, y0 + 3), f"{e['row']} {e['shot']}  [{e['kind']}]  GC | " +
                                     ("before | " if three else "") + "remake" +
                                     (f"  flags: {', '.join(sorted({f[0] for f in e['flags']}))}" if e["flags"] else ""),
                                     fill=(230, 230, 230), font=font)
            img.paste(tile(e, "gc", []), (x0, y0 + lab))
            if three:
                img.paste(tile(e, "base", []), (x0 + tw, y0 + lab))
            img.paste(tile(e, "rm", e["flags"] if flagged else []), (x0 + tw * (k - 1), y0 + lab))
        img = img.crop((0, 0, img.width, ((len(ents) + cols - 1) // cols) * (th + lab)))
        img.save(path, quality=88)

    sheet(res, os.path.join(out, "sheet_all.jpg"), False)
    sheet([e for e in res if e["flags"]], os.path.join(out, "sheet_flagged.jpg"), True)


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sp = p.add_subparsers(dest="cmd", required=True)
    r = sp.add_parser("rows")
    r.add_argument("--dir", default=os.path.join(ROOT, "local-docs", "rmlight_audit_rows"))
    j = sp.add_parser("judge")
    j.add_argument("run")
    j.add_argument("--out")
    j.add_argument("--base", help="the same set's run on the build before (a baseline): each hit REGRESSION or "
                                   "PRE-EXISTING against it")
    j.add_argument("--notes", help="hits judged by eye: a JSON list of {row, shot, rule, box: [fx0, fy0, fx1, fy1], "
                                    "what} (fractions of the frame), boxed on the flagged sheet")
    a = p.parse_args()
    {"rows": cmd_rows, "judge": cmd_judge}[a.cmd](a)


if __name__ == "__main__":
    sys.exit(main())
