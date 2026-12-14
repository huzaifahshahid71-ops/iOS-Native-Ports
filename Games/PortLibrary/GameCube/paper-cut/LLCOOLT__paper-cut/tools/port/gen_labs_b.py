#!/usr/bin/env python3
"""Writes the Labs graduation scenarios of group B (Play as, battle, Paper Mario 64): tests/port/testpass/lgb_*.json,
group "labs_b" (and "labs_b_<id>"). For each Lab (the graduation bar):

  lgb_<id>_play          TTYD_LABS=<id> alone; the Lab's own row found from the Start menu's Settings tab
                         ($TTYD_PAUSE_ROW puts the cursor on it: on the Labs page while it is a Lab, its own tab once
                         it graduates), changed by the script's own presses, the menu closed with the stick held
                         through it and control expected back; then the feature played the way a player does it,
                         with the log lines that prove it (group labs_b_play)
  lgb_<id>_off           TTYD_LABS=none (a player's first start) with the feature's own setting saved on, as a file
                         from a Labs-on session would have it: the row not found, nothing of the feature in the log,
                         the same room played (labs_b_off)
  lgb_<id>_look_<shape>  the row in the six menu languages and the feature's own screens (in each language where
                         they have Paper Cut's words, else once), at 4:3, 16:9, 21:9 and on a phone (labs_b_look)
  lgb_<id>_lang_<lang>   a Lab whose Paper Cut words show in its play, not on a page of its own (Bros. Attacks,
                         Legend rank, the Paper Mario 64 bosses' notice, Star Haven's sign and scene, the paper
                         look's Party tab): the play in that menu language at 16:9 (labs_b_look)
  lgb_<id>_parity_<way>  the keyboard alone, the touch controls alone (a phone) and the mouse alone (labs_b_parity):
                         a Lab with a page of its own plays all of it by that device; a Lab that is a Settings row
                         over the game's own play has its row found, set (and its form used) by that device, the
                         menu closed by it (its play is the game's own controls, the play run's)
  lgb_<id>__<scenario>   an existing scenario of the feature played again with TTYD_LABS=<id> alone (labs_b_carry)

    python3 tools/port/gen_labs_b.py [--list] [--check]
    python3 tools/port/testpass.py run labs_b_<id> --run <name> --versions us
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from scenario_write import keep_start, write_json, write_text  # noqa: E402
from event_waits import eventize  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

# menu_language (tr.cpp: 0 is Auto; 7 Paper Cut's own Português do Brasil, Latin letters on the US build)
LANGS = {"en": 1, "de": 2, "fr": 3, "es": 4, "it": 5, "ja": 6, "ptbr": 7}
ASPECTS = {"43": (1, 960, 720), "169": (2, 1280, 720), "219": (4, 1680, 720)}  # aspect_ratio, window
PHONE = "2532x1170@460,141,0,141,63"  # a 6.1 in iPhone sideways (the presentation matrix's)
SHAPES = ["43", "169", "219", "phone", "ja", "large"]
PORTRAIT = "1170x2532@460,0,141,0,102"  # the same phone held upright (gen_labs_a's)
# (the phone held upright, look_phone_port: the 0.6.0 bar's portrait row, written for these Labs (test-row slice B,
# 2026-11-18))
PORTRAIT_LABS = set("spm_link spm_pixls spm_pixl_partners spm_pixl_party pm64_bosses pm64_paper_look "
                    "pm64_npcs pm64_save pm64_integration stat_caps luigi_partner coop_badges legend_rank "
                    "bros_attacks team_attacks badge_builder badge_stall".split()) \
    | {"char_packs", "wardrobe_looks", "mr_l"}  # (and test-row slice C's)

# the Start menu's tabs: Mario, Party, Gear, Badges, Journal, Wardrobe, Online, Settings
# (a tab by its id, not a count of rights: Party and Badges come with the story; win_root.c's ids, Badges 3)
BADGES_TAB = ["press_until_menu start 600", "wait 50"] + ["press_until_tab right 3 600", "wait 20"] + ["press a", "wait 40"]
WARDROBE_TAB = ["press_until_menu start 600", "wait 50"] + ["press_until_tab right wardrobe 600", "wait 20"] + ["press a", "wait 50"]
TO_SET = ["press_until_menu start 600", "wait 50"] + ["press_until_tab right settings 600", "wait 20"] + ["press a", "wait 60"]
# out of the menu with the stick held up through its close (the play-through rule: up only scrolls a page's rows
# and does nothing on the tabs), control back with it still held
# (B until the menu is gone: a row on the Labs page is a level deeper than its own tab's, and three B's left
# r49's Play as runs on the Settings grid)
CLOSE_THROUGH = ["through stick 0 100", "press_until_control b 600", "wait 30", "expect control 150", "release",
                 "wait 30"]
CLOSE = ["press_until_control b 600", "wait 30"]
# the battle's menus are moved by the stick held 3 frames (the D-pad works too since 0.6.0: input_parity_battle_menus)
RING_RIGHT = ["stick 127 0 3", "wait 20"]
LIST_DOWN = ["stick 0 -127 3", "wait 15"]
# the Badges page's own Loadouts button (badge_loadouts_aurora.c): up from All Badges puts the hand on it, A opens
# its page (X is its shortcut: badge_loadouts_shortcut keeps that one); back from the page the hand stays on the
# button, and down is All Badges again
LOADOUTS_BUTTON = ["press up", "wait 15", "press a", "wait 30"]
# the badge builder's page from the Badges page: the Loadouts button (its loadouts page), up once (wraps to the
# last row, the builder's), A
BUILDER_PAGE = ["press_until_menu start 600", "wait 50"] + ["press_until_tab right 3 600", "wait 20"] \
    + ["press a", "wait 40"] + LOADOUTS_BUTTON + ["press up", "wait 15", "press a", "wait 40"]
PRE = ["wait_seq 2 3000", "press_until_control b 3000", "wait 120"]
# (the hand-played fights' foes: hei's table entry 26, "hei13パタクリ", Paragoombas alone in every formation.
# r55: hei_01's own fight and entry 4 hold a Spiky Goomba, whom no Jump or Headbonk ever hurts, so tapping A
# through the fight never ended it)
HANDS_BATTLE = "battle 26"
FIELD_MOVES = ["shot stand", "hold right 30", "shot walk", "stick 127 0 30", "shot run", "press a", "wait 14",
               "shot jump", "wait 40", "press b", "wait 12", "shot hammer", "wait 50",
               # (a jump with the stick held through its landing: control back without letting go)
               "stick -127 0 10", "through", "press a", "wait 40", "expect control 90", "release", "wait 20"]
BATTLE_END = ["stick 0 -100 4", "through", "wait 30", "expect control 900", "release", "wait 30"]
# (a fight played by hand: no auto battler, the action commands timed by $TTYD_P1_PRESS; the proof)
HANDS_ENV = {"TTYD_AUTO_BATTLE": None, "TTYD_AUTO_BATTLE_TURNS": None, "TTYD_P1_PRESS": "a@ac", "TTYD_GOD": 1}
TIMED_A = r"^\[input\] frame \d+: controller 1 a on its action command"
# Mario's Jump by the player's presses: A on the ring's Jump, A on the list's Jump, A on the target (the
# playas_look_*_battle_basic order); the action command's A is $TTYD_P1_PRESS's
JUMP_BY_HAND = ["shot ring", "press a", "wait 30", "shot jump_list", "press a", "wait 30", "shot jump_target",
                "press a", "wait 20"]
# the rest of the fight by A alone, as a player taps through it (every foe at 1 HP: each Jump or the partner's
# first move ends one; the level-up and the win's texts closed by the same A), until Mario has control
FIGHT_OUT = ["press_until_control a 6000", "wait 30"]
# the mouse alone (input parity): the Start menu by a right click, tabs, rows and hints clicked where they are drawn
# (flows_pc.c's targets: tab:N, row:NAME the Settings rows, wrow:NAME the Wardrobe's, prow:NAME the open Badges
# loadouts or builder page's, btn:loadouts the Badges page's Loadouts button); a click on a row picks it, a second is its A;
# right clicks are B until no menu is up
def click(what, n=1, wait=20):
    return [f"dev click {what}", f"dev wait {wait}"] * n


# the Super Paper Mario Link form scrolls (11 rows, two-line names in some languages): its last row chosen by name (a
# click on a row the cursor isn't on picks it, scrolled to as a player does) and shot, so every row is seen
def SPM_FORM_END(shot):
    return click("row:Choose_an_RVZ_or_WIA_file...", 1, 30) + [f"shot {shot}"]


# (asked three more times while no menu is up, as the key and touch rows do: on hei_01 Mario is still hurt and
# landing at frame ~865, so one retry came too early and the Start menu never opened: r49_labsb2, b5_parity)
MOUSE_START = ["dev click 0.5 0.62 right", "dev wait 30"] \
    + ["dev ifnot menu then click 0.5 0.62 right", "dev wait 30"] * 3 + ["dev until menu 120", "dev wait 20"]
MOUSE_CLOSE = ["dev click 0.5 0.5 right", "dev wait 30"] * 3 \
    + ["dev ifnot menu closed then click 0.5 0.5 right", "dev wait 30", "dev expect menu closed"]
BADGES_TAB_ID, WARDROBE_TAB_ID = 3, 6  # (win_root's tab ids: the game's four, then the port's: pause_settings.h)


# (a hand-played fight's run that ends inside the fight, its foes left standing so the move is seen)
IN_BATTLE = "ends in the fight (foes left standing so the move is seen); the menu's close before it is held through"


def esc(s):
    return re.escape(s).replace("\\ ", " ")


def pm64_field_lines():
    with open(os.path.join(ROOT, "tests", "port", "input", "pm64_field.txt"), encoding="utf-8") as f:
        lines = [ln.split("#")[0].strip() for ln in f]
    lines = [ln for ln in lines if ln and ln != "end"]
    # (its last steps open the Party tab: closed here with the stick held through)
    return lines + ["wait 20"] + CLOSE_THROUGH


LABS = [
    {
        "id": "char_packs", "row": "Games and mods/Mods/Use a character pack", "label": "Use a character pack",
        # (the row shows the pack's own name: r55 read "Mario (1)", the pick's name swapped back)
        "presses": ["right"], "set": r"Cut-out \(1\)",
        "env": {"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_LUIGI_TRACE": "1",
                "TTYD_EXIT_FRAMES": 6000},
        "user_files": ["examples/character_packs/cutout>mods/cutout"],
        "off_user_files": ["examples/character_packs/cutout>mods/cutout",
                           "tests/port/charpack/choose_cutout.txt>character_pack.txt"],
        "settings": {}, "on_settings": {},
        # (the template pack has its own front moves only (16 of 196): its look is seen facing the camera, standing,
        # walking, running and jumping; from behind and with the hammer it is Mario's, its base's, by design. r55's
        # clip began from behind and hammered: only Mario was seen)
        "play": ["stick 0 -127 6", "wait 30", "shot stand", "hold right 30", "shot walk", "stick 127 0 30",
                 "shot run", "press a", "wait 14", "shot jump", "wait 40", "stick 0 -127 10", "through", "press a",
                 "wait 40", "expect control 90", "release", "wait 20", "shot front"],
        "must": [r"^\[charpack\] example\.cutout \(cutout, [^)]*\) loaded: plays as mario",
                 r"^\[play-as\] field: Mario \S+ 7 ", r"^\[play-as\] field: Mario M_R_1 7 M_R_1$"],
        "off_must_not": [r"^\[play-as\] field: Mario \S+ 7 "],
        "row_play": ["stick 0 -127 40", "wait 10", "shot front_walk", "stick 127 0 30", "shot run_side",
                     "wait 20"],
        "screens": None, "timeout": 500, "carry": ["charpack_builtins", "charpack_template"],
        "what": "a character pack from the mods folder picked as the Play as look",
    },
    {
        "id": "wardrobe_looks", "row": None,
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
                "TTYD_BADGES": "0xF0,0xF7", "TTYD_EXIT_FRAMES": 9000},
        "settings": {"badge_loadouts": 1}, "on_settings": {},
        # the Wardrobe: Save this look (six downs), A; Cap and shirt changed; Look worn back
        "play": WARDROBE_TAB + ["press down", "wait 10"] * 6 + ["press a", "wait 30", "shot saved"]
        + ["press up", "wait 10"] * 5 + ["press right", "wait 30", "shot changed"]
        + ["press down", "wait 10"] * 4 + ["press right", "wait 30", "shot worn"] + CLOSE_THROUGH
        # the Badges page: its Loadouts button, Store worn; back, down to All Badges, a badge off; back, the button
        # again, Wear
        + BADGES_TAB + LOADOUTS_BUTTON
        + ["shot loadouts", "press down", "wait 10", "press down", "wait 10", "press a", "wait 20", "shot stored",
           "press b", "wait 60", "press down", "wait 15", "press a", "wait 30", "press a", "wait 30", "press b",
           "wait 30"] + LOADOUTS_BUTTON
        + ["press down", "wait 10", "press a", "wait 20", "shot loadout_worn", "press b", "wait 30"] + CLOSE_THROUGH
        # a costume unlocked in play: its notice
        + ["flag 4488", "wait 40", "shot costume_notice", "wait 120"],
        "must": [r"\[wardrobe\] look 1 saved: Look 1 \(pick 0, costume 0\)", r"\[wardrobe\] look 1 worn: Look 1$",
                 r"\[gameplus\] loadout 1 stored: [1-9]\d* badges",
                 r"\[gameplus\] loadout 1 worn from the Badges page: ([1-9]\d*) of \1 badges",
                 r"^\[costume\] unlocked: Koopa shell$"],
        "off_play": WARDROBE_TAB + ["shot wardrobe"] + CLOSE_THROUGH + BADGES_TAB
        + ["press x", "wait 30", "shot badges_x"] + CLOSE_THROUGH + ["flag 4488", "wait 40", "shot no_notice", "wait 60"],
        "off_must_not": [r"\[wardrobe\] look \d+ (saved|worn)", r"\[gameplus\] loadout \d+ (stored|worn)",
                         r"^\[costume\] unlocked"],
        "screens": lambda L: WARDROBE_TAB + ["press down", "wait 10"] * 6 + [f"shot {L}_wardrobe_looks"] + CLOSE
        + BADGES_TAB + [f"shot {L}_badges_button", "press up", "wait 15", f"shot {L}_button_chosen", "press a",
                        "wait 30", f"shot {L}_loadouts"] + ["press b", "wait 30"] + CLOSE,
        "parity": True, "timeout": 900,
        # (by the mouse: the Wardrobe's Save this look, Cap and shirt's next colour and Look's next look (a row's
        # second click is its A); the Badges page's Loadouts button clicked, Store worn, Wear)
        "mouse": {
            "desc": "a look saved, changed and worn back from the Wardrobe's rows, a badge loadout stored and worn "
                    "from the Badges page's Loadouts button and page",
            "play": MOUSE_START + click(f"tab:{WARDROBE_TAB_ID}", 2, 40) + ["dev wait 20", "shot wardrobe"]
            + click("wrow:Save_this_look", 2, 30) + ["shot saved"] + click("wrow:Cap_and_shirt", 2, 30)
            + ["shot changed"] + click("wrow:Look", 2, 30) + ["shot worn"] + MOUSE_CLOSE
            + MOUSE_START + click(f"tab:{BADGES_TAB_ID}", 2, 40) + ["shot badges"] + click("btn:loadouts", 1, 40)
            + ["shot loadouts"] + click("prow:Store_worn", 2, 30)
            + ["shot stored"] + click("prow:Wear", 2, 30) + ["shot loadout_worn"] + MOUSE_CLOSE,
            "must": [r"\[wardrobe\] look 1 saved: Look 1 \(pick 0, costume 0\)", r"\[wardrobe\] look 1 worn: Look 1$",
                     r"\[gameplus\] loadout 1 stored: [1-9]\d* badges",
                     r"\[gameplus\] loadout 1 worn from the Badges page: ([1-9]\d*) of \1 badges"]},
        "carry": ["wardrobe_looks_save_wear", "badge_loadouts_page", "cosmetics_look_costume_unlock"],
        "what": "saved Wardrobe looks, badge loadouts from the Badges page, costume notices",
    },
    {
        "id": "mr_l", "row": None,
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_WARDROBE_ROW": "Looks",
                "TTYD_EXIT_FRAMES": 4000},
        "settings": {"playable_luigi": 1}, "on_settings": {},
        "play": WARDROBE_TAB + ["shot looks_row"] + ["press right", "wait 25"] * 5 + ["shot mr_l"] + CLOSE_THROUGH
        + ["stick 0 -127 30", "wait 30", "shot field"],
        "must": [r"^\[cosmetics\] look Mr\. L: "],
        "off_must_not": [r"look Mr\. L"],
        "screens": lambda L, n=5: WARDROBE_TAB + ["press right", "wait 25"] * n + [f"shot {L}_mr_l"] + CLOSE,
        # (the look stays worn between a look row's languages: from Mr. L, six rights go round Luigi's six looks
        # (Original, Mario, Wario, Waluigi, Fire Luigi, Mr. L; Gold Luigi needs the medal) back to him. g1b's
        # look_169 pressed five each time, so only English showed Mr. L)
        "again": 6,
        "play_again": WARDROBE_TAB + ["shot looks_row"] + ["press right", "wait 25"] * 6 + ["shot mr_l"]
        + CLOSE_THROUGH + ["stick 0 -127 30", "wait 30", "shot field"],
        "parity": True, "timeout": 500,
        "mouse": {
            "desc": "the Wardrobe opened by clicks, Luigi's Looks row clicked through to Mr. L, worn in the field",
            # (the clicks 250 frames apart: flows_pc.c takes a second click on the same row within 240 frames for the
            # double tap's A and drops it, so g1b's 25-frame clicks stepped Mario, Wario, Waluigi only. The game took
            # every click it was given; a player clicking a cycling row waits on each look anyway)
            "play": MOUSE_START + click(f"tab:{WARDROBE_TAB_ID}", 2, 40) + ["shot looks_row"]
            + click("wrow:Looks", 5, 250) + ["shot mr_l"] + MOUSE_CLOSE + ["stick 0 -127 30", "wait 30", "shot field"],
            "must": [r"^\[cosmetics\] look Mr\. L: "]},
        "extra": {"brothers": {
            "desc": "player 2's Luigi in the Wardrobe (Brothers mode): his heading, his Looks row stepped to Mr. L",
            "settings": {"brothers_mode": 1}, "env": {"TTYD_WARDROBE_ROW": None},
            "play": WARDROBE_TAB + ["shot wardrobe_top"] + ["press down", "wait 12"] * 12 + ["shot luigi_p2"]
            + CLOSE_THROUGH,
            "must": [], "expect": ["wardrobe_top", "luigi_p2"]}},
        "carry": ["mrl_look_field_menu", "mrl_look_brothers", "mrl_look_battle"],
        "what": "Mr. L among Luigi's Wardrobe looks",
    },
    {
        "id": "stat_caps", "row": "Adventure/Difficulty and battle rules/Stat caps", "label": "Stat caps",
        "presses": ["right", "right"], "set": r"Up to 999 \(2\)",
        "env": {"TTYD_MAP": "hei_01,w_bero", "TTYD_STORY": "25", "TTYD_PARTY": "1", "TTYD_AUTO_BATTLE": 1,
                "TTYD_GOD": 1, "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 12000},
        "settings": {}, "on_settings": {"stat_caps": 2},
        "pre": ["level 1", "maxhp 990", "maxfp 990", "maxbp 993", "starpoints 99"],
        # (off: the game's own caps, a step under them (r55: past them, its level-up had no choice to offer and the
        # fight's end stood still))
        "off_pre": ["level 1", "maxhp 195", "maxfp 195", "maxbp 96", "starpoints 99"],
        "play": ["battle", "wait_seq 4 1500", "wait 300", "shot battle", "wait_seq 2 6000"] + BATTLE_END
        + ["press_until_menu start 600", "wait 60", "shot mario_tab"] + CLOSE_THROUGH,
        "must": [r"\[stat_caps\] level 2: HP 99[05], FP 99[05], BP 99[36] \(caps 995, 995, 999\)"],
        "off_must": [r"\[stat_caps\] level 2: .*\(caps 200, 200, 99\)"],
        "off_must_not": [r"\(caps (400|995)"],
        "screens": None, "timeout": 700,
        # (the level-up earned by hand: Mario's Jump by presses, the fight tapped through, the level-up's curtain
        # by the stick (US: A alone waited for ever) and its choice taken by A as a player takes it; the new maximum seen on the Mario tab)
        "extra": {"hands": {
            "desc": "the level-up past 200/200/99 earned in a fight played by hand: Mario's Jump from the ring by "
                    "presses, the action command on time, every foe at 1 HP, the rest tapped through, the level-up's "
                    "curtain opened by the stick (US waits for it, A alone never does) and the choice taken by A; "
                    "the Mario tab shows it",
            "env": dict(HANDS_ENV),
            "play": [HANDS_BATTLE, "wait_seq 4 1500", "wait_command mario 1500", "foe_hp 1"] + JUMP_BY_HAND
            # (the curtain takes the stick only once its show has played: a push now and then until its blocks take
            # the pick, waited on as the level-up's own state, not a count of pushes, which timed out on a slower
            # build; then A on the block pointed at, and A on through to the field)
            + ["wait 60", "shot jumped", "press_until_holds a lvend 3000", "press_until_holds right lvup 1500",
               "wait 20", "shot level_up", "press a", "wait 60", "press_until_control a 3000", "wait 30"]
            + BATTLE_END
            + ["press_until_menu start 600", "wait 60", "shot mario_tab"] + CLOSE_THROUGH,
            "must": [r"\[stat_caps\] level 2: HP 99[05], FP 99[05], BP 99[36] \(caps 995, 995, 999\)", TIMED_A],
            "timeout": 800}},
        "carry": ["stat_caps_levelup_doubled"],
        "what": "level-ups past the game's own HP, FP and BP limits",
    },
    {
        # (settings merge 14: Luigi as the partner is Brothers mode's third value; from Luigi beside Mario, right)
        "id": "luigi_partner", "row": "Multiplayer/Brothers and teams/Brothers mode", "label": "Brothers mode",
        "presses": ["right"], "set": r"Luigi in the partner's place \(2\)",
        "env": {"TTYD_MAP": "hei_01,w_bero", "TTYD_STORY": "25", "TTYD_PARTY": "1,2", "TTYD_AUTO_BATTLE": 1,
                "TTYD_GOD": 1, "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 12000},
        "settings": {"brothers_mode": 1}, "on_settings": {"brothers_luigi_partner": 1},
        "play": ["shot field_luigi", "battle", "wait_seq 4 1500", "wait 300", "shot battle", "wait_seq 2 6000"]
        + BATTLE_END + ["swap", "wait 60", "shot swapped"],
        "must": [r"\[brothers\] Luigi fights in the partner's place \(partner kind \d+ stays out\)",
                 r"\[brothers\] Luigi in the battle \(unit \d+, HP \d+/10, FP", r"\[brothers\] after the battle: Luigi HP"],
        "off_must_not": [r"Luigi fights in the partner's place"],
        "screens": None, "timeout": 700, "carry": ["brothers_partner_battle", "brothers_partner_field_swap"],
        # (the player's own fight: Mario's Jump, then Luigi's turn in the partner's place, his Jump, on time)
        "extra": {"hands": {
            "desc": "a fight played by hand: Mario jumps, then Luigi, in the partner's place, takes his own turn "
                    "and jumps (the action commands on time, $TTYD_P1_PRESS)",
            "env": {"TTYD_AUTO_BATTLE": None, "TTYD_P1_PRESS": "a@ac", "TTYD_FOE_HP": 99},
            "play": ["battle", "wait_seq 4 1500", "wait_command mario 1500", "shot mario_turn", "press a", "wait 30",
                     "press a", "wait 30", "press a", "wait 60",
                     # (Luigi's own menu counts as Mario's kind: any command menu after Mario's Jump is his)
                     "wait_command any 3000", "wait 40", "shot luigi_turn", "press a",
                     "wait 30", "press a", "wait 30", "shot luigi_target", "press a", "wait 300", "shot luigi_jumped"],
            "must": [r"\[brothers\] Luigi fights in the partner's place", r"^\[brothers\] Luigi's turn: he acts"],
            "exempt": IN_BATTLE, "timeout": 500}},
        "what": "Brothers mode's Luigi in the partner's place",
    },
    {
        "id": "bros_attacks", "row": "Multiplayer/Brothers and teams/Bros. Attacks", "label": "Bros. Attacks",
        "presses": ["right"], "set": r"All at once \(2\)",
        "env": {"TTYD_MAP": "hei_01,w_bero", "TTYD_STORY": "25", "TTYD_PARTY": "1", "TTYD_AUTO_BATTLE": 1,
                "TTYD_AUTO_BATTLE_ASSIST": 0, "TTYD_GOD": 1, "TTYD_AUTO_TEXT": 1, "TTYD_BADGES": "0x118,0x118",
                # (team attacks v2: Leapfrog, the old Bounce Bros.; one player, A on Mario's beats and B
                # on Luigi's, as ta2_bros_leapfrog_pad presses them)
                "TTYD_AUTO_BROS": "leapfrog", "TTYD_P1_PRESS": "a@ac,b@ac", "TTYD_EXIT_FRAMES": 12000},
        "settings": {"brothers_mode": 1, "brothers_luigi_partner": 0, "ac_attack_assist": 0},
        "on_settings": {"bros_attacks": 2},
        # (every foe at 1 HP once the fight is up: each Leapfrog ends one. r59: four foes at 2 HP took eight of
        # Mario's turns, ~6600 frames, past the clip's 6000 and a 15.7 MB GIF)
        "play": ["battle", "wait_seq 4 1500", "until battle menu 1800", "foe_hp 1", "wait 20", "shot battle",
                 "wait 400", "shot bros", "wait_seq 2 6000"] + BATTLE_END,
        "must": [r"^\[bros\] leapfrog \((Mario|Luigi)'s turn, one player\)",
                 r"^\[bros\] beat 1: (Mario|Luigi) \w+ [12]", r"^\[bros\] hit: power [1-9]",
                 r"^\[bros\] leapfrog ends: [1-9] of [1-9] beats good"],
        "off_must_not": [r"^\[bros\] "],
        "screens": None, "lang_play": True, "timeout": 700,
        "clip_from": "@battle",  # (r55: the row and the whole fight made a 13.2 MB GIF)
        # (the player's own fight: no auto battler; the command ring (Jump, Hammer, Bros.) turned right twice, the
        # Bros. list's third, Pinwheel Line (the list: Leapfrog, Catapult, Pinwheel Line, Ember Fan, Fault Line,
        # Piggyback, Encore), on every foe at 1 HP; its timed beats' presses on time, $TTYD_P1_PRESS)
        "extra": {"hands": {
            "desc": "Pinwheel Line chosen from Mario's command ring (right twice to Bros., down twice in its list) "
                    "with the player's own presses, every foe at 1 HP, the fight won and control back",
            "env": {"TTYD_AUTO_BATTLE": None, "TTYD_AUTO_BROS": None, "TTYD_AUTO_BATTLE_ASSIST": None},
            # (the ring takes moves only once it has opened: r59 pushed right on wait_command's first frame and
            # twice more 20 frames apart, and the ring stayed on Jump (its video): 40 frames for it to open)
            "play": [HANDS_BATTLE, "wait_seq 4 1500", "wait_command mario 1500", "foe_hp 1", "wait 40", "shot ring"]
            + RING_RIGHT * 2 + ["wait 5", "shot ring_bros", "press a", "wait 30", "shot bros_list"] + LIST_DOWN * 2
            + ["shot pinwheel", "press a", "wait 30", "press a", "wait 30", "wait_battle 1200"] + FIGHT_OUT
            + BATTLE_END,
            "must": [r"^\[battle\] ring: Bros\. \(3 of \d+\)$",
                     r"^\[bros\] pinwheel \((Mario|Luigi)'s turn, one player\)",
                     r"^\[bros\] pinwheel ends: [1-9] of [1-9] beats good"]}},
        # (team attacks v2's own rows, each move by the pad, and Leapfrog by two players)
        "carry": [f"ta2_bros_{k}_pad" for k in ("leapfrog", "catapult", "pinwheel", "ember", "fault", "piggyback",
                                                "encore")] + ["ta2_bros_leapfrog_2p"],
        "what": "Bros. Attacks in a Brothers mode fight",
    },
    {
        "id": "legend_rank", "row": "Helpers/Partners and badges/Legend rank", "label": "Legend rank",
        "presses": ["right"], "set": r"\(1\)",
        "env": {"TTYD_MAP": "gor_02", "TTYD_STORY": 405, "TTYD_PARTY": "1,2", "TTYD_PARTY_RANK": 2,
                "TTYD_GSWF": "5085,1186", "TTYD_EXIT_FRAMES": 12000},
        "settings": {"skip_scenes": 1}, "on_settings": {"rules_legend_rank": 1},
        # (off by its own row, as a player turns it off: its Lab available, the setting saved Off, the still on that
        # row; a hand fix, here so the generator writes it)
        "off_by_row": {"rules_legend_rank": 0},
        # (OFF: Merlon makes no offer, so there is no choice to wait for: his lines paged by counted presses, the
        # steps the play row had before)
        "off_steps_back": True,
        # (Mario set down by Merlon's door first, in the camera's view: gor_02's own entry left him out of view and
        # every row-only clip (parity, looks) showed a bare wall and a door: J2 on r67_mpfix10)
        "pre": ["practice stat shines 6", "goto -362 0 -120", "wait 30"],
        # (Merlon is in his house: its door (gor_02's door_data_01, hit A_i01_doa01) opened by A; the walk to his
        # table goes in through it, and going in is a scene that stops the walk short (r53: Mario left at -320
        # -15, A talked to nobody): control back, then the walk to the table)
        # (his table talk is A on hit A_power_up, the table's west face: "talk to me from the other side of the
        # table!" (powerup_05) is what A on Merlon himself says. The walk goes past the table's front to its west
        # side, then right into it (gw9_lr1/lr3: up into its front or from Merlon's side, A talked to him or nobody))
        "play": ["goto -362 0 -120", "wait 30", "walk_to A_i01_doa01 stop 300", "wait 20", "press a", "wait 120",
                 "walk_to A_power_up stop 300", "wait 20", "expect control 900", "wait 30", "shot inside",
                 "walk_to -430 -150 150", "walk_to -410 -205 150", "walk_to -400 -204 60",
                 "wait 10", "hold right 12", "wait 20", "where", "press a", "wait 120",
                 # (his offer's pages counted by the choice, not by presses: Italian and Portuguese run a page longer
                 # than English, and three presses fell one short there)
                 "shot offer", "press_until_choice a 1500", "wait 60", "shot ask", "press a", "wait 120",
                 "shot list", "press a", "wait 120", "shot after"]
        + ["press_until_control b 1500", "stick 0 -100 4", "through", "wait 30", "expect control 300", "release",
           "wait 30"],
        "must": [r"^\[legend\] Merlon: offers Legend rank \(2 at Ultra to raise\)$",
                 r"^\[legend\] Merlon: partner 1 made Legend rank, max HP 40, Shine Sprites left 0$"],
        "off_must": [r"^\[legend\] Merlon: no Legend offer \(0 at Ultra to raise\)$"],
        "off_must_not": [r"offers Legend rank", r"made Legend rank"],
        "screens": None, "lang_play": True, "timeout": 900,
        # (the language rows wait for Merlon's choice instead of counting his pages: Italian and Portuguese run a
        # page longer)
        "lang_steps": (["shot offer", "press a", "wait 60", "shot ask", "press a", "wait 90", "shot list", "press a",
                        "wait 2400", "press a", "wait 120", "press a", "wait 120", "shot after"],
                       ["shot offer", "press_until_choice a 1500", "wait 60", "shot ask", "press a", "wait 120",
                        "shot list", "press a", "wait 120", "shot after"]),
        # (a Legend partner's new move by hand: Flurrie at Legend rank, Mario at 3 HP, her move list's fifth)
        "extra": {"move": {
            "desc": "Flurrie at Legend rank in a Rogueport Sewers fight: Mario jumps, then her own turn, down four "
                    "to Kiss of Life (the Legend move) and A: Mario's HP back",
            "env": {"TTYD_MAP": "tik_01", "TTYD_PARTY": "5,1,2,3,4,6,7", "TTYD_PARTY_RANK": 3, "TTYD_LEGEND_LOG": 1,
                    "TTYD_GSWF": None, "TTYD_AUTO_TEXT": 1, "TTYD_GOD": 1, "TTYD_FOE_HP": 999,
                    "TTYD_P1_PRESS": "a@ac", "TTYD_EXIT_FRAMES": 16000},
            # (Mario set down and settled before the clip starts: the goto's fall showed in its first frames)
            "pre": ["practice stat shines 6", "goto -362 0 -120", "wait 30", "until still 300"],
            "play": ["battle", "wait_seq 4 1500", "wait_command mario 1500", "press a", "wait 30", "press a",
                     "wait 30", "press a", "wait_command partner 3000", "wait 60", "shot flurrie_turn", "press a",
                     "wait 30", "shot moves"] + LIST_DOWN * 4
            # (A picks it, A on its target: the drain gives Mario the HP it takes)
            # (her line comes at Lip Lock's end, after the drain's show: Mario's next command waits for it)
            + ["shot kiss_of_life", "press a", "wait 30", "press a", "wait_command mario 4000", "shot after"],
            # (the start's line is before the row turns the setting on: the flag set, Legend counted once on)
            "must": [r"^\[legend\] partner 5: rank 2, Legend [01] \(flag 1\)",
                     r"^\[legend\] Kiss of Life: Mario regains [1-9]\d* HP$"],
            "exempt": IN_BATTLE, "timeout": 500}},
        "carry": ["legend_move_goombella", "legend_move_koops", "legend_move_bobbery", "legend_move_yoshi",
                  "legend_move_flurrie", "legend_move_vivian", "legend_move_mowz", "legend_merlon_locked",
                  "legend_old_save"],
        "what": "Merlon's Legend rank, a fourth partner rank",
    },
    {
        "id": "badge_builder", "row": "Extras/New badges and dishes/Badge builder", "label": "Badge builder",
        "presses": ["right"], "set": r"\(1\)",
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_AUTO_TEXT": "1",
                "TTYD_ITEMS": "0xF0,0x100", "TTYD_BADGE_BUILD": "$:200:10:20", "TTYD_EXIT_FRAMES": 6000},
        "settings": {}, "on_settings": {"badge_builder": 1},
        # (the row turned on; then its page from the Badges page's X page, whose last row is the builder's (up from
        # the first wraps to it): A on a toggle row only toggles it, and the Labs page has no form row under it.
        # The page: First, Second, Pay with, Combine (A twice), Combined, Split (A twice))
        "after_set": [],
        "play": BUILDER_PAGE + ["shot page"]
        + ["press down", "wait 10"] * 3 + ["press a", "wait 20", "press a", "wait 30", "shot made"]
        + ["press down", "wait 10"] * 2 + ["press a", "wait 20", "press a", "wait 30", "shot split"] + CLOSE_THROUGH,
        "must": [r"\[badgebuild\] combined 0x[0-9a-f]+ \(\d+ BP\) \+ 0x[0-9a-f]+ \(\d+ BP\): slot 0, item 0x1d0",
                 r"\[badgebuild\] split 0x1d0 \(slot 0\) back into 0x[0-9a-f]+ \+ 0x[0-9a-f]+ \(the builder\)"],
        "off_play": BADGES_TAB + ["press x", "wait 30", "shot badges_x"] + CLOSE_THROUGH,
        "off_must_not": [r"\[badgebuild\] (combined|split)"],
        "screens": lambda L: BUILDER_PAGE + [f"shot {L}_builder"] + CLOSE,
        "parity": True, "timeout": 600,
        # (by the mouse: the switch clicked on (the row opens with the cursor on it: one click is its A); the Badges
        # page's Loadouts button, the page's one row (its cursor's: one click), then Combine and Split back: a click to pick
        # the row, its A, A again to confirm)
        "mouse": {
            "desc": "the builder's switch turned on by a click, its page from the Badges page's Loadouts button, two badges "
                    "combined and split back by clicks",
            "row": "Extras/New badges and dishes/Badge builder",
            "play": MOUSE_START + click("tab:settings", 2, 40) + ["shot row"] + click("row:Fuse_badges", 1, 30)
            + ["shot row_set"] + MOUSE_CLOSE + MOUSE_START + click(f"tab:{BADGES_TAB_ID}", 2, 40)
            + click("btn:loadouts", 1, 40) + ["shot hint_page"] + click("prow:Fuse_badges", 1, 40) + ["shot page"]
            + click("prow:Combine", 3, 30) + ["shot made"] + click("prow:Split_back", 3, 30) + ["shot split"]
            + MOUSE_CLOSE,
            "must": [r"\[pause\] set Fuse badges: .*\(1\)$",
                     r"\[badgebuild\] combined 0x[0-9a-f]+ \(\d+ BP\) \+ 0x[0-9a-f]+ \(\d+ BP\): slot 0, item 0x1d0",
                     r"\[badgebuild\] split 0x1d0 \(slot 0\) back into 0x[0-9a-f]+ \+ 0x[0-9a-f]+ \(the builder\)"]},
        # (the combined badge made, worn from the Badges page and used: Power Jump in a Sewers fight's Jump list)
        "extra": {"battle": {
            "desc": "Power Jump and Charge combined on the builder's page, the combined badge worn from the Badges "
                    "page (A on the list's first), then a Rogueport Sewers fight: Mario's Jump list has Power Jump, "
                    "used with the presses on time",
            "env": {"TTYD_MAP": "tik_01", "TTYD_GOD": 1, "TTYD_P1_PRESS": "a@ac", "TTYD_FOE_HP": 99},
            "after_set": [],
            "play": BUILDER_PAGE + ["shot page"]
            + ["press down", "wait 10"] * 3 + ["press a", "wait 20", "press a", "wait 30", "shot made"] + CLOSE
            + BADGES_TAB + ["press a", "wait 30", "shot badge_list", "press a", "wait 30", "shot worn"]
            + CLOSE_THROUGH + ["battle 25", "wait_seq 4 1500", "wait_command mario 1500", "shot ring", "press a",
                               "wait 40", "shot jump_list"] + LIST_DOWN
            + ["shot power_jump", "press a", "wait 30", "press a", "wait 600", "shot after"],
            # (either order: r55 combined 0x100 + 0xf0)
            "must": [r"\[badgebuild\] combined 0x(f0|100) \(1 BP\) \+ 0x(100|f0) \(1 BP\): slot 0, item 0x1d0"],
            "exempt": IN_BATTLE, "timeout": 600}},
        "carry": ["badge_builder_battle", "badge_builder_rules", "badge_builder_vanilla"],
        "what": "combining two badges into one and splitting it back",
    },
    {
        "id": "coop_badges", "row": "Helpers/Partners and badges/Co-op players' own badges",
        "label": "Co-op players' own badges", "presses": ["right"], "set": r"\(1\)",
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "21", "TTYD_AUTO_TEXT": "1", "TTYD_SET_second_player": "1",
                "TTYD_PARTY": "1,2", "TTYD_EXIT_FRAMES": 6000},
        "settings": {}, "on_settings": {"coop_own_badges": 1},
        # (the card's buttons in a row: Character, Who's who, Emotes, Controls, Badges last; left wraps to it)
        "play": ["pad 2 start", "wait 50", "shot p2_card", "pad 2 left", "wait 25", "pad 2 a", "wait 40",
                 "shot p2_badges", "pad 2 right", "wait 40", "shot p2_set", "pad 2 b", "wait 30", "pad 2 b",
                 "wait 30", "pad 2 b", "wait 40"] + ["stick 0 -100 4", "through", "wait 30", "expect control 150",
                                                    "release", "wait 30"],
        "must": [r"\[playermenu\] player 2: opened their menu", r"\[playermenu\] player 2: badge set changed"],
        "off_play": ["pad 2 start", "wait 50", "shot p2_card", "pad 2 b", "wait 30", "pad 2 b", "wait 40"],
        "off_must": [r"\[playermenu\] player 2: opened their menu"],
        "off_must_not": [r"badge set changed"],
        "screens": lambda L: ["pad 2 start", "wait 50", f"shot {L}_p2_card", "pad 2 left", "wait 25", "pad 2 a",
                              "wait 40", f"shot {L}_p2_badges", "pad 2 b", "wait 30", "pad 2 b", "wait 30", "pad 2 b",
                              "wait 40"],
        "timeout": 500, "carry": ["coop_own_badges_card"],
        # (player 2's pick worn in a fight by the partner they play)
        "extra": {"battle": {
            "desc": "player 2 picks a stored badge set on their card, then a Petal Meadows fight: the partner player "
                    "2 plays wears it",
            # (a set to pick: the save's loadout 1, Power Jump, and a spare Power Jump in the bag that Mario doesn't
            # wear. r53: with no loadout stored, the card's right stayed on Mario's and nothing was worn)
            "env": {"TTYD_MAP": "hei_01,w_bero", "TTYD_STORY": "25", "TTYD_ITEMS": "0xF0", "TTYD_AUTO_BATTLE": 1,
                    "TTYD_GOD": 1},
            "user_files": ["tests/port/testpass/labs_b/coop_loadout/gameplus_us_file1.txt"],
            # (made here too: the catalog start dropped TTYD_ITEMS, and its save comes up in another file slot than
            # the user file's, so must64 B_p4 had no set to pick: two Power Jumps given, one worn, loadout 1 stored)
            "play": ["give 0xF0", "give 0xF0", "practice wear 0xF0", "loadout_store 1", "wait 10",
                     "pad 2 start", "wait 50", "pad 2 left", "wait 25", "pad 2 a", "wait 40", "pad 2 right",
                     "wait 40", "shot p2_set", "pad 2 b", "wait 30", "pad 2 b", "wait 30", "pad 2 b", "wait 40",
                     "battle", "wait_seq 4 1500", "wait 300", "shot battle", "wait_seq 2 6000"] + BATTLE_END,
            "must": [r"\[playermenu\] player 2: badge set changed",
                     r"\[gameplus\] partner \d+ wears player 2's badges: loadout \d+, [1-9]\d* badges"],
            "timeout": 900}},
        "what": "co-op players 2 to 4 each with badges of their own",
    },
    {
        # (settings merge 3: one Paper Mario 64 bosses choice; 11-27: Rogueport or their chapters, never both:
        # from In Rogueport, right)
        "id": "pm64_bosses", "row": "Games and mods/Paper Mario 64: bosses and world/Paper Mario 64 bosses",
        "label": "Paper Mario 64 bosses", "presses": ["right"], "set": r"In their chapters \(3\)",
        "env": {"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": 1, "TTYD_MAP": "hei_00", "TTYD_STORY": 405,
                "TTYD_PARTY": "1", "TTYD_AUTO_BATTLE": 1, "TTYD_AUTO_BATTLE_TURNS": 200, "TTYD_AUTO_TEXT": 1,
                "TTYD_AUTO_TEXT_DELAY": 120, "TTYD_GOD": 1, "TTYD_EXIT_FRAMES": 40000},
        "settings": {"pm64_partners": 1, "pm64_join": 1, "pm64_bosses": 1, "pm64_boss_places": 0},
        "on_settings": {"pm64_boss_places": 1},
        "play": ["goto -120 25 20", "wait 30", "shot before", "walk_to -120 -80 600", "wait_seq 2 20000", "wait 600",
                 "shot after"] + BATTLE_END,
        "must": [r"\[pm64\] story boss: Jr\. Troopa waits in hei_00",
                 r"\[pm64\] story boss: Jr\. Troopa met \(bump\) in hei_00: an ordinary battle on its NPC",
                 r"\[pm64\] story boss: Jr\. Troopa beaten in its chapter \(hei_00\): a Shine Sprite"],
        "off_play": ["goto -120 25 20", "wait 30", "shot before", "walk_to -120 -80 300", "wait 60", "shot after"],
        "off_must_not": [r"Jr\. Troopa waits in hei_00", r"beaten in its chapter"],
        "screens": None, "lang_play": True, "timeout": 2600,
        # (In Rogueport saved: one click steps forward to In their chapters)
        "clicks": 1,
        "carry": ["pm64_chapter_places_chapters", "pm64_chapter_places_rogueport"],
        # (the boss fight by hand: walked into, Mario's Jump by presses, the fight tapped through to the win)
        "extra": {"hands": {
            "desc": "Jr. Troopa in hei_00 walked into and fought by hand: Mario's Jump from the ring by presses, the "
                    "action command on time, Jr. Troopa at 1 HP, the fight and its texts tapped through: a Shine "
                    "Sprite, control back",
            "env": dict(HANDS_ENV),
            # (walked into by the stick for a while, not walk_to: in hand-played runs a battle's frames aren't counted,
            # so a walk_to that a fight cut short waited on through Mario's own turn for ever (r55))
            "play": ["goto -120 25 20", "wait 30", "shot before", "stick 0 127 120", "wait_seq 4 3000",
                     "wait_command mario 3000", "foe_hp 1"] + JUMP_BY_HAND
            + ["wait 60", "shot jumped"] + FIGHT_OUT + ["wait_seq 2 20000", "wait 120", "shot after"] + BATTLE_END,
            "must": [r"\[pm64\] story boss: Jr\. Troopa met \(bump\) in hei_00: an ordinary battle on its NPC",
                     r"\[pm64\] story boss: Jr\. Troopa beaten in its chapter \(hei_00\): a Shine Sprite", TIMED_A],
            "timeout": 1600}},
        "what": "Paper Mario 64's bosses in their own chapters",
    },
    {
        "id": "pm64_paper_look", "row": "Games and mods/Paper Mario 64: link and partners/Paper Mario 64 paper partners",
        "label": "Paper Mario 64 paper partners", "presses": ["right"], "set": r"\(1\)",
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": 405, "TTYD_PARTY": "1,2,3,4,5,6,7",
                "TTYD_PM64_ROM": "{pm64rom}", "TTYD_WHEEL_TEST": "9,90", "TTYD_EXIT_FRAMES": 6000},
        "settings": {"pm64_join": 0, "pm64_partners": 1, "pm64_met_all": 1, "paper_shadows": 1},
        "on_settings": {"pm64_paper_look": 1},
        # (Goombario out from the Partner wheel at the start: TTYD_WHEEL_TEST, the wheel's own pick)
        "play": pm64_field_lines(),
        "must": [r"\[pm64\] Goombario in 1's place", r"\[pm64\] paper look: a partner drawn as a paper cut-out"],
        "off_must_not": [r"paper look: a partner drawn"],
        "screens": None, "lang_play": True, "timeout": 600,
        "carry": ["pm64_paper_look_field", "pm64_paper_look_battle"],
        "what": "Paper Mario 64's partners drawn as paper cut-outs",
    },
    {
        "id": "pm64_save", "row": "Games and mods/Your games/Your Paper Mario save", "label": None,
        "presses": [], "set": None,
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": 405, "TTYD_ACHIEVEMENT_FILE": "1", "TTYD_EXIT_FRAMES": 5000},
        "settings": {"achievements": 1}, "on_settings": {},
        "user_gen": [{"script": "tools/port/gen_pm64_test_save.py", "args": ["--order", "z64", "--kind", "fla"],
                      "dest": "pm64/test.fla"}],
        # (the form's rows on its page: the cursor on Your Paper Mario save (its section's name is a heading); two
        # downs past Choose... to the file found in the user folder: A checks it)
        "after_set": ["press a", "wait 40", "shot form", "press down", "wait 15", "press down", "wait 15",
                      "shot form_file", "press a", "wait 60", "shot checked", "press b", "wait 30"],
        "play": ["shot field"],
        # (by the mouse: the file's row by its name (a found file's row is named by it), a click to pick it, its A)
        "mouse_after": click("row:test.fla", 2, 40) + ["shot checked"],
        "must": [r"^\[pm64\] save: a Paper Mario save found \(3 save blocks, 131072 bytes\)",
                 r"^\[achievement\] Star Rod Veteran( \(already done\))?$"],
        "off_must_not": [r"^\[achievement\] Star Rod Veteran", r"^\[pm64\] save: a Paper Mario save found"],
        "screens": lambda L: TO_SET + ["press a", "wait 40", f"shot {L}_form"] + ["press b", "wait 30"] + CLOSE,
        "timeout": 400, "carry": ["pm64_save_found_fla", "pm64_save_found_srm", "pm64_save_none"],
        "what": "the Star Rod Veteran plaque from a Paper Mario 64 save",
    },
    {
        # Star Haven: entered by its signboard in the plaza's Star Haven corner (gor_01, 270 0 405), read from its
        # front (the camera's side, facing up the screen: r53 stood behind it at 372 and A read nothing), walked
        # into: a signboard is read by A while Mario's front touches it (MOBJ_HIT_FRONT_ACTION; r55 stood 35 short
        # at 440 and A only jumped), "Go there";
        # the arrival scene's three messages (two presses of A each: the typing, then the close); the partners
        # waiting; Jr. Troopa in the back row as a memory (the row turned on by the player)
        # (11-27: Star Haven is the refight hall, no value of Paper Mario 64 bosses: Jr. Troopa waits there once
        # beaten (GSW 2024 b0); the row is set from In Rogueport to In their chapters, right)
        "id": "pm64_integration", "row": "Games and mods/Paper Mario 64: bosses and world/Paper Mario 64 bosses",
        "label": "Paper Mario 64 bosses", "presses": ["right"], "set": r"In their chapters \(3\)",
        "env": {"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": 1, "TTYD_MAP": "gor_01", "TTYD_STORY": 405,
                "TTYD_PARTY": "1,2,3,4,5,6,7", "TTYD_EXIT_FRAMES": 9000, "TTYD_GSW": "2024:1"},
        "settings": {"pm64_partners": 1, "pm64_join": 0, "pm64_met_all": 1, "pm64_badges": 1, "pm64_bosses": 1,
                     "pm64_story_bosses": 1, "pm64_boss_places": 0},
        "on_settings": {"pm64_boss_places": 1},
        # (down the plaza's gold pipe: set on its top, the stick down; the arrival scene's first message waited for)
        "play": ["goto 350 60 410", "wait 40", "shot pipe", "hold down 40", "wait_map tik_hv 900",
                 "until message waiting 900", "wait 20", "shot arrive_0"]
        # (A until Mario has the controls again: three fixed pairs of presses left the last message open when the
        # first pair came before the window (r71_labsb1: Mario stuck under "Talk to any of us...", control 0))
        + ["press_until_control a 1800", "wait 60", "shot room", "hold left 60", "wait 30",
                                                             "shot back_row"],
        "must": [r"^\[pm64\] haven pipe: placed at \(350, -?\d+, 410\) in gor_01, gold", r"^\[pm64\] haven: the arrival scene$",
                 r"^\[pm64\] haven: the arrival scene is over$", r"^\[pm64\] haven: [1-8] partners waiting$",
                 r"\[pm64\] story boss: Jr\. Troopa waits in tik_hv at -360 -?\d+ -300 \(Star Haven"],
        "off_play": ["goto 270 0 460", "wait 60", "stick 0 127 40", "wait 10", "press a", "wait 90", "shot corner",
                     "press_until_control b 600", "wait 30"],
        "off_must_not": [r"\[pm64\] haven: ", r"waits in tik_hv"],
        "screens": None, "lang_play": True, "timeout": 900,
        # (a partner who waits there, talked to by the player's presses: Come along)
        "extra": {"talk": {
            "desc": "in Star Haven after the arrival scene: Mario walks to the first partner waiting (Goombario), "
                    "talks to him by A, picks Come along, and Goombario comes out in Goombella's place",
            # (the setting left off as saved, so the row's press turns it on: r59 saved it on and the press
            # turned it off. Goombario waits at the ring's west end (-205, -250); walked straight from the east
            # door, Mario stuck on the ring between two partners (r59: at 160, -132). Round the ring's front
            # instead (its front partners at z -63), west past it, then in to him from outside, clear of the
            # board at (-330, -150))
            "env": {"TTYD_PARTY": "2,1,3,4,5,6,7"},
            "after_set": [],
            "play": ["goto 350 60 410", "wait 40", "hold down 40", "wait_map tik_hv 900",
                     "until message waiting 900"]
            + ["press_until_control a 1800"]  # (the arrival scene through: fixed presses left its last one open)
            + ["wait 60", "walk_to 250 0 600", "walk_to -250 0 900", "walk_to -275 -110 600",
               "walk_to npc pc_hv_1 600", "wait 20", "shot beside", "press a", "wait 60", "shot talk",
               "press a", "wait 30", "press a", "wait 40", "shot chosen", "press a", "wait 15", "press a", "wait 60",
               "press_until_control b 600", "shot after"],
            "must": [r"^\[pm64\] haven pipe: placed at \(350, -?\d+, 410\) in gor_01, gold", r"^\[pm64\] haven: pc_hv_1 comes along$",
                     r"\[pm64\] Goombario in 1's place"]}},
        "carry": ["pm64int_haven", "pm64int_haven_bosses", "pm64int_haven_talk"],
        "what": "Star Haven: the Paper Mario 64 partners' room and its bosses as memories",
    },
    {
        # Team attacks v2's duo moves with a job each: the Lab's own switch (kPlay, no row of its own: last in
        # General > More, settings_layout.cpp switchAt), a Petal Meadows fight with Bobbery, his Blast Bounce
        # chosen by the auto battler (one player: A on Mario's cues, B on the partner's), its job logged as it
        # starts; then every foe at 1 HP and the fight won
        "id": "team_attacks", "row": "General/More/Duo moves with a job each",
        "label": "Duo moves with a job each", "presses": ["right"], "set": r"\(1\)", "off_row_in_place": True,
        "env": {"TTYD_MAP": "hei_01", "TTYD_STORY": 70, "TTYD_PARTY": "3", "TTYD_PARTY_RANK": "0",
                "TTYD_AUTO_BATTLE": 1, "TTYD_AUTO_BATTLE_ASSIST": 0, "TTYD_GOD": 1, "TTYD_AUTO_TEXT": 1,
                "TTYD_BADGES": "0x118,0x118", "TTYD_FOE_HP": 20, "TTYD_AUTO_DUO": "blast_bounce",
                "TTYD_P1_PRESS": "a+mash@acstart+90,b+mash@acbstart+90", "TTYD_EXIT_FRAMES": 13000},
        "settings": {"duo_moves": 2, "ac_attack_assist": 0}, "on_settings": {"lab_team_attacks": 1},
        # (the fight's end: up to 9000 frames; off, the auto battler took 8 turns to the on row's 4 and won at frame
        # 7300, the win's show past the old 6000: gw12_ss)
        "play": ["battle 0", "wait_seq 4 1200", "wait_command any 1500", "shot battle", "wait_duo 1 3000",
                 "wait 30", "shot duo", "foe_hp 1", "wait_seq 2 9000"] + BATTLE_END,
        "must": [r"^\[duo\] role blast_bounce: 0x[0-9a-f]+", r"^\[duo\] blast_bounce \(",
                 r"^\[duo\] half 1 hits: power [1-9]"],
        # (off: the duo move still plays, the game's own way: no job)
        "off_must_not": [r"^\[duo\] role "],
        "screens": None, "lang_play": True, "timeout": 1100, "clip_from": "@battle",
        "carry": ["ta2_duo_" + k for k in ("blast_bounce", "bonk_barrage", "cloud_crush", "dizzy_smash",
                                           "flutter_drop", "gale_crush", "inferno_smash", "mega_blast",
                                           "shade_smash", "shell_quake", "shell_stomp", "slap_smash", "twin_bonk",
                                           "yoshi_rush")],
        "what": "duo moves with a job each (team attacks v2)",
    },
    {
        # the badge folder's stall in Rogueport's plaza: its switch (kPlay, General > More), the folder talked to,
        # "Fold two badges into one", the builder's page titled as the stall, Power Jump + Charge folded (the
        # builder's page is badge_builder's: both Labs on, as a player who turns the stall on has the builder)
        "id": "badge_stall", "labs": "badge_stall,badge_builder", "row": "Extras/New badges and dishes/The badge folder's stall",
        "label": "The badge folder's stall", "presses": ["right"], "set": r"\(1\)",
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_ITEMS": "0xF0,0x100",
                "TTYD_BADGE_BUILD": "$:200:10:20", "TTYD_EXIT_FRAMES": 8000},
        "settings": {"badge_builder": 1, "pc_badges": 1}, "on_settings": {"lab_badge_stall": 1}, "off_row_shown": True,
        "play": ["walk_to npc pc_merchant 600", "wait 30", "press a", "wait 80", "shot talk",
                 # (the talk's pages until the choice: fr's intro runs a page longer, and two fixed presses left
                 # the choice unpicked, lgb_badge_stall_lang_fr ti5_migsample3)
                 "press_until_choice a 900", "wait 30", "shot choice", "press down", "wait 30", "press a",
                 # (the folder's answer runs a page or two before the Badges page opens: A until it is up)
                 "wait 80", "press_until_menu a 900", "wait 140", "shot stall_page"] + ["press down", "wait 30"] * 3
        + ["press a", "wait 40", "press a", "wait 60", "shot folded"] + CLOSE_THROUGH,
        "must": [r"\[battlex\] badge merchant in gor_01: \d+ badges",
                 r"\[badges\] stall: fold asked \(the Badges page next\)",
                 r"\[badges\] stall: the builder opened at the stall",
                 r"\[badgebuild\] combined 0x[0-9a-f]+ \(\d+ BP\) \+ 0x[0-9a-f]+ \(\d+ BP\): slot 0, item 0x1d0"],
        "off_play": ["walk_to npc pc_merchant 600", "wait 30", "press a", "wait 120", "shot talk",
                     "press_until_control b 900", "wait 30"],
        "off_must_not": [r"\[badges\] stall:"],
        "screens": None, "lang_play": True, "timeout": 800,
        "carry": ["bv2_stall_" + k for k in ("pad", "key", "mouse", "touch")],
        "what": "the badge folder's stall: two badges folded into one in Rogueport's plaza",
    },
    {
        # Partners around the world (#82): its switch, the row itself (both "Paper Mario 64
        # partners around the world": $TTYD_PAUSE_ROW finds the switch, just before the row), then Goombario,
        # not in the party, waiting in Petal Meadows' low meadow (hei_00, -200 25 20): walked up to, talked to by A,
        # Come along, and he joins
        # (settings merge 3: around the world comes with Paper Mario 64 partners' every value: All from the
        # start, picked again)
        "id": "pm64_npcs", "row": "Games and mods/Paper Mario 64: link and partners/Paper Mario 64 partners",
        "label": "Paper Mario 64 partners", "presses": ["left", "right"], "set": r"All from the start \(3\)",
        "env": {"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": 1, "TTYD_MAP": "nok_00", "TTYD_STORY": 405,
                "TTYD_PARTY": "2,1,3,4,5,6,7", "TTYD_EXIT_FRAMES": 6000},
        "settings": {"pm64_join": 0, "pm64_partners": 1, "pm64_met_all": 1}, "on_settings": {"pm64_npcs": 1}, "carry_on_settings": True,
        "play": ["goto -380 0 200", "wait 60", "shot room", "walk_to npc pc_pm64_np1 600", "wait 20",
                 "stick -127 0 4", "wait 20", "press a", "wait 20", "until message typed 600", "shot talk", "press a",
                 "wait 15", "press a", "wait 50", "press a", "wait 20", "until message typed 600", "shot ask", "press a",
                 "wait 20", "until message typed 600", "shot chosen", "press a",
                 "wait 15", "press a", "wait 120", "press_until_control b 600", "shot after"],
        # (his name as the game's language has it: クリオ in Japanese; must64 B_p1's lang_ja played through under it)
        "must": [r"\[pm64\] npcs: (Goombario|クリオ) waits in nok_00", r"\[pm64\] npcs: talking to (Goombario|クリオ)",
                 r"\[pm64\] npcs: (Goombario|クリオ) comes along",
                 r"\[pm64\] npcs: (Goombario|クリオ) leaves nok_00 \(in the party now\)"],
        "off_play": ["goto -380 0 200", "wait 200", "shot room"],
        "off_must_not": [r"\[pm64\] npcs: Goombario waits"],
        "screens": None, "lang_play": True, "timeout": 700,
        "carry": ["pm64_npcs_" + k for k in ("goombario", "kooper", "bombette", "parakarry", "watt", "sushie",
                                             "lakilester", "bow", "story_safe", "lab_off")],
        "what": "Paper Mario 64 partners not in the party waiting in places that suit them",
    },
    {
        # your own Super Paper Mario linked (its music): the Super Paper Mario page's Link row, its form opened
        # by A (the found disc or folder listed; $TTYD_SPM_SOURCE points at the tester's own, skipped without it)
        "id": "spm_link", "row": "Games and mods/Your games/Link Super Paper Mario", "label": None,
        "presses": [], "set": None,
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_SPM_SOURCE": "{spmdisc}", "TTYD_EXIT_FRAMES": 4000},
        "settings": {}, "on_settings": {},
        "after_set": ["press a", "wait 60", "shot form", "press b", "wait 30"],
        "play": ["shot field"],
        "must": [r"^\[spm\] TTYD_SPM_SOURCE: linked$", r"^\[spm\] linked: "],
        "off_must_not": [r"^\[spm\] Super Paper Mario music: on"],
        "screens": lambda L: TO_SET + ["press a", "wait 60", f"shot {L}_form", "press b", "wait 30"] + CLOSE,
        # (by the mouse: the Link row clicked, the cursor on it, so one click is its A: its form opened)
        "clicks": 1, "mouse_after": ["dev wait 60", "shot form"],
        "timeout": 400, "carry": ["spm_link_menu_synthetic"],
        "off_row_in_place": True,  # (graduated: TTYD_LABS=none still lists it in General's Things to try)
        # (the Your games page opens in place: the row is a heading, not a click target, and the cursor is already
        # on Your Super Paper Mario; lgb_spm_link_parity_mouse: "click row:Link_Super_Paper_Mario: not on the screen")
        "parity_steps": {"mouse": (["shot row", "dev click row:Link_Super_Paper_Mario", "dev wait 250", "shot row_set"],
                                   ["shot row", "dev wait 30", "shot row_set"])},
        "what": "your own Super Paper Mario linked for its music",
    },
] + [
    # Super Paper Mario's Pixls (the tester's own disc, $PAPERCUT_SPM_DISC; skipped without it): the Link
    # page's form (A on its row) and its own row there, picked by name (flows' row:NAME: the form's rows move with
    # what is linked, so a count of downs would guess), stepped once to its first choice, the menu closed with the
    # stick held through; then the field (or a fight) as it. Pixls' switches (kOptIn, last on the Super Paper
    # Mario page) are turned on by $TTYD_SET_lab_<id> in the play run; the row's own step is the player's.
    {
        "id": i, "labs": "spm_link," + i, "row": "Games and mods/Your games/Link Super Paper Mario",
        "label": None, "presses": [], "set": None,
        "env": dict({"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": party,
                     "TTYD_SPM_SOURCE": "{spmdisc}", "TTYD_EXIT_FRAMES": 7000},
                    **{f"TTYD_SET_lab_{i}": 1}, **extra_env),
        "settings": dict(settings), "on_settings": {},
        "after_set": ["press a", "wait 60", "shot form"] + SPM_FORM_END("form_end")
        + click(f"row:{rowname.replace(' ', '_')}", 2, 30) + ["wait 30", "shot picked"],
        "play": play_,
        "must": [rf"^\[spm\] {logname}: \S.* \(the Start menu\)$"] + must,
        "off_must_not": [rf"^\[spm\] {logname}: "] + off_not,
        # (its look rows: the Link form, with this Lab's row in it, in each language (the row's words are Paper
        # Cut's), then once the Pixl picked and played; by the mouse: the Link row clicked (the cursor on it: one
        # click is its A), the form's row picked by name, the pick's log line checked. The form scrolls: its last
        # row shot too, so every row is seen, J1 B_p2)
        "screens": lambda L: TO_SET + ["press a", "wait 60", f"shot {L}_form"] + SPM_FORM_END(f"{L}_form_end")
        + ["press b", "wait 30"] + CLOSE,
        "look_play": True,
        "look_play_steps": TO_SET + ["press a", "wait 60"] + click(f"row:{rowname.replace(' ', '_')}", 2, 30)
        + ["wait 30", "shot picked"] + CLOSE_THROUGH + play_,
        # (the key and touch runs play it after the close too, by that device: their checks are the play run's,
        # the Pixl's fight included; the mouse has no walk or fight of its own, so its run checks the pick)
        "row_play": play_,
        "mouse_must": [rf"^\[spm\] {logname}: \S.* \(the Start menu\)$"],
        "clicks": 1,
        "mouse_after":["dev wait 30", "shot form"] + click(f"row:{rowname.replace(' ', '_')}", 2, 30)
        + ["dev wait 30", "shot picked"],
        "timeout": 900, "carry": carry_,
        "what": what,
        # (graduated: TTYD_LABS=none still lists Link Super Paper Mario in General's Things to try)
        "off_row_in_place": True,
        # (the Pixls parity rows open Link Super Paper Mario as it opens now, in place on Your games: no second A
        # by the keys or the touch controls, no click on its row by the mouse. pixl_partners' key run went on to
        # the form's rows with that A and never reached its file row: ti9wG2_c1)
        "parity_steps": {} if i not in ("spm_pixls", "spm_pixl_partners") else {
            # (nor a walk to the disc file row: its A opens the system's file picker)
            "key": (["shot row_set", "dev key a 4", "dev wait 4", "dev wait 60", "shot form",
                     "dev mash key down row=Choose_an_RVZ_or_WIA_file... 600",
                     "dev expect row=Choose_an_RVZ_or_WIA_file...", "dev key a 4", "dev wait 4", "dev wait 30",
                     "shot form_end"],
                    ["shot row_set", "dev wait 20", "shot form", "shot form_end"]),
            # (the touch run keeps its second A: since the 13-tab book a phone's Link Super Paper Mario shows its
            # rows on the right page only once A goes to them; without it the finger found the file row in Link
            # your games instead and the Pixl's row was never on the screen, tg1124_r1)
            "mouse": (["shot row", "dev click row:Link_Super_Paper_Mario", "dev wait 250", "shot row_set"],
                      ["shot row", "dev wait 30", "shot row_set"])},
    }
    for i, party, settings, extra_env, rowname, logname, play_, must, off_not, carry_, what in (
        ("spm_pixls", "1", {}, {}, "Following Pixl", "Following Pixl", ["hold right 60", "wait 30", "shot field"],
         [r"^\[spm\] Pixl \S+: follows Mario in hei_00"], [r"^\[spm\] Pixl \S+: follows"],
         ["spm_pixl_tippi_real",
          "spm_pixl_tippi_tattle_real"], "a Super Paper Mario Pixl beside Mario"),
        ("spm_pixl_partners", "1,2,3,4,5,6,7", {"pm64_partners": 0},
         {"TTYD_AUTO_BATTLE": 1, "TTYD_AUTO_TEXT": 1, "TTYD_GOD": 1}, "Pixl in battle", "Pixl in battle",
         # (hei_00 has no enemy NPC: a bare "battle" ended the run (exit 6, Pixl v2's pv2_r12); entry 26 given to the
         # nearest NPC, as the picks' hand-played fights on hei_00)
         [HANDS_BATTLE, "wait_seq 4 1500", "until battle menu 1800", "wait 60", "shot battle", "foe_hp 1",
          "wait_seq 2 6000"] + BATTLE_END,
         [r"^\[spm\] Pixl \S+: in battle in partner \d+'s place"], [r"in battle in partner \d+'s place"],
         ["spm_pixl_battle_" + k + "_real" for k in ("barry", "boomer", "carrie", "cudge", "dashell", "dottie",
                                                     "fleep", "piccolo", "slim", "off")],
         "a Super Paper Mario Pixl fighting in a partner's place"),
    )
] + [
    {
        # Super Paper Mario's Pixls as the partners (the Pixl v2 Lab; its rows pixlv2_* are
        # per Pixl): here the Lab's own play/off/look/parity set. The Link form's host rows have no
        # label, so the pick is saved (spm_pixl_on_2 2 = Barry in Koops' place, as pixlv2_barry_field): Koops out,
        # Barry's barrier by X in Petal Meadows walked through, then the Party tab with Barry in Koops' place
        "id": "spm_pixl_party", "labs": "spm_link,spm_pixl_party", "row": None, "label": None, "presses": [],
        "set": None,
        "env": {"TTYD_MAP": "hei_01", "TTYD_STORY": 25, "TTYD_PARTY": "2,1,3,4,5,6,7", "TTYD_SPM_SOURCE": "{spmdisc}",
                "TTYD_AUTO_TEXT": 1, "TTYD_EXIT_FRAMES": 6000},
        "settings": {"pm64_partners": 0, "spm_pixl_on_2": 2, "background_input": 1}, "on_settings": {},
        "play": ["hold right 30", "wait 10", "press x", "wait 8", "shot barrier", "hold right 30", "shot walking",
                 "wait 100", "shot after", "press_until_menu start 600", "wait 50", "press_until_tab right 1 600",
                 "wait 40", "shot party"] + CLOSE,
        "must": [r"^\[pixl\] Barry: guard up at ", r"^\[pixl\] Barry: guard down",
                 r"^\[spm\] Pixl \S+: in the Party menu in partner 2's place"],
        "off_play": ["hold right 30", "wait 10", "press x", "wait 60", "shot field"],
        "off_must_not": [r"^\[spm\] Pixl ", r"^\[pixl\] "],
        "screens": lambda L: ["press_until_menu start 600", "wait 50", "press_until_tab right 1 600", "wait 40",
                              f"shot {L}_party"] + CLOSE,
        "parity": True, "timeout": 600, "carry": [],
        # (by the mouse: the side button is the partner's ability in the field (menu_mouse.cpp: X), so Barry's
        # barrier; then the Start menu by a right click, the Party tab clicked, Barry in Koops' place)
        "mouse": {
            "desc": "Barry's barrier by the mouse's side button (the partner's ability), the Party tab clicked open "
                    "with Barry in Koops' place",
            "play": ["dev click 0.5 0.5 x1", "dev wait 8", "shot barrier", "dev wait 120", "shot after"]
            + MOUSE_START + click("tab:1", 2, 40) + ["shot party"] + MOUSE_CLOSE,
            "must": [r"^\[pixl\] Barry: guard up at ", r"^\[pixl\] Barry: guard down",
                     r"^\[spm\] Pixl \S+: in the Party menu in partner 2's place"]},
        "what": "a Super Paper Mario Pixl in a partner's place: Barry for Koops, his barrier in the field and his "
                "place in the Party menu",
    },
]

# each feature's own rows add to these from a file of their own: tools/port/specs/gen_labs_b/*.py (spec_fragments.py)
import spec_fragments  # noqa: E402
spec_fragments.extend(LABS, "gen_labs_b", globals())

# features that lost their switch (switchless.py): no row pressed, no lab_<id> saved; the OFF row is a part a player
# can still turn off (its own key), or none at all
from switchless import switchless  # noqa: E402
for _L in LABS:
    if switchless(_L["id"]):
        _L.update(row=None, label=None, presses=[], set=None, after_set=[],
                  on_settings={k: v for k, v in _L.get("on_settings", {}).items() if k != "lab_" + _L["id"]})


def base(L, labs):
    env = dict(L["env"])
    # (a Lab that stands on another one's: the badge folder's stall opens the badge builder's page, so
    # TTYD_LABS=badge_stall alone would hide the page it opens)
    env["TTYD_LABS"] = L.get("labs", labs) if labs == L["id"] else labs
    if L.get("row"):
        env["TTYD_PAUSE_ROW"] = L["row"]
    d = {"versions": ["us"], "new": True, "env": env, "settings": dict(L["settings"]), "timeout": L["timeout"]}
    for k in ("user_files", "user_gen"):
        if L.get(k):
            d[k] = list(L[k])
    return d


def row_steps(L, after=None):
    if not L.get("row"):
        return []
    return TO_SET + ["shot row"] + [s for p in L["presses"] for s in (f"press {p}", "wait 30")] + ["shot row_set"] \
        + (L.get("after_set", []) if after is None else after)


def row_must(L, on=True):
    if not L.get("row"):
        return []
    out = [rf"\[pause\] row '{esc(L['row'])}': (the cursor on it|found on the [^']+ page)"]
    if on and L.get("set"):
        out.append(rf"\[pause\] set {esc(L['label'])}: .*{L['set']}$")
    return out


def shots_of(steps):
    return [s.split()[1] for s in steps if s.startswith("shot ")]


def play(L, extra=None):
    d = base(L, L["id"])
    x = extra or {}
    d["settings"].update(x.get("settings", {}))
    for k, v in x.get("env", {}).items():
        d["env"][k] = v
    if x.get("user_files"):
        d["user_files"] = d.get("user_files", []) + list(x["user_files"])
    body = x.get("play", L["play"])
    inp = PRE + x.get("pre", L.get("pre", [])) + ["shot clip_start"] + row_steps(L, x.get("after_set")) \
        + (CLOSE_THROUGH if L.get("row") else []) + body + ["shot clip_end", "where", "end"]
    d.update({
        "desc": f"Labs B, {L['id']}: {x.get('desc') or L['what']}, played with only its Lab on"
                + (f": Start > Settings > {L['row'].replace('/', ' > ')} changed by the player's presses, the menu "
                   "closed with the stick held through it" if L.get("row") and not extra else "")
                + ", then the feature as a player plays it",
        "groups": ["labs_b", f"labs_b_{L['id']}", "labs_b_play", "menus"],
        "input": inp,
        "expect_shots": [s for s in shots_of(inp) if not s.startswith("clip_")],
        "log_must": row_must(L) + (x.get("must", L["must"])) + [r"^\[input\] end$"],
        "log_must_not": [r"\[pause\] row '.*': not found", r"font: no glyph for"],
        "clip": {"from": "@clip_start", "to": "@clip_end", "step": 4, "frames": 6000, "window": "640x480",
                 "feature": f"Lab {L['id']}", "shows": "its row turned on, then the feature played"},
    })
    # (a fight in it: every sixth picture, or its GIF passes 8 MB (r55: 12-13 MB); a Lab may start its clip later)
    if any(s.split()[0] in ("battle", "fight", "wait_battle") for s in body if s.strip()):
        d["clip"]["step"] = 6
    if not extra and L.get("clip_from"):
        d["clip"]["from"] = L["clip_from"]
        d["clip"]["shows"] = "the feature played"
    d["env"] = {k: v for k, v in d["env"].items() if v is not None}
    if x.get("exempt"):
        d["transition_exempt"] = x["exempt"]
        d["groups"].remove("menus")
    if x.get("timeout"):
        d["timeout"] = x["timeout"]
    return d


def off(L):
    sw = switchless(L["id"])
    # (off by its own row, as a player turns it off: the Lab available, its setting saved Off, the still on that
    # row. TTYD_LABS=none hid the row, so the old OFF still showed the page's top and proved nothing (J1 held
    # lgb_legend_rank_off). Every Lab with a row and a setting of its own; "off_by_row" names other Off values)
    by_row = L.get("off_by_row") or ({k: 0 for k in L["on_settings"]} if L.get("row") and L.get("on_settings")
                                     and not sw and L["row"] != "Adventure/Style and hero/Play as" else None)
    # (no switch: the feature as a player has it, with the part they can still turn off saved off)
    d = base(L, L["id"] if (sw or by_row) else "none")
    d["settings"].update(L.get("on_settings", {}))
    d["settings"].update(L.get("off_by_row", {}))
    if sw:
        d["settings"].update(sw["off"])
    if by_row:
        d["settings"].update(by_row)
    if L.get("off_user_files"):
        d["user_files"] = list(L["off_user_files"])
    body = L.get("off_play", L["play"])
    if L.get("off_steps_back") and L.get("lang_steps"):
        body = swap_steps(body, L["lang_steps"][1], L["lang_steps"][0])
    inp = PRE + L.get("off_pre", L.get("pre", [])) + ((TO_SET + ["shot row"] + CLOSE_THROUGH) if L.get("row") else []) \
        + body \
        + ["where", "end"]
    must = list(L.get("off_must", []))
    # (a Lab whose row is its own on/off switch stays listed with the Lab off: off_row_shown, nothing of it plays)
    if L.get("row") and L.get("off_by_row"):
        must.append(rf"\[pause\] row '{esc(L['row'])}': the cursor on it")
    elif L.get("row") and L["row"] != "Adventure/Style and hero/Play as" and not L.get("off_row_shown"):
        # (off_row_in_place: a switch with no Labs page now is found in place even with its Lab off; the row is
        # only checked to be looked for)
        must.append(rf"\[pause\] row '{esc(L['row'])}': " + ("the cursor on it" if by_row else
                                                              r"(not found|found on the [^']+ page|the cursor on it)"
                                                              if L.get("off_row_in_place") else "not found"))
    d.update({
        "desc": f"Labs B, {L['id']} off (TTYD_LABS=none, a player's first start) with its own setting saved on: "
                "nothing of it shows (its row not in the Settings tab), the room plays as before",
        "groups": ["labs_b", f"labs_b_{L['id']}", "labs_b_off"],
        "input": inp, "expect_shots": shots_of(inp),
        "log_must": must + [r"^\[input\] end$"],
        "log_must_not": list(L["off_must_not"]) + ([rf"\[pause\] set {esc(L['label'])}: "] if L.get("label") else []),
        "transition_exempt": "an OFF pass: the room as before, the Lab's own run plays it through",
    })
    if L.get("off_by_row"):
        d["desc"] = (f"Labs B, {L['id']} off by its own row: the Settings tab on {L.get('label', L['id'])} set Off "
                     "(the still on it), the room plays as before")
    if sw:
        d["desc"] = (f"Labs B, {L['id']}, graduated with no switch of its own, OFF by what a player can still turn "
                     f"off: {sw['off_note']}")
    if by_row:
        d["desc"] = (f"Labs B, {L['id']} off by its own row: the Settings tab on {L['label']} set Off (the still on "
                     "it), the room plays as before")
    return d


def look(L, shape):
    """shape 43/169/219/phone: the five Latin-letter languages on the US build; "ja": Japanese at 16:9 on the
    Japanese release (the US and EU fonts have no Japanese letters: r55's ja_* shots were English)"""
    d = base(L, L["id"])
    langs = {"ja": LANGS["ja"]} if shape == "ja" else {k: v for k, v in LANGS.items() if k != "ja"}
    if shape == "large":
        # (Large text at its biggest, 200 %, at 16:9: English and German, the longest labels; the Lab large_text on
        # beside this one)
        langs = {"en": LANGS["en"], "de": LANGS["de"]}
        d["env"]["TTYD_LABS"] += ",large_text"
        d["settings"]["large_text"] = 4
        shape = "169"
    if shape == "ja":
        d["versions"] = ["jp"]
        shape = "169"
    if shape in ("phone", "phone_port"):
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE if shape == "phone" else PORTRAIT
    else:
        ar, w, h = ASPECTS[shape]
        d["settings"].update(aspect_ratio=ar, window_w=w, window_h=h)
    d["settings"].update(L.get("on_settings", {}))
    inp = PRE + L.get("pre", [])
    worn = False  # (a screen that leaves its pick worn: the next language's goes round to it again, L["again"])
    for lang, n in langs.items():
        inp += [f"setting menu_language {n}", "wait 10"]
        if L.get("row"):
            inp += TO_SET + [f"shot {lang}_row"] + CLOSE
        if L.get("screens"):
            inp += L["screens"](lang, L["again"]) if worn and L.get("again") else L["screens"](lang)
            worn = True
    inp += ["setting menu_language 1", "wait 10"]
    if not L.get("screens") or L["id"] in ("mr_l", "wardrobe_looks") or L.get("look_play"):
        # (the feature's own screens once, in English)
        inp += L.get("look_play_steps") or (L["play_again"] if worn and L.get("play_again") else L["play"])
    inp += ["end"]
    where = {"phone": "a phone (sideways)", "phone_port": "a phone (upright)"}.get(shape, f"{shape[:-1]}:{shape[-1:]}")
    d.update({
        "desc": f"Labs B, {L['id']} look on {where}: "
                + ("its Settings row in the six menu languages" if L.get("row") else "")
                + ("; its screens in each language" if L.get("screens") else "; the feature's screens once"),
        "groups": ["labs_b", f"labs_b_{L['id']}", "labs_b_look"],
        "input": inp, "expect_shots": shots_of(inp), "log_must": [r"^\[input\] end$"],
        "log_must_not": [r"font: no glyph for", r"\[pause\] row '.*': not found"],
        "timeout": L["timeout"] + 400,
        "transition_exempt": "captures only; the play run plays it through",
    })
    return d


def swap_steps(inp, old, new):
    """the first run of steps OLD in INP replaced by NEW (a row's own hand-checked steps)"""
    at = next((k for k in range(len(inp)) if inp[k:k + len(old)] == old), None)
    if at is None:
        # (the play row took the new steps itself: legend_rank's Merlon choice wait moved into its play steps)
        if any(inp[k:k + len(new)] == new for k in range(len(inp))):
            return inp
        raise SystemExit("gen_labs_b: swap_steps: neither the old nor the new steps are in the row")
    return inp[:at] + new + inp[at + len(old):]


def lang_run(L, lang):
    d = play(L)
    if lang == "ja":
        d["versions"] = ["jp"]  # (Japanese letters: the Japanese release's font only)
    d["settings"].update(menu_language=LANGS[lang], aspect_ratio=2, window_w=1280, window_h=720)
    d["desc"] = d["desc"].replace("played with only", f"in {lang}, played with only")
    d["groups"] = ["labs_b", f"labs_b_{L['id']}", "labs_b_look"]
    d.pop("clip", None)
    if L.get("lang_steps"):
        d["input"] = swap_steps(d["input"], *L["lang_steps"])
    # (the row's value is in that language: only its number is checked. r59: "Alle auf einmal (2)" failed the
    # English "All at once (2)" in every lang_ row of Bros. Attacks)
    if L.get("set"):
        num = re.search(r"\\\(\d+\\\)$", L["set"])
        old = rf"\[pause\] set {esc(L['label'])}: .*{L['set']}$"
        d["log_must"] = [rf"\[pause\] set .*{num.group(0)}$" if m == old and num else m for m in d["log_must"]]
    return d


DEV = {
    "key": lambda k: f"dev key {'esc' if k == 'b' else k} 4",
    "touch": lambda k: f"dev touch {k} 4" if k in ("a", "b", "x", "y", "start") else f"dev touch stick-{k} 4",
}


def row_only(L):
    """a Settings-row Lab's entry alone: its row found and set (its form used), the menu closed"""
    # (a look the row changes is walked in front of the camera after the close, so its clip shows it: J2 on
    # r67_mpfix10, char_packs' touch clip had the Cut-out look standing still)
    return {"play": L.get("row_play", []), "must": L["must"] if L.get("after_set") else [], "desc": f"{L['what']}: its Settings row found and set"
            + (" and its form used" if L.get("after_set") else "") + ", the menu closed"}


def parity(L, way, x=None):
    """the play by one input alone: the script's presses as that device's (dev steps), the menu's close checked"""
    d = play(L, x)
    dev = DEV[way]
    out = []
    keyed = None  # (the form row the keys last went down to)
    for s in d["input"]:
        w = s.split()
        if way == "touch" and w[:2] == ["dev", "click"] and len(w) == 3 and w[2].startswith("row:"):
            # (a form's row picked by name: by a finger's tap on the touch controls' run, not the mouse's click)
            out.append(f"dev finger {w[2]}")
        elif way == "key" and w[:2] == ["dev", "click"] and len(w) == 3 and w[2].startswith("row:"):
            # (by the keys: down until the cursor is on that row (flows' row=NAME, the form's rows move with what is
            # linked, so no count of downs), then its A; the click pair's second (the mouse's A) is that A)
            name = w[2][4:]
            if keyed != name:
                out += [f"dev mash key down row={name} 600", f"dev expect row={name}", dev("a"), "dev wait 4"]
                keyed = name
            else:
                keyed = None
        elif w[0] == "press" and len(w) == 2:
            out += [dev(w[1]), "dev wait 4"]
        elif w[0] == "wait" and len(w) == 2:
            out.append(f"dev wait {w[1]}")
        elif w[0] == "press_until_menu":
            # (asked again while no menu is up, as press_until_menu does: r49_labsb2's picks on hei_01 had Mario
            # bumped by a Goomba as the one press came, and the Start menu never opened)
            again = f"dev ifnot menu then {dev('start')[4:]}"
            out += [dev("start"), "dev wait 30", again, "dev wait 30", again, "dev wait 30", again,
                    "dev until menu 120", "dev wait 20"]
        elif w[0] == "press_until_tab":  # (the tab found by name, by that device's own presses)
            out += [f"dev ifnot tab={w[2]} then {dev(w[1])[4:]}", "dev wait 16"] * 10 + [f"dev expect tab={w[2]}",
                                                                                      "dev wait 4"]
        elif w[0] == "press_until_control" and w[1:] == ["b", "600"]:
            out += [dev("b"), "dev wait 30"] * 4  # (the menus' close by that device: the end checks it closed)
        elif w[0] in ("through", "release", "expect", "where"):
            continue
        elif w[0] in ("stick", "hold"):
            if w[0] == "stick":
                x, y = int(w[1]), int(w[2])
                k = ("right" if x > 0 else "left") if abs(x) >= abs(y) else ("up" if y > 0 else "down")
            else:
                k = w[1]
            out += [dev(k).rsplit(" ", 1)[0] + f" {w[-1] if w[0] == 'hold' else w[3]}", "dev wait 4"]
        else:
            out.append(s)
    # (the menus closed by that device: B until no menu is up)
    i = len(out) - 2
    out[i:i] = [f"dev ifnot menu closed then {dev('b')[4:]}", "dev wait 30", "dev expect menu closed"]
    if way in L.get("parity_steps", {}):
        out = swap_steps(out, *L["parity_steps"][way])
    d["input"] = out
    if way == "touch":
        d["build"] = "touch"
        d["env"]["TTYD_TOUCH_DEVICE"] = PHONE
    d["desc"] = d["desc"].replace("played with only", f"by {'the keyboard' if way == 'key' else 'the touch controls'}"
                                  " alone, played with only")
    d["groups"] = ["labs_b", f"labs_b_{L['id']}", "labs_b_parity"]
    d["log_must"] = [m for m in d["log_must"]] + [r"^\[flows\] ok: menu closed"]
    d["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    d.pop("clip", None)
    return d


def mouse(L):
    """the Lab played by the mouse alone"""
    m = L["mouse"]
    d = play(L)
    d["env"] = {k: v for k, v in dict(d["env"], **m.get("env", {})).items() if v is not None}
    d["env"].pop("TTYD_PAUSE_ROW", None)
    if m.get("row"):
        d["env"]["TTYD_PAUSE_ROW"] = m["row"]
    d["input"] = PRE + L.get("pre", []) + ["shot clip_start"] + m["play"] + ["shot clip_end", "where", "end"]
    d["desc"] = f"Labs B, {L['id']}: {m['desc']}, by the mouse alone, played with only its Lab on"
    d["groups"] = ["labs_b", f"labs_b_{L['id']}", "labs_b_parity"]
    d["expect_shots"] = [s for s in shots_of(d["input"]) if not s.startswith("clip_")]
    d["log_must"] = m["must"] + [r"^\[flows\] ok: menu closed", r"^\[input\] end$"]
    d["log_must_not"] = d["log_must_not"] + [r"^\[flows\] FAIL"]
    d["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    d.pop("clip", None)
    return d


def mouse_row(L):
    """a Settings-row Lab's entry by the mouse alone: the Start menu by a right click, the Settings tab clicked, the
    row (the cursor on it from $TTYD_PAUSE_ROW: every click is its A, a step forward) clicked to the value, its
    form's rows clicked, the menu closed by right clicks"""
    d = play(L, row_only(L))
    n = L.get("clicks", len(L.get("presses", [])))
    name = L["row"].rsplit("/", 1)[1].replace(" ", "_")
    d["input"] = PRE + L.get("pre", []) + MOUSE_START + click("tab:settings", 2, 40) + ["shot row"] \
        + click(f"row:{name}", n, 250) + ["shot row_set"] + L.get("mouse_after", []) + MOUSE_CLOSE + ["where", "end"]
    if "mouse" in L.get("parity_steps", {}):
        d["input"] = swap_steps(d["input"], *L["parity_steps"]["mouse"])
    # (250 frames apart, as Mr. L's Looks row: flows_pc.c takes a second click on the same row within 240 frames,
    # the cursor already on it, for the double tap's A and drops it, so r71_labsb2's 30-frame clicks set every
    # other value only: Stat caps and PM64 boss places stopped one short)
    d["desc"] = d["desc"].replace("played with only", "by the mouse alone, played with only")
    d["groups"] = ["labs_b", f"labs_b_{L['id']}", "labs_b_parity"]
    d["expect_shots"] = shots_of(d["input"])
    d["log_must"] = row_must(L) + (L.get("mouse_must", L["must"]) if L.get("mouse_after") else []) \
        + [r"^\[flows\] ok: menu closed", r"^\[input\] end$"]
    d["log_must_not"] = d["log_must_not"] + [r"^\[flows\] FAIL"]
    d["transition_exempt"] = "device steps (dev): the controls' hold through is the play run's"
    d.pop("clip", None)
    return d


def carry(L, name):
    p = os.path.join(OUT, name + ".json")
    if not os.path.exists(p):
        return None
    with open(p, encoding="utf-8") as f:
        d = json.load(f)
    own = str(d.get("env", {}).get("TTYD_LABS", ""))
    words = own.split(",")
    if own and ("-" + L["id"] in words or ("all" not in words and L["id"] not in words)):
        # (a row of the Lab switched off, pm64_npcs_lab_off's TTYD_LABS=none: kept off as written; turned on, it
        # tested the opposite, b1117: "Bow waits in jin_00" where it wants "Bow off")
        d["desc"] = f"Labs B, {L['id']} off (TTYD_LABS={own}): " + d.get("desc", name)
    else:
        # (with the Labs it needs, as the play row: badge_stall's page is the badge builder's, so badge_stall alone
        # hid it and r71_labsb2's bv2_stall rows never got past the folder's own words)
        labs = L.get("labs", L["id"])
        d["env"] = dict(d.get("env", {}), TTYD_LABS=labs)
        if L.get("carry_on_settings") and "_off" not in name:  # (its own setting is its switch, off by default: on for the carried rows)
            d["settings"] = dict(d.get("settings", {}), **L.get("on_settings", {}))
        d["desc"] = f"Labs B, {L['id']} alone (TTYD_LABS={labs}): " + d.get("desc", name)
    d["groups"] = ["labs_b", f"labs_b_{L['id']}", "labs_b_carry"]
    d["new"] = True
    d.pop("clip", None)
    # (no clip, no burst: its own clip's "[burst] ... until frame" proof goes with it (r49_labsb2: 12 rows failed on it))
    d["log_must"] = [m for m in d.get("log_must", []) if "[burst]" not in m.replace("\\", "")]
    # (its script as written, never eventized: a carried row's fixed waits are often timed to its env's own clock,
    # $TTYD_BADGE_BUILD's steps at the field's 60th frame, $TTYD_P2_PRESS's presses at 300-440. g1b: the start's
    # "wait 340" made "until still" + "wait 20" sent badge_builder_battle into its fight before the badge was worn
    # and ended coop_own_badges_card before player 2's first press, so both read as "the hook does nothing")
    d["_as_written"] = True
    return d


def scenarios():
    out = []
    for L in LABS:
        i = L["id"]
        out.append((f"lgb_{i}_play", play(L)))
        for k, x in L.get("extra", {}).items():
            out.append((f"lgb_{i}_play_{k}", play(L, x)))
        if not (switchless(i) and switchless(i)["off"] is None):  # (nothing a player can turn off: no OFF row)
            out.append((f"lgb_{i}_off", off(L)))
        for s in SHAPES + (["phone_port"] if i in PORTRAIT_LABS else []):
            out.append((f"lgb_{i}_look_{s}", look(L, s)))
        if L.get("lang_play"):
            for lang in LANGS:
                if lang != "en":
                    out.append((f"lgb_{i}_lang_{lang}", lang_run(L, lang)))
        if L.get("parity"):
            for way in DEV:
                out.append((f"lgb_{i}_parity_{way}", parity(L, way)))
        elif L.get("row"):
            for way in DEV:  # (a row over the game's own play: the row by that device)
                out.append((f"lgb_{i}_parity_{way}", parity(L, way, row_only(L))))
        if L.get("mouse"):
            out.append((f"lgb_{i}_parity_mouse", mouse(L)))
        elif L.get("row"):
            out.append((f"lgb_{i}_parity_mouse", mouse_row(L)))
        for c in L.get("carry", []):
            d = carry(L, c)
            if d is not None:
                out.append((f"lgb_{i}__{c}", d))
    return out


def render(d, path):
    if d.pop("_as_written", False):
        d = dict(d)  # (a carried row: its source's waits kept, carry())
    else:
        d = eventize(d)  # (the fixed waits that stand in for an event: until it, docs/TESTING.md)
    return json.dumps(keep_start(path, d), indent=1, ensure_ascii=False) + "\n"  # (a migrated row's catalog start)


def main():
    sc = scenarios()
    if "--list" in sys.argv:
        for n, _ in sc:
            print(n)
        return 0
    stale = []
    for n, d in sc:
        p = os.path.join(OUT, n + ".json")
        text = render(d, p)
        if "--check" in sys.argv:
            if not os.path.exists(p) or open(p, encoding="utf-8").read() != text:
                stale.append(n)
            continue
        write_text(p, text)
    if "--check" in sys.argv:
        for n in stale:
            print("gen_labs_b: stale", n)
        return 1 if stale else 0
    print(f"gen_labs_b: {len(sc)} scenarios")
    return 0


if __name__ == "__main__":
    sys.exit(main())
