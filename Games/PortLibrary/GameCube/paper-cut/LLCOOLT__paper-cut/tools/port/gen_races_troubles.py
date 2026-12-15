"""Time trials and Your own Troubles v2 (0.6.0): the scenarios (tests/port/testpass/tt_*.json and trw_*.json, groups
races_v2 and races_v2_play / _input / _look): each from its real entry point by the controller, the keyboard, the
mouse and touch on a phone held upright, its screens in every menu language and at 4:3 and 21:9, a clip of each.
Time trials: Start menu > Settings > Modes > Battles > Start the trial, the course's rooms by the Practice warp (the
route's rooms in order: the checkpoints), the results screen, Try again / Next course / Leave. Troubles: the
Trouble Center board's Write a request in the game's own select windows, the request posted, taken, paid and rated;
Start menu > Modes > After the story > Your Troubles. usage: python tools/port/gen_races_troubles.py [--check] [OUT_DIR]
(--check: write nothing, exit 1 if a file differs)"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scenario_write  # noqa: E402
from scenario_write import write_json  # noqa: E402

ARGS = [a for a in sys.argv[1:] if a != "--check"]
OUT = ARGS[0] if ARGS else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests",
                                                            "port", "testpass")
LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}
SET = {"background_input": 1, "achievements": 1, "skip_scenes": 1, "skip_any_scene": 1, "battle_speed": 2}
SIZES = {"169": dict(aspect_ratio=2, window_w=1280, window_h=720),
         "43": dict(aspect_ratio=1, window_w=960, window_h=720),
         "219": dict(aspect_ratio=4, window_w=1680, window_h=720)}
PORTRAIT = "1170x2532@460,0,141,0,102"
TOUCH = {"start": "start", "right": "stick-right", "left": "stick-left", "down": "stick-down", "up": "stick-up",
         "a": "a", "b": "b"}
RCLICK = "dev click 0.5 0.62 right"
NOT = ["\\[flows\\] (FAIL|STUCK)"]


def D(dev, key):
    return {"pad": f"pad 1 {key} 4", "key": f"key {key} 4", "touch": f"touch {TOUCH.get(key, key)} 4"}[dev]


def press(dev, key, gap=14):
    return [f"dev {D(dev, key)}", f"dev wait {gap}"]


def to_tab(dev):
    return [f"dev ifnot tab=settings then {D(dev, 'right')}", "dev wait 16"] * 10 + ["dev expect tab=settings"]


def open_rows(dev):
    """Start (a right click for the mouse), the Settings tab, A: $TTYD_PAUSE_ROW's page and row"""
    if dev == "mouse":
        return (["dev until control 1800", "dev wait 60", RCLICK, "dev wait 30"] +
                [f"dev ifnot menu open then {RCLICK[4:]}", "dev wait 30"] * 3 +
                ["dev until menu 120", "dev wait 40", "dev click tab:settings", "dev wait 90", "dev click tab:settings",
                 "dev wait 90", "dev expect page=settings"])
    return (["dev until control 1800", "dev wait 30", f"dev {D(dev, 'start')}", "dev until menu 120", "dev wait 40"] +
            to_tab(dev) + [f"dev {D(dev, 'a')}", "dev wait 90", "dev expect page=settings"])


def act(dev, row, confirm=False):
    """A on the row the cursor is on (the mouse: a click on it by its label); confirm: A twice"""
    if dev == "mouse":
        step = f"dev click row:{row.replace(' ', '_')}"
        return [step, "dev wait 30"] + ([step, "dev wait 30"] if confirm else [])
    return press(dev, "a", 30) + (press(dev, "a", 30) if confirm else [])


def close(dev):
    # (the controller backs out of the settings book by its Back, not a raw B)
    step = "back" if dev == "mouse" else D(dev, "cancel" if dev == "pad" else "b")
    return [f"dev ifnot menu closed then {step}", "dev wait 30"] * 5 + ["dev expect menu closed"]


