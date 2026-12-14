"""Writes the PM64 partner move timing rows: tests/port/testpass/pm64ac_*.json, group "pm64ac" (playtest 1: Electro
Dash took longer, Smack's and Spiny Surge's meters wouldn't fill, Goombario sank into the floor in his jumps, the
win rows didn't show).

The rule they check: a community animation's length never changes a move's timing. Each move's action command
(its window, mash rate, bar fill and time) and the move's whole length are PM64's, as in 0.6.0.

  pm64ac_<who>_<look>     every move of one partner at Ultra rank, the commands Automatic, in both looks (look
                          "ttyd": $TTYD_PM64_POSES=1, the community models; "pm64": the sprites). The log has each
                          command's parameters and run ("[ac] command N params ... ran F frames", battle_ac.c) and
                          each move's length ("[movesweep] ... back to the menu (F frames)"), the numbers
                          tools/port/pm64ac_table.py lays against 0.6.0's.
  pm64ac_mash_<move>      a stick or button meter mashed at a person's pace (mash3: 10 presses a second), no
                          assist: the meter must fill (a success).
  pm64ac_headbonk_shots   Goombario's Headbonk in the TTYD look, a still every 4 frames through the jumps.
  pm64ac_win_<who>        a won fight with each partner in the TTYD look: the still 180 frames into its end shows
                          the partner's win row (PB_WIN, Bombette's PB24); the log names the row drawn.

usage: gen_pm64ac.py [--check]
"""
import json
import os
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(REPO, "tests", "port", "testpass")

# (tag, name, PM64 partner number, TTYD host party slot)
PM64 = [
    ("goombario", "Goombario", 1, 1),
    ("kooper", "Kooper", 2, 2),
    ("bombette", "Bombette", 3, 3),
    ("parakarry", "Parakarry", 4, 4),
    ("watt", "Watt", 5, 7),
    ("sushie", "Sushie", 6, 6),
    ("lakilester", "Lakilester", 7, 5),
    ("bow", "Bow", 8, 6),
]
EVERY = {
    "goombario": ["Headbonk", "Tattle", "Charge", "Multibonk"],
    "kooper": ["Shell Toss", "Power Shell", "Dizzy Shell", "Fire Shell"],
    "bombette": ["Body Slam", "Bomb", "Power Bomb", "Mega Bomb"],
    "parakarry": ["Sky Dive", "Shell Shot", "Air Lift", "Air Raid"],
    "watt": ["Electro Dash", "Power Shock", "Turbo Charge", "Mega Shock"],
    "sushie": ["Belly Flop", "Squirt", "Water Block", "Tidal Wave"],
    "lakilester": ["Spiny Flip", "Hurricane", "Spiny Surge", "Cloud Nine"],
    "bow": ["Smack", "Outta Sight", "Spook", "Fan Smack"],
}
# the meters mashed by hand: (row tag, partner tag, move, presses)
MASH = [
    ("smack", "bow", "Smack", "left+full+mash3"),
    ("fan_smack", "bow", "Fan Smack", "left+full+mash3"),
    ("spiny_surge", "lakilester", "Spiny Surge", "left+full+mash3"),
    ("fire_shell", "kooper", "Fire Shell", "left+full+mash3"),
    ("air_raid", "parakarry", "Air Raid", "left+full+mash3"),
    ("power_shock", "watt", "Power Shock", "a+mash3"),
    ("dizzy_shell", "kooper", "Dizzy Shell", "a+mash3"),
    ("air_lift", "parakarry", "Air Lift", "a+mash3"),
]
SWEEP_INPUT = ["wait_live", "wait 160", "maxfp 99", "fp 99", "rank 2", "battle 25", "wait_seq 4 2500", "wait_seq 2 30000",
               "wait 30", "end"]
# (wait_live first: TTYD_WHEEL_TEST picks once the field is on screen; a fresh pipeline cache holds the fade in)
WIN_INPUT = ["wait_live", "wait 160", "rank 2", "battle 25", "wait_seq 4 2500", "wait_seq 2 30000", "wait 60", "end"]


def party(host):
    return ",".join(str(p) for p in [host] + [p for p in range(1, 8) if p != host])


