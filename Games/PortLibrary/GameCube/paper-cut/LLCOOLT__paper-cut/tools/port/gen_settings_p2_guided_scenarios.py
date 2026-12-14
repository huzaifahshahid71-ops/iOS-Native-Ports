#!/usr/bin/env python3
"""Writes Settings Plan 2's guided steps' scenarios (tests/port/testpass/setp2b_*.json, group "settings_p2b"),
each on a phone (the touch build, a 19.5:9 phone in landscape), as a player sees them:

  setp2b_g1_search_touch      G1: the Start menu's Settings front page, its last button "Search settings..."
                              (the cursor on it), A: the game's keyboard with "camera" typed ($TTYD_SETTINGS_SEARCH),
                              Start (Done): the results under their pages' names, X: Go there (the row's own page)
  setp2b_g4_first_run_touch   G4: the launcher's first start: "Before you play" (language, text size, captions,
                              less flashing) before the presets; Next by itself, then the presets
  setp2b_g4_setup_again_touch G4: General > Set up again in the Start menu: A asks it for the launcher's next start
  setp2b_g5_page_touch        G5: Your games on the full page over the game, the remake folder picked: the remake
                              card's checklist (Remake rules: needs nothing; music, models, maps, icons, menus: the
                              folder; HD textures: only the disc), each with Go there; walked top to bottom
  setp2b_g5_start_touch       G5: the Start menu's Your games, the Remake rules row (needs nothing): A goes to the
                              Remake page's Play it like the remake

    python3 tools/port/gen_settings_p2_guided_scenarios.py [--list]
    PAPERCUT_REMAKE_DIR=... python3 tools/port/testpass.py run settings_p2b --run <name> --versions us --jobs 2
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "tests", "port", "testpass")

PHONE = {"TTYD_TOUCH_DEVICE": "2532x1170@460,141,0,141,63"}
NOWHERE = {"TTYD_SPM_FIND_IN": "yourgames_nowhere"}

# the Start menu's Settings tab (the controller's way: it works on the touch build too; on a loaded machine the
# touch way's tab tap missed its tab, sp2b_g145a), the page asked for ($TTYD_PAUSE_ROW) shown
OPEN = ["wait 120", "press_until_menu start 600", "dev expect menu open", "wait 45",
        "press_until_tab right settings 600", "wait 30", "press a", "wait 90"]


def base(desc, groups):
    return {"desc": desc, "groups": ["settings_p2b"] + groups, "versions": ["us"], "new": True, "build": "touch"}


def g1_search():
    d = base("G1 on a phone: the Start menu's Settings front page with its last button, Search settings... (the "
             "cursor on it, nothing else on the page changed); A: the game's own keyboard, camera typed; Start "
             "(Done): every matching row under its page's name; X: Go there, the row's own page with the cursor "
             "on it", ["settings_p2b_g1", "menus"])
    d.update({
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "150", "TTYD_PAUSE_ROW": "Search settings...",
                     "TTYD_SETTINGS_SEARCH": "camera", "TTYD_EXIT_FRAMES": 3000}, **PHONE),
        "settings": {"background_input": 1, "menu_language": 1},
        "input": OPEN + ["wait 20", "shot g1_front", "wait 30", "press a", "wait 60", "shot g1_keys", "press start",
                               "wait 40", "shot g1_results", "press x", "wait 40", "shot g1_there", "end"],
        "expect_shots": ["g1_front", "g1_keys", "g1_results", "g1_there"],
        "log_must": ["^\\[pause\\] search \"camera\": [1-9]\\d* rows", "^\\[pause\\] search: to "],
        "log_must_not": ["\\[flows\\] FAIL", "\\[pause_row\\] no match"],
        "timeout": 300,
    })
    return d


def g4_first_run():
    d = base("G4 on a phone: a new install's first start: Before you play (Menu language, Large text, Captions for "
             "sounds, Less flashing, each with its value) before How do you want to play?; Next by itself at 8 s, "
             "then the presets; Story picked at 13 s", ["settings_p2b_g4", "presets"])
    d.update({
        "ui_shots": True,
        "disc": False,
        "env": dict({"TTYD_NO_LAUNCHER": None, "TTYD_PRESET_PICKER": 1, "TTYD_FIRST_RUN": 1,
                     "TTYD_FIRST_RUN_NEXT": 8, "TTYD_PRESET_PICKER_CHOOSE": "13:Story", "TTYD_LAUNCHER_ADD": "2:{iso}",
                     "TTYD_LAUNCHER_SHOT": "5:first_run,11:first_run_presets", "TTYD_LAUNCHER_STILL": 1,
                     # (the launcher draws no game frame, so $TTYD_WATCHDOG's 60 s "stall" fires on any launcher row
                     # that lives past a minute: its pictures' clock counts drawn frames, slow on a loaded machine,
                     # setp2b2_d8c5b194c / sp2b3_v1. The row ends by its timeout, exit "any")
                     "TTYD_WATCHDOG": 900}, **PHONE),
        "expect_shots": ["first_run", "first_run_presets"],
        "log_must": ["^\\[first-run\\] next: the presets", "\\[presets\\] first run: Story"],
        "exit": "any",
        "timeout": 240,
    })
    return d


def g4_setup_again():
    d = base("G4 on a phone: the Start menu's General page, Set up again (the cursor on it); A: asked for the "
             "launcher's next start (Before you play and the presets once more)", ["settings_p2b_g4", "menus"])
    d.update({
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "150", "TTYD_PAUSE_ROW": "General/Starting/Set up again",
                     "TTYD_EXIT_FRAMES": 2400}, **PHONE),
        "settings": {"background_input": 1, "menu_language": 1},
        "input": OPEN + ["wait 20", "shot g4_again", "press a", "wait 30", "press a", "wait 40",
                               "shot g4_again_asked", "end"],
        "expect_shots": ["g4_again", "g4_again_asked"],
        "log_must": ["^\\[first-run\\] set up again \\(the Start menu\\)"],
        "log_must_not": ["\\[flows\\] FAIL", "\\[pause_row\\] no match"],
        "timeout": 300,
    })
    return d


def g5_page():
    d = base("G5 on a phone: Your games on the full settings page over the game, the tester's remake folder picked: "
             "the remake card's What it unlocks as a checklist (Remake rules: needs nothing; Remake music and Remake "
             "look: the folder; HD textures: only this game's disc, Prepare in the "
             "launcher), each row with Go there; walked top to bottom (walk_Your_games_<part>_ui)",
             ["settings_p2b_g5", "your_games"])
    d.update({
        "ui_shots": True,
        "shots_partial": True,
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_TEST_F1_AT": "900",
                     "TTYD_SETTINGS_TAB": "Games and mods/Your games", "TTYD_SETTINGS_WALK": "Your games",
                     "TTYD_REMAKE_PICK": "{remakedir}", "TTYD_EXIT_FRAMES": 2600, "TTYD_WATCHDOG": 300}, **NOWHERE, **PHONE),
        "settings": {"background_input": 1, "menu_language": 1, "lab_hd_textures": 1, "remake_look": 1},
        "input": ["wait 2500", "end"],
        "expect_shots": ["walk_Your_games_0_ui", "walk_Your_games_1_ui", "walk_Your_games_2_ui"],
        "log_must": ["^\\[remake\\] picker \\(TTYD_REMAKE_PICK\\): ",
                     "^\\[walk\\] settings page: Your games in ([3-9]|[1-9]\\d+) parts"],
        "log_must_not": ["Assertion", "\\[your games\\] .* = ", "\\[your games\\] go there"],
        "timeout": 400,
    })
    return d


def g5_start():
    d = base("G5 on a phone: the Start menu's Your games, the tester's remake folder picked: the remake's rows with "
             "Remake rules (its count of changes on: needs nothing) and HD textures (only this game's disc); A on "
             "Remake rules goes to the Remake page, the cursor on Play it like the remake",
             ["settings_p2b_g5", "your_games", "menus"])
    d.update({
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "150", "TTYD_PAUSE_ROW": "Adventure/Remake rules/Remake rules",
                     "TTYD_REMAKE_PICK": "{remakedir}", "TTYD_EXIT_FRAMES": 3000, "TTYD_WATCHDOG": 300},
                    **NOWHERE, **PHONE),
        "settings": {"background_input": 1, "menu_language": 1, "lab_hd_textures": 1, "remake_look": 1},
        "input": OPEN + ["wait 20", "shot g5_rules", "press down", "wait 6", "press down", "wait 6",
                               "press down", "wait 6", "press down", "wait 6", "press down", "wait 6", "press down",
                               "wait 6", "press down", "wait 20", "shot g5_hd", "press up", "wait 6", "press up",
                               "wait 6", "press up", "wait 6", "press up", "wait 6", "press up", "wait 6", "press up",
                               "wait 6", "press up", "wait 20", "press a", "wait 40", "shot g5_there", "end"],
        "expect_shots": ["g5_rules", "g5_hd", "g5_there"],
        "log_must": ["^\\[pause\\] search: to Remake rules on Remake"],
        "log_must_not": ["\\[flows\\] FAIL", "\\[pause_row\\] no match"],
        "timeout": 300,
    })
    return d


def scenarios():
    return [("setp2b_g1_search_touch", g1_search()), ("setp2b_g4_first_run_touch", g4_first_run()),
            ("setp2b_g4_setup_again_touch", g4_setup_again()), ("setp2b_g5_page_touch", g5_page()),
            ("setp2b_g5_start_touch", g5_start())]


def main():
    sc = scenarios()
    if "--list" in sys.argv:
        for name, d in sc:
            print(name, "|", d["desc"][:110])
        return
    for name, d in sc:
        with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(d, f, indent=1, ensure_ascii=False)
            f.write("\n")
    print(f"{len(sc)} scenarios")


if __name__ == "__main__":
    main()
