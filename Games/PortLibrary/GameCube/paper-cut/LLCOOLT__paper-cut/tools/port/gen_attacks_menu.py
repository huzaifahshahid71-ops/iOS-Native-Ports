#!/usr/bin/env python3
"""The menu-picked team attacks' rows (tests/port/testpass/tam_*.json): every Bros. Attack and every duo move
reached ONLY through the battle menu, as a player picks it: the command ring, the Bros. list or Mario's Jump or
Hammer list, the move, its target; no $TTYD_AUTO_BROS / $TTYD_AUTO_DUO, no auto battle. The beats' presses are
the timed ones ($TTYD_P1_PRESS), as the ta2_* rows have them. A pad row each; a mouse and a touch row for one
Bros. Attack and one duo move.

  gen_attacks_menu.py          (writes the rows)
"""
import json
import os

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(REPO, "tests", "port", "testpass")

BROS = ["leapfrog", "catapult", "pinwheel", "ember", "fault", "piggyback", "encore"]
BROS_NAMES = {"leapfrog": "Leapfrog Stomp", "catapult": "Catapult Hammer", "pinwheel": "Pinwheel Line",
              "ember": "Ember Fan", "fault": "Fault Line", "piggyback": "Piggyback Smash",
              "encore": "Spotlight Encore"}
# the duo moves: their partner's save (the ta2 rows'), Mario's half's list (jump or hammer)
DUO = {
    "twin_bonk": ("hei_01.s70.x0ac069", "jump"), "shell_stomp": ("hei_01.s70.p2.x0ac069", "jump"),
    "flutter_drop": ("hei_01.s70.p4.x0ac069", "jump"), "cloud_crush": ("hei_01.s70.p5.x0ac069", "jump"),
    "shade_smash": ("hei_01.s70.p6.x0ac069", "hammer"), "blast_bounce": ("hei_01.s70.p3.x0ac069", "jump"),
    "slap_smash": ("hei_01.s70.p7.x0ac069", "hammer"), "bonk_barrage": ("hei_01.s70.xf8f9ac", "jump"),
    "shell_quake": ("hei_01.s70.p2.xf8f9ac", "hammer"), "yoshi_rush": ("hei_01.s70.p4.xf8f9ac", "jump"),
    "gale_crush": ("hei_01.s70.p5.xf8f9ac", "jump"), "inferno_smash": ("hei_01.s70.p6.xf8f9ac", "hammer"),
    "mega_blast": ("hei_01.s70.p3.xf8f9ac", "jump"), "dizzy_smash": ("hei_01.s70.p7.xf8f9ac", "hammer"),
}
TOUCH_DEVICE = "2532x1170@460,141,0,141,63"
MUST_NOT = ["OSPanic", "\\bassert", "^\\[versus\\] the computer", "font: no glyph for", "\\[battle\\] command error"]


def ta2(name):
    with open(os.path.join(OUT, name + ".json"), encoding="utf-8") as f:
        return json.load(f)


def pick_steps(device, act, key):
    """the menu's steps, by the device: the ring to act, its list to key, A on it, A on the target"""
    if device == "pad":
        ring = [f"until battle cursor={act} 300"] if act == "jump" else [f"press_until_holds right battle cursor={act} 600"]
        return ring + [
            "wait 10", "shot 01_ring", "press a", "wait 30",
            f"press_until_holds down battle pick={key} 600",
            "wait 10", "shot 02_list", "press a", "wait 30", "shot 03_target", "press a",
        ]
    verb = "click" if device == "mouse" else "finger"
    # (the mouse points first, then clicks; a finger's first tap on an icon or row that isn't the cursor's turns
    # or moves to it, the next one picks it, as a click on the cursor's one does)
    turn = [f"dev {verb} bact:{act}", "dev wait 40"] if act != "jump" else []
    # (the ring at rest, its icons settled: where they are known; a few frames more, as a player's first tap on it:
    # one the frame it came to rest went to the camera, r_tw9)
    return ["until battle cursor=jump 300", "dev wait 10"] + turn + [
        f"until battle cursor={act} 300", "wait 10", "shot 01_ring", f"dev {verb} bact:{act}", "dev wait 30",
        f"dev hover brow:{key}" if device == "mouse" else f"dev finger brow:{key}", "dev wait 20",
        f"until battle pick={key} 300", "wait 10", "shot 02_list", f"dev {verb} brow:{key}", "dev wait 30",
        "shot 03_target", f"dev {verb} btgt:cur",
    ]


