"""Labs group A (the modes): the graduation scenarios (tests/port/testpass/lab_<id>_*.json, groups labs_a and
labs_a_play / _input / _look / _off) for each Lab: the play-through from its real entry point by a controller, the
keyboard, the mouse and touch on a phone held upright, its screens in every language and at 4:3 and 21:9, and the
Lab off. usage: python tools/port/gen_labs_a.py [OUT_DIR]"""
import json, os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import write_json, write_text  # noqa: E402

OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests",
                                                            "port", "testpass")
LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}  # menu_language (tr.cpp: 0 is Auto)
PHONE_LAND = "2532x1170@460,141,0,141,63"  # the same iPhone sideways (gen_labs_b's PHONE)
SET = {"background_input": 1, "achievements": 1, "skip_scenes": 1, "skip_any_scene": 1, "battle_speed": 2}
FIELD = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_ACHIEVEMENT_FILE": "1"}
FIGHT = {"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_GOD": "1", "TTYD_GOD_POWER": "10"}
SIZES = {"169": dict(aspect_ratio=2, window_w=1280, window_h=720),
         "43": dict(aspect_ratio=1, window_w=960, window_h=720),
         "219": dict(aspect_ratio=4, window_w=1680, window_h=720)}
PORTRAIT = "1170x2532@460,0,141,0,102"  # a 6.1 in iPhone upright
TOUCH = {"start": "start", "right": "stick-right", "left": "stick-left", "down": "stick-down", "up": "stick-up",
         "a": "a", "b": "b"}
# the Start menu's Settings tab by the mouse, where the menu draws it (flows' "tab:settings"; the tabs before it
# come with the story): a click points at it (the cursor walks there), a second on it opens it; then proved open
MOUSE_TAB = ["dev click tab:settings", "dev wait 90", "dev click tab:settings", "dev wait 90", "dev expect page=settings"]
MOUSE_ROW = "tap 0.5 0.371"  # the row $TTYD_PAUSE_ROW put the cursor on (second from the page's top)
# a row above it: the page's rows are ROW_STEP (24) of the 480 2D units apart (pause_settings_aurora.c), 0.05 of the
# picture's height; the cursor's row is the second shown (pauseRowFind: sTop = row - 1), so one row up is the top one
MOUSE_ROW_STEP = 0.05


def mouse_row(up=0):
    return f"tap 0.5 {0.371 - MOUSE_ROW_STEP * up:.3f}"


def D(dev, key):
    """a device's press as a flows step (without the leading 'dev ')"""
    if dev == "pad":
        # B is the button labelled B (the virtual pad is an Xbox one: its right button, "cancel"): Paper Cut's menus
        # and the game's back out by it (port/include/port/menu_buttons.h); "b" is the GameCube B, its left one,
        # the menus' third button (r56: five of them never closed the Start menu)
        return f"pad 1 {'cancel' if key == 'b' else key} 4"
    if dev == "key":
        return f"key {key} 4"
    if dev == "touch":
        return f"touch {TOUCH[key]} 4"
    raise ValueError(dev)


def press(dev, key, gap=14):
    return [f"dev {D(dev, key)}", f"dev wait {gap}"]


def start(dev):
    if dev == "pad":
        return ["dev pad 1 attach", "dev wait 30"]
    return []


def to_modes(dev):
    """Start, the Settings tab, A: the Modes hub on $TTYD_PAUSE_ROW's page and row"""
    if dev == "mouse":
        # a real right click on the picture (SDL's own path, menu_mouse.cpp): Start in the field. With a message up
        # it is B (as Esc), so it waits for the field to be free first, and a click that met a message that came
        # up meanwhile (r49: the locker room's line right after control came back) is clicked again
        return (["dev until control 1800", "dev wait 60", "dev until control 1800", RCLICK, "dev wait 30"] +
                [f"dev ifnot menu open then {RCLICK[4:]}", "dev wait 30"] * 3 +
                ["dev until menu 120", "dev wait 40"] + MOUSE_TAB)
    return ([f"dev {D(dev, 'start')}", "dev until menu 120", "dev wait 40"] + to_tab(dev) +
            [f"dev {D(dev, 'a')}", "dev wait 90", "dev expect page=settings"])


def to_tab(dev, tab="settings"):
    """the Start menu's tab by name: right until the tabs' cursor is on it (seven rights were a count: the tabs
    before Settings come with the story), then proved"""
    return [f"dev ifnot tab={tab} then {D(dev, 'right')}", "dev wait 16"] * 10 + [f"dev expect tab={tab}"]


RCLICK = "dev click 0.5 0.62 right"


def off_open():
    """the Lab-off rows' way in (Petal Meadows): the room's first moments over (B until Mario is free, as the
    gm_* rows there do), then the controller plugged in and Start pressed until the menu takes it (r49: one
    Start at frame 874 of hei_01 never opened it)"""
    return (["dev wait 240", "press_until_control b 1500", "wait 30"] + start("pad") +
            ["dev mash pad 1 start menu 600", "dev wait 40"] + to_tab("pad") +
            ["dev pad 1 a 4", "dev wait 90", "dev expect page=settings"])


def row_click(row):
    """a real click (SDL's mouse) on a Start menu row where the page draws it, by its label (the last part of a
    $TTYD_PAUSE_ROW path): flows' "row:NAME" (r49's fixed tap places were guesses)"""
    return f"dev click row:{row.split('/')[-1].replace(' ', '_')}"


def confirm(dev, row=None):
    """the row's A, then A again to confirm it (the mouse: two clicks on it: the first asks, the second does it,
    pause_settings_aurora.c pointer())"""
    if dev == "mouse":
        step = row_click(row) if row else MOUSE_ROW
        return [step, "dev wait 30", step, "dev wait 30"]
    return press(dev, "a") + press(dev, "a")


def close(dev):
    step = "back" if dev == "mouse" else D(dev, "b")
    return [f"dev ifnot menu closed then {step}", "dev wait 30"] * 5 + ["dev expect menu closed"]


def scen(name, desc, env, settings, inp, must, must_not=(), shots=(), timeout=900, clip=None, build=None, group=None,
         user_from=None, user_gen=None, ui_shots=False, versions=("us",)):
    s = {"desc": desc, "groups": ["labs_a", group or "labs_a_play"], "versions": list(versions), "new": True}
    if build:
        s["build"] = build
    if user_from:
        s["user_from"] = user_from  # (that scenario's user folder, from the same run: run it first)
    if user_gen:
        s["user_gen"] = user_gen
    s["env"] = env
    if settings:
        s["settings"] = settings
    # (a list ends with "end"; a path is a script file of its own, which ends itself)
    s["input"] = inp if isinstance(inp, str) else inp + ["end"]
    if shots:
        s["expect_shots"] = list(shots)
    s["log_must"] = list(must)
    if must_not:
        s["log_must_not"] = list(must_not)
    s["timeout"] = timeout
    if ui_shots or build == "touch":
        # (a touch row's too: its on-screen controls are ImGui, so the game's own 640x480 still has none; r62)
        s["ui_shots"] = True  # (<name>_ui.png too: the stills with the ImGui windows over the picture)
    if clip:
        s["clip"] = clip
    write_json(os.path.join(OUT, name + ".json"), s)
    return s


def shots_of(inp):
    return [l.split()[1] for l in inp if l.startswith("shot ") and not l.split()[1].startswith("clip_")]


BASE = {"lang": "en"}  # the row's own language (looks() sets it): langs_shot goes back to it


def langs_shot(name, langs, wait=8):
    """the screen in each language: the menu language set, a frame, its still; then the row's own language again
    (r56 judge: without it the last one, Italian, stayed on, and every later unsuffixed still was Italian).
    A few frames after each still before the next language: a still is taken as the frame is presented, so a setting
    in the same frame was in it (r62_adfix12 levels looks: the unsuffixed still was German, _de French ... _it
    English, every one the next one's language)"""
    out = ["dev wait 4"] if langs else []
    for lang in langs:
        out += [f"setting menu_language {LANGS[lang]}", f"dev wait {wait}", f"shot {name}_{lang}", "dev wait 4"]
    if langs:
        out += [f"setting menu_language {LANGS[BASE['lang']]}", f"dev wait {wait}"]
    return out


def results_shot(dev, name, look=()):
    """results v2's screen (results_aurora.c, up once Mario is back in his spot): waited for and its curtain parted
    (r60: the stills came 30 frames after control, before the screen: a closed curtain, or the field after it), its
    still (each language given time to redraw), then closed as a player does (B: its Leave; the mouse: a click on
    Leave), Mario's control back"""
    # (touch: a tap on Leave: the screen is a full panel, the touch controls hidden under it and no Back button of its
    # own, so "touch b" had nothing to press: lab_this_week_phone_land)
    step = ("click results:Leave" if dev == "mouse" else "finger results:Leave 4" if dev == "touch"
            else D(dev, "b"))
    out = ["dev until results 1800", "dev wait 40"]
    if name:
        out += [f"shot {name}"] + (langs_shot(name, look, 30) if look else [])
    return out + [f"dev {step}", "dev wait 30", f"dev ifnot results closed then {step}", "dev wait 30",
                  "dev until results closed 300", "dev until control 1800", "dev wait 30"]


# ---------------------------------------------------------------- roguelike

ROGUE_ROW = "Modes/Runs/Start a run"
ROGUE_SET = dict(SET, rogue_seed=4242, rogue_floors=0, rogue_difficulty=1)  # 5 floors, Normal: always the same run
# Roguelike v2 (the tour): seed 4242's 5 floors and the tour map before floor 1 and after every floor, so 9 windows
# (the map, floor 1's fight then its pick, the map, the shop, the map, the treasure chest's pick, the map, the Toad
# inn, the map, the boss). Each window's presses are the tour scenarios' (gen_rogue_tour_scenarios.py PRESSES: one
# place for the route); r60: these rows still waited for floor 1's battle with the first map up
from gen_rogue_tour_scenarios import PRESSES as TOUR_PRESSES, WINDOWS as TOUR_WINDOWS  # noqa: E402


def rogue_window(dev, i, look=(), dwell=0):
    """the tour's i-th window (1-9) answered by its presses (the mouse: a click on its last choice, its window gone proved
    before the next window's wait); dwell: frames it stays up first (the review clip: each window long enough to
    read, r62's clip went by the shop and the chest in under a second)"""
    inp = ["dev until pick 30000", "dev wait 40", f"shot w{i:02d}"] + (langs_shot(f"w{i:02d}", look) if look else [])
    inp += [f"dev wait {dwell}"] if dwell else []
    if dev == "mouse":
        return inp + ["dev click pick:last", "dev until pick changed 90", "dev wait 14"]
    for k in TOUR_PRESSES[i]:
        inp += press(dev, k, 20)
    return inp + ["dev wait 10"]


def rogue_body(dev, look=(), dwell=0):
    inp = ["dev wait 240", "goto -170 0 160", "wait 10", "shot clip_start"] + start(dev) + to_modes(dev)
    inp += ["shot 01_page"] + (langs_shot("01_page", look) if look else []) + confirm(dev)
    # (the mouse's way: the inn's Train adds its pick, a window more; gen_rogue_tour_scenarios.py)
    windows = TOUR_WINDOWS + 1 if dev == "mouse" else TOUR_WINDOWS
    for i in range(1, windows + 1):
        inp += rogue_window(dev, i, look, dwell)
        if i == 1:
            inp += ["dev until battle 4000", "dev wait 300", "shot 02_floor1"] + (
                langs_shot("02_floor1", look) if look else [])
    inp += ["dev until battle 6000", "dev wait 400", "shot 07_boss", "dev until map=gor_01 40000"]
    return inp + results_shot(dev, "08_result", look)


ROGUE_MUST = [
    r"\[pause\] row '" + ROGUE_ROW + r"(\|[^']*)?': the cursor on it",
    r"\[rogue\] run from gor_01: seed 4242, 5 floors, difficulty 1",
    r"\[moderun\] Roguelike started",
    r"\[rogue\] tour map up on floor 1",
    r"\[rogue\] floor 1: battle over \(1\)",
    r"\[rogue\] shop on floor 2",
    r"\[rogue\] shop left",
    r"\[rogue\] floor 3: a treasure chest",
    r"\[rogue\] floor 4: a Toad inn",
    r"\[rogue\] floor 5 of 5: boss",
    r"\[rogue\] run over: won on floor 5 of 5",
    r"\[rogue\] history: run \d+ written \(won, floor 5 of 5\)",
    r"\[results\] shown: rogue\.normal\.5\.",
    r"\[rogue\] the file's pouch back",
    r"\[rogue\] back at .* in gor_01",
    r"\[moderun\] control back after Roguelike: .*lending 0",
    r"\[moderun\] check after Roguelike: stats same, partners same, badges same, items same, key items same, "
    r"coins (\d+) -> \1, star points (\d+) -> \2, story same",
]
ROGUE_NOT = [r"\[rogue\] run over: (lost|left)", r"\[moderun\] control not back", r"\[flows\] (FAIL|STUCK)",
             r"\[rogue\] test start"]


