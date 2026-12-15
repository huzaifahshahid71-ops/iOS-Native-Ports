#!/usr/bin/env python3
"""Writes the modes' extra review runs (tests/port/testpass/mx_*.json, group "modes_extra"): the parts of the
modes the matrix (gen_modes_matrix.py) doesn't reach from a menu row of their own, each with a review clip
(docs/REVIEW_GIFS.md) and stills for the look-first pass (local GAPS_MODES.md).

  local players     the raid and the quiz with 2, 3 and 4 players on this computer ($TTYD_P2_PRESS.., the
                    second_player setting), entered from the Modes hub as the matrix's are
  deeper runs       the Pit in co-op through floors 1-10 and to the 50th floor's boss; a chapter replayed to
                    its end; the Glitz Pit career's matches, Jolene and Leave; Chaos mode's effects one after
                    another; Director's Cut's rooms
  no start row      Dungeon master, Bingo, Ghost races, Your levels, Troubles, the post-game switches (Gold
                    Medal, Gallery, Whacka, Pit Mover, Newsletter readers, the crane), the daily seed,
                    Hardcore's title form, Paper Mario 64's bosses (the player's ROM: $PAPERCUT_PM64_ROM):
                    their own functional scenarios (named below) again, with a clip

    python3 tools/port/gen_modes_extra.py [--list]
    python3 tools/port/testpass.py run modes_extra --run <name> --versions us
"""
import copy
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_modes_matrix as mm  # noqa: E402

ROOT = mm.ROOT
OUT = mm.OUT
GROUPS = ["modes_extra"]
OUTS = {}


def put(name, d):
    OUTS["mx_" + name] = d


def clip(feature, shows, frm="@clip_start", to="@clip_end", step=4, frames=7200):
    c = {"from": frm, "step": step, "frames": frames, "window": "640x480", "feature": feature, "shows": shows}
    if to is not None:
        c["to"] = to
    return c


def frames_of(lines):
    """game frames an input script's plain steps take (wait N, press: 4, hold K N), the others 0"""
    n = 0
    for x in lines:
        w = x.split()
        if not w:
            continue
        if w[0] == "wait" and len(w) > 1 and w[1].isdigit():
            n += int(w[1])
        elif w[0] == "press":
            n += 4
        elif w[0] == "hold" and len(w) > 2 and w[2].isdigit():
            n += int(w[2])
        elif w[0] == "press_until_tab":
            n += TAB_WALK
    return n


# press_until_tab's walk to the Settings tab: a press every 30 frames to tab 5 (input_pc.c), the 148 frames of the
# seven "press right" + "wait 20" it replaced (the quiz rows keep their join and answer times at that)
TAB_WALK = 148


# --- the raid and the quiz with local players ---------------------------------------------------------
MODES = {m["id"]: m for m in mm.MODES}
JOIN = 100  # the players 2-4 come in with A in the field, before player 1 opens the Start menu (wait 240)


def players_env(n, extra=None):
    """players 2..n on this computer: plugged in for the whole run, joined with A (docs/PLAYERS.md)"""
    env = {"TTYD_SET_second_player": "1"}
    for p in range(2, n + 1):
        presses = [f"a@{JOIN + 10 * p}"] + (extra(p) if extra else [])
        env[f"TTYD_P{p}_PRESS"] = ",".join(presses)
    return env


for n in (2, 3, 4):
    m = copy.deepcopy(MODES["raid"])
    m["env"].pop("TTYD_RAID_SOLO", None)
    m["env"].update(players_env(n))
    m["env"]["TTYD_PARTY"] = "1,2,3,4,5,6,7"
    m["feature"] = f"Raid boss ({n} players on one computer)"
    m["shows"] = f"the raid's three acts with {n} players (players 2-{n} on controllers 2-{n})"
    m["timeout"] = 1200 + 300 * (n - 2)
    # (the one-player raid's week line names its players and its Showdown: here n players)
    m["must"] = [x.replace(", 1 players", f", {n} players") for x in m["must"]]
    d = mm.functional(m)
    d["groups"] = GROUPS
    d["desc"] = (f"Modes extra: the raid with {n} players on one computer (controllers 2-{n} plugged in and joined "
                 "with A before the Start menu opens; the second_player setting on): Party games > Raid boss > Play "
                 f"here, its three acts at {100 + 25 * (n - 2)}% HP, won; the auto-battler plays every seat")
    d["clip"]["feature"] = m["feature"]
    d["clip"]["shows"] = "Start menu > Modes > Party games > Raid boss > Play here -> " + m["shows"]
    put(f"raid_{n}p", d)

