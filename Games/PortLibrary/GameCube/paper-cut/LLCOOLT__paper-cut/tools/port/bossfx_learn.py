"""Drafts tests/port/bossfx_expect.txt from a bossfx_state run's "[bossfx] ... seen:" lines.

    python tools/port/bossfx_learn.py RUN_DIR > draft.txt

Each move's line: game|boss|move|flags|types. types: the effects it spawned that aren't the battle's own on any hit
(those seen in most moves: the "Nice" label, the damage stars, ...), each with a floor on how long it must live (half
what it lived, at most 20 frames); flags: T where something flew from the boss to its target (flight 0..1), M where
the boss itself ran or jumped at it (body 0..1). The draft is what the build did; review it against the contact
sheets before it becomes the table (a move that should fly something and doesn't: add T by hand, and it fails).
"""
import collections
import glob
import os
import re
import sys

SEEN = re.compile(r"^\[bossfx\] (.+?) move (\d+) seen: (\w+) anim .*?, fx (.+?), flight (\d+) samples "
                  r"(-?[\d.]+)\.\.(-?[\d.]+), body (-?[\d.]+)\.\.(-?[\d.]+), smallest", re.M)


def main():
    rows = {}
    for log in glob.glob(os.path.join(sys.argv[1], "**", "log.txt"), recursive=True):
        text = open(log, encoding="utf-8", errors="replace").read()
        for m in SEEN.finditer(text):
            boss, move, game, fx = m.group(1), int(m.group(2)), m.group(3), m.group(4)
            types = {} if fx == "none" else {
                t.split(":")[0]: int(t.split(":")[1].rstrip("+r")) for t in fx.split(",")}
            fly = float(m.group(6)) <= 0.35 and float(m.group(7)) >= 0.65
            body = float(m.group(8)) <= 0.35 and float(m.group(9)) >= 0.65
            rows[(game, boss, move)] = (types, fly, body)
    count = collections.Counter(t for types, _, _ in rows.values() for t in types)
    common = {t for t, n in count.items() if n >= len(rows) * 0.5}
    print("# battle-wide effects left out: " + ", ".join(sorted(common)))
    for (game, boss, move), (types, fly, body) in sorted(rows.items()):
        own = ["%s:%d" % (t, min(20, max(2, life // 2))) for t, life in sorted(types.items()) if t not in common]
        flags = ("T" if fly else "") + ("M" if body and not fly else "") or "-"
        print("%s|%s|%d|%s|%s" % (game, boss, move, flags, ",".join(own) or "-"))


if __name__ == "__main__":
    main()
