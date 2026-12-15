#!/usr/bin/env python3
"""Test rows for the remake models with Play as (REMAKE_CUSTOM_ANIMS.md first slice; REMAKE_MODES_AUDIT.md gaps 4
and 5): tests/port/testpass/remakeplay_<pick>.json, Aurora (offscreen), US, the player's dump ({remakedir}).

- luigi, peach, bowser: the pick on its remake model (remake_3d.cpp rowCovered logs "rowcover <file>_pc:
  remake model"): Rogueport's square walked, run, jumped, a talk, then a battle (Jump, Hammer, the foe's turn);
  stills of each. The retarget landed (all of Mario's 195 animations have a clip on their remake models), so
  they are drawn as the remake's own model all session; no move falls to a kind's stand-in
  (TTYD_REMAKE_MODEL_LOG lines "(kind)").
- brosattack: Brothers mode with Bros. Attacks, the remake on: Luigi on his remake model, Mario holds one model
  through the attack ("rowcover hold b_mario: the remake model through the attack").

  gen_remake_play_rows.py           write the rows
  gen_remake_play_rows.py --check   exit 1 if one is stale"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.normpath(os.path.join(HERE, "..", "..", "tests", "port", "testpass"))

# pick: (playable_luigi value, name, the GameCube model files its rowcover lines name)
PICKS = {
    "luigi": (1, "Luigi", ["c_luigi_pc"]),
    "peach": (2, "Peach", ["c_peach_pc", "c_peach_r_pc"]),
    "bowser": (3, "Bowser", ["c_koopa_pc", "c_koopa_r_pc"]),
}

SETTINGS = {
    "remake_models_on": 1,
    "remake_maps_on": 1,
    "texture_remake_icons": 1,
    "texture_remake_ui": 1,
    "texture_remake_hud": 1,
    "texture_remake_battle": 1,
    "texture_remake_tattle": 1,
    "skip_any_scene": 1,
    "background_input": 1,
}
NO_TEX_FAIL = "texture_replacement: (failed to load|could not|expected \\d+x\\d+|virtual read callback threw)"


def where(name, motion=None):
    rx = "^\\[input\\] frame \\d+: where %s\\s*\\n\\[input\\] where: map '\\w+', Mario at " % name
    if motion is not None:
        rx += "-?\\d+ -?\\d+ -?\\d+, .*motion %s," % motion
    return ["where " + name], rx


def field_and_battle():
    """gor_01: stand, walk, run, jump, a talk; then a battle in the sewers (Jump, Hammer, the foe's turn)"""
    inp = ["press_until_control b 900", "give 0x7", "give 0x8", "wait 60", "shot stand"]
    must = []
    w, r = where("walk", "1")
    inp += ["stick 50 0 45"] + w + ["shot walk"]
    must.append(r)
    w, r = where("run", "2")
    inp += ["stick -127 0 50"] + w + ["shot run", "wait 40", "press a", "wait 6"]
    must.append(r)
    w, r = where("jump")
    inp += w + ["shot jump_up", "wait 14", "shot jump_top", "wait 40", "walk_to npc 0 400", "wait 10", "press a",
                "wait 40"]
    must.append(r)
    w, r = where("talk")
    inp += w + ["shot talk_a", "wait 60", "shot talk_b", "press b", "wait 20", "press b", "wait 20", "press b",
                "wait 40", "practice warp tik_01", "wait_map tik_01 900", "wait 90", "battle", "wait_seq 4 1500",
                "wait_command mario 3600", "wait 30", "shot battle_ring", "press a", "wait 30", "press a", "wait 30",
                "press a", "wait 20", "shot jump_a", "wait 30", "shot jump_b", "wait_command partner 3600",
                "wait 30", "press a", "wait 30", "press a", "wait 30", "press a", "wait 60", "shot enemy_turn",
                "wait_command mario 3600", "wait 30", "stick 127 0 3", "wait 20", "press a", "wait 30", "press a",
                "wait 30", "press a", "wait 20", "shot hammer_a", "wait 30", "shot hammer_b", "wait 60", "end"]
    must.append(r)
    shots = ["stand", "walk", "run", "jump_top", "talk_a", "battle_ring", "jump_b", "enemy_turn", "hammer_b"]
    return inp, must, shots


def pick_row(pick):
    value, name, files = PICKS[pick]
    inp, must, shots = field_and_battle()
    # (no $TTYD_LABS: the run's house default has every feature on but a few that move others, the remake's
    # among them; a list would switch off every feature it doesn't name)
    alt = "|".join(files)
    # (the retarget landed: every one of Mario's animations has a clip on their remake model, so they are drawn
    # as it all session, never the GameCube's mid-move; their clips' names are their own, not M_)
    desc = ("Remake models, Play as %s: every one of Mario's 195 animations has a clip on %s's remake model (the "
            "retarget), so %s is drawn as the remake's model all session, never flipping to the GameCube's per "
            "move: Rogueport's square walked, run, jumped and a talk, then a sewer battle's Jump, the foe's turn "
            "and the Hammer. Stills for review" % (name, name, name))
    must += ["^\\[remake3d\\] rowcover (%s): remake model \\S+, all 195 of Mario's animations" % alt,
             "^\\[remake3d\\] (%s) \\S+ -> \\S+ \\S+ \\(table\\)" % alt]
    must_not = ["^\\[remake3d\\] rowcover (%s): GameCube" % alt,
                "^\\[remake3d\\] (%s) \\S+ -> \\S+ \\S+ \\(kind\\)" % alt]
    must.append("^\\[input\\] end$")
    must_not += [NO_TEX_FAIL, "OSPanic"]
    return {
        "desc": desc,
        "groups": ["remake_look", "remake_play"],
        "versions": ["us"],
        "backend": "offscreen",
        "new": True,
        "build": "touch",
        "user_from": "remake2d_prepare",
        "env": {
            "TTYD_REMAKE_ROOT": "{remakedir}",
            "TTYD_REMAKE_MODEL_LOG": "1",
            "TTYD_MAP": "gor_01",
            "TTYD_STORY": "405",
            "TTYD_PARTY": "1",
            "TTYD_AUTO_TEXT": "1",
            "TTYD_GOD": "1",
            "TTYD_EXIT_FRAMES": 9000,
        },
        "settings": dict(SETTINGS, playable_luigi=value, fast_travel=1),
        "input": inp,
        "expect_shots": shots,
        "log_must": must,
        "log_must_not": must_not,
        "timeout": 600,
    }


def bros_row():
    return {
        "desc": ("Remake models in Brothers mode with Bros. Attacks (gap 5): Luigi (c_luigi_pc) on his remake model "
                 "(the retarget: every one of Mario's animations has a clip); through a Bros. Attack Mario keeps the one model he started it with (the "
                 "rowcover hold line), never flipping mid-attack. Stills of the attack for review"),
        "groups": ["remake_look", "remake_play"],
        "versions": ["us"],
        "backend": "offscreen",
        "new": True,
        "build": "touch",
        "user_from": "remake2d_prepare",
        "env": {
            "TTYD_REMAKE_ROOT": "{remakedir}",
            "TTYD_MAP": "hei_01,w_bero",
            "TTYD_STORY": "25",
            "TTYD_PARTY": "1",
            "TTYD_EXIT_FRAMES": 6000,
            "TTYD_AUTO_BATTLE": 1,
            "TTYD_AUTO_BATTLE_ASSIST": 0,
            "TTYD_GOD": 1,
            "TTYD_AUTO_TEXT": 1,
            "TTYD_BADGES": "0x118,0x118",
            # (as lgb_bros_attacks__ta2_bros_leapfrog_pad, which reaches the attack: the CPU picks Leapfrog Stomp,
            # the pad presses its beats)
            "TTYD_AUTO_BROS": "leapfrog",
            "TTYD_FOE_HP": 20,
            "TTYD_P1_PRESS": "a@ac,b@ac",
            "TTYD_PAD_TYPE": "1:gc",
        },
        "settings": dict(SETTINGS, brothers_mode=1, brothers_luigi_partner=1, bros_attacks=2, ac_attack_assist=0),
        "input": ["wait 160", "battle", "wait_seq 4 1500", "wait_command any 1500", "wait 150", "shot attack_a",
                  "wait 30", "shot attack_b", "wait_bros 1 3000", "wait 20", "shot attack_c", "end"],
        "expect_shots": ["attack_a", "attack_b", "attack_c"],
        "log_must": ["^\\[bros\\] leapfrog \\((Mario|Luigi)'s turn",
                     "^\\[bros\\] leapfrog ends: ",
                     "^\\[remake3d\\] rowcover c_luigi_pc: remake model ",
                     "^\\[remake3d\\] rowcover hold \\S*mario\\S*: the remake model through the attack"],
        "log_must_not": ["^\\[remake3d\\] rowcover hold \\S*mario\\S*: the GameCube model", NO_TEX_FAIL, "OSPanic"],
        "timeout": 600,
    }


def main(argv):
    check = "--check" in argv
    rows = {"remakeplay_" + p: pick_row(p) for p in PICKS}
    rows["remakeplay_brosattack"] = bros_row()
    bad = 0
    for name, row in rows.items():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(row, indent=1, ensure_ascii=False) + "\n"
        old = open(path, encoding="utf-8").read() if os.path.exists(path) else None
        if old == text:
            continue
        if check:
            print("gen_remake_play_rows: %s is stale" % path)
            bad += 1
        else:
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
            print("gen_remake_play_rows: wrote " + name)
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
