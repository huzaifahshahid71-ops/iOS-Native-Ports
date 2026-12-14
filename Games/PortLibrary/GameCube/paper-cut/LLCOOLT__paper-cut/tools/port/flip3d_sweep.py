#!/usr/bin/env python3
"""Flip to 3D's room sweep (port/src/common/pixl_flip3d_pc.c): every US room flipped off-screen, two games at a time.

  flip3d_sweep.py run OUT [--look gc|remake] [--walk] [MAP ...]
      each room entered at its first entrance, the field calm, a 2D still (ROOM__plain.png), then flipped
      ($TTYD_FLIP3D_FORCE=1) and a flipped still (ROOM__flip.png); result.json per room: flipped, the flip backs, the
      parts faded between the eye and Mario. --walk: flipped, the stick right, up, left, down, back to 2D
      ($TTYD_FLIP3D_FORCE_FRAMES), "where" before and after (the walk check: story, room and floor kept)
  flip3d_sweep.py judge OUT [VOIDMAX]
      per flipped still: its void (near-black pixels, r+g+b < 24) and Mario's red near the middle; the rooms over
  flip3d_sweep.py walkcheck OUT
      the walk run's rooms: story the same, Mario not fallen (y within 150 of where he started, or a new room)
  flip3d_sweep.py sky OUT INC
      pixl_flip3d_sky.inc from a GameCube-look run: each room's sky colour from its 2D still, "over" where its
      backdrop picture is dark (the flipped still showed void through it)
  flip3d_sweep.py sheet OUT PNG MAP ...
      a contact sheet: each room's 2D and flipped stills side by side

Every game: TTYD_FAST=1, a fresh user folder, no window on the screen (TTYD_OFFSCREEN)."""
import colorsys
import concurrent.futures
import json
import os
import re
import shutil
import subprocess
import sys
import threading

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(REPO, "tools", "port"))
import map_sweep  # noqa: E402

EXE = os.path.join(REPO, "build-pc-us-aurora", "ttyd-us.exe")
ROOT = os.path.join(REPO, "data", "G8ME01", "files")


def disc():
    own = os.path.join(REPO, "orig", "G8ME01", "Paper Mario - The Thousand-Year Door.iso")
    return own if os.path.exists(own) else os.environ.get("TTYD_ISO", own)


SCRIPT = "wait 60\npress_until_control b 900\nwait 110\nwhere flipped\nend\n"
WALK = ("wait 60\npress_until_control b 900\nwait 45\nwhere before\nstick 127 0 40\nstick 0 127 40\n"
        "stick -127 0 40\nstick 0 -127 40\nwait 80\nwhere after\nend\n")


def one(out, look, walk, name):
    shots = os.path.join(out, "shots")
    user = os.path.join(out, "_user", name)
    shutil.rmtree(user, ignore_errors=True)
    os.makedirs(user, exist_ok=True)
    with open(os.path.join(user, "settings.txt"), "w") as f:
        f.write("skip_intro=1\nfullscreen=0\nwindow_w=960\nwindow_h=540\nwidescreen=1\nbackground_input=1\n")
    bero = map_sweep.first_bero(name)
    env = dict(os.environ, TTYD_DATA_DIR=ROOT, TTYD_MAP=name + ("," + bero if bero else ""), TTYD_FAST="1",
               TTYD_WATCHDOG="60", TTYD_STORY="405", TTYD_GOD="1", TTYD_AUTO_TEXT="1", TTYD_OFFSCREEN="1",
               TTYD_WINDOW_POS="-4000,0", TTYD_SHOT_DIR=shots, TTYD_USER_DIR=user,
               TTYD_CACHE_DIR=os.path.join(out, "_cache", str(threading.get_ident())), TTYD_FLIP3D_FORCE="1",
               TTYD_DISC_DIRECT="1", TTYD_INPUT=os.path.join(out, "walk.txt" if walk else "script.txt"))
    if walk:
        env["TTYD_FLIP3D_FORCE_FRAMES"] = "190"
    if look == "remake":
        env.update(TTYD_SET_remake_maps_on="1", TTYD_SET_remake_models_on="1")
        if os.environ.get("PAPERCUT_REMAKE_DIR") and not env.get("TTYD_REMAKE_ROOT"):
            env["TTYD_REMAKE_ROOT"] = os.environ["PAPERCUT_REMAKE_DIR"]  # (the tester's own remake files)
    try:
        r = subprocess.run([EXE, disc()], env=env, capture_output=True, text=True, errors="replace", timeout=150)
        log = r.stdout + r.stderr
    except subprocess.TimeoutExpired as e:
        log = (e.stdout if isinstance(e.stdout, str) else "") + "\n[sweep] TIMEOUT"
    open(os.path.join(out, "logs", name + ".log"), "w", encoding="utf-8").write(log)
    shutil.rmtree(user, ignore_errors=True)
    faded = re.findall(r"^\[flip3d\] (\d+) parts? between the eye and Mario faded", log, re.M)
    return name, {"flipped": bool(re.search(r"^\[flip3d\] flipped \(", log, re.M)),
                  "back": re.findall(r"^\[flip3d\] back to 2D at once \((.*)\)$", log, re.M),
                  "faded": max(int(x) for x in faded) if faded else 0}