def base_env(number, host):
    return {
        "TTYD_MAP": "tik_01",
        "TTYD_STORY": 405,
        "TTYD_PARTY": party(host),
        "TTYD_PARTY_RANK": 2,
        "TTYD_WHEEL_TEST": f"{8 + number},90",
        "TTYD_PM64_ROM": "{pm64rom}",
        "TTYD_PM64_LOG": 1,
        "TTYD_AC_LOG": 1,
        "TTYD_AUTO_TEXT": 1,
    }


SETTINGS = {"pm64_join": 0, "pm64_partners": 1, "pm64_met_all": 1, "hold_to_mash": 0}


def sweep(tag, name, number, host, look):
    env = base_env(number, host)
    env.update({
        "TTYD_PM64_POSES": "1" if look == "ttyd" else "0",
        "TTYD_AUTO_BATTLE": 1,
        "TTYD_AUTO_BATTLE_ASSIST": 2,
        "TTYD_AUTO_BATTLE_TURNS": 200,
        "TTYD_MOVE_SWEEP": 1,
        "TTYD_MOVE_SWEEP_ONLY": ",".join(EVERY[tag]),
        "TTYD_GOD": 1,
        "TTYD_FOE_HP": 999,
        "TTYD_MOVE_SWEEP_IMMUNE": 1,
    })
    must = ["\\[pm64\\] TTYD_PM64_ROM: linked"]
    for m in EVERY[tag]:
        # (each move's own length; a move that can end the fight (Hurricane blows them off, Spook scares them
        # off) ends the sweep there, so the moves after it in the list may not come)
        if m == "Fan Smack":
            continue  # (after Spook in the list: the fight is over; its own row is pm64ac_mash_fan_smack)
        must.append("^\\[movesweep\\] \\S+ '" + m + "' \\(row \\d+ of \\d+, rank 2\\): the move took \\d+ frames$")
    return {
        "desc": f"PM64 move timing ({'TTYD look, the community models' if look == 'ttyd' else 'the PM64 sprites'}): "
                f"{name}'s every move ({', '.join(EVERY[tag])}) at Ultra rank, the commands Automatic, in the "
                "Rogueport Sewers (tik_01, battle 25); each command's parameters and run and each move's length "
                "logged for pm64ac_table.py against 0.6.0's (a community animation never changes them). "
                "Written by tools/port/gen_pm64ac.py",
        "groups": ["pm64", "pm64ac"],
        "versions": ["us"],
        "new": True,
        "env": env,
        "settings": dict(SETTINGS),
        "input": list(SWEEP_INPUT),
        "log_must": must,
        "log_must_not": ["\\[movesweep\\] .*STUCK", "\\[story\\] STUCK"],
        "timeout": 900,
    }


def mash(row, tag, move, keys):
    number, host = next((n, h) for t, _, n, h in PM64 if t == tag)
    env = base_env(number, host)
    env.update({
        "TTYD_PM64_POSES": "1",
        "TTYD_AUTO_BATTLE": 1,
        "TTYD_AUTO_BATTLE_ASSIST": 0,
        "TTYD_AUTO_BATTLE_TURNS": 200,
        "TTYD_MOVE_SWEEP": 1,
        "TTYD_MOVE_SWEEP_ONLY": move,
        "TTYD_GOD": 1,
        "TTYD_FOE_HP": 999,
        "TTYD_MOVE_SWEEP_IMMUNE": 1,
        "TTYD_EXIT_FRAMES": 9000,
        "TTYD_P1_PRESS": keys + "@acstart+400",
    })
    return {
        "desc": f"PM64 move timing: {move}'s meter mashed at a person's pace ({keys}: 10 presses a second), no "
                "assist, the TTYD look: the meter fills, a success, as in 0.6.0 and PM64. Written by "
                "tools/port/gen_pm64ac.py",
        "groups": ["pm64", "pm64ac"],
        "versions": ["us"],
        "new": True,
        "env": env,
        "settings": dict(SETTINGS, ac_attack_assist=0, ac_guard_assist=0),
        "input": ["wait_live", "wait 160", "maxfp 99", "fp 99", "rank 2", "battle 25", "wait_seq 4 2500", "wait_battle 7000",
                  "wait_seq 2 3000", "wait 60", "end"],
        "log_must": [
            "\\[pm64\\] TTYD_PM64_ROM: linked",
            "^\\[movesweep\\] \\S+ '" + move + "' \\(row \\d+ of \\d+, rank 2\\): used$",
            # (Bow's meters are over before the script reads them, so the command's own line isn't logged: her
            # slaps' line says the meter's fill)
            "^\\[pm64\\] Bow: " + move + ", gauge 100," if tag == "bow" else
            "^\\[ac\\] command 6 of unit kind (?!222)\\d+: result 2 \\(success\\), auto 0, out ",
        ],
        "log_must_not": ["\\[movesweep\\] .*STUCK", "\\[story\\] STUCK"],
        "timeout": 600,
    }


