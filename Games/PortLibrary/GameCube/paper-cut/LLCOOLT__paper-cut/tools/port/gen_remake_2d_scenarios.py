#!/usr/bin/env python3
"""Writes the remake 2D art scenarios (tests/port/testpass/remake2d_*.json, group "remake_2d"): the launcher's
Prepare run end to end on the tester's own extracted remake folder ($PAPERCUT_REMAKE_DIR: {remakedir};
skipped when unset, nothing of it copied), then each place the made sets show, once with them off and once on,
from that prepared user folder (user_from), so the two stills sit side by side.

  remake2d_prepare        the launcher's Settings tab searched for "Remake" (Remake icons and Remake menus and
                          windows on, the Lab remake_icons): the folder picked ($TTYD_REMAKE_PICK) and both
                          Prepare buttons pressed by themselves ($TTYD_REMAKE_PREPARE, remake_icons.cpp and
                          remake_ui.cpp); icons, status bar, battle, Tattle pictures and windows made, none failed
  remake2d_<view>_off|on  the same user folder, the sets off (texture_remake_icons=0, texture_remake_ui=0) or on
                          (each part on: hud, battle, tattle); no texture replacement warning either way:
      field    Rogueport: the status bar at rest, an item lying on the ground
      battle   Petal Meadows: the battle menu, a status bubble (Sleepy Sheep), Goombella's Tattle card
               (TTYD_TATTLE_SHOT, tattle_check), then the Journal: its list and the Tattle Log page
      shop     Charlieton's shop list (Remake merchants: his stall in the Great Tree's entrance)
      inn      Rogueport's inn: the innkeeper's speech balloon, then his yes/no choice window
      menu     the Start menu's tabs, Paper Cut's own (Settings, Wardrobe, Multiplayer) too
      title    the title screen and its file menu
      sign     Rogueport's notice board: the sign window
      save     Rogueport's Save Block: the system window
      map1, map4, map8   the Journal's world map at chapter 1, 4 and 8 (the remake's map, its colours, roads,
               discs, stars and Door on), the cursor put on several places (wait_journal_map)
      telop    Petal Meadows first entered: the area name banner

    python3 tools/port/gen_remake_2d_scenarios.py [--list]
    PAPERCUT_REMAKE_DIR=<extracted remake> python3 tools/port/testpass.py run remake_2d --run <name> --versions us
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "tests", "port", "testpass")

# aurora's texture_replacement warnings for a file it could not take (a missing runtime key is no problem here)
NO_TEX_WARN = ["texture_replacement: (failed to load|could not|expected \\d+x\\d+|virtual read callback threw)"]


def prepare():
    return {
        "desc": "Remake 2D art, the launcher end to end: the Settings tab searched for Remake, the tester's own "
                "extracted remake folder picked ($TTYD_REMAKE_PICK) and Prepare pressed by itself for Remake "
                "icons (items, badges, status bar, battle, Tattle pictures) and Remake menus and windows "
                "($TTYD_REMAKE_PREPARE): every set made, none failed; the page captured while it runs; the launcher ends once both are made",
        "groups": ["remake_2d"],
        "versions": ["us"],
        "new": True,
        "disc": False,
        "library": ["us"],
        "library_last": True,
        "env": {
            "TTYD_NO_LAUNCHER": None,
            "TTYD_LAUNCHER_TAB": "Settings",
            "TTYD_SETTINGS_SEARCH": "Remake",
            "TTYD_LABS": "remake_icons,remake_maps",  # (Remake rooms: Experimental, its row by remake_maps)
            "TTYD_REMAKE_PREPARE": "exit",  # (both sets made: the launcher ends)
            "TTYD_REMAKE_PICK": "{remakedir}",
            "TTYD_LAUNCHER_SHOT": "1:prepare_running",  # (the page as Prepare starts; not awaited: the sets can be done first)
            "TTYD_LAUNCHER_STILL": 1,
            "TTYD_WATCHDOG": 300,  # (the launcher draws no game frames: the default 60 s would call it a stall)
        },
        # (the one Remake look switch On, as a player has it, not its parts' keys: a part's own line pins it, and every
        # row that starts from this user folder (user_from) had the icons and the menus pinned on whatever its Remake
        # look: grad_remake_icons' sets registered before its row was pressed, ti9wG2_a1)
        "settings": {"settings_advanced": 1, "remake_look": 1},
        "log_must": [
            "^\\[remake\\] picker \\(TTYD_REMAKE_PICK\\): ",
            # (no Prepare since the sets make themselves: remake_art_auto.cpp)
            "^\\[remake art\\] icons: made by itself \\(in the launcher\\)",
            "^\\[remake art\\] windows: made by itself \\(in the launcher\\)",
            "^\\[remake ui\\] \\d+ pieces made",
            "^\\[remake icons\\] Tattle pictures: [1-9]\\d* made, \\d+ missing, 0 failed$",
            "^\\[remake icons\\] [1-9]\\d* made, \\d+ not in the remake's set, \\d+ not on this disc, 0 failed$",
            "^\\[remake ui\\] [1-9]\\d* pieces made, \\d+ rows not in the remake, \\d+ not on this disc, 0 failed$",
            "^\\[remake\\] both sets prepared",
        ],
        "file_must": {
            "user/textures/_remake/README.txt": [],
        },
        "exit": "any",
        "timeout": 300,
    }


def view(name, on, base):
    d = json.loads(json.dumps(base))
    d["desc"] = f"Remake 2D art {'ON' if on else 'OFF'}: " + d["desc"]
    d["groups"] = ["remake_2d", "remake_2d_on" if on else "remake_2d_off"]
    d["versions"] = ["us"]
    d["new"] = True
    d["user_from"] = "remake2d_prepare"
    # (no $TTYD_LABS: the run's house default, the remake's Labs and every other feature on; a list would switch
    # off every feature it doesn't name)
    d.setdefault("env", {}).pop("TTYD_LABS", None)
    d["env"]["AURORA_TEXTURE_TRACE"] = "1"  # (each capture's frame: "[textrace] NAME: ..." with what was replaced)
    s = d.setdefault("settings", {})
    s.update({"background_input": 1, "texture_remake_icons": 1 if on else 0, "texture_remake_ui": 1 if on else 0,
              "texture_remake_hud": 1, "texture_remake_battle": 1, "texture_remake_tattle": 1})
    d["log_must"] = d.get("log_must", []) + (
        ["^\\[remake icons\\] set registered: .*items$", "^\\[remake icons\\] set registered: .*hud$",
         "^\\[remake icons\\] set registered: .*battle$", "^\\[remake ui\\] set registered: "] if on else [])
    d["log_must_not"] = d.get("log_must_not", []) + NO_TEX_WARN + (
        [] if on else ["\\[remake icons\\] set registered", "\\[remake ui\\] set registered"])
    d.setdefault("timeout", 600)
    return d


FIELD = {
    "desc": "Rogueport (gor_01): the status bar at rest (heart, flower, coins, Star Points), then a Honey Syrup "
            "dropped beside Mario and left lying on the ground",
    "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "24", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 6000},
    "input": [
        "wait_seq 2 3000", "press_until_control b 3000", "coins 123", "starpoints 45", "wait 240",
        "shot hud", "goto -170 0 160", "wait 20", "drop 0x9A", "wait 10", "goto -110 0 160", "wait 200",
        "where items", "shot ground_item", "end",
    ],
    "expect_shots": ["hud", "ground_item"],
    # (the bar must be on the picture: its pink HP plates in the top band, the game's and the remake's alike; a frame
    # with no 2D at all has none, r2dl7)
    "hue_check": {"hud": [{"what": "the status bar's HP plates", "box": [0.0, 0.0, 1.0, 0.2], "hue": [330, 10],
                           "sat": 0.35, "light": [0.4, 0.9], "min": 0.01}]},
}


def white(what, box, least):
    """a white window over the frame (the speech balloon, the choice window): its pale share of the box"""
    return {"what": what, "box": box, "hue": [0, 360], "sat": 0.0, "light": [0.8, 1.0], "min": least}

BATTLE = {
    "desc": "Petal Meadows (hei_01), battle 0 with Goombella: the battle menu (each held up 120 frames: "
            "$TTYD_AUTO_BATTLE_HOLD), Goombella's Tattle card ($TTYD_TATTLE_SHOT, framed: tattle_check), the next "
            "turn's menu over the enemies Sleepy Sheep put to sleep (their status bubbles); won, the Journal's list "
            "and its Tattle Log page",
    "env": {
        "TTYD_MAP": "hei_01", "TTYD_STORY": "70", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
        "TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_AUTO_BATTLE_HOLD": "120", "TTYD_GOD": "1", "TTYD_AUTO_PICK": "item:0x8A",
        "TTYD_AUTO_TATTLE": "1", "TTYD_TATTLE_SHOT": "1", "TTYD_EXIT_FRAMES": 40000,
        # (each page held a moment once printed out: the Tattle card's shot waits for Goombella's words to finish,
        # tattle_view_aurora.c, and a quick A would start the next page under it)
        "TTYD_AUTO_TEXT_DELAY": "30",
    },
    "settings": {"skip_any_scene": 1},
    "input": [
        "wait 240", "press_until_control b 1500", "wait 30", "give 0x8A", "battle 0", "wait_seq 4 1500",
        "wait_command mario 3000", "wait 60", "shot battle_menu", "foe_hp 30", "wait 120",
        "wait_command mario 3000", "wait 60", "shot status_1", "wait 30", "shot status_2", "wait_battle 2400", "foe_hp 1", "wait_seq 2 30000",
        "wait 120", "press_until_menu start 600", "wait 60", "press right", "wait 20", "press right", "wait 20",
        "press right", "wait 20", "press right", "wait 20", "press a", "wait 40", "shot journal_list",
        # (the Journal's entries: Map, Crystal Stars, then the Tattle Log: win_log.c winLogInit)
        "press down", "wait 20", "press down", "wait 20", "press a", "wait 60", "shot tattle_log", "where windows",
        "end",
    ],
    "expect_shots": ["battle_menu", "status_1", "journal_list", "tattle_log"],
    "tattle_check": {"min": 0.04, "max": 0.9},
    "timeout": 900,
}

# The battle's list (remake mode: rows at the remake's place, its finger, scroll arrows, help balloon; the chosen
# command parked at the top): Mario's Items list opened by hand while the auto battler holds the ring
# ($TTYD_AUTO_BATTLE_HOLD; presses reach the menu during the hold), eight items so it scrolls, then backed out of
# for the auto battler to finish. The ring's Items is two steps left of Jump (the front; one is Tactics, r2dl14).
BATTLE_LIST = {
    "desc": "Petal Meadows (hei_01), battle 0: Mario's Items list opened by hand (8 items: the list scrolls), "
            "shot as it opens (the finger sliding in), open, and moved down (scroll arrows); backed out, then won",
    "env": {
        "TTYD_MAP": "hei_01", "TTYD_STORY": "70", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
        "TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_AUTO_BATTLE_HOLD": "900", "TTYD_GOD": "1",
        "TTYD_EXIT_FRAMES": 30000,
    },
    "settings": {"skip_any_scene": 1},
    "input": [
        "wait 240", "press_until_control b 1500", "wait 30",
        "give 0x8A", "give 0x8B", "give 0x8C", "give 0x8D", "give 0x8E", "give 0x8F", "give 0x9A", "give 0x9B",
        "battle 0", "wait_seq 4 1500", "wait_command mario 3000", "wait 60",
        # (the ring walked to Item by name, no press lost to the ring still turning)
        "press_until_holds left battle cursor=item 300", "wait 10", "shot battle_ring_items", "press a", "wait 4",
        "shot battle_list_in", "wait 60",
        "shot battle_list",
        "press down", "wait 20", "press down", "wait 20", "press down", "wait 20", "press down", "wait 20",
        "press down", "wait 20", "press down", "wait 30", "shot battle_list_scrolled",
        "press b", "wait 60", "shot battle_list_back", "wait_battle 3000", "foe_hp 1", "wait_seq 2 30000", "end",
    ],
    "expect_shots": ["battle_ring_items", "battle_list_in", "battle_list", "battle_list_scrolled"],
    "timeout": 900,
}

SHOP = {
    "desc": "Charlieton's shop list (Remake merchants: mri_00), coins 500: talked to with A (his hello read by "
            "TTYD_AUTO_TEXT), the list with its item icons and the menu frame once it takes keys, the cursor moved "
            "to the next ware",
    # (not `talk`: its step presses A and B through the whole talk and cuts it after MAX frames, so the list never
    # stayed up for the shot)
    "env": {"TTYD_MAP": "mri_00", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 5000, "TTYD_AUTO_TEXT": "1"},
    "settings": {"remake_merchants": 1},
    "input": [
        # (opened as the passing Charlieton rows, grad_large_text*: control first, then a held A once he faces
        # Mario; a 2-frame A 20 frames after the walk never started the talk, r63)
        "wait_seq 2 3000", "press_until_control b 3000", "until still 900", "coins 500", "wait 30",
        # (r2d8a: walked at from the west, Mario stopped 37 units off on the lower ground (y 31, he stands at
        # 330 40 330) and A never started the talk; now set down just in front of him (+z, the camera's side),
        # turned to him with the stick up, then A)
        "goto 330 40 368", "wait 30", "until still 300", "stick 0 127 3", "wait 30", "hold a 6", "dev until list 600", "wait 20", "shot shop", "press down", "wait 30",
        "shot shop_pick", "where windows", "press b", "dev until message none 600", "wait 30", "end",
    ],
    "expect_shots": ["shop", "shop_pick"],
    "log_must": ["^\\[flows\\] reached: list$"],
}

INN = {
    "desc": "Rogueport's inn (gor_01): the innkeeper's speech balloon with the coin window, then his yes/no choice",
    "env": {
        "TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 3000,
        "TTYD_STORY_KICK": "talk:kinopio_house_talk_evt", "TTYD_STORY_KICK_AFTER": "60",
        # (the text runs by itself, each page held 240 frames for the balloon's shot; the choice left to the script)
        "TTYD_AUTO_TEXT": "1", "TTYD_AUTO_TEXT_DELAY": "240", "TTYD_AUTO_CHOICE": "yado_06:p",
    },
    "input": [
        "wait 75", "wait 150", "shot balloon", "wait_choice 900", "wait 30", "shot choice",
        # (B picks the cancel row: its button's push as the window closes)
        "where windows", "press b", "wait 3", "shot choice_push", "wait 60", "end",
    ],
    "expect_shots": ["balloon", "choice", "choice_push"],
    "hue_check": {"balloon": [white("the speech balloon", [0.05, 0.05, 0.95, 0.4], 0.3)],
                  "choice": [white("the speech balloon", [0.05, 0.05, 0.95, 0.4], 0.3),
                             white("the choice window", [0.25, 0.4, 0.75, 0.65], 0.3)]},
}


MENU = {
    "desc": "Rogueport (gor_01): the Start menu, each of its tabs (Mario, Party, Gear, Badges, Journal, then "
            "Paper Cut's own beside them); the items' sort menu (Z) open; the Journal's Crystal Stars page (its sky, the "
            "help box's name plate and the name on it)",
    "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "70", "TTYD_PARTY": "1,2", "TTYD_EXIT_FRAMES": 5000},
    "input": [
        "wait_seq 2 3000", "press_until_control b 3000", "give 0x8A", "give 0x9A", "wait 60",
        "press_until_menu start 600", "wait 60", "shot menu_mario", "press right", "wait 30", "shot menu_party",
        "press right", "wait 30", "shot menu_gear", "press a", "wait 40", "shot menu_gear_items", "press z",
        "wait 60", "shot menu_sort", "press b", "wait 40", "press b", "wait 30", "press right", "wait 30", "shot menu_badges", "press right", "wait 30", "shot menu_journal",
        # the Journal's Crystal Stars page: the sky behind the stars and the help box's name plate with its name
        "press a", "wait 40", "press down", "wait 20", "press a", "wait 90", "shot journal_stones", "press b",
        "wait 40", "press b", "wait 30",
        "press right", "wait 30", "shot menu_tab6", "press right", "wait 30", "shot menu_tab7", "press right",
        "wait 30", "shot menu_tab8", "end",
    ],
    "expect_shots": ["menu_mario", "menu_gear_items", "menu_sort", "menu_journal", "journal_stones", "menu_tab6"],
}

SIGN = {
    "desc": "Rogueport (gor_01): the plaza's notice board read (its case kicked: TTYD_STORY_KICK case:), its sign window",
    "env": {
        "TTYD_MAP": "gor_01", "TTYD_STORY": "70", "TTYD_EXIT_FRAMES": 3000,
        "TTYD_STORY_KICK": "case:A_keizi_mae", "TTYD_STORY_KICK_AFTER": "120",
    },
    "input": ["wait_seq 2 3000", "wait 360", "shot sign", "where windows", "end"],
    "expect_shots": ["sign"],
}

SAVE = {
    "desc": "Rogueport (gor_01): the plaza's Save Block hit, its system window (the first hit's tutorial, then the "
            "question)",
    "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "70", "TTYD_EXIT_FRAMES": 4000},
    "input": [
        "wait_seq 2 3000", "press_until_control b 3000", "wait 30", "mobj_hit mobj_save", "wait 150",
        "shot save_1", "where windows", "press a", "wait 90", "shot save_2", "end",
    ],
    "expect_shots": ["save_1"],
}

TITLE = {
    "desc": "The title screen, its menu and the file select (its buttons: Erase Data, Copy Data, Back, Sound and "
            "Rumble Settings)",
    # (a fresh user folder has no save: the memory card's messages and its "create one?" come first, read and
    # answered by TTYD_AUTO_TEXT; the file select's still once no message is up)
    "env": {"TTYD_TITLE_MENU": 1, "TTYD_AUTO_TEXT": "1"},
    "input": ["wait 900", "shot title", "press start", "wait 120", "shot title_menu", "press a", "wait_seq 6 900",
              "wait 60", "dev until message none 1200", "wait 90", "dev until message none 600", "wait 30",
              "shot file_select", "end"],
    "expect_shots": ["title", "title_menu", "file_select"],
}


def worldmap(where, story, places, desc):
    """the Journal's world map (port/include/port/remake_worldmap.h) opened at story step `story` in room `where`:
    the map as it opens (Mario's place), then the cursor put on each of `places` (tubuDt's areas) in turn, each
    still taken once the game names that place; every wait an until"""
    steps = ["wait_seq 2 3000", "press_until_control b 3000", "press_until_menu start 600",
             "press_until_tab right 4 600", "press_until_journal_map a 600", "wait_journal_map - 600",
             "shot map_open"]
    for p in places:
        steps += [f"wait_journal_map {p} 600", f"shot map_{p}"]
    steps += ["where windows", "end"]
    return {
        "desc": f"The Journal's world map ({where}, story {story}): {desc}; the map as it opens, then the cursor "
                f"on {', '.join(places)} (off: the GameCube's map and dots; on: the remake's map and discs)",
        "env": {"TTYD_MAP": where, "TTYD_STORY": str(story), "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 8000},
        "input": steps,
        "expect_shots": ["map_open"] + [f"map_{p}" for p in places],
    }


# the Journal's world map at three story points (remake2d_map<chapter>_off|on)
WORLDMAP = {
    # chapter 1: Rogueport, the sewers, Petal Meadows, Petalburg (and the remake's Shhwonk Fortress); all sepia
    "map1": worldmap("nok_00", 33, ["gor", "tik", "hei", "nok"], "chapter 1, no Crystal Star yet: the sepia map"),
    # chapter 4: three Crystal Stars (Petal Meadows, Rogueport, the Great Tree and Glitzville in colour)
    "map4": worldmap("gor_01", 200, ["gor", "mri", "hou", "tou", "usu", "jin"],
                     "chapter 4, three Crystal Stars: their chapters in colour, the stars on the map"),
    # the last chapter: every place, all seven stars, the Door open over the Palace
    "map8": worldmap("gor_01", 400, ["las", "aji", "moo", "sin", "eki", "dou"],
                     "chapter 8: every place, the seven Crystal Stars, the Thousand-Year Door open"),
}
# the remake's own places (no place of the game's; on rows only): hovered, Paper Cut's own name and line. Some are
# keys (port/remake_names.h): their shots are named by their index instead
WORLDMAP_EXTRA = {"map1": ["#haf1c0d191db011af", "#haf1c0e191db01362"], "map4": ["tou2"], "map8": ["rsh", "#hcd36a69bc6b5e541"]}
# on: every picture of the map read from the set; off: the map not even looked for
WORLDMAP_ON_LOG = ["^\\[remake ui\\] world map: (\\d+) of \\1 pictures read$"]
WORLDMAP_OFF_LOG = ["\\[remake ui\\] world map: "]
TELOP = {
    "desc": "Petal Meadows (hei_00) first entered (story 22: its opening pan, rels/hei hei_00.c first_evt): the area "
            "name banner a second in, shown whole (its fade in over at 2 s, held 5 s)",
    "env": {"TTYD_MAP": "hei_00", "TTYD_STORY": "22", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 3000},
    "input": ["wait_seq 2 3000", "wait 210", "shot telop", "wait 60", "shot telop_2", "end"],
    "expect_shots": ["telop"],
}


# The action commands' own plates (remake_acplate_aurora.c): each command's bar as the remake's plate, the lights and
# signals in its holes. A battle with the Goombas (hei_00, battle 4), the commands done by the assist
# (ac_attack_assist 2: every press made, so each fills to its OK), three shots from the target's A: as the lights
# fill, at the OK, after. Mario's Hammer moves: the plain Hammer (3 lights; the ring's Hammer is right of Jump, its
# list's first row), Hammer Throw (4: the badge worn, $TTYD_BADGES, the list's second row), Super Hammer (6: the Super
# Hammer given, second row), Ultra Hammer (9: both given, third row). The partners' signal timings, on their turn
# after Mario's Jump: Vivian's Shade Fist (3 lights, a button: her first move), Flurrie's Dodgy Fog (2 lights, three
# stick directions: her fourth), Bobbery's Hold Fast (2 lights, three buttons: his third); partners at Ultra rank.
# The ON rows name the plate in the log ("[remake ac plate] NAME drawn"); the OFF rows must not. If a list's row
# order differs (hammer level, badges), the log's plate name says which move ran.
AC_COMMON_ENV = {"TTYD_MAP": "hei_00", "TTYD_STORY": "25", "TTYD_GOD": "1", "TTYD_AC_LOG": "1",
                 "TTYD_EXIT_FRAMES": 6000}
AC_SHOTS = ["ac_fill", "ac_ok", "ac_after"]


def ac_tail(first_wait, step):
    return [f"wait {first_wait}", "shot ac_fill", f"wait {step}", "shot ac_ok", f"wait {step}", "shot ac_after",
            "wait 60", "end"]


def ac_hammer(plate, lights, gives, badges, downs, fill_wait):
    env = dict(AC_COMMON_ENV, TTYD_PARTY="1")
    if badges:
        env["TTYD_BADGES"] = badges
    return {
        "desc": f"Action command plate {plate}: Mario's hammer move with {lights} lights (ac_stick_keep_left) in a "
                "battle with the Goombas (hei_00), done by the assist: as the lights fill, at the OK, after",
        "env": env,
        "settings": {"ac_attack_assist": 2},
        "input": ["wait 60"] + [f"give {g}" for g in gives] + [
            "maxfp 50", "battle 4", "wait_seq 4 1500", "wait_command mario 3000", "foe_hp 99", "wait 30",
            "press right", "wait 20", "press a", "wait 30"] + ["press down", "wait 12"] * downs + [
            "press a", "wait 40", "press a"] + ac_tail(fill_wait, 50),
        "expect_shots": list(AC_SHOTS),
        "plate": plate,
        "timeout": 600,
    }


def ac_partner(plate, who, party, downs, fill_wait):
    env = dict(AC_COMMON_ENV, TTYD_PARTY=party)
    return {
        "desc": f"Action command plate {plate}: {who} (ac_signal_timing) in a battle with the Goombas (hei_00), on "
                "the partner's turn after Mario's Jump, done by the assist: as the lights fill, at the signals, after",
        "env": env,
        "settings": {"ac_attack_assist": 2},
        "input": [
            "wait 60", "rank 2", "maxfp 50", "battle 4", "wait_seq 4 1500", "wait_command mario 3000", "foe_hp 99",
            "wait 30", "press a", "wait 30", "press a", "wait 30", "press a",
            "wait_command partner 3000", "wait 30", "press a", "wait 30"] + ["press down", "wait 12"] * downs + [
            "press a", "wait 40", "press a"] + ac_tail(fill_wait, 60),
        "expect_shots": list(AC_SHOTS),
        "plate": plate,
        "timeout": 600,
    }


AC_ROWS = {
    "ham3": ac_hammer("ac_ham3", 3, [], None, 0, 90),
    "ham4": ac_hammer("ac_ham4", 4, [], "0xF9", 1, 100),
    "ham6": ac_hammer("ac_ham6", 6, ["0xA"], None, 1, 100),
    "ham9": ac_hammer("ac_ham9", 9, ["0xA", "0xB"], None, 2, 90),
    "vva1": ac_partner("ac_vva1", "Vivian's Shade Fist", "6,1", 0, 110),
    "clda4": ac_partner("ac_clda4", "Flurrie's Dodgy Fog", "5,1", 3, 110),
    "bomb3": ac_partner("ac_bomb3", "Bobbery's Hold Fast", "3,1", 2, 110),
}


def ac_row(base, on):
    d = view("ac", on, {k: v for k, v in base.items() if k != "plate"})
    seen = r"^\[remake ac plate\] " + base["plate"] + " drawn$"
    if on:
        d["log_must"] = d["log_must"] + [seen]
    else:
        d["log_must_not"] = d["log_must_not"] + [r"\[remake ac plate\]"]
    d["log_must"] = d["log_must"] + [r"^\[ac\] command (3|18) of unit kind"]
    return d


# The UI pop-up effects in the remake's motion (port/src/common/remake_fx_<effect>_pc.c), each with its own log line
# on the ON rows ("[remake fx] NAME: ..."), none on the OFF rows. effNice: the action command ratings (Mario's Jump on
# a Goomba in hei_00, both stomps made by the assist: Nice, then Good), a clip from the jump's A to after the second
# rating, and stills along it.
FX_ROWS = {
    "nice": {
        "desc": "Action command ratings (eff_nice.c: Nice, Good) on Mario's Jump in a battle with the Goombas "
                "(hei_00), both stomps made by the assist: a clip through both ratings and stills along it",
        "env": dict(AC_COMMON_ENV, TTYD_PARTY="1"),
        "settings": {"ac_attack_assist": 2},
        "input": [
            "wait 60", "battle 4", "wait_seq 4 1500", "wait_command mario 3000", "foe_hp 99", "wait 30",
            "press a", "wait 30", "press a", "wait 30", "press a", "shot jump", "wait 40", "shot nice_a", "wait 15",
            "shot nice_b", "wait 15", "shot nice_c", "wait 30", "shot nice_d", "wait 60", "shot nice_e", "wait 60",
            "end",
        ],
        "expect_shots": ["jump", "nice_a", "nice_b", "nice_c", "nice_d", "nice_e"],
        "clip": {"from": "@jump", "to": "@nice_e", "step": 2},
        "fx": "nice",
        # (ON: the word drawn too, its pose past frame 0 and its scale above nothing; the motion's line alone passed
        # while nothing showed)
        "log_must_on": [r"^\[remake fx\] nice: drawn \(frame [1-9]\d*, scale (0\.(0[5-9]|[1-9]\d)|[1-9]\.\d\d)\)$"],
        "timeout": 600,
    },
}


def fx_spawn(fx, desc, steps):
    """a pop-up spawned by the input script's `fx` (as its game callers do) in Rogueport (gor_01), Mario standing:
    steps a list of (`fx ...` line, [(wait, shot name), ...]); a clip from the first shot to the last"""
    inp = ["wait_seq 2 3000", "press_until_control b 3000", "wait 60"]
    shots = []
    for line, waits in steps:
        inp.append(line)
        for w, name in waits:
            inp += [f"wait {w}", f"shot {name}"]
            shots.append(name)
    inp += ["wait 30", "end"]
    return {
        "desc": desc + ", spawned by the input script's fx in Rogueport (gor_01) as the game's callers spawn it",
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "24", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 6000},
        "input": inp,
        "expect_shots": shots,
        "clip": {"from": "@" + shots[0], "to": "@" + shots[-1], "step": 2},
        "log_must": [r"^\[input\] fx \S+ \d+: spawned$"],
        "fx": fx,
        "timeout": 600,
    }


FX_ROWS["minigame"] = fx_spawn("minigame", "The mini-game banners (eff_minigame.c): the 3-2-1 count and START, FINISH, "
                                           "the retire banner", [
    ("fx minigame 0", [(10, "count_3"), (60, "count_2"), (60, "count_1"), (75, "start"), (60, "start_out")]),
    ("fx minigame 1", [(20, "finish_in"), (60, "finish"), (160, "finish_out")]),
    ("fx minigame 2", [(20, "retire_in"), (60, "retire"), (90, "retire_out")]),
])
FX_ROWS["bingo"] = fx_spawn("bingo", "The bingo banner (eff_break.c, BINGO! over the battle's break slot)", [
    ("fx break 0 1 240", [(8, "bingo_drop"), (12, "bingo_bounce"), (40, "bingo"), (300, "bingo_out"),
                          (30, "bingo_gone")]),
])
FX_ROWS["pointget"] = fx_spawn("pointget", "The Star Points banner (eff_pointget.c, at a battle's end: 15 points)", [
    ("fx pointget 0 15 120", [(10, "sp_in"), (25, "sp_rest"), (100, "sp_held"), (45, "sp_out"), (20, "sp_gone")]),
])
FX_ROWS["updown"] = fx_spawn("updown", "The battle's stat change numbers (eff_updown.c: an attack's +2, then a defense's "
                                       "-1) over Mario", [
    ("fx updown 0 2 90", [(4, "up_in"), (12, "up"), (70, "up_fold"), (20, "up_gone")]),
    ("fx updown 1 -1 90", [(4, "down_in"), (12, "down"), (70, "down_fold")]),
])
FX_ROWS["stageclear"] = fx_spawn("stageclear", "The stage clear banner (eff_stageclear.c type 10: END OF CHAPTER, as the "
                                               "chapters' ends spawn it; it stays until its owner removes it)", [
    ("fx stageclear 10", [(4, "clear_in"), (8, "clear_drop"), (20, "clear_wobble"), (60, "clear"),
                          (120, "clear_held")]),
])
FX_ROWS["stylish"] = fx_spawn("stylish", "The Stylish! word (eff_nice.c type 7, as a Stylish move's caller spawns it)", [
    ("fx nice 7", [(10, "sty_in"), (20, "sty_pop"), (60, "sty"), (45, "sty_out"), (15, "sty_gone")]),
])
# (ON: the word drawn too, at a visible size)
FX_ROWS["stylish"]["log_must_on"] = [r"^\[remake fx\] stylish: drawn \(scale \d\.\d\d x \d\.\d\d\)$"]
FX_ROWS["levelup"] = fx_spawn("levelup", "The LEVEL UP! banner (eff_levelup.c, as the battle's end spawns it: held 60)", [
    ("fx levelup 0 1 60", [(20, "lvup_in"), (30, "lvup_slide"), (50, "lvup"), (40, "lvup_out"), (25, "lvup_gone")]),
])
# (ON: the letters reached their draw: the remake's Levelup_Line set had hidden them, ON and OFF)
FX_ROWS["levelup"]["log_must_on"] = [r"^\[remake fx\] levelup: drawn$"]


def fx_row(base, on):
    d = view("fx", on, {k: v for k, v in base.items() if k not in ("fx", "log_must_on")})
    seen = r"^\[remake fx\] " + base["fx"] + ": "
    if on:
        d["log_must"] = d["log_must"] + [seen] + base.get("log_must_on", [])
    else:
        d["log_must_not"] = d["log_must_not"] + [r"\[remake fx\] " + base["fx"] + ": "]
    return d


def battle_gc():
    # the fully-off GameCube twin: the _off rows keep hud/battle/tattle at 1 (nothing without icons, but no clean
    # A/B); every texture_remake_* 0, and the field's status bar first
    d = view("battle", False, BATTLE)
    d["desc"] = ("Remake 2D art fully OFF, the true GameCube twin of remake2d_battle_on: every texture_remake_* "
                 "setting 0 (icons, ui, hud, battle, tattle; remake2d_*_off keep hud/battle/tattle at 1, which do "
                 "nothing without icons but are not a clean A/B). Petal Meadows (hei_01): the field HUD, battle 0 "
                 "with Goombella: the battle menu, Goombella's Tattle card, the next turn's menu over the sleeping "
                 "enemies; won, the Journal's list and its Tattle Log page")
    d["settings"].update({"texture_remake_hud": 0, "texture_remake_battle": 0, "texture_remake_tattle": 0})
    at = d["input"].index("press_until_control b 1500") + 2
    d["input"][at:at] = ["shot field_hud"]
    d["expect_shots"] = ["field_hud"] + d["expect_shots"]
    d["groups"] = ["remake_2d", "remake_2d_gc"]
    return d


def scenarios():
    out = [("remake2d_prepare", prepare())]
    # (the JP rows' own prepared folder, from the JP disc: user_from finds a folder by the row's own version, and the
    # JP name entry rows, remake2d_nameent_jp_*, are JP only)
    jp = prepare()
    jp["desc"] = "JP disc: " + jp["desc"]
    jp["versions"] = ["jp"]
    jp["library"] = ["jp"]
    jp["groups"] = ["remake_2d", "remake_2d_jp"]
    out.append(("remake2d_prepare_jp", jp))
    for name, base in (("field", FIELD), ("battle", BATTLE), ("battlelist", BATTLE_LIST), ("menu", MENU),
                       ("shop", SHOP), ("inn", INN),
                       ("title", TITLE), ("sign", SIGN), ("save", SAVE), ("telop", TELOP)):
        for on in (False, True):
            out.append((f"remake2d_{name}_{'on' if on else 'off'}", view(name, on, base)))
    out.append(("remake2d_battle_gc", battle_gc()))
    for name, base in AC_ROWS.items():
        for on in (False, True):
            out.append((f"remake2d_ac_{name}_{'on' if on else 'off'}", ac_row(base, on)))
    for name, base in FX_ROWS.items():
        for on in (False, True):
            out.append((f"remake2d_fx_{name}_{'on' if on else 'off'}", fx_row(base, on)))
    for name, base in WORLDMAP.items():
        for on in (False, True):
            d = view(name, on, base)
            if on:
                d["log_must"] = d["log_must"] + WORLDMAP_ON_LOG
                at = d["input"].index("where windows")
                for i, p in enumerate(WORLDMAP_EXTRA.get(name, [])):
                    shot = f"map_extra{i + 1}" if p.startswith("#h") else f"map_{p}"
                    d["input"][at:at] = [f"wait_journal_map {p} 600", f"shot {shot}"]
                    at += 2
                    d["expect_shots"].append(shot)
            else:
                d["log_must_not"] = d["log_must_not"] + WORLDMAP_OFF_LOG
            out.append((f"remake2d_{name}_{'on' if on else 'off'}", d))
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
