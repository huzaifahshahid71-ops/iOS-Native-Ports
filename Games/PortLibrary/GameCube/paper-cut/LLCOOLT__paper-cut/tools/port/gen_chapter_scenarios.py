#!/usr/bin/env python3
"""Writes Chapter select's test pass scenarios (tests/port/testpass/moderun_chapter*.json, chapters2_*.json) and
the input scripts that play a chapter to its real end (tests/port/testpass/moderun/chapter<N>_<how>.txt).

A chapter played to its end needs a player: the story hooks (auto text, auto battle, god mode) push scripts
along but never walk Mario, so a replay stood still in its first room (moderun_chapter, which waited at hei_00's
Shadow of Hooktail). The full run's segments (tests/port/full_run, tools/port/full_run.py) walk the whole
story with real inputs, so a chapter's segments, chained, are its player: each from the story step the one
before ends on, the first from the replay's own start (the end of the chapter before, the partners the story
had: chapters_aurora.c's kEnd and kPartyAtStart). A segment whose '#start' asks for more than the story gives
(items=, flags=, gsw=, level=: a kit the chain doesn't make) can't be chained blind: that chapter is reported,
not written. The chain is cut at the line that reaches the chapter's end (its story step): the replay ends there
and Mario goes back to the room it started from. Each segment's '#env' hooks are merged (choices joined, the
largest god power).

Every scenario starts the replay from the real entry: the Start menu > Settings tab > Modes > After the story >
Chapter N, by controller, keyboard, mouse or touch.

usage: gen_chapter_scenarios.py [--check]   (--check: exit 1 if a written file is out of date)
"""
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import keep_start  # noqa: E402

ROOT =os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SEG = os.path.join(ROOT, "tests", "port", "full_run")
OUT = os.path.join(ROOT, "tests", "port", "testpass")
INPUTS = os.path.join(OUT, "moderun")

# chapters_aurora.c's kEnd: the story at each chapter's end (0: the prologue's), and the partners at its start
END = [22, 70, 126, 177, 229, 281, 351, 381, 402]
PARTY_AT_START = {1: {1}, 2: {1, 2}, 3: {1, 2, 5}, 4: {1, 2, 5, 4}, 5: {1, 2, 5, 4, 3}}
LANGS = [(1, "en"), (2, "de"), (3, "fr"), (4, "es"), (5, "it"), (6, "ja")]
FILE_KEEP = []  # (path, text) written


def segments():
    out = []
    for p in sorted(glob.glob(os.path.join(SEG, "[0-9][0-9]*_*.txt"))):
        with open(p, encoding="utf-8") as f:
            lines = f.read().splitlines()
        start = {}
        env = {}
        for line in lines:
            m = re.match(r"#(start|env)\s+(.*)$", line.strip())
            if m:
                for kv in m.group(2).split():
                    k, _, v = kv.partition("=")
                    (start if m.group(1) == "start" else env)[k] = v
        if "story" not in start:
            continue
        out.append({"name": os.path.basename(p)[:-4], "start": start, "env": env, "lines": lines,
                    "story": int(start["story"])})
    return out


