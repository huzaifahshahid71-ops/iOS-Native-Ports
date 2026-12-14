#!/usr/bin/env python3
"""The remake look's light and flicker census: every remake room, held still (no input, the camera at rest), as a
burst of consecutive presented frames (post-effects and all), measured for flicker and brightness.

  remake_light_census.py run --out DIR [--rooms a,b|--areas gor,tik] [--looks phone,high,gc] [--jobs 2]
        [--frames 64] [--settle 300] [--exe EXE] [--env K=V ...]
        one game per room x look, TTYD_OFFSCREEN, TTYD_FAST, a fresh user dir (skip_intro=1, fullscreen=0):
          phone  the remake look at the phone tier (TTYD_REMAKE_PHONE=1, Auto: Balanced, 3 lamps), 1300x600
          high   the remake look at High (TTYD_REMAKE_QUALITY=high, 7 lamps), 960x540
          gc     the GameCube look, 960x540 (the brightness reference)
        DIR/<room>.<look>/: stdout.log, f_000.png.. (the burst, downscaled to 480 wide), and metrics.json
  remake_light_census.py score DIR [--csv OUT.csv] [--md OUT.md] [--heat]
        DIR/census.csv (one line per room x look) and the worst-20 tables; --heat writes <room>.<look>/heat.png

Metrics (on 480-wide luma, frames 0..N-1):
  flick    % of pixels that toggle: frame-to-frame luma steps over 12/255 that change sign at least 3 times in the
           burst (A->B->A: z-fight, a lamp set churning, a shadow map's texels swimming); smooth motion (an actor's
           walk, a slow lamp curve) steps one way, and an actor's idle loop moves few pixels.
  flickT   the same, but only pixels whose step is over 40/255 (hard flicker)
  pump     the frame mean's spread over the burst (std of mean luma x 255): exposure or a whole-room lamp pumping
  mean, p5, p95  luma (0..255) of the burst's median frame
  vs gc    the remake's mean / the GameCube look's mean, same room (score adds it)
"""
import argparse
import glob
import json
import os
import shutil
import subprocess
import sys
import time
from concurrent.futures import ThreadPoolExecutor
import queue

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

SLOTS = queue.Queue()

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
ROOMS_JSON = os.path.join(ROOT, "tests", "port", "remake_score", "rooms.json")
DEF_EXE = os.path.join(ROOT, "build-pc-us-aurora", "ttyd-us.exe")
DEF_ISO = os.environ.get("TTYD_ISO") or (glob.glob(os.path.join(ROOT, "orig", "G8ME01", "*.iso")) or [""])[0]
REMAKE_ROOT = os.environ.get("PAPERCUT_REMAKE_DIR", "")  # your remake folder
SETTINGS = {"skip_intro": 1, "fullscreen": 0, "discord_status": 0, "settings_hint_shown": 1, "update_check": 0,
            "paper_notes": 0, "wide_hud_050": 1, "aniso": 4, "msaa": 0, "widescreen": 1, "aspect_ratio": 6}
LOOKS = {
    "phone": ({"remake_look": 1}, {"TTYD_REMAKE_PHONE": "1", "TTYD_REMAKE_QUALITY": "auto",
                                   "TTYD_WINDOW_SIZE": "1300x600"}),
    "high": ({"remake_look": 1}, {"TTYD_REMAKE_PHONE": "0", "TTYD_REMAKE_QUALITY": "high",
                                  "TTYD_WINDOW_SIZE": "960x540"}),
    "gc": ({"remake_look": 0}, {"TTYD_WINDOW_SIZE": "960x540"}),
    # as the phone plays: 120 frames a second with its in-between frames in the burst, draws that don't wait for a
    # pipeline still building (no_pop_in off, as the graphics guard's step-down leaves it), a fresh pipeline cache
    # (a room's first visit), measured from 30 frames after the room comes in
    "live": ({"remake_look": 1}, {"TTYD_REMAKE_PHONE": "1", "TTYD_REMAKE_QUALITY": "auto",
                                  "TTYD_WINDOW_SIZE": "1300x600", "TTYD_FRAMERATE": "120",
                                  "TTYD_USER_SHOT_INBETWEEN": "1", "TTYD_DRAWS_NOWAIT": "1"}),
}
SETTLE = {"live": 30}


