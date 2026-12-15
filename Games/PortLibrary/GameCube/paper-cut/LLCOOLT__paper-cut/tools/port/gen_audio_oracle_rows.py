#!/usr/bin/env python3
"""Writes the audio oracle's coverage rows (tests/port/testpass/aoracle_*.json; docs/dev/AUDIO_ORACLE.md): for each
soundtrack source, every track's seam (a tour of the BGM table through the Jukebox, each looping file opened just
before its loop end: $TTYD_MUSIC_TOUR, $TTYD_MUSIC_NEAR_LOOP), and the scenes (room changes, a battle with its
intro, Think, win and the field back, the Start menu and a pause, a soundtrack change mid-track); a GameCube tour
(the loudness anchor) and one GameCube sanity scene; the common sound effects; the field moves' sounds (Mario,
the partners, Yoshi, Boat and Plane Mode: a GameCube baseline and a remake-sounds run each). Each row's "audio_oracle" is the
check. Rows for a source that isn't on this machine skip (its placeholder: {remakedir}, {spmdisc}, {ssgame},
{pm64rom}); the player's own music and the other soundtracks' folders are stand-in files made at test time
(tools/port/gen_test_music_wav.py: their references are themselves).

  gen_audio_oracle_rows.py [--check]     (--check: name the rows that would change, write nothing, exit 1 if any)

Rows tagged "release" (RELEASE) keep the tag here; hand edits to a generated row belong in this file.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(TREE, "tests", "port", "testpass")

HOLD = 480         # frames each tour track plays (8 s: 4 before its seam, 4 after)
NEAR = 4.0         # s before the loop end
FIRST = 900        # the tour's first frame
BGM_IDS = 0x106    # portBgmCount
CHUNKS = 4

AUDIO_ENV = {"TTYD_AUDIO_WAV": "{out}/audio.wav", "TTYD_AUDIO_RATE": 48000, "TTYD_MUSIC_LOG": 1}
QUIET = {"sfx_volume": 0, "ambience_volume": 0}
ANCHOR = "gc"  # (audio_oracle.py: the refs folder's gc_anchor.json, written by aoracle_tour_gc)

STANDINS_OWN = ["BGM_STG0_GOR1", "BGM_STG1_HEI1", "BGM_ZAKO_BATTLE1", "BGM_BATTLE_WIN1", "BGM_STG0_GOR2",
                "BGM_STG0_GOR3", "BGM_STG0_100DN1", "BGM_STG1_NOK1", "BGM_STG1_GON1", "BGM_CHUBOSS_BATTLE1",
                "BGM_BOSS_STG1_GONBABA1", "BGM_STG2_MRI1"]
STANDINS_MORE = ["Field_Port_Town", "Field_Grass", "Field_Castle", "Field_Cave", "battle/Normal_Fight",
                 "battle/Boss_Fight"]

SOURCES = {
    "remake": dict(env={"TTYD_REMAKE_MUSIC_DIR": "{remakedir}", "TTYD_REMAKE_ROOMS_DEV": 1},
                   settings={"remake_music": 1}, what="the Switch remake's soundtrack (the tester's extracted files)"),
    "spm": dict(env={"TTYD_LABS": "spm_link", "TTYD_SPM_SOURCE": "{spmdisc}"}, settings={"spm_music": 1},
                what="Super Paper Mario's soundtrack (the tester's disc, read in place)"),
    "ss": dict(env={"TTYD_LABS": "ss_link", "TTYD_SS_SOURCE": "{ssgame}"}, settings={"ss_music": 1},
               what="Sticker Star's soundtrack (the tester's linked game, read in place)"),
    "pm64": dict(env={"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": 1}, settings={"pm64_music": 1},
                 what="Paper Mario 64's songs (the tester's ROM, the port's own sequence player)"),
    "own": dict(env={}, settings={"custom_music": 1, "music_shuffle": 0},
                gen=[{"script": "tools/port/gen_test_music_wav.py",
                      "args": ["--seconds", 24, "--rate", 44100 if i % 2 else 48000, "--loop", "3.5,21.0"],
                      "dest": f"music/{t}.wav"} for i, t in enumerate(STANDINS_OWN)],
                what="the player's own music (stand-in WAVs made at test time, each with a smpl loop)"),
    "cs": dict(env={"TTYD_MORE_MUSIC": "log"}, settings={"more_music": 1, "custom_music": 0},
               gen=[{"script": "tools/port/gen_test_music_wav.py",
                     "args": ["--seconds", 24, "--rate", 48000, "--loop", "3.0,20.0"],
                     "dest": f"music/color_splash/{t}.wav"} for t in STANDINS_MORE],
               what="Color Splash's folder (stand-in WAVs: no Color Splash files on this machine)"),
    "tok": dict(env={"TTYD_MORE_MUSIC": "log"}, settings={"more_music": 2, "custom_music": 0},
                gen=[{"script": "tools/port/gen_test_music_wav.py",
                      "args": ["--seconds", 24, "--rate", 48000, "--loop", "3.0,20.0"],
                      "dest": f"music/origami_king/{t}.wav"} for t in STANDINS_MORE],
                what="The Origami King's folder (stand-in WAVs: no Origami King files on this machine)"),
}

# the remake's battle themes differ by area (remake_tracks: BGM_ZAKO_BATTLE1@tik,hei,las ...): a battle tour in each
# (the train's first car is rsh_00_a, _b or _c by time of day: a warp to "rsh_00" lands in rsh_00_a and never read
# as reached, so the row timed out)
REMAKE_AREAS = ["hei_01", "tik_01", "win_00", "mri_01", "tou_01", "gra_00", "jin_00", "muj_01", "dou_00", "eki_00",
                "bom_00", "las_00", "aji_00", "moo_00", "pik_00", "rsh_00_a"]
BATTLE_PREFIXES = "BGM_ZAKO,BGM_KOBOSS,BGM_CHUBOSS,BGM_BOSS,BGM_BATTLE"

SCENE_INPUT = ["wait_seq 2 3000", "wait_seq 4 1500", "wait_command mario 3000", "foe_hp 1", "wait_seq 2 6000",
               "until still 900", "wait 600", "practice warp hei_03", "wait_map hei_03 1200", "until still 900",
               "wait 300", "practice warp hei_04", "wait_map hei_04 1200", "until still 900", "wait 300",
               "practice warp hei_02", "wait_map hei_02 1200", "until still 900", "wait 300", "press start",
               "wait 120", "press b", "wait 120", "pause 500", "wait 300", "practice warp gor_01",
               "wait_map gor_01 1200", "until still 900", "wait 400", "practice warp gor_02", "wait_map gor_02 1200",
               "until still 900", "wait 400", "practice warp tik_01", "wait_map tik_01 1200", "until still 900",
               "wait 400", "practice warp gor_01", "wait_map gor_01 1200", "until still 900", "wait 400", "end"]
MUST_NOT = ["STUCK", "OSPanic", "\\[input\\] FAIL", "TWICE: "]

# the rows in the release regression's set (testpass.py run --group release): one per soundtrack's tour, scenes and
# the bosses' music; kept here so a regeneration never drops them
RELEASE = {"aoracle_tour_remake_1", "aoracle_tour_spm_1", "aoracle_tour_ss_1", "aoracle_tour_pm64_1",
           "aoracle_switch_remake", "aoracle_scene_tok", "aoracle_scene_gc", "aoracle_nostalgic_cs",
           "aoracle_boss_spm_bonechill", "aoracle_boss_ss_pokey"}
# the remake's sounds are louder than the game's on Mario's jumps (its own mix): their level only reported
# (the game's entry volume is 0 on Mario's jumps: silent on the GameCube, heard with remake sounds)
REMAKE_LEVEL_EXCEPT = ["SFX_MARIO_JUMP1", "SFX_MARIO_BATTLE_JUMP1"]
SFX_LEVELS_MUST = "^\\[sfx levels\\] the game's sounds measured: [1-9]"


def tag_release(name, groups):
    return groups + ["release"] if name in RELEASE else groups


def row(name, desc, env, settings, inp, oracle, groups, timeout, gen=None, exit_frames=None):
    r = {"desc": desc, "groups": tag_release(name, ["audio", "audio_oracle"] + groups), "versions": ["us"],
         "backend": "headless",
         "new": True, "env": dict(env), "settings": dict(settings), "input": inp,
         "log_must": ["^\\[input\\] end$"], "log_must_not": list(MUST_NOT), "timeout": timeout,
         "audio_oracle": oracle}
    if exit_frames:
        r["env"]["TTYD_EXIT_FRAMES"] = exit_frames
    if gen:
        r["user_gen"] = gen
    return name, r


def tours():
    out = []
    per = (BGM_IDS - 1 + CHUNKS - 1) // CHUNKS
    for src, s in SOURCES.items():
        chunks = [(1 + k * per, min(BGM_IDS - 1, (k + 1) * per)) for k in range(CHUNKS)] \
            if src in ("remake", "spm", "ss", "pm64") else [(1, BGM_IDS - 1)]
        for k, (a, b) in enumerate(chunks):
            frames = FIRST + (b - a + 1) * HOLD + 600
            env = dict(AUDIO_ENV, TTYD_MAP="gor_01", TTYD_STORY="405", TTYD_AUTO_TEXT="1",
                       TTYD_MUSIC_TOUR=f"{FIRST},{HOLD},{a},{b}", **s["env"])
            if src != "pm64":
                env["TTYD_MUSIC_NEAR_LOOP"] = NEAR
            oracle = {"anchor": ANCHOR, "need_music": True}
            if src not in ("pm64",):
                oracle["seams_min"] = 1
            if src == "pm64":
                oracle["pm64_dump"] = "{out}/pm64"
                env["TTYD_PM64_LOUDNESS"] = 150  # (long enough for most songs to reach their endless loop)
                env["TTYD_PM64_SONG_DUMP"] = "{out}/pm64"
            sfx = f"_{k + 1}" if len(chunks) > 1 else ""
            out.append(row(f"aoracle_tour_{src}{sfx}",
                           f"Audio oracle, every track's seam: {s['what']}, the BGM table's tracks {a}-{b} played in "
                           f"turn through the Jukebox ($TTYD_MUSIC_TOUR, {HOLD} frames each), each looping file opened "
                           f"{NEAR:.0f} s before its loop end ($TTYD_MUSIC_NEAR_LOOP; PM64's songs from their start, "
                           f"their seams checked on the offline render) in Rogueport's plaza; the 48 kHz mix checked "
                           f"against each file's reference (tools/port/audio_oracle.py): no track twice or restarted, "
                           f"every seam where the file's own metadata puts it with no click, the level against the "
                           f"GameCube anchor, no gap, clip or drift",
                           env, dict(QUIET, **s["settings"]), ["wait_seq 2 3000", f"wait {frames}", "end"], oracle,
                           ["aoracle_tour", f"aoracle_{src}"], 3600, s.get("gen"), frames + 3200))
            if src == "pm64":
                # (the song dump runs before the first frame: a 300 s watchdog)
                out[-1][1]["env"]["TTYD_WATCHDOG"] = "300"
    # the remake's per-area battle themes
    for m in REMAKE_AREAS:
        s = SOURCES["remake"]
        n = 40
        frames = FIRST + n * HOLD
        env = dict(AUDIO_ENV, TTYD_MAP=m, TTYD_STORY="405", TTYD_AUTO_TEXT="1",
                   TTYD_MUSIC_TOUR=f"{FIRST},{HOLD}", TTYD_MUSIC_TOUR_MATCH=BATTLE_PREFIXES,
                   TTYD_MUSIC_NEAR_LOOP=NEAR, **s["env"])
        out.append(row(f"aoracle_tour_remake_battles_{m.split('_')[0]}",
                       f"Audio oracle, the remake's battle themes as {m}'s area plays them (remake_tracks' per-area "
                       f"files: BGM_ZAKO_BATTLE1@{m[:3]} ...): the battle, boss and win tracks toured as "
                       f"aoracle_tour_remake's, each just before its seam",
                       env, dict(QUIET, **s["settings"]), ["wait_seq 2 3000", f"wait {frames}", "end"],
                       {"anchor": ANCHOR, "need_music": True}, ["aoracle_tour", "aoracle_remake"], 2400, None,
                       frames + 3200))
    # the GameCube's own: the anchor (each track's level), no references needed
    frames = FIRST + (BGM_IDS - 1) * HOLD + 600
    env = dict(AUDIO_ENV, TTYD_MAP="gor_01", TTYD_STORY="405", TTYD_AUTO_TEXT="1",
               TTYD_MUSIC_TOUR=f"{FIRST},{HOLD},1,{BGM_IDS - 1},1")
    out.append(row("aoracle_tour_gc", "Audio oracle, the loudness anchor: the GameCube soundtrack's every track played "
                   "in turn through the Jukebox, its level measured (LUFS over each track's hold, its first 1.5 s left "
                   "out) and written as the anchor the other soundtracks' tours compare with "
                   "(<refs>/gc_anchor.json; audio_oracle.py anchor)",
                   env, dict(QUIET), ["wait_seq 2 3000", f"wait {frames}", "end"],
                   {"music": False, "write_anchor": True}, ["aoracle_tour", "aoracle_gc"], 5400, None, frames + 3200))
    return out


def scenes():
    out = []
    for src, s in SOURCES.items():
        env = dict(AUDIO_ENV, TTYD_MAP="hei_02", TTYD_STORY="405", TTYD_PARTY="1", TTYD_AUTO_TEXT="1", TTYD_GOD="1",
                   TTYD_AUTO_BATTLE="1", TTYD_AUTO_BATTLE_TURNS="200", **s["env"])
        out.append(row(f"aoracle_scene_{src}",
                       f"Audio oracle, the scenes with {s['what']}: Petal Meadows (hei_02), a fight (the field theme "
                       f"held, the battle theme with its intro and Think layer, the win jingle, the field theme back), "
                       f"room changes (hei_03, hei_04, hei_02), the Start menu, a pause, Rogueport's rooms, the "
                       f"underground and back; the mix against each file's reference: never a track twice or "
                       f"restarted unasked, every seam heard right, no gap, clip or drift, the level against the "
                       f"GameCube anchor",
                       env, dict(QUIET, **s["settings"]), SCENE_INPUT, {"anchor": ANCHOR, "need_music": True},
                       ["aoracle_scene", f"aoracle_{src}"], 1200, s.get("gen"), 30000))
        # the soundtrack changed mid-track, twice: off (the game's own) and on again (the same file goes on)
        key, on = next(iter(s["settings"].items()))
        env2 = dict(AUDIO_ENV, TTYD_MAP="gor_01", TTYD_STORY="405", **s["env"])
        out.append(row(f"aoracle_switch_{src}",
                       f"Audio oracle, {s['what']} switched mid-track: Rogueport's plaza plays it, the setting off "
                       f"(the game's own stream back), on again, off and on once more; each start the right file, "
                       f"none twice, none from its top over itself",
                       env2, dict(QUIET, **s["settings"]),
                       ["press_until_control b 900", "wait 600", f"setting {key} 0", "wait 420", f"setting {key} {on}",
                        "wait 600", f"setting {key} 0", "wait 300", f"setting {key} {on}", "wait 600", "end"],
                       {"anchor": ANCHOR, "need_music": True, "other_sounds": True, "restart_ok": True},
                       ["aoracle_scene", f"aoracle_{src}"], 900, s.get("gen"), 6000))
    # Nostalgic Tunes: the badge worn with each soundtrack on (the disc's own music, no file of the soundtrack),
    # taken off 900 frames later (the soundtrack back at once)
    for src, s in SOURCES.items():
        env3 = dict(AUDIO_ENV, TTYD_MAP="gor_01", TTYD_STORY="405", TTYD_NOSTALGIC="wear,off:900", **s["env"])
        n, r = row(f"aoracle_nostalgic_{src}",
                   f"Audio oracle, Nostalgic Tunes with {s['what']}: the badge worn in Rogueport's plaza "
                   f"($TTYD_NOSTALGIC=wear,off:900): the disc's own plaza theme, none of the soundtrack's files; taken "
                   f"off 900 field frames later: the soundtrack's file at once, once, never over itself",
                   env3, dict(QUIET, **s["settings"]), ["press_until_control b 900", "wait 1500", "end"],
                   {"anchor": ANCHOR, "need_music": True, "other_sounds": True, "restart_ok": True,
                    "nostalgic": True}, ["aoracle_scene", "aoracle_nostalgic", f"aoracle_{src}"], 900,
                   s.get("gen"), 4000)
        r["log_must"] += ["^\\[nostalgic\\] worn: the disc's music plays",
                          "^\\[nostalgic\\] taken off: the soundtrack chosen plays"]
        out.append((n, r))
    # one GameCube sanity scene (its music is right; only clipping, silence and the log's TWICE)
    env = dict(AUDIO_ENV, TTYD_MAP="hei_02", TTYD_STORY="405", TTYD_PARTY="1", TTYD_AUTO_TEXT="1", TTYD_GOD="1",
               TTYD_AUTO_BATTLE="1", TTYD_AUTO_BATTLE_TURNS="200")
    out.append(row("aoracle_scene_gc", "Audio oracle, one GameCube sanity scene: the same scenes as aoracle_scene_* "
                   "with the game's own soundtrack; no clipping, no TWICE",
                   env, dict(QUIET), SCENE_INPUT, {"music": False}, ["aoracle_scene", "aoracle_gc"], 1200, None, 30000))
    return out


SFX_INPUT = ["press_until_control b 900", "wait 120",
             "press a", "wait 60", "press a", "wait 60", "press a", "wait 90",
             "press b", "wait 60", "press b", "wait 60", "press b", "wait 90",
             "press start", "wait 90", "press right", "wait 30", "press right", "wait 30", "press left", "wait 30",
             "press b", "wait 120", "end"]
SFX_SOURCES = {
    "gc": ({}, {}),
    "remake": ({"TTYD_REMAKE_MUSIC_DIR": "{remakedir}", "TTYD_REMAKE_ROOMS_DEV": 1, "TTYD_REMAKE_SFX": "1",
                "TTYD_REMAKE_SFX_DUMP": "{out}"},  # (each remake wave played, for the oracle to find in the mix)
               {"remake_music": 1}),
    "pm64": ({"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_SFX_LOG": 1}, {"pm64_sfx": 1, "pm64_sfx_general": 1}),
}


def sfx_spec(src, gc_row):
    """the GameCube run is the baseline (it only must not double a sound); the others must hear what it hears"""
    if src == "gc":
        return {"music": False, "sfx": True, "sfx_missing_share": 1.0}
    spec = {"music": False, "sfx": True, "sfx_baseline": gc_row}
    if src == "remake":
        spec["sfx_level_except"] = list(REMAKE_LEVEL_EXCEPT)
    return spec


def sfx_levels_must(src, named):
    """the remake rows also check the start's level scan ran (remake sounds at the game's level from their first
    play)"""
    if src == "remake":
        named[1]["log_must"].insert(0, SFX_LEVELS_MUST)
    return named


def sfx_rows():
    out = []
    for src, (e, st) in SFX_SOURCES.items():
        env = dict(AUDIO_ENV, TTYD_SFX_LOG=1, TTYD_MAP="gor_01", TTYD_STORY="405", **e)
        out.append(sfx_levels_must(src, row(f"aoracle_sfx_{src}",
                       f"Audio oracle, common sound effects ({src}): jumps, hammer swings, the Start menu opened, "
                       f"stepped through and closed in Rogueport's plaza, music and ambience at 0; every effect the "
                       f"game logs ($TTYD_SFX_LOG) has its onset in the mix, none heard twice",
                       env, dict({"music_volume": 0, "ambience_volume": 0}, **st), SFX_INPUT,
                       sfx_spec(src, "aoracle_sfx_gc"), ["aoracle_sfx", f"aoracle_{src}"], 600, None, 4000)))
        # a fight: the attack, damage, the menus and the win
        env2 = dict(AUDIO_ENV, TTYD_SFX_LOG=1, TTYD_MAP="hei_02", TTYD_STORY="405", TTYD_PARTY="1",
                    TTYD_AUTO_TEXT="1", TTYD_AUTO_BATTLE="1", TTYD_AUTO_BATTLE_TURNS="200", **e)
        out.append(sfx_levels_must(src, row(f"aoracle_sfx_battle_{src}",
                       f"Audio oracle, a fight's sound effects ({src}): Petal Meadows' first fight played out (Mario's "
                       f"attacks, the enemy's, damage, the menus, the win), music and ambience at 0; every logged "
                       f"effect heard once",
                       env2, dict({"music_volume": 0, "ambience_volume": 0}, **st),
                       ["wait_seq 2 3000", "wait_seq 4 1500", "wait_seq 2 9000", "wait 300", "end"],
                       sfx_spec(src, "aoracle_sfx_battle_gc"), ["aoracle_sfx", f"aoracle_{src}"], 900, None,
                                                   14000)))
    # PM64 jump and hammer on its own (pm64_sfx_jump, pm64_media.cpp), and PM64 sounds' Everywhere as saved before it
    # (pm64_sfx_general 1, pm64_sfx_jump never set: the jump and hammer with it). Petal Meadows (story 24): jumps and
    # hammer swings in the field, then its first fight's battle menu (the cursor moved and picked: the menu sounds
    # that Everywhere makes Paper Mario's), with a GameCube run of the same as their baseline
    env = dict(AUDIO_ENV, TTYD_SFX_LOG=1, TTYD_MAP="hei_00", TTYD_STORY="24")
    st = {"music_volume": 0, "ambience_volume": 0}
    inp = ["press_until_control b 900", "wait 60",
           "press a", "wait 60", "press a", "wait 60", "press a", "wait 90",
           "press b", "wait 60", "press b", "wait 60", "press b", "wait 90",
           "battle 0", "until battle menu 1800", "wait 30",
           "press down", "wait 30", "press up", "wait 30", "press a", "wait 40", "press a", "wait 50", "press a",
           "wait 300", "end"]
    out.append(row("aoracle_sfx_menu_gc",
                   "Audio oracle, the GameCube baseline of aoracle_sfx_pm64_jump and _everywhere: jumps and hammer "
                   "swings in Petal Meadows, then its first fight's battle menu (cursor moved, a jump picked), music "
                   "and ambience at 0; every logged effect heard, none twice",
                   env, st, inp, sfx_spec("gc", None), ["aoracle_sfx", "aoracle_gc"], 600, None, 4000))
    env = dict(env, **SFX_SOURCES["pm64"][0])
    jump = ["^\\[pm64sfx\\] SFX_MARIO_JUMP1 -> 0x\\w+ QUICK_PLAYER_JUMP ",
            "^\\[pm64sfx\\] SFX_MARIO_HAMMER_\\w+ -> 0x\\w+ HAMMER_"]
    menu = "^\\[pm64sfx\\] SFX_BTL_CURSOR_\\w+ -> 0x\\w+ MENU_"
    n, r = row("aoracle_sfx_pm64_jump",
               "Audio oracle, PM64 jump and hammer alone (pm64: pm64_sfx_jump 1, PM64 sounds Off): Mario's jumps and "
               "hammer swings in Petal Meadows are Paper Mario's, the battle menu's cursor stays the game's (logged, "
               "no PM64 menu sound armed); every logged effect has its onset in the mix, none twice",
               env, dict(st, pm64_sfx=0, pm64_sfx_general=0, pm64_sfx_jump=1), inp,
               sfx_spec("pm64", "aoracle_sfx_menu_gc"), ["aoracle_sfx", "aoracle_pm64", "pm64sfx"], 600, None, 4000)
    r["log_must"] += jump + ["^\\[sfx log\\] frame \\d+: SFX_BTL_CURSOR_"]
    r["log_must_not"] += ["^\\[pm64sfx\\] SFX_(BTL_|FILE_)?CURSOR_", "^\\[pm64sfx\\] SFX_COIN_"]
    out.append((n, r))
    n, r = row("aoracle_sfx_pm64_everywhere",
               "Audio oracle, PM64 sounds' Everywhere as saved before PM64 jump and hammer (pm64_sfx and "
               "pm64_sfx_general 1, pm64_sfx_jump never set): Mario's jumps and hammer swings in Petal Meadows and "
               "the battle menu's cursor are all Paper Mario's, as before; every logged effect has its onset in the "
               "mix, none twice",
               env, dict(st, pm64_sfx=1, pm64_sfx_general=1), inp,
               sfx_spec("pm64", "aoracle_sfx_menu_gc"), ["aoracle_sfx", "aoracle_pm64", "pm64sfx"], 600, None, 4000)
    r["log_must"] += jump + [menu]
    out.append((n, r))
    return out


# Mario's, the partners', Yoshi's and the paper modes' field sounds: each a GameCube baseline run and a remake-sounds
# run held to it (the sweep after playtest 4's silent Yoshi flutter)
_CIRCLE = [(100, 0), (92, 38), (71, 71), (38, 92), (0, 100), (-38, 92), (-71, 71), (-92, 38), (-100, 0), (-92, -38),
           (-71, -71), (-38, -92), (0, -100), (38, -92), (71, -71), (92, -38)]
_SPIN_JUMP = ["stick 50 0 10", "stick 50 0 13 a", "stick 50 0 2", "stick 50 0 2 a", "wait 200"]
_FOLD = ["press y", "wait 8", "wait 8", "wait 8", "wait 6", "wait 30"]
_FLUTTER = ["hold a 2", "through a"]
_YOSHI_LOG = ["^\\[party\\] field move: Yoshi \\(member 4\\)$", "^\\[party\\] Yoshi's flutter$",
              "^\\[party\\] field move over: Yoshi \\(member 4\\)$"]
_MOVES = [(1, "Goombella"), (2, "Koops"), (5, "Flurrie"), (4, "Yoshi"), (6, "Vivian"), (3, "Bobbery"),
          (7, "Ms\\. Mowz")]
_HELD = ("held as long: the sweep after playtest 4's silent Yoshi flutter")

FIELD = {
    "mario": dict(
        what="Mario's field moves in Petal Meadows: two spin jumps, two spin-hammer charges, Paper Mode and Tube Mode "
             "rolling right and left,",
        gc_tail=" the game's own sound effects",
        remake_tail=" the remake's sound effects on, music and ambience at 0; every effect the game logs heard, none "
                    "lost or far off against the GameCube run (aoracle_field_mario_gc), and the held loops "
                    "(SFX_MARIO_HIP_DROP1, SFX_MARIO_ROLL_MOVE1) " + _HELD,
        env={"TTYD_MAP": "hei_00", "TTYD_PARTY": "1"}, exit=5200, quick_swap=False, log=[],
        input=["press_until_control b 900", "give 0x7", "give 0x8", "give 0xA", "give 0xB", "give 0x2", "give 0x3",
               "goto -100 27 50", "wait 60"] + _SPIN_JUMP * 2 +
              ["hold b 150", "wait 120", "hold b 150", "wait 120", "goto -100 27 50", "wait 30", "hold r 20",
               "stick 60 0 30", "wait 90", "hold r 6"] +
              [f"stick {x} {y} 1 r" for x, y in _CIRCLE] * 4 +
              ["stick 100 0 150", "stick -100 0 150", "wait 60", "wait 10", "wait 200", "end"],
        oracle={"sfx_hold": ["^SFX_MARIO_HIP_DROP1$", "^SFX_MARIO_ROLL_MOVE1$"], "sfx_level_except": ["SFX_MARIO_JUMP1"],
                "sfx_ignore": "^SFX_FLD_NPC_", "sfx_hold_s": 2.5}),
    "moves": dict(
        what="every TTYD partner's field move in turn (partner_field_moves_ttyd's inputs: Goombella's tattle, Koops's "
             "shell, Flurrie's gust, Yoshi's ride and flutter, Vivian's hide, Bobbery's bomb, Ms. Mowz's sniff) in "
             "Rogueport's plaza with",
        gc_tail=" the game's own sound effects",
        remake_tail=" the remake's sound effects on, music and ambience at 0; every effect the game logs heard in the "
                    "mix, none lost or far off against the GameCube run (aoracle_field_moves_gc); left out: NPC steps "
                    "(the plaza's crowd, as aoracle_sfx_common_remake) and Koops's leap, the partner's MOVE2, "
                    "Vivian's SHADOW1_1 and Bobbery's fuse, the game's own sounds in both runs that the louder remake "
                    "sounds beside them hide from the onset finder; Flurrie's wind's level only reported (the game's "
                    "fades in, the remake's loop starts full)",
        env={"TTYD_MAP": "gor_01", "TTYD_PARTY": "1,2,5,4,6,3,7", "TTYD_AUTO_TEXT": "1"}, exit=12000,
        quick_swap=True,
        log=[x for m, n in _MOVES for x in
             ([f"^\\[party\\] field move: {n} \\(member {m}\\)$", f"^\\[party\\] field move over: {n} \\(member {m}\\)$"]
              if m != 4 else _YOSHI_LOG)],
        input=["wait_map gor_01 900", "press_until_control b 900", "wait 60", "press x", "wait 30",
               "press_until_control b 1500", "wait 30",
               "swap_to 2 600", "wait 40", "press x", "wait 24", "expect control 300", "wait 30",
               "swap_to 5 600", "wait 40", "press x", "wait 30", "expect control 300", "wait 30",
               "swap_to 4 600", "wait 40", "press x", "expect motion yoshi 90", "wait 30"] + _FLUTTER +
              ["wait 30", "wait 30", "release", "wait 60", "press x", "expect control 180", "wait 30",
               "swap_to 6 600", "wait 40", "press x", "wait 40", "wait 30", "press x", "expect control 180", "wait 30",
               "swap_to 3 600", "wait 40", "press x", "wait 30", "wait 150", "expect control 300", "wait 30",
               "swap_to 7 600", "wait 40", "press x", "wait 40", "expect control 400", "wait 30", "end"],
        oracle={"sfx_level_except": ["SFX_MARIO_JUMP1", "SFX_PARTY_CLAUD_WIND1"],
                "sfx_hold": ["^SFX_PARTY_CLAUD_WIND1$", "^SFX_PARTY_YOSH_JUMP1$"],
                "sfx_ignore": "^SFX_FLD_NPC_|^SFX_PARTY_PNK_LEAP1$|^SFX_PARTY_MOVE2$|^SFX_PARTY_VIVIAN_SHADOW1_1$|"
                              "^SFX_PARTY_PBM_FUSE1$"}),
    "yoshi": dict(
        what="Yoshi's field ability: Mario mounts him, runs right, flutters (A held in the air), runs left, flutters "
             "again and gets off in Rogueport's plaza with",
        gc_tail=" the game's own sound effects",
        remake_tail=" the remake's sound effects on, music and ambience at 0; every effect the game logs heard in the "
                    "mix, none lost or far off against the GameCube run (aoracle_field_yoshi_gc): playtest 4, Yoshi's "
                    "flutter silent with remake sounds on",
        env={"TTYD_MAP": "gor_01", "TTYD_PARTY": "4"}, exit=3000, quick_swap=True, log=_YOSHI_LOG,
        input=["wait_map gor_01 900", "press_until_control b 900", "wait 60", "swap_to 4 600", "wait 40", "press x",
               "expect motion yoshi 90", "wait 40", "stick 127 0 90", "wait 30"] + _FLUTTER +
              ["wait 70", "release", "wait 60", "stick -127 0 60", "wait 20"] + _FLUTTER +
              ["wait 70", "release", "wait 60", "press x", "expect control 180", "wait 60", "end"],
        oracle={"sfx_expect": ["^SFX_PARTY_YOSH_RIDE1$", "^SFX_PARTY_YOSH_JUMP1$"],
                "sfx_level_except": ["SFX_MARIO_JUMP1"], "sfx_hold": ["^SFX_PARTY_YOSH_JUMP1$"],
                "sfx_ignore": "^SFX_FLD_NPC_"}),
    "boat": dict(
        what="Boat Mode from the sewers' boat panel (tik_02, as cosmetic_paper_boat): folded, sailed right, back left, "
             "turned,",
        gc_tail=" the game's own sound effects",
        remake_tail=" the remake's sound effects on, music and ambience at 0; every effect the game logs heard, none "
                    "lost or far off against the GameCube run (aoracle_field_boat_gc), and the held loops "
                    "(SFX_MARIO_SHIP1) " + _HELD,
        env={"TTYD_MAP": "gor_01", "TTYD_PARTY": "1"}, exit=3100, quick_swap=False, log=[],
        input=["wait 60", "give 0x5", "practice warp tik_02 w_bero_1", "wait_map tik_02 900", "wait 90", "goto ue_1",
               "wait 30"] + _FOLD +
              ["stick 100 0 180", "stick -100 0 60", "stick 0 100 40", "wait 30", "wait 10", "wait 240", "end"],
        oracle={"sfx_hold": ["^SFX_MARIO_SHIP1$"], "sfx_level_except": ["SFX_MARIO_JUMP1"],
                "sfx_ignore": "^SFX_FLD_NPC_"}),
    "plane": dict(
        what="Plane Mode from the sewers' panel (tik_04, as cosmetic_paper_plane): folded, taking off, gliding and "
             "dipping,",
        gc_tail=" the game's own sound effects",
        remake_tail=" the remake's sound effects on, music and ambience at 0; every effect the game logs heard, none "
                    "lost or far off against the GameCube run (aoracle_field_plane_gc), and the held loops "
                    "(SFX_MARIO_AIRPLANE2) " + _HELD,
        env={"TTYD_MAP": "tik_04", "TTYD_PARTY": "1"}, exit=1500, quick_swap=False, log=[],
        input=["wait 60", "give 0x4", "goto a_hikou", "wait 30"] + _FOLD +
              ["wait 30", "stick 0 -60 30", "wait 60", "wait 30", "wait 10", "end"],
        oracle={"sfx_hold": ["^SFX_MARIO_AIRPLANE2$"], "sfx_level_except": ["SFX_MARIO_JUMP1"],
                "sfx_ignore": "^SFX_FLD_NPC_"}),
}


def field_rows():
    out = []
    for k, f in FIELD.items():
        for src in ("gc", "remake"):
            env = {**AUDIO_ENV, "TTYD_SFX_LOG": 1, "TTYD_MAP": f["env"]["TTYD_MAP"], "TTYD_STORY": "405",
                   **{x: v for x, v in f["env"].items() if x != "TTYD_MAP"},
                   "TTYD_EXIT_FRAMES": f["exit"], "TTYD_GOD": "1"}
            st = {"music_volume": 0, "ambience_volume": 0}
            if f["quick_swap"]:
                st["quick_swap"] = 1
            st.update(background_input=1, skip_any_scene=1)
            if src == "gc":
                env["TTYD_REMAKE_SFX"] = "0"
                st["remake_sfx_on"] = 0
                desc = (f"Audio oracle, {f['what']}{f['gc_tail']}, music and ambience at 0: the baseline for "
                        f"aoracle_field_{k}_remake")
                oracle = sfx_spec("gc", None)
                groups = ["aoracle_sfx", "aoracle_gc"]
            else:
                env.update(TTYD_REMAKE_MUSIC_DIR="{remakedir}", TTYD_REMAKE_SFX="1", TTYD_REMAKE_SFX_LOG="1",
                           TTYD_REMAKE_SFX_DUMP="{out}")
                st.update(remake_music=1, remake_sfx_on=1)
                desc = f"Audio oracle, {f['what']}{f['remake_tail']}"
                oracle = dict({"music": False, "sfx": True, "sfx_baseline": f"aoracle_field_{k}_gc"}, **f["oracle"])
                groups = ["aoracle_sfx", "aoracle_remake", "remake_sfx"]
            n, r = row(f"aoracle_field_{k}_{src}", desc, env, st, list(f["input"]), oracle, groups, 600)
            r["log_must"] = list(f["log"]) + r["log_must"]
            if src == "remake":
                r["log_must_not"].append("(?<! 0 )can't be read")
            out.append((n, r))
    return out


def boss_table(src, kind):
    """(boss name, row key, its theme's stream, its low-HP theme's or None) from the bosses' own table
    (port/src/aurora/<kind>_bosses_aurora.c kBoss): the rows follow the code's mapping, and the oracle checks it"""
    import re
    text = open(os.path.join(TREE, "port", "src", "aurora", f"{kind}_bosses_aurora.c"), encoding="utf-8").read()
    body = text[text.index("kBoss[B_COUNT] = {"):]
    body = body[:body.index("\n};")]
    if kind == "spm":
        return [(m.group(1), m.group(2)[5:], m.group(3), None)
                for m in re.finditer(r'\{"([^"]+)", "(spmb_\w+)".*?"(btl_\w+)"', body, re.S)]
    return [(m.group(1), m.group(2)[4:], m.group(3), m.group(4))
            for m in re.finditer(r'\{"([^"]+)", "(ssb_\w+)".*?"(STRM_BGM_\w+)",\s*(?:"(STRM_BGM_\w+)"|NULL)', body,
                                 re.S)]


