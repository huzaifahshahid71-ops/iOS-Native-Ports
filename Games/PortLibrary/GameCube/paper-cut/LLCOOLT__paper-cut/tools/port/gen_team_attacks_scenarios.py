#!/usr/bin/env python3
"""Write tests/port/testpass/ta2_*.json: Team attacks v2 (port/src/common/bros_attacks_pc.c, duo_pc.c).

Every Bros. Attack played with each way of pressing (controller alone, two controllers, the keyboard, the touch
controls, the mouse), and each duo move's job (the Lab team_attacks) with a controller, each with shots and a
clip. The presses are timed to the attack's own cues ($TTYD_P1_PRESS / $TTYD_P2_PRESS KEYS@ac, @acstart..zone,
mash), the keyboard's, touch's and mouse's through those devices' own paths (input_pc.c: KEYS with kbd, touch
or mouse).

  gen_team_attacks_scenarios.py          write them
  gen_team_attacks_scenarios.py --check  fail if one is out of date (names it)

A row's hand-set "release" tag and its catalog start are kept (scenario_write.keep_start).
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import keep_start  # noqa: E402

ROOT =os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

# key, name, each beat's kind (the presses it needs), what it shows
BROS = [
    ("leapfrog", "Leapfrog Stomp", ["timed"], "a real leapfrog: the one behind springs off his crouched brother's back onto the enemy, bounces back crouched and is the next springboard, faster each beat; hit-stop and squash on each stomp, the camera following, a punch-in on the fifth, the shared victory hop"),
    ("catapult", "Catapult Hammer", ["hold", "timed"], "the launcher's charged swing smacks his crouched brother spinning high over the enemy (hit-stop), the camera follows him up, the hang and the dive onto it (hit-stop), the punch-in on a run all good, the bounce with a Stylish flip beside his brother, the shared victory hop; one fling, about 4-5 s"),
    ("pinwheel", "Pinwheel Line", ["timed"], "Mario's spin then Luigi's on each enemy down the line, each taking off as the other lands, hit-stop on each, Defense pierced, a spiked foe hopped over, the shared victory hop"),
    ("ember", "Ember Fan", ["mash"], "both brothers raise the Fire Flower and pump-hop with every press, the meter between them; Fire Drive's trail of fire pillars races along the floor, each ground enemy hit (a 3-frame hit-stop) as it reaches him (twin pillars, burns and a hard shake on a full meter); the whole move about 4 s; the shared victory hop"),
    ("fault", "Fault Line", ["timed"], "both step in; hammer slams in turn, four, faster, each jolting the other up a hop; then both crouch, leap high and land slamming as one: the stage shakes, a line of dust runs along the floor to the enemies, the quake hits them all (shells flip); the shared victory hop"),
    ("piggyback", "Piggyback Smash", ["timed", "hold"], "one hops onto the other's shoulders (the catch), the carrier runs in under the enemy while the rider charges, the smash from above (hit-stop); then the carrier springs twice, the second higher, the rider hammering at each top (hit-stop, punch-in), and the rider flips off with a Stylish beside him; the shared victory hop"),
    ("encore", "Spotlight Encore", ["timed"], "Stylish poses in turn under the stage light, Stylish! and Star Power, a curtain call"),
]

DEVICES = {
    "pad": ("a controller", None),
    "kbd": ("the keyboard", "kbd"),
    "touch": ("the touch controls", "touch"),
    "mouse": ("the mouse", "mouse"),
}


def presses(kinds, device, keys):
    """the press list for one player: keys ('a', 'b' or both) on each beat kind, through device"""
    out = []
    for k in keys:
        dev = "+" + device if device else ""
        late = "~-2" if device else ""  # (a device's event reaches the game a frame or two after it is sent)
        if "timed" in kinds:
            out.append(f"{k}{dev}@ac{late}")
        if "hold" in kinds:
            out.append(f"{k}{dev}@acstart..zone")
        if "mash" in kinds:
            out.append(f"{k}{dev}+mash@acstart+100")
    return ",".join(out)


def base(key):
    return {
        "TTYD_MAP": "hei_01,w_bero",
        "TTYD_STORY": "25",
        "TTYD_PARTY": "1",
        "TTYD_EXIT_FRAMES": 6000,
        "TTYD_AUTO_BATTLE": 1,
        "TTYD_AUTO_BATTLE_ASSIST": 0,
        "TTYD_GOD": 1,
        "TTYD_AUTO_TEXT": 1,
        "TTYD_BADGES": "0x118,0x118",
        "TTYD_AUTO_BROS": key,
        "TTYD_FOE_HP": 20,  # (Petal Meadows' 2-HP foes ended a Leapfrog at its first stomp: the whole move plays)
    }


# one use of the attack per clip: from the battle's start to the attack's end, both brothers home (wait_bros; the
# next command menu took in ~200 frames of the enemies' turn, r62_ta2b), not the whole battle; 4 frames after
# (20 read as a 0.5 s idle tail with the brothers home, r62_ta2g2)
ONE_USE = ["wait 160", "battle", "wait_seq 4 1500", "shot clip_start", "wait_command any 1500", "wait 150",
           "wait_bros 1 3000", "wait 4", "shot clip_end", "end"]


def bros(key, name, kinds, shows, how):
    two = how == "2p"
    desc_how = "two players (controllers 1 and 2, each their own brother's beats on A)" if two else \
        f"one player by {DEVICES[how][0]} (A on Mario's beats, B on Luigi's)"
    env = base(key)
    dev = None if two else DEVICES[how][1]
    if two:
        env["TTYD_P1_PRESS"] = presses(kinds, None, ["a"])
        env["TTYD_P2_PRESS"] = presses(kinds, None, ["a"])
        env["TTYD_PAD_TYPE"] = "1:gc,2:gc"  # (the harness has no controller: its prompts would be keycaps)
    else:
        env["TTYD_P1_PRESS"] = presses(kinds, dev, ["a", "b"])
        if dev is None:
            env["TTYD_PAD_TYPE"] = "1:gc"
    if key == "encore":
        env["TTYD_SET_lab_curtain_call"] = "1"  # (Spotlight Encore's curtain call: curtain_call ships off, TTYD_LABS=all no longer turns it on)
    settings = {"brothers_mode": 1, "brothers_luigi_partner": 0 if two else 1, "bros_attacks": 2,
                "ac_attack_assist": 0}
    if two:
        settings["second_player"] = 1
    must = [rf"^\[bros\] {key} \((Mario|Luigi)'s turn, {'two players' if two else 'one player'}\)",
            r"^\[bros\] beat 1: (Mario|Luigi) \w+ [12]",
            r"^\[bros\] hit: power [1-9]",
            rf"^\[bros\] {key} ends: [1-9] of [1-9] beats good"]
    if two and "mash" in kinds:
        must.append(r"^\[bros\] beat 1: Mario mash [12]")  # (one shared meter: both players' presses in it)
    elif two:
        must += [r"^\[bros\] beat \d+: Mario \w+ [12]", r"^\[bros\] beat \d+: Luigi \w+ [12]"]
    if key == "pinwheel" and how == "pad":
        must.append(r"^\[bros\] pinwheel: hops over kind 3 \(its counter\)")  # (the Spiky Goomba in the line)
    if dev == "kbd":
        must.append(r"^\[input\] keyboard [AB] down: the bound key")
    elif dev == "touch":
        must.append(r"^\[input\] touch [AB] down: the touch control")
    elif dev == "mouse":
        must += [r"^\[input\] mouse [AB] down: a click", r"^\[menu\] team attack: (left|right) click as [AB]"]
    if key == "encore":
        must.append(r"^\[bros\] stylish: (Mario|Luigi)")
    s = {
        "desc": f"Team attacks v2, Bros. Attacks: {name} ({shows}), {desc_how}; the auto battle picks it "
                "($TTYD_AUTO_BROS) in a Petal Meadows battle and the presses come on each beat's own cue; the "
                "first beat is judged good or just right and the hits land",
        "groups": ["brothers", "bros_attacks", "team_attacks", "review"],
        "versions": ["us"],
        "backend": "offscreen",
        "env": env,
        "settings": settings,
        "input": ONE_USE,
        "clip": {"from": "@clip_start", "to": "@clip_end", "frames": 4800, "step": 3,
                 "feature": f"Bros. Attacks: {name} ({DEVICES['pad'][0] if two else DEVICES[how][0]}"
                            f"{', two players' if two else ''})",
                 "shows": f"the Bros. list -> {name}: {shows}; squash and stretch, the cue over each brother, "
                          "Nice..Excellent"},
        "log_must": must,
        "log_must_not": ["OSPanic", r"\bassert"],
        "timeout": 600,
        "new": True,
    }
    if dev == "touch":
        s["build"] = "touch"
    return s


def bros_miss(key, name, kinds, shows):
    """the attack with no press at all: every beat missed, its failure shown (the stagger, the shortened attack)"""
    env = base(key)
    env["TTYD_PAD_TYPE"] = "1:gc"
    return {
        "desc": f"Team attacks v2, Bros. Attacks: {name} with every beat missed (no press): each beat's failure "
                "shows (the brother stumbles, the combo stops, the hit lands without its bonus) and the attack still "
                "ends",
        "groups": ["brothers", "bros_attacks", "team_attacks", "review"],
        "versions": ["us"],
        "backend": "offscreen",
        "env": env,
        "settings": {"brothers_mode": 1, "brothers_luigi_partner": 1, "bros_attacks": 2, "ac_attack_assist": 0},
        "input": ONE_USE,
        "clip": {"from": "@clip_start", "to": "@clip_end", "frames": 4800, "step": 3,
                 "feature": f"Bros. Attacks: {name}, every beat missed",
                 "shows": f"{name} failing: the miss on each beat, the stumble, the attack cut short"},
        "log_must": [rf"^\[bros\] {key} \((Mario|Luigi)'s turn, one player\)",
                     r"^\[bros\] beat 1: (Mario|Luigi) \w+ 0",
                     rf"^\[bros\] {key} ends: 0 of [1-9] beats good"],
        "log_must_not": ["OSPanic", r"\bassert", r"^\[bros\] beat \d+: \w+ \w+ [12]"],
        "timeout": 600,
        "new": True,
    }


def bros_countered(key, name):
    """the attack aimed at the Spiky Goomba ($TTYD_AUTO_BROS_COUNTERED): the spikes hurt the brother, the attack
    ends there and both walk home"""
    env = base(key)
    env["TTYD_PAD_TYPE"] = "1:gc"
    env["TTYD_AUTO_BROS_COUNTERED"] = 1
    env["TTYD_P1_PRESS"] = "a@ac,b@ac"
    return {
        "desc": f"Team attacks v2, Bros. Attacks: {name} on the Spiky Goomba: the spikes hurt the brother who "
                "lands on it, the attack ends there (logged), both brothers walk home and the battle goes on",
        "groups": ["brothers", "bros_attacks", "team_attacks", "review"],
        "versions": ["us"],
        "backend": "offscreen",
        "env": env,
        "settings": {"brothers_mode": 1, "brothers_luigi_partner": 1, "bros_attacks": 2, "ac_attack_assist": 0},
        "input": ONE_USE,
        "clip": {"from": "@clip_start", "to": "@clip_end", "frames": 4800, "step": 3,
                 "feature": f"Bros. Attacks: {name} on spikes",
                 "shows": "the brother hurt by the spikes, the attack over, both home"},
        "log_must": [rf"^\[bros\] {key} \(Mario's turn, one player\)",
                     r"^\[versus\] the computer's target: kind 3",
                     r"^\[bros\] beat \d+ countered: (Mario|Luigi)",
                     rf"^\[bros\] {key} ends: \d+ of \d+ beats good \(countered\)"],
        "log_must_not": ["OSPanic", r"\bassert"],
        "timeout": 600,
        "new": True,
    }


def catapult_weak():
    """Catapult's weak swing: two players, Luigi's player (the launcher: Mario picks the move and flies) presses
    his timed beats but never charges, so the swing only lobs Mario; Mario's drop and Stylish still play"""
    s = bros("catapult", "Catapult Hammer", ["hold", "timed"], "", "2p")
    s["env"]["TTYD_P2_PRESS"] = presses(["timed"], None, ["a"])
    s["desc"] = ("Team attacks v2, Bros. Attacks: Catapult Hammer's weak swing, two players: Luigi's player "
                 "(the launcher) never charges his hammer, so the late, limp swing only lobs Mario (the launcher "
                 "overswings and staggers); Mario's drop and Stylish still play and the attack ends")
    s["clip"]["feature"] = "Bros. Attacks: Catapult Hammer, the weak swing"
    s["clip"]["shows"] = ("Luigi's weak swing (late, no smack, a low lob, the overswing stagger), Mario's dive, "
                          "the bounce and the Stylish flip, no victory hop; about 4 s")
    s["log_must"] = [r"^\[bros\] catapult \(Mario's turn, two players\)",
                     r"^\[bros\] beat 1: Luigi hold 0",
                     r"^\[bros\] catapult ends: [1-9] of [1-9] beats good"]
    return s


