#!/usr/bin/env python3
"""Writes the gameplay matrix (tests/port/testpass/gm_*.json, group "gameplay_matrix"): every Remake rule,
Enhancement, Challenge and Gameplay row turned on and off from its own row of the Start menu's Settings tab
($TTYD_PAUSE_ROW only puts the cursor on it; the presses are the script's), the menu closed the way a player
closes it, then the place where the rule decides played, with the rule's decision in the log ($TTYD_RULE_TRACE:
"[rule] KEY on: ..." / "[rule] KEY off: ...", port/include/port/rules.h, or the feature's own line), and a
review clip from the menu opening to the rule at work (docs/REVIEW_GIFS.md).

  gm_<id>_on        the setting off at the start, turned on from its row (settings.txt says so), the rule's
                    "on" decision seen, its "off" one never (groups gameplay_matrix, gm_on)
  gm_<id>_off       the setting on at the start, turned off from its row, the game's own way seen and the
                    rule's never (gm_off)
  gm_page_<page>_<asp>  the page's rows walked top to bottom in the six menu languages, stills every few rows
                    (the language changed in the run, the menu opened again each time), at 4:3, 16:9, 21:9
                    (gm_look)

    python3 tools/port/gen_gameplay_matrix.py [--list] [--check]   (--check: write nothing, exit 1 if a file differs)
    python3 tools/port/testpass.py run gm_on --run <name> --versions us
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import scenario_write  # noqa: E402
from scenario_write import write_json, write_text  # noqa: E402
from event_waits import eventize  # noqa: E402

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6}  # menu_language (tr.cpp: 0 is Auto)
ASPECTS = {"43": (1, 960, 720), "169": (2, 1280, 720), "219": (4, 1680, 720)}  # aspect_ratio, window

# Rogueport, the story over: where most rows are turned on
FIELD = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_AUTO_TEXT": "1", "TTYD_RULE_TRACE": "1",
         "TTYD_EXIT_FRAMES": 60000}
SETTINGS = {"background_input": 1, "skip_any_scene": 1}
# the auto battler, Mario unhurt; the battles a rule needs a few turns of: no extra power
FIGHT = {"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200", "TTYD_GOD": "1"}
FIGHT_FAST = dict(FIGHT, TTYD_GOD_POWER="10")
# the Start menu's Settings tab: right seven times from the first tab, then A ($TTYD_PAUSE_ROW opens it on the row)
TO_SETTINGS = ["press start", "wait 60"] + ["press_until_tab right settings 600", "wait 20"] + ["press a", "wait 90"]
# (the port's menus go back on the menu back: a right click; the input script's "b" is the game's B)
def close(levels):
    return ["back", "wait 30"] * (levels - 1) + ["back", "wait 90"]


TAB_BACKS = 3   # a tab's page (Gameplay, Remake, Challenges): page, categories, the tabs
# (a page the Start menu shows as a two-page book: the path puts the cursor on its left page's entry, A moves into the
# right page's rows, one more back to leave it. Remake rules' panels and these rows' pages, as the game lays them out)
BOOK_CATS = {"Battle", "Items and coins", "Quality of life", "Scenes and text"}


def remake_categories():
    """Remake rules' categories (remake_rules_merge.cpp): {label: [keys]}, and the keys with a row of their own"""
    path = os.path.join(ROOT, "port", "settings", "features", "remake_rules_merge.cpp")
    with open(path, encoding="utf-8") as fh:
        src = fh.read()
    arrays = {m.group(1): re.findall(r'\{"(\w+)",\s*\d+\}', m.group(2))
              for m in re.finditer(r"const Rule (k\w+)\[\] = \{(.*?)\};", src, re.S)}
    cats = {m.group(1): arrays[m.group(2)] for m in re.finditer(r'CAT\("([^"]+)",.*?\b(k\w+)\)', src, re.S)}
    return cats, arrays.get("kOwn", [])


CATS, OWN = remake_categories()


def remake_on_values():
    """each Remake rules change's value that counts as on (the Rule tables' second field: Bag size's is 2)"""
    path = os.path.join(ROOT, "port", "settings", "features", "remake_rules_merge.cpp")
    with open(path, encoding="utf-8") as fh:
        return {k: int(v) for k, v in re.findall(r'\{"(\w+)",\s*(\d+)\}', fh.read())}


ON_VALUE = remake_on_values()
CAT_OF = {k: c for c, keys in CATS.items() for k in keys}
PAGE_BACKS = 4  # an Enhancements page: page, Enhancements' pages, categories, the tabs
GET_CONTROL = ["press_until_control b 1500", "wait 30"]

FEATURES = []


def feat(**f):
    if f["tab"] == "Challenges":  # (a tool tab: on the full settings page only, pause_settings_aurora.c toolTab)
        f.setdefault("fullpage", True)
        f.setdefault("open", True)
        f.setdefault("note", "the full settings page's row, the controller's focus put on it by name")
    FEATURES.append(f)


# (a log line after the row was changed: after the 02_set still's line)
AFTER_SET = "(?s)\\[shot\\] wrote [^\\n]*__02_set\\.png$.*"


def trace(key, state):
    return f"^\\[rule\\] {key} {state}: "


def battle(n, pre=(), mid=(), turns_wait=30000, clip_end=True, fight=2400, first=(), during=()):
    """a battle of the room's table (`battle N`), played by the auto battler to its end (clip_end False: the
    clip goes on past the battle, the caller marks its end: a card shown after it). With foe_hp the rule gets
    `fight` frames of the long fight after the clip, then every enemy is left at 1 HP so it ends: r31's Petal
    Meadows rows (four Goombas at 30 HP, Mario at level 1 doing 1 a hit) dealt 116 in 30000 frames. `first`:
    the script's own presses from Mario's first command menu on (what the auto battler doesn't press: Power
    Lift's arrows, A at an attack for the Guard stance). `during`: steps while the battle lasts, before its end is
    waited for"""
    before, inside = in_battle(pre)
    end = [f"wait_battle {fight}", "foe_hp 1"] if any(s.startswith("foe_hp") for s in inside) else []
    return before + [f"battle {n}", "wait_seq 4 1500", "wait 20"] + units_up(inside or first) + inside + list(
        first) + ["wait 220", "shot 03_battle"] + list(mid) + [
        "wait 600", "shot 04_battle"] + (["shot clip_end"] if clip_end else []) + end + list(during) + [
        f"wait_seq 2 {turns_wait}", "wait 120", "shot 05_after"]


# a card shown in the field after a battle (the grade's, the recap's: 480 frames at most from the battle's end):
# the clip runs on until it has gone, its way in and out both in the GIF
CARD_AFTER = ["wait 240", "shot 06_card", "wait 180", "shot clip_end"]
# (the grade card comes on the battle's end: a still every 60 frames while the battle lasts, 40 at most)
GRADE_STILLS = [s for k in range(1, 41) for s in ("wait_battle 60", f"shot e{k:02d}_end")]
# the Start menu's Items tab, by its id (win_root.c: 2), not a count of rights (Party comes with the story)
ITEMS_TAB = ["press start", "wait 60", "press_until_tab right 2 600", "wait 20", "press a", "wait 40"]


def in_battle(pre):
    """pre split: the steps that act on the battle's units (foe_hp, partner_sleep: nothing to set before the
    battle is up, where they were first written and set 0 enemies), and the rest"""
    inside = [s for s in pre if s.split()[0] in ("foe_hp", "partner_sleep")]
    return [s for s in pre if s not in inside], inside


def units_up(inside):
    """before the steps on the battle's units: Mario's first command menu (the units are made by then). 20 frames
    after sequence 4 they weren't yet: r16's foe_hp set 0 enemies (ohko, stagehand) and partner_sleep found no
    partner, so a Magnus 2.0 at 70 HP outlasted 60000 frames"""
    return ["wait_command mario 3000"] if inside else []


def menu_battle(n, pre=(), menu=()):
    """a battle whose menu the script drives (no auto battler): the menu's frames are the proof"""
    before, inside = in_battle(pre)
    # (battle menus moved by the stick held 3 frames; the D-pad works too since 0.6.0: input_parity_battle_menus)
    stick = {"press right": "stick 127 0 3", "press left": "stick -127 0 3", "press down": "stick 0 -127 3",
             "press up": "stick 0 127 3"}
    menu = [stick.get(s, s) for s in menu]
    return before + [f"battle {n}", "wait_seq 4 1500", "wait 20"] + units_up(inside) + inside + ["wait_command mario 3000", "wait 30",
                                                                               "shot 03_menu"] + list(menu) + ["shot clip_end", "wait 60"]


def warp(room, after=()):
    """into another room by the Practice tab's warp (the rule's things are placed as a room loads)"""
    return [f"practice warp {room}", f"wait_map {room} 1200", "wait 120"] + list(after)


# ---------------------------------------------------------------- Remake > Field
R = "Remake"
feat(id="notice", tab=R, row="Shorter enemy notice range", key="remake_notice_range",
     env={"TTYD_MAP": "hei_01", "TTYD_STORY": "25", "TTYD_PARTY": "1"},
     play=["hold right 90", "wait 60", "shot 03_field", "hold right 60", "wait 120", "shot clip_end"],
     shows="Petal Meadows' Goombas noticing Mario later")
feat(id="projectile", tab=R, row="Field projectiles hurt", key="remake_projectile_hurt",
     env=dict(FIGHT, TTYD_MAP="gon_04", TTYD_STORY="30", TTYD_PARTY="1"), pre=["hp 10"],
     play=["walk_to -90 0 300", "wait 400", "shot 03_field", "wait 300", "shot clip_end", "wait_seq 2 20000"],
     note="a Dull Bones' bone touching Mario: 1 HP and a blink (on), a battle (off). Mario waits between two of "
          "them, in throwing range: walked into one, its body started the fight and no bone was thrown (fin35)",
     shows="a Dull Bones' thrown bone: 1 HP and a blink instead of a battle")
feat(id="pipe_a", tab=R, row="Pipes with A", key="remake_pipe_a",
     env={"TTYD_MAP": "tik_14", "TTYD_STORY": "405"},
     play=["walk_to dokan_1 stop 600", "wait 30", "shot 03_on_pipe", "press a", "wait 60", "hold down 30",
           "wait 300", "where", "shot 04_out", "shot clip_end"],
     shows="A on the sewers' side pipe takes it (off: A does nothing, the stick down does)")
feat(id="field_hammer", tab=R, row="Remake field hammer", key="remake_field_hammer",
     env={"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1"},
     play=["hold left 20", "press b", "wait 40", "shot 03_swing", "press b", "wait 40", "shot clip_end"],
     shows="the hammer's swing reaching what is near it")
feat(id="koops_aim", tab=R, row="Koops' aim", key="remake_koops_aim",
     # (Mario now starts at hei_00's e_bero, x 570, the warp's 0 0 0 having no floor: right walked out of the room)
     env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "2,1"},
     play=["hold left 20", "wait 20", "hold x 30", "shot 03_held", "hold x 20", "wait 20", "shot clip_end"],
     shows="the mark where Koops' shell will stop")
feat(id="plane", tab=R, row="Steadier Paper Plane", key="remake_plane_steady",
     # (Plane Mode given, as cosmetic_paper_plane does: the story alone doesn't, so Y on the panel did nothing; the
     # auto battler for the sewer's enemy whose shot can hit Mario before the menu: that fight, unplayed, never
     # ended, fin060b and fin35 timed out)
     env=dict(FIGHT_FAST, TTYD_MAP="tik_04", TTYD_STORY="405"), pre=["give 0x4"],
     play=["goto a_hikou", "wait 30", "press y", "wait 90", "shot 03_glide", "wait 90", "where", "shot clip_end"],
     shows="the Paper Plane holding its height over the panel")
