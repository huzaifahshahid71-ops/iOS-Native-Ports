#!/usr/bin/env python3
"""Experimental graduation rows for the Texture pack list (Lab texture_packs, port/settings/features/texture_packs.cpp):
it has no switch of its own (it just appears, tagged Experimental): the Start menu's Settings > Mods shows its form,
each pack On or Off, Dump this scene's textures, Reload the packs; T in the field dumps the scene; the watched
textures folder reloads the packs when a file in it changes. The pack is a test pack made at run time from
texpacks_dump_gor_01's dump names (texpack_from: tools/port/gen_test_texpack.py, tinted checkers, no game pixels),
the files loose in the textures folder: the form's one pack, "Loose textures", the row above Dump.
Written to tests/port/testpass/grad_texture_packs*.json:

  grad_texture_packs              PLAY (a controller): Start, Settings (TTYD_PAUSE_ROW: the cursor on Dump), up to
                                  the pack: A turns it Off (no textures registered), A On again; down to Reload, A;
                                  the menu closed; a made-up picture saved over one of the pack's files
                                  ($TTYD_TEXPACKS_EDIT_AT, as a player saving an edit): the watched folder reloads
  grad_texture_packs_off          OFF: TTYD_LABS=none: no form, nothing registered, T dumps nothing
  grad_texture_packs_<lang>       LOOK: the play in de/fr/es/it (US build, its menus) and ja (the JP release, no
                                  pack: the test pack's names are the US disc's; the form's "No texture packs yet.")
  grad_texture_packs_<asp>        LOOK: 4:3, 21:9, a phone sideways and held upright (touch build)
  grad_texture_packs_<device>     PARITY: the form by the keyboard alone (and T: the scene dumped), the mouse alone
                                  (a right click Start and Back, clicks on the tab and rows: a click on a row moves the
                                  cursor there, one on the cursor's row is its A), the touch screen alone

  python tools/port/gen_grad_texture_packs.py           write them
  python tools/port/gen_grad_texture_packs.py --check   exit 1 if the files differ
"""
import copy
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from event_waits import eventize  # noqa: E402
from gen_labs_grad_c import (ASPECTS, LANGS, MOUSE_CLOSE, MOUSE_START, OUT_OF_MENU, PHONE, PORTRAIT, PRE,  # noqa: E402
                             TAB_SETTINGS, TO_LABS, esc)

ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "tests", "port", "testpass")
LAB = "texture_packs"
ANCHOR = "Dump this scene's textures"  # (the form's row under the one pack)
EDIT_AT = 2600  # (game frames: after the menu is closed)
GROUPS = ["labs_grad", "labs_grad_c", f"lab_{LAB}"]

PACK_OFF = r"^\[texpacks\] 0 packs on of 1, 0 textures registered"
PACK_ON = r"^\[texpacks\] 1 packs on of 1, [1-9]\d* textures registered \(BC7\)$"
RELOADED = r"^\[pause\] Texture pack list: The textures folder read again\.$"
ANCHORED = rf"\[pause\] row '{esc(ANCHOR)}': (the cursor on it|found on the [^']+ page)"
EDITED = [rf"^\[texpacks\] test edit at frame {EDIT_AT}: wrote ",
          r"^\[texpacks\] the textures folder changed: packs reloaded$"]
DUMPED = r"^\[texpacks\] dump: [1-9]\d* new PNGs in .*texture_dumps"

# the form, the cursor on Dump: up to the pack, A Off, A On, down twice to Reload, A
FORM = ["shot form", "press up", "wait 20", "shot pack_on", "press a", "wait 60", "shot pack_off", "press a",
        "wait 60", "shot pack_back", "press down", "wait 20", "press down", "wait 20", "press a", "wait 40",
        "shot reloaded"]
AFTER = ["wait 1800 # timed (the folder edit comes at game frame EDIT_AT)", "shot edited", "hold right 60",
         "shot walked"]


def base():
    return {
        "versions": ["us"], "new": True, "groups": list(GROUPS),
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 4800,
                "TTYD_LABS": None, "TTYD_CACHE_DIR": "{out}/cache", "TTYD_PAUSE_ROW": ANCHOR,
                "TTYD_TEXPACKS_EDIT_AT": EDIT_AT},
        "settings": {"background_input": 1},
        "texpack_from": "texpacks_dump_gor_01", "texpack_scale": 2,
        "timeout": 480,
        "log_must_not": ["STUCK", r"\[pause\] row '.*': not found", "(?i)validation error", "(?i)device lost",
                         "(?i)out of memory", "texture_replacement: failed to load"],
    }