KEYS = {2: "b", 3: "x", 4: "y"}  # each player's answer button (quiz_aurora.c kButtons): not player 1's A

for n in (2, 3, 4):
    m = copy.deepcopy(MODES["quiz"])
    lines = mm.page_input(m) + m["play"]
    # player 1 joins with the play's first "press a" after the quiz is up, then each question's "press a"
    at = [i for i, x in enumerate(lines) if x == "press a"]
    join_i = at[2]  # (at[0]: the Settings tab's A into the Modes hub, at[1]: the page's row)
    answers = at[3:]  # (the first three questions answered; the rest run out their clocks)
    join_f = frames_of(lines[:join_i])
    answer_f = [frames_of(lines[:i]) for i in answers]

    def extra(p, join_f=join_f, answer_f=answer_f):
        return [f"a@{join_f - 20 + 4 * p}"] + [f"{KEYS[p]}@{f + 8 + 6 * p}" for f in answer_f]

    m["env"] = dict(m.get("env", {}), **players_env(n, extra))
    m["env"]["TTYD_RESULTS_PICK"] = "leave"  # (the results closed by Leave by themselves: no B on them now)
    m["feature"] = f"Quiz party ({n} players on one computer)"
    # (a show of 2-4 players is 8 questions in the quick length, the default: quiz_show_aurora.c roundSize)
    m["must"] = ["\\[quiz\\] up", "\\[quiz\\] 8: ", f"\\[quiz\\] result: {n} players", "\\[quiz\\] over"]
    d = mm.functional(m)
    d["groups"] = GROUPS
    d["desc"] = (f"Modes extra: the quiz party with {n} players on one computer: Party games > Start a quiz party; "
                 f"players 2-{n} join with A on the join screen beside player 1, player 1 begins with Start; the "
                 "first three questions answered by player 1 (A) and each other player with a button of their own "
                 "(B, X, Y) a moment after, the rest left to their clocks; the results for all of them, closed by "
                 "Leave")
    d["clip"]["feature"] = m["feature"]
    d["clip"]["frames"] = 12000  # (eight questions with round cards between: the results came past 7200, fin060b)
    d["clip"]["shows"] = (f"Start menu > Modes > Party games > Start a quiz party -> the join screen with {n} "
                          "players, eight questions, the results")
    put(f"quiz_{n}p", d)


# --- the Pit in co-op, deeper ------------------------------------------------------------------------
PIT = "tests/port/testpass/moderun_pitcoop.json"
# (on the pipe's top, a step to its middle before down: Peach's jump landed 20 from it, where down only walked her
#  off: fin060b playas_modes_coop_peach)
FLOOR_DOWN = ["walk_to 0 70 900", "wait 10", "hold up+a 12", "hold up 6", "wait 30", "walk_to 0 0 120", "where",
              "hold down 60", "wait 400"]
# a floor's fight after its pipe: "any", then the battle waited for (the floor's enemy can run into Mario during the
# wait, and a fight with no enemy NPC left ended the run: fin060b mx_pitcoop_10, floor 3)
FIGHT_ON = ["fight 3000 any", "until battle over 9000", "until control 1200"]
# a rest floor's pipe down rises only once its blue switch is hit (jon_init_evt: evt_mobj_floatswitch_blue at -75 60 0,
# dokan_open2); the walk to the pipe's spot stood on the floor with no pipe there (fin060b mx_pitcoop_10, floor 10)
REST_SWITCH = ["walk_to -75 0 600", "wait 10", "press a", "wait 150"]


def pit_base(floors, timeout):
    d = json.load(open(os.path.join(ROOT, PIT), encoding="utf-8"))
    d["env"]["TTYD_MODERUN_PITCOOP"] = str(floors)
    d["env"]["TTYD_EXIT_FRAMES"] = 200000
    d["groups"] = GROUPS
    d["timeout"] = timeout
    d["new"] = True
    return d


d = pit_base(10, 1500)
inp = ["wait_map jon_00 3000", "wait 120", "shot clip_start", "where", "shot 01_floor1"]
for f in range(1, 11):
    if f == 10:  # (the tenth floor: a rest floor, no enemy: its pipe straight away)
        inp += ["wait 60", "shot 10_rest", "press_until_control a 600"] + REST_SWITCH + FLOOR_DOWN
    else:
        inp += (["fight 3000"] if f == 1 else FIGHT_ON) + ["wait 300"] + (["shot clip_end"] if f == 2 else []) + FLOOR_DOWN
    if f == 5:
        inp += ["shot 05_floor6"]
