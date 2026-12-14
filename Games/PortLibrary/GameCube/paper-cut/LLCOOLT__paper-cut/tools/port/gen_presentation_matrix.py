#!/usr/bin/env python3
"""Writes the presentation matrix (tests/port/testpass/sp_*.json, group "presentation_matrix"): the settings tabs
Display, Graphics, Audio, Controls, Interface, Accessibility and Language, each row changed the way a player
changes it, from the Start menu's Settings tab (the row's own page: $TTYD_PAUSE_ROW only puts the cursor on the
row, the presses are the script's), each value captured on the page and its effect after the menu closes; an
OFF pass with the row left alone; stills of every page in the six menu languages at 4:3, 16:9, 21:9 and on a
phone; and the input-parity runs (a controller, the keyboard, the mouse, touch). The rows are read from the
sources by settings_rows.py (their labels, keys, kinds and values), so a row added there is a scenario here.

  sp_set_<key>          every value of the row set from its page, a still of the page and one of its effect after
                        each (field, battle or talk, as the row shows itself), back to where it was; review clip
                        of the first value (group sp_set)
  sp_set_<key>_off      the same room with the row's page opened and left alone: no change logged (sp_off)
  sp_page_<slug>        a row that is a section of the full page ("On the full page" in the Start menu): A on it
                        opens the full settings page on its tab, captured with the page (sp_set)
  sp_look_<tab>_<asp>   the tab's page, screenful by screenful, and the Settings tab's list, in the six menu
                        languages, at 4:3, 16:9, 21:9 and on a phone (sp_look); every listed feature on (its
                        Experimental tag beside its rows' names, group exp_tag)
                        (sp_look)
  sp_full_<lang>_<asp>  the full page (F1) walked tab by tab, in that language and shape (sp_look)
  sp_launcher_<tab>_<lang> the launcher's Settings tab on that tab, in that language (sp_look)
  sp_parity_<way>       the Start menu's Settings rows by one input alone: a controller, the keyboard, the mouse
                        (no keys once the menu is open), touch (group sp_parity)

Rows that only a real device can change (the display mode, a phone's orientation and notch, Android's system bars
and graphics API, the DualSense's speaker and touchpad) get no scenario: the presentation status file lists them
under "needs people".

    python3 tools/port/gen_presentation_matrix.py [--list] [--check]   (--check: write nothing, exit 1 if a file differs)
    python3 tools/port/testpass.py run sp_set --run <name> --versions us
"""
import json
import math
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import settings_rows  # noqa: E402
import scenario_write  # noqa: E402
from scenario_write import write_json  # noqa: E402
from event_waits import eventize  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}  # menu_language (tr.cpp: 0 is Auto)
# pt-BR (#69): Paper Cut's own menus only, so only the launcher's Display and Language tabs are seen in it
LAUNCHER_ONLY_LANGS = {"ptbr": (7, ("Display", "Language"))}
LANG_NAMES = {"ptbr": "pt-BR"}
ASPECTS = {"43": (1, 960, 720), "169": (2, 1280, 720), "219": (4, 1680, 720)}  # aspect_ratio, window
PHONE = "2532x1170@460,141,0,141,63"  # a 6.1 in iPhone sideways (title_modes_touch's)

# the rooms: Rogueport's square (the field), Petal Meadows (a fight), the Great Tree's Charlieton (a talk)
FIELD = {"TTYD_MAP": "gor_01", "TTYD_STORY": "24", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 60000}
BATTLE = {"TTYD_MAP": "hei_01", "TTYD_STORY": "25", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 120000,
          "TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_GOD": "1"}
TALK = {"TTYD_MAP": "mri_00", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 60000}
SETTINGS = {"background_input": 1}
# (Charlieton is outside the Great Tree only with the remake's merchants on: remake_maps_pc.c, off by default)
TALK_SETTINGS = {"remake_merchants": 1}


def scene_settings(scene, r=None):
    return dict(SETTINGS, **(TALK_SETTINGS if scene == "talk" else {}), **SHOWN_BY.get((r or {}).get("key"), {}))

# the Start menu's Settings tab: right seven times from the first tab, then A ($TTYD_PAUSE_ROW: on the row)
# (press_until_menu: Start again every 30 frames until the menu is open; in Petal Meadows at story 25 the game
# took no Start for a while after control came back, though Mario stood still: the menu wasn't allowed yet)
TO_SET = ["press_until_menu start 600", "wait 50"] + ["press_until_tab right settings 600", "wait 20"] + ["press a", "wait 60"]
# (the menu back: a right click; four: the page, the list, the tabs and one to spare)
CLOSE = ["back", "wait 30"] * 3 + ["back", "wait 60"]
# (control comes back while Mario is still falling into Petal Meadows at story 25: a Start then is lost; he lands
# about 60 frames later, so the menu waits 180)
PRE = ["wait_seq 2 3000", "press_until_control b 3000", "wait 180"]
# (the field's stills: Rogueport's open west side, clear of the gallows, which hid Mario at his first place)
FIELD_SPOT = ["goto -170 0 160", "wait 30"]


def pre(scene):
    return list(PRE) + (FIELD_SPOT if scene == "field" else [])


# a row drawn inside another's panel (port/settings/features/mode_panels.cpp kInside): $TTYD_PAUSE_ROW opens that
# panel on it, so the menu takes one B more to close
def insides():
    with open(os.path.join(ROOT, "port", "settings", "features", "mode_panels.cpp"), encoding="utf-8") as f:
        src = f.read()
    body = src[src.find("kInside[]"):]
    body = body[:body.find("};")]
    return {m.group(1): m.group(2) for m in re.finditer(r'\{"((?:[^"\\]|\\.)*)",\s*"((?:[^"\\]|\\.)*)"\}', body)}


INSIDE = insides()  # a row's label -> the row whose panel it is in
PANELS = set(INSIDE.values())  # the rows with a panel: A opens it (a setting's value changed on the row itself)


def close_of(r):
    return CLOSE + (["back", "wait 30"] if r["label"] in INSIDE else [])


# rows the game shows only under a condition of their own (settings_ui.cpp's widescreenOn, portSettingsSetShown):
# the setting that shows them, in the run's settings
SHOWN_BY = {
    "wide_hud": {"widescreen": 1},     # (Widescreen HUD at the edges: Widescreen on)
    "stereo_depth": {"stereo_3d": 1},  # (stereo.cpp: 3D depth and Screen distance with a 3D mode on)
    "stereo_screen": {"stereo_3d": 1},
}

