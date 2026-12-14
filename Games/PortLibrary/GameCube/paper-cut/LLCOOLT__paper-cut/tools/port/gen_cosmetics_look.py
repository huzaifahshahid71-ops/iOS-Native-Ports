#!/usr/bin/env python3
"""Cosmetics, seen: the Wardrobe page and what it changes, recorded as review clips and stills
(tests/port/testpass/cosmetics_look_*.json; docs/REVIEW_GIFS.md, docs/COSTUMES.md).

  wardrobe_tour_<pick>       the Start menu's Wardrobe with every costume and sticker unlocked, walked row by row
                             from the top: each row chosen, its value turned once (right) and back (left), a still of
                             each turned value: the pick's colours and looks, the costume, the saved looks, every
                             partner's colours and skin, Yoshi's colour, the stickers, the status bar and the theme
                             (each pick's rows are its own)
  wardrobe_tour_mario_<lang> the same page in de, fr, es, it, ja (the menu language and the disc's), every row
                             measured ($TTYD_TEXT_FIT: nothing may run past its box)
  wardrobe_tour_mario_brothers  Mario's Wardrobe in Brothers mode with Mr. L off ($TTYD_LABS=all,-mr_l): the same
                             walk, through the "Luigi (player 2)" heading and his looks and colours
  costumes_<pick>            each of the nine costumes worn in the field: side on, facing the camera, a walk, a jump,
                             turned to face right, the back to the camera
  costumes_battle_<pick>     each of the nine worn in a battle at the command menu, then the shell through a Jump
  costume_unlock             a Koopa Troopa's Tattle flag set in play: "New costume in the Wardrobe" said once, the
                             Costume row then has it, worn in the field
  partner_colours_<partner>  each partner's own colour rows set far from their own: following in the field, in a
                             battle (Petal Meadows) and on the Start menu's Party tab
  themes                     the six status bar and menu themes, each over the field's HUD and the Start menu
  stickers                   a save file loaded: two stickers stuck in the field, one peeled, then a peel with none
                             near (the help box's reason); the sticker file keeps the one left

  gen_cosmetics_look.py           write the scenarios (and drop ones no longer made)
  gen_cosmetics_look.py --check   exit 1 if the files differ from what this writes (local_ci)
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(REPO, "tests", "port", "testpass")
PREFIX = "cosmetics_look_"

PICKS = {"mario": 0, "luigi": 1, "peach": 2, "bowser": 3}
NAMES = {"mario": "Mario", "luigi": "Luigi", "peach": "Peach", "bowser": "Bowser"}
# menu_language (port/settings/tr.cpp): 1 en 2 de 3 fr 4 es 5 it 6 ja; the disc's text with it
LANGS = {"de": (2, "eu", "de"), "fr": (3, "eu", "fr"), "es": (4, "eu", "es"), "it": (5, "eu", "it"),
         "ja": (6, "jp", None)}
# the partners' own colour rows (port/settings/features/cosmetics.cpp) and their party number
PARTNERS = {
    "goombella": (1, ["cosmetic_partner", "cosmetic_goombella_helmet"]),
    "koops": (2, ["cosmetic_koops_shell", "cosmetic_koops_hoodie"]),
    "bobbery": (3, ["cosmetic_bobbery_body", "cosmetic_bobbery_fuse"]),
    "flurrie": (5, ["cosmetic_flurrie_hair", "cosmetic_flurrie_dress", "cosmetic_flurrie_jewelry"]),
    "vivian": (6, ["cosmetic_vivian", "cosmetic_vivian_hat", "cosmetic_vivian_hair"]),
    "mowz": (7, ["cosmetic_mowz_mask", "cosmetic_mowz_cape"]),
}
THEMES = ["Original", "Night", "Forest", "Ocean", "Candy", "High contrast"]
COSTUMES = 9
ROWS = 84  # more than any pick's Wardrobe has: the walk wraps or stops at the last row, either way harmless
CLIP_DONE = ["^\\[burst\\] \\S*clip_end: until frame", "^\\[input\\] end$"]
NO_FIT = {"fit.txt": ["^over\t"]}
OPEN_START = ["press start", "wait 60"]
TO_WARDROBE = OPEN_START + ["press_until_tab right wardrobe 600", "wait 20"] + ["press a", "wait 40"]
CLOSE = ["press b", "wait 30", "press b", "wait 30", "press b", "wait 40"]


def base(desc, feature, shows, env, inp, shots, must, versions=("us",), settings=None, step=4, dither="none",
         frames=None, timeout=420, extra=None):
    e = {"TTYD_STORY": "405", "TTYD_AUTO_TEXT": "1"}
    e.update(env)
    clip = {"from": "@clip_start", "to": "@clip_end", "step": step, "width": 480, "dither": dither,
            "feature": feature, "shows": shows}
    if frames:
        clip["frames"] = frames
    s = {"desc": desc, "groups": ["cosmetics_look", "cosmetics"], "versions": list(versions), "env": e}
    if settings:
        s["settings"] = settings
    s.update({"input": inp, "clip": clip, "expect_shots": shots, "log_must": must + CLIP_DONE,
              "log_must_not": ["OSPanic", "font: no glyph for"], "timeout": timeout, "new": True})
    if extra:
        s.update(extra)
    return s


def tour(pick, lang=None):
    inp = ["wait 300"] + TO_WARDROBE + ["shot clip_start", "shot top"]
    for i in range(ROWS):
        inp += ["press right", "wait 18", f"shot row_{i:02d}", "press left", "wait 14", "press down", "wait 12"]
    inp += ["shot clip_end"] + CLOSE + ["wait 30", "end"]
    env = {"TTYD_MAP": "gor_01", "TTYD_PARTY": "1,2,3,4,5,6,7", "TTYD_COSTUMES_ALL": "1", "TTYD_STICKERS_ALL": "1",
           "TTYD_EXIT_FRAMES": 12000, "TTYD_TEXT_FIT": "{out}/fit.txt", "TTYD_TR_MISS": "{out}/tr_miss.txt"}
    settings = {"playable_luigi": PICKS[pick]}
    versions = ["us"]
    where = "English"
    if lang:
        menu, version, code = LANGS[lang]
        settings["menu_language"] = menu
        versions = [version]
        where = lang
        if code:
            env["TTYD_LANGUAGE"] = code
    return base(
        f"The Wardrobe as {NAMES[pick]}, in {where}: the Start menu's Wardrobe tab with every costume and "
        "sticker unlocked, walked from the top row to the last: each row chosen, its value turned once and back, "
        "a still of each turned value (the pick's colours and Looks presets, the costume, the saved looks, every "
        "partner's colours and skin, Yoshi's colour, the stickers' rows, the status bar, the theme, the colour "
        "picker's row), the stage at the left showing who each row dresses; every text measured against its box",
        f"Wardrobe ({NAMES[pick]}, {where})",
        "the Wardrobe opened -> every row in turn, its value turned and back -> closed",
        env, inp, ["top", "row_00", "row_10", "row_20", "row_40"], ["^\\[input\\] frame \\d+: shot clip_end"],
        versions=versions, settings=settings, step=6, frames=ROWS * 60 + 600, timeout=900,
        extra={"file_must_not": NO_FIT})


def tour_brothers():
    """player 2's Luigi in Brothers mode has his own heading, looks and colours whether Mr. L is on or not (only
    the Mr. L look needs it): Mario's tour with Brothers mode on and every Lab but Mr. L"""
    s = tour("mario")
    s["settings"]["brothers_mode"] = 1
    s["env"]["TTYD_LABS"] = "all,-mr_l"
    s["desc"] = ("The Wardrobe as Mario in Brothers mode with Mr. L off: " + s["desc"].split(": ", 1)[1]
                 + "; the \"Luigi (player 2)\" heading and his Looks, cap and overalls rows in the walk, no Mr. L "
                 "among his looks")
    s["clip"]["feature"] = "Wardrobe (Mario, Brothers mode, Mr. L off)"
    s["clip"]["shows"] = "the Wardrobe opened -> every row in turn, player 2's Luigi's among them -> closed"
    s["log_must_not"] = s["log_must_not"] + ["^\\[cosmetics\\] look Mr\\. L: "]
    return s


