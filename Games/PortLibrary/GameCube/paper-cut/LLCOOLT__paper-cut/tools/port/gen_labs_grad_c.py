#!/usr/bin/env python3
"""Labs graduation, group C (comfort, accessibility, graphics): for each Lab, the scenarios its graduation needs
(the graduation bar), built on the Lab's own ON scenario (its feature's test) and written
to tests/port/testpass/grad_<id>*.json:

  grad_<id>          PLAY: every Lab off but this one's switch, as a player has it: in the field the Start menu's
                     Settings > Labs, its switch turned on there (the presses; its rows show under it), its rows
                     set by the presses, out to the game, and the feature used as its ON scenario does; the
                     scenario's own log lines prove it acted, `[pause] set <switch>: On (1)` the way in. A Lab
                     whose effect needs it on before the game starts (the file select, a next-start choice, an
                     early fade) has its switch saved (TTYD_SET_lab_<id>=1) and the run looks at its Labs page.
  grad_<id>_off      OFF: TTYD_LABS=none and the Lab's settings saved as if chosen before: the Labs page shows
                     the switch off and none of its rows; the same play; nothing the feature logs.
  grad_<id>_<lang>   LOOK: the play in de/fr/es/it (16:9) and ja (the Japanese release: Japanese menus need its
                     font), for a Lab that draws words of its own
  grad_<id>_<asp>    LOOK: 4:3, 21:9 and a phone (touch build), for a Lab that draws anything
  grad_<id>_key      PARITY: its own pages driven by the keyboard alone (dev key)
  grad_<id>_touch    PARITY: by the on-screen controls alone (touch build, a phone)

  python tools/port/gen_labs_grad_c.py           write them (and drop grad_<group C id>* no longer made)
  python tools/port/gen_labs_grad_c.py --check   exit 1 if the files differ
"""
import copy
import glob
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from event_waits import eventize  # noqa: E402
from scenario_write import keep_start  # noqa: E402
from switchless import switchless  # noqa: E402  (features with no switch: no presses, OFF a kept part or none)
ROOT =os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