# rows only a real device changes: no scenario (GAPS_PRESENTATION.md "needs people")
DEVICE_ONLY = {
    "Display mode": "full screen and borderless need a real monitor (tests are windowed by house rule)",
    "Orientation": "phones and tablets only (Android/iOS build)",
    "Keep clear of the notch": "phones only (a real notch or cutout)",
    "Show the system bars": "Android only",
    "Graphics API": "Android only (GLES or Vulkan)",
    "Sound from the DualSense": "a DualSense's speaker",
    "Touchpad scrolls menus": "a DualSense's touchpad",
}
# rows greyed in the test's setup (portSettingWhyLocked): their presses change nothing here; their own rows cover them
LOCKED_ROWS = {
    "Vivian's lines as in the remake": "greyed until a remake is linked (remake_vivian.cpp): the vivian_jp_* rows",
}
# the scene a row shows itself in (default: the field)
BATTLE_ROWS = {"Action Command cue", "Action commands: attacks", "Action commands: guards",
               "Action command timing in every battle", "Hold instead of mashing", "Tap instead of holding",
               "Game speed", "Slower only in battle", "Less screen shake", "Less flashing", "Turn order",
               "One-switch play", "Scan speed", "Battles that play themselves", "Shape cues", "Large text", "Text size"}
# Battle music rows (pg_battle_theme_<area>): a real fight in the row's own area, an entry of that area's battle
# table whose music is the usual BGM_ZAKO_BATTLE1 (the only track the row swaps), on a map with an NPC to fight
# (input_pc.c's `battle N`); map, story (None: the default), entry. Presses: Battle, Strong foe, Big battle.
BATTLE_MUSIC = {
    "pg_battle_theme_0": ("tik_01", "405", 4),   # Rogueport's underground: tik01 Goombas
    "pg_battle_theme_1": ("hei_01", "25", 4),    # Petal Meadows: hei01 Goomba
    "pg_battle_theme_2": ("win_00", "72", 1),    # Boggly Woods: win_00 Dark Puffs (72: the Sirens' scene over)
    "pg_battle_theme_3": ("tou_03", "143", 1),   # Glitzville: the Goomba Bros.
    "pg_battle_theme_4": ("jin_00", None, 8),    # Creepy Steeple: a Boo
    "pg_battle_theme_5": ("muj_01", None, 9),    # Keelhaul Key: a Green Fuzzy
    "pg_battle_theme_6": ("pik_00", None, 1),    # Poshley Heights: Purple Boos (pik_03's)
    "pg_battle_theme_7": ("moo_01", None, 1),    # the moon: Moon Clefts
    "pg_battle_theme_8": ("las_01", None, 18),   # the Palace of Shadow: Swoopulas
    "pg_battle_theme_9": ("jon_01", None, 1),    # the Pit: a Gloomba
}
THEME_TRACKS = ["BGM_ZAKO_BATTLE1", "BGM_KOBOSS_BATTLE1", "BGM_CHUBOSS_BATTLE1"]  # the row's choices 1..3
TALK_ROWS = {"Message size", "Text size", "Read text aloud", "Reading speed", "Talk blips", "Text language", "Readable text",
             "Second language under the text"}
TOUCH_GROUPS = {"Touch layout", "Touch play"}  # Controls' touch pages: the touch build's rows
MAX_PRESSES = 6        # a long choice (a battle theme): its first values only


def slug(s):
    return re.sub(r"[^a-z0-9]+", "_", s.lower()).strip("_")


def esc(s):
    return re.escape(s).replace("\\ ", " ")


def write(name, d):
    write_json(os.path.join(OUT, name + ".json"), eventize(d))  # (event waits: event_waits.py)


# The matrix's seven sections are the settings tabs as they were before the 13-tab regroup (settings_rows.TABS): the
# scenarios keep their names (sp_look_interface_*, "Interface: HUD size"). A row's section ("was") is the tab it
# was on, from the regroup's map (one entry a row: where it was, its label, where it went); a row the map does not
# list is in the section of its tab's own name. A row's path is its new place: tab, page, row.
MAP = os.path.join(HERE, "specs", "settings3_map.json")
# a section whose rows went to another tab: the tab (and page) most of it is on now ($TTYD_SETTINGS_TAB)
SECTION_TAB = {"Interface": "Display", "Language": "General/Language"}
LEFT_SETTINGS = {"Journal", "Wardrobe"}  # (not Settings tabs: a row there keeps its old path, as the tests name it)


def sections(rows):
    """each row's "was": the section (the old tab) it belongs to"""
    with open(MAP, encoding="utf-8") as f:
        entries = json.load(f)
    by = {}
    for e in entries:
        by.setdefault(e["label"], []).append(e)
    for r in rows:
        es = by.get(r["label"], [])
        here = [e for e in es if e["home"].split(" > ")[-1].startswith(r["tab"]) and e["sub"] == r["group"]]
        es = here or es
        r["was"] = es[0]["old"][0] if es else r["tab"]
    return rows


def path_of(r):
    """$TTYD_PAUSE_ROW for a row: its tab, its page, the row (an Experimental feature's too: no Labs page,
    port/include/port/labs.h)"""
    if r["tab"] in LEFT_SETTINGS:
        return f"{r['was']}/{r['label']}"
    return f"{r['tab']}/{r['group']}/{r['label']}"


def scene_of(r):
    if r["label"] in BATTLE_ROWS or r.get("key") in BATTLE_MUSIC:
        return "battle"
    if r["label"] in TALK_ROWS:
        return "talk"
    return "field"


HUD_KEYS = {"hud_scale", "wide_hud", "aspect_ratio", "aspect_max", "widescreen", "side_bars"}


def hud_row(r):
    """a row whose effect is on the status bar, which the field shows only once Mario has stood still 10 s"""
    return r.get("key") in HUD_KEYS


def effect(scene, k, hud=False, fight="battle"):
    """after the menu closed: the row's effect, captured as v<k>_fx (hud: after the status bar came up; fight: the
    battle step, `battle N` for an entry of the area's table)"""
    if scene == "field" and hud:
        return ["wait 30", f"hold {'left' if k % 2 == 0 else 'right'} 20", "wait 660", f"shot v{k}_fx"]
    if scene == "battle":
        return ["press_until_control b 1500", "wait 20", fight, "wait_seq 4 1500", "wait 420",
                f"shot v{k}_fx", "wait_seq 2 30000", "wait 90", "press_until_control a 3000", "wait 30"]
    if scene == "talk":
        return ["press_until_control b 1500", "talk rm_charlieton", "wait 150", f"shot v{k}_fx",
                "press_until_control b 1500", "wait 30"]
    # (a few steps, left and right by turns: he stays on the open side, seen walking and then standing)
    return ["wait 30", f"hold {'left' if k % 2 == 0 else 'right'} 20", "wait 40", f"shot v{k}_fx"]