def costumes(pick):
    inp = ["press_until_control b 900", "goto -100 27 50", "wait 40", "shot clip_start"]
    shots = []
    for c in range(1, COSTUMES + 1):
        # (side on facing left, toward us, a walk, a jump's top, turned to face right, the back to us)
        inp += [f"setting costume {c}", "wait 30", f"shot c{c}_stand", "stick 0 -127 12", "wait 20",
                f"shot c{c}_front", "stick 60 0 30", f"shot c{c}_walk", "press a", "wait 14", f"shot c{c}_jump",
                "wait 40", "goto -100 27 50", "wait 20", "stick 127 0 4", "wait 30", f"shot c{c}_right",
                "stick 0 127 12", "wait 20", f"shot c{c}_back", "goto -100 27 50", "wait 20", "stick -127 0 4",
                "wait 30"]
        shots += [f"c{c}_front", f"c{c}_jump", f"c{c}_right", f"c{c}_back"]
    inp += ["setting costume 0", "wait 30", "shot none", "shot clip_end", "wait 10", "end"]
    return base(
        f"Costumes on {NAMES[pick]}: each of the nine worn in Petal Meadows (hei_00) in turn: standing side on, "
        "facing the camera, a walk, a jump's top, turned to face right, the back to the camera; then none again "
        "(TTYD_COSTUME_LOG: each one's slot and the rig group it follows in the log)",
        f"Costumes ({NAMES[pick]})", "each costume in turn: side, front, a walk, a jump, facing right, back -> none",
        {"TTYD_MAP": "hei_00", "TTYD_PARTY": "1", "TTYD_COSTUMES_ALL": "1", "TTYD_COSTUME_LOG": "1",
         "TTYD_EXIT_FRAMES": 9000, "TTYD_LUIGI_TRACE": "1"},
        inp, shots + ["none"], ["^\\[input\\] setting costume = 9", "^\\[costume\\] \\S.* on \\S+: (hat|body|figure) "],
        settings={"playable_luigi": PICKS[pick]}, step=4, dither="light", timeout=600)


