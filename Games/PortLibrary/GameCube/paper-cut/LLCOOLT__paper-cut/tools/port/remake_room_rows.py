#!/usr/bin/env python3
"""Remake maps: capture rows for the room scorer (tools/port/remake_room_score.py).

Every room the remake covers (a row in port/src/common/remake_3d_rooms_<area>.inc) gets a GameCube shot and a
remake shot from the same cameras: the room's own entry camera at the spawn ("room_spawn") and again after a walk to
the room's middle ("room_center"), by tests/port/remake_score/room.txt. Small final frames (960x540, after the post
pass) are all the scorer needs. The remake row also logs Mario's feet against both floors ($TTYD_REMAKE_FEETLOG).

  remake_room_rows.py                 write tests/port/remake_score/rooms.json (the rooms, in batches)
  remake_room_rows.py --check         fail if rooms.json differs from what the .inc files give
  remake_room_rows.py spec --batch N --out SPEC.json [--root DUMP] [--size 960x540] [--input room.txt]
                                      a capture spec (a JSON list of {name, map, input, env, gif, story}) for the
                                      a still runner; rows <room>__gc and <room>__rm
  remake_room_rows.py spec --rooms jin_00,las_10 --out SPEC.json   the same for named rooms
      [--variant decals:TTYD_REMAKE_DECALS=1]   and one more remake row per room (<room>__rm@decals) with that env

Nothing of the player's dump is read or written here: the room names come from our own tables.
"""
import argparse
import json
import os
import re
import sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
INC_DIR = os.path.join(ROOT, "port", "src", "common")
OUT_JSON = os.path.join(ROOT, "tests", "port", "remake_score", "rooms.json")
INPUT = os.path.join(ROOT, "tests", "port", "remake_score", "room.txt")
BATCH = 25
STORY = 405  # the runner's default (late game: most rooms open, few cutscenes)

# rooms whose stills are not evidence of the room's look at the default story (seen on r60_r3dfit/r3dcaps*):
# kept in the list, flagged, so the scorer reports them apart
NOTES = {
    "gon_02": "battle starts on entry",
    "moo_02": "battle starts on entry",
    "kpa_02": "title card on entry",
    "yuu_01": "title card on entry",
    "las_01": "walk times out",
    "mri_19": "walk times out",
    "hei_02": "walk times out",
    "gon_11": "blank in GameCube too (script state)",
}

ROW = re.compile(r'^\s*\{"([a-z]{3}_[0-9a-z_]+)",\s*"([A-Za-z0-9_]+)",\s*(-?[0-9.]+)f')


def rooms_from_inc():
    rooms = {}
    for fn in sorted(os.listdir(INC_DIR)):
        m = re.fullmatch(r"remake_3d_rooms_([a-z]{3})\.inc", fn)
        if not m:
            continue
        with open(os.path.join(INC_DIR, fn), encoding="utf-8") as f:
            for line in f:
                r = ROW.match(line)
                if r and r.group(1) not in rooms:
                    rooms[r.group(1)] = {"room": r.group(1), "remake": r.group(2), "area": m.group(1)}
    out = []
    for i, name in enumerate(sorted(rooms)):
        e = rooms[name]
        e["batch"] = i // BATCH + 1
        if name in NOTES:
            e["note"] = NOTES[name]
        out.append(e)
    return out


def render(rooms):
    return json.dumps({"batch_size": BATCH, "story": STORY, "rooms": rooms}, indent=1) + "\n"


def spec(args):
    with open(OUT_JSON, encoding="utf-8") as f:
        data = json.load(f)
    rooms = data["rooms"]
    if args.rooms:
        want = set(args.rooms.split(","))
        rooms = [r for r in rooms if r["room"] in want]
    elif args.batch:
        rooms = [r for r in rooms if r["batch"] == args.batch]
    if not rooms:
        sys.exit("no rooms")
    inp = os.path.abspath(args.input).replace("\\", "/")
    base = {"TTYD_SHOT_FINAL": "1", "TTYD_WINDOW_SIZE": args.size}
    rows = []
    for r in rooms:
        story = r.get("story", data["story"])
        rows.append({"name": r["room"] + "__gc", "map": r["room"], "input": inp, "env": dict(base), "gif": 0,
                     "story": story})
        env = dict(base)
        env.update({"TTYD_REMAKE_ROOT": args.root, "TTYD_REMAKE_MODELS": "1", "TTYD_REMAKE_MAPS": "1",
                    "TTYD_REMAKE_FEETLOG": "1"})
        rows.append({"name": r["room"] + "__rm", "map": r["room"], "input": inp, "env": env, "gif": 0,
                     "story": story})
        for v in args.variant:  # tag:K=V[,K=V]: one more remake row with those settings (calibration controls)
            tag, _, kvs = v.partition(":")
            ev = dict(env)
            ev.update(dict(kv.split("=", 1) for kv in kvs.split(",") if kv))
            rows.append({"name": r["room"] + "__rm@" + tag, "map": r["room"], "input": inp, "env": ev, "gif": 0,
                         "story": story})
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "w", encoding="utf-8", newline="\n") as f:
        json.dump(rows, f, indent=1)
        f.write("\n")
    print(f"{args.out}: {len(rows)} rows, {len(rooms)} rooms")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--check", action="store_true")
    sub = ap.add_subparsers(dest="cmd")
    sp = sub.add_parser("spec")
    sp.add_argument("--batch", type=int, default=0)
    sp.add_argument("--rooms", default="")
    sp.add_argument("--out", required=True)
    sp.add_argument("--root", default=os.environ.get("TTYD_REMAKE_ROMFS", ""), help="your remake folder ($TTYD_REMAKE_ROMFS)")
    sp.add_argument("--size", default="960x540")
    sp.add_argument("--input", default=INPUT)
    sp.add_argument("--variant", action="append", default=[], help="tag:ENV=V[,ENV=V] another remake row per room")
    args = ap.parse_args()
    if args.cmd == "spec":
        spec(args)
        return
    text = render(rooms_from_inc())
    if args.check:
        old = open(OUT_JSON, encoding="utf-8").read() if os.path.exists(OUT_JSON) else ""
        if old != text:
            sys.exit(f"{os.path.relpath(OUT_JSON, ROOT)} is out of date: run tools/port/remake_room_rows.py")
        print("rooms.json up to date")
        return
    os.makedirs(os.path.dirname(OUT_JSON), exist_ok=True)
    with open(OUT_JSON, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)
    n = json.loads(text)["rooms"]
    print(f"{len(n)} rooms in {n[-1]['batch'] if n else 0} batches -> {os.path.relpath(OUT_JSON, ROOT)}")


if __name__ == "__main__":
    main()