def rogue_env(extra=None):
    # (TTYD_AUTO_TEXT: the boss's own lines read as a player reads them (r49: Blooper's entry line waited for an A
    # for ever); the run's windows stay the scenario's: no idle A while one is up, story_test_aurora.c)
    e = dict(FIELD, **FIGHT, TTYD_LABS="rogue", TTYD_MODERUN="1", TTYD_PAUSE_ROW=ROGUE_ROW, TTYD_EXIT_FRAMES=60000,
             TTYD_AUTO_TEXT="1")
    e.update(extra or {})
    return e


def rogue():
    # 1. the whole run by a controller (a virtual pad: SDL's own path), review clip
    inp = rogue_body("pad", dwell=120)
    inp += ["dev wait 60", "shot clip_end"]
    # the runs played, from the same Modes page (the second opening's row)
    inp += to_modes("pad") + press("pad", "a", 60) + ["shot 09_runs"] + close("pad") + ["dev wait 30", "shot 10_field"]
    scen("lab_rogue_play",
         "Lab rogue graduation, the play-through: TTYD_LABS=rogue only. From Rogueport's plaza by a controller (a "
         "virtual pad, SDL's own path): Start, the Settings tab, A: the Modes hub (TTYD_PAUSE_ROW puts the cursor on "
         "Battles > Start a run), A and A to confirm. The page's settings as a player sets them: seed 4242, 5 floors, "
         "Normal. The tour map before floor 1 and after every floor, and every floor's window (floor 1's pick, the "
         "shop, the treasure chest, the Toad inn) answered by the controller as the tour rows do. Battles by the "
         "auto-battler with god mode. The boss won ends it: the results screen (closed by B), Mario back in his spot "
         "with the file as it was (TTYD_MODERUN's check); then Start > Modes > Your runs shows the run won.",
         rogue_env({"TTYD_PAUSE_ROW": ROGUE_ROW + "|Modes/Runs/Your runs"}), dict(ROGUE_SET),
         inp, ROGUE_MUST + [r"\[rogue\] picked \d+:\d+ on floor 1 \(.*, A\)",
                            r"\[rogue\] picked \d+:\d+ on floor 3 \(.*, A\)"],
         ROGUE_NOT + [r"\(.*, test\)$"], shots_of(inp), timeout=1800,
         # (from floor 1's pick: floor 1's fight alone is ~5800 frames, r60's tour clip from the start was 10.4 MB)
         clip={"from": "@w02", "to": "@clip_end", "step": 6, "frames": 40000, "window": "640x480",
               "feature": "Roguelike (Lab rogue): a seeded 5-floor run won",
               "shows": "floor 1's pick -> the tour map -> the shop, the treasure chest, the Toad inn -> the boss -> "
                        "the results screen, back in Rogueport"})
    # 2. the keyboard: in, the map, floor 1, its pick by the arrows, the map, floor 2's shop left by B, the map
    #    straight on to floor 3's fight, left as a mode's battle is: Enter (Start), Enter again
    inp = ["dev wait 240", "goto -170 0 160", "wait 10"] + to_modes("key") + ["shot 01_page"] + confirm("key")
    inp += ["dev until pick 30000", "dev wait 40", "shot 02_map"] + press("key", "a", 20)
    inp += ["dev until battle 4000", "dev wait 300", "shot 03_floor1", "dev until pick 20000", "dev wait 40",
            "shot 04_draft"] + press("key", "right", 20) + ["shot 05_draft_right"] + press("key", "a", 20)
    inp += ["dev until pick 6000", "dev wait 40", "shot 06_map"] + press("key", "a", 20)
    inp += ["dev until pick 6000", "dev wait 40", "shot 07_shop"] + press("key", "b", 20)
    inp += ["dev until pick 6000", "dev wait 40", "shot 08_map"] + press("key", "a", 20)
    inp += ["dev until battle 6000", "dev wait 400"] + press("key", "start", 30) + ["shot 09_leave_ask"]
    inp += press("key", "start", 30)
    inp += ["dev until map=gor_01 6000"] + results_shot("key", "10_result") + ["dev wait 60", "shot 11_back"]
    scen("lab_rogue_keys",
         "Lab rogue, the keyboard alone (its default keys: Enter is Start, the arrows the stick, Space A, its B key): "
         "Start > Settings > Modes > Battles > Start a run, Space twice; the tour map (Space), floor 1's battle; its "
         "pick by the arrow (right: the middle pick) and Space; the map; floor 2's shop left by B; the map straight on "
         "to floor 3's battle, left as a mode's battle is (Enter, its ask, Enter again): the run left on floor 3, the "
         "results screen closed by B, back in Rogueport as he was",
         rogue_env(), dict(ROGUE_SET), inp,
         [r"\[rogue\] run from gor_01: seed 4242", r"\[rogue\] tour map up on floor 1",
          r"\[rogue\] picked \d+:\d+ on floor 1 \(.*, A\)", r"\[rogue\] shop on floor 2", r"\[rogue\] shop left \(B, ",
          r"\[modes\] leave asked in a battle: Leave the run", r"\[modes\] leave: Roguelike \(in its battle\)",
          r"\[rogue\] run over: left on floor 3 of 5", r"\[results\] shown: rogue\.", r"\[rogue\] back at .* in gor_01",
          r"\[moderun\] check after Roguelike: stats same, partners same, badges same, items same, key items same"],
         [r"\[moderun\] control not back", r"\[flows\] (FAIL|STUCK)"], shots_of(inp), timeout=900, group="labs_a_input")
    # 3. the mouse (4:3): the menu by clicks, each window by a click on its last choice
    inp = (["dev wait 240", "goto -170 0 160", "wait 10"] + to_modes("mouse") + ["shot 01_page"] +
           confirm("mouse", ROGUE_ROW))
    for i in range(1, TOUR_WINDOWS + 2):
        inp += rogue_window("mouse", i)
    inp += ["dev until map=gor_01 40000"] + results_shot("mouse", "08_result") + ["dev wait 60", "shot 09_back"]
    scen("lab_rogue_mouse",
         "Lab rogue, the mouse (4:3, 960x720): a right click opens the Start menu, clicks on the Settings tab, on Start "
         "a run and on its confirm; the tour map and every window of the seeded 5-floor run by a click on its last "
         "choice where the window draws it (the map's last way, the pick's last, the shop's Leave, the inn's Train and "
         "its pick), to the win, the results screen's Leave clicked, back in Rogueport",
         rogue_env(), dict(ROGUE_SET, **SIZES["43"]), inp,
         [r"\[menu\] right click in the field: Start", r"\[rogue\] run from gor_01: seed 4242",
          r"\[rogue\] tour map up on floor 1", r"\[rogue\] picked \d+:\d+ on floor 1 \(.*, pointer\)",
          r"\[rogue\] run over: won on floor 5 of 5", r"\[results\] shown: rogue\.", r"\[rogue\] back at .* in gor_01"],
         ROGUE_NOT + [r"\[flows\] pick closed doesn't hold: key b"], shots_of(inp), timeout=1800, group="labs_a_input")
    # 4. touch, a phone upright: the touch controls all the way
    inp = rogue_body("touch")
    scen("lab_rogue_touch_portrait",
         "Lab rogue on a phone held upright (the touch build, 1170x2532): the touch controls' Start, stick and A into "
         "Modes > Battles > Start a run; the tour map and every window of the seeded 5-floor run by the touch stick, A "
         "and B as the tour rows press them; to the win, the results screen closed by B, back in Rogueport",
         rogue_env({"TTYD_TOUCH_DEVICE": PORTRAIT}), dict(ROGUE_SET), inp,
         ROGUE_MUST + [r"\[rogue\] picked \d+:\d+ on floor 1 \(.*, A\)"], ROGUE_NOT, shots_of(inp), timeout=1800,
         build="touch", group="labs_a_input")
    # 5. looks: every screen in each language at 16:9; 4:3 in German, 21:9 in French
    for lang in ("de", "fr", "es", "it"):
        look_set = dict(ROGUE_SET, menu_language=LANGS[lang], **SIZES["169"])
        inp = rogue_body("pad")
        scen(f"lab_rogue_look_{lang}_169",
             f"Lab rogue, looks: the seeded 5-floor run's screens in {lang} at 16:9 (the Modes page, the tour map, floor "
             f"1's box, the pick, the shop, the treasure chest, the Toad inn, the boss, the results screen)",
             rogue_env(), look_set, inp, ROGUE_MUST[:4] + [r"\[rogue\] run over: won on floor 5 of 5"], ROGUE_NOT,
             shots_of(inp), timeout=1800, group="labs_a_look")
    for asp, lang in (("43", "de"), ("219", "fr")):
        inp = rogue_body("pad")
        scen(f"lab_rogue_look_{asp}",
             f"Lab rogue, looks at {'4:3' if asp == '43' else '21:9'} in {lang}: the seeded 5-floor run's screens (the "
             f"Modes page, the tour map, floor 1's box, the pick, the shop, the treasure chest, the Toad inn, the boss, "
             f"the results screen)",
             rogue_env(), dict(ROGUE_SET, menu_language=LANGS[lang], **SIZES[asp]), inp,
             ROGUE_MUST[:4] + [r"\[rogue\] run over: won on floor 5 of 5"], ROGUE_NOT, shots_of(inp), timeout=1800,
             group="labs_a_look")
    # 6. off: no trace of it anywhere a player looks
    inp = (off_open() + ["shot 01_battles_page"] + close("pad") +
           ["dev wait 30", "battle", "wait_seq 4 1200", "wait 300", "shot 02_battle", "wait_seq 2 20000", "wait 120",
            "shot 03_field"])
    scen("lab_rogue_off",
         "Lab rogue OFF (TTYD_LABS=none): the Modes hub's Battles page has no Roguelike (TTYD_PAUSE_ROW asks for Start a "
         "run: not found anywhere), its settings rows nowhere, and a field fight in Petal Meadows plays as before",
         dict(FIELD, **FIGHT, TTYD_MAP="hei_01", TTYD_LABS="none", TTYD_PAUSE_ROW=ROGUE_ROW, TTYD_AUTO_TEXT="1",
              TTYD_EXIT_FRAMES=8000),
         dict(SET), inp, [r"\[pause\] row 'Modes/Runs/Start a run': not found", r"\[input\] battle with "],
         [r"\[rogue\] (run from|floor \d|draft)", r"\[pause\] row '[^']*': found on", r"\[flows\] (FAIL|STUCK)"],
         shots_of(inp), timeout=400, group="labs_a_off")


# ---------------------------------------------------------------- Glitz Pit career

GC_ROW = "Modes/Battles/New career"
GC_MUST = [
    r"\[pause\] row '" + GC_ROW + r"(\|[^']*)?': the cursor on it",
    r"\[glitz-career\] new career from gor_01: step 0",
    r"\[glitz-career\] in the locker room \(minors\): step 0, rank 21",
    r"\[glitz-career\] match offered: step 0",
    r"\[glitz-career\] match: step 0, (target \d+, kind \d+, )?battle \d+",
    r"\[glitz-career\] match over: result \d",
    r"\[glitz-career\] (won: step 1 now|lost \()",
    r"\[glitz-career\] career kept: step [01]",
]
GC_LEFT = [r"\[glitz-career\] left at step [01]", r"\[glitz-career\] the file's pouch back",
           r"\[glitz-career\] back at .* in gor_01"]
GC_NOT = [r"\[glitz-career\] (test|in the ring with no career)", r"\[flows\] (FAIL|STUCK)"]


def gc_env(extra=None):
    # (TTYD_AUTO_CHOICE "p": Grubba's Yes/No and Jolene's menu are the player's, answered by the scenario's presses;
    # r49: the auto took the first row, Rest, before the presses down to Leave the career). Grubba's match list
    # (pc_gc_offers) and Jolene's leave ask (pc_gc_leave_menu) too: their stills 04_offer and 09_leave_ask are of
    # those lists, and the auto answered them before the still, leaving an empty balloon (review, r66_adfix20)
    e = dict(FIELD, **FIGHT, TTYD_LABS="glitz_career", TTYD_AUTO_TEXT="1", TTYD_PAUSE_ROW=GC_ROW,
             TTYD_AUTO_CHOICE="pc_gc_menu:p,pc_gc_yesno:p,pc_gc_offers:p,pc_gc_leave_menu:p", TTYD_EXIT_FRAMES=40000)
    # (a slow reader: each page held 90 frames once typed. The auto pressed A the frame a page was typed, so a still
    # after "message typed" caught the next page's scroll: the news balloon's first lines gone off its top, J2 rejected
    # 06_back twice. The balloon's place is the same; the scroll is the page turn)
    e["TTYD_AUTO_TEXT_DELAY"] = "90"
    e.update(extra or {})
    return e