def costumes_battle(pick):
    # (a battle's model is another: Mario's b_mario, each pick's battle animations; each costume stays on him)
    inp = ["press_until_control b 900", "wait 30", "battle", "wait_seq 4", "wait_command mario 3600", "wait 30",
           "shot clip_start"]
    shots = []
    for c in range(1, COSTUMES + 1):
        inp += [f"setting costume {c}", "wait 40", f"shot c{c}_battle"]
        shots.append(f"c{c}_battle")
    inp += ["setting costume 1", "wait 30", "press a", "wait 30", "press a", "wait 40", "shot c1_attack",
            "wait 60", "shot c1_attack_late", "shot clip_end", "wait 10", "end"]
    return base(
        f"Costumes on {NAMES[pick]} in battle: a battle in the Rogueport Sewers (tik_01), each of the nine worn "
        "in turn at the command menu, then the Koopa shell through a Jump (TTYD_COSTUME_LOG: the battle model's "
        "slot and rig group in the log)",
        f"Costumes in battle ({NAMES[pick]})", "each costume at the command menu -> the shell through a Jump",
        {"TTYD_MAP": "tik_01", "TTYD_PARTY": "1", "TTYD_COSTUMES_ALL": "1", "TTYD_COSTUME_LOG": "1",
         "TTYD_EXIT_FRAMES": 4000, "TTYD_LUIGI_TRACE": "1"},
        inp, shots + ["c1_attack"],
        ["^\\[input\\] frame \\d+: wait_command mario", "^\\[input\\] setting costume = 9",
         "^\\[costume\\] \\S.* on \\S+: (hat|body|figure) "],
        settings={"playable_luigi": PICKS[pick]}, step=4, dither="light")


