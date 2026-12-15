#!/usr/bin/env python3
"""Writes group E's graduation rows for three Experimental features played from their real entries
(tests/port/testpass/grad_e_<stem>_<v>.json; groups grad_e, grad_<lab>, grad_e_<v>):

  moon_cannon   Fahr Outpost after the ending (story 405): Mario walks up to the mayor, A, his line, the
                question "Shall we fire you to the Moon again?" and its two answers; the first fires Mario off
                (the flight, moo_03) to the Moon's first crater (moo_00) with control, story still 405
  bunk          Lab mario_bunk: Special places from the Journal's map (X), Mario's house, in at the front door,
                up to the bunk bed's ladder side, A: "Take a rest on the top bunk?"; Rest: Mario on the top
                bunk, lying flat, the sleep tune, HP back to full, up again before the bed with control
  place_names   Lab place_names: its row turned on from the Start menu's Settings tab (Remake > Scenes and
                text, the row found by $TTYD_PAUSE_ROW), the menu closed: the area banner for
                Petalburg (the area Mario is in), then west out of Petalburg into Petal Meadows (hei_01): its
                banner too. place_names_underground: from Petal Meadows (hei_00) down the hill's pipe into the
                sewers (tik_02): the banner says Rogueport Underground (the remake's names: a part of the
                Remake look switch since 0.6.0, set here by its own key, remake_place_names)

Variants (as grad_e_recap_journal_*): en English 16:9 a controller; de German (EU) 4:3 the keyboard; es Spanish
(EU) 21:9 the mouse (clicks on rows and choices, right click), the menus by the arrow keys; fr French (EU) 16:10 a
controller; it Italian (EU) 16:9 the keyboard; ja Japanese (JP) 16:9 a controller; phone / tall the touch build
(2532x1170 / 1170x2532): the on-screen controls and taps; off TTYD_LABS=none with the feature's own settings on
(a saved choice): nothing offered. Extra: moon_cannon_notnow / bunk_notnow (the second answer: nothing happens).

    python3 tools/port/gen_grad_e_places.py [--list]
"""
import json
import os
import sys

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

PHONE = "2532x1170@460,141,0,141,63"
TALL = "1170x2532@460,0,141,0,102"

# variant: device, language, window, menu_language, versions, words for the desc
VARIANTS = {
    "en": dict(dev="pad", lang=None, win=(1280, 720, 1), ml=None, versions=["us"],
               words="en: English, 16:9, a controller"),
    "de": dict(dev="keys", lang="de", win=(960, 720, 0), ml=2, versions=["us", "eu"],
               words="de: German (EU disc), 4:3, the keyboard (Space A, E B, Enter Start, R X, the arrows the stick)"),
    "es": dict(dev="mouse", lang="es", win=(1680, 720, 1), ml=4, versions=["us", "eu"],
               words="es: Spanish (EU disc), 21:9, the mouse on its screens (clicks on rows and choices, right "
                     "click), the menus by the arrow keys"),
    "fr": dict(dev="pad", lang="fr", win=(1280, 800, 1), ml=3, versions=["us", "eu"],
               words="fr: French (EU disc), 16:10, a controller"),
    "it": dict(dev="keys", lang="it", win=(1280, 720, 1), ml=5, versions=["us", "eu"],
               words="it: Italian (EU disc), 16:9, the keyboard"),
    "ja": dict(dev="pad", lang=None, win=(1280, 720, 1), ml=6, versions=["jp"],
               words="ja: Japanese (JP disc, its own font), 16:9, a controller"),
    "phone": dict(dev="touch", lang=None, win=None, ml=None, versions=["us"], touch=PHONE,
                  words="phone: a phone sideways (2532x1170, the touch build): the on-screen controls and taps"),
    "tall": dict(dev="touch", lang=None, win=None, ml=None, versions=["us"], touch=TALL,
                 words="tall: a phone upright (1170x2532, the touch build): the on-screen controls and taps"),
    "off": dict(dev="pad", lang=None, win=(1280, 720, 1), ml=None, versions=["us"], off=True,
                words="off: the feature off (TTYD_LABS=none), its own settings on as a saved choice: nothing of it"),
}