def gc_match(dev, look=()):
    """New career from the hub; Grubba's match taken and fought"""
    inp = ["dev wait 240", "goto -170 0 160", "wait 10", "shot clip_start"] + start(dev) + to_modes(dev)
    inp += ["shot 01_page"] + (langs_shot("01_page", look) if look else []) + confirm(dev)
    # (each balloon's still once its page is all typed: 02_welcome and 04_offer caught an empty balloon opening and
    # 06_back a page mid-scroll, review r62_adfix17)
    inp += ["dev until map=tou_k1 3000", "dev wait 20", "dev until message typed 1800", "dev wait 6", "shot 02_welcome",
            "dev until control 1800", "dev wait 20", "shot 03_locker"]
    inp += ["walk_to npc pc_gc_grubba 600", "dev wait 10", f"dev {D(dev, 'a')}", "dev until choice 900",
            "dev wait 4", "dev until message typed 900", "dev wait 24", "shot 04_offer"] + press(dev, "a")
    inp += ["dev until battle 3000", "dev wait 500", "shot 05_match"]
    # (06_back: the Gazette headline is one long line, 3 lines of balloon for some of its draws ("Rising star
    # stumbles against ..."): the balloon scrolls its third line in after the page counts as typed, and a still 6
    # frames on caught the first line gone off the top (the 2-line headlines showed whole). 60
    # frames is past the scroll, as 04_offer's 24 is past its own)
    inp += ["dev until map=tou_k1 30000", "dev wait 20", "dev until message typed 1800", "dev wait 60", "shot 06_back",
            "dev until control 1800", "dev wait 20"]
    return inp


def gc_jolene_leave(dev):
    """Jolene: a rest (the menu's first row), then Leave the career (its fifth), Yes"""
    # (the selects' stills once the box has faded in, 24 frames: 04_offer's was half see-through, review
    # r62_adfix16; the leave ask's balloon typed first)
    inp = ["walk_to npc pc_gc_jolene 600", "dev wait 10", f"dev {D(dev, 'a')}", "dev until choice 900", "dev wait 24",
           "shot 07_menu"] + press(dev, "a")
    inp += ["dev until control 900", "dev wait 20", f"dev {D(dev, 'a')}", "dev until choice 900"]
    inp += press(dev, "down", 10) * 4 + ["dev wait 10", "shot 08_leave_row"] + press(dev, "a")
    inp += ["dev until choice 900", "dev until message typed 900", "dev wait 24", "shot 09_leave_ask"] + press(dev, "a")
    inp += ["dev until map=gor_01 3000", "dev until control 1200", "dev wait 30", "shot 10_back"]
    return inp


def glitz():
    inp = gc_match("pad") + gc_jolene_leave("pad") + ["dev wait 30", "shot clip_end"]
    scen("lab_glitz_career_play",
         "Lab glitz_career graduation, the play-through: TTYD_LABS=glitz_career only. From Rogueport's plaza by a "
         "controller (a virtual pad): Start, the Settings tab, A: the Modes hub (TTYD_PAUSE_ROW puts the cursor on "
         "Battles > New career), A and A to confirm: the minor league's locker room, Jolene's welcome. Mario walks to "
         "Grubba, A: his offer and its condition, Yes: the match in the ring (the auto-battler, god mode), won or lost by "
         "the condition, back in the locker room with the news. Then Jolene, A: her menu, Rest; Jolene again, Leave the "
         "career (down four times), Yes: the file's pouch back, Mario in his spot in Rogueport",
         gc_env(), dict(SET), inp,
         GC_MUST + [r"\[glitz-career\] (rested|trained \d): "] + GC_LEFT, GC_NOT, shots_of(inp), timeout=1200,
         # (from the Battles page: from clip_start it opened on 4 s of the Mario, Journal and Settings tabs going by,
         # r62_adfix_b2)
         clip={"from": "@01_page", "to": "@clip_end", "step": 6, "frames": 30000, "window": "640x480",
               "feature": "Glitz Pit career (Lab glitz_career): a new career, a match, a rest, leave",
               "shows": "Start menu > Modes > Battles > New career -> the locker room, Grubba's match, Jolene's rest, "
                        "Leave the career -> Rogueport"})
    # the keyboard: a match, then the Start menu's Leave the career
    inp = gc_match("key") + to_modes("key") + ["shot 07_leave_row"] + confirm("key") + close("key")
    inp += ["dev until map=gor_01 3000", "dev until control 1200", "dev wait 30", "shot 08_back"]
    scen("lab_glitz_career_keys",
         "Lab glitz_career, the keyboard (Enter Start, arrows the stick, Space A, Esc B): Start > Settings > Modes > "
         "New career by keys; Grubba's offer taken with Space; the match; then Start > Modes > Leave the career (the "
         "second opening's row), Space twice, Esc out: back in Rogueport",
         gc_env({"TTYD_PAUSE_ROW": GC_ROW + "|Modes/Battles/Leave the career"}), dict(SET), inp,
         GC_MUST + GC_LEFT, GC_NOT,
         shots_of(inp), timeout=1200, group="labs_a_input")
    # the mouse (4:3): in and out by clicks on the Start menu
    inp = (["dev wait 240", "goto -170 0 160", "wait 10"] + to_modes("mouse") + ["shot 01_page"] +
           confirm("mouse", GC_ROW))
    inp += ["dev until map=tou_k1 3000", "dev until control 1800", "dev until message idle 900", "dev wait 20", "shot 02_locker"]
    inp += (to_modes("mouse") + ["shot 03_leave_row"] + confirm("mouse", "Modes/Battles/Leave the career") +
            close("mouse"))
    inp += ["dev until map=gor_01 3000", "dev until control 1200", "dev wait 30", "shot 04_back"]
    scen("lab_glitz_career_mouse",
         "Lab glitz_career, the mouse (4:3, 960x720): a right click opens the Start menu, clicks on the Settings tab and "
         "on New career and its confirm: the locker room; a right click again, the Settings tab, Leave the career and "
         "its confirm, right clicks out: back in Rogueport",
         gc_env({"TTYD_PAUSE_ROW": GC_ROW + "|Modes/Battles/Leave the career"}), dict(SET, **SIZES["43"]), inp,
         [r"\[menu\] right click in the field: Start", r"\[glitz-career\] new career from gor_01",
          r"\[glitz-career\] in the locker room \(minors\)"] + GC_LEFT, GC_NOT, shots_of(inp), timeout=600,
         group="labs_a_input")
    inp = gc_match("touch") + gc_jolene_leave("touch")
    scen("lab_glitz_career_touch_portrait",
         "Lab glitz_career on a phone held upright (the touch build, 1170x2532): in by the touch controls; Grubba "
         "talked to with the touch A, Yes; the match; Jolene's Rest, then Leave the career with the touch stick and A",
         gc_env({"TTYD_TOUCH_DEVICE": PORTRAIT}), dict(SET), inp, GC_MUST + GC_LEFT, GC_NOT, shots_of(inp),
         timeout=1200, build="touch", group="labs_a_input")
    for lang in ("de", "fr", "es", "it"):
        inp = gc_match("pad") + gc_jolene_leave("pad")
        scen(f"lab_glitz_career_look_{lang}_169",
             f"Lab glitz_career, looks in {lang} at 16:9: the Modes page, Jolene's welcome, the locker room's box, "
             f"Grubba's offer, the match, the news, Jolene's menu, Leave the career's ask, back",
             gc_env(), dict(SET, menu_language=LANGS[lang], **SIZES["169"]), inp, GC_MUST[:4] + GC_LEFT, GC_NOT,
             shots_of(inp), timeout=1200, group="labs_a_look")
    for asp, lang in (("43", "de"), ("219", "fr")):
        inp = gc_match("pad") + gc_jolene_leave("pad")
        scen(f"lab_glitz_career_look_{asp}",
             f"Lab glitz_career, looks at {'4:3' if asp == '43' else '21:9'} in {lang}: every screen of the career "
             f"from the Modes page to Leave",
             gc_env(), dict(SET, menu_language=LANGS[lang], **SIZES[asp]), inp, GC_MUST[:4] + GC_LEFT, GC_NOT,
             shots_of(inp), timeout=1200, group="labs_a_look")
    # (the phone held sideways: the upright one is lab_glitz_career_touch_portrait, Japanese gc2_look_ja_169)
    more_looks("glitz_career", "the Modes page, Jolene's welcome, the locker room, Grubba's offer, the match, the "
               "news, Jolene's menu, Leave the career's ask, back", gc_env(), dict(SET),
               lambda dev: gc_match(dev) + gc_jolene_leave(dev), GC_MUST + GC_LEFT, GC_NOT, 1200,
               which=("phone_land",))
    inp = (off_open() + ["shot 01_battles_page"] + close("pad") +
           ["dev wait 30", "battle", "wait_seq 4 1200", "wait 300", "shot 02_battle", "wait_seq 2 20000", "wait 120",
            "shot 03_field"])
    scen("lab_glitz_career_off",
         "Lab glitz_career OFF (TTYD_LABS=none): the Modes hub's Battles page has no career (TTYD_PAUSE_ROW asks for New "
         "career: not found anywhere), and a field fight in Petal Meadows plays as before",
         dict(FIELD, **FIGHT, TTYD_MAP="hei_01", TTYD_LABS="none", TTYD_PAUSE_ROW=GC_ROW, TTYD_AUTO_TEXT="1",
              TTYD_EXIT_FRAMES=8000),
         dict(SET), inp, [r"\[pause\] row 'Modes/Battles/New career': not found", r"\[input\] battle with "],
         [r"\[glitz-career\] (new career|career continued|in the locker room)", r"\[pause\] row '[^']*': found on",
          r"\[flows\] (FAIL|STUCK)"], shots_of(inp), timeout=400, group="labs_a_off")


# ---------------------------------------------------------------- shared by the Labs below

def lab_env(lab, row, extra=None, field=True, fight=True, watch=True, exit_frames=60000):
    e = dict(FIELD) if field else {}
    if fight:
        e.update(FIGHT)
    e.update(TTYD_LABS=lab, TTYD_AUTO_TEXT="1", TTYD_EXIT_FRAMES=exit_frames)
    if row:
        e["TTYD_PAUSE_ROW"] = row
    if watch:
        e["TTYD_MODERUN"] = "1"
    e.update(extra or {})
    return e


def walk_out():
    return ["dev wait 240", "goto -170 0 160", "wait 10"]


def battle_leave(dev, look=()):
    """a mode's battle left as a player leaves it: Start (the ask at the bottom), Start again"""
    inp = press(dev, "start", 30) + ["shot leave_ask"] + (langs_shot("leave_ask", look) if look else [])
    return inp + press(dev, "start", 30)


def pick_row(dev, up=0, confirm_row=True, row=None):
    """the row $TTYD_PAUSE_ROW put the cursor on, or one `up` rows above it: A (and A again to be sure); the mouse
    clicks the row by its label (`row`), where the page draws it: a confirm row asks at the first click and does it
    at the second; another row is the cursor's, done at one"""
    if dev == "mouse":
        clicks = 2 if confirm_row else 1
        return [row_click(row) if row else mouse_row(up), "dev wait 30"] * clicks
    return press(dev, "up") * up + press(dev, "a") * (2 if confirm_row else 1)


def off_scen(lab, row, what, must_not):
    inp = (off_open() + ["shot 01_page"] + close("pad") +
           ["dev wait 30", "battle", "wait_seq 4 1200", "wait 300", "shot 02_battle", "wait_seq 2 20000", "wait 120",
            "shot 03_field"])
    scen(f"lab_{lab}_off",
         f"Lab {lab} OFF (TTYD_LABS=none): {what} (TTYD_PAUSE_ROW asks for '{row}': not found anywhere), and a field "
         f"fight in Petal Meadows plays as before",
         dict(FIELD, **FIGHT, TTYD_MAP="hei_01", TTYD_LABS="none", TTYD_PAUSE_ROW=row, TTYD_AUTO_TEXT="1",
              TTYD_EXIT_FRAMES=8000),
         dict(SET), inp, [r"\[pause\] row '" + row.replace("(", r"\(").replace(")", r"\)") + "': not found",
                          r"\[input\] battle with "],
         list(must_not) + [r"\[pause\] row '[^']*': found on", r"\[flows\] (FAIL|STUCK)"], shots_of(inp), timeout=400,
         group="labs_a_off")


def looks(lab, desc, env, settings, body, must, must_not, timeout, user_from=None, ui_shots=False):
    """the screens in each language at 16:9 (each row's unsuffixed stills in its own language); 4:3 and 21:9 in
    English, every still also in de/fr/es/it by the bodies' langs_shot (r56 judge: no English 4:3 or 21:9 existed)"""
    for lang in ("de", "fr", "es", "it"):
        BASE["lang"] = lang
        inp = body()
        scen(f"lab_{lab}_look_{lang}_169", f"Lab {lab}, looks in {lang} at 16:9: {desc}", env,
             dict(settings, menu_language=LANGS[lang], **SIZES["169"]), inp, must, must_not, shots_of(inp),
             timeout=timeout, group="labs_a_look", user_from=user_from, ui_shots=ui_shots)
    BASE["lang"] = "en"
    for asp in ("43", "219"):
        inp = body()
        scen(f"lab_{lab}_look_{asp}", f"Lab {lab}, looks at {'4:3' if asp == '43' else '21:9'} in en (each still "
             f"also in de, fr, es, it): {desc}",
             env, dict(settings, menu_language=LANGS["en"], **SIZES[asp]), inp, must, must_not, shots_of(inp),
             timeout=timeout, group="labs_a_look", user_from=user_from, ui_shots=ui_shots)