feat(id="yoshi", tab=R, row="Remake Yoshi rides", key="remake_yoshi",
     env={"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "4,1"},
     play=["hold x 10", "wait 60", "shot 03_ride", "hold right+a 70", "wait 60", "shot clip_end"],
     shows="Yoshi's longer flutter")
feat(id="spider", tab=R, row="Remake: First Strike on spiders", key="rules_spider_strike",
     # (the Great Tree's Pider hall, mri_06: mri_01 has no enemy at all, "fight: no enemy NPC on this map", fin060b)
     # (Mario put under the hanging Pider and jumping at it, then the hammer: it hangs out of a walk's reach, so
     # "fight" never got there, fin35)
     env=dict(FIGHT_FAST, TTYD_MAP="mri_06", TTYD_STORY="405", TTYD_PARTY="1"),
     play=["goto 0 0 40", "wait 30", "where", "press a", "wait 40", "press a", "wait 40", "press b", "wait 60 # timed",
           "where", "shot 03_after", "shot clip_end"],
     shows="a Pider struck first from a little further off")

# ---------------------------------------------------------------- Remake > Battle
HEI = {"TTYD_MAP": "hei_01", "TTYD_STORY": "70", "TTYD_PARTY": "1"}
feat(id="balance", tab=R, row="Remake balance", key="remake_balance", env=dict(FIGHT, **HEI),
     play=battle(0, pre=["audience 60"]), shows="Star Power by the remake's shares in a Petal Meadows fight")
feat(id="guard_stance", tab=R, row="Guard stances", key="remake_guard_stance", env=dict(FIGHT, **HEI),
     play=battle(0, pre=["foe_hp 30"], first=["press a", "wait 4"] * 110),
     note="A pressed every 8 frames through the first turn (the stance comes from a press at an attack on Mario; "
          "the auto battler's guards are the assist's, no press: r42 never traced it)",
     shows="Mario's Guard stance as he guards a Goomba's attack")
feat(id="fp_preview", tab=R, row="FP cost preview", key="battle_fp_preview",
     env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_GOD": "1"},
     play=menu_battle(4, pre=["practice wear 0xF2"], menu=["press a", "wait 20", "press down", "wait 30",
                                                         "shot 04_bounce", "wait 30"]),
     shows="the FP gauge blinking while the cursor is on Power Bounce")
feat(id="sp_grey", tab=R, row="Grey out Special", key="battle_sp_grey",
     env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_GOD": "1"},
     play=menu_battle(4, pre=["stars 3", "maxsp 200", "sp 0"], menu=["press left", "wait 20", "press left",
                                                                     "wait 20", "shot 04_special"]),
     shows="Special greyed with no Star Power")
feat(id="immune_cross", tab=R, row="Immunity crossed out", key="battle_immune_cross",
     env={"TTYD_MAP": "gon_04", "TTYD_GOD": "1"},
     play=menu_battle(7, pre=["give 0x8A"], menu=["press left", "wait 20", "press left", "wait 20", "press a",
                                                  "wait 30", "press a", "wait 40", "shot 04_target"]),
     shows="Sleepy Sheep aimed at a Dull Bones, its sleep crossed out")
feat(id="spring_cue", tab=R, row="Spring Jump cue", key="spring_jump_cue",
     env=dict(FIGHT, TTYD_AUTO_PICK="spring,spring", **HEI), play=battle(0, pre=["give 0x8", "foe_hp 30"]),
     note="the Spring Jump picked ($TTYD_AUTO_PICK); the cue is a sound: its line, the clip's audio not checked",
     shows="the Spring Jump with its cue")
feat(id="audience_pause", tab=R, row="Remake: menu waits for throws", key="rules_audience_pause",
     env=dict(HEI, TTYD_GOD="1"),
     play=menu_battle(0, pre=["stars 0xff", "audience 80"], menu=["audience_throw", "wait 10", "press right", "wait 10",
                                                     "press left", "wait 20", "shot 04_throw", "wait 90"]),
     shows="the menu holding still while a thrown item flies")
feat(id="sp_wait", tab=R, row="Remake: wait for Star Power", key="rules_sp_fill_wait", env=dict(FIGHT, **HEI),
     play=battle(0, pre=["audience 80", "foe_hp 30", "partner_sleep 99"], fight=8000),
     note="the sparkles still flying as the enemies' phase begins: with the partner asleep Mario's attack is the "
          "phase's last, its Star Power sparkles in the air as it ends (r47: 11 turns with Goombella acting last, "
          "none; r42 met it once on, never off)",
     shows="the enemy turn waiting on the Star Power sparkles")
feat(id="hazard_pierce", tab=R, row="Remake: hazards pierce", key="rules_hazard_pierce",
     env=dict(FIGHT, TTYD_STAGE_FORCE="0x381", **HEI),
     play=battle(0, pre=["star_rank 3", "audience 80", "foe_hp 60"]),
     note="the stage's events forced every attack ($TTYD_STAGE_FORCE 0x381: an object falls, the iron frame, the "
          "nozzles): a hazard's hit by chance never came in r42's 24 turns",
     shows="a stage hazard's hit going through defense")
feat(id="deep_sleep", tab=R, row="Remake: deep sleep", key="rules_deep_sleep",
     env=dict(FIGHT, TTYD_AUTO_PICK="item:0x8A", **HEI), play=battle(0, pre=["give 0x8A", "foe_hp 30"]),
     shows="Sleepy Sheep, then hits on the sleepers waking them less often")
feat(id="stagehand", tab=R, row="Remake: stagehands", key="rules_tremor_stagehand",
     env=dict(FIGHT_FAST, TTYD_STORY="405", TTYD_PARTY="1"),
     play=warp("las_01") + battle(14, pre=["partner_sleep 99"]),
     note="Gloomtail (las battle 14, BTLNO_LAS_BUNBABA; Magnus 2.0 has no quake at all): his earthquake comes for "
          "sure the turn after his HP falls to 60% at the end of Mario's phase (unit_boss_bunbaba.c phase_event, "
          "stage 2), before that never (stage 1's lots: stomp, bite, breath). Mario at GOD_POWER 10 (20 a turn, 80 "
          "HP: under 48 after turn 2); the partner asleep by partner_sleep. r47 (defend x20, 99 HP, Mario's hits 0 "
          "on his defence) never got there and never ended",
     shows="a stagehand carrying a sleeping partner off before the quake")

# ---------------------------------------------------------------- Remake > Enemies and bosses
feat(id="bomb_sp", tab=R, row="Remake: Bob-omb blasts", key="rules_bomb_no_sp",
     env=dict(FIGHT, TTYD_MAP="dou_01", TTYD_STORY="405", TTYD_PARTY="1"), play=battle(8),
     shows="a Bulky Bob-omb blowing up: no Star Points")
feat(id="buzzy_blast", tab=R, row="Remake: Buzzies resist blasts", key="rules_buzzy_blast",
     env=dict(FIGHT, TTYD_MAP="jin_09", TTYD_STORY="405", TTYD_PARTY="3"), play=battle(18, pre=["foe_hp 30"]),
     note="Bobbery's Bomb on a Buzzy Beetle (Creepy Steeple)", shows="Bobbery's blast on a Buzzy Beetle: immune")
feat(id="flower_fuzzy", tab=R, row="Remake: Flower Fuzzies", key="rules_flower_fuzzy",
     env=dict(FIGHT, TTYD_MAP="muj_01", TTYD_STORY="405", TTYD_PARTY="1"), play=battle(10, pre=["foe_hp 30"]),
     shows="Flower Fuzzies going for Mario only")
feat(id="bandit", tab=R, row="Remake: Bandit loot", key="rules_bandit_returns",
     env=dict(FIGHT, TTYD_STORY="405", TTYD_PARTY="1", TTYD_AUTO_BATTLE_ASSIST="0"),
     play=["gsw 1321 0", "practice warp jon_00", "wait_map jon_00 1200", "press_until_control b 900",
           "wait_npc any y >= -1000"] +
          battle(12, pre=["give 0x94", "give 0x94", "coins 100", "foe_hp 40"], turns_wait=60000, fight=20000),
     timeout=1200,
     note="a Bandit steals by chance (battle 12 = BTLNO_JON_22, Bandit x5, given to floor 1's enemy once Mario has "
          "control: r31 started in jon_00, where that enemy ran into Mario and was beaten before the row was set; "
          "r40 gave it 5 frames after the map name changed, with the floor's script still setting the enemy up "
          "(at 0 0 0): its own setup overwrote battle 12 and the fight, begun mid-load, crashed on the way back "
          "(Mario's animName NULL in mot_stay)", shows="what a Bandit stole coming back")
feat(id="swoopula", tab=R, row="Remake: Swoopula Swoop", key="rules_swoopula_swoop",
     env=dict(FIGHT, TTYD_STORY="405", TTYD_PARTY="1"), play=warp("las_01") + battle(18, pre=["foe_hp 40"]),
     note="half the Swoopulas' bites are Swoops (on): one in four attacks seen. Set in Rogueport, then las_01 by "
          "warp: started in las_01 Mario fell from 0 0 0 and the menu never opened (r42: the row never changed)",
     shows="a Swoopula's Swoop")
feat(id="chomp", tab=R, row="Remake: still Chain Chomps", key="rules_chomp_still",
     env=dict(FIGHT, TTYD_STORY="405", TTYD_PARTY="1"), play=warp("las_09") + battle(42, pre=["foe_hp 30"]),
     note="set in Rogueport, then las_09 by warp: started in las_09 the camera stood off Mario and Start never "
          "opened the menu (r42: the row never changed)",
     shows="a Chain Chomp holding still for Mario's jump")
feat(id="retattle", tab=R, row="Remake: retattle second fights", key="rules_retattle",
     env=dict(FIGHT_FAST, TTYD_MAP="jin_00", TTYD_PARTY="1"), play=battle(6),
     shows="Doopliss's second fight: his HP hidden until tattled again")
feat(id="doopliss", tab=R, row="Remake: Doopliss", key="rules_doopliss",
     env=dict(FIGHT_FAST, TTYD_MAP="jin_00", TTYD_PARTY="1"), play=battle(6),
     shows="Doopliss's second fight holding a Life Shroom")
feat(id="doopliss_shed", tab=R, row="Remake: Doopliss's surprise attack", key="rules_doopliss_shed",
     env=dict(FIGHT_FAST, TTYD_MAP="gor_01", TTYD_STORY="202", TTYD_PARTY="1"),
     play=warp("gra_00", ["walk_to -50 0 1500", "wait 900 # timed", "press a", "wait 30 # timed", "press start",
                          "wait 120 # timed", "press up", "wait 10 # timed", "press a", "wait 200", "shot 03_ambush", "shot clip_end", "wait_seq 4 6000",
                          "wait_seq 2 30000"]),
     note="the trail entered by a warp once the row is set (then walked into the ambush's strip): started there, Mario stood in it, "
          "Doopliss's scene and his name-guess screen came before the menu (fin060b: control never came); the "
          "guess typed (one letter, Start, Yes) is wrong, so he attacks",
     shows="Doopliss's ambush on the Twilight Trail taking 1 HP")
# the full run's own file at rank 11 in the minor-league locker room (segment 45_majors' start: tou_10, story
# 137, Yoshi hatched): the next match booked at the terminal as that segment's script does it is the Iron
# Adonises' rematch, whose condition the rule decides (rules_pc.c portRulesGlitz), then the guard and the ring
feat(id="glitz_conditions", tab=R, row="Remake: Glitz Pit conditions", key="rules_glitz_conditions",
     checkpoint="45_majors", env=dict(FIGHT, TTYD_GOD_POWER="2"),
     play=["walk_to -70 -132 600", "hold up 4", "press a", "press_until_control a 6000", "shot 03_booked",
           "wait 300", "press_until_control a 3000", "walk_to npc 1 900", "press a", "press_until_seq a 4 6000",
           "wait 400", "shot 04_ring", "shot clip_end", "press_until_seq a 2 9000", "wait 120", "shot 05_after"],
     on_must=["^\\[rule\\] rules_glitz_conditions on: the Iron Adonises's match: a partner's FP move"],
     off_must=["^\\[rule\\] rules_glitz_conditions off: the Iron Adonises's match: the game's own condition"],
     note="first run: the terminal's booking after the Start menu (the segment books it as its first act)",
     timeout=900, shows="the Iron Adonises' rematch booked asking for a partner's FP move (off: the game's own)")

# ---------------------------------------------------------------- Remake > Maps and places
feat(id="warp_pipes", tab=R, row="Warp pipes in the sewers", key="remake_warp_pipes",
     env={"TTYD_MAP": "tik_14", "TTYD_STORY": "405"},
     play=["wait 60", "where", "shot 03_room", "shot clip_end"],
     on_must=["\\[remake\\] tik_14: the warp pipe on"], off_must=["\\[remake\\] tik_14: the warp pipe off"],
     shows="the sewers' side pipe asking where to (its exit script set as the row turns)")
feat(id="shortcut_pipes", tab=R, row="The remake's shortcut pipes", key="remake_shortcut_pipes",
     env={"TTYD_GSWF": "1503"}, play=warp("gon_05", ["goto 215 960 150", "wait 60", "where", "shot 03_pipe",
                                                     "shot clip_end"]),
     on_must=["\\[map edits\\] gon_05: pipe"], off_not=["\\[map edits\\] gon_05: pipe"],
     shows="Hooktail Castle's shortcut pipe there")
feat(id="pipe_room", tab=R, row="The remake's pipe room", key="remake_pipe_room",
     env={"TTYD_STORY": "65"}, play=warp("tik_16", ["goto 200 45 -30", "wait 60", "where", "shot 03_pipe",
                                                    "shot clip_end"]),
     on_must=["\\[map edits\\] tik_16: pipe to gor_01"], off_not=["\\[map edits\\] tik_16: pipe"],
     shows="the pipe room's pipe to Rogueport")
feat(id="chapter_shortcuts", tab=R, row="Chapter shortcuts", key="remake_chapter_shortcuts",
     play=warp("las_10", ["goto -150 45 250", "wait 60", "where", "shot 03_pipe", "shot clip_end"]),
     on_must=["\\[map edits\\] las_10: pipe"], off_not=["\\[map edits\\] las_10: pipe"],
     shows="the Palace of Shadow's shortcut pipe")
feat(id="keelhaul", tab=R, row="Keelhaul Key and the Grotto", key="remake_keelhaul",
     play=warp("dou_03", ["wait 60", "where", "shot 03_room", "shot clip_end"]),
     on_must=["\\[remake\\] dou_03 asks remake_keelhaul: on"], off_must=["\\[remake\\] dou_03 asks remake_keelhaul: off"],
     shows="the Grotto's second barrel")
feat(id="steeple_stairs", tab=R, row="Jump down the Steeple's stairs", key="remake_steeple_stairs",
     play=warp("jin_03", ["wait 60", "where hits", "shot 03_room", "shot clip_end"]),
     # (the stairs standing now, the second: the first is down by the switches, its fence off with it whether the
     # row is on or off, fin35)
     on_must=["a_kaidan_saku02' .*, off"], off_not=["a_kaidan_saku02' .*, off"],
     shows="the Steeple's stairs without their side fences")
feat(id="twilight", tab=R, row="A shorter hunt for General White", key="remake_twilight",
     env={"TTYD_MAP": "usu_00", "TTYD_STORY": "354", "TTYD_GSWF": "3877"},
     play=["talk 4", "wait 30", "where flag 3878 3879 3880", "shot 03_talk", "shot clip_end"],
     on_must=["\\(3880\\) = 1"], off_not=["\\(3880\\) = 1"],
     shows="Twilight Town's hint sending Mario straight to General White")
feat(id="blocks", tab=R, row="New Save and Heart Blocks", key="remake_blocks",
     play=warp("aji_18", ["goto -90 10 60", "wait 60", "where", "shot 03_blocks", "shot clip_end"]),
     on_must=["\\[map edits\\] aji_18: save_block"], off_not=["\\[map edits\\] aji_18: save_block"],
     shows="the X-Naut Fortress's new Save and Heart Blocks")
feat(id="merchants", tab=R, row="Charlieton and a Grotto salesman", key="remake_merchants",
     play=warp("mri_00", ["goto 240 50 350", "wait 60", "where", "shot 03_charlieton", "shot clip_end"]),
     on_must=["\\[remake\\] mri_00: rm_charlieton"], off_not=["\\[remake\\] mri_00: rm_charlieton"],
     shows="Charlieton outside the Great Tree")
feat(id="ambushes", tab=R, row="New ambush battles", key="remake_ambushes",
     play=warp("hei_06", ["goto -340 10 20", "wait 300", "where", "shot 03_ambush", "shot clip_end"]),
     on_must=["^\\[ambush\\] hei_06: .* added$"], off_must=[], off_not=["^\\[ambush\\] hei_06: "], backend="offscreen",
     note="the ambush's line is the Aurora build's (directors_cut_aurora.c portDirectorsCutSetupDone): offscreen",
     shows="a Petal Meadows ambush")
# the train running on a later trip, in the car that stops at Riverside next (rsh_02_a, none of the three "at a
# station" flags set): the cabin bed's own script (rsh_02.c evt_nidome_bed) asks to sleep (yes), then asks the rule;
# on, its question "Stop at Riverside Station on the way?" answered "Ride straight through"
feat(id="express_skip", tab=R, row="Excess Express skips Riverside", key="remake_express_skip",
     env={"TTYD_MAP": "rsh_02_a", "TTYD_STORY_KICK": "rel_rsh__evt_nidome_bed", "TTYD_STORY_KICK_AFTER": "1100",
          "TTYD_AUTO_CHOICE": "stg6_yado_02_yn:0,*:1"},
     play=["wait_map hom_10 4000", "press_until_control a 2500", "wait 30", "where", "shot 03_after", "shot clip_end"],
     off_play=["wait_map hom_11 4000", "press_until_control a 2500", "wait 30", "where", "shot 03_after",
               "shot clip_end"],
     on_must=["^\\[remake\\] rsh_02_a asks remake_express_skip: on"],
     off_must=["^\\[remake\\] rsh_02_a asks remake_express_skip: off"],
     note="first run: the car entered by a warp at story 405 must take the bed's kick; on, the map after is "
          "hom_10 (ridden past Riverside, as leaving it); off, hom_11 (the stop itself)",
     shows="the cabin bed asking whether to stop at Riverside, and the ride straight through")

# ---------------------------------------------------------------- Remake > Items and coins
feat(id="bag", tab=R, row="Bag size", key="bigger_bag", value=2,
     play=["give 0x94", "wait 30"] + ITEMS_TAB + ["shot 03_bag", "shot clip_end", "press b", "wait 30", "press start", "wait 60"],
     on_must=["^\\[rule\\] bigger_bag on: the bag holds 15 \\(Bag size 2\\)"],
     off_must=["^\\[rule\\] bigger_bag off: the bag holds 10 \\(Bag size 0\\)"],
     shows="the bag's size: the remake's 15")
feat(id="full_bag", tab=R, row="Use healing items when the bag is full", key="full_bag_use",
     pre=["hp 3"] + ["give 0x94"] * 10,
     # (a Super Shroom for Mario's 3 HP: the Honey Syrup heals FP only, his were full, so there was nothing to
     # heal; and the first item's tutorial seen (GSWF_ITEM_TUTORIAL_SEEN): the tutorial's text took the toss
     # list's place and the rule was never asked, fin35)
     env={"TTYD_GSWF": "235"},
     play=["drop 0x95", "wait 30", "press_until_control a 1200", "wait 60", "where", "shot 03_after",
           "shot clip_end"],
     shows="a Super Shroom picked up with the bag full: eaten at once")
feat(id="coin_cap", tab=R, row="Coins up to 9,999", key="coin_cap",
     play=["coins 995", "wait 10", "coins 1500", "wait 30", "press z", "wait 20", "shot 03_hud", "shot clip_end"],
     shows="1,500 coins kept (off: 999)")
feat(id="sleepy_sheep", tab=R, row="Remake: Sleepy Sheep", key="rules_sleepy_sheep",
     env=dict(FIGHT, TTYD_AUTO_PICK="item:0x8A", **HEI), play=battle(0, pre=["give 0x8A", "foe_hp 30"]),
     shows="Sleepy Sheep: 3 turns of sleep")
feat(id="power_lift", tab=R, row="Remake: Power Lift", key="rules_power_lift",
     env=dict(FIGHT, TTYD_AUTO_PICK="special:3", **HEI),
     play=battle(0, pre=["stars 0xFF", "maxsp 800", "sp 800", "foe_hp 30"],
                 first=["wait 60"] + ["press a", "wait 4"] * 60),
     note="A pressed every 8 frames through Power Lift (its arrows are hit by a press with the cursor on one; the "
          "auto battler presses none: r42 never traced it)",
     shows="Power Lift's arrows")
feat(id="sweet_treat", tab=R, row="Remake: Sweet Treat", key="rules_sweet_treat",
     env=dict(FIGHT, TTYD_AUTO_PICK="special:0", **HEI),
     play=battle(0, pre=["stars 0xFF", "maxsp 800", "sp 800", "foe_hp 30"]), shows="Sweet Treat's Poison Mushrooms")
feat(id="mystery", tab=R, row="Remake: Mystery", key="rules_mystery_box",
     env=dict(FIGHT, TTYD_AUTO_PICK="item:0xA3", **HEI), play=battle(0, pre=["give 0xA3", "foe_hp 30"]),
     shows="Mystery's roulette")
# the board in Rogueport's west side (gor_03.c kuzi_keiziban_entry, case A_kuzi) on the day the held number wins the
# jackpot: the script's lottery_day 0 leaves the save as on that day (number bought 5 days ago, its secret day
# today), the game's own evt_lottery draws today's number to match, Lucky's explosion gag, then kuzi_get_keihin
# asks the rule for rank 0's prize (the first jackpot: Power Plus 260; the remake's: Lucky Day 303)
feat(id="lottery", tab=R, row="Remake: lottery prizes", key="rules_lottery",
     env={"TTYD_MAP": "gor_03", "TTYD_STORY_KICK": "case:A_kuzi", "TTYD_STORY_KICK_AFTER": "1100"},
     pre=["lottery_day 0"],
     play=["wait 900", "shot 03_prize", "press_until_control a 3000", "wait 30", "shot 04_after", "shot clip_end"],
     on_must=["^\\[input\\] lottery_day 0: number 1234 held",
              "^\\[rule\\] rules_lottery on: rank 0's prize item 303"],
     off_must=["^\\[input\\] lottery_day 0: number 1234 held",
               "^\\[rule\\] rules_lottery off: rank 0's prize item 260"],
     note="first run: the kick must find the board's case from where a warp into gor_03 leaves Mario (he doesn't "
          "walk to it), and the jackpot's scene must end with control back",
     shows="the lottery board on a jackpot day: Lucky's prize, Lucky Day (off: the game's Power Plus)")
feat(id="pit_shop", tab=R, row="Remake: Pit shop", key="rules_pit_shop",
     play=["wait 120", "shot 03_after", "shot clip_end"], shows="Charlieton's Pit stock with the two new items")
# Trouble 2 (Goomfrey's package, gor_01.c kuribo3_talk) taken and its box brought back (GSW 1420 = 2, GSWF 5406):
# his talk pays the 20 coins through evt_sub_get_coin, which asks the rule
feat(id="trouble_coins", tab=R, row="Remake: Trouble rewards", key="rules_trouble_coins",
     env={"TTYD_GSW": "1420:2", "TTYD_GSWF": "5406", "TTYD_STORY_KICK": "talk:rel_gor__kuribo3_talk",
          "TTYD_STORY_KICK_AFTER": "1100"},
     pre=["coins 100"],
     play=["wait 500", "shot 03_paid", "press_until_control a 2500", "wait 30", "shot 04_after", "shot clip_end"],
     on_must=["^\\[rule\\] rules_trouble_coins on: a Trouble's reward of 30 coins"],
     off_must=["^\\[rule\\] rules_trouble_coins off: a Trouble's reward of 20 coins"],
     note="first run: Goomfrey must be in the plaza at story 405 and the kick must find his talk",
     shows="Goomfrey paying Trouble 2's reward: 30 coins (off: the game's 20)")
feat(id="boss_coins", tab=R, row="Remake: boss coins", key="rules_boss_coins",
     env=dict(FIGHT_FAST, TTYD_MAP="gon_04", TTYD_PARTY="1,2,3,4,5,6,7"), play=battle(20),
     on_must=["^\\[rule\\] rules_boss_coins on: a boss beaten: 50 coins"],
     off_must=["^\\[rule\\] rules_boss_coins off: a boss beaten: 0 coins"], shows="Hooktail paying 50 coins")
feat(id="flee_coins", tab=R, row="Remake: keep coins when fleeing", key="rules_flee_coins",
     env=dict(FIGHT, TTYD_AUTO_PICK="run,run,run,run,run,run", **HEI),
     play=["coins 200", "fight 900", "wait 60", "shot 04_fled", "shot clip_end"], allow_failures=["input"],
     note="The fight is a field one, walked into: the coin drop on running away is the field battle's own path; a "
          "battle N started by a script never reached it. The fight is never won, so its step ends at its limit: "
          "input failures allowed.",
     shows="running away: no coins spilled")
feat(id="shop_plus", tab=R, row="Shop improvements", key="shop_plus",
     env={"TTYD_STORY": "30", "TTYD_STORY_KICK": "talk:rel_gor__badgeshopper_talk_evt",
          "TTYD_STORY_KICK_AFTER": "900"},
     play=["wait 600", "shot 03_shop", "shot clip_end", "press b", "wait 60", "press b", "wait 60"],
     shows="the Howz of Badges' storage box and counts")
feat(id="coin_hints", tab=R, row="Hints for coins", key="coin_hints",
     second="Journal/Notes/Journal",
     play=TO_SETTINGS + ["shot 03_lists", "press a", "wait 60", "shot 04_journal", "shot clip_end"] + close(PAGE_BACKS + 1),
     shows="the Journal's row selling a hint")

# ---------------------------------------------------------------- Remake > Quality of life
feat(id="levelup_heal", tab=R, row="Level-ups heal every partner", key="levelup_heal_party",
     env=dict(FIGHT_FAST, **HEI), pre=["starpoints 99"],
     play=battle(0, turns_wait=30000) + ["press_until_control a 3000"], shows="a level-up healing every partner")
feat(id="list_lr", tab=R, row="Left and Right page through lists", key="list_lr_scroll",
     pre=["give 0x94"] * 12,
     # (A once more into the list: Gear's first A puts the cursor on its Items heading, and Right there did nothing,
     # fin35)
     play=ITEMS_TAB + ["press a", "wait 30", "press right", "wait 20", "press right", "wait 20", "shot 03_list",
                       "press right", "wait 30", "shot 04_page", "shot clip_end", "press b", "wait 20", "press b",
                       "wait 20", "press b", "wait 20", "press start", "wait 60"],
     shows="Right past the item list's right column turning the page")
feat(id="save_details", tab=R, row="Save-file details", key="save_file_details",
     note="the row's half; its effect, the title's file screen, is gm_file_save_details_on/_off (no way leads from "
          "a game in play back to the title)",
     play=["wait 60", "shot clip_end"], on_must=[], off_must=[], shows="the row turned on and off")
feat(id="bowser_retry", tab=R, row="Retry in Bowser's stages", key="bowser_retry",
     env={"TTYD_STORY": "216", "TTYD_GSW": "4:11,1221:1,1222:180", "TTYD_GSWF": "2529,4195"},
     play=["practice warp kpa_03", "wait_map kpa_03 1200", "dev until control 1800", "wait 20", "hold right 150",
           "wait 30", "press start", "wait 40", "shot 03_paused", "press y", "wait 200", "where", "shot 04_after",
           "shot clip_end"],
     shows="Y on Bowser's pause screen playing the stage again")
# (the Jukebox itself on, its own switch on that page: off, the page shows only "Turn on Jukebox above" and the
# track list, which asks the rule, never opens, fin35)
feat(id="jukebox", tab=R, row="Jukebox tracks", key="jukebox_unlock", value=2, settings={"jukebox": 1},
     second="Audio/Soundtrack/Jukebox",
     play=TO_SETTINGS + ["shot 03_audio", "press a", "wait 60", "shot 04_jukebox", "shot clip_end"] + close(TAB_BACKS + 1),
     on_must=["^\\[rule\\] jukebox_unlock on: the Jukebox's tracks: every track"],
     off_must=["^\\[rule\\] jukebox_unlock off: the Jukebox's tracks: those heard on this file"],
     shows="the Jukebox listing every track (off: those heard)")

# ---------------------------------------------------------------- Remake > Scenes and text
feat(id="mail", tab=R, row="Mail without stopping", key="mail_no_stop",
     # (GSWF_MAIL_TUTORIAL_SEEN, GSWF_MAIL_OPENED_ONCE: past the first mails' scene). Petuni's mail as the game
     # sends it, at "To the Port" as Mario crosses x 350 in the plaza (evt_sub.c mail_evt_gor_01): the script's
     # "mail" step only puts a letter in the pouch, the arrival scene the rule decides never ran, fin35
     env={"TTYD_GSWF": "37,38", "TTYD_STORY": "228"},
     # (just past the line, and B to close it: on, Mario walked on to x 450 into a Modes host's question, and A
     # answered it over and over)
     play=["walk_to 380 0 900", "wait 120", "shot 03_mail", "where", "shot clip_end", "press_until_control b 2000"],
     shows="mail arriving as a notice while Mario walks on")
feat(id="partner_hint", tab=R, row="Partner hint", key="partner_hint", on_guard="list_lr_scroll",
     on_where="inside Remake rules' Scenes and text, shown under Custom: one other change on, Left and Right page "
              "through lists, makes the rules Custom as a player's pick does",
     env={"TTYD_PARTY": "1"}, play=["key H 4", "wait 120", "shot 03_hint", "shot clip_end",
                                    "press_until_control a 2000"],
     shows="Goombella saying where the story goes next")
feat(id="prompts", tab=R, row="Prompts over things to check", key="talk_prompts",
     # (a Glitz Pit spectator in the stands: an A spot whose "!" the US release dropped (tou_03.c, the JP one has
     # it). Rogueport's plaza has none: every A spot there is marked, and an NPC, walked to before, is no check
     # spot, so the rule was never asked, fin35)
     env={"TTYD_MAP": "tou_03", "TTYD_STORY": "405", "TTYD_PARTY": "1"},
     play=["walk_to npc kyaku1 900", "wait 40 # timed", "shot 03_prompt", "hold down 30", "wait 30", "shot clip_end"],
     shows="the \"!\" over a spot the game left unmarked")
feat(id="rogueport_start", tab=R, row="Start in Rogueport", key="rogueport_start", value=1,
     note="the row's half; its effect, the New Game window at the title, is quickstart_rogueport, "
          "quickstart_setting_on, quickstart_pick_window and quickstart_original (off)",
     play=["wait 60", "shot clip_end"], on_must=[], off_must=[], shows="the row turned on and off")

# ---------------------------------------------------------------- the Remake page's one switch
def remake_rules():
    """remake_rules.inc's keys and values (the switch's list)"""
    import re
    path = os.path.join(ROOT, "port", "settings", "features", "remake_rules.inc")
    with open(path, encoding="utf-8") as fh:
        return {m.group(1): int(m.group(2)) for m in re.finditer(r'REMAKE_RULE\("(\w+)",\s*(\d+)\)', fh.read())}


RULES = remake_rules()
feat(id="remake_switch", tab=R, row="Remake rules", key=None, action=["press a"], off_action=["press left"],
     play=["wait 60", "shot clip_end"],
     on_must=["\\[remake rules\\] On: (\\d+) of \\1 on"],
     off_must=["\\[remake rules\\] Off: 0 of \\d+ on"],
     on_file=[f"(?m)^{k}={v}$" for k, v in RULES.items()],
     off_file=[f"(?m)^{k}={v}$" for k, v in RULES.items()],
     off_settings=dict(RULES),
     shows="every remake rule on together (off: every one back)")

# ---------------------------------------------------------------- Gameplay
G = "Gameplay"
feat(id="difficulty", book=True, tab=G, row="Difficulty", key="difficulty", value=2, env=dict(FIGHT, **HEI),
     play=battle(0), on_must=["^\\[rule\\] difficulty on: difficulty 2: an enemy's HP"],
     off_must=["^\\[rule\\] difficulty off: difficulty 0: an enemy's HP (\\d+) -> \\1$"],
     shows="Hard: the Goombas' HP up by half (off: Normal, as the game has it)")
feat(id="fast_field_text", tab=G, row="Faster text outside battle", key="fast_field_text",
     env={"TTYD_PARTY": "1"}, play=["key H 4", "wait 90", "shot 03_text", "shot clip_end",
                                    "press_until_control a 2000"],
     settings={"partner_hint": 1}, shows="Goombella's hint printed three times as fast")
feat(id="fast_battle_menus", tab=G, row="Faster battle menus", key="fast_battle_menus",
     env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_GOD": "1"},
     play=menu_battle(4, menu=["press left", "wait 10", "press right", "wait 10", "press right", "wait 10",
                               "shot 04_wheel"]),
     shows="the command wheel turning twice as fast")

# ---------------------------------------------------------------- Enhancements > Field
E = "Enhancements"
feat(id="fast_travel", tab=E, page="Field", row="Fast travel", key="fast_travel",
     play=["travel 1", "wait 600", "where", "shot 03_travelled", "shot clip_end"],
     shows="a trip to Petalburg from the travel map (off: none offered)")
feat(id="save_no_prompt", tab=E, page="Field", row="Save Blocks save at once", key="save_no_prompt",
     play=["hold right 90", "hold up 45", "press a", "wait 90", "shot 03_saved", "shot clip_end",
           "press_until_control a 3000"],
     shows="Rogueport's Save Block saving at once (off: asking first)")
feat(id="storage", tab=E, page="Field", row="Storage at every Save Block", key="storage_anywhere",
     play=["hold right 90", "hold up 45", "press a", "wait 90", "shot 03_block", "shot clip_end",
           "press_until_control b 3000"],
     shows="Rogueport's Save Block offering the item storage")

# ---------------------------------------------------------------- Enhancements > Battle
feat(id="battle_popups", tab=E, page="Battle", row="Battle pop-ups", key="battle_popups", env=dict(FIGHT, **HEI),
     play=battle(0, pre=["foe_hp 30"]), shows="\"GUARD!\" over Mario as he guards")
feat(id="battle_grades", tab=E, page="Battle", row="Battle grades", key="battle_grades",
     env=dict(FIGHT_FAST, **HEI), play=battle(0, clip_end=False, during=GRADE_STILLS) + CARD_AFTER,
     off_play=battle(0, clip_end=False) + CARD_AFTER, shows="the battle's grade card",
     on_note="the grade card is on the battle's end, before the field: a still every 60 frames while the battle "
             "lasts, e01_end on; 05_after and 06_card are back in the field")
feat(id="battle_recap", tab=E, page="Battle", row="Battle recap", key="battle_recap", default=1, value=2,
     off_from=1, off_to=0, env=dict(FIGHT_FAST, **HEI, TTYD_LABS="all,-pm64_integration,-stylish_replay"),
     play=battle(0, clip_end=False) + CARD_AFTER,
     on_must=["^\\[rule\\] battle_recap on: a battle's recap: full", "^\\[recap\\] battle won: "],
     off_must=["^\\[rule\\] battle_recap off: a battle's recap: none"],
     off_not=["^\\[rule\\] battle_recap on: "],
     shows="the full recap card (on: Short to Full; off: Short to Off, no card)")
feat(id="free_tattle", tab=E, page="Battle", row="Tattle without a turn", key="free_tattle",
     env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_GOD": "1", "TTYD_PARTY": "1"},
     # (the free Tattle is a Tactics entry, decided as that list opens: the ring alone never asked, fin35)
     play=menu_battle(4, menu=["press_until_holds left battle cursor=tactics 300", "wait 10", "press a", "wait 30",
                               "shot 04_menu"]), shows="Mario's Tactics offering a free Tattle")
feat(id="gameover_retry", tab=E, page="Battle", row="Retry on Game Over", key="gameover_retry",
     play=["wait 120", "shot 03_room", "shot clip_end"],
     on_must=["\\[gameplus\\] Retry on Game Over: from here"], off_not=["\\[gameplus\\] Retry on Game Over: from here"],
     shows="the retry point set in the room as the row turns on")
feat(id="balanced_badges", tab=E, page="Battle", row="Balanced badges", key="balanced_badges",
     env=dict(FIGHT, **HEI), pre=["practice wear 0x10C", "practice wear 0x10C"],
     play=battle(0, pre=["hp 3", "foe_hp 30"]), shows="two Power Rush badges counting as one")
feat(id="no_hazards", tab=E, page="Battle", row="No stage hazards", key="no_stage_hazards",
     env=dict(FIGHT_FAST, **HEI), play=battle(0, pre=["star_rank 3"]), shows="no scenery falling")
feat(id="no_throws", tab=E, page="Battle", row="No audience throws", key="no_audience_throws",
     env=dict(HEI, TTYD_GOD="1"),
     play=menu_battle(0, pre=["audience 80"], menu=["audience_throw", "wait 90", "shot 04_crowd"]),
     shows="the crowd's throw held back")
feat(id="auto_win", tab=E, page="Battle", row="Auto-win weak fights", key="auto_win_weak",
     env=dict(FIGHT, TTYD_STORY="405"), pre=["level 30"],
     play=warp("hei_02", ["fight 3000", "wait 60", "shot 03_contact", "where", "shot clip_end"]),
     note="Petal Meadows entered by a warp once the row is set: started there, a Goomba ran into Mario before the "
          "menu and its fight, with no one to play it, never ended (fin060b: timed out); there Mario walks into "
          "the nearest Goomba (waited for, none came, fin35); off, the auto battler plays the fight",
     on_must=["\\[rules\\] auto-win"], off_not=["\\[rules\\] auto-win"],
     shows="a weak Goomba's touch won at once")
feat(id="coins_x", tab=E, page="Battle", row="Coins from battles", key="coin_multiplier", value=2,
     env=dict(FIGHT_FAST, **HEI), play=["fight 3000", "wait 120", "where", "shot 03_after", "shot clip_end"],
     note="a field fight, walked into: a beaten enemy's coins drop on the field battle's own path (npcdrv.c); a "
          "battle N started by a script is a scripted fight, which drops none (fin060b: never traced)",
     on_must=["^\\[rule\\] coin_multiplier on: a battle's coins (\\d+) -> "],
     off_must=["^\\[rule\\] coin_multiplier off: a battle's coins (\\d+) -> \\1$"],
     shows="a battle's coins doubled")
feat(id="exp_x", tab=E, page="Battle", row="Star Points from battles", key="exp_multiplier", value=2,
     env=dict(FIGHT_FAST, **HEI), play=battle(0),
     on_must=["^\\[rule\\] exp_multiplier on: a battle's Star Points (\\d+) -> "],
     off_must=["^\\[rule\\] exp_multiplier off: a battle's Star Points (\\d+) -> \\1$"],
     shows="a battle's Star Points doubled")

# ---------------------------------------------------------------- Enhancements > Restorations
feat(id="chalk", tab=E, page="Restorations", row="Rogueport's chalk outline", key="rs_chalk_outline",
     play=["goto 441 10 -280", "wait 20", "hold down 8", "press a", "wait 150", "where", "shot 03_house",
           "shot clip_end"],
     on_must=["^\\[pause\\] Rogueport's chalk outline: applies from the next start$"],
     on_not=["restorations: the chalk outline"],
     off_must=["^\\[pause\\] Rogueport's chalk outline: applies from the next start$"], off_not=[],
     note="the outline is read from the discs as the game opens its disc: the row says the change waits for the next "
          "start (Restart now), and this run's house stays as it started; the outline itself: restore_chalk_outline*",
     shows="the setting kept for the next start; the house as this run started")
feat(id="bunny", tab=E, page="Restorations", row="The Parlor Boo's bunny ears", key="rs_bunny_boo",
     env={"TTYD_MAP": "gor_03", "TTYD_GSWF": "1230"},
     play=["goto A_ie01_doa_o01", "wait 30", "hold right 3", "wait 60", "press a", "wait 30", "press a",
           "wait 150", "shot 03_door", "hold right 60", "wait 90", "shot 04_inside", "shot clip_end"],
     on_must=["^\\[restore\\] rs_bunny_boo: c_bteresa$"],
     # (off: on at the start, the ears' model chosen then; turned off, the plain one, the Boo in the room swapped too)
     off_must=["^\\[restore\\] rs_bunny_boo: c_bteresa2$"],
     off_not=[AFTER_SET + "^\\[restore\\] rs_bunny_boo: c_bteresa( in |$)"],
     shows="the Parlor Boo with its bunny ears")
feat(id="jp_bad_ending", tab=E, page="Restorations", row="Japanese bad ending", key="pg_jp_bad_ending",
     env={"TTYD_STORY": "400", "TTYD_PARTY": "1,2,3,4,5,6,7"},
     play=["practice warp las_29 sekai_yami2", "wait_map las_29 1200", "wait 600", "shot 03_scene", "shot clip_end"],
     note="the warp waited for (its wait became the harness's wait for a still picture, met on the black of the "
          "load: the scene never came and the last picture was black, fin060b)",
     on_must=["\\[postgame\\] bad ending: the Japanese release's"],
     off_not=["\\[postgame\\] bad ending: the Japanese release's"], shows="the Japanese release's bad ending")
feat(id="frogs", tab=E, page="Restorations", row="Hooktail fears frogs", key="pg_jp_hooktail_frogs",
     env=dict(FIGHT, TTYD_MAP="gon_04", TTYD_GOD_POWER="2", TTYD_PARTY="1,2", TTYD_BADGES="0x13B",
              TTYD_MESSAGE_LOG_PRINT="1"),
     play=battle(20), on_must=["\\[postgame\\] Hooktail's frogs: 3 texts put back"],
     # (off: on at the start, the texts put back then; turned off, none put back after it, fin35)
     off_not=[AFTER_SET + "\\[postgame\\] Hooktail's frogs"], shows="Hooktail afraid of frogs, as in Japan")
feat(id="jp_recipes", tab=E, page="Restorations", row="Japanese recipes", key="pg_jp_recipes",
     env={"TTYD_GSWF": "1188,64,5392", "TTYD_ITEMS": "0x80,0x81", "TTYD_STORY_KICK": "talk:rel_gor__nancy_talk",
          "TTYD_STORY_KICK_AFTER": "900"},
     settings={"skip_scenes": 1}, play=["wait 1100", "shot 03_cooked", "shot clip_end", "wait 600"],
     on_must=["\\[postgame\\] Japanese recipe: 0x8[01] \\+ 0x8[01] -> Trial Stew"],
     off_not=["\\[postgame\\] Japanese recipe"], shows="Zess T. cooking the Japanese release's Trial Stew")

# ---------------------------------------------------------------- Challenges
C = "Challenges"
feat(id="ohko", tab=C, row="One-hit KO", key="challenge_ohko", env=dict(FIGHT, **HEI),
     play=battle(0, pre=["foe_hp 30"]), shows="an enemy's first hit knocking Mario out")
feat(id="guarding", tab=C, row="Guarding", key="challenge_guard", value=2, env=dict(FIGHT, **HEI),
     play=battle(0, pre=["foe_hp 30"]),
     on_must=["^\\[rule\\] challenge_guard on: a (Guard|Superguard) \\(Guarding 2\\): refused"],
     shows="every Guard and Superguard refused")
feat(id="commands", tab=C, row="Attack commands", key="challenge_commands", value=2, env=dict(FIGHT, **HEI),
     play=battle(0, pre=["foe_hp 30"]), shows="attack commands' windows as with three Unsimplifiers")
feat(id="no_items", tab=C, row="No items in battle", key="challenge_no_battle_items",
     env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_GOD": "1"},
     play=menu_battle(4, pre=["give 0x94"], menu=["press left", "wait 20", "shot 04_items"]),
     shows="the Items command shut")

# ---------------------------------------------------------------- batch 4 (2026-11-14): the rows not generated before
# Gameplay > Speed, Fast-forward, Camera, As on the console, Difficulty
TALK_NANCY = {"TTYD_STORY_KICK": "talk:rel_gor__nancy_talk", "TTYD_STORY_KICK_AFTER": "1100", "TTYD_GSWF": "1188,64"}
feat(id="text_speed", tab=G, row="Text speed", key="text_speed", value=2, builtin=True, on_not=[], off_not=[],
     env={"TTYD_PARTY": "1"}, settings={"partner_hint": 1},
     play=["key H 4", "wait 90", "shot 03_text", "shot clip_end", "press_until_control a 2000"],
     shows="Goombella's hint printed at Faster (4x) (off: back to Original)")
feat(id="fly_text", tab=G, row="Fly through text", key="text_hold_skip",
     env=dict(TALK_NANCY, TTYD_AUTO_TEXT=None),
     play=["wait 500", "hold b 400", "shot 03_after", "shot clip_end", "press_until_control b 2000"],
     on_must=["^\\[sceneskip\\] flying through text \\(B held"], off_must=[],
     off_not=["^\\[sceneskip\\] flying through text"],
     shows="Zess T.'s talk flown through with B held (off: B taps the text on as the game does)")
# (Hold Start by default since 0.6.0, scene_skip.cpp: settings.txt keeps no line for it, so on passes from Off to
# its default, off from it to Off, fin35)
feat(id="skip_any", tab=G, row="Skip any scene", key="skip_any_scene", default=1, on_from=0, on_to=1, off_from=1,
     off_to=0,
     env=dict(TALK_NANCY, TTYD_AUTO_TEXT=None),
     play=["wait 500", "hold start 150", "wait 120", "where", "shot 03_after", "shot clip_end",
           "press_until_control b 2000"],
     on_must=["^\\[sceneskip\\] skipping from map 'gor_01'"], off_must=[],
     off_not=["^\\[sceneskip\\] skipping from map"],
     shows="Start held through Zess T.'s talk: the ring fills and the scene ends (off: nothing)")
feat(id="battle_speed", tab=G, row="Faster battles", key="battle_speed", value=2,
     env=dict(FIGHT, TTYD_BATTLE_SPEED_LOG="1", **HEI), play=battle(0, pre=["foe_hp 30"]),
     on_must=["^\\[battlespeed\\] retrace \\d+: 200%"], off_must=[],
     off_not=["^\\[battlespeed\\] retrace \\d+: (150|200)%"],
     shows="the enemies' turns at 2x, Mario's own at 1x (off: 1x throughout)")
feat(id="run_speed", tab=G, row="Run speed", key="run_speed", default=100, value=125, step=25, builtin=True,
     play=["hold right 60", "where", "shot 03_ran", "shot clip_end"],
     on_must=["^\\[rule\\] run_speed on: Mario runs at 125%"],
     off_must=["^\\[rule\\] run_speed off: Mario runs at 100%"], shows="Mario running at 125% (off: 100%)")
feat(id="ff_speed", tab=G, row="Fast-forward speed", key="ff_speed", default=3, value=4, builtin=True,
     backend="offscreen", play=["key Tab 60", "wait 30", "shot 03_ff", "shot clip_end"],
     on_must=["^\\[rule\\] ff_speed on: the control pressed: 4x"],
     off_must=["^\\[rule\\] ff_speed off: the control pressed: 3x"],
     note="TTYD_FAST's virtual clock is never sped: the control's decision is the proof, the clip's pace is not",
     shows="fast-forward asked for at 4x (off: 3x, the default)")
feat(id="ff_toggle", tab=G, row="Fast-forward stays on", key="ff_toggle", builtin=True, backend="offscreen",
     play=["key Tab 10", "wait 60", "shot 03_ff_on", "key Tab 10", "wait 30", "shot clip_end"],
     note="TTYD_FAST's virtual clock is never sped: the control's decision is the proof",
     shows="a tap of Tab keeping fast-forward on until the next tap (off: only while held)")
feat(id="free_camera", tab=G, row="Free camera", key="free_camera",
     play=["hold cright 90", "shot 03_turned", "wait 30", "shot clip_end"],
     on_must=["^\\[view\\] free camera turned: yaw "], off_must=[], off_not=["^\\[view\\] free camera turned"],
     shows="the C-stick turning the view (off: the game's own camera)")
feat(id="mouse_camera", book=True, tab=G, row="Mouse camera", key="mouse_camera", default=1, on_from=0, on_to=1,
     off_from=1, off_to=0, settings={"free_camera": 1},
     play=["mouse_look 300 0", "wait 30", "mouse_look 0 -200", "wait 30", "shot 03_turned", "shot clip_end"],
     shows="a move of the mouse turning the free camera (off: the mouse leaves it be)")
feat(id="mouse_camera_speed", tab=G, row="Mouse camera speed", key="mouse_camera_speed", default=5, value=6,
     settings={"free_camera": 1, "mouse_camera": 1},
     # (B until Mario walks: the row sits in Mouse camera's panel on a book's right page, deeper than the backs
     # closed, and the mouse met a menu still up, fin35)
     play=["press_until_control b 600", "wait 20", "mouse_look 300 0", "wait 30", "shot 03_turned", "shot clip_end"],
     on_must=["^\\[rule\\] mouse_camera_speed on: speed 6"], off_must=["^\\[rule\\] mouse_camera_speed off: speed 5"],
     shows="the same move of the mouse turning the camera further at 6 (off: 5)")
feat(id="mouse_invert", tab=G, row="Invert mouse camera", key="mouse_camera_invert", off_last="press_until_control b 600",
     settings={"free_camera": 1, "mouse_camera": 1},
     play=["press_until_control b 600", "wait 20", "mouse_look 0 -200", "wait 30", "shot 03_turned", "shot clip_end"],
     shows="the mouse up moving the camera out and higher (off: in and lower)")
feat(id="console_accurate", tab=G, row="Console-accurate mode", key="console_accurate", fullpage=True,
     open=True, play=["wait 60", "shot clip_end"],
     note="a section of the full settings page (its ImGui switch, focused by name)",
     on_must=["^\\[console\\] console-accurate mode on: \\d+ settings back"],
     off_must=["^\\[console\\] console-accurate mode off: "], shows="every setting that changes play locked")
feat(id="level_sync", tab=G, row="Enemies match your level", key="level_sync", value=2,
     env=dict(FIGHT, **HEI), pre=["level 30"], play=battle(0),
     on_must=["^\\[level_sync\\] enemy level \\d+ to 30"], off_must=[], off_not=["^\\[level_sync\\] "],
     shows="Always: the Goombas raised to Mario's level 30 (off: as the game has them)")

# Enhancements > Field
WALK = {"TTYD_WALK_BOOST_HELD": "1"}  # (the boost held all the time: a script's pad can't press a binding)
# (on by default since 0.6.0, gameplus2_pc.c, as skip_any, fin35)
feat(id="walk_boost", book=True, tab=E, page="Field", row="Sprint", key="walk_boost", env=WALK, default=1,
     on_from=0, on_to=1, off_from=1, off_to=0,
     play=["hold right 60", "where", "shot 03_walked", "shot clip_end"],
     shows="Mario 150% fast with the boost held (off: as fast as ever)")
feat(id="boost_speed", tab=E, page="Field", row="Boost speed", key="walk_boost_speed", default=150, value=154,
     step=4, env=WALK, settings={"walk_boost": 1}, play=["hold right 60", "where", "shot 03_walked", "shot clip_end"],
     on_must=["^\\[rule\\] walk_boost on: the boost held: 154% speed"],
     on_not=["^\\[rule\\] walk_boost on: the boost held: 150% speed"],
     off_must=["^\\[rule\\] walk_boost on: the boost held: 150% speed"],
     off_not=["^\\[rule\\] walk_boost on: the boost held: 154% speed"],
     shows="the boost a step faster: 154% (off: back to 150%)")


def spring_circle():
    """gh53's Spring Jump: from the spot, the stick's full turns with A held (the steps after its "goto"), and its
    0.6.0 play-through after them (A kept held through the landing, a walking jump held through its own: through,
    watch, expect ...): rerun this generator whenever gh53_spring_jump_standing_only changes"""
    with open(os.path.join(OUT, "gh53_spring_jump_standing_only.json"), encoding="utf-8") as fh:
        steps = json.load(fh)["input"]
    at = next(i for i, s in enumerate(steps) if s.startswith("goto "))
    return [s.replace("shot ", "shot 0") if s.startswith("shot ") else s for s in steps[at:steps.index("end")]]


feat(id="spring_standing", tab=E, page="Field", row="Spring Jump from standing only", key="spring_jump_standing",
     env={"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_JUMP_LOG": "1"}, settings={"playable_luigi": 0},
     pre=["give 0x7", "give 0x8"], play=spring_circle() + ["shot clip_end"],
     on_must=["^\\[jump\\] no Spring Jump out of the landing", "^\\[jump\\] a Spring Jump from standing"],
     on_not=["^\\[jump\\] a Spring Jump out of the landing"],
     off_must=["^\\[jump\\] a Spring Jump out of the landing"], off_not=["no Spring Jump out of the landing"],
     shows="gh53's jump: no spring out of the landing, one from standing (off: out of the landing)")
feat(id="tracker", tab=E, page="Field", row="Star Piece and Shine Sprite tracker", key="collectible_tracker",
     backend="offscreen", play=["wait 120", "shot 03_tracker", "shot clip_end"], off_not=[],
     note="the tracker is drawn over the game (Aurora): offscreen; off: its line after the row, the corner empty",
     shows="Rogueport's Star Pieces and Shine Sprites found, top left (off: no tracker)")

# Enhancements > Battle
feat(id="levelup_dpad", tab=E, page="Battle", row="Level up with the D-pad", key="levelup_dpad",
     env=dict(FIGHT_FAST, TTYD_AUTO_LVUP_OFF="1", **HEI), pre=["starpoints 99"],
     play=["battle 0", "wait_seq 4 1500", "wait 240", "shot 03_battle", "dev until lvend 30000", "dev wait 60",
           "dev mash key right lvup 900", "dev wait 30", "press dright", "wait 30", "shot 04_after", "shot clip_end",
           "dev key a 4", "dev wait 60", "press_until_control a 3000"],
     note="the auto battler fights, the level-up left to the row: $TTYD_AUTO_LVUP_OFF; the curtain passed, the "
          "D-pad's Right on the blocks, then A",
     shows="the level-up screen's pick moved by the D-pad (off: the D-pad does nothing there)")
feat(id="glitz_kind", tab=E, page="Battle", row="Glitz Pit kindness", key="glitz_pit_kind",
     checkpoint="45_majors", env=dict(FIGHT, TTYD_GOD_POWER="2", TTYD_GLITZ_RULE="6", TTYD_AUTO_PICK="run,run,run"),
     settings={"pace_trims": 1, "skip_scenes": 1},
     play=["walk_to -70 -132 600", "hold up 4", "press a", "press_until_control a 6000", "shot 03_booked",
           "wait 300", "press_until_control a 3000", "walk_to npc 1 900", "press a", "press_until_seq a 4 6000",
           "wait 400", "shot 04_ring", "shot clip_end", "press_until_seq a 2 20000", "wait 120", "shot 05_after",
           "press_until_control a 6000", "wait 60", "where gsw GSW_TOU_PLAYER_RANK"],
     note="the full run's file in the minor-league locker room (45_majors' start, as glitz_conditions: the "
          "terminal, the guard, the ring), the match booked with condition 6 (Star Power at least once: the auto "
          "battler never uses one). r16: a warp into tou_04 at story 134 booked no match at all. The match lost by "
          "running away at once: the unmet condition alone lost nothing, the auto battler won it once and once ran "
          "after 10,000 frames, as nothing hurts the Iron Adonises (fin35); the rank is settled after the clip",
     timeout=900,
     shows="a lost match keeping the rank, its condition on screen (off: a rank lost)")
feat(id="pit_plus", tab=E, page="Battle", row="Pit of 100 Trials extras", key="pit_plus",
     play=["gsw 33 60", "gsw 1321 10"] + warp("jon_01", ["wait 200", "where npcs", "shot 03_floor",
                                                          "shot clip_end"]),
     note="floor 11 with floor 50 cleared before (GSW 33, 1321): the Mover's setup asks",
     shows="the Mover on floor 11 once floor 50 is cleared (off: by chance)")

# Enhancements > Items and badges
feat(id="sell_helper", tab=E, page="Items and badges", row="Mark duplicates when selling", key="sell_helper",
     env={"TTYD_GSWF": "0", "TTYD_STORY_KICK": "talk:shopper_talk_evt", "TTYD_STORY_KICK_AFTER": "1100",
          "TTYD_AUTO_CHOICE": "*:1"},
     pre=["give 0x94", "give 0x94", "give 0x94", "give 0x8A"],
     play=["wait 700", "shot 03_sell_list", "shot clip_end", "press b", "wait 60", "press_until_control b 2000"],
     note="the Rogueport shop's counter (shopper_talk_evt) answered Sell ($TTYD_AUTO_CHOICE), three of one item "
          "in the bag",
     shows="the sell list's three Mushrooms marked x3 (off: unmarked)")
feat(id="pc_dishes", tab=E, page="Items and badges", row="Zess T.'s new dishes", key="pc_recipes",
     env={"TTYD_GSWF": "1188,5392", "TTYD_ITEMS": "0xAC,0x80", "TTYD_STORY_KICK": "talk:rel_gor__nancy_talk",
          "TTYD_STORY_KICK_AFTER": "1100"},
     settings={"skip_scenes": 1}, play=["wait 1500", "shot 03_cooked", "shot clip_end", "wait 600"],
     on_must=["^\\[rule\\] pc_recipes on: 0x(ac|80) \\+ 0x(ac|80): Paper Cut's dish 0x187",
              "^\\[cook\\] Zess T\\. gave dish 0x187$"],
     off_not=["^\\[cook\\] Zess T\\. gave dish 0x187$"],
     shows="Cake Mix and a Thunder Bolt cooked into Charge Cookies (off: a Mistake)")
# (the Badges page's own Loadouts button: up from All Badges, A)
BADGES_TAB = ["press start", "wait 60", "press_until_tab right 3 600", "wait 20", "press a", "wait 30", "press up",
              "wait 15", "press a", "wait 30"]
feat(id="loadouts", tab=E, page="Items and badges", row="Badge loadouts", key="badge_loadouts",
     env={"TTYD_PARTY": "1"},
     play=BADGES_TAB + ["shot 03_page", "press down", "wait 10", "press down", "wait 10", "press a", "wait 20",
                        "shot 04_stored", "shot clip_end", "press b", "wait 30", "press b", "wait 30", "press start",
                        "wait 60"],
     off_play=BADGES_TAB + ["shot 03_page", "shot clip_end", "press b", "wait 30", "press b", "wait 30",
                            "press start", "wait 60"],
     on_must=["^\\[gameplus\\] loadout 1 stored: \\d+ badges"], off_must=[],
     off_not=["^\\[gameplus\\] loadout \\d stored"],
     shows="the Badges tab's Loadouts button: the loadouts, Loadout 1 stored (off: the page offering to turn them on)")
feat(id="pc_badges", tab=E, page="Items and badges", row="Paper Cut badge set", key="pc_badges",
     play=["wait 200", "where npcs", "shot 03_merchant", "shot clip_end"], backend="offscreen",
     on_must=["^\\[battlex\\] badge merchant in gor_01: [1-9]\\d* badges"],
     off_must=["^\\[battlex\\] badge merchant in gor_01: none left to sell, gone"],
     note="the merchant's frame is the Aurora build's (battlex_aurora.c): offscreen",
     shows="the badge set's merchant coming to the plaza (off: leaving it)")

# Enhancements > Story
feat(id="new_game_plus", book=True, tab=E, page="Story", row="New Game+", key="new_game_plus", value=1,
     play=["wait 60", "shot clip_end"], on_must=[], off_must=[],
     note="the row's half; its effect, a new file made at the title beside a played one, is "
          "gm_file_new_game_plus_on/_off",
     shows="the row turned on and off")

# Enhancements > Restorations
feat(id="jp_flashes", tab=E, page="Restorations", row="Japanese screen flashes", key="rs_jp_flashes",
     env={"TTYD_MAP": "mri_14", "TTYD_STORY": "108", "TTYD_TRACE": "3", "TTYD_TRACE_CMD": "flash",
          "TTYD_TRACE_BUDGET": "200000", "TTYD_STORY_KICK": "rel_mri__time_bomb", "TTYD_STORY_KICK_AFTER": "1100"},
     settings={"less_flashing": 0}, play=["wait 1500", "where", "shot 03_flash", "shot clip_end"],
     on_must=["flash2_and_wait"], off_must=[], off_not=["flash2_and_wait"],
     shows="the Great Tree's time bomb flashing as in Japan (off: as the US release)")
feat(id="xnaut_crowd", tab=E, page="Restorations", row="1000 X-Nauts in the prologue", key="rs_xnaut_crowd",
     env={"TTYD_PARTY": "0"},
     play=["story 5"] + warp("gor_00", ["wait 600", "shot 03_crowd", "shot clip_end"]),
     on_must=["\\[restore\\] rs_xnaut_crowd: on \\(1000\\)"], off_must=["\\[restore\\] rs_xnaut_crowd: off \\(400\\)"],
     shows="the prologue's harbour with the Japanese release's 1000 X-Nauts (off: 400)")

# the rows that open a list or a form of their own: opened from their row, walked, stills (group gm_view)
VIEWS = []


def view(**v):
    VIEWS.append(v)


DOWNS = ["press down", "wait 6"] * 4
view(id="boost_key", page="Helpers/Travel and maps/Boost key", name="Enhancements/Field/Boost key", shows="the Boost key's key and button, as bound")
view(id="on_this_map", page="Helpers/Travel and maps/On this map", name="Enhancements/Field/On this map", shows="the Star Pieces and Shine Sprites found here",
     look=DOWNS + ["shot 03_lower"])
view(id="pc_badge_list", page="Extras/New badges and dishes/Where new badges come from",
     name="Enhancements/Items and badges/Where new badges come from", settings={"pc_badges": 1},
     shows="where each kind of new badge comes from, and the badge folder's twelve, each with what it does", look=DOWNS + ["shot 03_lower"] + DOWNS +
     ["shot 04_lower"] + DOWNS + ["shot 05_end"])
for _row, _id in (("Journal", "journal"), ("Notes", "notes"), ("Recipe book", "recipes"),
                  ("Glitz Pit roster", "roster")):
    view(id=_id, page=f"Journal/Notes/{_row}",
         env={"TTYD_STORY": "150", "TTYD_GSW": "1420:5", "TTYD_GSWF": "65,66,67,70,80,5375,5376"},
         shows=f"the {_row}: this file's (story 150, a Trouble taken, recipes cooked, the Glitz Pit under way)",
         look=sum([DOWNS + [f"shot 0{n}_lower"] for n in range(3, 8)], []))


def view_scenario(v):
    env = dict(FIELD, TTYD_PAUSE_ROW=v["page"])
    env.update(v.get("env", {}))
    settings = dict(SETTINGS)
    settings.update(v.get("settings", {}))
    levels = PAGE_BACKS if v["page"].count("/") == 2 else TAB_BACKS
    looks = [s.split()[1] for s in v.get("look", []) if s.startswith("shot ")]
    inp = (["wait 240"] + GET_CONTROL + ["shot clip_start"] + TO_SETTINGS + ["shot 01_row", "press a", "wait 60",
                                                                             "shot 02_open"] +
           list(v.get("look", [])) + ["shot clip_end"] + close(levels + 1) + ["wait 60", "end"])
    return {
        "desc": f"Gameplay matrix, view: Start menu > Settings > {v.get('name', v['page']).replace('/', ' > ')} opened from its "
                f"row: {v['shows']}; walked down, stills",
        "groups": ["gameplay_matrix", "gm_view"], "versions": ["us"], "new": True, "env": env, "settings": settings,
        "input": inp, "expect_shots": ["01_row", "02_open"] + looks, "log_must": ["^\\[input\\] end$"],
        "timeout": 300,
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 3, "frames": 3600, "window": "640x480",
                 "feature": v["page"].rsplit("/", 1)[1],
                 "shows": f"{v.get('name', v['page']).replace('/', ' > ')}: {v['shows']}"},
    }