def scen(name, desc, env, settings, inp, must, must_not=(), timeout=900, clip=None, group="races_v2_play",
         versions=("us",), user_from=None):
    s = {"desc": desc, "groups": ["races_v2", group], "versions": list(versions), "new": True}
    if "TTYD_TOUCH_DEVICE" in env:
        s = dict({"build": "touch"}, **s)  # (the on-screen controls are the touch build's)
    if user_from:
        s["user_from"] = user_from
    s["env"] = env
    s["settings"] = settings
    s["input"] = inp + ["end"]
    shots = [l.split()[1] for l in inp if l.startswith("shot ") and not l.split()[1].startswith("clip_")]
    if shots:
        s["expect_shots"] = shots
    s["log_must"] = list(must)
    s["log_must_not"] = list(must_not) + NOT
    s["timeout"] = timeout
    if clip:
        s["clip"] = dict({"from": "@clip_start", "to": "@clip_end", "step": 6, "frames": 40000, "window": "640x480"},
                         **clip)
    write_json(os.path.join(OUT, name + ".json"), s)


# --- Time trials ---------------------------------------------------------------------------------------------

TT_ENV = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_LABS": "ghost_races", "TTYD_AUTO_TEXT": "1",
          "TTYD_EXIT_FRAMES": 40000}
PETAL = ["hei_13", "hei_01", "nok_00"]  # Petal Meadows Dash: hei_00's rooms on the way to Petalburg


def run(course_rooms, shots=True, tag=""):
    """the course run: Mario's first step starts the clock, then each room on the way (the Practice warp), the
    finish's results screen"""
    out = ["dev until control 1800", "dev wait 60"]
    if shots:
        out += [f"shot 02_ready{tag}"]
    out += ["hold right 12", "wait 20"]
    for i, room in enumerate(course_rooms):
        out += [f"practice warp {room}", f"wait_map {room} 900"]
        if i < len(course_rooms) - 1:
            out += ["dev until control 1800", "dev wait 30"]
            if shots and i == 0:
                out += [f"shot 03_box{tag}"]
    out += ["dev wait 150"]
    if shots:
        out += [f"shot 04_results{tag}"]
    out += ["dev wait 300"]
    return out


TT_MUST = ["^\\[course\\] petal_dash: 3 rooms$", "^\\[course\\] petal_dash: start$",
           "^\\[course\\] petal_dash: warp to hei_00$", "^\\[course\\] petal_dash: ready$",
           "^\\[course\\] petal_dash: go", "^\\[course\\] checkpoint 1/3: hei_13 at \\d+",
           "^\\[course\\] checkpoint 3/3: nok_00 at \\d+", "^\\[course\\] petal_dash: finished in \\d+ frames"]
TT_LEFT = ["^\\[course\\] petal_dash: leave$", "^\\[course\\] petal_dash: left: the game as it was$"]
TT_NOT = ["couldn't be kept", "\\[course\\] test not started", "off the course",
          "can't start here"]
TT_CLIP = {"feature": "Time trials (Lab ghost_races): Petal Meadows Dash run against the clock",
           "shows": "Start menu > Modes > Battles > Start the trial -> the course's rooms, the box's checkpoints -> "
                    "the results screen -> back where the trial began"}


