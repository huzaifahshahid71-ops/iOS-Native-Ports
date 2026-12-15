#!/usr/bin/env python3
"""Write the test pass's scenarios for the card players across the journey (tests/port/testpass/cards3_*.json;
port/src/aurora/cards_journey_aurora.c): a card player in three areas talked to ($TTYD_CARDS3_TALK, as A in front
of them), "Play cards" chosen by each input, the duel on the stage played by the computer for both sides
($TTYD_CARDS_AUTO), the result counted as won ($TTYD_CARDS3_FORCE_WIN: the reward's way, whoever won), the
signature card said, then the Journal's Card players book: the record and the area's page showing them beaten,
turned by L/R, by the stick and by a tap; its looks at 4:3, 16:9, 21:9 and on a phone; the Tattle cards switch off
(no choice, no book).

  gen_cards3_scenarios.py          (re)write them
  gen_cards3_scenarios.py --check  fail if they differ from what is committed
"""
import json
import os
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
OUT = os.path.join(ROOT, "tests", "port", "testpass")
LABS_ON = "all,-pm64_integration"  # (the house's: the 2.0 stage on)

BASE_ENV = {
    "TTYD_STORY": "405",
    "TTYD_PARTY": "1",
    "TTYD_AUTO_TEXT": "0",
    "TTYD_ACHIEVEMENT_FILE": "1",
    "TTYD_MODERUN": "1",
    "TTYD_MODERUN_TATTLES": "all",
    "TTYD_LABS": LABS_ON,
    "TTYD_CARDS_AUTO": "1",
    "TTYD_CARDS3_FORCE_WIN": "1",
    "TTYD_RESULTS_PICK": "leave",
    "TTYD_EXIT_FRAMES": 30000,
}
BASE_SETTINGS = {"background_input": 1, "achievements": 1, "skip_scenes": 1, "skip_any_scene": 1}
NO_FAULT = ["didn't load", "Assertion", "No messages", "font: no glyph for", "\\[cards2\\] in gor_td with no duel",
            "\\[cards3\\] test: .* not offered here"]

# the choice window's first row ("Play cards") by each device
PICK = {
    "pad": ["press a", "wait 40", "shot choice", "press a"],
    "keys": ["key Space 4", "wait 40", "shot choice", "key Space 4"],
    "touch": ["tap choice:0", "wait 40", "shot choice", "tap choice:0"],
}

# the Journal: Start, the Journal's tab (the fourth right at story 405), A opens its list, down to the Tattle Log,
# A opens it, Y its Card players page (the 13 books as 8, bb291942d)
JOURNAL = ["press start", "wait 60", "press right", "wait 20", "press right", "wait 20", "press right", "wait 20",
           "press right", "wait 20", "press a", "wait 40", "shot journal_list", "press_until_log down tattle 300",
           "wait 20", "press a", "wait 60", "press y", "wait 60", "shot book_1"]
JOURNAL_LOG = r"^\[s3\] journal: Tattle Log page Card players$"

AREAS = [
    # key, map, its name in the log, its area's page (the book's spread with it: 1 the record + Rogueport)
    ("deckhand", "gor_00", "Harbour deckhand", "Bilge Goomba", 1),
    ("petal_koopa", "nok_00", "Petalburg Koopa", "Petal Shell", 2),
    ("hot_dog", "tou_01", "Hot dog vendor", "Hot Dog Lakitu", 3),
]

