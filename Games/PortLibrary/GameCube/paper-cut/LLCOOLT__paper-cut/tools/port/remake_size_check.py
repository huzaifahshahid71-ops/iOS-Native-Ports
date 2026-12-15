#!/usr/bin/env python3
"""Every remake character row's drawn height beside its GameCube model's (offline, after one game run).

  python -I tools/port/remake_size_check.py LOG [--iso DISC.iso] [--lo 0.6] [--hi 1.6] [--all]

LOG is a game log made with $TTYD_REMAKE_SIZE_DUMP=1 (remake_3d.cpp rowSizeDump: one "[remake3d] rowsize" line a
row, its k at a GameCube height of 1 and its remake model's height). The GameCube height is the a/<file> model's own
bounds (AnimationPoseData bboxMin/bboxMax y, as remake_3d_pc.c hands it to the draw). A row's drawn height is
k x the remake height ("final" rows: a shared size or a set height) or k x GameCube height x the remake height
("pergc": fitted). Rows whose ratio drawn / GameCube is outside [lo, hi] are printed (--all: every row), and also a
remake model drawn by several rows ("one model, several rows": a whole model under each sub-part's row).
Bounds are only a proxy (a pose, a raised neck): judge a flagged row on stills.
"""
import argparse
import collections
import os
import re
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: TTYD_ISO)
from gcdisc import Disc  # noqa: E402

ROW = re.compile(r"\[remake3d\] rowsize (\S+) (\S+): (final|pergc) k1 ([0-9.]+) h ([0-9.]+)")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("log")
    ap.add_argument("--iso", default=os.environ.get("TTYD_ISO", ""))
    ap.add_argument("--lo", type=float, default=0.6)
    ap.add_argument("--hi", type=float, default=1.6)
    ap.add_argument("--all", action="store_true")
    a = ap.parse_args()
    disc = Disc(a.iso)
    rows = []
    for line in open(a.log, encoding="utf-8", errors="replace"):
        m = ROW.search(line)
        if m:
            rows.append((m.group(1), m.group(2), m.group(3), float(m.group(4)), float(m.group(5))))
    if not rows:
        sys.exit("no rowsize lines in %s (run with TTYD_REMAKE_SIZE_DUMP=1)" % a.log)
    far, by_model = 0, collections.defaultdict(list)
    print("%-16s %-22s %-5s %8s %8s %6s" % ("row", "remake model", "how", "drawn", "GameCube", "ratio"))
    for gc, model, how, k1, h in rows:
        try:
            b = disc.read("a/" + gc)
        except Exception:  # noqa: BLE001  (a row for a file this disc hasn't)
            print("%-16s %-22s no GameCube file" % (gc, model))
            continue
        gh = struct.unpack_from(">f", b, 0xE0)[0] - struct.unpack_from(">f", b, 0xD4)[0]
        drawn = k1 * h if how == "final" else k1 * gh * h
        ratio = drawn / gh if gh > 0.01 else 0.0
        by_model[model].append(gc)
        bad = not (a.lo <= ratio <= a.hi) or h < 0.05  # (a bare skeleton: the remake hangs other models on it)
        far += bad
        if bad or a.all:
            print("%-16s %-22s %-5s %8.1f %8.1f %6.2f%s" % (gc, model, how, drawn, gh, ratio, "  FAR" if bad else ""))
    print("%d rows, %d outside %.1f-%.1fx" % (len(rows), far, a.lo, a.hi))
    for model, gcs in sorted(by_model.items()):
        if len(gcs) > 1:
            print("one model, several rows: %s <- %s" % (model, " ".join(gcs)))


if __name__ == "__main__":
    main()
