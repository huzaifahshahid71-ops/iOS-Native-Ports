#!/usr/bin/env python3
"""Writes the placement rows (tests/port/testpass/place_*.json): every room where Paper Cut stands one of its own
people (the PM64 partners about the world and in Star Haven, the modes' hosts, the guides, sellers, readers, the
partners at home...), entered as a player enters it, with every such feature on, so each person is seen where
it stands and beside whoever else stands there. Each row: the entry still, the game's lists (`where npcs`, hits,
map objects: for a top-down picture), then for each of ours a walk up to it, a still beside it and its talk. The
room's stand check (port/include/port/world_npc_clear.h) fails a row on any of ours "MISPLACED": off the floor, in a
counter, against or in one line toward the camera with one of the game's people, or out of Mario's walk.

    python3 tools/port/gen_placement_rows.py
"""
import json
import os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
OUT = os.path.join(ROOT, "tests", "port", "testpass")

# every feature that stands someone in a room, on
SETTINGS = {
    "window_w": 1280, "window_h": 720, "widescreen": 1, "background_input": 1, "skip_any_scene": 1,
    "world_entrances": 1, "wanted_posters": 1, "photo_jobs": 1, "prince_mush": 1,
    "pg_boo_quiz": 1, "pg_newsletter": 1, "pg_buy_tokens": 1, "pg_rawk_hawk": 1, "pg_pit_whacka": 1,
    "field_trials": 1, "pm64_partners": 1, "pm64_met_all": 1, "pm64_join": 0, "pm64_npcs": 1,
    "pm64_badges": 1, "ss_things": 1, "pc_badges": 1, "badge_builder": 1, "player_troubles": 1,
    # (0.7.0's defaults audit turned these off for a new install; the rows were written with them on)
    "partners_home": 1, "field_study": 1, "parlor_league": 1, "zess_orders": 1, "treasure_maps": 1,
    "troubles_more": 1, "pit_return": 1, "pg_dark_boo": 1, "moon_cannon": 1,
}
LABS = "all,-pm64_integration"
# a Player Trouble taken (its requester stands in its room): $TTYD_TROUBLE_TEST, $TTYD_TROUBLE_REQUESTER
def REQ(k):
    return {"TTYD_TROUBLE_TEST": "deliver", "TTYD_TROUBLE_REQUESTER": str(k)}
REMAKE = {"remake_models_on": 1, "remake_maps_on": 1}

