#!/usr/bin/env python3
"""tests/port/testpass/lab_playbill_*.json: the Box Office (Lab "playbill", port/include/port/playbill.h) in the
Start menu's Settings tab, Modes > Every day. Earning comes from $TTYD_PLAYBILL_EARN (the modes' calls, as a
mode would make them), week 3000's bill (cards, tower, races: all three played, a full house); a fresh profile
starts with 100 tickets. Each scenario: buy a title (A, A), wear it (right), buy the purse and claim it into the
file (A, A twice), a mode's page of the Playbill; by keys, a controller, the mouse and touch; looks at 4:3, 16:9
(each language), 21:9, a phone and the JP release; and the Lab off.

  gen_playbill_scenarios.py           write them
  gen_playbill_scenarios.py --check   write nothing, exit 1 if a file differs
"""
import os
import sys

import scenario_write

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

ROW = "Modes/Daily/"
ROWS = ["Theatre critic", "Your title", "A purse of 50 coins", "A purse of 50 coins", "Roguelike tour"]
EARN = "cards:played,tower:played,races:played,rogue:goal:first_run,rogue:rank:2"

BASE_ENV = {
    "TTYD_MAP": "gor_01",
    "TTYD_STORY": "405",
    "TTYD_AUTO_TEXT": "1",
    "TTYD_EXIT_FRAMES": 20000,
    "TTYD_LABS": "playbill",
    "TTYD_PLAYBILL_FILE": "playbill_test.txt",
    "TTYD_PLAYBILL_TICKETS": "100",
    "TTYD_PLAYBILL_WEEK": "3000",
    "TTYD_PLAYBILL_EARN": EARN,
    "TTYD_PAUSE_ROW": "|".join(ROW + r for r in ROWS),
}
BASE_SETTINGS = {"background_input": 1, "skip_scenes": 1, "skip_any_scene": 1}

LOG_MUST = [
    r"^\[playbill\] \+2 tickets \(cards, played",
    r"^\[playbill\] \+10 tickets \(races, bonus week\)",
    r"^\[playbill\] \+15 tickets \(races, bonus full_house\)",
    r"^\[playbill\] \+10 tickets \(rogue, goal first_run\)",
    r"^\[playbill\] \+15 tickets \(rogue, rank Bit player\)",
    r"^\[playbill\] bought title\.critic for 30 tickets",
    r"^\[playbill\] title worn: 'title\.critic'",
    r"^\[playbill\] bought gift\.coins for 20 tickets",
    r"^\[playbill\] gift gift\.coins claimed by ",
    r"^\[playbill\] page: rogue",
    # (the row asked for may be one of several, "A|B|C", as the pause rows' log names them since 0.6.0)
    r"\[pause\] row '[^']*Modes/Daily/Theatre critic[^']*': the cursor on it",
]
LOG_MUST_NOT = [r"\[playbill\] the profile couldn't be written", r"\[flows\] (FAIL|STUCK)", r"\[playbill\] no goal "]


def open_settings(dev):
    """Start, then right until the Settings tab, A: the page with the cursor on the asked row"""
    out = [f"dev {dev} start 4", "dev until menu 120", "dev wait 40"]
    step = "touch stick-right 4" if dev == "touch" else f"{dev} right 4"
    for _ in range(10):
        out += [f"dev ifnot tab=settings then {step}", "dev wait 16"]
    out += ["dev expect tab=settings", f"dev {dev} a 4", "dev wait 90", "dev expect page=settings"]
    return out


def back(dev):
    """B on DEV ("pad 1", "key", "touch"): the controller's is the button labelled B, "cancel" (the virtual pad is an
    Xbox one; its "b" is the GameCube B, the left button: the menus' third, which backs out of nothing,
    port/include/port/menu_buttons.h)"""
    return f"{dev} {'cancel' if dev.startswith('pad') else 'b'} 4"


def close_menu(dev):
    out = []
    for _ in range(5):
        out += [f"dev ifnot menu closed then {back(dev)}", "dev wait 30"]
    return out + ["dev expect menu closed", "dev wait 30"]


