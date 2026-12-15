#!/usr/bin/env python3
"""The stairs fit's walk rows (tests/port/testpass/stairs_walk_<room>.json).

Each row stands Mario on the stair points of one room (the GameCube collision's step and slope points that
floor_census.py picks, written here as numbers, plus a line across the stairs it misses) with Remake rooms on
($TTYD_REMAKE_ROOMS_DEV=1 while the rooms are stashed) and the feet probe logging every 6 frames. The probe line's
"seen" is the feet as drawn over the drawn floor (feetoff - dy); " over" past the stairs fit's limits (float 6,
sink 1: remake_autofit.inc kStairFloat, kStairSink). A row fails on an "over" line on the room's stair parts (the
GameCube hit names in STAIRS): feet sunk into the remake's treads or floating over them.

  gen_stairs_walk_rows.py POINTS_DIR [ROOM ...]   (floor_census.py points ROOM ... --out POINTS_DIR first; disc read
        there; ROOMs: only those rows)
The rooms in WALKS then walk Mario up and down each staircase, stopping mid-stair for a still each way.
Nothing of the disc is written: the points are numbers.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.normpath(os.path.join(HERE, "..", "..", "tests", "port", "testpass"))

# room: (what, the stairs' GameCube hit names (a regex), extra points (x, y, z) dropped onto the floor)
STAIRS = {
    "las_10": ("the Palace of Shadow's stair hall", r"K_\d+_\d+", []),
    "tik_03": ("Rogueport Underground's stairs under the arch", r"pCube3_q\d+", []),
    "gon_04": ("Hooktail Castle's stairs up to the stage", r"a_(neta|dan)_\w+", []),
    "jin_03": ("Creepy Steeple's stairs", r"a_kaidan_hon\w*", []),
    "jin_04": ("Creepy Steeple's spiral stairs", r"A_kai_\w+", []),
    "eki_06": ("the Riverside Station's stairs (soto_, naka_: the GameCube's 30-high steps)", r"(soto|naka)_\d+", []),
    # (no census points on them: walked in from the plaza, the bar's door, then up its stairs, as feet_stairs_gor01)
    "gor_01": ("Rogueport: Podley's bar stairs up to the inn", r"A_ie_03_kai_\w+", None),
    # by the train
    "hom_00": ("the Excess Express's platform: its two flights of steps", r"polySurface39[34]_q\d+", []),
    "pik_00": ("Poshley Heights' station: the steps up from the platform", r"polySurface925_q\d+", []),
    "eki_01": ("the Riverside Station's wooden stairs", r"kaidan_ki", []),
    "eki_02": ("the Riverside Station's stairs", r"a_kaidan", []),
    "eki_03": ("the Riverside Station's stair hall", r"polySurface146_q\d+", []),
    "rsh_06_a": ("the Excess Express from outside: the steps at the last car", r"polySurface571_q\d+", []),
    # (the other bent flight, kVertBend's: the steps of the sanctum's court)
    "pik_01": ("Poshley Heights: the sanctum's steps (bent onto the GameCube's 5-high steps)", r"polySurface502_q\d+", []),
}
# by the train: each staircase walked, bottom -> mid -> top -> mid (x, y, z of the bottom; x, z of mid and top), a still
# at each stop mid-stair (name_up_mid, name_down_mid)
WALKS = {
    "hom_00": [("north", (-108, 23, 100), (-156, 100), (-204, 104)),
               ("south", (-100, 23, -58), (-100, -104), (-100, -150))],
    "pik_00": [("steps", (20, 13, -22), (20, -100), (20, -158))],
    "eki_01": [("lower", (20, 148, -60), (-12, -60), (-60, -60)),
               ("upper", (-140, 188, -60), (-210, -60), (-276, -60))],
    "eki_02": [("foot", (-700, -17, 0), (-654, 0), (-600, 0)), ("stairs", (-660, 3, 0), (-570, 0), (-462, 0))],
    "eki_03": [("first", (-450, 3, 90), (-378, 90), (-300, 90)),
               ("second", (560, 103, 130), (560, 54), (560, -30))],
    "rsh_06_a": [("steps", (-1900, 160, -100), (-1848, -100), (-1800, -80)),
                 ("landing", (-1830, 195, -110), (-1800, -75), (-1780, -125))],
}
GOR01_WALK = (["wait_seq 2 3000", "press_until_control b 1500", "until still 600", "walk_to A_ie_03_f1_doa01 stop 1500",
               "hold up 8", "press a", "wait 240", "walk_to 160 -190 300", "walk_to 60 -195 300", "wait 20"] +
              [ln for z in range(-200, -320, -8) for ln in ("walk_to 60 %d 80" % z, "wait 9")])

# known differences (accepted), left out of the walk: (room, x, z) of census points where the
# remake's piece is narrower than the GameCube's collision (tik_03: the GameCube step's outer edge at z -6, where the
# drawn tread has ended and FloorUnder lies 25 under)
KNOWN = {("tik_03", -90, -6), ("tik_03", -78, -6)}


def main():
    pdir = sys.argv[1]
    only = set(sys.argv[2:])
    for room, (what, rx, extra) in STAIRS.items():
        if only and room not in only:
            continue
        if extra is None:
            pts, inp = [()] * 40, list(GOR01_WALK)
        else:
            pts = [p for p in json.load(open(os.path.join(pdir, room, "points.json")))
                   if p.get("shape") in ("step", "slope") and (room, round(p["x"]), round(p["z"])) not in KNOWN]
            pts = [(p["x"], p["y"] + 3, p["z"]) for p in pts] + extra
            inp = ["wait_map %s 900" % room, "wait 90"]
            for x, y, z in pts:
                inp += ["expect control 4000", "goto %g %.1f %g" % (x, y, z), "wait 9"]
        shots = []
        for name, (bx, by, bz), (mx, mz), (tx, tz) in WALKS.get(room, []):
            inp += ["expect control 4000", "goto %g %g %g" % (bx, by, bz), "wait 30", "until still 300",
                    "walk_to %g %g 240" % (mx, mz), "where", "shot %s_up_mid" % name, "walk_to %g %g 240" % (tx, tz),
                    "walk_to %g %g 240" % (mx, mz), "where", "shot %s_down_mid" % name]
            shots += ["%s_up_mid" % name, "%s_down_mid" % name]
        inp += ["wait 20", "end"]
        row = {
            "desc": ("Remake rooms, the stairs fit, walked: " + what + " (" + room + "). "
                     "Mario stood on each stair point; the feet probe's 'seen' (the feet as drawn over the drawn "
                     "tread) must stay within the fit's limits (float 6, sink 1) on the stairs' GameCube parts. "
                     "GameCube collision stays the only collision; the treads are moved (drawn only) and the feet "
                     "read the drawn surface exactly under them. Made by tools/port/gen_stairs_walk_rows.py"),
            "groups": ["stairs_fit"],
            "versions": ["us"],
            "backend": "offscreen",
            "new": True,
            "user_from": "remake2d_prepare",
            "env": {"TTYD_MAP": room, "TTYD_STORY": "405", "TTYD_PARTY": "1",
                    "TTYD_EXIT_FRAMES": 9000 + 40 * len(pts), "TTYD_WINDOW_SIZE": "640x360",
                    "TTYD_REMAKE_ROOT": "{remakedir}", "TTYD_REMAKE_ROOMS_DEV": "1", "TTYD_REMAKE_FEETLOG": "1",
                    "TTYD_REMAKE_FEETLOG_EVERY": "6", "TTYD_GOD": "1", "TTYD_AUTO_TEXT": "1",
                    "TTYD_AUTO_BATTLE": "1"},
            "settings": {"skip_scenes": 1, "skip_any_scene": 1, "remake_look": 1, "remake_rooms": 1,
                         "remake_models_on": 1, "remake_maps_on": 1},
            "input": inp,
            "log_must": ["^\\[remake3d\\] feet at .*; gc hit (%s);.*; seen -?\\d+\\.\\d" % rx, "^\\[input\\] end$"],
            # (not at the map's origin: Mario there before the room places him, falling onto a hidden floor)
            "log_must_not": ["^\\[remake3d\\] feet at (?!0\\.0 \\S+ 0\\.0:).*; gc hit (%s);.*; seen -?\\d+\\.\\d over" % rx,
                             "\\*\\*\\* crash", "OSPanic"],
            "timeout": 900,
        }
        if shots:
            row["desc"] += "; then each staircase walked up and down, a still mid-stair each way (feet on the treads)"
            row["expect_shots"] = shots
            row["env"]["TTYD_EXIT_FRAMES"] += 1800 * len(WALKS[room])
        with open(os.path.join(OUT, "stairs_walk_%s.json" % room), "w", newline="\n") as f:
            json.dump(row, f, indent=1)
            f.write("\n")
        print(room, len(pts))


if __name__ == "__main__":
    main()
