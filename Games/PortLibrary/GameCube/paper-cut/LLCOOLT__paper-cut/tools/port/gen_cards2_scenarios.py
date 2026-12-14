#!/usr/bin/env python3
"""Write the test pass's Tattle cards 2.0 scenarios (tests/port/testpass/cards2_*.json; the Lab "cards_stage",
port/src/aurora/cards_stage_aurora.c): a full duel on the stage from its real entries (a Westside card player's
talk, TTYD_MODERUN_DUEL; the Start menu's Modes page) by each input (controller, keyboard, mouse, touch, two
controllers), its looks at 4:3, 16:9, 21:9 and a phone both ways, each menu language, the review clip, and the
Lab off (the old duel as before).

  gen_cards2_scenarios.py           (re)write them
  gen_cards2_scenarios.py --check   write nothing, exit 1 if a file differs
"""
import os
import sys

import scenario_write
from switchless import switchless  # noqa: E402  (features with no switch: switchless.py)

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "tests", "port", "testpass")
LABS_ON = "all,-pm64_integration"  # (the house's, with cards_stage on)

BASE_ENV = {
    "TTYD_MAP": "gor_02,w_bero",
    "TTYD_STORY": "405",
    "TTYD_AUTO_TEXT": "1",
    "TTYD_ACHIEVEMENT_FILE": "1",
    "TTYD_MODERUN": "1",
    "TTYD_MODERUN_TATTLES": "all",
    "TTYD_LABS": LABS_ON,
    "TTYD_EXIT_FRAMES": 40000,
    "TTYD_RESULTS_PICK": "leave",  # (the results screen closed by itself: port/include/port/results.h)
}
BASE_SETTINGS = {"background_input": 1, "achievements": 1, "skip_scenes": 1, "skip_any_scene": 1, "cards_talk": 0}
STAGE_LOG = [
    "\\[cards2\\] to the stage from gor_02",
    "\\[cards2\\] on stage",
    "\\[cards2\\] side 0 plays ",
    "\\[cards2\\] side 0: curtain",
    "\\[cards2\\] the duel is over: ",
    "\\[cards2\\] the show is over: back to gor_02",
    "\\[results\\]",
]
NO_FAULT = ["didn't load", "Assertion", "\\[cards2\\] in gor_td with no duel"]

# the Modes page's duel against the Westside rookie (Start, the Settings tab, its Tattle cards page, the duel row)
MODES_ROW = {"TTYD_PAUSE_ROW": "Modes/Party/Your Tattle card deck"}
MODES_ENTRY = ["wait 240", "press start", "wait 60", "press_until_tab right settings 600", "wait 20", "press a",
               "wait 90", "shot 01_page", "press down", "wait 20", "press a"]

# one turn by each device: the first card into a row, the second, then Curtain!
TURN = {
    "pad": ["press a", "wait 16", "press a", "wait 60", "press a", "wait 16", "press a", "wait 60", "press y",
            "wait 520"],
    "keys": ["key Space 4", "wait 16", "key Space 4", "wait 60", "key Right 4", "wait 10", "key Space 4", "wait 16",
             "key Space 4", "wait 60", "key F 4", "wait 520"],
    # a mouse: over the first card, a click on it, a click on each row's spot from the outer one in (the first
    # empty one takes it), the Curtain! key (the 2D layout at 4:3, 2.1's look: cards 100 wide from x -290, their
    # tops at y -110; rows' spots at about x -53, -134, -216 over the floor at y -70; the key at x 154..290, its
    # middle at y -172)
    "mouse": ["hover 0.125 0.86", "wait 10", "tap 0.125 0.86", "wait 16", "tap 0.16 0.60", "wait 8",
              "tap 0.29 0.60", "wait 8", "tap 0.42 0.60", "wait 60", "hover 0.85 0.86", "wait 10", "tap 0.85 0.86",
              "wait 520"],
    # a phone held sideways (16:9 in the middle of the screen: cards from x -413, the rows' spots at about x -216,
    # -134, -53, the key at x 277..413 unless the touch controls move it)
    "touch": ["tap 0.075 0.86", "wait 16", "tap 0.247 0.60", "wait 8", "tap 0.343 0.60", "wait 8",
              "tap 0.438 0.60", "wait 60", "tap 0.904 0.86", "wait 520"],
}