def presses(r):
    """the presses on the row, one value each: a toggle or choice round to where it was; a slider up two, down
    four, up two"""
    kind = r["kind"]
    if r.get("key") in BATTLE_MUSIC:
        return ["right"] * len(THEME_TRACKS)
    if kind == "slider":
        return ["right", "right", "left", "left", "left", "left", "right", "right"]
    n = len(r.get("values") or []) or r.get("count") or {"framerate": 5, "resolution": 9, "fps": 5,
                                                        "ac_cue": 3}.get(r.get("key"), 2)
    return ["right"] * min(n, MAX_PRESSES)


# the Remaster row's parts (remaster.cpp, rt_lighting.cpp): shown under its Custom
REMASTER_PARTS = ("remaster_shadows", "remaster_ssao", "remaster_dof", "remaster_grading", "remaster_rim",
                  "rt_lighting")


def base_env(r, scene):
    env = dict({"battle": BATTLE, "talk": TALK}.get(scene, FIELD))
    env["TTYD_PAUSE_ROW"] = path_of(r)
    if r.get("key") in ("remake_look", "remake_rooms"):
        env["TTYD_REMAKE_ROOT"] = "{remakedir}"  # (greyed until a remake is linked: remake_look.cpp)
    if r.get("key") in BATTLE_MUSIC:
        m, story, _ = BATTLE_MUSIC[r["key"]]
        env["TTYD_MAP"] = m
        env.pop("TTYD_STORY", None)
        if story:
            env["TTYD_STORY"] = story
    if r.get("lab"):
        env["TTYD_LABS"] = "all"
    if r.get("key") in REMASTER_PARTS:
        # (a part's row shows under the Remaster row's Custom, settings merge 6: the run starts on Custom)
        env["TTYD_REMASTER_CUSTOM"] = "1"
    if r.get("key") in ("ac_attack_assist", "ac_guard_assist"):
        # (the auto battle sets both to Automatic every second: the row's own change undone before it is seen)
        env["TTYD_AUTO_BATTLE_ASSIST"] = "-1"
    return env


def fight_of(r):
    """the battle step: a battle music row's fight in its own area, else the nearest enemy's"""
    return f"battle {BATTLE_MUSIC[r['key']][2]}" if r.get("key") in BATTLE_MUSIC else "battle"


def set_scenario(r):
    scene = scene_of(r)
    env = base_env(r, scene)
    steps = presses(r)
    inp = pre(scene) + ["shot clip_start"] + TO_SET + ["shot v0_row"]
    shots = ["v0_row"]
    for k, p in enumerate(steps, 1):
        if k > 1:
            inp += TO_SET
        inp += [f"press {p}", "wait 30", f"shot v{k}_row"] + close_of(r) + effect(scene, k, hud_row(r), fight_of(r))
        shots += [f"v{k}_row", f"v{k}_fx"]
        if k == 1:
            # (a fight's clip ends at its still, not after the whole fight: the clip holds 3600 frames)
            inp.insert(inp.index("shot v1_fx") + 1, "shot clip_end") if scene == "battle" else \
                inp.append("shot clip_end")
    inp += ["where", "end"]
    must = [rf"\[pause\] row '{esc(path_of(r))}': the cursor on it", rf"\[pause\] set {esc(r['label'])}: "]
    n = len(r.get("values") or [])
    if r["kind"] in ("toggle", "choice") and n:
        # (each value the presses reach: round to the first when they are all pressed; a long choice's first ones)
        must += [rf"\[pause\] set {esc(r['label'])}: .*\({v}\)$" for v in sorted({k % n for k in range(1, len(steps) + 1)})]
    if r.get("key") in BATTLE_MUSIC:
        # (each pick heard in the area's fight: the theme's line, the fight asked for the usual music)
        area = esc(r["label"].split(": ", 1)[1])
        must += [rf"\[music\] battle theme in {area}: .* \({t}\)" for t in THEME_TRACKS]
        # (psbgm keeps the track the game asked for, the usual one; the theme's line names the one heard)
        must.append(r"\[music\] battle music: BGM_ZAKO_BATTLE1")
    note = " (from the next start: the effect stills show the value saved, not yet drawn)" \
        if "next start" in " ".join(r.get("notes") or []).lower() else ""
    d = {
        "desc": f"Presentation matrix: {r['was']} > {r['label']} ({r.get('key') or r['kind']}) changed from its "
                f"own row in the Start menu's Settings tab, {len(steps)} presses, a still of the row and of the "
                f"{scene} after each{note}",
        "groups": ["presentation_matrix", "sp_set"], "versions": ["us"], "new": True,
        "env": env, "settings": scene_settings(scene, r), "input": inp, "expect_shots": shots, "log_must": must,
        "log_must_not": [r"\[pause\] row '.*': not found"],
        "timeout": 300 + (240 if scene == "battle" else 60 if hud_row(r) else 30) * len(steps),
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 3600, "window": "640x480",
                 "feature": f"{r['was']}: {r['label']}",
                 "shows": f"Start > Settings > {r['was']} > {r['label']}: one press, the menu closed, the "
                          f"{scene} with the new value"},
    }
    if r.get("only"):
        d["versions"] = [r["only"]]  # (a row shown on one release alone: Run at 50 Hz on the European)
    if r["group"] in TOUCH_GROUPS:
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    return d


def off_scenario(r):
    scene = scene_of(r)
    env = base_env(r, scene)
    inp = pre(scene) + TO_SET + ["shot v0_row"] + close_of(r) + effect(scene, 0, hud_row(r), fight_of(r)) + ["where", "end"]
    d = {
        "desc": f"Presentation matrix, off: {r['was']} > {r['label']}'s row opened and left alone; the {scene} "
                "as it was, no change logged",
        "groups": ["presentation_matrix", "sp_off"], "versions": ["us"], "new": True,
        "env": env, "settings": scene_settings(scene, r), "input": inp, "expect_shots": ["v0_row", "v0_fx"],
        "log_must": [rf"\[pause\] row '{esc(path_of(r))}': the cursor on it"],
        "log_must_not": [rf"\[pause\] set {esc(r['label'])}: "], "timeout": 600 if scene == "battle" else 300,
    }
    if r.get("key") in BATTLE_MUSIC:
        # (the game's own: the usual battle music, no theme picked)
        d["log_must"].append(r"\[music\] battle music: BGM_ZAKO_BATTLE1")
        d["log_must_not"].append(r"\[music\] battle theme in ")
    if r.get("only"):
        d["versions"] = [r["only"]]
    if r["group"] in TOUCH_GROUPS:
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    return d


# a section whose Start-menu row is a row of its own (its feature's form, port/settings/features/*.cpp
# portPauseRow), not the section's name: that row's name, what it notes, the page A opens there
OWN_ROW = {"Message log": ("Read the message log", "the pages kept", "the log's own page in the menu")}
# a section left out: played by its own rows
OWN_ROWS_ELSEWHERE = {"Stick calibration": "its row is Calibrate sticks... (its own page): the stickcal_* rows"}


