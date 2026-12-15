#!/usr/bin/env python3
"""Writes the modes matrix (tests/port/testpass/mm_*.json, group "modes_matrix"): every mode started as a
player starts it, from the Start menu's Modes hub (the page's row; $TTYD_PAUSE_ROW only puts the cursor on it,
the presses are the script's), played to its end, with a review clip (docs/REVIEW_GIFS.md); a pass with the
mode left off; and stills of its page and first screen in the five menu languages (Japanese: the JP release's) at 4:3, 16:9 and 21:9.

Battles are the auto-battler's with god mode (the run is about the mode, not the fights); $TTYD_MODERUN=1 only
watches (started, over, control back, the file's pouch and story given back), it starts nothing. Where a mode
has no end of its own (the endless Glitz Pit, the dojo) the run leaves it as the page's Leave row does
($TTYD_MODERUN_LEAVE / _PIT_ROUNDS), noted in its description.

  mm_<mode>              the functional run + clip (groups modes_matrix, mm_func)
  mm_<mode>_off          the same file and room with the mode never started (or its switch off, or its Lab
                         off): no trace of it (mm_off)
  mm_<mode>_<lang>_169   16:9: the page with the row chosen and the mode's first screen in that menu language,
                         stills only (mm_look); lang en de fr es it
  mm_<mode>_look_<asp>   4:3 and 21:9: the page in all five languages (the language changed in the run, the menu
                         opened again each time), then the mode's first screen in one (4:3 de, 21:9 ja)
  mm_<mode>_touch        the entry by the touch controls on the touch build, where the mode is on a phone

    python3 tools/port/gen_modes_matrix.py [--list] [--check]   (--check: write nothing, exit 1 if a file differs)
    python3 tools/port/testpass.py run mm_func --run <name> --versions us
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scenario_write  # noqa: E402
from scenario_write import write_json  # noqa: E402
from event_waits import eventize  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

# menu_language (tr.cpp: 0 is Auto); Japanese (6) is the JP release's only (greyed out on US: tr.cpp
# portSettingChoiceOff), and these runs are US
LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5}
ASPECTS = {"43": (1, 960, 720), "169": (2, 1280, 720), "219": (4, 1680, 720)}  # aspect_ratio, window

# the file every field-started mode begins on: Rogueport, the story over
FIELD = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_AUTO_TEXT": "1", "TTYD_ACHIEVEMENT_FILE": "1"}
WATCH = {"TTYD_MODERUN": "1", "TTYD_MODERUN_EXIT": "900"}  # (late enough for the script's clip_end)
FIGHT = {"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_GOD": "1", "TTYD_GOD_POWER": "10"}
SETTINGS = {"background_input": 1, "achievements": 1, "skip_scenes": 1, "skip_any_scene": 1, "battle_speed": 2}
# the Start menu's Modes: its Settings tab by name (right until the tabs' cursor is on it: a count of seven rights was
# right only for a file whose story shows all the game's tabs), A, the page proved open; $TTYD_PAUSE_ROW opens it on
# the row
TAB_STEP = "press_until_tab right settings 600"
TO_MODES = ["press start", "wait 60", TAB_STEP, "wait 20", "press a", "wait 90"]
TOUCH = {"press start": "dev touch start 4", "press right": "dev touch stick-right 4", "press a": "dev touch a 4",
         "press b": "dev touch b 4", "press down": "dev touch stick-down 4", "press up": "dev touch stick-up 4",
         "press left": "dev touch stick-left 4", "back": "dev touch b 4",
         TAB_STEP: ["dev ifnot tab=settings then touch stick-right 4", "dev wait 16"] * 10 + ["dev expect tab=settings"]}


# the raid: A on Play here, then the menu closed (it begins once the menu is closed; a second A only asked again)
MENU_CLOSE = "dev mash pad 1 b nomenu 600"
TOUCH[MENU_CLOSE] = "dev mash touch b nomenu 600"
RAID_PICK = ["press a", "wait 20", MENU_CLOSE]


def touch_lines(lines):
    out = []
    for x in lines:
        y = TOUCH.get(x, x)
        out += y if isinstance(y, list) else [y]
    return out
PHONE = "2532x1170@460,141,0,141,63"  # a 6.1 in iPhone sideways (title_modes_touch's)

# Each mode: page, row (the hub page's row label), pick (presses on the row that start it: a row that asks to
# be sure takes A twice), play (the script after the menu closes, to the mode's end; "shot clip_end" in it),
# env/settings over the defaults, must (log lines that show it ran to its end), off_must_not (its trace),
# lab (its Lab: off for the off pass), toggle (a switch row: the off pass leaves it off), feature (queue name).
MODES = []


def mode(**m):
    MODES.append(m)


def moderun(name):
    """$TTYD_MODERUN's end-to-end lines for a mode run (port/include/port/moderun.h)"""
    return [f"\\[moderun\\] {name} started", f"\\[moderun\\] {name} over after",
            f"\\[moderun\\] control back after {name}: ", f"\\[moderun\\] check after {name}: .*story same",
            "\\[moderun\\] done"]


# --- Party games ---
mode(id="versus", feature="Versus battle (vs the computer)", page="Party games", row="Versus battle",
     pick=["press a", "wait 60", "shot 02_setup", "press up", "wait 20", "press up", "wait 20", "press right",
           "wait 30", "shot 02b_luigi_computer", "press down", "wait 20", "press a"],
     env=dict(FIGHT, TTYD_MODERUN_VERSUS_CPU="1", TTYD_GOD=None, TTYD_GOD_POWER=None), timeout=900,
     play=["wait_seq 4 3000", "wait 900", "shot 03_fight", "shot clip_end", "wait_seq 2 60000", "wait 600",
           "shot 04_after"],
     must=["\\[versus\\] the fight starts", "\\[versus\\] Luigi's side: the computer",
           "\\[versus\\] .* wins \\(result"] + moderun("Versus"),
     off_must_not=["\\[versus\\] the fight starts", "\\[moderun\\] Versus started"])
