# Writes the grad-d rows (tests/port/testpass/grad_special_*, grad_remake_vivian_*, grad_rawk_hawk_locker_*): python tools/port/gen_grad_d.py tests/port/testpass
import json, os, sys
OUT = sys.argv[1]


def w(name, d):
    with open(os.path.join(OUT, name + ".json"), "w", newline="\n") as f:
        json.dump(d, f, indent=1)
        f.write("\n")


def press_seq(keys, n=1, gap=20):
    r = []
    for _ in range(n):
        r += ["press " + keys, "wait %d" % gap]
    return r


# the Journal's Special places list, as a player gets there (Start, Journal, its map, X)
def to_list(shot):
    return (["press_until_menu start 600", "dev expect menu open", "wait 60"]
            + press_seq("right", 4)
            + ["press a", "wait 40", "press a", "wait_journal_map - 600", "press x", "wait 60", "shot " + shot])


def pick(prefix, down):
    return press_seq("down", down) + ["shot %s_picked" % prefix, "press a"]


def back_by_journal(tag):
    # a Mario place: the list's first row is the way back
    return (to_list(tag + "_back_list") + ["press a", "wait_map gor_01 1800", "expect control 900", "wait 60", "where"])


def menu_open_close():
    return ["press_until_menu start 600", "wait 60", "press b", "wait 40", "shot menu_closed"]


SETTINGS = {"background_input": 1, "window_w": 1280, "window_h": 720, "widescreen": 1, "fast_travel": 1}
SPECIAL_KEYS = ["special_bowser", "special_more", "special_peach"]
FAILS = ["\\[input\\] FAIL", "OSPanic", "font: no glyph for", "\\*\\*\\* crash"]


def special_row(feature, variant, desc, labs, keys_on, input_, must, must_not, shots, frames=9000, extra=None, timeout=900):
    env = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
           "TTYD_EXIT_FRAMES": frames, "TTYD_LABS": labs}
    st = dict(SETTINGS)
    # (the three lists are on by default since they graduated: each row has only its own on)
    st.update({k: 0 for k in SPECIAL_KEYS})
    for k in keys_on:
        st[k] = 1
    if extra:
        st.update(extra)
    w("grad_%s_%s" % (feature, variant), {
        "desc": desc,
        "groups": ["grad_d", "grad_" + feature, "grad_d_" + variant],
        "versions": ["us"], "new": True, "env": env, "settings": st,
        "input": ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start"] + input_ + ["shot clip_end", "end"],
        "timeout": timeout,
        "expect_shots": ["clip_start"] + shots + ["clip_end"],
        "log_must": must + ["^\\[input\\] end$"],
        "log_must_not": must_not + FAILS,
    })


AS_BEFORE = ["^\\[special\\] file as before: words yes lsw \\S+ pouch yes dead yes",
             "^\\[special\\] home: save words as before the visit"]
BAD = ["save words DIFFER", "file as before: .*NO", "\\[special\\] refused", "\\[special\\] dropped"]
HOME = "^\\[input\\] where: map 'gor_01', .*story 405, sequence 2, control 1, .*partner 1 \\(Goombella\\)"

# ================= special_bowser =================
BOWSER = ("Bowser's places in Special places (special_bowser, its setting on, the other two lists off), played as a player reaches them: "
          "after the ending (story 405), Start, the Journal, its map, X for the Special places; the list shows Mario's house, Bowser's Castle and his three stages")
