#!/usr/bin/env python3
"""Writes the pm64_choreo_<partner>_<move> test pass scenarios (tests/port/testpass/): a Paper Mario 64
partner in a battle in the Rogueport Sewers (tik_01's battle 25: three Spinias), after Mario's jump, using one of
its four moves with captures every few frames through it (the stick held left, then A pressed now and then, so
every kind of action command runs), the rest of it and the enemies' turn (now and then at the partner: hurt), and
a last look a while later; and pm64_front_<partner> (swapped to the front) and pm64_win_<partner> (a won battle).
Needs $PAPERCUT_PM64_ROM. Re-run after changing the partners' list here.

usage: gen_pm64_choreo.py [--check]   (--check: write nothing, exit 1 if a scenario differs)"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scenario_write  # noqa: E402
from event_waits import eventize  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(REPO, "tests", "port", "testpass")

# name, TTYD_PARTY (the host first), the wheel test's id, its four moves (the battle menu's order)
PARTNERS = [
    ("goombario", "1,2,3,4,5,6,7", 9),
    ("kooper", "2,1,3,4,5,6,7", 10),
    ("bombette", "3,1,2,4,5,6,7", 11),
    ("parakarry", "4,1,2,3,5,6,7", 12),
    ("watt", "7,1,2,3,4,5,6", 13),
    ("sushie", "6,1,2,3,4,5,7", 14),
    ("lakilester", "5,1,2,3,4,6,7", 15),
    ("bow", "6,1,2,3,4,5,7", 16),
]

# the fight: three Spinias in the Rogueport Sewers (tik_01's battle table entry 25); joining by boss off
MAP, BATTLE, WHERE = "tik_01", "battle 25", "tik_01, battle 25: three Spinias"
# Goombario's Headbonk and Parakarry's Sky Dive are jumps: a Spinia's or Spania's spiked head counters them (0
# damage, the move cut short, no Stylish window), so their Stylish rows fight tik_15_05 (Magikoopas, a Paragoomba or a
# Hammer Bro: nothing spiky)
JUMP_BATTLE, JUMP_WHERE = "battle 18", "tik_01, battle 18: Magikoopas, a Paragoomba or a Hammer Bro"
JUMPERS = ("goombario", "parakarry")
SETTINGS = {"pm64_join": 0, "pm64_partners": 1, "pm64_met_all": 1}
LINKED = r"\[pm64\] TTYD_PM64_ROM: linked US"


def hit(name, move, tail=r"[1-9]"):
    """a move's hit as the PM64 log has it ("<Name>'s move <n> hit <target>: ...")"""
    return rf"\[pm64\] {name.capitalize()}'s move {move} hit \S+: {tail}"


# the hits each choreography scenario must log, by (partner, move 1-4) (a pattern for every damaging
# move; the log's move number is its own, not always the menu's)
HITS = {
    ("bombette", 1): [hit("bombette", 0)],
    ("bombette", 2): [hit("bombette", 1)],
    ("bombette", 3): [hit("bombette", 2)],
    ("bombette", 4): [hit("bombette", 3)],
    ("bow", 1): [hit("bow", 0)],
    ("bow", 4): [hit("bow", 3)],
    ("goombario", 4): [hit("goombario", 2, r".*charge [1-9]")],
    ("kooper", 1): [hit("kooper", 0)],
    ("kooper", 2): [hit("kooper", 1, r"[1-9]\d* damage"), hit("kooper", 1)],
    ("kooper", 3): [hit("kooper", 2, r".*dizzy [1-9]")],
    ("kooper", 4): [hit("kooper", 3, r"[1-9]\d* damage"), hit("kooper", 3)],
    ("parakarry", 4): [hit("parakarry", 3)],
    ("sushie", 1): [hit("sushie", 0)],
    # (Tidal Wave: its command is the buttons it shows, which the script's A presses never match, so it lands for
    #  0; the row is its choreography, the move landing)
    ("sushie", 3): [hit("sushie", 3, r"\d+ damage")],
    ("sushie", 4): [hit("sushie", 1)],
    ("watt", 1): [hit("watt", 0)],
    ("watt", 4): [hit("watt", 2, r".*atk [1-9]")],
}