class Dev:
    """One player's hands: the same steps by a controller, the keyboard, the mouse or touch."""

    def __init__(self, kind):
        self.kind = kind

    def a(self):
        return {"pad": ["press a"], "keys": ["key Space 4"], "mouse": ["key Space 4"],
                "touch": ["dev touch a 4"]}[self.kind]

    def x(self):
        return {"pad": ["press x"], "keys": ["key R 4"], "mouse": ["key R 4"], "touch": ["dev touch x 4"]}[self.kind]

    def right(self):
        return {"pad": ["press right"], "keys": ["key Right 4"], "mouse": ["key Right 4"],
                "touch": ["dev touch stick-right 4"]}[self.kind]

    def down(self):
        return {"pad": ["press down"], "keys": ["key Down 4"], "mouse": ["key Down 4"],
                "touch": ["dev touch stick-down 4"]}[self.kind]

    def face_up(self, n):
        return {"pad": [f"hold up {n}"], "keys": [f"hold up {n}"], "mouse": [f"hold up {n}"],
                "touch": [f"dev touch stick-up {n}"]}[self.kind]

    def open_menu(self):
        return {
            "pad": ["press_until_menu start 600", "dev expect menu open"],
            "keys": ["key Return 4", "wait 60", "dev ifnot menu open then key Return 4", "dev wait 40",
                     "dev expect menu open"],
            "mouse": ["rclick", "wait 60", "dev ifnot menu open then click 0.5 0.62 right", "dev wait 40",
                      "dev expect menu open"],
            "touch": ["dev mash touch start menu 600", "dev expect menu open"],
        }[self.kind]

    def close_menu(self):
        """every page of the Start menu backed out of, to the field with the keys"""
        return {
            "pad": ["press b", "wait 30", "press b", "wait 30", "press b", "wait 30", "press_until_control b 1500"],
            "keys": ["dev mash key E nomenu 600"],
            "mouse": ["back", "wait 30", "back", "wait 30", "back", "wait 30", "dev ifnot menu closed then back",
                      "dev until nomenu 600"],
            "touch": ["dev mash touch b nomenu 600"],
        }[self.kind] + ["expect control 300"]

    def settings_page(self):
        """the Start menu's Settings tab, its page opened ($TTYD_PAUSE_ROW puts the cursor on the row)"""
        return {
            "pad": ["press_until_tab right settings 600", "wait 30", "press a", "wait 60"],
            "keys": ["dev mash key Right tab=settings 600", "dev expect tab=settings", "wait 30", "key Space 4",
                     "wait 60"],
            "mouse": ["dev click tab:settings", "dev wait 30", "dev ifnot page=settings then click tab:settings",
                      "dev wait 60", "dev expect page=settings"],
            "touch": ["dev finger tab:settings", "dev wait 30", "dev ifnot page=settings then finger tab:settings",
                      "dev wait 60", "dev expect page=settings"],
        }[self.kind]

    def toggle_rows(self, labels):
        """the first row (the cursor on it already) and each next one below, switched by A or two clicks/taps"""
        out = []
        for i, label in enumerate(labels):
            if self.kind in ("mouse", "touch"):
                how = "click" if self.kind == "mouse" else "finger"
                name = label.replace(" ", "_")
                out += [f"dev {how} srow:{name}", "dev wait 20", f"dev {how} srow:{name}", "dev wait 30"]
            else:
                if i:
                    out += self.down() + ["wait 20"]
                out += self.a() + ["wait 30"]
        return out

    def answer(self, n):
        """a talk's choice answered: row n (0 the first)"""
        if self.kind in ("mouse", "touch"):
            how = "click" if self.kind == "mouse" else "finger"
            # (the first click or tap on a choice's row picks it, the second is its A: menu_tap_pc.c)
            return [f"dev {how} choice:{n}", "dev wait 20", f"dev {how} choice:{n}"]
        return (self.down() + ["wait 10"]) * n + self.a()

    def journal_special(self):
        """Start, the Journal tab, its map, X: Special places (as grad_e_trophy_shelf_*)"""
        out = self.open_menu() + ["wait 60"]
        for _ in range(4):
            out += self.right() + ["wait 20"]
        out += self.a() + ["wait 40"] + self.a() + ["wait_journal_map - 600"] + self.x() + ["wait 60"]
        return out