mode(id="quiz", feature="Quiz party", page="Party games", row="Start a quiz party", pick=["press a"],
     env={"TTYD_RESULTS_HOLD": "240"}, timeout=400,
     # (the quiz party is the quiz show's trial now: three strikes end it, no tenth question. Three answers (A),
     #  then the results waited for: an unanswered question is a strike too, so a right A only makes it longer.
     #  Ten timed A's ran past the trial's end, so the stills came after $TTYD_MODERUN_EXIT had closed the game
     #  (fin060b mm_quiz), and a show of 2-4 players (8 questions, round cards between) outran them (mx_quiz_*))
     play=["wait 700", "shot 02_quiz", "press a", "wait 40", "press start", "wait 60"]
     + sum([["press a", "wait 246"] for _ in range(3)], []) + ["until results open 8000", "wait 30",
                                                              "shot 03_result", "until results closed 900",
                                                              "wait 90", "shot clip_end", "wait 900"],
     must=["\\[quiz\\] up", "\\[quiz\\] result: trial", "\\[quiz\\] result: ", "\\[quiz\\] over"] + moderun("Quiz"),
     off_must_not=["\\[quiz\\] up", "\\[moderun\\] Quiz started"])
mode(id="cards", feature="Tattle cards (a duel)", page="Party games", row="Your Tattle card deck",
     pick=["press down", "wait 20", "press a"],
     env={"TTYD_MAP": "gor_02,w_bero", "TTYD_MODERUN_TATTLES": "all"}, settings={"cards_talk": 0}, timeout=500,
     play=["wait 700", "shot 02_duel"] + sum([["press a", "wait 36"] for _ in range(30)], [])
     + ["shot 03_result", "press a", "wait 60", "shot clip_end"],
     must=["\\[cards\\] duel against Westside rookie"] + moderun("Tattle cards"),
     off_must_not=["\\[cards\\] duel against", "\\[moderun\\] Tattle cards started"])
mode(id="pitcoop", feature="Pit of 100 Trials in co-op", page="Party games", row="Start a co-op Pit run",
     pick=["press a", "wait 20", "press a"], env=dict(FIGHT, TTYD_MODERUN_PITCOOP="2,menu"), timeout=600,
     # (floor 2's fight "any", then its battle waited for: the floor's enemy can run into Mario before the fight
     #  starts, and a fight with no enemy NPC left ends the run; 90 frames after the pipe was too short for floor 2
     #  to load: fin060b mm_pitcoop)
     play=["wait_map jon_00 3000", "until still 900", "wait 20", "shot 02_floor1", "fight 3000", "wait 300",
           "walk_to 0 70 900", "wait 10", "hold up+a 12", "hold up 6", "wait 30", "walk_to 0 0 120", "hold down 60", "wait 400",
           "fight 3000 any", "until battle over 9000", "until control 1200", "wait 20", "shot clip_end",
           "walk_to 0 70 900", "wait 10", "hold up+a 12", "hold up 6", "wait 30", "walk_to 0 0 120", "hold down 60"],
     must=["\\[pit\\] co-op run from gor_01", "fight enemy: beaten after"] + moderun("Pit of 100 Trials in co-op"),
     off_must_not=["\\[pit\\] co-op run from", "\\[moderun\\] Pit of 100 Trials in co-op started"])

# --- Battles ---
mode(id="rush", feature="Boss rush", page="Battles", row="Start the boss rush", pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT), timeout=1500,
     play=["wait_seq 4 4000", "wait 600", "shot 02_first_boss", "wait 900", "shot clip_end",
           "wait_map gor_01 200000"],
     must=["\\[modes\\] boss rush started", "\\[modes\\] boss rush won at step 16", "\\[modes\\] the file's pouch back"]
     + moderun("Boss rush"),
     off_must_not=["\\[modes\\] boss rush started", "\\[moderun\\] Boss rush started"],
     shows="the first boss's whole fight (Lord Crump) under the rush's box; the run's log has all 16 bosses")
mode(id="rush_end", feature="Boss rush: its end (Start at the Shadow Queen)", page="Battles", row="Start at",
     clip_late=True, pick=["press left", "wait 30", "shot 02_start_at", "press down", "wait 20", "press a", "wait 20",
                           "press a"],
     env=dict(FIGHT), timeout=600,
     play=["wait_seq 4 4000", "wait 600", "shot 03_queen", "wait 16200", "shot clip_start", "wait_map gor_01 60000", "wait 300",
           "shot 04_back", "shot clip_end"],
     must=["\\[modes\\] boss rush started", "\\[modes\\] the Shadow Queen's first form held off: the second fight",
           "\\[modes\\] boss rush won at step 16", "\\[modes\\] the file's pouch back"] + moderun("Boss rush"),
     off_must_not=["\\[modes\\] boss rush started"],
     shows="the Shadow Queen's second fight's end (~250 s in), the rush's result, back in Rogueport")
mode(id="refight", feature="Boss refights", page="Battles", row="Fight", pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT), timeout=400,
     play=["wait_seq 4 4000", "wait 600", "shot 02_fight", "wait_seq 2 30000", "wait 300", "shot clip_end",
           "wait 1200"],
     must=["\\[modes\\] refight started", "\\[modes\\] refight won at step",
           "^\\[modes\\] refight's clock stopped at the result: \\d+ ms$"] + moderun("Boss refights"),
     off_must_not=["\\[modes\\] refight started", "\\[moderun\\] Boss refights started"])