def rooms_of(args):
    d = json.load(open(ROOMS_JSON))
    rs = [r["room"] for r in d["rooms"]]
    if args.rooms:
        want = args.rooms.split(",")
        rs = [r for r in want]
    elif args.areas:
        a = set(args.areas.split(","))
        rs = [r for r in rs if r.split("_")[0] in a]
    return rs


def one(job):
    room, look, a = job
    d = os.path.join(a.out, f"{room}.{look}")
    if os.path.exists(os.path.join(d, "metrics.json")) and not a.again:
        return f"{room}.{look}: kept"
    shutil.rmtree(d, ignore_errors=True)
    user, burst = os.path.join(d, "user"), os.path.join(d, "burst")
    os.makedirs(user)
    os.makedirs(burst)
    sets, lenv = LOOKS[look]
    with open(os.path.join(user, "settings.txt"), "w") as f:
        f.write("".join(f"{k}={v}\n" for k, v in dict(SETTINGS, **sets).items()))
    inp = os.path.join(d, "input.txt")
    with open(inp, "w") as f:
        f.write(f"wait_map {room} 900\nwait {a.settle}\nshot census\nwait {a.frames + 30}\nend\n")
    env = dict(os.environ, TTYD_OFFSCREEN="1", TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_SHOT_DIR=d,
               TTYD_STORY="405", TTYD_PARTY="1", TTYD_MAP=room, TTYD_INPUT=inp, TTYD_WINDOW_POS="-5000,-5000",
               TTYD_REMAKE_ROOT=REMAKE_ROOT, TTYD_USER_SHOT=f"@census:{a.frames}:1", TTYD_USER_SHOT_DIR=burst,
               TTYD_USER_SHOT_FORMAT="qoi", TTYD_REMAKE_FX_LOG="1")
    env.update(lenv)
    if a.winscale != 1.0 and "TTYD_WINDOW_SIZE" in env:
        # (a Mac's window is in points, drawn at twice that: --winscale 0.5 keeps the same pixels as the PC's)
        w0, h0 = (int(x) for x in env["TTYD_WINDOW_SIZE"].split("x"))
        f = max(a.winscale, 240.0 / h0, 320.0 / w0)  # (the game takes no window under 320x240)
        w, h = int(w0 * f + 0.5), int(h0 * f + 0.5)
        env["TTYD_WINDOW_SIZE"] = f"{w}x{h}"
    for kv in a.env or []:
        k, v = kv.split("=", 1)
        env[k] = v
    slot = SLOTS.get()
    # Aurora's pipeline cache, kept per slot and look across runs (a fresh one compiles every pipeline again)
    env["TTYD_CACHE_DIR"] = os.path.join(os.path.dirname(a.out), ".cache", f"{os.path.basename(os.path.dirname(a.exe))}-{look}-{slot}")
    os.makedirs(env["TTYD_CACHE_DIR"], exist_ok=True)
    t0 = time.time()
    with open(os.path.join(d, "stdout.log"), "w", encoding="utf-8", errors="replace") as log:
        try:
            rc = subprocess.run([a.exe, a.iso], env=env, stdout=log, stderr=subprocess.STDOUT, timeout=300,
                                cwd=os.path.dirname(a.exe)).returncode
        except subprocess.TimeoutExpired:
            rc = "timeout"
        finally:
            SLOTS.put(slot)
    shutil.rmtree(user, ignore_errors=True)
    m = measure(burst, d)
    m.update(room=room, look=look, rc=rc, secs=round(time.time() - t0, 1))
    json.dump(m, open(os.path.join(d, "metrics.json"), "w"), indent=1)
    shutil.rmtree(burst, ignore_errors=True)
    return f"{room}.{look}: rc={rc} {m.get('frames', 0)}f flick={m.get('flick')} mean={m.get('mean')} {m['secs']}s"