def page_scenario(r):
    """a section's row: A opens the full page on its tab (or, OWN_ROW, the feature's own page)"""
    env = base_env(r, "field")
    own = OWN_ROW.get(r["label"])
    if own:
        env["TTYD_PAUSE_ROW"] = path_of(dict(r, label=own[0]))
    inp = list(PRE) + ["shot clip_start"] + TO_SET + ["shot v0_row", "press a", "wait 90", "shot v1_page",
                                                      "shot clip_end", "dev key esc 4", "dev wait 60",
                                                      "dev ifnot page closed then key esc 4", "dev wait 40",
                                                      "dev expect page closed", "where", "end"]
    desc = f"Presentation matrix: {r['was']} > {r['label']} (a section of the full page): its row in the Start " \
           "menu's Settings tab, A: the full settings page opens on its tab (captured with the page), Esc closes it"
    if own:
        desc = f"Presentation matrix: {r['was']} > {r['label']}: its row in the Start menu's Settings tab ({own[0]}, " \
               f"{own[1]}), A: {own[2]} (captured), Esc closes"
    return {
        "desc": desc,
        "groups": ["presentation_matrix", "sp_set"], "versions": ["us"], "new": True, "ui_shots": True,
        "env": env, "settings": dict(SETTINGS), "input": inp, "expect_shots": ["v0_row", "v1_page"],
        "log_must": [rf"\[pause\] row '{esc(env['TTYD_PAUSE_ROW'])}': the cursor on it",
                     r"^\[flows\] ok: page closed"],
        "timeout": 300,
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 1800, "window": "640x480",
                 "feature": f"{r['was']}: {r['label']}",
                 "shows": f"Start > Settings > {r['was']} > {r['label']} > A: the full page on its tab"},
    }


def tab_rows(rows, tab):
    # (an Experimental feature's rows with the rest: no Labs page; its switch's row adds one more)
    return [r for r in rows if r["was"] == tab]


# Japanese menus need the Japanese release (tr.cpp: a US or EU build puts menu_language 6 back to Auto, its font
# has no Japanese letters): a language walk's ja leg is a JP row of its own. JP_TOUCH: a JP touch build to run the
# phone's on (none yet: the phone rows' ja leg is left out)
JP_TOUCH = False
US_ONLY_ROWS = {"Text language"}  # (text_language.cpp: on G8ME01 alone)


def look_tab(rows, tab, asp, ja=False):
    rs = tab_rows(rows, tab)
    if ja:  # (rows the JP release hasn't: Run at 50 Hz (Europe's), Text language (the US release's,
        # text_language.cpp); r62_jasweep_jp "no match for Language/Text language")
        rs = [r for r in rs if r.get("only") != "eu" and r["label"] not in US_ONLY_ROWS]
    # (the page the walk opens on: the section's first row on its own tab; a row of it now on another tab is
    #  walked from its own scenario)
    home = SECTION_TAB.get(tab, tab).split("/")[0]
    own = [r for r in rs if r["tab"] == home] or rs
    first = path_of(own[0]) if own else f"{tab}/?"
    slots = len(rs) + len({r["group"] for r in rs}) + len({r["lab"] for r in rs if r.get("lab")})
    pages = max(1, math.ceil(slots / 7))
    env = dict(FIELD, TTYD_PAUSE_ROW=first, TTYD_EXIT_FRAMES=60000, TTYD_LABS="all")
    settings = dict(SETTINGS)
    d = {"groups": ["presentation_matrix", "sp_look"] + (["exp_tag"] if any(r.get("lab") for r in rs) else []),
         "versions": ["jp"] if ja else ["us"], "new": True}
    if asp == "phone":
        d["build"] = "touch"
        env["TTYD_TOUCH_DEVICE"] = PHONE
    else:
        ar, w, h = ASPECTS[asp]
        settings.update(aspect_ratio=ar, window_w=w, window_h=h)
    inp = list(PRE)
    shots = []
    for lang, n in LANGS.items():
        if (lang == "ja") != ja:
            continue
        inp += [f"setting menu_language {n}", "wait 10"] + TO_SET
        for p in range(pages):
            if p:
                inp += ["press down", "wait 12"] * 7 + ["wait 20"]
            inp.append(f"shot {lang}_{p}")
            shots.append(f"{lang}_{p}")
        inp += ["back", "wait 40", f"shot {lang}_list"] + ["back", "wait 30"] * 2 + ["back", "wait 40"]
        shots.append(f"{lang}_list")
    inp += ["end"]
    where = "a phone (sideways)" if asp == "phone" else f"{asp[:-1]}:{asp[-1:]}"
    d.update({
        "desc": f"Presentation matrix, look: the Start menu's Settings > {tab} page, {pages} screenful(s) and the "
                f"Settings list, " + ("in Japanese (the JP release)" if ja else "in the menu languages but Japanese")
                + f", on {where} (every "
                f"Experimental feature on: its tag beside its rows' names)",
        "env": env, "settings": settings, "input": inp, "expect_shots": shots, "timeout": 300 + 60 * pages,
        "log_must_not": [r"font: no glyph for"],
    })
    return d


def full_page(lang, asp):
    d = {
        "desc": f"Presentation matrix, look: the full settings page (F1) over Rogueport, every tab walked top to "
                f"bottom ($TTYD_SETTINGS_WALK, each screenful captured with the page), in {lang} on "
                + ("a phone (sideways)" if asp == "phone" else f"{asp[:-1]}:{asp[-1:]}")
                + " (every Lab on)",
        "groups": ["presentation_matrix", "sp_look"], "versions": ["jp"] if lang == "ja" else ["us"], "new": True,
        "ui_shots": True,
        "env": {"TTYD_MAP": "gor_01", "TTYD_TEST_F1_AT": "900", "TTYD_SETTINGS_WALK": "1", "TTYD_LABS": "all",
                "TTYD_EXIT_FRAMES": 9000},
        "settings": dict(SETTINGS, menu_language=LANGS[lang]),
        "log_must": [r"\[walk\] settings page"], "timeout": 700,
    }
    if asp == "phone":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    else:
        ar, w, h = ASPECTS[asp]
        d["settings"].update(aspect_ratio=ar, window_w=w, window_h=h)
    return d