inp += ["shot 11_floor11", "wait 3000", "end"]  # (the run left on floor 11: TTYD_MODERUN_EXIT ends it first)
d["input"] = inp
d["desc"] = ("Modes extra: the Pit of 100 Trials in co-op through floors 1-10 (TTYD_MODERUN_PITCOOP=10: the second "
             "player on the partner, the run left once floor 11 is reached): each of floors 1-9's enemy walked into "
             "and beaten, down its pipe; the tenth floor's rest room and its pipe; the run left from floor 11, the "
             "file's pouch and partner back. The clip: floors 1-2; stills on floors 1, 6, 10 and 11")
d["log_must"] = ["\\[pit\\] co-op run from gor_01", "\\[moderun\\] Pit in co-op: floor 11 reached",
                 "\\[pit\\] co-op run over at floor 11,", "\\[moderun\\] done"]
d["clip"] = clip("Pit of 100 Trials in co-op (floors 1-10)", "floor 1's fight and pipe, floor 2's")
put("pitcoop_10", d)

d = pit_base(49, 900)
# (the floor counter set on floor 1 to 48, so its pipe leads to floor 50 as if the run had come down so far, and the
#  run left there: TTYD_MODERUN_PITCOOP=49. The Pit has no boss on the 50th floor, only Bonetail on the 100th
#  (Gloomtail is the Pit of 1000's, pit1000_aurora.c), so the row waited for ever for a battle there (fin060b). A
#  floor's way down is fitted to its number as it comes in (jon_init_evt), so floor 1's pipe still goes to jon_00's
#  map: floor 50 is the rest room's layout on jon_00's map, whose blue switch raised no pipe; a start from floor 49
#  (counter 47, its way down to jon_04) met enemies a level-1 file can't hurt, the auto-battler ran away for ever)
d["input"] = (["wait_map jon_00 3000", "wait 120", "where", "fight 3000", "wait 300", "gsw 1321 48"]
              + FLOOR_DOWN[:-1]
              + ["wait 120", "where", "shot clip_start", "shot 01_floor50", "press_until_control a 4000",
                 "wait 60", "shot 02_rest50", "shot clip_end", "wait 3000", "end"])
d["desc"] = ("Modes extra: the Pit of 100 Trials in co-op to its 50th floor (floor 1 beaten, the floor counter set to "
             "48 there, gsw 1321, GSW_JON_FLOOR, so its pipe leads to floor 50 as if the run had come down so far): "
             "floor 50's rest floor reached and the run left there (TTYD_MODERUN_PITCOOP=49), the file's pouch and "
             "partner back")
d["log_must"] = ["\\[pit\\] co-op run from gor_01", "\\[moderun\\] Pit in co-op: floor 50 reached",
                 "\\[pit\\] co-op run over at floor 50,", "\\[moderun\\] done"]
d["clip"] = clip("Pit of 100 Trials in co-op (to the 50th floor)", "floor 1's fight and pipe, floor 50", step=5)
put("pitcoop_boss50", d)


# --- the others: their own functional scenarios again, with a clip -------------------------------------
def again(src, name, feature, shows, start=1, end=None, frm=None, frames=2400, step=4, edit=None, desc=None):
    """src's scenario again with a clip: `shot clip_start` before input line `start`, `shot clip_end` before line
    `end` (an index, or the text of the script's last such line; default: before its "end", else last); with no
    input script, frm..frm+frames by game frame"""
    d = json.load(open(os.path.join(ROOT, "tests", "port", "testpass", src + ".json"), encoding="utf-8"))
    inp = d.get("input")
    if isinstance(inp, str):
        inp = [x.strip() for x in open(os.path.join(ROOT, inp), encoding="utf-8")
               if x.strip() and not x.strip().startswith("#")]
    d["groups"] = GROUPS
    d["versions"] = ["us"]
    d["new"] = True
    d["desc"] = (desc or f"Modes extra: {src} again with a review clip") + " (from " + src + ".json)"
    if inp:
        e = (len(inp) - 1 - inp[::-1].index(end) if isinstance(end, str) else end) if end is not None else \
            (inp.index("end") if "end" in inp else len(inp))
        inp = inp[:e] + ["shot clip_end"] + inp[e:]
        inp = inp[:start] + ["shot clip_start"] + inp[start:]
        d["input"] = inp
        d["clip"] = clip(feature, shows, step=step, frames=max(frames, 7200))
    else:
        d["clip"] = clip(feature, shows, frm=frm or 300, to=None, step=step, frames=frames)
    if edit:
        edit(d)
    put(name, d)


