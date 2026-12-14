#!/usr/bin/env python3
"""Write the roguelike tour's scenarios (tests/port/testpass/lab_rogue_tour_*.json): a seeded 5-floor run from the
real entry (Start menu > Settings > Modes > Battles > Start a run) played by each input device, the tour map, every
window and the results screen answered by that device; and looks of every window in each menu language and at 4:3,
16:9 and 21:9 (the phones' are the touch rows). docs/ROGUELIKE.md, "The tour".

  gen_rogue_tour_scenarios.py          write them
  gen_rogue_tour_scenarios.py --check  fail if one is out of date
"""
import argparse
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import keep_start  # noqa: E402

ROOT =os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

SEED = 4242
# a 5-floor run: the opening map, then each floor's window and the next map (four floors), then the boss: 9 windows
WINDOWS = 9

ENV = {
    "TTYD_MAP": "gor_01",
    "TTYD_STORY": "405",
    "TTYD_ACHIEVEMENT_FILE": "1",
    "TTYD_AUTO_BATTLE": "1",
    "TTYD_AUTO_BATTLE_TURNS": "200",
    "TTYD_GOD": "1",
    "TTYD_GOD_POWER": "10",
    "TTYD_LABS": "rogue",
    "TTYD_MODERUN": "1",
    "TTYD_PAUSE_ROW": "Modes/Runs/Start a run",
    "TTYD_EXIT_FRAMES": 60000,
    "TTYD_AUTO_TEXT": "1",
}
SETTINGS = {
    "background_input": 1,
    "achievements": 1,
    "skip_scenes": 1,
    "skip_any_scene": 1,
    "battle_speed": 2,
    "rogue_seed": SEED,
    "rogue_floors": 0,
    "rogue_difficulty": 1,
}
LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}
SIZES = {"43": (1, 960, 720), "169": (2, 1280, 720), "219": (4, 1680, 720)}

# the devices: how each one presses
DEV = {
    "pad": {"pre": ["dev pad 1 attach", "dev wait 30"], "p": "pad 1 {}"},
    "keys": {"pre": [], "p": "key {}"},
    "touch": {"pre": [], "p": "touch {}"},
}
NAMES = {"pad": {"b": "cancel"}, "keys": {}, "touch": {"left": "stick-left", "right": "stick-right", "down": "stick-down",
                                           "up": "stick-up"}}


def press(dev, key):
    return "dev " + DEV[dev]["p"].format(NAMES[dev].get(key, key)) + " 4"


def to_settings_tab(dev):
    out = [press(dev, "start"), "dev until menu 120", "dev wait 40"]
    for _ in range(10):
        out += ["dev ifnot tab=settings then " + DEV[dev]["p"].format(NAMES[dev].get("right", "right")) + " 4",
                "dev wait 16"]
    out += ["dev expect tab=settings", press(dev, "a"), "dev wait 90", "dev expect page=settings"]
    return out


# Seed 4242's tour (5 floors): floor 1 a fight; floor 2 a shop (top) or a fight (bottom); floor 3 a fight, the
# treasure chest or an event; floor 4 the Toad inn; floor 5 the boss. Each window's presses, in order (a press per
# step, 20 frames apart): the windows open right after one another, so no press may fall to the next one.
PRESSES = {
    1: ["a"],                # the map, Curtain up
    2: ["right", "a"],       # floor 1's pick: the right one (the keyboard skips it: below)
    3: ["a"],                # the map: straight on is the shop
    4: ["a", "b"],           # the shop: buy the first ware, then Leave
    5: ["down", "a"],        # the map: straight on (Mario's lane) is a fight, down the chest
    6: ["left", "a"],        # the chest's pick
    7: ["a"],                # the map: the inn
    8: ["a", "a"],           # the inn: stay the night, then its "Go on"
    9: ["a"],                # the map: the boss
}
SKIP_ON = {"keys": 2}  # the keyboard skips floor 1's pick (its B: +coins) to show the skip


def window_by(dev, i):
    """the i-th window (a map, a pick, a shop, an event, an inn) answered by its presses"""
    keys = ["b"] if SKIP_ON.get(dev) == i else PRESSES[i]
    out = ["dev until pick 30000", "dev wait 40", f"shot w{i:02d}"]
    for k in keys:
        out += [press(dev, k), "dev wait 20"]
    return out + ["dev wait 10"]


def window_by_mouse(i):
    """the mouse: a click on the last choice (the map's last way, the pick's last, the shop's Leave, an event's
    Move on, the inn's Train: its training's pick is the next window)"""
    return ["dev until pick 30000", "dev wait 40", f"shot w{i:02d}", "dev click pick:last", "dev wait 24"]