# (row, map[,entrance], story, party, our people expected there (talked to in turn), extra env, extra settings)
# the party's first is the one out (a partner at home stands in town only while not out)
GOD = {"TTYD_GOD": "1", "TTYD_GOD_POWER": "10", "TTYD_AUTO_BATTLE": "1"}
ROOMS = [
    ("gor_01", "gor_01,s_bero", 405, "2,1,3,4,5,6,7",
     ["pc_guide", "pc_wp_toad", "pc_sj_reporter", "pg_news_editor", "pc_merchant", "pc_we_stage"], {}, {}),
    ("gor_01_haven", "gor_01,s_bero", 405, "2,1,3,4,5,6,7", [], {"TTYD_LABS": "all"}, {}),
    ("gor_02", "gor_02,w_bero", 405, "2,1,3,4,5,6,7", ["pc_home_1", "pc_pm64_np4"], {}, {}),
    ("gor_03", "gor_03,e_bero", 405, "2,1,3,4,5,6,7", ["pb_usher", "pc_home_7", "pg_token_seller"], {}, {}),
    ("gor_00", "gor_00,n_bero", 405, "2,1,3,4,5,6,7", ["pc_home_3"], {}, {}),
    ("tik_01", "tik_01,dokan_2", 405, "2,1,3,4,5,6,7", ["pc_trial_coach"], {}, {}),
    ("tik_05", "tik_05,e_bero", 405, "2,1,3,4,5,6,7", ["pc_we_door"], {}, {}),
    ("tik_06", "tik_06,e_bero", 405, "2,1,3,4,5,6,7", ["pc_we_pit"], {}, {}),
    ("tik_hv", "tik_hv,e_bero", 405, "2,1,3,4,5,6,7", ["pc_pm64_rowf", "pc_ssth_toad", "pc_pm64_dj_master"],
     {"TTYD_LABS": "all"},
     {}),
    ("tik_hv_partners", "tik_hv,e_bero", 405, "2,1,3,4,5,6,7", ["pc_pm64_rowf"],
     {"TTYD_LABS": "all", "TTYD_PM64_HAVEN_TEST": "1"}, {"pm64_npcs": 0}),
    ("tou_01", "tou_01", 405, "2,1,3,4,5,6,7", ["pc_pm64_np7", "pc_home_4"], {}, {}),
    ("tou_02", "tou_02,s_bero", 405, "2,1,3,4,5,6,7", ["pc_we_clerk"], {}, {}),
    # Prince Mush stands in the hall (tou_04, prince_mush_aurora.c's HALL), once Jolene's trouble is done and his
    # challenge came (the flags b2_prince_mush sets)
    ("tou_04", "tou_04,e_bero", 405, "2,1,3,4,5,6,7", ["pc_mu_prince"], {"TTYD_GSWF": "5387,7032,7033"}, {}),
    ("tou_08", "tou_08,n_bero", 405, "2,1,3,4,5,6,7", ["pg_rawk_hawk"], {}, {}),
    ("nok_00", "nok_00,w_bero", 405, "1,2,3,4,5,6,7", ["pc_pm64_np1"], {}, {}),
    ("nok_01", "nok_01,w_bero", 405, "1,2,3,4,5,6,7", ["pc_home_2"], {}, {}),
    ("usu_00", "usu_00,e_bero", 405, "2,1,3,4,5,6,7", ["pc_pm64_np5", "pc_home_6"], {}, {}),
    ("jin_00", "jin_00", 405, "2,1,3,4,5,6,7", ["pc_pm64_np8", "pg_quiz_boo"], {"TTYD_GSWF": "2226"}, {}),
    ("gra_06", "gra_06,sw_bero", 405, "2,1,3,4,5,6,7", ["pc_pm64_np8"], {}, {}),
    ("win_03", "win_03,w_bero", 405, "2,1,3,4,5,6,7", ["pc_home_5"], {}, {}),
    # the Player Troubles' requesters, one a row (each with every other feature of its room on)
    ("req_gor_01_toad", "gor_01,s_bero", 405, "2,1,3,4,5,6,7", ["pc_ptr_client"], REQ(0), {}),
    ("req_gor_01_toadette", "gor_01,s_bero", 405, "2,1,3,4,5,6,7", ["pc_ptr_client"], REQ(1), {}),
    ("req_nok_00_toad", "nok_00,w_bero", 405, "1,2,3,4,5,6,7", ["pc_ptr_client"], REQ(2), {}),
    ("req_nok_00_toadette", "nok_00,w_bero", 405, "1,2,3,4,5,6,7", ["pc_ptr_client"], REQ(3), {}),
    ("req_tou_01", "tou_01", 405, "2,1,3,4,5,6,7", ["pc_ptr_client"], REQ(4), {}),
    ("req_usu_00", "usu_00,e_bero", 405, "2,1,3,4,5,6,7", ["pc_ptr_client"], REQ(5), {}),
    ("req_jin_00", "jin_00", 405, "2,1,3,4,5,6,7", ["pc_ptr_client"], dict(REQ(6), TTYD_GSWF="2226"), {}),
    ("req_gor_03", "gor_03,e_bero", 405, "2,1,3,4,5,6,7", [],
     REQ(7), {}),  # (upstairs in Don Pianta's office, through the parlor's door: no walk there, the log's audit only)
    ("muj_01", "muj_01,w_bero", 405, "2,1,3,4,5,6,7", ["pc_pm64_np2"], {}, {}),
    ("mri_00", "mri_00,w_bero", 405, "2,1,3,4,5,6,7", ["pc_pm64_np6"], {}, {}),
    ("bom_01", "bom_01,e_bero", 405, "2,1,3,4,5,6,7", ["pc_pm64_np3"], {}, {}),
]
# remake look (the remake rooms and models) on the Rogueport and hub rooms
REMAKE_ROOMS = ["gor_01", "gor_02", "gor_03", "gor_00", "tik_05", "tik_06", "tou_01", "tou_02", "nok_00", "usu_00",
                "jin_00", "muj_01", "tou_04", "mri_00", "bom_01", "tik_01", "nok_01", "gra_06", "win_03", "req_gor_01_toad",
                "req_gor_01_toadette", "req_nok_00_toad", "req_nok_00_toadette", "req_tou_01", "req_usu_00", "req_jin_00",
                "req_gor_03"]


