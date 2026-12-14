#!/usr/bin/env python3
"""Writes the upgrade test's scenarios (tests/port/testpass/upgrade_*.json, group "upgrade"): a player on 0.5.1
who installs this release keeps everything, and can go back.

  python tools/port/gen_upgrade_rows.py

The rows, in run order (each starts from the one before's user folder, "user_from"):
  upgrade_051_make_1..5   on the 0.5.1 reference build (tree "ref051": $TTYD_REF051_TREE, else ttyd-port-ref051
                          beside this checkout): a player's folder as 0.5.1 writes it. A new file (file 1, saved at
                          Rogueport's plaza Save Block), three later story points (files 2-4, each a full-run
                          checkpoint loaded and saved by 0.5.1), settings changed across every tab (keys, pad
                          buttons, look, sound, rules, the remake's changes, two settings 0.6.0 cut), mods (a
                          disc-tree mod, a texture pack mod, a text mod, a Lua mod turned off with its options, a
                          language pack in use, loose textures), online's name and server, Archipelago and
                          randomizer files, a photo, and whatever 0.5.1 keeps of its own (stats, achievements,
                          the save library, backups)
  upgrade_060_files       this release on that folder, as a player starts it (no house Labs): the file select,
                          file 1 loaded at its place and saved again; the settings as read (settings_dump.txt)
  upgrade_060_slot2..4    this release loads files 2-4 from the 0.5.1 card: each at its place and story (load only:
                          chained so that upgrade_check runs after them)
  upgrade_051_back        the 0.5.1 build again on the folder this release wrote (going back): file 1 loads
  upgrade_check           tools/port/upgrade_compare.py over every row above: nothing lost (files, mods, their
                          order and switches, settings by value), each file where 0.5.1 left it, and back again

tests/port/upgrade/0.5.1/user is the planted part (mods, online.txt, archipelago.json, randomizer.json): files
in the form 0.5.1 writes them, which its runs here then read and keep. Everything else is 0.5.1's own writing.
"""
import json
import os

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "tests", "port", "testpass")
GROUPS = ["upgrade"]

# Settings changed from 0.5.1's defaults in every part of the page (0.5.1's table: settings_table on the ref051
# tree). Values a later row checks by value in this release and back in 0.5.1. Left out: those that move Mario
# or time the scripted menus (walk boost, run speed, skip scenes, text speed), the window and the backend.
SETTINGS = {
    # the fixed fields
    "ff_speed": 5, "volume": 80, "rumble_strength": 60, "overlay_clock": 1, "tex_filter": 1, "ac_cue": 1,
    "touch_opacity": 70, "touch_size": 130, "mute_unfocused": 1,
    # keys and buttons
    "bind_photo_key": 21, "bind_photo_key2": 30, "bind_quick_swap_pad": 9, "bind_screenshot_key": 70,
    "bind_rewind_pad": 12, "key2_a": 4, "pad2_b_p1": 3, "bind_digital_triggers_p1": 1, "menu_swap_confirm": 1,
    # look
    "colorblind": 2, "colorblind_strength": 70, "bloom": 2, "button_prompts": 3, "hud_theme": 3, "aspect_ratio": 2,
    "hud_scale": 110, "text_scale": 120, "paper_shadows": 1, "paper_edges": 1, "cosmetic_cap": 3,
    "cosmetic_cap_rgb": 1193046, "cosmetic_partner": 5, "costume": 2, "page_turn": 2, "input_display": 1,
    "supersample": 1, "lod_bias": 2, "texture_pack_memory": 2,
    # sound
    "sfx_volume": 70, "music_volume": 60, "ambience_volume": 40, "pm64_music": 1, "music_shuffle": 1,
    # play and rules
    "captions": 1, "speedrun_timer": 2, "autosave": 2, "battle_speed": 1, "battle_grades": 1, "enemy_variants": 1,
    "battle_recap": 2, "quick_swap": 1, "bigger_bag": 1, "partner_revive": 1, "difficulty": 2,
    "difficulty_enemy_hp": 150, "ac_attack_assist": 2, "fast_battle_menus": 1, "fast_travel": 1, "coin_multiplier": 2,
    "walk_boost_speed": 177, "collectible_tracker": 2, "jukebox": 1, "rules_lottery": 1, "less_flashing": 1,
    "remake_pipe_a": 1, "remake_warp_pipes": 1, "rewind": 1, "rewind_seconds": 20, "save_backups": 8,
    "remix_seed": 4242, "paper_tower_seed": 777, "new_game_plus_from": 2, "crowd_cooldown": 40, "directors_cut": 1,
    "tts": 1, "tts_rate": 2, "fun_big_heads": 1, "mouse_camera_speed": 7, "menu_speed": 2, "launcher_style": 1,
    "interp_replay": 1, "luigi_high_jump": 0,
    # online (Direct connection: a 0.5.1 setting that 0.6.0 put behind an Experimental switch)
    "online_direct": 1,
    # cut in 0.6.0 (Paper-thin, Luigi's voice for Mario): kept in the file for a player who goes back
    "fun_paper_thin": 1, "fun_luigi_voice": 1,
    # the menus in a language pack's language (pseudo_ru; Russian is built in from 0.6.0): 1 + 6 built-in
    # languages + the first pack, and the pack by its code ("ru", tr.cpp's codeKey)
    "menu_language": 7, "menu_language_pack": 1213488161,
}
# set by the last 0.5.1 row: they change how Mario looks and moves, so not before the scripted saves
LATE_SETTINGS = {"playable_luigi": 1}