def chain(chapter):
    """(script lines, env) playing chapter from its first room to its end, or (None, why)"""
    lo, hi = END[chapter - 1], END[chapter]
    segs = [s for s in segments() if lo <= s["story"] < hi or (s["story"] < hi and s is None)]
    # the segments in story order, from the one at the chapter's start (each segment's start follows the last's end)
    segs = sorted([s for s in segs if lo <= s["story"] < hi], key=lambda s: (s["story"], s["name"]))
    if not segs or segs[0]["story"] > lo + 1:
        return None, f"no segment starts at story {lo}"
    lines, env, extra = [], {}, []
    for s in segs:
        st = s["start"]
        for k in ("items", "flags", "gsw", "level", "hp", "fp", "coins", "badges"):
            if k in st:
                extra.append(f"{s['name']}: {k}=")
        party = st.get("party", "")
        if party not in ("0", "") and chapter in PARTY_AT_START and s is segs[0]:
            have = {int(p) for p in party.split(",")}
            if not have <= PARTY_AT_START[chapter]:
                extra.append(f"{s['name']}: party {party}")
        for k, v in s["env"].items():
            if k == "TTYD_AUTO_CHOICE":
                parts = [p for p in env.get(k, "").split(",") if p] + [p for p in v.split(",") if p]
                env[k] = ",".join(dict.fromkeys(parts))
            elif k == "TTYD_GOD_POWER":
                env[k] = str(max(int(env.get(k, "0")), int(v)))
            else:
                env[k] = v
        lines.append(f"# --- {s['name']} (from story {s['story']}) ---")
        for line in s["lines"]:
            t = line.strip()
            if t.startswith("#") or t in ("save", "end") or not t:
                continue
            if s["name"] == "21_first_star" and re.match(r"walk_to w_bero 1800\s+# hei_01", t):
                # (nok_00, east to west along z 0: the bridge over the river. A wanderer standing on that line stops
                # the walk at x 170; the walk's way round it goes 70 north and on straight west, over the bank at
                # x -50 into the river (chapters2_end_file after Chapter select's 40 minutes: Mario at -55 -167
                # -78, "not reached"; the game is as it was: the same walk from the same save crosses). A waypoint
                # at the bridge's east end puts him back on its line after any way round)
                lines.append("# (the bridge's east end: back on its line after a way round, gen_chapter_scenarios.py)")
                lines.append("walk_to -20 0 900")
            lines.append(line)
            if s["name"] == "14_stairs" and re.match(r"walk_to e_bero 3000\s+# gon_04", t):
                # (gon_03.c senkaron_event: up to story STG1_11 the Dry Bones leader shoves Mario out to gon_01's
                # e_bero the first two times he makes for the east door (GSWF 1476-1478), the fight only on the
                # third; the full run's earlier steps happened to use them up, a chapter replay's need not
                # (r_b1117_2011_2_us chapters2_end_stage: gon_03's e_bero "reached (map gon_01)"). Back each
                # time and east again; passed over when he is already on gon_04). Back on gon_03 the second time the
                # walk east stopped against the leader (387 0 59, 3000 frames, ti5_rows5): his push-out is his talk
                # event, so A there (talk), then the controls back, then the door
                lines.append("# (the Dry Bones leader's push-outs, gen_chapter_scenarios.py: back from gon_01 each time)")
                for _ in range(3):
                    lines += ["on_map gon_01 press_until_control a 3000", "on_map gon_01 walk_to e_bero 3000",
                              "on_map gon_02 press_until_control a 3000", "on_map gon_02 walk_to e_bero 6000",
                              "on_map gon_03 press_until_control a 3000", "on_map gon_03 walk_to e_bero 900",
                              "on_map gon_03 press a", "on_map gon_03 wait 120",
                              "on_map gon_03 press_until_control a 3000", "on_map gon_03 walk_to e_bero 900"]
            if s is segs[-1] and re.search(r"\b(press_until_story a|story) %d\b" % hi, t):
                break
            if s is segs[-1] and re.search(r"\(%d[,)]" % hi, line):  # (a walk whose comment names the end step)
                break
    if extra:
        return None, "segments need a kit the chain doesn't make: " + ", ".join(extra)
    import full_run  # (beside this file) the story's own answers too: a card player's "Just talk"
    return lines, full_run.with_story_choices(env)


# --- the entries: Start menu > Settings > Modes > After the story > Chapter N (TTYD_PAUSE_ROW puts the cursor there)

def to_settings(dev):
    if dev == "pad":
        out = ["dev pad 1 attach", "dev wait 30", "dev pad 1 start 4"]
        step = "pad 1 right 4"
    elif dev == "keys":
        out = ["dev key start 4"]
        step = "key right 4"
    elif dev == "touch":
        out = ["dev touch start 4"]
        step = "touch stick-right 4"
    else:  # mouse: a right click opens the menu, the tab by its picture
        return ["dev until control 1800", "dev wait 60", "dev click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30",
                "dev ifnot menu open then click 0.5 0.62 right", "dev wait 30", "dev until menu 120", "dev wait 40",
                "dev click tab:settings", "dev wait 90", "dev click tab:settings", "dev wait 90",
                "dev expect page=settings"]
    out += ["dev until menu 120", "dev wait 40"]
    for _ in range(10):
        out += [f"dev ifnot tab=settings then {step}", "dev wait 16"]
    a = {"pad": "dev pad 1 a 4", "keys": "dev key a 4", "touch": "dev touch a 4"}[dev]
    out += ["dev expect tab=settings", a, "dev wait 90", "dev expect page=settings"]
    return out