def more_looks(lab, desc, env, settings, plain, must, must_not, timeout, user_from=None, ui_shots=False,
               which=("ja", "phone_land", "phone_port")):
    """the bar's other screens (lead 2026-11-17): Japanese on the Japanese release at 16:9 (the US and EU fonts have
    no Japanese letters) and a phone held sideways and upright (the touch build: its controls shown, played by
    touch). plain(dev) = the look body with no language stills, played by that device; which: the rows wanted (a
    Lab whose own sets already have some)"""
    if "ja" in which:
        BASE["lang"] = "ja"
        inp = plain("pad")
        scen(f"lab_{lab}_look_ja", f"Lab {lab}, looks in Japanese (the JP release, its font) at 16:9: {desc}", env,
             dict(settings, menu_language=LANGS["ja"], **SIZES["169"]), inp, must, must_not, shots_of(inp),
             timeout=timeout, group="labs_a_look", user_from=user_from, ui_shots=ui_shots, versions=("jp",))
    BASE["lang"] = "en"
    for name, dev_at, what in (("phone_land", PHONE_LAND, "held sideways"), ("phone_port", PORTRAIT, "held upright")):
        if name not in which:
            continue
        inp = plain("touch")
        scen(f"lab_{lab}_{name}", f"Lab {lab}, looks on a phone {what} (the touch build, played by touch): {desc}",
             dict(env, TTYD_TOUCH_DEVICE=dev_at), dict(settings), inp, must, must_not, shots_of(inp),
             timeout=timeout, build="touch", group="labs_a_look", user_from=user_from)


def clip_of(feature, shows, frames=30000):
    return {"from": "@clip_start", "to": "@clip_end", "step": 6, "frames": frames, "window": "640x480",
            "feature": feature, "shows": shows}


# ---------------------------------------------------------------- Pit of 1000

# (the Battles page: the Roguelike's rows come first and its "Start a run" is the same label: the cursor goes on the
# Pit's own "The rules", and up once is its Start a run, or Continue the run once a run is kept)
PIT_ROW = "Modes/Battles/The rules"
PIT_SET = dict(SET, pit1000_seed=4242)
PIT_NOT = [r"\[pit1000\] test", r"\[moderun\] control not back", r"\[flows\] (FAIL|STUCK)"]


# (a floor's still at Mario's command menu, the camera settled on the stage: "wait 300" caught the auto-battler mid-jump,
# Goombella cut at the left edge, r64_adfix19 review. The Pit's rows hold each command menu PIT_HOLD frames:
# the menu stays up through a look row's language stills, and its leave's Start)
PIT_HOLD = {"TTYD_AUTO_BATTLE_HOLD": "120"}


def pit_shot(name, seq_max=4000):
    return [f"wait_seq 4 {seq_max}", "wait_command mario 4000", "wait 20", f"shot {name}"]


def pit_floors(n):
    """floors fought one after another: each floor's battle comes by itself (its map's one script)"""
    inp = []
    for _ in range(n):
        inp += ["wait_seq 4 6000", "wait_seq 2 30000"]
    return inp


def pit_in(dev, look=()):
    inp = walk_out() + ["shot clip_start"] + start(dev) + to_modes(dev)
    return inp + ["shot 01_page"] + (langs_shot("01_page", look) if look else []) + pick_row(dev, up=1)


def pit():
    leave = [r"\[modes\] leave asked in a battle: Leave the Pit of 1000", r"\[modes\] leave: Pit of 1000 \(in its battle\)"]
    # 1. a controller: floors 1-9, the rest on 10 (its pick), left in floor 11's battle (kept); then Continue the
    #    run from the same page: floor 11 again, left again; Your runs
    inp = pit_in("pad") + pit_shot("02_floor1") + ["wait_seq 2 30000"] + pit_floors(8)
    inp += ["dev until pick 30000", "dev wait 40", "shot 03_rest_pick"] + press("pad", "a", 30)
    inp += [f"dev ifnot pick closed then {D('pad', 'b')}", "dev wait 14"]
    # (dev units: who is on the stage, for review's pink figure by the Pokeys, r62_adfix_d3; 07b a second later:
    # whether it moves)
    inp += pit_shot("04_floor11", 8000) + ["dev units"] + battle_leave("pad")
    inp += ["dev until map=gor_01 6000", "dev until control 1800"] + results_shot("pad", "05_result")
    inp += to_modes("pad") + ["shot 06_continue_row"] + pick_row("pad", up=1)
    inp += pit_shot("07_continued") + ["dev units", "dev wait 60", "shot 07b_continued"]
    inp += battle_leave("pad")
    inp += ["dev until map=gor_01 6000", "dev until control 1800", "dev wait 60", "shot clip_end"]
    inp += results_shot("pad", None) + to_modes("pad") + press("pad", "down", 20) + press("pad", "a", 60) + ["shot 08_runs"] + close("pad")
    scen("lab_pit1000_play",
         "Lab pit1000 graduation, the play-through: TTYD_LABS=pit1000 only, seed 4242 (the page's setting). From "
         "Rogueport's plaza by a controller (a virtual pad): Start, the Settings tab, A: the Modes hub on Battles > The "
         "rules (TTYD_PAUSE_ROW), up to Start a run, A and A. Floors 1-9 fought (the auto-battler, god mode), floor 10's "
         "rest and its pick (A), floor 11's battle left as a player leaves a mode's battle (Start, its ask, Start "
         "again): the run kept, the result notice, Mario back as he was. Then the same page's Continue the run: floor 11 "
         "again, left again; then Your runs",
         lab_env("pit1000", PIT_ROW + "|" + PIT_ROW + "|" + PIT_ROW, PIT_HOLD), dict(PIT_SET), inp,
         [r"\[pause\] row '" + PIT_ROW + r"(\|[^']*)?': the cursor on it",
          r"\[pit1000\] run from gor_01: seed 4242, floor 1", r"\[moderun\] Pit of 1000 started",
          r"\[pit1000\] floor 9: battle over \(1\)", r"\[pit1000\] floor 10: a rest", r"\[pit1000\] floor 10: picked",
          r"\[pit1000\] run kept: next floor 11", r"\[pit1000\] run left, kept on floor 11",
          r"\[pit1000\] the file's pouch back", r"\[pit1000\] back at .* in gor_01",
          r"\[pit1000\] run continued from gor_01: seed 4242, floor 11",
          r"\[moderun\] check after Pit of 1000: stats same, partners same, badges same, items same"] + leave,
         PIT_NOT + [r"\[pit1000\] run lost"], shots_of(inp), timeout=2400,
         clip=clip_of("Pit of 1000 (Lab pit1000): floors 1-11, the rest's pick, left and continued",
                      "Start menu > Modes > Battles > Start a run -> floors 1-9, the rest on 10, left in 11 (kept) -> "
                      "Continue the run -> left again", 90000))
    # 2. the keyboard: in, floor 1, left in floor 2's battle
    for dev, name, what, extra, build, sz in (
            ("key", "keys", "the keyboard alone (Enter Start, arrows the stick, Space A)", {}, None, {}),
            ("touch", "touch_portrait", "a phone held upright (the touch build): the touch Start, stick and A",
             {"TTYD_TOUCH_DEVICE": PORTRAIT}, "touch", {})):
        inp = pit_in(dev) + pit_shot("02_floor1") + ["wait_seq 2 30000"] + pit_shot("03_floor2", 6000) + battle_leave(dev)
        # (the results card unfurls as control comes back: its still once it is all drawn, J3 must64 A_p2)
        inp += ["dev until map=gor_01 6000", "dev until control 1800"] + results_shot(dev, "04_back")
        scen(f"lab_pit1000_{name}",
             f"Lab pit1000, {what}: Modes > Battles > Start a run (up from The rules), A twice; floor 1 fought; floor "
             f"2's battle left by Start twice: kept on floor 2, back in Rogueport as he was",
             lab_env("pit1000", PIT_ROW, dict(extra, **PIT_HOLD)), dict(PIT_SET), inp,
             [r"\[pit1000\] run from gor_01: seed 4242, floor 1", r"\[pit1000\] floor 1: battle over \(1\)",
              r"\[pit1000\] run left, kept on floor 2", r"\[pit1000\] back at .* in gor_01"] + leave, PIT_NOT,
             shots_of(inp), timeout=900, build=build, group="labs_a_input")
    # 3. the mouse (4:3): the menu and the row by clicks; the battle's leave by the keyboard (the mouse has no Start
    #    in a battle)
    inp = walk_out() + to_modes("mouse") + ["shot 01_page"] + pick_row("mouse", up=1, row="Start a run")
    inp += pit_shot("02_floor1") + battle_leave("key")
    inp += ["dev until map=gor_01 6000", "dev until control 1800"] + results_shot("mouse", "03_back")
    scen("lab_pit1000_mouse",
         "Lab pit1000, the mouse (4:3, 960x720): a right click opens the Start menu, clicks on the Settings tab and on "
         "Start a run (the row over The rules) and its confirm; floor 1's battle left by Enter twice (a battle has no "
         "mouse Start)",
         lab_env("pit1000", PIT_ROW, PIT_HOLD), dict(PIT_SET, **SIZES["43"]), inp,
         [r"\[menu\] right click in the field: Start", r"\[pit1000\] run from gor_01: seed 4242, floor 1",
          r"\[pit1000\] run left, kept on floor 1"], PIT_NOT, shots_of(inp), timeout=600, group="labs_a_input")

    def body(look=("de", "fr", "es", "it")):
        def b():
            inp = pit_in("pad", look) + pit_shot("02_floor1")
            inp += langs_shot("02_floor1", look) + battle_leave("pad", look)
            inp += ["dev until map=gor_01 6000", "dev until control 1800"]
            return inp + results_shot("pad", "03_result", look)
        return b
    looks("pit1000", "the Modes page, floor 1's box, the leave ask, the result notice", lab_env("pit1000", PIT_ROW, PIT_HOLD),
          dict(PIT_SET), body(), [r"\[pit1000\] run from gor_01", r"\[pit1000\] run left, kept on floor 1"], PIT_NOT,
          900)

    def plain(dev):
        inp = pit_in(dev) + pit_shot("02_floor1") + battle_leave(dev)
        return inp + ["dev until map=gor_01 6000", "dev until control 1800"] + results_shot(dev, "03_result")
    more_looks("pit1000", "the Modes page, floor 1's box, the leave ask, the result notice",
               lab_env("pit1000", PIT_ROW, PIT_HOLD), dict(PIT_SET), plain,
               [r"\[pit1000\] run from gor_01", r"\[pit1000\] run left, kept on floor 1"], PIT_NOT, 900)
    off_scen("pit1000", PIT_ROW, "the Modes hub's Battles page has no Pit of 1000", [r"\[pit1000\] run from"])


# ---------------------------------------------------------------- Boss Rush 2.0

RUSH2_ROW = "Modes/Battles/Start Boss Rush 2.0"
RUSH2_NOT = [r"\[modes\] boss rush 2\.0 (lost|stopped)", r"fight refused", r"\[moderun\] control not back",
             r"\[flows\] (FAIL|STUCK)"]
RUSH2_END = [r"\[modes\] boss rush 2\.0 won at step 16", r"\[results\] shown: boss_rush2\.",
             r"\[modes\] the file's pouch back", r"\[modes\] back at .* in gor_01"]


def rush2_short(dev):
    """the page's own rows as a player sets them: up to Difficulty (two rows up: Loadout, Difficulty), right: Hard;
    up twice more to the boss rush's Start at (Boss Rush 2.0 shares it and has no row of its own now:
    "Start the boss rush", then "Start at"), left: the last boss (the Shadow Queen); down four back to Start Boss
    Rush 2.0 (the boss rush's start, Difficulty, Loadout, it), A twice"""
    return (press(dev, "up") * 2 + press(dev, "right") + ["shot 02_hard"] + press(dev, "up") * 2 +
            press(dev, "left") + ["shot 03_start_at"] + press(dev, "down") * 4 + press(dev, "a") + press(dev, "a"))