# Where a row is since the 13-tab regroup: the table above keeps each row's old tab and page (the scenarios' text
# names them, and the menu's back presses count from them); its path ($TTYD_PAUSE_ROW) takes the new tab and page
# from the regroup's map (one entry a row: where it was, its label, where it went).
MAP = os.path.join(os.path.dirname(os.path.abspath(__file__)), "specs", "settings3_map.json")
_HOMES = {}


def homes():
    """the map as {(old tab, old page, label): "Tab/Page"} and {(old tab, old page): the places its rows went to};
    a row that left Settings (the Journal, the Wardrobe, the Settings home) has no place here"""
    if not _HOMES:
        with open(MAP, encoding="utf-8") as fh:
            entries = json.load(fh)
        rows, pages = {}, {}
        for e in entries:
            home = e["home"]
            tab = (home[len("Settings > "):] if home.startswith("Settings > ")
                   else "Modes" if home == "Start menu > Modes" else None)
            place = f"{tab}/{e['sub']}" if tab else None
            old = (e["old"][0], e["old"][1])
            rows[old + (e["label"],)] = place
            pages.setdefault(old, set()).add(place)
        _HOMES.update(rows=rows, pages=pages)
    return _HOMES["rows"], _HOMES["pages"]


def page_path(f):
    """the row's path: its new tab and page, then the row (path_row: the row's name now, where it was renamed)"""
    rows, pages = homes()
    old = (f["tab"], f.get("page"))
    row = f.get("path_row", f["row"])
    key = old + (row,) if old + (row,) in rows else old + (f["row"],)
    if key in rows:
        place = rows[key]
    elif len(pages.get(old, ())) == 1:  # (a row the map does not list: all of its old page went to one place)
        place = next(iter(pages[old]))
    else:
        raise SystemExit(f"gen_gameplay_matrix: {'/'.join(x for x in old if x)}/{row} is not in {MAP}: where is "
                         "the row now?")
    if place is None:  # (it left Settings: the old path, as the tests name it)
        place = "/".join(x for x in old if x)
    return f"{place}/{row}"