def press(dev, what):
    """a button by the device: a, b, l, r, up, down, left, right"""
    if dev == "pad":
        return f"dev pad 1 {'cancel' if what == 'b' else what} 4"
    if dev == "keys":
        return f"dev key {'esc' if what == 'b' else what} 4"
    if dev == "touch":
        return f"dev touch {what if what in ('a', 'b') else 'stick-' + what} 4"
    raise ValueError(dev)


def open_page(dev, chapter):
    """from the Settings tab's page: Chapter N's row (the cursor is on it) opened: the Playbill"""
    if dev == "mouse":
        return [f"dev click row:Chapter_{chapter}", "dev wait 20", f"dev click row:Chapter_{chapter}", "dev wait 60"]
    return [press(dev, "a"), "dev wait 60"]


def base(desc, groups, labs, env=None, settings=None):
    s = {"desc": desc, "groups": groups, "versions": ["us"], "new": True,
         "settings": {"background_input": 1, "achievements": 1, "skip_scenes": 1, "skip_any_scene": 1,
                      "battle_speed": 2},
         "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_ACHIEVEMENT_FILE": "1", "TTYD_AUTO_TEXT": "1",
                 "TTYD_MODERUN": "1", "TTYD_PAUSE_ROW": "Modes/Story/Chapter 1"}}
    if labs:
        s["env"]["TTYD_LABS"] = "chapters2"
    s["env"].update(env or {})
    s["settings"].update(settings or {})
    return s


