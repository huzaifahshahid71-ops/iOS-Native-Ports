#!/usr/bin/env python3
"""Remake rooms: the per-pixel flicker sweep (every shown frame of a room, held still then walked, at 120 fps with a
phone's caps). A flicker is a pixel that goes A -> B -> A over three shown frames; this counts them per room and says
where they are, so each region can be put down to its object or material.

  flicker_sweep.py plan --out DIR [--rooms a,b | --areas gor,tik | --all] [--behind 3] [--plain] [--gc]
        [--size 480x270] [--frames 360] [--story 405] [--env K=V ...]
        writes one testpass row per room x variant into DIR/rows (rm_b<N>: remake rooms, TTYD_TEST_BEHIND=N; rm:
        remake rooms, a GPU keeping up; gc: remake rooms off, the same walk: the game's own blinking). Run them with
          TESTPASS_EXTRA_SCENARIOS=DIR/rows python tools/port/testpass.py run fsweep --run <run> --jobs 8
  flicker_sweep.py check RUN [--out DIR] [--keep]
        each row's burst: the share of toggling pixels (mean over the triples, held and walking apart), the worst
        triple, the toggling regions (boxes, at the burst's size) and a heat map DIR/<row>.png (the frame in grey,
        toggles in red); DIR/sweep.csv and DIR/sweep.md. Unless --keep, the burst's pictures are deleted after.
  flicker_sweep.py burst DIR [--heat out.png]
        one burst folder's numbers (as check, for a single run of the game)

The rows: the room at story 405 (TTYD_MAP/TTYD_STORY), the remake rooms dev flag and {remakedir}, TTYD_REMAKE_PHONE=1
(the phone's caps: every texture RGBA8, the phone tier), the frame rate 120, every shown frame captured
(TTYD_USER_SHOT_INBETWEEN=1). Mario holds still for HOLD frames, then walks right and back. A triple whose picture
changed for good over a quarter of its pixels (a fade, an exit, a battle's curtain) is not judged.
"""
import argparse
import csv
import glob
import json
import os
import shutil
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
ROOMS_JSON = os.path.join(ROOT, "tests", "port", "remake_score", "rooms.json")
HOLD = 150  # shown frames held still before the walk (the burst's first part)
# the toggle thresholds (luma 0..255): the middle frame differs from both neighbours by T_JUMP, the neighbours agree
# to T_SAME: a pixel that pops and comes back, not one an edge moves across
T_JUMP, T_SAME = 24, 8
EDGE = 20  # (a pan: the flat parts only, see burst_numbers)


def rooms_list(args):
    rooms = [r["room"] for r in json.load(open(ROOMS_JSON, encoding="utf-8"))["rooms"]]
    if args.rooms:
        want = args.rooms.split(",")
        return [r for r in want]
    if args.areas:
        want = set(args.areas.split(","))
        return [r for r in rooms if r.split("_")[0] in want]
    return rooms