def pm64(d):
    d["env"]["TTYD_PM64_ROM"] = "{pm64rom}"
    d["clip"]["max_mb"] = 10  # (a busy fight: a minute at step 6 was 8.0 MB)


again("walk_party_dm_4p_local", "dungeon_master_4p", "Dungeon master (4 players on one computer)",
      "the Multiplayer page's Dungeon master: the dungeon master's picks, the bosses' fights")
def bingo(d):
    # (the moderun ends the game TTYD_MODERUN_EXIT frames after the line is called, inside the script's last long
    # wait, so a clip_end after it was never reached: the clip ends 300 frames after the line, the exit after that)
    inp = d["input"]
    inp.remove("shot clip_end")
    i = inp.index("wait 900")
    inp[i:i + 1] = ["wait 300", "shot clip_end"]
    inp.insert(inp.index("end"), "wait 900")  # (the moderun's own exit, after its "[moderun] done", inside it)
    d["env"]["TTYD_MODERUN_EXIT"] = "600"


again("moderun_bingo", "bingo", "Bingo", "a new card, its top row met square by square, the line called",
      edit=bingo)
# (the clip ends before the route's last wait: the race ends the program TTYD_GHOST_RACE_EXIT frames in, inside
# that wait, so a clip_end after it was never reached)
again("ghost_race_race", "ghost_race", "Ghost races",
      "a recorded route raced against its ghost: the race box, the split in the sewers",
      end="wait 6000",
      desc="Modes extra: ghost_race_race again with a review clip (run ghost_race_record in the same run first: "
           "its route is this one's ghost)")
again("levels_build_play", "levels", "Your levels", "a level built, saved, shared, added back, played, won, left",
      start=0)
again("trouble_deliver", "trouble_deliver", "Troubles (bring an item)", "a Trouble made, taken, an item delivered")
again("trouble_find", "trouble_find", "Troubles (find something)", "a Trouble made, taken, the thing found")
# (a second's wait first: at the first frame of play the room is still fading in, so clip_start was black)
again("gold_medal_progress", "gold_medal", "Gold Medal", "the Gold Medal's progress", start=0,
      edit=lambda d: d["input"].insert(0, "wait 60"))
again("postgame_gallery", "gallery", "Gallery", "the Gallery shut, then open: its models turning, the next")
again("postgame_whacka", "whacka", "Whacka in the Pit", "floor 100's Whacka: talk, fight, his Bump; Keelhaul's")
again("postgame_mover", "pit_mover", "Pit Mover", "refused, then straight to the 50th floor's rest room")
again("postgame_news_readers", "newsletter", "Newsletter readers", "the readers in Petalburg, Glitzville, Twilight")
again("moderun_crane", "crane", "The crane game's prizes", "the X-Naut Fortress's crane played and left")
# (the clips below end where their "shows" does: the whole script runs past the clip's 7200 frames)
again("moderun_daily", "daily_seed", "Daily seed", "a daily file: its seed, its goal, the first rooms",
      end="walk_to e_bero 1500")
again("daily_specials_gor_01", "daily_specials", "Daily specials", "the day's specials in Rogueport")
again("moderun_hardcore", "hardcore_title", "Hardcore (the title's form)",
      "the title's new-file form with hardcore on, the file marked one-life, its first scene",
      end="press_until_map a gor_00 30000")
again("moderun_glitz_career", "glitz_career", "Glitz Pit career (matches, Jolene, Leave)",
      "a career: the locker room, Jolene's rest, a match won, Leave, continued", frm=300, frames=7200, step=5)
again("moderun_glitz_career_lost", "glitz_career_lost", "Glitz Pit career (a match lost)",
      "a match won but its condition broken: lost", frm=300, frames=6000, step=5)
again("pm64_boss_01", "pm64_jr_troopa", "Paper Mario 64 bosses (Jr. Troopa)", "the boss rush's Jr. Troopa fought",
      frames=7200, step=6, edit=pm64, end="shot boss_08")
# (a minute of each fight: to boss_15 at step 5 the GIF was 11-17 MB, over the 8 MB)
again("pm64_boss_05", "pm64_boss_05", "Paper Mario 64 bosses (step 21)", "a Paper Mario 64 boss fought",
      frames=7200, step=6, edit=pm64, end="shot boss_08")
again("moderun_chapter", "chapter1_end", "Chapter select (chapter 1 to its end)",
      "the chapter replayed: Hooktail's end, the Crystal Star, back in Rogueport", frm=2000, frames=7200, step=6,
      desc="Modes extra: chapter 1 replayed to its end (PENDING as moderun_chapter is: the story hooks may not "
           "play a whole chapter yet; a failure says how far it got)")