def launcher(tab, lang):
    name = f"launcher_{slug(tab)}_{lang}"
    where = SECTION_TAB.get(tab, tab)
    return {
        "desc": f"Presentation matrix, look: the launcher's Settings tab on {tab}, in {LANG_NAMES.get(lang, lang)} (no game; every Lab on): its top, captured",
        "groups": ["presentation_matrix", "sp_look", "launcher"], "versions": ["jp"] if lang == "ja" else ["us"],
        "new": True, "backend": "offscreen", "disc": False, "exit": "any", "timeout": 90,
        "env": {"TTYD_NO_LAUNCHER": None, "TTYD_LAUNCHER_TAB": "Settings", "TTYD_SETTINGS_TAB": where,
                "TTYD_SETTINGS_TABS_LOG": 1, "TTYD_LAUNCHER_SHOT": f"6:{name}", "TTYD_LAUNCHER_STILL": 1,
                "TTYD_LAUNCHER_SHOT_EXIT": 1, "TTYD_LABS": "all"},
        "settings": dict(SETTINGS, menu_language=LANGS[lang] if lang in LANGS else LAUNCHER_ONLY_LANGS[lang][0]),
        "expect_shots": [name],
        "log_must": [r"\[launcher\] the captures made", rf"\[settings\] {esc(where)} on the launcher's page: \d+ rows"],
        "log_must_not": [r"\*\*\* crash", rf"\[settings\] {esc(where)} on the launcher's page: not there"],
    }


# --- input parity: Interface's HUD size (a number, 50-150 by 5, 100 at first) and Menu speed (a choice) under it.
# Its row is the first of the HUD and pop-ups sub-tab with $TTYD_PAUSE_ROW (layout B: the strip above the rows, no
# page or group heading; 11-27 "dev hover row:HUD_size" and "finger row:Menu_speed" put them at y 112 and 88, on
# 4:3 and the phone alike): the tap places below are the game's 2D units (port/src/common/menu_tap_pc.c: 608 x 480
# from the middle, y up) as picture fractions; x the page's middle, any shape. The mouse's run finds the row by its
# name first and checks it is at ROW_Y (HUD_AT), so a page that moves again fails there, not on another row's taps
# (the fixed y 62 of the old page heading hit Performance overlay)
HOVER_NEXT = "hover 0.5 0.317"  # Menu speed, the row under HUD size (y 88: y 112 - one row of 24)
TAP_NEXT = "tap 0.5 0.317"
# the cursor's number's - , + and bar (pause_settings_aurora.c BAR_X0 114, BAR_PAD 20, VALUE_X 244), on HUD size's
# line: x as a fraction of 608 from the middle (4:3)
ROW_Y = 0.267
HUD_AT = rf"^\[flows\] hover row:HUD_size: at [0-9.]+, {ROW_Y:.3f}$"


def at(gx):
    return f"{gx / 608 + 0.5:.4f} {ROW_Y}"


MINUS, PLUS = f"tap {at(122)}", f"tap {at(236)}"
BAR_LEFT, BAR_MID, BAR_RIGHT = at(134), at(179), at(224)
# a pointer's way with a number: - lowers, + raises, a press on the bar and a drag along it set it there
POINTER_SLIDER = [MINUS, "dev wait 20", "shot hud_minus_95", PLUS, "dev wait 20", PLUS, "dev wait 20",
                  "shot hud_plus_105", f"tap {BAR_LEFT}", "dev wait 20", "shot hud_bar_50", f"drag {BAR_MID}",
                  "dev wait 10", f"drag {BAR_RIGHT}", "dev wait 20", "shot hud_drag_150", f"drag {BAR_MID}",
                  "dev wait 20", "shot hud_drag_100"]
POINTER_MUST = [r"\[pause\] set HUD size: .*\(95\)$", r"\[pause\] set HUD size: .*\(105\)$",
                r"\[pause\] set HUD size: .*\(50\)$", r"\[pause\] set HUD size: .*\(150\)$",
                r"\[pause\] set HUD size: .*\(100\)$"]
PARITY_MUST = [r"\[pause\] row 'Display/HUD and pop-ups/HUD size': the cursor on it", r"\[pause\] set HUD size: .*\(105\)$",
               r"\[pause\] set Menu speed: "]
# the Start menu's Settings tab, clicked where the menu draws it (flows' "tab:settings", whatever the tabs before
# it), twice: to it, then into it
SETTINGS_TAB = "dev click tab:settings"


def parity(way):
    env = dict(FIELD, TTYD_PAUSE_ROW="Display/HUD and pop-ups/HUD size", TTYD_EXIT_FRAMES=20000)
    settings = dict(SETTINGS, aspect_ratio=1, window_w=960, window_h=720)
    must = list(PARITY_MUST)
    if way in ("pad", "key", "touch"):
        dev = {"pad": lambda k: f"dev pad 1 {'confirm' if k == 'a' else 'cancel' if k == 'b' else k} 4",
               "key": lambda k: f"dev key {'esc' if k == 'b' else k} 4",
               "touch": lambda k: f"dev touch {k} 4" if k in ("a", "b", "start") else f"dev touch stick-{k} 4"}[way]
        inp = (["dev pad 1 attach xbox"] if way == "pad" else []) + ["dev wait 240", "shot clip_start", dev("start"),
                                                                     "dev until menu 120", "dev wait 30"]
        inp += ([f"dev ifnot tab=settings then {dev('right')[4:]}", "dev wait 16"] * 10 +
            ["dev expect tab=settings", "dev wait 20", dev("a"), "dev wait 60", "shot hud_100"])
        inp += [dev("right"), "dev wait 20", "shot hud_105", dev("left"), "dev wait 20", dev("left"), "dev wait 20",
                "shot hud_95", dev("right"), "dev wait 20", dev("down"), "dev wait 20", dev("right"), "dev wait 30",
                "shot menu_speed", dev("left"), "dev wait 20", dev("up"), "dev wait 20"]
        if way == "touch":  # (a finger on the number itself, as a phone's player does: -, +, the bar, a drag)
            inp += POINTER_SLIDER
            must += POINTER_MUST
        inp += [dev("b"), "dev wait 30"] + [f"dev ifnot menu closed then {dev('b')[4:]}", "dev wait 30"] * 4
        inp += ["dev expect menu closed", "dev wait 40", "shot field", "shot clip_end", "end"]
        must += [r"\[pause\] set HUD size: .*\(95\)$", r"^\[flows\] ok: menu closed"]
        name = {"pad": "an Xbox controller alone (its stick, A and B)", "key": "the keyboard alone (arrows, its "
                "A key and Esc)", "touch": "the touch controls alone on a phone (the stick, A and B)"}[way]
    else:  # the mouse alone: a right click in the field opens the Start menu, clicks on its Settings tab
        inp = ["dev wait 240", "shot clip_start", "rclick", "dev until menu 120", "dev wait 40", "shot menu_open",
               SETTINGS_TAB, "dev wait 70", SETTINGS_TAB, "dev wait 70", "dev expect page=settings", "shot hud_100"]
        inp += ["dev hover row:HUD_size", "dev wait 20"] + POINTER_SLIDER
        inp += [HOVER_NEXT, "dev wait 20", "shot menu_speed_hover", TAP_NEXT, "dev wait 30", "shot menu_speed",
                "wheel 1", "dev wait 20", "wheel -1", "dev wait 20"]
        inp += ["rclick", "dev wait 30"] * 3 + ["dev ifnot menu closed then back", "dev wait 30"] * 2
        inp += ["dev expect menu closed", "dev wait 40", "shot field", "shot clip_end", "end"]
        must = [m for m in must if "(105)" not in m] + POINTER_MUST + [
            r"\[menu\] right click in the field: Start", r"^\[flows\] ok: menu closed", HUD_AT]
        name = "the mouse alone (a right click in the field opens the Start menu, clicks on its Settings tab; on " \
               "the number: - lowers, + raises, a click on its bar and a drag along it set it; hover, click, the " \
               "wheel, right clicks back)"
    k = inp.index("dev wait 240") + 1  # (on Rogueport's open side, as the matrix's field rows: not behind the gallows)
    inp[k:k] = FIELD_SPOT
    d = {
        "desc": f"Input parity: the Start menu's Settings > Interface rows by {name}: HUD size up and down, Menu "
                "speed changed, out to the field (4:3)",
        "groups": ["presentation_matrix", "sp_parity"], "versions": ["us"], "new": True, "backend": "offscreen",
        "env": env, "settings": settings, "input": inp,
        "expect_shots": ["hud_100", "menu_speed", "field"] + (["hud_drag_150"] if way in ("mouse", "touch") else []),
        "log_must": must,
        "log_must_not": [r"\[pause\] row '.*': not found", "STUCK"], "timeout": 300,
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 3600, "window": "640x480",
                 "feature": f"Input parity: {way}", "shows": f"the Settings tab's rows by {name}"},
    }
    if way == "touch":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    return d


