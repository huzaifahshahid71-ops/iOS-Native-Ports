#!/usr/bin/env python3
"""Shipped features with the remake look ON: testpass pairs rf_<feature>.<state>__gc / __rm and their gates plan.

Shipped features with remake ON (every shipped feature, not only
Experimental ones, through the same hard gates + a judge). Each state is reached the way a player does: the mode's host
in the world (world_entrances_aurora.c: walk to it, talk, pick the row, answer its question, the mode starts), or the
Start menu / feature flow an existing scenario already plays (its input, saves and env copied as they are). The pair:

  __gc  remake models, maps and every remake texture set OFF
  __rm  remake models + maps ON (TTYD_REMAKE_ROOT={remakedir}) and the remake 2D sets on (remake2d_prepare's folder)

Same input both ways, so every remake still has its GameCube still at the same step (remake_gates.py check pairs
them by shot name). Writes tests/port/testpass/rf_*.json (group "remake_feat") and
tests/port/remake_score/features_plan.json (remake_gates.py check --plan; entries "anymap": a mode's stills are on
its own maps). Run: testpass.py run remake_feat --run <run> --versions us --jobs 1 (remake games: 2 machine-wide), then
remake_gates.py check local-docs/testpass/<run> --plan tests/port/remake_score/features_plan.json --out <dir>.

  gen_remake_feat.py [--check]   (--check: write nothing, list what would change)
"""
import copy
import glob
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from switchless import switchless  # noqa: E402  (features with no switch: switchless.py)

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
SCEN = os.path.join(ROOT, "tests", "port", "testpass")
PLAN = os.path.join(ROOT, "tests", "port", "remake_score", "features_plan.json")
GROUP = "remake_feat"

REMAKE_SETTINGS = ("remake_models_on", "remake_maps_on", "texture_remake_icons", "texture_remake_ui",
                   "texture_remake_hud", "texture_remake_battle", "texture_remake_tattle")
RM_ENV = {"TTYD_REMAKE_ROOT": "{remakedir}", "TTYD_REMAKE_MODELS": "1", "TTYD_REMAKE_MAPS": "1",
          "TTYD_REMAKE_FEETLOG": "1"}
FIGHT_ENV = {"TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": 300, "TTYD_GOD": "1", "TTYD_GOD_POWER": "10"}


def flick(name):
    return [f"shot {name}", "wait 1", f"shot {name}_f1", "wait 1", f"shot {name}_f2"]


# --- the hosts in the world (world_entrances_aurora.c kEntrances; approaches as world_* scenarios walk them) -------
def _door(x, z):  # into a gor_02 house: in front of its door, A
    return f"goto {x} 0 {z}|wait 30|hold up 20|wait 10|press a|until control 600|wait 60"


# (Merlon and the Trouble Center's clerk are the game's own, in their houses: the approach goes in by the door, the
# Up Arrow's portent told and the clerk's lecture heard first (HOST_ENV); a start or a form that leaves the room
# waits until Mario steps out again (OUT))
HOSTS = {
    "bill": ("gor_01", "goto 425 0 30", "hold up 4", "pc_we_bill"),
    "merlon": ("gor_02,w_bero", _door(-321, -10) + "|goto A_power_up", "hold up 4", "pc_we_merlon"),
    "stage": ("gor_01", "goto -145 0 300", "hold right 4", "pc_we_stage"),
    "notices": ("gor_02,w_bero", _door(250, 90) + "|goto A_i04_kunter", "hold up 4", "pc_we_notices"),
    "pit": ("tik_06", "goto -175 0 -110", "hold up 4", "pc_we_pit"),
    "door": ("tik_05", "goto -200 0 330", "hold up 4", "pc_we_door"),
    "clerk": ("tou_02", "goto 215 0 60", "hold right 4", "pc_we_clerk"),
    "raid": ("tou_01,a_door_mon", "goto 150 50 -500", "hold up 4", "pc_we_raid"),
    "quiz": ("hei_07", "goto 169 0 55", "hold up 6", "pc_we_quiz"),
}
HOST_ENV = {"merlon": {"TTYD_GSWF": "1204"}, "notices": {"TTYD_GSWF": "5374"}}
OUT = {"merlon": ["until control 900", "wait 20", "goto -321 0 -75", "wait 20", "hold down 4", "wait 20", "press a",
                  "wait 30"],
       "notices": ["until control 900", "wait 20", "goto 250 0 20", "wait 20", "hold down 4", "wait 20", "press a",
                   "wait 30"]}
AWAY = {("merlon", 1), ("notices", 1), ("notices", 2)}
# (the stage door's four rows: Curtain call and Remix's switches are off by default, so the row counts held only for
# a file with both on: rf_remix picked Never mind's place, signs_full1)
DOOR_ENV = {"TTYD_SET_lab_curtain_call": "1", "TTYD_SET_lab_remix_v2": "1"}  # (the dojo, the ghost races, the time trials: kAway)
BATTLE = ["wait_seq 4 6000", "wait 240"] + flick("battle") + ["wait 600", "shot battle_late"]
FIELD_FIGHT = ["wait 120"] + flick("field") + ["battle", "wait_seq 4 3000", "wait 240"] + flick("battle") + \
    ["wait 600", "shot battle_late"]