def run(args):
    look = "gc"
    walk = "--walk" in args
    args = [a for a in args if a != "--walk"]
    if "--look" in args:
        i = args.index("--look")
        look = args[i + 1]
        del args[i:i + 2]
    out, names = args[0], args[1:]
    for sub in ("logs", "shots"):
        os.makedirs(os.path.join(out, sub), exist_ok=True)
    open(os.path.join(out, "script.txt"), "w").write(SCRIPT)
    open(os.path.join(out, "walk.txt"), "w").write(WALK)
    names = names or map_sweep.maps_of(ROOT)
    rp = os.path.join(out, "result.json")
    res = json.load(open(rp)) if os.path.exists(rp) else {}
    with concurrent.futures.ThreadPoolExecutor(2) as pool:
        for name, r in pool.map(lambda n: one(out, look, walk, n), names):
            res[name] = r
            print(name, "flipped" if r["flipped"] else "NOT flipped", r["faded"], r["back"], flush=True)
            json.dump(res, open(rp, "w"), indent=1)
    shutil.rmtree(os.path.join(out, "_cache"), ignore_errors=True)


def pixels(im):
    return list(im.get_flattened_data()) if hasattr(im, "get_flattened_data") else list(im.getdata())


def judge(args):
    from PIL import Image
    d = args[0]
    vmax = float(args[1]) if len(args) > 1 else 0.01
    res = json.load(open(os.path.join(d, "result.json")))
    out, bad_void, bad_red, missing = {}, [], [], []
    for n in sorted(res):
        p = os.path.join(d, "shots", n + "__flip.png")
        if not os.path.exists(p):
            missing.append(n)
            continue
        im = Image.open(p).convert("RGB").resize((240, 135))
        px = pixels(im)
        void = sum(1 for r, g, b in px if r + g + b < 24) / len(px)
        bp = pixels(im.crop((72, 34, 168, 122)))
        red = 0
        for r, g, b in bp:
            h, l, s = colorsys.rgb_to_hls(r / 255, g / 255, b / 255)
            red += (h * 360 >= 345 or h * 360 <= 15) and s >= 0.45 and 0.2 <= l <= 0.7
        red /= len(bp)
        out[n] = {"void": round(void, 4), "red": round(red, 4), "faded": res[n].get("faded", 0)}
        if void > vmax:
            bad_void.append(n)
        if red < 0.002:
            bad_red.append(n)
    json.dump(out, open(os.path.join(d, "judge.json"), "w"), indent=1)
    print("rooms", len(res), "stills", len(out), "missing", len(missing), " ".join(missing))
    print("void over", vmax, len(bad_void), " ".join("%s:%.3f" % (n, out[n]["void"]) for n in bad_void))
    print("no red near the middle", len(bad_red), " ".join(bad_red))
    print("rooms with faded parts", sum(1 for v in out.values() if v["faded"] > 0))


