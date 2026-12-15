#!/usr/bin/env python3
"""floor_census_methods.py OUT [--thresh 3]: what each candidate method would leave wrong, from a floor census
(floor_census.py report wrote OUT/rows.json and OUT/census.json).

Per failing point (|gap| > thresh, or no remake floor under a GameCube floor):
  shift   the drawn surface under him (its "<bone>__<material>" or placed object) is off by one amount in this room
          (>= 3 points within 1.5 of their median): a whole-bone move fixes it (kFloorFit's kind)
  bend    the surface is off by varying amounts, gap within the bend's reach (25): a per-vertex bend fixes it
  stairs  as bend, on stairs (GameCube ramp or steps vs the remake's treads): plates / stair stretch
  far     gap past 25 (another storey's surface, a wall top, a pit): no automatic fit; keep the GameCube part,
          hide the remake piece, or a row by hand
  none    no remake surface within 200 (Mario inside remake geometry or over a hole)
Then the character-height alternative: share of the failing points within a clamp of 8 / 12 / 16 / 25.
"""
import argparse
import json
import os
import re
from collections import Counter, defaultdict

import numpy as np

STAIR_RE = re.compile(r"stair|step|kaidan|kaidn|dan_|Ladder", re.I)


def shape_of(r):
    if STAIR_RE.search(r["on"]) or STAIR_RE.search(r["j"]) or STAIR_RE.search(r["hit"]):
        return "stairs"
    return r["shape"]


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--thresh", type=float, default=3.0)
    ap.add_argument("--json", default="")
    a = ap.parse_args()
    rows = json.load(open(os.path.join(a.out, "rows.json")))
    per_room = {}
    tot = Counter()
    clamp = Counter()
    nfail = 0
    shapes_all = Counter()
    shape_fix = defaultdict(Counter)
    for room, rs in rows.items():
        bysurf = defaultdict(list)
        for r in rs:
            if r["rm"] is not None:
                bysurf[r["on"].replace(" above", "").replace(" see-through", "")].append(r["dy"])
        uni = {}
        for s, ds in bysurf.items():
            med = float(np.median(ds))
            near = sum(abs(d - med) < 1.5 for d in ds)
            uni[s] = (len(ds) >= 3 and near >= 0.8 * len(ds), med)
        c = Counter()
        for r in rs:
            sh = shape_of(r)
            if r["rm"] is None:
                kind = "none"
            elif abs(r["dy"]) <= a.thresh:
                continue
            elif not r["on"].split("__")[0].replace(" above", "") or "__" not in r["on"] and r["on"] != "room skinned":
                kind = "placed"  # (a placed object's surface: Mobj_*, a swap; the room fit does not move it)
            elif abs(r["dy"]) > 25:
                kind = "far"
            else:
                s = r["on"].replace(" above", "").replace(" see-through", "")
                if uni.get(s, (False, 0))[0]:
                    kind = "shift"
                else:
                    kind = "stairs" if sh == "stairs" else "bend"
            c[kind] += 1
            tot[kind] += 1
            shapes_all[sh] += 1
            shape_fix[sh][kind] += 1
            nfail += 1
            if r["rm"] is not None:
                for k in (8, 12, 16, 25):
                    if abs(r["dy"]) <= k:
                        clamp[k] += 1
        per_room[room] = dict(c)
    print(f"failing points {nfail}: {dict(tot)}")
    print("by shape:", {k: dict(v) for k, v in shape_fix.items()})
    print("character clamp covers (of failing points with a remake surface):",
          {k: f"{v}/{nfail - tot['none']}" for k, v in sorted(clamp.items())})
    if a.json:
        json.dump(dict(per_room=per_room, tot=dict(tot), shape_fix={k: dict(v) for k, v in shape_fix.items()},
                       clamp=dict(clamp), nfail=nfail), open(a.json, "w"), indent=1)


if __name__ == "__main__":
    main()