special_row(
    "special_bowser", "en",
    BOWSER + ". Down once to Bowser's Castle and A: the plaza gives way to the castle hall, Bowser with control; a short walk; the hall has no pause, so the way back is the Journal's "
    "(the test's `special -1`: the far door has no fixed walk); home with the story and the file as before, Mario and Goombella again. Then Bowser's stage 1 (down twice): in the stage Start opens Bowser's pause and {X} leaves, home again. "
    "Variant en: English, 16:9, a controller",
    "special_bowser", ["special_bowser"],
    to_list("special_places") + pick("castle", 1)
    + ["wait_map kpa_01 1800", "expect control 900", "wait 120", "where", "shot castle_arrived",
       "stick 127 0 90", "wait 10", "where", "shot castle_walked",
       "special -1", "wait_map gor_01 1800", "expect control 900", "wait 90", "where", "shot castle_home"]
    + to_list("special_places_2") + pick("stage1", 2)
    + ["wait_map kpa_02 1800", "expect control 900", "wait 120", "where", "shot stage1_arrived",
       "stick 127 0 90", "wait 10", "shot stage1_walked",
       "press start", "wait 40", "shot stage1_pause", "press x", "wait_map gor_01 1800", "expect control 900", "wait 120", "where", "shot stage1_home"],
    ["^\\[special\\] list: 5 rows", "^\\[special\\] trip: Bowser's Castle \\(kpa_01 \\), back to gor_01 ",
     "^\\[input\\] where: map 'kpa_01'.*story 405, sequence 2, control 1,.*pose KPA",
     "^\\[special\\] trip: Bowser's stage 1 \\(kpa_02 \\), back to gor_01 ",
     "^\\[input\\] where: map 'kpa_02'.*story 405, sequence 2, control 1,.*pose KPA",
     "^\\[special\\] Mario again", HOME] + AS_BEFORE,
    BAD, ["special_places", "castle_picked", "castle_arrived", "castle_walked", "castle_home", "special_places_2", "stage1_picked", "stage1_arrived",
          "stage1_walked", "stage1_pause", "stage1_home"],
    frames=12000)
special_row(
    "special_bowser", "off",
    BOWSER + ". Variant off: its setting off (and the other two lists'): the list has Mario's house only, Down stays on it and no trip to Bowser's places starts",
    "special_bowser", [],
    to_list("special_places") + press_seq("down", 2) + ["shot still_one_row"],
    ["^\\[special\\] list: 1 rows"], ["\\[special\\] trip: Bowser", "\\[special\\] asked: Bowser"],
    ["special_places", "still_one_row"], frames=4000, timeout=300)
special_row(
    "special_bowser", "transitions",
    "Bowser's places in Special places (special_bowser on), through its transitions with Autosave on: the castle visited and left (the file as before, Mario and Goombella back), the Start menu opened and closed in the plaza, "
    "then stage 3 and its pause's {X}; no autosave in any of Bowser's rooms; the story's value 405 and every save word as before after each visit",
    "special_bowser", ["special_bowser"],
    to_list("list_1") + pick("castle", 1)
    + ["wait_map kpa_01 1800", "expect control 900", "wait 120", "where", "special -1", "wait_map gor_01 1800", "expect control 900", "wait 120", "where", "shot home_1"]
    + menu_open_close()
    + to_list("list_2") + pick("stage3", 4)
    + ["wait_map kpa_05 1800", "expect control 900", "wait 120", "where", "press start", "wait 40", "press x", "wait_map gor_01 1800", "expect control 900", "wait 120", "where", "shot home_2"],
    ["^\\[special\\] trip: Bowser's Castle ", "^\\[special\\] trip: Bowser's stage 3 ", "^\\[special\\] Mario again", HOME] + AS_BEFORE,
    BAD + ["^\\[autosave\\] file \\d+ saved in kpa_"],
    ["list_1", "castle_picked", "home_1", "menu_closed", "list_2", "stage3_picked", "home_2"], frames=14000, extra={"autosave": 1})

# ================= special_peach =================
PEACH = ("Peach's rooms in Special places (special_peach, its setting on, the other two lists off), played as a player reaches them: "
         "after the ending (story 405), Start, the Journal, its map, X for the Special places; the list shows Mario's house and Peach's five rooms")