def walkcheck(args):
    d = args[0]
    pat = re.compile(r"^\[input\] where: map '(\w+)', Mario at (-?\d+) (-?\d+) (-?\d+), story (-?\d+)", re.M)
    ok, bad = [], []
    for f in sorted(os.listdir(os.path.join(d, "logs"))):
        log = open(os.path.join(d, "logs", f), encoding="utf-8", errors="replace").read()
        w = pat.findall(log)
        name = f[:-4]
        if len(w) < 2:
            bad.append((name, "no where before and after"))
            continue
        (m0, x0, y0, z0, s0), (m1, x1, y1, z1, s1) = w[0], w[-1]
        why = []
        if s0 != s1:
            why.append("story %s -> %s" % (s0, s1))
        if m0 == m1 and int(y1) < int(y0) - 150:
            why.append("fell: y %s -> %s" % (y0, y1))
        if not re.search(r"^\[flip3d\] back in 2D \(", log, re.M) and m0 == m1:
            why.append("never back in 2D")
        (bad if why else ok).append((name, "; ".join(why) or ("room %s -> %s" % (m0, m1) if m0 != m1 else "kept")))
    for n, w in bad:
        print("BAD", n, w)
    print("walk check:", len(ok), "ok,", len(bad), "bad;", sum(1 for n, w in ok if w.startswith("room")),
          "walked into the next room")


def sky(args):
    from PIL import Image
    d, inc = args[0], args[1]
    rows = []
    for f in sorted(os.listdir(os.path.join(d, "shots"))):
        m = re.match(r"(.+)__plain\.png$", f)
        if not m:
            continue
        name = m.group(1)
        im = Image.open(os.path.join(d, "shots", f)).convert("RGB").resize((160, 90))
        px = pixels(im)
        band = 160 * 36
        top = [p for p in px[:band] if sum(p) >= 60]
        pool = top if len(top) >= band * 0.4 else [p for p in px if sum(p) >= 60]
        if len(pool) < 50:
            pool = [(0x4A, 0x50, 0x60)]  # (a room nearly all black in 2D: a soft slate)
        r, g, b = (sum(p[k] for p in pool) / len(pool) for k in range(3))
        y = 0.3 * r + 0.6 * g + 0.1 * b
        r, g, b = (c * 0.75 + y * 0.25 for c in (r, g, b))  # (a quarter toward its own grey)
        k = 60.0 / max(y, 1.0) if y < 60 else (190.0 / y if y > 190 else 1.0)  # (kept between 60 and 190)
        r, g, b = (min(255, int(c * k)) for c in (r, g, b))
        over = 0
        fp, lp = os.path.join(d, "shots", name + "__flip.png"), os.path.join(d, "logs", name + ".log")
        if os.path.exists(fp) and os.path.exists(lp) and "its backdrop picture" in open(
                lp, encoding="utf-8", errors="replace").read():
            fx = pixels(Image.open(fp).convert("RGB").resize((160, 90)))
            over = int(sum(1 for p in fx if sum(p) < 24) / len(fx) > 0.01)
        rows.append('FLIP_SKY("%s", 0x%02X%02X%02X, %d)' % (name, r, g, b, over))
    head = ("/* Flip to 3D: each room's sky behind the flipped set (pixl_flip3d_pc.c): its 2D picture's colour (the top "
            "band's,\n * else the whole picture's), softened and kept off black; over = 1 draws it over the room's own "
            "dark backdrop\n * picture. From the flip sweep (tools/port/flip3d_sweep.py sky). FLIP_SKY(room, 0xRRGGBB, "
            "over). Room names only. */\n")
    open(inc, "w", newline="\n").write(head + "\n".join(rows) + "\n")
    print(len(rows), "rooms,", sum(1 for x in rows if x.endswith(", 1)")), "over their backdrop")


def sheet(args):
    from PIL import Image, ImageDraw
    d, png, names = args[0], args[1], args[2:]
    W, H = 480, 270
    cells = []
    for n in names:
        for k in ("plain", "flip"):
            p = os.path.join(d, "shots", "%s__%s.png" % (n, k))
            im = Image.open(p).convert("RGB").resize((W, H)) if os.path.exists(p) else Image.new("RGB", (W, H))
            dr = ImageDraw.Draw(im)
            dr.rectangle((0, 0, 150, 16), fill=(0, 0, 0))
            dr.text((5, 3), "%s %s" % (n, "2D" if k == "plain" else "flipped"), fill=(255, 255, 0))
            cells.append(im)
    out = Image.new("RGB", (W * 2, H * ((len(cells) + 1) // 2)))
    for i, im in enumerate(cells):
        out.paste(im, ((i % 2) * W, (i // 2) * H))
    out.save(png)
    print(png)


if __name__ == "__main__":
    cmds = {"run": run, "judge": judge, "walkcheck": walkcheck, "sky": sky, "sheet": sheet}
    if len(sys.argv) < 3 or sys.argv[1] not in cmds:
        sys.exit(__doc__)
    cmds[sys.argv[1]](sys.argv[2:])