# by the controller, whatever the deal (it is seeded from the lockstep clock, so it changes from build to build):
# wait for side 0's turn, walk right to a card it can afford, play it into a row, Curtain! with Y; every press is
# skipped once the duel is decided, then the row waits for its end
PAD_TURN = ["until cards turn=0 1500", "unless cards over; press_until_holds right cards playable=0 300",
            "unless cards over; press a", "wait 16", "unless cards over; press a", "wait 60",
            "unless cards over; press y"]
PAD_TURNS = 8


def duel(device, turns=10, leave="press a"):
    out = ["wait 420"]
    if device == "pad":
        for _ in range(PAD_TURNS):
            out += PAD_TURN
        out += ["until cards over 1500", "wait 300"]
    else:
        for _ in range(turns):
            out += TURN[device]
    return out + [leave, "wait 400", "shot 99_back", "end"]


def write(name, d):
    scenario_write.write_json(os.path.join(OUT, name + ".json"), d)


def play(name, desc, env=None, settings=None, entry=None, device="pad", build=None, log=None, opponent=0, sets=None):
    e = dict(BASE_ENV)
    e.update(env or {})
    s = dict(BASE_SETTINGS)
    s.update(settings or {})
    inp = list(entry) if entry else ["wait 240"]
    if entry is None:
        e["TTYD_MODERUN_DUEL"] = str(opponent)  # (as a Westside card player's talk asks for it)
    else:
        e.update(MODES_ROW)
    e.update(sets or {})  # (graduated features that ship off, turned on by name: TTYD_LABS=all no longer does)
    inp += ["wait 300", "shot 02_stage"] + duel(device)
    d = {"desc": desc, "groups": ["cards2", "cards2_play"], "versions": ["us"], "new": True, "env": e,
         "settings": s, "input": inp, "expect_shots": ["02_stage"],
         "log_must": STAGE_LOG + (log or []), "log_must_not": NO_FAULT, "timeout": 900}
    if build:
        d["build"] = build
    write(name, d)


def look(name, desc, settings, env=None, build=None, shots_every=240, clip=None, versions=("us",)):
    e = dict(BASE_ENV)
    e.update(env or {})
    e["TTYD_MODERUN_DUEL"] = "1"
    e["TTYD_RESULTS_HOLD"] = "300"  # (the results screen up long enough for a shot)
    e["TTYD_CARDS_AUTO"] = "1"  # (the computer plays both sides: the hand shows, nothing waits on a press)
    s = dict(BASE_SETTINGS)
    s.update(settings)
    inp = ["wait 240", "shot clip_start"]
    shots = []
    for i in range(20):
        inp += ["wait %d" % shots_every, "shot %02d_duel" % i]
        shots.append("%02d_duel" % i)
    inp += ["wait 2400", "shot clip_end", "end"]
    d = {"desc": desc, "groups": ["cards2", "cards2_look"], "versions": list(versions), "new": True, "env": e,
         "settings": s, "input": inp, "expect_shots": shots[:4],
         "log_must": ["\\[cards2\\] on stage", "\\[cards2\\] side 1 plays|\\[cards2\\] duel against"],
         "log_must_not": NO_FAULT, "timeout": 700, "shots_partial": True}
    if build:
        d["build"] = build
    if clip:
        d["clip"] = clip
    write(name, d)


def ui(name, desc, settings, steps, env=None, build=None, shots=None):
    """a duel by a player with a shot of each of the look's states (2.1: the hand, the row's choice, the detail
    box, Curtain!, the banners, looking at the stage), then played to its end"""
    e = dict(BASE_ENV)
    e.update(env or {})
    e["TTYD_MODERUN_DUEL"] = "1"
    e["TTYD_RESULTS_HOLD"] = "200"
    s = dict(BASE_SETTINGS)
    s.update(settings)
    d = {"desc": desc, "groups": ["cards2", "cards2_ui"], "versions": ["us"], "new": True, "env": e,
         "settings": s, "input": ["wait 240", "wait 300", "shot 02_stage"] + steps,
         "expect_shots": shots or ["02_stage", "10_hand"], "shots_partial": True,
         "log_must": ["\\[cards2\\] on stage", "\\[cards2\\] side 0 plays ", "\\[cards2\\] side 0: curtain"],
         "log_must_not": NO_FAULT, "timeout": 900}
    if build:
        d["build"] = build
    write(name, d)


