#!/usr/bin/env python3
"""Rows that show each Super Paper Mario Pixl animating ("Tippi doesn't flap its wings").

For every Pixl, in its partner's place (Lab spm_pixl_party) on the tester's own disc ($PAPERCUT_SPM_DISC):
  pixlanim_<pixl>_field   Mario stands (the Pixl's idle), then walks left (its walk): a shot every 6 frames
  pixlanim_<pixl>_battle  hei_01 battle 4, Mario's turn waiting (the Pixl's battle idle): a shot every 6 frames
and the Following Pixl (Lab spm_pixls) for Tippi and Tiptron: pixlanim_follow_<pixl>, standing then walking.
Each row's log names the animation the Pixl plays ("[spm] Pixl <name>: field|battle <want> plays <anim>");
Tippi's and Tiptron's must stand in S_2 (Super Paper Mario's guide.c idle: the wings beating), not S_1 (a rest
pose, the wings still).

  gen_pixlanim_rows.py   (writes tests/port/testpass/pixlanim_*.json)
"""
import json
import os

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(REPO, "tests", "port", "testpass")

# name, file, host party id, its place among that host's Pixls (spm_pixl_on_<host>), follower index (spm_pixl)
PIXLS = [
    ("tippi", "FRY_infom", 1, 1, 1),
    ("tiptron", "FRY_info2", 1, 2, 13),
    ("thoreau", "FRY_throw", 2, 1, None),
    ("barry", "FRY_count", 2, 2, None),
    ("thudley", "FRY_hipat", 3, 2, None),  # (Bobbery's and Vivian's since the spread: were Koops')
    ("cudge", "FRY_hummr", 6, 2, None),
    ("boomer", "FRY_bakudan", 3, 1, None),
    ("carrie", "FRY_move", 4, 1, None),
    ("dashell", "FRY_dash", 4, 2, None),
    ("fleep", "FRY_mekri", 5, 1, None),
    ("piccolo", "FRY_pkyrn", 5, 2, None),
    ("slim", "FRY_slit", 6, 1, None),
    ("dottie", "FRY_mini", 7, 1, None),
]
SHOTS = 10
STEP = 6
MUST_NOT = [
    r"\[tex\] draw skipped",
    r"^\[anim\] ",
    "not given to the game",
    r"^\[spm\] Pixl \S+: .* \(no alias: the fallback\)$",
    r"\[story\] STUCK",
    "drawn-model change",
]


def party(host):
    return ",".join(str(h) for h in [host] + [h for h in range(1, 8) if h != host])


def burst(tag, between):
    out = []
    for i in range(SHOTS):
        out.append(f"shot {tag}_{i:02d}")
        out += between
    return out


def shots(*tags):
    return [f"{t}_{i:02d}" for t in tags for i in range(SHOTS)]


def plays(name, where):
    """the Pixl's stand-in plays its own animation there; Tippi and Tiptron stand in S_2 (their wings beating)"""
    must = [rf"^\[spm\] Pixl {name.title()}: {where} \S+ plays \S+$"]
    if name in ("tippi", "tiptron"):
        must.append(rf"^\[spm\] Pixl {name.title()}: {where} PKR_S_1 plays S_2$")
    return must


def flaps(name, where):
    """Tippi's and Tiptron's S_1 is a rest pose, their wings still: never their standing look"""
    return [rf"^\[spm\] Pixl {name.title()}: {where} \S+ plays S_1$"] if name in ("tippi", "tiptron") else []