def time_trials():
    # the keyboard: start, run, the results screen's Leave
    inp = (["dev wait 240", "shot clip_start"] + open_rows("key") + ["shot 01_rows"] + act("key", "Start the trial") +
           close("key") + run(PETAL) + ["dev until control 1800", "shot 05_back", "shot clip_end"])
    scen("tt_keys", "Time trials, the keyboard: Start menu > Modes > Battles > Start the trial (A), the menu closed, "
         "the clock from the first step, the Petal Meadows Dash's rooms (hei_13, hei_01, nok_00) by the warp, the "
         "results screen (Leave: the game back as it was, in Rogueport)",
         dict(TT_ENV, TTYD_PAUSE_ROW="Modes/Runs/Start the trial", TTYD_RESULTS_PICK="leave"),
         dict(SET, **SIZES["169"]), inp, TT_MUST + TT_LEFT, TT_NOT, clip=TT_CLIP, group="races_v2_input")
    # the controller: two runs (Try again from the results), the second against the first's ghost; Leave by the row
    inp = (["dev wait 240", "dev pad 1 attach", "dev wait 30", "shot clip_start"] + open_rows("pad") +
           act("pad", "Start the trial") + close("pad") + run(PETAL, tag="_1") +
           ["dev until control 1800"] + run(PETAL, tag="_2") + ["dev until control 1800"] + open_rows("pad") +
           ["shot 06_rows_running"] + act("pad", "Leave the trial", True) + close("pad") +
           ["dev wait 240", "dev until control 1800", "shot 07_back", "shot clip_end"])
    scen("tt_pad", "Time trials, the controller: Start the trial, a run, the results screen's Try again (back at the "
         "start at once), a second run raced against the first's paper ghost (each checkpoint ahead or behind), "
         "Try again again, then Start menu > Leave the trial (A twice): the game back as it was",
         dict(TT_ENV, TTYD_PAUSE_ROW="Modes/Runs/Start the trial|Modes/Runs/Leave the trial",
              TTYD_RESULTS_PICK="retry"),
         dict(SET, **SIZES["169"]), inp,
         TT_MUST + ["^\\[course\\] petal_dash: try again$", "^\\[course\\] petal_dash: go \\(a ghost raced\\)$",
                    "^\\[course\\] checkpoint \\d/3: \\w+ at \\d+ \\((ahead|behind)\\)$"] + TT_LEFT,
         TT_NOT, clip=dict(TT_CLIP, feature="Time trials: Try again and the paper ghost"), group="races_v2_input")
    # the mouse (4:3): the row by a click, Next course from the results, Leave by clicks
    inp = (["dev wait 240", "shot clip_start"] + open_rows("mouse") + act("mouse", "Start the trial") + close("mouse") +
           run(PETAL) + ["dev until control 1800", "dev wait 120", "shot 06_next_course"] + open_rows("mouse") +
           act("mouse", "Leave the trial", True) + close("mouse") +
           ["dev wait 240", "dev until control 1800", "shot clip_end"])
    scen("tt_mouse", "Time trials, the mouse at 4:3: a click on Start the trial, the run, the results screen's Next "
         "course (Shhwonk Road starts over the first: its before state kept), then a right click's Start menu and "
         "two clicks on Leave the trial: back as before the first",
         dict(TT_ENV, TTYD_RESULTS_PICK="next"), dict(SET, **SIZES["43"]), inp,
         TT_MUST + ["^\\[course\\] shhwonk_road: start \\(over another\\)$", "^\\[course\\] shhwonk_road: ready$",
                    "^\\[course\\] shhwonk_road: leave$", "^\\[course\\] shhwonk_road: left: the game as it was$"],
         TT_NOT, clip=dict(TT_CLIP, feature="Time trials by the mouse: Next course"), group="races_v2_input")
    # touch on a phone held upright
    inp = (["dev wait 240", "shot clip_start"] + open_rows("touch") + ["shot 01_rows"] + act("touch", "Start the trial") +
           close("touch") + run(PETAL) + ["dev until control 1800", "shot 05_back", "shot clip_end"])
    scen("tt_touch_portrait", "Time trials, touch on a phone held upright: the on-screen Start, stick and A to Start "
         "the trial, the run, the results screen (Leave)",
         dict(TT_ENV, TTYD_PAUSE_ROW="Modes/Runs/Start the trial", TTYD_RESULTS_PICK="leave",
              TTYD_TOUCH_DEVICE=PORTRAIT), dict(SET), inp, TT_MUST + TT_LEFT, TT_NOT,
         clip=dict(TT_CLIP, feature="Time trials on a phone"), group="races_v2_input")
    # the looks: every menu language at 16:9, English at 4:3 and 21:9, Japanese on the JP release
    for lang, size, versions in ([(l, "169", ("us",)) for l in ("en", "de", "fr", "es", "it")] +
                                 [("en", "43", ("us",)), ("en", "219", ("us",)), ("ja", "169", ("jp",))]):
        inp = (["dev wait 240", "dev pad 1 attach", "dev wait 30", "shot clip_start"] + open_rows("pad") +
               ["shot 01_rows"] + press("pad", "down") + ["shot 01b_best"] + press("pad", "up") +
               act("pad", "Start the trial") + close("pad") + run(PETAL) +
               ["dev until control 1800", "shot clip_end"])
        scen(f"tt_look_{lang}_{size}", f"Time trials' screens, {lang} at {size}: the Start menu's rows (Course, Best, "
             "Ghost, Start the trial), the modes' box (course, clock, checkpoint), the results screen",
             dict(TT_ENV, TTYD_PAUSE_ROW="Modes/Runs/Start the trial", TTYD_RESULTS_PICK="leave"),
             dict(SET, menu_language=LANGS[lang], **SIZES[size]), inp, TT_MUST + TT_LEFT, TT_NOT,
             clip=dict(TT_CLIP, feature=f"Time trials, {lang} {size}"), group="races_v2_look", versions=versions)