def rush2():
    # 1. the whole rush by a controller, Normal, from Lord Crump to the Shadow Queen
    inp = walk_out() + ["shot clip_start"] + start("pad") + to_modes("pad") + ["shot 01_page"] + pick_row("pad")
    # (Lord Crump's second phase comes with Mario's first hit and god mode ends him on the partner's: the still at the
    # partner's command, r60's fixed "wait 900" was Blooper's stage. After the results screen, two more seconds:
    # TTYD_MODERUN's check waits for a second of control, r56)
    inp += ["wait_seq 4 4000", "wait_command mario 4000", "wait 20", "shot 02_first_boss", "wait_command partner 1200",
            "wait 20", "shot 03_crump_phase", "shot clip_end", "dev until map=gor_01 260000", "dev until control 1800"]
    inp += results_shot("pad", "04_result") + ["dev wait 120"]
    scen("lab_boss_rush2_play",
         "Lab boss_rush2 graduation, the play-through: TTYD_LABS=boss_rush2 only. From Rogueport's plaza by a "
         "controller: Start, the Settings tab, A: Modes > Battles > Start Boss Rush 2.0, A twice. All 16 remixed "
         "bosses (the auto-battler, god mode) with their phases, the result card, Mario back as he was",
         lab_env("boss_rush2", RUSH2_ROW), dict(SET), inp,
         [r"\[pause\] row '" + RUSH2_ROW + "': the cursor on it", r"\[modes\] boss rush 2\.0 started",
          # (no phase 3: god mode's hits end every boss before its third phase, r56)
          r"\[bossrush2\] Lord Crump: the remix begins", r"\[bossrush2\] Lord Crump: phase 2 at turn"] + RUSH2_END +
         [r"\[moderun\] check after Boss Rush 2\.0: stats same, partners same, badges same, items same"],
         RUSH2_NOT, shots_of(inp), timeout=2400)
    # 1b. the review clip: the rush's last two (Start at: Bowser and Kammy, left twice from the start), Normal: in by
    # the menu, Bowser's remix, the way on to the Shadow Queen, hers, the result card, back in Rogueport (the
    # play-through's clip was its first 14 s: the menu, the curtain, one Crump hit, r62; the whole rush is 15 min)
    inp = walk_out() + ["shot clip_start"] + start("pad") + to_modes("pad") + ["shot 01_page"]
    # (Start at is the boss rush's row, four up: Loadout, Difficulty, the boss rush's start, Start at)
    inp += press("pad", "up") * 4 + press("pad", "left") * 2 + ["shot 02_start_at"] + press("pad", "down") * 4
    inp += press("pad", "a") + press("pad", "a")
    inp += ["wait_seq 4 4000", "wait 215", "shot 03_bowser", "wait_seq 2 60000", "wait_seq 4 6000", "wait 215",
            "shot 04_queen", "dev until map=gor_01 120000", "dev until control 1800"]
    inp += results_shot("pad", "05_result") + ["shot clip_end"]
    scen("lab_boss_rush2_clip",
         "Lab boss_rush2, the review clip: started at Bowser and Kammy (the page's Start at row, Normal), their remix, "
         "the rush on to the Shadow Queen, hers, the result card, Mario back in Rogueport",
         lab_env("boss_rush2", RUSH2_ROW), dict(SET), inp,
         [r"\[modes\] boss rush 2\.0 started", r"\[modes\] map \S+: battle \d+ \(step 15",
          r"\[modes\] map \S+: battle \d+ \(step 16"] + RUSH2_END, RUSH2_NOT, shots_of(inp), timeout=1500,
         clip=clip_of("Boss Rush 2.0 (Lab boss_rush2)", "Start menu > Modes > Battles > Boss Rush 2.0, Start at "
                      "Bowser and Kammy -> their remixed fight -> on to the Shadow Queen's -> the result card -> "
                      "Rogueport", 24000))
    # 2. the keyboard: Hard, started at the Shadow Queen, her remix to the end
    inp = walk_out() + to_modes("key") + ["shot 01_page"] + rush2_short("key")
    # (215: the battle's opening pan is on the Shadow Queen, as the look rows' shot; at 400 it had moved on to Mario's
    # side, r62 keys)
    inp += ["wait_seq 4 4000", "wait 215", "shot 04_queen", "dev until map=gor_01 120000", "dev until control 1800"]
    inp += results_shot("key", "05_result")
    scen("lab_boss_rush2_keys",
         "Lab boss_rush2, the keyboard alone: the page's rows by the arrows (Difficulty: Hard; Start at: the Shadow "
         "Queen), Start Boss Rush 2.0 with Space twice; her remix fought to the end; the result card; back",
         lab_env("boss_rush2", RUSH2_ROW), dict(SET), inp,
         [r"\[modes\] boss rush 2\.0 started", r"\[bossrush2\] .*: the remix begins \(Hard\)",
          r"\[modes\] map \S+: battle \d+ \(step 16"] + RUSH2_END, RUSH2_NOT, shots_of(inp), timeout=1500,
         group="labs_a_input")
    # 3. touch upright: started, left in Lord Crump's fight by the touch Start twice
    inp = walk_out() + to_modes("touch") + ["shot 01_page"] + pick_row("touch")
    inp += ["wait_seq 4 4000", "wait 400", "shot 02_crump"] + battle_leave("touch")
    inp += ["dev until map=gor_01 6000", "dev until control 1800", "dev wait 30", "shot 03_back"]
    scen("lab_boss_rush2_touch_portrait",
         "Lab boss_rush2 on a phone held upright (the touch build): in by the touch controls, Lord Crump's fight left "
         "by the touch Start twice: the rush stopped, back in Rogueport as he was",
         lab_env("boss_rush2", RUSH2_ROW, {"TTYD_TOUCH_DEVICE": PORTRAIT}), dict(SET), inp,
         [r"\[modes\] boss rush 2\.0 started", r"\[modes\] leave asked in a battle: Leave Boss Rush 2\.0",
          r"\[modes\] leave: Boss Rush 2\.0 \(in its battle\)", r"\[modes\] boss rush 2\.0 stopped at step 1",
          r"\[modes\] back at .* in gor_01"], [r"\[flows\] (FAIL|STUCK)", r"\[moderun\] control not back"],
         shots_of(inp), timeout=600, build="touch", group="labs_a_input")
    # 4. the mouse (4:3): the row and its confirm by clicks; the whole rush
    inp = walk_out() + to_modes("mouse") + ["shot 01_page"] + pick_row("mouse", row=RUSH2_ROW)
    inp += ["wait_seq 4 4000", "wait 400", "shot 02_first_boss", "dev until map=gor_01 260000",
            "dev until control 1800"] + results_shot("mouse", "03_result")
    scen("lab_boss_rush2_mouse",
         "Lab boss_rush2, the mouse (4:3, 960x720): a right click, the Settings tab, Start Boss Rush 2.0 and its "
         "confirm by clicks; the whole rush to its result card",
         lab_env("boss_rush2", RUSH2_ROW), dict(SET, **SIZES["43"]), inp,
         [r"\[menu\] right click in the field: Start", r"\[modes\] boss rush 2\.0 started"] + RUSH2_END, RUSH2_NOT,
         shots_of(inp), timeout=2400, group="labs_a_input")

    def body():
        lk = ("de", "fr", "es", "it")
        inp = walk_out() + start("pad") + to_modes("pad") + ["shot 01_page"] + langs_shot("01_page", lk)
        inp += rush2_short("pad") + ["wait_seq 4 4000", "wait 215", "dev until message typed 600", "shot 04_queen"] + langs_shot("04_queen", lk)
        inp += ["dev until map=gor_01 120000", "dev until control 1800"]
        return inp + results_shot("pad", "05_result", lk)
    looks("boss_rush2", "the page (its Difficulty and Start at rows), the Shadow Queen's remix under the run's box, the "
          "result card", lab_env("boss_rush2", RUSH2_ROW), dict(SET), body,
          [r"\[modes\] boss rush 2\.0 started"] + RUSH2_END[:2], RUSH2_NOT, 1500)

    def plain(dev):
        """the keys row's run by that device: Hard, started at the Shadow Queen, her remix to the end"""
        inp = walk_out() + start(dev) + to_modes(dev) + ["shot 01_page"] + rush2_short(dev)
        inp += ["wait_seq 4 4000", "wait 215", "shot 04_queen", "dev until map=gor_01 120000", "dev until control 1800"]
        return inp + results_shot(dev, "05_result")
    # (the upright phone is lab_boss_rush2_touch_portrait's, left in Crump's fight: this one plays the page's rows
    # and a whole fight by touch too)
    more_looks("boss_rush2", "the page (Difficulty Hard, Start at the Shadow Queen), her remix, the result card",
               lab_env("boss_rush2", RUSH2_ROW), dict(SET), plain,
               [r"\[modes\] boss rush 2\.0 started", r"\[bossrush2\] .*: the remix begins \(Hard\)",
                r"\[modes\] map \S+: battle \d+ \(step 16"] + RUSH2_END, RUSH2_NOT, 1500,
               which=("ja", "phone_land", "phone_port"))
    off_scen("boss_rush2", RUSH2_ROW, "the Battles page has no Boss Rush 2.0",
             [r"\[modes\] boss rush 2\.0 started", r"\[bossrush2\]"])


# ---------------------------------------------------------------- This week

WEEK_PUZZLE = "Modes/Daily/Play today's puzzle"
WEEK_PAGE = "Modes/Daily/Everything and the boards"
WEEK_RAID = "Modes/Daily/Play the raid"
OFFLINE = {"TTYD_ONLINE_RELAY": " ", "TTYD_ONLINE_SERVICES": " "}
WEEK_NOT = [r"\[moderun\] control not back", r"\[flows\] (FAIL|STUCK)", r"\[thisweek\] boards: fetching"]


def week_body(dev, look=()):
    """today's puzzle played; the page of them all; the raid asked for alone (Raid 2.0's Showdown for one: it begins
    once the menu is closed; it was refused alone before Raid 2.0, so 05 was the refusal)"""
    inp = walk_out() + ["shot clip_start"] + start(dev) + to_modes(dev) + ["shot 01_page"]
    inp += (langs_shot("01_page", look) if look else []) + pick_row(dev, row=WEEK_PUZZLE)
    inp += ["wait_seq 4 4000", "wait 400", "shot 02_puzzle"] + (langs_shot("02_puzzle", look) if look else [])
    # (the puzzle's results screen comes once the field has settled, 60-90 frames after control: r60's Start at 60
    # frames opened the menu first, the screen came as it closed and took the next presses; now waited for, shot,
    # closed by B as a player does)
    inp += ["wait_seq 2 30000", "dev until control 1800"] + results_shot(dev, "03_results", look)
    inp += ["shot 03_after"]
    inp += to_modes(dev) + pick_row(dev, confirm_row=False, row=WEEK_PAGE) + ["dev wait 60", "shot 04_all_of_them"]
    inp += (langs_shot("04_all_of_them", look) if look else [])
    inp += close(dev) + ["dev wait 30"] + to_modes(dev) + pick_row(dev, row=WEEK_RAID)
    # (400: the answer said on the page; at 30 the still caught the page's fade to black, mean 0.00)
    inp += ["dev wait 400", "shot 05_raid_solo"]
    inp += close(dev)
    return inp


def week():
    rows = WEEK_PUZZLE + "|" + WEEK_PAGE + "|" + WEEK_RAID
    must = [r"\[pause\] This week: The puzzle begins once the menu is closed", r"\[puzzles\] \d+ \(.*\) started",
            r"\[puzzles\] \d+ (solved|failed) in \d+ turns.*: back to gor_01",
            r"\[thisweek\] the page of them all: raid boss \S.*, puzzle \d+, run [0-9A-Z]{3}-[0-9A-Z]{3}",
            r"\[thisweek\] boards: no relay in this build \(offline: the rest is shown\)",
            r"\[pause\] This week: The raid begins once the menu is closed", r"\[raid\] week \d+: .*, 1 players, Showdown"]
    for dev, name, what, extra, build, sz, grp in (
            ("pad", "play", "graduation, the play-through by a controller", {}, None, {}, None),
            ("key", "keys", "the keyboard alone", {}, None, {}, "labs_a_input"),
            ("touch", "touch_portrait", "a phone held upright (the touch build)", {"TTYD_TOUCH_DEVICE": PORTRAIT},
             "touch", {}, "labs_a_input"),
            ("mouse", "mouse", "the mouse (4:3): every row by clicks", {}, None, SIZES["43"], "labs_a_input")):
        inp = week_body(dev)
        if dev == "pad":
            inp.insert(inp.index("shot 03_after") + 1, "shot clip_end")
        scen(f"lab_this_week_{name}",
             f"Lab this_week, {what}: TTYD_LABS=this_week only, offline (the relay blanked: the boards can't come, "
             f"the rest is from the date). From Rogueport's plaza: Start, the Settings tab, A: Modes > Every day; Play "
             f"today's puzzle, A twice: the puzzle played (the auto-battler) to its end, back in Rogueport; Everything "
             f"and the boards: the page of them all, back; Play the raid alone: Showdown for one begins as the menu "
             f"closes",
             lab_env("this_week", rows, dict(OFFLINE, **extra), watch=dev == "pad"), dict(SET, **sz), inp,
             must + ([r"\[moderun\] Raid boss started", r"\[moderun\] check after Battle puzzles: .*story same"]
                     if dev == "pad" else []), WEEK_NOT,
             shots_of(inp), timeout=900, build=build, group=grp,
             clip=clip_of("This week (Lab this_week): today's puzzle", "Start menu > Modes > Every day > Play today's "
                          "puzzle -> the puzzle played -> back in Rogueport") if dev == "pad" else None)
    looks("this_week", "the Every day page, today's puzzle, the page of them all, the solo raid's start",
          lab_env("this_week", rows, OFFLINE, watch=False), dict(SET),
          lambda: week_body("pad", ("de", "fr", "es", "it")), must[:2] + must[3:5], WEEK_NOT, 900)
    more_looks("this_week", "the Every day page, today's puzzle, the page of them all, the solo raid's start",
               lab_env("this_week", rows, OFFLINE, watch=False), dict(SET), week_body, must, WEEK_NOT, 900)
    off_scen("this_week", WEEK_PAGE, "the Every day page has no This week", [r"\[thisweek\]", r"This week: "])


# ---------------------------------------------------------------- Curtain call