LANGS = {"de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}  # menu_language (en is 1)
ASPECTS = {"43": (1, 960, 720), "219": (4, 1680, 720)}  # aspect_ratio, window (16:9: the play's own)
PHONE = "2532x1170@460,141,0,141,63"
PORTRAIT = "1170x2532@460,0,141,0,102"  # (a phone held upright, as grad_e_*_tall)
# the Labs (test-row slice C) that also get a phone held upright: grad_<id>_phone_port
# (slice D's Labs say so with "port": True in their spec)
PORTRAIT_LABS = {"menu_search", "item_wheel", "file_backups", "remaster", "hd_textures"}
TAB_SETTINGS = 7  # the Start menu's Settings tab: right 7 from Mario's

PRE = ["wait_seq 2 3000", "press_until_control b 3000", "wait 180"]
TO_LABS = ["press_until_menu start 600", "wait 50"] + ["press_until_tab right settings 600", "wait 20"] + ["press a", "wait 60"]
OUT_OF_MENU = ["press b", "wait 30"] * 3 + ["press_until_control b 1500", "wait 30"]

# the Labs page by one device alone (input parity): the keyboard's keys and the on-screen controls press as the
# pad does; the mouse right-clicks for Start and Back and clicks the tab and rows where they are drawn (flows_pc.c's
# tab:/row: targets: a click on a row moves the cursor there, a click on the cursor's row is its A, which steps a
# switch or a choice on by one); a finger taps the tab and rows as the mouse clicks them, Start and B on the controls
# (asked three times while no menu is up, as gen_labs_b.py does: one retry can come while Mario is still landing)
MOUSE_START = ["dev click 0.5 0.62 right", "dev wait 30"] \
    + ["dev ifnot menu then click 0.5 0.62 right", "dev wait 30"] * 3 + ["dev until menu 120", "dev wait 40"]
MOUSE_CLOSE = ["dev click 0.5 0.5 right", "dev wait 30"] * 3 \
    + ["dev ifnot menu closed then click 0.5 0.5 right", "dev wait 30", "dev expect menu closed", "dev wait 30"]
DEVICES = ("key", "mouse", "touch")


def dev_press(kind, button, frames=4, menu=False):
    """a button of the pad's as `kind` presses it: the keyboard's key, the on-screen control, or (mouse) the
    keyboard's key but for Start, and B in a menu (menu), which are the right click"""
    if kind == "touch":
        return f"dev touch {TOUCH.get(button, button)} {frames}"
    if kind == "mouse" and (button == "start" or (button == "b" and menu)):
        return "dev click 0.5 0.62 right"
    return f"dev key {button} {frames}"


def labs_by(spec, kind, switch=True):
    """Start > Settings on the feature's page (TTYD_PAUSE_ROW: its real place, no Labs page), its switch (if it
    has one) turned on and its rows set, the menu closed: by `kind` alone"""
    rows = spec.get("rows", [])
    if kind in ("mouse", "touch"):
        point = "click" if kind == "mouse" else "finger"
        start = MOUSE_START if kind == "mouse" else [dev_press(kind, "start"), "dev until menu 120", "dev wait 50"]
        steps = start + [f"dev {point} tab:settings", "dev wait 80", f"dev {point} tab:settings", "dev wait 60",
                         "shot labs_off"]
        if switch:
            steps += [f"dev {point} row:{spec['switch'].replace(' ', '_')}", "dev wait 30"]
        for n, (label, presses, _) in enumerate(rows):
            # (a click on a row moves the cursor there, one on the cursor's row is its A: the first row of a
            # feature with no switch is the cursor's already, TTYD_PAUSE_ROW's, so its clicks are all presses)
            steps += ([] if n == 0 and not switch else [f"dev {point} row:{label.replace(' ', '_')}", "dev wait 20"]) \
                + [f"dev {point} row:{label.replace(' ', '_')}", "dev wait 20" if presses == 1 else "dev wait 250"] * presses
            # (a second press on the same row within 240 frames is taken as the first's, flows_pc.c: apart)
        steps += ["dev wait 20", "shot labs_on"]
        if kind == "mouse":
            return steps + MOUSE_CLOSE
    else:
        # (tab_by_name: the Settings tab found by name, as the Start menu's tab strip grew past TAB_SETTINGS)
        tabs = ([f"dev ifnot tab=settings then {dev_press(kind, 'right')[4:]}", "dev wait 16"] * 9
                + ["dev expect tab=settings"]) if spec.get("tab_by_name") else \
            [dev_press(kind, "right"), "dev wait 20"] * TAB_SETTINGS
        steps = [dev_press(kind, "start"), "dev until menu 120", "dev wait 50"] \
            + tabs + [dev_press(kind, "a"), "dev wait 60", "shot labs_off"]
        if switch:
            steps += [dev_press(kind, "right"), "dev wait 30"]
        for n, (_, presses, _) in enumerate(rows):
            steps += ([] if n == 0 and not switch else [dev_press(kind, "down"), "dev wait 20"]) \
                + [dev_press(kind, "right"), "dev wait 20"] * presses
        steps += ["dev wait 20", "shot labs_on"]
    b = dev_press(kind, "b", menu=True)
    return steps + [b, "dev wait 30"] * 3 + [f"dev ifnot menu closed then {b[4:]}", "dev wait 30",
                                             "dev expect menu closed", "dev wait 30"]


def esc(s):
    return re.sub(r"([\\.^$|?*+()\[\]{}])", r"\\\1", s)


# Lab id: switch (kLabs' name), base (its ON scenario), rows [(label, presses right, value index)], how:
#   "menu"  switched on in the Start menu (the play's PRE in the field first)
#   "set"   saved on (TTYD_SET_lab_<id>), the Labs page looked at first when the run starts in the field
#   "env"   saved on, no field (file select / an export run)
# drop: base settings the presses set instead; keep_settings: the OFF run's saved values (as chosen before);
# must_not: what OFF must not log; words: draws words of its own (language looks); draws: anything on screen;
# port: a phone held upright too (grad_<id>_phone_port, touch build)
LABS = {
    "menu_search": dict(switch="Find in item and badge menus", base="qol060_search_items", how="menu",
                        must_not=[r"\[search\] open"], words=True, draws=True, parity=True,
                        off_note="Y on the Items page opens no Find page, and no Find hint shows"),
    "item_wheel": dict(switch="Item wheel", base="qol060_item_wheel_r_hold", how="menu", own_row_switch=True,
                       # (on by default since it graduated: saved Off as a player who turned it off, so the play's
                       # press turns it on and the OFF run is really off; unsaved, the press turned it OFF)
                       settings={"item_wheel": 0},
                       must_not=[r"\[itemwheel\] open", r"Item wheel: "], words=True, draws=True,
                       off_note="R held in the field is the game's own: no ring, no notice"),
    "quests": dict(switch="Map pins and quests", base="qol060_journal_pins_quests", how="menu",
                   must_not=[r"\[journal\] pin \d+ at", r"\[journal\] quests book"], words=True, draws=True,
                   parity=True, off_note="Y on the Journal's map puts no pin; no Quests entry",
                   # (with the Recap's Lab off, Quests is the Journal's last entry: up once from the map)
                   swap=[(["press up", "wait 20", "press up"], ["press up"])],
                   # (the play rows: Quests reached by its name, the list grew Recap and Card players)
                   play_swap=[(["press up", "wait 20", "press up"], ["press_until_log up quests 300"])]),
    "shared_storage": dict(switch="Storage shared by every file", base="qol060_shared_storage", how="menu",
                           rows=[("Shared storage", 1, 1)], must_not=[r"\[sharedstorage\] file \d+ joined"],
                           off_note="the file keeps its own storage"),
    "file_backups": dict(switch="Backups from the file select", base="qol060_file_backups", how="env",
                         must_not=[r"\[backups\] file \d+: \d+ saves in the backups"], words=True, draws=True,
                         parity=True, off_note="Y on a file opens no backups window",
                         # (the co-op copy is a US checkpoint, "not a save" to JP: JP's look takes a JP save that
                         # grad_file_backups_jpsave made, its card then taken out: the run still starts with none)
                         ja_save=True,
                         # (the OFF row stays on the file screen for its last stills: B there leaves to the title)
                         row_steps={"_off": [(["shot b1_backups", "press b", "wait 30"],
                                              ["shot b1_backups", "wait 30"])]}),
    "second_text": dict(switch="Two languages at once", base="qol060_dual_text_ja", how="set", draws=True,
                        settings={"second_text": 3}, library=["eu"],
                        must=[r"\[dualtext\] German: [1-9]\d* texts here, [1-9]\d* there",
                              r"\[dualtext\] a window: [1-9]\d* pages under it"],
                        must_not=[r"\[dualtext\]"],
                        off_note="no second language read, nothing under the old Toad's window"),
    "remaster": dict(switch="Remaster", base="remaster_all", how="menu", draws=True, words=True, own_row_switch=True,
                     rows=[], drop=["remaster_shadows", "remaster_ssao", "remaster_dof",
                                                      "remaster_grading", "remaster_rim", "aniso", "lod_bias"],
                     must_not=[r"\[remaster\]"], off_note="the plaza as the game draws it"),
    "hd_textures": dict(switch="HD textures from your disc", base="hd_textures_gor_01", how="set", draws=True,
                        words=True, parity=True,
                        # (parity: its own choice row, HD textures, stepped once by each device: Smooth 4x -> HD
                        # 2x, from the next start; never Prepare HD textures, the launcher's whole-disc read)
                        # (merge 6b: Off / Sharper 2x, 4x / Smooth 2x, 4x / HD 2x, 4x: HD 2x is value 5)
                        parity_row=("Graphics/Remake look and HD/HD textures", "HD textures", 1, 5), tab_by_name=True,
                        must_not=[r"texture replacement registrations from .*_hd"],
                        off_note="the set made from the disc is there but not loaded: the game's own textures"),
    "video_export": dict(switch="Replays as videos", base="video_export_mp4", how="env",
                         off_note="(env-driven export: the OFF half is the Replays page without Export video, "
                                  "grad_video_export_page_off)"),
    "story_mode": dict(switch="Battles that play themselves", base="access_story_mode_battle", how="menu",
                       rows=[("Battles that play themselves", 1, 1)],
                       must_not=[r"\[story mode\]", r"auto 1"], off_note="the battle waits for its commands"),
    "tap_hold": dict(switch="Taps for held buttons", base="access_hold_toggle", how="menu",
                     rows=[("Tap instead of holding", 1, 1)], must_not=[r"\[hold toggle\]"],
                     off_note="a tap of X is a tap: Koops's shell comes back at once"),
    "shape_cues": dict(switch="Cues by shape", base="access_shape_cues", how="menu", draws=True,
                       rows=[("Shape cues", 1, 1)], drop=["shape_cues"],
                       must=[r"\[shape cues\] (a shield for a guard|a star to press|the zone's sparkle)"], port=True,
                       must_not=[r"\[shape cues\]"], off_note="the Action Command cue's own ring, no shapes",
                       # (the Start menu first in the field: hei_01 at story 24 is mid-scene, Goombella's
                       # joining, and the menu never opened (r51 phone); hei_00 at 405 is calm, as turn order's)
                       env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "1"}),
    "readable_text": dict(switch="Easy-to-read letters", base="access_readable_font", how="menu", draws=True,
                          words=True, rows=[("Readable text", 1, 1)], port=True,
                          must_not=[r"readable text: on", r"with readable text's letters"],
                          off_note="the game's own letters"),
    "turn_order": dict(switch="Turn order in battle", base="battleui_order_goombas", how="menu", draws=True,
                       words=True, rows=[("Turn order", 2, 2)], must_not=[r"\[battle order\]"],
                       # (the Labs page first in the field: hei_01's warp spot is the river's on JP, where Mario
                       # fell in and never had the controls; hei_00 at 405 is calm, and battle 4 is the area's)
                       env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405"},
                       off_note="no strip, no tags over the fighters"),
    "large_text": dict(switch="Bigger text", base="battleui_large_text_message_150", how="menu", draws=True,
                       words=True, rows=[("Text size", 2, 2)], settings={"remake_merchants": 1}, must_not=[r"\[large text\]"],
                       port=True, row_always=True,  # (Text size is every player's row since merge 13: found when off too)
                       # (the window stills wait for the line to be typed, in every row: a fixed wait took them
                       # mid-typing, "Fancy meeting you o", and the 150% wrap was never seen; no TTYD_AUTO_TEXT here,
                       # nothing pages it away)
                       shot_typed="window_150",
                       # (and one more at 200%: Text size 4, four presses right, the window 35 taller)
                       sizes={"_200": (4, "200", 35)},
                       # (Text size is also the game's Message size since merge 13: the row stays with Labs off, the
                       # cursor on it; the OFF still shows the text at the game's size, no [large text] line)
                       row_stays=True,
                       off_note="Charlieton's lines at the game's size"),
    "one_switch": dict(switch="One-switch play", base="battleui_one_switch_start_menu", how="set",
                       draws=True, parity=True, must_not=[r"\[one switch\]"], port=True,
                       # (its own words, its switch, rows and help, which grad_c_rows_* leave out: in
                       # grad_one_switch_rows_<lang>, one_switch_rows())
                       off_note="a long hold of A is a held A: no Start menu, no scan"),
    "read_aloud": dict(switch="More read aloud", base="access_speech_targets", how="menu",
                       file_must_not={"speech.txt": [r"(?m)^Goomba"]},
                       # (as shape cues: hei_01 at 24 with no partner is Goombella's joining scene; no Start menu)
                       env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "1"},
                       off_note="the battle's ring and lists are read as in 0.5.1; not the targets"),
    "fewer_flashes": dict(switch="Calmer fades", base="access_less_flashing_fade", how="set",
                          must_not=[r"\[rules\] less flashing: a \d+ ms flash toned down"],
                          off_note="the flash fades as the game has it"),
}