def end_run(chapter, how):
    """chapter to its real end from the Start menu by controller; how: v1 (the Lab off), file or stage (the
    Playbill's kits)"""
    lines, env = chain(chapter)
    if lines is None:
        print(f"chapter {chapter}: not chained ({env})")
        return None
    entry = ["dev wait 240", "goto -170 0 160", "wait 10", "shot clip_start"] + to_settings("pad")
    if how == "v1":
        entry += ["dev pad 1 a 4", "dev wait 20", "dev pad 1 a 4"]  # (v1's row: A, then A again to confirm)
    else:
        entry += open_page("pad", chapter) + ["shot 01_playbill"]
        if how == "stage":
            entry += ["dev pad 1 up 4", "dev wait 10", "dev pad 1 a 4", "dev wait 10", "shot 02_stage_kit",
                      "dev pad 1 down 4", "dev wait 10"]
        entry += ["dev pad 1 a 4"]
    entry += ["dev wait 300", f"press_until_map a hei_00 4000" if chapter == 1 else "dev wait 600",
              "wait 120"]
    script = [f"# Chapter select: chapter {chapter} to its real end ({how}), from the Start menu by controller;",
              "# written by tools/port/gen_chapter_scenarios.py from the full run's segments: do not edit"]
    # (no still after the chapter's end: $TTYD_MODERUN_EXIT ends the game 60 frames after "[moderun] done", while
    # the chain's last steps still play on in gor_01, so "shot 09_back" never came, ti5_rows4; the log's
    # "control back" and "check after" lines are the end's proof)
    script += entry + lines + ["wait 1200", "where", "wait 600", "end"]
    name = f"chapter{chapter}_{how}.txt"
    FILE_KEEP.append((os.path.join(INPUTS, name), "\n".join(script) + "\n"))
    hooks = {"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": 200, "TTYD_GOD": "1", "TTYD_GOD_POWER": "10",
             "TTYD_STORY_WATCH": "120", "TTYD_MODERUN_EXIT": "60", "TTYD_EXIT_FRAMES": 400000,
             "TTYD_RESULTS_PICK": "leave"}
    hooks.update({k: v for k, v in env.items() if k != "TTYD_GOD_POWER"})
    if how != "stage" and chapter == 1:
        # (the file's own Mario is the map warp's story-405 file, and a warp sets the story, not the pouch: no
        # curses, so 12_castle_letter's "press y" on gon_01's plane panel (a_hi) did nothing and the run fell out
        # of step on gon_00 (r_b1117_2011_2_us chapters2_end_file). A finished file has the Plane Curse (story 15),
        # which chapter 1's segments use; the Paper Curse comes from the castle's chest in the run itself). Its
        # flags alike: the prologue's blue switch in tik_04 (GSWF_TIK04_SWITCH_PRESSED 1335, story 14) makes the
        # stairs up to the plane panel; without it the way to tik_05 was a wall (a_dai_nise, ti5_rows1 frame 241112)
        hooks["TTYD_ITEMS"] = "4"
    if chapter == 1:
        # (the blue switch's flag on the Stage kit too: the kit is the pouch's (its curses the Plane's), but the
        # tik flags are the file's, kept by Chapter select as a finished file has them; the warp's file has
        # none, so tik_04's stairs never rose and the walk to tik_05 stopped at the wall (fin060b
        # chapters2_end_stage: Mario at -365 5 5, "press_until_map a tik_05" not reached)
        hooks["TTYD_GSWF"] = "1335"
    must = [rf"\[chapters\] chapter {chapter} again from gor_01",
            r"\[moderun\] Chapter select started",
            rf"\[chapters\] chapter {chapter} played to its end",
            r"\[moderun\] Chapter select over after",
            r"\[moderun\] control back after Chapter select: .*lending 0",
            r"\[moderun\] check after Chapter select: .*key items same, .*story same",
            r"\[moderun\] done"]
    must_not = [rf"\[chapters\] chapter {chapter} left", r"\[moderun\] control not back",
                r"Another mode is running", r"\[flows\] FAIL"]
    if how == "v1":
        desc = (f"Chapter select (by A, A) chapter {chapter} to its real end on a finished file, from the "
                "Start menu's Modes > After the story > Chapter 1 by controller (A, A to confirm), then played by "
                "the full run's chained segments (tools/port/gen_chapter_scenarios.py: the story hooks alone never "
                "walk Mario, which is why this stood still at hei_00 before): the story reaching the chapter's end, "
                "the kept story put back, Mario back in gor_01 with control, the file's partners, key items and "
                "story as they were")
        must.insert(3, r"\[achievement\] Once More, With Feeling$")
        # (a Spike Shield on the file, as a finished file has: this file's Mario now (the Playbill's kit), whose
        #  jumps, hammer and Goombella's Headbonk hei_05's two Bristles all counter; the auto-battler ran away and
        #  walked into them again for ever, fin060b moderun_chapter. The tower and pit_long rows wear it alike)
        # (every Lab on but the ones that change the run's way or Chapter select itself, as the row has had it)
        hooks["TTYD_LABS"] = "all,-pm64_integration,-badge_stall,-cards_stage,-paper_tower2,-progress_hub,-chapters2"
        hooks = dict(hooks, TTYD_BADGES="284")
        s = base(desc, ["moderun"], False, hooks)
        # (no must_not Playbill any more: chapters2 is a tag on Chapter select now, no switch of its own, so the
        #  first A opens the Playbill page and the second raises the curtain; fin060b moderun_chapter)
    else:
        kit = "Stage kit" if how == "stage" else "this file's Mario"
        desc = (f"Chapter select 2.0 (the Lab chapters2) chapter {chapter} to its real end on {kit}: the Start "
                "menu > Modes > After the story > Chapter 1 opens its playbill page (A)"
                + (", Kit turned to the Stage kit (up, A, down)" if how == "stage" else "")
                + ", A raises the curtain; the full run's chained segments play it; at its end the records "
                "(<user>/chapter_records.txt), the stamps (curtain call, no Game Over"
                + (", Stage kit" if how == "stage" else "") + "), the shared results screen (Leave picked), "
                "the file's story put back" + (" and its whole pouch (the Stage kit's: stats same)"
                                              if how == "stage" else ""))
        must += [rf"\[chapters\] Playbill: chapter {chapter}, the curtain rises",
                 rf"\[chapters\] split 1 \(",
                 rf"\[chapters\] Playbill: chapter {chapter} played in \d+:\d\d:\d\d\.\d\d .*kit "
                 + ("stage" if how == "stage" else "file"),
                 r"\[results\]"]
        if how == "stage":
            must[5] = (r"\[moderun\] check after Chapter select: stats same, partners same, badges same, items "
                       r"same, key items same, coins (\d+) -> \1,.*story same")
        s = base(desc, ["chapters2"], True, hooks)
        s["expect_shots"] = ["01_playbill"]
    s["input"] = os.path.relpath(os.path.join(INPUTS, name), ROOT).replace(os.sep, "/")
    s["log_must"] = must
    s["log_must_not"] = must_not
    s["allow_failures"] = ["input", "stuck"]
    s["timeout"] = 7200  # (chapter 1 on the file's Mario played 6105 s on a loaded machine, ti5_rows4)
    if how == "file":
        s["clip"] = {"from": 900, "step": 6, "frames": 7200, "window": "640x480", "max_mb": 12,  # (11.6 MB)
                     "feature": f"Chapter select 2.0: chapter {chapter} to its end",
                     "shows": "the playbill page, the curtain rising on the chapter's title card, the clock and its "
                              "splits over the picture"}
    return s


