#!/usr/bin/env python3
"""Experimental graduation, group C's later five (the graduation bar): the features that just appear (no switch
of their own, rows tagged Experimental where kLayout puts them) and had no grad_ rows: your own translation, stick
calibration, and the remake's icons, models and maps (remake rows run on the remake lane: the tester's
extracted remake, {remakedir}, prepared by remake2d_prepare). Written to tests/port/testpass/grad_<id>*.json:

  grad_<id>           PLAY: the Start menu's Settings where the row is (TTYD_PAUSE_ROW), turned on by the presses,
                      out to the game, and its effect logged (one that shows from the next start: a second run,
                      grad_<id>_next, from the first's user folder)
  grad_<id>_off       OFF: TTYD_LABS=none with it saved on: nothing of it logged, the game as before
  grad_<id>_<lang>    LOOK: the row and its help in de/fr/es/it and ja (the Japanese release)
  grad_<id>_<asp>     LOOK: 4:3, 21:9, a phone held sideways (touch build)
  grad_<id>_<device>  PARITY: the row reached and set by the keyboard, the mouse, the touch screen alone

  python tools/port/gen_labs_grad_c2.py           write them (and drop grad_<these ids>* no longer made)
  python tools/port/gen_labs_grad_c2.py --check   exit 1 if the files differ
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
from gen_labs_grad_c import (ASPECTS, DEVICES, LANGS, OUT_OF_MENU, PHONE, PORTRAIT, PRE, TO_LABS, esc,  # noqa: E402
                             labs_by, set_log)

ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

FIELD = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1"}
# the old Toad in Rogueport's plaza: his line (gor_01_019_08) is the one the test translation changes
# (talked to where he stands: up on the plaza's ledge, walk_to never reached him; the card players off, their own
# talk took the A: a hand fix, here so the generator writes it)
TOAD = ["talk キノじい 2  # (2: its own A presses page the message away by 40) his own (the disc's) line: he stands up on the plaza's ledge (310 154 -190), walk_to never "
        "reached him", "dev until message typed 300", "wait 10", "shot window", "press_until_control b 900", "wait 30"]
TOAD_SETTINGS = {"mode_on_cards": 0}
# (TTYD_AUTO_TEXT pages a message at once: his line was gone before the window still; held 240 frames each)
TOAD_ENV = {"TTYD_AUTO_TEXT_DELAY": "240"}
REMAKE_ENV = {"TTYD_REMAKE_ROOT": "{remakedir}", "TTYD_REMAKE_MODEL_LOG": "1", "TTYD_SHOT_FINAL": "1"}
# (the one Remake look switch, Graphics > Remake look: Off / On / On, lighter, remake_look.cpp. Its parts
# (remake_models_on, remake_maps_on, texture_remake_*, remake_place_names) are held at its value unless a row sets
# one itself, so the rows set none: a part's line pins it, and pressing the switch on would leave it as it was.
# remake2d_prepare's own user folder still carries texture_remake_icons=1 and texture_remake_ui=1)
REMAKE_OFF = {"remake_look": 0, "playable_luigi": 0}
LOOK_ROW = "Graphics/Remake look and HD/Remake characters"  # (the remake look in three: remake_look.cpp)
MENUS_ROW = "Graphics/Remake look and HD/Remake menus"
ROOMS_ROW = "Graphics/Remake look and HD/Remake rooms"
MODEL = r"^\[remake3d\] \S+: \d+ bones, \d+ shapes"
WALK = ["walk_to -120 60 300", "wait 30", "shot field", "walk_to -10 10 600", "wait 30", "shot field2"]  # (back the way it came: towards 60 120 a wall stops Mario at -80 126)

# the remake's soundtrack: a synthetic Opus file under Rogueport's theme's remake name (no game audio)
RM_GEN = {"script": "tools/port/make_nx_opus_test.py", "args": ["--seconds", "3", "--loop", "24000", "96000"],
          "dest": "remake_music/BGM_STG0_GOR1_opus.lopus"}
RM_FOLDER = r"^\[remake\] folder: 1 music files, 1 playable, 2 of the game's tracks matched"
RM_PLAYS = r"^\[music\] BGM_STG0_GOR1: Remake: BGM_STG0_GOR1_opus \(48000 Hz"

# id: row (Start menu page/label), its key and the value the presses give, how many presses, what proves it acted,
# what OFF must not log, how it looks after (the effect's input), next: it shows from the next start
LABS = {
    "translations": dict(
        row="General/Language/Translation", key="translation", presses=1, value=1,
        set_name=r"Paper Cut test \(capitals\)",
        gen=[{"script": "tests/port/translation_gen.py", "dest": "translations/papercut-test", "args": ["{tree}"]}],
        next=True, effect=TOAD, effect_settings=TOAD_SETTINGS, effect_env=TOAD_ENV, next_shots=["window"],
        proof=[r"^\[translation\] Paper Cut test \(capitals\) \(papercut-test\): 1 files over the disc, slot -, "
               r"menus -$"],
        must_not=[r"^\[translation\] .*: \d+ files over the disc"],
        what="a translation made at test time from the tester's own disc (tests/port/translation_gen.py: the old "
             "Toad's line in capitals) chosen in Language > Translation; from the next start its files lie over "
             "the disc and the old Toad speaks in capitals",
        off_note="the translation stays chosen but is not laid over the disc: the old Toad's own words"),
    "remake_models": dict(
        row=LOOK_ROW, key="remake_look", presses=1, value=1, remake=True, effect=WALK, value_side=True,
        proof=[MODEL], must_not=[MODEL],
        what="Remake look turned On in Graphics (its models: the old Remake models row): Mario drawn as the remake's "
             "paper model at once, walked about",
        off_note="the GameCube's Mario: no remake model read"),
    "remake_maps": dict(
        row=ROOMS_ROW, key="remake_rooms", presses=1, value=1, remake=True, effect=WALK,
        # (the plaza's own remake room read once the switch is on, mid-room, its objects placed and its
        # light probed: map lines, not any remake model's; the walk's stills judged)
        proof=[r"^\[remake3d\] gor_01\.bfres\.zst: \d+ bones, \d+ shapes",
               r"^\[remake3d\] placement: gor_01, \d+ objects", r"^\[remake3d\] probes: gor_01, "],
        must_not=[MODEL], shots=["field", "field2"],
        what="Remake look turned On in Graphics (its maps: the old Remake maps row): Rogueport's plaza drawn as the "
             "remake builds it, walked about",
        off_note="the GameCube's plaza: no remake room read"),
    "remake_icons": dict(
        row=MENUS_ROW, key="remake_menus", presses=1, value=1, remake=True, next=True, value_side=True,
        next_shots=["items"],
        effect=["press_until_menu start 600", "wait 60", "press right", "wait 40", "shot items", "press b",
                "wait 30", "press_until_control b 900", "wait 30"],
        proof=[r"^\[remake icons\] set registered: "], must_not=[r"^\[remake icons\] set registered: "],
        what="Remake look turned On in Graphics (its icons: the old Remake icons row; prepared from the tester's "
             "extracted remake by remake2d_prepare): from the next start the items' icons are the remake's, the "
             "Items page pictured",
        off_note="the game's own icons: no remake set registered"),
    "remake_music": dict(
        row="Audio/Soundtrack/Soundtrack", key="remake_music", presses=5, value=1, next=True,
        # (from "Your music", the default's place 1, five right to place 6: the remake's, offered with its Lab on)
        set_re=r"\[pause\] set Soundtrack: The remake's \(\d+\)$",
        # (in the other languages: the choice checked by its number, 6, its name translated)
        set_re_num=r"\[pause\] set Soundtrack: .+ \(6\)$",
        # (a click or tap on the row: ten to reach place 6, as music #7's rows have it)
        point_presses=10,
        gen=[RM_GEN], effect=["wait 120", "shot field", "walk_to 60 120 300", "wait 60", "shot field2"],
        proof=[RM_FOLDER, RM_PLAYS], must_not=[r"^\[music\] \S+: Remake: "],
        what="the remake's soundtrack chosen in Audio > Soundtrack, with a synthetic Switch Opus file "
             "named as the remake names Rogueport's theme in the user folder's remake_music "
             "(tools/port/make_nx_opus_test.py: no game audio); from the next start the plaza plays it",
        off_note="the choice stays saved but the game's own Rogueport theme plays: no remake file opened"),
}

# each feature's own rows add to these from a file of their own: tools/port/specs/gen_labs_grad_c2/*.py (spec_fragments.py)
import spec_fragments  # noqa: E402
spec_fragments.extend(LABS, "gen_labs_grad_c2", globals())


def base(lab, spec):
    env = dict(FIELD, TTYD_LABS=None, TTYD_EXIT_FRAMES=6000, TTYD_AUTO_TEXT="1")
    settings = {"background_input": 1}
    d = {"versions": ["us"], "new": True, "groups": ["labs_grad", "labs_grad_c", f"lab_{lab}"], "env": env,
         "settings": settings, "timeout": 420}
    if spec.get("remake"):
        env.update(REMAKE_ENV)
        settings.update(REMAKE_OFF)
        d["user_from"] = "remake2d_prepare"
        d["groups"].append("remake_look")
    if spec.get("gen"):
        d["user_gen"] = copy.deepcopy(spec["gen"])
    return d


def row_log(spec):
    label = spec["row"].split("/")[-1]
    if spec.get("set_re"):
        return spec["set_re"]
    if spec.get("set_name"):
        return rf"\[pause\] set {esc(label)}: {spec['set_name']}.*\({spec['value']}\)$"
    return set_log(label, spec["value"])


def make_play(lab, spec):
    d = base(lab, spec)
    d["env"]["TTYD_PAUSE_ROW"] = spec["row"]
    inp = PRE + ["shot clip_start"] + TO_LABS + ["shot row_before"] + ["press right", "wait 30"] * spec["presses"] \
        + ["wait 20", "shot row_after"] + OUT_OF_MENU
    must = [rf"\[pause\] row '{esc(spec['row'])}': the cursor on it", row_log(spec)]
    if not spec.get("next"):
        inp += spec["effect"]
        must += spec["proof"]
    d["input"] = inp + ["shot clip_end", "end"]
    d["log_must"] = must + [r"^\[input\] end$"]
    d["log_must_not"] = ["STUCK", r"\[pause\] row '.*': not found"]
    d["expect_shots"] = ["row_before", "row_after"] + ([] if spec.get("next") else spec.get("shots", []))
    d["clip"] = {"from": "@clip_start", "to": "@clip_end", "step": 4, "width": 480, "feature": spec["row"],
                 "shows": "the row turned on where it is (tagged Experimental), then the game"}
    d["desc"] = (f"Experimental graduation, play ({lab}): {spec['what']}"
                 + (" (this run: the choice; grad_" + lab + "_next: the next start)" if spec.get("next") else ""))
    return d


def make_next(lab, spec):
    d = base(lab, spec)
    d.pop("user_gen", None)
    d["user_from"] = f"grad_{lab}"
    d["settings"].update(spec.get("effect_settings") or {})
    d["env"].update(spec.get("effect_env") or {})
    # (the row's own setting is the play run's choice, saved in the user folder it hands on: forcing the house value
    # here wrote it back over that choice; grad_remake_icons_next started with Remake icons off)
    d["settings"].pop(spec["key"], None)
    d["input"] = PRE + ["shot clip_start"] + spec["effect"] + ["shot clip_end", "end"]
    d["log_must"] = list(spec["proof"]) + [r"^\[input\] end$"]
    d["log_must_not"] = ["STUCK"]
    if spec.get("next_shots"):  # (the effect's own stills judged: the next start's visible result)
        d["expect_shots"] = list(spec["next_shots"])
    d["clip"] = {"from": "@clip_start", "to": "@clip_end", "step": 4, "width": 480, "feature": spec["row"],
                 "shows": "the next start, the choice in effect"}
    d["desc"] = f"Experimental graduation, play, the next start ({lab}): {spec['what']}"
    return d


def make_off(lab, spec):
    d = base(lab, spec)
    d["env"]["TTYD_LABS"] = "none"
    d["settings"][spec["key"]] = spec["value"]
    d["settings"].update(spec.get("effect_settings") or {})
    d["env"].update(spec.get("effect_env") or {})
    if spec.get("next"):  # (its choice saved by the play run: the same user folder, the feature hidden)
        d.pop("user_gen", None)
        d["user_from"] = f"grad_{lab}"
    d["input"] = PRE + spec["effect"] + ["end"]
    d["log_must"] = [r"^\[input\] end$"]
    d["log_must_not"] = ["STUCK"] + spec["must_not"]
    d["groups"].append("labs_off")
    d["desc"] = (f"Experimental graduation, OFF ({lab}): TTYD_LABS=none with it saved on: {spec['off_note']}")
    return d


def by_number(d, spec):
    """the row's set line checked by the choice's number (set_re_num) instead of its English name"""
    if spec.get("set_re_num"):
        d["log_must"] = [spec["set_re_num"] if m == spec.get("set_re") else m for m in d["log_must"]]


def look(play, lab, tag):
    d = copy.deepcopy(play)
    d.pop("clip", None)
    d["groups"] = d["groups"] + ["labs_look"]
    if tag in LANGS:
        d["settings"]["menu_language"] = LANGS[tag]
        if tag == "ja":
            d["versions"] = ["jp"]
        by_number(d, LABS[lab])
        d["desc"] = f"Experimental graduation, look ({tag}): " + play["desc"]
    elif tag == "phone":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
        d["desc"] = "Experimental graduation, look (a phone, sideways; touch build): " + play["desc"]
    elif tag == "phone_port":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PORTRAIT
        d["desc"] = "Experimental graduation, look (a phone held upright, 1170x2532; touch build): " + play["desc"]
    else:
        ar, w, h = ASPECTS[tag]
        d["settings"].update(aspect_ratio=ar, window_w=w, window_h=h)
        d["desc"] = f"Experimental graduation, look ({tag[0]}:{tag[1:]}): " + play["desc"]
    return d


def parity(play, lab, spec, kind):
    d = copy.deepcopy(play)
    d.pop("clip", None)
    d["backend"] = "offscreen"
    d["groups"] = d["groups"] + ["labs_parity"]
    presses = spec.get("point_presses", spec["presses"]) if kind in ("mouse", "touch") else spec["presses"]
    rows = [(spec["row"].split("/")[-1], presses, spec["value"])]
    way = labs_by({"rows": rows}, kind, switch=False)
    if spec.get("value_side") and kind in ("mouse", "touch"):
        # (a panel's row that is a setting too: a click or tap on its name opens its rows, on its value changes it)
        way = [w.replace(" row:", " vrow:") for w in way]
    d["input"] = PRE + way + ([] if spec.get("next") else [s for s in spec["effect"] if not s.startswith("shot")]) \
        + ["end"]
    if kind == "touch":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    d["log_must"] = list(dict.fromkeys(d["log_must"] + [r"^\[flows\] ok: menu closed"]))
    d["log_must_not"] = list(dict.fromkeys(d["log_must_not"] + [r"^\[flows\] FAIL"]))
    d["expect_shots"] = ["labs_off", "labs_on"]
    d["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    who = {"key": "the keyboard alone", "mouse": "the mouse alone (a right click Start and Back, clicks on the tab "
           "and the row)", "touch": "the touch screen alone, a phone (Start and B on the controls, taps)"}[kind]
    d["desc"] = f"Experimental graduation, input parity ({who}): " + play["desc"]
    return d


# stick calibration: its own rows (stickcal_*) are full plays already, run with TTYD_LABS=stick_cal; the graduation
# ones take them as a player has the feature (it just appears: no TTYD_LABS) and fill the bar's gaps
def stick_cal():
    out = {}

    def load(name):
        with open(os.path.join(OUT, name + ".json"), encoding="utf-8") as f:
            return json.load(f)

    def as_player(d):
        d = copy.deepcopy(d)
        d["env"]["TTYD_LABS"] = None
        d["groups"] = ["labs_grad", "labs_grad_c", "lab_stick_cal"]
        d["versions"] = ["us"]
        d["new"] = True
        return d

    play = as_player(load("stickcal_guided_short_reach"))
    play["desc"] = "Experimental graduation, play (stick_cal), as a player has it (no TTYD_LABS): " + play["desc"]
    out["grad_stick_cal"] = play
    off = as_player(load("stickcal_off_same"))
    off["env"]["TTYD_LABS"] = "none"
    off["env"].pop("TTYD_PAUSE_ROW", None)
    # (the calibration grad_stick_cal measured and saved, from its user folder: not applied while hidden)
    off["user_from"] = "grad_stick_cal"
    off["log_must_not"] = ["STUCK", r"^\[stickcal\] (page open|measuring|port 1 stick raw 95,0 -> 127)"]
    off["log_must"] = [r"^\[input\] end$"]
    off["groups"].append("labs_off")
    off["desc"] = ("Experimental graduation, OFF (stick_cal): TTYD_LABS=none in grad_stick_cal's user folder (a "
                   "calibration measured and saved there): it does not apply, the stick read as it is; no page")
    out["grad_stick_cal_off"] = off
    lang = load("stickcal_size_720p_de")
    for tag in ("es", "it", "ja"):
        d = as_player(lang)
        d["settings"]["menu_language"] = LANGS[tag]
        if tag == "ja":
            d["versions"] = ["jp"]
        d["groups"].append("labs_look")
        d["desc"] = d["desc"].replace("in German menus", f"in its {tag} menus" + (" (the Japanese release)"
                                                                                   if tag == "ja" else ""))
        out[f"grad_stick_cal_{tag}"] = d
    d = as_player(lang)
    d["settings"].pop("menu_language", None)
    ar, w, h = ASPECTS["219"]
    d["settings"].update(aspect_ratio=ar, window_w=w, window_h=h, widescreen=1)
    d["groups"].append("labs_look")
    d["desc"] = d["desc"].replace("at 16:9 in German menus", "at 21:9")
    out["grad_stick_cal_219"] = d
    # by the mouse alone: the stickcal_pointer play with its taps as clicks and the way in by clicks
    p = as_player(load("stickcal_pointer"))
    inp, way = [], ["dev click 0.5 0.62 right", "dev wait 30", "dev ifnot menu then click 0.5 0.62 right",
                    "dev wait 30", "dev until menu 120", "dev wait 40", "dev click tab:settings", "dev wait 80",
                    "dev click tab:settings", "dev wait 60", "shot row", "dev click row:Calibrate_sticks...",
                    "dev wait 40"]  # (the row is the cursor's, TTYD_PAUSE_ROW's: one click is its A)
    src = p["input"]
    at = src.index("press start")
    taps = next(k for k, s in enumerate(src) if s.startswith("tap "))  # (after the row's A and its wait)
    for s in src[:at] + way + src[taps:]:
        m = re.match(r"^tap (\S+) (\S+)$", s)
        inp.append(f"dev click {m.group(1)} {m.group(2)}" if m else s)
    p["input"] = inp
    p["backend"] = "offscreen"
    p["groups"].append("labs_parity")
    p["log_must_not"] = list(dict.fromkeys(p.get("log_must_not", []) + [r"^\[flows\] FAIL"]))
    p["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    p["desc"] = ("Experimental graduation, input parity (the mouse alone: a right click Start, clicks on the tab, "
                 "the row and the page's keys; the rolling is the stick's): " + p["desc"])
    out["grad_stick_cal_mouse"] = p
    # a phone, sideways and upright (touch build): the play as it is (a controller's stick is what is measured)
    for tag, dev, what in (("phone", PHONE, "a phone, sideways"),
                           ("phone_port", PORTRAIT, "a phone held upright: the picture above the controls")):
        d = copy.deepcopy(play)
        d.pop("clip", None)
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = dev
        for k in ("window_w", "window_h"):
            d["settings"].pop(k, None)
        d["groups"].append("labs_look")
        d["desc"] = f"Experimental graduation, look ({what}; touch build): " + play["desc"]
        out[f"grad_stick_cal_{tag}"] = d
    # by touch: the page reached by the on-screen controls and fingers (Start on the controls, taps on the tab and
    # the row), its steps by the controls' A and B; the stick measured is the controller's, as on a phone with one
    t = copy.deepcopy(play)
    t.pop("clip", None)
    src = t["input"]
    at = src.index("press start")
    row = src.index("shot row")
    way = ["dev touch start 4", "dev until menu 120", "dev wait 50", "dev finger tab:settings", "dev wait 80",
           "dev finger tab:settings", "dev wait 60", "shot row", "dev finger row:Calibrate_sticks...", "dev wait 40"]
    rest = []
    for s in src[row + 3:]:  # (after the row's shot, its A and its wait: the finger's tap on the row is that A)
        m = re.match(r"^press (a|b|start)$", s)
        rest.append(f"dev touch {m.group(1)} 4" if m else s)
    assert src[row + 1] == "press a" and src[row + 2].startswith("wait "), src[row:row + 3]
    t["input"] = src[:at] + way + rest
    t["build"] = "touch"
    t["backend"] = "offscreen"
    t["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    for k in ("window_w", "window_h"):
        t["settings"].pop(k, None)
    t["groups"].append("labs_parity")
    t["log_must"] = list(dict.fromkeys(t["log_must"] + [r"\[flows\] finger row:Calibrate_sticks\.\.\.: at "]))
    t["log_must_not"] = list(dict.fromkeys(t.get("log_must_not", []) + [r"^\[flows\] FAIL"]))
    t["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    t["desc"] = ("Experimental graduation, input parity (the touch screen alone, a phone sideways: Start, A and B on "
                 "the on-screen controls, taps on the tab and the row; the stick measured is the controller's): "
                 + play["desc"])
    out["grad_stick_cal_touch"] = t
    return out


# the remake's music by its link page (Enhancements > Link the remake, the game's own window): the folder's
# check said on A, then its Remake soundtrack row set to Everywhere; from the next start the plaza plays the file
def remake_music_link():
    spec = LABS["remake_music"]
    d = base("remake_music", spec)
    d["env"]["TTYD_PAUSE_ROW"] = "Games and mods/Your games/Tracks matched"  # (Settings Plan 1: its page in Your games)
    d["input"] = PRE + ["shot clip_start"] + TO_LABS + ["shot row", "press a", "wait 40", "shot status",
                                                        "press down", "wait 20", "press right", "wait 30",
                                                        "shot use"] + OUT_OF_MENU + ["shot clip_end", "end"]
    d["log_must"] = [r"\[pause\] row 'Games and mods/Your games/Tracks matched': the cursor on it",
                     r"^\[pause\] Link the remake: Music found: the game's tracks it matches play from it\.$",
                     r"^\[input\] end$"]
    d["log_must_not"] = ["STUCK", r"\[pause\] row '.*': not found"]
    d["expect_shots"] = ["row", "status", "use"]
    d["clip"] = {"from": "@clip_start", "to": "@clip_end", "step": 4, "width": 480,
                 "feature": "Enhancements: Link the remake",
                 "shows": "the link page: the folder's check, then Remake soundtrack set to Everywhere"}
    d["desc"] = ("Experimental graduation, play (remake_music), its link page: Enhancements > Link the remake "
                 "with a synthetic remake file in the user folder's remake_music: A on Tracks matched says the "
                 "folder's check, right on Remake soundtrack sets Everywhere (grad_remake_music_link_next: the "
                 "next start plays it)")
    nxt = make_next("remake_music", spec)
    nxt["user_from"] = "grad_remake_music_link"
    nxt["desc"] = ("Experimental graduation, play, the next start (remake_music, set by its link page): the plaza "
                   "plays the remake file")
    return {"grad_remake_music_link": d, "grad_remake_music_link_next": nxt}


def build():
    out = {}
    for lab, spec in LABS.items():
        play = make_play(lab, spec)
        out[f"grad_{lab}"] = play
        if spec.get("next"):
            out[f"grad_{lab}_next"] = make_next(lab, spec)
        out[f"grad_{lab}_off"] = make_off(lab, spec)
        for tag in list(LANGS) + list(ASPECTS) + ["phone", "phone_port"]:
            out[f"grad_{lab}_{tag}"] = look(play, lab, tag)
        for kind in DEVICES:
            out[f"grad_{lab}_{kind}"] = parity(play, lab, spec, kind)
    out.update(remake_music_link())
    out.update(stick_cal())
    return out


def main():
    check = "--check" in sys.argv
    made = build()
    ours = set()
    for lab in list(LABS) + ["stick_cal"]:
        ours |= {os.path.basename(p)[:-5] for p in glob.glob(os.path.join(OUT, f"grad_{lab}*.json"))
                 if re.match(rf"^grad_{lab}(_[a-z0-9]+)*$", os.path.basename(p)[:-5])}
    differ = []
    for name, d in made.items():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(keep_start(path, eventize(d)), indent=1, ensure_ascii=False) + "\n"  # (keep_start: a migrated row's catalog start)
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            differ.append(name)
            if not check:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
    for name in sorted(ours - set(made)):
        differ.append(name)
        if not check:
            os.remove(os.path.join(OUT, name + ".json"))
    if check:
        if differ:
            print("gen_labs_grad_c2: out of date:", ", ".join(differ[:20]))
            return 1
        return 0
    print(f"gen_labs_grad_c2: {len(made)} scenarios ({len(differ)} written or dropped)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