def field(name, host, k):
    return {
        "desc": f"Pixls animate (Tippi's wings): {name.title()} in partner {host}'s place (Lab "
                f"spm_pixl_party, the tester's own Super Paper Mario) in gor_01: Mario stands, a shot every {STEP} "
                f"frames of its idle, then walks left, a shot every {STEP} frames of its walk; the log names "
                f"each animation it plays",
        "groups": ["pixlanim"],
        "versions": ["us"],
        "new": True,
        "env": {"TTYD_STORY": 405, "TTYD_LABS": "spm_link,spm_pixl_party", "TTYD_SPM_SOURCE": "{spmdisc}",
                "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 4000, "TTYD_MAP": "gor_01", "TTYD_PARTY": party(host)},
        "settings": {"pm64_partners": 0, f"spm_pixl_on_{host}": k, "window_w": 1280, "window_h": 720},
        "input": ["wait 120", "press_until_control b 1500", "wait 30", "goto -330 0 340", "wait 240"]
                 + burst("idle", [f"wait {STEP}"])
                 + burst("walk", [f"stick -127 0 {STEP}"])
                 + ["where", "end"],
        "expect_shots": shots("idle", "walk"),
        "log_must": plays(name, "field"),
        "log_must_not": MUST_NOT + flaps(name, "field"),
        "timeout": 300,
    }


def battle(name, host, k):
    return {
        "desc": f"Pixls animate (Tippi's wings): {name.title()} in partner {host}'s place in battle "
                f"(hei_01 battle 4): Mario's turn waits, a shot every {STEP} frames of the Pixl's battle idle",
        "groups": ["pixlanim"],
        "versions": ["us"],
        "new": True,
        "env": {"TTYD_STORY": 405, "TTYD_LABS": "spm_link,spm_pixl_party", "TTYD_SPM_SOURCE": "{spmdisc}",
                "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 5000, "TTYD_MAP": "hei_01", "TTYD_PARTY": party(host)},
        "settings": {"pm64_partners": 0, f"spm_pixl_on_{host}": k, "window_w": 1280, "window_h": 720},
        "input": ["wait 160", "battle 4", "wait_seq 4 2500", "wait 300"]
                 + burst("btl", [f"wait {STEP}"])
                 + ["end"],
        "expect_shots": shots("btl"),
        "log_must": plays(name, "battle"),
        "log_must_not": MUST_NOT + flaps(name, "battle"),
        "timeout": 300,
    }


def follow(name, idx, k):
    return {
        "desc": f"Pixls animate (Tippi's wings): {name.title()} picked as the Following Pixl (Lab spm_pixls) "
                f"with Goombella out in gor_01; the Pixl party (on by default) folds the follower into "
                f"Goombella's place, so it stands in for her there: standing (a shot every {STEP} frames), then "
                f"walking",
        "groups": ["pixlanim"],
        "versions": ["us"],
        "new": True,
        "env": {"TTYD_STORY": 405, "TTYD_LABS": "spm_link,spm_pixls", "TTYD_SPM_SOURCE": "{spmdisc}",
                "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 4000, "TTYD_MAP": "gor_01", "TTYD_PARTY": "1"},
        "settings": {"spm_pixl": idx, "spm_pixl_on_1": k, "pm64_partners": 0, "window_w": 1280, "window_h": 720},
        "input": ["wait 120", "press_until_control b 1500", "wait 30", "goto -330 0 340", "wait 240"]
                 + burst("idle", [f"wait {STEP}"])
                 + burst("walk", [f"stick -127 0 {STEP}"])
                 + ["where", "end"],
        "expect_shots": shots("idle", "walk"),
        "log_must": [rf"^\[spm\] Pixl {name.title()}: in the field in partner 1's place"] + plays(name, "field"),
        "log_must_not": MUST_NOT,
        "timeout": 300,
    }


def main():
    rows = {}
    for name, _file, host, k, idx in PIXLS:
        rows[f"pixlanim_{name}_field"] = field(name, host, k)
        rows[f"pixlanim_{name}_battle"] = battle(name, host, k)
        if idx is not None:
            rows[f"pixlanim_follow_{name}"] = follow(name, idx, k)
    for n, r in rows.items():
        with open(os.path.join(OUT, n + ".json"), "w", newline="\n") as f:
            json.dump(r, f, indent=1)
            f.write("\n")
    print(len(rows), "rows")


if __name__ == "__main__":
    main()
