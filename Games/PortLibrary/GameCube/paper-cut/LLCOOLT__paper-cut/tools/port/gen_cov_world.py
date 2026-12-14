#!/usr/bin/env python3
"""Coverage rows for Lab world_entrances (COVERAGE_REVIEW_060.md, world_entrances "Row requests"):

  cov_world_use_<pick>       each of the 16 entrance picks no row used: Mario put beside the host (goto, then the
                             stick held towards it), A by the controller (dev pad 1), the speech's pages by scripted
                             A presses (press_until_choice), the pick and its question's answer by dev pad 1, and
                             the mode started ("<Pick> (answer N) to start", "the mode started", the mode's own
                             start line); an S_FORM pick: "<Pick>, the Start menu next" and the Start menu open on
                             the pick's Modes row, then (dojo, curtain call, refights) its form's start row and the
                             mode's own start line; the other seven S_FORM picks stop at the menu (their forms need
                             a second player, a recording, a new file or Paper Cut's full page to start)
  cov_world_door_curtain_progress_off(_frankly)  Curtain call's pick with its Lab off, then on; Progress's off
  cov_world_question_never_more  the question's Never mind (control back, nothing asked) and More options...
  cov_world_chapter_page2    Chapter select's page 2, Chapter 5 started
  cov_world_story_gates(_clerk, _tower)  hosts and picks absent before their story point, there after it

  gen_cov_world.py           write tests/port/testpass/cov_world_*.json
  gen_cov_world.py --check   fail if they differ from what is on disk
"""
import json
import os
import re
import sys

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "tests", "port", "testpass")

SETTINGS = {"window_w": 1280, "window_h": 720, "widescreen": 1, "background_input": 1}
LABS = "all,-pm64_integration"

# host: map (TTYD_MAP), goto spot, the stick's turn to face it, an NPC (says "Right this way!" after a pick: one
# more A), the offers line with every switch the rows set (each label's "(Experimental)" optional: rx_offers)
HOSTS = {
    "bill": dict(map="gor_01", at="-350 0 255", face="up", npc=False,
                 offers="This week (Experimental), Bingo, Daily seed"),
    "merlon": dict(map="gor_01", at="-450 0 255", face="up", npc=False,
                   offers="Battle puzzles, Action-command dojo"),
    "stage": dict(map="gor_01", at="-145 0 300", face="right", npc=True,
                  offers="Map editor (Experimental), Your levels (Experimental), Dungeon master"),
    "notices": dict(map="gor_02,w_bero", at="-500 0 -20", face="up", npc=False,
                    offers="Your Troubles (Experimental), Ghost races (Experimental), Time trials (Experimental)"),
    "frankly": dict(map="gor_02,w_bero", at="-225 0 -20", face="up", npc=False,
                    offers="Progress (Experimental), Leaderboards"),
    "pit": dict(map="tik_06", at="-175 0 -110", face="up", npc=True,
                offers="Pit of 1000, Roguelike, The Paper Tower, "
                       "Pit of 100 Trials in co-op"),
    "door": dict(map="tik_05", at="-125 0 -45", face="up", npc=False,
                 offers="Chapter select, Curtain call (Experimental), Trophy room, Remix (Experimental)"),
    "clerk": dict(map="tou_02", at="265 0 -100", face="right", npc=True,
                  offers="Glitz Pit career, Endless Glitz Pit, Boss rush, Boss Rush 2.0 (Experimental), "
                         "Boss refights, Versus battle, Exhibition matches"),
}
# the switches that show every pick of the offers lines above (hidden by default)
SHOW = {"TTYD_SET_mode_on_dungeon_master": "1", "TTYD_SET_mode_on_leaderboards": "1", "TTYD_SET_mode_on_pit_coop": "1"}

