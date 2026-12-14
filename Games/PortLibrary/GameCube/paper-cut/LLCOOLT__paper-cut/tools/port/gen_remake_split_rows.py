#!/usr/bin/env python3
"""The remake look in three (port/settings/features/remake_look.cpp): rows for Remake characters alone (A: the
remake's characters, enemies, items and effects on the GameCube's rooms and battle stages, with Remake menus) and with
Remake rooms (A+B), in the field, in battle, the Start menu and the HUD, at 16:9 and at a phone's 19.5:9; Remake menus
turned off, on and off again mid-session (an iPhone report: off, the remake's icons still drew beside the GameCube's),
with no remake 2D set registered while it is off; then each row on and off against the others (characters without
menus, menus without characters, rooms without characters), each row's Custom pieces, Remake rooms' lighter and its
lighting off, Auto's pick from the hardware and its step down after measuring, and the saved settings of the two rows
before carried over. Rows in the new numbers (remake_levels_060 set: 0 Off, 1 Auto, 2 On, 3 On, lighter, 4 Custom;
the menus 0 Off, 1 On, 2 Custom). Writes tests/port/testpass/rmsplit_*.json.
   python tools/port/gen_remake_split_rows.py"""
import json
import os

OUT = os.path.join(os.path.dirname(__file__), "..", "..", "tests", "port", "testpass")
GROUP = "remake_split"
# (name, map, story, where to stand: the bright plaza, Petal Meadows (blocks), Twilight Town (dusk))
ROOMS = [("gor_01", "405", (-60, 40)), ("hei_01", "70", (-66, 20)), ("usu_00", "405", (-60, 40))]
ASPECTS = {"169": {}, "phone": {"aspect_ratio": 6, "window_w": 1266, "window_h": 585}}  # (PORT_ASPECT_WINDOW)
NEW = {"remake_levels_060": 1}  # (the three rows' numbers: no carry-over from the rows before)
A_ONLY = dict(NEW, remake_look=2, remake_menus=1, remake_rooms=0)
A_B = dict(NEW, remake_look=2, remake_menus=1, remake_rooms=2)
CHAR = r"^\[remake3d\] \S+: \d+ bones, \d+ shapes"
MARIO = r"^\[remake3d\] MAR\.bfres\.zst: \d+ bones"
SETS = r"^\[remake (icons|ui)\] set registered"
NO_ROOM = [r"\[remake3d\] placement: ", r"\[remake3d\] probes: "]
BATTLE_ENV = {"TTYD_AUTO_TEXT": "1", "TTYD_AUTO_BATTLE": "1", "TTYD_AUTO_BATTLE_TURNS": "200",
              "TTYD_AUTO_BATTLE_HOLD": "120", "TTYD_GOD": "1"}
OPEN_ROW = ["press_until_menu start 600", "wait 50", "press_until_tab right settings 600", "wait 20", "press a",
            "wait 60"]
CLOSE = ["back", "wait 30", "back", "wait 30", "back", "wait 30", "back", "wait 60", "press_until_control b 900",
         "wait 60"]
MENU = ["press_until_menu start 600", "wait 60"]
MENU_SHUT = ["press b", "wait 40", "press_until_control b 900", "wait 40"]
FIELD = ["wait_seq 2 3000", "press_until_control b 1500", "until still 600", "wait 30", "shot field"]
CRASH = [r"\*\*\* crash", r"texture_replacement: (failed to load|could not)"]
GOR = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405"}