# the Pit's modes: each floor's battle comes by itself (gen_labs_a pit_floors); a forced `battle` raced it and found
# no NPC once it had been fought (rf_pit1000.host__rm, must64_21e9f9840)
PIT_FIGHT = ["wait 120"] + flick("field") + ["wait_seq 4 6000", "wait 240"] + flick("battle") + [
    "wait 600", "shot battle_late"]
# the Roguelike's tour map before floor 1 (gen_labs_a rogue_window 1: Curtain up), then floor 1's fight by itself
# (must64fix_369808af0_ti: the map waited for a pick and the row for a battle)
ROGUE_FIGHT = ["until pick 3000", "wait 40", "shot tour_map", "press a", "until pick closed 300"] + PIT_FIGHT
# a mode whose first stop has no fight of its own: the Paper Tower's first floor is a walk (every fifth a battle),
# the Glitz Pit career's locker room waits for the player's pick (must64fix_369808af0_ti: both waited for one)
WALK = ["wait 120"] + flick("field") + ["wait 600", "shot field_late"]
CORNERS = ["walk_to -3000 -3000 240 run", "wait 20", "shot corner1", "walk_to 3000 3000 240 run", "wait 20",
           "shot corner2"]


def host_input(host, downs, answer=None, tail=(), form=False, start=660):
    """walk to the host, talk, pick row `downs`, answer `answer` (downs in its question), the mode's own `tail`"""
    _, go, face, _ = HOSTS[host]
    # (the talk's pages turn by TTYD_AUTO_TEXT; its two choices are the row's own (TTYD_AUTO_CHOICE "p" in H's env),
    # each waited for by name, not by a count of frames: with fixed presses and no "p" the auto answered both with
    # their first row, so every pick but the first started the host's first mode (must64_21e9f9840: rf_rogue.host
    # started the Pit of 1000))
    ready = ["until choice 900", "until message typed 900", "wait 24"]
    ln = ["wait_seq 2 3000", "press_until_control b 3000", "wait 60"] + go.split("|") + ["wait 30", face, "wait 40"]
    ln += flick("host")
    ln += ["press a", "wait 40", "shot talk"] + ready + ["shot choice"]
    ln += ["press down", "wait 12"] * downs + ["press a", "until choice closed 300", "wait 30"]
    if form:  # the Start menu's form for the pick
        ln += OUT[host] if (host, downs) in AWAY else []
        ln += ["wait 120", "shot menu"]
    else:
        ln += ready + ["shot question"] + ["press down", "wait 12"] * (answer or 0)
        ln += ["press a", "until choice closed 300"] + OUT.get(host, []) + [f"wait {start}", "shot started"]
    return ln + list(tail) + ["end"]


def H(feature, state, host, downs, answer=None, tail=(), form=False, env=None, log=None, timeout=900, start=660):
    """a state reached from its host in the world"""
    room, _, _, hid = HOSTS[host]
    e = {"TTYD_MAP": room, "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 30000,
         "TTYD_LABS": "all,-pm64_integration", "TTYD_SET_world_entrances": "1", "TTYD_AUTO_TEXT": "1",
         "TTYD_AUTO_CHOICE": "pc_we_rows:p,pc_we_q:p"}
    e.update(HOST_ENV.get(host, {}))
    e.update(env or {})
    s = {"desc": f"{hid}'s pick {downs}" + ("" if form else f", answer {answer or 0}"),
         "env": e, "settings": {"skip_scenes": 1, "skip_any_scene": 1, "battle_speed": 2},
         "input": host_input(host, downs, answer, tail, form, start),
         "log_must": [rf"\[world\] {hid}: talk"] + (log or []), "timeout": timeout}
    return (feature, state, s)


def B(feature, state, base, cut=None):
    """a state an existing scenario already plays (its input, saves and env as they are)"""
    s = json.load(open(os.path.join(SCEN, base + ".json"), encoding="utf-8"))
    s["desc"] = f"from {base}: " + s.get("desc", "")[:300]
    if cut:  # (a long base: only its first steps, then end)
        s["input"] = s["input"][:cut] + ["end"]
    return (feature, state, s)


