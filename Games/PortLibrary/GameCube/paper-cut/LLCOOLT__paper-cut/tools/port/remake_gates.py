#!/usr/bin/env python3
"""Remake maps: the visual audit's hard gates, as a PASS/FAIL matrix (every room x state x camera).

The bar: a remake still is not judged by a score but by gates;
any gate tripped is a FAIL with a class, and a still the matrix wants that is not there is a FAIL too ("nocapture").
remake_room_score.py's ranked penalties stay for ordering; this tool decides.

  remake_gates.py plan --out DIR [--rooms a,b|--areas gor,tik] [--batch 25] [--root DUMP] [--size 960x540]
        every remake room (tests/port/remake_score/rooms.json) x its states x cameras, as capture specs for the
        a still runner (caps20.py: a JSON list of {name, map, input, env, gif, story}):
        DIR/plan.json (what must exist), DIR/inputs/<row>.txt, DIR/spec_<n>.json (about --batch rooms each).
        States: "s405" (the runner's late-game default) and one per story threshold of the room's own scripts that
        guards a look change (evt_mapobj_flag_onoff, evt_map_playanim, blends ... under an IF on
        GSW_STORY_PROGRESS); "d<k>" per house door (DoorParam/HouseParam: the outside, then inside it).
        Cameras: spawn (+2 frames for flicker), four far corners (runs of 240 frames), a look at each exit (a
        60-frame walk towards its hit), and inside each house (+2 frames, two corners).
        Rows <room>.<state>__gc and __rm (TTYD_REMAKE_MAPS=1), same input, so each remake still has its GameCube
        pair from the same state and camera.
  remake_gates.py check RUN [RUN ...] --plan DIR/plan.json --out OUTDIR [--allow allow.txt] [--coverage MD]
        OUTDIR/gates.csv (one line per expected still: PASS/FAIL and the gates tripped), OUTDIR/matrix.md (room x
        state), OUTDIR/fails/*.jpg and OUTDIR/fails_sheet_<n>.jpg (GameCube | remake | what tripped, red);
        --coverage rewrites the block between the "remake_gates" markers of REMAKE_COVERAGE.md (status by area and
        the FAIL table). Newer runs win for the same still.

Gates (image ones at 480x270, 8 px blocks; "reference" = the GameCube still of the same state and camera, which
says what the view must hold; tone bands are wide because the remake's light is its own):
  black      a connected near-black flat region >= 5% of the frame where the reference is lit there
  white      a connected blown-white flat region >= 4% where the reference is not white there
  hole       a connected flat region >= 8% in ours where the reference has textured surface (see-through or missing
             geometry: a house front gone, a sky through a wall)
  hue        a connected region >= 6% whose colour family (hue > 70 degrees apart, both saturated) differs from the
             reference's at the same place (a teal wall for a yellow one, a cyan floor for a green one)
  magenta    >= 0.5% saturated magenta pixels (a missing-texture placeholder) beyond the reference's own
  blur       ours < 35% of the reference's fine detail over the frame (a low mip, a texture not loaded)
  flicker    pixels toggling A->B->A over 3 consecutive frames (z-fight) beyond the reference's, outside the actors
  tone       mean brightness below 0.45x or above 2.2x the reference's (a dark/blown lighting state)
  log gates  (the remake row's stdout.log, per row): texfail (a texture that failed to decode), notex (a shape with
             no texture), mix (the GameCube room or model drawn in place of the remake: all or nothing), lang (text
             in another language than the version's), map (no bone to hide/follow, a bad story gate), prim (a
             primitive not drawn)
  flickerlog (log) "lamps ...: set churn" or "light ...: state flicker" (the flicker detectors)
  exit       (log) "doorcheck <room>: <exit> ... BLOCKED by ..." (remake_roaddoor.inc, on with TTYD_REMAKE_ROOMS_DEV or
             TTYD_REMAKE_DOORCHECK): a GameCube road or door exit whose walk out crosses a remake wall or a record that
             never opens, or a pipe with a remake lid over its mouth (Mario walks into a drawn wall)
  lightflip  (log) the room's remake light state changes more than 4 times in one run (flicker between states)
  nogc       the GameCube pair is blank (no evidence: a harness fault, FAIL until rerun)
  nocapture  a planned still missing; moved: the still is of another room (a walk went through an exit: harness,
             not a render fault, counted apart)
Feature rows (modes, menus, hubs: every shipped feature with remake on): a plan.json entry
{"key": "<feature>.<state>", "room": <its map>, "area": "feat", "state", "cams": [...], "anymap": true} with rows
<key>__gc / <key>__rm (remake off / on) goes through the same gates; anymap: a still on another map is no "moved".
Allowances (--allow): lines "room[.state] gate reason..." (a reason is required): that gate is not a FAIL there;
"room exit:<hit name> reason" passes that one exit only (an exit reviewed from its stills).

Classes (for the FAIL table): black/tone -> lighting state; white/magenta/notex/texfail/blur -> material/missing
texture; hole -> mapping/claims (geometry hidden or not drawn); flicker -> doubles/z-fight; mix -> all-or-nothing;
lang -> text; map -> mapping/claims; prim -> material.
"""
import argparse
import csv
import glob
import json
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
ROOMS_JSON = os.path.join(ROOT, "tests", "port", "remake_score", "rooms.json")
STORY_H = os.path.join(ROOT, "include", "evt", "evt_story.h")
RELS = os.path.join(ROOT, "rels")
DEFAULT_STORY = 405

W, H, B = 480, 270, 8
CLASS = {"hue": "material/alpha", "black": "lighting state", "tone": "lighting state", "white": "material/alpha", "magenta": "missing texture",
         "notex": "missing texture", "texfail": "missing texture", "blur": "missing texture",
         "hole": "mapping/claims", "map": "mapping/claims", "flicker": "doubles/z-fight", "mix": "all-or-nothing",
         "lang": "text", "lightflip": "lighting state", "flickerlog": "doubles/z-fight", "prim": "material/alpha", "nocapture": "harness", "nogc": "harness", "moved": "harness", "gcmix": "GameCube drawn (mapping)", "exit": "mapping/claims"}

# ------------------------------------------------------------------------------------------------ plan ---
LOOK = re.compile(r"evt_mapobj_flag_onoff|evt_map_playanim|evt_mapobj_trans|evt_map_set_blend|evt_mapobj_color|"
                  r"evt_map_blend|evt_mapobj_rotate|evt_map_replace")
COND = re.compile(r"^\s*(IF_\w+)\(GSW\(GSW_STORY_PROGRESS\),\s*(STORY_\w+|-?\d+)\)")
DOOR = re.compile(r"^(?:static\s+)?(?:DoorParam|HouseParam)\s+(\w+)\s*=\s*\{(.*?)\n\};", re.S | re.M)
BERO = re.compile(r"BeroEntry\s+(\w+)\s*\[\s*\]\s*=\s*\{(.*?)\n\};", re.S)


def room_files(room):
    area, base = room[:3], room[:6]
    out = []
    for d in (area, area + "2"):
        out += sorted(glob.glob(os.path.join(RELS, d, "src", base + "*.c")))
    # rsh_01_a / _b / _c share rsh_01.c; a file of another variant is still the room's scripts
    return out