# the duo moves' jobs (the Lab team_attacks): partner id ($TTYD_PARTY), move key, its job's log, Ultra
DUO = [
    (1, "twin_bonk", 0), (1, "bonk_barrage", 2), (2, "shell_stomp", 0), (2, "shell_quake", 2),
    (4, "flutter_drop", 0), (4, "yoshi_rush", 2), (5, "cloud_crush", 0), (5, "gale_crush", 2),
    (6, "shade_smash", 0), (6, "inferno_smash", 2), (3, "blast_bounce", 0), (3, "mega_blast", 2),
    (7, "slap_smash", 0), (7, "dizzy_smash", 2),
]
MASH = {"cloud_crush", "blast_bounce", "bonk_barrage", "yoshi_rush", "inferno_smash"}


def duo(party, key, rank):
    mash = key in MASH
    # (the partner's half is B's own cue, @acb: on "a@ac,b@ac" both keys fired at whichever half came first and
    # Mario's A was early, his half a miss on 6 of 14 rows, r62_ta2b4)
    # (a mash: each half's key on its own command's start, @acstart / @acbstart, as the timed ones)
    press = "a+mash@acstart+90,b+mash@acbstart+90" if mash else "a@ac,b@acb"
    must = [rf"^\[duo\] role {key}: 0x[0-9a-f]+", rf"^\[duo\] {key} \(", r"^\[duo\] half 1 hits: power [1-9]"]
    if key in ("slap_smash", "dizzy_smash"):
        must.append(rf"^\[duo\] role {key}: stylish")
    return {
        "desc": f"Team attacks v2, duo moves with a job each (the Lab team_attacks): {key}, one player (A for "
                "Mario, B for the partner on each one's cue); its job is logged as it starts and its partner half "
                "lands with power",
        "groups": ["duo", "team_attacks", "review"],
        "versions": ["us"],
        "backend": "offscreen",
        # (two FP Plus, the FP refilled: the Ultra moves cost 6 and Mario's 5 never let the computer pick them;
        # 20-HP foes: Mario's half knocked a 2-HP foe out and the partner's half had no target, r62_ta2b3)
        "env": {"TTYD_MAP": "hei_01", "TTYD_STORY": 70, "TTYD_PARTY": str(party), "TTYD_PARTY_RANK": str(rank),
                "TTYD_AUTO_BATTLE": 1, "TTYD_AUTO_BATTLE_ASSIST": 0, "TTYD_GOD": 1, "TTYD_AUTO_TEXT": 1,
                "TTYD_BADGES": "0x118,0x118", "TTYD_FOE_HP": 20,
                "TTYD_EXIT_FRAMES": 6000, "TTYD_AUTO_DUO": key, "TTYD_P1_PRESS": press},
        "settings": {"duo_moves": 2, "ac_attack_assist": 0},
        # (one use: from the command menu to the duo move's end, 30 frames after (wait_duo); to the battle's end the
        # clips ran ~80 s, r62_ta2b3; to the next command menu 16-20 s, 80% the enemies' turns, r62_ta2b4)
        "input": ["wait 60", "battle 0", "wait_seq 4 1200", "wait_command any 1500", "shot clip_start",
                  "wait_duo 1 3000", "wait 30", "shot clip_end", "end"],
        "clip": {"from": "@clip_start", "to": "@clip_end", "frames": 4800, "step": 3,
                 "feature": f"Duo moves with a job each: {key}", "shows": "the duo move with its job, both commands"},
        "log_must": must,
        "log_must_not": ["OSPanic", r"\bassert"],
        "timeout": 600,
        "new": True,
    }