def press_flow(dev, langs=False):
    """keys / pad / touch: the five visits"""
    d = "pad 1" if dev == "pad" else dev
    inp = ["dev wait 240", "goto -170 0 160", "wait 10"]
    if dev == "pad":
        inp += ["dev pad 1 attach", "dev wait 30"]
    inp += ["shot clip_start"]
    # 1: buy the critic's title
    inp += open_settings(d) + ["shot 01_box_office"]
    if langs:
        for n, code in ((2, "de"), (3, "fr"), (4, "es"), (5, "it"), (0, "en")):
            inp += [f"setting menu_language {n}", "dev wait 8", f"shot 01_box_office_{code}"]
    inp += [f"dev {d} a 4", "dev wait 14", "shot 02_confirm", f"dev {d} a 4", "dev wait 30", "shot 03_bought"]
    inp += close_menu(d)
    # 2: wear it
    # (touch: the stick's right, "stick-right"; "touch right" is no control, r67_mpfix10)
    right = "touch stick-right 4" if dev == "touch" else f"{d} right 4"
    inp += open_settings(d) + [f"dev {right}", "dev wait 20", "shot 04_title"] + close_menu(d)
    # 3 and 4: the purse bought, then claimed
    inp += open_settings(d) + [f"dev {d} a 4", "dev wait 14", f"dev {d} a 4", "dev wait 30", "shot 05_purse"]
    inp += close_menu(d)
    inp += open_settings(d) + [f"dev {d} a 4", "dev wait 14", f"dev {d} a 4", "dev wait 30", "shot 06_claimed"]
    inp += close_menu(d)
    # 5: a mode's page
    inp += open_settings(d) + [f"dev {d} a 4", "dev wait 30", "shot 07_page"]
    if langs:
        for n, code in ((2, "de"), (3, "fr"), (4, "es"), (5, "it"), (0, "en")):
            inp += [f"setting menu_language {n}", "dev wait 8", f"shot 07_page_{code}"]
    inp += [f"dev {back(d)}", "dev wait 30", "shot 08_back"] + close_menu(d) + ["shot clip_end", "end"]
    return inp


def mouse_flow():
    def open_menu():
        return ["dev until control 1800", "dev wait 60", "dev click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30", "dev until menu 120", "dev wait 40",
                "dev click tab:settings", "dev wait 90", "dev click tab:settings", "dev wait 90",
                "dev expect page=settings"]

    def close():
        # (five right clicks, as close_menu's five Bs: the Every day page, Modes, the Settings tab, then the menu)
        out = []
        for _ in range(5):
            out += ["dev ifnot menu closed then click 0.5 0.62 right", "dev wait 30"]
        return out + ["dev expect menu closed", "dev wait 30"]

    inp = ["dev wait 240", "goto -170 0 160", "wait 10", "shot clip_start"]
    inp += open_menu() + ["shot 01_box_office", "dev click row:Theatre_critic", "dev wait 14",
                          "dev click row:Theatre_critic", "dev wait 30", "shot 03_bought"] + close()
    inp += open_menu() + ["dev pad 1 attach", "dev wait 10", "dev pad 1 right 4", "dev wait 20", "shot 04_title"]
    inp += close()
    inp += open_menu() + ["dev click row:A_purse_of_50_coins", "dev wait 14", "dev click row:A_purse_of_50_coins",
                          "dev wait 30", "shot 05_purse"] + close()
    inp += open_menu() + ["dev click row:A_purse_of_50_coins", "dev wait 14", "dev click row:A_purse_of_50_coins",
                          "dev wait 30", "shot 06_claimed"] + close()
    inp += open_menu() + ["dev click row:Roguelike_tour", "dev wait 30", "shot 07_page", f"dev {back('pad 1')}",
                          "dev wait 30", "shot 08_back"] + close() + ["shot clip_end", "end"]
    return inp