# the 16 picks: (row suffix, host, label, row in the offers, S_FORM's Modes group and row | the question:
# (answer downs, answer logged, the mode's own start line, the wait for it to show)[, S_FORM's start from its form:
# (downs to the row from the form's first, the row, "close": the Start menu closed by Start after A (the mode starts
# then) | "confirm_back": A again to confirm, the Start menu closed by B | "a": a second A, the
# mode's own start line, the wait for it to show)])
FORM, ASK = "form", "ask"
PICKS = [
    ("bingo", "bill", "Bingo", 1, FORM, ("Party games", "Bingo")),
    ("daily_seed", "bill", "Daily seed", 2, FORM, ("Every day", "Daily seed")),
    ("dojo", "merlon", "Action-command dojo", 1, FORM, ("Battles", "Action-command dojo"),
     (4, "Enter the dojo", "confirm_back", [r"\[dojo\] started from gor_01", r"\[dojo\] fight: "], ["wait_seq 4 6000", "wait_command mario 4000"])),
    ("levels", "stage", "Your levels", 1, FORM, ("Just for fun", "Your levels")),
    ("dungeon_master", "stage", "Dungeon master", 2, FORM, ("Party games", "Dungeon master")),
    ("ghost_races", "notices", "Ghost races", 1, FORM, ("Battles", "Ghost races")),
    ("leaderboards", "frankly", "Leaderboards", 1, FORM, ("Battles", "Leaderboards")),
    ("pit_coop", "pit", "Pit of 100 Trials in co-op", 3, FORM, ("Party games", "Pit of 100 Trials in co-op")),
    ("curtain_call", "door", "Curtain call", 1, FORM, ("After the story", "Curtain call and Wrapped"),
     (0, "Replay the curtain call", "close", [r"\[curtain\] \d+ performers"], ["dev wait 600"])),
    ("refights", "clerk", "Boss refights", 4, FORM, ("Battles", "Boss refights"),
     (4, "Fight", "a", [r"\[modes\] refight started \(from tou_02"], ["wait_seq 4 6000", "wait_command mario 4000"])),
    ("roguelike", "pit", "Roguelike", 1, ASK,
     (1, 1, [r"\[rogue\] run from tik_06: seed \d+"], ["dev until pick 30000"])),
    ("paper_tower", "pit", "The Paper Tower", 2, ASK,
     (0, 0, [r"\[tower\] climb from tik_06, seed \d+"], ["dev wait 600"])),
    ("trophy_room", "door", "Trophy room", 2, ASK,
     (0, 0, [r"\[trophy\] visit from tik_05"], ["dev wait 600"])),
    ("glitz_career", "clerk", "Glitz Pit career", 0, ASK,
     (0, 1, [r"\[glitz-career\] new career from tou_02: step"], ["dev wait 600"])),
    ("endless_pit", "clerk", "Endless Glitz Pit", 1, ASK,
     (0, 0, [r"\[modes\] endless pit started \(from tou_02"], ["wait_seq 4 6000", "wait_command mario 4000"])),
    ("boss_rush2", "clerk", "Boss Rush 2.0", 3, ASK,
     (0, 0, [r"\[modes\] boss rush 2\.0 started \(from tou_02"], ["wait_seq 4 6000", "wait_command mario 4000"])),
]

MUST_NOT = ["font: no glyph for", "No messages", r"\[world\] the request lapsed", r"\[world\] .*not placed",
            r"\[world\] .*: not started", r"\[world\] the Start menu: "]


def rx(s):
    return re.escape(s).replace(r"\ ", " ").replace(r"\,", ",")


def rx_offers(offers):
    """the offers line's labels in order, each one's Experimental tag optional (a graduation drops it)"""
    labels = [o.replace(" (Experimental)", "") for o in offers.split(", ")]
    return ", ".join(rx(lab) + r"(?: \(Experimental\))?" for lab in labels)