def base(stem, lab, v, env, settings, desc, steps, must, must_not=(), shots=(), tr=None, exit_frames=6000,
         timeout=400):
    var = VARIANTS[v]
    e = dict(env)
    e["TTYD_EXIT_FRAMES"] = exit_frames
    e["TTYD_LABS"] = "none" if var.get("off") else lab
    if var["lang"]:
        e["TTYD_LANGUAGE"] = var["lang"]
    if var.get("touch"):
        e["TTYD_TOUCH_DEVICE"] = var["touch"]
    if var["lang"] or v == "ja":
        e["TTYD_TEXT_FIT"] = "{out}/fit.txt"
        e["TTYD_TR_MISS"] = "{out}/tr_miss.txt"
    s = {"background_input": 1}
    if var["win"]:
        s["window_w"], s["window_h"], s["widescreen"] = var["win"]
    if var["ml"]:
        s["menu_language"] = var["ml"]
    s.update(settings)
    row = {
        "desc": f"{desc} Variant {var['words']}",
        "groups": ["grad_e", f"grad_{lab}", f"grad_e_{v}"],
        "versions": var["versions"],
        "new": True,
        "env": e,
        "settings": s,
        "input": steps,
        "timeout": timeout,
    }
    if var["dev"] == "touch":
        row = {"build": "touch", **row}
    if shots:
        row["expect_shots"] = list(shots)
    row["log_must"] = list(must)
    row["log_must_not"] = ["\\[input\\] FAIL", "OSPanic", "font: no glyph for"] + list(must_not)
    if "TTYD_TEXT_FIT" in e:
        fm = {"fit.txt": ["^over\t"]}
        if tr:
            fm["tr_miss.txt"] = ["^\\w+\t\\w+\t(" + "|".join(tr) + ")$"]
        row["file_must_not"] = fm
    return f"grad_e_{stem}_{v}", row


def esc(t):
    return t.replace(".", "\\.").replace("?", "\\?").replace("!", "!").replace("(", "\\(").replace(")", "\\)")


# --- the cannon to the Moon after the ending (GitHub #77) ---
MOON_DESC = ("The cannon to the Moon after the ending (Lab moon_cannon, its setting on): Fahr Outpost (bom_01) after "
             "the ending (story 405) with Goombella; Mario walks up to the mayor and talks to him by A: his own line, "
             "then \"Shall we fire you to the Moon again?\" and its two answers in the game's yes/no list (the talk's "
             "pages read by the auto reader, the choice left to the player's own press); the first, Fire away!, "
             "fires Mario off: the flight (moo_03), the Moon's first crater (moo_00) with control, story still 405.")


def moon(v, answer=0, stem="moon_cannon"):
    d = Dev(VARIANTS[v]["dev"])
    off = VARIANTS[v].get("off")
    steps = ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "where", "shot clip_start",
             "walk_to npc 村長 600", "wait 10", "where"]
    steps += d.a()
    if off:
        steps += ["wait 600", "press_until_control b 1500", "expect control 300", "where", "shot mayor_after",
                  "shot clip_end", "end"]
        must = ["^\\[moon cannon\\] not offered", "^\\[input\\] where: map 'bom_01', .*story 405, sequence 2, control 1"]
        return base(stem, "moon_cannon", v, MOON_ENV, {"moon_cannon": 1}, MOON_DESC, steps, must,
                    must_not=["moo_03", "\\[moon cannon\\] offered"], shots=["clip_start", "clip_end"],
                    exit_frames=4000, timeout=300)
    steps += ["wait_choice 1200", "wait 20", "shot ask"]
    steps += d.answer(answer)
    if answer == 0:
        steps += ["wait_map moo_03 2400", "wait 60", "shot flight", "wait_map moo_00 2400", "expect control 900",
                  "wait 30", "where", "shot moon", "shot clip_end", "end"]
        must = ["^\\[moon cannon\\] offered",
                "^\\[input\\] where: map 'moo_00', .*story 405, sequence 2, control 1"]
        must_not = ["map 'moo_04'"]
        shots = ["clip_start", "ask", "flight", "moon", "clip_end"]
    else:
        steps += ["wait 120", "expect control 600", "where", "shot clip_end", "end"]
        must = ["^\\[moon cannon\\] offered",
                "^\\[input\\] where: map 'bom_01', .*story 405, sequence 2, control 1"]
        must_not = ["moo_03"]
        shots = ["clip_start", "ask", "clip_end"]
    desc = MOON_DESC if answer == 0 else MOON_DESC.replace(
        "the first, Fire away!, fires Mario off: the flight (moo_03), the Moon's first crater (moo_00) with "
        "control, story still 405.", "the second, Not now: nothing, Mario keeps the controls in Fahr Outpost.")
    return base(stem, "moon_cannon", v, MOON_ENV, {"moon_cannon": 1}, desc, steps, must, must_not=must_not,
                shots=shots, tr=[esc(t) for t in ("Shall we fire you to the Moon again?", "Fire away!", "Not now")],
                exit_frames=8000, timeout=500)


