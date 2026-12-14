#!/usr/bin/env python3
"""Writes the Your games scenarios (tests/port/testpass/yourgames_*.json, group "your_games"): the page
(Enhancements > Your games, port/settings/features/your_games.cpp) open over the game on the full settings page
(TTYD_TEST_F1_AT), walked top to bottom with each screenful captured ($TTYD_SETTINGS_WALK=Your games, a walk of
that tab only: walk_Your_games_<part>_ui), in each state:

  none     nothing linked: each card's Not linked, its pickers, where Paper Cut looks, what each needs
  pm64     the tester's own Paper Mario ROM ({pm64rom}, $PAPERCUT_PM64_ROM): Linked (its release), its switches
  spm      the tester's own Super Paper Mario ({spmdisc}, $PAPERCUT_SPM_DISC): Linked (release, kind), its switches
  remake   the tester's own extracted remake folder ({remakedir}, $PAPERCUT_REMAKE_DIR), picked by the page's own
           picker ($TTYD_REMAKE_PICK): "Everything is there", music on/off, models, maps, 2D art Needs Prepare
  all      all three linked
  iso      a plain .iso picked for Super Paper Mario ($TTYD_SPM_PICK: refused by its name, never opened, so no file
           is needed): the refusal and Dolphin's Convert File steps
  inside   a folder inside the remake's files picked ({remakedir}/ui): "This is a folder inside the remake's files"

each at 16:9 (1280x720), 4:3 (960x720) and a phone (the touch build, a 19.5:9 phone in landscape), in English;
none, all and iso also in German and Japanese (menu_language 2, 6; Japanese only on the JP release, so its rows
are the group your_games_jp, run with a JP build); then

  yourgames_start_all_en      the Start menu's Settings tab, Enhancements > Your games, all three linked: the
                              form's rows in the game's own windows, scrolled through (a controller alone)
  yourgames_start_remake_en   the same form opened on the remake's rows (What was found, Remake 2D art)
  yourgames_launcher_prepare  the launcher's Settings tab on Your games, the remake folder picked and Prepare the
                              2D art pressed by itself ($TTYD_REMAKE_PREPARE=exit): both sets made, none failed

A scenario that names {pm64rom}, {spmdisc} or {remakedir} is skipped when that variable is unset (testpass.py).

    python3 tools/port/gen_your_games_scenarios.py [--list]
    PAPERCUT_PM64_ROM=... PAPERCUT_SPM_DISC=... PAPERCUT_REMAKE_DIR=... \\
        python3 tools/port/testpass.py run your_games --run <name> --versions us
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "tests", "port", "testpass")

# (no tester's own Downloads in the shots: Super Paper Mario's and the plain-image list look only here)
NOWHERE = {"TTYD_SPM_FIND_IN": "yourgames_nowhere"}

STATES = {
    "none": ("nothing linked", {}, []),
    "pm64": ("the tester's own Paper Mario ROM linked ({pm64rom})", {"TTYD_PM64_ROM": "{pm64rom}"},
             ["\\[pm64\\] TTYD_PM64_ROM: linked"]),
    "spm": ("the tester's own Super Paper Mario linked ({spmdisc})", {"TTYD_SPM_SOURCE": "{spmdisc}"},
            ["^\\[spm\\] linked: "]),
    "remake": ("the tester's own extracted remake folder picked with the page's picker ({remakedir})",
               {"TTYD_REMAKE_PICK": "{remakedir}"},
               ["^\\[remake\\] picker \\(TTYD_REMAKE_PICK\\): ", "^\\[your games\\] remake folder .*: sound 1, ui 1, "
                "character 1 \\(pera 1\\), map 1 \\(field 1\\)"]),
    "all": ("all three linked", {"TTYD_PM64_ROM": "{pm64rom}", "TTYD_SPM_SOURCE": "{spmdisc}",
                                 "TTYD_REMAKE_PICK": "{remakedir}"},
            ["\\[pm64\\] TTYD_PM64_ROM: linked", "^\\[spm\\] linked: ", "^\\[remake\\] picker \\(TTYD_REMAKE_PICK\\): "]),
    "iso": ("a plain .iso picked for Super Paper Mario: the refusal and Dolphin's Convert File steps",
            {"TTYD_SPM_PICK": "Super Paper Mario.iso"},
            ["^\\[spm\\] picker \\(TTYD_SPM_PICK\\): ", "^\\[spm\\] link refused: That's a plain disc image"]),
    "inside": ("a folder inside the remake's files picked ({remakedir}/ui): what was found and the folder above",
               {"TTYD_REMAKE_PICK": "{remakedir}/ui"},
               ["^\\[remake\\] picker \\(TTYD_REMAKE_PICK\\): "]),
}

LAYOUTS = {
    "169": ("16:9", {"aspect_ratio": 2, "window_w": 1280, "window_h": 720}, {}, None),
    "43": ("4:3", {"aspect_ratio": 1, "window_w": 960, "window_h": 720}, {}, None),
    "219": ("21:9", {"aspect_ratio": 4, "window_w": 1680, "window_h": 720}, {}, None),
    "phone": ("a phone in landscape (the touch build)", {},
              {"TTYD_TOUCH_DEVICE": "2532x1170@460,141,0,141,63"}, "touch"),
    # (held upright: the states with the most text only, in English; PORTRAIT_STATES)
    "phone_port": ("a phone held upright (the touch build)", {},
                   {"TTYD_TOUCH_DEVICE": "1170x2532@460,0,141,0,102"}, "touch"),
}
PORTRAIT_STATES = ("none", "all", "iso")

LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}


def look(env):
    """the remake look On where a remake folder is picked: the rows were captured with the remake's models and maps
    on (their old default); since 0.6.0's one Remake look switch (Graphics, Off by default) a row says so itself"""
    return {"remake_look": 1} if "TTYD_REMAKE_PICK" in env else {}