special_row(
    "special_peach", "en",
    PEACH + ". Down once to Peach's room and A: the plaza gives way to aji_16, Peach herself (no partner) with control and a notice (\"the door to the corridor leads back\"); a short walk; "
    "she walks to the east door (e_bero) and out: home with the story and the file as before, Mario and Goombella again. Variant en: English, 16:9, a controller",
    "special_peach", ["special_peach"],
    to_list("special_places") + pick("peach_room", 1)
    + ["wait_map aji_16 1800", "expect control 900", "wait 120", "where", "shot arrived",
       "stick -100 0 60", "wait 10", "where", "shot walked",
       "walk_to e_bero 900", "wait_map gor_01 1800", "expect control 900", "wait 120", "where", "shot home"],
    # (no "playing as Peach": aji_16 at its stage makes her Peach itself; the where's pose P_ says she is)
    ["^\\[special\\] list: 6 rows", "^\\[special\\] trip: Peach's room \\(aji_16 e_bero\\), back to gor_01 ",
     "^\\[input\\] where: map 'aji_16'.*partner 0 \\(none\\).*pose P_", "^\\[special\\] Mario again", HOME] + AS_BEFORE,
    BAD, ["special_places", "peach_room_picked", "arrived", "walked", "home"], frames=12000)
special_row(
    "special_peach", "off",
    PEACH + ". Variant off: its setting off (and the other two lists'): the list has Mario's house only and no trip to Peach's rooms starts",
    "special_peach", [],
    to_list("special_places") + press_seq("down", 2) + ["shot still_one_row"],
    ["^\\[special\\] list: 1 rows"], ["\\[special\\] trip: Peach", "\\[special\\] asked: Peach"],
    ["special_places", "still_one_row"], frames=4000, timeout=300)
special_row(
    "special_peach", "transitions",
    "Peach's rooms in Special places (special_peach on), through its transitions with Autosave on: Peach's room left by its east door (a map change out of the place goes home), the Start menu opened and closed in the plaza, "
    "then the X-Nauts' lab (another of her rooms, from the list again) left by its s_bero door; Peach and the no-partner rule on each visit, Mario and Goombella back after each, the file as before, no autosave in any aji_ room",
    "special_peach", ["special_peach"],
    to_list("list_1") + pick("peach_room", 1)
    + ["wait_map aji_16 1800", "expect control 900", "wait 120", "where", "walk_to e_bero 900", "wait_map gor_01 1800", "expect control 900", "wait 120", "where", "shot home_1"]
    + menu_open_close()
    + to_list("list_2") + pick("lab", 4)
    + ["wait_map aji_06 1800", "expect control 900", "wait 120", "where", "shot lab", "walk_to s_bero 900", "wait_map gor_01 1800", "expect control 900", "wait 120", "where", "shot home_2"],
    ["^\\[special\\] trip: Peach's room ", "^\\[special\\] trip: The X-Nauts' lab ", "^\\[special\\] playing as Peach", "^\\[special\\] Mario again", HOME] + AS_BEFORE,
    BAD + ["^\\[autosave\\] file \\d+ saved in aji_"],
    ["list_1", "peach_room_picked", "home_1", "menu_closed", "list_2", "lab_picked", "lab", "home_2"], frames=14000, extra={"autosave": 1})

# ================= special_more =================
MORE = ("More places in Special places (special_more, its setting on, the other two lists off), played as a player reaches them: "
        "after the ending (story 405), Start, the Journal, its map, X for the Special places; the list shows Mario's house and the story's own rooms (Riverside Station, the scenes, the ship, the train, the ending)")
special_row(
    "special_more", "en",
    MORE + ". Down once to Riverside Station and A: Mario and Goombella in hom_00 with control; a short walk; then Start, the Journal, its map, X: the list's first row is \"Back to where you came from\", A: home in the plaza "
    "with the file as before. Then The Excess Express: morning (down 17 rows) the same way. Variant en: English, 16:9, a controller",
    "special_more", ["special_more"],
    to_list("special_places") + pick("riverside", 1)
    + ["wait_map hom_00 1800", "expect control 900", "wait 120", "where", "shot riverside_arrived",
       "stick 100 0 50", "wait 20", "stick -100 0 90", "wait 20", "where", "shot riverside_walked"]
    + back_by_journal("riverside") + ["shot riverside_home"]
    + to_list("special_places_2") + pick("train", 17)
    + ["wait_map rsh_02_a 1800", "expect control 900", "wait 120", "where", "shot train_arrived",
       "stick 100 0 50", "wait 20", "stick -100 0 90", "wait 20", "shot train_walked"]
    + back_by_journal("train") + ["shot train_home"],
    ["^\\[special\\] list: \\d\\d rows", "^\\[special\\] trip: Riverside Station \\(hom_00 n_bero_2\\), back to gor_01 ",
     "^\\[input\\] where: map 'hom_00', .*story 405, sequence 2, control 1,",
     "^\\[special\\] trip: The Excess Express: morning \\(rsh_02_a \\), back to gor_01 ",
     "^\\[input\\] where: map 'rsh_02_a', .*sequence 2, control 1,",
     "^\\[special\\] back asked: gor_01 ", HOME] + AS_BEFORE,
    BAD, ["special_places", "riverside_picked", "riverside_arrived", "riverside_walked", "riverside_back_list", "riverside_home", "special_places_2",
          "train_picked", "train_arrived", "train_walked", "train_back_list", "train_home"],
    frames=16000)
