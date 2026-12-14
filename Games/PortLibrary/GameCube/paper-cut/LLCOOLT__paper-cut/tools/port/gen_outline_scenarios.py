#!/usr/bin/env python3
"""Write the Wardrobe outline scenarios (tests/port/testpass/cosmetic_outline_*.json).

One for each Play as pick and one for each partner: the outline in a colour far from the game's own, in the
field (from the front facing right and left, mid-turn, from behind both ways, a hammer swing), in the Start menu
and its Party page, and in a battle (the command menu, a jump, the partner's move, a hammer swing); each texture
with an ink line dumped as it was and is (TTYD_COSMETIC_DUMP), which tools/port/outline_check.py reads: the outline's
texels took the colour and no other texel changed. And their twin with every outline the game's own, where
nothing may be dumped at all and the captures are the game's own.

  gen_outline_scenarios.py            write them
  gen_outline_scenarios.py --check    fail if one is out of date
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import write_json, write_text  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "tests", "port", "testpass")

PICKS = ["mario", "luigi", "peach", "bowser"]
# (the pick's own outline slot)
PICK_SLOT = ["mario", "luigi", "peach", "bowser"]
PARTNERS = [("goombella", 1), ("koops", 2), ("bobbery", 3), ("yoshi", 4), ("flurrie", 5), ("vivian", 6), ("mowz", 7)]
COLOURS = {"blue": 6, "white": 5, "red": 1}
DUMP = r"\[cosmetics\] dump \S+ #\d+: \d+ texels whole, \d+ in part, \d+ spots, [1-9]\d* outline"

# The field: toward the camera is the front (the game shows the character from behind when walking away), so each
# pose is a short walk that way and a stop. Then a swing of the hammer (B), three frames of it.
FIELD = [
    "wait 120",
    "stick 80 -80 24",
    "wait 20",
    "shot front_right",
    "stick -90 0 5",
    "shot turning",
    "stick -80 -80 20",
    "wait 20",
    "shot front_left",
    "stick 80 80 24",
    "wait 20",
    "shot back_right",
    "stick -80 80 24",
    "wait 20",
    "shot back_left",
    "stick 80 -80 24",
    "wait 20",
    "press b",
    "wait 4",
    "shot hammer_a",
    "wait 5",
    "shot hammer_b",
    "wait 6",
    "shot hammer_c",
    "wait 50",
]
MENU = ["press start", "wait 90", "shot menu", "press_until_tab right 1 600", "wait 40", "shot party", "press start", "wait 60"]
# The battle: the command menu (a still), the first move of the menu as it comes up (a jump: A three times), the
# partner's first move, then the hammer (one down in the menu) on the second turn.
BATTLE = [
    "battle 8",
    "wait_command mario",
    "wait 20",
    "shot battle",
    "press a", "wait 40", "press a", "wait 40", "press a",
    "wait 45", "shot battle_jump_a", "wait 20", "shot battle_jump_b", "wait 20", "shot battle_jump_c",
    "wait_command partner 1200",
    "wait 20",
    # (the target cursor comes late, after the move's hint box, and an A before it is lost: two more A's 30
    # frames apart; once the target is taken they are early action-command presses, which do no harm)
    "press a", "wait 40", "press a", "wait 50", "press a", "wait 30", "press a", "wait 30", "press a",
    "wait 45", "shot battle_partner_a", "wait 25", "shot battle_partner_b", "wait 25", "shot battle_partner_c",
    "wait_command mario 2400",
    "wait 20",
    "stick 0 -100 4", "wait 30",
    "press a", "wait 40", "press a", "wait 50", "press a", "wait 30", "press a", "wait 30", "press a",
    "wait 40", "shot battle_hammer_a", "wait 20", "shot battle_hammer_b", "wait 20", "shot battle_hammer_c",
    "wait 60",
    "end",
]


def scenario(desc, settings, party, script, must, must_not=None):
    s = {
        "desc": desc,
        "groups": ["cosmetics", "outline"],
        "versions": ["us"],
        "new": True,
        "settings": dict(settings),
        "env": {
            "TTYD_MAP": "hei_03",
            "TTYD_STORY": "405",
            "TTYD_PARTY": party,
            "TTYD_GOD": 1,
            "TTYD_AUTO_TEXT": 1,
            "TTYD_COSMETIC_DUMP": "{out}",
            "TTYD_EXIT_FRAMES": 6000,
        },
        "input": script,
        "expect_shots": [line.split()[1] for line in script if line.startswith("shot ")],
        "log_must": must,
        "timeout": 420,
    }
    if must_not:
        s["log_must_not"] = must_not
    return s


def scenarios():
    out = {}
    everyone = ",".join(str(p) for _, p in PARTNERS)
    for pick, name in enumerate(PICKS):
        for colour in (["blue", "white", "red"] if pick == 0 else ["blue"]):
            settings = {"playable_luigi": pick, f"cosmetic_{PICK_SLOT[pick]}_outline": COLOURS[colour]}
            for partner, _ in PARTNERS:
                settings[f"cosmetic_{partner}_outline"] = COLOURS[colour]
            suffix = "" if colour == "blue" else "_" + colour
            out[f"cosmetic_outline_{name}{suffix}"] = scenario(
                f"Wardrobe outlines, {colour}, as {name.capitalize()} with every partner's too: the field (front "
                "and back, facing both ways, mid-turn, a hammer swing), the Start menu and its Party page, then a "
                "battle (the menu, a jump, the partner's move, a hammer swing); every texture with an ink line "
                "dumped as it was and is, its outline's texels counted",
                settings, everyone, FIELD + MENU + BATTLE, [DUMP])
    for k, (partner, party) in enumerate(PARTNERS):
        colour = ["white", "red", "blue"][k % 3]
        out[f"cosmetic_outline_partner_{partner}"] = scenario(
            f"Wardrobe outline, {colour}, on {partner.capitalize()} beside Mario in his own: the field, the Start "
            "menu and its Party page, then a battle; the partner's textures dumped as they were and are",
            {"playable_luigi": 0, f"cosmetic_{partner}_outline": COLOURS[colour]}, str(party),
            FIELD + MENU + BATTLE, [DUMP])
    # white on the rest too (Goombella, Yoshi and Ms. Mowz have theirs above: k % 3): the lines inside
    # must stay (outline_check.py's "no line inside is lost"), Yoshi's belly and eyes, Flurrie's pale body,
    # Goombella's lamp, Bobbery's hat, Vivian's gloves, Peach's gloves, Bowser's horns, Luigi's gloves
    for partner, party in PARTNERS:
        if f"cosmetic_outline_partner_{partner}" in out and \
                out[f"cosmetic_outline_partner_{partner}"]["settings"][f"cosmetic_{partner}_outline"] == COLOURS["white"]:
            # (and a far colour for those: every line, inside too, takes it)
            out[f"cosmetic_outline_partner_{partner}_blue"] = scenario(
                f"Wardrobe outline, blue, on {partner.capitalize()} beside Mario in his own: every ink line, the "
                "silhouette's and the lines inside, takes the blue; eyes and mouths keep the game's",
                {"playable_luigi": 0, f"cosmetic_{partner}_outline": COLOURS["blue"]}, str(party),
                FIELD + MENU + BATTLE, [DUMP])
            continue
        out[f"cosmetic_outline_partner_{partner}_white"] = scenario(
            f"Wardrobe outline, white, on {partner.capitalize()} beside Mario in his own: the lines inside the "
            "white or pale parts keep the game's ink, the silhouette's edge takes the white",
            {"playable_luigi": 0, f"cosmetic_{partner}_outline": COLOURS["white"]}, str(party),
            FIELD + MENU + BATTLE, [DUMP])
    for pick in (1, 2, 3):
        out[f"cosmetic_outline_{PICKS[pick]}_white"] = scenario(
            f"Wardrobe outline, white, as {PICKS[pick].capitalize()} alone: the lines inside the white parts "
            "(gloves, horns) keep the game's ink, the silhouette's edge takes the white",
            {"playable_luigi": pick, f"cosmetic_{PICK_SLOT[pick]}_outline": COLOURS["white"]}, "1",
            FIELD + MENU + BATTLE, [DUMP])
    # Auto (the outline's default) with parts recoloured: each stretch of the line takes the shade of the part it
    # borders (the tester's ask, 11-25): Mario's cap's line the green's, his overalls' the yellow's, Koops's shell's
    # the blue's and his hoodie's the orange's; the line by his skin and shoes keeps the game's ink. Each colour is
    # cosmetics.cpp's autoInk of the part's (as much darker than it as the game's line is than the part's own
    # colour), as the dump's "auto ink part <slot> <colour>" lines say
    auto = scenario(
        "Wardrobe outlines on Auto with parts recoloured (Mario: cap green, overalls yellow; Koops: shell blue, "
        "hoodie orange): each stretch of the line takes the shade of the part it borders, the cap's line from the "
        "cap, the overalls' from the overalls, Koops's shell's and hoodie's from theirs; the line by the skin and "
        "shoes keeps the game's ink. The field, the Start menu and its Party page, then a battle",
        {"playable_luigi": 0, "cosmetic_cap": 2, "cosmetic_overalls": 3, "cosmetic_mario_outline": 15,
         "cosmetic_koops_shell": 6, "cosmetic_koops_hoodie": 10, "cosmetic_koops_outline": 15}, "2",
        FIELD + MENU + BATTLE,
        [r"\[cosmetics\] dump a_a_mario_ #\d+: auto ink part 0 215325 [1-9]\d* texels",
         r"\[cosmetics\] dump a_a_mario_ #\d+: auto ink part 1 816E19 [1-9]\d* texels",
         r"\[cosmetics\] dump owner1 #\d+: auto ink part 6 212E73 [1-9]\d* texels",
         r"\[cosmetics\] dump owner1 #\d+: auto ink part 7 8C4706 [1-9]\d* texels"],
        [r"OSPanic"])
    auto["groups"] = ["cosmetics", "outline", "outline_auto"]
    out["cosmetic_outline_auto_parts"] = auto
    # the twin: every outline the game's own (the default) and no other colour chosen: nothing is recoloured, so
    # nothing is dumped, and its captures are the game's own (outline_check.py compares the others' with them)
    twin = scenario(
        "Wardrobe outlines left the game's own (their default): the same walk, menus and battle as "
        "cosmetic_outline_mario with no texture recoloured at all (nothing dumped); its captures are what the "
        "outline scenarios' are compared with",
        {"playable_luigi": 0}, everyone, FIELD + MENU + BATTLE, [r"\[shot\]|shot"], [r"\[cosmetics\] dump "])
    del twin["log_must"]
    out["cosmetic_outline_off"] = twin
    # the same twin for each other pick alone and for each partner alone (group "outline_sheet"): the "before"
    # pictures of a before/after sheet, in the same poses as cosmetic_outline_<pick>_white's and
    # cosmetic_outline_partner_<partner>'s
    for who, settings, party in ([(PICKS[p], {"playable_luigi": p}, "1") for p in (1, 2, 3)] +
                                 [("partner_" + partner, {"playable_luigi": 0}, str(party))
                                  for partner, party in PARTNERS]):
        s = scenario(f"Wardrobe outlines left the game's own, {who.replace('_', ' ')}: the walk, menus and battle "
                     "of the outline scenarios with nothing recoloured, for a before/after sheet",
                     settings, party, FIELD + MENU + BATTLE, [], [r"\[cosmetics\] dump "])
        del s["log_must"]
        s["groups"] = ["cosmetics", "outline_sheet"]
        out[f"cosmetic_outline_off_{who}"] = s
    # the Outline row by the other inputs (a controller's is the Wardrobe tours'): the keyboard opens the Start
    # menu's Wardrobe, goes down to Mario's Outline row and steps it; the mouse clicks the row (a click on the
    # selected row is the next colour); a finger taps it (the touch build)
    to_row = (["wait 200", "dev key start 4", "dev wait 60"] + ["dev ifnot tab=wardrobe then key right 4", "dev wait 16"] * 10 +
              ["dev expect tab=wardrobe", "dev wait 20"] +
              ["dev key a 4", "dev wait 40"] + ["dev key down 4", "dev wait 12"] * 3)
    for name, steps, what in (
            ("keys_mouse", ["dev key right 4", "dev wait 30", "shot keyboard", "dev click 0.6 0.445", "dev wait 20",
                            "dev click 0.6 0.445", "dev wait 30", "shot mouse"], "the keyboard, then the mouse"),
            ("touch", ["dev finger 0.6 0.445 4", "dev wait 20", "dev finger 0.6 0.445 4", "dev wait 30", "shot finger"],
             "a finger (the touch build)")):
        s = scenario(f"The Wardrobe's Outline row stepped by {what}: Mario's outline changes on the page's figure",
                     {"playable_luigi": 0}, everyone, to_row + steps + ["wait 20", "end"], [])
        s["env"]["TTYD_MAP"] = "gor_01"
        s["env"].pop("TTYD_COSMETIC_DUMP")
        del s["log_must"]
        s["log_must_not"] = [r"\[flows\] FAIL"]
        s["groups"] = ["cosmetics", "outline_input"]
        if name == "touch":
            s["build"] = "touch"
        out[f"cosmetic_outline_input_{name}"] = s
    # the Outline row's look (Experimental tag "outlines"): the Wardrobe page on Mario's
    # Outline row and one step of it, in en, de, fr, es, it (one run), in Japanese (the JP release), at 4:3 and
    # 21:9, and on a phone either way (the touch build)
    langs = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5}
    out_of = ["dev key esc 4", "dev wait 30"] + ["dev ifnot menu closed then key esc 4", "dev wait 30"] * 4
    for tag, st, extra in (
            ("langs", {}, {}), ("ja", {}, {"versions": ["jp"]}),
            ("43", {"aspect_ratio": 1, "window_w": 960, "window_h": 720, "widescreen": 0}, {}),
            ("219", {"aspect_ratio": 4, "window_w": 1680, "window_h": 720, "widescreen": 1}, {}),
            ("phone_land", {"widescreen": 1}, {"build": "touch", "device": "2532x1170@460,141,0,141,63"}),
            ("phone_port", {"widescreen": 1}, {"build": "touch", "device": "1170x2532@460,0,141,0,102"})):
        script, shots = [], []
        for lang, n in ({"ja": 6} if tag == "ja" else langs if tag == "langs" else {"en": 1}).items():
            script += [f"setting menu_language {n}", "wait 10"] + to_row + [f"shot {lang}_row", "dev key right 4",
                                                                           "dev wait 30", f"shot {lang}_step"] + out_of
            shots += [f"{lang}_row", f"{lang}_step"]
        where = {"langs": "in en, de, fr, es and it", "ja": "in Japanese (the JP release)", "43": "at 4:3",
                 "219": "at 21:9", "phone_land": "on a phone on its side (the touch build)",
                 "phone_port": "on a phone upright (the touch build)"}[tag]
        s = scenario(f"The Wardrobe's Outline row (Experimental tag outlines), {where}: the Start menu's Wardrobe on "
                     "Mario's Outline row (its tag beside it), then one step of it (his outline's colour on the "
                     "page's figure)", dict({"playable_luigi": 0}, **st), everyone, script + ["wait 20", "end"], [])
        s["env"]["TTYD_MAP"] = "gor_01"
        s["env"].pop("TTYD_COSMETIC_DUMP")
        s["expect_shots"] = shots
        s["log_must"] = [r"^\[flows\] ok: tab=wardrobe"]
        s["log_must_not"] = [r"\[flows\] FAIL", r"font: no glyph for"]
        s["groups"] = ["cosmetics", "outline_look", "tag_outlines"]
        if "versions" in extra:
            s["versions"] = extra["versions"]
        if "build" in extra:
            s["build"] = extra["build"]
            s["env"]["TTYD_TOUCH_DEVICE"] = extra["device"]
        out[f"cosmetic_outline_look_{tag}"] = s
    return out


def main():
    check = "--check" in sys.argv
    stale = 0
    for name, s in scenarios().items():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(s, indent=1) + "\n"
        if check:
            try:
                same = open(path, encoding="utf-8").read() == text
            except OSError:
                same = False
            if not same:
                print("out of date:", name)
                stale += 1
        else:
            write_text(path, text)
    if not check:
        print(len(scenarios()), "scenarios written")
    return 1 if stale else 0


if __name__ == "__main__":
    sys.exit(main())
