#!/usr/bin/env python3
"""Room-change music rows for every soundtrack, checked by the audio oracle (docs/dev/AUDIO_ORACLE.md).

"The soundtrack overlaying on itself when you change rooms": each soundtrack walked through real loading zones and
doors (not warps), between rooms with the same track and with different ones, quickly back and forth across a zone,
out of a fight and straight through a zone, down a pipe and the gold Star Haven pipe, fast travel, and a room change
while the music fades out. The 48 kHz mix goes to the oracle: no track twice (two copies at once) or restarted.

Two rows per soundtrack: roomchg_town_<src> (Rogueport's rooms, the Star Haven pipe) and roomchg_trip_<src> (fast
travel to Petalburg, the zones to Petal Meadows, a fight, a pipe there and back). Written to tests/port/testpass/.
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import gen_audio_oracle_rows as G  # noqa: E402

OUT = os.path.join(HERE, "..", "..", "tests", "port", "testpass")

OWN = G.STANDINS_OWN + ["BGM_STG0_TIK1", "BGM_STG0_TIK2", "BGM_STG1_HEI2", "BGM_BATTLE_WIN2", "BGM_STG0_HOSHI1",
                        "BGM_STG0_GOR4"]


def own_gen(tracks):
    return [{"script": "tools/port/gen_test_music_wav.py",
             "args": ["--seconds", 24, "--rate", 44100 if i % 2 else 48000, "--loop", "3.5,21.0"],
             "dest": f"music/{t}.wav"} for i, t in enumerate(tracks)]


R = G.SOURCES["remake"]
SOURCES = {
    "gc": dict(env={}, settings={}, oracle={"music": False}, what="the game's own soundtrack"),
    "own": dict(env={}, settings={"custom_music": 1, "music_shuffle": 0}, gen=own_gen(OWN),
                what="the player's own music (stand-in WAVs, each with a smpl loop)"),
    "shuffle": dict(env={}, settings={"music_shuffle": 1, "custom_music": 0}, oracle={"music": False},
                    what="the game's own, shuffled"),
    "bothshuffle": dict(env={}, settings={"music_shuffle": 1, "custom_music": 1, "music_shuffle_custom": 1},
                        gen=own_gen(OWN), oracle={"other_sounds": True},
                        what="the player's own and the game's, shuffled"),
    "pm64": dict(env={"TTYD_PM64_LOG": 1}, settings={"pm64_music": 1}, what="Paper Mario 64's"),
    "pm64area": dict(env={"TTYD_PM64_LOG": 1}, settings={"pm64_music": 2}, oracle={"other_sounds": True},
                     what="Paper Mario 64's and the game's, by area"),
    "remake": dict(env=dict(R["env"]), settings={"remake_music": 1}, what="the remake's"),
    "remakearea": dict(env=dict(R["env"]), settings={"remake_music": 2}, oracle={"other_sounds": True},
                       what="the remake's and the game's, by area"),
    "spm": dict(env=dict(G.SOURCES["spm"]["env"]), settings={"spm_music": 1}, what="Super Paper Mario's"),
    "ss": dict(env=dict(G.SOURCES["ss"]["env"]), settings={"ss_music": 1}, what="Sticker Star's"),
    # a place's own pick differing from the soundtrack: the remake's, Rogueport's square its game's own track,
    # Petal Meadows the remake's Petalburg file (the pick by its file name): the zone between them one file on
    "place": dict(env=dict(R["env"], TTYD_PLACE_MUSIC_CODE="PCPLACES1 remake STG0_GOR1==|STG1_HEI1=BGM_FLD_Village_S1_opus"),
                  settings={"remake_music": 1, "place_music": 1}, oracle={"other_sounds": True},
                  what="the remake's with places' own picks (Rogueport's square the game's own, Petal Meadows "
                       "Petalburg's file)"),
}

SETTLE = ["press_until_control b 1500", "wait 240"]


def zone(exit_, room, settle=True):
    # (walk_to is "reached" as the map's name changes; the room is there once Mario has control again: a quick
    # turn leaves at once, a settled one listens a while)
    return [f"walk_to {exit_} 1800", f"wait_map {room} 1500"] + (SETTLE if settle else ["press_until_control b 900"])


TOWN = (["wait_seq 2 3000"] + SETTLE + ["wait 300"]
        # the same track, through the zones: the plaza, the east side, back
        + zone("e_bero", "gor_02") + zone("w_bero", "gor_01")
        # quick back and forth across a zone (each new room left as soon as it's there)
        + zone("e_bero", "gor_02", False) + zone("w_bero", "gor_01", False)
        + zone("e_bero", "gor_02", False) + zone("w_bero", "gor_01") + ["wait 120"]
        # the harbour and the west side
        + zone("s_bero", "gor_00") + zone("n_bero", "gor_01")
        # (the plaza's west way is up a step walk_to can't climb: a warp to the west side, then its zone back)
        + ["practice warp gor_03", "wait_map gor_03 1500"] + SETTLE + zone("e_bero", "gor_01")
        # (the gold Star Haven pipe: Star Haven's room is made by the renderer's build, not the headless one, so it is
        # not in these rows)
        + ["wait 600", "end"])

TRIP = (["wait_seq 2 3000"] + SETTLE
        # down the underground's pipe to Petal Meadows (another track)
        + ["until still 900", "goto dokan", "wait 30", "hold down 40", "press_until_map a hei_00 1800"] + SETTLE
        # its rooms east to the meadow (the same track) and on
        + zone("e_bero", "hei_13") + zone("e_bero", "hei_01")
        # a fight, won; out through the zone the moment the field is back (its music coming back up)
        + ["fight 6000 any", "wait_seq 2 3000", "press_until_control b 900"]
        + zone("e_bero", "nok_00", False)
        # quick back and forth across a zone between two tracks: each room left as soon as it's there, the last
        # one's music still fading out
        + zone("w_bero", "hei_01", False) + zone("e_bero", "nok_00", False) + zone("w_bero", "hei_01", False)
        + zone("e_bero", "nok_00")
        # fast travel from Petalburg back to Rogueport (another track again)
        + ["travel 0", "wait_map gor_01 1800"] + SETTLE + ["wait 600", "end"])

# fast travel from the Journal's map as a player does it: the glove rests on the place (its music plays softly:
# Music on the map), then the trip (the map closes: the room's own track asked back, then the new room's). The map's
# UI is the Aurora backend's; map_music plays its music headless
def map_trip(area, hub, room):
    # (the trip asked from the map, then the map closed: as the Journal's travel page does it)
    return ([f"map_music {area}", "wait 300", f"travel {hub}", "map_music -", f"wait_map {room} 1800"] + SETTLE
            + ["wait 600"])


# the map opened and closed again without a trip: the room's own track back where it was (Music carries on's way
# for the game's own streams; a file kept paused under the place's)
MAPBACK = (["wait_seq 2 3000"] + SETTLE + ["wait 420", "map_music nok", "wait 300", "map_music hei", "wait 300",
                                            "map_music -", "wait 900", "map_music gor", "wait 200", "map_music nok",
                                            "wait 200", "map_music -", "wait 900", "end"])


MAPTRAVEL = (["wait_seq 2 3000"] + SETTLE + ["wait 300"]
             + map_trip("nok", 1, "nok_00")      # the glove on the place travelled to
             + map_trip("gor", 0, "gor_01")
             + map_trip("hei", 1, "nok_00")      # on another place than the one travelled to
             + map_trip("nok", 0, "gor_01") + ["end"])


def door(x, z):
    # (a house's door in the room at x, z (its front to the south): in from just outside facing it, a while inside, out
    # again from just inside facing it)
    return ["until still 900", f"goto {x} 0 {z + 35}", "wait 20", "hold up 30", "press a", "wait 300",
            "until still 900", "hold left 20", "press a", "wait 300"]


# doors: Rogueport's houses (the room stays; the remake's town plays another of its stems inside), then Glitzville's
# front gate into the Glitz Pit's lobby (another room and track) and back through its zone, then quickly
DOORS = (["wait_seq 2 3000"] + SETTLE + ["wait 300"]
         + door(-114, -95) + door(106, -95)
         + ["practice warp tou_01", "wait_map tou_01 1500"] + SETTLE
         + ["until still 900"] + zone("a_door_mon", "tou_02")
         + zone("s_bero", "tou_01")
         + ["until still 900"] + zone("a_door_mon", "tou_02", False) + zone("s_bero", "tou_01") + ["wait 600", "end"])

# the gold Star Haven pipe (the renderer's build makes Star Haven's room): down from the plaza, a while there, back
# through its east way
HAVEN = (["wait_seq 2 3000"] + SETTLE + ["wait 300", "until still 900", "goto 350 60 410", "wait 40", "hold down 40",
                                         "wait_map tik_hv 1200", "until still 900", "press_until_control a 1800",
                                         "wait 360"]
         + zone("e_bero", "gor_01") + ["wait 600", "end"])


def journal_open():
    return ["until still 900", "press_until_menu start 600", "wait 60", "press right", "wait 20", "press right",
            "wait 20", "press right", "wait 20", "press right", "wait 20", "press a", "wait 40", "press a"]


# the Journal's map itself (the renderer's build): the glove on a place (its music softly), its rooms' page, a room,
# its way, the trip; back; then the map left without a trip (the room's own track back where it was)
def journal_trip(area):
    return (journal_open() + [f"wait_journal_map {area} 600", "wait 300", "press a", "wait 90", "press a", "wait 60",
                              "press a", "wait 60", "wait_seq 2 3000"] + SETTLE + ["wait 600"])


JOURNAL = (["wait_seq 2 3000"] + SETTLE + ["wait 300"] + journal_trip("nok") + journal_trip("gor")
           + journal_open() + ["wait_journal_map hei 600", "wait 300", "wait_journal_map nok 600", "wait 300",
                               "press b", "wait 40", "press b", "wait 40", "press b", "wait 40",
                               "press_until_control b 900", "wait 900", "end"])

# the Pianta Parlor (gor_03's house 2): its door holds the town's track on channel 0 and plays the parlor's on channel
# 1 until its door out. A trip from inside (fast travel, a practice warp) never goes through that door: the parlor's
# music used to play on over every room after, the next room's beside it (playtest 3, 12-11). From inside each time:
# fast travel to Rogueport (the same area: the town's track back), to Petalburg (another area), a practice warp to
# the underground; "where bgm" after each: one channel heard, the room's own
def parlor_trip(go, room):
    return (["until still 900", "goto A_ie_02_f1_doa_l01", "wait 20", "hold up 30", "press a", "wait 400",
             "where bgm"] + go + [f"wait_map {room} 1800"] + SETTLE + ["wait 300", "where bgm"])


PARLOR = (["wait_seq 2 3000"] + SETTLE + ["wait 120"]
          + parlor_trip(["travel 0"], "gor_01")
          + ["practice warp gor_03", "wait_map gor_03 1500"] + SETTLE + parlor_trip(["travel 1"], "nok_00")
          + ["practice warp gor_03", "wait_map gor_03 1500"] + SETTLE
          + parlor_trip(["practice warp tik_01"], "tik_01") + ["end"])
PARLOR_MUST = ["^\\[input\\] where bgm: 1 heard: \\S+ \\(channel 1\\)$",
               "^\\[music\\] the port's map change: \\S+ on channel 1 out, channel 0's held \\S+$",
               "^\\[input\\] where bgm: 1 heard: \\S+ \\(channel 0\\)$"]
PARLOR_MUST_NOT = ["^\\[input\\] where bgm: [02] heard"]

REMAKE_ROOMS = {"remake_rooms": 2}


def rows():
    out = []
    for src, s in SOURCES.items():
        for kind, inp, start, text, backend, extra in (
                ("doors", DOORS, "gor_01", "doors: two of Rogueport's houses in and out (the room stays; the "
                 "remake's town another stem inside), Glitzville's gate into the Glitz Pit's lobby and back through "
                 "its zone, then again at once", "headless", {}),
                ("haven", HAVEN, "gor_01", "the gold Star Haven pipe down from the plaza and back through Star "
                 "Haven's east way (the renderer's build: it makes Star Haven's room)", "offscreen", {}),
                ("journal", JOURNAL, "gor_01", "fast travel through the Journal's map itself (the renderer's build): "
                 "the glove on Petalburg, its rooms' page, the trip; back to Rogueport; the map left without a trip",
                 "offscreen", {}),
                ("rmtown", TOWN, "gor_01", "the remake's rooms (Remake rooms on): Rogueport through its zones, "
                 "quickly back and forth, the harbour, the west side", "offscreen", REMAKE_ROOMS),
                ("rmtrip", TRIP, "tik_02", "the remake's rooms (Remake rooms on): the underground's pipe to Petal "
                 "Meadows, its zones, a fight and out at once, quickly back and forth to Petalburg, fast travel home",
                 "offscreen", REMAKE_ROOMS),
                ("rmdoors", DOORS, "gor_01", "the remake's rooms (Remake rooms on): Rogueport's house doors and "
                 "Glitzville's gate", "offscreen", REMAKE_ROOMS),
                ("town", TOWN, "gor_01", "Rogueport through its zones: the plaza to the east side and back (the "
                 "same track), quickly back and forth across that zone, the harbour and the west side and back",
                 "headless", {}),
                ("trip", TRIP, "tik_02", "the underground's pipe down to Petal Meadows (another track), its "
                 "zones on to the meadow (the same track), a fight won and out through the zone to Petalburg at once, "
                 "quickly back and forth between Petalburg and the meadow (a room left while its music fades), fast "
                 "travel back to Rogueport", "headless", {}),
                ("map", MAPTRAVEL, "gor_01", "fast travel from the Journal's map as a player does it (map_music: the "
                 "map's music headless): the glove rests on Petalburg (its music plays softly), the map closes and "
                 "the trip there; back to Rogueport the same way; then each with the glove on another place than "
                 "the one travelled to", "headless", {}),
                ("parlor", PARLOR, "gor_03", "trips from inside the Pianta Parlor (its music on channel 1 over the "
                 "town's held track): fast travel to Rogueport's square, to Petalburg, a practice warp to the "
                 "underground; after each only the new room's track heard (where bgm), the parlor's gone",
                 "headless", {}),
                ("mapback", MAPBACK, "gor_01", "the Journal's map opened and closed without a trip (map_music: the "
                 "map's music headless): the glove on Petalburg, then Petal Meadows, the map closed (the room's own "
                 "track back where it was, not from its top); again from the square's own place", "headless", {})):
            if kind.startswith("rm") and src not in ("remake", "remakearea"):
                continue  # (the remake's rooms: with its soundtrack, and with it by area)
            env = dict(G.AUDIO_ENV, TTYD_MAP=start, TTYD_STORY="405", TTYD_PARTY="1", TTYD_AUTO_TEXT="1",
                       TTYD_GOD="1", TTYD_AUTO_BATTLE="1", TTYD_AUTO_BATTLE_TURNS="200",
                       TTYD_PM64_ROM="{pm64rom}", TTYD_GSW="2026:1", TTYD_PM64_LOG=1)
            env.update(s["env"])
            if extra:
                env["TTYD_REMAKE_ROOT"] = "{remakedir}"
            labs = [x for x in env.get("TTYD_LABS", "").split(",") if x] + ["pm64_integration"]
            env["TTYD_LABS"] = ",".join(labs)
            settings = dict(G.QUIET, music_map_preview=1, fast_travel=1, pm64_join=0, pm64_partners=1, pm64_met_all=1, **s["settings"])
            settings.update(extra)
            oracle = {"anchor": G.ANCHOR, "need_music": True}
            oracle.update(s.get("oracle", {}))
            if src == "bothshuffle" or src in ("pm64area", "remakearea") and kind in (
                    "town", "mapback", "doors", "haven", "journal", "rmtown", "rmdoors", "parlor"):
                oracle["need_music"] = False  # (Rogueport is one of the areas with the game's own)
            if src in ("pm64", "pm64area") and backend == "headless":
                # (each song the row plays rendered offline by the port's own sequencer, its reference: Star Haven's
                # song is in no tour's dump)
                env["TTYD_PM64_SONG_DUMP"] = "{out}/pm64"
                env["TTYD_PM64_LOUDNESS"] = 150
                oracle["pm64_dump"] = "{out}/pm64"
            if kind in ("map", "mapback", "journal"):
                oracle["resume_s"] = 12  # (the room's track back where it was, a place's on into the trip)
            if oracle.get("music") is False:
                oracle = {"music": False}
            name, r = G.row(f"roomchg_{kind}_{src}",
                            f"Room changes with {s['what']}: {text}. The 48 kHz mix against each file's reference "
                            f"(tools/port/audio_oracle.py): never a track twice (two copies at once) or restarted "
                            f"over itself; the log never says TWICE",
                            env, settings, list(inp), oracle, ["roomchg", f"roomchg_{src}"], 1500, s.get("gen"),
                            24000)
            r["backend"] = backend
            if backend != "headless":
                r["env"]["SDL_WINDOW_ACTIVATE_WHEN_SHOWN"] = "0"
                r["env"]["TTYD_SURROUND_WAV"] = "{out}/audio.wav"  # (the renderer's build records its mix there)
                if r["audio_oracle"].get("music") is not False:
                    # (that recording is at 32 kHz: a file's place in it is found to within 10 ms, not the 48 kHz
                    # mix's 6; roomchg_rmtown_remake's town file, steady to 0.03 ms in it, read as +-10 ms "jumps")
                    r["audio_oracle"]["cont_ms"] = 12
            if kind == "parlor":
                r["log_must"] += PARLOR_MUST
                r["log_must_not"] += PARLOR_MUST_NOT
            out.append((name, r))
            if kind == "trip" and src in ("remake", "place", "spm", "own", "pm64"):
                # the music through the 32 kHz mixer (a device at 32 kHz, the headphones' 3D, a clip's sound)
                r2 = json.loads(json.dumps(r))
                r2["env"]["TTYD_AUDIO_RATE"] = 32000
                r2["desc"] = r2["desc"].replace("The 48 kHz mix", "Through the 32 kHz mixer, the mix")
                out.append((f"roomchg_trip32_{src}", r2))
    return out


def main():
    for name, r in rows():
        with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
            json.dump(r, f, indent=1, ensure_ascii=False)
            f.write("\n")
        print(name)


if __name__ == "__main__":
    main()
