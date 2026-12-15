#!/usr/bin/env python3
"""The online story playthrough's rows (testpass group "online_story"): the host plays each full-run segment of the
story chain (tests/port/full_run, the single-player chain's own scripts and checkpoints) with a guest who joins at
the segment's start and follows, both games on the real relay's code run here ("link": "local": wrangler dev,
port/relay) through the shipped client path (the relay's WebSocket, the rooms' sealing), headless and TTYD_FAST.
Every room change, house door, scene and battle of the host's is checked on the guest (tools/port/online_follow.py,
the games' [online-follow] lines): "check": {"follow": true}. A failure stops only its own segment.

Rows written (tests/port/testpass/):
  online_story_<segment>        every segment: 2 players, headless (the main tier)
  online_story4p_<segment>      a few: 4 players (players 3 and 4 follow too)
  online_story_swap_<segment>   a few: the guest hosts (the room handed to player 2 at the segment's end, who plays
                                the next segment as the host while the first host follows)
  online_story_aurora_<segment> a thin Aurora (offscreen) tier: a battle with Luigi on screen, the camera's stills
  online_story_live_smoke       the live relay (wss://, TLS, Cloudflare): one join, one room change, one battle;
                                skipped unless testpass runs with --real-relay (its cost: under 1% of the day)

    python tools/port/gen_online_story.py            write them (and drop rows of segments no longer there)
    python tools/port/testpass.py --group online_story --games 4
"""
import copy
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import netmatrix  # noqa: E402
import full_run  # noqa: E402
import testpass  # noqa: E402

REPO = testpass.REPO
OUT = testpass.SCENARIOS
GROUP = "online_story"
FOUR = ["03_sewers", "19_hooktail", "41_minors", "73_excess_express"]
SWAP = [("02_frankly", "03_sewers"), ("10_koops", "11_castle"), ("50_twilight_town", "51_tube_mode")]
AURORA = ["03_sewers", "13_dry_bones"]
LIVE = "03_sewers"


def combo(seg, players="2", leave="stay", cid=None):
    return {"id": cid or seg, "players": players, "host_as": "mario", "guest_as": "mario", "pm64": "off",
            "version": "us", "settings": "same", "join": "start", "action": "seg:" + seg, "leave": leave,
            "link": "relay", "net": "clean", "mode": "coop"}


def segments():
    return [name for _, name, _ in full_run.segments() if name != "00_new_file"]


def chapter(seg):
    """the story's chapter a segment is in, by the full run's story values (its #start line)"""
    path = os.path.join(full_run.SEG_DIR, seg + ".txt")
    m = re.search(r"#start .*story=(-?\d+)", open(path, encoding="utf-8").read())
    story = int(m.group(1)) if m else 0
    # (the story value's chapter starts: Rogueport, 1 Petal Meadows (Hooktail), 2 Boggly Woods, 3 the Glitz Pit, 4
    # Twilight Town, 5 Keelhaul Key, 6 the Excess Express, 7 Fahr Outpost/the Moon, 8 the Palace)
    for ch, at in ((8, 373), (7, 331), (6, 283), (5, 222), (4, 178), (3, 125), (2, 72), (1, 20)):
        if story >= at:
            return ch
    return 0


def story_row(seg, name, players="2", leave="stay", backend="headless"):
    s = netmatrix.build(combo(seg, players, leave, cid=name))
    s["name"] = name
    s["groups"] = [GROUP]
    s["backend"] = backend
    s["desc"] = (f"Online story playthrough, chapter {chapter(seg)}: the host plays the full run's {seg} with "
                 f"{int(players) - 1} guest{'s' if players != '2' else ''} who joined at its start and follow; every "
                 "room, house door, scene and battle of the host's is checked on each guest's game "
                 "(tools/port/online_follow.py), on the real relay's code here (wrangler dev) through the shipped "
                 "client path")
    s["online"]["link"] = "local"
    s["online"]["check"]["follow"] = True
    # (the real relay closes a connection over 100 messages a second for 3 s (port/relay FLOOD_MESSAGES): about 20 a
    # second at 60 frames a second, so 240 frames a second at most)
    s["online"]["pace"] = 240
    s["env"]["TTYD_ONLINE_FOLLOW"] = 1
    s.pop("new", None)
    for p in s["online"]["players"]:
        p.pop("start_delay", None)
        if backend != "headless":
            p["backend"] = backend
    return s