def headbonk():
    env = base_env(1, 1)
    env.update({
        "TTYD_PM64_POSES": "1",
        "TTYD_AUTO_BATTLE": 1,
        "TTYD_AUTO_BATTLE_ASSIST": 2,
        "TTYD_AUTO_BATTLE_TURNS": 200,
        "TTYD_MOVE_SWEEP": 1,
        "TTYD_MOVE_SWEEP_ONLY": "Headbonk,Multibonk",
        "TTYD_GOD": 1,
        "TTYD_FOE_HP": 999,
        "TTYD_MOVE_SWEEP_IMMUNE": 1,
        "TTYD_BATTLE_SHOTS": 4,
    })
    return {
        "desc": "Goombario's Headbonk and Multibonk in the TTYD look (the community model), a still every 4 frames: "
                "his jumps stay above the floor (playtest 1: he sank into it). Written by tools/port/gen_pm64ac.py",
        "groups": ["pm64", "pm64ac"],
        "versions": ["us"],
        "new": True,
        "env": env,
        "settings": dict(SETTINGS),
        "input": list(SWEEP_INPUT),
        "shots_partial": True,
        "expect_shots": ["battle_01_start"],
        "log_must": ["^\\[movesweep\\] \\S+ 'Headbonk' \\(row \\d+ of \\d+, rank 2\\): back to the menu"],
        "log_must_not": ["\\[movesweep\\] .*STUCK", "\\[story\\] STUCK"],
        "timeout": 900,
    }


def win(tag, name, number, host):
    env = base_env(number, host)
    env.update({
        "TTYD_PM64_POSES": "1",
        "TTYD_AUTO_BATTLE": 1,
        "TTYD_AUTO_BATTLE_ASSIST": 2,
        "TTYD_AUTO_BATTLE_TURNS": 200,
        "TTYD_GOD": 1,
        "TTYD_BATTLE_SHOTS": 900,
        # (the partner's own first attack each turn, through the menu: the auto-battle's computer may pick the
        # host's TTYD move for a PM64 partner, which crashed Watt's and Parakarry's fights)
        "TTYD_MOVE_SWEEP": 1,
        "TTYD_MOVE_SWEEP_ONLY": EVERY[tag][0],
        "TTYD_MOVE_SWEEP_WIN": 1,
    })
    row = "PB24" if tag == "bombette" else "PB_WIN"
    return {
        "desc": f"{name}'s win row in the TTYD look: a won fight in the Rogueport Sewers (tik_01, battle 25); 180 "
                f"frames into its end the still shows {row}, and the log names it drawn while the results are up "
                "(playtest 1: the win rows hardly showed). Written by tools/port/gen_pm64ac.py",
        "groups": ["pm64", "pm64ac"],
        "versions": ["us"],
        "new": True,
        "env": env,
        "settings": dict(SETTINGS),
        "input": list(WIN_INPUT),
        "shots_partial": True,
        "expect_shots": ["battle_01_end"],
        "log_must": ["^\\[pm64\\] win row: " + name + " plays " + row + "$"],
        "log_must_not": ["\\[story\\] STUCK"],
        "timeout": 600,
    }


def auto(tag, name, number, host):
    """the auto-battle's computer with a PM64 partner: its own moves only, never the host's TTYD moves"""
    r = win(tag, name, number, host)
    env = r["env"]
    for k in ("TTYD_MOVE_SWEEP", "TTYD_MOVE_SWEEP_ONLY", "TTYD_MOVE_SWEEP_WIN"):
        env.pop(k, None)
    own = "|".join(EVERY[tag])
    r["desc"] = (f"The auto-battle's computer fights with {name} in the TTYD look: each turn one of {name}'s own PM64 "
                 "moves, never the host's TTYD move (the computer had picked Mini-Egg and the like, which crashed). "
                 "Written by tools/port/gen_pm64ac.py")
    r["log_must"] = ["^\\[battle log\\] " + name + ": (" + own + ")$"] + r["log_must"]
    r["log_must_not"] = r["log_must_not"] + ["^\\[battle log\\] " + name + ": (?!(" + own + ")$)",
                                             "Unhandled exception|EXCEPTION"]
    return r


