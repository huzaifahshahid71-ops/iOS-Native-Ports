#!/usr/bin/env python3
"""The PM64 partners' follow rows (tests/port/testpass/pfollow_*.json; port/src/common/pm64_follow_pc.c).

One route through Rogueport for each Paper Mario 64 partner picked on the Partner wheel, with $TTYD_PFOLLOW_LOG
checking the partner every field frame ("[pfollow] <partner> ..."): standing, a walk, a run, a running jump, the
bar's door (in and out) and its stairs (up and down), the walk east into the harbour (gor_02, a room change) and
its pipe down into the Underground (tik_01), and a last walk there. A "[pfollow] <partner> FAIL" line fails the row:
the partner more than 150 from Mario standing for 90 frames, its drawn place jumping more than 16 in a frame, its
PM64 animation not matching how it moves for 24 frames (walking or running while it moves, standing while still,
never hurt), its facing not where it goes, a flier not floating with a bob.

  pfollow_<partner>       headless, state-checked (US)
  pfollow_pinch_<partner> the same with every partner at 3 HP ($TTYD_PARTY_HP): the hosts' low-HP poses (standing
                          D_2 played PM64's hurt row before)
  pfollow_clip_<partner>  the same route on Aurora off screen, a 720p review clip (MP4) of it; pfollow_clip_flurrie
                          the reference (TTYD's own Flurrie)

  gen_pfollow_rows.py     (writes the rows)
"""
import json
import os

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.normpath(os.path.join(HERE, "..", "..", "tests", "port", "testpass"))

# partner: (host party id, Partner wheel entry: pm64_field_* rows)
PARTNERS = {
    "goombario": (1, 9), "kooper": (2, 10), "bombette": (3, 11), "parakarry": (4, 12),
    "watt": (7, 13), "sushie": (6, 14), "lakilester": (5, 15), "bow": (6, 16),
}
NAMES = {"goombario": "Goombario", "kooper": "Kooper", "bombette": "Bombette", "parakarry": "Parakarry",
         "watt": "Watt", "sushie": "Sushie", "lakilester": "Lakilester", "bow": "Bow"}

ROUTE = [
    "wait_seq 2 3000",
    "press_until_control b 1500",
    "until still 600",
    "wait 150                     # TTYD_WHEEL_TEST: the pick on the Partner wheel, held 90 frames",
    "shot clip_start",
    "wait 60                      # standing",
    "stick -70 0 90               # a walk west",
    "wait 60",
    "hold right 90                # a run east",
    "hold right+a 30              # a running jump",
    "hold right 30",
    "wait 60",
    "walk_to A_ie_03_f1_doa01 stop 1500  # the bar's door",
    "hold up 8",
    "press a",
    "wait 240",
    "expect control 600",
    "walk_to 160 -190 300         # its stairs, up",
    "walk_to 60 -195 300",
    "walk_to 60 -315 300",
    "wait 60",
    "walk_to 60 -195 300          # and down",
    "wait 30",
    "walk_to A_ie_03_f1_doa02 stop 600  # out of its door",
    "hold down 8",
    "press a",
    "wait 240",
    "expect control 600",
    "where",
    "walk_to e_bero 1800          # east into the harbour",
    "wait_map gor_02 600",
    "expect control 900",
    "wait 60",
    "where",
    "walk_to dokan stop 1200      # its pipe (up on it: goto, as the sewer rows)",
    "wait 30",
    "goto dokan",
    "wait 30",
    "hold down 40",
    "wait_map tik_01 900",
    "expect control 900",
    "wait 60",
    "where",
    "stick 100 0 60",
    "wait 60",
    "hold left 25                 # (not out of its west exit)",
    "wait 90",
    "shot clip_end",
    "end",
]


