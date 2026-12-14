#!/usr/bin/env python3
"""The online relay's daily counts (port/relay: GET /health.json), the last N days, newest first.

  python tools/port/relay_stats.py [--days N] [--relay URL] [--json]

Counts only (the relay keeps nothing personal: no address, name, room code or player id): rooms opened and the
day's peak, joins, failed joins by reason, reconnects and how many worked, how connections ended (clean leaves
against drops) and their close codes, and what the games said went wrong between them (a version mismatch is
refused between the games, never seen by the relay: "refused_version", from the games' own notes).

--relay: the relay's address (wss:// or https://; default the live relay, or $PAPERCUT_RELAY). A GET of
/health.json only: it costs one request of the relay's day and changes nothing.
"""
import argparse
import json
import os
import sys
import urllib.request

LIVE = "https://papercut-relay.llcoolt.workers.dev"

# the failed joins, by reason (the relay's X-Papercut-Refused words; port/relay/src/index.js "refusal")
JOIN_FAILS = [
    ("no_host", "room not found (no one hosting)"),
    ("full", "room full"),
    ("watch_full", "watchers full"),
    ("host_taken", "room has a host"),
    ("removed", "ticket removed by the host"),
    ("blocked", "address blocked by the host"),
    ("today", "relay's day used up"),
    ("slow_room", "too many tries"),
    ("bad_code", "not a room code"),
    ("bad_role", "bad role"),
    ("not_websocket", "not a WebSocket"),
]


def http_url(relay):
    relay = relay.rstrip("/")
    if relay.startswith("wss://"):
        return "https://" + relay[6:]
    if relay.startswith("ws://"):
        return "http://" + relay[5:]
    return relay


def fetch(relay):
    req = urllib.request.Request(http_url(relay) + "/health.json", headers={"User-Agent": "papercut-relay-stats"})
    with urllib.request.urlopen(req, timeout=20) as res:
        return json.loads(res.read().decode("utf-8"))


def pct(a, b):
    return "-" if b == 0 else "%d%%" % round(100.0 * a / b)


def day_lines(d):
    c = d["counts"]
    g = lambda group, name: c.get(group, {}).get(name, 0)
    rooms, refused, resume, end = c.get("rooms", {}), c.get("refused", {}), c.get("resume", {}), c.get("end", {})
    joins = sum(c.get("join", {}).values())
    fails = sum(refused.values())
    out = []
    out.append("  rooms opened %d (%d listed, %d private), peak %d rooms / %d players" % (
        g("rooms", "opened"), g("rooms", "listed"), g("rooms", "private"), d["peak"]["rooms"], d["peak"]["players"]))
    out.append("  joins %d, failed %d (%s of tries)" % (joins, fails, pct(fails, joins + fails)))
    # a reconnect refused because its place is gone is counted as "full" and "expired" both: shown as expired
    expired = resume.get("expired", 0)
    parts = []
    for key, words in JOIN_FAILS:
        n = refused.get(key, 0)
        if key == "full":
            n = max(0, n - expired)
        if n:
            parts.append("%s %d" % (words, n))
    if expired:
        parts.append("reconnect ticket expired %d" % expired)
    if g("play", "refused_version"):
        parts.append("version mismatch %d" % g("play", "refused_version"))
    for k in ("refused_disc", "refused_mods", "refused_pm64"):
        if g("play", k):
            parts.append("%s %d" % (k.replace("refused_", "") + " mismatch", g("play", k)))
    out.append("    by reason: " + (", ".join(parts) if parts else "none"))
    asked = resume.get("asked", 0)
    out.append("  reconnects %d: %d worked (%s), %d expired, %d refused" % (
        asked, resume.get("ok", 0), pct(resume.get("ok", 0), asked), expired, resume.get("refused", 0)))
    ends = sum(end.values())
    dropped = end.get("dropped", 0) + end.get("away", 0) + end.get("other", 0)
    out.append("  connections ended %d: %d clean, %d dropped or lost (%s), %d replaced by a reconnect, %d closed by "
               "the relay's guards" % (ends, end.get("clean", 0), dropped, pct(dropped, ends), end.get("replaced", 0),
                                       sum(end.get(k, 0) for k in ("removed", "blocked", "flood", "too_long",
                                                                   "bad_split"))))
    re_ = c.get("room_end", {})
    if sum(re_.values()):
        out.append("  rooms ended: host left %d, host away %d, host dropped mid-room %d, other %d" % (
            re_.get("host_clean", 0), re_.get("host_away", 0), re_.get("host_dropped", 0), re_.get("host_other", 0)))
    codes = {k: v for k, v in c.get("close", {}).items() if v}
    if codes:
        out.append("  close codes: " + ", ".join("%s %d" % (k.lstrip("c"), v) for k, v in codes.items()))
    errs = {k: v for k, v in c.get("error", {}).items() if v}
    if errs:
        out.append("  errors: " + ", ".join("%s %d" % kv for kv in errs.items()))
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--days", type=int, default=7, help="how many days (the relay keeps 14)")
    ap.add_argument("--relay", default=os.environ.get("PAPERCUT_RELAY", LIVE))
    ap.add_argument("--json", action="store_true", help="the relay's JSON as it is")
    a = ap.parse_args()
    try:
        rep = fetch(a.relay)
    except Exception as e:  # (a relay without /health.json, offline)
        print("couldn't read %s/health.json: %s" % (http_url(a.relay), e), file=sys.stderr)
        return 1
    if a.json:
        print(json.dumps(rep, indent=1))
        return 0
    now = rep.get("now", {})
    print("%s: now %d players in %d rooms" % (http_url(a.relay), now.get("players", 0), now.get("rooms", 0)))
    for i, d in enumerate(rep.get("days", [])[:max(1, a.days)]):
        print("\n%s%s" % (d["day"], " (today, so far)" if i == 0 else ""))
        c = d["counts"]
        if not any(sum(c.get(k, {}).values()) for k in ("join", "refused", "end", "error")) and not d["peak"]["players"]:
            print("  nothing")
            continue
        print("\n".join(day_lines(d)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