# Human pace (ta2h_*): every press made as a person makes it, never on the frame: each timed press no sooner than
# REACT frames after its cue showed (^R, input_pc.c) and LATE frames off the ideal moment, a mash at a person's pace
# (mash6: 5 a second each button). With "Faster action commands" off (the default), every beat must be good.
REACT = 12
HUMAN = {"pad": (3, None), "2p": (-3, None), "kbd": (2, "kbd")}  # how: frames off the ideal press, device


def human_presses(kinds, how, keys):
    late, dev = HUMAN[how]
    d = "+" + dev if dev else ""
    out = []
    for k in keys:
        if "timed" in kinds:
            out.append(f"{k}{d}@ac~{late}^{REACT}")
        if "hold" in kinds:
            out.append(f"{k}{d}@acstart..zone")
        if "mash" in kinds:
            out.append(f"{k}{d}+mash6@acstart+110")
    return ",".join(out)


def bros_human(key, name, kinds, shows, how):
    s = bros(key, name, kinds, shows, how)
    two = how == "2p"
    if two:
        s["env"]["TTYD_P1_PRESS"] = human_presses(kinds, how, ["a"])
        s["env"]["TTYD_P2_PRESS"] = human_presses(kinds, how, ["a"])
    else:
        s["env"]["TTYD_P1_PRESS"] = human_presses(kinds, how, ["a", "b"])
    late = HUMAN[how][0]
    s["desc"] = (f"Team attacks at a person's pace: Bros. Attacks: {name}, "
                 f"{'two players' if two else 'one player by ' + DEVICES[how][0]}; each timed press at least "
                 f"{REACT} frames after its cue and {abs(late)} {'late' if late > 0 else 'early'}, a mash at 5 a "
                 "second each button; Faster action commands off (the default), so every beat is good")
    s["groups"] = ["brothers", "bros_attacks", "team_attacks", "human_pace"]
    s["settings"]["ac_fast_timing"] = 0
    s["log_must"] = s["log_must"][:1] + [rf"^\[bros\] {key} ends: ([1-9]) of \1 beats good"]
    if "timed" in kinds:
        s["log_must"].append(r"^\[input\] frame \d+: controller \d pressed (1[2-9]|[2-9]\d) frames after its cue")
    s["log_must_not"] = s["log_must_not"] + [r"^\[bros\] beat \d+: \w+ \w+ 0$"]
    s["clip"]["feature"] = f"Bros. Attacks at a person's pace: {name}"
    s.pop("new", None)
    return s