def old_place(f):
    """the row's place as the scenarios' text names it: its old tab and page"""
    return f"{f['tab']} > {f['page']} > {f['row']}" if f.get("page") else f"{f['tab']} > {f['row']}"


def closing(f, turn_on):
    """the menu closed: back on each level (off_last: the off pass's last back, as the row closes it)"""
    steps = close(backs(f))
    if not turn_on and f.get("off_last"):
        steps[-2] = f["off_last"]
    return steps


def backs(f):
    return (PAGE_BACKS if f.get("page") else TAB_BACKS) + (1 if book(f) or own_row(f) else 0)


def env_of(f):
    env = dict(FIELD)
    if f.get("checkpoint"):
        # from a full-run checkpoint (tests/port/full_run/checkpoints): the file as real play left it, loaded
        # where it was saved (no map or story of the run's own)
        env.pop("TTYD_MAP")
        env.pop("TTYD_STORY")
        env["TTYD_LOAD_SAVE"] = "{out}/user/start.gci"
    env.update({k: v for k, v in f.get("env", {}).items() if v is not None})
    if f.get("fullpage"):
        # the search shows the row; $TTYD_SETTINGS_FOCUS puts the controller's focus on it by its name (D-pad step
        # counts broke whenever rows moved: r16_gm's One-hit KO and Console-accurate mode)
        env.update({"TTYD_SETTINGS_SEARCH": f["row"], "TTYD_SETTINGS_FOCUS": f["row"], "TTYD_SETTINGS_TABS_LOG": "1"})
    else:
        path = page_path(f)
        if category(f):  # (the change has no row of its own: its category's switch, on Remake rules' page)
            path = path.rsplit("/", 1)[0] + "/" + category(f)
        env["TTYD_PAUSE_ROW"] = path + (f"|{f['second']}" if f.get("second") else "")
    return env