STATES = [
    # Modes from their hosts (Battles, Party games, After the story)
    H("rush2", "host", "clerk", 3, 0, BATTLE, env=FIGHT_ENV, log=[r"\[world\] pc_we_clerk: Remixed rush"]),
    # (Boss rush asks a third question, the badge kit: its first, Your badges; must64fix_369808af0_ti stopped on it, and
    # one press there was lost in fixa_rows_773fdc41c: A every 30 frames until the battle)
    H("rush", "host", "clerk", 2, 0, ["until choice 900", "until message typed 900", "wait 24", "shot kit",
                                      "press_until_seq a 4 3000"] + BATTLE, env=FIGHT_ENV,
      log=[r"\[world\] pc_we_clerk: Boss rush"]),
    H("endless", "host", "clerk", 1, 0, BATTLE, env=FIGHT_ENV, log=[r"\[world\] pc_we_clerk: Endless Glitz Pit"]),
    H("career", "host", "clerk", 0, 0, ["wait 120"] + flick("lockers") + ["wait 600", "shot lockers_late"],
      env=FIGHT_ENV,
      log=[r"\[world\] pc_we_clerk: Glitz Pit career"]),
    H("versus", "host", "clerk", 5, 0, BATTLE, env=dict(FIGHT_ENV, TTYD_MODERUN_VERSUS_CPU="1"),
      log=[r"\[world\] pc_we_clerk: Versus battle"]),
    H("exhibition", "host", "clerk", 6, 0, BATTLE, env=FIGHT_ENV),
    H("pit1000", "host", "pit", 0, 0, PIT_FIGHT, env=FIGHT_ENV, log=[r"\[world\] pc_we_pit: Pit of 1000"]),
    H("rogue", "host", "pit", 1, 0, ROGUE_FIGHT, env=FIGHT_ENV, log=[r"\[world\] pc_we_pit: Roguelike"]),
    H("tower", "host", "pit", 2, 0, WALK, env=FIGHT_ENV, log=[r"\[world\] pc_we_pit: The Paper Tower"]),
    H("raid", "host", "raid", 0, 1, BATTLE, env=FIGHT_ENV, log=[r"\[world\] pc_we_raid: Raid boss"]),
    H("puzzle", "host", "merlon", 0, 0, BATTLE, env=FIGHT_ENV),
    # (the form opens on its Dummy row: Enter the dojo is four down, then "Press A again to confirm"; a press on the
    # Dummy row changed the dummy, no battle)
    H("dojo", "host", "merlon", 1, form=True,
      tail=["press a", "wait 30"] + ["press down", "wait 12"] * 4 + ["shot enter", "press a", "wait 30", "shot confirm", "press a", "wait 600"] +
      flick("dojo") + BATTLE, env=FIGHT_ENV),
    H("quiz", "host", "quiz", 0, 0, ["wait 300", "shot quiz_q", "wait 600", "shot quiz_late"]),
    # (the room's far corners are behind its shelves: a walk at -3000 -3000 stuck at a shelf, must64fix_369808af0_ti)
    H("trophy_room", "host", "door", 2, 0, ["wait 120"] + flick("room") + ["hold left 60", "wait 20", "shot corner1",
                                                                          "hold right 120", "wait 20", "shot corner2"]),
    # (the chapter's card: its title letters still flip in at 660; the chapter's field is hei_00 once the card is
    # done, and the corners only once it is in and Mario's: a walk at the card's end stopped at the map change, and
    # corner1 caught the curtain over a blank panel)
    # (the card waits for A: at 840 its title was still writing ("CASTL"), and with no press it stood on sys_01
    # for 3000 frames, acd12b; the still at 1100 has the whole title, then A until hei_00)
    H("chapter", "host", "door", 0, 0, ["press_until_map a hei_00 3000", "until map ready=hei_00 3000",
                                        "until control 1800", "wait 60"] + flick("chapter_field") +
      # (hei_00's far corners are past its walls: walk_to -3000 -3000 stopped at -449 75 -130 and failed, acd12c;
      # held walks as the trophy room's)
      ["hold left 60", "wait 20", "shot corner1", "hold right 120", "wait 20", "shot corner2"],
      start=1100),
    H("curtain", "host", "door", 1, form=True, tail=["press a", "wait 600", "shot cc_start", "wait 600",
                                                     "shot cc_late"], env=DOOR_ENV),
    H("remix", "host", "door", 3, 0, ["wait 600"] + flick("remix_field"), env=DOOR_ENV),
    H("mapedit", "host", "stage", 0, form=True, tail=["press a", "wait 300"] + flick("editor") +
      ["wait 200", "shot editor_late"]),
    H("levels", "host", "stage", 1, form=True, tail=["press a", "wait 120", "shot levels_list"]),
    H("this_week", "host", "bill", 0, form=True, tail=["press a", "wait 120", "shot week_page"]),
    H("troubles", "host", "notices", 0, form=True),
    H("ghost", "host", "notices", 1, form=True, tail=["press a", "wait 120", "shot ghost_page"]),
    H("trials", "host", "notices", 2, form=True, tail=["press a", "wait 300", "shot trial_start"]),
    # Modes without a host, and their own screens (Start menu, the scenarios that play them)
    B("cards", "duel", "mm_cards_en_169"),
    B("curtain", "stage", "curtain_call_replay"),
    B("trophy_shelf", "reach", "grad_e_trophy_shelf_en"),
    B("haven", "room", "pm64int_haven"),
    B("gallery", "menu", "postgame_gallery"),
    B("ngplus", "row", "gm_new_game_plus_on"),
    B("journal", "pages", "gm_view_journal"),
    # Co-op and Together (online: its games run per player under one relay; a pass of its own)
    B("brothers", "join", "mp_page_brothers"),
    B("bros_attacks", "battle", "lgb_bros_attacks_play"),
    B("split", "hud", "grad_split_screen_hud_169"),
    # Play as, partners, looks
    B("playas_luigi", "field", "playas_look_luigi_field_fight"),
    B("playas_bowser", "field", "playas_look_bowser_field_moves"),
    B("playas_bowser", "battle", "playas_look_bowser_battle_basic"),
    B("playas_peach", "parasol", "parasol_peach_field"),
    B("playas_peach", "parasol_battle", "parasol_peach_battle"),
    B("pm64", "battle", "pm64_battle_goombario"),
    B("pm64", "field", "pm64_field_bombette"),
    B("spm_pixl", "battle", "spm_pixl_battle_barry_real"),
    B("wardrobe", "colour", "remakelook_wardrobe_colour"),
    B("wardrobe", "mrl", "mrl_look_field_menu"),
    B("costumes", "mario", "cosmetics_look_costumes_mario"),
    B("stickers", "field", "cosmetics_look_stickers"),
    B("stereo", "set", "sp_set_stereo_3d"),
    B("photo", "open", "general_photo_mode_key"),
    B("replay", "turn", "grad_e_turn_replay_en"),
]


