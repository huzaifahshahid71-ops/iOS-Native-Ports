#!/usr/bin/env python3
"""The dead-end crawl (testpass group "dead"): every page and pop-up has a way back with every input a
player has. Each scenario enters a run of screens and leaves each one with a single way out, pressed until
the screen is gone, through the device flows (port/src/common/flows_pc.c: real devices' events, not the
input script's controller 1):

  b      the button labelled B on an Xbox controller (a virtual SDL controller: "dev pad 1 cancel", its right
         face button; never the game's B, which the bindings put on its X: the one back rule,
         port/include/port/menu_buttons.h)
  switch the button labelled B on a Switch Pro controller (its bottom face button)
  esc    the keyboard's Esc ("dev key esc")
  mouse  a right click ("back": the mouse's back in the game's menus)
  touch  the touch controls' B ("dev touch b", the touch build)

A screen counts as left when the flows' check holds after at most a few presses ("menu closed": the Start
menu and its port tabs, categories and pages; "page closed": the settings page; "editor closed": the touch
layout editor). A screen that stays is "[flows] FAIL" (testpass fails the run). The title's pages are checked
by their own log lines (title_menu_aurora.c, pause_online_aurora.c).

Kept fast: one game per way and family (about a dozen runs), the screens chained in it.

  crawl_gen.py            writes tests/port/testpass/dead_*.json (then: testpass.py run dead --run NAME)
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import write_json, write_text  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(os.path.dirname(os.path.dirname(HERE)), "tests", "port", "testpass")

FIELD = {"TTYD_MAP": "gor_01", "TTYD_STORY": "21", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1"}
SETTINGS = {"background_input": 1}
PRESSES = 6  # the most presses a screen may take to leave (a page four levels deep, a list in it)

FULL_PAGE = "Settings > Full settings page"

# the Start menu's screens: (name, steps after the menu opens, from its first tab; "right", "down" and "a" as
# the way's own device presses them)
# (a port tab by name, "tab:ID": right until the tabs' cursor is on it, then proved; a count of rights met another
# tab as the story's tabs came and went)
PAUSE = [
    ("the Start menu", []),
    # (the game's own tabs: Mario, Party, Items (its lists), Badges)
    ("the Mario tab", ["a"]),
    ("the Party tab", ["right", "a"]),
    ("the Items tab", ["right"] * 2 + ["a"]),
    ("the Items tab's list", ["right"] * 2 + ["a", "a"]),
    ("the Badges tab", ["right"] * 3 + ["a"]),
    ("the Journal tab", ["right"] * 4 + ["a"]),
    # (tab 6 is Modes from 0.6.0; the Wardrobe is a page over the Mario tab: "tab:wardrobe" is the Mario tab with
    # the Wardrobe asked for as its page opens, flows_pc.c's tab=wardrobe; B there is back on the Mario tab's page)
    ("the Modes tab", ["tab:modes", "a"]),
    ("the Wardrobe (over the Mario tab)", ["tab:wardrobe", "a"]),
    ("the Multiplayer tab", ["tab:online", "a"]),
    # (its rows: Brothers mode, Online..., Party..., Who's who..., Multiplayer settings...)
    ("Multiplayer > Multiplayer settings", ["tab:online", "a"] + ["down"] * 4 + ["a"]),
    ("the Settings tab's categories", ["tab:settings"] + ["a"]),
    # (0.6.0's Settings home: two columns of tabs, The game and This device, then a foot row. Its first tab,
    # Adventure; Extras, two down; Controls, the right column's fourth: three down, then right)
    ("Settings > Adventure", ["tab:settings"] + ["a", "a"]),
    ("Settings > Extras", ["tab:settings"] + ["a", "down", "down", "a", "a"]),
    ("Settings > Controls", ["tab:settings"] + ["a"] + ["down"] * 3 + ["right", "a"]),
    # (the foot row's "Full settings page...", under the left column's sixth tab: the full page over the menu)
    (FULL_PAGE, ["tab:settings"] + ["a"] + ["down"] * 6 + ["a"]),
]

# By touch, Paper Cut's pages (the Wardrobe, the Multiplayer page, the Settings tab) keep the touch controls, as in
# 0.5.1, and have Back buttons of their own besides: inside one a finger works the page's own Back buttons too.
# (name: (the way in, rows tapped by name for the stick and A inside the page; the page's own Back buttons
# tapped, one a level, out to the tabs, where the controls' B takes over)). A row by name is tapped twice: the
# first puts the cursor on it, the second is its A (a first on the cursor's row is A already; the second is let
# be). orow:Back on the Multiplayer page's front list is its Close: the whole menu.
TOUCH = {
    "the Wardrobe (over the Mario tab)": (["tab:wardrobe", "a"], ["wrow:Back"]),
    "the Multiplayer tab": (["tab:online", "a"], ["orow:Back"]),
    "Multiplayer > Multiplayer settings": (["tab:online", "a", "orow:Multiplayer_settings..."],
                                           ["row:Back", "orow:Back"]),
    "the Settings tab's categories": (["tab:settings", "a"], ["row:Back"]),
    "Settings > Adventure": (["tab:settings", "a", "row:Adventure"], ["row:Back"] * 2),
    "Settings > Extras": (["tab:settings", "a", "row:Extras"], ["row:Back"] * 2),
    "Settings > Controls": (["tab:settings", "a", "row:Controls"], ["row:Back"] * 2),
}


def press(way, key):
    """one press of key (a b start right down ...) on the way's device; the mouse's way moves with keys"""
    if way in PADS:
        return f"dev pad 1 {'confirm' if key == 'a' else key} 4"
    if way == "touch":
        return f"dev touch {key} 4" if key in ("a", "b", "start") else f"dev touch stick-{key} 4"
    return f"dev key {key} 4"


def nav_step(way, k):
    """a step of the way in: a press, or a port tab by name (tab:ID)"""
    if k.startswith("tab:"):
        tab = k[4:]
        return ([f"dev ifnot tab={tab} then {press(way, 'right')[4:]}", "dev wait 16"] * 10 +
                [f"dev expect tab={tab}", "dev wait 20"])
    if k.startswith(("row:", "orow:", "wrow:")):
        return [f"dev finger {k}", "dev wait 20"] * 2  # (a row by name, by touch: TOUCH)
    return [press(way, k), "dev wait 20"]


def out(way):
    """the way out, once (east: the controller's own back on Paper Cut's ImGui pages, an Xbox pad's B; b: the
    game's B as the port maps it, for the game-drawn pages)"""
    return {"b": "dev pad 1 cancel 4", "switch": "dev pad 1 cancel 4", "east": "dev pad 1 east 4",
            "esc": "dev key esc 4", "touch": "dev touch b 4", "mouse": "dev back"}[way]


# the ways that are a virtual controller: its kind
PADS = {"b": "xbox", "switch": "switch"}
NAMES = {"b": "an Xbox controller's B", "switch": "a Switch controller's B", "esc": "Esc", "mouse": "a right click",
         "touch": "the touch controls' B"}


def leave(way, check):
    """the way out until check holds (at most PRESSES), then checked"""
    steps = [out(way), "dev wait 30"]
    for _ in range(PRESSES - 1):
        steps += [f"dev ifnot {check} then {out(way)[4:]}", "dev wait 30"]
    return steps + [f"dev expect {check}"]


def base(desc, way, steps, log_must, build=None, env=None, timeout=300):
    s = {"desc": desc, "groups": ["dead"], "versions": ["us"], "backend": "offscreen",
         "env": dict(FIELD, **(env or {})), "settings": dict(SETTINGS),
         "input": steps + ["end"], "timeout": timeout, "log_must": log_must, "log_must_not": ["STUCK"]}
    if build:
        s["build"] = build
    return s


def pause_scenario(way):
    """the Start menu's screens, each entered and left with this way"""
    steps = ["dev watch 240", "dev wait 120"]
    if way in PADS:
        steps.insert(0, f"dev pad 1 attach {PADS[way]}")
    for name, nav in PAUSE:
        backs = []
        if way == "touch" and name == FULL_PAGE:
            continue  # (not by touch: the stick's six steps down are no finger's way to the foot row)
        if way == "touch" and name in TOUCH:
            nav, backs = TOUCH[name]
        steps += [f"dev state {name}", press(way, "start"), "dev until menu 120", "dev wait 30"]
        for k in nav:
            steps += nav_step(way if way != "mouse" else "esc", k)
        steps += ["dev wait 30"]
        if backs:
            # (the page's own Back, a level a tap, then the controls' B at the tabs until the menu is closed)
            for k in backs:
                steps += [f"dev finger {k}", "dev wait 30"]
            for _ in range(PRESSES):
                steps += [f"dev ifnot menu closed then {out(way)[4:]}", "dev wait 30"]
            steps += ["dev expect menu closed"]
        else:
            steps += leave(way, "menu closed")
        steps += ["dev wait 40"]
    alone = ("alone, and inside Paper Cut's pages (the controls still shown) their own Back buttons"
             if way == "touch" else "alone")
    return base(f"Dead ends: the Start menu, its game and port tabs, the Settings home and its tabs' pages, each left with {NAMES[way]} "
                f"{alone} (pressed until the menu is closed; tools/port/crawl_gen.py)", way, steps,
                [r"^\[flows\] ok: menu closed"] + ([
                    r"^\[wardrobe\] the page's Back button", r"^\[settings\] the tab's Back button",
                    r"^\[online\] the Multiplayer page closed by its Close button"] if way == "touch" else []),
                build="touch" if way == "touch" else None)


def start_scenario(way, full_page=False):
    """the Start menu's screens, each closed by one Start (a controller's, or the keyboard's Start key), as the
    game's own tabs always were: Paper Cut's tabs and pages too. full_page: the full settings page opened from
    the Settings home's foot row alone, a row of its own (dead_start_fullpage_*: Start there left the menu up
    when the regroup landed, so the other screens' row does not hang on it)"""
    pad = way.endswith("pad")
    steps = ["dev watch 240", "dev wait 120"]
    if pad:
        steps.insert(0, "dev pad 1 attach xbox")
    for name, nav in PAUSE:
        if (name == FULL_PAGE) != full_page:
            continue
        start = "dev pad 1 start 4" if pad else "dev key start 4"
        steps += [f"dev state {name}", start, "dev until menu 120", "dev wait 30"]
        for k in nav:
            steps += nav_step("b" if pad else "esc", k)
        steps += ["dev wait 30", start, "dev wait 40", "dev expect menu closed", "dev ifnot menu closed then key esc 4",
                  "dev wait 30", "dev ifnot menu closed then key esc 4", "dev wait 30",
                  "dev ifnot menu closed then key esc 4", "dev wait 30", "dev ifnot menu closed then key esc 4",
                  "dev wait 40"]
    where = ("the full settings page opened from the Settings home's foot row (Full settings page...)" if full_page
             else "each of its game and port tabs, the Settings home and its tabs' pages")
    return base(f"Start closes the Start menu at once from {where}, "
                f"{'a controller' if pad else 'the keyboard'}'s Start (tools/port/crawl_gen.py)", way, steps,
                [r"^\[flows\] ok: menu closed"])


def page_scenario(way):
    """the settings page (F1): opened and left"""
    steps = ["dev wait 120"]
    if way == "b":
        steps.insert(0, "dev pad 1 attach")
    steps += ["dev key f1 4", "dev wait 40", "dev expect page open"] + leave("east" if way == "b" else way,
                                                                               "page closed")
    return base(f"Dead ends: the settings page (F1) left with {'a controller' if way == 'b' else 'Esc'}'s back",
                way, steps, [r"^\[flows\] ok: page open", r"^\[flows\] ok: page closed"])


def editor_scenario(way):
    """the touch layout editor, no touch: opened ($TTYD_TOUCH_EDIT) and left with a key or a controller's button
    (b and esc: Cancel; start: Done). The editor holds the game, so the device flows' frames stop: the open and
    the press go by drawn frame ($TTYD_TOUCH_EDIT_DO), the editor's own log says it closed"""
    press_ = {"b": "pad=b", "esc": "key=esc", "start": "pad=start"}[way]
    how = "saved" if way == "start" else "cancelled"
    word = {"b": "a controller's B (Cancel)", "esc": "Esc (Cancel)", "start": "a controller's Start (Done)"}[way]
    s = base(f"Dead ends: the touch layout editor left with {word}, no touch", way, ["wait 900"],
             [r"\[touch\] layout editor open", rf"\[touch\] test: {press_}", rf"\[touch\] layout editor closed \({how}\)"],
             build="touch", env={"TTYD_TOUCH_DEVICE": "1920x1080@370", "TTYD_TOUCH_EDIT": "400",
                                 "TTYD_TOUCH_EDIT_DO": f"480:{press_}"})
    return s


def title_scenario(way):
    """the title's Multiplayer pages (TTYD_OPEN_MULTIPLAYER), Online... open, left to the title's buttons"""
    # (Online... is the second row: under Brothers mode)
    steps = ["wait_seq 1 2000", "wait 420", "press down", "wait 20", "press a", "wait 60"]
    if way == "mouse":
        steps += ["back", "wait 30"] * 6
    else:
        steps += ["dev touch b 4", "dev wait 30"] * 6
    s = base(f"Dead ends: the title's Multiplayer pages left with {'a right click' if way == 'mouse' else 'the touch controls B'}"
             " (B and Esc: mp_pages_back_b, mp_pages_back_esc)", way, steps,
             [r"^\[title\] the Multiplayer page at once", r"^\[online\] page: front",
              r"^\[title\] the pages closed: back to the title's buttons"],
             build="touch" if way == "touch" else None)
    s["env"] = {"TTYD_OPEN_MULTIPLAYER": 1, "TTYD_TITLE_MENU": 1}
    if way == "touch":
        s["env"]["TTYD_TOUCH_DEVICE"] = "1920x1080@370"
    return s


def choice_scenario(way):
    """a talk's choice (the Rogueport inn's: stay the night?), read up to and left with this way: its cancel"""
    steps = ["dev wait 60"]
    if way in PADS:
        steps.insert(0, f"dev pad 1 attach {PADS[way]}")
    nxt = press(way, "a") if way != "mouse" else "dev key a 4"
    steps += ["dev state the inn's choice", f"dev mash {nxt[4:-2]} choice 900", "dev wait 20",
              "dev expect choice open"] + leave(way, "choice closed")
    s = base(f"Dead ends: a talk's choice (the Rogueport inn's) left with {NAMES[way]}: its cancel", way, steps,
             [r"^\[flows\] ok: choice open", r"^\[flows\] ok: choice closed"],
             env={"TTYD_STORY": "380", "TTYD_STORY_KICK": "talk:kinopio_house_talk_evt",
                  "TTYD_STORY_KICK_AFTER": "60"})
    del s["env"]["TTYD_AUTO_TEXT"]
    return s


def scenarios():
    yield from ((f"dead_pause_{w}", pause_scenario(w)) for w in ("b", "switch", "esc", "mouse", "touch"))
    yield from ((f"dead_choice_{w}", choice_scenario(w)) for w in ("b", "esc", "mouse"))
    yield from ((f"dead_start_{w}", start_scenario(w)) for w in ("pad", "key"))
    yield from ((f"dead_start_fullpage_{w}", start_scenario(w, full_page=True)) for w in ("pad", "key"))
    yield from ((f"dead_page_{w}", page_scenario(w)) for w in ("b", "esc"))
    yield from ((f"dead_editor_{w}", editor_scenario(w)) for w in ("b", "esc", "start"))
    yield from ((f"dead_title_{w}", title_scenario(w)) for w in ("mouse", "touch"))


def main():
    os.makedirs(OUT, exist_ok=True)
    names = {name + ".json" for name, _ in scenarios()}
    for f in os.listdir(OUT):
        # (its own families only: dead_rowf.json and the like are written by hand)
        if f.startswith(("dead_pause_", "dead_page_", "dead_editor_", "dead_title_", "dead_choice_", "dead_start_")) \
                and f not in names:
            os.remove(os.path.join(OUT, f))
    n = 0
    for name, s in scenarios():
        write_json(os.path.join(OUT, name + ".json"), s, ascii_only=True)
        n += 1
    print(f"{n} scenarios in {OUT}")


if __name__ == "__main__":
    main()
