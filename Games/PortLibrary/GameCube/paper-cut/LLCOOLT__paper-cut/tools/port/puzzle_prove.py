#!/usr/bin/env python3
"""Prove the battle puzzles solvable: each written solution (port/src/aurora/puzzle_solutions.c) played through
the menus by the test hands ($TTYD_PUZZLE_SOLVE=1, $TTYD_HANDS=1) in the Aurora build, offscreen.

  puzzle_prove.py --exe BUILD/ttyd.exe --iso DISC.iso --out DIR [--only 52,53,m60] [--jobs 4] [--chunk 6]

Solutions are grouped by how they play (action commands pressed or not, the guard mode) and each group's puzzles
run one after another in one game ($TTYD_PUZZLE_TEST=a,b,c). Every launch: TTYD_FAST=1, a fresh user folder
(skip_intro=1, fullscreen=0), offscreen, through game_slot.sh when it is there. Writes DIR/proofs.json and prints
a line a puzzle: proven (turns, par) or not (the judge's reason)."""
import argparse
import concurrent.futures
import json
import os
import re
import shutil
import subprocess
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = os.path.join(REPO, "port", "src", "aurora")
SLOT = os.path.join(os.path.dirname(REPO), "game_slot.sh")
PRESS = "a@ac,left+full@acstart..zone"


def puzzles():
    """the puzzles' names in their order (1-based numbers)"""
    text = open(os.path.join(SRC, "puzzles_aurora.c"), encoding="utf-8").read()
    body = text[text.index("static const Puzzle kPuzzles[] = {"):]
    body = body[:body.index("\n};")]
    return re.findall(r'\{[PV]\("((?:[^"\\]|\\.)*)"', body)


def solutions(path=None):
    if path:  # (a draft file: the same lines, tried without a rebuild)
        body = open(path, encoding="utf-8").read()
    else:
        text = open(os.path.join(SRC, "puzzle_solutions.c"), encoding="utf-8").read()
        body = text[text.index("kSolutions[] = {"):]
        body = body[:body.index("\n};")]
    out = []
    for m in re.finditer(r'\{"((?:[^"\\]|\\.)*)",\s*(\d),\s*(\d),\s*"([^"]*)"\}', body):
        out.append({"puzzle": m.group(1), "ac": int(m.group(2)), "guard": int(m.group(3)), "steps": m.group(4)})
    return out