# partners whose command is PM64's stick-flick mash (Bow's smack: let go of the stick held left, again and again)
FLICK = {"bow"}


def script(move, flick=False):
    s = ["wait 160", BATTLE, "wait 300", "shot idle",
         # Mario: Jump; then the partner's turn, its move list
         "press a", "wait 30", "press a", "wait 50", "press a",
         # (the partner's ring at rest on its moves, not a count: Mario's jump ran past 200 frames and the A for
         #  the move list landed before the menu, the down then on the ring, so every row fought with move 0; an A
         #  while the ring still spreads out is lost too)
         "until battle cursor=partner 1200",
         "shot front", "press a", "wait 40", "shot moves"]
    s += ["press down", "wait 10"] * move
    s += ["press a", "wait 40", "shot target", "press a"]
    k = 0
    if flick:  # flicks of the stick left (held 4 frames, let go 4) through the whole command
        for _ in range(28):
            s += ["stick -127 0 4", "wait 4", "shot m_%02d" % k]
            k += 1
    else:
        for _ in range(12):  # a held stick (Shell Toss, Spiny Flip...)
            s += ["stick -127 0 8", "shot m_%02d" % k]
            k += 1
    for _ in range(14 if flick else 30):  # then A now and then (timed and mashed commands)
        s += ["press a", "wait 6", "shot m_%02d" % k]
        k += 1
    for i in range(24):  # the rest of it, then the enemies' turn (at the partner, now and then: hurt)
        s += ["wait 12", "shot e_%02d" % i]
    s += ["wait 300", "shot later", "end"]
    return s


def front_script():
    """The partner in front (Y at Mario's menu swaps them), its first move, Mario's jump, then the enemies'
    turn at the one in front: hurt, captured often."""
    s = ["wait 160", BATTLE, "wait 300", "shot idle", "press y", "wait 60", "shot front",
         "press a", "wait 40", "press a", "wait 20"]
    for k in range(20):
        s += ["press a", "wait 8", "shot m_%02d" % k]
    s += ["wait 120", "press a", "wait 30", "press a", "wait 50", "press a", "wait 160"]
    for i in range(50):
        s += ["wait 8", "shot e_%02d" % i]
    s += ["wait 200", "shot later", "end"]
    return s


