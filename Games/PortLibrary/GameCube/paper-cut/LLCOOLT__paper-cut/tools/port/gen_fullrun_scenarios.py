#!/usr/bin/env python3
"""Writes the full run's segments as test pass scenarios: tests/port/testpass/fullrun_<segment>.json (group
"fullrun", the TTYD set, headless) and pm64run_<segment>.json (group "pm64run", full_run.py --pm64's set: Paper
Mario 64's content on with the tester's ROM, Aurora off screen) and storyhands_<segment>.json (group "storyhands",
full_run.py --hands's set: the battles fought for real, no god mode or auto-battle, headless). Each plays its segment's script from its
checkpoint (tools/port/full_run_card.py makes the card at test time) with the hooks full_run.py gives it, and
checks what full_run.py does: the script's end, the save at its '#end' (story and map) and its '#must' lines.
Run it again after adding or changing a segment; the test round then runs them side by side (testpass.py run
fullrun pm64run -j 8).

usage: gen_fullrun_scenarios.py [--check]   (--check: exit 1 if a written scenario is out of date)
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import full_run  # noqa: E402

REPO = full_run.ROOT
OUT = os.path.join(REPO, "tests", "port", "testpass")
CARD = "USA/Card A/01-G8ME-mariost_save_file.gci"  # (US: full_run.card_path's)
# the last TTYD segment whose PM64 run (full_run.py --pm64) was recorded: the chapter work after it recorded only
# the TTYD chain, so the PM64 set's later TTYD segments wait in group "pm64run_pending", out of the round, until
# someone records them (raise this then); the PM64 side trips (pm64/NNp_*) have their own runs and stay in
PM64_RECORDED_THROUGH = "25_flurrie_request"


def scenario(idx, name, script, pm64, hands=False):
    d = full_run.directives(script)
    env = full_run.segment_env(script)
    env = {k: (int(v) if re.fullmatch(r"-?\d+", v) else v) for k, v in env.items() if v != ""}
    env.update(TTYD_WATCHDOG=60)
    rel = os.path.relpath(script, REPO).replace(os.sep, "/")
    s = {"desc": f"The full run{' with Paper Mario 64 on' if pm64 else ' with its battles fought for real (TTYD_HANDS: no god mode, no auto-battle)' if hands else ''}, segment {name} ({rel}), from its "
                 "checkpoint" + (f" (a gap in the chain: {d['gap']})" if d["gap"] else "")
                 + ": its script played to its end and its save at "
                 + " ".join(f"{k} {v}" for k, v in d["end"].items()) + "; written by tools/port/gen_fullrun_scenarios.py"}
    s["groups"] = ["pm64run" if pm64 else "storyhands" if hands else "fullrun"]
    if pm64 and os.path.dirname(os.path.abspath(script)) != os.path.abspath(full_run.PM64_DIR) and \
            name > PM64_RECORDED_THROUGH:
        s["groups"] = ["pm64run_pending"]
        s["desc"] += ("; PENDING: its PM64 run was never recorded (the chain's PM64 set is recorded through "
                      f"{PM64_RECORDED_THROUGH}), so it is out of the round")
    s["versions"] = ["us"]
    if not pm64:
        s["backend"] = "headless"
    if idx > 0:
        args = [name] + (["--pm64"] if pm64 else ["--hands"] if hands else [])
        s["user_gen"] = [{"script": "tools/port/full_run_card.py", "args": args, "dest": CARD},
                         {"script": "tools/port/full_run_card.py", "args": args, "dest": "start.gci"}]
        env["TTYD_LOAD_SAVE"] = "{out}/user/start.gci"
    if pm64:
        env.update(TTYD_PM64_ROM="{pm64rom}", TTYD_PM64_LOG=1)
        s["settings"] = {"pm64_partners": 1, "pm64_join": 1, "pm64_met_all": 0, "pm64_bosses": 1,
                         "pm64_story_bosses": 1}
    if d["setting"]:  # the segment's '#setting' lines (fast_travel=1)
        s.setdefault("settings", {}).update({k: int(v) if re.fullmatch(r"-?\d+", v) else v
                                             for k, v in d["setting"].items()})
    s["env"] = env
    s["input"] = rel
    end = d["end"]
    save = r"^\[input\] save: slot \d+, map '" + re.escape(end.get("map", "")) + "'" if end.get("map") else \
        r"^\[input\] save: slot \d+"
    if end.get("story"):
        save += r".*, story " + end["story"] + r"\b"
    s["log_must"] = [save, r"^\[input\] end"] + d["must"]
    if d["must_not"]:
        s["log_must_not"] = d["must_not"]
    if hands:
        # (the hands on, and every command entered through the menus: none handed back to the computer)
        s["log_must"].insert(0, r"^\[story\] test hooks: hands")
        s["log_must_not"] = s.get("log_must_not", []) + [r"^\[hands\] .*the computer enters it"]
    # (a walk that ran out of frames: full_run.py's walks_short; the story watch's STUCK on a story value held a
    # while, as a PM64 boss segment's whole run: neither is a failure there, its end checks decide)
    s["allow_failures"] = ["input", "stuck"]
    s["timeout"] = 1800 if pm64 else 2400 if hands else 900
    return s


# The story's boss fights in the chain's segments: storyboss_<segment>.json (group "storyboss") plays the segment
# with the hands set on Aurora off screen, every fight in pictures (TTYD_BATTLE_SHOTS: battle_NN_start, _tKK every
# 900 frames, _end), each story step too (TTYD_STORY_SHOTS), and a review clip of the boss fight from its first
# frame to its end ("@boss_start" .. "@boss_end", the marks the hook gives a battle that can't be run from).
BOSSES = {
    "05_blooper": "Blooper",
    "19_hooktail": "Hooktail",
    "26_sirens": "the Shadow Sirens",
    "39_magnus": "Magnus von Grapple",
    "48d_rawk_hawk": "Rawk Hawk",
    "49a_macho_grubba": "Macho Grubba",
    "55_doopliss": "Doopliss",
    "59d_doopliss_again": "Doopliss (his second fight)",
    "69b_cortez": "Cortez",
    "69d_crump": "Lord Crump (his chapter 5 fight)",
    "77b_smorg": "the Smorg",
    "85_magnus": "Magnus von Grapple 2.0",
    "85c_dark_bones": "Dark Bones",
    "86_gloomtail": "Gloomtail",
    "90_grodus": "Sir Grodus, then Bowser and Kammy",
    "91_shadow_queen": "the Shadow Queen",
}


# Each fight is three clips, each its own run of the segment, so every GIF stays readable at 480 px (a whole fight
# in one came out 340 px at 10 fps): the entry ("@boss_start" .. "@boss_turn01": the boss's intro up to Mario's
# first command menu), the first turns ("@boss_turn01" .. "@boss_turn03": the menus entered press by press, the
# action commands, the boss's attacks and the guards; a short fight's turn marks come at its end) and the finish
# ("@boss_won" .. "@boss_end": the last hit, the win, the star points). The turns between are in the fight's
# pictures (battle_NN_tKK every 900 frames).
BOSS_PARTS = (
    ("_entry", "@boss_start", "@boss_turn01", 3600, "the entry",
     "{boss}'s fight from its first frame: the entry, the boss's intro, up to Mario's first command menu"),
    ("", "@boss_turn01", "@boss_turn03", 7200, "the first turns",
     "{boss}'s first two rounds: Mario's and the partner's menus entered press by press, the action commands, "
     "the boss's attacks and the guards"),
    ("_win", "@boss_won", "@boss_end", 600, "the finish",
     "{boss}'s fight won: the last hit, the win's poses and the star points"),
)


def boss_scenario(idx, name, script, part=BOSS_PARTS[1]):
    suffix, start, end, frames, what, shows = part
    s = scenario(idx, name, script, False, True)
    boss = BOSSES[name]
    s["desc"] = (f"The story's boss fight, {boss}, fought for real (TTYD_HANDS: no god mode, no auto-battle, the "
                 f"action commands pressed on their cue), segment {name} on Aurora off screen from its checkpoint: "
                 f"every fight in pictures, each story step in pictures, and a review clip of {what} of the boss "
                 "fight; written by tools/port/gen_fullrun_scenarios.py")
    s["groups"] = ["storyboss"]
    s.pop("backend", None)
    s["env"].update(TTYD_BATTLE_SHOTS=900, TTYD_STORY_SHOTS=1)
    s["clip"] = {"from": start, "to": end, "frames": frames, "step": 4, "width": 480, "max_mb": 12,
                 "feature": f"The story: {boss} ({what})", "shows": shows.format(boss=boss)}
    s["log_must"].insert(1, r"^\[story\] battle \d+ \(no running away: a boss\)")
    s["log_must"].insert(2, r"^\[burst\] \S*" + end[1:] + r": until frame")
    s["timeout"] = 3600
    if name in HANDS_TACTICS:
        # (known test tooling: the hands lose the fight (exit 7, "[story] FAIL: a Game Over ...
        # the battles fought for real"), so the segment's save and end never come; not a game bug. XFAIL while it is
        # so, XPASS once the hands win it: then drop it from HANDS_TACTICS)
        s["expected_fail"] = {"by": "the hands' tactics",
                              "why": HANDS_TACTICS[name],
                              "match": [r"^exit 7$", r"^log lacks /", r"^clip: "]}
    return s


# segments whose boss (or a fight before it) the hands lose today: a Game Over (fin060r 11-27)
HANDS_TACTICS = {
    "39_magnus": "a Game Over in Magnus von Grapple's fight",
    "69b_cortez": "a Game Over in Cortez's fight",
    "77b_smorg": "a Game Over in the Smorg's fight",
    "85_magnus": "a Game Over in Magnus von Grapple 2.0's fight",
    "85c_dark_bones": "a Game Over on las_02, before Dark Bones",
    "90_grodus": "a Game Over in Sir Grodus's fight",
}


def main():
    check = "--check" in sys.argv
    stale = 0
    want = set()
    full_run.PM64, full_run.HANDS = False, True
    for idx, name, script in full_run.segments():
        if name not in BOSSES:
            continue
        for part in BOSS_PARTS:
            fn = os.path.join(OUT, f"storyboss_{name}{part[0]}.json")
            want.add(os.path.basename(fn))
            text = json.dumps(boss_scenario(idx, name, script, part), indent=1, ensure_ascii=False) + "\n"
            old = open(fn, encoding="utf-8").read() if os.path.exists(fn) else None
            if old != text:
                stale += 1
                if not check:
                    with open(fn, "w", encoding="utf-8", newline="\n") as f:
                        f.write(text)
    for pm64, hands in ((False, False), (True, False), (False, True)):
        full_run.PM64 = pm64
        full_run.HANDS = hands
        for idx, name, script in full_run.segments():
            if pm64 and os.path.dirname(script) != full_run.PM64_DIR and not full_run.directives(script)["must"]:
                pass  # (the PM64 set's TTYD segments run too: PM64 content must not break the story)
            fn = os.path.join(OUT, f"{'pm64run' if pm64 else 'storyhands' if hands else 'fullrun'}_{name}.json")
            want.add(os.path.basename(fn))
            text = json.dumps(scenario(idx, name, script, pm64, hands), indent=1, ensure_ascii=False) + "\n"
            old = open(fn, encoding="utf-8").read() if os.path.exists(fn) else None
            if old != text:
                stale += 1
                if not check:
                    with open(fn, "w", encoding="utf-8", newline="\n") as f:
                        f.write(text)
    for fn in os.listdir(OUT):
        if re.match(r"(fullrun|pm64run|storyhands|storyboss)_\d\d.*\.json$", fn) and fn not in want:
            stale += 1
            if not check:
                os.remove(os.path.join(OUT, fn))
    print(f"gen_fullrun_scenarios: {stale} {'out of date' if check else 'written'}")
    sys.exit(1 if check and stale else 0)


if __name__ == "__main__":
    main()
