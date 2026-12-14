"""Commit and push copied upstream sources in batches below GitHub's 2 GB push limit.
Usage: python3 -I batch_push.py <repo_root> <vendoring_log> <branch>
"""
import json, os, subprocess, sys, time

ROOT, LOG, BR = sys.argv[1:4]
LIMIT = 1200 * 1024 * 1024  # raw bytes per batch; packs compress below this
G = ["git", "-C", ROOT, "-c", "user.name=Claude", "-c", "user.email=noreply@anthropic.com"]


def run(args, **kw):
    print("+", " ".join(args[-6:]), flush=True)
    return subprocess.run(args, check=True, **kw)


def push():
    for attempt in range(3):
        r = subprocess.run(["git", "-C", ROOT, "-c", "push.negotiate=true", "push", "-u", "origin", BR], capture_output=True, text=True)
        print(r.stdout[-500:], r.stderr[-800:], flush=True)
        if r.returncode == 0:
            return
        time.sleep(20)
    raise SystemExit("push failed")


V = json.load(open(LOG))
dests = sorted({v["destination"] for v in V.values() if v.get("status") == "copied"})


def size(d):
    t = 0
    for dp, _, fs in os.walk(os.path.join(ROOT, d)):
        for f in fs:
            t += os.path.getsize(os.path.join(dp, f))
    return t


# 1) metadata commit: everything except the copied source folders
run(G + ["add", "-A", "--", ".", *[f":(exclude){d}" for d in dests]])
if subprocess.run(["git", "-C", ROOT, "diff", "--cached", "--quiet"]).returncode:
    run(G + ["commit", "-q", "-m", "Update PortLibrary game READMEs and vendoring report (Git LFS pointer files excluded)"])
    push()

batch, cur, n = [], 0, 0
items = [(d, size(d)) for d in dests]
for i, (d, s) in enumerate(items):
    batch.append(d); cur += s
    nxt = items[i + 1][1] if i + 1 < len(items) else 0
    if cur + nxt > LIMIT or i == len(items) - 1:
        n += 1
        run(G + ["add", "-f", "--", *batch])
        if subprocess.run(["git", "-C", ROOT, "diff", "--cached", "--quiet"]).returncode == 0:
            print(f"BATCH {n} already committed", flush=True)
            batch, cur = [], 0
            continue
        run(G + ["commit", "-q", "-m", f"Copy PortLibrary upstream sources (batch {n}, {len(batch)} repositories, {cur // (1024 * 1024)} MB)\n\n" + "\n".join(batch)])
        push()
        print(f"BATCH {n} DONE {len(batch)} repos {cur // (1024 * 1024)} MB", flush=True)
        batch, cur = [], 0
print("ALL DONE", n, flush=True)