MOON_ENV = {"TTYD_MAP": "bom_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
            "TTYD_AUTO_CHOICE": "*:p"}

# --- Mario's top bunk (GitHub #81) ---
BUNK_DESC = ("Rest in Mario's top bunk (Lab mario_bunk, its setting on), played as a player reaches it: after the "
             "ending (story 405), Start, the Journal, its map, X for the Special places, Mario's house (the first); "
             "in the yard up the porch steps to the front door and A (in); HP set to 3 (a test's set-up, to see it "
             "restored); up to the bunk bed's ladder side facing it and A: \"Take a rest on the top bunk?\" with "
             "Rest and Not now (the choice the player's own press); Rest: Mario jumps up onto the top bunk, lies "
             "flat, the sleep tune and the spotlight close in, the dark, then up again before the bed with control "
             "and HP 10.")
BUNK_ENV = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
            "TTYD_AUTO_CHOICE": "*:p"}


def bunk(v, answer=0, stem="bunk"):
    d = Dev(VARIANTS[v]["dev"])
    off = VARIANTS[v].get("off")
    steps = ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start"]
    steps += d.journal_special()
    steps += ["shot special_places"] + d.a()
    steps += ["wait_map aaa_00 600", "expect control 300", "where", "walk_to 165 -15 300", "walk_to 95 -85 300",
              "walk_to A_ie_door stop 300"] + d.a()
    steps += ["wait 180", "expect control 300", "where", "shot inside", "hp 3", "walk_to -135 -325 300", "wait 10"]
    steps += d.face_up(20) + ["wait 20", "where", "shot bed"] + d.a()
    if off:
        steps += ["wait 300", "expect control 300", "where", "shot clip_end", "end"]
        must = ["^\\[bunk\\] not there",
                "^\\[input\\] where: map 'aaa_00', .*story 405, sequence 2, control 1, coins \\d+, HP 3,"]
        return base(stem, "mario_bunk", v, BUNK_ENV, {"fast_travel": 1, "mario_bunk": 1}, BUNK_DESC, steps, must,
                    must_not=["\\[bunk\\] lying", "\\[bunk\\] there"],
                    shots=["clip_start", "special_places", "inside", "bed", "clip_end"], exit_frames=6000)
    steps += ["wait_choice 600", "wait 20", "shot ask"] + d.answer(answer)
    if answer == 0:
        steps += ["wait 200                    # dwell: up on the bunk, lying down", "shot lying",
                  "wait 300                    # dwell: the spotlight closing in", "shot dark", "expect control 900", "wait 30", "where",
                  "shot morning", "shot clip_end", "end"]
        must = ["^\\[special\\] trip: Mario's house \\(aaa_00 dokan_1\\)", "^\\[bunk\\] there",
                "^\\[bunk\\] lying down", "^\\[bunk\\] up",
                "^\\[input\\] where: map 'aaa_00', .*story 405, sequence 2, control 1, coins \\d+, HP 10,"]
        must_not = []
        shots = ["clip_start", "special_places", "inside", "bed", "ask", "lying", "morning", "clip_end"]
        desc = BUNK_DESC
    else:
        steps += ["wait 60", "expect control 600", "where", "shot clip_end", "end"]
        must = ["^\\[bunk\\] there",
                "^\\[input\\] where: map 'aaa_00', .*story 405, sequence 2, control 1, coins \\d+, HP 3,"]
        must_not = ["\\[bunk\\] lying"]
        shots = ["clip_start", "inside", "bed", "ask", "clip_end"]
        desc = BUNK_DESC.split(" Rest: ")[0] + " Not now: nothing, Mario keeps the controls, HP still 3."
    if v != "ja" and not VARIANTS[v]["lang"]:
        must.insert(0, "^\\[flows\\] ok: menu open")
    return base(stem, "mario_bunk", v, BUNK_ENV, {"fast_travel": 1, "mario_bunk": 1}, desc, steps, must,
                must_not=must_not, shots=shots,
                tr=[esc(t) for t in ("Take a rest on the top bunk?", "Rest", "Not now")], exit_frames=7000)


