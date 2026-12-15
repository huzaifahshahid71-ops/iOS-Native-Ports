#!/usr/bin/env python3
"""Rows that measure each Super Paper Mario Pixl's animation speed ("Tippi does not flap its wings", "Piccolo is
way too fast": playtest2, owner 2026-11-24).

For every Pixl in its partner's place (Lab spm_pixl_party) on the tester's own disc ($PAPERCUT_SPM_DISC):
  pixlrate_<pixl>_field   gor_01: Mario stands (the Pixl's idle loop), then walks a square (its walk or run loop)
  pixlrate_<pixl>_battle  hei_01 battle 4, Mario's turn waiting (its battle idle loop)
  pixlrate_follow_tippi   the Following Pixl beside Mario (Lab spm_pixls with the party off: as a replay plays,
                          portSpmPixlPartyOn), Tippi standing then walking a square in gor_01
The game logs each stand and move loop's first whole loop as drawn (spm_pixl_party_pc.c rateWatch):
  [spm] Pixl <name>: rate: field|battle <anim> loop N frames in M retraces (R x, on time|OFF), B beats,
        a beat F drawn frames (seen|BLUR), reach X, biggest step Y
Each row must see its loops "on time" (the retraces the loop's length at its rate says) with every beat "seen" (over
16 drawn frames or more: Tippi's wings beat over 15, 12 and 9 at SPM's own speed, Piccolo's over 10 and 8, all a
blur); an "OFF" or a "BLUR" fails it, and a build without the measure (before 060-pixlanimrate) fails on the
missing lines.

  gen_pixlrate_rows.py   (writes tests/port/testpass/pixlrate_*.json)
"""
import json
import os

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(REPO, "tests", "port", "testpass")

# name, host party id, its place among that host's Pixls (spm_pixl_on_<host>): gen_pixlanim_rows.py's
PIXLS = [
    ("tippi", 1, 1),
    ("tiptron", 1, 2),
    ("thoreau", 2, 1),
    ("barry", 2, 2),
    ("thudley", 3, 2),
    ("cudge", 6, 2),
    ("boomer", 3, 1),
    ("carrie", 4, 1),
    ("dashell", 4, 2),
    ("fleep", 5, 1),
    ("piccolo", 5, 2),
    ("slim", 6, 1),
    ("dottie", 7, 1),
]
MUST_NOT = [
    r"\[tex\] draw skipped",
    r"^\[anim\] ",
    "not given to the game",
    r"\[story\] STUCK",
    "drawn-model change",
    r"^\[spm\] Pixl \S+: rate: .*\b(OFF|BLUR)\b",
]
# a square walk, a side each (the partner follows at a walk or run all the way: one whole loop of it watched)
SQUARE = ["stick -127 0 150", "stick 0 -127 150", "stick 127 0 150", "stick 0 127 150"]


def party(host):
    return ",".join(str(h) for h in [host] + [h for h in range(1, 8) if h != host])


def rate(name, where, anim):
    return (rf"^\[spm\] Pixl {name.title()}: rate: {where} {anim} loop \d+ frames in \d+ retraces "
            rf"\(\d\.\d\dx, on time\), \d+ beats?, a beat \d+\.\d drawn frames \(seen\)")


def field(name, host, k):
    return {
        "desc": f"Pixl animation speed: {name.title()} in partner {host}'s place (Lab spm_pixl_party, the tester's "
                f"own Super Paper Mario) in gor_01: Mario stands (its idle loop), then walks a square (its walk or "
                f"run loop); each loop's first whole loop measured, on time at its slowed rate and every beat over "
                f"16 drawn frames or more",
        "groups": ["pixlrate"],
        "versions": ["us"],
        "new": True,
        "env": {"TTYD_STORY": 405, "TTYD_LABS": "spm_link,spm_pixl_party", "TTYD_SPM_SOURCE": "{spmdisc}",
                "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 4000, "TTYD_MAP": "gor_01", "TTYD_PARTY": party(host)},
        "settings": {"pm64_partners": 0, f"spm_pixl_on_{host}": k, "window_w": 1280, "window_h": 720},
        "input": ["wait 120", "press_until_control b 1500", "wait 30", "goto -330 0 340", "wait 700",
                  "shot idle"] + SQUARE + SQUARE + ["shot walked", "end"],
        "expect_shots": ["idle", "walked"],
        "log_must": [rate(name, "field", r"S_\d"), rate(name, "field", r"(W|R)_1")],
        "log_must_not": MUST_NOT,
        "timeout": 300,
    }


def battle(name, host, k):
    return {
        "desc": f"Pixl animation speed: {name.title()} in partner {host}'s place in battle (hei_01 battle 4): "
                f"Mario's turn waits; its battle idle loop measured, on time at its slowed rate and every beat over "
                f"16 drawn frames or more",
        "groups": ["pixlrate"],
        "versions": ["us"],
        "new": True,
        "env": {"TTYD_STORY": 405, "TTYD_LABS": "spm_link,spm_pixl_party", "TTYD_SPM_SOURCE": "{spmdisc}",
                "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 5000, "TTYD_MAP": "hei_01", "TTYD_PARTY": party(host)},
        "settings": {"pm64_partners": 0, f"spm_pixl_on_{host}": k, "window_w": 1280, "window_h": 720},
        "input": ["wait 160", "battle 4", "wait_seq 4 2500", "wait 720", "shot btl", "end"],
        "expect_shots": ["btl"],
        "log_must": [rate(name, "battle", r"\S+")],
        "log_must_not": MUST_NOT,
        "timeout": 300,
    }


def follow_tippi():
    return {
        "desc": "Pixl animation speed: Tippi the Following Pixl beside Mario (Lab spm_pixls, the Pixl party off "
                "for the run, as a replay has it) in gor_01 with Goombella out: she follows Mario; standing (her "
                "S_2, wings beating) then walking a square, each loop's first whole loop measured, on time at "
                "its slowed rate and every beat over 16 drawn frames or more",
        "groups": ["pixlrate"],
        "versions": ["us"],
        "new": True,
        "env": {"TTYD_STORY": 405, "TTYD_LABS": "spm_link,spm_pixls,-spm_pixl_party", "TTYD_SPM_SOURCE": "{spmdisc}",
                "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 4000, "TTYD_MAP": "gor_01", "TTYD_PARTY": "1"},
        "settings": {"spm_pixl": 1, "pm64_partners": 0, "window_w": 1280, "window_h": 720},
        "input": ["wait 120", "press_until_control b 1500", "wait 30", "goto -330 0 340", "wait 700",
                  "shot idle"] + SQUARE + SQUARE + ["shot walked", "end"],
        "expect_shots": ["idle", "walked"],
        "log_must": [r"^\[spm\] Pixl Tippi: follows Mario in gor_01", rate("tippi", "follow", "S_2"),
                     rate("tippi", "follow", r"(W|R)_1")],
        "log_must_not": MUST_NOT + [r"^\[spm\] Pixl Tippi: in the field in partner 1's place"],
        "timeout": 300,
    }


def main():
    rows = {"pixlrate_follow_tippi": follow_tippi()}
    for name, host, k in PIXLS:
        rows[f"pixlrate_{name}_field"] = field(name, host, k)
        rows[f"pixlrate_{name}_battle"] = battle(name, host, k)
    for n, r in rows.items():
        with open(os.path.join(OUT, n + ".json"), "w", newline="\n") as f:
            json.dump(r, f, indent=1)
            f.write("\n")
    print(len(rows), "rows")


if __name__ == "__main__":
    main()
