#!/usr/bin/env python3
"""Fast travel's map with the rooms' pictures (port/include/port/room_thumbs.h, the warp map's travel mode:
port/include/port/warp_map.h), seen and played (tests/port/testpass/ftmap_*.json).

Every row first walks Mario through three rooms of Rogueport at story 405 with fast travel on (the plaza gor_01,
east to gor_02, back and west to gor_03), a picture of each taken on a quiet frame ("[thumbs] <room> taken"),
then opens the Journal's map and {A} on Rogueport: the area's rooms with the column beside them (the Journal's
map small, the bobbing flag and Mario's mark, the picked room's picture).

  ftmap_pad              the pad: each room picked in turn (gor_03, gor_01, gor_02), a still of each; then
                         Petalburg (TTYD_TRAVEL_AREA=gor,nok: the second open's): its hub the story has passed, never
                         walked, the name card with "Not visited yet" and the Journal's dots walking there
  ftmap_keys             the same by the keyboard (dev key), the trip made: Mario arrives in gor_02
  ftmap_mouse            the mouse: the pointer over each room's tile (dev hover troom:<map>) previews it, a
                         click on the picked one opens its ways in
  ftmap_touch_port|land  a phone held upright and on its side (the touch build): a finger on a room previews it,
                         a second finger on it opens its ways in
  ftmap_aspect_43|169|219  the area's page at 4:3, 16:9 and 21:9
  ftmap_refused          the Palace of Shadow at story 400 (las_26 and las_29 shut behind Mario): the room's
                         reason in the help box as it is picked, "Can't go there now." on its name card
  ftmap_look_<lang>      the page in de, fr, es, it (EU), ja (JP) and pt-br: every text measured against its box

  Rows written by hand with this prefix (ftmap_grotto_links, ftmap_here_layout, ftmap_stay_*) say "handmade": true
  and are left alone: never rewritten, never dropped.

  gen_ftmap_scenarios.py           write the scenarios (and drop ones no longer made)
  gen_ftmap_scenarios.py --check   exit 1 if the files differ from what this writes
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from event_waits import eventize  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(REPO, "tests", "port", "testpass")
PREFIX = "ftmap_"

# menu_language (port/settings/tr.cpp) and the disc's text with it
LANGS = {"de": (2, "eu", "de"), "fr": (3, "eu", "fr"), "es": (4, "eu", "es"), "it": (5, "eu", "it"),
         "ja": (6, "jp", None), "ptbr": (7, "us", None)}

ROOMS = ["gor_01", "gor_02", "gor_03"]
# the three rooms walked: a picture of each once the field is quiet (45 frames; the HUD opens only after 10 s still).
# (the last wait is a dwell: event_waits made it "until still" + 20 before the Start press, so the menu opened
# before gor_03's 45 quiet frames and no picture was taken; every row but ftmap_keys, fin060)
VISIT = ["wait 240", "walk_to e_bero 1800", "wait 240", "walk_to w_bero 1800", "wait 30", "walk_to w_bero 1800",
         "until still 960", "wait 120  # dwell: gor_03's picture, taken after 45 quiet frames"]
# the Start menu's Journal tab, its map, {A} on Rogueport (the cursor's place: Mario's): the area's page
TO_AREA = ["press start", "wait 45"] + ["press right", "wait 60"] * 4 + ["press a", "wait 60", "press a", "wait 120",
                                                                       "shot journal_map", "press a", "wait 90"]
TAKEN = [f"^\\[thumbs\\] {r} taken \\(128x96" for r in ROOMS]
OPENED = ["^\\[warpmap\\] area gor \\("]


def base(desc, inp, shots, must, versions=("us",), settings=None, env=None, must_not=(), extra=None, timeout=300):
    # (TTYD_GSWF 1188, GSWF_GOR01_LENS_DELIVERED: at story 405 with no lens delivered Zess T. blocks gor_01's west
    # gate and switches w_bero off (nancy_init), so the walk to gor_03 stalled; as the other gor_01 rows do)
    e = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_GSWF": "1188", "TTYD_AUTO_TEXT": "1",
         "TTYD_EXIT_FRAMES": 6000, "TTYD_TEXT_FIT": "{out}/fit.txt"}
    e.update(env or {})
    if e["TTYD_STORY"] != "405":
        e.pop("TTYD_GSWF")
    st = {"fast_travel": 1}
    st.update(settings or {})
    s = {"desc": desc, "groups": ["ftmap", "travel", "review"], "versions": list(versions), "env": e,
         "settings": st, "input": inp + ["end"], "expect_shots": shots,
         "log_must": must + ["^\\[input\\] end$"],
         "log_must_not": ["OSPanic", "font: no glyph for", "\\[thumbs\\] .*cannot write",
                          "\\[thumbs\\] the picture can't be read", "\\[flows\\] FAIL"] + list(must_not),
         "file_must_not": {"fit.txt": ["^over\t"]}, "timeout": timeout, "new": True}
    if extra:
        s.update(extra)
    return s


def picks(prefix="p"):
    # the cursor starts on Mario's room (gor_03, the west); right to the plaza, right again to gor_02
    return ["wait 30", f"shot {prefix}1_gor_03", "press right", "wait 40", f"shot {prefix}2_gor_01", "press right",
            "wait 40", f"shot {prefix}3_gor_02"]


def previews():
    return [f"^\\[travel\\] preview {r}: picture$" for r in ROOMS]


def pad():
    inp = VISIT + TO_AREA + ["shot clip_start"] + picks() + [
        "press b", "wait 60", "press a", "wait 90", "wait 30", "shot p4_nok_card", "shot clip_end",
        "press b", "wait 40", "press b", "wait 40", "press b", "wait 40"]
    return base(
        "Fast travel's map with the rooms' pictures, by the pad: three rooms of Rogueport walked (a picture of "
        "each taken on a quiet frame), the Journal's map, Rogueport's rooms with the column beside them (the "
        "Journal's map small, a flag bobbing on Rogueport, Mario's mark); each room picked in turn shows its "
        "picture. Then Petalburg (TTYD_TRAVEL_AREA, the second open): its hub the story has passed, never walked, "
        "the name card with \"Not visited yet\" and the Journal's dots walking from Rogueport to it",
        inp, ["journal_map", "p1_gor_03", "p2_gor_01", "p3_gor_02", "p4_nok_card"],
        TAKEN + OPENED + previews() + ["^\\[travel\\] preview nok_00: not visited yet$"],
        extra={"clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "width": 480, "dither": "none",
                        "feature": "Fast travel map", "shows": "rooms' pictures, the small map's flag"}},
        env={"TTYD_TRAVEL_AREA": "gor,nok"})


def keys():
    k = lambda key: [f"dev key {key} 4", "dev wait 40"]
    inp = VISIT + ["dev wait 10"] + k("start") + ["dev wait 20"] + k("right") * 4 + k("a") + k("a") + \
        ["dev wait 80", "shot k0_map"] + k("a") + ["dev wait 50", "shot k1_gor_03"] + k("right") + \
        ["shot k2_gor_01"] + k("right") + ["shot k3_gor_02"] + k("a") + ["shot k4_ways"] + k("a") + \
        ["dev wait 300", "shot k5_arrived"]
    return base(
        "Fast travel's map by the keyboard alone (dev key: the keyboard's port as bound): the three rooms walked, "
        "the Journal's map, Rogueport's rooms, each picked by the arrow keys (its picture beside), gor_02's ways "
        "in and the trip: Mario arrives in gor_02",
        inp, ["k0_map", "k1_gor_03", "k2_gor_01", "k3_gor_02", "k4_ways", "k5_arrived"],
        TAKEN + OPENED + previews() + ["^\\[travel\\] trip: gor_02 "])


def mouse():
    inp = VISIT + TO_AREA + ["dev wait 20"]
    for i, r in enumerate(["gor_02", "gor_01", "gor_03"]):
        inp += [f"dev hover troom:{r}", "dev wait 30", f"shot m{i + 1}_hover_{r}"]
    inp += ["dev click troom:gor_03", "dev wait 40", "shot m4_ways_gor_03", "press b", "wait 30", "press b",
            "wait 30", "press b", "wait 30", "press b", "wait 30"]
    return base(
        "Fast travel's map by the mouse: the three rooms walked, Rogueport's rooms; the pointer over each room's "
        "tile (no button) picks it and shows its picture beside; a click on the picked one opens its ways in",
        inp, ["journal_map", "m1_hover_gor_02", "m2_hover_gor_01", "m3_hover_gor_03", "m4_ways_gor_03"],
        TAKEN + OPENED + previews() + ["\\[flows\\] hover troom:gor_02: at ", "\\[flows\\] click troom:gor_03: at ",
                                       "^\\[warpmap\\] room gor_03 \\("])


def touch(name, w, h, device):
    inp = VISIT + TO_AREA + ["dev wait 20"]
    for i, r in enumerate(["gor_02", "gor_01"]):
        inp += [f"dev finger troom:{r}", "dev wait 30", f"shot t{i + 1}_{r}"]
    inp += ["dev finger troom:gor_01", "dev wait 40", "shot t3_ways_gor_01", "dev touch b 4", "dev wait 30",
            "dev touch b 4", "dev wait 30", "dev touch b 4", "dev wait 30", "dev touch b 4", "dev wait 30"]
    return base(
        f"Fast travel's map on a phone held {name} (the touch build, {w} x {h}): the three rooms walked, "
        "Rogueport's rooms; a finger on a room picks it and shows its picture, a second finger on it opens its ways "
        "in; every box checked for overlap (TTYD_UI_OVERLAP)",
        inp, ["journal_map", "t1_gor_02", "t2_gor_01", "t3_ways_gor_01"],
        TAKEN + OPENED + previews()[:2] + ["\\[flows\\] finger troom:gor_02: at ", "^\\[warpmap\\] room gor_01 \\("],
        settings={"widescreen": 1, "window_w": w, "window_h": h},
        env={"TTYD_TOUCH_DEVICE": device, "TTYD_UI_OVERLAP": 1},
        must_not=["^\\[ui-overlap\\] .* over "], extra={"build": "touch"})


def aspect(tag, settings, what):
    return base(
        f"Fast travel's map at {what}: the three rooms walked, Rogueport's rooms with the column beside them, each "
        "picked in turn (the page, its small map and the pictures where they belong at this shape)",
        VISIT + TO_AREA + picks(), ["journal_map", "p1_gor_03", "p2_gor_01", "p3_gor_02"],
        TAKEN + OPENED + previews(), settings=settings)


def refused():
    # (the Palace's shut rooms, kept refused by 060-pt2warp: with the rule off a trip to las_26 or las_29 stuck with no
    # controls; Keelhaul Key at story 270 no longer refuses. record_ch8.txt: the Palace's rooms been in)
    inp = ["wait 120"] + TO_AREA[:-2] + ["press a", "wait 90", "shot r1_las_area", "press up", "wait 60",
                                         "shot r2_las26_reason", "press a", "wait 60", "shot r3_buzzed"]
    s = base(
        "Fast travel's map where a room is shut: the Palace of Shadow after the Queen's chamber (story 400, from "
        "las_28; with the rule off a trip to las_26 or las_29 stuck with no controls): those two rooms shaded, the "
        "picked one's reason (\"The doors have shut behind Mario.\") in the help box as it is picked, and \"Can't go "
        "there now.\" on its name card; {A} buzzes",
        inp, ["journal_map", "r1_las_area", "r2_las26_reason", "r3_buzzed"],
        ["^\\[warpmap\\] area las \\(", "^\\[warpmap\\] room las_26 refused: The doors have shut behind Mario\\.$"],
        env={"TTYD_MAP": "las_28", "TTYD_STORY": "400", "TTYD_TRAVEL_AREA": "las",
             "TTYD_AREA_RECORD": "{repo}/tests/port/testpass/travel/record_ch8.txt"})
    return s


def look(lang):
    menu, version, code = LANGS[lang]
    env = {"TTYD_TR_MISS": "{out}/tr_miss.txt", "TTYD_TRAVEL_AREA": "gor,nok"}
    if code:
        env["TTYD_LANGUAGE"] = code
    s = base(
        f"Fast travel's map in {lang}: the three rooms walked, Rogueport's rooms with the column, each picked (its "
        "picture), then Petalburg's name card (\"Not visited yet\"); every text measured against its box (fit.txt: "
        "nothing over)",
        VISIT + TO_AREA + picks() + ["press b", "wait 60", "press a", "wait 120", "shot p4_nok_card"],
        ["journal_map", "p1_gor_03", "p2_gor_01", "p3_gor_02", "p4_nok_card"],
        TAKEN + OPENED + previews() + ["^\\[travel\\] preview nok_00: not visited yet$"], versions=[version],
        settings={"menu_language": menu}, env=env)
    return s


def scenarios():
    out = {"pad": pad(), "keys": keys(), "mouse": mouse(),
           "touch_port": touch("upright", 1170, 2532, "1170x2532@460,0,141,0,102"),
           "touch_land": touch("on its side", 2532, 1170, "2532x1170@460,0,141,0,102"),
           "aspect_43": aspect("43", {"widescreen": 0, "window_w": 960, "window_h": 720}, "4:3"),
           "aspect_169": aspect("169", {"widescreen": 1, "window_w": 1280, "window_h": 720}, "16:9"),
           "aspect_219": aspect("219", {"widescreen": 1, "aspect_ratio": 4, "window_w": 1680, "window_h": 720},
                                "21:9"),
           "refused": refused()}
    for lang in LANGS:
        out[f"look_{lang}"] = look(lang)
    return out


def main():
    check = "--check" in sys.argv
    want = {PREFIX + k + ".json": json.dumps(eventize(v), indent=1, ensure_ascii=False) + "\n"
            for k, v in scenarios().items()}  # (event waits: event_waits.py)
    bad = 0
    for name in sorted(os.listdir(OUT)):
        if name.startswith(PREFIX) and name.endswith(".json") and name not in want:
            with open(os.path.join(OUT, name), encoding="utf-8") as f:
                handmade = json.load(f).get("handmade")
            if handmade:
                continue  # (a row written by hand: not this script's to drop)
            if check:
                print(f"gen_ftmap_scenarios: {name} is no longer made")
                bad = 1
            else:
                os.remove(os.path.join(OUT, name))
    for name, text in want.items():
        path = os.path.join(OUT, name)
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            if check:
                print(f"gen_ftmap_scenarios: {name} differs")
                bad = 1
            else:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
    sys.exit(bad)


main()