# each feature's own rows add to these from a file of their own: tools/port/specs/gen_labs_grad_c/*.py (spec_fragments.py)
import spec_fragments  # noqa: E402
spec_fragments.extend(LABS, "gen_labs_grad_c", globals())

# No Labs page any more (port/include/port/labs.h): each Lab's rows are in their real place, tagged Experimental.
# Where its switch (one that changes play: the setting lab_<id>) stands just before its rows, or, for one that just
# appears (no switch), where its first row of its own is: the Start menu's tab and page (the 13 tabs' places).
REAL = {
    "menu_search": ("Extras", True),
    "item_wheel": ("Controls/Mouse and more", True),
    "quests": (None, False),  # (no switch, no rows: the Journal's pins and Quests page just appear)
    "shared_storage": ("Helpers/Saving and collecting", False),
    "file_backups": (None, False),
    "second_text": ("General/Language", False),
    "remaster": ("Graphics/Remaster and light", True),
    "hd_textures": ("Graphics/Remake look and HD", True),
    "video_export": (None, False),
    "story_mode": ("Accessibility/Ways to play", False),
    "tap_hold": ("Accessibility/Mashing and speed", False),
    "shape_cues": ("Accessibility/Seeing", False),
    "readable_text": ("Accessibility/Seeing", False),
    "turn_order": ("Accessibility/Ways to play", True),
    "large_text": ("Accessibility/Seeing", False),
    "one_switch": ("Accessibility/Ways to play", True),
    "read_aloud": ("Accessibility/Hearing and reading", True),
    "fewer_flashes": ("Accessibility/Seeing", True),
}
# a Lab with no rows of its own and no switch: its own scenario's play alone
SECOND_TEXT_ROW = "Second language under the text"


def real_row(lab, spec):
    """the Start menu's row the play starts on (TTYD_PAUSE_ROW): the switch, or the feature's first own row;
    None when it has neither (it just appears)"""
    if switchless(lab):  # (no switch: its own row looked at, or none)
        return switchless(lab)["row"]
    path, switch = REAL[lab]
    if path is None:
        return None
    if switch:
        return f"{path}/{spec['switch']}"
    rows = spec.get("rows", [])
    first = rows[0][0] if rows else (SECOND_TEXT_ROW if lab == "second_text" else None)
    return f"{path}/{first}" if first else None


def has_switch(lab):
    return REAL[lab][1] and not switchless(lab)


# a row's log (pause_settings_aurora.c): `[pause] set <label>: <shown> (<n>)`
def set_log(label, n):
    return rf"\[pause\] set {esc(label)}: .*\({n}\)$"


def load(name):
    with open(os.path.join(OUT, name + ".json"), encoding="utf-8") as f:
        return json.load(f)


def base_input(b):
    inp = b.get("input")
    if isinstance(inp, str):
        lines = []
        with open(os.path.join(ROOT, inp), encoding="utf-8") as f:
            for line in f:
                line = line.split("#", 1)[0].strip()
                if line:
                    lines.append(line)
        return lines
    return list(inp or [])


def swapped(inp, spec):
    """the base's input with each of the Lab's swaps (a run of lines for another) made"""
    for old, new in spec.get("swap", []):
        for i in range(len(inp) - len(old) + 1):
            if inp[i:i + len(old)] == old:
                inp = inp[:i] + new + inp[i + len(old):]
                break
        else:
            raise SystemExit(f"gen_labs_grad_c: {spec['base']} has no {old}")
    return inp


def body(inp):
    """the base's input after its first settling wait (the play's PRE settles instead)"""
    if inp and re.match(r"^wait \d+$", inp[0]):
        return inp[1:]
    return inp


