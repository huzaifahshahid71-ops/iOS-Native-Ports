#!/usr/bin/env python3
"""Labs graduation, group D's two-game Labs (the graduation bar): the rows their own scenarios lacked, each
played from its real way in with the Lab alone on (TTYD_LABS=<id>), written to tests/port/testpass/:

  grad_e_echoes_play / _look_<lang> / _in_<dev>
      Paper echoes switched on where a player does (Start > Settings > Multiplayer, Paper echoes) in both games on
      the stand-in relay: the recorder's walk goes up, the viewer's game draws it (paper_echoes_record_show's
      proof); in de/fr/es/it and ja (the switch's row and help), and by the keyboard, the mouse, the touch screen
      alone (grad_e_echoes_43/219/phone/tall/off are hand-written: the sizes and OFF)
  grad_online_party_play / _look_<lang> / _size_<4x3|21x9|phone_land|phone_port> / _in_<dev>
      Party games online from the host's Start > Multiplayer > Party..., the first picture (Versus): both games go
      to the versus ring (online_party_clip's proof; its OFF is online_party_lab_off)
  grad_online_own_play / _off / _look_<lang> / _size_<...> / _in_<dev>
      Each in their own game from the host's Start > Multiplayer > Each in their own game (its row on the
      Online page): each walks their own Mario, each sees the other as a ghost (online_own_clip's proof); OFF: the
      row isn't there and the pick is refused

The grid of party pictures and the stick-calibration page have no named targets for a click or a finger: the
Versus picture (the grid's first, where its cursor starts) is clicked at its middle as a window fraction
(pause_online_aurora.c's gridAt(0) = (-180, 40) in the 2D units, flows_devices.cpp's portFlowsGameToWindow at
16:9 filling the window; on a phone sideways the middle of the safe-area and full-window fits).

  python tools/port/gen_labs_grad_d.py           write them (and drop the ones it no longer makes)
  python tools/port/gen_labs_grad_d.py --check   exit 1 if the files differ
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
from scenario_write import keep_release  # noqa: E402
from gen_labs_grad_c import LANGS, OUT_OF_MENU, PHONE, PORTRAIT, TO_LABS, labs_by  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "tests", "port", "testpass")
DEVS = {"keys": "key", "mouse": "mouse", "touch": "touch"}
WHO = {"keys": "the keyboard alone",
       "mouse": "the mouse alone (a right click is Start and Back, a click on a tab or row moves to it and a second "
                "chooses it; walking by the keyboard)",
       "touch": "the touch screen alone, a phone held sideways (the touch build: Start, B and the stick on the "
                "controls, taps on the tabs and rows)"}
SIZES = {"4x3": ("4:3, 960 x 720", {"widescreen": 0, "window_w": 960, "window_h": 720}),
         "21x9": ("21:9, 1680 x 720", {"widescreen": 1, "window_w": 1680, "window_h": 720})}
PHONES = {"phone_land": ("a phone held sideways (the touch build, 2532 x 1170 with its notch)", PHONE,
                         {"widescreen": 1, "window_w": 2532, "window_h": 1170}),
          "phone_port": ("a phone held upright (the touch build, 1170 x 2532: the picture above the controls)",
                         PORTRAIT, {"widescreen": 1, "window_w": 1170, "window_h": 2532})}
FLOWS_FAIL = r"\[flows\] FAIL"
TAB_ONLINE = 6  # the Start menu's Multiplayer tab at story 21: right 6 from Mario's (online_party_clip)


def esc(s):
    return re.sub(r"([\\.^$|?*+()\[\]{}])", r"\\\1", s)


def presses(dev, button, n=1, wait=20):
    """a pad button pressed n times by the pad or by dev (key, touch; the mouse's Start and Back the right click)"""
    out = []
    for _ in range(n):
        if dev == "pad":
            out += [f"press {button}", f"wait {wait}"]
        elif dev == "touch":
            out += [f"dev touch {dict(right='stick-right', left='stick-left').get(button, button)} 4",
                    f"dev wait {wait}"]
        elif dev == "mouse" and button in ("start", "b"):
            out += ["dev click 0.5 0.5 right", f"dev wait {wait}"]
        else:
            out += [f"dev key {button} 4", f"dev wait {wait}"]
    return out


def walk(dev, direction, frames):
    """Mario walked: the pad's stick, the keyboard's arrows (also the mouse row's walking), the touch stick"""
    if dev == "pad":
        return [f"hold {direction} {frames}"]
    if dev == "touch":
        return [f"dev touch stick-{direction} {frames}"]
    return [f"dev key {direction} {frames}"]


def online_page(dev, row):
    """Start > Multiplayer (the Online page) and its row `row` chosen: the pad and the keyboard with the cursor put
    on the row ($TTYD_ONLINE_ROW, as every online row has it); the mouse and a finger aim at it (orow:), a first
    click or tap moving the cursor there, a second choosing it"""
    target = "orow:" + row.replace(" ", "_")
    if dev in ("pad", "keys"):
        d = "pad" if dev == "pad" else "key"
        return (presses(d, "start", 1, 60) + presses(d, "right", TAB_ONLINE) + presses(d, "a", 1, 40)
                + ["shot row"] + presses(d, "a", 1, 60))
    if dev == "mouse":
        return ["dev click 0.5 0.5 right", "dev until menu 60", "dev wait 40", "dev click tab:online", "dev wait 50",
                "dev click tab:online", "dev wait 40", "shot row", f"dev click {target}", "dev wait 14",
                f"dev click {target}", "dev wait 60"]
    return (["dev touch start 4", "dev until menu 60", "dev wait 40"] + presses("touch", "right", TAB_ONLINE)
            + ["dev touch a 4", "dev wait 40", "shot row", f"dev finger {target}", "dev wait 14",
               f"dev finger {target}", "dev wait 60"])


def row_proof(dev, row):
    if dev in ("pad", "keys"):
        return rf"^\[online\] test: the cursor on '{esc(row)}'"
    return rf"\[flows\] (click|finger) orow:{esc(row.replace(' ', '_'))}: at "


def player_dev(variant):
    """the device the UI player plays by in a variant: pad, keys, mouse, touch (the phone sizes by touch)"""
    if variant.startswith("in_"):
        return variant[3:]
    if variant.startswith("size_") and variant[5:] in PHONES:
        return "touch"
    return "pad"


def dress(d, ui, variant, both=True):
    """a play's variant: languages on both games (text fit and translations checked), a size or a phone on the
    UI player `ui` (the one whose screens the row is about), a device's touch build"""
    players = d["online"]["players"]
    for p in players:
        p.setdefault("env", {})
    if variant.startswith("look_"):
        tag = variant[5:]
        if tag == "ja":
            d["versions"] = ["jp"]
        d["file_must_not"] = {}
        for p in players:
            p.setdefault("settings", {})["menu_language"] = LANGS[tag]
            p.setdefault("env", {}).update(TTYD_TEXT_FIT="{out}/fit.txt", TTYD_TR_MISS="{out}/tr_miss.txt")
            d["file_must_not"][f"{p['role']}/fit.txt"] = ["^over\t", "^english\t"]
            d["file_must_not"][f"{p['role']}/tr_miss.txt"] = [r"\S"]
        d["desc"] += (f" The same play with Paper Cut's menus in {tag} (menu_language {LANGS[tag]}"
                      + (", the Japanese release" if tag == "ja" else "") + ") on both games: every screen "
                      "pictured, its text measured (TTYD_TEXT_FIT: nothing drawn past its box or left in English) "
                      "and no line missing its translation (TTYD_TR_MISS)")
    elif variant.startswith("size_"):
        name = variant[5:]
        p = players[ui]
        if name in SIZES:
            what, settings = SIZES[name]
            p.setdefault("settings", {}).update(settings)
            d["desc"] += f" The same play at {what}, by a controller: every screen pictured, the port's boxes " \
                         "checked for overlap (TTYD_UI_OVERLAP)"
        else:
            what, dev, settings = PHONES[name]
            p.setdefault("settings", {}).update(settings)
            p["env"]["TTYD_TOUCH_DEVICE"] = dev
            p["build"] = "touch"
            d["ui_shots"] = True
            d["desc"] += f" The same play on {what}, by touch alone: every screen pictured, the port's boxes " \
                         "checked for overlap (TTYD_UI_OVERLAP)"
        p["env"]["TTYD_UI_OVERLAP"] = 1
        p["log_must_not"] = p.get("log_must_not", []) + [r"^\[ui-overlap\] .* over "]
    elif variant.startswith("in_"):
        dev = variant[3:]
        for p in (players if both else [players[ui]]):
            if dev == "touch":
                p["build"] = "touch"
                p["env"]["TTYD_TOUCH_DEVICE"] = PHONE
        d["desc"] += f" The same play by {WHO[dev]}" + (" on both games" if both else "")
    for p in players:
        p["log_must_not"] = list(dict.fromkeys(p.get("log_must_not", []) + [FLOWS_FAIL]))
    return d


# --------------------------------------------------------------------------------------------- Paper echoes

ECHO_ROW = "Multiplayer/Notes and echoes/Paper echoes"


def echoes_way(dev):
    """Start > Settings > Multiplayer on Paper echoes ($TTYD_PAUSE_ROW), switched on, the menu closed"""
    if dev == "pad":
        return TO_LABS + ["shot labs_off", "press right", "wait 30", "wait 20", "shot labs_on"] + OUT_OF_MENU
    return labs_by({"switch": "Paper echoes", "rows": []}, DEVS[dev], True)


def echoes(variant):
    base = json.load(open(os.path.join(OUT, "paper_echoes_record_show.json"), encoding="utf-8"))
    d = copy.deepcopy(base)
    dev = player_dev(variant)
    d["env"].pop("TTYD_SET_paper_echoes", None)
    d["env"]["TTYD_PAUSE_ROW"] = ECHO_ROW
    d["groups"] = ["labs_grad", "grad_e", "grad_echoes", "echoes", "online"]
    d["versions"] = ["us"]
    d["new"] = True
    d["timeout"] = 420
    d.pop("clip", None)
    host, guest = d["online"]["players"]
    way = echoes_way(dev)
    # (the value is shown in the menu language: German "An", so the look rows match the (1) alone)
    set_on = r"\[pause\] set Paper echoes: .*\(1\)$" if variant.startswith("look_") else r"\[pause\] set Paper echoes: On \(1\)"
    cursor = rf"\[pause\] row '{esc(ECHO_ROW)}': the cursor on it"
    # the recorder: the switch on, then the walk right and back
    host["input"] = ["until still 1200", "wait 20"] + way + walk(dev, "right", 160) + walk(dev, "left", 160) \
        + ["wait 500"]
    host["env"]["TTYD_EXIT_FRAMES"] = 2100
    host["expect_shots"] = ["labs_off", "labs_on"]
    # (the row is off at the start and turned on in play, so the host may log the start's off line first: no
    # failure)
    host["log_must_not"] = [x for x in host.get("log_must_not", []) if x != r"^\[echoes\] off"]
    # the viewer: the switch on, then it waits in the same room for the echo
    guest["input"] = ["until still 1200", "wait 20"] + way + ["wait 3800"]
    guest["env"]["TTYD_EXIT_FRAMES"] = 5200
    guest["expect_shots"] = ["labs_off", "labs_on"] + guest.get("expect_shots", [])
    for p in (host, guest):
        p["log_must"] = [cursor, set_on] + p.get("log_must", []) \
            + ([r"^\[flows\] ok: menu closed"] if dev != "pad" else [])
    d["desc"] = ("Paper echoes (the Lab echoes alone on, its setting off) on the stand-in relay: each game switches "
                 "Paper echoes on where a player does (Start > Settings > Multiplayer, its row; pictured off and "
                 "on); the recorder then walks Mario right and back in Rogueport's west side and its walk goes to "
                 "the stand-in's /echoes; the viewer, in the same room, fetches the area's echoes and plays one: a "
                 "faint paper silhouette of Mario walking the recorder's path, fading in and out. Shots: the row "
                 "off and on in each game, echo_60 (fading in), echo_180 (fully drawn).")
    d["log_must_not"] = []
    if variant == "play":
        d["groups"].append("review")
        return d
    return dress(d, 1, variant)


# ----------------------------------------------------------------------------------------- Party games online

PARTY_ROW = "Party..."
# the Versus picture (the grid's first, the cursor's at its start): gridAt(0) = (-180, 40) at 16:9 filling the
# window, 0.289 0.417; a phone held sideways (1266 x 585 points) 0.327 0.417 fitted to the window, 0.336 0.394 to
# its safe area: between them
VERSUS_AT = {"mouse": "0.289 0.417", "touch": "0.331 0.405"}


def party(variant):
    base = json.load(open(os.path.join(OUT, "online_party_clip.json"), encoding="utf-8"))
    d = copy.deepcopy(base)
    dev = player_dev(variant)
    d["env"]["TTYD_LABS"] = "online_party"
    d["env"]["TTYD_EXIT_FRAMES"] = 5400
    d["groups"] = ["labs_grad", "grad_online_party", "online"]
    d["versions"] = ["us"]
    d["new"] = True
    d["timeout"] = 600
    host, guest = d["online"]["players"]
    if dev in ("mouse", "touch"):
        host["env"].pop("TTYD_ONLINE_ROW", None)
    else:
        host["env"]["TTYD_ONLINE_ROW"] = PARTY_ROW
    if dev == "pad":
        pick = ["shot pictures", "press a", "wait 90"]
        close = presses("pad", "b", 2)
    elif dev == "keys":
        pick = ["shot pictures", "dev key a 4", "dev wait 90"]
        close = presses("key", "b", 2)
    elif dev == "mouse":
        pick = ["shot pictures", "dev click tile:0", "dev wait 90"]  # (the Versus picture, where it is drawn)
        close = presses("mouse", "b", 2)
    elif variant == "size_phone_port":
        pick = ["shot pictures", "dev touch a 4", "dev wait 90"]  # (upright the controls stay below the picture)
        close = presses("touch", "b", 2)
    else:
        # (sideways the controls are hidden under the Multiplayer page, flows_pc.c's devTouch: a finger on the
        # picture itself)
        pick = ["shot pictures", "dev finger tile:0", "dev wait 90"]
        close = presses("touch", "b", 2)
    host["input"] = ["wait_peer here 6000", "wait 400", "shot clip_start"] + online_page(dev, PARTY_ROW) + pick \
        + ["shot picked"] + close + ["wait 900", "shot clip_end", "wait 900"]
    host["expect_shots"] = ["row", "pictures", "picked"]
    host["log_must"] = [row_proof(dev, PARTY_ROW)] + [m for m in base["online"]["players"][0]["log_must"]
                                                       if "the cursor on" not in m]
    host["allow_failures"] = ["stuck"]
    # (a dwell, not the first command menu: the guest's Luigi side need not have a menu up in 1800 frames, the
    # host's side moving first)
    guest["input"] = ["wait_peer here 6000", "wait_seq 4 4500", "wait 120 # dwell", "shot versus", "wait 600"]
    guest["expect_shots"] = ["versus"]
    d["desc"] = ("Party games online (the Lab online_party alone on): two games linked in a relay room in "
                 "Rogueport's plaza; the host opens Start > Multiplayer, chooses Party... and the first picture "
                 "(Versus), and closes the menu; the versus fight begins on both games, the guest as Luigi's side. "
                 "Checked: Party... chosen, the picture menu opened, the pick sent (not refused by the Lab), the "
                 "guest following it, the host's fight set up and the guest joining it. Shots: the page on Party..., "
                 "the pictures, the pick's answer, the guest's ring.")
    if variant == "play":
        d["groups"].append("review")
        return d
    return dress(d, 0, variant, both=False)


# ------------------------------------------------------------------------------------ Each in their own game

OWN_ROW = "Each in their own game"


def own(variant):
    base = json.load(open(os.path.join(OUT, "online_own_clip.json"), encoding="utf-8"))
    d = copy.deepcopy(base)
    dev = player_dev(variant)
    d["env"]["TTYD_LABS"] = "online_own"
    d["env"]["TTYD_EXIT_FRAMES"] = 5400
    d["groups"] = ["labs_grad", "grad_online_own", "online"]
    # (online_own ships off and TTYD_LABS=all no longer turns it on: its switch on in every game, named where
    # testpass lint reads each game's own env)
    for t in [d] + d["online"]["players"]:
        t.setdefault("env", {})["TTYD_SET_lab_online_own"] = "1"
    d["versions"] = ["us"]
    d["new"] = True
    d["timeout"] = 600
    d.pop("clip", None)
    host, guest = d["online"]["players"]
    host["env"]["TTYD_SYNC_PICK"] = 1  # (the adventure together, as a room starts: the row turns it to each their own)
    if dev in ("mouse", "touch"):
        host["env"].pop("TTYD_ONLINE_ROW", None)
    else:
        host["env"]["TTYD_ONLINE_ROW"] = OWN_ROW
    d_ = {"pad": "pad", "keys": "key", "mouse": "mouse", "touch": "touch"}[dev]
    close = presses(d_, "b", 2) + ["dev until nomenu 400", "wait 30"]
    walk_rest = base["online"]["players"][0]["input"]
    walk_rest = walk_rest[walk_rest.index("shot clip_start") + 1:]
    if dev != "pad":  # (the host's own walk by its device: the keyboard's arrows for the mouse row too)
        walk_rest = [s for s in walk_rest if not s.startswith("hold left")]
        walk_rest = walk(dev, "left", 120) + walk_rest
    host["input"] = ["wait_peer here 6000", "wait 300"] + online_page(dev, OWN_ROW) + ["shot own_on"] + close \
        + walk_rest
    host["expect_shots"] = ["row", "own_on"]
    host["log_must"] = [row_proof(dev, OWN_ROW), r"^\[online\] each in their own game on from the Online page",
                        r"co-op: the host's pick -1 \(0, 0\)", "ghost: player 2 is here in gor_01"]
    # the guest: once the host's menu is done (its pick followed), its own walk, by the row's device on an input row
    gdev = dev if variant.startswith("in_") else "pad"
    g = base["online"]["players"][1]["input"]
    g = g[g.index("shot clip_start") + 1:]
    conv = []
    for s in g:
        m = re.match(r"^hold (left|right|up|down) (\d+)$", s)
        conv += walk(gdev, m.group(1), int(m.group(2))) if m else [s]
    guest["input"] = ["wait_peer here 6000", "wait 1200"] + conv
    # (a guest joins into the adventure together first, so its own walk before the host's switch is allowed:
    # the clip's "never walks its own" line is the together case's)
    guest["log_must_not"] = [x for x in guest.get("log_must_not", []) if x != "co-op: this guest walks its own character"]
    d["desc"] = ("Each in their own game online (the Lab online_own alone on): two games linked in a relay room in "
                 "Rogueport's plaza, the adventure together; the host opens Start > Multiplayer and turns Each in "
                 "their own game on (its answer pictured), closes the menu, and each walks their own Mario, the other "
                 "drawn as a ghost; the host walks out the east door to gor_02 alone while the guest stays. Checked: "
                 "the row chosen, the pick -1 sent and followed, not refused by the Lab, each game drawing the other, "
                 "the guest's game never going along. Needs the Online page's row.")
    if variant == "play":
        d["groups"].append("review")
        return d
    return dress(d, 0, variant, both=variant == "in_touch")


def own_off():
    base = json.load(open(os.path.join(OUT, "online_own_clip.json"), encoding="utf-8"))
    d = copy.deepcopy(base)
    d["env"]["TTYD_LABS"] = "none"
    d["env"]["TTYD_EXIT_FRAMES"] = 3600
    d["groups"] = ["labs_grad", "grad_online_own", "online", "labs_off"]
    d["versions"] = ["us"]
    d["new"] = True
    d["timeout"] = 420
    d.pop("clip", None)
    host, guest = d["online"]["players"]
    host["env"] = {"TTYD_SYNC_PICK": -1, "TTYD_ONLINE_ROW": OWN_ROW}
    host["input"] = ["wait_peer here 6000", "wait 300"] + online_page("pad", OWN_ROW)[:-2] + ["wait 60",
                                                                                              "shot own_absent"] \
        + presses("pad", "b", 2) + ["dev until nomenu 120", "wait 1200"]
    host["expect_shots"] = ["row", "own_absent"]
    host["log_must"] = [r"^\[online\] page: front", r"labs: online_own off: the host's pick refused"]
    host["log_must_not"] = [r"test: the cursor on 'Each in their own game'",
                            r"\[online\] each in their own game on", r"co-op: the host's pick -1 ", FLOWS_FAIL]
    guest["input"] = ["wait_peer here 6000", "wait 1800"]
    guest.pop("log_must", None)
    guest["log_must_not"] = [r"co-op: the host picked -1", FLOWS_FAIL]
    guest.pop("expect_shots", None)
    d["desc"] = ("Each in their own game online with every Lab off (TTYD_LABS=none): two games linked in a relay "
                 "room in Rogueport's plaza; the host's game picks each in their own game as a test's pick would "
                 "(TTYD_SYNC_PICK=-1): refused with the Lab's line, nothing sent; its Start > Multiplayer page, the "
                 "cursor asked for 'Each in their own game', has no such row (no cursor line; pictured); the guest "
                 "never hears a pick of -1")
    return d


def build():
    out = {}
    langs = [f"look_{t}" for t in LANGS]
    ins = [f"in_{k}" for k in DEVS]
    for v in ["play"] + langs + ins:
        out[f"grad_e_echoes_{v}"] = echoes(v)
    sizes = [f"size_{s}" for s in list(SIZES) + list(PHONES)]
    for v in ["play"] + langs + sizes + ins:
        out[f"grad_online_party_{v}"] = party(v)
        out[f"grad_online_own_{v}"] = own(v)
    out["grad_online_own_off"] = own_off()
    return out


MINE = [r"^grad_e_echoes_(play|look_[a-z]+|in_[a-z]+)$", r"^grad_online_party_", r"^grad_online_own_"]


def main():
    check = "--check" in sys.argv
    made = build()
    ours = {os.path.basename(p)[:-5] for p in glob.glob(os.path.join(OUT, "grad_*.json"))
            if any(re.match(m, os.path.basename(p)[:-5]) for m in MINE)}
    differ = []
    for name, d in made.items():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(keep_release(path, eventize(d)), indent=1, ensure_ascii=False) + "\n"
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
            print("gen_labs_grad_d: out of date:", ", ".join(differ[:20]))
            return 1
        return 0
    print(f"gen_labs_grad_d: {len(made)} scenarios ({len(differ)} written or dropped)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