CURTAIN_ROW = "Modes/Story/Replay the curtain call"
WRAPPED_ROW = "Modes/Story/Show your Wrapped"
CURTAIN_MUST = [r"^\[curtain\] start \(again\) from gor_01", r"^\[curtain\] \d+ performers",
                r"^\[curtain\] bow: ", r"^\[curtain\] the finale: everyone bows", r"^\[curtain\] done",
                # (v2: each performer framed big, at the stage's size, and A / a click is Next)
                r"^\[curtain\] on stage: \S+, \d+ tall at scale", r"^\[curtain\] camera on ", r"^\[curtain\] next",
                r"^\[curtain\] finale card: .*, playbill \d+%"]
WRAPPED_MUST = [r"^\[wrapped\] card: time ", r"^\[wrapped\] closed"]
CURTAIN_NOT = [r"\[curtain\] (no room|.* didn't load|no stage|test refused)", r"\[flows\] (FAIL|STUCK)"]


def curtain_body(dev, look=(), skip=False):
    # (the clip from the stage's room to Rogueport again: r62's opened on 13 s of the Start menu's tabs and ran 99 s)
    inp = walk_out() + start(dev) + to_modes(dev) + ["shot 01_page"]
    inp += (langs_shot("01_page", look) if look else []) + pick_row(dev, confirm_row=False, row=CURTAIN_ROW)
    # (the stage is a battle scene (seq 4: never "map ready"): its start, then its fade-in over; at map=gor_cc
    # alone clip_start was black, r_b1119)
    inp += ["dev until map=gor_cc 3000", "dev until battle start 600", "dev wait 90", "shot clip_start",
            "dev wait 210", "shot 02_stage"]
    inp += langs_shot("02_stage", look) if look else []
    if skip:
        # (the first performer's card, then B or the Skip key skips; A is Next. r62: a skip from the stage left the
        # touch row no 03_bows to judge)
        inp += ["dev wait 420", "shot 03_bows"] + (langs_shot("03_bows", look) if look else [])
        inp += press(dev, "b", 30)
    else:
        # a performer's turn, close: the card high, then Next (A, or a click on the stage) to the following one
        inp += ["dev wait 420", "shot 03_bows"] + (langs_shot("03_bows", look) if look else [])
        inp += (["tap 0.5 0.6", "dev wait 30"] if dev == "mouse" else press(dev, "a", 30))
        inp += ["dev wait 200", "shot 03b_next", "dev wait 600"]
    inp += ["dev until map=gor_01 12000", "dev wait 40", "shot clip_end", "dev until control 1800", "dev wait 60",
            "shot 04_back"]
    # the same page's other row: the Wrapped card, A puts it away
    inp += to_modes(dev) + pick_row(dev, confirm_row=False, row=WRAPPED_ROW) + ["dev wait 120", "shot 05_wrapped"]
    inp += langs_shot("05_wrapped", look) if look else []
    # (the mouse: a click on the card's Close key, flows' "wrapped:Close"; r56: a click in the middle is no key)
    inp += (["dev click wrapped:Close", "dev wait 30"] if dev == "mouse" else press(dev, "a", 30))
    inp += ["dev wait 60", "shot 06_field"]
    return inp


def curtain():
    rows = CURTAIN_ROW + "|" + WRAPPED_ROW
    # (a finished file's numbers, as a played one has them: the TTYD_STORY start has none, and the Wrapped card read
    # all zeros and "None yet", r62. stats_pc.c's testFile: ~38 h, Goombella the favorite, Power Bounce (0xF2) the
    # most-worn badge, Hooktail (boss 3) the toughest)
    env = dict(TTYD_PARTY="1,2,3,4,5,6,7",
               TTYD_STATS_SEED="play_frames=8208000,battles_won=412,superguards=187,coins=9640,game_overs=3,"
                               "partner1=520,partner2=210,partner3=380,partner4=160,partner5=140,partner6=90,"
                               "partner7=75,badge242=96,boss3=4,boss19=2")
    for dev, name, what, extra, build, sz, grp, skip in (
            ("pad", "play", "graduation, the play-through by a controller: the whole curtain call", {}, None, {}, None,
             False),
            ("key", "keys", "the keyboard alone: the whole curtain call", {}, None, {}, "labs_a_input", False),
            ("touch", "touch_portrait", "a phone held upright: the curtain call skipped by the touch A",
             {"TTYD_TOUCH_DEVICE": PORTRAIT}, "touch", {}, "labs_a_input", True),
            ("mouse", "mouse", "the mouse (4:3): the rows by clicks, the Wrapped card put away by a click", {}, None,
             SIZES["43"], "labs_a_input", False)):
        inp = curtain_body(dev, skip=skip)
        must = ([r"^\[curtain\] start \(again\) from gor_01", r"^\[curtain\] skipped"] if skip else CURTAIN_MUST)
        scen(f"lab_curtain_call_{name}",
             f"Lab curtain_call, {what}. TTYD_LABS=curtain_call only; the finished file, every partner. Start, the "
             f"Settings tab, A: Modes > After the story > Replay the curtain call, A: the stage, the performers' bows, "
             f"the finale, back in Rogueport; then Show your Wrapped: the card, put away",
             lab_env("curtain_call", rows, dict(env, **extra), fight=False, watch=False, exit_frames=40000),
             dict(SET, **sz), inp,
             must + WRAPPED_MUST + [r"\[pause\] row '" + CURTAIN_ROW + r"(\|[^']*)?': the cursor on it"],
             CURTAIN_NOT + ([r"^\[curtain\] done"] if skip else [r"^\[curtain\] skipped"]), shots_of(inp),
             timeout=900, build=build, group=grp,
             clip=clip_of("Curtain call (Lab curtain_call)", "Start menu > Modes > After the story > Replay the curtain "
                          "call -> the bows, the finale -> back in Rogueport") if dev == "pad" else None)
    looks("curtain_call", "the After the story page, the stage, the bows, the Wrapped card",
          lab_env("curtain_call", rows, env, fight=False, watch=False, exit_frames=40000), dict(SET),
          lambda: curtain_body("pad", ("de", "fr", "es", "it")), CURTAIN_MUST + WRAPPED_MUST, CURTAIN_NOT, 900)
    more_looks("curtain_call", "the After the story page, the stage, the bows, the Wrapped card",
               lab_env("curtain_call", rows, env, fight=False, watch=False, exit_frames=40000), dict(SET),
               curtain_body, CURTAIN_MUST + WRAPPED_MUST, CURTAIN_NOT, 900)
    off_scen("curtain_call", CURTAIN_ROW, "the After the story page has no curtain call or Wrapped",
             [r"^\[curtain\] start", r"^\[wrapped\] card"])


# ---------------------------------------------------------------- Your own Troubles

TROUBLE_ROW = "Modes/Story/Player Troubles"
TROUBLE_NOT = [r"\[trouble\] .*(NOT|ACCEPTED)", r"\[trouble\] test", r"\[flows\] (FAIL|STUCK)"]


def trouble_body(dev, look=()):
    """the Player Troubles switch on from the Start menu; the Trouble Center's board in gor_02 (its notice board,
    A_i04_keizi), the player's Trouble taken; the requester (a Toad in Rogueport's plaza) given the Mushroom: paid"""
    inp = ["dev wait 240"] + start(dev) + to_modes(dev) + ["shot 01_row"] + press(dev, "right", 20)
    inp += ["shot 02_row_on"] + (langs_shot("02_row_on", look) if look else []) + close(dev)
    # Gus beaten (GSWF_GOR02_GUS_DEFEATED 1213), as a real post-game file has him: a TTYD_STORY start leaves him at
    # (-82 134) with his center wall (A_center_kabe_atr, x -70 z 107..164) up, the only way from w_bero into the
    # east alley, so every walk to the Trouble Center stopped at -81 106 (r62). Set before the warp: tozokudan1_init
    # opens the wall as the room loads. Then the alley by z 135, and the Center's front door (A_ie_04_doa01, x
    # 229..272 at z 44, faces +z) by A, as full_run/02 enters Frankly's.
    inp += ["flag 1213", "practice warp gor_02", "wait_map gor_02 900", "dev until control 1800", "where",
            "walk_to -120 135 900", "walk_to 20 135 600", "walk_to 250 110 600", "where",
            "walk_to A_ie_04_doa01 stop 600", "hold up 8"] + press(dev, "a", 60) + [
            "dev until control 1800", "where",
            "walk_to A_i04_keizi stop 900", "where", "hold up 6", "shot clip_start", f"dev {D(dev, 'a')}",
            "dev until choice 900", "dev wait 20", "shot 03_board"] + (langs_shot("03_board", look) if look else [])
    inp += press(dev, "down") + press(dev, "a", 30)
    inp += ["dev until choice 900", "dev wait 20", "shot 04_take"] + (langs_shot("04_take", look) if look else [])
    inp += press(dev, "a", 30) + ["dev until control 1800", "dev wait 30"]
    inp += ["practice warp gor_01", "wait_map gor_01 900", "dev until control 1800", "talk pc_ptr_client",
            "dev wait 120", "shot 05_requester"] + (langs_shot("05_requester", look) if look else [])
    inp += press(dev, "a", 90) * 3 + ["dev until control 1800", "dev wait 60", "shot 06_paid", "shot clip_end"]
    return inp


def troubles():
    # the player's Trouble made as the Troubles page makes it (its F1 tool page: TTYD_TROUBLE_TEST makes, exports and
    # reads it back); the run after it plays it from the board with that user folder
    scen("lab_troubles_make",
         "Lab troubles: the player's Trouble made on the Your Troubles page (a tool page; TTYD_TROUBLE_TEST=deliver "
         "does what its buttons do): a Mushroom to the Toad in Rogueport's plaza, 10 coins; written to troubles.txt for "
         "lab_troubles_* (run this first in the same run)",
         {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_LABS": "troubles", "TTYD_TROUBLE_TEST": "deliver",
          "TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 600}, dict(SET, player_troubles=1), ["wait 400", "end"],
         [r"^\[trouble\] made deliver: PCTROUBLE1:", r"^\[trouble\] exported: written"], TROUBLE_NOT[:1], (),
         timeout=200)
    # (TTYD_GSWF 5374, GSWF_TROUBLE_LECTURE_HEARD: a file at story 405 has heard the Trouble Center's rules; TTYD_STORY
    # sets the story alone, so without it the board's first A plays the lecture (gor_irai.c) and returns before the
    # Player Troubles are listed). TTYD_ITEMS is an item ID: 0x94 = ITEM_MUSHROOM, the Trouble's "bring a Mushroom"
    # (it was "1", item 1, so the requester said "not yet" in r64_rowfix1). TTYD_AUTO_CHOICE ":p" leaves the board's
    # and the take's choices to the script's presses (AUTO_TEXT would answer row 0, a game Trouble)
    env = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_GSWF": "5374", "TTYD_LABS": "troubles",
           "TTYD_AUTO_TEXT": "1", "TTYD_AUTO_TEXT_DELAY": "40",
           "TTYD_AUTO_CHOICE": "pc_ptr_board_sel:p,pc_ptr_take_sel:p", "TTYD_ITEMS": "0x94", "TTYD_PAUSE_ROW": TROUBLE_ROW,
           "TTYD_EXIT_FRAMES": 30000}
    must = [r"\[items\] TTYD_ITEMS: 148 \(0x94\) given", r"\[trouble\] \d+ of your Troubles read",
            r"\[pause\] row '" + TROUBLE_ROW + "': the cursor on it",
            r"\[trouble\] board: Player Troubles listed", r"\[trouble\] taken: deliver ",
            r"\[trouble\] requester 0 set in gor_01", r"\[trouble\] goal met: deliver", r"\[trouble\] reward: coins 10$"]
    for dev, name, what, extra, build, grp in (
            ("pad", "play", "graduation, the play-through by a controller", {}, None, None),
            ("key", "keys", "the keyboard alone", {}, None, "labs_a_input"),
            ("touch", "touch_portrait", "a phone held upright (the touch build)", {"TTYD_TOUCH_DEVICE": PORTRAIT},
             "touch", "labs_a_input")):
        inp = trouble_body(dev)
        scen(f"lab_troubles_{name}",
             f"Lab troubles, {what}: TTYD_LABS=troubles only, the player's Trouble from lab_troubles_make. Start, the "
             f"Settings tab, A: Modes > After the story > Player Troubles turned on (right); Practice's warp to the "
             f"Trouble Center's room; its board read (A): the Player Troubles listed, the player's picked and taken; "
             f"back in the plaza, its requester talked to with the Mushroom in the pouch: paid 10 coins",
             dict(env, **extra), dict(SET, player_troubles=0), inp, must, TROUBLE_NOT, shots_of(inp), timeout=600,
             build=build, group=grp, user_from="lab_troubles_make",
             clip=clip_of("Your own Troubles (Lab troubles)", "the Trouble Center's board with the player's Trouble -> "
                          "taken -> its requester paid", 12000) if dev == "pad" else None)
    looks("troubles", "the Player Troubles row, the board, the take, the requester",
          env, dict(SET, player_troubles=0), lambda: trouble_body("pad", ("de", "fr", "es", "it")), must, TROUBLE_NOT,
          600, user_from="lab_troubles_make")
    off_scen("troubles", TROUBLE_ROW, "the After the story page has no Player Troubles",
             [r"\[trouble\] (requester|taken|board: Player)"])


