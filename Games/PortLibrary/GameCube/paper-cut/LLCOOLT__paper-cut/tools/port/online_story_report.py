#!/usr/bin/env python3
"""The online story playthrough's report: every online_story row of a testpass run, pass or fail, and each failure
with its place (the host's map, input step and story value), grouped by kind.

    python tools/port/online_story_report.py RUN [--out FILE.md]

RUN: a testpass run's name (local-docs/testpass/RUN) or its folder.
"""
import argparse
import glob
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import online_follow  # noqa: E402

REPO = os.path.dirname(os.path.dirname(HERE))
CUES = re.compile(r"\[input\] FAIL|STUCK|DRIFT|not reached in|WORLD MISMATCH|crash|this game's own battle|isn't one this room")


def kind_of(why):
    """a non-follow failure's kind"""
    if why.startswith("follow: "):
        return "follow"
    if "crash" in why.lower() or "exit -" in why or "exit 3221" in why:
        return "crash"
    if "DRIFT" in why or "progress differs" in why or "MISMATCH" in why:
        return "drift"
    if "never linked" in why or "names of" in why:
        return "link"
    if "log lacks /^\\[input\\] save" in why or "log lacks" in why:
        return "segment unfinished"
    if "ran too long" in why or "stuck" in why or "input" in why:
        return "segment stalled"
    if "same_where" in why or "where" in why:
        return "where"
    return "other"


def place_of_stall(d, role="host"):
    """where the host's game was when it stopped: its last [online-follow] line"""
    p = os.path.join(d, role, "log.txt")
    if not os.path.exists(p):
        return ""
    recs = online_follow.parse(open(p, encoding="utf-8", errors="replace").read())
    return online_follow.place(recs[-1]) if recs else ""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("run")
    ap.add_argument("--out")
    a = ap.parse_args()
    root = a.run if os.path.isdir(a.run) else os.path.join(REPO, "local-docs", "testpass", a.run)
    rows = []
    for rj in sorted(glob.glob(os.path.join(root, "online_story*", "*", "result.json"))):
        r = json.load(open(rj, encoding="utf-8"))
        rows.append((os.path.dirname(rj), r))
    lines = [f"# Online story playthrough: {os.path.basename(root)}", ""]
    npass = sum(1 for _, r in rows if r.get("ok") and not r.get("skipped"))
    nskip = sum(1 for _, r in rows if r.get("skipped"))
    lines.append(f"{npass} passed, {len(rows) - npass - nskip} failed, {nskip} skipped, of {len(rows)} segments.")
    lines.append("")
    lines.append("| Segment | Result | Seconds | Failures |")
    lines.append("|---|---|---|---|")
    follow_all = []
    other_all = []
    for d, r in rows:
        name = r["scenario"]
        why = r.get("why") or []
        if isinstance(why, str):
            why = [why]
        res = "skip" if r.get("skipped") else ("PASS" if r.get("ok") else "FAIL")
        kinds = sorted({kind_of(w) for w in why})
        lines.append(f"| {name} | {res} | {r.get('seconds', '')} | {', '.join(kinds)} |")
        for f in (r.get("follow") or {}).get("failures", []):
            follow_all.append((name, f))
        for w in why:
            k = kind_of(w)
            if k != "follow":
                other_all.append((name, k, w, place_of_stall(d) if k in ("segment stalled", "segment unfinished",
                                                                         "crash") else ""))
    lines += ["", "## Follow failures (a guest left behind)", ""]
    if not follow_all:
        lines.append("None.")
    by = {}
    for name, f in follow_all:
        by.setdefault(f["kind"], []).append((name, f))
    for k in sorted(by):
        lines.append(f"### {k} ({len(by[k])})")
        lines.append("")
        for name, f in by[k]:
            lines.append(f"- **{name}**, {f.get('role')}: map {f.get('map')}, story {f.get('story')}, step "
                         f"{f.get('step')} `{f.get('text', '')}`: {f.get('detail')}")
        lines.append("")
    lines += ["## Other failures", ""]
    if not other_all:
        lines.append("None.")
    for name, k, w, where in other_all:
        lines.append(f"- **{name}** ({k}): {w[:300]}" + (f" [host last at: {where}]" if where else ""))
    lines += ["", "## What the failing rows' games said", ""]
    for d, r in rows:
        if r.get("ok"):
            continue
        said = []
        for role in sorted(os.listdir(d)):
            p = os.path.join(d, role, "log.txt")
            if not os.path.isfile(p):
                continue
            for ln in open(p, encoding="utf-8", errors="replace"):
                if CUES.search(ln):
                    said.append(f"  - {role}: `{ln.strip()[:240]}`")
                    if sum(1 for x in said if x.startswith(f"  - {role}:")) >= 4:
                        break
        if said:
            lines.append(f"- **{r['scenario']}**")
            lines += said
    text = "\n".join(lines) + "\n"
    if a.out:
        open(a.out, "w", encoding="utf-8", newline="\n").write(text)
    print(text)


if __name__ == "__main__":
    main()