def win_script():
    """Turn after turn of Mario's jump and the partner's first move (A through every menu and command), the
    attack badges on, until the battle is won: the victory pose captured."""
    s = ["wait 160", BATTLE, "wait 300", "shot idle"]
    for i in range(150):
        s += ["press a", "wait 14"]
        if i % 3 == 2:
            s += ["shot v_%03d" % (i // 3)]
    s += ["wait 60", "shot later", "end"]
    return s


def stylish_script(battle=BATTLE):
    """Mario's jump, then the partner's first move with nothing pressed (the command passed for the player), the
    move captured now and then to its end."""
    s = ["wait 160", battle, "wait 300", "shot idle",
         "press a", "wait 30", "press a", "wait 50", "press a",
         "until battle cursor=partner 1200",
         "shot front", "press a", "wait 40", "shot moves", "press a", "wait 40", "shot target", "press a"]
    for k in range(30):
        s += ["wait 15", "shot m_%02d" % k]
    s += ["wait 300", "shot later", "end"]
    return s


def env(party, wheel, badges, frames):
    return {
        "TTYD_MAP": MAP,
        "TTYD_STORY": 405,
        "TTYD_PARTY": party,
        "TTYD_PARTY_RANK": 2,
        "TTYD_PM64_ROM": "{pm64rom}",
        "TTYD_PM64_LOG": 1,
        "TTYD_WHEEL_TEST": "%d,60" % wheel,
        "TTYD_BADGES": badges,
        "TTYD_EXIT_FRAMES": frames,
    }


def scenario(desc, party, wheel, script, frames, badges):
    return {
        "desc": desc,
        "groups": ["pm64_choreo"],
        "versions": ["us"],
        "env": env(party, wheel, badges, frames),
        "settings": dict(SETTINGS),
        "input": script,
        "expect_shots": ["idle"],
        "log_must": [LINKED],
        "timeout": 300,
    }


def write(name, sc):
    scenario_write.write_json(os.path.join(OUT, name + ".json"), eventize(sc))  # (event waits: event_waits.py)


def main():
    if "--check" in sys.argv:
        scenario_write.start_check()
    for name, party, wheel in PARTNERS:
        cap = name.capitalize()
        write("pm64_front_%s" % name, scenario(
            "Paper Mario 64 partners: %s swapped to the front (Y) in a battle in the Rogueport Sewers (%s), its "
            "first move, then the enemies' turn at it (hurt, captured often); written by "
            "tools/port/gen_pm64_choreo.py" % (cap, WHERE), party, wheel, front_script(), 2600, "0x118,0x118,0x118"))
        write("pm64_win_%s" % name, scenario(
            "Paper Mario 64 partners: %s and Mario win a battle in the Rogueport Sewers (%s), A through every "
            "turn with the attack badges on, the victory pose captured; written by "
            "tools/port/gen_pm64_choreo.py" % (cap, WHERE), party, wheel, win_script(), 3600,
            "0x118,0x118,0x118,0x104,0x104,0x104,0x105,0x105,0x105"))
    for name, party, wheel in PARTNERS:
        for move in range(4):
            write("pm64_choreo_%s_%d" % (name, move + 1), {
                "desc": "Paper Mario 64 partners: %s in front in a battle in the Rogueport Sewers (%s), its "
                        "move %d captured every few frames (PM64's choreography), then the enemies' turn at it "
                        "(hurt); written by tools/port/gen_pm64_choreo.py" % (name.capitalize(), WHERE, move + 1),
                "groups": ["pm64_choreo"],
                "versions": ["us"],
                "env": env(party, wheel, "0x118,0x118,0x118", 2600),
                "settings": dict(SETTINGS),
                "input": script(move, name in FLICK),
                "expect_shots": ["idle", "moves"],
                "log_must": [LINKED] + HITS.get((name, move + 1), []),
                "timeout": 240,
            })
    # the Stylish moves (pm64_stylish, on by default): each partner's first move, its command passed for the
    # player and its Stylish window pressed in time (TTYD_PM64_STYLISH_AUTO); and with the setting off, no window
    for name, party, wheel in PARTNERS + [("goombario_off", "1,2,3,4,5,6,7", 9)]:
        off = name.endswith("_off")
        cap = name.split("_")[0].capitalize()
        jump = name in JUMPERS
        sc = scenario(
            "Paper Mario 64 partners: %s's first move in a battle in the Rogueport Sewers (%s), the command passed "
            "for the player (ac_attack_assist 2), %s; written by tools/port/gen_pm64_choreo.py"
            % (cap, JUMP_WHERE if jump else WHERE, "Stylish moves off: no Stylish window" if off else
               "its Stylish window pressed in time (TTYD_PM64_STYLISH_AUTO): the Stylish and its turn"),
            party, wheel, stylish_script(JUMP_BATTLE if jump else BATTLE), 2600, "0x118,0x118,0x118")
        sc["groups"] = ["pm64_choreo", "pm64_stylish"]
        sc["settings"]["ac_attack_assist"] = 2
        if off:
            sc["settings"]["pm64_stylish"] = 0
            sc["log_must_not"] = [r"\[pm64\] Stylish window"]
        else:
            sc["env"]["TTYD_PM64_STYLISH_AUTO"] = 1
            sc["log_must"] += [r"\[pm64\] Stylish window: frames \d+-\d+", r"\[pm64\] Stylish!"]
        sc["expect_shots"] = ["idle", "moves"]
        write("pm64_stylish_%s" % name, sc)
    if scenario_write.checking():
        return scenario_write.finish_check("gen_pm64_choreo")
    return 0


if __name__ == "__main__":
    sys.exit(main())