def make_play(lab, spec):
    b = load(spec["base"])
    d = copy.deepcopy(b)
    env = dict(d.get("env", {}))
    env.pop("TTYD_LABS", None)
    env["TTYD_LABS"] = None  # (testpass: no house Labs; the switches as saved)
    env.update(spec.get("env", {}))
    settings = dict(d.get("settings", {}))
    for k in spec.get("drop", []):
        settings.pop(k, None)
    for r in spec.get("rows", []):
        settings.pop(key_of(r[0]), None)
    settings.update(spec.get("settings", {}))
    settings["background_input"] = 1
    must = [m for m in b.get("log_must", []) if "clip_end" not in m and "second language" not in m]
    if "must" in spec:
        must = [m for m in must if not m.startswith(r"\[dualtext\] Japanese") and "ambient occlusion" not in m]
        must += spec["must"]
    inp = swapped(base_input(b), dict(spec, swap=spec.get("play_swap", spec.get("swap", []))))
    shots = []
    row = real_row(lab, spec)
    switch = has_switch(lab)
    if spec["how"] == "menu" and row is None:
        # (it just appears, nothing to set: the play alone)
        inp = PRE + ["shot clip_start"] + [s for s in body(inp) if s != "shot clip_start"]
    elif spec["how"] == "menu":
        env["TTYD_PAUSE_ROW"] = row
        env["TTYD_EXIT_FRAMES"] = int(env.get("TTYD_EXIT_FRAMES", 3000)) + 3000
        steps = PRE + ["shot clip_start"] + TO_LABS + ["shot labs_off"]
        must += [rf"\[pause\] row '{esc(row)}': the cursor on it"]
        if switch:
            steps += ["press right", "wait 30"]
            must.append(set_log(spec["switch"], 1))
        for n, (label, presses, value) in enumerate(spec.get("rows", [])):
            steps += ([] if n == 0 and not switch else ["press down", "wait 20"]) + ["press right", "wait 20"] * presses
            must.append(set_log(label, value))
        steps += ["wait 20", "shot labs_on"] + OUT_OF_MENU
        shots = ["labs_off", "labs_on"]
        rest = body(inp)
        # (the base's own clip marks: the play's clip runs from the menu to the base's end)
        rest = [s for s in rest if s not in ("shot clip_start",)]
        inp = steps + rest
    elif spec["how"] == "set":
        env[f"TTYD_SET_lab_{lab}"] = "1"
        env["TTYD_PAUSE_ROW"] = row
        env["TTYD_EXIT_FRAMES"] = int(env.get("TTYD_EXIT_FRAMES", 3000)) + 2400
        if lab in ("one_switch",):  # (the switch is the menu's input once on: its page is looked at last)
            inp = inp
        else:
            look = PRE + TO_LABS + ["shot labs_on"] + OUT_OF_MENU
            if lab == "fewer_flashes":
                # (its fade comes at a kick: the page first, then the kick 300 frames of control later, so the menu
                # comes before it; after it, the scene ran on into the next story and its battle, and control never
                # came back for the page: grad_fewer_flashes timed out, 11-25)
                # (the kick can come while the menu is up, its scene going on once it is shut: the menu left by its
                # closing, not by control back)
                env["TTYD_STORY_KICK_AFTER"] = "300"
                look = [("dev until nomenu 300" if x == "press_until_control b 1500" else x) for x in look]
                inp = look + inp  # (the base's whole wait: the fade comes in it)
                shots = ["labs_on"]
            else:
                inp = look + body(inp)
                shots = ["labs_on"]
            must += [rf"\[pause\] row '{esc(row)}': the cursor on it"]
    else:
        env[f"TTYD_SET_lab_{lab}"] = "1"
    d["env"] = env
    d["settings"] = settings
    if "library" in spec:
        d["library"] = spec["library"]
    d["input"] = inp
    must = list(dict.fromkeys(must))
    d["log_must"] = must + ([r"^\[input\] end$"] if any(s == "end" for s in inp) else [])
    d["log_must_not"] = list(dict.fromkeys(b.get("log_must_not", []) + ["STUCK", r"\[pause\] row '.*': not found"]))
    d["expect_shots"] = list(dict.fromkeys(shots + b.get("expect_shots", [])))
    d["groups"] = ["labs_grad", "labs_grad_c", f"lab_{lab}"]
    d["versions"] = ["us"]
    d["new"] = True
    d["timeout"] = int(b.get("timeout", 200)) + 120
    d["desc"] = (f"Labs graduation, play: '{spec['switch']}' ({lab}) "
                 + {"menu": ("switched on in the Start menu's Settings where it is, tagged Experimental (no Labs "
                             "page), its rows set there, then played: " if row is not None else
                             "no switch (it just appears, tagged Experimental), played: "),
                    "set": "saved on (its effect is set before the game starts), its rows looked at where they "
                           "are (tagged Experimental), then played: ",
                    "env": "saved on (it starts before any menu), then played: "}[spec["how"]]
                 + b.get("desc", ""))
    if switchless(lab):
        d["desc"] = (f"Graduated, play: '{spec['switch']}' ({lab}), no switch of its own (on as a player has it"
                     + (f"; its row {row} looked at, nothing pressed" if row else ", nothing to set") + "), played: "
                     + b.get("desc", ""))
    if d.get("clip"):
        d["clip"]["feature"] = spec["switch"]
        if spec["how"] == "menu" and "@clip_start" in str(d["clip"].get("from", "")):
            pass
    return d


def key_of(label):
    return {"Shared storage": "shared_storage", "Remaster": "remaster_preset", "Battles that play themselves": "story_mode",
            "Tap instead of holding": "hold_toggle", "Shape cues": "shape_cues", "Readable text": "readable_font",
            "Turn order": "battle_order", "Large text": "large_text",
            "Text size": "large_text"}.get(label, label)