def stills(row, tag, moves, look, every, why, press=None):
    number, host = next((n, h) for t, _, n, h in PM64 if t == tag)
    env = base_env(number, host)
    env.update({
        "TTYD_PM64_POSES": "1" if look == "ttyd" else "0",
        "TTYD_AUTO_BATTLE": 1,
        "TTYD_AUTO_BATTLE_ASSIST": 0 if press else 2,
        "TTYD_AUTO_BATTLE_TURNS": 200,
        "TTYD_MOVE_SWEEP": 1,
        "TTYD_MOVE_SWEEP_ONLY": moves,
        "TTYD_GOD": 1,
        "TTYD_FOE_HP": 999,
        "TTYD_MOVE_SWEEP_IMMUNE": 1,
        "TTYD_BATTLE_SHOTS": every,
    })
    if press:
        env["TTYD_P1_PRESS"] = press
    return {
        "desc": f"PM64 partners in pictures ({'the TTYD look' if look == 'ttyd' else 'the PM64 sprites'}): {why}; a "
                f"still every {every} frames of the fight. Written by tools/port/gen_pm64ac.py",
        "groups": ["pm64", "pm64ac"],
        "versions": ["us"],
        "new": True,
        "env": env,
        "settings": dict(SETTINGS, ac_attack_assist=0) if press else dict(SETTINGS),
        "input": list(SWEEP_INPUT),
        "shots_partial": True,
        "expect_shots": ["battle_01_start"],
        "log_must": ["^\\[movesweep\\] \\S+ '" + moves.split(",")[0] + "' \\(row \\d+ of \\d+, rank 2\\): the move took \\d+ frames$"],
        "log_must_not": ["\\[movesweep\\] .*STUCK", "\\[story\\] STUCK"],
        "timeout": 900,
    }


def rows():
    out = {}
    for tag, name, number, host in PM64:
        for look in ("ttyd", "pm64"):
            out[f"pm64ac_{tag}_{look}"] = sweep(tag, name, number, host, look)
        out[f"pm64ac_win_{tag}"] = win(tag, name, number, host)
        out[f"pm64ac_auto_{tag}"] = auto(tag, name, number, host)
    for row, tag, move, keys in MASH:
        out[f"pm64ac_mash_{row}"] = mash(row, tag, move, keys)
    out["pm64ac_headbonk_shots"] = headbonk()
    for look in ("ttyd", "pm64"):
        out[f"pm64ac_spiny_surge_shots_{look}"] = stills(
            "spiny_surge", "lakilester", "Spiny Surge", look, 3,
            "Lakilester's Spiny Surge mashed at a person's pace (left+full+mash3): a spiny lifted as the stick goes "
            "over and thrown as it comes back, each flying on its own, a stream (PM64's SPINY_SURGE_HOLD and _THROW); "
            "in the TTYD look TTYD's own curled Spiny, the egg its Lakitus throw (c_jugemu JGM_P_1), not a walking Spiny or PM64's sprite", "left+full+mash3@acstart+400")
        out[f"pm64ac_air_raid_shots_{look}"] = stills(
            "air_raid", "parakarry", "Air Raid", look, 4,
            "Parakarry's Air Raid: after the hits he comes back from his own side's edge, 50 up, off the screen (PM64's "
            "SetActorPos -200, 50), and flies home")
        for tag, name in (("watt", "Watt"), ("bow", "Bow")):
            out[f"pm64ac_float_{tag}_{look}"] = stills(
                "float", tag, EVERY[tag][0], look, 20,
                f"{name} floats at home in battle, 20 up as in PM64 (partner_dma.c)"
                + (", bobbing 3 either way (watt.c WattFXUpdate)" if tag == "watt" else ""))
    return out


def main():
    check = "--check" in sys.argv
    bad = 0
    for name, s in rows().items():
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(s, indent=1, ensure_ascii=False) + "\n"
        if check:
            if not os.path.exists(path) or open(path, encoding="utf-8").read() != text:
                print("out of date:", path)
                bad = 1
            continue
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
    return bad


if __name__ == "__main__":
    sys.exit(main())