special_row(
    "special_more", "off",
    MORE + ". Variant off: its setting off (and the other two lists'): the list has Mario's house only and no trip to the story's rooms starts",
    "special_more", [],
    to_list("special_places") + press_seq("down", 2) + ["shot still_one_row"],
    ["^\\[special\\] list: 1 rows"], ["\\[special\\] trip: Riverside", "\\[special\\] asked: Riverside"],
    ["special_places", "still_one_row"], frames=4000, timeout=300)
special_row(
    "special_more", "transitions",
    "More places in Special places (special_more on), through its transitions with Autosave on: Riverside Station (hom_00), its Save Block answered yes writes nothing (\"On a visit: nothing is saved\"), the Journal's way back, "
    "the Start menu opened and closed in the plaza, then The cannon to the Moon's scene (a scene row: no partner along); no autosave in any of the visited rooms, the file as before after the first visit, Mario and Goombella back",
    "special_more", ["special_more"],
    to_list("list_1") + pick("riverside", 1)
    + ["wait_map hom_00 1800", "expect control 900", "wait 300", "where", "mobj_hit mobj_save", "wait 600", "shot save_block", "where"]
    + back_by_journal("riverside") + ["shot home_1"]
    + menu_open_close()
    + to_list("list_2") + pick("moon", 10)
    + ["wait_map moo_03 2400", "wait 360", "shot moon_scene", "where"],
    ["^\\[special\\] trip: Riverside Station ", "^\\[special\\] save refused: on a visit, nothing written", "^\\[special\\] trip: The cannon to the Moon ", HOME] + AS_BEFORE,
    BAD + ["^\\[autosave\\] file \\d+ saved in (hom_|eki_|moo_)"],
    ["list_1", "riverside_picked", "save_block", "riverside_back_list", "home_1", "menu_closed", "list_2", "moon_picked", "moon_scene"], frames=16000, extra={"autosave": 1})