# --- Director's Cut's rooms ----------------------------------------------------------------------------
# All after the story (405), where a look found nothing new: each row walks to the restored thing
# itself (walk_to npc: its name in the map's setup) and proves it by its own log line, its battle there and stills.
# The rooms: the setup files on the disc (m/<map>/s) and the RELs' battle databases (rels/*/src/data/battle).
def dc_battle(room):
    return f"^\\[story\\] battle \\(story 405, map '{room}'\\)"


def dc_meet(npc, frames=1200, into_fight=0):
    """walk into a field enemy (its touch starts the fight), the fight played out, a still after (r60_e: the walk
    ends at the touch, frames before the battle is up, so a wait_battle there passed at once and gon_04's and
    muj_02's rows ended before their fights: the battle's start is waited for first). The still after waits past
    the beaten foe's puff of smoke. into_fight: the still that many frames into the fight instead of
    after it (muj_02)"""
    after = ([f"wait {into_fight}"] if into_fight else
             ["wait_seq 2 6000", "until still 900",
              "wait 120 # dwell: past the beaten foe's puff of smoke (its 500 ms dead event)"])
    return [f"walk_to npc {npc} {frames}", "wait_seq 4 600", "wait 240", "shot 02_battle"] + after + \
        ["shot 03_after", "where npcs"]


def spring_jump():
    """the Spring Jump (Ultra Boots) as a player does it: a hop in place with A held, the stick turned round with A
    still held from past the hop's top through its landing (that starts it), three more turns in its crouch (the
    charge), then A let go: the launch. (Once "hold a 40": the stick then turned only after the landing, so no
    Spring Jump started and the last "hold a 6" was a plain hop; and two turns gave the weakest launch, 40 high)"""
    ring = [(100, 0), (92, 38), (71, 71), (38, 92), (0, 100), (-38, 92), (-71, 71), (-92, 38), (-100, 0),
            (-92, -38), (-71, -71), (-38, -92), (0, -100), (38, -92), (71, -71), (92, -38)]
    turns = [f"stick {x} {y} 1 a" for _ in range(3) for x, y in ring]
    return (["hold a 20 # a standing hop, the stick still: the US game counts the spin only past the hop's 18th "
             "frame in the air (mot_jump JABARA_CHK), through the landing"] + turns
            + ["# landed in the Spring Jump's crouch, A still held: three more turns of the stick charge it to its "
               "top (mot_jabara hammerChargeLv 3), then A let go: the launch (213 up, to the ceiling)"] + turns + ["hold a 6"])


