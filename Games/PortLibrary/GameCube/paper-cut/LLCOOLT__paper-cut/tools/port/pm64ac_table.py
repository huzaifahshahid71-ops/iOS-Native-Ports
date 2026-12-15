"""The PM64 move timing table from a pm64ac run (tools/port/gen_pm64ac.py's rows): for each partner, look and move,
the action command's parameters (AcSetParamAll's: for a mash meter the input, time limit, width, gain, drain, level
size and goal; for a hold, the time and window), how many frames it ran and the move's whole length in frames,
from the log lines battle_ac.c and story_test_aurora.c write. A move whose numbers differ between the looks is
marked: a community animation must never change a move's timing.

usage: pm64ac_table.py RUN   (local-docs/testpass/RUN, or its folder)
"""
import glob
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
USED = re.compile(r"^\[movesweep\] \S+ '([^']+)' \(row \d+ of \d+, rank \d\): used$")
OVER = re.compile(r"^\[movesweep\] \S+ '([^']+)' \(row \d+ of \d+, rank \d\): (?:back to the menu|battle over) \((\d+) frames\)$")
PARAMS = re.compile(r"^\[ac\] command (\d+) params ([-\d ]+), gauge ([-\d ]+), flags (\d+), ran (\d+) frames$")
TOOK = re.compile(r"^\[movesweep\] \S+ '([^']+)' \(row \d+ of \d+, rank \d\): the move took (\d+) frames$")
RESULT = re.compile(r"^\[ac\] command (\d+) of unit kind \d+: result (\d+) \((\w+)\), auto \d, out (-?\d+) (-?\d+) (-?\d+)")


def read(log):
    moves, cur = [], None
    for line in open(log, encoding="utf-8", errors="replace"):
        line = line.rstrip("\r\n")
        m = USED.match(line)
        if m:
            cur = {"move": m.group(1), "acs": []}
            moves.append(cur)
            continue
        if cur is None:
            continue
        m = RESULT.match(line)
        if m:
            cur["acs"].append({"id": int(m.group(1)), "result": m.group(3), "out": m.group(5)})
            continue
        m = PARAMS.match(line)
        if m and cur["acs"]:
            cur["acs"][-1].update(params=m.group(2).strip(), ran=int(m.group(5)))
            continue
        m = TOOK.match(line)
        if m and m.group(1) == cur["move"]:
            cur["took"] = int(m.group(2))
            continue
        m = OVER.match(line)
        if m and m.group(1) == cur["move"]:
            cur["frames"] = cur.get("took", int(m.group(2)))
            cur = None
    return moves


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 2
    run = sys.argv[1]
    root = run if os.path.isdir(run) else os.path.join(REPO, "local-docs", "testpass", run)
    table = {}
    for log in sorted(glob.glob(os.path.join(root, "pm64ac_*_*", "us", "log.txt"))):
        name = log.replace("\\", "/").split("/")[-3]
        m = re.match(r"pm64ac_(\w+?)_(ttyd|pm64)$", name)
        if not m:
            continue
        for mv in read(log):
            table.setdefault((m.group(1), mv["move"]), {})[m.group(2)] = mv
    print("| partner | move | command (id: params) | ran | move frames TTYD look | move frames PM64 look |")
    print("|---|---|---|---|---|---|")
    for (who, move), looks in table.items():
        t, p = looks.get("ttyd", {}), looks.get("pm64", {})
        acs = t.get("acs") or p.get("acs") or []
        cmd = "; ".join(f"{a['id']}: {a.get('params', '?')}" for a in acs) or "none"
        ran = "/".join(str(a.get("ran", "?")) for a in acs) or "-"
        mark = "" if t.get("frames") == p.get("frames") else " (differs)"
        print(f"| {who} | {move} | {cmd} | {ran} | {t.get('frames', '?')}{mark} | {p.get('frames', '?')} |")
    return 0


if __name__ == "__main__":
    sys.exit(main())