def results_end(dev):
    """the results screen: its first button (Run again's place is the kit's: Leave by B instead), then home"""
    if dev == "mouse":
        close = ["dev back", "dev wait 30", "dev ifnot pick closed then back", "dev wait 30"]
    else:
        close = [press(dev, "b"), "dev wait 30", "dev ifnot pick closed then " + press(dev, "b")[4:], "dev wait 30"]
    return ["dev until map=gor_01 40000", "dev until pick 3000", "dev wait 120", "shot results"] + close + [
        "dev until control 1800", "dev wait 60", "shot clip_end", "end"]


LOG_MUST_PLAY = [
    r"\[rogue\] shop: bought ",
    r"\[rogue\] shop left \(B, ",
    r"\[rogue\] floor 3: a treasure chest",
    r"\[rogue\] event 8 taken",
]
LOG_MUST = [
    r"\[rogue\] run from gor_01: seed 4242, 5 floors, difficulty 1",
    r"\[rogue\] tour map up on floor 1",
    r"\[rogue\] tour map up on floor 5",
    r"\[rogue\] tour: floor 2, lane \d, stop \d",
    r"\[rogue\] floor 4: a Toad inn",
    r"\[rogue\] floor 5 of 5: boss",
    r"\[rogue\] run over: won on floor 5 of 5",
    r"\[rogue\] results posted: rogue\.normal\.5\.e0, floor 5 of 5",
    r"\[results\] shown: rogue\.normal\.5\.e0",
    r"\[rogue\] the file's pouch back",
]
LOG_MUST_NOT = [r"\[rogue\] run over: (lost|left)", r"\[flows\] (FAIL|STUCK)", r"\(.*, test\)$",
                r"\[rogue\] test start"]


def play(dev, extra_settings=None, build=None, touch_device=None):
    name = f"lab_rogue_tour_{dev}" + (f"_{touch_device[0]}" if touch_device else "")
    env = dict(ENV)
    if touch_device:
        env["TTYD_TOUCH_DEVICE"] = touch_device[1]
    settings = dict(SETTINGS)
    settings.update(extra_settings or {})
    inp = ["dev wait 240", "goto -170 0 160", "wait 10", "shot clip_start"]
    if dev == "mouse":
        inp += ["dev until control 1800", "dev wait 60", "dev click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30", "dev until menu 120", "dev wait 40",
                "dev click tab:settings", "dev wait 90", "dev ifnot page=settings then click tab:settings",
                "dev wait 90", "dev expect page=settings", "shot 01_page", "dev click row:Start_a_run", "dev wait 30",
                "dev click row:Start_a_run", "dev wait 30"]
    else:
        inp += DEV[dev]["pre"] + to_settings_tab(dev) + ["shot 01_page", press(dev, "a"), "dev wait 14",
                                                         press(dev, "a"), "dev wait 14"]
    # (the mouse's way: the inn's Train adds its pick, a window more)
    windows = WINDOWS + 1 if dev == "mouse" else WINDOWS
    for i in range(1, windows + 1):
        inp += window_by_mouse(i) if dev == "mouse" else window_by(dev, i)
        if i == 7:
            inp += ["shot clip_mid"]  # (the review clip: the start to the inn's map, under the GIF's size)
    inp += results_end(dev)
    shots = ["01_page"] + [f"w{i:02d}" for i in range(1, windows + 1)] + ["results"]
    how = {"pad": "a controller (a virtual pad: the d-pad down for the map's other way, A, B for a shop's Leave)",
           "keys": "the keyboard alone (its default keys: Enter Start, the arrows, Space A, its B key)",
           "mouse": "the mouse (4:3, 960x720): a click on each window's last choice (the map's last way, a pick, "
                    "a shop's Leave, an event's Move on, the inn's Train) and on the first while one is still up, "
                    "a right click to close the results",
           "touch": "the touch controls (the touch build)"}[dev]
    d = {
        "desc": (f"Lab rogue, the tour by {how}" + (f", on a phone {touch_device[0]}" if touch_device else "")
                 + ": Start menu > Settings > Modes > Battles > Start a run, the seeded 5-floor run (seed 4242, "
                 "Normal): the tour map before floor 1 and after every floor, each floor's window (the pick of "
                 "three, a shop or event, the treasure chest, the Toad inn before the boss), the boss, the results "
                 "screen, back in Rogueport with the file as it was. Battles by the auto-battler with god mode."),
        "groups": ["labs_a", "labs_a_input", "rogue_tour"],
        "versions": ["us"],
        "new": True,
        "env": env,
        "settings": settings,
        "input": inp,
        "expect_shots": shots,
        "log_must": LOG_MUST + (LOG_MUST_PLAY if dev != "mouse" else []) + (
            [r"\[rogue\] skipped the pick on floor 1"] if SKIP_ON.get(dev) else []) + [
            r"\[moderun\] check after Roguelike: stats same, partners same, badges same"],
        "log_must_not": LOG_MUST_NOT,
        "timeout": 1800,
    }
    if build:
        d["build"] = build
    if dev == "pad":
        # (from floor 1's pick to the end: floor 1's fight alone is ~5800 frames, and the start to the inn's map
        # made a 10.4 MB GIF in r60; this range has two fights too, so 480 wide as the other long clips)
        d["clip"] = {"from": "@w02", "to": "@clip_end", "step": 6, "frames": 40000, "window": "640x480", "width": 480,
                     "feature": "Roguelike (Lab rogue) v2: the tour map, its stops and the results screen",
                     "shows": "floor 1's pick -> the tour map's next stop -> a shop, a treasure chest, the Toad inn "
                              "-> the boss -> the results screen -> back in Rogueport"}
    return name, d