# every state in English; in the other languages the ones with the most text (each card's not-linked help, every
# switch linked, the plain-image help): German and Japanese at every size, French, Spanish and Italian at 16:9
TRANSLATED = ("none", "all", "iso")
# (sizes a language is captured at besides English's every one)
LANG_LAYOUTS = {"de": ("169", "43", "219", "phone"), "ja": ("169", "43", "phone"), "fr": ("169",), "es": ("169",),
                "it": ("169",)}


def page(state, layout, lang):
    what, env, log_must = STATES[state]
    lname, settings, lenv, build = LAYOUTS[layout]
    d = {
        "desc": f"Your games (Enhancements > Your games) on the full settings page over the game, {what}; at "
                f"{lname}, in {lang}: each card's status, what it unlocks with each feature's state, its pickers, "
                "where Paper Cut looks and its privacy line; the page walked top to bottom ($TTYD_SETTINGS_WALK, "
                "each screenful captured: walk_Your_games_<part>_ui). Nothing past the cards' edges, every line "
                "wrapped, the marks beside their rows",
        # (Japanese needs a JP build, which the US pass hasn't: its rows are a group of their own, your_games_jp)
        "groups": ["your_games_jp" if lang == "ja" else "your_games", f"your_games_{state}", f"your_games_{layout}",
                   f"your_games_{lang}"],
        # (Japanese menus only on the Japanese release: the menu language's Japanese is refused elsewhere)
        "versions": ["jp"] if lang == "ja" else ["us"],
        "new": True,
        "ui_shots": True,
        # (the page opened once the game has settled, as the presentation matrix's walks do: on the touch build a
        # page opened at start was laid out before the phone's size)
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_TEST_F1_AT": "900",
                     "TTYD_SETTINGS_TAB": "Games and mods/Your games", "TTYD_SETTINGS_WALK": "Your games",
                     "TTYD_EXIT_FRAMES": 2600}, **NOWHERE, **env, **lenv),
        "settings": dict({"background_input": 1, "menu_language": LANGS[lang]}, **settings, **look(env)),
        "input": ["wait 2500", "end"],
        "expect_shots": ["walk_Your_games_0_ui", "walk_Your_games_1_ui", "walk_Your_games_2_ui"],
        # (3 parts or more: a phone's bigger touch-sized page takes a dozen)
        "log_must": log_must + ["^\\[walk\\] settings page: Your games in ([3-9]|[1-9]\\d+) parts"],
        # (nothing turned on or off by itself)
        "log_must_not": ["Assertion", "\\[your games\\] .* = ", "\\[walk\\] settings page: no tab"],
        "timeout": 400,
    }
    if build is not None:
        d["build"] = build
        d["shots_partial"] = True
    return d


