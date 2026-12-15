#!/usr/bin/env python3
"""The Start menu's hand cursor, swept (on a phone: the hand did not line up with what is
selected): every tab of the row with the hand on it, then each tab's page with its cursor, the Settings tab's page of
sub-tabs (the strip chosen first, then a row), and the X's page, in both menu looks, on a 16:9 window and on a phone
held sideways (the touch build). Pixls in the Party tab have rows of their own (the tester's Super Paper Mario).

Writes tests/port/testpass/hand_sweep_<screen>_<look>.json and hand_pixl_<screen>.json."""
import json
import os

OUT = os.path.join(os.path.dirname(__file__), "..", "..", "tests", "port", "testpass")
# the row from 0.6.0: Mario, Party, Gear, Badges, Journal, Modes (tab 6, where the Wardrobe's was), Multiplayer, the
# Settings gear, the X. The Wardrobe is a page over the Mario tab: "wardrobe" is the Mario tab with the Wardrobe
# asked for as its page opens (input_pc.c's press_until_tab), so it has a page still (p_wardrobe) and no tab still
TABS = [(0, "mario"), ("wardrobe", "wardrobe"), (1, "party"), (2, "gear"), (3, "badges"), (4, "journal"),
        ("modes", "modes"), ("online", "multiplayer"), ("settings", "settings"), (8, "x")]
PHONE = "2532x1170@460,141,0,141,63"


def base(screen, look, desc):
    env = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 14000,
           "TTYD_SHOT_FINAL": "1", "TTYD_QUIT_TO_LAUNCHER": "1" if screen == "phone" else "0"}
    settings = {"settings_subtabs": 1, "background_input": 1}
    row = {"desc": desc, "groups": ["hand_sweep"], "versions": ["us"], "new": True, "env": env,
           "settings": settings}
    if screen == "phone":
        row["build"] = "touch"
        env["TTYD_TOUCH_DEVICE"] = PHONE
    else:
        settings.update({"window_w": 1280, "window_h": 720, "widescreen": 1})
    if look == "rm":
        env["TTYD_REMAKE_ROOT"] = "{remakedir}"
        settings["remake_look"] = 1
        row["user_from"] = "remake2d_prepare"
    return row


def sweep(screen, look):
    lookName = "the remake menu look" if look == "rm" else "the GameCube menu look"
    screenName = "a phone held sideways (touch build, 2532x1170)" if screen == "phone" else "a 16:9 window (1280x720)"
    row = base(screen, look, (
        "The Start menu's hand cursor swept (on a phone: the hand did not line up with what is "
        "selected), " + lookName + ", " + screenName + ": each tab chosen on the row (still t_<tab>), then its page "
        "opened with A and its cursor (p_<tab>); the Settings tab: Graphics opened by the pad (its strip chosen first, "
        "p_settings_strip), down into its first row (p_settings_row), ZR to the next sub-tab (chosen on the strip, "
        "p_settings_r); the X's page (Back to the launcher's question on "
        "the phone). Every still: the hand points at what is chosen, at the place it is drawn"))
    steps = ["wait_seq 2 3000", "press_until_control b 3000", "until still 900"]
    shots = []
    for tid, name in TABS:
        steps += ["press_until_menu start 600", "wait 50", "press_until_tab right %s 600" % tid, "wait 40"]
        if name != "wardrobe":
            steps.append("shot t_%s" % name)
            shots.append("t_" + name)
        if name == "settings":
            steps += ["press a", "wait 60", "shot p_settings_front", "dev hover row:Graphics", "wait 20", "press a",
                      "wait 60", "shot p_settings_strip", "press down", "wait 30", "shot p_settings_row", "press r",
                      "wait 40", "shot p_settings_r"]
            shots += ["p_settings_front", "p_settings_strip", "p_settings_row", "p_settings_r"]
        else:
            steps += ["press a", "wait 60", "shot p_%s" % name]
            shots.append("p_" + name)
        steps += ["press_until_control b 1500", "wait 30"]
    steps.append("end")
    row["input"] = steps
    row["expect_shots"] = shots
    # (Graphics opened by the pad: its strip chosen first; ZR from its first row: the next sub-tab chosen, on the strip)
    row["log_must"] = ["^\\[pause\\] the strip chosen first \\(Quality\\)$",
                       "^\\[pause\\] sub-tab Remake look and HD \\(by pad\\)",
                       "^\\[pause\\] the strip chosen first \\(Remake look and HD\\)$", "^\\[input\\] end$"]
    row["timeout"] = 900
    return row


def pixl(screen):
    row = base(screen, "gc", (
        "The Start menu's hand cursor on the Party tab with Super Paper Mario's Pixls as the partners (Labs spm_link, "
        "spm_pixl_party; the tester's own disc, $PAPERCUT_SPM_DISC; skipped without it), the GameCube menu look, " +
        ("a phone held sideways (touch build)" if screen == "phone" else "a 16:9 window") +
        ": the tab (t_party), its page (p_party) and the next Pixl (p_party_next): the hand at what is chosen"))
    row["env"]["TTYD_LABS"] = "spm_link,spm_pixl_party"
    row["env"]["TTYD_SPM_SOURCE"] = "{spmdisc}"
    row["settings"]["pm64_partners"] = 0
    row["input"] = ["wait_seq 2 3000", "press_until_control b 3000", "until still 900", "press_until_menu start 600",
                    "wait 50", "press_until_tab right 1 600", "wait 40", "shot t_party", "press a", "wait 50",
                    "shot p_party", "press right", "wait 50", "shot p_party_next", "end"]
    row["expect_shots"] = ["t_party", "p_party", "p_party_next"]
    row["log_must"] = ["^\\[input\\] end$"]
    row["timeout"] = 600
    return row


def write(name, row):
    with open(os.path.join(OUT, name + ".json"), "w", encoding="utf-8", newline="\n") as f:
        json.dump(row, f, indent=1, ensure_ascii=False)
        f.write("\n")
    print(name)


for screen in ("169", "phone"):
    for look in ("gc", "rm"):
        write("hand_sweep_%s_%s" % (screen, look), sweep(screen, look))
    write("hand_pixl_%s" % screen, pixl(screen))