def look(lang, size):
    aspect, w, h = SIZES[size]
    name = f"lab_rogue_tour_look_{lang}_{size}"
    env = dict(ENV)
    env.pop("TTYD_PAUSE_ROW")
    env["TTYD_ROGUE_TEST"] = f"{SEED},5,1"
    env["TTYD_ROGUE_PICK"] = "100"
    env["TTYD_RESULTS_PICK"] = "leave"
    env["TTYD_RESULTS_HOLD"] = "400"
    env["TTYD_ROGUE_ROUTE"] = "tough,treasure,odd,shop,inn,fight"
    settings = dict(SETTINGS)
    settings.update({"menu_language": LANGS[lang], "aspect_ratio": aspect, "window_w": w, "window_h": h})
    inp = ["dev wait 200"]
    for i in range(1, WINDOWS + 1):
        inp += ["dev until pick 30000", "dev wait 45", f"shot w{i:02d}", "dev until pick closed 900"]
    inp += ["dev until map=gor_01 40000", "dev until pick 3000", "dev wait 120", "shot results", "end"]
    d = {
        "desc": (f"Lab rogue, the tour's looks in {lang} at {size[:-1] if size != '43' else '4'}:"
                 f"{size[-1] if size != '43' else '3'} ({w}x{h}): every window of the seeded 5-floor run "
                 "(TTYD_ROGUE_TEST; each takes its own pick after 100 frames, the map's stops by liking: a tough "
                 "fight, the chest, an event, a shop) and the results screen, a shot of each."),
        "groups": ["labs_a", "labs_a_look", "rogue_tour"],
        # (Japanese on the JP disc: a US build puts the menu language back to English, r60's ja row was all English)
        "versions": ["jp"] if lang == "ja" else ["us"],
        "new": True,
        "env": env,
        "settings": settings,
        "input": inp,
        "expect_shots": [f"w{i:02d}" for i in range(1, WINDOWS + 1)] + ["results"],
        "log_must": [r"\[rogue\] tour map up on floor 1", r"\[rogue\] run over: won on floor 5 of 5",
                     r"\[results\] shown: rogue\.normal\.5\.e0"],
        "log_must_not": [r"\[flows\] (FAIL|STUCK)"],
        "timeout": 1500,
    }
    return name, d


def all_scenarios():
    out = [play("pad"), play("keys"), play("mouse", {"aspect_ratio": 1, "window_w": 960, "window_h": 720}),
           play("touch", build="touch", touch_device=("portrait", "1170x2532@460,0,141,0,102")),
           play("touch", build="touch", touch_device=("landscape", "2532x1170@460,141,0,141,63"))]
    for lang in LANGS:
        out.append(look(lang, "169"))
    out.append(look("en", "43"))
    out.append(look("en", "219"))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    stale = 0
    for name, d in all_scenarios():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(keep_start(path, d), indent=1, ensure_ascii=False) + "\n"  # (a migrated row's start)
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            if a.check:
                print(f"out of date: {path}")
                stale += 1
            else:
                open(path, "w", encoding="utf-8", newline="\n").write(text)
                print(f"wrote {path}")
    return 1 if stale else 0


if __name__ == "__main__":
    sys.exit(main())