# ---------------------------------------------------------------- Modes on the title screen

TITLE_ROW = "Modes/Battles/Fight"
TITLE_MUST = [r"(?s)^\[title\] chosen: Modes \(of 4 buttons\).*^\[title\] Modes: the hub over the title"
              r".*^\[title\] Modes: Boss refights picked: into it from the hold room"
              r".*^\[title\] Modes: Boss refights on.*^\[modes\] refight won at step"
              r".*^\[title\] Modes: back to the title.*^\[title\] Modes: back on the list"
              r".*^\[title\] Modes: the hub closed: back to the title's buttons"]
TITLE_NOT = ["the hold room shown", "hidden too long", "didn't start", "Mario never free", r"\[autosave\] file",
             r"\[resume\] written", "STUCK", r"\[flows\] FAIL"]


def title_body(dev, look=()):
    inp = ["wait_seq 1 2000", "wait 420"] + start(dev) + ["shot clip_start"]
    if dev == "mouse":
        inp += [f"dev {D('key', 'start')}", "dev wait 40", "tap 0.415 0.875", "dev wait 20", "tap 0.415 0.875",
                "dev wait 150"]
    else:
        inp += press(dev, "start", 40) + ["shot 01_buttons"] + press(dev, "right", 20) + press(dev, "a", 150)
    inp += ["shot 02_hub"] + (langs_shot("02_hub", look) if look else []) + pick_row(dev, row=TITLE_ROW)
    inp += ["wait_seq 4 4000", "wait 400", "shot 03_refight", "wait_seq 2 30000", "wait 600", "shot 04_list"]
    inp += (langs_shot("04_list", look) if look else []) + ["shot clip_end"]
    # the hub opens again where $TTYD_PAUSE_ROW puts it, Boss refights' Fight on the right page: B to Battles' left
    # page, B to the Modes page, B again closes it (r56: one B left it on the Modes page; gate1213b: two left it there)
    back = ["back", "dev wait 60"] if dev == "mouse" else press(dev, "b", 60)
    inp += back + back + ["shot 05_modes_page"] + back + ["dev wait 30", "shot 06_buttons", "dev wait 30"]
    return inp


def title():
    env = {"TTYD_TITLE_MENU": "1", "TTYD_LABS": "title_modes", "TTYD_AUTO_TEXT": "1", "TTYD_PAUSE_ROW": TITLE_ROW,
           "TTYD_EXIT_FRAMES": 20000, **FIGHT}
    for dev, name, what, extra, build, sz, grp in (
            ("pad", "play", "graduation, the play-through by a controller", {}, None, {}, None),
            ("key", "keys", "the keyboard alone (Enter, the arrows, Space, Esc)", {}, None, {}, "labs_a_input"),
            ("touch", "touch_portrait", "a phone held upright (the touch build)", {"TTYD_TOUCH_DEVICE": PORTRAIT},
             "touch", {}, "labs_a_input"),
            ("mouse", "mouse", "the mouse (4:3): the Modes button and the rows by clicks", {}, None, SIZES["43"],
             "labs_a_input")):
        inp = title_body(dev)
        scen(f"lab_title_modes_{name}",
             f"Lab title_modes, {what}: TTYD_LABS=title_modes only. The title screen: Start, the Modes button (right), "
             f"A: the Modes hub over the title; Battles > Boss refights' Fight, A twice: the refight from the hold room, "
             f"won (the auto-battler, god mode); back to the title's Modes list; B: the title's buttons",
             dict(env, **extra), dict(SET, **sz), inp, TITLE_MUST, TITLE_NOT, shots_of(inp), timeout=600,
             build=build, group=grp,
             clip=clip_of("Modes on the title screen (Lab title_modes)", "the title's Modes button -> the hub -> a "
                          "refight won -> back on the title's list", 12000) if dev == "pad" else None)
    looks("title_modes", "the title's buttons with Modes, the hub over the title, the refight, the list after it",
          env, dict(SET), lambda: title_body("pad", ("de", "fr", "es", "it")), TITLE_MUST, TITLE_NOT, 600)
    # (the sideways phone is title_modes_touch's; Japanese on the JP release's own title)
    more_looks("title_modes", "the title's buttons with Modes, the hub over the title, the refight, the list after it",
               env, dict(SET), title_body, TITLE_MUST, TITLE_NOT, 600, which=("ja",))
    inp = ["wait_seq 1 2000", "wait 420"] + start("pad") + press("pad", "start", 40) + ["shot 01_buttons"]
    inp += press("pad", "right", 20) + ["shot 02_next"] + press("pad", "a", 120) + ["shot 03_opened", "back",
                                                                                  "dev wait 60"]
    scen("lab_title_modes_off",
         "Lab title_modes OFF (TTYD_LABS=none): the title's buttons are Play, Multiplayer and Settings (no Modes): right "
         "from Play is Multiplayer, chosen with A",
         {"TTYD_TITLE_MENU": "1", "TTYD_LABS": "none", "TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 4000}, dict(SET),
         inp, [r"\[title\] chosen: Multiplayer \(of 3 buttons\)"],
         [r"\[title\] Modes", r"of 4 buttons", r"\[flows\] (FAIL|STUCK)"], shots_of(inp), timeout=300,
         group="labs_a_off")


# ---------------------------------------------------------------- Ghost races

RACE_ROW = "Modes/Runs/Race a ghost"
STOP_ROW = "Modes/Runs/Stop the race"


def races():
    # a replay recorded with its ghost track (as Practice > Replays records one): ghost_race_record's route, saved
    # into the user folder's replays, where Race a ghost lists it
    scen("lab_ghost_races_record",
         "Lab ghost_races: a replay recorded (its ghost track with it) from the full run's segment 5 checkpoint, out of "
         "Frankly's house and down the pipe to the sewers (tests/port/input/ghost_race_route.txt), saved after 4800 "
         "frames into the user folder's replays for lab_ghost_races_* (run this first in the same run)",
         {"TTYD_AUTO_TEXT": 1, "TTYD_AUTO_CHOICE": "mac_0_121_02_yesno:1", "TTYD_LOAD_SAVE": "{out}/user/start.gci",
          "TTYD_REPLAY_RECORD": "1", "TTYD_REPLAY_FRAMES": "4800", "TTYD_REPLAY_EXIT": "1", "TTYD_LABS": "ghost_races"},
         {}, "tests/port/input/ghost_race_route.txt", [r"^\[replay\] saved .*replays/.*\.pcreplay \(4800 frames\)"],
         [r"no ghost"], (), timeout=300,
         user_gen=[{"script": "tools/port/full_run_card.py", "args": ["05_blooper"],
                    "dest": "USA/Card A/01-G8ME-mariost_save_file.gci"},
                   {"script": "tools/port/full_run_card.py", "args": ["05_blooper"], "dest": "start.gci"}])
    child = "TTYD_INPUT={repo}/tests/port/input/lab_ghost_race_play.txt;TTYD_PAUSE_ROW=" + STOP_ROW
    must = [r"\[pause\] row '" + RACE_ROW + "': the cursor on it", r"^\[restart\] for the next program: TTYD_INPUT=",
            r"^\[ghost\] racing '.*': \d+ samples", r"^\[ghost\] split \d+: tik_01, [-+]\d+\.\d+ s against the ghost",
            r"\[pause\] row '" + STOP_ROW + "': the cursor on it",
            r"(?s)^\[restart\] the program started ended \(0\).*^\[restart\] the program started ended \(0\)"]
    not_ = [r"has no ghost to race", r"\[ghost\] test: the race didn't begin", r"\[ghost\] test: done",
            r"\[flows\] (FAIL|STUCK)"]
    for dev, name, what, extra, build, sz, grp in (
            ("pad", "play", "graduation, the play-through by a controller", {}, None, {}, None),
            ("key", "keys", "the keyboard alone (the race itself by the route's script)", {}, None, {}, "labs_a_input"),
            ("touch", "touch_portrait", "a phone held upright (the touch build)", {"TTYD_TOUCH_DEVICE": PORTRAIT},
             "touch", {}, "labs_a_input"),
            ("mouse", "mouse", "the mouse (4:3): the row and its confirm by clicks", {}, None, SIZES["43"],
             "labs_a_input")):
        inp = (walk_out() + start(dev) + to_modes(dev) + ["shot 01_race_row"] + pick_row(dev, row=RACE_ROW) +
               ["dev wait 6000"])
        scen(f"lab_ghost_races_{name}",
             f"Lab ghost_races, {what}: TTYD_LABS=ghost_races only, lab_ghost_races_record's replay in the user folder. "
             f"Rogueport: Start, the Settings tab, A: Modes > Battles > Race a ghost (the replay its value), A twice: "
             f"the game starts again from the replay's start (TTYD_RESTART_WAIT: this program waits for it); there the "
             f"route is played (tests/port/input/lab_ghost_race_play.txt, given by TTYD_RESTART_SET) beside the "
             f"see-through ghost: the race box, the split in the sewers; then Start > Modes > Stop the race, A twice: "
             f"the game starts again as it was before the race (a third program, ended by TTYD_EXIT_FRAMES)",
             {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_LABS": "ghost_races", "TTYD_AUTO_TEXT": "1",
              "TTYD_AUTO_CHOICE": "mac_0_121_02_yesno:1", "TTYD_PAUSE_ROW": RACE_ROW, "TTYD_RESTART_WAIT": "1",
              "TTYD_RESTART_SET": child, "TTYD_GHOST_RACE_EXIT": "20000", "TTYD_EXIT_FRAMES": 3000, **extra},
             dict(SET, **sz), inp, must, not_, shots_of(inp), timeout=900, build=build, group=grp,
             user_from="lab_ghost_races_record")
    off_scen("ghost_races", RACE_ROW, "the Battles page has no Ghost races", [r"\[ghost\] racing"])


# ---------------------------------------------------------------- Your levels

LEVELS_ROW = "Tools/Editors/Your levels"
LEVELS_MUST = [r"\[level test\] playing ", r"\[levels\] play: ", r"\[levels\] .*: won in \d+ frames",
               r"\[level test\] the results card is the player's", r"\[levels\] results card up: 2 keys",
               r"\[levels\] results card: Play again \(({how})\)", r"\[levels\] results card: Leave \(({how})\)",
               r"(?s)\[levels\] results card: Play again \(({how})\).*\[levels\] [^\n]*: won in \d+ frames"
               r".*\[levels\] results card up: 2 keys.*\[levels\] results card: Leave",
               r"\[levels\] the hold over"]
LEVELS_NOT = [r"\[flows\] (FAIL|STUCK)", r"\[levels\] .*: no start", r"evtmgrCmd", r"OSPanic"]
# the card's keys clicked where the card draws them (flows' "card:NAME", levels_aurora.c's portLevelCardKeyAt): its
# key row moves with its lines (a Best and a new best line come and go between plays)
CARD_AGAIN_AT = "card:Play_again"
CARD_LEAVE_AT = "card:Leave"


LEVEL_WALK = ["dev until level started 3000", "dev wait 30", "walk_to 30 160 600"]


def levels_card(dev, look=()):
    """the level (made, saved and added back from its code by TTYD_LEVEL_TEST, the editor's and the page's work:
    tool windows) played and won; its results card: Play again; won again; Leave"""
    # (TTYD_LEVEL_TEST's level starts 100 right of the noose with its coins 60 and 90 further: walked to each play,
    # its timer's line up meanwhile; at Mario's feet it was won in its first frame, r62)
    inp = LEVEL_WALK + ["dev until pick 6000", "dev wait 30", "shot 01_results"] + (
        langs_shot("01_results", look) if look else [])
    if dev == "mouse":
        inp += [f"dev click {CARD_AGAIN_AT}", "dev wait 30"]
    else:
        inp += press(dev, "a", 30)
    # (the level is won again in two frames, the card back at once: no closed frame to wait for, r56; the log's
    # order proves the second play)
    inp += ["dev wait 60"] + LEVEL_WALK + ["dev until pick 6000", "dev wait 30", "shot 02_again"]
    if dev == "mouse":
        inp += [f"dev click {CARD_LEAVE_AT}", "dev wait 30"]
    else:
        inp += press(dev, "right") + ["shot 03_leave_chosen"] + press(dev, "a", 30)
    return inp + ["dev until pick closed 300", "dev until control 1800", "dev wait 60", "shot 04_back"]


def levels():
    env = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_LABS": "levels", "TTYD_LEVEL_TEST": "1",
           "TTYD_LEVEL_TEST_KEYS": "1", "TTYD_EXIT_FRAMES": 20000}
    for dev, name, what, extra, build, sz, grp, how in (
            ("pad", "play", "graduation, the play-through by a controller (the stick or the d-pad and A)", {}, None, {},
             None, "A"),
            ("key", "keys", "the keyboard alone (the arrows and Space)", {}, None, {}, "labs_a_input", "A"),
            ("touch", "touch_portrait", "a phone held upright (the touch build): the touch stick and A",
             {"TTYD_TOUCH_DEVICE": PORTRAIT}, "touch", {}, "labs_a_input", "A"),
            ("mouse", "mouse", "the mouse (16:9): a click on each key", {}, None, SIZES["169"], "labs_a_input",
             "pointer")):
        # (map ready first: with no pad to attach, the keys' and the mouse's clip_start was the load's black frame)
        inp = start(dev) + ["dev until map ready 600", "shot clip_start"] + levels_card(dev) + ["shot clip_end"]
        scen(f"lab_levels_{name}",
             f"Lab levels, {what}: TTYD_LABS=levels only. A level made in Rogueport (its start right of the gallows, two "
             f"coins a few steps on, the goal "
             f"Collect), saved, shared as a code and added back (TTYD_LEVEL_TEST does the editor's and the Your levels "
             f"page's buttons: tool windows) and played: its timer's line in the modes' box, the coins taken, won; the "
             f"results card in the game's look (levels_aurora.c, the UI kit): Play again, won again; Leave: the hold "
             f"over, Mario back in Rogueport",
             dict(env, **extra), dict(SET, **sz), inp, [m.format(how=how) for m in LEVELS_MUST], LEVELS_NOT,
             shots_of(inp), timeout=600, build=build, group=grp,
             clip=clip_of("Your levels (Lab levels): a level played, its results card", "the level won -> the results "
                          "card (Play again) -> won again -> Leave -> Rogueport", 12000) if dev == "pad" else None)
    # looks: played from the editor (TTYD_LEVEL_TEST_SHOTS: the editor's stills, the timer, the results with Edit)
    shots_env = dict(env, TTYD_LEVEL_TEST_SHOTS="1")

    def body(dev="pad", lk=("de", "fr", "es", "it")):
        # (the coins 60 and 90 right of the start, so the timer runs until he walks there: played from the editor:
        # flows' "level started", its timer running; r56: nobody walked, nothing was won, no card came)
        inp = start(dev) + LEVEL_WALK + ["dev until pick 6000", "dev wait 30", "shot 01_results"] + langs_shot(
            "01_results", lk)
        inp += press(dev, "right") * 2 + ["shot 02_leave_chosen"] + press(dev, "a", 30)
        # (Leave loads the room again: nothing of the level's left lying in it, r62's stray coin)
        return inp + ["dev until pick closed 300", "dev wait 30", "dev until control 900", "dev wait 60",
                      "shot 03_after"]
    looks("levels", "the editor, its help, the timer's line and keys, the goal's marker, the results card (Play again, "
          "Edit, Leave)", shots_env, dict(SET), body,
          [r"\[levels\] results card up: 3 keys \(Edit among them\)", r"\[levels\] results card: Leave \(A\)"],
          LEVELS_NOT, 600, ui_shots=True)  # (the editor and its help are ImGui tool windows: r60's stills were the field)
    more_looks("levels", "the timer's line and keys, the goal's marker, the results card (Play again, Edit, Leave)",
               shots_env, dict(SET), lambda dev: body(dev, ()),
               [r"\[levels\] results card up: 3 keys \(Edit among them\)", r"\[levels\] results card: Leave \(A\)"],
               LEVELS_NOT, 600, ui_shots=True)
    off_scen("levels", LEVELS_ROW, "the Just for fun page has no Your levels", [r"\[levels\] play: "])