# ================= remake_vivian =================
VIV_ENV = {"TTYD_REMAKE_MUSIC_DIR": "{remakedir}", "TTYD_AUTO_TEXT": "1"}
TATTLE_LIST = sum([["press r", "wait 15"] for _ in range(8)], [])
w("grad_remake_vivian_en", {
    "desc": "Vivian's lines as in the remake (Experimental remake_vivian; remake_vivian_lines on, the tester's own remake linked: {remakedir}; GitHub #99), played end to end in English on a 16:9 controller: "
            "Boggly Woods (story 84), the Shadow Sirens' first meeting in the remake's lines, page by page; the fight with Goombella's Tattle in the remake's words; after it the Start menu, the Journal's Tattle Log entry "
            "for Vivian and the Party tab's description of her, each the remake's own lines laid out in the game's boxes (no line past a box; the X button's picture in the party text). Judge the stills against the remake's English text",
    "groups": ["grad_d", "grad_remake_vivian", "grad_d_en", "remake_look"], "versions": ["us"], "new": True,
    "env": dict(VIV_ENV, TTYD_MAP="win_00", TTYD_STORY="84", TTYD_PARTY="1,2", TTYD_AUTO_TEXT_DELAY="120", TTYD_AUTO_BATTLE="1", TTYD_AUTO_TATTLE="1",
                TTYD_GOD="1", TTYD_GOD_POWER="2", TTYD_MESSAGE_LOG_PRINT="1", TTYD_TEXT_FIT="{out}/fit.txt", TTYD_EXIT_FRAMES=40000),
    "settings": dict(SETTINGS, remake_vivian_lines=1),
    "input": (["wait_seq 2 3000", "press_until_control a 3000", "walk_to -340 -10 1800", "wait 2750"]
              + sum([["wait 130", "shot line_%02d" % i] for i in range(1, 11)], [])
              + ["press_until_story a 85 20000", "press_until_control a 3000", "wait 30", "shot after_fight",
                 "press_until_menu start 600", "wait 60", "press_until_tab right 4", "press a", "wait_tab journal",
                 "press_until_log down tattle 300", "press a", "wait 40"]
              + TATTLE_LIST
              + ["press right", "wait 15", "press down", "wait 15", "press down", "wait 20", "shot tattle_list", "press a", "wait 60", "shot vivian_entry",
                 "press b", "wait 30", "press b", "wait 30", "press b", "wait 30", "press b", "wait 30",
                 "press_until_menu start 600", "wait 60", "press right", "wait 30", "shot party_tab", "press a", "wait 40", "shot party_vivian",
                 "press b", "wait 30", "end"]),
    "timeout": 1500,
    "expect_shots": ["line_%02d" % i for i in range(1, 11)] + ["after_fight", "tattle_list", "vivian_entry", "party_tab", "party_vivian"],
    "log_must": ["\\[vivian\\] 15 texts from the remake \\(#h8530e5db004c5d3d\\)", "^\\[input\\] end$"],
    "log_must_not": ["\\[message log\\] .*PLUG-UGLY", "\\[message log\\] .*Beauties", "\\[vivian\\] the remake has no usable", "\\[msg\\] missing"] + FAILS,
})
w("grad_remake_vivian_off", {
    "desc": "Vivian's lines as in the remake (Experimental remake_vivian) with its setting off (the default) and the tester's own remake linked all the same ({remakedir}): the Shadow Sirens' first meeting in Boggly Woods and the fight "
            "with Goombella's Tattle read the disc's own US lines (PLUG-UGLY, Shadow Beauties) and no text of the remake is set",
    "groups": ["grad_d", "grad_remake_vivian", "grad_d_off", "remake_look"], "versions": ["us"], "new": True,
    "env": dict(VIV_ENV, TTYD_MAP="win_00", TTYD_STORY="84", TTYD_PARTY="1,2", TTYD_AUTO_BATTLE="1", TTYD_AUTO_TATTLE="1", TTYD_GOD="1", TTYD_GOD_POWER="2",
                TTYD_MESSAGE_LOG_PRINT="1", TTYD_EXIT_FRAMES=30000),
    "settings": dict(SETTINGS, remake_vivian_lines=0),
    "input": ["wait_seq 2 3000", "press_until_control a 3000", "walk_to -340 -10 1800", "wait 120", "shot sirens_meet",
              "press_until_story a 85 20000", "wait 60", "shot clip_end", "end"],
    "timeout": 900, "expect_shots": ["sirens_meet", "clip_end"],
    "log_must": ["\\[message log\\] .*PLUG-UGLY", "\\[message log\\] .*Beauties", "^\\[input\\] end$"],
    "log_must_not": ["\\[vivian\\] \\d+ texts from the remake"] + FAILS,
})
CLOSE_SETTINGS = ["back", "wait 30", "back", "wait 30", "back", "wait 30", "back", "wait 60"]
OPEN_PARTY = ["press_until_menu start 600", "wait 60", "press right", "wait 30", "press a", "wait 40"]
TOGGLE = ["press_until_menu start 600", "wait 60", "press_until_tab right settings 600", "wait 20", "press a", "wait 40"]
w("grad_remake_vivian_transitions", {
    "desc": "Vivian's lines as in the remake (Experimental remake_vivian), through its transitions on a fresh user folder with the tester's own remake linked ({remakedir}): the Start menu's Settings, Graphics, Remake look row off; "
            "A turns it on (the remake's lines set: log) and the Party tab's description of Vivian is the remake's; the menu closed and opened again; the row turned off (the disc's text again) and the Party tab shows the disc's own line; "
            "then on again, a room change, and the Party tab once more. Judge the three party stills against each other",
    "groups": ["grad_d", "grad_remake_vivian", "grad_d_transitions", "remake_look", "menus"], "versions": ["us"], "new": True,
    "env": dict(VIV_ENV, TTYD_MAP="gor_01", TTYD_STORY="405", TTYD_PARTY="6,1", TTYD_EXIT_FRAMES=9000,
                TTYD_PAUSE_ROW="Graphics/Remake look and HD/Vivian's lines as in the remake"),
    "settings": {k: v for k, v in SETTINGS.items() if k != "fast_travel"},
    "input": (["wait_seq 2 3000", "press_until_control b 3000", "wait 60"] + TOGGLE + ["shot row_off", "press a", "wait 40", "shot row_on"] + CLOSE_SETTINGS
              + OPEN_PARTY + ["shot party_on", "press b", "wait 30", "press_until_control b 900"]
              + TOGGLE + ["press a", "wait 40", "shot row_off_again"] + CLOSE_SETTINGS
              + OPEN_PARTY + ["shot party_off", "press b", "wait 30", "press_until_control b 900"]
              + TOGGLE + ["press a", "wait 40"] + CLOSE_SETTINGS
              + ["practice warp gor_00", "wait_map gor_00 1200", "wait 120"]
              + OPEN_PARTY + ["shot party_on_after_room", "press b", "wait 30", "end"]),
    "timeout": 600,
    "expect_shots": ["row_off", "row_on", "party_on", "row_off_again", "party_off", "party_on_after_room"],
    "log_must": ["^\\[vivian\\] 15 texts from the remake", "^\\[input\\] end$"],
    "log_must_not": ["\\[vivian\\] the remake has no usable"] + FAILS,
})