def category(f):
    """the Remake rules category whose switch sets the row's change (None: a row of its own)"""
    return CAT_OF.get(f.get("key")) if f["tab"] == R else None


def book(f):
    """the row's page is a two-page book: A into its right page, one more back out"""
    return f.get("book", category(f) in BOOK_CATS)


def own_row(f):
    """a Remake rules change with a row of its own, inside its category's panel: one more back out"""
    return f["tab"] == R and f.get("key") is not None and category(f) is None


def span(f, turn_on):
    """the setting's value before and after the row's change: on from its default to "value", off from "value"
    back to its default (a row whose default isn't off: "off_from"/"off_to" say the off pass's own)"""
    d, v = f.get("default", 0), f.get("value", 1)
    if turn_on:
        return f.get("on_from", d), f.get("on_to", v)
    return f.get("off_from", v), f.get("off_to", d)


def script(f, turn_on):
    """the menu part: the row's change (right to turn on, left back off), the menu closed, then the play"""
    a, b = span(f, turn_on)
    if f.get("fullpage"):
        # the full settings page (F1; the Challenges tab has no Start-menu page): its search narrowed to the row
        # ($TTYD_SETTINGS_SEARCH), the controller's focus on it by name ($TTYD_SETTINGS_FOCUS), A on a switch; a
        # choice opened with A and its value picked
        if f.get("value", 1) == 1:
            change = ["dev pad 1 south 2", "dev wait 20"]
        else:
            change = ["dev pad 1 south 2", "dev wait 20"] + [("dev pad 1 ddown 2" if b > a else "dev pad 1 dup 2"),
                                                              "dev wait 12"] * abs(b - a) + ["dev pad 1 south 2",
                                                                                              "dev wait 20"]
        menu = (["dev pad 1 attach", "dev wait 60", "key F1 4", "wait 90", "shot 01_row"] + change +
                ["wait 30", "shot 02_set", "key Escape 4", "wait 90"])
        return (["wait 240"] + GET_CONTROL + list(f.get("pre", [])) + ["shot clip_start"] + menu + ["where"] +
                list(play_of(f, turn_on)) + ["wait 120", "end"])
    if f.get("action"):
        change = list(f["action"] if turn_on or "off_action" not in f else f["off_action"])
    else:
        change = [("press right" if b > a else "press left"), "wait 12"] * (abs(b - a) // f.get("step", 1))
    into = ["press a", "wait 40"] if book(f) else []
    return (["wait 240"] + GET_CONTROL + list(f.get("pre", [])) + ["shot clip_start"] + TO_SETTINGS + into +
            ["shot 01_row"] + change + ["wait 30", "shot 02_set"] + closing(f, turn_on) + ["where"] +
            list(play_of(f, turn_on)) + ["wait 120", "end"])


def play_of(f, turn_on):
    return f["play"] if turn_on or "off_play" not in f else f["off_play"]


def must_lines(f, on):
    if on and "on_must" in f:
        return f["on_must"]
    if not on and "off_must" in f:
        return f["off_must"]
    return [trace(f["key"], "on" if on else "off")] if f.get("key") else []




def not_lines(f, on):
    """the old value's trace must not come after the change (02_set's still): a rule that traces all the time
    (Shorter enemy notice range) rightly logs the old value before the row is changed"""
    if on:
        return f.get("on_not", [AFTER_SET + trace(f["key"], "off")] if f.get("key") and "on_must" not in f else [])
    return f.get("off_not", [AFTER_SET + trace(f["key"], "on")] if f.get("key") and "off_must" not in f else [])


def scenario(f, on):
    a, b = span(f, on)
    key = f.get("key")
    settings = dict(SETTINGS)
    settings.update(f.get("settings", {}))
    if key:
        settings[key] = a
    cat = category(f)
    if cat:
        # the category's switch writes all of its changes: each set as the row's at the start
        settings.update({k: a for k in CATS[cat] if k != key})
    if cat or own_row(f):
        # one change set the other way, so Remake rules reads Custom and its categories are shown (all off or all on,
        # it reads Off or On and shows none)
        guard = ((on and f.get("on_guard")) or
                 ("save_file_details" if "coin_cap" in CATS.get(cat, ()) else "coin_cap"))
        # (as Remake rules counts it: a change on at its Rule table's value, not any other; the Jukebox's
        # "every track", 2, counts as off, so its off pass started with all off and no categories, fin35)
        # (a row inside a panel that Remake rules doesn't count, Start in Rogueport: the guard on both ways, or its off
        # pass started with every change off, no categories, the row hidden, fin35)
        settings[guard] = 0 if key in ON_VALUE and a == ON_VALUE[key] else 1
    if not on:
        settings.update(f.get("off_settings", {}))
    # settings.txt keeps a value only while it isn't its default (settings_extra.c portSettingsExtraWritten):
    # changed to another value, its line is there; back to its default, its line is gone
    file_must, file_must_not = {}, {}
    if key and f.get("builtin"):
        # (a built-in setting: settings.txt always has its line, the value as it is now)
        file_must = {"user/settings.txt": [f"(?m)^{key}={b}$"]}
    elif key and b != f.get("default", 0):
        file_must = {"user/settings.txt": [f"(?m)^{key}={b}$"]}
    elif key:
        file_must_not = {"user/settings.txt": [f"(?m)^{key}={a}$"]}
    elif f.get("on_file"):
        if on:
            file_must = {"user/settings.txt": f["on_file"]}
        else:
            file_must_not = {"user/settings.txt": f["off_file"]}
    word = "on" if on else "off"
    d = {
        "desc": f"Gameplay matrix, {word}: {f['tab']} > {f.get('page', '') + ' > ' if f.get('page') else ''}"
                f"{f['row']} turned {word} from its row in the Start menu "
                + (f"({f['on_where']}) " if on and f.get("on_where") else "") + "($TTYD_PAUSE_ROW puts the cursor there), "
                f"the menu closed; then {f.get('shows', 'the rule at work')}"
                + (f" ({f['note']})" if f.get("note") else "") + (f" ({f['on_note']})" if on and f.get("on_note") else "") + (" [OPEN: staging not settled]" if f.get("open") else "")
                + (f" (0.6.0: the change has no row of its own; its category's switch, Remake rules > Custom > "
                   f"{category(f)}, sets it)" if category(f) else ""),
        "groups": ["gameplay_matrix", f"gm_{word}"] + (["gm_open"] if f.get("open") else []),
        "versions": ["us"], "new": True, "env": env_of(f), "settings": settings,
        "input": script(f, on), "expect_shots": ["01_row", "02_set"],
        "log_must": must_lines(f, on), "timeout": f.get("timeout", 600),
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 7200, "window": "640x480",
                 "feature": f"{f['row']} ({word})",
                 "shows": f"Start menu > Settings > {old_place(f)} turned {word} -> "
                          f"{f.get('shows', 'the rule at work')}"},
    }
    if f.get("backend"):
        d["backend"] = f["backend"]
    if f.get("allow_failures"):
        d["allow_failures"] = list(f["allow_failures"])
    if f.get("checkpoint"):
        d["user_gen"] = [{"script": "tools/port/full_run_card.py", "args": [f["checkpoint"]], "dest": dest}
                         for dest in ("USA/Card A/01-G8ME-mariost_save_file.gci", "start.gci")]
    nots = not_lines(f, on)
    if nots:
        d["log_must_not"] = nots
    if file_must:
        d["file_must"] = file_must
    if file_must_not:
        d["file_must_not"] = file_must_not
    if f.get("fullpage"):
        # the D-pad reached the row before A (settings_ui.cpp drawItem says the focused row with
        # $TTYD_SETTINGS_TABS_LOG): a wrong step count fails here by name, not by a rule that never ran
        d["log_must"] = ["^\\[settings\\] focus: " + re.escape(f["row"]) + "$"] + list(d["log_must"])
    if not d["log_must"]:
        del d["log_must"]
    return d