# the Start menu's form reached and scrolled by each device (input parity): the tabs by name (tab=settings), then
# the form's rows stepped down; ends by the device's back
START_DEVICES = {
    "pad": ("a controller alone", None, {},
            ["wait 120", "press_until_menu start 600", "dev expect menu open", "wait 45",
             "press_until_tab right settings 600", "wait 30", "press a", "wait 60"],
            ["press down", "wait 6"], ["press b", "wait 40"]),
    "keys": ("the keyboard alone (Return, D along the tabs, the arrows, Space, E)", None, {},
             ["wait 120", "key Return 4", "wait 45", "dev ifnot menu open then key Return 4", "dev wait 40",
              # (a tab at a time until the cursor is on Settings: "dev mash key Right" pressed nothing, a dev key's
              # name is a binding's, lower case (right: the first key bound to the stick's right, D),
              # flows_devices.cpp portFlowsKey; nine tabs since the Quit tab, Settings the eighth)
              "dev expect menu open"] + ["dev ifnot tab=settings then key right 4", "wait 20"] * 10
             + ["dev expect tab=settings", "wait 30", "key Space 4", "wait 60"],
             ["key Down 4", "wait 6"], ["key E 4", "wait 40"]),
    "mouse": ("the mouse alone (a right click opens the menu, a click on the tab, the wheel scrolls)", None, {},
              ["wait 120", "rclick", "wait 45", "dev ifnot menu open then click 0.5 0.62 right", "dev wait 40",
               "dev expect menu open", "dev click tab:settings", "dev wait 30",
               "dev ifnot page=settings then click tab:settings", "dev wait 60", "dev expect page=settings"],
              ["wheel -1", "wait 6"], ["back", "wait 40"]),
    "touch": ("touch alone on a phone (the touch build: a tap on Start, the tab, the stick down)", "touch",
              {"TTYD_TOUCH_DEVICE": "2532x1170@460,141,0,141,63"},
              # (the tabs come on screen some frames after the menu says open: the first tap waits for them, r_b1119
              # "finger tab:settings: not on the screen now"; a tap picks the tab, the next opens its page)
              ["wait 120", "dev mash touch start menu 600", "dev expect menu open", "dev wait 30",
               "dev finger tab:settings",
               "dev wait 30", "dev ifnot page=settings then finger tab:settings", "dev wait 60",
               "dev expect page=settings"],
              ["dev touch stick-down", "wait 6"], ["dev touch b", "wait 40"]),
}


def start_menu(device="pad"):
    _, env, log_must = STATES["all"]
    how, build, denv, opening, step, close = START_DEVICES[device]
    d = {
        "desc": "The Start menu's Settings tab, Enhancements > Your games, with the tester's Paper Mario ROM, Super "
                "Paper Mario and remake folder linked: the form's rows in the game's own windows (each game's "
                "heading, its state, its pickers, its switches On or Off, the remake's What was found and Remake 2D "
                f"art), scrolled through by {how}",
        "groups": ["your_games", "your_games_start", "menus"] + ([f"your_games_{device}"] if device != "pad" else []),
        "versions": ["us"],
        "new": True,
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "150", "TTYD_PAUSE_ROW": "Games and mods/Your games/Your Paper Mario ROM",
                     "TTYD_EXIT_FRAMES": 3600}, **NOWHERE, **env, **denv),
        "settings": dict({"background_input": 1, "menu_language": 1}, **look(env)),
        "input": opening + ["shot start_00"]
                 + step * 8 + ["wait 20", "shot start_01"]
                 + step * 10 + ["wait 20", "shot start_02"]
                 + step * 10 + ["wait 20", "shot start_03"] + close + ["end"],
        "expect_shots": ["start_00", "start_01", "start_02"],
        "log_must": log_must + (["^\\[flows\\] ok: menu open"] if device != "pad" else []),
        "log_must_not": ["\\[flows\\] FAIL", "\\[pause_row\\] no match"],
        "timeout": 300,
    }
    if build is not None:
        d["build"] = build
    return d


def start_menu_off():
    return {
        "desc": "Your games with every Experimental feature off (TTYD_LABS=none): the Start menu's Settings tab "
                "opened as a player does (a controller) and asked for Your games: no such page, the Paper Mario ROM "
                "row on Paper Mario 64's own page as before Your games, the game plays as before (the menu shut, "
                "Mario back under control)",
        "groups": ["your_games", "your_games_off", "grad_off"],
        "versions": ["us"],
        "new": True,
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "150", "TTYD_LABS": "none",
                     "TTYD_PAUSE_ROW": "Games and mods/Your games/Your Paper Mario ROM", "TTYD_EXIT_FRAMES": 3000}, **NOWHERE),
        "settings": {"background_input": 1, "menu_language": 1},
        "input": ["wait 120", "press_until_menu start 600", "dev expect menu open", "wait 45",
                  "press_until_tab right settings 600", "wait 30", "press a", "wait 60", "shot start_off",
                  "press b", "wait 30", "press b", "wait 30", "press_until_control b 600", "through stick 60 0",
                  "expect control 90", "release", "end"],
        "expect_shots": ["start_off"],
        # (no Your games page: the path's row is looked for on every page and found on Paper Mario 64's, where it
        # lives with the Lab off; on, the path holds and says only "the cursor on it". Before rows were looked for
        # on any page this was "[pause_row] no match for Your games/", r_b1119_1110 yourgames_off)
        "log_must": ["^\\[flows\\] ok: menu open",
                     "^\\[pause\\] row 'Games and mods/Your games/Your Paper Mario ROM': found on the Paper Mario 64 page$"],
        "log_must_not": ["\\[pm64\\] TTYD_PM64_ROM: linked", "^\\[your games\\]", "found on the Your games page",
                         "\\[pause_row\\] no match"],
        "timeout": 300,
    }


