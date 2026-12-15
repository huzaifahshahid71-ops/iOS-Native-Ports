#!/usr/bin/env python3
"""Labs, off: for each Lab of the Play as, Cosmetics, Practice, Mods and quality-of-life set, its ON scenario played
again with that Lab switched off ($TTYD_LABS "all,-<id>": every other Lab as the house runs them), so leaving
Labs has its "off = no trace" half (docs/TESTING.md; port/include/port/labs.h: off, its rows, entries and keys
are hidden or do nothing and the game plays as before it came).

Each OFF scenario keeps the ON one's start, settings and input (its captures then show the entry point without
the feature), must reach the input's end, and must not log what the feature logs when it acts. Written to
tests/port/testpass/laboff_<on scenario>.json:

  gen_labs_off.py           write them (and drop ones no longer made)
  gen_labs_off.py --check   exit 1 if the files differ from what this writes (local_ci)
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from scenario_write import keep_start  # noqa: E402
from switchless import switchless  # noqa: E402  (features with no switch: switchless.py)
REPO = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(REPO, "tests", "port", "testpass")
PREFIX = "laboff_"
END = "^\\[input\\] end$"

# ON scenario: (Lab id, what it must not log with the Lab off, what it must log instead (besides the end), note)
LABS = {
    "charpack_builtins": ("char_packs", ["^\\[charpack\\] \\d+ character packs, [1-9]\\d* loaded$"], [],
                          "the template pack in the user folder is never loaded; Peach plays as ever"),
    "wardrobe_looks_save_wear": ("wardrobe_looks", ["\\[wardrobe\\] look \\d+ (saved|worn)"], [],
                                 "the Wardrobe has no Saved looks rows: the same presses change colours only"),
    "badge_loadouts_page": ("wardrobe_looks", ["\\[gameplus\\] loadout \\d+ stored"], [],
                            "the Badges page has no Loadouts button (nor X): no loadouts page"),
    "practice_lag_battle": ("practice_lag", ["^\\[lag\\] frame \\d+: a battle: the controllers"], [],
                            "the battle's input is never held back, whatever the setting says"),
    "dev_view_noclip": ("dev_tools", ["^\\[devview\\] noclip on"], [],
                        "no developer view drawn, and the Practice tab's noclip call does nothing"),
    "obs_overlay_page": ("obs_overlay", ["\\[obs\\] overlay at http"], [],
                         "no server is started: nothing listens on 127.0.0.1:18934"),
    "lua_dev_reload": ("lua_dev", ["reloaded, its state carried over"], [],
                       "the mod runs as any folder mod: an edited main.lua isn't reloaded"),
    "pm64_save_found_fla": ("pm64_save", ["^\\[achievement\\] Star Rod Veteran"], [],
                            "the achievement isn't earned (nor listed) with the save there"),
    "qol060_journal_pins_quests": ("quests", ["\\[journal\\] pin \\d+ at", "\\[journal\\] quests book"], [],
                                   "Y on the Journal's map puts no pin; no Quests entry"),
    "qol060_search_items": ("menu_search", ["\\[search\\] open"], [], "Y on the Items page opens no Find page"),
    "qol060_search_badges": ("menu_search", ["\\[search\\] open"], [], "Y on the Badges page opens no Find page"),
    "qol060_item_wheel_test": ("item_wheel", ["\\[itemwheel\\] open"], [], "the item wheel never opens"),
    "qol060_item_wheel_r_hold": ("item_wheel", ["\\[itemwheel\\] open"], [],
                                 "R held in the field is the game's own (no wheel)"),
    "qol060_shared_storage": ("shared_storage", ["\\[sharedstorage\\] file \\d joined"], [],
                              "the file keeps its own storage, no shared box written"),
    "qol060_file_backups": ("file_backups", ["\\[backups\\] file \\d+: \\d+ saves in the backups"], [],
                            "Y on a file opens no backups window"),
    "qol060_dual_text_ja": ("second_text", ["\\[dualtext\\] (Japanese|a window)"], [],
                            "no second language under the windows"),
    "tattles_plus_field_trophy": ("tattles_plus", ["^\\[tattles\\+\\] "], [],
                                  "Goombella's Tattle of the trophy room is the game's 'can't tell you much' line"),
    "recap_ch3_pages": ("recap", ["^\\[recap\\] shown"], [], "no \"Previously on...\" after days away"),
    "companion_controls_pad": ("second_screen_controls",
                               ["the controller on the second screen's menu \\(Start\\)"], [],
                               "Start opens the game's own menu: the controller never goes to the second screen"),
}


def script_shots(inp):
    lines = inp if isinstance(inp, list) else open(os.path.join(REPO, inp), encoding="utf-8").read().splitlines()
    return [m.group(1) for ln in lines for m in [re.match(r"\s*shot\s+(\S+)", ln)] if m]


def off(name, lab, must_not, must, note):
    on = json.load(open(os.path.join(OUT, name + ".json"), encoding="utf-8"))
    s = {k: v for k, v in on.items() if k not in ("log_must", "log_must_not", "expect_shots", "tattle_check",
                                                  "file_must", "video_check", "expected_fail", "clip")}
    s["desc"] = (f"The Lab {lab} OFF (every other Lab on): {name} played again with it switched off: {note}. "
                 f"The ON run: {on.get('desc', '')}")
    s["groups"] = ["labs_off", f"lab_{lab}"]
    env = dict(on.get("env", {}))
    sw = switchless(lab)
    if sw:  # (no switch: the ON run's Labs, the part a player can still turn off saved off)
        s["settings"] = dict(on.get("settings", {}), **sw["off"])
        s["desc"] = (f"{lab} (graduated, no switch of its own) OFF by what a player can still turn off: "
                     f"{sw['off_note']}: {name} played again. The ON run: {on.get('desc', '')}")
    else:
        env["TTYD_LABS"] = f"all,-{lab}"
    s["env"] = env
    if not on.get("input"):
        s["input"] = ["wait 400", "end"]
    shots = script_shots(s["input"])
    if shots:
        s["expect_shots"] = shots
    s["log_must"] = must + [END]
    s["log_must_not"] = list(on.get("log_must_not", [])) + must_not
    s["new"] = True
    return s


def all_scenarios():
    # (a feature with no switch and nothing a player can turn off has no OFF run: switchless.py)
    return {PREFIX + n: off(n, *spec) for n, spec in LABS.items()
            if not (switchless(spec[0]) and switchless(spec[0])["off"] is None)}


def main():
    check = "--check" in sys.argv[1:]
    want = {n: json.dumps(keep_start(os.path.join(OUT, n + ".json"), s), indent=1, ensure_ascii=False) + "\n"
            for n, s in all_scenarios().items()}  # (keep_start: a migrated row's catalog start)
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
            print(f"gen_labs_off: {bad} scenario files differ from what it writes (run it)")
            return 1
        print(f"gen_labs_off: {len(want)} scenarios as written")
        return 0
    print(f"gen_labs_off: {len(want)} scenarios, {bad} written or removed")
    return 0


if __name__ == "__main__":
    sys.exit(main())