START = ["wait 60", "where npcs", "where", "shot clip_start", "shot 01_room"]
END = ["where", "shot clip_end", "end"]
DC_ROOMS = [  # name, map (and entrance), what comes back there, input, its log lines, env added
    ("gon_04", "gon_04,e_bero_1", "Hooktail Castle's first Dull Bones (ホネノコ1, its own battle: two Dull Bones; "
     "e4_r5's fight of four was the room's own ホネノコ2, at -350 by the west door), in at the east door, put on the "
     "floor at 300 0 80 (east of the others) and walked into", START + ["goto 300 0 80", "wait 20"]
     + dc_meet("ホネノコ1") + END,
     ["\\[directors\\] gon_04: \\S+ added", dc_battle("gon_04")], {}),
    ("jin_03", "jin_03", "Creepy Steeple's two Swoopers hanging over the stairs (バサバサ１/２): the stairs climbed "
     "a step a jump (each step 30 across, 25 up, along z 0: mapdump), each fight they swoop into played out",
     START + ["walk_to 45 0 300"] + [x for s in (15, -15, -45, -75, -105, -135)
                                     for x in (f"jump_to {s} 0", "wait_battle 3000", "wait 60", "wait_battle 3000")]
     + ["wait 200", "wait_battle 3000", "shot 02_after", "where npcs"] + END,
     ["\\[directors\\] jin_03: \\S+ added", dc_battle("jin_03")], {}),
    ("jin_07", "jin_07,e_bero", "Creepy Steeple's Boos in the big chest's room (テレサ１/２), in from jin_06's door, "
     "the nearer one walked into", START + dc_meet("テレサ２") + END,
     ["\\[directors\\] jin_07: \\S+ added", dc_battle("jin_07")], {}),
    ("muj_02", "muj_02", "Keelhaul Key's jungle's four Green Fuzzies: the game takes the jungle's Fuzzies away after "
     "chapter 5, Director's Cut keeps the one whose fights include the four (チョロボン１); walked into; "
     "TTYD_DIRECTORS_CUT_ONLY: its fight is the restored group itself (the list's own odds give it 1 time in 5)",
     START + dc_meet("チョロボン１", into_fight=900) + END,
     ["^\\[directors\\] muj_02 asks: on", "^\\[directors\\] battle: the restored group only", dc_battle("muj_02")],
     {"TTYD_DIRECTORS_CUT_ONLY": "1"}),
    ("win_00", "win_00", "Boggly Woods' other enemy groups (the flag nothing sets: Cleft with one or two Pale "
     "Piranhas, two Clefts with one), taken by the first room's field enemies; the Pale Piranha walked into, "
     "a still of its foes", START + ["walk_to npc パックン１ 1200", "wait 200", "shot 02_battle", "wait_battle 3000",
                                     "wait 120", "shot 03_after"] + END,
     ["^\\[directors\\] win_00: a field enemy takes Boggly Woods' other enemy groups", dc_battle("win_00")], {}),
    ("tik_09", "tik_06", "the sewers' cut pipe rooms: tik_06's tall pipe Mario only ever came out of (dokan_3, its "
     "top at 90) leads down into tik_09; Mario stood on its top (goto, the Spring Jump's place: "
     "mx_directors_cut_tik_09_spring plays that) and down, then tik_09 looked round",
     START + ["goto dokan_3", "wait 30", "where", "hold down 40", "wait_map tik_09 600", "wait 120", "where",
              "shot 02_room", "hold left 90", "wait 30", "hold right 120", "wait 30", "shot 03_room",
              "where npcs"] + END,
     ["\\[input\\] where: map 'tik_09"], {}),
    ("tik_09_spring", "tik_06", "the way a player reaches the tall pipe's top (dokan_3, at 90: past a jump): the "
     "Spring Jump (Ultra Boots) beside it, steered onto it in the air, then down into tik_09",
     # (the jump rises and falls straight; with Director's Cut on, the stick steers his fall onto the pipe while
     # he is above its top: mot_jabara.c jabaraSteerOntoPipe. Up to the ceiling and its bump (~110 frames),
     # the stick toward the pipe early in the slow fall, then let go before the landing, or he walks off it)
     START + ["give 0x7", "give 0x8", "wait 10", "walk_to 180 -178 400", "wait 30", "where have 8", "where"]
     + spring_jump()
     + ["wait 110", "where", "stick 45 45 30", "where", "wait 150", "where",
        "hold down 40", "wait_map tik_09 600", "wait 120", "where",
        "shot 02_room"] + END,
     ["^\\[input\\] where: map 'tik_06', Mario at \\d+ 90 -\\d+", "\\[input\\] where: map 'tik_09"], {}),
]
DC_DESC_AFTER = {"muj_02": " (the row stops 900 frames into the fight: its Green Fuzzies split and one uses a held "
                            "Sleepy Sheep, so the auto-battler sleeps through thousands of frames and the fight never "
                            "ends inside a row: gw9_muj02 probes)"}
for room, start, what, lines, must, extra in DC_ROOMS:
    put(f"directors_cut_{room}", {
        "desc": f"Modes extra: Director's Cut on (its switch: directors_cut=1) after the story (405), {room}: {what} "
                "(the auto-battler, god mode)" + DC_DESC_AFTER.get(room, ""),
        "groups": GROUPS + ["directors_cut_405"], "versions": ["us"], "new": True,
        "env": dict({"TTYD_MAP": start, "TTYD_STORY": "405", "TTYD_PARTY": "1,2,3,4,5,6,7", "TTYD_AUTO_TEXT": "1",
                     "TTYD_EXIT_FRAMES": 20000}, **mm.FIGHT, **extra),
        "settings": dict(mm.SETTINGS, directors_cut=1),
        "input": lines,
        "expect_shots": ["01_room"], "log_must": must,
        "log_must_not": ["\\[input\\] FAIL"],
        "timeout": 600,
        "clip": clip(f"Director's Cut ({room})", what),
    })
