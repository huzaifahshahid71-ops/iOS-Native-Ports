"""Remix v2 (port/include/port/remix2.h): its scenarios (tests/port/testpass/remix2_*.json, group remix2 and
remix2_play / _input / _look / _off), each from the real entry point (Start menu > Modes > Story twists > Remix):
a controller (the Remix preset, its card, a remixed Petal Meadows fight with the clip), the keyboard (Master Quest:
the traits' Tattle line), the mouse at 4:3, touch on a phone held upright, the code row and the "What's remixed"
page, a story boss's remix (Hooktail), every screen in de/fr/es/it/ja at 16:9 and at 4:3 and 21:9, and Remix off.
usage: python tools/port/gen_remix2.py [OUT_DIR]"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import write_json  # noqa: E402

OUT = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests",
                                                            "port", "testpass")
LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}
SET = {"background_input": 1, "achievements": 1, "skip_scenes": 1, "skip_any_scene": 1, "battle_speed": 2}
SIZES = {"169": dict(aspect_ratio=2, window_w=1280, window_h=720),
         "43": dict(aspect_ratio=1, window_w=960, window_h=720),
         "219": dict(aspect_ratio=4, window_w=1680, window_h=720)}
PORTRAIT = "1170x2532@460,0,141,0,102"  # a 6.1 in iPhone upright
TOUCH = {"start": "start", "right": "stick-right", "left": "stick-left", "down": "stick-down", "up": "stick-up",
         "a": "a", "b": "b"}
# Petal Meadows with Goombella (the modes matrix's Remix rows' place): hei_01's west way leads to the next room
FIELD = {"TTYD_MAP": "hei_01", "TTYD_STORY": "25", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
         "TTYD_ACHIEVEMENT_FILE": "1", "TTYD_LABS": "remix_v2", "TTYD_EXIT_FRAMES": 40000}
FIGHT = {"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_GOD": "1", "TTYD_GOD_POWER": "10",
         "TTYD_AUTO_TATTLE": "1"}
ROW = "Adventure/Twists/Remix"
CODE_ROW = "Adventure/Twists/Remix code"
RCLICK = "dev click 0.5 0.62 right"
# (no must_not on "[flows] ... doesn't hold": the tab walk and the close are ifnot walks that echo it every run)
NOT = [r"\[remix\] the set \(fights", r"Assertion"]


def D(dev, key):
    if dev == "pad":
        return f"pad 1 {key} 4"
    if dev == "key":
        return f"key {key} 4"
    if dev == "touch":
        return f"touch {TOUCH[key]} 4"
    raise ValueError(dev)


def press(dev, key, gap=16):
    return [f"dev {D(dev, key)}", f"dev wait {gap}"]


def to_tab(dev):
    return [f"dev ifnot tab=settings then {D(dev, 'right')}", "dev wait 16"] * 10 + ["dev expect tab=settings"]


def open_menu(dev):
    """the room's first moments over, then Start, the Settings tab, A: the Modes hub's Story twists page on
    $TTYD_PAUSE_ROW's row"""
    head = ["dev wait 240", "press_until_control b 1500", "wait 30"]
    if dev == "mouse":
        return head + ["dev until control 1800", "dev wait 60", RCLICK, "dev wait 30",
                       f"dev ifnot menu open then {RCLICK[4:]}", "dev wait 30",
                       f"dev ifnot menu open then {RCLICK[4:]}", "dev wait 30",
                       f"dev ifnot menu open then {RCLICK[4:]}", "dev wait 30", "dev until menu 120", "dev wait 40",
                       "dev click tab:settings", "dev wait 90", "dev click tab:settings", "dev wait 90",
                       "dev expect page=settings"]
    pre = ["dev pad 1 attach", "dev wait 30"] if dev == "pad" else []
    return head + pre + [f"dev mash {D(dev, 'start').replace(' 4', '')} menu 600", "dev wait 40"] + to_tab(dev) + \
        press(dev, "a", 90) + ["dev expect page=settings"]


def to_info():
    """down the page to What's remixed by its name (Settings Plan 1 moved it: a count of downs went stale)"""
    return ["dev ifnot row=What's_remixed then pad 1 down 4", "dev wait 12"] * 32 + ["dev expect row=What's_remixed"]


def close(dev):
    step = "back" if dev == "mouse" else D(dev, "cancel" if dev == "pad" else "b")
    return [f"dev ifnot menu closed then {step}", "dev wait 30"] * 5 + ["dev expect menu closed"]


def fight(clip=True):
    """the card over the room, then west to the next room and its first fight (remixed), the field after"""
    return (["dev wait 90", "shot 03_card", "wait 300", "press_until_control a 3000", "walk_to w_bero 1500", "wait 120",
             "where"] + (["shot clip_start"] if clip else []) +
            ["press_until_control a 3000", "hold a 20", "wait 30", "battle", "wait_seq 4 1200", "wait 400",
             "shot 04_battle", "wait 600"] + (["shot clip_end"] if clip else []) +
            ["wait_seq 2 12000", "wait 120", "press_until_control a 3000", "shot 05_field"])