def device_run(dev):
    """the Playbill by one device: open it, turn the pages both ways, the kit both ways, raise the curtain on
    chapter 2, see its title card and first room, leave from the menu"""
    s = base(f"Chapter select 2.0 by {dev}: the Start menu > Modes > After the story > Chapter 1 opens the playbill "
             "page; the next page and back, the Kit row turned to the Stage kit and back, the next chapter "
             "(chapter 2), the curtain raised: its title card and first room with the clock and kit over the "
             "picture; left from the menu ($TTYD_MODERUN_LEAVE): the file as it was",
             ["chapters2", "chapters2_input"], True,
             {"TTYD_MODERUN_LEAVE": "2400", "TTYD_EXIT_FRAMES": 12000, "TTYD_AUTO_BATTLE": "1", "TTYD_GOD": "1"})
    inp = ["dev wait 240", "goto -170 0 160", "wait 10", "shot clip_start"] + to_settings(dev)
    inp += open_page(dev, 1) + ["shot 01_playbill"]
    if dev == "mouse":
        inp += ["dev click prow:Next", "dev wait 20", "shot 02_next", "dev click prow:Previous", "dev wait 20",
                "dev click prow:Kit", "dev wait 10", "dev click prow:Kit", "dev wait 10", "shot 03_stage_kit",
                "dev click prow:Kit", "dev wait 10", "dev click prow:Next", "dev wait 20",
                "dev click prow:Start", "dev wait 10", "dev click prow:Start"]
    elif dev == "touch":
        inp += ["dev finger prow:Next", "dev wait 20", "shot 02_next", "dev finger prow:Previous", "dev wait 20",
                "dev finger prow:Kit", "dev wait 10", "dev finger prow:Kit", "dev wait 10", "shot 03_stage_kit",
                "dev finger prow:Kit", "dev wait 10", "dev finger prow:Next", "dev wait 20",
                "dev finger prow:Start", "dev wait 10", "dev finger prow:Start"]
    else:
        inp += [press(dev, "right"), "dev wait 20", "shot 02_next", press(dev, "left"), "dev wait 20",
                press(dev, "up"), "dev wait 10", press(dev, "a"), "dev wait 10", "shot 03_stage_kit",
                press(dev, "right"), "dev wait 10", press(dev, "down"), "dev wait 10",
                press(dev, "right"), "dev wait 20", press(dev, "a")]
    inp += ["dev wait 400", "shot 04_title_card", "dev until map=gor_01 4000", "dev until still 1200",
            "dev wait 300", "shot 05_field", "shot clip_end", "dev wait 1800", "dev until still 1200", "dev wait 240",
            "shot 06_back", "end"]
    # (chapter 2's story begins in Rogueport: its title card (sys_01) comes back to gor_01 at story 70, not to
    #  win_06 (r70_pauserow chapters2_touch waited there until the leave at 2400 frames); the leave's own return
    #  is proved by the log's "chapter 2 left")
    if dev == "touch":
        s["build"] = "touch"
        s["env"]["TTYD_TOUCH_DEVICE"] = "2532x1170@460,141,0,141,63"
    s["env"]["TTYD_RESULTS_PICK"] = "leave"  # (a results screen on the way out: Leave, as the end runs pick it)
    if dev == "mouse":
        s["settings"].update({"aspect_ratio": 1, "window_w": 960, "window_h": 720})
    s["input"] = inp
    s["expect_shots"] = ["01_playbill", "02_next", "03_stage_kit", "05_field"]
    s["log_must"] = [r"\[chapters\] Playbill: chapter 2, the curtain rises \(this file's Mario\)",
                     r"\[chapters\] chapter 2 again from gor_01 .*\(Playbill, this file's Mario\)",
                     r"\[chapters\] chapter 2 left",
                     r"\[moderun\] check after Chapter select: .*story same"]
    s["log_must_not"] = [r"\[flows\] FAIL", r"\[chapters\] chapter 1 again"]
    s["timeout"] = 600
    if dev == "pad":
        s["clip"] = {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 3600, "window": "640x480",
                     "feature": "Chapter select 2.0 (the playbill page)",
                     "shows": "Start menu > Modes > After the story > Chapter 1: the playbill, its pages, the kit, "
                              "the curtain on chapter 2"}
    return s