def many(job):
    """one game through several rooms (practice warp), a burst per room: TTYD_USER_SHOT=@census_*:N (a build with
    shot_aurora.c's re-arm); each room's frames go to its own <room>.<look>/ and are measured there. A room the game
    can't reach (a warp refused, its wait_map timing out ends the game) is noted (DIR/<room>.<look>/failed.txt) and
    a fresh game goes on from the room after it"""
    rooms, look, a = job
    rooms = [r for r in rooms if a.again or not os.path.exists(os.path.join(a.out, f"{r}.{look}", "metrics.json"))]
    out, failed = [], []
    for _ in range(len(rooms) + 1):
        if not rooms:
            break
        line, done = many_once(rooms, look, a)
        out.append(line)
        rest = [r for r in rooms if r not in done]
        if rest:
            # (the first room not done is the one the game stopped at: noted, and the next game starts after it)
            failed.append(rest[0])
            d = os.path.join(a.out, f"{rest[0]}.{look}")
            os.makedirs(d, exist_ok=True)
            with open(os.path.join(d, "failed.txt"), "w") as f:
                f.write(line + "\n")
            rest = rest[1:]
        rooms = rest
    return " | ".join(out) + (f"; not reached: {failed}" if failed else "")


def many_once(rooms, look, a):
    g = os.path.join(a.out, f"_game.{look}.{rooms[0]}")
    shutil.rmtree(g, ignore_errors=True)
    user, burst = os.path.join(g, "user"), os.path.join(g, "burst")
    os.makedirs(user)
    os.makedirs(burst)
    sets, lenv = LOOKS[look]
    with open(os.path.join(user, "settings.txt"), "w") as f:
        f.write("".join(f"{k}={v}\n" for k, v in dict(SETTINGS, **sets).items()))
    inp = os.path.join(g, "input.txt")
    with open(inp, "w") as f:
        for k, room in enumerate(rooms):
            if k:
                f.write("wait_seq 2 3000\n")  # (a battle the auto battler is still fighting: over first)
                f.write(f"practice warp {room}\n")
            f.write(f"wait_map {room} 900\nwait {SETTLE.get(look, a.settle)}\nshot census_{room}\n"
                    f"wait {a.frames + 12}\n")
        f.write("end\n")
    env = dict(os.environ, TTYD_OFFSCREEN="1", TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_SHOT_DIR=g,
               TTYD_STORY="405", TTYD_PARTY="1", TTYD_MAP=rooms[0], TTYD_INPUT=inp, TTYD_WINDOW_POS="-5000,-5000",
               TTYD_REMAKE_ROOT=REMAKE_ROOT, TTYD_USER_SHOT=f"@census_*:{a.frames}:1", TTYD_USER_SHOT_DIR=burst,
               TTYD_USER_SHOT_FORMAT="png", TTYD_REMAKE_FX_LOG="1", TTYD_AUTO_BATTLE="1")
    env.update(lenv)
    if a.winscale != 1.0 and "TTYD_WINDOW_SIZE" in env:
        # (a Mac's window is in points, drawn at twice that: --winscale 0.5 keeps the same pixels as the PC's)
        w0, h0 = (int(x) for x in env["TTYD_WINDOW_SIZE"].split("x"))
        f = max(a.winscale, 240.0 / h0, 320.0 / w0)  # (the game takes no window under 320x240)
        w, h = int(w0 * f + 0.5), int(h0 * f + 0.5)
        env["TTYD_WINDOW_SIZE"] = f"{w}x{h}"
    for kv in a.env or []:
        k, v = kv.split("=", 1)
        env[k] = v
    slot = SLOTS.get()
    # (one pipeline cache per run folder, build, look and slot: two games on one cache lock its database; the live
    # look's a fresh one each game, as on a room's first visit)
    env["TTYD_CACHE_DIR"] = os.path.join(os.path.dirname(a.out), ".cache",
                                         f"{os.path.basename(a.out)}-{os.path.basename(os.path.dirname(a.exe))}-"
                                         f"{look}-{slot}" + (f"-{rooms[0]}" if look == "live" else ""))
    if look == "live":
        shutil.rmtree(env["TTYD_CACHE_DIR"], ignore_errors=True)
    os.makedirs(env["TTYD_CACHE_DIR"], exist_ok=True)
    t0 = time.time()
    with open(os.path.join(g, "stdout.log"), "w", encoding="utf-8", errors="replace") as log:
        try:
            rc = subprocess.run([a.exe, a.iso], env=env, stdout=log, stderr=subprocess.STDOUT,
                                timeout=120 + 45 * len(rooms), cwd=os.path.dirname(a.exe)).returncode
        except subprocess.TimeoutExpired:
            rc = "timeout"
        finally:
            SLOTS.put(slot)
    shutil.rmtree(user, ignore_errors=True)
    # the segments: "[burst] <map>__census_<room>: from frame F (frames A..B)"
    import re
    segs = []
    lines = open(os.path.join(g, "stdout.log"), encoding="utf-8", errors="replace").read().splitlines()
    for ln in lines:
        m = re.match(r"\[burst\] (\S*?)_?_?census_(\S+): from frame (\d+) \(frames (\d+)\.\.(\d+)\)", ln)
        if m:
            segs.append((m.group(2), m.group(1).rstrip("_"), int(m.group(4)), int(m.group(5)), lines.index(ln)))
    # (by the burst's own frame number: a frame that failed to write doesn't shift the rooms after it)
    fs = {}
    for f in glob.glob(os.path.join(burst, "burst_*.*")):
        mm = re.search(r"(\d+)\.(qoi|png|bmp)$", f)
        if mm:
            fs[int(mm.group(1))] = f
    done = []
    prev = 0
    for room, onmap, lo, hi, at in segs:
        part = lines[prev:at + 40]
        prev = at + 1
        d = os.path.join(a.out, f"{room}.{look}")
        shutil.rmtree(d, ignore_errors=True)
        os.makedirs(os.path.join(d, "burst"))
        for i in range(lo, hi + 1):
            if i in fs:
                shutil.move(fs[i], os.path.join(d, "burst", os.path.basename(fs[i])))
        with open(os.path.join(d, "stdout.log"), "w", encoding="utf-8") as o:
            o.write("\n".join(part))  # (the game's log from the room before's burst to this one's)
        try:
            import numpy  # noqa: F401
            m = measure(os.path.join(d, "burst"), d)
        except ImportError:
            m = {"pending": 1}  # (no numpy here, the Mac: the burst kept for `remeasure` on the PC)
        m.update(room=room, look=look, rc=rc, onmap=onmap, game=os.path.basename(g),
                 secs=round((time.time() - t0) / max(1, len(rooms)), 1))
        # (onmap: the capture's prefix is the run's start map, not the room's: the room is checked by the wait_map
        # the script passed before the shot)
        if any("[music] battle music" in ln for ln in part):
            m["battle"] = 1
        json.dump(m, open(os.path.join(d, "metrics.json"), "w"), indent=1)
        if not m.get("pending") and not a.keep:
            shutil.rmtree(os.path.join(d, "burst"), ignore_errors=True)
        done.append(room)
    shutil.rmtree(burst, ignore_errors=True)
    missing = [r for r in rooms if r not in done]
    return f"{look} x{len(rooms)} rc={rc} {round(time.time() - t0)}s; missing {missing}", done