def walk_up(h):
    """the start: the room reached, Mario beside the host, facing it; the controller attached"""
    return ["wait_seq 2 3000", "press_until_control b 3000", "wait 60", f"goto {h['at']}", "wait 30",
            f"hold {h['face']} 4", "wait 40", "dev pad 1 attach", "dev wait 30", "shot clip_start"]


def talk(h, shot="talk", choice="choice"):
    """A to the host, then A through its speech (however many pages its offers make) to the choice of picks"""
    out = ["dev pad 1 a 4", "dev wait 30", "dev until message typed 900", "dev wait 24", f"shot {shot}",
           "press_until_choice a 1500", "dev until message typed 900", "dev wait 24"]
    if choice:
        out.append(f"shot {choice}")
    return out


def downs(n):
    out = []
    for _ in range(n):
        out += ["dev pad 1 down 4", "dev wait 14"]
    return out


def pick(n, shot=None):
    out = downs(n)
    if shot:
        out += ["dev wait 10", f"shot {shot}"]
    return out + ["dev pad 1 a 4", "dev wait 30"]


def question(shot="question"):
    return ["dev until choice 900", "dev until message typed 900", "dev wait 24", f"shot {shot}"]


def go_line(h):
    """an NPC host's "Right this way!" after the form is asked for: A, if the Start menu isn't up yet"""
    if not h["npc"]:
        return []
    return ["dev wait 40", "dev ifnot menu then pad 1 a 4", "dev wait 20"]


def base(name, desc, h, extra_env=None, shots=(), timeout=600):
    env = {"TTYD_MAP": h["map"], "TTYD_STORY": "405", "TTYD_PARTY": "1", "TTYD_EXIT_FRAMES": 12000,
           "TTYD_LABS": LABS, "TTYD_SET_world_entrances": "1"}
    env.update(SHOW)
    env.update(extra_env or {})
    return {"desc": desc, "groups": ["cov_060", "lab_world_entrances"], "versions": ["us"], "new": True,
            "env": env, "settings": dict(SETTINGS), "input": [], "expect_shots": list(shots),
            "log_must": [], "log_must_not": list(MUST_NOT), "timeout": timeout,
            "clip": {"from": "@clip_start", "to": "@clip_end", "step": 3}}