def swap_row(seg, nxt, name):
    """the guest hosts: the host plays seg and hands the room to player 2 at its end, who plays nxt as the host while
    the first host follows it"""
    s = story_row(seg, name, leave="handoff")
    host, guest = s["online"]["players"][0], s["online"]["players"][1]
    lines = [ln.split("#")[0].strip() for ln in open(os.path.join(full_run.SEG_DIR, nxt + ".txt"), encoding="utf-8")]
    lines = [ln for ln in lines if ln and ln != "end"]
    while lines and lines[0].split()[0] in ("wait_seq", "press_until_control"):
        lines.pop(0)
    d = full_run.directives(os.path.join(full_run.SEG_DIR, nxt + ".txt"))
    guest["env"].update(d["env"])
    guest["env"].update({f"TTYD_SET_{k}": v for k, v in d["setting"].items()})
    # (player 2, the room's host now: its own Mario has its keys once the room's save is loaded; the next segment's
    # lines from there; the first host follows to its last map)
    g = [x for x in guest["input"] if x != "end"]
    guest["input"] = g + ["wait 600", "press_until_control a 6000"] + lines + ["wait 600", "end"]
    nfr = os.path.join(OUT, f"fullrun_{nxt}.json")
    final = None
    if os.path.exists(nfr):
        m = re.search(r"map '(\w+)'", json.dumps(json.load(open(nfr, encoding="utf-8")).get("log_must", [])))
        final = m.group(1) if m else None
    h = [x for x in host["input"] if x != "end"]
    host["input"] = h + ([f"wait_peer map={final} 60000"] if final else ["wait 6000"]) + ["wait 600", "end"]
    s["timeout"] = 2400
    s["desc"] = (f"Online story playthrough, the guest hosts: the host plays {seg}, hands the room to player 2, who "
                 f"plays {nxt} as the host while the first host follows; the follow check on both halves")
    s["online"]["check"]["progress"] = False
    s["online"]["check"]["same_where"] = False
    return s


def live_row():
    s = story_row(LIVE, "online_story_live_smoke", backend="offscreen")
    s["online"]["link"] = "live"
    s["online"]["pace"] = 60  # (real pace: the live relay's day is shared with players)
    s["desc"] = ("Online story playthrough, the live relay smoke (wss://, TLS, Cloudflare, the shipped Aurora "
                 f"client): one join, the full run's {LIVE} (a room change down the pipe, the goons fought together); "
                 "runs only with --real-relay")
    s["timeout"] = 900
    return s


def main():
    rows = {}
    for seg in segments():
        rows[f"online_story_{seg}"] = story_row(seg, f"online_story_{seg}")
    for seg in FOUR:
        rows[f"online_story4p_{seg}"] = story_row(seg, f"online_story4p_{seg}", players="4")
    for seg, nxt in SWAP:
        rows[f"online_story_swap_{seg}"] = swap_row(seg, nxt, f"online_story_swap_{seg}")
    for seg in AURORA:
        r = story_row(seg, f"online_story_aurora_{seg}", backend="offscreen")
        r["online"]["players"][1]["env"]["TTYD_SET_playable_luigi"] = 1  # (Luigi on the guest's screen in battle)
        rows[f"online_story_aurora_{seg}"] = r
    rows["online_story_live_smoke"] = live_row()
    old = [f for f in os.listdir(OUT) if f.startswith("online_story") and f.endswith(".json")]
    for f in old:
        if f[:-5] not in rows:
            os.unlink(os.path.join(OUT, f))
    for name, s in rows.items():
        s.pop("name", None)
        with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(s, f, indent=1, ensure_ascii=False)
            f.write("\n")
    print(f"{len(rows)} rows in group {GROUP}")


if __name__ == "__main__":
    main()