mode(id="pit", feature="Endless Glitz Pit", page="Battles", row="Start the endless Glitz Pit",
     pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT, TTYD_MODERUN_PIT_RULE="5", TTYD_MODERUN_PIT_ROUNDS="2"), timeout=900,
     play=["wait_seq 4 4000", "wait 600", "shot 02_match", "shot clip_end", "wait 60000"],
     must=["\\[modes\\] endless pit started", "\\[moderun\\] Endless Glitz Pit: 2 rounds won",
           "\\[modes\\] endless pit stopped"] + moderun("Endless Glitz Pit"),
     off_must_not=["\\[modes\\] endless pit started", "\\[moderun\\] Endless Glitz Pit started"])
# (the page is Today's puzzle, Puzzle track, then the track's picked puzzle: down twice to it. One down landed on
# Puzzle track, whose A's changed the track and started nothing, r67_mpfix10 mm_puzzle_touch)
mode(id="puzzle", feature="Battle puzzles (the track's picked puzzle)", page="Battles", row="Today's puzzle",
     pick=["press down", "wait 20", "press down", "wait 20", "press a", "wait 20", "press a"],
     env=dict(FIGHT), timeout=400,
     play=["wait_seq 4 4000", "wait 400", "shot 02_puzzle", "wait_seq 2 30000", "wait 300", "shot clip_end",
           "wait 1200"],
     must=["\\[puzzles\\] \\d+ \\(.*\\) started", "\\[puzzles\\] \\d+ (solved|failed|given up)"] + moderun("Battle puzzles"),
     off_must_not=["\\[puzzles\\] \\d+ \\(.*\\) started", "\\[moderun\\] Battle puzzles started"])
mode(id="dojo", feature="Action-command dojo", page="Battles", row="Enter the dojo", pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT, TTYD_GOD_POWER=None, TTYD_MODERUN_LEAVE="4000"), timeout=400,
     # (02_dojo just after Mario's second move: his first, an item, has no action command, so a fixed 900 frames
     # showed no dojo panel; his second, the jump, is judged and the panel is up as the partner's menu opens)
     play=["wait_seq 4 4000", "wait_command mario 4000", "wait_command partner 4000", "wait_command mario 4000",
           "wait_command partner 4000", "wait 10", "shot 02_dojo", "wait_seq 2 30000", "wait 300", "shot clip_end",
           "wait 1200"],
     must=["\\[dojo\\] started from gor_01", "\\[dojo\\] [a-z]+: (in time|early|late|too long|no press|mashed|done|missed)",
           "\\[dojo\\] ended"] + moderun("Action-command dojo"),
     off_must_not=["\\[dojo\\] started", "\\[moderun\\] Action-command dojo started"])

# --- After the story ---
mode(id="tower", feature="The Paper Tower", page="After the story", row="Climb the Paper Tower",
     pick=["press a", "wait 20", "press a"],
     # (the house Labs leave paper_tower2 off, and the whole tower's rows are its: on here, as a player has it)
     env=dict(FIGHT, TTYD_ITEMS="2,3", TTYD_BADGES="284", TTYD_TOWER_AUTO="1", TTYD_AUTO_BATTLE_TURNS="100",
              TTYD_LABS="all,-pm64_integration,-badge_stall,-cards_stage,-progress_hub"),
     # (it waits for the tower's results, not the map it started on, leaves them and checks control comes back;
     # 30 minutes for the climb)
     settings={"paper_tower_seed": 4242}, timeout=1800, end_wait=False,
     play=["wait 1800", "shot 02_floor", "shot clip_end", "until results 200000", "wait 40", "shot 03_results",
           "press b", "wait 30", "until results closed 600", "press_until_control a 3600", "wait 120"],
     must=["\\[tower\\] climb from gor_01, seed 4242", "\\[tower\\] climb over at floor 30, \\d+ ms, cleared$"]
     + moderun("The Paper Tower"),
     off_must_not=["\\[tower\\] climb from", "\\[moderun\\] The Paper Tower started"])

# (Raid 2.0, the test default: Raid boss is the heading over Quick join ... Play here; one player plays alone,
# the results screen's Leave, no relay)
mode(id="raid", start_must="\\[raid\\] week \\d+", feature="Raid boss (one player)", page="Party games",
     row="Raid boss > Play here", path_row="Play here",
     pick=RAID_PICK,
     env=dict(TTYD_ONLINE_SERVICES=" ", TTYD_ONLINE_RELAY=" ", TTYD_RESULTS_HOLD="240", TTYD_RESULTS_PICK="leave",
              **dict(FIGHT, TTYD_RAID_SOLO="1", TTYD_MODERUN_RAID_GUARD="1", TTYD_GOD_POWER=None)),
     settings={"duo_moves": 0}, timeout=1200,
     play=["wait_seq 4 4000", "wait 900", "shot 02_raid", "wait 1500", "shot clip_end", "wait_seq 2 200000", "wait 600"],
     must=["\\[raid\\] week \\d+: .*, 1 players, Showdown \\(2\\.0\\)", "\\[raid\\] act 2 at turn", "\\[raid\\] act 3 at turn",
           "\\[raid\\] won: week"] + moderun("Raid boss"),
     off_must_not=["\\[raid\\] week \\d+", "\\[moderun\\] Raid boss started"],
     shows="the raid's start: its box coming in with the battle's status bar, Act I and the first turns (the "
           "move lists, the targets, the partner's turn; one player: Raid 2.0's own solo; its "
           "end is mm_raid_end's clip, and the run's log has the three acts)")