def costume_unlock():
    inp = ["wait 300", "shot clip_start", "shot before", "flag 4488", "wait 40", "shot notice", "wait 120",
           "shot notice_later"] + TO_WARDROBE + ["shot wardrobe_costume", "press right", "wait 30",
                                                  "shot koopa_shell_chosen"] + CLOSE + [
        "stick 0 -127 20", "wait 30", "shot worn", "shot clip_end", "wait 10", "end"]
    return base(
        "A costume unlocked in play (docs/COSTUMES.md): a Koopa Troopa's Tattle Log flag set (GSWF 4474+14, as "
        "Goombella's Tattle sets it): the notice \"New costume in the Wardrobe: Koopa shell\" said once over the "
        "field, the Wardrobe opened on its Costume row (1 of 9 unlocked), the Koopa shell chosen and worn in the "
        "plaza",
        "Costumes: unlocked in play", "the Tattle flag set -> the notice -> the Wardrobe's Costume row -> worn",
        {"TTYD_MAP": "gor_01", "TTYD_PARTY": "1", "TTYD_WARDROBE_ROW": "Costume", "TTYD_EXIT_FRAMES": 2400},
        inp, ["notice", "wardrobe_costume", "koopa_shell_chosen", "worn"],
        ["^\\[costume\\] unlocked: Koopa shell$"], step=3, dither="light")


def partner_colours(partner):
    party, slots = PARTNERS[partner]
    settings = {s: 3 + 3 * i for i, s in enumerate(slots)}
    # (the side walk goes left: tik_01's floor ends just right of where the front walk stops, and a walk right
    # fell into the pit there, Mario still in the air when Start was pressed, so the Start menu never opened)
    inp = ["press_until_control b 900", "wait 30", "shot clip_start", "stick 0 -127 30", "wait 20",
           "shot field_front", "stick -127 0 40", "wait 20", "shot field_side"] + OPEN_START + [
        "press_until_tab right 1 600", "wait 30", "shot party_tab", "press b", "wait 40", "battle", "wait_seq 4",
        "wait_command mario 3600", "wait 30", "shot battle", "stick -127 0 3", "wait 20", "shot battle_tactics",
        "shot clip_end", "wait 10", "end"]
    return base(
        f"{partner.capitalize()}'s Wardrobe colours ({', '.join(slots)} set far from their own): following in the "
        "Rogueport Sewers (tik_01), on the Start menu's Party tab, and in a battle there (TTYD_COSMETIC_DUMP: each "
        "recoloured texture dumped with its spots counted)",
        f"Wardrobe: {partner.capitalize()}'s colours",
        "following in the field -> the Party tab -> in battle",
        {"TTYD_MAP": "tik_01", "TTYD_PARTY": str(party), "TTYD_COSMETIC_DUMP": "{out}", "TTYD_EXIT_FRAMES": 4000},
        inp, ["field_front", "party_tab", "battle"],
        ["\\[cosmetics\\] dump ", "^\\[input\\] frame \\d+: wait_command mario"], settings=settings, step=4,
        dither="light")


def themes():
    inp = ["press_until_control b 900", "wait 30", "shot clip_start"]
    shots = []
    for i, name in enumerate(THEMES):
        tag = name.lower().replace(" ", "_")
        inp += [f"setting hud_theme {i}", "wait 20", "press start", "wait 50", f"shot {tag}_menu", "press right",
                "wait 25", f"shot {tag}_menu2", "press b", "wait 40", f"shot {tag}_hud"]
        shots += [f"{tag}_menu", f"{tag}_hud"]
    inp += ["setting hud_theme 0", "wait 20", "shot clip_end", "wait 10", "end"]
    return base(
        "The status bar and menu themes (Wardrobe > Status bar > Theme, hud_theme): each of the six (Original, "
        "Night, Forest, Ocean, Candy, High contrast) over the Start menu's first two tabs and the field's HP, FP "
        "and Star Power banners",
        "Wardrobe: themes", "each theme in turn: the Start menu, two tabs, the banners in the field",
        {"TTYD_MAP": "gor_01", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 4000},
        inp, shots, ["^\\[input\\] setting hud_theme = 5"], step=4)