def run(exe, iso, out, name, items, ac, guard, timeout, probe=False, drafts=None):
    user = os.path.join(out, name, "user")
    shutil.rmtree(os.path.join(out, name), ignore_errors=True)
    os.makedirs(user)
    with open(os.path.join(user, "settings.txt"), "w", newline="\n") as f:
        for k, v in {"skip_intro": 1, "fullscreen": 0, "discord_status": 0, "settings_hint_shown": 1,
                     "update_check": 0, "paper_notes": 0, "wide_hud_050": 1, "skip_scenes": 1,
                     "skip_any_scene": 1, "battle_speed": 2}.items():
            f.write(f"{k}={v}\n")
    env = {k: v for k, v in os.environ.items() if not k.startswith("TTYD_")}
    env.update(TTYD_FAST="1", TTYD_USER_DIR=user, TTYD_OFFSCREEN="1", TTYD_NO_LAUNCHER="1",
               TTYD_WINDOW_POS="-5000,-5000", SDL_WINDOW_ACTIVATE_WHEN_SHOWN="0", TTYD_WATCHDOG="60",
               TTYD_CACHE_DIR=os.path.join(out, ".cache"), TTYD_SHOT_DIR=os.path.join(out, name, "shots"),
               TTYD_MAP="gor_01", TTYD_PUZZLE_TEST=",".join(items), TTYD_PUZZLE_TEST_EXIT="1",
               TTYD_PUZZLE_SOLVE="1", TTYD_HANDS="1", TTYD_RESULTS_PICK="leave", TTYD_AUTO_TEXT="1",
               TTYD_AUTO_BATTLE_TURNS="300", TTYD_AUTO_BATTLE_FRAMES="9000", TTYD_HANDS_GUARD=str(guard),
               TTYD_EXIT_FRAMES=str(30000 * len(items)))
    # (the timed presses run under an input script: one that only waits)
    script = os.path.join(out, name, "input.txt")
    with open(script, "w") as f:
        f.write("wait 999999" + chr(10))
    env.update(TTYD_INPUT=script, TTYD_AC_LOG="1")
    if drafts:
        env["TTYD_PUZZLE_SOLUTIONS"] = os.path.abspath(drafts)
    if ac:
        env["TTYD_P1_PRESS"] = PRESS
    if probe:  # (writing puzzles: each battle's units and the hits, the computer winning it)
        for k in ("TTYD_PUZZLE_SOLVE", "TTYD_HANDS", "TTYD_HANDS_GUARD"):
            env.pop(k, None)
        env.update(TTYD_GOD="1", TTYD_AUTO_BATTLE="1")
    cmd = [exe, iso]
    if os.path.exists(SLOT):
        cmd = ["bash", SLOT] + cmd
    log = os.path.join(out, name, "log.txt")
    with open(log, "w", encoding="utf-8", errors="replace") as f:
        proc = subprocess.Popen(cmd, env=env, stdout=f, stderr=subprocess.STDOUT)
        try:
            proc.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            # (the whole tree: through game_slot.sh the game is a grandchild, left running when only bash went)
            if os.name == "nt":
                subprocess.run(["taskkill", "/T", "/F", "/PID", str(proc.pid)], capture_output=True)
            proc.kill()
            proc.wait()
            f.write("\n[prove] TIMEOUT\n")
    return log


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--exe", required=True)
    ap.add_argument("--iso", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--only", default="")
    ap.add_argument("--jobs", type=int, default=4)
    ap.add_argument("--chunk", type=int, default=6)
    ap.add_argument("--timeout", type=int, default=1500)
    ap.add_argument("--probe", default="", help="puzzle numbers: their battles' units (no proof)")
    ap.add_argument("--solutions", default="", help="a draft file of solution lines, read before the built-in ones")
    a = ap.parse_args()
    if a.probe:
        os.makedirs(a.out, exist_ok=True)
        items = a.probe.split(",")
        chunks = [items[k::a.jobs] for k in range(a.jobs)]
        with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
            logs = list(pool.map(lambda c: run(a.exe, a.iso, a.out, f"probe{chunks.index(c)}", c, 1, 0, a.timeout,
                                               True), [c for c in chunks if c]))
        for log in logs:
            for line in open(log, encoding="utf-8", errors="replace"):
                if re.match(r"\[(puzzles|recap)\]", line):
                    print(line.rstrip())
        return 0
    names = puzzles()
    index = {n: i + 1 for i, n in enumerate(names)}
    sols = solutions(a.solutions or None)
    want = set(x for x in a.only.split(",") if x)
    groups = {}
    for s in sols:
        master = s["puzzle"].startswith("m:")
        n = index.get(s["puzzle"][2:] if master else s["puzzle"])
        if n is None:
            print(f"no puzzle named {s['puzzle']}")
            continue
        item = ("m" if master else "") + str(n)
        if want and item not in want:
            continue
        groups.setdefault((s["ac"], s["guard"]), []).append(item)
    jobs = []
    for (ac, guard), items in groups.items():
        for k in range(0, len(items), a.chunk):
            chunk = items[k:k + a.chunk]
            jobs.append((f"g{ac}{guard}_{k // a.chunk}", chunk, ac, guard))
    os.makedirs(a.out, exist_ok=True)
    results = {}
    with concurrent.futures.ThreadPoolExecutor(a.jobs) as pool:
        futs = {pool.submit(run, a.exe, a.iso, a.out, name, items, ac, guard, a.timeout, False, a.solutions or None):
                (name, items)
                for name, items, ac, guard in jobs}
        for fut in concurrent.futures.as_completed(futs):
            name, items = futs[fut]
            text = open(fut.result(), encoding="utf-8", errors="replace").read()
            for item in items:
                n = item.lstrip("m")
                master = item.startswith("m")
                tag = rf"\[puzzles\] {n}{' master' if master else ''}"
                done = re.search(tag + r" (solved|failed) in (\d+) turns.*?\(par (\d+)\)", text)
                judged = re.findall(rf"\[puzzles\] {n} judged: .*", text)
                results[item] = {"name": names[int(n) - 1], "run": name,
                                 "solved": bool(done and done.group(1) == "solved"),
                                 "turns": int(done.group(2)) if done else None,
                                 "par": int(done.group(3)) if done else None,
                                 "judged": judged[-1] if judged else None}
    with open(os.path.join(a.out, "proofs.json"), "w") as f:
        json.dump(results, f, indent=1)
    ok = 0
    for item in sorted(results, key=lambda x: (int(x.lstrip("m")), x)):
        r = results[item]
        ok += r["solved"]
        print(f"{item:>5} {r['name'][:24]:24} {'PROVEN' if r['solved'] else 'no':6} turns {r['turns']} par {r['par']}"
              f"  {'' if r['solved'] else (r['judged'] or 'never judged: ' + r['run'])}")
    print(f"{ok} of {len(results)} proven")
    return 0 if ok == len(results) else 1


if __name__ == "__main__":
    sys.exit(main())