def row(name, clip, pinch=False):
    host, wheel = PARTNERS.get(name, (5, None))
    party = [host] + [p for p in range(1, 8) if p != host]
    env = {"TTYD_MAP": "gor_01", "TTYD_STORY": "405", "TTYD_PARTY": ",".join(map(str, party)),
           "TTYD_AUTO_TEXT": "1", "TTYD_EXIT_FRAMES": 9000, "TTYD_PFOLLOW_LOG": 1}
    settings = {"skip_scenes": 1}
    must = ["^\\[input\\] end$"]
    if pinch:
        env["TTYD_PARTY_HP"] = 3
        must.append("^\\[items\\] TTYD_PARTY_HP: 3 HP")
    if wheel is not None:
        env.update({"TTYD_PM64_ROM": "{pm64rom}", "TTYD_PM64_LOG": 1, "TTYD_WHEEL_TEST": "%d,90" % wheel})
        settings.update({"pm64_join": 0, "pm64_partners": 1, "pm64_met_all": 1})
        must += ["\\[pm64\\] %s in %d's place" % (NAMES[name], host),
                 "^\\[pfollow\\] %s in gor_01: " % NAMES[name],
                 "^\\[pfollow\\] %s in gor_02: " % NAMES[name],
                 "^\\[pfollow\\] %s in tik_01: " % NAMES[name],
                 "^\\[pfollow\\] %s leg done in gor_02: [1-9]\\d+ frames checked" % NAMES[name]]
    r = {
        "desc": ("PM64 partners' follow (pm64_follow_pc.c): %s after Mario through Rogueport: standing, a walk, a run, "
                 "a running jump, the bar's door and stairs, the harbour and its pipe down to the Underground; every "
                 "field frame checked (distance band, no pops, the animation against the movement, facing, a flier's "
                 "hover and bob). Made by tools/port/gen_pfollow_rows.py"
                 % ("Flurrie (TTYD's own, the reference)" if wheel is None else NAMES[name])),
        "groups": ["pfollow", "pfollow_clip" if clip else "pfollow_pinch" if pinch else "pfollow_state"],
        "versions": ["us"],
        "backend": "offscreen" if clip else "headless",
        "new": True,
        "env": env,
        "settings": settings,
        "input": ROUTE,
        "log_must": must,
        "log_must_not": ["^\\[pfollow\\] .* FAIL ", "\\*\\*\\* crash", "OSPanic"],
        "timeout": 900,
    }
    if clip:
        r["env"]["TTYD_WINDOW_SIZE"] = "1280x720"
        r["clip"] = {"from": "@clip_start", "to": "@clip_end", "step": 2, "window": "1280x720", "width": 480,
                     "feature": "PM64 partners' follow", "shows": "the route: walk, run, jump, door, stairs, pipe"}
        if wheel is None:
            r["log_must"] = ["^\\[input\\] end$"]
            r["log_must_not"] = ["\\*\\*\\* crash", "OSPanic"]
        else:
            # (the draw's own facing check, pm64_partner_pc.c facingCheck: the sprite or model as drawn, Mario in
            # control on the ground; its "out of Mario's control" and "in the air" lines are evidence, not faults)
            r["log_must_not"].append("^\\[pm64\\] field facing: ")
    return r


HOLD_ROUTE = ROUTE[:6] + [
    "stick -70 0 60               # a walk west",
    "wait 30",
    "press x                      # Watt into Mario's hands",
    "wait 60",
    "stick 70 0 90                # carried east",
    "hold right+a 30              # a jump with her",
    "wait 60",
    "press x                      # put down: she floats down behind him",
    "wait 90",
    "hold left 60                 # and follows again",
    "wait 90",
    "shot clip_end",
    "end",
]


def hold_row():
    """Watt taken into Mario's hands and put down again (the partner button, pm64_aurora.c's hook on Ms. Mowz's use:
    Aurora only), checked out of his hands before and after: no jump of her drawn place as she leaves them"""
    r = row("watt", True)
    r["desc"] = ("PM64 partners' follow (pm64_follow_pc.c): Watt taken into Mario's hands with the partner button, "
                 "carried through a walk and a jump, put down, and following again; checked out of his hands (no "
                 "jump of her drawn place as she floats down from them, the hover eased back in). Made by "
                 "tools/port/gen_pfollow_rows.py")
    r["groups"] = ["pfollow", "pfollow_clip"]
    r["input"] = HOLD_ROUTE
    r["env"]["TTYD_EXIT_FRAMES"] = 3000
    r["log_must"] = ["^\\[input\\] end$", "\\[pm64\\] Watt in 7's place", "^\\[pm64\\] Watt: in Mario's hands",
                     "^\\[pm64\\] Watt: put down \\(the partner button\\)", "^\\[pm64\\] Watt: held, Mario M_W_7"]
    r["clip"]["shows"] = "Watt held and put down"
    return r


def main():
    with open(os.path.join(OUT, "pfollow_clip_watt_hold.json"), "w", newline="\n") as f:
        json.dump(hold_row(), f, indent=1, ensure_ascii=False)
        f.write("\n")
    for name in PARTNERS:
        for kind, clip, pinch in (("", False, False), ("pinch_", False, True), ("clip_", True, False)):
            path = os.path.join(OUT, "pfollow_%s%s.json" % (kind, name))
            with open(path, "w", newline="\n") as f:
                json.dump(row(name, clip, pinch), f, indent=1, ensure_ascii=False)
                f.write("\n")
    with open(os.path.join(OUT, "pfollow_clip_flurrie.json"), "w", newline="\n") as f:
        json.dump(row("flurrie", True), f, indent=1, ensure_ascii=False)
        f.write("\n")


if __name__ == "__main__":
    main()