# (the raid's end: the fight is about 38100 frames; the clip from some 25 s before the last blow)
mode(id="raid_end", start_must="\\[raid\\] week \\d+", feature="Raid boss: its end (one player)", page="Party games",
     row="Raid boss > Play here", path_row="Play here", clip_late=True,
     pick=RAID_PICK,
     # (the fight's length varies: r70_raid's clip_end came 13927 frames after clip_start; Raid 2.0 at battle speed
     # 2 was won 12404 frames in (r_b1117_2011_2_us), long before the old "wait 36600" was over, so the clip never
     # began: it now starts at Act III's own mark ($TTYD_RAID_SHOTS) and the script waits for the field)
     clip_marks=("@raid_phase3", "@clip_end", 18000),
     # (Act III to Rogueport is ~4100 frames: the GIF was 10.4 MB at 4 a picture, 10.9 at 6 (ti5_rows1/2): 12 MB,
     # as 48 other long clips have)
     clip_max_mb=12,
     env=dict(TTYD_ONLINE_SERVICES=" ", TTYD_ONLINE_RELAY=" ", TTYD_RESULTS_HOLD="240", TTYD_RESULTS_PICK="leave",
              **dict(FIGHT, TTYD_RAID_SOLO="1", TTYD_MODERUN_RAID_GUARD="1", TTYD_GOD_POWER=None,
                     TTYD_RAID_SHOTS="1")),
     settings={"duo_moves": 0}, timeout=1200,
     play=["wait_seq 4 4000", "wait_seq 2 200000", "wait 300", "shot 03_back", "shot clip_end", "wait 300"],
     must=["\\[raid\\] act 3 at turn", "\\[raid\\] won: week", "\\[raid\\] back at "] + moderun("Raid boss"),
     off_must_not=["\\[raid\\] week \\d+", "\\[moderun\\] Raid boss started"],
     shows="the raid's last turns in Act III, the win, the Star Points, the results, back in Rogueport")
# (a phase's start: $TTYD_RAID_SHOTS marks the frame it begins and 15 s on; phases 2, 3 and 4 came at turns 4, 19
# and 27 of 42, a turn some 900 frames: the script waits well past each and ends there, the fight unfinished.
# One scenario each, no off/touch/language passes: the raid's own have those)
for _phase, _wait, _what in ((2, 9000, "the shell (1 damage a hit; a duo move breaks it)"),
                             (3, 24000, "the fury (everyone's Superguards stop it)"),
                             (4, 33000, "the last stand (duo moves do double)")):
    _old = _phase == 4  # (the last stand is the old raid's: Raid 2.0 has three acts)
    _act = {2: "Act II", 3: "Act III"}.get(_phase)
    mode(id=f"raid_p{_phase}", start_must="\\[raid\\] week \\d+",
         feature=f"Raid boss: phase {_phase} begins (one player)" if _old else f"Raid boss: {_act} begins (one player)",
         page="Party games", row="Raid boss" if _old else "Raid boss > Play here", clip_late=True, func_only=True,
         **({"desc_pre": "Phase 4 (the last stand) is the old raid's: Raid 2.0 has three acts. Raid 2.0's Lab off "
                         "(TTYD_SET_lab_raid_v2=0), the old raid. "} if _old else {"path_row": "Play here"}),
         # (the phase's 15 s as a fixed burst from its mark: "raid_phaseN_end" is a delayed capture
         # (portShotRequestIn), which never ends a burst, so "to": "@raid_phaseN_end" always failed, r_b1117_2011_2_us)
         clip_marks=(f"@raid_phase{_phase}", None, 900),
         pick=["press a", "wait 20", "press a"] if _old else RAID_PICK,
         env=dict(FIGHT, TTYD_RAID_SOLO="1", TTYD_MODERUN_RAID_GUARD="1", TTYD_GOD_POWER=None, TTYD_RAID_SHOTS="1",
                  TTYD_MODERUN_EXIT=None,
                  # (the old raid: Raid 2.0 turned off by the Labs; its lab_raid_v2 switch is gone, so
                  # TTYD_SET_lab_raid_v2=0 opened a lobby)
                  **({"TTYD_LABS": "all,-pm64_integration,-badge_stall,-cards_stage,-paper_tower2,-progress_hub,"
                                   "-raid_v2"} if _old else {})),
         settings={"duo_moves": 0}, timeout=1200,
         # (Raid 2.0's Act III can come late in a short fight (won 12404 frames in): the field after the fight,
         # then the phase's 900 frames are surely recorded; Act II and the old raid's phase 4 keep their waits)
         play=["wait_seq 4 4000", "wait_seq 2 200000", "wait 900"] if _phase == 3 else
              ["wait_seq 4 4000", f"wait {_wait}", f"shot 02_phase{_phase}"],
         must=[f"\\[raid\\] phase {_phase} at turn" if _old else f"\\[raid\\] act {_phase} at turn",
               f"^\\[burst\\] \\S*raid_phase{_phase}: from frame"],
         off_must_not=[],
         shows=f"the blow that takes the boss to its line, phase {_phase}'s name large over the raid's box for three "
               f"seconds, the box's new line, {_what}, and the first turns of the phase" if _old else
               f"the blow that takes the boss to its line, {_act}'s name large over the raid's box for three "
               f"seconds, the box's new line, and the first turns of the act")
mode(id="exhibition", start_must="\\[postgame\\] .*: battle \\d+", feature="Exhibition matches (Rawk Hawk)",
     page="After the story", row="Rawk Hawk",
     pick=["press a", "wait 20", "press a"], env=dict(FIGHT, TTYD_PARTY="1,2,3,4,5,6,7", TTYD_MODERUN_EXIT=None),
     timeout=500,
     play=["wait_seq 4 4000", "wait 600", "shot 02_match", "wait_seq 2 30000", "wait 600", "shot clip_end",
           "where", "wait 60"],
     must=["\\[postgame\\] .*: won"], off_must_not=["\\[postgame\\] .*: won"])
# (the first Chapter select: its "Chapter 1" row, with chapters2's playbill off; row "x" named no row, r67_mpfix10)
mode(id="chapter", feature="Chapter select (chapter 1, left after its start)", page="After the story", row="Chapter 1",
     pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT, TTYD_MODERUN_LEAVE="3000",
              TTYD_LABS="all,-pm64_integration,-badge_stall,-cards_stage,-paper_tower2,-progress_hub,-chapters2"),
     timeout=400,
     play=["wait 700", "press_until_map a hei_00 4000", "wait 120", "press_until_control a 6000",
           "shot 02_chapter", "hold right 60", "wait 400", "shot clip_end", "wait 3000"],
     must=["\\[chapters\\] chapter 1 again from"] + moderun("Chapter select"),
     off_must_not=["\\[chapters\\] chapter \\d+ again", "\\[moderun\\] Chapter select started"],
     shows="chapter 1's title card and its first room, then left from the menu ($TTYD_MODERUN_LEAVE)")