# ---------------------------------------------------------------- the pages' looks
# each page's first row (its path now: the 13 tabs' places), and its rows' count (a down a row, the page's end
# reached and passed)
PAGES = [
    ("gameplay", "Adventure/Style and hero/Presets", 26, TAB_BACKS),
    ("remake", "Adventure/Remake rules/Remake rules", 74, TAB_BACKS),
    ("enh_field", "Helpers/Travel and maps/Fast travel", 16, PAGE_BACKS),
    ("enh_battle", "Helpers/Battle/Battle pop-ups", 20, PAGE_BACKS),
    ("enh_items", "Helpers/Saving and collecting/Mark duplicates when selling", 12, PAGE_BACKS),
    ("enh_story", "Helpers/Skip and rewind/Skip Peach's and Bowser's interludes", 7, PAGE_BACKS),
    ("enh_lists", "Journal/Notes/Journal", 5, PAGE_BACKS),
    ("enh_restorations", "Extras/Restored content/Restore everything", 9, PAGE_BACKS),
]
# the name each walk's text calls its page by (the page as it was before the regroup: the scenarios kept it)
PAGE_NAMES = {"gameplay": "Gameplay", "remake": "Remake", "enh_field": "Enhancements > Field",
              "enh_battle": "Enhancements > Battle", "enh_items": "Enhancements > Items and badges",
              "enh_story": "Enhancements > Story", "enh_lists": "Journal > Notes",
              "enh_restorations": "Enhancements > Restorations"}