def duo_human(party, key, rank):
    s = duo(party, key, rank)
    # (the choreographed duo moves, duo_team_*_pc.c, are timed, Stylish and charge beats whatever their old command
    # was: a mash move's beats are timed now, and its old a+mash presses missed every one)
    s["env"]["TTYD_P1_PRESS"] = f"a@ac~3^{REACT},b@acb~3^{REACT},a@acstart..zone,b@acstart..zone"
    s["desc"] = (f"Team attacks at a person's pace: duo move {key}, one player; each timed press at least {REACT} "
                 "frames after its cue and 3 late, a charge let go as it fills; Faster action commands off: "
                 "every beat good")
    s["groups"] = ["duo", "team_attacks", "human_pace"]
    s["settings"]["ac_fast_timing"] = 0
    s["log_must"] = s["log_must"][:2] + [rf"^\[bros\] {key} ends: ([1-9]) of \1 beats good"]
    s["log_must_not"] = s["log_must_not"] + [r"^\[bros\] beat \d+: \w+ \w+ 0$"]
    s["clip"]["feature"] = f"Duo move at a person's pace: {key}"
    s.pop("new", None)
    return s


def all_scenarios():
    out = {}
    for key, name, kinds, shows in BROS:
        for how in HUMAN:
            out[f"ta2h_bros_{key}_{how}"] = bros_human(key, name, kinds, shows, how)
    for party, key, rank in DUO:
        out[f"ta2h_duo_{key}"] = duo_human(party, key, rank)
    # the switch itself: a slow reaction (20 frames after each cue) keeps Leapfrog going at the fair pace and loses
    # a beat at the quicker one ("Faster action commands" on)
    for fast in (0, 1):
        s = bros_human("leapfrog", "Leapfrog Stomp", ["timed"], "", "pad")
        s["env"]["TTYD_P1_PRESS"] = "a@ac~0^20,b@ac~0^20"
        s["settings"]["ac_fast_timing"] = fast
        s["desc"] = ("Team attacks' pace switch: Leapfrog Stomp, one player, each press 20 frames after its cue (a slow "
                     "reaction); Faster action commands " + ("on: the quicker beats leave it late, a beat missed"
                                                             if fast else "off: every beat still good"))
        if fast:
            s["log_must"] = s["log_must"][:1] + [r"^\[bros\] beat \d+: \w+ timed 0$"]
            s["log_must_not"] = ["OSPanic", r"\bassert"]
        out[f"ta2h_bros_leapfrog_react20_{'fast' if fast else 'fair'}"] = s
    for key, name, kinds, shows in BROS:
        for how in ("pad", "2p", "kbd", "touch", "mouse"):
            out[f"ta2_bros_{key}_{how}"] = bros(key, name, kinds, shows, how)
        out[f"ta2_bros_{key}_miss"] = bros_miss(key, name, kinds, shows)
    out["ta2_bros_leapfrog_spiky"] = bros_countered("leapfrog", "Leapfrog Stomp")
    out["ta2_bros_catapult_weak"] = catapult_weak()
    for party, key, rank in DUO:
        out[f"ta2_duo_{key}"] = duo(party, key, rank)
    return out


def main():
    check = "--check" in sys.argv
    bad = 0
    for name, s in all_scenarios().items():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(keep_start(path, s), indent=1, ensure_ascii=False) + "\n"  # (a migrated row's start)
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            if check:
                print("out of date:", name)
                bad = 1
            else:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
    return bad


if __name__ == "__main__":
    sys.exit(main())