def play():
    d = base()
    d["input"] = PRE + ["shot clip_start"] + TO_LABS + FORM + OUT_OF_MENU + AFTER + ["shot clip_end", "end"]
    d["expect_shots"] = ["form", "pack_on", "pack_off", "pack_back", "reloaded", "edited", "walked"]
    d["log_must"] = [PACK_ON, ANCHORED, PACK_OFF, RELOADED] + EDITED + [r"^\[input\] end$"]
    d["clip"] = {"from": "@clip_start", "to": "@clip_end", "step": 4, "width": 480, "feature": "Texture pack list",
                 "shows": "the form in Settings > Mods: the pack off and on, the packs reloaded, then a saved edit "
                          "reloaded by itself"}
    d["desc"] = ("Experimental graduation, play (texture_packs), by a controller: a test pack (texpacks_dump_gor_01's "
                 "dump names, tinted checkers) loose in the textures folder; Start, Settings on Mods' Texture pack "
                 "list (the cursor on Dump), up to the pack 'Loose textures': A Off (nothing registered), A On; "
                 "Reload the packs; the menu closed, then a made-up picture saved over one of its files: the "
                 "watched folder reloads the packs with no restart")
    return d


def off():
    d = base()
    d["env"]["TTYD_LABS"] = "none"
    d["env"].pop("TTYD_PAUSE_ROW")
    d["input"] = PRE + TO_LABS + ["shot settings"] + OUT_OF_MENU + ["key T 4", "wait 120 # dwell (T pressed: nothing dumped)", "shot field",
                                                                    "hold right 60", "end"]
    d["expect_shots"] = ["settings", "field"]
    d["log_must"] = [r"^\[input\] end$"]
    d["log_must_not"] = ["STUCK", r"^\[texpacks\]", r"\[pause\] Texture pack list: "]
    d["groups"] = GROUPS + ["labs_off"]
    d["desc"] = ("Experimental graduation, OFF (texture_packs): TTYD_LABS=none with the test pack in the textures "
                 "folder: no Texture pack list form, no pack registered (the game's own textures), T dumps nothing")
    return d


def look(tag):
    d = copy.deepcopy(play())
    d.pop("clip")
    d["groups"] = GROUPS + ["labs_look"]
    if tag in LANGS:
        d["settings"]["menu_language"] = LANGS[tag]
        if tag == "ja":
            # (the JP release: no test pack, its dumps are the US disc's; the form's empty line, Reload, no edit)
            d["versions"] = ["jp"]
            for k in ("texpack_from", "texpack_scale"):
                d.pop(k)
            d["env"].pop("TTYD_TEXPACKS_EDIT_AT")
            d["input"] = PRE + TO_LABS + ["shot form", "press up", "wait 20", "shot empty", "press down", "wait 20",
                                          "press down", "wait 20", "press a", "wait 40", "shot reloaded"] \
                + OUT_OF_MENU + ["end"]
            d["expect_shots"] = ["form", "empty", "reloaded"]
            d["log_must"] = [r"^\[texpacks\] 0 packs on of 0, 0 textures registered", ANCHORED, RELOADED,
                             r"^\[input\] end$"]
            d["log_must_not"] = d["log_must_not"] + ["font: no glyph for"]
            d["desc"] = ("Experimental graduation, look (ja, the Japanese release; no pack): Settings > Mods' Texture "
                         "pack list in Japanese: 'No texture packs yet.' and its help, Dump, Reload the packs (A)")
            return d
        d["log_must_not"] = d["log_must_not"] + ["font: no glyph for"]
        d["desc"] = f"Experimental graduation, look ({tag}): " + play()["desc"]
    elif tag in ("phone", "phone_port"):
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE if tag == "phone" else PORTRAIT
        d["desc"] = (f"Experimental graduation, look (a phone {'sideways' if tag == 'phone' else 'held upright'}; "
                     "touch build): " + play()["desc"])
    else:
        ar, w, h = ASPECTS[tag]
        d["settings"].update(aspect_ratio=ar, window_w=w, window_h=h)
        d["desc"] = f"Experimental graduation, look ({tag[0]}:{tag[1:]}): " + play()["desc"]
    return d


