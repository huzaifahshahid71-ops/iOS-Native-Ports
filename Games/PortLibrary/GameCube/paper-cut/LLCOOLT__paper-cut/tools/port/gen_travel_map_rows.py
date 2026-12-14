#!/usr/bin/env python3
"""Fast travel through the Journal's map itself (tests/port/testpass/travel_map_*.json): Start, the Journal, its map,
{A} on the place ($TTYD_TRAVEL_AREA's, in turn), the room, its way in. By the keyboard (dev key) and by the mouse
(the place by the pad, the room's tile and the way's row by the pointer: flows' troom:<map> and tway:<n>).

  travel_map_<stretch>_keys|mouse       out of a stretch's place and back (Glitzville in chapter 3, Keelhaul Key
                                        after chapter 5) or among Twilight's while Doopliss has Mario's name
  travel_map_usu_ch4_out_keys           Rogueport refused from Twilight then, the trail still travels
  travel_map_within_<stretch>_keys|mouse  within the place while kStory's stretch keeps Mario there (fast_travel_pc.c)
  travel_map_within_*_egg|flavio        within the place with a guest following: the guest comes along
  travel_map_tou_ch3_egg, muj_ch5_flavio   out of the place and back with a guest: it comes along (GitHub #123)
  travel_map_usu_ch4_punio              out of Twilight with a guest while Doopliss has Mario's name: refused for the
                                        story's stretch (the town's pipe pushes back), not for the guest

  gen_travel_map_rows.py           write the rows
  gen_travel_map_rows.py --check   exit 1 if the files differ from what this writes
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from event_waits import eventize  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(REPO, "tests", "port", "testpass")
REC = "{repo}/tests/port/testpass/travel/record_gate.txt"
WREC = "{repo}/tests/port/testpass/travel/record_within.txt"


def k(key):
    return [f"dev key {key} 4", "dev wait 40"]


# (the first Start after a $TTYD_MAP warp can be taken by the resume snapshot: mashed until the menu is up)
KEYS_TO_AREA = ["dev wait 10", "dev mash key start menu 300", "dev wait 30"] + k("right") * 4 + k("a") + k("a") + \
    ["dev wait 80"] + k("a") + ["dev wait 50"]
PAD_TO_AREA = ["press_until_menu start", "wait 45"] + ["press right", "wait 60"] * 4 + \
    ["press a", "wait 60", "press a", "wait 120", "press a", "wait 90"]
OPP = {"up": "down", "down": "up", "left": "right", "right": "left"}
NO_REFUSAL = ["^\\[travel\\] (refused|dropped|place .* refused)", "^\\[warpmap\\] room .* refused"]
TWILIGHT = "Not now: the story keeps Mario in this area\\."
BY = {"keys": "the keyboard", "mouse": "the mouse: the place by the pad, the room and its way by the pointer"}


def keys_trip(move=None):
    # the cursor's room (Mario's, or the first), moved by an arrow first; its ways in; the first: the trip
    return (k(move) if move else []) + k("a") + ["dev wait 20"] + k("a") + ["dev wait 400"]


def mouse_trip(room):
    # the pointer over the room's tile picks it, a click on it opens its ways in, a click on the first way goes
    return ["dev wait 20", f"dev hover troom:{room}", "dev wait 30", f"dev click troom:{room}", "dev wait 40",
            "dev hover tway:0", "dev wait 20", "dev click tway:0", "dev wait 400"]


def row(desc, env, inp, must, must_not):
    e = {"TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 6000}
    e.update(env)
    return {"desc": desc, "groups": ["travel", "travel_gate", "travel_map"], "versions": ["us"],
            "new": True, "settings": {"fast_travel": 1}, "env": e,
            "input": ["wait 240", "wait 300  # dwell: the room's notices settle before the first Start"] + inp +
                     ["end"],
            "log_must": must + ["^\\[input\\] end$"], "log_must_not": ["OSPanic"] + must_not, "timeout": 360}


def both(how, a_area, a_room, b_area, b_room, keys_a=None, keys_b=None):
    """to b and back to a: by keys (each place's cursor room, moved by keys_b / keys_a) or by the mouse"""
    if how == "keys":
        return KEYS_TO_AREA + keys_trip(keys_b) + KEYS_TO_AREA + keys_trip(keys_a)
    return PAD_TO_AREA + mouse_trip(b_room) + PAD_TO_AREA + mouse_trip(a_room)


def scenarios():
    R = {}
    # out of the place and back, where the game's own rides go both ways
    for tag, st, here, there, back, what in (
            ("tou_ch3", "144", "tou_01", "gor", "tou",
             "mid-chapter 3 (story 144, Majors - 4th Pl.): Glitzville to Rogueport and back, as the game's blimp runs "
             "both ways all chapter (gor_04.c hikosenkakari_talk, tou_01.c talk_hikuu: no story check)"),
            ("muj_ch5", "270", "muj_01", "gor", "muj",
             "after chapter 5, before Keelhaul Anytime (story 270, A Mail from Peach): Keelhaul Key (muj_01) to "
             "Rogueport and back, as Cortez sails both ways from STORY_STG5_58_FAIR_WINDS (gor_00.c korutesu_init, "
             "muj_00.c korutesu_talk)"),
            ("usu_ch4", "205", "jin_00", "usu", "jin",
             "while Doopliss has Mario's name (story 205, Superbombbomb Found): Creepy Steeple (jin_00) to Twilight Town "
             "and back, the trail skipped both ways, as the game lets Mario walk the town, the trail and the steeple then")):
        to = {"tou_ch3": ("gor_01", "tou_01"), "muj_ch5": ("gor_01", "muj_01"), "usu_ch4": ("usu_00", "jin_00")}[tag]
        for how in ("keys", "mouse"):
            R[f"travel_map_{tag}_{how}"] = row(
                f"Fast travel by the Journal's map ({BY[how]}) {what}",
                {"TTYD_MAP": here, "TTYD_STORY": st, "TTYD_AREA_RECORD": REC, "TTYD_TRAVEL_AREA": f"{there},{back}"},
                both(how, back, to[1], there, to[0]),
                [f"^\\[warpmap\\] area {there} \\(", f"^\\[travel\\] trip: {to[0][:5] if there == 'gor' else to[0]}",
                 f"^\\[warpmap\\] area {back} \\(", f"^\\[travel\\] trip: {to[1][:5] if back == 'muj' else to[1]}"],
                NO_REFUSAL)
    R["travel_map_usu_ch4_out_keys"] = row(
        "Fast travel by the Journal's map (the keyboard) while Doopliss has Mario's name (story 205): from Twilight "
        "Town, Rogueport is refused (usu_00.c bero_oshimodo: its pipe pushes Mario back from "
        "STORY_STG4_10_DOOPLISS_BATTLE to STORY_STG4_15_02_BACK_TO_NORMAL); the room greyed says why, {A} buzzes; the "
        "trail (gra_00) still travels",
        {"TTYD_MAP": "usu_00", "TTYD_STORY": "205", "TTYD_AREA_RECORD": REC, "TTYD_TRAVEL_AREA": "gor,gra"},
        KEYS_TO_AREA + k("a") + ["dev wait 20"] + k("b") + ["dev wait 40"] + k("a") + ["dev wait 50"] + keys_trip(),
        ["^\\[warpmap\\] area gor \\(",
         "^\\[warpmap\\] room gor_0. refused: Not now: the story keeps Mario in this area\\.$",
         "^\\[warpmap\\] area gra \\(", "^\\[travel\\] trip: gra_00 "],
        ["^\\[travel\\] trip: gor_", "^\\[travel\\] (dropped)"])
    # within the place while a kStory stretch keeps Mario there: to the next room and back
    for tag, st, a, b, d, what in (
            ("tou_ch3", "144", "tou_01", "tou_02", "up", "mid-chapter 3 (Majors - 4th Pl.), Glitzville"),
            ("muj_ch5", "240", "muj_01", "muj_02", "right", "chapter 5, marooned (Flavio's Favor 2), Keelhaul Key"),
            ("dou_ch5", "246", "dou_00", "dou_01", "right", "chapter 5 (Grotto Key), the Pirate's Grotto"),
            ("pik_ch6", "338", "pik_02", "pik_01", "down", "chapter 6, the train's chapter, Poshley Heights"),
            ("moo_ch7", "361", "moo_00", "moo_01", "right", "chapter 7 (Elite X-Nauts), the Moon"),
            ("aji_ch7", "365", "aji_00", "aji_01", "right", "chapter 7 (Password Entry), the X-Naut Fortress")):
        area = a[:3]
        for how in ("keys", "mouse"):
            R[f"travel_map_within_{tag}_{how}"] = row(
                f"Fast travel within the place by the Journal's map ({BY[how]}) {what} (story {st}): {a} to {b} and "
                "back, as the story's stretch keeps Mario in the place (kStory), never in a room",
                {"TTYD_MAP": a, "TTYD_STORY": st, "TTYD_AREA_RECORD": WREC, "TTYD_TRAVEL_AREA": f"{area},{area}"},
                both(how, area, a, area, b, OPP[d], d),
                [f"^\\[warpmap\\] area {area} \\(", f"^\\[travel\\] trip: {b} ", f"^\\[travel\\] trip: {a} "],
                NO_REFUSAL)
    # a guest within its place: it comes along, as through a door
    for how in ("keys", "mouse"):
        R[f"travel_map_within_tou_ch3_egg_{how}"] = row(
            f"Fast travel within Glitzville with the Mini-Yoshi egg following (story 136, party 8) by the Journal's map "
            f"({BY[how]}): tou_01 to tou_02 and back, the egg arriving with Mario each time, as through a door (the trip "
            "is the door's own map change); out of Glitzville too (travel_map_tou_ch3_egg)",
            {"TTYD_MAP": "tou_01", "TTYD_STORY": "136", "TTYD_AREA_RECORD": WREC, "TTYD_TRAVEL_AREA": "tou,tou"},
            ["party 8", "wait 60"] + both(how, "tou", "tou_01", "tou", "tou_02", "down", "up"),
            ["^\\[travel\\] trip: tou_02 ", "^\\[travel\\] tou_02: the guest came along \\(member ",
             "^\\[travel\\] trip: tou_01 ", "^\\[travel\\] tou_01: the guest came along \\(member "],
            NO_REFUSAL + ["the guest .* was left behind"])
    R["travel_map_within_muj_ch5_flavio_keys"] = row(
        "Fast travel within Keelhaul Key with Flavio following (story 240, party 9) by the Journal's map (the keyboard): "
        "muj_01 to muj_02 and back, Flavio arriving with Mario as through a door",
        {"TTYD_MAP": "muj_01", "TTYD_STORY": "240", "TTYD_AREA_RECORD": WREC, "TTYD_TRAVEL_AREA": "muj,muj"},
        ["party 9", "wait 60"] + both("keys", "muj", "muj_01", "muj", "muj_02", "left", "right"),
        ["^\\[travel\\] trip: muj_02 ", "^\\[travel\\] muj_02: the guest came along \\(member ",
         "^\\[travel\\] trip: muj_01 ", "^\\[travel\\] muj_01: the guest came along \\(member "],
        NO_REFUSAL + ["the guest .* was left behind"])
    # a guest out of its place and back: it comes along both ways (GitHub #123), as through a door
    for name, m, st, party, who, back, home in (("tou_ch3_egg", "tou_01", "137", 8, "the Mini-Yoshi egg", "tou", "tou_01"),
                                                ("muj_ch5_flavio", "muj_01", "270", 9, "Flavio", "muj", "muj_01")):
        R[f"travel_map_{name}"] = row(
            f"Fast travel by the Journal's map (the keyboard) out of the place and back with {who} following (story "
            f"{st}, party {party}): {home} to Rogueport and back, the guest arriving behind Mario each time, as "
            "through a door (the trip is the door's own map change, whose entrance puts Mario's follower back: "
            "evt_mario_set_prev_party); the story value the same on the way back (GitHub #123)",
            {"TTYD_MAP": m, "TTYD_STORY": st, "TTYD_AREA_RECORD": REC, "TTYD_TRAVEL_AREA": f"gor,{back}"},
            ["party %d" % party, "wait 60"] + both("keys", back, home, "gor", "gor_01") + ["where"],
            ["^\\[warpmap\\] area gor \\(", "^\\[travel\\] trip: gor_0",
             f"^\\[travel\\] gor_0.: the guest came along \\(member {party}, ",
             f"^\\[warpmap\\] area {back} \\(", f"^\\[travel\\] trip: {back}_0",
             f"^\\[travel\\] {back}_0.: the guest came along \\(member {party}, ",
             f"^\\[input\\] where: map '{back}_0.'.*story {st}\\b"],
            NO_REFUSAL + ["the guest .* was left behind"])
    # a guest out of Twilight while Doopliss has Mario's name: refused, for the story's stretch, not the guest
    R["travel_map_usu_ch4_punio"] = row(
        "Fast travel by the Journal's map (the keyboard) out of Twilight Town with Punio following (story 205, party "
        "10) while Doopliss has Mario's name: refused for the story's stretch (usu_00.c bero_oshimodo: the town's pipe "
        "pushes Mario back), as without a guest; a guest alone refuses nothing (GitHub #123). Rogueport's rooms are "
        "greyed and say why, {A} buzzes",
        {"TTYD_MAP": "usu_00", "TTYD_STORY": "205", "TTYD_AREA_RECORD": REC, "TTYD_TRAVEL_AREA": "gor"},
        ["party 10", "wait 60"] + KEYS_TO_AREA + keys_trip(),
        ["^\\[warpmap\\] area gor \\(", f"^\\[warpmap\\] says: {TWILIGHT}$",
         f"^\\[warpmap\\] room gor_0. refused: {TWILIGHT}$"],
        ["^\\[travel\\] (asked|trip)", "following Mario"])
    return R


def main():
    check = "--check" in sys.argv
    bad = 0
    for n, d in scenarios().items():
        text = json.dumps(eventize(d), indent=1, ensure_ascii=False) + "\n"
        path = os.path.join(OUT, n + ".json")
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            if check:
                print(f"gen_travel_map_rows: {n}.json differs")
                bad = 1
            else:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
    sys.exit(bad)


main()