# the tool tabs (no Start-menu page): the full settings page open on the tab
FULL_PAGES = [("challenges", "Challenges"), ("achievements", "Achievements")]
# (the tab a gone tab's rows are on now, $TTYD_SETTINGS_TAB; Achievements left Settings for the Journal: its name)
FULL_TAB = {"Challenges": "Adventure/Challenges", "Achievements": "Journal/Progress"}
# pages the Japanese release doesn't have (enhancement_presets.cpp restoreHere: it is that way already), so no
# _ja leg (r62_jasweep_jp: "no match for Enhancements/Restorations/Restore everything")
JP_ABSENT_PAGES = {"enh_restorations"}


# Japanese menus need the Japanese release (tr.cpp: a US or EU build puts menu_language 6 back to Auto, its font
# has no Japanese letters): a walk's ja leg is a JP row of its own, <name>_ja
def walk_langs(ja):
    return {k: v for k, v in LANGS.items() if (k == "ja") == ja}


def full_page_look(page, tab, asp, ja=False):
    ar, w, h = ASPECTS[asp]
    inp = ["wait 240"] + GET_CONTROL + ["key F1 4", "wait 90"]
    shots = []
    for lang, n in walk_langs(ja).items():
        inp += [f"setting menu_language {n}", "wait 30", f"shot {lang}_top", "wheel -5", "wait 20",
                f"shot {lang}_lower", "wheel 5", "wait 10"]
        shots += [f"{lang}_top", f"{lang}_lower"]
    return {
        "desc": f"Gameplay matrix, look: the full settings page's {tab} tab "
                + ("in Japanese (the JP release)" if ja else "in the menu languages but Japanese")
                + f" at {asp[:-1]}:{asp[-1:]} (its top and, scrolled, its lower part)",
        "groups": ["gameplay_matrix", "gm_look"], "versions": ["jp"] if ja else ["us"], "new": True,
        "ui_shots": True,
        "env": dict(FIELD, TTYD_SETTINGS_TAB=FULL_TAB.get(tab, tab), TTYD_EXIT_FRAMES=20000),
        "settings": dict(SETTINGS, aspect_ratio=ar, window_w=w, window_h=h),
        "input": inp + ["key Escape 4", "wait 30", "end"], "expect_shots": shots, "timeout": 400,
    }


def page_look(page, first, rows, levels, asp, ja=False):
    ar, w, h = ASPECTS[asp]
    inp = ["wait 240"] + GET_CONTROL
    shots = []
    for lang, n in walk_langs(ja).items():
        inp += [f"setting menu_language {n}", "wait 10"] + TO_SETTINGS + [f"shot {lang}_00"]
        shots.append(f"{lang}_00")
        for r in range(1, rows + 1):
            inp += ["press down", "wait 8"]
            if r % 5 == 0 or r == rows:
                inp += ["wait 12", f"shot {lang}_{r:02d}"]
        inp += close(levels)
    return {
        "desc": f"Gameplay matrix, look: the {PAGE_NAMES[page]} page walked top to bottom "
                + ("in Japanese (the JP release)" if ja else "in the menu languages but Japanese")
                + f" at {asp[:-1]}:{asp[-1:]} (a still every five rows: every row's label, value and note box to "
                "judge)",
        "groups": ["gameplay_matrix", "gm_look"], "versions": ["jp"] if ja else ["us"], "new": True,
        "env": dict(FIELD, TTYD_PAUSE_ROW=first, TTYD_EXIT_FRAMES=60000),
        "settings": dict(SETTINGS, aspect_ratio=ar, window_w=w, window_h=h),
        "input": inp + ["end"], "expect_shots": [s for s in shots], "timeout": 900,
    }


# ---------------------------------------------------------------- Achievements
# Each one the game reads from the file's state (achievements_pc.c progress): that state reached after the file's
# first look ("already done" is quiet), as the play that earns it leaves it, so it is earned now: its line, its
# toast shown, a still and a clip of the toast. The kinds a mode's counter or a long walk earns (the modes'
# runs earn those: moderun_*, mm_*) are listed as such in GAPS_GAMEPLAY.md.
def story_values():
    import re
    path = os.path.join(ROOT, "include", "evt", "evt_story.h")
    with open(path, encoding="utf-8", errors="replace") as fh:
        text = fh.read()
    return {m.group(1): int(m.group(2)) for m in re.finditer(r"\b((?:STORY|GSWF)_\w+)\s*=\s*(\d+)", text)}


def achievement_list():
    import re
    path = os.path.join(ROOT, "port", "src", "common", "achievements_pc.c")
    with open(path, encoding="utf-8") as fh:
        src = fh.read()
    body = src[src.index("static const Achievement kList[] = {"):]
    body = body[:body.index("\n};")]
    rx = (r'\{\s*"([a-z0-9_]+)",\s*"((?:[^"\\]|\\.)*)",\s*(?:"(?:[^"\\]|\\.)*"\s*)+,\s*(K_\w+),\s*([^,]+),'
          r'\s*([^,]+),\s*([^,]+),\s*(C_\w+),\s*([^,]+),')
    return [dict(id=m.group(1), name=m.group(2).replace('\\"', '"'), kind=m.group(3), a=m.group(4).strip(),
                 key=m.group(5).strip(), flags=m.group(8).strip()) for m in re.finditer(rx, body, re.S)]


def achievement_path(a, vals):
    """(env over the base, the steps that reach it) or None: no state step reaches it (a mode, a walk)"""
    k, arg = a["kind"], a["a"]
    num = int(arg) if arg.isdigit() else vals.get(arg)
    if k == "K_STORY" and num is not None:
        return {"TTYD_STORY": str(num - 1)}, [f"story {num}"]
    if k == "K_FLAG" and num is not None:
        return {}, [f"flag {num}"]
    if k == "K_LEVEL":
        return {}, [f"level {arg}"]
    if k == "K_COINS":
        return {}, [f"coins {arg}"]
    if k == "K_PARTNERS":
        return {"TTYD_PARTY": "1"}, [f"join {n}" for n in range(2, 8)]
    if k == "K_TROUBLES":
        base = vals["GSWF_TROUBLE_SOLVED_BASE"]
        return {}, [f"flag {base + n}" for n in range(1, int(arg) + 1)]
    if k == "K_PIPES":
        return {}, [f"flag {vals[n]}" for n in ("GSWF_TIK16_PIPE_MRI_OPEN", "GSWF_TIK16_PIPE_NOK_OPEN",
                                                 "GSWF_TIK17_PIPE_PIK_OPEN", "GSWF_TIK17_PIPE_MUJ_OPEN",
                                                 "GSWF_TIK08_TWILIGHT_PIPE_REACHED") if n in vals]
    if k == "K_STAR_POWER":
        return {}, ["stars 0xFF", f"maxsp {arg}"]
    if k == "K_FULL_BAG":
        return {}, ["give 0x1"] + ["give 0x94"] * int(arg)
    if k == "K_BROKE":
        return {"TTYD_STORY": "405"}, ["coins 0"]
    if k in ("K_STAR_PIECES", "K_SHINES"):
        lo = vals["GSWF_GOR00_STAR_PIECE"] if k == "K_STAR_PIECES" else 0
        hi = lo + 99 if k == "K_STAR_PIECES" else 1 << 30
        part = "STAR_PIECE" if k == "K_STAR_PIECES" else "SHINE_SPRITE"
        flags = sorted(v for n, v in vals.items() if n.startswith("GSWF_") and part in n and lo <= v <= hi)
        want = int(arg) if arg.isdigit() and int(arg) > 0 else len(flags)
        return {}, [f"flag {v}" for v in flags[:want]]
    return None


def achievement(a, path, where):
    env_over, steps = path
    battle_toast = where == "battle"
    env = dict(FIELD, TTYD_ACHIEVEMENT_FILE="1", TTYD_EXIT_FRAMES=20000)
    env.update(env_over)
    if battle_toast:
        env.update(FIGHT)
        env.update({"TTYD_MAP": "hei_01", "TTYD_PARTY": "1"})
    name_rx = a["name"].replace(".", "\\.").replace("(", "\\(").replace(")", "\\)").replace("+", "\\+").replace("?", "\\?")
    inp = ["wait 240"] + GET_CONTROL + ["wait 60"]
    if battle_toast:
        inp += ["battle 0", "wait_seq 4 1500", "wait 120"]
    inp += ["shot clip_start"] + steps + ["wait 45", "shot 01_toast", "wait 90", "shot 02_toast_late",
                                          "wait 200", "shot clip_end"]
    if battle_toast:
        inp += ["wait_seq 2 20000"]
    inp += ["wait 60", "end"]
    return {
        "desc": f"Achievements: {a['name']} ({a['id']}) earned on file 1 "
                f"{'during a battle' if battle_toast else 'in the field'}: the state its play leaves "
                f"({' '.join(steps[:3])}{' ...' if len(steps) > 3 else ''}) reached after the file's first look, "
                "so it is earned now: its line, its toast, the toast's stills and clip",
        "groups": ["gameplay_matrix", "gm_achv"], "versions": ["us"], "new": True, "env": env,
        "settings": dict(SETTINGS, achievements=1), "input": inp, "expect_shots": ["01_toast"],
        "log_must": [f"^\\[achievement\\] {name_rx}$", f"^\\[achievement\\] toast shown: {name_rx}$"],
        "log_must_not": [f"^\\[achievement\\] {name_rx} \\(already done\\)$"], "timeout": 400,
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 3, "frames": 1200, "window": "640x480",
                 "feature": f"Achievement toast: {a['name']}", "shows": f"{a['name']} earned: its toast"},
    }


def achievement_segment(num):
    """the full run's segment in which the story reaches num (the first whose '#end' story is at or past it), as
    (index, name, script), or None"""
    sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
    import full_run
    for idx, name, script in full_run.segments(False):
        end = full_run.directives(script)["end"].get("story", "")
        if end.isdigit() and int(end) >= num:
            return (idx, name, script) if idx > 0 else None
    return None


def achievement_play(a, seg):
    """a story achievement earned by the story itself: the full run's segment that reaches it, played from its
    checkpoint (the file as real play left it, loaded as file 1: gen_fullrun_scenarios.py's scenario) on Aurora
    off screen, the achievement's line and toast required, and a clip of the toast from the marks the game gives
    as it comes up and goes ($TTYD_ACHIEVEMENT_SHOTS: "achv_ID", "achv_ID_end")"""
    import gen_fullrun_scenarios
    idx, name, script = seg
    s = gen_fullrun_scenarios.scenario(idx, name, script, False)
    name_rx = a["name"].replace(".", "\\.").replace("(", "\\(").replace(")", "\\)").replace("+", "\\+").replace("?", "\\?")
    s["desc"] = (f"Achievements: {a['name']} ({a['id']}) earned by the story itself: the full run's segment {name} "
                 "played from its checkpoint (file 1 as real play left it), Aurora off screen: the achievement's "
                 "line as the story reaches it, its toast, and a clip of the toast over the scene it comes up in; "
                 "the segment's own end checks too")
    s["groups"] = ["gameplay_matrix", "gm_achv", "gm_achv_play"]
    s["new"] = True
    s.pop("backend", None)
    s["env"].update(TTYD_ACHIEVEMENT_FILE="1", TTYD_ACHIEVEMENT_SHOTS=1)
    s.setdefault("settings", {}).update(achievements=1)
    s["log_must"] = ([f"^\\[achievement\\] {name_rx}$", f"^\\[achievement\\] toast shown: {name_rx}$",
                      "^\\[burst\\] \\S*achv_" + a["id"] + "_end: until frame"] + s["log_must"])
    s["log_must_not"] = s.get("log_must_not", []) + [f"^\\[achievement\\] {name_rx} \\(already done\\)$"]
    # (a toast held by a menu, the chapter's card, shows again from its start once it closes: 900 frames were
    # too few for chapters 2 and 7, fin060b)
    s["clip"] = {"from": "@achv_" + a["id"], "to": "@achv_" + a["id"] + "_end", "step": 4, "frames": 2400,
                 "window": "640x480", "feature": f"Achievement toast: {a['name']} (real play)",
                 "shows": f"{a['name']} earned as the story reaches it (the full run's {name}): its toast"}
    s["timeout"] = 3600
    return s