# ---------------------------------------------------------------- the OFF passes of Labs whose rows are their own sets

def more_offs():
    """boss_modes2 (bossmodes2_*), quiz_show (qs_*): their play, input and look rows are hand-written sets; the bar's
    OFF pass for each here. Boss refights' Medals row is boss modes 2.0's (modes.cpp: portModeV2On); the whole Quiz
    party is quiz_show's"""
    off_scen("boss_modes2", "Modes/Battles/Medals", "Boss refights has no Par or Medals rows",
             [r"\[modes2\] "])
    off_scen("quiz_show", "Modes/Party/Start a quiz party", "Party games has no quiz party",
             [r"\[quiz\] (show|round|player)"])
    # raid_v2 (raid2_*): the Raid boss form stays (the shipping raid's), only Showdown's rows go with the Lab
    off_scen("raid_v2", "Modes/Party/Quick join", "the Raid boss form has none of Showdown's rows (Quick join, "
             "Open a lobby, Friends only, Watch a raid)", [r"Showdown \(2\.0\)", r"\[raid\] lobby"])


# ---------------------------------------------------------------- Modes in the world

# (one host stands for them all: the Pit's attendant in tik_06, by the Pit of 100 Trials' pipe, his first pick the
# Pit of 1000, whose seed makes every run the same. The per-mode switches' rows are world_mode_*: each host offers
# only what is on)
WE_HOST = "pc_we_pit"
WE_SET = dict(PIT_SET)
WE_MUST = [r"\[world\] pc_we_pit in tik_06: placed at", r"\[world\] pc_we_pit: talk",
           r"\[world\] pc_we_pit offers: Pit of 1000(,|$)",
           r"\[world\] pc_we_pit: Pit of 1000 \(answer 0\) to start", r"\[world\] pc_we_pit: Mario led to \(-45, 0\)",
           r"\[world\] pc_we_pit: the mode started", r"\[pit1000\] run from tik_06: seed 4242, floor 1",
           r"\[pit1000\] run left, kept on floor 1"]
WE_NOT = [r"\[world\] (the request lapsed|.*not placed|.*not started)", r"\[moderun\] control not back",
          r"font: no glyph for", r"\[flows\] (FAIL|STUCK)"]


def we_env(extra=None, labs="world_entrances,pit1000"):
    # (TTYD_AUTO_CHOICE "p": the host's rows and his question are the player's, answered by the row's own device;
    # the talk's pages turn by TTYD_AUTO_TEXT)
    e = dict(FIELD, **FIGHT, **PIT_HOLD, TTYD_MAP="tik_06", TTYD_PARTY="1", TTYD_LABS=labs,
             TTYD_SET_world_entrances="1", TTYD_AUTO_TEXT="1", TTYD_EXIT_FRAMES=40000, TTYD_MODERUN="1",
             TTYD_AUTO_CHOICE="pc_we_line:p,pc_we_rows:p,pc_we_ask:p,pc_we_q:p")
    e.update(extra or {})
    return e


def we_to_host():
    """the room's first moments over, Mario in front of the attendant facing him (world_mode_rogue's spot)"""
    return ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "goto -175 0 -110", "wait 30", "hold up 4",
            "wait 40", "shot 01_host"]


def we_choose(dev, row):
    """the talk's choice's first row as that device picks it: A (the cursor starts on it), or a click or a finger on
    the row (the row the cursor is on: chosen at the first)"""
    if dev == "mouse":
        return [f"dev click choice:{row}", "dev wait 30"]
    if dev == "touch":
        return [f"dev finger choice:{row}", "dev wait 30"]
    return press(dev, "a", 30)


def we_body(dev, look=()):
    """talked to (A: the mouse's player has the keyboard's A for it, the field has no click to talk), his rows: Pit
    of 1000; his question: Start; Mario led to the pipe, the Pit's floor 1, left in its battle, the result"""
    # (the script's own presses that set him there first, then the device plugged in: as off_open does)
    inp = we_to_host() + start(dev)
    inp += [f"dev {D('key' if dev == 'mouse' else dev, 'a')}", "dev until choice 900", "dev until message typed 900",
            "dev wait 24", "shot 02_offer"] + (langs_shot("02_offer", look) if look else [])
    inp += we_choose(dev, 0)
    inp += ["dev until choice 900", "dev until message typed 900", "dev wait 24", "shot 03_ready"]
    inp += (langs_shot("03_ready", look) if look else []) + we_choose(dev, 0)
    inp += pit_shot("04_floor1", 6000) + (langs_shot("04_floor1", look) if look else [])
    inp += battle_leave("key" if dev == "mouse" else dev, look)
    inp += ["dev until map=tik_06 6000", "dev until control 1800"] + results_shot(dev, "05_result", look)
    return inp + ["dev wait 30", "shot 06_back"]


def world():
    choose = [r"\[menu\] choice: tap on row 0 \(selected: 0\), chosen"]
    for dev, name, what, extra, build, sz, grp in (
            ("pad", "play", "graduation, the play-through by a controller", {}, None, {}, None),
            ("key", "keys", "the keyboard alone (Space A, Enter Start)", {}, None, {}, "labs_a_input"),
            ("mouse", "mouse", "the mouse (4:3): the host's rows and his question by clicks (the talk itself and the "
             "battle's leave by the keyboard: the field has no click to talk, a battle no mouse Start)", {}, None,
             SIZES["43"], "labs_a_input"),
            ("touch", "touch_portrait", "a phone held upright (the touch build): the touch A, then fingers on the "
             "rows", {"TTYD_TOUCH_DEVICE": PORTRAIT}, "touch", {}, "labs_a_input"),
            ("touch", "phone_land", "a phone held sideways (the touch build): the touch A, then fingers on the rows",
             {"TTYD_TOUCH_DEVICE": PHONE_LAND}, "touch", {}, "labs_a_input")):
        inp = we_body(dev)
        if dev == "pad":
            inp.insert(inp.index("shot 01_host"), "shot clip_start")
            inp.insert(inp.index("shot 06_back") + 1, "shot clip_end")
        scen(f"lab_world_entrances_{name}",
             f"Lab world_entrances, {what}: TTYD_LABS=world_entrances,pit1000, the setting on, seed 4242. The "
             f"Pit's attendant in tik_06 (Rogueport Underground, by the Pit's pipe): talked to, his line and rows "
             f"(Pit of 1000 first: the Roguelike's Lab is off, so he doesn't offer it), Pit of 1000; his question (Ready? Start), "
             f"Start: Mario led to the pipe, the Pit of 1000's floor 1 (the auto-battler), left in its battle (Start "
             f"twice), the result, Mario back in tik_06",
             we_env(extra), dict(WE_SET, **sz), inp,
             WE_MUST + (choose if dev in ("mouse", "touch") else []) +
             ([r"\[moderun\] check after Pit of 1000: stats same"] if dev == "pad" else []),
             WE_NOT, shots_of(inp), timeout=900, build=build, group=grp,
             clip=clip_of("Modes in the world (Lab world_entrances): the Pit's attendant", "his talk -> Pit of 1000 "
                          "-> Start -> the Pit's floor 1 -> left -> back by him", 12000) if dev == "pad" else None)
    # looks: the talk's texts are set as he is talked to, so each language is a row of its own (a language changed
    # with his window up would show the old one)
    for lang in ("de", "fr", "es", "it"):
        inp = we_body("pad")
        scen(f"lab_world_entrances_look_{lang}_169",
             f"Lab world_entrances, looks in {lang} at 16:9: the attendant, his line and rows, his question, the "
             f"Pit's floor 1, the leave ask, the result", we_env(), dict(WE_SET, menu_language=LANGS[lang],
                                                                         **SIZES["169"]),
             inp, WE_MUST, WE_NOT, shots_of(inp), timeout=900, group="labs_a_look")
    for asp, lang in (("43", "en"), ("219", "en"), ("43_de", "de"), ("219_fr", "fr")):
        inp = we_body("pad")
        a = asp[:3] if asp.startswith("219") else asp[:2]
        scen(f"lab_world_entrances_look_{asp}",
             f"Lab world_entrances, looks at {'4:3' if a == '43' else '21:9'} in {lang}: the attendant, his line and "
             f"rows, his question, the Pit's floor 1, the leave ask, the result",
             we_env(), dict(WE_SET, menu_language=LANGS[lang], **SIZES[a]), inp,
             WE_MUST, WE_NOT, shots_of(inp), timeout=900,
             group="labs_a_look")
    inp = we_body("pad")
    scen("lab_world_entrances_look_ja",
         "Lab world_entrances, looks in Japanese (the JP release: the host's texts in its own Japanese) at 16:9: the "
         "attendant, his line and rows, his question, the Pit's floor 1, the leave ask, the result",
         we_env(), dict(WE_SET, menu_language=LANGS["ja"], **SIZES["169"]), inp, WE_MUST, WE_NOT,
         shots_of(inp), timeout=900, group="labs_a_look", versions=("jp",))
    # off: the Lab off (its setting then has no row and the hosts stand nowhere), and the Lab on with its setting off
    for name, what, labs, extra in (
            ("off", "Lab world_entrances OFF (TTYD_LABS=pit1000: the Lab not among them)", "pit1000", {}),
            ("off_setting", "Lab world_entrances on, its setting off (TTYD_SET_world_entrances=0)",
             "world_entrances,pit1000", {"TTYD_SET_world_entrances": "0"})):
        inp = we_to_host() + start("pad") + press("pad", "a", 90) + ["dev expect control", "shot 02_after_a"]
        scen(f"lab_world_entrances_{name}",
             f"{what}: in tik_06 the Pit's attendant isn't there; A where he would stand starts no talk, Mario stays "
             f"free (and the Pit of 100 Trials' own pipe is as ever)",
             we_env(extra, labs), dict(WE_SET), inp, [r"\[flows\] ok: control", r"\[input\] end"],
             [r"\[world\] pc_we_pit", r"\[world\] .*placed", r"\[flows\] (FAIL|STUCK)"], shots_of(inp), timeout=400,
             group="labs_a_off")


if __name__ == "__main__":
    more_offs()
    rogue()
    glitz()
    pit()
    rush2()
    week()
    curtain()
    troubles()
    title()
    races()
    levels()
    world()
    print("written")