def plan(args):
    rows = os.path.join(args.out, "rows")
    os.makedirs(rows, exist_ok=True)
    frames = args.frames
    walk = max(30, (frames - HOLD - 30) // 2)
    variants = []
    if args.behind:
        variants.append(("rm_b%d" % args.behind, {"TTYD_TEST_BEHIND": args.behind}, True))
    if args.plain:
        variants.append(("rm", {}, True))
    if args.gc:
        variants.append(("gc", {}, False))
    extra = dict(kv.split("=", 1) for kv in (args.env or []))
    n = 0
    for room in rooms_list(args):
        for tag, venv, rm in variants:
            env = {
                "TTYD_MAP": room, "TTYD_STORY": str(args.story), "TTYD_EXIT_FRAMES": 6000,
                "TTYD_WINDOW_SIZE": args.size, "TTYD_REMAKE_ROOT": "{remakedir}",
                "TTYD_REMAKE_PHONE": "1", "TTYD_FRAMERATE": 120,
                # (an iPhone 17 Pro's memory guard: its 3.4 GB limit, steps at its warnings)
                "TTYD_MEM_GUARD": "1", "TTYD_MEM_GUARD_LIMIT": "3375",
                "TTYD_USER_SHOT": "@flk:%d" % frames, "TTYD_USER_SHOT_INBETWEEN": 1,
                "TTYD_USER_SHOT_FORMAT": "bmp", "TTYD_USER_SHOT_DIR": "{out}/burst", "TTYD_GOD": "1",
            }
            if rm:
                env["TTYD_REMAKE_ROOMS_DEV"] = "1"
            env.update(venv)
            env.update(extra)
            s = {
                "desc": "flicker sweep (tools/port/flicker_sweep.py): %s, %s" % (room, tag),
                "groups": ["fsweep"], "versions": ["us"], "backend": "offscreen", "new": True,
                "user_from": "remake2d_prepare", "env": env,
                "settings": {"skip_scenes": 1, "skip_any_scene": 1, "remake_phone_tip": 1,
                             "remake_models_on": 1 if rm else 0, "remake_maps_on": 1 if rm else 0},
                "input": ["press_until_control b 900", "wait 60", "shot flk", "wait %d" % HOLD,
                          "hold right %d" % walk, "hold left %d" % walk, "wait %d" % (frames - HOLD - 2 * walk + 40),
                          "end"],
                "log_must": ["^\\[input\\] end$"], "log_must_not": ["OSPanic"],
                "timeout": 420, "shots_unchecked": True,
            }
            with open(os.path.join(rows, "fsweep_%s__%s.json" % (room, tag)), "w", encoding="utf-8") as fh:
                json.dump(s, fh, indent=1)
            n += 1
    print("%d rows in %s" % (n, rows))


def burst_numbers(bdir, heat=None):
    """{frames, held, walk, worst, regions} for one burst folder (bmp or png, in shown order)"""
    import numpy as np
    from PIL import Image
    files = sorted(glob.glob(os.path.join(bdir, "*.bmp")) + glob.glob(os.path.join(bdir, "*.png")))
    if len(files) < 3:
        return {"frames": len(files)}

    def luma(p):
        a = np.asarray(Image.open(p).convert("RGB"), dtype=np.float32)
        return 0.2126 * a[..., 0] + 0.7152 * a[..., 1] + 0.0722 * a[..., 2]

    def shift(x, y):
        # the picture's own shift from x to y (phase correlation, whole pixels): the camera's pan
        spec = np.fft.fft2(y) * np.conj(np.fft.fft2(x))
        r = np.fft.ifft2(spec / (np.abs(spec) + 1e-9)).real
        dy, dx = np.unravel_index(int(r.argmax()), r.shape)
        dy = int(dy - r.shape[0] if dy > r.shape[0] // 2 else dy)
        dx = int(dx - r.shape[1] if dx > r.shape[1] // 2 else dx)
        return (dy, dx) if abs(dx) <= 48 and abs(dy) <= 48 else (0, 0)

    lum = [luma(files[0]), luma(files[1])]
    acc = np.zeros(lum[0].shape, np.float32)
    held, walk, worst, judged = [], [], (0.0, -1), 0
    back = []  # the camera stepping back: a pan one way, the next picture the other way (judder)
    prev = shift(lum[0], lum[1])
    for i in range(2, len(files)):
        lum.append(luma(files[i]))
        a, b, c = lum[-3], lum[-2], lum[-1]
        if lum[-1].shape != a.shape:
            lum = lum[-1:]
            continue
        if float((np.abs(c - a) > 40).mean()) > 0.25:
            lum = lum[-2:]
            prev = (0, 0)
            continue  # a fade, a cut, an exit: not judged
        s1, s2 = prev, shift(b, c)
        prev = s2
        for k in (0, 1):
            if s1[k] * s2[k] < 0 and max(abs(s1[k]), abs(s2[k])) >= 2:
                back.append(i - 1)
                break
        # (a and c moved onto b by the pan: a pixel that pops and comes back, not one the pan carries)
        a2 = np.roll(a, s1, axis=(0, 1))
        c2 = np.roll(c, (-s2[0], -s2[1]), axis=(0, 1))
        m = np.ones(b.shape, bool)
        for (dy, dx) in (s1, (-s2[0], -s2[1])):
            if dy > 0:
                m[:dy, :] = False
            elif dy < 0:
                m[dy:, :] = False
            if dx > 0:
                m[:, :dx] = False
            elif dx < 0:
                m[:, dx:] = False
        if s1 != (0, 0) or s2 != (0, 0):
            # (a pan's part-pixel steps toggle every edge and texel of the picture: while it moves, only the
            # picture's flat parts are judged, where a light, a shadow or a surface that pops still shows; the
            # neighbourhood's spread in all three pictures under EDGE)
            def spread(x):
                p = np.pad(x, 1, mode="edge")
                st = np.stack([p[1 + dy:p.shape[0] - 1 + dy, 1 + dx:p.shape[1] - 1 + dx]
                               for dy in (-1, 0, 1) for dx in (-1, 0, 1)])
                return st.max(axis=0) - st.min(axis=0)
            m &= (spread(a2) < EDGE) & (spread(b) < EDGE) & (spread(c2) < EDGE)
        t = (np.abs(b - a2) > T_JUMP) & (np.abs(b - c2) > T_JUMP) & (np.abs(c2 - a2) < T_SAME) & m
        share = float(t.mean())
        acc += t
        judged += 1
        (held if i - 1 < HOLD else walk).append(share)
        if share > worst[0]:
            worst = (share, i - 1)
        lum = lum[-2:]
    out = {"frames": len(files), "judged": judged,
           "held": round(100 * sum(held) / max(1, len(held)), 4), "walk": round(100 * sum(walk) / max(1, len(walk)), 4),
           "worst": round(100 * worst[0], 3), "worst_frame": worst[1], "backsteps": len(back),
           "back_at": back[:12]}
    # regions: pixels that toggled in at least 2% of the judged triples (or 3), boxes of their 8 px blocks
    thr = max(3, 0.02 * judged)
    hot = acc >= thr
    out["hot_px"] = round(100 * float(hot.mean()), 3)
    regs = []
    if hot.any():
        h, w = hot.shape
        bh, bw = (h + 7) // 8, (w + 7) // 8
        blk = np.zeros((bh, bw), bool)
        ys, xs = np.nonzero(hot)
        blk[ys // 8, xs // 8] = True
        seen = np.zeros_like(blk)
        for y0 in range(bh):
            for x0 in range(bw):
                if blk[y0, x0] and not seen[y0, x0]:
                    stack, cells = [(y0, x0)], []
                    seen[y0, x0] = True
                    while stack:
                        y, x = stack.pop()
                        cells.append((y, x))
                        for dy in (-1, 0, 1):
                            for dx in (-1, 0, 1):
                                yy, xx = y + dy, x + dx
                                if 0 <= yy < bh and 0 <= xx < bw and blk[yy, xx] and not seen[yy, xx]:
                                    seen[yy, xx] = True
                                    stack.append((yy, xx))
                    cy = [c[0] for c in cells]
                    cx = [c[1] for c in cells]
                    box = (min(cx) * 8, min(cy) * 8, (max(cx) + 1) * 8, (max(cy) + 1) * 8)
                    px = int(hot[box[1]:box[3], box[0]:box[2]].sum())
                    regs.append({"box": box, "px": px, "hits": int(acc[box[1]:box[3], box[0]:box[2]].max())})
        regs.sort(key=lambda r: -r["px"])
    out["regions"] = regs[:12]
    if heat:
        base = np.asarray(Image.open(files[min(len(files) - 1, max(1, out["worst_frame"]))]).convert("RGB"),
                          dtype=np.float32)
        g = base.mean(axis=2, keepdims=True) * 0.6
        img = np.repeat(g, 3, axis=2)
        k = np.clip(acc / max(1.0, float(acc.max())), 0, 1)
        k = np.where(acc > 0, np.maximum(k, 0.35), 0)
        img[..., 0] = np.maximum(img[..., 0], 255 * k)
        img[..., 1] *= 1 - k
        img[..., 2] *= 1 - k
        Image.fromarray(np.concatenate([base, img], axis=1).astype(np.uint8)).save(heat)
        # the worst triple, side by side, for a look at what toggled
        wf = out["worst_frame"]
        if wf >= 1:
            trip = [np.asarray(Image.open(files[j]).convert("RGB")) for j in (wf - 1, wf, wf + 1)]
            Image.fromarray(np.concatenate(trip, axis=1)).save(heat.replace(".png", "_worst.png"))
    return out


def row_numbers(d, out, keep=False):
    """one finished row's numbers (its burst and its log), kept as <out>/<row>.json so the burst can go: a whole
    sweep's bursts (a few hundred MB a row) don't fit on a disk at once"""
    name = os.path.basename(os.path.dirname(d))[len("fsweep_"):]
    room, tag = name.split("__")
    kept = os.path.join(out, name + ".json")
    b = os.path.join(d, "burst")
    if os.path.exists(kept) and not os.path.isdir(b):
        return json.load(open(kept, encoding="utf-8"))
    n = burst_numbers(b, heat=os.path.join(out, name + ".png")) if os.path.isdir(b) else {"frames": 0}
    log = os.path.join(d, "log.txt")
    if os.path.exists(log):
        t = open(log, encoding="utf-8", errors="replace").read()
        lines = t.splitlines()
        n["texcheck"] = len([l for l in lines if "texcheck" in l])
        n["texcheck_first"] = [l for l in lines if "texcheck" in l][:6]
        n["left_out"] = len([l for l in lines if "draw(s) left out" in l])
        n["spilled"] = len([l for l in lines if "goes on in host memory" in l])
        n["mem_steps"] = len([l for l in lines if l.startswith("[memory]") and "step" in l])
        n["crash"] = "*** crash" in t
    r = dict(room=room, tag=tag, **n)
    json.dump(r, open(kept, "w", encoding="utf-8"), indent=1)
    if not keep and os.path.isdir(b):
        shutil.rmtree(b, ignore_errors=True)
    return r


def watch(args):
    """while a sweep runs: each row as it finishes (its result.json written) measured and its burst deleted"""
    import time
    run = args.run if os.path.isdir(args.run) else os.path.join(ROOT, "local-docs", "testpass", args.run)
    out = os.path.join(run, "_fsweep")
    os.makedirs(out, exist_ok=True)
    while True:
        for d in sorted(glob.glob(os.path.join(run, "fsweep_*", "us"))):
            if os.path.exists(os.path.join(d, "result.json")) and os.path.isdir(os.path.join(d, "burst")):
                try:
                    row_numbers(d, out)
                except Exception as e:  # (a half-written picture: the next pass)
                    print("watch:", d, e, flush=True)
        if os.path.exists(os.path.join(run, "_fsweep_done")):
            return
        time.sleep(15)


def check(args):
    run = args.run if os.path.isdir(args.run) else os.path.join(ROOT, "local-docs", "testpass", args.run)
    out = args.out or os.path.join(run, "_fsweep")
    os.makedirs(out, exist_ok=True)
    res = [row_numbers(d, out, args.keep) for d in sorted(glob.glob(os.path.join(run, "fsweep_*", "us")))]
    cols = ["room", "tag", "frames", "judged", "held", "walk", "worst", "worst_frame", "hot_px", "backsteps",
            "texcheck", "left_out", "spilled", "mem_steps", "crash"]
    with open(os.path.join(out, "sweep.csv"), "w", newline="", encoding="utf-8") as fh:
        w = csv.writer(fh)
        w.writerow(cols + ["regions"])
        for r in res:
            w.writerow([r.get(c, "") for c in cols] + [json.dumps(r.get("regions", []))])
    res.sort(key=lambda r: -(r.get("held", 0) + r.get("walk", 0)))
    with open(os.path.join(out, "sweep.md"), "w", encoding="utf-8") as fh:
        fh.write("| room | variant | frames | held % | walk % | worst % | hot px % | camera backsteps | texcheck | "
                 "top regions (x0,y0,x1,y1 px) |\n")
        fh.write("|---|---|---|---|---|---|---|---|---|---|\n")
        for r in res:
            regs = "; ".join("%s %d" % (tuple(g["box"]), g["px"]) for g in r.get("regions", [])[:3])
            fh.write("| %s | %s | %s | %s | %s | %s | %s | %s | %s | %s |\n" % (
                r["room"], r["tag"], r.get("frames", 0), r.get("held", "-"), r.get("walk", "-"), r.get("worst", "-"),
                r.get("hot_px", "-"), r.get("backsteps", "-"), r.get("texcheck", "-"), regs))
    for r in res[:40]:
        print("%-8s %-6s frames %4s held %7s%% walk %7s%% worst %6s%% hot %6s%% back %3s tex %s out %s %s" % (
            r["room"], r["tag"], r.get("frames", 0), r.get("held", "-"), r.get("walk", "-"), r.get("worst", "-"),
            r.get("hot_px", "-"), r.get("backsteps", "-"), r.get("texcheck", "-"), r.get("left_out", "-"),
            [tuple(g["box"]) for g in r.get("regions", [])[:3]]))
    print("->", out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("plan")
    p.add_argument("--out", required=True)
    p.add_argument("--rooms")
    p.add_argument("--areas")
    p.add_argument("--all", action="store_true")
    p.add_argument("--behind", type=int, default=3)
    p.add_argument("--plain", action="store_true")
    p.add_argument("--gc", action="store_true")
    p.add_argument("--size", default="480x270")
    p.add_argument("--frames", type=int, default=360)
    p.add_argument("--story", type=int, default=405)
    p.add_argument("--env", action="append")
    c = sub.add_parser("check")
    c.add_argument("run")
    c.add_argument("--out")
    c.add_argument("--keep", action="store_true")
    wa = sub.add_parser("watch")
    wa.add_argument("run")
    b = sub.add_parser("burst")
    b.add_argument("dir")
    b.add_argument("--heat")
    a = ap.parse_args()
    if a.cmd == "plan":
        plan(a)
    elif a.cmd == "check":
        check(a)
    elif a.cmd == "watch":
        watch(a)
    else:
        print(json.dumps(burst_numbers(a.dir, a.heat), indent=1))


if __name__ == "__main__":
    sys.exit(main())