def achievements_off(vals):
    """the setting off: the same steps earn nothing, no toast, no record"""
    env = dict(FIELD, TTYD_ACHIEVEMENT_FILE="1", TTYD_STORY=str(vals["STORY_STG2_00_BOGGLY_WOODS"] - 1))
    return {
        "desc": "Achievements off (its row on the full settings page's Achievements tab: off): the story stepped "
                "past chapter 1 and coins to 999 earn nothing, no toast, no record written",
        "groups": ["gameplay_matrix", "gm_achv"], "versions": ["us"], "new": True, "env": env,
        "settings": dict(SETTINGS, achievements=0),
        "input": ["wait 240"] + GET_CONTROL + ["wait 60", f"story {vals['STORY_STG2_00_BOGGLY_WOODS']}",
                                               "coins 999", "wait 300", "shot 01_no_toast", "end"],
        "expect_shots": ["01_no_toast"], "log_must_not": ["^\\[achievement\\] (Castle Crasher|Rich Uncle)",
                                                          "^\\[achievement\\] toast shown"],
        "file_must_not": {"user/Achievements/G8ME01/file1.txt": ["(?m)^2 ", "chapter1"]}, "timeout": 200,
    }


PENDING = {}


def write(name, d):
    """kept until main's end: a later write of the same name (an achievement staged again by real play) replaces
    it, so a file is written once, only when it changed"""
    PENDING[name] = d


def flush():
    for name, d in PENDING.items():
        write_json(os.path.join(OUT, name + ".json"), eventize(d))  # (event waits: event_waits.py)
    PENDING.clear()


# ---------------------------------------------------------------- the rows whose effect is the title's file screen
# No way leads from a game in play back to the title, so these rows have two halves: the row turned on and off in
# the Start menu (gm_<id>_on/_off above: the setting written), and here the file screen itself with the setting
# as the row leaves it, from the title as a player comes to it, the card holding a played file (the full run's
# checkpoint before the last boss, as file 1). Group gm_file.
TITLE_TO_FILES = ["press_until_seq a 1 4800", "press_until_seq start 6 1200", "wait 600"]
NEW_FILE_2 = ["press right", "wait 30", "shot f1_file2", "press a", "wait 300", "press a", "wait 30", "press start",
              "wait 120 # timed", "press up", "wait 10", "press a", "wait 600", "press a", "wait_map aaa_00 3000", "wait 200",
              "where", "shot f2_new_file"]
FILE_ROWS = [
    # id, the row, settings on, settings off, the steps after the file screen, on's lines, the lines off never has
    ("save_details", "Remake > Save-file details", {"save_file_details": 1}, {}, [],
     ["^\\[rule\\] save_file_details on: a file's partner, date and medal shown"],
     "file 1's partner, date and medal under its name (off: the game's own file panel)"),
    ("new_game_plus", "Enhancements > Story > New Game+", {"new_game_plus": 1, "new_game_plus_from": 1}, {},
     NEW_FILE_2, ["^\\[gameplus\\] new game\\+: level \\d+ from file 1"],
     "a new file made in file 2 beside the played one: Mario's level, HP, FP and BP carried over from file 1 (off: "
     "a new file as the game makes it)"),
]


def file_row(fid, row, settings, steps, must, must_not, shows, word):
    d = {
        "desc": f"Gameplay matrix, the file screen, {word}: {row} {word} in the settings, the title, the file "
                f"select with a played file 1 (the full run's 91_shadow_queen checkpoint): {shows}",
        "groups": ["gameplay_matrix", "gm_file"], "versions": ["us"], "new": True,
        "user_gen": [{"script": "tools/port/full_run_card.py", "args": ["91_shadow_queen"],
                      "dest": "USA/Card A/01-G8ME-mariost_save_file.gci"}],
        "env": {"TTYD_RULE_TRACE": "1", "TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 20000},
        "settings": dict(SETTINGS, **settings),
        "input": TITLE_TO_FILES[:1] + ["shot clip_start"] + TITLE_TO_FILES[1:] + ["shot f0_files"] + list(steps) +
                 ["wait 60", "shot clip_end", "end"],
        "expect_shots": ["f0_files"], "timeout": 400,
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 7200, "window": "640x480",
                 "feature": f"{row.rsplit(' > ', 1)[1]} on the file screen ({word})", "shows": shows},
    }
    if must:
        d["log_must"] = must
    if must_not:
        d["log_must_not"] = must_not
    return d


def main():
    if "--list" in sys.argv:
        for f in FEATURES:
            print(f["id"], "|", page_path(f), "|", f.get("key"), "| OPEN" if f.get("open") else "")
        return 0
    if "--check" in sys.argv:  # (write nothing; exit 1 listing each scenario that differs)
        scenario_write.start_check()
    n = 0
    for f in FEATURES:
        write(f"gm_{f['id']}_on", scenario(f, True))
        write(f"gm_{f['id']}_off", scenario(f, False))
        n += 2
    for page, first, rows, levels in PAGES:
        for asp in ASPECTS:
            write(f"gm_page_{page}_{asp}", page_look(page, first, rows, levels, asp))
            n += 1
            if page not in JP_ABSENT_PAGES:
                write(f"gm_page_{page}_{asp}_ja", page_look(page, first, rows, levels, asp, ja=True))
                n += 1
    for v in VIEWS:
        write(f"gm_view_{v['id']}", view_scenario(v))
        n += 1
    for fid, row, on_set, off_set, steps, lines, shows in FILE_ROWS:
        write(f"gm_file_{fid}_on", file_row(fid, row, on_set, steps, lines, [], shows, "on"))
        write(f"gm_file_{fid}_off", file_row(fid, row, off_set, steps, [], lines, shows, "off"))
        n += 2
    for page, tab in FULL_PAGES:
        for asp in ASPECTS:
            write(f"gm_page_{page}_{asp}", full_page_look(page, tab, asp))
            n += 1
            if page not in JP_ABSENT_PAGES:
                write(f"gm_page_{page}_{asp}_ja", full_page_look(page, tab, asp, ja=True))
                n += 1
    vals = story_values()
    staged, unstaged = 0, []
    for a in achievement_list():
        path = achievement_path(a, vals)
        if path is None or "F_PM64" in a["flags"]:
            unstaged.append(a["id"])
            continue
        # a story achievement: the story itself earns it (the full run's segment that reaches it), no state step
        num = int(a["a"]) if a["a"].isdigit() else vals.get(a["a"])
        seg = achievement_segment(num) if a["kind"] == "K_STORY" and num is not None else None
        write(f"gm_achv_{a['id']}", achievement_play(a, seg) if seg else achievement(a, path, "field"))
        staged += 1
    # the battle ones a real fight earns (Petal Meadows' Goombas, the auto battler): the counter raised as the
    # battle ends, the toast back in the field
    by_id = {a["id"]: a for a in achievement_list()}
    # (env over the fight's, steps before it, steps in it from its first command menu, settings)
    fights = {
        # (one turn for four Goombas: Earth Tremor on them all; one enemy a hit took three turns, fin060b)
        "win_one_turn": ({"TTYD_GOD_POWER": "20", "TTYD_AUTO_PICK": "special:1"}, ["stars 0xFF", "maxsp 800", "sp 800"],
                         [], {}),
        "win_danger": ({"TTYD_GOD_POWER": "10"}, ["hp 4"], [], {}),
        "win_1hp": ({"TTYD_GOD_POWER": "10"}, ["hp 1"], [], {}),
        "secret_big_hit": ({"TTYD_GOD_POWER": "30"}, [], [], {}),
        # (S is 100 points: a clean win in par is 80, so it takes Superguards too, 10 points each up to 30: Mario
        # alone against the four Goombas, played by the hands, one down a turn at four times the power, every hit
        # of the rest Superguarded: 70 + 10 clean + 30 - 10 for a turn over par. The auto battler's one-turn win
        # made a B, fin060b; A mashed through it made no Stylish, and the action commands' timed A took the
        # guards' place, a plain Guard, fin35)
        "grade_s": ({"TTYD_GOD_POWER": "4", "TTYD_AUTO_BATTLE": None, "TTYD_HANDS": "1", "TTYD_HANDS_GUARD": "2",
                     "TTYD_PARTY": "0"}, ["setting battle_grades 1"], [], {}),
        # (lost: enemies hitting at three times their power on Mario at 1 HP, defending: a Goomba's 1 guarded and
        # defended did nothing, and his partner won the fight, fin060b; then the Goombas hit the partner and the
        # auto battler won with Mario's hammer, fin35: no partner now. The Game Over goes on to the title, and the
        # toast opens over the file select)
        "secret_lost": ({"TTYD_GOD": None, "TTYD_PARTY": "0", "TTYD_AUTO_PICK": ",".join(["defend"] * 12)}, ["hp 1"], [],
                        {"difficulty": 3, "difficulty_enemy_attack": 300}),
    }
    for aid, (over, pre, during, sets) in fights.items():
        a = by_id[aid]
        d = achievement(a, ({}, []), "field")
        env = dict(d["env"], **FIGHT, TTYD_MAP="hei_01", TTYD_STORY="70", TTYD_PARTY="1")
        for k, v in over.items():
            if v is None:
                env.pop(k, None)
            else:
                env[k] = v
        d["env"] = env
        d["desc"] = (f"Achievements: {a['name']} ({aid}) earned by a real fight (Petal Meadows' Goombas, the auto "
                     f"battler{', ' + ', '.join(pre) if pre else ''}): its line, its toast, stills and clip")
        d["settings"].update(sets)
        d["input"] = (["wait 240"] + GET_CONTROL + pre + ["shot clip_start", "battle 0", "wait_seq 4 1500",
                                                          "wait 300", "shot 00_battle"] + list(during) + ["wait_seq 2 30000",
                                                          "wait 45", "shot 01_toast", "wait 90", "shot 02_toast_late",
                                                          "wait 200", "shot clip_end", "end"])
        d["clip"]["frames"] = 7200
        if aid == "secret_lost":
            # (the clip from the file select on: the fight lost a hit at a time ran 10,000 frames, past the clip's
            # reach, and its end never came; at the Game Over's end the screen is black a moment, fin35)
            d["input"].remove("shot clip_start")
            d["input"].insert(d["input"].index("wait_seq 2 30000") + 2, "shot clip_start")
        d["timeout"] = 600
        write(f"gm_achv_{aid}", d)
        staged += 1
        unstaged.remove(aid)
    # the ones a short stretch of real play earns: the state up to one short of it, then the play that finishes it
    # (a fight's level-up or coins, a pickup, a partner's own joining scene, the last pipe reached). The rest keep
    # their state step: their real path is the story itself (the story, the Troubles, the Pit, the collections)
    real = {
        "level_20": ({"TTYD_STORY": "70"}, ["level 19", "starpoints 99"], "fight",
                     "a Petal Meadows fight's Star Points bringing level 20"),
        "level_50": ({"TTYD_STORY": "70"}, ["level 49", "starpoints 99"], "fight",
                     "a Petal Meadows fight's Star Points bringing level 50"),
        "level_99": ({"TTYD_STORY": "70"}, ["level 98", "starpoints 99"], "fight",
                     "a Petal Meadows fight's Star Points bringing level 99"),
        "coins_999": ({"TTYD_STORY": "70"}, ["coins 998"], "fight", "a Petal Meadows fight's coins topping 999",
                      # (the fight may drop none, r62: a coin dropped at Mario after it, stepped over: picked up
                      # as a field coin is, so 999 comes by real pickup every time)
                      ["wait 30", "drop 0x79", "hold right 12", "hold left 12"],
                      "; a coin dropped at Mario after it, the fight drops none for sure"),
        "full_bag": ({}, ["give 0x1"] + ["give 0x94"] * 19, "pickup",
                     "the twentieth item picked up off the ground (the Strange Sack in the bag)"),
        "sewer_pipes": ({"TTYD_MAP": "tik_08", "TTYD_STORY": "150"}, ["flag 1345", "flag 1346", "flag 1348", "flag 1349"],
                        "pipe", "the blocked pipe to Twilight Town tried in the sewers (the other four opened before)"),
        "partners_all": ({"TTYD_MAP": "gor_01,s_bero", "TTYD_STORY": "6", "TTYD_PARTY": None},
                         [f"join {n}" for n in range(2, 8)], "join",
                         "Goombella's own joining scene in the plaza (the other six joined before)"),
    }
    for aid, (over, pre, how, what, *more) in real.items():
        after, why_after = more if more else ([], "")
        a = by_id[aid]
        d = achievement(a, ({}, []), "field")
        env = dict(d["env"])
        for k, v in over.items():
            if v is None:
                env.pop(k, None)
            else:
                env[k] = v
        if how == "fight":
            env.update(FIGHT_FAST, TTYD_MAP="hei_01", TTYD_PARTY="1")
            play = ["battle 0", "wait_seq 4 1500", "wait 300", "shot 00_battle", "wait_seq 2 30000",
                    "press_until_control a 3000"]
        elif how == "pickup":
            play = ["drop 0x94", "wait 30", "press_until_control a 1200"]
        elif how == "pipe":
            # (onto the pipe's top as the open-world rows go down it: walked to, Mario stood beside it and the
            # stick's down walked him off, fin35)
            play = ["goto dokan", "wait 30", "hold down 40", "wait 300", "where flag 1341"]
        else:
            play = ["press_until_control a 6000", "where"]
        start = ["wait 240"] + GET_CONTROL if how != "join" else ["wait 30"]
        d["env"] = env
        d["desc"] = (f"Achievements: {a['name']} ({aid}) earned by real play: {what} ({' '.join(pre[:3])}"
                     f"{' ...' if len(pre) > 3 else ''} before it{why_after}): its line, its toast, stills and clip")
        d["input"] = (start + pre + ["shot clip_start"] + play + after +
                      ["wait 45", "shot 01_toast", "wait 90", "shot 02_toast_late", "wait 200", "shot clip_end", "end"])
        d["clip"]["frames"] = 7200
        d["timeout"] = 600
        d["groups"] = d["groups"] + ["gm_achv_real"]
        write(f"gm_achv_{aid}", d)
    # the toast over a battle too (a level reached mid-fight), and the setting off
    lv = next(a for a in achievement_list() if a["id"] == "level_20")
    write("gm_achv_toast_battle", achievement(lv, ({}, ["level 20"]), "battle"))
    write("gm_achv_off", achievements_off(vals))
    flush()
    if scenario_write.checking():
        return scenario_write.finish_check("gen_gameplay_matrix")
    n += staged + 2
    print(f"{n} scenarios for {len(FEATURES)} rows, {len(PAGES) + len(FULL_PAGES)} pages and {staged} achievements")
    if "--unstaged" in sys.argv:
        print("not staged here (a mode's counter, a walk, Paper Mario 64):", " ".join(unstaged))
        print("earned by real play:", " ".join(sorted(set(fights) | set(real))))
        print("a state step (the real path is the story itself):",
              " ".join(sorted(a["id"] for a in achievement_list() if achievement_path(a, vals) is not None
                              and "F_PM64" not in a["flags"] and a["id"] not in real and a["id"] not in fights)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