def langs_shot(name, langs):
    out = []
    for lang in langs:
        out += [f"setting menu_language {LANGS[lang]}", "dev wait 8", f"shot {name}_{lang}"]
    return out


def scen(name, desc, env, settings, inp, must, must_not=(), timeout=1500, clip=None, build=None, group="remix2_play",
         file_must=None, versions=("us",)):
    s = {"desc": desc, "groups": ["remix2", group], "versions": list(versions), "new": True}
    if build:
        s["build"] = build
    s["env"] = env
    s["settings"] = settings
    s["input"] = inp + ["end"]
    shots = [l.split()[1] for l in inp if l.startswith("shot ") and not l.split()[1].startswith("clip_")]
    if shots:
        s["expect_shots"] = shots
    s["log_must"] = list(must)
    # (the flows' "doesn't hold" only where no ifnot walk echoes it on a normal run)
    hold = [] if any(" ifnot " in l for l in inp) else [r"\[flows\] .* doesn't hold"]
    s["log_must_not"] = list(NOT) + hold + list(must_not)
    if file_must:
        s["file_must"] = file_must
    s["timeout"] = timeout
    if clip:
        s["clip"] = clip
    write_json(os.path.join(OUT, name + ".json"), s)


REMIX_ON = [r"\[remix\] the card for hei", r"\[master quest\] hei_\d+ ", r"\[input\] battle with "]

# 1. a controller: Off -> Remix (one right), the card, the next room's remixed fight, the clip from the menu on
inp = open_menu("pad") + ["shot 01_page"] + press("pad", "right", 30) + ["shot 02_on"] + close("pad") + fight()
scen("remix2_pad",
     "Remix v2 by a controller: Start > Modes > Story twists > Remix, right once (Off to Remix); the menu closed, the "
     "area's card says what changed; west to the next room, its fight remixed from Petal Meadows' own foes on Petal "
     "Meadows' own stage; the field after",
     dict(FIELD, **FIGHT, TTYD_PAUSE_ROW=ROW), dict(SET, **SIZES["169"]), inp, REMIX_ON,
     file_must={"user/settings.txt": [r"(?m)^remix2_fights=1$", r"(?m)^remix2_bosses=1$"]},
     clip={"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 7200, "window": "640x480",
           "feature": "Remix",
           "shows": "Start menu > Modes > Story twists > Remix -> the next room's remixed fight on its own stage "
                    "(the menu, the row and the card in the run's 01_page, 02_on and 03_card stills)"})

# 2. the keyboard: Master Quest (two rights): bigger groups, the traits, and Goombella's Tattle with its remix line
inp = open_menu("key") + press("key", "right", 30) + press("key", "right", 30) + ["shot 02_master"] + close("key") + \
    fight(clip=False)
scen("remix2_keys_master",
     "Remix v2 by the keyboard: Remix set to Master Quest (two rights); the card names the traits; the next room's "
     "fight is a bigger group of the area's own foes, Goombella's Tattle of a changed one ends on its Remix line",
     dict(FIELD, **FIGHT, TTYD_PAUSE_ROW=ROW), dict(SET, **SIZES["169"]), inp,
     REMIX_ON + [r"\[remix\] tattle of \S+ told: Remix: "],
     file_must={"user/settings.txt": [r"(?m)^remix2_fights=2$", r"(?m)^remix2_traits=1$"]}, group="remix2_input")

# 3. the mouse at 4:3: a click on the Remix row opens its panel (layout B: a row with options of its own), a second
# (past flows' 240 frames of "chosen by the press before") on Remix there, the panel's first row, turns it on; the
# card
inp = open_menu("mouse") + ["dev click row:Remix", "dev wait 40", "dev wait 220", "dev click row:Remix",
                            "dev wait 30", "shot 02_on"] + close("mouse") + ["dev wait 120", "shot 03_card"]
scen("remix2_mouse_43",
     "Remix v2 by the mouse at 4:3 (960x720): a right click opens the Start menu, clicks on the Settings tab, on "
     "the Remix row (its panel) and on Remix in it turn it on; the menu closed by the menu back, the area's card",
     dict(FIELD, TTYD_PAUSE_ROW=ROW), dict(SET, **SIZES["43"]), inp,
     [r"\[menu\] right click in the field: Start", r"\[pause\] panel Remix: \d+ rows", r"\[remix\] the card for hei"],
     group="remix2_input")

# 4. touch on a phone held upright: the touch controls' Start, stick and A
inp = open_menu("touch") + press("touch", "right", 30) + ["shot 02_on"] + close("touch") + \
    ["dev wait 120", "shot 03_card"]
scen("remix2_touch_portrait",
     "Remix v2 on a phone held upright (the touch build, 1170x2532): the touch controls' Start, stick and A into "
     "Modes > Story twists > Remix, the stick's right turns it on; the card fits the upright picture",
     dict(FIELD, TTYD_PAUSE_ROW=ROW, TTYD_TOUCH_DEVICE=PORTRAIT), dict(SET), inp, [r"\[remix\] the card for hei"],
     build="touch", group="remix2_input")