def look(name, settings, extra_env=None, build=None, ja=False):
    """the playbill page in the menu languages at one size; Japanese a JP row of its own (ja): a US or EU build
    puts menu_language 6 back to Auto (tr.cpp: its font has no Japanese letters), so it showed English"""
    s = base(f"Chapter select 2.0's playbill page at {name}, "
             + ("in Japanese (the JP release)" if ja else "in English, German, French, Spanish and Italian")
             + ": the chapter's name, the stamp card, the records, the splits and the rows fit and read",
             ["chapters2", "chapters2_look"], True, dict({"TTYD_EXIT_FRAMES": 6000}, **(extra_env or {})), settings)
    if ja:
        s["versions"] = ["jp"]
    inp = ["dev wait 240", "goto -170 0 160", "wait 10"] + to_settings("touch" if build else "pad")
    inp += open_page("touch" if build else "pad", 1)
    shots = []
    for lid, code in LANGS:
        if (code == "ja") != ja:
            continue
        inp += [f"setting menu_language {lid}", "dev wait 8", f"shot {code}_page"]
        shots.append(f"{code}_page")
    inp += [press("touch" if build else "pad", "right"), "dev wait 20", "shot ja_next" if ja else "shot it_next",  # (the next chapter in the last language, Italian)
            "end"]
    s["input"] = inp
    s["expect_shots"] = shots
    s["log_must_not"] = [r"\[flows\] FAIL"]
    s["timeout"] = 400
    if build:
        s["build"] = build
    return s


def main():
    scen = {}
    for how in ("v1", "file", "stage"):
        s = end_run(1, how)
        if s is not None:
            if how != "v1":  # (the story's end plays the curtain call: it ships off, TTYD_LABS=all no longer turns it on)
                s["env"]["TTYD_SET_lab_curtain_call"] = "1"
            scen["moderun_chapter" if how == "v1" else f"chapters2_end_{how}"] = s
    for dev in ("pad", "keys", "mouse", "touch"):
        scen[f"chapters2_{dev}"] = device_run(dev)
    scen["chapters2_look_43"] = look("4:3", {"aspect_ratio": 1, "window_w": 960, "window_h": 720})
    scen["chapters2_look_169"] = look("16:9", {"aspect_ratio": 2, "window_w": 1280, "window_h": 720})
    scen["chapters2_look_219"] = look("21:9", {"aspect_ratio": 4, "window_w": 1680, "window_h": 720})
    scen["chapters2_look_169_ja"] = look("16:9", {"aspect_ratio": 2, "window_w": 1280, "window_h": 720}, ja=True)
    scen["chapters2_look_phone"] = look("a phone (2532x1170, the touch controls on)", {},
                                        {"TTYD_TOUCH_DEVICE": "2532x1170@460,141,0,141,63"}, "touch")
    for c in range(2, 9):  # (which chapters chain today: reported)
        lines, why = chain(c)
        if lines is None:
            print(f"chapter {c}: not chained: {why}")
    stale = []
    for name, s in scen.items():
        path = os.path.join(OUT, name + ".json")
        # (a migrated row keeps its catalog start: scenario_write.keep_start)
        FILE_KEEP.append((path, json.dumps(keep_start(path, s), indent=1, ensure_ascii=False) + "\n"))
    for path, text in FILE_KEEP:
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            stale.append(os.path.relpath(path, ROOT))
            if "--check" not in sys.argv:
                os.makedirs(os.path.dirname(path), exist_ok=True)
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
    if "--check" in sys.argv and stale:
        sys.exit("gen_chapter_scenarios: out of date: " + ", ".join(stale))
    print(("out of date: " if "--check" in sys.argv else "wrote: ") + (", ".join(stale) or "nothing"))


if __name__ == "__main__":
    main()