def load_frames(burst):
    import numpy as np
    from PIL import Image
    fs = sorted(glob.glob(os.path.join(burst, "*.qoi")) + glob.glob(os.path.join(burst, "*.png")))
    out, keep = [], []
    if fs and fs[0].endswith(".qoi") and shutil.which("ffmpeg"):
        # (Pillow's QOI reader is Python, ~2 s a 1300x600 frame; ffmpeg's decodes and scales the burst at once)
        import struct
        with open(fs[0], "rb") as f:
            w, h = struct.unpack(">II", f.read(12)[4:12])
        oh = max(2, round(480 * h / w))
        lst = os.path.join(burst, "list.txt")
        with open(lst, "w") as f:
            f.write("".join(f"file '{os.path.abspath(p).replace(os.sep, '/')}'\n" for p in fs))
        raw = subprocess.run(["ffmpeg", "-v", "error", "-f", "concat", "-safe", "0", "-i", lst, "-fps_mode", "passthrough", "-vf",
                              f"scale=480:{oh}:flags=bilinear", "-f", "rawvideo", "-pix_fmt", "rgb24", "-"],
                             capture_output=True).stdout
        n = len(raw) // (480 * oh * 3)
        if n >= len(fs) - 1 and n > 0:
            arr = np.frombuffer(raw[:n * 480 * oh * 3], np.uint8).reshape(n, oh, 480, 3)
            for k in range(n):
                out.append(arr[k].astype(np.float32))
                keep.append(Image.fromarray(arr[k]))
            return out, keep
    for f in fs:
        try:
            im = Image.open(f).convert("RGB")
        except Exception:  # noqa (a frame cut short)
            continue
        im = im.resize((480, max(1, round(480 * im.height / im.width))), Image.BILINEAR)
        keep.append(im)
        out.append(np.asarray(im, dtype=np.float32))
    return out, keep