# --- place names (GitHub #84) ---
# (Remake place names has no row of its own since 0.6.0: a part of Graphics' one Remake look switch, remake_look.cpp)
PLACE_ROWS = ["Place name on every area entry"]
PLACE_DESC = ("Place names (Lab place_names) from their real entry: after the ending (story 405) in Petalburg "
              "(nok_00) with Goombella; Start, the Settings tab, Remake > Scenes and text (the cursor put on \"Place "
              "name on every area entry\" by $TTYD_PAUSE_ROW) switched on, the "
              "menu backed out of: the area banner (the game's own, in its UI look) says Petalburg once Mario is "
              "free, about three seconds; then west out of Petalburg into Petal Meadows (hei_01): its banner too.")


def place(v):
    d = Dev(VARIANTS[v]["dev"])
    off = VARIANTS[v].get("off")
    env = {"TTYD_MAP": "nok_00", "TTYD_STORY": "405", "TTYD_PARTY": "1",
           "TTYD_PAUSE_ROW": "Adventure/Remake rules/" + PLACE_ROWS[0]}
    steps = ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start"]
    settings = {}
    if off:
        settings = {"area_banner_every": 1, "remake_place_names": 1}
        steps += ["wait 300                    # dwell: where the banner would be", "shot no_banner_nok"]
    else:
        steps += d.open_menu() + ["wait 45"] + d.settings_page() + ["shot rows_before"]
        steps += d.toggle_rows(PLACE_ROWS) + ["shot rows_on"] + d.close_menu()
        steps += ["wait 50", "shot banner_nok", "wait 260"]
    steps += ["where", "walk_to w_bero 1800", "wait_map hei_01 600", "expect control 600", "wait 50",
              "shot banner_hei", "wait 260", "where", "shot clip_end", "end"]
    if off:
        must = ["^\\[input\\] where: map 'hei_01', .*story 405"]
        must_not = ["^\\[place\\] banner for"]
        shots = ["clip_start", "no_banner_nok", "banner_hei", "clip_end"]
    else:
        must = ["^\\[place\\] banner for nok \\(map nok_00\\)$", "^\\[place\\] banner for hei \\(map hei_01\\)$",
                "^\\[input\\] where: map 'hei_01', .*story 405"]
        must_not = ["^\\[place\\] banner for \\w+: not shown"]
        shots = ["clip_start", "rows_before", "rows_on", "banner_nok", "banner_hei", "clip_end"]
        if v != "ja" and not VARIANTS[v]["lang"]:
            must.insert(0, "^\\[flows\\] ok: menu open")
    return base("place_names", "place_names", v, env, settings, PLACE_DESC, steps, must, must_not=must_not,
                shots=shots, tr=[esc(t) for t in PLACE_ROWS + ["Rogueport Underground"]], exit_frames=5000,
                timeout=400)


UNDER_DESC = ("Place names (Lab place_names) and the remake's names (remake_place_names, a part of the Remake look "
              "switch, set by its own key): both on (a saved choice), in Petal "
              "Meadows (hei_00, story 405) up the hill west to its pipe (dokan_2), onto it and down: the sewers "
              "(tik_02); the banner there says Rogueport Underground, the remake's name for the Rogueport Sewers.")


def underground(v):
    steps = ["wait_seq 2 3000", "press_until_control b 3000", "wait 400", "where",
             "walk_to -380 90 1500", "walk_to -355 20 300", "walk_to -355 8 120", "stick 0 127 10 a",
             "stick 0 127 4", "wait 20", "walk_to -355 -26 60", "where", "hold down 40",
             "press_until_map a tik_02 900", "expect control 900", "wait 50", "shot banner_tik", "wait 260", "where",
             "shot clip_end", "end"]
    env = {"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "1"}
    must = ["^\\[place\\] banner for tik \\(map tik_02\\)$", "^\\[input\\] where: map 'tik_02', .*story 405"]
    return base("place_names_underground", "place_names", v, env, {"area_banner_every": 1, "remake_place_names": 1},
                UNDER_DESC, steps, must, shots=["banner_tik", "clip_end"],
                tr=[esc("Rogueport Underground")], exit_frames=5000)


def rows():
    out = []
    for v in VARIANTS:
        out.append(moon(v))
        out.append(bunk(v))
        out.append(place(v))
    out.append(moon("en", answer=1, stem="moon_cannon_notnow"))
    out.append(bunk("en", answer=1, stem="bunk_notnow"))
    out.append(underground("en"))
    out.append(underground("ja"))
    return out


def main():
    made = rows()
    if "--list" in sys.argv:
        for name, _ in made:
            print(name)
        return
    for name, row in made:
        with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(row, f, ensure_ascii=False, indent=1)
            f.write("\n")
    print(f"{len(made)} rows written")


if __name__ == "__main__":
    main()