def start_menu_remake():
    _, env, log_must = STATES["all"]
    return {
        "desc": "The Start menu's Settings tab, Enhancements > Your games, all three linked, opened on the Switch "
                "remake's rows (TTYD_PAUSE_ROW: Your remake folder): its heading, the folder, What was found (All of "
                "it), the pickers, Remake music and Remake look On or Off, and Remake 2D art (Needs Prepare or "
                "Ready), stepped through with the pad",
        "groups": ["your_games", "your_games_start", "menus"],
        "versions": ["us"],
        "new": True,
        "env": dict({"TTYD_MAP": "gor_01", "TTYD_STORY": "150", "TTYD_PAUSE_ROW": "Games and mods/Your games/Your remake folder",
                     "TTYD_EXIT_FRAMES": 3000}, **NOWHERE, **env),
        "settings": dict({"background_input": 1, "menu_language": 1}, **look(env)),
        "input": ["wait 120", "press start", "wait 45", "press_until_tab right settings 600", "wait 30", "press a",
                  "wait 60", "shot start_remake_00"]
                 + sum([["press down", "wait 6"] for _ in range(4)], []) + ["wait 20", "shot start_remake_01"]
                 + sum([["press down", "wait 6"] for _ in range(4)], []) + ["wait 20", "shot start_remake_02",
                                                                         "press b", "wait 40", "end"],
        "expect_shots": ["start_remake_00", "start_remake_01", "start_remake_02"],
        "log_must": log_must,
        "timeout": 300,
    }


def launcher_prepare():
    return {
        "desc": "Your games in the launcher's Settings tab: the tester's own extracted remake folder picked by the "
                "page's picker ($TTYD_REMAKE_PICK) and Prepare the 2D art pressed by itself ($TTYD_REMAKE_PREPARE): "
                "the remake's icons and its menus and windows made, none failed; the page captured as it runs; "
                "the launcher ends once both are made",
        "groups": ["your_games", "your_games_launcher"],
        "versions": ["us"],
        "new": True,
        "disc": False,
        "library": ["us"],
        "library_last": True,
        "env": {
            "TTYD_NO_LAUNCHER": None,
            "TTYD_LAUNCHER_TAB": "Settings",
            "TTYD_SETTINGS_TAB": "Games and mods/Your games",
            "TTYD_REMAKE_PREPARE": "exit",
            "TTYD_REMAKE_PICK": "{remakedir}",
            "TTYD_SPM_FIND_IN": "yourgames_nowhere",
            # (a few moments: the library and the folder looked at first, then the run in view)
            "TTYD_LAUNCHER_SHOT": "1:yourgames_prepare,2:yourgames_prepare_2,4:yourgames_prepare_4",
            "TTYD_LAUNCHER_STILL": 1,
            "TTYD_WATCHDOG": 300,
        },
        "settings": {"settings_advanced": 1},
        "log_must": [
            "^\\[remake\\] picker \\(TTYD_REMAKE_PICK\\): ",
            "^\\[remake art\\] icons: made by itself \\(in the launcher\\)",
            "^\\[remake art\\] windows: made by itself \\(in the launcher\\)",
            "^\\[remake icons\\] [1-9]\\d* made, \\d+ not in the remake's set, \\d+ not on this disc, 0 failed$",
            "^\\[remake ui\\] [1-9]\\d* pieces made, \\d+ rows not in the remake, \\d+ not on this disc, 0 failed$",
            "^\\[remake\\] both sets prepared",
        ],
        "exit": "any",
        "timeout": 300,
    }


def scenarios():
    out = []
    for state in STATES:
        for layout in LAYOUTS:
            for lang in LANGS:
                if layout == "phone_port" and (lang != "en" or state not in PORTRAIT_STATES):
                    continue
                if lang == "en" or (state in TRANSLATED and layout in LANG_LAYOUTS[lang]):
                    out.append((f"yourgames_{state}_{layout}_{lang}", page(state, layout, lang)))
    out.append(("yourgames_start_all_en", start_menu()))
    for device in ("keys", "mouse", "touch"):
        out.append((f"yourgames_start_all_{device}", start_menu(device)))
    out.append(("yourgames_off", start_menu_off()))
    out.append(("yourgames_start_remake_en", start_menu_remake()))
    out.append(("yourgames_launcher_prepare", launcher_prepare()))
    return out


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