def measure(burst, d):
    import numpy as np
    from PIL import Image
    fr, ims = load_frames(burst)
    if len(fr) < 8:
        return {"frames": len(fr)}
    rgb = np.stack(fr)  # N,H,W,3
    y = rgb[..., 0] * 0.2126 + rgb[..., 1] * 0.7152 + rgb[..., 2] * 0.0722
    dy = np.diff(y, axis=0)  # N-1,H,W

    def toggles(th):
        s = np.where(dy > th, 1, np.where(dy < -th, -1, 0)).astype(np.int8)
        # sign changes among the nonzero steps, per pixel
        cnt = np.zeros(s.shape[1:], np.int16)
        last = np.zeros(s.shape[1:], np.int8)
        for k in range(s.shape[0]):
            cur = s[k]
            nz = cur != 0
            cnt += (nz & (last != 0) & (cur != last)).astype(np.int16)
            last = np.where(nz, cur, last)
        return cnt

    t12 = toggles(12.0)
    t40 = toggles(40.0)
    flick = float((t12 >= 3).mean() * 100)
    flickT = float((t40 >= 3).mean() * 100)
    means = y.mean(axis=(1, 2))
    med = np.median(y, axis=0)
    # the heat map: toggles per pixel over the median frame, greyed
    heat = np.clip(t12.astype(np.float32) * 255.0 / 8.0, 0, 255)
    base = np.repeat((med * 0.5)[..., None], 3, axis=2)
    base[..., 0] = np.maximum(base[..., 0], heat)
    Image.fromarray(base.astype(np.uint8)).save(os.path.join(d, "heat.png"))
    ims[len(ims) // 2].save(os.path.join(d, "still.png"))
    if flick >= 0.3:
        # three frames in a row where it flickers (480 wide), to see what toggles
        for k, im in enumerate(ims[len(ims) // 2:len(ims) // 2 + 3]):
            im.save(os.path.join(d, f"f{k}.png"))
    return {"frames": len(fr), "flick": round(flick, 3), "flickT": round(flickT, 3),
            "pump": round(float(means.std()), 2), "mean": round(float(med.mean()), 1),
            "p5": round(float(np.percentile(med, 5)), 1), "p95": round(float(np.percentile(med, 95)), 1),
            "white": round(float((med > 245).mean() * 100), 2), "black": round(float((med < 12).mean() * 100), 2)}


def log_facts(d):
    """the remake light set and lamp lines of a run's log"""
    p = os.path.join(d, "stdout.log")
    import re
    facts = {"sun": "", "sky": "", "amb": "", "gi": "", "expb": "", "probes": "", "dlamps": "", "gxlamps": "",
             "warn": 0}
    if not os.path.exists(p):
        return facts
    avg = lambda g: round((float(g[0]) + float(g[1]) + float(g[2])) / 3, 2)  # noqa: E731
    for ln in open(p, encoding="utf-8", errors="replace"):
        m = re.search(r"real keys: sun ([\d.]+) ([\d.]+) ([\d.]+), sky tint ([\d.]+) ([\d.]+) ([\d.]+), ambient "
                      r"([\d.]+) ([\d.]+) ([\d.]+), gi ([\d.]+).*exposure bias (-?[\d.]+)", ln)
        if m:
            g = m.groups()
            facts.update(sun=avg(g[0:3]), sky=avg(g[3:6]), amb=avg(g[6:9]), gi=float(g[9]), expb=float(g[10]))
        m = re.search(r"\[remake deferred\] light: .*probes (\w+).* (\d+) lamps", ln)
        if m:
            facts["probes"] = m.group(1)
            facts["dlamps"] = max(int(m.group(2)), facts["dlamps"] or 0)
        m = re.search(r"lamps \S+: (\d+) on their placed objects", ln)
        if m:
            facts["gxlamps"] = int(m.group(1))
        if "state flicker" in ln or "set churn" in ln:
            facts["warn"] += 1
        # Aurora's frame buffers full: draws left out that frame (which ones by the view: lighting pops)
        m = re.search(r"Frame (\w+) buffer full .*: (\d+) draw", ln)
        if m:
            facts["full"] = (facts.get("full") or "") + ("" if not facts.get("full") else ";") + m.group(1)
            facts["dropped"] = (facts.get("dropped") or 0) + int(m.group(2))
    return facts


def blocks(p, w=480):
    """8x8 blocks of a still: (luma std, mean saturation) per block, at w wide"""
    import numpy as np
    from PIL import Image
    im = Image.open(p).convert("RGB")
    im = im.resize((w, round(w * im.height / im.width)), Image.BILINEAR)
    x = np.asarray(im, dtype=np.float32)
    h = x.shape[0] // 8 * 8
    x = x[:h, :w]
    y = x[..., 0] * 0.2126 + x[..., 1] * 0.7152 + x[..., 2] * 0.0722
    sat = x.max(axis=2) - x.min(axis=2)
    yb = y.reshape(h // 8, 8, w // 8, 8)
    return yb.std(axis=(1, 3)), sat.reshape(h // 8, 8, w // 8, 8).mean(axis=(1, 3)), yb.mean(axis=(1, 3))


def flatness(d, r, g):
    """flat: % of 8x8 blocks of one even colour (luma std < 1.2) that are not sky-dark/white (mean 20..235): an
    object drawn unlit and untextured (a matte-black block, a neon pipe); flat_x: such blocks where the GameCube
    look's still (same size: high and gc) is textured there (std > 5)"""
    try:
        p = os.path.join(d, f"{r['room']}.{r['look']}", "still.png")
        if r["look"] == "gc" or not os.path.exists(p):
            return "", ""
        sd, sat, mean = blocks(p)
        flat = (sd < 1.2) & (mean > 20) & (mean < 235)
        fx = ""
        gp = g and os.path.join(d, f"{r['room']}.gc", "still.png")
        if gp and os.path.exists(gp):
            import numpy as np
            from PIL import Image
            ar = Image.open(p).size
            ag = Image.open(gp).size
            if abs(ar[0] / ar[1] - ag[0] / ag[1]) < 0.02:
                gsd, _, _ = blocks(gp)
                n = min(gsd.shape[0], sd.shape[0])
                fx = round(float((flat[:n] & (gsd[:n] > 5)).mean() * 100), 2)
        return round(float(flat.mean() * 100), 2), fx
    except Exception:  # noqa
        return "", ""


def score(a):
    rows = []
    for mj in sorted(glob.glob(os.path.join(a.dir, "*", "metrics.json"))):
        m = json.load(open(mj))
        m.update(log_facts(os.path.dirname(mj)))
        rows.append(m)
    by = {(r["room"], r["look"]): r for r in rows}
    for r in rows:
        g = by.get((r["room"], "gc"))
        r["vs_gc"] = round(r["mean"] / g["mean"], 2) if g and r.get("mean") and g.get("mean") else ""
        r["flick_x"] = round(r["flick"] - g["flick"], 3) if g and "flick" in r and "flick" in g else ""
        r["flat"], r["flat_x"] = flatness(a.dir, r, g)
        h = by.get((r["room"], "high"))
        r["vs_high"] = round(r["mean"] / h["mean"], 2) if r["look"] in ("phone", "live") and h and r.get("mean") \
            and h.get("mean") else ""
    cols = ["room", "look", "frames", "flick", "flickT", "flick_x", "pump", "mean", "p5", "p95", "white", "black",
            "vs_gc", "vs_high", "flat", "flat_x", "sun", "sky", "amb", "gi", "expb", "probes", "dlamps", "gxlamps", "full", "dropped", "warn", "battle",
            "moved", "rc", "secs"]
    out = a.csv or os.path.join(a.dir, "census.csv")
    with open(out, "w") as f:
        f.write(",".join(cols) + "\n")
        for r in rows:
            f.write(",".join(str(r.get(c, "")) for c in cols) + "\n")
    md = []
    for look in ("phone", "high"):
        rs = [r for r in rows if r["look"] == look and "flick" in r and not r.get("battle")]
        md.append(f"\n### {look}: worst 20 by flicker (flick_x: over the GameCube look's own)\n")
        md.append("| room | flick | flickT | flick_x | pump | mean | vs gc | p5 | p95 |\n|---|---|---|---|---|---|---|---|---|")
        for r in sorted(rs, key=lambda r: -(r["flick_x"] if r["flick_x"] != "" else r["flick"]))[:20]:
            md.append(f"| {r['room']} | {r['flick']} | {r['flickT']} | {r['flick_x']} | {r['pump']} | {r['mean']} | "
                      f"{r['vs_gc']} | {r['p5']} | {r['p95']} |")
        md.append(f"\n### {look}: worst 20 by brightness vs the GameCube look (dark first)\n")
        md.append("| room | mean | vs gc | p5 | p95 | white% | black% |\n|---|---|---|---|---|---|---|")
        rb = [r for r in rs if r["vs_gc"] != ""]
        for r in sorted(rb, key=lambda r: min(r["vs_gc"], 1 / max(r["vs_gc"], 0.01)))[:20]:
            md.append(f"| {r['room']} | {r['mean']} | {r['vs_gc']} | {r['p5']} | {r['p95']} | {r['white']} | {r['black']} |")
        md.append(f"\n### {look}: worst 20 flat (unlit/untextured) blocks\n")
        md.append("| room | flat% | flat_x% (textured in GC) |\n|---|---|---|")
        for r in sorted([r for r in rs if r["flat"] != ""], key=lambda r: -(r["flat_x"] if r["flat_x"] != "" else r["flat"]))[:20]:
            md.append(f"| {r['room']} | {r['flat']} | {r['flat_x']} |")
    text = "\n".join(md) + "\n"
    if a.md:
        open(a.md, "w").write(text)
    print(text)


def main():
    ap = argparse.ArgumentParser()
    sub = ap.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run")
    r.add_argument("--out", required=True)
    r.add_argument("--rooms")
    r.add_argument("--areas")
    r.add_argument("--looks", default="phone,high,gc")
    r.add_argument("--jobs", type=int, default=2)
    r.add_argument("--frames", type=int, default=64)
    r.add_argument("--settle", type=int, default=180)
    r.add_argument("--exe", default=DEF_EXE)
    r.add_argument("--iso", default=DEF_ISO)
    r.add_argument("--env", action="append")
    r.add_argument("--again", action="store_true")
    r.add_argument("--winscale", type=float, default=1.0)
    r.add_argument("--keep", action="store_true", help="keep each room's burst frames")
    r.add_argument("--per-game", type=int, default=1, help="rooms per game (needs the burst re-arm build)")
    rm = sub.add_parser("remeasure")
    rm.add_argument("dir")
    rm.add_argument("--jobs", type=int, default=4)
    s = sub.add_parser("score")
    s.add_argument("dir")
    s.add_argument("--csv")
    s.add_argument("--md")
    a = ap.parse_args()
    if a.cmd == "remeasure":
        def remeasure(mj):
            d = os.path.dirname(mj)
            m = json.load(open(mj))
            if m.get("pending") and os.path.isdir(os.path.join(d, "burst")):
                m.pop("pending")
                try:
                    m.update(measure(os.path.join(d, "burst"), d))
                except Exception as e:  # noqa (a burst cut short: the Mac's disk ran out mid-write)
                    m["error"] = str(e)[:200]
                json.dump(m, open(mj, "w"), indent=1)
                shutil.rmtree(os.path.join(d, "burst"), ignore_errors=True)
                return f"{os.path.basename(d)} {m.get('flick')} {m.get('mean')}"
            return ""
        with ThreadPoolExecutor(a.jobs) as ex:
            for line in ex.map(remeasure, sorted(glob.glob(os.path.join(a.dir, "*", "metrics.json")))):
                if line:
                    print(line, flush=True)
        return 0
    if a.cmd == "score":
        return score(a)
    a.out = os.path.abspath(a.out)
    os.makedirs(a.out, exist_ok=True)
    for i in range(a.jobs):
        SLOTS.put(i)
    rs = rooms_of(a)
    if a.per_game > 1:
        groups = [rs[i:i + a.per_game] for i in range(0, len(rs), a.per_game)]
        jobs, fn = [(grp, look, a) for grp in groups for look in a.looks.split(",")], many
    else:
        jobs, fn = [(room, look, a) for room in rs for look in a.looks.split(",")], one
    with ThreadPoolExecutor(a.jobs) as ex:
        for line in ex.map(fn, jobs):
            print(line, flush=True)


if __name__ == "__main__":
    sys.exit(main())