def size_talk(asp, size):
    """a talk with Charlieton at HUD size `size` and Message size at its most (150 with HUD 150; 100 with HUD 50),
    his lines and his choice window, on that shape: the message windows' fit (sp_look)"""
    env = dict(TALK, TTYD_EXIT_FRAMES=20000)
    text = 150 if size > 100 else 100
    settings = dict(SETTINGS, **TALK_SETTINGS, hud_scale=size, text_scale=text)
    d = {"groups": ["presentation_matrix", "sp_look"], "versions": ["us"], "new": True}
    if asp == "phone":
        d["build"] = "touch"
        env["TTYD_TOUCH_DEVICE"] = PHONE
    else:
        ar, w, h = ASPECTS[asp]
        settings.update(aspect_ratio=ar, window_w=w, window_h=h)
    inp = list(PRE) + ["shot clip_start", "talk rm_charlieton", "wait 150", "shot talk_1"]
    shots = ["talk_1"]
    for k in range(2, 6):  # (A through his lines to his choice window; an A past it only goes on)
        inp += ["press a", "wait 90", f"shot talk_{k}"]
        shots.append(f"talk_{k}")
    inp += ["shot clip_end", "press_until_control b 1500", "wait 30", "where", "end"]
    where = "a phone (sideways)" if asp == "phone" else f"{asp[:-1]}:{asp[-1:]}"
    d.update({
        "desc": f"Presentation matrix, look: a talk with Charlieton (his lines and his choice window) at HUD size "
                f"{size}% and Message size {text}%, on {where}: the message windows fit the picture",
        "env": env, "settings": settings, "input": inp, "expect_shots": shots, "timeout": 300,
        "log_must_not": [r"font: no glyph for", r"talk rm_charlieton: no such NPC"],
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 2400, "window": "640x480",
                 "feature": f"Interface: HUD size {size}% in a talk ({where})",
                 "shows": "Charlieton's lines and his choice window at that size"},
    })
    return d


# --- Experimental-tagged rows outside the seven tabs (Settings Plan 1's label-only tags, 11-18: no switch, so no
# off pass): each tag's own row seen in the six menu languages, at 4:3 and 21:9 and on a phone either way, and
# changed by the keyboard, the mouse and touch alone. sp_tag_<id>_<kind>.
#   id: (path for $TTYD_PAUSE_ROW, its label, kind (toggle|choice|section), env added, settings added, what it is)
PORTRAIT = "1170x2532@460,0,141,0,102"  # the same iPhone upright (ftmap_touch_port's)
TAGGED = {
    "badge_presets": ("Helpers/Partners and badges/Badge presets", "Badge presets", "choice", {}, {},
                      "Badges v2's presets (Original, New badges, New and balanced)"),
    "badge_sources": ("Extras/New badges and dishes/Where new badges come from", "Where new badges come from",
                      "section", {}, {}, "Badges v2's page of where each new badge comes from"),
    "colour_sync": ("Multiplayer/Online/Show other players' colours", "Show other players' colours", "toggle", {}, {},
                    "other players' Wardrobe colours on the characters they play online"),
    "online_core": ("Multiplayer/Co-op/Co-op", "Co-op", "toggle", {}, {},
                    "co-op's switch, the online core's first row"),
    # (settings merge 3: Win partners from their bosses is a value of Paper Mario 64 partners)
    "pm64_extras": ("Games and mods/Paper Mario 64: link and partners/Paper Mario 64 partners", "Paper Mario 64 partners",
                    "choice", {"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": 1}, {"pm64_partners": 1},
                    "the Paper Mario 64 extras' rows (the player's ROM linked)"),
    "play_as_060": ("Adventure/Style and hero/Play as", "Play as", "choice", {}, {},
                    "Play as (Mario, Luigi, Peach, Bowser)"),
    "text_scale": ("Accessibility/Seeing/Text size", "Text size", "choice", {}, {"large_text": 4},
                   "Large text, which scales Paper Cut's own text everywhere (text_scale.h): from 200%, the "
                   "textscale rows' size, so every still shows the scaled text"),
}
# Plan 1's other tags (stretch goal): the Field > Modes on/off switches (mode_switches.cpp:
# their change logged as the setting's own line, as world_mode_*'s), Remix's parts, the seeds (numbers), the
# post-game extras, the daily specials, chat's controls, Paper Mario 64's bosses in the story
MODE_PAGE = {"versus": "Party", "raid": "Party", "cards": "Party", "boss_rush": "Battles", "refights": "Battles",
             "endless_pit": "Battles", "chapters": "Story", "trophy_room": "Story", "exhibitions": "Battles"}
MODE_SWITCHES = {"versus": "Versus battle", "raid": "Raid boss", "cards": "Tattle cards", "boss_rush": "Boss rush",
                 "refights": "Boss refights", "endless_pit": "Endless Glitz Pit", "chapters": "Chapter select",
                 "trophy_room": "Trophy room", "exhibitions": "Exhibition matches"}
for _id, _label in MODE_SWITCHES.items():
    TAGGED[f"modesw_{_id}"] = (f"Modes/{MODE_PAGE[_id]}/{_label}", _label, "toggle", {}, {},
                               f"{_label}'s on/off switch in Field > Modes (its entrance in the world with it)")