def race_room_course():
    """two runners on the stand-in relay: the host's race is Petal Meadows Dash; each game starts it, each
    checkpoint a split, the finish the end"""
    path = os.path.join(OUT, "..", "input", "tt_race_room_course.txt")
    scenario_write.write_text(path, (
                "# A race room runner (tt_race_room): Rogueport, story 405; the host's race is a time trial's course\n"
                "# (TTYD_RACE_COURSE=0, Petal Meadows Dash): once the race starts the course does (courses_aurora.c\n"
                "# raceRoomFrame), then its rooms by the Practice warp: two checkpoints and the finish are the splits.\n"
                "wait_map hei_00 6000\npress_until_control a 3000\nwait 90\nhold right 12\nwait 20\n"
                "practice warp hei_13\nwait_map hei_13 900\nwait 60\npractice warp hei_01\nwait_map hei_01 900\n"
                "wait 60\npractice warp nok_00\nwait_map nok_00 900\nwait 6000\n"))
    must = ["^\\[race\\] the race starts", "^\\[course\\] petal_dash: start$", "^\\[course\\] petal_dash: ready$",
            "^\\[race\\] split 1 at \\d+: kind 5, 1$", "^\\[race\\] split 3 at \\d+: kind 2, 3$", "^\\[race\\] test: done"]
    s = {"desc": "Race room with a time trial (stand-in relay): the host's race is Petal Meadows Dash "
                 "(TTYD_RACE_COURSE=0, the board's byte 11); on the start every runner's game starts the course, its "
                 "checkpoints are splits (kind 5) and the finish the end (kind 2); both boards end with 3 splits each",
         "groups": ["races_v2", "races_v2_online"], "versions": ["us"], "new": True,
         "env": {"TTYD_SYNC_TEST_RELAY": "127.0.0.1:{relay}", "TTYD_MAP": "gor_01", "TTYD_STORY": "405",
                 "TTYD_AUTO_TEXT": 1, "TTYD_RACE_EXIT_WHEN": "2:3", "TTYD_RACE_PACE": 10, "TTYD_LABS": "all",
                 "TTYD_RESULTS_PICK": "leave"},
         "online": {"link": "relay", "players": [
             {"role": "host", "link": False, "input": "tests/port/input/tt_race_room_course.txt",
              "env": {"TTYD_RACE_HOST": "TRIA-LTST", "TTYD_RACE_GO_WHEN": 2, "TTYD_RACE_COURSE": "0"},
              "log_must": must + ["^\\[race\\] runner 'Test Guest' split 3 at \\d+ \\(kind 2, 3\\)"]},
             {"role": "guest", "link": False, "input": "tests/port/input/tt_race_room_course.txt",
              "env": {"TTYD_RACE_JOIN": "TRIA-LTST", "TTYD_RACE_AT": 60}, "log_must": must}],
             "check": {"linked": False, "drift": False, "progress": False, "names": False}},
         "log_must_not": ["turned away by the host", "\\[race\\] test: couldn't", "can't start here"],
         "allow_failures": ["input", "stuck"], "timeout": 400}
    write_json(os.path.join(OUT, "tt_race_room.json"), s)


# --- Your own Troubles -----------------------------------------------------------------------------------------

TR_ENV = {"TTYD_MAP": "gor_02", "TTYD_STORY": "405", "TTYD_GSWF": "5374,1213", "TTYD_LABS": "troubles",
          "TTYD_AUTO_TEXT": "1", "TTYD_AUTO_TEXT_DELAY": "40", "TTYD_EXIT_FRAMES": 40000,
          "TTYD_AUTO_CHOICE": "*:p"}  # (every choice the script's own presses: the auto-text answered the board's first)