# every card player (key, map, name in the log): kPlayers in port/src/aurora/cards_journey_aurora.c
ROSTER = [
    ("deckhand", "gor_00", "Harbour deckhand"), ("old_toad", "gor_01", "Old plaza Toad"),
    ("sewer_bandit", "tik_00", "Underground bandit"), ("charlieton", "gor_01", "Charlieton"),
    ("henchman", "gor_03", "Pianta henchman"), ("don_pianta", "gor_03", "Don Pianta"),
    ("petal_koopa", "nok_00", "Petalburg Koopa"), ("koops_dad", "nok_01", "Koops's father"),
    ("puni", "mri_01", "Puni villager"), ("jabbi", "mri_08", "Jabbi villager"), ("puni_elder", "mri_01", "Puni elder"),
    ("hot_dog", "tou_01", "Hot dog vendor"), ("iron_cleft", "tou_10", "Iron Cleft"), ("rawk_hawk", "tou_02", "Rawk Hawk"),
    ("novelist", "usu_01", "Twilight novelist"), ("twilight_mayor", "usu_00", "Mayor of Twilight"),
    ("whacka", "muj_00", "Whacka"), ("castaway", "muj_01", "Castaway sailor"), ("cortez", "muj_00", "Cortez"),
    ("commuter", "rsh_04", "Express businessman"), ("engineer", "rsh_00", "Train engineer"),
    ("goldbob", "pik_00", "Goldbob"), ("mayor_bob", "bom_02", "Mayor Bob"), ("nitoro", "bom_01", "Fahr Bob-omb"),
    ("xnaut", "aji_01", "Off-duty X-Naut"), ("frankly", "gor_02", "Professor Frankly"),
    ("merluvlee", "tik_00", "Merluvlee, grand master"),
]
# the story point each is offered from (kPlayers' story)
STORY_FROM = {
    "deckhand": 23, "old_toad": 23, "sewer_bandit": 23, "charlieton": 71, "henchman": 127, "don_pianta": 230,
    "petal_koopa": 23, "koops_dad": 56, "puni": 126, "jabbi": 126, "puni_elder": 126, "hot_dog": 131,
    "iron_cleft": 177, "rawk_hawk": 177, "novelist": 229, "twilight_mayor": 229, "whacka": 274, "castaway": 274,
    "cortez": 274, "commuter": 283, "engineer": 283, "goldbob": 339, "mayor_bob": 354, "nitoro": 353, "xnaut": 361,
    "frankly": 402, "merluvlee": 402,
}


def esc(s):
    return s.replace("(", "\\(").replace(")", "\\)").replace(".", "\\.")


def duel(key, map_, name, card, device):
    """talk, Play cards, the stage, back, the line and the card said"""
    return (["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start", "wait 200",
             "shot challenge"] + PICK[device] +
            ["wait 600", "shot stage", "wait 6000", "press_until_map b " + map_ + " 20000", "wait 240", "shot after",
             "press a", "wait 60", "shot prize", "press a", "wait 60", "press a", "wait 120"])


def duel_log(key, map_, name, card):
    return [
        "\\[cards3\\] " + esc(name) + "'s talk offers cards in " + map_,
        "\\[cards3\\] test: talking to " + esc(name),
        "\\[cards3\\] " + esc(name) + " offered",
        "\\[cards3\\] duel against " + esc(name),
        "\\[cards3\\] " + esc(name) + "'s deck: ",
        "\\[cards2\\] to the stage from " + map_,
        "\\[cards2\\] the duel is over: ",
        "\\[cards3\\] " + esc(name) + " beaten \\(1-0\\), first: " + esc(card),
    ]


def scenario(desc, env, inputs, log_must, shots, log_must_not=None, settings=None, groups=None, timeout=900,
             extra=None):
    e = dict(BASE_ENV)
    e.update(env)
    s = dict(BASE_SETTINGS)
    s.update(settings or {})
    return {
        "desc": desc,
        "groups": ["cards3"] + (groups or []),
        "versions": ["us"],
        "new": True,
        "env": e,
        "settings": s,
        "input": inputs + ["shot clip_end", "end"],
        "expect_shots": shots,
        "log_must": log_must + ["^\\[input\\] end$"],
        "log_must_not": NO_FAULT + (log_must_not or []),
        "timeout": timeout,
        # (a duel's clip ends on the stage: the computer's duel runs past a clip's 3600 frames to its end)
        "clip": {"from": "@clip_start", "to": "@stage" if "shot stage" in inputs else "@clip_end", "step": 3},
        **(extra or {}),
    }


