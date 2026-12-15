#!/usr/bin/env python3
"""Online co-op's follow check: did every guest stay with the host through the story?

Reads the games' "[online-follow]" lines ($TTYD_ONLINE_FOLLOW, port/src/common/statesync_follow_pc.inc): each game
says where it is (room, the house door it shows from inside, a scene, a battle, the story) each time that changes,
with the wall clock, and again once it has held for a second ("settled": where its Mario, partner and camera are).

Every place the host stayed in for a while (MIN_FRAMES of its game) is a place each guest must be in too, at some
moment from the host's arrival to GRACE_MS after it left:
- room:   the same map;
- door:   in that map, the same house door shown from inside (or none): Rogueport's houses are in the room, so a
          guest outside the house the host went into is in the right map and still left behind;
- battle: in the host's battle (the same shared battle id), playing or watching it (an allowed audience state);
- scene:  the host's scene on its screen too (its keys held, the scene shown).
And every settled line, host's or guest's, in the field: Mario's place, the partner's and the camera's finite and in
range, the camera near Mario.

Each failure names the place: the host's map, its input script's step (the line that took it there) and the story.

    python tools/port/online_follow.py RUN_DIR            a testpass online row's folder (host/log.txt, guest*/log.txt)
    python tools/port/online_follow.py host.txt guest.txt  two logs
"""
import json
import math
import os
import re
import sys

MIN_FRAMES = 120   # a host's place held this many of its frames (2 s of game time) is checked
GRACE_MS = 6000    # a guest may come this long (wall clock) after the host left the place
JOIN_MS = 4000     # checks start this long after the guest's first line (its join)
SEQ_GAME, SEQ_MAP_CHANGE, SEQ_BATTLE = 2, 3, 4
LINE = re.compile(r"^\[online-follow\] (change|settled) (.*)$")
FIELD = re.compile(r'(\w+)=("[^"]*"|\S+)')


def parse(text):
    """the follow lines of one log: [dict] in order"""
    out = []
    for ln in text.splitlines():
        m = LINE.match(ln)
        if not m:
            continue
        r = {"kind": m.group(1)}
        for k, v in FIELD.findall(m.group(2)):
            r[k] = v[1:-1] if v.startswith('"') else v
        for k in ("p", "t", "f", "seq", "scene", "battle", "bst", "watch", "pulled", "story", "step", "hseq",
                  "hbattle", "hkeysoff", "partner"):
            if k in r:
                try:
                    r[k] = int(r[k])
                except ValueError:
                    pass
        out.append(r)
    return out


def intervals(recs):
    """the state's spans from its change lines: [(start rec, end t, end f)]"""
    ch = [r for r in recs if r["kind"] == "change"]
    end_t = recs[-1]["t"] if recs else 0
    end_f = recs[-1]["f"] if recs else 0
    spans = []
    for i, r in enumerate(ch):
        nt = ch[i + 1]["t"] if i + 1 < len(ch) else end_t
        nf = ch[i + 1]["f"] if i + 1 < len(ch) else end_f
        spans.append((r, nt, nf))
    return spans


def place(r):
    """a host's place in words, for a failure"""
    return "map %s, story %s, step %s '%s'" % (r.get("map"), r.get("story"), r.get("step"), r.get("text", "").strip())


def in_battle(g, h):
    if not g.get("battle") and not g.get("bst"):
        return False
    hb, gb = h.get("bid", "00000000"), g.get("bid", "00000000")
    return hb == "00000000" or gb == "00000000" or hb == gb


def sane(r):
    """a settled field line's problem, or None"""
    if r.get("seq") != SEQ_GAME or "pos" not in r:
        return None
    try:
        pos = [float(x) for x in r["pos"].split(",")]
        cam = [float(x) for x in r["cam"].split(",")]
        ppos = [float(x) for x in r.get("ppos", "0,0,0").split(",")]
    except ValueError:
        return "unreadable place"
    if not all(math.isfinite(x) for x in pos + cam + ppos):
        return "a place isn't a number (pos %s cam %s partner %s)" % (r["pos"], r["cam"], r.get("ppos"))
    if any(abs(x) > 20000 for x in pos) or pos[1] < -3000:
        return "Mario out of the world at %s" % r["pos"]
    if r.get("partner") and (any(abs(x) > 20000 for x in ppos) or ppos[1] < -3000):
        return "the partner out of the world at %s" % r["ppos"]
    if any(abs(x) > 40000 for x in cam):
        return "the camera out of the world at %s" % r["cam"]
    d = math.dist(pos, cam)
    if d > 6000:
        return "the camera %.0f away from Mario (cam %s, Mario %s)" % (d, r["cam"], r["pos"])
    return None


