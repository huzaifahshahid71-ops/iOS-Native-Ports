#!/usr/bin/env python3
"""Practice, Mods and the settings rows of Play as and Cosmetics, seen and played (tests/port/testpass/practice_look_*.json;
docs/REVIEW_GIFS.md).

  tour_<tab>_<lang>      the Start menu's Settings tab opened on that tab's first row ($TTYD_PAUSE_ROW) and walked
                         down every row, a still of each (its value and its help line): Practice, Mods, Cosmetics and
                         Enhancements > Characters (Play as), in en, de, fr, es, it, ja (Practice also pt-BR); every text measured
                         ($TTYD_TEXT_FIT: nothing may run past its box). Every Lab on (the house's): their rows show
  tour_practice_labs_off the Practice tab with every Lab off: no Practice states, Simulated lag, Developer or Stream
                         overlay rows
  timer_*                a new file from the title with the speedrun timer: on with every option (load removal,
                         start with a new file, splits) and the corner seen through the prologue's start; then each
                         option off by itself (off: no trace of it in the log)
  savestate_field        state 1 saved in Rogueport's plaza, Mario walked away, loaded: back where he stood
  savestate_battle       state 2 saved at Mario's turn in a battle, a Jump played, loaded: the same turn again
  savestate_empty        a load of a slot never saved: "That slot is empty"
  rng_fixed              Fixed RNG with a seed: its log line and a battle's first turns fingerprinted (the same
                         two runs over: compare with --ref)
  memory_watch           the memory watch corner on in the field and a battle
  export_characters      Mods > Export characters by $TTYD_EXPORT_CHARACTER: three models' manifests
  livesplit_*            LiveSplit against testpass.py's stand-in LiveSplit Server ("livesplit"): every command of a
                         new file, Split and Reset (practice timer); LiveSplit alone, the server late (said once);
                         the server dropping the connection (connected again, nothing lost); off (never connects)
  replays_page_*         Practice > Replays: a recording made, then the page's list (it and a damaged file), its
                         refusals and Play (the game starts again into the playback); Restart and record
                         and Delete (asked first: Keep it, Delete it), with its look in six languages
  mods_page_*            Mods > Mods' tick boxes and Move up/down (practice mod) on two text mods replacing the same
                         battle line (files/modorder): the order, one off, both off, the refusals; mods.txt and the
                         line the battle shows
  trick_NN_<map>         Practice > Trick practice: each built-in set-up warped to (tricks_aurora.c's table)
  trick_save_spot        Keep this spot, Read tricks.txt again, and warped back to it: the same place
  trick_refused_battle   the Warp refused in a battle with the page's reason

  gen_practice_look.py           write the scenarios (and drop ones no longer made)
  gen_practice_look.py --check   exit 1 if the files differ from what this writes (local_ci)
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(REPO, "tests", "port", "testpass")
PREFIX = "practice_look_"

# menu_language (port/settings/tr.cpp) and the disc's text with it
LANGS = {"en": (1, "us", None), "de": (2, "eu", "de"), "fr": (3, "eu", "fr"), "es": (4, "eu", "es"),
         "it": (5, "eu", "it"), "ja": (6, "jp", None)}
# pt-BR (#69): Paper Cut's own menus only (the disc's text stays English), so only the Practice tour is seen in it
TOUR_ONLY_LANGS = {"ptbr": (7, "us", None)}
LANG_NAMES = {"ptbr": "pt-BR"}
# the tab's first row ($TTYD_PAUSE_ROW "Category/Row") and how many rows to walk (more than it has)
# (the row the walk opens on, its rows' count, the name the scenario's text calls it by: the scenarios kept their
#  names through the 13-tab regroup, the rows' paths are the new ones)
TABS = {"practice": ("Tools/Timer/Speedrun timer", 40, "Practice"), "mods": ("Games and mods/Mods/Mods", 12, "Mods"),
        "cosmetics": ("Display/HUD and pop-ups/Theme", 44, "Cosmetics"),
        "characters": ("Adventure/Style and hero/Play as", 14, "Characters")}
TO_SETTINGS = ["press start", "wait 60"] + ["press_until_tab right settings 600", "wait 20"] + ["press a", "wait 60"]
CLOSE = ["press b", "wait 30", "press b", "wait 30", "press b", "wait 40"]
CLIP_DONE = ["^\\[burst\\] \\S*clip_end: until frame", "^\\[input\\] end$"]


def scenario(desc, feature, shows, env, inp, shots, must, versions=("us",), settings=None, must_not=(), step=4,
             dither="none", frames=None, timeout=420, extra=None, clip=True, input_end=True):
    s = {"desc": desc, "groups": ["practice_look", "practice"], "versions": list(versions), "env": env}
    if settings:
        s["settings"] = settings
    s["input"] = inp
    if clip:
        c = {"from": "@clip_start", "to": "@clip_end", "step": step, "width": 480, "dither": dither,
             "feature": feature, "shows": shows}
        if frames:
            c["frames"] = frames
        s["clip"] = c
    if shots:
        s["expect_shots"] = shots
    # (input_end=False: TTYD_REPLAY_EXIT ends the program at the save or the playback's end, before the script's
    #  end, so "[input] end" never prints)
    s["log_must"] = must + (CLIP_DONE if clip else ["^\\[input\\] end$"] if input_end else [])
    s["log_must_not"] = ["OSPanic", "font: no glyph for"] + list(must_not)
    s["timeout"] = timeout
    s["new"] = True
    if extra:
        s.update(extra)
    return s


def tour(tab, lang, labs=None):
    row, n, name = TABS[tab]
    menu, version, code = LANGS[lang] if lang in LANGS else TOUR_ONLY_LANGS[lang]
    inp = ["wait 200"] + TO_SETTINGS + ["shot clip_start", "shot row_00"]
    for i in range(1, n + 1):
        inp += ["press down", "wait 16", f"shot row_{i:02d}"]
    inp += ["shot clip_end"] + CLOSE + ["end"]
    env = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_PAUSE_ROW": row,
           "TTYD_EXIT_FRAMES": 4000, "TTYD_TEXT_FIT": "{out}/fit.txt", "TTYD_TR_MISS": "{out}/tr_miss.txt"}
    if code:
        env["TTYD_LANGUAGE"] = code
    if labs:
        env["TTYD_LABS"] = labs
    lang_name = LANG_NAMES.get(lang, lang)
    off = " with every Lab off (their rows gone)" if labs == "none" else ""
    return scenario(
        f"The Settings tab's {name} rows in {lang_name}{off}: the Start menu's Settings opened on {row} and walked down "
        "every row, a still of each with its value and its help line; every text measured against its box "
        "(fit.txt: nothing over)",
        f"Settings: {name} ({lang_name}){' Labs off' if labs else ''}", f"{name}'s rows, top to bottom",
        env, inp, ["row_00", "row_05", "row_10"], ["^\\[input\\] frame \\d+: shot clip_end"], versions=[version],
        settings={"menu_language": menu}, step=4, frames=n * 20 + 400, timeout=300,
        extra={"file_must_not": {"fit.txt": ["^over\t"]}})


TIMER_ALL = {"speedrun_timer": 1, "timer_autostart": 1, "timer_load_removal": 1, "split_category": 1}


def timer(variant):
    settings = dict(TIMER_ALL)
    must, must_not = ["^\\[splits\\] category 1: 0 splits", "^\\[timer\\] started: a new file",
                      "^\\[timer\\] load removal: paused for a load"], []
    what = "every option on"
    if variant == "off":
        settings = {"speedrun_timer": 0, "timer_autostart": 1, "timer_load_removal": 1, "split_category": 1}
        must, must_not = [], ["^\\[timer\\] ", "^\\[splits\\] "]
        what = "the timer off (its options on): no timer drawn, nothing timed or split"
    elif variant == "no_load_removal":
        settings["timer_load_removal"] = 0
        must, must_not = ["^\\[timer\\] started: a new file"], ["^\\[timer\\] load removal: paused"]
        what = "load removal off: the timer runs through the loads"
    elif variant == "no_autostart":
        settings["timer_autostart"] = 0
        must, must_not = [], ["^\\[timer\\] started: a new file"]
        what = "Start with a new file off: the new file doesn't start it"
    elif variant == "no_splits":
        settings["split_category"] = 0
        must, must_not = ["^\\[timer\\] started: a new file"], ["^\\[splits\\] category"]
        what = "Splits off: the timer alone"
    return scenario(
        f"The speedrun timer (Practice > Timer), {what}: a new file made from the title (save_new_file.txt) and "
        "its first minute, the timer's corner seen throughout",
        f"Practice: speedrun timer ({variant})", "the title -> a new file -> the prologue's start, the timer's corner",
        {"TTYD_EXIT_FRAMES": 9000}, "tests/port/input/save_new_file.txt", ["s5_prologue"], must, settings=settings,
        must_not=must_not, clip=False, timeout=300)


def savestate_field():
    inp = ["wait 200", "where", "shot clip_start", "shot before", "state save 1", "wait 30", "stick 127 0 60",
           "wait 20", "where", "shot walked", "state load 1", "wait 30", "where", "shot loaded", "shot clip_end",
           "end"]
    return scenario(
        "Save states in the field (Practice > Save states): state 1 saved in Rogueport's plaza, Mario walked a "
        "second right, state 1 loaded: back where he stood (the where lines: the first and the last the same "
        "place), its notice on screen",
        "Practice: save states (field)", "saved -> walked away -> loaded: back where he stood",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 1200},
        inp, ["before", "walked", "loaded"],
        ["^\\[savestate\\] Saved state 1 ", "^\\[savestate\\] Loaded state 1 ",
         "(?s)where: map 'gor_01', Mario at (-?\\d+ -?\\d+ -?\\d+),.*where: map.*where: map 'gor_01', Mario at \\1,"],
        step=3, dither="light")


def savestate_battle():
    inp = ["wait 60", "battle 4", "wait_seq 4", "wait_command mario 3600", "wait 30", "shot clip_start",
           "shot turn", "state save 2", "wait 30", "press a", "wait 30", "press a", "wait 30", "press a", "wait 90",
           "shot jumped", "state load 2", "wait 40", "shot loaded", "wait_command mario 600", "shot turn_again",
           "shot clip_end", "end"]
    return scenario(
        "Save states in a battle: state 2 saved at Mario's turn (Petal Meadows, battle 4), a Jump played, state 2 "
        "loaded: the same turn again, the foe's HP as it was",
        "Practice: save states (battle)", "Mario's turn saved -> a Jump -> loaded: the same turn",
        {"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 3000},
        inp, ["turn", "jumped", "loaded", "turn_again"],
        ["^\\[savestate\\] Saved state 2 ", "^\\[savestate\\] Loaded state 2 "], step=3, dither="light")


def savestate_empty():
    inp = ["wait 200", "shot clip_start", "state load 3", "wait 20", "shot notice", "wait 60", "shot clip_end",
           "end"]
    return scenario(
        "Save states: loading a slot never saved says so (\"That slot is empty\") and nothing changes",
        "Practice: save states (empty slot)", "a load of slot 3 -> its notice",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 600},
        inp, ["notice"], ["^\\[savestate\\] That slot is empty"], must_not=["^\\[savestate\\] Loaded state"],
        step=3)


def rng_fixed():
    inp = ["wait 60", "battle 4", "wait_seq 4", "wait_command mario 3600", "press a", "wait 30", "press a",
           "wait 30", "press a", "wait_command partner 3600", "press a", "wait 30", "press a", "wait 30", "press a",
           "wait_command mario 3600", "where", "end"]
    return scenario(
        "Fixed RNG (Practice > Tools, seed 777): a battle's first turn, Jump and Headbonk with no command pressed, "
        "and the enemies' turn; the seed's log line, and a fingerprint that a second run (or the runner's --ref) "
        "must match frame for frame",
        "Practice: fixed RNG", "", {"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "1",
                                    "TTYD_EXIT_FRAMES": 4000},
        inp, [], ["^\\[practice\\] rng fixed: seed 777 "], settings={"rng_fixed": 1, "rng_seed": 777}, clip=False,
        extra={"fingerprint": True})


def memory_watch():
    inp = ["wait 200", "shot clip_start", "shot field", "battle", "wait_seq 4", "wait_command mario 3600",
           "wait 30", "shot battle", "shot clip_end", "end"]
    return scenario(
        "The memory watch corner (Practice > Tools > Memory watch corner, the default watch): drawn in the field "
        "and in a battle (Rogueport Sewers), its numbers readable over both",
        "Practice: memory watch", "the corner in the field -> in a battle",
        {"TTYD_MAP": "tik_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 3000},
        inp, ["field", "battle"], ["^\\[input\\] frame \\d+: wait_command mario"], settings={"memory_watch": 1},
        step=4, dither="light")


def all_scenarios():
    out = {}
    for tab in TABS:
        for lang in LANGS:
            out[f"{PREFIX}tour_{tab}_{lang}"] = tour(tab, lang)
    for lang in TOUR_ONLY_LANGS:
        out[f"{PREFIX}tour_practice_{lang}"] = tour("practice", lang)
    out[f"{PREFIX}tour_practice_labs_off"] = tour("practice", "en", labs="none")
    for v in ("on", "off", "no_load_removal", "no_autostart", "no_splits"):
        out[f"{PREFIX}timer_{v}"] = timer(v)
    out[f"{PREFIX}savestate_field"] = savestate_field()
    out[f"{PREFIX}savestate_battle"] = savestate_battle()
    out[f"{PREFIX}savestate_empty"] = savestate_empty()
    out[f"{PREFIX}rng_fixed"] = rng_fixed()
    out[f"{PREFIX}memory_watch"] = memory_watch()
    out[f"{PREFIX}export_characters"] = export_characters()
    for v in ("on", "alone_late", "drop", "off"):
        out[f"{PREFIX}livesplit_{v}"] = livesplit(v)
    out[f"{PREFIX}replays_page_record"] = replays_record()
    out[f"{PREFIX}replays_page_play"] = replays_play()
    out[f"{PREFIX}replays_page_restart_record"] = replays_restart_record()
    out[f"{PREFIX}replays_page_delete"] = replays_delete()
    for lang in LANGS:
        out[f"{PREFIX}replays_page_delete_look_{lang}"] = replays_delete_look(lang)
    for v in ("order", "off", "all_off", "refused"):
        out[f"{PREFIX}mods_page_{v}"] = mods_page(v)
    for i, (m, story) in enumerate(builtin_tricks()):
        out[f"{PREFIX}trick_{i:02d}_{m}"] = trick(i, m, story)
    out[f"{PREFIX}trick_save_spot"] = trick_save_spot()
    out[f"{PREFIX}trick_refused_battle"] = trick_refused_battle()
    return out


# --- LiveSplit (Practice > Timer > LiveSplit), against testpass.py's stand-in server ("livesplit") ---

def new_file_input():
    """save_new_file.txt's lines without its "end": the title -> a new file -> the prologue's first room"""
    path = os.path.join(REPO, "tests", "port", "input", "save_new_file.txt")
    return [ln for ln in open(path, encoding="utf-8").read().splitlines() if ln.split("#")[0].strip() not in ("", "end")]


def livesplit(variant):
    settings = dict(TIMER_ALL)
    standin, must_not = {}, []
    tail = ["wait 120", "practice timer split", "wait 120", "practice timer reset", "wait 240", "end"]
    files = {"livesplit.txt": ["^# connection 1$", "(?s)^initgametime\\nstarttimer\\n",
                               "^setgametime 0:00:\\d\\d\\.\\d\\d$", "^pausegametime$", "^unpausegametime$",
                               "(?s)^starttimer$.*^split$.*^reset$"]}
    must = ["^\\[livesplit\\] status: Connected \\(port \\d+\\)$", "^\\[timer\\] started: a new file",
            "^\\[input\\] practice timer split *: done", "^\\[input\\] practice timer reset *: done"]
    what = ("on, with the timer's corner: a new file starts LiveSplit's timer and game time (initgametime, "
            "starttimer), each load pauses and unpauses it with the game time set, Split and Reset (the page's "
            "Run buttons) are sent")
    if variant == "alone_late":
        settings["speedrun_timer"] = 0
        standin = {"late": 15}
        must = ["^\\[livesplit\\] status: LiveSplit Server not found on port \\d+$"] + must
        must_not = ["^\\[livesplit\\] status: LiveSplit Server not found[^\\n]*\\n(?:.*\\n)*?\\[livesplit\\] status: "
                    "LiveSplit Server not found"]
        what = ("on by itself (the timer's corner off: LiveSplit alone keeps the timer running), LiveSplit Server "
                "started 15 s after the game: 'not found' said once (not at each retry), then connected, and every "
                "command from the new file on arrives")
    elif variant == "drop":
        standin = {"drop_after": 3}
        files["livesplit.txt"] = ["^# connection 1$", "^# stand-in closed connection 1 after \\d+ commands$",
                                  "(?s)^# connection 2$.*^split$.*^reset$", "^starttimer$"]
        must = must + ["^\\[livesplit\\] status: LiveSplit closed the connection$",
                       "(?s)status: LiveSplit closed the connection\\n.*\\[livesplit\\] status: Connected"]
        what = ("on, LiveSplit Server closing the first connection after the new file's first commands: the game "
                "says so, connects again, and the Split and Reset made later reach it")
    elif variant == "off":
        settings["livesplit"] = 0
        files = None
        must = ["^\\[timer\\] started: a new file", "^\\[input\\] practice timer split *: done"]
        must_not = ["^\\[livesplit\\] "]
        what = "off (its port set, a LiveSplit Server listening): the game never connects, no trace in the log"
    s = scenario(
        f"LiveSplit (Practice > Timer; LiveSplit Server's stand-in in the harness) {what}; a new file made from the "
        "title (save_new_file.txt), then Split and Reset as the page's Run buttons (practice timer)",
        f"Practice: LiveSplit ({variant})", "", {"TTYD_EXIT_FRAMES": 12000}, new_file_input() + tail,
        ["s5_prologue"], must, settings=settings, must_not=must_not, clip=False, timeout=360,
        extra={"livesplit": standin})
    if files:
        s["file_must"] = files
    else:
        s["file_must_not"] = {"livesplit.txt": ["^# connection"]}
    return s


# --- Practice > Replays: the list, Play (and its refusals), Restart and record ---

def replays_record():
    return scenario(
        "Practice > Replays, the recording the page's tests list: 360 frames from the title, named 'Page test', "
        "saved in the user folder's replays folder as Stop and save does",
        "Practice: replays (recording)", "",
        {"TTYD_REPLAY_RECORD": "1", "TTYD_REPLAY_FRAMES": "360", "TTYD_REPLAY_EXIT": "1",
         "TTYD_REPLAY_NAME": "Page test"},
        ["wait 200", "press a", "wait 100", "press a", "wait 600", "end"], [],
        ["^\\[replay\\] saved .*[/\\\\]replays[/\\\\]Page test [^/\\\\]*\\.pcreplay \\(360 frames\\)"], clip=False,
        timeout=180, input_end=False)


def replays_play():
    inp = ["wait 200", "practice replay list", "practice replay pick 1", "practice replay play", "wait 30",
           "practice replay pick 9", "practice replay pick 0", "practice replay play", "wait 6000", "end"]
    return scenario(
        "Practice > Replays' list and Play (replays_page_record's 'Page test' and a damaged file beside it): both "
        "listed, the damaged one refused with the page's reason, a row not there refused, 'Page test' picked and "
        "played: the game starts again into its playback, which plays to its end in step",
        "Practice: replays (list and Play)", "",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_RESTART_WAIT": 1, "TTYD_REPLAY_EXIT": "1",
         "TTYD_EXIT_FRAMES": 20000},
        inp, [],
        ["^\\[replay\\] page: 2 replays$", "^\\[replay\\] page 0: Page test \\(.+\\) playable",
         "^\\[replay\\] page 1: damaged\\.pcreplay \\(\\?\\) refused: This file isn't a replay, or isn't whole\\.",
         "^\\[input\\] practice replay: This file isn't a replay, or isn't whole\\.",
         "^\\[input\\] practice replay: No such replay in the list\\.",
         "^\\[replay\\] page: picked 0, Page test$", "^\\[restart\\] .* \\(replay\\)",
         "^\\[replay\\] test: done", "^\\[restart\\] the program started ended \\(0\\)"],
        must_not=["didn't begin", "out of step"], clip=False, timeout=300, input_end=False,
        extra={"user_from": f"{PREFIX}replays_page_record",
               "user_files": ["tests/port/testpass/files/replays/damaged.pcreplay>replays/damaged.pcreplay"]})


def replays_restart_record():
    # (the restart happens inside the command: its "done" line never comes; the restart's line is the check)
    return scenario(
        "Practice > Replays' Restart and record, from the title: the game starts again recording, and the "
        "recording is saved in the replays folder (300 frames)",
        "Practice: replays (Restart and record)", "",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_RESTART_WAIT": 1, "TTYD_REPLAY_FRAMES": "300",
         "TTYD_REPLAY_EXIT": "1", "TTYD_EXIT_FRAMES": 20000},
        ["wait 200", "practice replay record title", "wait 3000", "end"], [],
        ["^\\[restart\\] .* \\(replay\\)",
         "^\\[replay\\] saved .*[/\\\\]replays[/\\\\]Replay [^/\\\\]*\\.pcreplay \\(300 frames\\)",
         "^\\[restart\\] the program started ended \\(0\\)"], clip=False, timeout=300, input_end=False)


REPLAYS_FROM = {"user_from": f"{PREFIX}replays_page_record",
                "user_files": ["tests/port/testpass/files/replays/damaged.pcreplay>replays/damaged.pcreplay"]}


def replays_delete():
    inp = ["wait 200", "practice replay list", "practice replay delete", "practice replay pick 1",
           "practice replay delete", "practice replay delete no", "practice replay list", "practice replay pick 1",
           "practice replay delete yes", "practice replay delete", "practice replay delete yes",
           "practice replay list", "practice replay pick 0", "practice replay delete", "practice replay delete yes",
           "practice replay list", "end"]
    return scenario(
        "Practice > Replays' Delete (replays_page_record's 'Page test' and a damaged file): nothing picked, "
        "refused; the damaged file's Delete asked and answered Keep it (both still there); a yes without the "
        "question refused; then each deleted after its question, the list read again each time down to none",
        "Practice: replays (Delete)", "",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 2000},
        inp, [],
        ["^\\[input\\] practice replay: Pick a replay first\\.",
         "^\\[replay\\] page: asked to delete 1, damaged\\.pcreplay$", "^\\[replay\\] page: kept 1$",
         "(?s)page: kept 1\\n.*^\\[replay\\] page: 2 replays$",
         "^\\[input\\] practice replay: Press Delete first: it asks before deleting\\.",
         "^\\[replay\\] deleted .*[/\\\\]damaged\\.pcreplay$", "(?s)deleted .*damaged.*^\\[replay\\] page: 1 replays$",
         "^\\[replay\\] deleted .*[/\\\\]Page test [^/\\\\]*\\.pcreplay$", "^\\[replay\\] page: 0 replays$"],
        clip=False, timeout=200, extra=dict(REPLAYS_FROM))


def replays_delete_look(lang):
    menu = LANGS[lang][0]
    inp = ["wait 240", "practice replay list", "practice replay pick 0", "wait 30", "shot clip_start",
           "shot picked", "practice replay delete", "wait 40", "shot asked", "practice replay delete yes", "wait 40",
           "shot deleted", "wait 20", "shot clip_end", "end"]
    return scenario(
        f"Practice > Replays' Delete seen in {lang} (the PC settings page open, searched for 'replay'): a replay "
        "picked, Delete pressed: its question with Keep it and Delete it, then the answer: the row gone and "
        "'Replay deleted.'; each text in its box",
        f"Practice: replays, Delete ({lang})", "picked -> Delete's question -> deleted",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 1500, "TTYD_SETTINGS_OPEN": "1",
         "TTYD_SETTINGS_TAB": "Tools", "TTYD_SETTINGS_SEARCH": "replay", "TTYD_TR_MISS": "{out}/tr_miss.txt"},
        inp, ["picked", "asked", "deleted"],
        ["^\\[replay\\] page: asked to delete 0, ", "^\\[replay\\] deleted "],
        settings={"menu_language": menu}, step=3, timeout=240,
        versions=["jp"] if lang == "ja" else ["us"],  # (a US build puts Japanese back to Auto: tr.cpp)
        extra=dict(REPLAYS_FROM, ui_shots=True,
                   file_must_not={"tr_miss.txt": ["Delete|Keep it|for good|Replay deleted"]}))


# --- Mods > Mods: on/off and the order, two text mods replacing the same line (files/modorder) ---

def mods_page(variant):
    a, b = "dev\\.ttyd\\.order-a", "dev\\.ttyd\\.order-b"
    wins, must = None, []
    if variant == "order":
        steps, wins = ["practice mod down dev.ttyd.order-a"], "B"
        files = [f"^{b}\\n{a}$"]
        must = [f"^\\[mods\\] page 0: {b} on", f"^\\[mods\\] page 1: {a} on"]
        what = "order test A moved down (Move down): B is first now and its line wins"
    elif variant == "off":
        steps, wins = ["practice mod off dev.ttyd.order-a"], "B"
        files = [f"^-{a}\\n{b}$"]
        must = [f"^\\[mods\\] page 0: {a} off", f"^\\[mods\\] page 1: {b} on"]
        what = "order test A (first, winning) turned off with its tick box: B's line shows instead"
    elif variant == "all_off":
        steps = ["practice mod off dev.ttyd.order-a", "practice mod off dev.ttyd.order-b"]
        files = [f"^-{a}\\n-{b}$"]
        must = [f"^\\[mods\\] page 0: {a} off", f"^\\[mods\\] page 1: {b} off"]
        what = "both turned off: the game's own line is back"
    else:
        steps, wins = ["practice mod up dev.ttyd.order-a", "practice mod down dev.ttyd.order-b",
                       "practice mod on no.such.mod"], "A"
        files = [f"^{a}\\n{b}$"]
        must = ["^\\[input\\] practice mod: It is first already\\.", "^\\[input\\] practice mod: It is last already\\.",
                "^\\[input\\] practice mod: No mod with that id in the list\\."]
        what = ("Move up on the first, Move down on the last and an unknown mod refused with the page's reasons; "
                "nothing changed: A still wins")
    inp = (["wait 60", "practice mods"] + [x for st in steps for x in (st, "wait 10")] +
           ["practice warp hei_01", "wait 240", "battle 0", "wait 300", "shot clip_start", "shot line", "wait 200",
            "shot clip_end", "end"])
    line = {"A": "order test A", "B": "order test B", None: "One more thing, Mario"}[wins]
    other = [x for x in ("order test A", "order test B", "One more thing, Mario") if x != line]
    return scenario(
        "Mods > Mods (the page's tick boxes and Move up/down: practice mod), two text mods that replace the same "
        f"line (Goombella's first in Petal Meadows' first battle): {what}; mods.txt written in the new order, the "
        "list in the log, the battle's line read from the message log",
        f"Mods: the mod list ({variant})", "the list changed -> the next room -> the battle's line",
        {"TTYD_MAP": "hei_01", "TTYD_STORY": 24, "TTYD_EXIT_FRAMES": 3000, "TTYD_MESSAGE_LOG_PRINT": "1"},
        inp, ["line"], ["^\\[mods\\] page: 2 mods$", f"\\[message log\\] .*{line}"] + must,
        must_not=[f"\\[message log\\] .*{x}" for x in other], step=3, timeout=300,
        extra={"user_files": ["tests/port/testpass/files/modorder/mods"], "file_must": {"user/mods/mods.txt": files}})


# --- Practice > Trick practice: every built-in set-up warped to, a spot kept and warped back to ---

def builtin_tricks():
    """[(map, story value)] in the page's order: tricks_aurora.c's kBuiltin, the values from evt_story.h"""
    import re
    src = open(os.path.join(REPO, "port", "src", "aurora", "tricks_aurora.c"), encoding="utf-8").read()
    start = src.index("kBuiltin[] = {")
    table = src[start:src.index("};", start)]
    story_h = open(os.path.join(REPO, "include", "evt", "evt_story.h"), encoding="utf-8").read()
    values = dict(re.findall(r"^\s*(STORY_\w+)\s*=\s*(\d+)", story_h, re.M))
    return [(m, int(values[st])) for m, st in re.findall(r'\{"(\w+)",\s*(STORY_\w+)\}', table)]


def trick(i, m, story):
    inp = ["wait 200", "practice tricks", "shot clip_start", f"practice trick {i}", f"wait_map {m} 3000",
           "wait 150", "where", "shot arrived", "wait 60", "shot clip_end", "end"]
    return scenario(
        f"Practice > Trick practice, set-up {i} ({m}, story {story}) warped to from Rogueport as its Warp button "
        "does: the room reached with the story set",
        f"Practice: trick practice ({m})", "Warp -> the set-up's room",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 4000},
        inp, ["arrived"],
        ["^\\[tricks\\] page: \\d+ set-ups$", f"^\\[tricks\\] page {i}: [^\\n]*\\({m}\\)$",
         f"^\\[tricks\\] [^\\n]*: {m}, story {story}$", f"^\\[input\\] practice trick {i} *: done",
         f"where: map '{m}', "],
        step=4, dither="light", timeout=300)


def trick_save_spot():
    n = len(builtin_tricks())
    inp = ["wait 200", "stick 127 0 50", "wait 30", "where", "shot clip_start", "practice trick save Plaza_spot",
           "wait 10", "practice trick reload", "practice trick 0", "wait_map hei_01 3000", "wait 60",
           f"practice trick {n}", "wait_map gor_01 3000", "wait 120", "where", "shot back", "shot clip_end", "end"]
    return scenario(
        "Practice > Trick practice's Keep this spot (named Plaza_spot) in Rogueport's plaza after a walk: kept in "
        "tricks.txt, listed after Read tricks.txt again (marked *), and warped back to from Petal Meadows: the same "
        "room, Mario where he stood",
        "Practice: trick practice (a spot kept)", "kept -> away -> warped back to it",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 6000},
        inp, ["back"],
        [f"^\\[tricks\\] page {n}: \\* Plaza_spot$", "^\\[tricks\\] Plaza_spot: gor_01, story 405$",
         "(?s)where: map 'gor_01', Mario at (-?\\d+ -?\\d+ -?\\d+),.*\\[tricks\\] Plaza_spot.*"
         "where: map 'gor_01', Mario at \\1,"],
        step=4, dither="light", timeout=300,
        extra={"file_must": {"user/tricks.txt": ["^Plaza_spot\\|gor_01\\|\\|405\\|-?\\d+\\.\\d\\d -?\\d+\\.\\d\\d "
                                                 "-?\\d+\\.\\d\\d$"]}})


def trick_refused_battle():
    inp = ["wait 60", "battle 0", "wait_seq 4 1200", "wait 120", "practice trick 0", "wait 60", "where", "end"]
    return scenario(
        "Practice > Trick practice's Warp in a battle: refused with the page's reason (warp in the field), the "
        "battle goes on",
        "Practice: trick practice (refused in battle)", "",
        {"TTYD_MAP": "hei_01", "TTYD_STORY": 70, "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 3000},
        inp, [], ["^\\[input\\] practice trick: Warp in the field, with a file loaded\\.",
                  "^\\[input\\] practice trick 0 *: refused"],
        must_not=["^\\[tricks\\] (?!page)"], clip=False, timeout=200)


def export_characters():
    names = ["a_mario", "c_luigi_pc", "c_kuribo"]
    return scenario(
        "Mods > Export characters ($TTYD_EXPORT_CHARACTER, as its Export button): Mario's field model, Paper Cut's "
        "own Luigi and a Goomba exported to exports/<name>/ in the user folder: each one's model and texture files "
        "and a manifest.json naming its animations (docs/CHARACTERS.md); then the Mods tab's rows seen",
        "Mods: export characters", "",
        {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_EXPORT_CHARACTER": ",".join(names),
         "TTYD_PAUSE_ROW": "Games and mods/Mods/Export characters", "TTYD_EXIT_FRAMES": 1200},
        ["wait 200"] + TO_SETTINGS + ["shot mods_tab", "end"], ["mods_tab"],
        [f"^\\[export\\] {n}: [1-9]\\d* animations, (textures \\S+|no texture file) -> " for n in names],
        must_not=["^\\[export\\] \\S+: not "], clip=False,
        extra={"file_must": {f"user/exports/{n}/manifest.json": [f'"model": "{n}"', '"animations": \\[\\{"name"']
                             for n in names}})


def main():
    check = "--check" in sys.argv[1:]
    want = {n: json.dumps(s, indent=1, ensure_ascii=False) + "\n" for n, s in all_scenarios().items()}
    have = {f[:-5] for f in os.listdir(OUT) if f.startswith(PREFIX) and f.endswith(".json")}
    bad = 0
    for n, text in want.items():
        path = os.path.join(OUT, n + ".json")
        # (newline="" reads the file as it is; a checkout's CRLF counts as LF)
        old = open(path, encoding="utf-8", newline="").read().replace("\r\n", "\n") if os.path.exists(path) else None
        if old != text:
            bad += 1
            if not check:
                open(path, "w", encoding="utf-8", newline="\n").write(text)
    for n in have - set(want):
        bad += 1
        if not check:
            os.remove(os.path.join(OUT, n + ".json"))
    if check:
        if bad:
            print(f"gen_practice_look: {bad} scenario files differ from what it writes (run it)")
            return 1
        print(f"gen_practice_look: {len(want)} scenarios as written")
        return 0
    print(f"gen_practice_look: {len(want)} scenarios, {bad} written or removed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