mode(id="trophy", feature="Trophy room", page="After the story", row="Visit the trophy room",
     pick=["press a", "wait 20", "press a"], env={"TTYD_PARTY": "1,2,3,4,5,6,7", "TTYD_MODERUN_EXIT": None},
     timeout=300, pre=["stars 255", "wait 20"],  # (the test's finished file has no star powers; a real one has all)
     play=["wait 240", "press_until_control a 3000", "where", "shot 02_room", "hold right 240", "wait 30", "where",
           "shot 03_room",
           "hold up 60", "hold right 120", "wait 30", "shot 04_room", "hold left 90", "wait 30",
           # (the pedestal, at 0 -250: the plaques show while Mario stands on it; then off it and out east. The
           # west way (w_bero, -600 116 30) is tik_05's ledge, reached only as a paper plane: r24 stood under it at
           # -391 5 -56. The east way is the floor's, as the full run walks it from tik_04 to the pedestal)
           "walk_to 0 -250 900", "wait 240", "shot 05_plaques", "walk_to 0 -60 900", "walk_to e_bero 1500",
           # (either way leads back to the room the visit began in, Mario where he stood: r40 came out in tik_04)
           "wait_map gor_01 3000",
           "wait 120", "shot 06_out", "shot clip_end", "where", "wait 60"],
     must=["^\\[trophy\\] visit from gor_01", "^\\[trophy\\] stars 7f, \\d+ cut-outs", "^\\[trophy\\] on the pedestal",
           "^\\[trophy\\] off the pedestal", "^\\[trophy\\] back at .* in gor_01"],
     shows="the room, the walk round it, Mario on the pedestal (the plaques), off it by the east way and back "
           "where the visit began",
     off_must_not=["^\\[trophy\\] visit from"])
mode(id="mapedit", feature="Map editor", page="Just for fun", row="Map editor", pick=["press a"],
     env={"TTYD_MODERUN_EXIT": None}, timeout=200,
     play=["wait 300", "shot 02_editor", "key Escape 4", "wait 120", "shot 03_closed", "shot clip_end", "where",
           "wait 60"],
     must=["\\[mapeditor\\] opened in gor_01"], off_must_not=["\\[mapeditor\\] opened"])
# --- the Labs (closed the same way; their off pass is with every Lab off)
mode(id="rush2", feature="Boss Rush 2.0", page="Battles", row="Start Boss Rush 2.0", lab="boss_rush2",
     pick=["press a", "wait 20", "press a"], env=dict(FIGHT), timeout=2000,
     play=["wait_seq 4 4000", "wait_command mario 4000", "wait 20", "shot 02_first_boss", "shot clip_end",
           "wait 600", "wait_map gor_01 260000"],  # (Mario's command menu in the first fight: a fixed 900 frames
     # was black when Crump fell before it, between fights)
     must=["\\[modes\\] boss rush 2\\.0 started", "\\[bossrush2\\] Lord Crump: phase 2 at turn",
           "\\[modes\\] boss rush 2\\.0 won at step 16"] + moderun("Boss Rush 2.0"),
     off_must_not=["\\[modes\\] boss rush 2\\.0 started", "\\[bossrush2\\]"])
mode(id="glitz_career", feature="Glitz Pit career (a new career, to the locker room)", page="Battles",
     row="New career", lab="glitz_career", pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT, TTYD_MODERUN=None, TTYD_MODERUN_EXIT=None), timeout=400,
     play=["wait 900", "press_until_control a 4000", "shot 02_locker", "hold left 60", "hold right 120", "wait 60",
           "shot clip_end", "where", "wait 30"],
     must=["\\[glitz-career\\] new career from gor_01", "\\[glitz-career\\] in the locker room"],
     off_must_not=["\\[glitz-career\\] new career"],
     shows="the career begun, the minor league's locker room (Leave isn't one of the Settings tab's: its matches, "
           "Jolene and the way out are glitz_career_* scenarios' and still open)")
mode(id="rogue", feature="Roguelike (a run, floors 1-2, then left)", page="Battles", row="Start a run", lab="rogue",
     pick=["press a", "wait 20", "press a"], env=dict(FIGHT, TTYD_ROGUE_PICK="30", TTYD_MODERUN_LEAVE="12000"),
     settings={"rogue_seed": 4242}, timeout=700,
     play=["wait_seq 4 4000", "wait 600", "shot 02_floor1", "wait 1500", "shot clip_end",
           "wait 12000"],
     must=["\\[rogue\\] run from gor_01: seed 4242", "\\[rogue\\] floor 1: battle over"] + moderun("Roguelike"),
     off_must_not=["\\[rogue\\] run from"])
mode(id="pit1000", feature="Pit of 1000 (a run, floors 1-3, then left)", page="Battles", row="Start a run",
     lab="pit1000", pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT, TTYD_PIT1000_LEAVE_ON="4", TTYD_PIT1000_EXIT="300"), timeout=800,
     play=["wait_seq 4 4000", "wait 600", "shot 02_floor1", "wait 1500", "shot clip_end",
           "wait 60000"],
     must=["\\[pit1000\\] run from gor_01", "\\[pit1000\\] floor 3: battle over"] + moderun("Pit of 1000")[:1],
     off_must_not=["\\[pit1000\\] run from"])