put("directors_cut_levelup", {
    "desc": "Modes extra: Director's Cut on (its switch: directors_cut=1) after the story (405): a level-up's choice "
            "(99 Star Points, then a Petal Meadows fight won) asks \"Is this OK?\" before the raise (its text on every "
            "disc, a box nothing opened); the auto-battler's A answers Yes; $TTYD_DIRECTORS_CUT_SHOTS: a still of the "
            "box (dc_levelup_confirm) as it opens (the auto-battler, god mode)",
    "groups": GROUPS + ["directors_cut_405"], "versions": ["us"], "new": True,
    "env": dict({"TTYD_MAP": "hei_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
                 "TTYD_EXIT_FRAMES": 40000, "TTYD_DIRECTORS_CUT_SHOTS": "1"}, **mm.FIGHT),
    "settings": dict(mm.SETTINGS, directors_cut=1),
    "input": ["wait 240", "press_until_control b 1500", "wait 30", "starpoints 99", "where", "shot clip_start",
              "shot 01_room", "battle 0", "wait_seq 4 1500", "wait_seq 2 30000", "wait 120", "shot 02_after",
              "press_until_control a 3000", "wait 60"] + END,
    "expect_shots": ["01_room"],
    "log_must": ["^\\[directors\\] level-up: \"Is this OK\\?\" asked", "^\\[shot\\] wrote \\S*dc_levelup_confirm"],
    "log_must_not": ["\\[input\\] FAIL"],
    "timeout": 600,
    "clip": clip("Director's Cut (level-up)", "a level-up's choice asking \"Is this OK?\" before the raise"),
})


# The level-up box's release-bar rows: its text on each disc (the box is the game's own words:
# EU's four languages, JP's), at 4:3 and 21:9, on a phone either way, and answered by the keyboard, the mouse and a
# finger alone. TTYD_AUTO_LVUP_OFF: the auto-battler wins the fight and leaves the level-up to the input (as the
# choice_ptr_lvup rows); the blocks by the input's own way, then the box's Yes (its rows: battle_seq_end.c's
# kRows, -25 and -50 in the menu's units, y up; a 4:3 window for the pointer's fractions).
DC_LVUP_ENV = {"TTYD_MAP": "hei_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
               "TTYD_EXIT_FRAMES": 40000, "TTYD_DIRECTORS_CUT_SHOTS": "1"}
DC_LVUP_START = ["wait 240", "press_until_control b 1500", "wait 30", "starpoints 99", "where", "shot clip_start",
                 "shot 01_room", "battle 0", "wait_seq 4 1500"]
DC_ASKED = "^\\[directors\\] level-up: \"Is this OK\\?\" asked"
DC_LANGS = {"de": (2, "eu", "de"), "fr": (3, "eu", "fr"), "es": (4, "eu", "es"), "it": (5, "eu", "it"),
            "ja": (6, "jp", None)}


def dc_lvup(name, desc, inp, must, versions=("us",), env=None, settings=None, build=None, shots=("01_room",)):
    d = {"desc": "Modes extra: Director's Cut on (its switch: directors_cut=1) after the story (405), the level-up's "
                 "\"Is this OK?\" box: " + desc,
         "groups": GROUPS + ["directors_cut_405", "directors_cut_405_bar"], "versions": list(versions), "new": True,
         "env": dict(DC_LVUP_ENV, **mm.FIGHT, **(env or {})),
         "settings": dict(mm.SETTINGS, directors_cut=1, **(settings or {})),
         "input": DC_LVUP_START + inp + END,
         "expect_shots": list(shots), "log_must": [DC_ASKED] + must,
         "log_must_not": ["\\[input\\] FAIL", "\\[flows\\] FAIL"], "timeout": 900,
         "clip": clip(f"Director's Cut (level-up box, {name})", "the level-up's \"Is this OK?\" box answered")}
    if build:
        d["build"] = build
    put(f"directors_cut_levelup_{name}", d)


for lang, (menu, version, code) in DC_LANGS.items():
    dc_lvup(lang, f"its text in {lang} (the {version.upper()} disc's own words; the menus in {lang} too); the "
                  "auto-battler's A answers Yes; a still of the box as it opens (dc_levelup_confirm)",
            ["wait_seq 2 30000", "wait 120", "shot 02_after", "press_until_control a 3000", "wait 60"],
            ["^\\[shot\\] wrote \\S*dc_levelup_confirm"], versions=[version],
            env={"TTYD_LANGUAGE": code} if code else None, settings={"menu_language": menu})
for tag, st in (("43", {"widescreen": 0, "window_w": 960, "window_h": 720}),
                ("219", {"widescreen": 1, "aspect_ratio": 4, "window_w": 1680, "window_h": 720})):
    dc_lvup(tag, f"at {'4:3' if tag == '43' else '21:9'}: the blocks and the box where they belong at this shape",
            ["wait_seq 2 30000", "wait 120", "shot 02_after", "press_until_control a 3000", "wait 60"],
            ["^\\[shot\\] wrote \\S*dc_levelup_confirm"], settings=st)