def build():
    out = {}
    devices = ["pad", "keys", "touch"]
    for (key, map_, name, card, spread), device in zip(AREAS, devices):
        inputs = duel(key, map_, name, card, device) + JOURNAL
        for _ in range(spread - 1):
            inputs += ["press r", "wait 30"]
        inputs += ["shot book_area"]
        out["cards3_" + key + "_" + device] = scenario(
            "Card players across the journey: " + name + " (" + map_ + ") talked to, Play cards chosen by " +
            device + ", the duel on the stage to its end, back in the room their line and the signature card " +
            card + " said; the Journal's Card players book: the record (1 beaten), the area's page with them "
            "beaten 1-0",
            {"TTYD_MAP": map_, "TTYD_CARDS3_TALK": key},
            inputs,
            duel_log(key, map_, name, card) + ["\\[cards3\\] Card players book: \\d+ pages, 1 of 27 beaten"],
            ["challenge", "choice", "stage", "after", "prize", "journal_list", "book_1", "book_area"],
            groups=["cards3_play"])
        out["cards3_" + key + "_" + device]["log_must"].append(JOURNAL_LOG)

    # the book alone: turned by L/R, the stick and a tap on each page, at each width
    turn = ["press r", "wait 30", "shot turn_r", "hold right 6", "wait 30", "shot turn_stick", "tap book:left",
            "wait 30", "shot turn_tap_left", "press l", "wait 30", "tap book:right", "wait 30", "shot turn_tap_right"]
    looks = [
        ("43", {}, {"aspect_ratio": 1, "window_w": 960, "window_h": 720}, None),
        ("169", {}, {"widescreen": 1, "window_w": 1280, "window_h": 720}, None),
        ("219", {}, {"aspect_ratio": 4, "window_w": 1680, "window_h": 720}, None),
        ("phone", {"TTYD_TOUCH_DEVICE": "2532x1170@460,141,0,141,63"}, {"widescreen": 1}, {"build": "touch"}),
    ]
    for look, env, settings, extra in looks:
        e = {"TTYD_MAP": "gor_00", "TTYD_CARDS3_TALK": "deckhand"}
        e.update(env)
        out["cards3_journal_" + look] = scenario(
            "Card players across the journey: after a win against the harbour deckhand, the Journal's Card players "
            "book at " + look + ": every spread readable (names, records, hints), turned by R, the stick and taps",
            e,
            duel("deckhand", "gor_00", "Harbour deckhand", "Bilge Goomba", "pad") + JOURNAL + turn,
            duel_log("deckhand", "gor_00", "Harbour deckhand", "Bilge Goomba"),
            ["challenge", "after", "journal_list", "book_1", "turn_r", "turn_stick", "turn_tap_left", "turn_tap_right"],
            settings=settings, groups=["cards3_look"], extra=extra)
        out["cards3_journal_" + look]["log_must"].append(JOURNAL_LOG)

    # the Tattle cards switch off: the deckhand's talk is his own, no Card players entry in the Journal
    out["cards3_off"] = scenario(
        "Card players across the journey with the Tattle cards mode switch off (mode_on_cards 0): the harbour "
        "deckhand is not offered (his talk is his own), and the Journal has no Card players entry",
        {"TTYD_MAP": "gor_00", "TTYD_CARDS3_TALK": "deckhand", "TTYD_SET_mode_on_cards": "0"},
        ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start", "wait 400",
         "shot room"] + JOURNAL[:13],
        ["\\[cards3\\] test: Harbour deckhand not offered here"],
        ["room", "journal_list"],
        log_must_not=["\\[cards3\\] .*offers cards", "\\[cards3\\] Card players book"],
        settings={"mode_on_cards": 0},
        groups=["cards3_off"],
        timeout=300)
    # (its NO_FAULT has the "not offered" line: off, it is the point)
    out["cards3_off"]["log_must_not"] = [x for x in out["cards3_off"]["log_must_not"]
                                         if "not offered here" not in x]

    # the switch turned off and back on in one run: on, the Journal lists Card players; off, the deckhand's talk is
    # his own and the entry is gone; on again, his talk offers cards and the duel is won (talked to by the "talk"
    # step, as A in front of him: $TTYD_CARDS3_TALK would talk at once)
    deckhand = "sjis:908595768261"  # 水夫Ｂ (its full-width B has no UTF-8 to Shift-JIS way in the talk step)
    to_list = JOURNAL[:12]
    close = ["press_until_control b 600", "wait 60"]
    toggle = (["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start", "wait 120"] +
              to_list + ["shot list_on"] + close +
              ["setting mode_on_cards 0", "wait 60", "shot room_off"] + to_list + ["shot list_off"] + close +
              ["talk " + deckhand, "wait 120", "shot own_talk", "press_until_control a 3000", "wait 60",
               "setting mode_on_cards 1", "wait 60"] + to_list + ["shot list_on_again"] + close +
              ["talk " + deckhand, "wait 200", "shot challenge"] + PICK["pad"] +
              ["wait 600", "shot stage", "wait 6000", "press_until_map b gor_00 20000", "wait 240", "shot after",
               "press a", "wait 60", "shot prize", "press a", "wait 60", "press a", "wait 120"])
    out["cards3_toggle"] = scenario(
        "Card players across the journey with the Tattle cards switch turned off and back on in one run: on, the "
        "Journal lists Card players; off, the harbour deckhand's talk is his own and the entry is gone; on again, "
        "his talk offers cards and the duel is played and won",
        {"TTYD_MAP": "gor_00"},
        toggle,
        ["\\[cards3\\] Harbour deckhand's talk offers cards in gor_00",
         "\\[input\\] setting mode_on_cards = 0",
         "\\[cards3\\] Harbour deckhand's talk is its own again",
         "\\[input\\] setting mode_on_cards = 1",
         "\\[cards3\\] Harbour deckhand offered",
         "\\[cards3\\] duel against Harbour deckhand",
         "\\[cards3\\] Harbour deckhand beaten \\(1-0\\), first: Bilge Goomba"],
        ["list_on", "room_off", "list_off", "own_talk", "list_on_again", "challenge", "choice", "stage", "after",
         "prize"],
        log_must_not=["setting mode_on_cards: no such declared setting"],
        groups=["cards3_off"])

    # every other card player stands in their room at story 405 and their talk offers cards: a practice warp to each
    # room in turn, a still of each (the X-Naut has his own row: he stands only at 361..373)
    sweep = ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start"]
    shots = []
    for map_ in dict.fromkeys(m for _, m, _ in ROSTER if m != "aji_01"):
        sweep += ["practice warp " + map_, "wait 420", "shot " + map_]
        shots.append(map_)
    out["cards3_sweep"] = scenario(
        "Card players across the journey: every card player but the X-Naut found in their room after the story "
        "(405), a practice warp to each room in turn: each one's talk offers cards (a setup name that changed shows "
        "here as a missing line), a still of each room",
        {"TTYD_MAP": "gor_00", "TTYD_CARDS_AUTO": "0", "TTYD_CARDS3_FORCE_WIN": "0"},
        sweep,
        ["\\[cards3\\] " + esc(name) + "'s talk offers cards in " + map_ for _, map_, name in ROSTER
         if map_ != "aji_01"],
        shots, groups=["cards3_sweep"], timeout=1500)
    del out["cards3_sweep"]["clip"]

    # each card player at the first story point they are offered from (kPlayers' story): a practice warp to their
    # room at that point, their talk offers cards there and then (a player whose NPC isn't in the room yet shows as a
    # missing line), a still of each
    window = ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start"]
    shots, seen = [], set()
    for key, map_, name in sorted((r for r in ROSTER if r[1] != "aji_01"), key=lambda r: STORY_FROM[r[0]]):
        window += ["story " + str(STORY_FROM[key]), "practice warp " + map_, "wait 420"]
        if (map_, STORY_FROM[key]) not in seen:
            seen.add((map_, STORY_FROM[key]))
            window += ["shot " + map_ + "_" + str(STORY_FROM[key])]
            shots.append(map_ + "_" + str(STORY_FROM[key]))
    out["cards3_story_window"] = scenario(
        "Card players across the journey: every card player but the X-Naut at the first story point they are offered "
        "from, a practice warp to their room then: each one's NPC there and their talk offering cards at that story, "
        "a still of each room",
        {"TTYD_MAP": "gor_00", "TTYD_STORY": "23", "TTYD_CARDS_AUTO": "0", "TTYD_CARDS3_FORCE_WIN": "0"},
        window,
        ["\\[cards3\\] " + esc(name) + "'s talk offers cards in " + map_ + "(_[a-z])? \\(story " + str(STORY_FROM[key]) +
         "\\)" for key, map_, name in ROSTER if map_ != "aji_01"],
        shots, groups=["cards3_sweep"], timeout=1800)
    del out["cards3_story_window"]["clip"]

    # the off-duty X-Naut: placed in aji_01 between stories 361 and 373, talked to, the duel played and won
    out["cards3_xnaut_pad"] = scenario(
        "Card players across the journey: the off-duty X-Naut, spawned in the X-Naut Fortress (aji_01) at story "
        "365, stands on a floor, his talk offers cards, Play cards by the controller, the duel won, his line and "
        "the Off-duty X-Punch said",
        {"TTYD_MAP": "aji_01", "TTYD_STORY": "365", "TTYD_CARDS3_TALK": "xnaut"},
        duel("xnaut", "aji_01", "Off-duty X-Naut", "Off-duty X-Punch", "pad"),
        ["\\[cards3\\] the off-duty X-Naut placed at "] +
        duel_log("xnaut", "aji_01", "Off-duty X-Naut", "Off-duty X-Punch")[1:],  # (spawned: no "offers" line)
        ["challenge", "choice", "stage", "after", "prize"],
        log_must_not=["\\[cards3\\] the off-duty X-Naut: no floor"], groups=["cards3_play"])

    # the grand master refuses until the Westside champion and 12 card players are beaten: her reason said
    out["cards3_grand_master_waits"] = scenario(
        "Card players across the journey: Merluvlee, the grand master, on a fresh file after the story: Play cards "
        "chosen, she says what is still needed (the Westside champion and 12 card players) and no duel starts",
        {"TTYD_MAP": "tik_00", "TTYD_CARDS3_TALK": "merluvlee"},
        ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", "shot clip_start", "wait 200",
         "shot challenge"] + PICK["pad"] + ["wait 120", "shot why", "press a", "wait 60", "press a", "wait 120",
                                            "shot room"],
        ["\\[cards3\\] Merluvlee, grand master's talk offers cards in tik_00",
         "\\[cards3\\] the grand master waits \\(0 beaten\\)"],
        ["challenge", "choice", "why", "room"],
        log_must_not=["\\[cards3\\] duel against", "\\[cards2\\] to the stage"], groups=["cards3_play"],
        timeout=400)
    return out


def main():
    check = "--check" in sys.argv
    bad = 0
    for name, data in sorted(build().items()):
        path = os.path.join(OUT, name + ".json")
        text = json.dumps(data, indent=1, ensure_ascii=False) + "\n"
        if check:
            try:
                same = open(path, encoding="utf-8").read() == text
            except OSError:
                same = False
            if not same:
                print("differs:", path)
                bad = 1
        else:
            with open(path, "w", encoding="utf-8", newline="\n") as f:
                f.write(text)
    if not check:
        print("wrote", len(build()), "scenarios")
    sys.exit(bad)


if __name__ == "__main__":
    main()