def scenario(name, desc, inp, groups, settings=None, env=None, versions=("us",), build=None, log_must=None,
             log_must_not=None):
    d = {
        "desc": desc,
        "groups": ["labs_purpose"] + groups,
        "versions": list(versions),
        "new": True,
        "env": dict(BASE_ENV, **(env or {})),
        "settings": dict(BASE_SETTINGS, **(settings or {})),
        "input": inp,
        "expect_shots": [l.split()[1] for l in inp if l.startswith("shot ") and not l.startswith("shot clip_")],
        "log_must": LOG_MUST if log_must is None else log_must,
        "log_must_not": LOG_MUST_NOT + (log_must_not or []),
        "timeout": 900,
    }
    if build:
        d["build"] = build
    if name.endswith("_keys"):
        d["clip"] = {"from": "@clip_start", "to": "@clip_end", "feature": "The Box Office",
                     "shows": "tickets paid for a week's bill, a goal and a rank; a title bought and worn; a gift "
                              "bought and claimed into the file; a mode's page of the Playbill"}
    scenario_write.write_json(os.path.join(OUT, name + ".json"), d)
    return name


STEPS = ("Start, the Settings tab, A: Modes > Every day > Box Office with the cursor on Theatre critic: A, A buys it "
         "(100 tickets + 77 earned, 30 spent); Your title: right wears it; A purse of 50 coins: A, A buys it, then "
         "A, A claims it into the file (+50 coins, the row says In this file); Roguelike tour: A opens its page "
         "(rank Bit player, Opening night met), B back. The notice at the top tells each payout.")


def main():
    if "--check" in sys.argv:
        scenario_write.start_check()
    made = []
    made.append(scenario("lab_playbill_keys", "Lab playbill, the keyboard alone. " + STEPS, press_flow("key"),
                         ["labs_purpose_input"]))
    made.append(scenario("lab_playbill_pad", "Lab playbill, a controller (16:9). " + STEPS, press_flow("pad"),
                         ["labs_purpose_input"]))
    made.append(scenario("lab_playbill_mouse", "Lab playbill, the mouse (4:3): the rows by clicks, the title by the "
                         "controller's right. " + STEPS, mouse_flow(), ["labs_purpose_input"],
                         settings={"aspect_ratio": 1, "window_w": 960, "window_h": 720}))
    made.append(scenario("lab_playbill_touch_portrait", "Lab playbill, a phone held upright: the touch controls. " +
                         STEPS, press_flow("touch"), ["labs_purpose_input"], build="touch",
                         env={"TTYD_TOUCH_DEVICE": "1170x2532@460,0,141,0,102"}))
    made.append(scenario("lab_playbill_look_43", "Lab playbill, looks at 4:3 (en): " + STEPS, press_flow("pad"),
                         ["labs_purpose_look"], settings={"aspect_ratio": 1, "window_w": 960, "window_h": 720}))
    made.append(scenario("lab_playbill_look_169_langs", "Lab playbill, looks at 16:9 in each language (de, fr, es, "
                         "it, en): " + STEPS, press_flow("pad", langs=True), ["labs_purpose_look"]))
    made.append(scenario("lab_playbill_look_219", "Lab playbill, looks at 21:9 (fr): " + STEPS, press_flow("pad"),
                         ["labs_purpose_look"],
                         settings={"menu_language": 3, "aspect_ratio": 4, "window_w": 1680, "window_h": 720}))
    made.append(scenario("lab_playbill_look_jp", "Lab playbill, the JP release (its own font, Japanese): " + STEPS,
                         press_flow("pad"), ["labs_purpose_look"], versions=("jp",)))
    off = ["dev wait 240", "goto -170 0 160", "wait 10", "dev pad 1 attach", "dev wait 30"]
    off += open_settings("pad 1") + ["shot 01_page"] + close_menu("pad 1") + ["end"]
    made.append(scenario("lab_playbill_off", "Lab playbill OFF (TTYD_LABS=none): Every day has no Box Office "
                         "(TTYD_PAUSE_ROW's rows not found), nothing is earned or written, no notice",
                         off, ["labs_purpose_off"], env={"TTYD_LABS": "none", "TTYD_PAUSE_ROW": ROW + "Theatre critic"},
                         log_must=[r"\[pause\] row 'Modes/Daily/Theatre critic': not found"],
                         log_must_not=[r"^\[playbill\] "]))
    if scenario_write.checking():
        return scenario_write.finish_check("gen_playbill_scenarios")
    for name in made:
        print("wrote", name)
    return 0


if __name__ == "__main__":
    sys.exit(main())