TR_SET = dict(SET, player_troubles=1)


def board(dev, door=False):
    """to the Trouble Center's board and A: its choice. door: from gor_02's plaza first, through the Trouble
    Center's door as lab_troubles_play goes (the board is behind its wall: walked to from outside, Mario stopped at
    the brick wall, 235 -102); GSWF 1213 (Gus beaten) in TR_ENV keeps the way clear"""
    way = (["walk_to -120 135 900", "walk_to 20 135 600", "walk_to 250 110 600", "walk_to A_ie_04_doa01 stop 600",
            "hold up 8"] + press(dev, "a", 4) + ["dev wait 60", "dev until control 1800"]) if door else []
    return (["dev until control 1800"] + way + ["walk_to A_i04_keizi stop 900", "hold up 6"] + press(dev, "a", 4) +
            ["dev until choice 900", "dev wait 20"])


def pick(dev, downs, shot=None):
    """the choice's row downs below the top, A; the next choice (or the end) waited for"""
    out = []
    for _ in range(downs):
        out += press(dev, "down")
    if shot:
        out += [f"shot {shot}"]
    return out + press(dev, "a", 30) + ["dev wait 30"]


def write(dev, shots=True):
    """Write a request: Who (a Toad in Rogueport), the job (Bring an item), Mushroom, Coins, 5 coins, the first
    greeting, reason and thanks; read back; Post it. The empty board's rows: requests, Write, Close"""
    s = (lambda n: n) if shots else (lambda n: None)
    return (board(dev, door=True) + ([f"shot 01_board_empty"] if shots else []) + pick(dev, 1) +
            ["dev until choice 900", "dev wait 20"] + pick(dev, 0, s("02_who")) +
            ["dev until choice 900"] + pick(dev, 0, s("03_job")) + ["dev until choice 900"] + pick(dev, 0, s("04_item")) +
            ["dev until choice 900"] + pick(dev, 0, s("05_reward")) + ["dev until choice 900"] + pick(dev, 0) +
            ["dev until choice 900"] + pick(dev, 0, s("06_greeting")) + ["dev until choice 900"] + pick(dev, 0) +
            ["dev until choice 900"] + pick(dev, 0) + ["dev until choice 900", "dev wait 60"] +
            pick(dev, 0, s("07_read_back")) + ["dev until control 1800", "dev wait 30"])


TR_MUST = ["^\\[trouble\\] board: none yet: write one", "^\\[trouble\\] write: begin$",
           "^\\[trouble\\] write: posted PCTROUBLE1:", "^\\[trouble\\] write: Your request is on the board!"]
TR_CLIP = {"feature": "Your own Troubles (Lab troubles): a request written at the Trouble Center's board",
           "shows": "Rogueport's Trouble Center board -> Write a request (who, job, item, reward, phrases) -> read "
                    "back -> posted -> on the board"}


