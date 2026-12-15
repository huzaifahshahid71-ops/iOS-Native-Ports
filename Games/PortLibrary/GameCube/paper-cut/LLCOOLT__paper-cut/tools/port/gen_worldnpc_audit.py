#!/usr/bin/env python3
"""Rows worldnpc_audit_<room>: the lint that Paper Cut's own people in the story's rooms never take the story's A
(port/include/port/world_npc_clear.h). Each row warps into one room where one of ours stands (the Modes-in-the-world
hosts, the Box Office's usher, the badge merchant, Rowf, the post-game's people, the card players' X-Naut, the
PM64 partners and bosses with a ROM linked), every Lab on, and waits for the room's audit: each of ours there is
logged "[worldnpc] NAME in ROOM ...: clear" (its talk reach meets no way out, A spot or talkable person of the
game's), never "[worldnpc] OVERLAP". The rooms' named people must be among the clear ones (NAMES below).

A story NPC's talk switched off by the story must stay off: worldnpc_audit_mri_01_bowser (Bowser's visit, story
170, pm64run_49b): no card offer given to the Puni Elder.

  gen_worldnpc_audit.py           write tests/port/testpass/worldnpc_audit_*.json
  gen_worldnpc_audit.py --check   fail if they differ from what is on disk
"""
import json
import os
import sys

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests", "port", "testpass")

# room: (story, the people of ours who must be audited clear there, what stands there)
ROOMS = {
    "gor_01": (405, ["pc_we_stage", "pc_pm64_rowf"], "the plaza: the stage door's Toad, Rowf, the PM64 bosses, the "
                                                      "badge merchant, the newsletter's editor"),
    "gor_02": (405, [], "the east side: the PM64 partners' corner"),
    "gor_03": (405, ["pb_usher"], "the west side: the Box Office's usher at the parlor, a PM64 boss"),
    "tik_06": (405, ["pc_we_pit"], "the Pit's room: its attendant"),
    "tou_02": (405, ["pc_we_clerk"], "Glitzville's lobby: the clerk"),
    "tou_01": (405, [], "Glitzville's plaza: the newsletter's reader, a PM64 partner"),
    "jin_00": (405, ["pg_quiz_boo"], "Creepy Steeple's hall: the Boo quiz"),
    "aji_01": (365, ["pc_cj_xnaut"], "the X-Naut Fortress: the card players' off-duty X-Naut"),
}


def row(room, story, names, what):
    must = [r"\[worldnpc\] \S+ in " + room + r" at .*: clear"]
    must += [r"\[worldnpc\] " + n + " in " + room + r" at .*: clear" for n in names]
    must.append(r"^\[input\] end$")
    return {
        "desc": f"Our people in {room} ({what}) never take the story's A: the room's audit finds each one's talk "
                f"reach clear of the ways out, the A spots and the game's talkable people (port/world_npc_clear.h; "
                f"written by tools/port/gen_worldnpc_audit.py)",
        "groups": ["worldnpc_audit"],
        "versions": ["us"],
        "new": True,
        # (pm64_npcs, pm64_met_all: the PM64 partners about the world, joined: gor_02 has only Parakarry of ours)
        "settings": {"pm64_partners": 1, "pm64_npcs": 1, "pm64_met_all": 1, "pm64_bosses": 1, "pm64_story_bosses": 1, "pm64_badges": 1,
                     "pg_boo_quiz": 1, "pg_newsletter": 1, "pg_buy_tokens": 1},
        "env": {
            "TTYD_MAP": room,
            "TTYD_STORY": str(story),
            # (gor_02: Parakarry stands there only once his host, Yoshi, has joined: the whole party)
            "TTYD_PARTY": "1,2,3,4,5,6,7" if room == "gor_02" else "1",
            "TTYD_EXIT_FRAMES": 2400,
            "TTYD_LABS": "all,-pm64_integration",
            "TTYD_SET_world_entrances": "1",
            "TTYD_PM64_ROM": "{pm64rom}",
        },
        "input": [
            "wait_seq 2 3000",
            "press_until_control b 3000",
            "wait 240",
            "where npcs",
            "end",
        ],
        "log_must": must,
        "log_must_not": [r"\[worldnpc\] OVERLAP", r"\[worldnpc\] MISPLACED"],
        "timeout": 400,
    }


def bowser_row():
    return {
        "desc": "A story NPC whose talk the story switched off stays off: in the Great Tree during Bowser's visit "
                "(mri_01, story 169 warped in: 170 with the controls; the Punies' talk off, evt_npc_change_interrupt) the card players' offer is "
                "not given to the Puni Elder, so A at the planter is the story's (pm64run_49b; written by "
                "tools/port/gen_worldnpc_audit.py)",
        "groups": ["worldnpc_audit"],
        "versions": ["us"],
        "new": True,
        "env": {
            "TTYD_MAP": "mri_01",
            "TTYD_STORY": "169",
            "TTYD_AUTO_TEXT": "1",
            "TTYD_EXIT_FRAMES": 4000,
            "TTYD_LABS": "all,-pm64_integration",
        },
        "input": [
            "wait_seq 2 3000",
            "dev until control 4000",
            "wait 240",
            "where",
            "where npcs",
            "end",
        ],
        "log_must": [r"^\[input\] where: map 'mri_01'.*story 170, sequence 2, control 1",
                     r"^\[input\] end$"],
        "log_must_not": [r"\[cards3\] Puni elder's talk offers cards", r"\[cards3\] Puni villager's talk offers cards",
                         r"\[worldnpc\] OVERLAP"],
        "timeout": 400,
    }


def rows():
    out = {f"worldnpc_audit_{r}.json": row(r, *v) for r, v in ROOMS.items()}
    out["worldnpc_audit_mri_01_bowser.json"] = bowser_row()
    return out


def main():
    check = "--check" in sys.argv[1:]
    bad = 0
    for name, d in rows().items():
        path = os.path.join(OUT, name)
        text = json.dumps(d, indent=1, ensure_ascii=False) + "\n"
        if check:
            try:
                with open(path, encoding="utf-8") as f:
                    if f.read() != text:
                        print(f"differs: {name}")
                        bad = 1
            except OSError:
                print(f"missing: {name}")
                bad = 1
        else:
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
    if not check:
        print(f"wrote {len(rows())} rows")
    return bad


if __name__ == "__main__":
    sys.exit(main())
