"""Event waits for generated test rows (0.6.0 test sweep, docs/TESTING.md "Wait for the event"): a bare fixed wait
of more than 60 frames before a press or a shot, where the step before it says what it stands in for, becomes an
`until` of that event (input_pc.c, flows_pc.c) and a short settle. A loaded machine's event comes late; the count
didn't wait for it (a press landed on the page before, a still caught Mario still falling into the room).

    from event_waits import eventize
    d = eventize(d)   # a scenario dict: its input script and each online player's, rewritten

What a wait follows, and what it becomes (MAX: four times the wait, at least the floor given):
    the script's start on a $TTYD_MAP warp    until still (the room in, Mario down from the warp)
    press_until_control, goto, walk_to,       until still (Mario on the floor, at rest)
      jump_to, practice warp, wait_map,
      wait_seq 2
    press start, press_until_menu             until menu
    battle, wait_seq 4                        until battle menu (the first command menu up)
    fight, wait_battle                        until battle over, until control
    setting menu_language N                   until language applied
Anything else (a clip's dwell after a shot, a peer's wait, a press timed into an animation) is left as it is;
a wait with a "# dwell" or "# timed" comment too."""
import re

LONG = 60
SETTLE = 20
BATTLE_IN_LONGEST = 1200  # (a fight's curtain and intro up to its first command menu is well within this)
STILL_LONGEST = 600  # (a landing or a warp's fall is over well within this; a longer wait stood in for more)
WAIT = re.compile(r"\s*wait\s+(\d+)\s*(#.*)?$")
INTENT = re.compile(r"#\s*(dwell|timed|on purpose)", re.I)
ACT = re.compile(r"\s*(shot|press|hold|stick|key|tap|hover|drag|back|wheel|rclick|ui_click)\b")


def _max(n, floor):
    return max(floor, 4 * n)


def _event(prev, n, env):
    """the until steps for a wait of n frames after the step prev (None: the script's start); None: left alone"""
    p = (prev or "").split("#")[0].strip()
    if prev is None:
        if not env.get("TTYD_MAP"):
            return None  # (a title-screen start: no room to be ready yet)
        if n > STILL_LONGEST or any(env.get(k) for k in ("TTYD_STORY_KICK", "TTYD_EVENT", "TTYD_BATTLE",
                                                          "TTYD_NOTES_TEST_AFTER")):
            # (a scene played out at the start, not a warp's fall: Mario stands still through it. grad_fewer_flashes'
            #  wait 3000 for tik_05's kicked magic-circle scene became until still, met in 3 frames, r62_twpilot;
            #  the paper notes rows' wait 380 stood for their test notes, placed 300 frames in: until still came first)
            return None
        return [f"until still {_max(n, 1200)}", f"wait {SETTLE}"]  # (the room in, Mario down from the warp)
    if re.match(r"(press_until_control|goto|walk_to|jump_to|practice warp|wait_map|wait_seq 2\b)", p):
        if n > STILL_LONGEST:
            return None  # (a wait that long is for something else: a scene, an NPC's walk, a timer)
        return [f"until still {_max(n, 900)}", f"wait {SETTLE}"]
    if re.match(r"(press start\b|press_until_menu\b)", p):
        return [f"until menu {_max(n, 600)}", "wait 30"]
    if re.match(r"(battle\b|wait_seq 4\b)", p):
        if n > BATTLE_IN_LONGEST:
            # (a wait that long is for turns into the fight, not its first menu: mm_raid_p2's "wait 9000" for
            #  Act II became until battle menu, met at turn 1, and the act's still never came, r70_raid)
            return None
        return [f"until battle menu {_max(n, 1800)}", f"wait {SETTLE}"]
    if re.match(r"(fight\b|wait_battle\b)", p):
        return [f"until battle over {_max(n, 3000)}", f"until control {_max(n, 900)}", f"wait {SETTLE}"]
    if re.match(r"setting menu_language\b", p):
        return ["until language applied 120"]
    return None


def eventize_lines(lines, env):
    """an input script (a list of steps) with its stand-in waits made event waits"""
    if not isinstance(lines, list):
        return lines
    out, i = [], 0
    lines = [str(x) for x in lines]
    while i < len(lines):
        if not WAIT.match(lines[i]):
            out.append(lines[i])
            i += 1
            continue
        j, total, intent = i, 0, False
        while j < len(lines) and WAIT.match(lines[j]):
            total += int(WAIT.match(lines[j]).group(1))
            intent = intent or bool(INTENT.search(lines[j]))
            j += 1
        nxt = lines[j] if j < len(lines) else ""
        prev = next((ln for ln in reversed(out) if ln.split("#")[0].strip()), None)
        steps = None
        if total > LONG and not intent and ACT.match(nxt):
            steps = _event(prev, total, env)
        out += steps if steps is not None else lines[i:j]
        i = j
    return out


def eventize(d):
    """a scenario dict with its input script and each online player's eventized (a copy)"""
    d = dict(d)
    env = d.get("env") or {}
    if isinstance(d.get("input"), list):
        d["input"] = eventize_lines(d["input"], env)
    o = d.get("online")
    if isinstance(o, dict) and isinstance(o.get("players"), list):
        o = dict(o)
        o["players"] = [dict(pl, input=eventize_lines(pl["input"], {**env, **(pl.get("env") or {})}))
                        if isinstance(pl, dict) and isinstance(pl.get("input"), list) else pl for pl in o["players"]]
        d["online"] = o
    return d