mode(id="thisweek_puzzle", feature="This week: today's puzzle", page="Every day", row="Play today's puzzle",
     lab="this_week", pick=["press a", "wait 20", "press a"],
     env=dict(FIGHT, TTYD_ONLINE_RELAY=" ", TTYD_ONLINE_SERVICES=" "), timeout=400,
     play=["wait_seq 4 4000", "wait 400", "shot 02_puzzle", "wait_seq 2 30000", "wait 300", "shot clip_end",
           "wait 1200"],
     must=["\\[pause\\] This week: The puzzle begins once the menu is closed", "\\[puzzles\\] \\d+ \\(.*\\) started"]
     + moderun("Battle puzzles"),
     off_must_not=["\\[puzzles\\] \\d+ \\(.*\\) started"])
mode(id="curtain", feature="Curtain call (replayed)", page="After the story", row="Replay the curtain call",
     lab="curtain_call", ships_off="curtain_call", pick=["press a", "wait 20", "press a"],
     env={"TTYD_PARTY": "1,2,3,4,5,6,7", "TTYD_MODERUN_EXIT": None}, timeout=400,
     play=["wait_seq 4 1500", "wait 400  # dwell: the bows on the stage (a curtain call has no command menu)",
           "shot 02_stage", "wait_map gor_01 6000", "wait 100", "shot clip_end",
           "where", "wait 60"],
     must=["^\\[curtain\\] start \\(again\\) from gor_01", "^\\[curtain\\] the finale: everyone bows",
           "^\\[curtain\\] done"],
     off_must_not=["^\\[curtain\\] start"])

# --- the switches (Story twists, Just for fun): the row turned on in the Start menu, the menu closed, a fight
# of Petal Meadows played and a walk after it; the setting saved on (settings.txt) and the feature's own lines
SWITCH_FIELD = {"TTYD_MAP": "hei_01", "TTYD_STORY": "25", "TTYD_PARTY": "1", "TTYD_MODERUN": None,
                "TTYD_MODERUN_EXIT": None, "TTYD_EXIT_FRAMES": 40000}
# (the port's menus go back on the menu back: a right click here; the input script's "b" is the game's B, which
# the one back rule puts on another button: port/include/port/menu_buttons.h)
CLOSE = ["back", "wait 30"] * 3 + ["back", "wait 60"]  # (page, hub, categories, the tabs: four backs)
FIELD_FIGHT = ["press_until_control a 3000", "hold a 20", "wait 30", "battle",
               "wait_seq 4 1200", "wait 400", "shot 03_battle", "wait_seq 2 12000", "wait 120",
               "press_until_control a 3000", "hold left 60", "hold a 10", "wait 40", "shot 04_field",
               "shot clip_end", "wait 30"]


def switch(id, feature, page, row, key, must, off_must_not, env=None, extra=None, clip_late=False):
    mode(id=id, feature=feature, page=page, row=row, switch=key, pre=["press_until_control b 1500", "wait 30"],
         pick=["press right", "wait 30", "shot 02_on"] + CLOSE, clip_late=clip_late,
         env=dict(SWITCH_FIELD, **FIGHT, **(env or {})), timeout=600,
         # (a clip from the next room: the remixed fight's first 20 s, the rest in stills: the whole ran past 8 MB)
         play=(extra or []) + ([x for x in FIELD_FIGHT if x != "shot clip_end"][:6] + ["wait 800", "shot clip_end"]
                               + [x for x in FIELD_FIGHT if x != "shot clip_end"][6:] if clip_late else FIELD_FIGHT),
         must=["\\[input\\] battle with "] + must, file_must={"user/settings.txt": [f"(?m)^{key}=1$"]},
         off_must_not=off_must_not,
         shows="the next room's fight with the switch on (its row turned on: the run's 01_page and 02_on stills)"
         if clip_late else "the switch on, a Petal Meadows fight, the field after")


# (Master Quest and Remix take the story's fights from the next room on: through hei_01's west way to hei_13 first;
# the clip from there, the menu part in stills: the whole ran past 8 MB)
NEXT_ROOM = ["press_until_control a 3000", "walk_to w_bero 1500", "wait 120", "where", "shot clip_start"]
# (0.6.0: Master Quest and Remix: enemies are the Remix rows now, port/include/port/remix2.h: Remix's first
# preset and Remix: fights' Remixed, right once each; their fights go through Master Quest's formations)
switch("master_quest", "Remix: fights", "Story twists", "Remix: fights", "remix2_fights",
       ["\\[master quest\\] hei_\\d+ "], ["\\[master quest\\]"], extra=NEXT_ROOM, clip_late=True,
       env={"TTYD_LABS": "remix_v2"})
switch("remix", "Remix", "Story twists", "Remix", "remix2_fights",
       ["\\[master quest\\] hei_\\d+ "], ["\\[master quest\\]"], extra=NEXT_ROOM, clip_late=True,
       env={"TTYD_LABS": "remix_v2"})
switch("mirror", "Mirror mode", "Story twists", "Mirror mode", "mirror_mode", [], [])
switch("directors_cut", "Director's Cut", "Story twists", "Director's Cut", "directors_cut", [], [])
switch("big_heads", "Big heads", "Just for fun", "Big heads", "fun_big_heads",
       ["\\[fun\\] \\S+: \\d+ head group"], ["\\[fun\\] \\S+: \\d+ head group"], env={"TTYD_FUN_TRACE": "1"})
switch("cool", "Cool Mode", "Just for fun", "Cool Mode", "fun_cool", ["\\[fun\\] \\S+: cool "],
       ["\\[fun\\] \\S+: cool "], env={"TTYD_FUN_TRACE": "1"})
# (moon gravity and spinning paper show in the field: a walk and two jumps before the fight)
FIELD_HOPS = ["press_until_control a 3000", "hold right 30", "hold a+right 30", "wait 80", "hold a 30", "wait 80",
              "shot 02b_field"]