def use_rows():
    rows = {}
    for suffix, host, label, idx, kind, spec, *then in PICKS:
        h = HOSTS[host]
        wid = f"pc_we_{host}"
        name = f"cov_world_use_{suffix}"
        must = [rf"\[world\] {wid} in {h['map'].split(',')[0]}: placed at", rf"\[world\] {wid}: talk",
                rf"^\[world\] {wid} offers: {rx_offers(h['offers'])}$"]
        inp = walk_up(h) + talk(h) + pick(idx, "picked")
        if kind == FORM:
            group, row = spec
            inp += go_line(h) + ["dev until menu 900", "dev wait 40", "shot menu"]
            must += [rf"\[world\] {wid}: {rx(label)}, the Start menu next",
                     rf"^\[world\] the Start menu on Modes, {rx(group)}, {rx(row)}$"]
            shots = ["talk", "choice", "picked", "menu"]
            started = ""
            if then:
                # the form's own start row, reached by name, A; the mode's own start line
                # (by a count from the form's first row, where the entrance leaves the cursor: dev's row=NAME
                # is no check on the game's own Modes pages; the start_row still shows the cursor on it)
                fdowns, frow, how, own, settle = then[0]
                inp += downs(fdowns) + ["dev wait 10", "shot start_row", "dev pad 1 a 4", "dev wait 20", "shot start_said"]
                if how == "close":
                    inp += ["dev wait 30", "dev pad 1 start 4", "dev wait 30", "dev until nomenu 600"]
                elif how == "confirm_back":  # ("Press A again to confirm.": A; then B out of the pages till it's gone)
                    inp += ["dev pad 1 a 4", "dev wait 30", "shot start_confirmed"]
                    for _ in range(5):
                        inp += ["dev ifnot nomenu then pad 1 cancel 4", "dev wait 30"]
                    inp += ["dev until nomenu 600"]
                else:
                    inp += ["dev pad 1 a 4", "dev wait 14"]
                inp += settle + ["dev wait 60", "shot started"]
                must += own
                shots += ["start_row", "started"]
                started = (f" Then in the form: {frow} by the pad"
                           + (", A again to confirm" if how == "confirm_back" else "")
                           + (", the Start menu closed" if how != "a" else "")
                           + ": the mode starts (its own start line).")
            inp += ["shot clip_end", "end"]
            desc = (f"Modes in the world by the controller: Mario put beside {wid} in {h['map'].split(',')[0]} (goto, "
                    f"the stick towards it), talked to (dev pad 1 A; the speech's pages by scripted A), {label} "
                    f"picked from its offers (their order pinned, so a shifted list fails); "
                    f"an S_FORM pick: the Start menu opens on Modes, {group}, {row}." + started +
                    " Setup: goto beside the host; every pick's Show switch on (mode_on_dungeon_master, "
                    "mode_on_leaderboards, mode_on_pit_coop).")
            timeout = 900 if then else 600
        else:
            ans, logged, own, settle = spec
            inp += question() + downs(ans) + ["dev pad 1 a 4", "dev wait 30"]
            inp += settle + ["dev wait 60", "shot started", "shot clip_end", "end"]
            must += [rf"\[world\] {wid}: {rx(label)} \(answer {logged}\) to start"]
            if host in ("pit", "clerk"):
                must.append(rf"\[world\] {wid}: Mario led to")
            must += [rf"\[world\] {wid}: the mode started"] + own
            shots = ["talk", "choice", "picked", "question", "started"]
            desc = (f"Modes in the world by the controller: Mario put beside {wid} in {h['map'].split(',')[0]} (goto, "
                    f"the stick towards it), talked to (dev pad 1 A; the speech's pages by scripted A), {label} "
                    f"picked from its offers (their order pinned), its question answered "
                    f"by the pad (answer {logged}); "
                    + ("Mario led to the door, " if host in ("pit", "clerk") else "")
                    + "the mode starts (its own start line). Setup: goto beside the host; every pick's Show "
                    "switch on.")
            timeout = 900
        must.append(r"^\[input\] end$")
        r = base(name, desc, h, {"TTYD_SET_lab_curtain_call": "1"} if suffix in ("curtain_call", "trophy_room") else None, shots=shots, timeout=timeout)
        r["input"], r["log_must"] = inp, must
        rows[name] = r
    return rows