def parity(kind):
    d = copy.deepcopy(play())
    d.pop("clip")
    d["backend"] = "offscreen"
    d["groups"] = GROUPS + ["labs_parity"]
    if kind == "key":
        k = lambda b: f"dev key {b} 4"  # noqa: E731
        way = [k("start"), "dev until menu 120", "dev wait 50"] + [k("right"), "dev wait 20"] * TAB_SETTINGS \
            + [k("a"), "dev wait 60", "shot form", k("up"), "dev wait 20", "shot pack_on", k("a"), "dev wait 60",
               "shot pack_off", k("a"), "dev wait 60", "shot pack_back", k("down"), "dev wait 20", k("down"),
               "dev wait 20", k("a"), "dev wait 40", "shot reloaded"] \
            + [k("b"), "dev wait 30"] * 3 + ["dev ifnot menu closed then key b 4", "dev wait 30",
                                             "dev expect menu closed", "dev wait 30"]
        # (T, the keyboard's dump of the scene, in the field)
        rest = ["key T 4", "wait 120 # timed (the dump written over a few frames)", "shot dumped", "wait 1600 # timed (the folder edit at EDIT_AT)",
                "shot edited", "dev key right 60", "shot walked"]
        d["log_must"] = d["log_must"][:-1] + [DUMPED]
        d["expect_shots"] = d["expect_shots"][:5] + ["dumped", "edited", "walked"]
        who = "the keyboard alone (and T in the field: the scene dumped)"
    else:
        point = "click" if kind == "mouse" else "finger"
        start = MOUSE_START if kind == "mouse" else ["dev touch start 4", "dev until menu 120", "dev wait 50"]
        row = lambda r: f"dev {point} row:{r.replace(' ', '_')}"  # noqa: E731
        way = start + [f"dev {point} tab:settings", "dev wait 80", f"dev {point} tab:settings", "dev wait 60",
                       "shot form", row("Loose textures"), "dev wait 20", "shot pack_on", row("Loose textures"),
                       # (apart: a second press on the cursor's row within 240 frames is taken as the first's)
                       "dev wait 250", "shot pack_off", row("Loose textures"), "dev wait 60", "shot pack_back",
                       row("Reload the packs"), "dev wait 20", row("Reload the packs"), "dev wait 40",
                       "shot reloaded"]
        if kind == "mouse":
            way += MOUSE_CLOSE
        else:
            way += ["dev touch b 4", "dev wait 30"] * 3 + ["dev ifnot menu closed then touch b 4", "dev wait 30",
                                                           "dev expect menu closed", "dev wait 30"]
        walk = "dev key right 60" if kind == "mouse" else "dev touch stick-right 60"
        rest = ["wait 1800 # timed (the folder edit at EDIT_AT)", "shot edited", walk, "shot walked"]
        who = {"mouse": "the mouse alone (a right click Start and Back, clicks on the tab and rows; the walk by the "
                        "keyboard)",
               "touch": "the touch screen alone, a phone (Start and B on the controls, taps on the tab and rows)"}[kind]
    if kind == "touch":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    d["input"] = PRE + way + rest + ["end"]
    d["log_must"] = list(dict.fromkeys(d["log_must"] + [r"^\[flows\] ok: menu closed", r"^\[input\] end$"]))
    d["log_must_not"] = d["log_must_not"] + [r"^\[flows\] FAIL"]
    d["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    d["desc"] = f"Experimental graduation, input parity ({who}): " + play()["desc"]
    return d


def build():
    out = {f"grad_{LAB}": play(), f"grad_{LAB}_off": off()}
    for tag in list(LANGS) + list(ASPECTS) + ["phone", "phone_port"]:
        out[f"grad_{LAB}_{tag}"] = look(tag)
    for kind in ("key", "mouse", "touch"):
        out[f"grad_{LAB}_{kind}"] = parity(kind)
    return out


def main():
    check = "--check" in sys.argv
    differ = []
    for name, d in build().items():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(eventize(d), indent=1, ensure_ascii=False) + "\n"
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old != text:
            differ.append(name)
            if not check:
                with open(path, "w", encoding="utf-8", newline="\n") as f:
                    f.write(text)
    if check:
        if differ:
            print("gen_grad_texture_packs: out of date:", ", ".join(differ))
            return 1
        return 0
    print(f"gen_grad_texture_packs: {len(build())} scenarios ({len(differ)} written)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