switch("moon", "Moon gravity", "Just for fun", "Moon gravity", "fun_moon_gravity", [], [], extra=FIELD_HOPS)
switch("spin", "Spinning paper", "Just for fun", "Spinning paper", "fun_spin", [], [], extra=FIELD_HOPS)
switch("chaos", "Chaos mode", "Just for fun", "Chaos mode", "chaos_mode", ["\\[chaos\\] "], ["\\[chaos\\] "],
       extra=["wait 1900", "shot 02b_chaos"])


# gor_01's start (0 0 4) is under the gallows, the noose round Mario's head: every clip began (and, the run
# over, ended: a mode brings him back where it started him) framed in it. Out in the plaza first, as the
# presentation scenarios stand him
STEP_OUT = ["goto -170 0 160", "wait 10"]


def step_out(m):
    return STEP_OUT if m.get("env", {}).get("TTYD_MAP", FIELD["TTYD_MAP"]) == "gor_01" else []


def page_input(m, touch=False):
    lines = ["wait 240"] + step_out(m) + m.get("pre", []) + ([] if m.get("clip_late") else ["shot clip_start"]) + TO_MODES + ["shot 01_page"] + m["pick"]
    if touch:
        lines = touch_lines(lines)
    return lines


# Where each mode's row is since the 13-tab regroup (tools/port/specs/settings3_map.json): `page` above is the hub
# page's old name, kept in the scenarios' text; the row's path ($TTYD_PAUSE_ROW) takes the new tab and page: the
# page's own, or the mode's where a page's rows went to more than one place.
PAGE_HOME = {"Party games": "Modes/Party", "Battles": "Modes/Battles", "After the story": "Modes/Story",
             "Every day": "Modes/Daily", "Story twists": "Adventure/Twists", "Just for fun": "Extras/Just for fun"}
MODE_HOME = {"tower": "Modes/Runs", "rogue": "Modes/Runs", "exhibition": "Modes/Battles", "mapedit": "Tools/Editors",
             "pit1000": "Modes/Pit of 1000"}  # (its own page's row: "Start today's run" is the Roguelike's)


def row_home(m):
    return MODE_HOME.get(m["id"]) or PAGE_HOME[m["page"]]


def base(m):
    env = dict(FIELD, **WATCH)
    # (path_row: the row the cursor lands on when `row` names more than one step, "Raid boss > Play here";
    # row_env: settings saved before the run, next to the path, as the old raid's TTYD_SET_lab_raid_v2=0)
    env["TTYD_PAUSE_ROW"] = f"{row_home(m)}/{m.get('path_row', m['row'])}"
    env.update(m.get("row_env", {}))
    env["TTYD_EXIT_FRAMES"] = 200000
    for k, v in m.get("env", {}).items():
        if v is None:
            env.pop(k, None)
        else:
            env[k] = v
    return env


def functional(m):
    env = base(m)
    # (the results screen waits for a press on a drawn build: closed as a player leaves it, so control comes back)
    env.setdefault("TTYD_RESULTS_PICK", "leave")
    tail = ["wait 3000"] if env.get("TTYD_MODERUN_EXIT") and m.get("end_wait", True) else []
    inp = page_input(m) + m["play"] + tail + ["end"]
    return {
        "desc": f"{m.get('desc_pre', '')}Modes matrix: {m['feature']} started from the Start menu's Modes hub ({m['page']} > {m['row']}), "
                "played to its end; the review clip from the menu opening",
        "groups": ["modes_matrix", "mm_func"], "versions": ["us"], "new": True,
        "env": env, "settings": dict(SETTINGS, **m.get("settings", {})), "input": inp,
        "expect_shots": ["01_page"], "log_must": m["must"], "timeout": m.get("timeout", 600),
        **({"file_must": m["file_must"]} if m.get("file_must") else {}),
        "clip": {"from": m.get("clip_marks", ("@clip_start",))[0],
                 **({} if m.get("clip_marks", (0, "@clip_end"))[1] is None else
                    {"to": m.get("clip_marks", (0, "@clip_end"))[1]}),
                 "step": 4, "frames": m.get("clip_marks", (0, 0, 7200))[2], "window": "640x480",
                 **({"max_mb": m["clip_max_mb"]} if m.get("clip_max_mb") else {}),
                 "feature": m["feature"], "shows": f"Start menu > Modes > {m['page']} > {m['row']} -> {m.get('shows', 'its end')}"},
    }


def off(m):
    env = dict(FIELD, **WATCH)
    env.update({"TTYD_EXIT_FRAMES": 4000})
    if m.get("lab"):
        env["TTYD_LABS"] = "none"
    inp = ["wait 240", "press start", "wait 60", "shot 01_menu", "press b", "wait 60", "where", "battle",
           "wait_seq 4 1200", "wait_seq 2 20000", "wait 120", "shot 02_field", "end"]
    return {
        "desc": f"Modes matrix, off: {m['feature']} never started (the Start menu opened and closed, a field fight "
                "played): no trace of it",
        "groups": ["modes_matrix", "mm_off"], "versions": ["us"], "new": True,
        "env": dict(env, **FIGHT, TTYD_MAP="hei_01"), "settings": dict(SETTINGS, **m.get("off_settings", {})),
        "input": inp, "expect_shots": ["02_field"], "log_must": ["\\[input\\] battle with "],
        "log_must_not": m["off_must_not"], "timeout": 300,
    }


# the stills' moment: 900 frames after the pick, or for a run of fights (its box is away during the attacks, and
# the picture is black between fights: at 900 frames the rush's still had no box and the refight's was black)
# 215 frames into the first battle: the box in with the status bar, before the first attack (r17's refight
# clip: the battle from its frame ~400, the box up from 572 to 656)
FIGHT_STILL = {"rush": 215, "rush_end": 215, "rush2": 215, "refight": 215, "pit": 215,
               "versus": 900}  # (versus: its opening flames were the still; 900 in is its own 03_fight's moment)