TAGGED.update({
    "remix_parts": ("Adventure/Twists/Badge draft", "Badge draft", "toggle", {}, {},
                    "Remix's badge draft, seed and Master Quest sets"),
    "paper_tower_seed": ("Modes/Runs/Paper Tower seed", "Paper Tower seed", "slider", {}, {},
                         "the Paper Tower's seed (a number)"),
    "trophy_extras": ("Modes/Story/Gold Medal", "Gold Medal", "section", {}, {},
                      "the Gold Medal and the Gallery after the story"),
    "daily_specials": ("Modes/Daily/Daily shop specials", "Daily shop specials", "toggle", {}, {},
                       "the daily shop specials and Daily shop specials: today's"),
    "chat_controls": ("Tools/Streaming/Allow the harmful ones", "Allow the harmful ones", "toggle", {}, {},
                      "chat's cooldown, harmful effects and Chat page"),
    # (settings merge 3: in the story is a value of Paper Mario 64 bosses, on the Paper Mario 64 page)
    "pm64_story_bosses": ("Games and mods/Paper Mario 64: bosses and world/Paper Mario 64 bosses", "Paper Mario 64 bosses",
                          "choice", {"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": 1}, {"pm64_bosses": 1},
                          "Paper Mario 64's bosses met in the story (the player's ROM linked)"),
})
TAG_ENV = dict(FIELD, TTYD_STORY="405", TTYD_EXIT_FRAMES=30000)


def tag_change(kind, dev=None):
    """the press on the row: A on a section (its page opens), right on a toggle or choice"""
    k = "a" if kind == "section" else "right"
    return [dev(k) if dev else f"press {k}", "dev wait 40" if dev else "wait 40"]


def tag_base(tid, what, desc, inp, shots, must, settings=None, build=None, device=None, versions=("us",)):
    path, label, kind, env, st, _ = TAGGED[tid]
    e = dict(TAG_ENV, TTYD_PAUSE_ROW=path, **env)
    if device:
        e["TTYD_TOUCH_DEVICE"] = device
    d = {"desc": f"Feature {tid}, out of Experimental ({what}): {desc}",
         "groups": ["presentation_matrix", "sp_tag", f"tag_{tid}"], "versions": list(versions), "new": True,
         "backend": "offscreen", "env": e, "settings": dict(SETTINGS, **st, **(settings or {})),
         "input": inp, "expect_shots": shots,
         "log_must": [rf"\[pause\] row '{esc(path)}': (the cursor on it|found on the [^']+ page)"] + must,
         "log_must_not": [r"\[pause\] row '.*': not found", r"font: no glyph for", "STUCK"], "timeout": 420}
    if build:
        d["build"] = build
    return d


def tag_set_must(tid):
    _, label, kind, _, _, _ = TAGGED[tid]
    if tid == "badge_presets":  # (a form row, badge_presets.cpp: its own line, not the settings' "set")
        return [r"\[badges\] preset \S.*: \d+ settings"]
    if tid.startswith("modesw_"):  # (the switch's change: the row's set line or the setting's own)
        return [rf"(\[pause\] set {esc(label)}: |setting mode_on_\w+ = )"]
    return [] if kind == "section" else [rf"\[pause\] set {esc(label)}: "]


def tag_look(tid, asp):
    """the row and its first change, in en, de, fr, es, it (asp: 43, 219, phone_land, phone_port) or ja (JP)"""
    _, label, kind, _, _, what = TAGGED[tid]
    ja = asp == "ja"
    inp = list(PRE) + FIELD_SPOT
    shots = []
    for lang, n in LANGS.items():
        if (lang == "ja") != ja or (asp != "langs" and not ja and lang != "en"):
            continue
        inp += [f"setting menu_language {n}", "wait 10"] + TO_SET + [f"shot {lang}_row"] + tag_change(kind) + \
            [f"shot {lang}_changed"] + (["back", "wait 30"] if kind == "section" else []) + CLOSE
        shots += [f"{lang}_row", f"{lang}_changed"]
    inp += ["where", "end"]
    settings, build, device = {}, None, None
    if asp in ("43", "219"):
        ar, w, h = ASPECTS[asp]
        settings = dict(aspect_ratio=ar, window_w=w, window_h=h)
        where = f"at {asp[:-1]}:{asp[-1:]}, in English"
    elif asp.startswith("phone"):
        build, device = "touch", (PHONE if asp == "phone_land" else PORTRAIT)
        settings = {"widescreen": 1}
        where = f"on a phone {'on its side' if asp == 'phone_land' else 'upright'} (the touch build), in English"
    else:
        where = "in Japanese (the JP release)" if ja else "in en, de, fr, es and it (16:9)"
    return tag_base(tid, what, f"its row in the Start menu's Settings tab, {where}: the row (no Experimental tag "
                               f"beside its name) and after one {'A (its page)' if kind == 'section' else 'press'}",
                    inp, shots, tag_set_must(tid), settings=settings, build=build, device=device,
                    versions=["jp"] if ja else ["us"])


# a pointer on a tagged row (layout B's two-page book: a Modes sub-tab with panels lists its rows on the left
# page). A row with a panel: its first click or tap is its A (the panel opens, its own setting first in it), the
# second, past flows' 240 frames of "chosen by the press before", is that setting's A. A number: its row found by
# name (the hover's or finger's line says where, checked), then a tap on its bar at that height (the left page's
# bar ends at -26 in the menu's 608 wide units, its + at -36; -50 is on the bar for the 4:3 window and the phone:
# a value set either way). A section: its full page opens, which the touch controls hide under, so its Close by
# finger.
TAG_ROW_Y = {"paper_tower_seed": 0.317}  # (Modes > Runs' second row, measured: finger row:Paper_Tower_seed)
TAG_BAR_X = 0.418


def tag_pointer(tid, kind, label, how):
    target = "row:" + label.replace(" ", "_")
    if label in PANELS and not tid.startswith("modesw_"):  # (a mode's switch: its own way, mode_switches.cpp)
        steps = [f"dev {how} {target} 4", "dev wait 40", "dev wait 220", f"dev {how} {target} 4", "dev wait 40"]
        return steps, [rf"\[pause\] panel {esc(label)}: \d+ rows", rf"\[flows\] {how} {esc(target)}: at "]
    if kind == "slider":
        y = TAG_ROW_Y[tid]
        find = "hover" if how == "click" else "finger"
        steps = [f"dev {find} {target} 4", "dev wait 30", f"tap {TAG_BAR_X} {y}", "dev wait 40"]
        return steps, [rf"\[flows\] {find} {esc(target)}: at [0-9.]+, {esc(f'{y:.3f}')}"]
    steps = [f"dev {how} {target} 4", "dev wait 40"]
    if kind == "section" and how == "finger":
        steps += ["dev ifnot page closed then finger srow:Close 4", "dev wait 40"]
    return steps, [rf"\[flows\] {how} {esc(target)}: at "]