def make_off(lab, spec, play):
    b = load(spec["base"])
    d = copy.deepcopy(b)
    env = dict(d.get("env", {}))
    env["TTYD_LABS"] = "none"
    env.update(spec.get("env", {}))
    settings = dict(d.get("settings", {}))
    settings.update(spec.get("settings", {}))
    for label, _, value in spec.get("rows", []):  # (as chosen while it was on)
        settings[key_of(label)] = value
    settings["background_input"] = 1
    inp = swapped(base_input(b), spec)
    shots = list(b.get("expect_shots", []))
    sw = switchless(lab)
    if sw:  # (no switch: the part a player can still turn off, by its own key, the feature itself as a player has it)
        env["TTYD_LABS"] = None
        settings.update(sw["off"])
    elif spec["how"] in ("menu", "set") and lab not in ("one_switch", "fewer_flashes") and real_row(lab, spec):
        # (its switch off, or with none its own rows hidden: the page where they'd be)
        env["TTYD_PAUSE_ROW"] = real_row(lab, spec)
        env["TTYD_EXIT_FRAMES"] = int(env.get("TTYD_EXIT_FRAMES", 3000)) + 2400
        inp = PRE + TO_LABS + ["shot labs_off"] + OUT_OF_MENU + body(inp)
        shots = ["labs_off"] + shots
        if spec.get("own_row_switch"):
            # (its own row is its switch, tagged with the Lab (kOwnRow): TTYD_LABS=none hides that very row, so the
            # OFF run is a player's own start, the row there and Off, ti9wG2_w3)
            env["TTYD_LABS"] = None
            for k in spec.get("drop", []):  # (the row is Off: its upgrades are not saved on, they'd draw under Custom)
                settings.pop(k, None)
    d["env"] = env
    d["settings"] = settings
    if "library" in spec:
        d["library"] = spec["library"]
    d["input"] = inp
    d.pop("clip", None)
    d.pop("video_check", None)
    d.pop("file_must", None)
    d["log_must"] = [r"^\[input\] end$"] if any(s == "end" for s in inp) else []
    if env.get("TTYD_PAUSE_ROW") and not has_switch(lab) and not sw and not (spec.get("row_stays") or spec.get("row_always")):
        # (no switch of its own: with Labs off its rows are hidden by design, so the row is NOT found; that absence
        # is the check (testpass allowed_failures lets pause_row's "no match" by for it). r_b1117 / ti5_migsample3
        # grad_readable_text_off failed "no match for Accessibility/Readable text", the very thing it should show)
        d["log_must"].append(rf"\[pause\] row '{esc(env['TTYD_PAUSE_ROW'])}': not found")
    elif env.get("TTYD_PAUSE_ROW") and spec.get("row_stays"):
        d["log_must"].append(rf"\[pause\] row '{esc(env['TTYD_PAUSE_ROW'])}': the cursor on it")
    d["log_must_not"] = list(dict.fromkeys(spec.get("must_not", []) + ["STUCK"]))
    if spec.get("file_must_not"):
        d["file_must_not"] = spec["file_must_not"]
    d["expect_shots"] = shots
    d["groups"] = ["labs_grad", "labs_grad_c", f"lab_{lab}", "labs_off"]
    d["versions"] = ["us"]
    d["new"] = True
    d["timeout"] = int(b.get("timeout", 200)) + 120
    d["desc"] = (f"Labs graduation, OFF: '{spec['switch']}' ({lab}) with every Lab off (TTYD_LABS=none) and its "
                 f"settings saved as if chosen before: {spec['off_note']}. The play: {b.get('desc', '')}")
    if sw:
        d["desc"] = (f"Graduated, no switch of its own ({lab}), OFF by what a player can still turn off: "
                     f"{sw['off_note']}. The play: {b.get('desc', '')}")
    return d


def look(play, lab, spec, tag):
    d = copy.deepcopy(play)
    d.pop("clip", None)
    d["groups"] = ["labs_grad", "labs_grad_c", f"lab_{lab}", "labs_look"]
    if tag in LANGS:
        d["settings"]["menu_language"] = LANGS[tag]
        if tag == "ja":
            d["versions"] = ["jp"]
            for old, new in spec.get("ja_must_sub", []):
                d["log_must"] = [m.replace(old, new) for m in d["log_must"]]
            if spec.get("ja_save"):
                d["user_from"] = JP_SAVE
                d["user_gen"] = [{"script": "tools/port/mp_card.py", "dest": "coop.gci",
                                  "args": ["@" + JP_CARD, "--region", "{version}", "--move"]}]
                d["env"]["TTYD_COOP_COPY"] = "{out}/user/coop.gci"
                d["settings"]["quick_resume"] = 0
        d["desc"] = f"Labs graduation, look ({tag}): " + play["desc"]
    elif tag == "phone":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
        d["desc"] = "Labs graduation, look (a phone, sideways; touch build): " + play["desc"]
    elif tag == "phone_port":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PORTRAIT
        if lab in PORTRAIT_LABS:
            d["desc"] = "Labs graduation, look (a phone held upright, 1170x2532; touch build): " + play["desc"]
        else:
            d["desc"] = ("Labs graduation, look (a phone held upright: the picture above the controls; touch build): "
                         + play["desc"])
    else:
        ar, w, h = ASPECTS[tag]
        d["settings"].update(aspect_ratio=ar, window_w=w, window_h=h)
        d["desc"] = f"Labs graduation, look ({tag[0]}:{tag[1:]}): " + play["desc"]
    return d


KEYS = {"a", "b", "x", "y", "z", "l", "r", "start", "up", "down", "left", "right"}
TOUCH = {"up": "stick-up", "down": "stick-down", "left": "stick-left", "right": "stick-right"}


def by_device(inp, kind):
    """the pad's presses, holds and stick pushes as the keyboard's keys (dev key; the mouse's runs too: its
    walking and buttons are the keyboard's) or the on-screen controls (dev touch); a device step of the pad's
    (dev pad 1 ...) as that device's"""
    out = []
    for s in inp:
        m = re.match(r"^(press|hold) ([a-z]+)(?: (\d+))?$", s)
        if m and m.group(2) in KEYS:
            out.append(dev_press(kind, m.group(2), m.group(3) or "4"))
            continue
        m = re.match(r"^stick (-?\d+) (-?\d+) (\d+)$", s)
        if m:
            x, y = int(m.group(1)), int(m.group(2))
            d = ("right" if x > 0 else "left") if abs(x) >= abs(y) else ("up" if y > 0 else "down")
            out.append(dev_press("key" if kind == "mouse" else kind, d, m.group(3)))
            continue
        m = re.match(r"^dev pad \d+ (\S+)(?: (\d+))?$", s)
        if m:
            if m.group(1) != "attach":
                out.append(dev_press(kind, m.group(1), m.group(2) or "4"))
            continue
        m = re.match(r"^wait (\d+)$", s)
        out.append(f"dev wait {m.group(1)}" if m else s)
    return out


def feature_rest(spec):
    """the base's play after its settling wait, its clip mark left out: the part the feature's own"""
    return [s for s in body(swapped(base_input(load(spec["base"])), spec)) if s != "shot clip_start"]