# ================= rawk_hawk_locker =================
def hawk(variant, desc, start, on, input_, must, must_not, shots, frames=9000):
    env = {"TTYD_EXIT_FRAMES": frames, "TTYD_AUTO_TEXT": "1", "TTYD_MESSAGE_LOG_PRINT": "1"}
    w("grad_rawk_hawk_locker_" + variant, {
        "desc": desc, "groups": ["grad_d", "grad_rawk_hawk_locker", "grad_d_" + variant, "t_postgame"],
        "versions": ["us"], "new": True, "env": env,
        "settings": dict(SETTINGS, pg_rawk_hawk=1 if on else 0),
        "start": start, "input": ["until still 1200", "wait 20", "shot clip_start"] + input_ + ["shot clip_end", "end"],
        "timeout": 400, "expect_shots": ["clip_start"] + shots + ["clip_end"],
        "log_must": must + ["^\\[input\\] end$"],
        "log_must_not": must_not + FAILS,
    })


SHOWS = ("What it shows: Rawk Hawk, the old champion, standing in the Glitz Pit's major-league locker room (tou_08) once chapter 3 is over (Mario the champion), on the east side clear of the fighters, the door and the bed; "
         "A at him is a talk with a line of Paper Cut's own: \"Well, well, if it ain't the new champ...\" until the ending, \"Yo, champ! Heard you saved the whole world...\" after it. He is not at the ending's own scene there, in the Glitz Pit career, "
         "a mode's run, or as Bowser or Peach. No log or Journal entry is made")