def stickers():
    inp = ["press_until_control b 900", "wait 30", "shot clip_start"] + TO_WARDROBE + [
        "shot row_stick", "press a", "wait 30", "shot stuck_1"] + CLOSE + [
        "stick 127 0 20", "wait 30"] + TO_WARDROBE + [
        "press up", "wait 15", "press right", "wait 20", "shot next_sticker", "press down", "wait 15", "press a",
        "wait 30", "shot stuck_2"] + CLOSE + [
        "stick -127 0 30", "wait 20", "stick 0 -127 20", "wait 30", "shot field_two"] + TO_WARDROBE + [
        "press down", "wait 15", "shot row_peel", "press a", "wait 30", "shot peeled"] + CLOSE + [
        "wait 30", "shot field_one", "practice warp gor_00", "wait_map gor_00 900", "wait 120"] + TO_WARDROBE + [
        "press down", "wait 15", "press a", "wait 30", "shot peel_none", "shot clip_end"] + CLOSE + ["end"]
    return base(
        "Wardrobe stickers (docs/COSTUMES.md): a save file loaded as file 1 (the 05_blooper checkpoint) with every "
        "sticker unlocked; Stick it here twice a few steps apart (the second sticker the next one), Peel the "
        "nearest once, then in the next room Peel with none there: its reason in the help box, not just a sound. "
        "The sticker file keeps the one left",
        "Wardrobe: stickers",
        "Stick it here -> the sticker in the field -> a second -> Peel the nearest -> a peel with none: the reason",
        {"TTYD_MAP": None, "TTYD_STORY": None, "TTYD_LOAD_SAVE": "{out}/user/start.gci", "TTYD_LOAD_SAVE_SLOT": "0",
         "TTYD_PARTY": "1", "TTYD_STICKERS_ALL": "1", "TTYD_WARDROBE_ROW": "Stick it here",
         "TTYD_EXIT_FRAMES": 6000},
        inp, ["stuck_1", "stuck_2", "field_two", "peeled", "peel_none"], ["^\\[warp\\] save \\S+ \\(file slot 1\\)"],
        step=4, dither="light",
        extra={"user_gen": [{"script": "tools/port/full_run_card.py", "args": ["05_blooper"],
                             "dest": "USA/Card A/01-G8ME-mariost_save_file.gci"},
                            {"script": "tools/port/full_run_card.py", "args": ["05_blooper"], "dest": "start.gci"}],
               "file_must": {"user/Stickers/G8ME01/file1.txt": ["^name=", "^stick \\w+ \\d+ \\d+ "]}})


def all_scenarios():
    out = {}
    for pick in PICKS:
        out[f"{PREFIX}wardrobe_tour_{pick}"] = tour(pick)
        out[f"{PREFIX}costumes_{pick}"] = costumes(pick)
        out[f"{PREFIX}costumes_battle_{pick}"] = costumes_battle(pick)
    for lang in LANGS:
        out[f"{PREFIX}wardrobe_tour_mario_{lang}"] = tour("mario", lang)
    out[f"{PREFIX}wardrobe_tour_mario_brothers"] = tour_brothers()
    for partner in PARTNERS:
        out[f"{PREFIX}partner_colours_{partner}"] = partner_colours(partner)
    out[f"{PREFIX}costume_unlock"] = costume_unlock()
    out[f"{PREFIX}themes"] = themes()
    out[f"{PREFIX}stickers"] = stickers()
    for s in out.values():
        s["env"] = {k: v for k, v in s["env"].items() if v is not None}  # (None: not this one's: a save's story)
    return out


def main():
    check = "--check" in sys.argv[1:]
    want = {n: json.dumps(s, indent=1, ensure_ascii=False) + "\n" for n, s in all_scenarios().items()}
    have = {f[:-5] for f in os.listdir(OUT) if f.startswith(PREFIX) and f.endswith(".json")}
    bad = 0
    for n, text in want.items():
        path = os.path.join(OUT, n + ".json")
        # (newline="" reads the file as it is; a checkout's CRLF counts as LF)
        old = open(path, encoding="utf-8", newline="").read().replace("\r\n", "\n") if os.path.exists(path) else None
        if old != text:
            bad += 1
            if not check:
                open(path, "w", encoding="utf-8", newline="\n").write(text)
    for n in have - set(want):
        bad += 1
        if not check:
            os.remove(os.path.join(OUT, n + ".json"))
    if check:
        if bad:
            print(f"gen_cosmetics_look: {bad} scenario files differ from what it writes (run it)")
            return 1
        print(f"gen_cosmetics_look: {len(want)} scenarios as written")
        return 0
    print(f"gen_cosmetics_look: {len(want)} scenarios, {bad} written or removed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