# the feature's own play by one device, where pressing the pad's buttons one for one isn't how that device does
# it: the item wheel's R held while the other hand points (dev hold), the Find page and the Journal by clicks
MOUSE_PLAY = {
    "item_wheel": {
        "key": ["hp 3", "wait 30", "dev hold key r 70", "dev wait 24", "dev key up 20", "shot ring", "dev key up 6",
                "dev wait 60"],
        "mouse": ["hp 3", "wait 30", "dev hold key r 90", "dev wait 30", "shot ring", "dev click slot:0",
                  "dev wait 70"],
        "touch": ["hp 3", "wait 30", "dev hold touch r 90", "dev wait 30", "shot ring", "dev finger slot:0",
                  "dev wait 70"],
    },
    "menu_search": {
        "mouse": MOUSE_START + ["dev click tab:2", "dev wait 60", "dev click tab:2", "dev wait 40",
                                "dev click hint:find", "dev wait 30", "shot page", "dev click prow:Show",
                                "dev wait 20", "dev click prow:Show", "dev wait 20", "shot filter",
                                "dev click prow:1", "dev wait 20", "dev click prow:1", "dev wait 30", "shot list"],
    },
    "quests": {
        # (the map's glove where Mario is, pin 1 there, taken away and put back; the glove moved by the mouse,
        # pin 2; back to the Journal's list, Notes (the entry above the last, the Recap), its right page clicked:
        # Quests, the cursor's row; the book's right page clicked twice)
        "mouse": MOUSE_START + ["dev click tab:4", "dev wait 60", "dev click tab:4", "dev wait 40",
                                "dev click lrow:0", "dev wait 90", "dev click hint:pin", "dev wait 70", "shot pin1",
                                "dev click hint:pin", "dev wait 70", "dev click hint:pin", "dev wait 70",
                                "hover 0.62 0.5", "dev wait 50", "dev click hint:pin", "dev wait 70", "shot map",
                                "dev click 0.5 0.5 right", "dev wait 40", "dev click lrow:-2", "dev wait 20",
                                "dev click lrow:-2", "dev wait 30", "shot entry", "dev click book:right",
                                "dev wait 60", "shot quests",
                                "dev click book:right", "dev wait 40", "shot quests2", "dev click book:right",
                                "dev wait 40", "shot quests3", "dev wait 30"],
    },
}


def parity_kinds(lab, spec):
    """the devices a Lab's parity runs take: every Lab switched on in the Start menu by each (its page, its rows,
    then the feature by that device); a Lab with pages of its own before any menu (the file select's backups)
    alike; one-button play by a key, a mouse button (held as long as the pad's: dev click X Y left F) and a
    finger; none for a Lab the player never presses anything for (a language under the text, HD textures, calmer
    fades, a video export)"""
    if spec["how"] == "menu" or lab in ("file_backups", "one_switch") or spec.get("parity_row"):
        return DEVICES
    return ()


def parity(play, lab, spec, kind):
    d = copy.deepcopy(play)
    d.pop("clip", None)
    d["backend"] = "offscreen"
    d["groups"] = ["labs_grad", "labs_grad_c", f"lab_{lab}", "labs_parity"]
    inp = d["input"]
    own = MOUSE_PLAY.get(lab, {}).get(kind)
    if spec["how"] == "menu":
        # (its page by the device too: Start, the Settings tab, the switch and its rows, Back; none for one that
        # just appears)
        rest = own if own is not None else by_device(feature_rest(spec), kind)
        way = labs_by(spec, kind, has_switch(lab)) if real_row(lab, spec) else []
        if not way and not switchless(lab):
            # (none on the way (quests: it just appears): the feature's own menus closed by the device at the end,
            # as labs_by's)
            b = dev_press(kind, "b", menu=True)
            rest = [s for s in rest if s != "end"] + [b, "dev wait 30"] * 4 + [
                f"dev ifnot menu closed then {b[4:]}", "dev wait 30", "dev expect menu closed", "dev wait 30"]
        d["input"] = PRE + way + rest + (["end"] if rest[-1:] != ["end"] else [])
    elif spec.get("parity_row"):
        # (a Lab saved on: its switch left as it is, the cursor put on its own row (TTYD_PAUSE_ROW), that row
        # stepped by the device alone, the menu closed, then the play's walk by the device)
        path, label, presses, value = spec["parity_row"]
        d["env"]["TTYD_PAUSE_ROW"] = path
        way = labs_by({"rows": [(label, presses, value)], "tab_by_name": spec.get("tab_by_name")}, kind,
                      switch=False)
        walk = [s for s in by_device(body(feature_rest(spec)), kind) if not s.startswith("shot ")]
        d["input"] = PRE + way + ["shot field"] + walk + ([] if walk[-1:] == ["end"] else ["end"])
        d["log_must"] = [m for m in d["log_must"] if "the cursor on it" not in m] \
            + [rf"\[pause\] row '{esc(path)}': the cursor on it", set_log(label, value), r"^\[flows\] ok: menu closed"]
        d["log_must"] = list(dict.fromkeys(d["log_must"]))
        d["expect_shots"] = ["labs_off", "labs_on", "field"]
    elif lab == "one_switch":
        # (the way to the page stays the pad's; the switch from the first press after the menu is left)
        cut = 0
        for i, s in enumerate(inp):
            if s.startswith("press_until_control"):
                cut = i + 1
        sw = {"key": "key space", "mouse": "dev click 0.5 0.5 left", "touch": "dev finger 0.5 0.5"}[kind]
        rest = []
        for s in inp[cut:]:
            m = re.match(r"^(press|hold) a(?: (\d+))?$", s)
            rest.append(f"{sw} {m.group(2) or 4}" if m else s)
        d["input"] = inp[:cut] + rest
    else:
        conv = by_device(inp, kind)
        if lab == "file_backups" and kind == "mouse":
            # (the backups window opened by a click on its hint, closed by a right click)
            conv = [{"dev key y 4": "dev click hint:backups", "dev key b 4": "dev click 0.5 0.62 right"}.get(s, s)
                    for s in conv]
        d["input"] = conv
    if kind == "touch":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    d["log_must_not"] = list(dict.fromkeys(d["log_must_not"] + [r"^\[flows\] FAIL"]))
    if spec["how"] == "menu" and not (switchless(lab) and real_row(lab, spec) is None):
        # (switchless.py's with no row of their own: the play's own checks)
        d["log_must"] = list(dict.fromkeys(d["log_must"] + [r"^\[flows\] ok: menu closed", r"^\[input\] end$"]))
    if spec["how"] == "menu" and real_row(lab, spec) is not None:
        # (no row on the way (quests, switchless.py's): no Settings page, so no page stills)
        d["expect_shots"] = list(dict.fromkeys(["labs_off", "labs_on"] + [s for s in d["expect_shots"]
                                                                           if s not in ("labs_off", "labs_on")]))
    d["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    who = {"key": "the keyboard alone",
           "mouse": "the mouse alone (a right click Start and Back, clicks on the tab, rows and hints; walking "
                    "and the field's buttons by the keyboard)",
           "touch": "the touch screen alone, a phone (Start and B on the controls, taps on the tab and rows)"}[kind]
    if lab == "one_switch" and kind == "mouse":
        who = "the mouse alone: its left button the switch, a click a pick and held a second the Start menu or back"
    d["desc"] = f"Labs graduation, input parity ({who}): " + play["desc"]
    return d