CARD = "USA/Card A/01-G8ME-mariost_save_file.gci"
# files 2-4: full-run checkpoints (tests/port/full_run/checkpoints), each loaded and saved by 0.5.1
STORY_FILES = [(2, "06_petalburg"), (3, "40_glitzville"), (4, "77_station")]
WHERE = r"^\[input\] where: map '\w+', Mario at"
SAVE_BLOCK = ["wait 60", "hold right 90", "hold up 45", "press a", "wait 300", "press a", "wait 200", "press a",
              "wait 200", "press a", "wait 200", "shot b1_prompt", "press a", "wait 200", "press a", "wait 300",
              "shot b2_saving", "press a", "wait 400", "shot b3_saved", "press a", "wait 200", "press a", "wait 200",
              "shot b4_done"]


def row(name, desc, **kw):
    s = {"desc": desc, "groups": GROUPS, "versions": ["us"]}
    s.update(kw)
    return name, s


def rows():
    out = []
    out.append(row(
        "upgrade_051_make_1",
        "upgrade, 0.5.1 side: the 0.5.1 reference build (tree ref051) on a fresh folder with the planted mods, "
        "online, Archipelago and randomizer files (tests/port/upgrade/0.5.1/user) and settings changed across "
        "every tab: creates the card and a new file 1, saved at name entry (save_new_file.txt)",
        tree="ref051",
        user_files=["tests/port/upgrade/0.5.1/user/", "examples/mods/hello-text>mods/hello-text",
                    "examples/mods/lua-crowded-fields>mods/lua-crowded-fields",
                    "tests/port/langpack/pseudo_ru>mods/pseudo_ru"],
        settings=SETTINGS,
        env={"TTYD_LABS": None},
        input="tests/port/input/save_new_file.txt",
        expect_shots=["s2_created", "s5_saved", "s5_prologue"],
        log_must=[r"mods: test\.upgrade-overlay 1\.0: 1 files", r"mods: test\.upgrade-texpack 1\.0: 0 files, 1 textures",
                  r"mods: dev\.ttyd\.hello-text 1\.0: "],
        log_must_not=[r"mods: dev\.ttyd\.lua-crowded-fields 1\.0: "],
        timeout=300))
    out.append(row(
        "upgrade_051_make_2",
        "upgrade, 0.5.1 side: file 1 taken to Rogueport's plaza and saved at its Save Block; a photo taken "
        "(the player's screenshot, Photos)",
        tree="ref051", user_from="upgrade_051_make_1",
        env={"TTYD_LABS": None, "TTYD_MAP": "gor_01", "TTYD_EXIT_FRAMES": 60, "TTYD_USER_SHOT": "200"},
        input=SAVE_BLOCK + ["wait 60", "where", "end"],
        expect_shots=["b3_saved", "b4_done"],
        log_must=[WHERE.replace(r"\w+", "gor_01", 1)],
        timeout=300))
    prev = "upgrade_051_make_2"
    for slot, seg in STORY_FILES:
        name = f"upgrade_051_make_{slot + 1}"
        last = slot == STORY_FILES[-1][0]
        s = dict(
            tree="ref051", user_from=prev,
            user_gen=[{"script": "tools/port/full_run_card.py", "args": [seg], "dest": "start.gci"}],
            env={"TTYD_LABS": None, "TTYD_LOAD_SAVE": "{out}/user/start.gci", "TTYD_LOAD_SAVE_SLOT": str(slot - 1),
                 "TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 3000},
            input=["wait_seq 2 3000", "press_until_control b 1500", "wait 60", "where", "save", "wait 60",
                   "shot saved", "end"],
            expect_shots=["saved"],
            log_must=[r"\[warp\] save start\.gci", WHERE],
            timeout=300)
        if last:
            s["settings"] = LATE_SETTINGS
        out.append(row(name, f"upgrade, 0.5.1 side: the full run's {seg} checkpoint loaded as file {slot} and saved "
                       "there by 0.5.1 (input save: as a Save Block does)" + ("; Play as Luigi set" if last else ""),
                       **s))
        prev = name
    made = prev
    out.append(row(
        "upgrade_060_files",
        "upgrade: this release starts on the folder 0.5.1 wrote (no house Labs: as a player's), the title, the file "
        "select with 0.5.1's four files, file 1 loaded at Rogueport's plaza and saved again; the settings as this "
        "release reads them (settings_dump.txt) for upgrade_check",
        user_from=made,
        env={"TTYD_LABS": None, "TTYD_SETTINGS_DUMP": "{out}/settings_dump.txt", "TTYD_SETTINGS_SAVE_AT_END": "1"},
        input=["press_until_seq a 1 4800", "press_until_seq start 6 1200", "wait 600", "shot l1_files",
               "press a", "wait 300", "shot l1_list", "press_until_map a gor_01 3000", "wait 300", "shot l2_loaded", "where", "save", "wait 120", "end"],
        expect_shots=["l1_files", "l1_list", "l2_loaded"],
        log_must=[WHERE.replace(r"\w+", "gor_01", 1), r"mods: test\.upgrade-overlay 1\.0: 1 files",
                  r"mods: test\.upgrade-texpack 1\.0: 0 files, 1 textures", r"mods: dev\.ttyd\.hello-text 1\.0: "],
        log_must_not=[r"mods: dev\.ttyd\.lua-crowded-fields 1\.0: "],
        file_must={"settings_dump.txt": [r"^\w+\tonline_direct\t1\t"]},
        timeout=300))
    prev = "upgrade_060_files"
    for slot, seg in STORY_FILES:
        out.append(row(
            f"upgrade_060_slot{slot}",
            f"upgrade: this release loads file {slot} of 0.5.1's card ({seg}, saved by 0.5.1): at the place and "
            "story 0.5.1 saved it (upgrade_check compares the where lines)",
            user_from=prev,
            # (the save warp loads a card's first valid file: file N taken out of 0.5.1's card on its own)
            user_gen=[{"script": "tools/port/mp_card.py", "dest": f"file{slot}.gci",
                       "args": ["@" + CARD, "--slot", str(slot - 1), "--region", "{version}"]}],
            env={"TTYD_LABS": None, "TTYD_LOAD_SAVE": f"{{out}}/user/file{slot}.gci", "TTYD_LOAD_SAVE_SLOT": str(slot - 1),
                 "TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 3000},
            input=["wait_seq 2 3000", "press_until_control b 1500", "wait 60", "where", "shot loaded", "end"],
            expect_shots=["loaded"],
            log_must=[WHERE, rf"\[warp\] save file{slot}\.gci"],
            timeout=300))
        prev = f"upgrade_060_slot{slot}"
    out.append(row(
        "upgrade_051_back",
        "upgrade, going back: the 0.5.1 build on the folder this release wrote (upgrade_060_files: its settings, "
        "file 1 saved again by it): the file select, file 1 loads at Rogueport's plaza; the settings as 0.5.1 reads "
        "them (settings_dump.txt) for upgrade_check",
        tree="ref051", user_from=prev,
        env={"TTYD_LABS": None, "TTYD_SETTINGS_DUMP": "{out}/settings_dump.txt"},
        input=["press_until_seq a 1 4800", "press_until_seq start 6 1200", "wait 600", "shot l1_files",
               "press a", "wait 300", "shot l1_list", "press_until_map a gor_01 3000", "wait 300", "shot l2_loaded", "where", "end"],
        expect_shots=["l1_files", "l1_list", "l2_loaded"],
        log_must=[WHERE.replace(r"\w+", "gor_01", 1)],
        timeout=300))
    after = ["upgrade_051_make_%d" % (s + 1) for s, _ in STORY_FILES] + \
            ["upgrade_060_slot%d" % s for s, _ in STORY_FILES] + ["upgrade_051_back"]
    out.append(row(
        "upgrade_check",
        "upgrade: tools/port/upgrade_compare.py over the rows above (upgrade_compare.txt): every file 0.5.1 wrote is "
        "still there after this release ran (mods, their order, switches and options, online, Archipelago, the "
        "randomizer, photos, stats, achievements, the card), every setting kept by value (or migrated), files 1-4 "
        "where 0.5.1 saved them, and 0.5.1 again reads what this release wrote",
        backend="headless", user_from="upgrade_051_back",
        user_gen=[{"script": "tools/port/upgrade_compare.py", "dest": "upgrade_compare.txt",
                   "args": ["{repo}/local-docs/testpass/{run}", "{version}", "{tree}"]}],
        env={"TTYD_MAP": "gor_01", "TTYD_EXIT_FRAMES": 30},
        file_must={"user/upgrade_compare.txt": [r"^RESULT ok$"]},
        file_must_not={"user/upgrade_compare.txt": [r"^FAIL "]},
        timeout=120))
    return out


def main():
    for name, s in rows():
        with open(os.path.join(OUT, name + ".json"), "w", newline="\n") as f:
            json.dump(s, f, indent=1, ensure_ascii=False)
            f.write("\n")
        print(name)


if __name__ == "__main__":
    main()