def survey(row, mp, story, party, people, env_extra, set_extra, remake):
    env = {"TTYD_MAP": mp, "TTYD_STORY": str(story), "TTYD_PARTY": party, "TTYD_LABS": LABS,
           "TTYD_PM64_ROM": "{pm64rom}", "TTYD_SPM_SOURCE": "{spmdisc}", "TTYD_SS_SOURCE": "{ssgame}",
           "TTYD_EXIT_FRAMES": 4000 + 1500 * len(people)}
    env.update(GOD)  # (a foe that walks into Mario: the battle won at once, the row goes on)
    # (the stand check's walk: each of ours reached on foot from where Mario came in, port/world_npc_clear.h)
    env["TTYD_WORLDNPC_REACH"] = "1"
    env.update(env_extra)
    settings = dict(SETTINGS)
    settings.update(set_extra)
    if remake:
        settings.update(REMAKE)
        env.update({"TTYD_REMAKE_ROOT": "{remakedir}", "TTYD_REMAKE_ROOMS_DEV": "1", "TTYD_REMAKE_TEXPACK": "0"})
    inp = ["wait_seq 2 3000", "press_until_control b 3000", "until still 900", "wait 240", "where", "where npcs",
           "where hits", "where mobjs", "shot entry"]
    for name in people:
        tag = name.replace("pc_", "").replace("pg_", "").replace("pb_", "")
        inp += [f"walk_to npc {name} 900", "wait 20", "where", f"shot at_{tag}", "press a", "wait 70",
                f"shot talk_{tag}", "press_until_control b 1200", "wait 40"]
    inp += ["where npcs", "end"]
    s = {
        "desc": f"Placement: {row}{' (remake look)' if remake else ''}, every feature that stands someone here on: "
                "the entry still, the room's people, hits and objects, then each of ours walked up to and talked to",
        "groups": ["placement", "placement_remake" if remake else "placement_gc"],
        "versions": ["us"],
        "backend": "offscreen",
        "settings": settings,
        "env": env,
        "input": inp,
        "expect_shots": ["entry"],
        # each of ours on the floor, clear of the game's people (also as the camera looks) and walked up to
        "log_must_not": [r"\[worldnpc\] MISPLACED"],
        "new": True,
        "timeout": 420,
    }
    name = f"place_{row}{'_rm' if remake else ''}"
    with open(os.path.join(OUT, name + ".json"), "w", newline="\n") as f:
        json.dump(s, f, indent=1)
        f.write("\n")
    return name


def main():
    names = []
    for row, mp, story, party, people, env_extra, set_extra in ROOMS:
        names.append(survey(row, mp, story, party, people, env_extra, set_extra, False))
        if row in REMAKE_ROOMS:
            names.append(survey(row, mp, story, party, people, env_extra, set_extra, True))
    print(f"{len(names)} placement rows")


if __name__ == "__main__":
    main()