# 5. the code row (A opens the game's text page; B leaves it as it was) and the "What's remixed" page
REMIX_SET = dict(SET, remix2_fights=1, remix2_bosses=1, remix_badge_draft=1, remix_seed=4242)
inp = open_menu("pad") + ["shot 01_code"] + press("pad", "a", 40) + ["shot 02_entry"] + press("pad", "start", 40) + \
    ["dev expect row=Remix_code"] + to_info() + press("pad", "a", 40) + ["shot 03_info"] + press("pad", "down", 10) * 8 + \
    ["shot 04_info_end"] + press("pad", "cancel", 40) + close("pad")
scen("remix2_code_page",
     "Remix v2's code row and page by a controller, the Remix preset on with seed 4242: the Remix code row shows "
     "RX1-..., A opens the game's own text page (Start is Done: the same code taken again), What's remixed shows the code, the seed check's four "
     "item names, the parts and each chapter's change, scrolled to its end",
     dict(FIELD, TTYD_PAUSE_ROW=CODE_ROW), dict(REMIX_SET, **SIZES["169"]), inp, [r"\[pause\] ", r"\[remix\] code RX1-\S+: taken"],
     group="remix2_input")

# 6. a story boss's remix: Hooktail in her own room, phases told (Remix: bosses Hard)
scen("remix2_boss_hooktail",
     "Remix v2's bosses at Hard in the story: Hooktail's room as the story reaches it (gon_11, story 54), her fight "
     "remixed (the boss rush 2.0 remix's phases told over the picture), Goombella's Tattle of the remix, the field after",
     {"TTYD_MAP": "gon_11", "TTYD_STORY": "54", "TTYD_PARTY": "1,2,3,4,5,6,7", "TTYD_AUTO_BATTLE": "1",
      "TTYD_AUTO_TATTLE": "1", "TTYD_AUTO_TEXT": "1", "TTYD_GOD": "1", "TTYD_GOD_POWER": "4", "TTYD_LABS": "remix_v2",
      "TTYD_EXIT_FRAMES": 60000},
     dict(SET, remix2_bosses=2, **SIZES["169"]),
     ["wait_seq 4 20000", "wait 400", "shot 01_fight", "wait 2400", "shot 02_phase", "wait_seq 2 40000", "wait 600",
      "until message typed 900  # the after-fight talk typed (a still mid-open was an empty balloon)", "shot 03_after"],
     [r"\[bossrush2\] the story's Hooktail: its remix \(Remix, Hard\)", r"\[bossrush2\] Hooktail: the remix begins"],
     timeout=2400)

# 7. looks: the page, the card and the "What's remixed" page in each language at 16:9; 4:3 in German, 21:9 in French
# (Japanese a JP row of its own: a US or EU build puts menu_language 6 back to Auto, tr.cpp: no Japanese letters)
def look_input(langs=("en", "de", "fr", "es", "it")):
    langs = list(langs)
    return (open_menu("pad") + langs_shot("01_page", langs) +
            to_info() + press("pad", "a", 40) + langs_shot("02_info", langs) +
            press("pad", "cancel", 40) + close("pad") + ["dev wait 60"] + langs_shot("03_card", langs))


MASTER_SET = dict(SET, remix2_fights=2, remix2_traits=1, remix2_bosses=2, remix_badge_draft=1, remix_seed=7)
for asp, label in (("169", "16:9"), ("43", "4:3"), ("219", "21:9")):
    scen(f"remix2_look_{asp}",
         f"Remix v2's screens at {label}, Master Quest on: the Story twists page with its rows, the What's remixed page "
         f"and the area's card, each in English, German, French, Spanish and Italian",
         dict(FIELD, TTYD_PAUSE_ROW=ROW), dict(MASTER_SET, **SIZES[asp]), look_input(),
         [r"\[remix\] the card for hei"], group="remix2_look")
scen("remix2_look_169_ja",
     "Remix v2's screens at 16:9 in Japanese (the JP release), Master Quest on: the Story twists page with its rows, "
     "the What's remixed page and the area's card",
     dict(FIELD, TTYD_PAUSE_ROW=ROW), dict(MASTER_SET, **SIZES["169"]), look_input(["ja"]),
     [r"\[remix\] the card for hei"], group="remix2_look", versions=["jp"])

# 8. off: nothing remixed, no card, no formation (the old switches unset)
scen("remix2_off",
     "Remix v2 off (its default): Petal Meadows' next room's fight is the game's own, no card, no remix Tattle",
     dict(FIELD, **FIGHT), dict(SET, **SIZES["169"]), ["dev wait 240"] + fight(clip=False),
     [r"\[input\] battle with "], [r"\[remix\] the card", r"\[master quest\] hei_", r"\[remix\] tattle of"],
     group="remix2_off")
print("written")