def ui_rows():
    # by the controller: the hand (the cost's stars blinking in the box), the row's choice (who stands across),
    # the card flying on, Curtain! chosen, its banner, the other's turn, then X: looking at the stage
    # (turn 1 walks to a card side 0 can afford before its row pick, and left to Curtain! for its shot)
    pad = ["wait 420", "until cards turn=0 900", "shot 10_hand", "press right", "wait 12", "shot 11_hand_next",
           "press left", "wait 12", "press_until_holds right cards playable=0 300",
           "press a", "wait 16", "shot 12_row_pick", "press down", "wait 12", "shot 13_row_pick_next", "press a",
           "wait 8", "shot 14_card_flies", "wait 40", "shot 15_on_stage",
           "press_until_holds left cards curtain=0 300", "wait 12",
           "shot 16_curtain_chosen", "press a", "wait 20", "shot 17_curtain_banner", "wait 160",
           "shot 18_their_turn", "wait 420", "shot 19_turn2", "press x", "wait 14", "shot 20_look",
           "press right", "wait 12", "shot 21_look_next", "press b", "wait 12"]
    pad += duel("pad", turns=9)
    for tag, sets in (("169", {"widescreen": 1, "window_w": 1280, "window_h": 720}),
                      ("43", {"aspect_ratio": 1, "window_w": 960, "window_h": 720}),
                      ("219", {"aspect_ratio": 4, "window_w": 1680, "window_h": 720})):
        ui("cards2_ui_pad_" + tag, "Tattle cards 2.1's look by the controller at %s: the hand, a row's choice, the "
           "card flying on, Curtain!, the banners, X looking at the stage, then the duel to its end" % tag, sets, pad,
           shots=["02_stage", "10_hand", "12_row_pick", "16_curtain_chosen", "20_look"])
    # by the mouse at 4:3: a card under it (its detail box), a row's spot under it, the unit played under it,
    # a click on it (looking), a click off it, Curtain! under it and clicked
    mouse = ["wait 420", "hover 0.125 0.86", "wait 12", "shot 10_hand", "tap 0.125 0.86", "wait 14",
             "hover 0.42 0.60", "wait 10", "shot 12_row_pick", "tap 0.42 0.60", "wait 70", "hover 0.42 0.57",
             "wait 12", "shot 13_unit_hover", "tap 0.42 0.57", "wait 12", "shot 14_unit_look", "tap 0.5 0.3",
             "wait 12", "hover 0.85 0.86", "wait 10", "shot 16_curtain_chosen", "tap 0.85 0.86", "wait 520"]
    mouse += duel("mouse", turns=9)
    ui("cards2_ui_mouse_43", "Tattle cards 2.1's look by the mouse at 4:3: a card's detail box, a row's spot, a "
       "unit under the mouse and clicked (looking at it), Curtain!, then the duel to its end",
       {"aspect_ratio": 1, "window_w": 960, "window_h": 720}, mouse,
       shots=["02_stage", "10_hand", "12_row_pick", "13_unit_hover", "16_curtain_chosen"])
    # by touch on a phone held upright: the stage and the hand small in the middle of the screen
    touch = ["wait 420", "tap 0.075 0.86", "wait 14", "shot 10_hand", "tap 0.438 0.60", "wait 70",
             "shot 15_on_stage", "tap 0.438 0.57", "wait 12", "shot 20_look", "tap 0.5 0.3", "wait 12",
             "tap 0.904 0.86", "wait 520"]
    touch += duel("touch", turns=9)
    ui("cards2_ui_touch_port", "Tattle cards 2.1 by touch on a phone held upright: a card tapped, a row's spot "
       "tapped, a unit tapped (looking), Curtain! tapped, the duel to its end",
       {"widescreen": 1}, touch, env={"TTYD_TOUCH_DEVICE": "1170x2532@460,0,141,0,102"}, build="touch",
       shots=["02_stage", "10_hand"])