dc_lvup("keys", "by the keyboard alone (dev key, the keyboard's port as bound): the blocks reached by the arrow "
                "keys, A on one, the box asked, A on its Yes (the cursor's first row): the raise goes on",
        ["dev until lvend 30000", "dev wait 60", "dev mash key right lvup 900", "dev wait 30", "shot blocks",
         "dev key a 4", "dev until lvbox 600", "dev wait 30", "shot box", "dev key a 4", "dev wait 180",
         "wait_seq 2 6000", "wait 60"],
        [], env={"TTYD_AUTO_LVUP_OFF": "1"}, shots=("01_room", "blocks", "box"))
dc_lvup("mouse", "by the mouse (a 4:3 window; the curtain's push by the keyboard, as choice_ptr_lvup_mouse): the BP "
                 "block clicked (Mario goes to it) and again (chosen), "
                 "the box asked, a click on its Yes (lvbox:yes; the first row, already the cursor's: chosen)",
        ["dev until lvend 30000", "dev wait 60", "dev mash key right lvup 900", "dev wait 30", "shot blocks",
         "dev click lvup:2", "dev wait 120", "dev click lvup:2", "dev until lvbox 600", "dev wait 30", "shot box",
         "dev click lvbox:yes", "dev wait 180", "wait_seq 2 6000", "wait 60"],
        ["^\\[menu\\] level-up: tap on block 2 \\(selected: 2\\)$", "\\[flows\\] click lvbox:yes: at ",
         "^\\[menu\\] level-up box: tap on row 0 \\(selected: 0\\), chosen$"],
        env={"TTYD_AUTO_LVUP_OFF": "1"}, settings={"widescreen": 0, "window_w": 960, "window_h": 720},
        shots=("01_room", "blocks", "box"))
for tag, w, h, device in (("touch_port", 1170, 2532, "1170x2532@460,0,141,0,102"),
                          ("touch_land", 2532, 1170, "2532x1170@460,141,0,141,63")):
    dc_lvup(tag, f"on a phone held {'upright' if 'port' in tag else 'on its side'} (the touch build, {w} x {h}), "
                 "by touch alone: the curtain pushed by the on-screen stick, the BP block tapped twice (chosen), "
                 "the box asked, a finger on its Yes (flows' lvbox:yes)",
            ["dev until lvend 30000", "dev wait 60", "dev mash touch stick-right lvup 900", "dev wait 30",
             "shot blocks", "dev finger lvup:2", "dev wait 120", "dev finger lvup:2", "dev until lvbox 600",
             "dev wait 30", "shot box", "dev finger lvbox:yes 4", "dev wait 180", "wait_seq 2 6000", "wait 60"],
            ["^\\[menu\\] level-up: tap on block 2 \\(selected: 2\\)$", "\\[flows\\] finger lvbox:yes: at ",
             "^\\[menu\\] level-up box: tap on row 0 \\(selected: 0\\), chosen$"],
            env={"TTYD_AUTO_LVUP_OFF": "1", "TTYD_TOUCH_DEVICE": device},
            settings={"widescreen": 1, "window_w": w, "window_h": h}, build="touch",
            shots=("01_room", "blocks", "box"))


# --- Chaos mode: several effects ------------------------------------------------------------------------
walk = []
for k in range(14):  # (an effect every 30 s of play: some 3.5 minutes, the field and a fight)
    walk += ["hold right 120", "wait 60", "hold left 120", "wait 60", f"shot c{k:02d}"] if k != 6 else \
        ["fight 3000", "wait 300", f"shot c{k:02d}"]
put("chaos_effects", {
    "desc": "Modes extra: Chaos mode on (chaos_mode=1) in Petal Meadows for some three and a half minutes of play, "
            "walking and one fight: an effect every 30 seconds, several in a row (each logged [chaos] <name>), "
            "with a still each 6 seconds",
    "groups": GROUPS, "versions": ["us"], "new": True,
    "env": dict(mm.SWITCH_FIELD, **mm.FIGHT, TTYD_EXIT_FRAMES=40000),
    "settings": dict(mm.SETTINGS, chaos_mode=1),
    "input": ["wait 240", "press_until_control b 1500", "shot clip_start"] + walk + ["shot clip_end", "end"],
    "log_must": ["(\\[chaos\\] [\\s\\S]*){5}"], "timeout": 600,
    "clip": clip("Chaos mode (several effects)", "the field and a fight, an effect every 30 s", step=6,
                 frames=13000),
})


def main():
    if "--list" in sys.argv:
        for k in OUTS:
            print(k)
        return
    for k, d in OUTS.items():
        mm.write(k, d)
    print(f"{len(OUTS)} scenarios (modes_extra)")


if __name__ == "__main__":
    main()