def story_enum():
    t = open(STORY_H, encoding="utf-8").read()
    return {m.group(1): int(m.group(2)) for m in re.finditer(r"(STORY_\w+)\s*=\s*(-?\d+)", t)}


def look_thresholds(room, enum):
    """story values at which the room's own scripts change its look: (value, IF kind) pairs"""
    th = set()
    for f in room_files(room):
        lines = open(f, encoding="utf-8", errors="replace").read().split("\n")
        for i, l in enumerate(lines):
            m = COND.match(l)
            if not m:
                continue
            v = enum.get(m.group(2)) if m.group(2).startswith("STORY") else int(m.group(2))
            if v is None:
                continue
            depth = 0
            for j in range(i + 1, min(i + 400, len(lines))):
                s = lines[j].strip()
                if s.startswith("IF_"):
                    depth += 1
                if s.startswith("END_IF"):
                    if depth == 0:
                        break
                    depth -= 1
                if LOOK.search(s):
                    th.add(v)
                    break
    return sorted(th)


def story_states(room, enum):
    """one story value per look region: each threshold T splits the line; a value inside each region, the late
    default for the region that holds it"""
    th = look_thresholds(room, enum)
    if not th:
        return [DEFAULT_STORY]
    edges = [-1] + th + [10 ** 6]
    out = []
    for lo, hi in zip(edges, edges[1:]):  # region [lo, hi): (an IF_LESS T and IF_GREATER_OR_EQUAL T share T)
        if lo <= DEFAULT_STORY < hi:
            out.append(DEFAULT_STORY)
        else:
            # the region's first value (just after its change); the first region: just before the first change (story 0
            # is the prologue: the area's rooms are not in their own chapter's state there)
            out.append(max(lo, 0) if lo >= 0 else max(0, hi - 1))
    return sorted(set(out))


def strings(body):
    return re.findall(r'"((?:[^"\\]|\\.)*)"', body)


def doors(room):
    """house doors of the room: [(name, hitIn)] (the hit Mario stands at to go in)"""
    out = []
    for f in room_files(room):
        t = open(f, encoding="utf-8", errors="replace").read()
        for m in DOOR.finditer(t):
            hit = re.search(r'"([^"]+)",?\s*//\s*hitIn\b', m.group(2))
            if hit:
                out.append((m.group(1), hit.group(1)))
    seen, uniq = set(), []
    for n, h in out:
        if h not in seen:
            seen.add(h)
            uniq.append((n, h))
    return uniq


def exits(room):
    """the room's ways out (entry names = hit names of its BeroEntry tables)"""
    out = []
    for f in room_files(room):
        stem = os.path.basename(f)[:-2]
        if stem[:6] != room[:6]:
            continue
        t = open(f, encoding="utf-8", errors="replace").read()
        for m in BERO.finditer(t):
            for e in re.findall(r"\{([^{}]*)\}", m.group(2)):
                s = strings(e)
                if s and s[0] not in out:
                    out.append(s[0])
    return out


CORNERS = ((-3000, -3000), (3000, -3000), (3000, 3000), (-3000, 3000))


def flick(name):
    return [f"shot {name}", "wait 1", f"shot {name}_f1", "wait 1", f"shot {name}_f2"]


def input_room(room):
    ln = ["wait 60"] + flick("spawn")
    for k, (x, z) in enumerate(CORNERS):
        ln += [f"walk_to {x} {z} 240 run", "wait 20", f"shot corner{k + 1}"]
    for k, e in enumerate(exits(room)[:8]):
        ln += ["wait 10", f"walk_to {e} 60", "wait 15", f"shot exit{k + 1}"]
    return ln + ["end"]


def input_door(hit):
    return (["wait 60", f"goto {hit}", "wait 20", "shot door_out", "stick 0 60 4", "wait 2", "press a", "wait 150",
             "press_until_control b 300", "wait 20"] + flick("inside") +
            [f"walk_to {CORNERS[0][0]} {CORNERS[0][1]} 120 run", "wait 20", "shot inside_c1",
             f"walk_to {CORNERS[2][0]} {CORNERS[2][1]} 160 run", "wait 20", "shot inside_c2", "end"])


def cams_room(room):
    c = ["spawn", "spawn_f1", "spawn_f2"] + [f"corner{k}" for k in range(1, 5)]
    return c + [f"exit{k + 1}" for k in range(len(exits(room)[:8]))]


CAMS_DOOR = ["door_out", "inside", "inside_f1", "inside_f2", "inside_c1", "inside_c2"]


# the first pass (plan --quick: main-story rooms first, 1-2 cameras a state): the spawn (and its
# flicker frames) plus the camera at the room's first exit (a far corner where it has none); a house: outside its
# door and inside. Corners, the other exits and the inside walks come in the full pass.
def input_room_quick(room):
    ex = exits(room)[:1]
    walk = ["wait 10", f"walk_to {ex[0]} 60", "wait 15", "shot exit1"] if ex else \
        [f"walk_to {CORNERS[0][0]} {CORNERS[0][1]} 240 run", "wait 20", "shot corner1"]
    return ["wait 60"] + flick("spawn") + walk + ["end"]


def cams_room_quick(room):
    return ["spawn", "spawn_f1", "spawn_f2"] + (["exit1"] if exits(room)[:1] else ["corner1"])


def input_door_quick(hit):
    return (["wait 60", f"goto {hit}", "wait 20", "shot door_out", "stick 0 60 4", "wait 2", "press a", "wait 150",
             "press_until_control b 300", "wait 20"] + flick("inside") + ["end"])


CAMS_DOOR_QUICK = ["door_out", "inside", "inside_f1", "inside_f2"]


def story_order():
    """remake rooms in the order the story passes through them: each story value's map (story_beats.json beats and
    sets, from the decomp), first appearance wins"""
    d = json.load(open(os.path.join(os.path.dirname(ROOMS_JSON), "..", "story_beats.json"), encoding="utf-8"))
    ev = sorted([(b["id"], b["map"]) for b in d["beats"]] + [(s["value"], s["map"]) for s in d["sets"]])
    order = []
    for _, m in ev:
        if m and m not in order:
            order.append(m)
    return order

# the moving-camera flicker row (plan --flicker; the flicker row's recipe, testpass flicker_las_29_light.json): a
# z-fight that only shows while the camera moves (las_29's kept GameCube floor sheets against the remake floor, ~200
# events walking, none standing). 360 frames from `shot flk`, every frame shown, Mario walked right then back.
FLK_FRAMES = 360
FLK_INPUT = ["wait 60", "shot flk", "wait 120", "hold right 90", "wait 30", "hold left 90", "wait 60", "end"]
FLK_CHECK = {"dir": "burst", "frames": 300}
FLK_ENV = {"TTYD_WINDOW_SIZE": "320x240", "TTYD_USER_SHOT": f"@flk:{FLK_FRAMES}", "TTYD_USER_SHOT_INBETWEEN": "1",
           "TTYD_USER_SHOT_FORMAT": "png"}