def boss_rows():
    """each Super Paper Mario and Sticker Star boss fight (its spmb_fight_/ssb_fight_ row, the music heard): its own
    theme from the linked game's streams all through the fight (its kBoss stream: started with the fight, looped, never
    twice), Sticker Star's low-HP theme from the boss's half-HP line on, and the field's music back after. The fights
    are the Aurora backend's (the bosses' models): offscreen, as their own rows"""
    out = []
    for kind, base_prefix, group in (("spm", "spmb_fight_", "aoracle_spm"), ("ss", "ssb_fight_", "aoracle_ss")):
        for boss, key, theme, pinch in boss_table(None, kind):
            bp = os.path.join(OUT, base_prefix + key + ".json")
            if not os.path.exists(bp):
                continue
            base = json.load(open(bp, encoding="utf-8"))
            pat = (lambda f: "/" + f + r"[^/]*\.brstm$") if kind == "spm" else (lambda f: "/" + f + r"\.bcstm$")
            hold = [{"file": pat(theme), "min_s": 20, "returns": True}]
            what = f"{theme}"
            if pinch:
                hold.append({"file": pat(pinch), "min_s": 3})
                what += f", then {pinch} from its half-HP line"
            r = {"desc": f"Audio oracle, {boss}'s fight ({base_prefix}{key}'s, the music heard): {what} all through "
                         f"it, looped, never twice, with no gap or restart at the switch, and the field's music back "
                         f"after (kBoss in {kind}_bosses_aurora.c)",
                 # (not in audio_oracle, the headless sweep's group: these need the Aurora build's bosses)
                 "groups": tag_release(f"aoracle_boss_{kind}_{key}", ["audio", "aoracle_boss", group]),
                 "versions": ["us"],
                 "backend": base.get("backend", "offscreen"), "new": True,
                 # (Aurora's own capture: the device's frames as made, 48 kHz stereo; TTYD_AUDIO_WAV is headless's)
                 "env": dict(base["env"], TTYD_SURROUND_WAV="{out}/audio.wav", TTYD_MUSIC_LOG=1),
                 "settings": dict(base["settings"], **QUIET),
                 "input": [x for x in base["input"] if not x.startswith("shot ")],
                 "log_must": base["log_must"], "log_must_not": list(base["log_must_not"]) + ["TWICE: "],
                 "timeout": base.get("timeout", 2400),
                 "audio_oracle": {"anchor": ANCHOR, "need_music": True, "hold": hold}}
            out.append((f"aoracle_boss_{kind}_{key}", r))
    return out


def main():
    check = "--check" in sys.argv
    rows = tours() + scenes() + sfx_rows() + field_rows() + boss_rows()
    changed = 0
    for name, r in rows:
        p = os.path.join(OUT, name + ".json")
        text = json.dumps(r, indent=1, ensure_ascii=False) + "\n"
        old = open(p, encoding="utf-8").read() if os.path.exists(p) else None
        if old != text:
            changed += 1
            if check:
                print(f"  {name}: {'new' if old is None else 'would change'}")
            else:
                open(p, "w", encoding="utf-8", newline="\n").write(text)
    print(f"{len(rows)} rows, {changed} {'would change' if check else 'written'}")
    if check and changed:
        sys.exit(1)


if __name__ == "__main__":
    main()