def bros_row(key, device):
    src = ta2(f"ta2_bros_{key}_{device}")
    env = {k: v for k, v in src["env"].items() if not k.startswith("TTYD_AUTO_BATTLE") and k != "TTYD_AUTO_BROS"}
    env["TTYD_EXIT_FRAMES"] = 7000
    if device == "touch":
        env["TTYD_TOUCH_DEVICE"] = TOUCH_DEVICE
    how = {"pad": "a controller (the stick turns the ring, A picks)", "mouse": "the mouse alone (hover, click)",
           "touch": "touch alone (a phone's screen: taps on the ring, the list and the enemy)"}[device]
    row = {
        "desc": f"Bros. Attacks picked by hand, {how}: Brothers mode with Luigi as the partner, Bros. Attacks "
                f"All at once; in a Petal Meadows battle Mario's command ring is turned to Bros., its list to "
                f"{BROS_NAMES[key]}, and A on it and on the target start it (no auto battle, no TTYD_AUTO_BROS); "
                f"its beats are pressed on their cues and it plays to its end",
        "groups": ["bros_attacks", "team_attacks", "attacks_menu", "review"],
        "versions": ["us"],
        "backend": "offscreen",
        "env": env,
        "settings": dict(src["settings"], menu_mouse=1),
        "start": src["start"],
        "input": ["wait 160", "battle", "wait_seq 4 1500", "until battle menu mario 1500", "wait 20",
                  "shot clip_start"] + pick_steps(device, "bros", key) +
                 ["wait_bros 1 3000", "wait 4", "shot clip_end", "end"],
        "expect_shots": ["01_ring", "02_list", "03_target"],
        "clip": {"from": "@clip_start", "to": "@clip_end", "frames": 6000, "step": 3,
                 "feature": f"Bros. Attacks: {BROS_NAMES[key]} picked from the Bros. list ({device})",
                 "shows": f"Mario's ring turned to Bros., the Bros. list down to {BROS_NAMES[key]}, its help, the "
                          f"target, then the attack to its end"},
        "log_must": [f"^\\[bros\\] {key} \\((Mario|Luigi)'s turn, one player\\)",
                     "^\\[bros\\] beat 1: (Mario|Luigi) \\w+ [012]",
                     "^\\[bros\\] hit: power [1-9]",
                     f"^\\[bros\\] {key} ends: [0-9] of [1-9] beats good"],
        "log_must_not": MUST_NOT,
        "timeout": 700,
        "new": True,
    }
    if device == "touch":
        row["build"] = "touch"
        row["settings"]["touch_move_hint"] = 1  # (the first-time note over the ring's top: a tap on it is the editor's)
    return row


def duo_row(key, device):
    start, act = DUO[key]
    src = ta2(f"ta2_duo_{key}")
    name = key.replace("_", " ").title()
    # (the choreography's beats, as the Bros. Attacks' rows press them: A on Mario's cue, B on the partner's, a
    # charge held from its cue until its zone)
    press = {"pad": "a@ac,b@acb,a@acstart..zone,b@acstart..zone",
             "mouse": "a+mouse@ac~-2,b+mouse@acb~-2,a+mouse@acstart..zone,b+mouse@acstart..zone",
             "touch": "a+touch@ac~-2,b+touch@acb~-2,a+touch@acstart..zone,b+touch@acstart..zone"}[device]
    env = {"TTYD_GOD": 1, "TTYD_AUTO_TEXT": 1, "TTYD_FOE_HP": 20, "TTYD_EXIT_FRAMES": 7000, "TTYD_P1_PRESS": press}
    if device == "touch":
        env["TTYD_TOUCH_DEVICE"] = TOUCH_DEVICE
    how = {"pad": "a controller", "mouse": "the mouse alone", "touch": "touch alone (a phone's screen)"}[device]
    where = "Jump" if act == "jump" else "Hammer"
    row = {
        "desc": f"Duo moves picked by hand, {how}: Duo moves Always (the setting; Off by default), in a Petal Meadows "
                f"battle with the partner out (the ta2 row's save, Ultra rank for the Ultra moves) Mario's ring "
                f"is turned to {where}, his {where} list down to {name} at its end, and A on it and on the target "
                f"start it (no auto battle, no TTYD_AUTO_DUO); both halves pressed on their cues (A Mario, B the "
                f"partner) and it plays to its end",
        "groups": ["duo", "team_attacks", "attacks_menu", "review"],
        "versions": ["us"],
        "backend": "offscreen",
        "env": env,
        "settings": {"duo_moves": 2, "ac_attack_assist": 0, "menu_mouse": 1},
        "start": start,
        "input": ["wait 60", "battle 0", "wait_seq 4 1200", "until battle menu mario 1500", "wait 20",
                  "shot clip_start"] + pick_steps(device, act, key) +
                 ["wait_duo 1 3000", "wait 30", "shot clip_end", "end"],
        "expect_shots": ["01_ring", "02_list", "03_target"],
        "clip": {"from": "@clip_start", "to": "@clip_end", "frames": 6000, "step": 3,
                 "feature": f"Duo moves: {name} picked from Mario's {where} list ({device})",
                 "shows": f"Mario's ring on {where}, the list down to {name} and its help, the target, then the "
                          f"duo move to its end, played as the Bros. Attacks are: a cue over each one at his moment, "
                          f"no meter; hit-stop and squash, Nice..Excellent, the shared victory hop on a run all good"},
        "log_must": [f"^\\[duo\\] {key} \\(Mario's turn, one player\\)",
                     "^\\[duo\\] half 1 hits: power [1-9]",
                     f"^\\[bros\\] {key} ends: [0-9] of [1-9] beats good"],  # (the choreography played it)
        "log_must_not": MUST_NOT,
        "timeout": 700,
        "new": True,
    }
    if device == "touch":
        row["build"] = "touch"
        row["settings"]["touch_move_hint"] = 1
    assert src["start"] == start, key
    return row


def main():
    rows = {}
    for k in BROS:
        rows[f"tam_bros_{k}_pad"] = bros_row(k, "pad")
    rows["tam_bros_catapult_mouse"] = bros_row("catapult", "mouse")
    rows["tam_bros_catapult_touch"] = bros_row("catapult", "touch")
    for k in DUO:
        rows[f"tam_duo_{k}_pad"] = duo_row(k, "pad")
    rows["tam_duo_twin_bonk_mouse"] = duo_row("twin_bonk", "mouse")
    rows["tam_duo_twin_bonk_touch"] = duo_row("twin_bonk", "touch")
    for name, row in rows.items():
        with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(row, f, indent=1, ensure_ascii=False)
            f.write("\n")
    print(f"{len(rows)} rows")


if __name__ == "__main__":
    main()