def catalog_state(room, story, args):
    """(id, path) of the catalog's stored US state <room>.s<story>, when --catalog and it is made; else None"""
    if not getattr(args, "catalog", False):
        return None
    import savestates
    sid = f"{room}.s{story}"
    gci = savestates.state_paths(sid, "us")[0]
    return (sid, gci.replace("\\", "/")) if os.path.isfile(gci) else None


def plan(args):
    rooms = json.load(open(ROOMS_JSON, encoding="utf-8"))["rooms"]
    if args.rooms:
        want = set(args.rooms.split(","))
        rooms = [r for r in rooms if r["room"] in want]
    if args.areas:
        want = set(args.areas.split(","))
        rooms = [r for r in rooms if r["area"] in want]
    if args.main_story:
        order = story_order()
        rooms = sorted([r for r in rooms if r["room"] in order], key=lambda r: order.index(r["room"]))
    enum = story_enum()
    out = os.path.abspath(args.out)
    os.makedirs(os.path.join(out, "inputs"), exist_ok=True)
    # (a foe touched on a corner walk started a battle nobody fought: walk_to sits battles out, so the row hung to
    # the 10-minute timeout with every later still missing, aji_01/dou_01/dou_05/gon_04 in b01-b03; the auto battler
    # runs away from its first command and the walk goes on)
    base = {"TTYD_SHOT_FINAL": "1", "TTYD_WINDOW_SIZE": args.size, "TTYD_AUTO_BATTLE": "1",
            "TTYD_AUTO_BATTLE_RUN": "1"}
    rmenv = dict(base, TTYD_REMAKE_ROOT=args.root, TTYD_REMAKE_MODELS="1", TTYD_REMAKE_MAPS="1",
                 TTYD_REMAKE_FEETLOG="1", TTYD_REMAKE_DOORCHECK="1")
    entries, specs, cur = [], [], []
    for i, r in enumerate(rooms):
        room = r["room"]
        if args.flicker:
            states = [("flk", DEFAULT_STORY, FLK_INPUT, ["burst"])]
        elif args.quick:
            states = [(f"s{s}", s, input_room_quick(room), cams_room_quick(room)) for s in story_states(room, enum)]
            states += [(f"d{k + 1}", DEFAULT_STORY, input_door_quick(h), CAMS_DOOR_QUICK)
                       for k, (_, h) in enumerate(doors(room))]
        else:
            states = [(f"s{s}", s, input_room(room), cams_room(room)) for s in story_states(room, enum)]
            states += [(f"d{k + 1}", DEFAULT_STORY, input_door(h), CAMS_DOOR) for k, (_, h) in enumerate(doors(room))]
        for st, story, inp, cams in states:
            key = f"{room}.{st}"
            p = os.path.join(out, "inputs", key + ".txt")
            with open(p, "w", encoding="utf-8", newline="\n") as f:
                f.write("\n".join(inp) + "\n")
            p = p.replace("\\", "/")
            entries.append({"key": key, "room": room, "area": r["area"], "state": st, "story": story,
                            "cams": cams, "note": r.get("note", "")})
            start = catalog_state(room, story, args) if not st.startswith("d") and st != "flk" else None
            if start:
                # with no map warp the script starts at the title (input_pc.c: it waits for the warp only when
                # there is one), and its stills lose the warp's "<map>__" (shot_of reads an unprefixed still as
                # "moved"): the catalog start's waits first (the room, the controls, Mario still), each still named
                # <room>__NAME as the warp named it
                import savestates
                meta = json.load(open(start[1][:-4] + ".json", encoding="utf-8"))  # (its "still": a boat's isn't)
                cin = savestates.start_lines(dict(meta, map=room)) + [
                    re.sub(r"^shot (@?)(\S+)", lambda m: f"shot {m.group(1)}{room}__{m.group(2)}", ln) for ln in inp]
                p = os.path.join(out, "inputs", key + ".catalog.txt")
                with open(p, "w", encoding="utf-8", newline="\n") as f:
                    f.write("\n".join(cin) + "\n")
                p = p.replace("\\", "/")
            for kind, env in (("gc", base), ("rm", rmenv)):
                env = dict(env, **FLK_ENV) if st == "flk" else env
                row = {"name": f"{key}__{kind}", "map": room, "input": p, "env": dict(env), "gif": 0, "story": story}
                if start:
                    # the savestate catalog's state (tools/port/savestates.py): the room at that story, Mario still,
                    # its foes beaten when it was made (no battle on the corner walks). The runner loads it instead
                    # of the map warp: TTYD_LOAD_SAVE set, TTYD_MAP / TTYD_STORY left out ("map" stays the row's room);
                    # tips and the settings hint off as the warp had them (savestates.START_ENV)
                    row["start"], row["state"] = start
                    row["env"].update(savestates.START_ENV, TTYD_LOAD_SAVE=start[1])
                cur.append(row)
        if (i + 1) % args.batch == 0:
            specs.append(cur)
            cur = []
    if cur:
        specs.append(cur)
    for n, s in enumerate(specs, 1):
        with open(os.path.join(out, f"spec_{n}.json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(s, f, indent=1)
    with open(os.path.join(out, "plan.json"), "w", encoding="utf-8", newline="\n") as f:
        json.dump({"rooms": len(rooms), "entries": entries}, f, indent=1)
    stills = sum(len(e["cams"]) for e in entries)
    print(f"{out}: {len(rooms)} rooms, {len(entries)} room states, {stills} remake stills, "
          f"{sum(len(s) for s in specs)} rows in {len(specs)} specs")


# ----------------------------------------------------------------------------------------------- check ---
def lazy_imports():
    global np, Image, ImageDraw
    import numpy as np  # noqa
    from PIL import Image, ImageDraw  # noqa


def load(path):
    im = Image.open(path).convert("RGB")
    return np.asarray(im.resize((W, H), Image.BILINEAR), dtype=np.float32)


def luma(a):
    return a[..., 0] * 0.299 + a[..., 1] * 0.587 + a[..., 2] * 0.114


def blocks(x):
    """per 8x8 block mean and std of a 2-D array"""
    hh, ww = H // B, W // B
    v = x[: hh * B, : ww * B].reshape(hh, B, ww, B)
    return v.mean(axis=(1, 3)), v.std(axis=(1, 3))


def components(mask):
    """sizes (block counts) and labels of 4-connected True regions"""
    hh, ww = mask.shape
    lab = np.zeros(mask.shape, dtype=np.int32)
    sizes = [0]
    for y0 in range(hh):
        for x0 in range(ww):
            if not mask[y0, x0] or lab[y0, x0]:
                continue
            n = len(sizes)
            stack, cnt = [(y0, x0)], 0
            lab[y0, x0] = n
            while stack:
                y, x = stack.pop()
                cnt += 1
                for v, u in ((y + 1, x), (y - 1, x), (y, x + 1), (y, x - 1)):
                    if 0 <= v < hh and 0 <= u < ww and mask[v, u] and not lab[v, u]:
                        lab[v, u] = n
                        stack.append((v, u))
            sizes.append(cnt)
    return sizes, lab


def biggest(mask):
    sizes, lab = components(mask)
    if len(sizes) == 1:
        return 0.0, np.zeros_like(mask)
    k = int(np.argmax(sizes))
    return sizes[k] / mask.size, lab == k


def actors_mask():
    """blocks where Mario and the partner usually stand (bottom-centre): left out of flicker"""
    m = np.zeros((H // B, W // B), dtype=bool)
    m[int(H / B * 0.45):, int(W / B * 0.30): int(W / B * 0.70)] = True
    return m


def detail(l):
    """fine detail: mean absolute Laplacian"""
    lap = np.abs(4 * l[1:-1, 1:-1] - l[:-2, 1:-1] - l[2:, 1:-1] - l[1:-1, :-2] - l[1:-1, 2:])
    return float(lap.mean())


def block_hsv(a):
    """per-block mean colour as hue (degrees), saturation, value"""
    hh, ww = H // B, W // B
    m = a[: hh * B, : ww * B].reshape(hh, B, ww, B, 3).mean(axis=(1, 3)) / 255
    r, g, b = m[..., 0], m[..., 1], m[..., 2]
    mx, mn = np.maximum(np.maximum(r, g), b), np.minimum(np.minimum(r, g), b)
    d = mx - mn
    s = np.where(mx > 0, d / np.maximum(mx, 1e-6), 0)
    h = np.zeros_like(mx)
    k = d > 1e-6
    rr = k & (mx == r)
    gg = k & (mx == g) & ~rr
    bb = k & ~rr & ~gg
    h[rr] = ((g - b)[rr] / d[rr]) % 6
    h[gg] = (b - r)[gg] / d[gg] + 2
    h[bb] = (r - g)[bb] / d[bb] + 4
    return h * 60, s, mx


def magenta(a):
    r, g, b = a[..., 0], a[..., 1], a[..., 2]
    return float(((r > 180) & (b > 180) & (g < 90)).mean())


def toggles(f0, f1, f2):
    """block share of pixels going A->B->A over three frames"""
    d01 = np.abs(luma(f0) - luma(f1))
    d02 = np.abs(luma(f0) - luma(f2))
    t = ((d01 > 40) & (d02 < 12)).astype(np.float32)
    m, _ = blocks(t)
    return m > 0.15


SCENE_CHANGE = 0.25  # block share that changed for good over the three frames: a transition, not a flicker


def scene_change(f0, f2):
    """share of blocks that changed from the first frame to the third (A->B, kept): a battle's curtain coming
    down, a fade, a cut. The flicker gate can't judge such frames: the curtain falls in both captures at different
    frames, so the GameCube's toggles don't cancel the remake's (dou_05's spawn, an encounter at the spawn, render
    #10 2026-11-18)"""
    m, _ = blocks((np.abs(luma(f0) - luma(f2)) > 40).astype(np.float32))
    return float((m > 0.15).mean())


def image_gates(rm, gc, flicker=None):
    """gates tripped by one remake still against its GameCube pair: {gate: (value, mask or None)}"""
    out = {}
    lr, lg = luma(rm), luma(gc)
    if float(lg.std()) < 6 or float(lg.mean()) < 6:
        return {"nogc": (float(lg.mean()), None)}  # the GameCube pair shows nothing (a blank capture): no evidence
    mr, sr = blocks(lr)
    mg, sg = blocks(lg)
    # black: flat near-black blocks in ours where the reference is lit
    v, mask = biggest((mr < 16) & (sr < 6) & (mg > 40))
    if v >= 0.05:
        out["black"] = (v, mask)
    v, mask = biggest((mr > 245) & (sr < 5) & (mg < 225))
    if v >= 0.04:
        out["white"] = (v, mask)
    v, mask = biggest((sr < 2.5) & (sg > 10) & (mr >= 16) & (mr <= 245))
    if v >= 0.08:
        out["hole"] = (v, mask)
    # hue: a surface of another colour family than the reference's at the same place (both coloured): a teal house
    # wall where the GameCube's is yellow, a cyan floor (calibrated: aaa_00 0.13, rsh_01_a 0.29; clean rooms < 0.03)
    hr, sr2, vr = block_hsv(rm)
    hg, sg2, vg = block_hsv(gc)
    dh = np.abs(hr - hg)
    dh = np.minimum(dh, 360 - dh)
    v, mask = biggest((dh > 70) & (sr2 > 0.3) & (sg2 > 0.3) & (vr > 0.2) & (vg > 0.2))
    if v >= 0.06:
        out["hue"] = (v, mask)
    mm, mgc = magenta(rm), magenta(gc)
    if mm - mgc >= 0.005:
        out["magenta"] = (mm, None)
    dr, dg = detail(lr), detail(lg)
    if dg > 2.0 and dr < 0.35 * dg:
        out["blur"] = (dr / dg, None)
    lmr, lmg = float(lr.mean()), float(lg.mean())
    if lmg > 8 and (lmr < 0.45 * lmg or lmr > 2.2 * lmg):
        out["tone"] = (lmr / lmg, None)
    if flicker is not None:
        trm, tgc = flicker
        act = actors_mask()
        a = trm & ~act
        share = float(a.mean()) - (float((tgc & ~act).mean()) if tgc is not None else 0.0)
        if share >= 0.01:
            out["flicker"] = (share, a)
    return out


LOGGATES = (
    ("texfail", re.compile(r"\[remake3d\] texture \S+: ")),
    ("notex", re.compile(r"\[remake3d\] \S+: shape \S+ has no texture")),
    ("mix", re.compile(r"\[remake3d\] (missing: \S+\.bfres\.zst|.*too little memory left for the remake room)")),
    ("map", re.compile(r"\[remake3d\] \S+: (no bone \S+ to (hide|follow)|bad story gate)")),
    ("prim", re.compile(r"\[remake3d\] \S+: primitive \d+ not drawn")),
    # the flicker row's own detectors : a lamp set churning, a light state flickering
    ("flickerlog", re.compile(r"^\[remake3d\] (lamps .*: set churn|light .*: state flicker)")),
    # the exits' check: a GameCube exit the remake draws a wall or a shut record over (remake_roaddoor.inc)
    ("exit", re.compile(r"^\[remake3d\] doorcheck \S+: .* BLOCKED by ")),
)
WORDS = re.compile(r"\[remake3d\] (\S+): words in (\S+) \(wanted (\S+);")
EXIT_NAME = re.compile(r"doorcheck \S+: (\S+) ")  # (an exit gate line's hit name: per-exit allowances)


LIGHT = re.compile(r"\[remake3d\] light (\S+): state (\S+), set")


def log_gates(path):
    out = {}
    if not path or not os.path.exists(path):
        return out
    states = {}
    for line in open(path, encoding="utf-8", errors="replace"):
        m = LIGHT.search(line)
        if m:
            states.setdefault(m.group(1), []).append(m.group(2))
        for g, rx in LOGGATES:
            if rx.search(line):
                out.setdefault(g, []).append(line.strip()[11:140])
        m = WORDS.search(line)
        if m and m.group(2) != m.group(3):
            out.setdefault("lang", []).append(line.strip()[11:140])
    for room, seq in states.items():  # a light state flipping back and forth in one room (gor_01's Shop/-)
        flips = sum(1 for a, b in zip(seq, seq[1:]) if a != b)
        if flips > 4:
            out.setdefault("lightflip", []).append(f"light {room}: {flips} state changes ({' '.join(seq[:8])} ...)")
    return out


# the GameCube inventory ("are we rendering both the GC and remake assets when remake is on?"):
# every "gcdraw <room> <kind> <name>: <reason>" line (newer builds), or on older builds the keep sweep's "keepsweep
# kept <room> <part>: <why>" and "missing: <file>.bfres.zst". Category: "no remake equivalent", "not mapped yet" or
# "bug"; the last two are FAIL rows (gate gcmix) with an owner.
GCDRAW = re.compile(r"\[remake3d\] gcdraw (\S+) (\S+) (.+?): (.+)$")
KEPT = re.compile(r"\[remake3d\] keepsweep kept (\S+) (\S+): (.+)$")
MISSING = re.compile(r"\[remake3d\] missing: (\S+)\.bfres\.zst")
REMAKE_ROOT = os.environ.get("TTYD_REMAKE_ROMFS", "")  # your remake folder
GC_OWNER = {  # reason prefix -> owner
    "keep list, GameCube water": "materials writer",
    "keep list": "room pipeline (keep sweep / claims)",
    "claimed record or house door": "room pipeline (keep sweep / claims)",
    "kept by a claim or a house": "room pipeline (keep sweep / claims)",
    "no remake room": "room pipeline (unmapped rooms)",
    "remake room model missing": "remake audit",
    "no remake stage": "battle stage writer",
    "stage keep list": "battle stage writer",
    "no stage piece takes it": "battle stage writer",
    "no remake row": "character rows (anim auditor)",
    "play-as pick lacks": "retarget / anim writer",
    "no remake clip": "anim auditor",
    "held GameCube through": "anim auditor",
    "retarget did not draw": "retarget writer",
    "remake model file missing": "remake audit",
    "GameCube part over the remake model": "retarget writer",
    "unexplained": "remake audit",
}


def gc_category(kind, room, name, reason, noequiv):
    if (kind, name) in noequiv or (kind, name.split()[0]) in noequiv or (kind == "room" and (kind, room) in noequiv):
        return "no remake equivalent"
    if reason.startswith("kept by a claim or a house"):
        # (older builds: the sweep's list, before the house and claim rules hide what the remake's house or record
        # draws, so not proof the part draws: the gcdraw line on a newer build decides)
        return "unverified (older build)"
    if reason.startswith(("unexplained", "retarget did not draw", "remake model file missing",
                          "remake room model missing")):
        return "bug"
    if reason.startswith("no remake room") and name == "-":
        # the GameCube drawing the first frames of the next room, after an exit walk unloaded the remake room and
        # before the destination loaded (R3, 11-20: moo_01 log, "freed <Mobj>" then "remake-cam: on, but no remake
        # room drawn yet"): a map-change transient, not an unmapped room
        return "kept by design"
    if reason.startswith("no remake room"):
        ok = os.path.exists(os.path.join(REMAKE_ROOT, "map", "field", room + ".bfres.zst"))
        return "not mapped yet" if ok else "no remake equivalent"
    if reason.startswith("GameCube part over the remake model"):
        return "no remake equivalent"
    if room.startswith("mri_") and name.lower().startswith("s_sui"):
        # mri's S_sui_l / S_sui_hikari / S_sui_kage / S_sui_01.. are the switch puzzle's parts (sui = switch, not
        # water; render #13b 11-20: the scripts move S_sui_l and rebind its collision, and show or hide the beam and
        # shadow), rightly kept
        return "kept by design"
    if reason.startswith(("keep list", "stage keep list", "claimed record or house door")) and not reason.startswith("keep list, GameCube water"):
        # the part is on the room's keep list (its scripts or data name it) or is a record/door the remake makes its
        # own way: kept on purpose, so not a gcmix FAIL (every sweep judge marked these PASS-by-design by hand)
        return "kept by design"
    return "not mapped yet"


def gc_owner(reason):
    for k, v in GC_OWNER.items():
        if reason.startswith(k):
            return v
    return "remake audit"


def gc_lines(path):
    """[(room, kind, name, reason)] from one remake row's log"""
    out = []
    if not path or not os.path.exists(path):
        return out
    seen = set()
    for line in open(path, encoding="utf-8", errors="replace"):
        m = GCDRAW.search(line)
        if m:
            t = (m.group(1), m.group(2), m.group(3), m.group(4).strip())
        else:
            m = KEPT.search(line)
            if m:
                why = "keep list" if m.group(3).startswith("no remake") else "kept by a claim or a house"
                t = (m.group(1), "part", m.group(2), why + " (keep sweep, older build)")
            else:
                m = MISSING.search(line)
                if not m:
                    continue
                t = ("-", "char", m.group(1), "remake model file missing (older build)")
        if t not in seen:
            seen.add(t)
            out.append(t)
    return out


def gc_inventory(rows, out_dir, noequiv):
    """the inventory over every remake row: (markdown text, {room: [fail lines]})"""
    items = {}  # (room, kind, name) -> (reason, category, rows)
    for (key, kind), (rowdir, run) in rows.items():
        if kind != "rm":
            continue
        for room, k, name, reason in gc_lines(os.path.join(rowdir, "stdout.log")):
            if room == "-":
                room = key.split(".")[0]
            cat = gc_category(k, room, name, reason, noequiv)
            it = items.setdefault((room, k, name), [reason, cat, set()])
            it[2].add(key)
    by_cat, by_reason, rooms_gc, chars = {}, {}, {}, {}
    for (room, k, name), (reason, cat, keys) in items.items():
        by_cat[cat] = by_cat.get(cat, 0) + 1
        r0 = re.sub(r" \(.*", "", reason)
        by_reason[(k, r0, cat)] = by_reason.get((k, r0, cat), 0) + 1
        if k in ("part", "room", "stage"):
            rooms_gc.setdefault(room, {}).setdefault(cat, []).append((k, name, reason))
        else:
            chars.setdefault(name.split()[0], []).append((room, k, name, reason, cat))
    fails = {}
    md = [f"GameCube still drawn with the remake on (gcdraw / keep sweep lines of {sum(1 for x in rows if x[1] == 'rm')} "
          f"remake rows): {len(rooms_gc)} rooms or battles with GameCube parts, {len(chars)} character/object models "
          f"drawn GameCube at least once. Items by category: "
          + ", ".join(f"{c} {n}" for c, n in sorted(by_cat.items())) + ".", "",
          "| kind | reason | category | items | owner |", "|---|---|---|---|---|"]
    for (k, r0, cat), n in sorted(by_reason.items(), key=lambda x: -x[1]):
        md.append(f"| {k} | {r0} | {cat} | {n} | {gc_owner(r0)} |")
    md += ["", "Per room (parts drawn GameCube; FAIL = not mapped yet or bug):", "",
           "| room | not mapped yet | bug | no equivalent | unverified (older build) | examples | kept by design |",
           "|---|---|---|---|---|---|---|"]
    for room in sorted(rooms_gc):
        c = rooms_gc[room]
        nm, bg, ne = len(c.get("not mapped yet", [])), len(c.get("bug", [])), len(c.get("no remake equivalent", []))
        ex = ", ".join(f"{n} ({re.sub(r' [(].*', '', r)})" for _, n, r in (c.get("bug", []) + c.get("not mapped yet", []))[:4])
        uv = len(c.get("unverified (older build)", []))
        md.append(f"| {room} | {nm} | {bg} | {ne} | {uv} | {ex} | {len(c.get('kept by design', []))} |")
        if nm or bg:
            fails.setdefault(room, []).append(f"gcmix {nm + bg} GameCube parts ({ex})")
    md += ["", "Per character/object model drawn GameCube:", "",
           "| model | rooms | moves/reasons | category | owner |", "|---|---|---|---|---|"]
    for model in sorted(chars):
        lst = chars[model]
        cats = sorted({x[4] for x in lst})
        reasons = sorted({re.sub(r" [(].*", "", x[3]) for x in lst})
        moves = sorted({x[2].split(" ", 1)[1] for x in lst if " " in x[2]})
        rs = sorted({x[0] for x in lst})
        md.append(f"| {model} | {len(rs)} ({', '.join(rs[:4])}) | {'; '.join(reasons)}"
                  f"{(': ' + ' '.join(moves[:6])) if moves else ''} | {'/'.join(cats)} | {gc_owner(reasons[0])} |")
        for x in lst:
            if x[4] != "no remake equivalent":
                fails.setdefault(x[0], []).append(f"gcmix char {x[2]} ({re.sub(r' [(].*', '', x[3])})")
    text = "\n".join(md) + "\n"
    with open(os.path.join(out_dir, "gc_inventory.md"), "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    with open(os.path.join(out_dir, "gc_inventory.csv"), "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["room", "kind", "name", "reason", "category", "owner", "rows"])
        for (room, k, name), (reason, cat, keys) in sorted(items.items()):
            w.writerow([room, k, name, reason, cat, gc_owner(reason), " ".join(sorted(keys))])
    return text, fails


def read_noequiv(path):
    """gc_noequiv.txt: "<kind> <name> <reason>" lines: GameCube things with no remake counterpart (checked)"""
    out = {}
    if path and os.path.exists(path):
        for line in open(path, encoding="utf-8"):
            p = line.split(None, 2)
            if len(p) == 3 and not line.startswith("#"):
                out[(p[0], p[1])] = p[2].strip()
    return out


def find_rows(runs):
    """{(key, kind): (rowdir, run)}; newer runs (later on the command line) win"""
    rows = {}
    for run in runs:
        for row in sorted(os.listdir(run)):
            m = re.match(r"^(.+?)__(gc|rm)$", row)  # (<room>.<state>, or a feature's <name>.<state>)
            d = os.path.join(run, row)
            if not (m and os.path.isdir(d)):
                continue
            name = os.path.basename(run.rstrip("/\\"))
            if not os.path.isdir(os.path.join(d, "shots")):  # a testpass run: <run>/<row>/<version>/shots
                sub = [os.path.join(d, v) for v in ("us", "jp", "eu") if os.path.isdir(os.path.join(d, v))]
                d = sub[0] if sub else d
                if not os.path.isdir(os.path.join(d, "shots")):  # an online row: <version>/<role>/shots, per player
                    for role in sorted(os.listdir(d)):
                        if os.path.isdir(os.path.join(d, role, "shots")):
                            rows[(f"{m.group(1)}@{role}", m.group(2))] = (os.path.join(d, role), name)
                    continue
            rows[(m.group(1), m.group(2))] = (d, name)
    return rows


def row_log(rowdir):
    """the game's log: caps20's stdout.log, testpass's log.txt"""
    for fn in ("stdout.log", "log.txt"):
        if os.path.exists(os.path.join(rowdir, fn)):
            return os.path.join(rowdir, fn)
    return None


def shot_of(rowdir, room, cam):
    """(path, moved): the still named cam, of any map (moved = not the room's own)"""
    shots = os.path.join(rowdir, "shots")
    if not os.path.isdir(shots):
        return None, False
    for fn in os.listdir(shots):
        m = re.match(r"(.+?)__(.+?)_final\.png$", fn) or re.match(r"(.+?)__(.+?)\.png$", fn)
        if m and m.group(2) == cam:
            return os.path.join(shots, fn), m.group(1) != room
    for fn in (cam + "_final.png", cam + ".png"):  # (a frame capture, shot_<frame>.png: no map in its name)
        if os.path.exists(os.path.join(shots, fn)):
            return os.path.join(shots, fn), True
    return None, False


def read_allow(path):
    allow = {}
    if path and os.path.exists(path):
        for line in open(path, encoding="utf-8"):
            p = line.split(None, 2)
            if len(p) == 3 and not line.startswith("#"):
                allow[(p[0], p[1])] = p[2].strip()
    return allow


def allowed(allow, key, room, gate):
    return (key, gate) in allow or (room, gate) in allow


def sheet_jpg(path, gc, rm, masks, label):
    tw, th = 320, 180
    im = Image.new("RGB", (tw * 2, th + 16), (0, 0, 0))
    im.paste(Image.fromarray(gc.astype("uint8")).resize((tw, th)), (0, 16))
    r = Image.fromarray(rm.astype("uint8")).resize((tw, th)).convert("RGBA")
    over = Image.new("RGBA", r.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(over)
    sx, sy = tw / (W // B), th / (H // B)
    for m in masks:
        for y, x in zip(*np.nonzero(m)):
            d.rectangle([x * sx, y * sy, (x + 1) * sx - 1, (y + 1) * sy - 1], outline=(255, 0, 0, 200))
    im.paste(Image.alpha_composite(r, over).convert("RGB"), (tw, 16))
    ImageDraw.Draw(im).text((4, 2), label[:100], fill=(255, 255, 0))
    im.save(path, quality=80)


def contact(fails_dir, out_dir, per=24):
    files = sorted(glob.glob(os.path.join(fails_dir, "*.jpg")))
    for n in range(0, len(files), per):
        part = files[n: n + per]
        cols = 3
        rows = (len(part) + cols - 1) // cols
        sheet = Image.new("RGB", (640 * cols, 196 * rows), (20, 20, 20))
        for i, f in enumerate(part):
            sheet.paste(Image.open(f), ((i % cols) * 640, (i // cols) * 196))
        sheet.save(os.path.join(out_dir, f"fails_sheet_{n // per + 1}.jpg"), quality=75)


_TESTPASS = None


def flk_gates(testpass, rmdir, gcdir):
    """the flk row's gates: testpass's flicker detector (steps, not ramps) on the remake burst, less the cells where
    the GameCube burst of the same walk flickers too (its own lamps, the scene's own blinking); nocapture when the
    burst is short. The burst lands in shots/ as burst_*.png beside the named `shot flk` stills: moved to burst/."""
    global _TESTPASS
    if _TESTPASS is None:
        import importlib.util
        spec = importlib.util.spec_from_file_location("testpass_flk", testpass)
        _TESTPASS = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(_TESTPASS)

    def burst(rowdir):
        b = os.path.join(rowdir, "burst")
        os.makedirs(b, exist_ok=True)
        for f in glob.glob(os.path.join(rowdir, "shots", "burst_*")):
            os.replace(f, os.path.join(b, os.path.basename(f)))
        return b

    text = open(os.path.join(rmdir, "stdout.log"), encoding="utf-8", errors="replace").read()
    summary, why = _TESTPASS.flicker_verdict(burst(rmdir), FLK_CHECK, text)
    if summary.get("events") is None:
        return {"nocapture": f"burst {summary.get('frames', 0)} of {FLK_CHECK['frames']} frames"}
    gates = {}
    if summary["events"]:
        gccells = set()
        if gcdir:
            n, ev = _TESTPASS.flicker_events(burst(gcdir), FLK_CHECK)
            gccells = {c for _, c, _ in ev}
        own = [ev for ev in summary["first"] if ev[1] not in gccells]
        cells = [c for c in summary["cells"] if c not in gccells]
        if cells:
            gates["flicker"] = f"{summary['events']} events in cells {cells} (frame, cell, jump) {own[:4]}"
    for w in why:
        if "lamp set churn" in w or "light state flicker" in w:
            gates["flickerlog"] = w[len("flicker_check: "):]
    return gates


def check(args):
    lazy_imports()
    pl = {"rooms": 0, "entries": []}
    for p in args.plan:
        one = json.load(open(p, encoding="utf-8"))
        pl["rooms"] = max(pl["rooms"], one["rooms"])
        pl["entries"] += one["entries"]
    rows = find_rows(args.run)
    allow = read_allow(args.allow)
    os.makedirs(args.out, exist_ok=True)
    fails_dir = os.path.join(args.out, "fails")
    os.makedirs(fails_dir, exist_ok=True)
    for f in glob.glob(os.path.join(fails_dir, "*.jpg")):
        os.remove(f)
    results = []  # (entry, cam, status, gates{g: detail}, run)
    for e in pl["entries"]:
        key, room = e["key"], e["room"]
        rmrow, gcrow = rows.get((key, "rm")), rows.get((key, "gc"))
        if rmrow is None:
            results.append((e, "*", "NOTRUN", {}, ""))
            continue
        lg = log_gates(row_log(rmrow[0]))
        lg = {g: v for g, v in lg.items() if not allowed(allow, key, room, g)}
        if "exit" in lg:  # (an exit reviewed as fine: "room exit:<its hit name> reason" in the allowances)
            lg["exit"] = [ln for ln in lg["exit"] if not (EXIT_NAME.search(ln) and allowed(
                allow, key, room, "exit:" + EXIT_NAME.search(ln).group(1)))]
            if not lg["exit"]:
                del lg["exit"]
        if e["state"] == "flk":
            gates = flk_gates(args.testpass, rmrow[0], gcrow[0] if gcrow else None)
            gates = {g: v for g, v in gates.items() if not allowed(allow, key, room, g)}
            for g, lines in lg.items():
                gates[g] = f"{len(lines)}x {lines[0]}"
            results.append((e, "burst", "FAIL" if gates else "PASS", gates, rmrow[1]))
            continue
        for cam in e["cams"]:
            if re.search(r"_f[12]$", cam):
                continue  # the flicker frames go with their camera
            gates = {}
            rmp, moved = shot_of(rmrow[0], room, cam)
            gcp = shot_of(gcrow[0], room, cam)[0] if gcrow else None
            if rmp is None:
                gates["nocapture"] = "no remake still"
            elif moved and not e.get("anymap"):
                results.append((e, cam, "MOVED", {"moved": os.path.basename(rmp)}, rmrow[1]))
                continue
            elif gcp is None:
                gates["nocapture"] = "no GameCube pair"
            else:
                rm, gc = load(rmp), load(gcp)
                fl = None
                f1, f2 = shot_of(rmrow[0], room, cam + "_f1")[0], shot_of(rmrow[0], room, cam + "_f2")[0]
                if f1 and f2:
                    g1 = shot_of(gcrow[0], room, cam + "_f1")[0]
                    g2 = shot_of(gcrow[0], room, cam + "_f2")[0]
                    r1, r2 = load(f1), load(f2)
                    gg = (load(g1), load(g2)) if g1 and g2 else None
                    if scene_change(rm, r2) >= SCENE_CHANGE or (gg and scene_change(gc, gg[1]) >= SCENE_CHANGE):
                        fl = None  # (a transition in the three frames, a battle's curtain: no flicker verdict here)
                    else:
                        fl = (toggles(rm, r1, r2), toggles(gc, *gg) if gg else None)
                ig = image_gates(rm, gc, fl)
                ig = {g: v for g, v in ig.items() if not allowed(allow, key, room, g)}
                for g, (v, _) in ig.items():
                    gates[g] = f"{v:.3f}"
                if ig:
                    sheet_jpg(os.path.join(fails_dir, f"{key}__{cam}.jpg"), gc, rm,
                              [m for _, m in ig.values() if m is not None],
                              f"{key} {cam}: " + " ".join(sorted(ig)) + (" + log " + " ".join(sorted(lg)) if lg else ""))
            if cam == e["cams"][0]:
                for g, lines in lg.items():
                    gates[g] = f"{len(lines)}x {lines[0]}"
            if rmp is not None and not args.no_golden:
                golden_note(rmrow[0], rmp, key, cam, args.out)
            results.append((e, cam, "FAIL" if gates else "PASS", gates, rmrow[1]))
    # the GameCube inventory: a room drawing GameCube parts or characters not mapped yet (or by a bug) fails gcmix
    inv, gfails = gc_inventory(rows, args.out, read_noequiv(args.noequiv))
    first = {}
    for e in pl["entries"]:
        first.setdefault(e["room"], e)
    for room, lines in sorted(gfails.items()):
        e = first.get(room)
        if e is None or allowed(allow, e["key"], room, "gcmix"):
            continue
        results.append((e, "gcmix", "FAIL", {"gcmix": f"{len(lines)}x {lines[0]}"}, ""))
    write_outputs(args, pl, results)
    contact(fails_dir, args.out)
    print(inv)
    if args.coverage:
        t = open(args.coverage, encoding="utf-8").read()
        a, b = "<!-- remake_gc: begin -->", "<!-- remake_gc: end -->"
        if a in t and b in t:
            t = t[: t.index(a) + len(a)] + "\n" + inv + t[t.index(b):]
            open(args.coverage, "w", encoding="utf-8", newline="\n").write(t)


GOLDEN = {}  # (key, cam) -> (status, why, sheet): the remake still against its approved golden (golden.py)


def golden_note(rowdir, rmp, key, cam, out):
    """the remake still against its golden (the row <key>__rm's, golden.py's store): same / changed (a sheet in
    OUT/golden_cmp, then one contact sheet of the changed only) / new; gates PASS + golden same = auto-pass"""
    import golden
    ver = os.path.basename(rowdir) if os.path.basename(rowdir) in ("us", "jp", "eu") else "-"
    still = "shots/" + os.path.basename(rmp)
    gpath = os.path.join(golden.unit_dir(key + "__rm", ver), still)
    if not os.path.exists(gpath):
        GOLDEN[(key, cam)] = ("new", "no golden", "")
        return
    num, extra = golden.compare_pair(gpath, rmp)
    sheet = ""
    if not num["same"]:
        sheet = os.path.join(out, "golden_cmp", f"{key}__{cam}.jpg")
        golden.make_sheet(gpath, rmp, extra, sheet, f"{key} {cam}  {num['why']}")
    GOLDEN[(key, cam)] = ("same" if num["same"] else "changed", num["why"], sheet)


def golden_contact(out):
    rows = [dict(status="changed", sheet=s) for st, _, s in GOLDEN.values() if st == "changed" and s]
    if not rows:
        return []
    import golden
    return golden.changed_sheets(out, rows)


def write_outputs(args, pl, results):
    with open(os.path.join(args.out, "gates.csv"), "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f)
        w.writerow(["room", "state", "story", "camera", "status", "gates", "classes", "run", "golden"])
        for e, cam, st, g, run in results:
            w.writerow([e["room"], e["state"], e["story"], cam, st, " ".join(f"{k}={v}" for k, v in g.items()),
                        " ".join(sorted({CLASS.get(k, k) for k in g})), run,
                        GOLDEN.get((e["key"], cam), ("", "", ""))[0]])
    if GOLDEN:
        n = {k: sum(1 for v in GOLDEN.values() if v[0] == k) for k in ("same", "changed", "new")}
        sheets = golden_contact(args.out)
        print(f"golden: {n['same']} SAME, {n['changed']} CHANGED, {n['new']} NEW (remake stills against their "
              f"goldens){'; changed only: ' + ', '.join(sheets) if sheets else ''}")
    # room status: FAIL if any still fails; NOTRUN if any state not run (and none fails); PASS otherwise
    by_room = {}
    for e, cam, st, g, run in results:
        r = by_room.setdefault(e["room"], {"area": e["area"], "st": set(), "fails": []})
        r["st"].add(st)
        if st == "FAIL":
            r["fails"].append((e["state"], cam, g))
    def status(r):
        if "FAIL" in r["st"]:
            return "FAIL"
        if "NOTRUN" in r["st"]:
            return "not run" if r["st"] <= {"NOTRUN"} else "part run"
        return "gates pass"
    areas = {}
    for room, r in sorted(by_room.items()):
        a = areas.setdefault(r["area"], {"gates pass": [], "FAIL": [], "part run": [], "not run": []})
        a[status(r)].append(room)
    md = ["| area | gates pass | FAIL | part run | not run | FAIL rooms (gates) |", "|---|---|---|---|---|---|"]
    tot = {"gates pass": 0, "FAIL": 0, "part run": 0, "not run": 0}
    for area, a in sorted(areas.items()):
        for k in tot:
            tot[k] += len(a[k])
        fl = ", ".join(f"{room} ({' '.join(sorted({g for _, _, gg in by_room[room]['fails'] for g in gg}))})"
                       for room in a["FAIL"])
        md.append(f"| {area} | {len(a['gates pass'])} | {len(a['FAIL'])} | {len(a['part run'])} | "
                  f"{len(a['not run'])} | {fl} |")
    md.append(f"| all | {tot['gates pass']} | {tot['FAIL']} | {tot['part run']} | {tot['not run']} | |")
    stills = [x for x in results if x[2] in ("PASS", "FAIL")]
    head = (f"Gate matrix ({len(pl['entries'])} room states of {pl['rooms']} rooms; stills checked "
            f"{len(stills)}: {sum(1 for x in stills if x[2] == 'PASS')} PASS, "
            f"{sum(1 for x in stills if x[2] == 'FAIL')} FAIL; moved {sum(1 for x in results if x[2] == 'MOVED')}). "
            "\"gates pass\" is not PASS: the judge still looks.")
    cls = {}
    for room, r in by_room.items():
        for st, cam, g in r["fails"]:
            for k in g:
                cls.setdefault(CLASS.get(k, k), set()).add(room)
    cl = ["| class | rooms | examples |", "|---|---|---|"]
    for c, rs in sorted(cls.items(), key=lambda x: -len(x[1])):
        cl.append(f"| {c} | {len(rs)} | {', '.join(sorted(rs)[:12])} |")
    text = "\n".join([head, "", *md, "", "FAIL classes (rooms per class; a bug row each, owner in the FAIL table):", "",
                      *cl]) + "\n"
    with open(os.path.join(args.out, "matrix.md"), "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    print(text)
    if args.coverage:
        t = open(args.coverage, encoding="utf-8").read()
        a, b = "<!-- remake_gates: begin -->", "<!-- remake_gates: end -->"
        if a in t and b in t:
            t = t[: t.index(a) + len(a)] + "\n" + text + t[t.index(b):]
            open(args.coverage, "w", encoding="utf-8", newline="\n").write(t)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    p = sub.add_parser("plan")
    p.add_argument("--out", required=True)
    p.add_argument("--rooms", default="")
    p.add_argument("--areas", default="")
    p.add_argument("--batch", type=int, default=25)
    p.add_argument("--root", default=os.environ.get("TTYD_REMAKE_ROMFS", ""), help="your remake folder ($TTYD_REMAKE_ROMFS)")
    p.add_argument("--size", default="960x540")
    p.add_argument("--main-story", action="store_true",
                   help="only the rooms the story passes through, in story order (story_beats.json)")
    p.add_argument("--quick", action="store_true", help="first pass: spawn + first exit; houses: door + inside")
    p.add_argument("--catalog", action="store_true",
                   help="rows start from the savestate catalog's <room>.s<story> where it is made (savestates.py sweep "
                        "+ gen): a spec row then has start/state and TTYD_LOAD_SAVE (the runner drops the map warp)")
    p.add_argument("--flicker", action="store_true",
                   help="instead: one moving-camera flicker row per room (state flk, a 360-frame burst, gc + rm)")
    c = sub.add_parser("check")
    c.add_argument("run", nargs="+")
    c.add_argument("--plan", required=True, action="append", help="a plan.json; again for more (room + flicker plans)")
    c.add_argument("--testpass", default=os.environ.get("REMAKE_GATES_TESTPASS",
                                                        os.path.join(ROOT, "tools", "port", "testpass.py")),
                   help="the testpass.py whose flicker detector judges the flk rows' bursts")
    c.add_argument("--out", required=True)
    c.add_argument("--allow", default="")
    c.add_argument("--no-golden", action="store_true", help="no comparison of the remake stills with their goldens")
    c.add_argument("--coverage", default="")
    c.add_argument("--noequiv", default=os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests",
                                                     "port", "remake_score", "gc_noequiv.txt"))
    args = ap.parse_args()
    if args.cmd == "plan":
        plan(args)
    else:
        check(args)


if __name__ == "__main__":
    main()