def row(name, desc, env, settings, inp, shots, must, must_not, timeout=420, prepared=True):
    s = {"desc": desc, "groups": [GROUP], "versions": ["us"], "new": True, "backend": "offscreen",
         "env": dict({"TTYD_REMAKE_ROOT": "{remakedir}", "TTYD_REMAKE_MODEL_LOG": "1", "TTYD_EXIT_FRAMES": 30000,
                      "TTYD_PARTY": "1"}, **env),
         "settings": dict({"background_input": 1, "playable_luigi": 0}, **settings),
         "input": inp + ["where", "end"], "expect_shots": shots,
         "log_must": must + [r"^\[input\] end$"], "log_must_not": must_not + CRASH, "timeout": timeout}
    if prepared:
        s["user_from"] = "remake2d_prepare"  # (the remake's 2D sets made: the menus' rows can show them)
        s = {k: s[k] for k in ("desc", "groups", "versions", "new", "backend", "user_from", "env", "settings",
                               "input", "expect_shots", "log_must", "log_must_not", "timeout")}
    with open(os.path.join(OUT, f"rmsplit_{name}.json"), "w", encoding="utf-8", newline="\n") as f:
        json.dump(s, f, indent=1, ensure_ascii=False)
        f.write("\n")


def combo(name, desc, settings, must, must_not, env=None):
    """a combination in Rogueport's plaza: the field, then the Start menu"""
    row(name, desc, dict(GOR, **(env or {})), settings, FIELD + MENU + ["shot menu"] + MENU_SHUT,
        ["field", "menu"], must, must_not)


