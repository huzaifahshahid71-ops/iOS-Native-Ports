"""The trophy room's gallery (Lab trophy_gallery, port/src/aurora/trophy_room_aurora.c): its scenarios
(tests/port/testpass/lab_trophy_gallery_*.json, groups labs_trophy and labs_trophy_play / _input / _look / _off).
From the real entry point (Start > Modes > After the story > Visit the trophy room, then the same page's
"Plaques and exhibits"), by a controller (graduation, with the clip), the keyboard, the mouse at 4:3 and touch on a
phone held upright; the wall, its Exhibits list, an exhibit's view (a pose, the next exhibit, the Tattle's next page),
back; its screens in de/fr/es/it (16:9), 4:3 and 21:9; and the Lab off.
usage: python tools/port/gen_trophy_gallery.py [OUT_DIR]"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_labs_a as A  # noqa: E402
from scenario_write import write_json  # noqa: E402

OUT = sys.argv[1] if len(sys.argv) > 1 else A.OUT
A.TOUCH.update(x="x", y="y")  # (the touch controls' X and Y: the card's Pose, the wall's tab)
LAB = "trophy_gallery"
VISIT_ROW = "Modes/Story/Visit the trophy room"
WALL_ROW = "Modes/Story/Plaques and exhibits"
MUST = [r"^\[trophy\] visit from gor_01", r"^\[trophy-gallery\] \d+ exhibits, \d+ out",
        r"^\[trophy-gallery\] the wall: plaques", r"^\[trophy-gallery\] the wall: exhibits",
        r"^\[trophy-gallery\] exhibit \d+ of \d+: boss", r"^\[trophy-gallery\] pose 2 of \d+",
        r"^\[trophy-gallery\] back to the exhibits list", r"^\[trophy-gallery\] closed"]
NOT = [r"\[flows\] (FAIL|STUCK)", r"OSPanic", r"font: no glyph for"]


def scen(name, desc, env, settings, inp, must, must_not, shots, timeout=900, clip=None, build=None, group=None,
         versions=("us",)):
    s = {"desc": desc, "groups": ["labs_trophy", group or "labs_trophy_play"], "versions": list(versions), "new": True}
    if build:
        s["build"] = build
    s["env"] = env
    if settings:
        s["settings"] = settings
    s["input"] = inp + ["end"]
    if shots:
        s["expect_shots"] = list(shots)
    s["log_must"] = list(must)
    s["log_must_not"] = list(must_not)
    s["timeout"] = timeout
    if clip:
        s["clip"] = clip
    write_json(os.path.join(OUT, name + ".json"), s)


def env(extra=None):
    e = A.lab_env(LAB, VISIT_ROW + "|" + WALL_ROW, dict(TTYD_PARTY="1,2,3,4,5,6,7"), fight=False, watch=True,
                  exit_frames=30000)
    e.update(extra or {})
    return e


def body(dev, look=()):
    """the room by its real way in, then the wall from the same page; the plaques, the Exhibits list, an exhibit
    close (a pose, the next one, its Tattle's next page), back to the list, out"""
    P = lambda key, gap=20: A.press(dev, key, gap)  # noqa: E731
    L = lambda name: A.langs_shot(name, look) if look else []  # noqa: E731
    inp = A.walk_out() + ["shot clip_start"] + A.start(dev) + A.to_modes(dev) + ["shot 01_page"] + L("01_page")
    inp += A.pick_row(dev, confirm_row=True, row=VISIT_ROW)
    inp += ["dev until map=tik_t0 3000", "press_until_control a 3000", "dev wait 90", "shot 02_room"] + L("02_room")
    # the wall, from the same page's next row
    inp += A.to_modes(dev) + A.pick_row(dev, confirm_row=True, row=WALL_ROW)
    inp += ["dev wait 120", "shot 03_wall"] + L("03_wall")
    if dev == "mouse":
        # the wall's keys by the mouse: a plaque row clicked, the Exhibits key (top right),
        # a row clicked twice (chosen, then looked at), the view's Pose and Next keys, Back twice
        inp += ["dev click 0.30 0.30", "dev wait 20", "shot 04_plaque"]
        inp += ["dev click 0.80 0.17", "dev wait 30", "shot 05_exhibits"]
        inp += ["dev click 0.30 0.25", "dev wait 20", "dev click 0.30 0.25", "dev wait 90", "shot 06_exhibit"] + L("06_exhibit")
        inp += ["dev click 0.62 0.86", "dev wait 40", "shot 07_pose"]
        inp += ["dev click 0.76 0.86", "dev wait 90", "shot 08_next"]
        inp += ["dev click 0.5 0.5 right", "dev wait 40", "shot 09_list", "dev click 0.5 0.5 right", "dev wait 60"]
    else:
        inp += P("down") * 3 + ["shot 04_plaque"] + L("04_plaque")
        inp += P("y", 30) + ["shot 05_exhibits"] + L("05_exhibits")
        inp += P("a", 90) + ["shot 06_exhibit"] + L("06_exhibit")
        # (the pose: A on a controller, the card's other pose key; the virtual pad's "x" is its left button, the
        # game's B there, which backed out to the list)
        inp += P("a" if dev == "pad" else "x", 40) + ["shot 07_pose"]
        inp += P("right", 90) + ["shot 08_next"]
        inp += P("down", 30) + ["shot 08b_page"]
        inp += P("b", 40) + ["shot 09_list"] + P("b", 60)
    inp += ["dev until control 900", "dev wait 60", "shot 10_field", "shot clip_end"]
    return inp


def main():
    for dev, name, what, extra, build, sz, grp in (
            ("pad", "play", "graduation, the play-through by a controller", {}, None, A.SIZES["169"], None),
            ("key", "keys", "the keyboard alone", {}, None, A.SIZES["169"], "labs_trophy_input"),
            ("mouse", "mouse", "the mouse at 4:3: the wall's keys, a row clicked, the card's keys", {}, None,
             A.SIZES["43"], "labs_trophy_input"),
            ("touch", "touch_portrait", "a phone held upright: the touch controls' d-pad, A, B, X and Y",
             {"TTYD_TOUCH_DEVICE": A.PORTRAIT}, "touch", {}, "labs_trophy_input")):
        inp = body(dev)
        must = MUST if dev != "mouse" else [m for m in MUST if "pose 2" not in m] + [r"^\[trophy-gallery\] pose "]
        scen(f"lab_{LAB}_{name}",
             f"Lab {LAB}, {what}. TTYD_LABS={LAB} only; the finished file (story 405), every partner. Start, the "
             f"Settings tab, A: Modes > After the story > Visit the trophy room (A, A): the room and its counts' "
             f"notice; then Plaques and exhibits: the plaque wall (a plaque's words, date or progress), Y: the "
             f"Exhibits list, A: an exhibit close (the camera on it, the card: chapter, name, place, Tattle), X: the "
             f"next pose, Right: the next exhibit, Down: the Tattle's next page, B: the list, B: the field",
             env(extra), dict(A.SET, **sz), inp, must, NOT, A.shots_of(inp), timeout=700, build=build, group=grp,
             clip=A.clip_of("Trophy room gallery (Lab trophy_gallery)",
                            "Start menu > Modes > After the story > Visit the trophy room -> Plaques and exhibits -> "
                            "the plaque wall, the Exhibits list, an exhibit up close: a pose, the next one -> back")
             if dev == "pad" else None)
    look = ("de", "fr", "es", "it")
    for lang in look:
        A.BASE["lang"] = lang  # (langs_shot goes back to the row's own language after its stills)
        inp = body("pad", (lang,))
        A.BASE["lang"] = "en"
        scen(f"lab_{LAB}_look_{lang}_169", f"Lab {LAB}, looks in {lang} at 16:9: the room's counts, the wall, the "
             f"Exhibits list, an exhibit's card", env(), dict(A.SET, menu_language=A.LANGS[lang], **A.SIZES["169"]),
             inp, MUST, NOT, A.shots_of(inp), timeout=700, group="labs_trophy_look")
    for asp, lang in (("43", "de"), ("219", "fr")):
        inp = body("pad")
        scen(f"lab_{LAB}_look_{asp}", f"Lab {LAB}, looks at {'4:3' if asp == '43' else '21:9'} in {lang}: the "
             f"exhibit's card {'under' if asp == '43' else 'beside'} it, the wall", env(),
             dict(A.SET, menu_language=A.LANGS[lang], **A.SIZES[asp]), inp, MUST, NOT, A.shots_of(inp), timeout=700,
             group="labs_trophy_look")
    # Japanese (the JP release's font: ja_game's text) on the JP disc
    inp = body("pad")
    s_env = env(dict(TTYD_LANGUAGE="ja"))
    scen(f"lab_{LAB}_look_ja", f"Lab {LAB}, looks in Japanese (the JP disc's font): the wall, an exhibit's card",
         s_env, dict(A.SET, **A.SIZES["169"]), inp, MUST, NOT, A.shots_of(inp), timeout=700,
         group="labs_trophy_look", versions=("jp",))
    # the Lab off: the old board on the pedestal, no gallery row, no talk on the cut-outs
    inp = (A.walk_out() + A.start("pad") + A.to_modes("pad") + A.pick_row("pad", confirm_row=True, row=VISIT_ROW) +
           ["dev until map=tik_t0 3000", "press_until_control a 3000", "dev wait 90", "shot 01_room"])
    scen(f"lab_{LAB}_off", f"Lab {LAB} OFF (TTYD_LABS=none): the trophy room as before (no gallery: no counts "
         f"notice, no talk on the cut-outs, no Plaques and exhibits row)",
         dict(env(), TTYD_LABS="none", TTYD_PAUSE_ROW=VISIT_ROW), dict(A.SET), inp,
         [r"^\[trophy\] visit from gor_01"], NOT + [r"\[trophy-gallery\] \d+ exhibits"], A.shots_of(inp), timeout=500,
         group="labs_trophy_off")


if __name__ == "__main__":
    main()
    print("written")