def tag_parity(tid, way):
    """the row reached and changed by one input alone (way: key, mouse, touch)"""
    _, label, kind, _, _, what = TAGGED[tid]
    target = "row:" + label.replace(" ", "_")
    if way in ("key", "touch"):
        dev = {"key": lambda k: f"dev key {'esc' if k == 'b' else k} 4",
               "touch": lambda k: f"dev touch {k} 4" if k in ("a", "b", "start") else f"dev touch stick-{k} 4"}[way]
        inp = list(PRE) + FIELD_SPOT + ["shot clip_start", dev("start"), "dev until menu 120", "dev wait 30"]
        inp += [f"dev ifnot tab=settings then {dev('right')[4:]}", "dev wait 16"] * 10 + \
            ["dev expect tab=settings", "dev wait 20", dev("a"), "dev wait 60", "shot row"]
        if way == "touch":  # (a finger on the row itself, as a phone's player does)
            steps, must = tag_pointer(tid, kind, label, "finger")
            inp += steps + ["shot changed"]
        else:
            inp += tag_change(kind, dev) + ["shot changed"]
            must = []
        inp += [dev("b"), "dev wait 30"] + [f"dev ifnot menu closed then {dev('b')[4:]}", "dev wait 30"] * 5
        inp += ["dev expect menu closed", "dev wait 40", "shot field", "shot clip_end", "end"]
        name = {"key": "the keyboard alone (arrows, its A key and Esc)",
                "touch": "touch alone on a phone (the on-screen Start, stick and B; a finger on the row)"}[way]
    else:
        inp = list(PRE) + FIELD_SPOT + ["shot clip_start", "rclick", "dev until menu 120", "dev wait 40",
                                        SETTINGS_TAB, "dev wait 70", SETTINGS_TAB, "dev wait 70",
                                        "dev expect page=settings", "shot row"]
        steps, must = tag_pointer(tid, kind, label, "click")
        inp += steps + ["shot changed"]
        inp += ["rclick", "dev wait 30"] * 3 + ["dev ifnot menu closed then back", "dev wait 30"] * 3
        inp += ["dev expect menu closed", "dev wait 40", "shot field", "shot clip_end", "end"]
        must += [r"\[menu\] right click in the field: Start"]
        name = "the mouse alone (a right click opens the Start menu, clicks on its Settings tab and on the row)"
    d = tag_base(tid, what, f"its row reached and changed by {name}, out to the field (4:3)", inp,
                 ["row", "changed", "field"], must + tag_set_must(tid) + [r"^\[flows\] ok: menu closed"],
                 settings=dict(aspect_ratio=1, window_w=960, window_h=720) if way != "touch" else {"widescreen": 1},
                 build="touch" if way == "touch" else None, device=PHONE if way == "touch" else None)
    d["groups"].append("sp_parity")
    d["clip"] = {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 3600, "window": "640x480",
                 "feature": f"Experimental {tid}: {way}", "shows": f"{label} by {name}"}
    return d


def tag_scenarios():
    out = []
    for tid in TAGGED:
        for asp in ("langs", "ja", "43", "219", "phone_land", "phone_port"):
            out.append((f"sp_tag_{tid}_look_{asp}", tag_look(tid, asp)))
        for way in ("key", "mouse", "touch"):
            out.append((f"sp_tag_{tid}_{way}", tag_parity(tid, way)))
    return out


def scenarios():
    rows = settings_rows.collect()
    # (a row built for phones and tablets alone is on no PC build: no scenario until the phone builds run them)
    rows = [r for r in sections(rows) if r["was"] in settings_rows.TABS and r.get("platform") != "phone"]
    out = []
    for r in rows:
        if r["label"] in DEVICE_ONLY or r["label"] in LOCKED_ROWS or r["kind"] == "missing":
            continue
        key = slug(r.get("key") or r["label"])
        if r["kind"] in ("section",) or (r["kind"] == "built-in" and not r.get("key")):
            if r["label"] in OWN_ROWS_ELSEWHERE:
                continue
            out.append((f"sp_page_{slug(r['label'])}", page_scenario(r)))
            continue
        out.append((f"sp_set_{key}", set_scenario(r)))
        out.append((f"sp_set_{key}_off", off_scenario(r)))
    for tab in settings_rows.TABS:
        for asp in list(ASPECTS) + ["phone"]:
            out.append((f"sp_look_{slug(tab)}_{asp}", look_tab(rows, tab, asp)))
            if asp != "phone" or JP_TOUCH:
                out.append((f"sp_look_{slug(tab)}_{asp}_ja", look_tab(rows, tab, asp, ja=True)))
    for lang in LANGS:
        for asp in list(ASPECTS) + ["phone"]:
            if lang == "ja" and asp == "phone" and not JP_TOUCH:
                continue
            out.append((f"sp_full_{lang}_{asp}", full_page(lang, asp)))
        for tab in settings_rows.TABS:
            out.append((f"sp_launcher_{slug(tab)}_{lang}", launcher(tab, lang)))
    for lang, (_, tabs) in LAUNCHER_ONLY_LANGS.items():
        for tab in tabs:
            out.append((f"sp_launcher_{slug(tab)}_{lang}", launcher(tab, lang)))
    for way in ("pad", "key", "mouse", "touch"):
        out.append((f"sp_parity_{way}", parity(way)))
    for asp in ("43", "169", "phone"):
        for size in (50, 150):
            out.append((f"sp_size_talk_{size}_{asp}", size_talk(asp, size)))
    return out + tag_scenarios()


def main():
    sc = scenarios()
    if "--list" in sys.argv:
        for name, d in sc:
            print(name, "|", d["desc"][:110])
        return 0
    if "--check" in sys.argv:
        scenario_write.start_check()
    names = {name + ".json" for name, _ in sc}
    # --only a,b,c: those scenarios alone written (or removed, a row gone): the rest of the matrix's files have
    # hand fixes of their own since it was last written whole
    only = set(sys.argv[sys.argv.index("--only") + 1].split(",")) if "--only" in sys.argv else None
    for f in sorted(os.listdir(OUT)):  # (a row gone: its old scenario too)
        if f.startswith("sp_") and f.endswith(".json") and f not in names and (only is None or f[:-5] in only):
            scenario_write.remove(os.path.join(OUT, f))
    for name, d in sc:
        if only is None or name in only:
            write(name, d)
    if scenario_write.checking():
        return scenario_write.finish_check("gen_presentation_matrix")
    print(f"{len(sc)} scenarios")
    return 0


if __name__ == "__main__":
    sys.exit(main())