def special_rows():
    rows = {}
    door, frankly, clerk, pit = HOSTS["door"], HOSTS["frankly"], HOSTS["clerk"], HOSTS["pit"]

    # Curtain call's pick with its Lab off, then on (the door); Progress's the same (Frankly's notes)
    name = "cov_world_door_curtain_progress_off"
    r = base(name, "Lab curtain_call off (no $TTYD_LABS, so its own switch decides; $TTYD_SET_lab_curtain_call=0): the stage door (tik_05) offers no Curtain call; the Lab turned on in "
             "play (setting lab_curtain_call 1): talked to again, it offers it. Controller (dev pad 1).", door,
             {"TTYD_LABS": None, "TTYD_SET_lab_curtain_call": "0"}, ["host_off", "host_on"])
    r["input"] = (walk_up(door) + talk(door, "talk_off", "host_off")
                  + ["dev pad 1 cancel 4", "dev wait 30", "dev until control 900", "dev wait 30",
                     "setting lab_curtain_call 1", "dev wait 30"]
                  + talk(door, "talk_on", "host_on")
                  + ["dev pad 1 cancel 4", "dev wait 30", "dev until control 900", "shot clip_end", "end"])
    r["log_must"] = [r"^\[world\] pc_we_door offers: (?!.*Curtain call)",
                     r"(?s)setting lab_curtain_call = 1.*\[world\] pc_we_door offers: [^\n]*Curtain call",
                     r"^\[input\] end$"]
    rows[name] = r

    name = "cov_world_door_curtain_progress_off_frankly"
    # (progress_hub has no switch of its own to turn on in play, "setting lab_progress_hub" is no declared setting:
    # off only by $TTYD_SET_lab_progress_hub=0; its on half is cov_world_use_leaderboards's pinned offers line)
    r = base(name, "Lab progress_hub off (no $TTYD_LABS; $TTYD_SET_lab_progress_hub=0, the only way it goes off: "
             "no switch of its own to turn on in play): Frankly's notes (gor_02), read by the controller, offer "
             "Leaderboards alone, no Progress (Leaderboards' Show switch on, so the sign stays). The on half: "
             "cov_world_use_leaderboards's offers line (Progress, Leaderboards).", frankly,
             {"TTYD_LABS": None, "TTYD_SET_lab_progress_hub": "0"}, ["host_off"])
    r["input"] = (walk_up(frankly) + talk(frankly, "talk_off", "host_off")
                  + ["dev pad 1 cancel 4", "dev wait 30", "dev until control 900", "shot clip_end", "end"])
    r["log_must"] = [r"\[world\] pc_we_frankly in gor_02: placed at",
                     r"^\[world\] pc_we_frankly offers: Leaderboards$",
                     r"^\[input\] end$"]
    rows[name] = r

    # Never mind, then More options... (the clerk's Boss rush: 3 loadouts, More options... 4th, Never mind 5th)
    name = "cov_world_question_never_more"
    r = base(name, "The entrance's question by the controller: the Glitz Pit clerk (tou_02), Boss rush, its "
             "loadout question: Never mind (nothing asked, Mario's control back, no start); talked to again, "
             "Boss rush, More options...: the Start menu on Modes, Battles, Boss rush. (Never mind prints no line "
             "of its own: the ordered talk/talk lines with nothing asked between prove it.)", clerk,
             shots=["question", "never", "question2", "more", "menu"])
    r["input"] = (walk_up(clerk) + talk(clerk) + pick(2) + question() + downs(4)
                  + ["dev wait 10", "shot never", "dev pad 1 a 4", "dev wait 30", "dev until control 900",
                     "dev wait 30", "shot never_back"]
                  + talk(clerk, "talk2", "choice2") + pick(2) + question("question2") + downs(3)
                  + ["dev wait 10", "shot more", "dev pad 1 a 4", "dev wait 30"] + go_line(clerk)
                  + ["dev until menu 900", "dev wait 40", "shot menu", "shot clip_end", "end"])
    r["expect_shots"] = ["question", "never", "never_back", "question2", "more", "menu"]
    r["log_must"] = [r"\[world\] pc_we_clerk in tou_02: placed at",
                     r"(?s)\[world\] pc_we_clerk: talk\n(?:(?!to start|the Start menu next).)*?"
                     r"\[world\] pc_we_clerk: talk\n",
                     r"\[world\] pc_we_clerk: Boss rush, the Start menu next",
                     r"^\[world\] the Start menu on Modes, Battles, Boss rush$",
                     r"^\[input\] end$"]
    r["log_must_not"].append(r"\[world\] pc_we_clerk: Boss rush \(answer")
    rows[name] = r

    # Chapter select's second page, Chapter 5
    name = "cov_world_chapter_page2"
    r = base(name, "Chapter select from the stage door (tik_05) by the controller: its question's "
             "'Chapters 5 to 8...' turns the page; Chapter 5 picked: the chapter starts again (answer 5).", door,
             shots=["question", "page2", "started"], timeout=900)
    r["input"] = (walk_up(door) + talk(door) + pick(0) + question() + downs(4)
                  + ["dev pad 1 a 4", "dev wait 30"] + question("page2")
                  + ["dev pad 1 a 4", "dev wait 30", "dev wait 600", "shot started", "shot clip_end", "end"])
    r["expect_shots"] = ["talk", "choice", "question", "page2", "started"]
    r["log_must"] = [r"\[world\] pc_we_door: Chapter select \(answer 5\) to start",
                     r"\[world\] pc_we_door: the mode started",
                     r"\[chapters\] chapter 5 again from tik_05",
                     r"^\[input\] end$"]
    rows[name] = r

    # story gates: a host absent before its story point, placed once the story is past it
    def gate(name, h, wid, story, desc, extra=()):
        r = base(name, desc, h, {"TTYD_STORY": str(story)}, timeout=900)
        m = h["map"].split(",")[0]
        r["input"] = (["wait_seq 2 3000", "press_until_control b 3000", "wait 60", f"goto {h['at']}", "wait 30",
                       f"hold {h['face']} 4", "wait 40", "dev pad 1 attach", "dev wait 30", "shot clip_start",
                       "dev wait 120", "where", "shot gone", "story 405", "dev wait 120", "where", "shot placed"]
                      + list(extra) + ["shot clip_end", "end"])
        r["expect_shots"] = ["gone", "placed"]
        r["log_must"] = [rf"\[input\] where: map '{m}', .*story {story}, ",
                         rf"\A(?:(?!{wid} in {m}: placed)[\s\S])*\[input\] frame \d+: story 405",
                         rf"(?s)\[input\] frame \d+: story 405.*\[world\] {wid} in {m}: placed at",
                         r"^\[input\] end$"]
        return r

    rows["cov_world_story_gates"] = gate(
        "cov_world_story_gates", door, "pc_we_door", 200,
        "Story gate: the stage door sign (tik_05) is not there before the story's ending (story 200, chapter 4: "
        "'where' proves the room and story, the still shows the pedestal bare); the story set past the ending "
        "(story 405) in the same room: the sign is placed.")
    rows["cov_world_story_gates_clerk"] = gate(
        "cov_world_story_gates_clerk", clerk, "pc_we_clerk", 160,
        "Story gate: the Glitz Pit clerk (tou_02) is not there before chapter 3's end (story 160: 'where' proves "
        "the room and story, the still shows the lobby without him); the story set past the ending (story 405) "
        "in the same room: he is placed.")
    # the Paper Tower's pick: the Pit's attendant is there from the prologue, the pick only after the ending
    r = base("cov_world_story_gates_tower", "Story gate of a pick: the Pit's attendant (tik_06) at story 200 "
             "(chapter 4) offers no Paper Tower (an after-the-ending pick); the story set past "
             "the ending (story 405), talked to again: The Paper Tower is offered. Controller (dev pad 1).", pit,
             {"TTYD_STORY": "200"}, ["choice_before", "choice_after"], timeout=900)
    r["input"] = (walk_up(pit) + talk(pit, "talk_before", "choice_before")
                  + ["dev pad 1 cancel 4", "dev wait 30", "dev until control 900", "dev wait 30", "story 405",
                     "dev wait 60"]
                  + talk(pit, "talk_after", "choice_after")
                  + ["dev pad 1 cancel 4", "dev wait 30", "dev until control 900", "shot clip_end", "end"])
    r["log_must"] = [r"^\[world\] pc_we_pit offers: (?!.*Paper Tower)",
                     r"(?s)\[input\] frame \d+: story 405.*\[world\] pc_we_pit offers: [^\n]*The Paper Tower",
                     r"^\[input\] end$"]
    rows["cov_world_story_gates_tower"] = r
    return rows


def build():
    rows = use_rows()
    rows.update(special_rows())
    return rows


def main():
    check = "--check" in sys.argv
    bad = 0
    rows = build()
    for name, data in sorted(rows.items()):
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
        print("wrote", len(rows), "rows")
    sys.exit(bad)


if __name__ == "__main__":
    main()