def look_wait(m):
    return ["wait_seq 4 4000", f"wait {FIGHT_STILL[m['id']]}"] if m["id"] in FIGHT_STILL else ["wait 900"]


# after 02_mode, a mode's own later still (steps, stills): the Pit's two-row box in a match, the condition banner
# gone (the first turn's command menu up)
LOOK_AFTER = {"pit": (["wait_command mario 1200", "wait 12", "shot 03_match"], ["03_match"])}


def look_end(m):
    return LOOK_AFTER.get(m["id"], ([], []))


def look(m, lang, asp):
    """the page and the mode's first screen in one language at one aspect"""
    ar, w, h = ASPECTS[asp]
    env = base(m)
    env["TTYD_EXIT_FRAMES"] = 9000
    env.pop("TTYD_MODERUN_EXIT", None)
    inp = page_input(m) + look_wait(m) + ["shot 02_mode"] + look_end(m)[0] + ["end"]
    return {
        "desc": f"Modes matrix, look: {m['feature']}'s page and first screen in {lang} at {asp[:-1]}:{asp[-1:]}",
        "groups": ["modes_matrix", "mm_look"], "versions": ["us"], "new": True, "env": env,
        "settings": dict(SETTINGS, menu_language=LANGS[lang], aspect_ratio=ar, window_w=w, window_h=h,
                         **m.get("settings", {})),
        "input": [x for x in inp if x not in ("shot clip_start",)],
        "expect_shots": ["01_page", "02_mode"] + look_end(m)[1],
        "timeout": 400,
    }


LOOK_MODE_LANG = {"43": "de", "219": "fr"}  # the language the mode's first screen is shown in at that aspect


def look_all(m, asp):
    """the page in each language at one aspect (the language set in the run, the menu opened again each time),
    then the mode's first screen in one"""
    ar, w, h = ASPECTS[asp]
    env = base(m)
    env["TTYD_EXIT_FRAMES"] = 20000
    env.pop("TTYD_MODERUN_EXIT", None)
    inp = ["wait 240"] + step_out(m) + m.get("pre", [])
    for lang, n in LANGS.items():
        inp += [f"setting menu_language {n}", "wait 10"] + TO_MODES + [f"shot {lang}_page"] + CLOSE
    last = LOOK_MODE_LANG[asp]
    # (look_wait as look's: a run of fights is black between them, and a refight won in one turn was black at 900)
    inp += [f"setting menu_language {LANGS[last]}", "wait 10"] + TO_MODES + m["pick"] + look_wait(m) + [
        f"shot {last}_mode", "end"]
    return {
        "desc": f"Modes matrix, look: {m['feature']}'s page in the five menu languages (Japanese: the JP release's) and its first screen in "
                f"{last}, at {asp[:-1]}:{asp[-1:]}",
        "groups": ["modes_matrix", "mm_look"], "versions": ["us"], "new": True, "env": env,
        "settings": dict(SETTINGS, aspect_ratio=ar, window_w=w, window_h=h, **m.get("settings", {})),
        "input": inp, "expect_shots": [f"{lang}_page" for lang in LANGS] + [f"{last}_mode"], "timeout": 500,
    }


def touch(m):
    """the entry by the touch controls on the touch build (a phone sideways, touch only): the Start menu, the
    tabs, the page's row and its confirm all by the on-screen controls; the mode's start and first screen"""
    env = base(m)
    env.update({"TTYD_TOUCH_DEVICE": PHONE, "TTYD_EXIT_FRAMES": 9000})
    env.pop("TTYD_MODERUN_EXIT", None)
    inp = [x for x in page_input(m, touch=True) if x != "shot clip_start"] + look_wait(m) + ["shot 02_mode"] + look_end(m)[0] + ["end"]
    d = {
        "desc": f"Modes matrix, touch: {m['feature']} entered on a phone by the touch controls (Start, the stick to "
                f"Settings, A into {m['page']} > {m['row']}, A to confirm), its first screen",
        "groups": ["modes_matrix", "mm_touch"], "versions": ["us"], "new": True, "build": "touch", "env": env,
        "settings": dict(SETTINGS, **m.get("settings", {})), "input": inp,
        "expect_shots": ["01_page", "02_mode"] + look_end(m)[1], "timeout": 400,
    }
    if m.get("switch"):
        d["file_must"] = {"user/settings.txt": [f"(?m)^{m['switch']}=1$"]}
    else:
        d["log_must"] = [m.get("start_must", m["must"][0])]
    return d


def write(name, d):
    write_json(os.path.join(OUT, name + ".json"), eventize(d))  # (event waits: event_waits.py)


def on(m, d):
    """a graduated feature that ships off (ships_off: its switch, lab_<id>) turned on by name in every row but the
    OFF one: TTYD_LABS=all no longer turns it on"""
    if m.get("ships_off"):
        d["env"][f"TTYD_SET_lab_{m['ships_off']}"] = "1"
    return d


def main():
    if "--list" in sys.argv:
        for m in MODES:
            print(m["id"], "|", m["page"], ">", m["row"])
        return 0
    if "--check" in sys.argv:
        scenario_write.start_check()
    n = 0
    for m in MODES:
        write(f"mm_{m['id']}", on(m, functional(m)))
        if m.get("func_only"):
            n += 1
            continue
        write(f"mm_{m['id']}_off", off(m))
        write(f"mm_{m['id']}_touch", on(m, touch(m)))
        n += 1
        n += 2
        for lang in LANGS:
            write(f"mm_{m['id']}_{lang}_169", on(m, look(m, lang, "169")))
            n += 1
        for asp in LOOK_MODE_LANG:
            write(f"mm_{m['id']}_look_{asp}", on(m, look_all(m, asp)))
            n += 1
    if scenario_write.checking():
        return scenario_write.finish_check("gen_modes_matrix")
    print(f"{n} scenarios for {len(MODES)} modes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