JP_SAVE = "grad_file_backups_jpsave"
JP_CARD = "JAP/Card A/01-G8MJ-mariost_save_file.gci"  # (full_run.card_path's, the JP release's)


def extra():
    """scenarios beyond the pattern: video export's Replays page, on and off; the JP save file_backups' JP look
    starts from"""
    out = {}
    out[JP_SAVE] = {
        "desc": ("A JP save for grad_file_backups_ja (its co-op copy: the US checkpoints are not saves to JP): an "
                 "empty card, the plaza at 405 by the warp, the file saved as a Save Block does; the next run "
                 "takes it off the card (mp_card.py --move)"),
        "groups": ["labs_grad", "labs_grad_c", "lab_file_backups"],
        "versions": ["jp"], "new": True,
        "user_gen": [{"script": "tools/port/full_run_card.py", "dest": JP_CARD, "args": ["0", "--region", "{version}"]}],
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 1500},
        "settings": {"background_input": 1, "quick_resume": 0},
        "input": ["wait 300", "save", "wait 60", "end"],
        "log_must": [r"^\[input\] save: slot \d+, map 'gor_01', story 405", r"^\[input\] end$"],
        "timeout": 120,
    }
    page = {
        "versions": ["us"], "new": True,
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 900, "TTYD_SETTINGS_OPEN": "1",
                "TTYD_SETTINGS_TAB": "Tools"},
        "settings": {"background_input": 1},
        "input": ["wait 300", "shot page", "end"],
        "expect_shots": ["page"], "timeout": 150,
    }
    on = copy.deepcopy(page)
    on["env"]["TTYD_LABS"] = None
    on["env"]["TTYD_SET_lab_video_export"] = "1"
    on["desc"] = ("Labs graduation, look: 'Replays as videos' on (saved), the settings page's Practice tab: the "
                  "Replays section with 720p / 1080p and Export video once a replay is picked (none here: the section itself; the button path is a person's check)")
    on["groups"] = ["labs_grad", "labs_grad_c", "lab_video_export", "labs_look"]
    off = copy.deepcopy(page)
    off["env"]["TTYD_LABS"] = "none"
    off["desc"] = "Labs graduation, OFF: 'Replays as videos' off: the Practice tab's Replays without Export video"
    off["groups"] = ["labs_grad", "labs_grad_c", "lab_video_export", "labs_off"]
    out["grad_video_export_page"] = on
    out["grad_video_export_page_off"] = off
    for tag in list(LANGS) + list(ASPECTS) + ["phone"]:
        out[f"grad_c_rows_{tag}"] = rows_look(tag)
    out.update(one_switch_rows())
    return out


def one_switch_rows():
    """one-button play's own words in each language: its switch saved on, its play (One-switch play) left off so
    the menus are the pad's, the Accessibility page from its switch down its two rows, each with its help"""
    row = real_row("one_switch", LABS["one_switch"])
    out = {}
    for tag in LANGS:
        inp = PRE + TO_LABS + ["shot switch", "press down", "wait 20", "shot scan_row"] + OUT_OF_MENU + ["end"]
        out[f"grad_one_switch_rows_{tag}"] = {
            "desc": (f"Labs graduation, look ({tag}"
                     + (", the Japanese release" if tag == "ja" else "")
                     + "): 'One-switch play' (one_switch) off so the "
                       "menus are the pad's: Start > Settings > Accessibility on its row (One-switch play, its own switch since the merge), then down "
                       "to Scan speed, each with its help, tagged Experimental"),
            "groups": ["labs_grad", "labs_grad_c", "lab_one_switch", "labs_look"],
            "versions": ["jp"] if tag == "ja" else ["us"], "new": True,
            "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 4000,
                    "TTYD_LABS": None, "TTYD_SET_lab_one_switch": "1", "TTYD_PAUSE_ROW": row},
            "settings": {"background_input": 1, "one_switch": 0, "menu_language": LANGS[tag]},
            "input": inp,
            "expect_shots": ["switch", "scan_row"],
            "log_must": [rf"\[pause\] row '{esc(row)}': the cursor on it", r"^\[input\] end$"],
            "log_must_not": ["STUCK", r"\[pause\] row '.*': not found", r"font: no glyph for", r"\[one switch\]"],
            "timeout": 240,
            "transition_exempt": "captures of the Settings page only; grad_one_switch plays it through",
        }
    return out


# every group C switch and the rows it shows once on, on the Labs page: the Labs' own words (each switch's name,
# its note in the help box, its rows' names and values) in each language and at each size. Saved on, all at once,
# their rows at their defaults (Readable text and Large text off: the page in the game's own letters). Not one-button
# play: once on it takes the menus (its rows are in grad_one_switch's run)
# (no Labs page now: the Accessibility page, where most of group C stands tagged Experimental, walked from its
# top; then Graphics on the Remaster row)
ROWS_FIRST = "Accessibility/Seeing/Text size"
ROWS_SECOND = f"{REAL['remaster'][0]}/{LABS['remaster']['switch']}"
ROWS_DOWN = 44