def O(feature, state, base, rm, root=()):
    """an online state (testpass "online": several games under the local relay): the remake on in the games named in
    rm (2 at most: remake games are capped at 2 machine-wide), root: the remake's files there but its own settings off
    (a guest that must take the host's remake keys in a shared battle); stills per player, rows <key>@<role>"""
    f, st, s = B(feature, state, base)
    s["_online"] = {"rm": list(rm), "root": list(root)}
    return (f, st, s)


def N(feature, state, s):
    """a scenario of its own (no base plays it with stills)"""
    s.setdefault("timeout", 600)
    return (feature, state, s)


FIELD = (["press_until_control b 900", "wait 60"] + flick("stand") +
         ["stick 45 0 30", "shot walk", "press a", "wait 8", "shot jump", "wait 60", "stick -45 0 30", "shot walk_back",
          "wait 30"])
# the second batch: online, character packs and skins, video export, rewind
STATES2 = [
    O("online", "field", "walk_field_3p_online", rm=("host", "guest")),
    O("online", "battle", "walk_battle_2p_online", rm=("host",), root=("guest",)),
    O("online", "brothers", "walk_brothers_2p_online", rm=("host", "guest")),
    O("online", "versus", "walk_party_versus_2p_online", rm=("host", "guest")),
    O("online", "raid", "walk_party_raid_2p_online", rm=("host", "guest")),
    O("online", "spectate", "grad_spectate_play", rm=("watcher",)),
    N("charpack", "cutout", {
        "desc": "a character pack (the example cutout) installed and chosen, Play as: field stand, walk, jump",
        "user_files": ["examples/character_packs/cutout>mods/cutout",
                       "tests/port/charpack/choose_cutout.txt>character_pack.txt"],
        "env": {"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "4", "TTYD_EXIT_FRAMES": 5200},
        "settings": {"playable_luigi": 2},
        "input": FIELD + ["end"], "log_must": [r"^\[charpack\] 1 character packs, 1 loaded$"]}),
    N("skin", "goombella", {
        "desc": "a partner skin (the example cutout as skins/cutout/build/a) worn by Goombella (partner_skin_1): "
                "she follows Mario in the field",
        "user_files": ["examples/character_packs/cutout/a>skins/cutout/build/a"],
        "env": {"TTYD_MAP": "hei_00", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 5200},
        "settings": {"partner_skin_1": 1},
        "input": FIELD + ["stick 45 0 60", "wait 30"] + flick("follow") + ["end"],
        "expect_shots": ["stand", "follow"]}),
    N("video", "export", {
        "desc": "a replay played back and exported as a video (video_export_record's, PNG sequence at 540p): the "
                "screen's frames as the export draws them",
        "user_from": "video_export_record",
        "env": {"TTYD_REPLAY_PLAY": "{repo}/local-docs/testpass/{run}/video_export_record/{version}/short.replay",
                "TTYD_REPLAY_EXIT": "1", "TTYD_VIDEO_EXPORT": "{out}/export.mp4", "TTYD_VIDEO_HEIGHT": "540",
                "TTYD_VIDEO_ENCODER": "png"},
        "shots": [60, 180, 300],
        # (300: the replay's own frames there are the health-and-safety screen's fade out, black in both looks)
        "black_ok": ["shot_300"],
        "log_must": [r"^\[video\] done: 360 frames"], "timeout": 300}),
    N("rewind", "field", {
        "desc": "Rewind in Rogueport's plaza: walked, then held back 60 frames; stills before, during and after",
        "env": {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 2000, "TTYD_REWIND_LOG": 1},
        "settings": {"rewind": 1, "rewind_seconds": 5},
        "input": ["until still 1200", "wait 20"] + flick("start") +
                 ["hold right 200", "shot walked", "hold left 300", "wait 100", "shot before", "rewind 60",
                  "shot rewound", "wait 60", "shot after", "end"],
        "log_must": [r"^\[rewind\] retrace \d+: state", r"^\[input\] end$"]}),
]


def L(lab, base, rm=None, strip=None, rm_over=None, rm_downs=None, outlast=()):
    """an Experimental feature's remake gate, rf_<lab>.reach (third batch: every Lab):
    the graduation row that reaches and plays it, Lab on, as it is; for an online base, the remake in the game named
    rm (the one that shows the feature; outlast: the other games that must wait for it to leave, never end first).
    Its review clip and video check are left out (a GIF's size is no reach
    fail), and a game with no still of its own gets one at its end ("reach") so the pair has a still to match"""
    f, st, s = O(lab, "reach", base, rm=(rm,)) if rm else B(lab, "reach", base)
    if outlast:
        s["_online"]["outlast"] = list(outlast)
    s.pop("clip", None)
    s.pop("video_check", None)
    for t in [s] + list((s.get("online") or {}).get("players") or []):  # (the clip's own burst lines go with it)
        if t.get("log_must"):
            t["log_must"] = [rx for rx in t["log_must"] if "[burst]" not in rx.replace("\\", "")
                             and not (strip and re.search(strip, rx.replace("\\", "")))]
    if isinstance(s.get("input"), str):  # (a script file: its lines here, so the plan sees its stills)
        with open(os.path.join(ROOT, s["input"]), encoding="utf-8") as fh:
            s["input"] = [ln.rstrip("\n") for ln in fh if ln.strip() and not ln.lstrip().startswith("#")]
    if rm_downs and isinstance(s.get("input"), list):
        # (the remake's Journal is laid out apart from the GameCube's: its Progress entry is a different number of downs
        # away. rm_downs = the GameCube's count: the remake row presses down until the Progress entry is picked
        # (press_until_log ... progress), the GameCube's stays as the base has it. A fixed remake count went stale with
        # the Start menu's regroup, bb291942d: rf_progress_hub.reach__rm missed the Records book)
        gc_n = rm_downs
        inp = s["input"]
        k = next((i for i in range(len(inp) - 2 * gc_n + 1)
                  if all(inp[i + 2 * j] == "press down" and inp[i + 2 * j + 1].startswith("wait") for j in range(gc_n))),
                 None)
        assert k is not None, f"{lab}: no run of {gc_n} downs in the base's input"
        rm_over = dict(rm_over or {})
        # (the downs as one press_until_log, then the last wait of the base's run)
        rm_over["input"] = inp[:k] + ["press_until_log down progress 300", inp[k + 2 * gc_n - 1]] + inp[k + 2 * gc_n:]
    if rm_over:
        s["_rm"] = rm_over
    games = (s.get("online") or {}).get("players") or []
    for t in [s] + [p for p in games if not rm or p.get("role") == rm]:
        inp = t.get("input")
        if isinstance(inp, list) and inp and not any(str(x).split()[:1] == ["shot"] for x in inp) and \
                not (t is s and (t.get("expect_shots") or games)):
            t["input"] = [x for x in inp if str(x).strip() != "end"] + ["shot reach", "end"]
            if (t.get("env") or {}).get("TTYD_REPLAY_EXIT"):
                # (a recording that ends the game itself, TTYD_REPLAY_FRAMES on: its still right after its last
                # press, not after the script's last wait, which the exit cuts short; rf_video_export.reach)
                k = max(i for i, x in enumerate(inp) if str(x).split()[:1] not in (["wait"], ["end"]))
                t["input"] = inp[:k + 1] + ["wait 30", "shot reach"] + [x for x in inp[k + 1:] if str(x).strip() != "end"] + ["end"]
    return (f, st, s)


# the third batch: every remaining Lab (kLabs, settings_layout.cpp). Priority first: the OBS overlay,
# practice states, Tattles of Paper Cut, then the trophy gallery, stylish replay, inn chats; the rest by name.
# Labs an rf_ pair already covers under another name: bros_attacks, cards_stage (cards), chapters2 (chapter),
# char_packs (charpack), curtain_call (curtain), exhibition_medals (exhibition), ghost_races (ghost), glitz_career
# (career), levels, map_editor (mapedit), online_own / online_party / online_watch / spectate (online), paper_tower2
# (tower), pit1000, pm64_integration (haven), quiz_show (quiz), raid_v2 (raid), remix_v2 (remix), rogue, boss_rush2
# (rush2), split_screen (split), spm_pixl_partners (spm_pixl), this_week, trophy_shelf, troubles, versus_sets
# (versus), video_export (video), wardrobe_looks (wardrobe), world_entrances (every host row: H()).
# The remake's own Labs (remake_icons/maps/models/music) and the texture ones (hd_textures, texture_packs) are pairs
# too (the must-graduate list): variant() turns every remake key off in __gc and on in __rm, so for them the
# pair is "reached and sane both ways" (an HD pack under the remake's textures must not mix: all or nothing), not a
# look judgment; the remake look's own gates stay in REMAKE_COVERAGE.md.
STATES3 = [
    L("obs_overlay", "grad_obs_overlay_play"),
    L("practice_states", "grad_practice_states_play"),
    L("tattles_plus", "tattles_plus_field_trophy"),
    L("trophy_gallery", "lab_trophy_gallery_play"),
    L("stylish_replay", "turn_replay_stylish"),
    L("inn_chats", "grad_e_inn_chat_en"),
    L("adventure_numbers", "grad_e_numbers_en", rm_downs=4),
    L("archipelago", "grad_archipelago_in_pad"),
    L("badge_builder", "lgb_badge_builder_play"),
    L("badge_stall", "lgb_badge_stall_play"),
    L("boss_modes2", "bossmodes2_rush_pad"),
    L("chat_platforms", "streaming_chat_twitch"),
    L("coop_badges", "lgb_coop_badges_play"),
    L("dev_tools", "grad_dev_tools_play"),
    L("direct_default", "online_direct2", rm="host"),
    L("echoes", "paper_echoes_record_show", rm="guest"),
    L("fewer_flashes", "grad_fewer_flashes"),
    L("file_backups", "grad_file_backups"),
    L("friends", "grad_friends_play", rm="host"),
    L("handoff", "grad_handoff_play", rm="host", outlast=("guest",)),
    L("hide_toadsworth", "hide_toadsworth_story"),
    L("hub", "grad_hub_play", rm="host"),
    L("item_wheel", "grad_item_wheel"),
    L("lan_find", "grad_lan_find_play", rm="guest"),
    L("large_text", "grad_large_text"),
    L("legend_rank", "lgb_legend_rank_play"),
    L("lua_dev", "grad_lua_dev_play"),
    L("lua_party", "grad_lua_party_play", rm="host"),
    L("luigi_partner", "lgb_luigi_partner_play"),
    L("mario_bunk", "mario_bunk_rest"),
    L("menu_search", "grad_menu_search"),
    L("moon_cannon", "grad_e_moon_cannon_en"),
    L("mr_l", "lgb_mr_l_play"),
    L("one_switch", "grad_one_switch"),
    L("place_names", "grad_e_place_names_en"),
    L("playbill", "lab_playbill_pad"),
    L("pm64_bosses", "lgb_pm64_bosses_play"),
    L("pm64_npcs", "pm64_npcs_bow"),
    L("pm64_paper_look", "pm64int_sprite_field_goombario"),
    L("pm64_save", "lgb_pm64_save_play"),
    L("practice_lag", "grad_practice_lag_play"),
    L("progress_hub", "progress_hub_en", rm_downs=4),
    L("quests", "grad_quests"),
    L("rawk_hawk_locker", "rawk_hawk_locker_postgame"),
    L("read_aloud", "grad_read_aloud"),
    L("readable_text", "grad_readable_text"),
    L("recap", "recap_ch3_pages"),
    L("scrapbook", "grad_e_scrapbook_en", rm_downs=4),
    L("second_screen_controls", "grad_second_screen_controls_play"),
    L("second_text", "grad_second_text"),
    L("shape_cues", "grad_shape_cues"),
    L("shared_storage", "grad_shared_storage"),
    L("special_bowser", "special_v2_sweep_bowser"),
    L("special_more", "special_v2_sweep_scenes"),
    L("special_peach", "special_v2_sweep_peach"),
    L("spm_link", "lgb_spm_link_play"),
    L("spm_pixl_party", "lgb_spm_pixl_party_play"),
    L("spm_pixls", "lgb_spm_pixls_play"),
    L("stat_caps", "lgb_stat_caps_play"),
    L("stick_cal", "grad_stick_cal"),
    L("story_mode", "grad_story_mode"),
    L("streamer", "grad_streamer_play", rm="host"),
    L("succession", "online_succession", rm="host"),
    L("tap_hold", "grad_tap_hold"),
    L("team_attacks", "lgb_team_attacks_play"),
    L("title_modes", "lab_title_modes_play"),
    L("translations", "grad_translations"),
    L("turn_order", "grad_turn_order"),
    L("your_games", "yourgames_all_43_en"),
    L("remaster", "grad_remaster"),
    # (the must-graduate set includes the remake's own Labs and the texture ones: each reached as its
    # graduation row does, in both builds; the judge looks at sanity, not the remake look)
    # (their rows turn the remake key on themselves and check it and its models: in __gc the key is off and in
    # __rm already on, so those checks go; the stills and the row's end stay)
    L("remake_icons", "grad_remake_icons", strip=r"\[pause\] set|\[remake3d\]"),
    L("remake_models", "grad_remake_models", strip=r"\[pause\] set|\[remake3d\]"),
    L("remake_maps", "grad_remake_maps", strip=r"\[pause\] set|\[remake3d\]"),
    L("remake_music", "grad_remake_music"),
    # (texture sets are all or nothing: with the remake's look on, a pack or the HD set stays off and says so,
    # "[texpacks] 0 packs on of N, 0 textures registered (BC7): none while the remake's look shows", ti5_rf3f)
    L("hd_textures", "grad_hd_textures",
      rm_over={"log_must": [r"none while the remake's look shows", r"^\[input\] end$"], "file_must": None}),
    L("texture_packs", "texpacks_reload_gor_01",
      rm_over={"log_must": [r"^\[texpacks\] 0 packs on of [1-9]\d*, 0 textures registered \(BC7\): none while the "
                            r"remake's look shows$"], "file_must": None}),
    # (Labs an older pair already covers under another name get an rf_<lab>.reach of their own too: coverage is
    # counted by the Lab's id (the test-row writers, the grad lead); each from its Lab row's play)
    L("bros_attacks", "lgb_bros_attacks_play"),
    L("cards_stage", "mm_cards_en_169"),
    L("chapters2", "chapters2_pad"),
    L("char_packs", "lgb_char_packs_play"),
    L("curtain_call", "curtain_call_replay"),
    L("exhibition_medals", "lab_exhibition_medals_pad"),
    L("ghost_races", "lab_ghost_races_play"),
    L("glitz_career", "lab_glitz_career_play"),
    L("levels", "lab_levels_play"),
    L("map_editor", "modes_mapedit_editor"),
    L("online_own", "walk_field_3p_online", rm="host"),
    L("online_party", "walk_party_versus_2p_online", rm="host"),
    L("online_watch", "grad_spectate_play", rm="watcher"),
    L("spectate", "grad_spectate_play", rm="watcher"),
    L("paper_tower2", "tower2_input_pad"),
    L("pit1000", "lab_pit1000_play"),
    L("pm64_integration", "lgb_pm64_integration__pm64int_haven"),
    L("quiz_show", "world_mode_quiz"),
    L("raid_v2", "raid2_solo_pad"),
    L("remix_v2", "remix2_boss_hooktail"),
    L("rogue", "lab_rogue_play"),
    L("boss_rush2", "lab_boss_rush2_play"),
    L("split_screen", "grad_split_screen_play"),
    L("spm_pixl_partners", "lgb_spm_pixl_partners__spm_pixl_battle_barry_real"),
    L("this_week", "lab_this_week_play"),
    L("troubles", "lab_troubles_play"),
    L("versus_sets", "lab_versus_sets_pad"),
    L("wardrobe_looks", "lgb_wardrobe_looks_play"),
    L("world_entrances", "world_mode_dojo"),
    L("video_export", "video_export_record"),
    # (Settings Plan 1's label-only tags (writer E): each from its graduation row)
    L("results_screen", "results_demo_ways_out"),
    L("text_scale", "textscale_badge_builder_43_100"),
    L("ftravel_previews", "ftmap_keys"),
    L("directors_cut_after", "directors_cut_dazzle"),
    L("online_core", "online_coop_guest_bar", rm="host"),
    L("badge_presets", "bv2_preset_row"),
    L("badge_sources", "bv2_source_line"),
    L("colour_sync", "mp_online_colours_3p", rm="host"),
    L("archipelago_tab", "ap_client_standin"),
    L("outlines", "cosmetic_outline_peach"),
    L("pm64_extras", "pm64_extras_board"),
    L("play_as_060", "playas_block_reach_mario"),
]


def shots_of(s):
    out = [f"shot_{f}" for f in s.get("shots") or []]  # (frame captures: shot_<frame>.png)
    for ln in s.get("input") or []:
        if isinstance(ln, str) and ln.split()[:1] == ["shot"]:
            out.append(ln.split()[1])
    out += s.get("expect_shots") or []
    return list(dict.fromkeys(out))


def players(s):
    return (s.get("online") or {}).get("players") or []


REMAKE_LOOK_LABS = ("remake_maps",)  # (kLabs: Remake rooms, Experimental, its row by remake_maps)


def strip_remake(d):
    # (but $TTYD_REMAKE_PICK: the Your games picker's own answer, the feature a base plays, not the look; stripped,
    # rf_your_games.reach never logged its picker line, fin060r)
    return {k: v for k, v in (d or {}).items()
            if not ((k.startswith("TTYD_REMAKE") and k != "TTYD_REMAKE_PICK") or k in REMAKE_SETTINGS)}


# graduated features that ship off (their switch lab_<id> at 0; TTYD_LABS=all no longer turns them on): the pairs
# that play one turn it on by name, kept here even when the base row has it ("<feature>.<state>": its switch)
SHIPS_OFF = {"badge_sources.reach": "badge_stall", "badge_stall.reach": "badge_stall",
             "cards_stage.reach": "cards_stage", "curtain.stage": "curtain_call",
             "curtain_call.reach": "curtain_call", "menu_search.reach": "menu_search"}


# pairs whose __rm row goes without the feet probe ($TTYD_REMAKE_FEETLOG, a test's own): the level test reloads gor_01
# in place, and the probe's lists outlived the models it held (portRemake3dFeetFloor's _Xlength, exit 127; only with
# the probe on, never a player's: fin060r S30)
NO_FEETLOG = {"levels.reach"}

# an online remake row's other games: their wait for the remake game to leave (frames of theirs, about 10 minutes of
# a TTYD_FAST game's in a room; the row's timeout ends it sooner)
OUTLAST_FRAMES = 30000


def variant(s, kind, key=None):
    v = copy.deepcopy(s)
    on = kind == "rm"
    ol = v.pop("_online", None)
    over = v.pop("_rm", None)  # (a row's own checks with the remake on: L(..., rm_over=...))
    if on and over:
        for k, x in over.items():
            if x is None:
                v.pop(k, None)
            else:
                v[k] = x
    group = v.pop("_group", GROUP)
    games = [(v, on)]
    if ol:  # online: the top's settings go to every game; each player's own as rm / root say
        games = [(v, False)] + [(p, on and p.get("role") in ol["rm"]) for p in players(v)]
    for t, lit in games:
        t["env"] = strip_remake(t.get("env"))
        t["env"]["TTYD_SHOT_FINAL"] = "1"
        # (Remake rooms is Experimental: a plain TTYD_LABS list names remake_maps, else it hides it)
        labs = [x.strip() for x in str(t["env"].get("TTYD_LABS") or "").split(",") if x.strip()]
        if labs and labs[0] != "all" and "none" not in labs:
            t["env"]["TTYD_LABS"] = ",".join(labs + [i for i in REMAKE_LOOK_LABS if i not in labs and "-" + i not in labs])
        if ol and on and t is not v and not lit and isinstance(t.get("input"), list):
            # (the remake game runs far slower than this one: this one's wait for it to leave is its wall time, never
            # the GameCube pair's frames, and one named in outlast waits for it too. Ended first, the remake game saw
            # it leave and failed ("left the room"), or it gave up its wait (exit 5) and its connection reset under
            # the remake game: rf_handoff / rf_lua_party .reach__rm, RC 0.7.0)
            inp = [re.sub(r"^wait_peer !here \d+$", "wait_peer !here %d" % OUTLAST_FRAMES, str(x).strip())
                   if str(x).strip().startswith("wait_peer !here") else x for x in t["input"]]
            if t.get("role") in ol.get("outlast", ()) and not any(str(x).strip().startswith("wait_peer !here")
                                                                  for x in inp):
                inp = [x for x in inp if str(x).strip() != "end"] + ["wait_peer !here %d" % OUTLAST_FRAMES]
            t["input"] = inp
        if lit:
            t["env"].update(RM_ENV)
            if key in NO_FEETLOG:
                t["env"].pop("TTYD_REMAKE_FEETLOG", None)
        elif ol and on and t.get("role") in ol["root"]:
            t["env"]["TTYD_REMAKE_ROOT"] = RM_ENV["TTYD_REMAKE_ROOT"]
        t["settings"] = strip_remake(t.get("settings"))
        t["settings"].update({k: int(lit) for k in REMAKE_SETTINGS})
        # (the one Remake look switch says the same, so its other parts (place names) and its quality follow the pair:
        # remake2d_prepare's user folder has it On. A base that sets it itself, a row that presses it, keeps its own)
        t["settings"].setdefault("remake_look", int(lit))
        if t is not v:
            t["backend"] = "offscreen"  # (a headless game has no remake: every player draws)
    if key in SHIPS_OFF and not switchless(SHIPS_OFF[key]):  # (one with no switch now is simply on: switchless.py)
        v["env"][f"TTYD_SET_lab_{SHIPS_OFF[key]}"] = "1"
    v["backend"] = "offscreen"  # (never "aurora": a visible window)
    v["versions"] = ["us"]
    v["groups"] = [group, f"{group}_{kind}"]
    v["new"] = True
    if not v.get("user_from") and not ol:
        v["user_from"] = "remake2d_prepare"  # (the remake 2D sets made into the user folder: both rows start there)
    if not on and v.get("log_must"):
        # (the remake OFF: a base row's lines only the remake's models log, its light and tint, can't come;
        # rf_wardrobe.colour__gc asked for them, fin060r)
        # (nor the Your games picker's pressed-by-itself line: remake2d_prepare's folder is linked already, so the
        # picker never opens: rf_your_games.reach__gc, stalerows1127)
        v["log_must"] = [x for x in v["log_must"] if not (isinstance(x, str) and ("remake3d" in x or "REMAKE_PICK" in x))]
    v["timeout"] = int(v.get("timeout", 600) * (1.6 if on else 1.0))
    v.pop("name", None)
    v.pop("path", None)
    v["desc"] = (f"Remake {'ON' if on else 'OFF'} (shipped-feature remake audit, REMAKE_COVERAGE.md): " +
                 v.get("desc", ""))
    if not (v.get("expect_shots") or v.get("log_must")):
        v["expect_shots"] = shots_of(s)[:1]
    return v


def main():
    check = "--check" in sys.argv
    want = {}
    entries = []
    for batch, group in ((STATES, GROUP), (STATES2, GROUP + "2"), (STATES3, GROUP + "3")):
        for feature, state, s in batch:
            key = f"{feature}.{state}"
            s["_group"] = group
            room = str((s.get("env") or {}).get("TTYD_MAP") or "gor_01").split(",")[0]
            for kind in ("gc", "rm"):
                want[f"rf_{key}__{kind}.json"] = variant(s, kind, key)
            note = s["desc"][:120]
            if s.get("_online"):  # (a row per player the remake reaches: <key>@<role>, its own stills)
                for p in players(s):
                    if p.get("role") in s["_online"]["rm"] + s["_online"]["root"] and shots_of(p):
                        entries.append({"key": f"rf_{key}@{p['role']}", "room": f"rf_{feature}", "map": room,
                                        "area": "feat", "state": f"{state}@{p['role']}", "story": 405,
                                        "cams": shots_of(p), "anymap": True, "note": note, "group": group})
                continue
            entries.append({"key": f"rf_{key}", "room": f"rf_{feature}", "map": room, "area": "feat",
                            "state": state, "story": 405, "cams": shots_of(s), "anymap": True, "note": note,
                            "group": group})
    old = {os.path.basename(p) for p in glob.glob(os.path.join(SCEN, "rf_*.json"))}
    if check:
        # (a pair is its base row as it is now: B()/L() read the base each run, so a base changed since the pair was
        # written leaves the pair behind (30 rf rows had drifted, rf_remix_v2 without its "until message typed"):
        # --check compares every file's text and fails on a stale one, so local_ci and the fast lane catch it)
        def text(v):
            return json.dumps(v, indent=1, ensure_ascii=False) + "\n"

        def have(p):
            return open(p, encoding="utf-8", newline="").read().replace("\r\n", "\n") if os.path.exists(p) else None
        stale = [fn for fn, v in want.items() if have(os.path.join(SCEN, fn)) != text(v)]
        plan = json.dumps({"rooms": 0, "features": len(entries), "entries": entries}, indent=1) + "\n"
        print(f"{len(want)} scenarios ({len(old & set(want))} kept, {len(set(want) - old)} new, "
              f"{len(old - set(want))} gone), {len(entries)} plan entries, "
              f"{sum(len(e['cams']) for e in entries)} stills")
        bad = stale + sorted(old - set(want)) + (["features_plan.json"] if have(PLAN) != plan else [])
        if bad:
            print(f"gen_remake_feat: out of date ({len(bad)}; run it): " + ", ".join(bad))
            sys.exit(1)
        return
    for fn in old - set(want):
        os.remove(os.path.join(SCEN, fn))
    for fn, v in want.items():
        with open(os.path.join(SCEN, fn), "w", encoding="utf-8", newline="\n") as f:
            json.dump(v, f, indent=1, ensure_ascii=False)
            f.write("\n")
    with open(PLAN, "w", encoding="utf-8", newline="\n") as f:
        json.dump({"rooms": 0, "features": len(entries), "entries": entries}, f, indent=1)
        f.write("\n")
    print(f"{len(want)} scenarios, {len(entries)} plan entries, {sum(len(e['cams']) for e in entries)} stills")


if __name__ == "__main__":
    main()