def main():
    for aspect, look in ASPECTS.items():
        for m, story, (wx, wz) in ROOMS:
            row(f"a_{m}_{aspect}",
                f"Remake characters alone, with Remake menus ({aspect}): {m}, the GameCube's room (its map objects "
                f"the GameCube's too) with the remake's Mario and partner, lit by the room's own light; the HUD; the "
                f"Start menu's icons",
                {"TTYD_MAP": m, "TTYD_STORY": story}, dict(A_ONLY, **look),
                ["wait_seq 2 3000", "press_until_control b 1500", "until still 600", "wait 30", "shot field",
                 f"walk_to {wx} {wz} 200", "wait 30", "shot field2"] + MENU + ["shot menu"] + MENU_SHUT,
                ["field", "field2", "menu"], [CHAR], [p + m for p in NO_ROOM])
        row(f"ab_gor_01_{aspect}",
            f"Remake characters, menus and rooms ({aspect}): Rogueport's plaza as the remake builds it, "
            f"its objects placed, the remake's characters in it",
            dict(GOR), dict(A_B, **look),
            ["wait_seq 2 3000", "press_until_control b 1500", "until still 600", "wait 30", "shot field"] + MENU +
            ["shot menu"] + MENU_SHUT, ["field", "menu"], [CHAR, r"\[remake3d\] placement: gor_01, \d+ objects"], [])
        for tag, sets, must, must_not in (("a", A_ONLY, [CHAR], [r"\[remake3d\] placement: hei_01",
                                                                 r"\[remake3d\] probes: hei_01"]),
                                          ("ab", A_B, [CHAR, r"\[remake3d\] placement: hei_01, \d+ objects"], [])):
            row(f"{tag}_battle_{aspect}",
                f"Remake {'characters alone' if tag == 'a' else 'characters and rooms'} "
                f"({aspect}): a battle from Petal Meadows (hei_01): "
                f"{'the GameCube stage with the remake characters, lit by the stage' if tag == 'a' else 'the remake stage'}"
                f"; the battle menu's icons",
                dict({"TTYD_MAP": "hei_01", "TTYD_STORY": "70"}, **BATTLE_ENV), dict(sets, skip_any_scene=1, **look),
                ["wait_seq 2 3000", "press_until_control b 1500", "wait 120", "battle 0", "wait_seq 4 1500",
                 "wait_command mario 3000", "wait 60", "shot battle", "foe_hp 1", "wait_seq 2 30000", "wait 120",
                 "shot field_after"], ["battle", "field_after"], must, must_not, timeout=900)
    # Remake menus On -> Off -> On, mid-session: no remake 2D set registered while it is off (the doubled icons), and
    # the sets back once it is on again
    off_window = (r"(?s)set Remake menus: Off[^\n]*\n(?:(?!\[remake look\] menus off\n).)*"
                  r"\[remake (icons|ui)\] set registered")
    toggles = [r"\[pause\] set Remake menus: Off \(0\)$", r"^\[remake look\] menus off$",
               r"\[pause\] set Remake menus: On \(1\)$",
               r"(?s)\[remake look\] menus off\n.*\[remake ui\] set registered.*\[remake look\] menus on\n"]
    env = dict(GOR, TTYD_PAUSE_ROW="Graphics/Remake look and HD/Remake menus")
    row("toggle_field",
        "Remake menus On -> Off -> On in the field (Start > Settings > Graphics): off, only the GameCube's icons and "
        "HUD (none doubled: an iPhone report), and no remake 2D set registered; on again, the remake's back",
        env, A_ONLY,
        ["wait_seq 2 3000", "press_until_control b 1500", "until still 600", "wait 30", "shot on1"] + MENU +
        ["shot menu_on1"] + MENU_SHUT + OPEN_ROW + ["press left", "wait 30"] + CLOSE + ["shot off"] + MENU +
        ["shot menu_off"] + MENU_SHUT + OPEN_ROW + ["press right", "wait 30"] + CLOSE + ["shot on2"] + MENU +
        ["shot menu_on2"] + MENU_SHUT,
        ["on1", "menu_on1", "off", "menu_off", "on2", "menu_on2"], toggles, [off_window], timeout=600)
    row("toggle_battle",
        "Remake menus On -> Off -> On around battles from Petal Meadows (hei_01): a battle with it on, one with it "
        "off (only the GameCube's battle icons and HUD, none doubled), one with it on again",
        dict(env, TTYD_MAP="hei_01", TTYD_STORY="70", **BATTLE_ENV), dict(A_ONLY, skip_any_scene=1),
        ["wait_seq 2 3000", "press_until_control b 1500", "wait 120"] +
        sum([([] if i == 0 else OPEN_ROW + ["press left" if i == 1 else "press right", "wait 30"] + CLOSE) +
             ["battle 0", "wait_seq 4 1500", "wait_command mario 3000", "wait 60", f"shot battle_{n}", "foe_hp 1",
              "wait_seq 2 30000", "wait 120"] for i, n in enumerate(("on1", "off", "on2"))], []),
        ["battle_on1", "battle_off", "battle_on2"], toggles, [off_window], timeout=1500)

    # --- each row on and off against the others (Rogueport's plaza and the Start menu) ---
    combo("c_only", "Remake characters alone (menus and rooms off): the remake's Mario and partner on the GameCube's "
          "plaza, the GameCube's HUD and Start menu (no remake 2D set registered)",
          dict(NEW, remake_look=2, remake_menus=0, remake_rooms=0), [MARIO], [SETS] + NO_ROOM)
    combo("m_only", "Remake menus alone (characters and rooms off): the GameCube's Mario and plaza, the remake's HUD "
          "and Start menu",
          dict(NEW, remake_look=0, remake_menus=1, remake_rooms=0), [SETS], [MARIO] + NO_ROOM)
    combo("r_nochars", "Remake rooms without its characters (Remake characters Custom, Characters and Enemies off): "
          "the remake's plaza and its objects with the GameCube's Mario, partner and townsfolk",
          dict(NEW, remake_look=4, remake_c_people=0, remake_c_enemies=0, remake_menus=1, remake_rooms=2),
          [r"\[remake3d\] placement: gor_01, \d+ objects",
           r"^\[remake3d\] character/pera/MAR: the GameCube's \(Remake characters: Characters off\)$"], [MARIO])
    combo("r_turns_chars_on", "Remake rooms on with Remake characters Off: the characters turned on (Auto) with "
          "them, as rooms need them",
          dict(NEW, remake_look=0, remake_menus=1, remake_rooms=2),
          [r"^\[remake look\] characters on$", MARIO, r"\[remake3d\] placement: gor_01, \d+ objects"], [])
    combo("m_custom", "Remake menus Custom: Icons and Battle icons off, the HUD, windows and the rest on: the "
          "remake's status bar and windows, the GameCube's item icons",
          dict(NEW, remake_look=2, remake_menus=2, remake_m_icons=0, remake_m_battle=0, remake_rooms=0),
          [r"^\[remake icons\] set registered: .*hud$", r"^\[remake ui\] set registered"],
          [r"^\[remake icons\] set registered: .*items$", r"^\[remake icons\] set registered: .*battle$"])
    combo("r_lighter", "Remake rooms On, lighter: the plaza with its deferred light at its light settings and no sun "
          "shadow maps (the paper characters' own shadows kept)",
          dict(NEW, remake_look=2, remake_menus=1, remake_rooms=3),
          [r"^\[remakeperf\] room lighting lighter, shadows characters$",
           r"\[remake3d\] placement: gor_01, \d+ objects"], [])
    combo("r_custom", "Remake rooms Custom: lighting Off (the room's base light, no deferred light), no shadows, no "
          "objects, the GameCube's cameras: the plaza's mesh alone with the GameCube's blocks",
          dict(NEW, remake_look=2, remake_menus=1, remake_rooms=4, remake_r_light=2, remake_r_shadows=0,
               remake_r_objects=0, remake_r_cameras=0),
          [r"^\[remakeperf\] room lighting off, shadows none$", r"\[remake3d\] placement: gor_01, \d+ objects"],
          [])  # (the room's placed Mobj_ dressing is the map's own; gor_01's blocks and chests have no remake row)
    # enemies apart: a battle from Petal Meadows with Remake characters Custom, Enemies off
    row("c_custom_battle", "Remake characters Custom, Enemies off: a battle from Petal Meadows (hei_01) with the "
        "remake's Mario and partner against the GameCube's Goombas",
        dict({"TTYD_MAP": "hei_01", "TTYD_STORY": "70"}, **BATTLE_ENV),
        dict(NEW, remake_look=4, remake_c_enemies=0, remake_menus=1, remake_rooms=0, skip_any_scene=1),
        ["wait_seq 2 3000", "press_until_control b 1500", "wait 60", "shot field", "battle 0", "wait_seq 4 1500",
         "wait_command mario 3000", "wait 60", "shot battle", "foe_hp 1", "wait_seq 2 30000", "wait 60"],
        ["field", "battle"], [MARIO, r"^\[remake3d\] \S+: the GameCube's \(Remake characters: Enemies off\)$"],
        [], timeout=900)

    # --- each row's Custom panel in the Start menu (A on the row opens it: its pieces' switches) ---
    for key, label, sets in (("chars", "Remake characters", dict(remake_look=4)),
                             ("menus", "Remake menus", dict(remake_menus=2)),
                             ("rooms", "Remake rooms", dict(remake_rooms=4))):
        row(f"panel_{key}", f"{label} on Custom: its row in Start > Settings > Graphics, then A opens its panel with "
            f"a switch for each piece",
            dict(GOR, TTYD_PAUSE_ROW=f"Graphics/Remake look and HD/{label}"),
            dict(NEW, **dict(dict(remake_look=2, remake_menus=1, remake_rooms=0), **sets)),
            FIELD + OPEN_ROW + ["shot row", "press a", "wait 40", "shot panel"] + CLOSE,
            ["field", "row", "panel"], [rf"\[pause\] row 'Graphics/Remake look and HD/{label}': the cursor on it"],
            [r"\[pause\] row '[^']*': not found"])

    # --- Auto: the pick from the hardware, and the step down after measuring the first remake room ---
    auto = dict(NEW, remake_look=1, remake_menus=1, remake_rooms=1)
    combo("auto_integrated", "Auto on an integrated GPU (the GPU's name stood in by $TTYD_REMAKE_AUTO_GPU): "
          "characters On, rooms On, lighter; the rows read Auto (On) and Auto (lighter)", auto,
          [r"^\[remake auto\] picked for Intel\(R\) UHD Graphics 620 \(IntegratedGPU\), D3D12: characters on, rooms "
           r"on, lighter: an integrated GPU", r"^\[remakeperf\] room lighting lighter, shadows characters$"], [],
          env={"TTYD_REMAKE_AUTO_GPU": "Intel(R) UHD Graphics 620 (IntegratedGPU), D3D12",
               "TTYD_REMAKE_AUTO_STEP": "0"})
    combo("auto_lowvram", "Auto on a discrete GPU with 3.5 GB of video memory ($AURORA_VRAM_CAP_MB): rooms On, "
          "lighter", auto,
          [r"^\[remake auto\] picked for .*: characters on, rooms on, lighter: under 4 GB of video memory",
           r"^\[remakeperf\] room lighting lighter, shadows characters$"], [],
          env={"AURORA_VRAM_CAP_MB": "3584", "TTYD_REMAKE_AUTO_STEP": "0"})
    combo("auto_deck", "Auto on a Steam Deck ($TTYD_STEAM_DECK=1): characters and rooms On, lighter (the "
          "characters' Light quality, as the Deck's Auto quality was)", auto,
          [r"^\[remake auto\] picked for .*: characters on, lighter, rooms on, lighter: a Steam Deck or handheld",
           r"^\[remakeperf\] room lighting lighter, shadows characters$"], [],
          env={"TTYD_STEAM_DECK": "1", "TTYD_REMAKE_AUTO_STEP": "0"})
    combo("auto_discrete", "Auto on this PC's discrete GPU: both On, the rooms' full light", auto,
          [r"^\[remake auto\] picked for .*\(DiscreteGPU\).*: characters on, rooms on: ",
           r"^\[remakeperf\] room lighting full, shadows all$"], [], env={"TTYD_REMAKE_AUTO_STEP": "0"})
    row("auto_slow", "Auto measuring a slow machine ($TTYD_TEST_RENDER_DELAY_MS=40: every frame 40 ms longer): "
        "the first remake room clearly under 60 a second, Remake rooms stepped to lighter, the notice said once",
        dict(GOR, TTYD_TEST_RENDER_DELAY_MS="40", TTYD_REMAKE_AUTO_STEP="1", TTYD_DISCOVER="1"), auto,
        FIELD + ["wait 600", "shot after"], ["field", "after"],
        [r"^\[remake auto\] gor_01: [\d.]+ ms a frame \(60 a second is 16\.7\): rooms lighter$"],
        [r"^\[remake auto\] gor_01: [\d.]+ ms a frame: kept$"], timeout=600)
    row("auto_fast", "Auto measuring a machine that keeps up (Remake characters on Auto on Petal Meadows' GameCube "
        "room, the rooms off): the measure keeps On",
        dict({"TTYD_MAP": "hei_01", "TTYD_STORY": "70", "TTYD_REMAKE_AUTO_STEP": "1"}),
        dict(NEW, remake_look=1, remake_menus=1, remake_rooms=0),
        FIELD + ["wait 420", "shot after"], ["field", "after"],
        [r"^\[remake auto\] hei_01: [\d.]+ ms a frame: kept$"], [r"^\[remake auto\] hei_01: .*: characters lighter$"],
        timeout=600)

    # --- the two rows' saved settings from before, carried over (in the old numbers, the mark remake_levels_060 not yet set) ---
    for name, sets, said in (
            ("mig_lighter", {"remake_look": 2, "remake_rooms": 0}, "characters on, lighter, menus on, rooms off"),
            ("mig_on", {"remake_look": 1, "remake_rooms": 1}, "characters on, menus on, rooms on"),
            ("mig_off", {"remake_look": 0, "remake_rooms": 0}, "characters off, menus off, rooms off")):
        combo(name, f"Saved settings from the two rows before the split (remake_look={sets['remake_look']}, "
              f"remake_rooms={sets['remake_rooms']}): carried over as {said}",
              dict(sets, remake_levels_060=0),  # (the user folder it starts from has the mark: an old file's has not)
              [r"^\[remake look\] from the two rows before the split: " + said.replace(",", ",") + "$"], [])


if __name__ == "__main__":
    main()