def rows_look(tag):
    env = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 9000,
           "TTYD_LABS": None, "TTYD_PAUSE_ROW": f"{ROWS_FIRST}|{ROWS_SECOND}"}
    for lab in LABS:
        if lab != "one_switch":
            env[f"TTYD_SET_lab_{lab}"] = "1"
    settings = {"background_input": 1}
    inp = PRE + TO_LABS + ["shot r00"]
    for i in range(1, ROWS_DOWN + 1):
        inp += ["press down", "wait 16", f"shot r{i:02d}"]
    inp += OUT_OF_MENU + TO_LABS + ["shot graphics"] + OUT_OF_MENU + ["end"]
    d = {"versions": ["us"], "new": True, "env": env, "settings": settings, "input": inp,
         "groups": ["labs_grad", "labs_grad_c", "labs_look", "labs_grad_c_rows", "exp_tag"],
         "expect_shots": [f"r{i:02d}" for i in range(ROWS_DOWN + 1)] + ["graphics"],
         "log_must": [rf"\[pause\] row '{esc(ROWS_FIRST)}': the cursor on it",
                      rf"\[pause\] row '{esc(ROWS_SECOND)}': the cursor on it",
                      r"^\[input\] end$"],
         "log_must_not": ["STUCK", r"\[pause\] row '.*': not found", r"font: no glyph for"],
         "timeout": 600,
         "transition_exempt": "captures of the Settings pages only; each feature's play run plays it through"}
    if tag in LANGS:
        settings["menu_language"] = LANGS[tag]
        if tag == "ja":
            d["versions"] = ["jp"]
        where = f"in {tag}" + (" (the Japanese release)" if tag == "ja" else "")
    elif tag == "phone":
        d["build"] = "touch"
        env["TTYD_TOUCH_DEVICE"] = PHONE
        where = "on a phone held sideways (touch build)"
    else:
        ar, w, h = ASPECTS[tag]
        settings.update(aspect_ratio=ar, window_w=w, window_h=h)
        where = f"at {tag[0]}:{tag[1:]}"
    d["desc"] = (f"Experimental tag, look {where}: the Start menu's Settings > Accessibility with every group C "
                 "feature's switch saved on but one-button play, the cursor walked down from Large text, each row, "
                 "its Experimental tag beside the name and its help pictured (the switches' names and notes, the "
                 "rows they show), then Graphics on the Remaster row")
    return d


def build():
    out = {}
    for lab, spec in LABS.items():
        play = make_play(lab, spec)
        before = set(out)
        out[f"grad_{lab}"] = play
        # (no OFF row for a feature with no switch and nothing of it a player can turn off: switchless.py)
        if lab != "video_export" and not (switchless(lab) and switchless(lab)["off"] is None):
            out[f"grad_{lab}_off"] = make_off(lab, spec, play)
        if spec.get("words"):
            for lang in LANGS:
                out[f"grad_{lab}_{lang}"] = look(play, lab, spec, lang)
        if spec.get("draws"):
            for asp in list(ASPECTS) + ["phone"] + (["phone_port"] if lab in PORTRAIT_LABS or spec.get("port") else []):
                out[f"grad_{lab}_{asp}"] = look(play, lab, spec, asp)
        for kind in parity_kinds(lab, spec):
            out[f"grad_{lab}_{kind}"] = parity(play, lab, spec, kind)
        mine = [n for n in out if n not in before]
        # (a graduated feature that ships off, turned on by name in every row but its OFF one: TTYD_LABS=all no
        # longer turns it on)
        for k, v in spec.get("ships_off_env", {}).items():
            for name in mine:
                if name != f"grad_{lab}_off":
                    out[name]["env"][k] = v
        # (a row's own hand-checked steps: {row suffix ("" the play): [(old steps, new steps)]})
        for suffix, swaps in spec.get("row_steps", {}).items():
            d = out[f"grad_{lab}{suffix}"]
            for old, new in swaps:
                at = next(k for k in range(len(d["input"])) if d["input"][k:k + len(old)] == old)
                d["input"] = d["input"][:at] + new + d["input"][at + len(old):]
        # (the play again at another value of its first row: {suffix: (value, its percent, the window's growth)})
        for suffix, (value, pct, taller) in spec.get("sizes", {}).items():
            label, presses, old_value = spec["rows"][0]
            d = copy.deepcopy(play)
            old = ["press right", "wait 20"] * presses
            at = next(k for k in range(len(d["input"])) if d["input"][k:k + len(old)] == old)
            d["input"] = d["input"][:at] + ["press right", "wait 20"] * value + d["input"][at + len(old):]
            shot = spec.get("shot_typed")
            new_shot = re.sub(r"\d+$", pct, shot) if shot else None
            if shot:
                d["input"] = [f"shot {new_shot}" if s == f"shot {shot}" else s for s in d["input"]]
                d["expect_shots"] = [new_shot if s == shot else s for s in d["expect_shots"]]
            d["log_must"] = [set_log(label, value) if m == set_log(label, old_value) else
                             re.sub(r"^\\\[large text\\\] \d+% text rewrapped: 2 lines a page, window \d+ taller",
                                    rf"\\[large text\\] {pct}% text rewrapped: 2 lines a page, window {taller} taller", m)
                             for m in d["log_must"]]
            d["desc"] = d["desc"].replace(f"at 150% ({key_of(label)} {old_value})", f"at {pct}% ({key_of(label)} {value})")
            out[f"grad_{lab}{suffix}"] = d
            mine.append(f"grad_{lab}{suffix}")
        # (a window still taken once its message has finished typing, in every row of the Lab: no fixed wait)
        shot = spec.get("shot_typed")
        if shot:
            for name in mine:
                d = out[name]
                inp = d["input"]
                for k in range(len(inp) - 1, 0, -1):
                    if re.match(rf"^shot {shot[:-3]}\d+$", inp[k]) and re.match(r"^(dev )?wait \d+$", inp[k - 1]):
                        inp[k - 1:k] = ["dev until message typed 600", "wait 10"]
                if any(s.startswith("dev until") for s in inp):
                    d["log_must_not"] = list(dict.fromkeys(d.get("log_must_not", []) + [r"^\[flows\] FAIL"]))
    out.update(extra())
    return out


def main():
    check = "--check" in sys.argv
    made = build()
    ours = set()
    for lab in LABS:
        ours |= {os.path.basename(p)[:-5] for p in glob.glob(os.path.join(OUT, f"grad_{lab}*.json"))
                 if re.match(rf"^grad_{lab}(_[a-z0-9]+)*$", os.path.basename(p)[:-5])}
    differ = []
    for name, d in made.items():
        path = os.path.join(OUT, name + ".json")
        # (event waits: event_waits.py; a migrated row keeps its catalog start: scenario_write.keep_start)
        text = json.dumps(keep_start(path, eventize(d)), indent=1, ensure_ascii=False) + "\n"
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            differ.append(name)
            if not check:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
    stale = sorted(ours - set(made))
    for name in stale:
        differ.append(name)
        if not check:
            os.remove(os.path.join(OUT, name + ".json"))
    if check:
        if differ:
            print("gen_labs_grad_c: out of date:", ", ".join(differ[:20]))
            return 1
        return 0
    print(f"gen_labs_grad_c: {len(made)} scenarios ({len(differ)} written or dropped)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