def main():
    if "--check" in sys.argv:
        scenario_write.start_check()
    play("cards2_westside_pad", "Tattle cards 2.0 (Lab cards_stage): a Westside card player's duel (the rookie, asked for "
         "as their talk does) played to its end on the battle stage by the controller: two cards a turn into rows "
         "(A, A), Curtain! with Y, A leaves the stage; back to the Westside",
         log=["\\[cards2\\] duel against Westside rookie", "\\[moderun\\] Tattle cards started",
              "\\[moderun\\] Tattle cards over after"], sets={"TTYD_SET_lab_cards_stage": "1"})
    play("cards2_westside_champion_keys", "Tattle cards 2.0: the Westside champion's duel played by the keyboard (Space "
         "for A, the arrows, F for Y: Curtain!) to its end", device="keys", opponent=2,
         log=["\\[cards2\\] duel against Westside champion"])
    play("cards2_modes_pad", "Tattle cards 2.0: the duel started from the Start menu's Modes page (Party games > Your "
         "Tattle card deck) and played by the controller", entry=MODES_ENTRY,
         log=["\\[cards2\\] duel against Westside rookie"])
    play("cards2_modes_mouse", "Tattle cards 2.0: from the Modes page, the duel played by the mouse alone: a card "
         "hovered and clicked, a row's spot on the stage clicked, the Curtain! key clicked",
         entry=MODES_ENTRY, device="mouse", log=["\\[menu\\] tap at "])
    play("cards2_modes_touch", "Tattle cards 2.0 on a phone held sideways (the touch build): from the Modes page, the "
         "duel played by taps (a card, a row's spot, Curtain!)", entry=MODES_ENTRY, device="touch", build="touch",
         env={"TTYD_TOUCH_DEVICE": "2532x1170@460,141,0,141,63"}, settings={"widescreen": 1},
         log=["\\[menu\\] tap at "])
    two = dict(BASE_ENV)
    two["TTYD_PARTY_GAME_TEST"] = "duel3"
    # each side waits for its turn, walks its hand to a card it can afford ("cards playable=S"), plays it and ends
    # the turn with Y; presses are skipped once the duel is decided (the deal changes from build to build)
    inp = ["dev pad 1 attach", "dev pad 2 attach", "wait 240", "wait 300", "shot 02_stage", "wait 420"]
    for _ in range(8):
        for side, pad in ((0, "1"), (1, "2")):
            inp.append("dev until cards turn=%d 900" % side)
            for _ in range(6):
                inp += ["dev ifnot cards playable=%d then pad %s right 4" % (side, pad), "wait 8"]
            inp += ["dev ifnot cards over then pad %s a 4" % pad, "wait 16",
                    "dev ifnot cards over then pad %s a 4" % pad, "wait 60",
                    "dev ifnot cards over then pad %s y 4" % pad]
    inp += ["dev until cards over 900", "wait 400", "end"]
    write("cards2_two_controllers", {
        "desc": "Tattle cards 2.0: two players on one screen (the second controller's duel): each plays its turn "
                "with its own controller, the hand shown is the turn's player's",
        "groups": ["cards2", "cards2_play"], "versions": ["us"], "new": True, "env": two,
        "settings": BASE_SETTINGS, "input": inp, "expect_shots": ["02_stage"],
        "log_must": ["\\[cards2\\] duel against Second player", "\\[cards2\\] side 1 plays ",
                     "\\[cards2\\] side 1: curtain", "\\[cards2\\] the duel is over: "],
        "log_must_not": NO_FAULT, "timeout": 900})
    look("cards2_look_43", "Tattle cards 2.0's look at 4:3 (960x720): the stage, the hand, the units' numbers, the "
         "banners, every 4 seconds of a duel the computer plays on both sides", {"aspect_ratio": 1,
                                                                                "window_w": 960, "window_h": 720})
    look("cards2_look_169", "Tattle cards 2.0's look at 16:9 (1280x720), and the review clip of a whole duel",
         {"widescreen": 1, "window_w": 1280, "window_h": 720},
         clip={"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 9600, "window": "640x360",
               "feature": "Tattle cards 2.0 (a duel on the stage)",
               "shows": "a Westside duel on the battle stage, start to end (the computer on both sides)"})
    look("cards2_look_219", "Tattle cards 2.0's look at 21:9 (1680x720)",
         {"aspect_ratio": 4, "window_w": 1680, "window_h": 720})
    look("cards2_look_phone_land", "Tattle cards 2.0's look on a phone held sideways (the touch controls shown)",
         {"widescreen": 1}, env={"TTYD_TOUCH_DEVICE": "2532x1170@460,141,0,141,63"}, build="touch")
    look("cards2_look_phone_port", "Tattle cards 2.0's look on a phone held upright", {"widescreen": 1},
         env={"TTYD_TOUCH_DEVICE": "1170x2532@460,0,141,0,102"}, build="touch")
    # (the duel's words are the game's font's: the game's own language, the EU release's four and the JP release)
    for n, lang in [(2, "de"), (3, "fr"), (4, "es"), (5, "it")]:
        look("cards2_lang_" + lang, "Tattle cards 2.0 in %s (the EU release's game language %d, the menus alike): its "
             "words on the stage at 16:9" % (lang, n),
             {"widescreen": 1, "window_w": 1280, "window_h": 720, "language": n, "menu_language": n},
             shots_every=300, versions=("eu",))
    look("cards2_lang_ptbr", "Tattle cards 2.0 in pt-BR (the menu language 7): its words on the stage at 16:9",
         {"widescreen": 1, "window_w": 1280, "window_h": 720, "menu_language": 7}, shots_every=300)
    look("cards2_lang_ja", "Tattle cards 2.0 in Japanese (the JP release, its own font): its words on the stage at 16:9",
         {"widescreen": 1, "window_w": 1280, "window_h": 720, "menu_language": 6}, shots_every=300, versions=("jp",))
    # Paper Mario 64's cards (the tester's ROM linked): each stands on the stage as its own sprite, its card's
    # picture is the sprite, its detail words the ROM's Tattle (skipped with no $PAPERCUT_PM64_ROM)
    pm = dict(BASE_ENV)
    pm.update({"TTYD_MODERUN_DUEL": "1", "TTYD_RESULTS_HOLD": "300", "TTYD_CARDS_AUTO": "1",
               "TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": "1",
               "TTYD_CARDS_DECK": ",".join(str(0x200 + i) for i in range(8))})
    inp = ["wait 240", "shot clip_start"]
    for i in range(12):
        inp += ["wait 240", "shot %02d_duel" % i]
    inp += ["wait 2400", "shot clip_end", "end"]
    write("cards2_pm64_look", {
        "desc": "Tattle cards 2.0 with Paper Mario 64's cards (the tester's ROM linked; the player's deck the first "
                "eight, TTYD_CARDS_DECK): each stands on the stage as its PM64 sprite at PM64's size beside Mario "
                "(not a Goomba), its card's picture is the sprite, the detail box's words the ROM's Tattle; 16:9, "
                "the computer on both sides",
        "groups": ["cards2", "cards2_look", "pm64"], "versions": ["us"], "new": True, "env": pm,
        "settings": dict(BASE_SETTINGS, widescreen=1, window_w=1280, window_h=720, pm64_met_all=1),
        "input": inp, "expect_shots": ["00_duel", "01_duel", "02_duel", "03_duel"], "shots_partial": True,
        "log_must": ["\\[cards2\\] TTYD_CARDS_DECK: [1-8] cards", "\\[cards2\\] left on stage: PM64 ",
                     "\\[pm64\\] tattle card: kind \\d+ drawn as sprite"],
        "log_must_not": NO_FAULT, "timeout": 700})
    ui_rows()
    # (cards_stage has no switch since settings merge 5 (switchless.py): what a player turns off is Classic duels,
    # inside Tattle cards, which keeps the old duel)
    off = dict(BASE_ENV)
    off.pop("TTYD_LABS")  # (the house's)
    off["TTYD_MODERUN_DUEL"] = "0"
    write("cards2_off", {
        "desc": "Tattle cards 2.0 with Classic duels on (Tattle cards' own part a player can turn on; the stage has "
                "no switch of its own): a Westside duel is the old one, in its window in the field, and nothing "
                "goes to the stage",
        "groups": ["cards2"], "versions": ["us"], "new": True, "env": off,
        "settings": dict(BASE_SETTINGS, **switchless("cards_stage")["off"]),
        "input": ["wait 900", "shot 01_old_duel", "end"], "expect_shots": ["01_old_duel"],
        "log_must": ["\\[cards\\] duel against Westside rookie"], "log_must_not": ["\\[cards2\\]"], "timeout": 300})
    if scenario_write.checking():
        return scenario_write.finish_check("gen_cards2_scenarios")
    print("written")
    return 0


if __name__ == "__main__":
    sys.exit(main())