def check(host, guests, min_frames=MIN_FRAMES, grace=GRACE_MS):
    """host: parsed host lines; guests: {role: parsed lines}. Returns (failures, stats); a failure is a dict with
    kind, role, map, story, step, text, t, detail"""
    fails, stats = [], {"host_places": 0, "checked": 0, "lines": {"host": len(host)}}
    if not host:
        return [{"kind": "lines", "role": "host", "detail": "no [online-follow] lines from the host "
                 "($TTYD_ONLINE_FOLLOW unset, or never linked)"}], stats
    for r in host:
        if r["kind"] == "settled" and (why := sane(r)):
            fails.append(dict(kind="sane", role="host", t=r["t"], detail=why, **_where(r)))
    spans = intervals(host)
    stats["host_places"] = len(spans)
    for role, recs in guests.items():
        stats["lines"][role] = len(recs)
        if not recs:
            fails.append({"kind": "lines", "role": role, "detail": "no [online-follow] lines (never linked?)"})
            continue
        for r in recs:
            if r["kind"] == "settled" and (why := sane(r)):
                fails.append(dict(kind="sane", role=role, t=r["t"], detail=why + " (the guest's game)", **_where(r)))
        gspans = intervals(recs)
        start = recs[0]["t"] + JOIN_MS
        stop = min(recs[-1]["t"], host[-1]["t"])
        last_fail = None
        for h, h_end_t, h_end_f in spans:
            if h["t"] < start or h_end_t > stop - 500 or h_end_f - h["f"] < min_frames:
                continue
            if h["seq"] not in (SEQ_GAME, SEQ_BATTLE):
                continue
            lo, hi = h["t"], h_end_t + grace
            seen = [g for g, ge_t, _ in gspans if g["t"] <= hi and ge_t >= lo]
            stats["checked"] += 1
            kind, detail = None, None
            if h["seq"] == SEQ_BATTLE or h["battle"]:
                if not any(in_battle(g, h) for g in seen):
                    kind = "battle"
                    detail = "the host fought a battle (id %s) and the guest never came into it: the guest was %s" % (
                        h.get("bid"), _was(seen))
            else:
                same_map = [g for g in seen if g.get("map") == h["map"] and g["seq"] == SEQ_GAME]
                if not same_map:
                    kind = "room"
                    detail = "the host was in %s and the guest never followed: the guest was %s" % (h["map"], _was(seen))
                elif not any(g.get("door") == h.get("door") for g in same_map):
                    kind = "door"
                    detail = ("the host's game showed house door %s from inside and the guest's %s: the guest was "
                              "left %s" % (h.get("door"), "/".join(sorted({g.get("door") for g in same_map})),
                                           "outside the house" if h.get("door") != "00000000" else "inside a house"))
                elif h.get("scene") and not any(g.get("scene") for g in same_map):
                    kind = "scene"
                    detail = "the host played a scene and the guest's screen never showed it"
            if kind:
                key = (kind, h["map"], h.get("door"), h.get("bid") if kind == "battle" else None)
                if key == last_fail:
                    continue  # (the same place left behind, again: said once)
                last_fail = key
                fails.append(dict(kind=kind, role=role, t=h["t"], detail=detail, **_where(h)))
            else:
                last_fail = None
    return fails, stats


def _where(r):
    return {"map": r.get("map"), "story": r.get("story"), "step": r.get("step"), "text": r.get("text", "").strip()}


def _was(seen):
    if not seen:
        return "not heard from"
    parts = []
    for g in seen[:4]:
        s = g.get("map", "-")
        if g.get("battle") or g["seq"] == SEQ_BATTLE:
            s += " (in a battle %s)" % g.get("bid")
        elif g.get("door", "00000000") != "00000000":
            s += " (inside door %s)" % g["door"]
        parts.append(s)
    return ", then ".join(parts)


def format_fail(f):
    return "%s: %s at %s: %s" % (f["role"], f["kind"], place(f) if f.get("map") else "-", f["detail"])


def check_logs(logs, **kw):
    """{game: parsed lines}: the host's timeline is every game's lines while it hosted (the room handed on: the new
    host's from then), each guest's its own lines while it was a guest"""
    host = sorted((r for recs in logs.values() for r in recs if r.get("role") == "host"), key=lambda r: r["t"])
    guests = {}
    for game, recs in logs.items():
        mine = [r for r in recs if r.get("role") == "guest"]
        if mine or not any(r.get("role") in ("host", "watch") for r in recs):
            guests[game] = mine
    return check(host, guests, **kw)


def check_dir(run_dir, **kw):
    """a testpass online row's folder: host/log.txt and each guest's"""
    logs = {}
    for name in sorted(os.listdir(run_dir)):
        p = os.path.join(run_dir, name, "log.txt")
        if os.path.isfile(p):
            logs[name] = parse(open(p, encoding="utf-8", errors="replace").read())
    return check_logs(logs, **kw)


def main():
    args = sys.argv[1:]
    if len(args) == 1 and os.path.isdir(args[0]):
        fails, stats = check_dir(args[0])
    elif len(args) >= 2:
        fails, stats = check_logs({os.path.basename(p) + "#%d" % i: parse(open(p, encoding="utf-8", errors="replace").read())
                                   for i, p in enumerate(args)})
    else:
        print(__doc__)
        return 2
    print(json.dumps(stats))
    for f in fails:
        print(format_fail(f))
    print("PASS" if not fails else "FAIL (%d)" % len(fails))
    return 0 if not fails else 1


if __name__ == "__main__":
    sys.exit(main())