def troubles():
    for dev in ("key", "pad", "touch"):
        inp = (["dev wait 240"] + (["dev pad 1 attach", "dev wait 30"] if dev == "pad" else []) + ["shot clip_start"] +
               write(dev) + board(dev) + ["shot 08_board_listed"] + pick(dev, 3) + ["dev until control 1800",
                                                                                   "shot clip_end"])
        env = dict(TR_ENV)
        if dev == "touch":
            env["TTYD_TOUCH_DEVICE"] = PORTRAIT
        name = {"key": "trw_write_keys", "pad": "trw_write_pad", "touch": "trw_write_touch_portrait"}[dev]
        scen(name, f"Your own Troubles, {dict(key='the keyboard', pad='the controller', touch='touch, upright')[dev]}: "
             "the Trouble Center's board with none yet (requests, Write a request, Close), Write a request through the "
             "game's own select windows, read back, Post it; the board again lists it (the requests, it, Write, Close)",
             env, dict(TR_SET, **({} if dev == "touch" else SIZES["169"])), inp,
             TR_MUST + ["^\\[trouble\\] board: Player Troubles listed \\(4 rows, page 1\\)"],
             clip=dict(TR_CLIP, feature=f"Your own Troubles by {dev}"), group="races_v2_input")
    # take it, bring the Mushroom, paid, rated (Loved it!)
    inp = (["dev wait 240", "shot clip_start"] + board("key", door=True) + pick("key", 1, "01_board") +
           ["dev until choice 900", "shot 02_take"] + pick("key", 0) + ["dev until control 1800",
                                                                       "practice warp gor_01", "wait_map gor_01 900",
                                                                       "dev until control 1800",
                                                                       # (talk runs the whole talk: paid, then
                                                                       # its question answered Loved it!)
                                                                       "talk pc_ptr_client"] +
           ["dev until control 1800", "dev wait 30", "shot 04_rated", "shot clip_end"])
    scen("trw_rate", "Your own Troubles: the request trw_write_keys posted taken at the board, its Mushroom brought "
         "to the Toad in Rogueport's plaza: paid 5 coins, then asked how it was: Loved it! (rated 3, this device's own)",  # (TTYD_ITEMS: the Mushroom by its id, 0x94, as lab_troubles_play)
         dict(TR_ENV, TTYD_ITEMS="0x94"), dict(TR_SET, **SIZES["169"]), inp,
         ["^\\[trouble\\] taken: deliver ", "^\\[trouble\\] goal met: deliver", "^\\[trouble\\] reward: coins 5$",
          "^\\[trouble\\] rated [0-9a-f]{4}: 3$"], user_from="trw_write_keys",
         clip=dict(TR_CLIP, feature="Your own Troubles: paid and rated"), group="races_v2_play")
    # the Start menu's rows: Copy its code, Show its code, Add from a code (its page), Take it down
    for dev in ("key", "mouse"):
        inp = (["dev wait 240", "shot clip_start"] + open_rows(dev) + ["shot 01_rows"] + act(dev, "Copy its code") +
               ["shot 02_copied"] + (press(dev, "down", 14) if dev != "mouse" else []) + act(dev, "Show its code") +
               ["dev wait 30", "shot 03_code"] + ([f"dev {D(dev, 'b')}"] if dev != "mouse" else ["back"]) +
               ["dev wait 30"] + (press(dev, "down") if dev != "mouse" else []) + act(dev, "Add from a code") +
               ["dev wait 30", "shot 04_add_page"] +
               # (the text page takes the keys as typing: Esc goes back, as its help line says)
               (["dev key esc 4"] if dev == "key" else ["back"]) +
               ["dev wait 30"] + close(dev) + ["shot clip_end"])
        scen(f"trw_codes_{'keys' if dev == 'key' else 'mouse'}",
             "Your own Troubles, Start menu > Modes > After the story > Your Troubles: Copy its code, Show its code (the "
             "code's page), Add from a code (the game's text page with Paste), back out",
             dict(TR_ENV, TTYD_PAUSE_ROW="Modes/Story/Copy its code"),
             dict(TR_SET, **SIZES["43" if dev == "mouse" else "169"]), inp,
             ["\\[pause\\] row 'Modes/Story/Copy its code': the cursor on it" if dev != "mouse" else
              "\\[trouble\\] \\d+ of your Troubles read"], user_from="trw_write_keys",
             clip=dict(TR_CLIP, feature="Your Troubles' codes"), group="races_v2_input")
    # the looks: the write flow's windows in each language and size
    for lang, size, versions in ([(l, "169", ("us",)) for l in ("en", "de", "fr", "es", "it")] +
                                 [("en", "43", ("us",)), ("en", "219", ("us",)), ("ja", "169", ("jp",))]):
        inp = ["dev wait 240", "dev pad 1 attach", "dev wait 30", "shot clip_start"] + write("pad") + ["shot clip_end"]
        scen(f"trw_look_{lang}_{size}", f"Your own Troubles' windows, {lang} at {size}: the empty board, each step "
             "of Write a request, the request read back",
             TR_ENV, dict(TR_SET, menu_language=LANGS[lang], **SIZES[size]), inp, TR_MUST,
             clip=dict(TR_CLIP, feature=f"Write a request, {lang} {size}"), group="races_v2_look", versions=versions)


def main():
    if "--check" in sys.argv:
        scenario_write.start_check()
    time_trials()
    race_room_course()
    troubles()
    if scenario_write.checking():
        return scenario_write.finish_check("gen_races_troubles")
    return 0


if __name__ == "__main__":
    sys.exit(main())
