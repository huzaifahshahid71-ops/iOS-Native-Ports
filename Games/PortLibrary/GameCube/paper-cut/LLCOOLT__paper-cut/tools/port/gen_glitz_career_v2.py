"""The Glitz Pit career v2 (Lab glitz_career; port/include/port/glitz_career.h): its scenarios
(tests/port/testpass/gc2_*.json, group glitz_career_v2). A career from the real entry point (Start > Modes >
Battles > New career) through the style pick, three matches (the next in line, a step-up, the next again), a
free turn each (training, a sponsor deal), the career record, Retire, the summary and the results screen, by a
controller, the keyboard and touch on a phone; the mouse through the Start menu's talk rows and clicks on the
selects; the looks in every language and at 4:3, 16:9, 21:9 and a phone; a clip for the review GIF; and a
quick run on the test hooks. usage: python tools/port/gen_glitz_career_v2.py [--check] [OUT_DIR]
(--check: write nothing, exit 1 if a file differs)"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_labs_a as L  # noqa: E402  (its device helpers: D, press, start, to_modes, confirm, close)
import scenario_write  # noqa: E402

ARGS = [a for a in sys.argv[1:] if a != "--check"]
OUT = ARGS[0] if ARGS else os.path.join(HERE, "..", "..", "tests", "port", "testpass")
GROUP = "glitz_career_v2"
ROW = "Modes/Battles/New career"
CHOICES = ",".join(f"{t}:p" for t in ("pc_gc_style", "pc_gc_offers", "pc_gc_menu", "pc_gc_train", "pc_gc_deals",
                                      "pc_gc_leave_menu", "pc_gc_yesno"))
SET = dict(L.SET)


def env(extra=None):
    e = dict(L.FIELD, **L.FIGHT, TTYD_LABS="glitz_career,playbill", TTYD_AUTO_TEXT="1", TTYD_AUTO_TEXT_DELAY="60", TTYD_AUTO_BATTLE_HOLD="120",
             TTYD_PAUSE_ROW=ROW, TTYD_AUTO_CHOICE=CHOICES, TTYD_GLITZ_CAREER_SEED="12345", TTYD_GLITZ_CAREER_RULE="-1", TTYD_EXIT_FRAMES=90000)
    e.update(extra or {})
    return e


MUST = [
    r"\[glitz-career\] new career from gor_01: step 0",
    r"\[glitz-career\] style 0: HP 25, FP 10, BP 9",
    r"\[glitz-career\] in the locker room \(minors\): step 0, rank 21",
    r"\[glitz-career\] match offered: step 0, kind 0",
    r"\[glitz-career\] picked offer 0 \(kind 0, target 0\)",
    r"\[glitz-career\] match over: result \d",
    r"\[glitz-career\] trained 0: HP 30",
    r"\[glitz-career\] card: step \d+",
    r"\[glitz-career\] picked offer 1 \(kind 1, target \d+\)",
    r"\[glitz-career\] deal signed: goal \d, \d+ coins",
    r"\[glitz-career\] career over \(retired\)",
    r"\[glitz-career\] sent home: \d+ coins",
    r"\[glitz-career\] results screen: ",
    r"\[results\] shown: glitz_career",
    r"\[results\] closed: leave",
    r"\[playbill\] \+\d+ tickets \(career, rank Understudy\)",
    r"\[playbill\] \+\d+ tickets \(career, played ",
    r"\[glitz-career\] back at .* in gor_01",
]
NOT = [r"\[glitz-career\] (test (start|continue) refused|in the ring with no career|no battle)", r"\[flows\] (FAIL|STUCK)"]


def talk(dev, npc, shot):
    """walk up to npc, A: the talk to its select"""
    if dev == "mouse":
        row = "Modes/Battles/Talk to Grubba" if npc == "pc_gc_grubba" else "Modes/Battles/Talk to Jolene"
        return (L.to_modes("mouse") + [L.row_click(row), "dev wait 30", L.row_click(row), "dev wait 30"] +
                L.close("mouse") + ["dev until choice 1200", "dev wait 30", f"shot {shot}"])
    return ["dev until control 1800", "dev wait 20", f"walk_to npc {npc} 600", "dev wait 10", f"dev {L.D(dev, 'a')}",
            "dev until choice 1200", "dev wait 30", f"shot {shot}"]


def pick(dev, downs, rows=2):
    """a select's row: down that many times, then A (the mouse: flows' choice:N, the talk's choice row N where
    msgdrv draws it; a click on another row moves the cursor there, a click on the selected row takes it).
    rows: the list's length (kept for the callers; the devices don't need it)"""
    if dev == "mouse":
        clicks = [f"dev click choice:{downs}", "dev wait 20"]
        return (clicks * 2 if downs > 0 else clicks) + ["dev wait 10"]
    return L.press(dev, "down", 10) * downs + L.press(dev, "a")


def fight(shot_match, shot_news):
    # (the match's still at Mario's first command menu, as the Pit's: 500 frames in it was caught on a wide shot
    # of the stage at times, its far walls past a 16:9 picture's edges, 11 black at each side, r66_adfix20 17_match)
    return ["dev until battle 3000", "wait_command mario 4000", "wait 20", f"shot {shot_match}",
            "dev until map=tou_k1 40000",
            "dev wait 150", f"shot {shot_news}"]


def career(dev, look=False):
    inp = ["dev wait 240", "goto -170 0 160", "wait 10", "shot clip_start"] + L.start(dev if dev != "mouse" else "pad")
    new = L.confirm(dev, ROW if dev == "mouse" else None)
    if dev == "mouse":
        new[1] = "dev wait 250"  # (the second New career click after the first's confirm ask is up)
    inp += L.to_modes(dev) + ["shot 01_page"] + new
    inp += ["dev until map=tou_k1 3000", "dev until choice 2400", "dev wait 30", "shot 02_style"] + pick(dev, 1, 3)
    inp += ["dev until control 1800", "dev wait 40", "shot 03_locker"]
    # match 1: the next in line
    inp += talk(dev, "pc_gc_grubba", "04_offers") + pick(dev, 0, 2) + fight("05_match", "06_news")
    # the free turn: training, HP
    inp += talk(dev, "pc_gc_jolene", "07_free_turn") + pick(dev, 0, 7)
    inp += ["dev until choice 900", "dev wait 20", "shot 08_train"] + pick(dev, 0, 4) + ["dev wait 90", "shot clip_end"]
    # the career record (the menu with no free turn: Rest, Shop, Career record...)
    # (each still once its page is all typed: German's longer second page was shot mid-typing, "Bil", r62_gc2
    # gc2_look_de_43; the pages are turned by the run's TTYD_AUTO_TEXT)
    inp += talk(dev, "pc_gc_jolene", "09_menu") + pick(dev, 2, 6) + [
        "dev wait 20", "dev until message typed 900", "dev wait 6", "shot 10_card",
        "dev until message typing 900", "dev until message typed 900", "dev wait 6", "shot 10b_card"]
    # match 2: the step-up
    inp += talk(dev, "pc_gc_grubba", "11_offers") + pick(dev, 1, 3) + fight("12_match", "13_news")
    # the free turn: a sponsor deal
    inp += talk(dev, "pc_gc_jolene", "14_free_turn") + pick(dev, 1, 7)
    inp += ["dev until choice 900", "dev wait 20", "shot 15_deals"] + pick(dev, 0, 3)
    # match 3: the first offer
    inp += talk(dev, "pc_gc_grubba", "16_offers") + pick(dev, 0, 3) + fight("17_match", "18_news")
    # Leave or retire (the free turn's menu: its sixth row), Retire for good, Yes: the summary, the results
    inp += talk(dev, "pc_gc_jolene", "19_menu") + pick(dev, 5, 7)
    inp += ["dev until choice 900", "dev wait 20", "shot 20_leave"] + pick(dev, 1, 3)
    inp += ["dev until choice 900", "dev wait 20", "shot 21_retire_ask"] + pick(dev, 0, 2)
    inp += ["dev wait 80", "shot 22_summary", "dev until map=gor_01 6000", "dev wait 300", "shot 23_results"]
    # (the results screen takes its B once its curtain is up: pressed until it is closed)
    inp += ["dev back" if dev == "mouse" else f"dev {L.D(dev, 'b')}", "dev wait 90"] * 4
    inp += ["dev until control 1800", "dev wait 30", "shot 24_home"]
    return inp


def shots_of(inp):
    return [l.split()[1] for l in (inp or []) if l.startswith("shot ") and not l.split()[1].startswith("clip_")]


def write(name, desc, e, settings, inp, must, must_not=NOT, timeout=2400, clip=None, build=None, versions=("us",),
          group="play"):
    s = {"desc": desc, "groups": [GROUP, f"{GROUP}_{group}"], "versions": list(versions), "new": True}
    if build:
        s["build"] = build
    s.update({"env": e, "settings": settings, "input": inp + ["end"] if inp else None, "expect_shots": shots_of(inp),
              "log_must": must, "log_must_not": list(must_not), "timeout": timeout})
    if not inp:
        del s["input"]
        del s["expect_shots"]
    if clip:
        s["clip"] = clip
    if build == "touch":
        s["ui_shots"] = True  # (<name>_ui.png too: the phone's window with the touch overlay, r62's gc2_look_phone)
    scenario_write.write_json(os.path.join(OUT, name + ".json"), s)


def main():
    if "--check" in sys.argv:
        scenario_write.start_check()
    inp = career("pad")
    write("gc2_play_pad",
          "Glitz Pit career v2 by a controller: Start > Settings > Modes > New career, the style (Slugger), Grubba's "
          "offers (the next in line), the match, the Gazette; Jolene's free turn (Train, HP +5), the career record; the "
          "step-up; a sponsor deal; a third match; Leave or retire > Retire for good > Yes: the summary, back in "
          "Rogueport, the results screen (B), the savings in the file",
          env(), dict(SET, **L.SIZES["169"]), inp, MUST,
          # (from the locker room: from the start the GIF was 9 MB, r60; to the career record at 6 still 8.6 MB,
          # r62: now to the training's HP +5, a picture every 8 frames)
          clip={"from": "@03_locker", "to": "@clip_end", "step": 6, "frames": 30000, "window": "640x360",
                "feature": "Glitz Pit career v2 (Lab glitz_career): offers, free turns, the Gazette, retire",
                "shows": "The locker room -> Grubba's offers -> match -> the Gazette -> Jolene's free turn: "
                         "Train, HP +5"})
    write("gc2_play_keys", "Glitz Pit career v2 by the keyboard: the same career as gc2_play_pad",
          env(), dict(SET), career("key"), MUST, group="input")
    write("gc2_play_touch_portrait",
          "Glitz Pit career v2 on a phone held upright (the touch build, 1170x2532): the same career by the touch "
          "controls", env({"TTYD_TOUCH_DEVICE": L.PORTRAIT}), dict(SET), career("touch"), MUST, build="touch",
          group="input")
    write("gc2_play_mouse",
          "Glitz Pit career v2 by the mouse (4:3): in by right click, the Settings tab and New career; Grubba and Jolene "
          "talked to from the Start menu's Talk rows (the mouse doesn't walk); every select's row clicked (choice:N); the results "
          "screen closed by a right click",
          env({"TTYD_PAUSE_ROW": ROW + "|Modes/Battles/Talk to Grubba|Modes/Battles/Talk to Jolene"}),
          dict(SET, **L.SIZES["43"]), career("mouse"),
          MUST + [r"\[glitz-career\] talk to Grubba from the Start menu", r"\[glitz-career\] talk to Jolene from"],
          group="input")
    # looks: every language and size (ja on the JP release: its font has the career's Japanese)
    for name, lang, size, ver in (("en_169", 1, "169", "us"), ("de_43", 2, "43", "us"), ("fr_219", 3, "219", "us"),
                                  ("es_169", 4, "169", "us"), ("it_169", 5, "169", "us"), ("ja_169", 6, "169", "jp")):
        write(f"gc2_look_{name}", f"Glitz Pit career v2, looks: menu language {lang}, size {size}: every screen of "
              "gc2_play_pad", env(), dict(SET, menu_language=lang, **L.SIZES[size]), career("pad"),
              MUST[:4] + [r"\[glitz-career\] results screen: "], versions=(ver,), group="look")
    write("gc2_look_phone", "Glitz Pit career v2, looks on a phone held upright (the touch build)",
          env({"TTYD_TOUCH_DEVICE": L.PORTRAIT}), dict(SET), career("touch"), MUST[:4], build="touch", group="look")
    # the test hooks: three matches, Jolene's first row each time, retired, the results screen's Leave
    write("gc2_auto",
          "Glitz Pit career v2 on the test hooks: a new career, three matches (Grubba's first offer each), Jolene's "
          "first row between them (a paid rest, then Train), retired: the summary, the savings home, the results",
          env({"TTYD_PAUSE_ROW": None, "TTYD_AUTO_CHOICE": None, "TTYD_AUTO_TEXT_DELAY": None,
               "TTYD_GLITZ_CAREER_TEST": "300", "TTYD_GLITZ_CAREER_MATCHES": "3", "TTYD_GLITZ_CAREER_JOLENE": "1",
               "TTYD_GLITZ_CAREER_RETIRE": "1", "TTYD_GLITZ_CAREER_EXIT": "600", "TTYD_RESULTS_PICK": "leave",
               "TTYD_RESULTS_HOLD": "400", "TTYD_GLITZ_CAREER_SHOTS": "1"}),
          dict(SET), None,
          [r"\[glitz-career\] new career from gor_01: step 0", r"\[glitz-career\] style 1: HP 20, FP 15, BP 12",
           r"\[glitz-career\] rested: HP 20, FP 15, coins 40", r"\[glitz-career\] picked offer 0",
           r"\[glitz-career\] trained 0: HP 25", r"\[glitz-career\] test: retiring after 3 matches",
           r"\[glitz-career\] career over \(retired\): step [1-9]", r"\[glitz-career\] sent home: [1-9]\d* coins",
           r"\[results\] shown: glitz_career", r"\[results\] closed: leave", r"\[glitz-career\] test done",
           r"\[playbill\] \+\d+ tickets \(career, rank Understudy\)", r"\[playbill\] \+\d+ tickets \(career, played "],
          timeout=1800, group="auto")
    # started from the Glitz Pit's lobby (tou_02, where the Toad clerk offers it by conversation): one match, back
    # in the lobby after
    write("gc2_lobby",
          "Glitz Pit career v2 started in the Glitz Pit's lobby (tou_02, the clerk's room): a new career, one match, "
          "retired: back in the lobby, the savings home",
          env({"TTYD_MAP": "tou_02", "TTYD_PAUSE_ROW": None, "TTYD_AUTO_CHOICE": None, "TTYD_AUTO_TEXT_DELAY": None,
               "TTYD_GLITZ_CAREER_TEST": "300", "TTYD_GLITZ_CAREER_MATCHES": "1", "TTYD_GLITZ_CAREER_RETIRE": "1",
               "TTYD_GLITZ_CAREER_EXIT": "600", "TTYD_RESULTS_PICK": "leave", "TTYD_RESULTS_HOLD": "400"}),
          dict(SET), None,
          [r"\[glitz-career\] new career from tou_02: step 0", r"\[glitz-career\] picked offer 0",
           r"\[glitz-career\] career over \(retired\)", r"\[results\] shown: glitz_career",
           r"\[glitz-career\] back at .* in tou_02", r"\[glitz-career\] test done"],
          timeout=1500, group="auto")
    if scenario_write.checking():
        return scenario_write.finish_check("gen_glitz_career_v2")
    print("written")
    return 0


if __name__ == "__main__":
    sys.exit(main())
