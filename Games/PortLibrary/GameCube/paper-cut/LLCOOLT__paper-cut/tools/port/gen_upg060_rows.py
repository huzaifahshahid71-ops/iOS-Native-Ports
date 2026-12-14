#!/usr/bin/env python3
"""Writes the 0.5.1 -> 0.6.0 settings rows (tests/port/testpass/upg060_*.json, group "upgrade", headless):

  python tools/port/gen_upg060_rows.py

  upg060_settings_kept  this release starts on a 0.5.1 user folder: the settings.txt a 0.5.1 player has
                        (tests/port/upgrade/0.5.1/upg060/settings.txt: 139 settings changed from their defaults across
                        every page, the ones 0.6.0 merged or renamed included, the 0.5.x preset's marks, 0.5.1's
                        launcher_news_seen 501) and a saved card (the 0.4.1 fixture the other rows load). The save
                        loads and plays, every line of the file reads back as the player had it (settings_dump.txt, the
                        settings as read: nothing reset, clamped or dropped), the cut settings stay in the file, and
                        the What's new marks stay below this release (the card marks itself seen only when closed).
  upg060_audit          tools/port/upg060_audit.py: every 0.5.1 setting is still named in this release (but the four
                        that went on purpose) and the What's new card is due once.

Only what headless reads is checked here (settings.txt, settings_extra.c, the Labs' carry-over); the carry-overs
that live in the Aurora feature files (the Remake look, Remake rules, Cards, Badge presets, Story recap, Paper Mario
64 partners, the presets) have their own Aurora rows (remake_look_upgrade, cards_classic_upgrade, ...).
"""
import json
import os

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
FIXTURE = os.path.join(REPO, "tests", "port", "upgrade", "0.5.1", "upg060", "settings.txt")
OUT = os.path.join(REPO, "tests", "port", "testpass")
FIELDS = {"skip_intro", "text_speed", "run_speed", "ac_cue", "wide_hud"}  # headless.c's fixed fields


def fixture():
    out = {}
    for line in open(FIXTURE, encoding="utf-8"):
        k, eq, v = line.strip().partition("=")
        if eq:
            out[k] = v
    return out


def write(name, row):
    with open(os.path.join(OUT, name + ".json"), "w", newline="\n", encoding="utf-8") as f:
        json.dump(row, f, indent=1)
        f.write("\n")


def main():
    old = fixture()
    dump = []
    for k, v in old.items():
        kind = "field" if k in FIELDS else "extra"
        dump.append(f"(?m)^{kind}\\t{k}\\t{v}\\t")
    write("upg060_settings_kept", {
        "desc": "upgrade, settings and saves: this release starts headless on a 0.5.1 player's folder (139 settings off "
                "their defaults across every page, merged and renamed ones included, the 0.5.x preset's marks, "
                "launcher_news_seen 501) and a saved card: the save loads, every setting reads back as the player "
                "had it (nothing reset), the What's new marks stay below this release (due once; upg060_audit)",
        "groups": ["upgrade"],
        "versions": ["us"],
        "backend": "headless",
        "new": True,
        "user_files": [
            "tests/port/upgrade/0.5.1/upg060/settings.txt>settings.txt",
            "tests/port/upgrade/0.4.1/card1.gci>USA/Card A/01-G8ME-mariost_save_file.gci",
        ],
        "env": {
            "TTYD_LABS": None,
            "TTYD_LOAD_SAVE": "{out}/user/USA/Card A/01-G8ME-mariost_save_file.gci",
            "TTYD_LOAD_SAVE_SLOT": "0",
            "TTYD_AUTO_TEXT": "1",
            "TTYD_EXIT_FRAMES": 8000,
            "TTYD_SETTINGS_DUMP": "{out}/settings_dump.txt",
        },
        "input": ["wait_seq 2 3000", "press_until_control a 3000", "wait 120", "where", "end"],
        "log_must": [
            "^\\[input\\] where: map 'gor_01', Mario at",
            "^\\[input\\] end$",
        ],
        "log_must_not": ["^settings: .* left out", "^settings: no room"],
        "file_must": {"settings_dump.txt": dump},
        "timeout": 300,
    })
    write("upg060_audit", {
        "desc": "upgrade, the audit: tools/port/upg060_audit.py over the sources: every setting 0.5.1 declares is still "
                "read (the four that went on purpose named), and the launcher's What's new card is due once for a "
                "player whose launcher_news_seen is 501",
        "groups": ["upgrade"],
        "versions": ["us"],
        "backend": "headless",
        "new": True,
        "user_gen": [{"script": "tools/port/upg060_audit.py", "dest": "upg060_audit.txt"}],
        "env": {"TTYD_MAP": "gor_01", "TTYD_EXIT_FRAMES": 30},
        "file_must": {"user/upg060_audit.txt": ["^RESULT ok$"]},
        "file_must_not": {"user/upg060_audit.txt": ["^FAIL "]},
        "timeout": 120,
    })


if __name__ == "__main__":
    main()