hawk("en", "Rawk Hawk in the locker room (Experimental rawk_hawk_locker; its setting on, After-the-story touches), after the ending (story 405), played as a player meets him: Mario in the major-league locker room (tou_08), Rawk Hawk by the lockers, "
     "Mario walks up and A: his after-the-ending line page by page, control back. " + SHOWS + ". Variant en: English, 16:9, a controller",
     "tou_08.s405.p1-2-3", True,
     ["where npcs", "shot room", "where hits a_b_H", "walk_to npc pg_rawk_hawk", "until still 600", "wait 10", "shot beside_him", "press a", "wait 90", "shot talk_1", "press a", "wait 60", "shot talk_2",
      "press a", "wait 60", "expect control 600", "where", "shot control_back"],
     ["^\\[postgame\\] pg_rawk_hawk set in tou_08", "\\[worldnpc\\] pg_rawk_hawk in tou_08 at .*: clear", "\\[message log\\] .*Yo, champ",
      "^\\[input\\] where: map 'tou_08', .*story 405, sequence 2, control 1,"],
     ["\\[worldnpc\\] OVERLAP pg_rawk_hawk"], ["room", "beside_him", "talk_1", "talk_2", "control_back"])
hawk("champ_en", "Rawk Hawk in the locker room (rawk_hawk_locker on), the stretch after chapter 3 before the ending (story 200): Mario talks to him and has his champion line (the new champ, the belt back), the story's value untouched. "
     + SHOWS + ". Variant champ_en: English, 16:9, a controller",
     "tou_08.s200.p1-2-3", True,
     ["where npcs", "shot room", "walk_to npc pg_rawk_hawk", "until still 600", "wait 10", "press a", "wait 90", "shot talk_1", "press a", "wait 60", "shot talk_2", "press a", "wait 60", "expect control 600", "where"],
     ["^\\[postgame\\] pg_rawk_hawk set in tou_08", "\\[message log\\] .*new champ", "^\\[input\\] where: map 'tou_08', .*story 200, sequence 2, control 1,"],
     ["\\[worldnpc\\] OVERLAP pg_rawk_hawk", "\\[message log\\] .*saved the whole world"], ["room", "talk_1", "talk_2"])
hawk("off", "Rawk Hawk in the locker room, off (the setting's default): after the ending in the major-league locker room (tou_08) nobody is added; Mario walks to where he would stand, A talks to nothing, control stays. Variant off",
     "tou_08.s405.p1-2-3", False,
     ["where npcs", "shot room", "goto 190 0 45", "until still 600", "wait 10", "press a", "wait 60", "where", "shot nobody_there"],
     ["^\\[input\\] where: map 'tou_08', .*story 405, sequence 2, control 1,"],
     ["^\\[postgame\\] pg_rawk_hawk set in tou_08", "\\[message log\\] .*Hawk trains"], ["room", "nobody_there"], frames=4000)
hawk("transitions", "Rawk Hawk in the locker room (rawk_hawk_locker on), through its transitions after the ending: in tou_08 he is set, a talk opened and closed, the Start menu opened and closed with him in the room; Mario leaves by the north door "
     "(n_bero, to tou_04) and comes back (Practice's warp to tou_08's n_bero, the way tou_04's s_bero_6 comes in): he is set again, clear of the bed; a game state saved and loaded in the room (the room rebuilt): he is there again",
     "tou_08.s405.p1-2-3", True,
     ["where npcs", "shot room_1", "walk_to npc pg_rawk_hawk", "until still 600", "wait 10", "press a", "wait 90", "press a", "wait 60", "press a", "wait 60", "expect control 600"]
     + menu_open_close()
     + ["walk_to n_bero 900", "wait_map tou_04 900", "until still 600", "wait 60", "shot lobby",
        # (back in by Practice's warp to tou_08's n_bero, where tou_04's s_bero_6 door leads: the row tests the
        # room set up again, not the walk; three walks at that door missed, nx_s3 to nx_s6g)
        "practice warp tou_08 n_bero", "wait_map tou_08 900", "until still 600", "wait 60", "where npcs", "shot room_2",
        "state save 1", "wait 30", "state load 1", "wait 120", "until still 600", "where npcs", "shot room_3"],
     ["^\\[postgame\\] pg_rawk_hawk set in tou_08", "\\[worldnpc\\] pg_rawk_hawk in tou_08 at .*: clear", "\\[message log\\] .*Yo, champ"],
     ["\\[worldnpc\\] OVERLAP pg_rawk_hawk"], ["room_1", "menu_closed", "lobby", "room_2", "room_3"], frames=12000)
