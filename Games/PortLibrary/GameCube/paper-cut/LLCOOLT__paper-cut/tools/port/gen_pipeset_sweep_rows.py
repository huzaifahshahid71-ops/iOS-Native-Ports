#!/usr/bin/env python3
"""The remake rooms' pipeline set sweep: test pass rows that visit every remake room, so Aurora records each room's
pipeline set (AuroraPipelineSetBegin: the pipelines its draws ask for, as configuration hashes and render target
formats) in the row's own cache folder; pipeline_cache.py merge then carries the sets into the bundled seed
(data/initial_pipeline_cache.db), and a player's first visit to a room has them built behind its load.

  gen_pipeset_sweep_rows.py [--per N] [--only FILE]
                                        writes tests/port/testpass/pipesets_sweep_<NN>.json (group remake_pipesets),
                                        N rooms a row (default 30), the rooms read from port/src/common/
                                        remake_3d_rooms_*.inc; --only: the rooms in FILE (one a line, the
                                        ones a sweep left out: a room that holds Mario out of the field refuses
                                        the rest of its row's warps) as pipesets_fill_<NN>.json, group
                                        remake_pipesets_fill (--per 4 keeps a stuck room's loss small)

Each row starts in its first room and warps to the next (practice warp: the game's own map change), shows each for
about 5 seconds and presses B through any message. Run it twice, at the desktop's tier and the phone's
(--env TTYD_REMAKE_PHONE=1: the sets are kept per tier), then merge:

  testpass.py run remake_pipesets --run pipesets_pc --env TTYD_REMAKE_ROOMS_DEV=1
  testpass.py run remake_pipesets --run pipesets_phone --env TTYD_REMAKE_ROOMS_DEV=1 --env TTYD_REMAKE_PHONE=1
  pipeline_cache.py merge --current data/initial_pipeline_cache.db data/initial_pipeline_cache.db \\
      local-docs/testpass/pipesets_pc local-docs/testpass/pipesets_phone
"""
import argparse
import glob
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def rooms():
    out = set()
    for f in glob.glob(os.path.join(ROOT, "port", "src", "common", "remake_3d_rooms_*.inc")):
        for line in open(f, encoding="utf-8"):
            m = re.match(r'\s*\{"([a-z]{3}_[0-9a-z_]+)",\s*"', line)
            if m:
                out.add(m.group(1))
    return sorted(out)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--per", type=int, default=30)
    ap.add_argument("--only", help="a file of rooms (one a line): only those, as pipesets_fill_<NN>.json (group "
                                   "remake_pipesets_fill), for the rooms a sweep left out")
    a = ap.parse_args()
    rs = rooms()
    prefix, group = "pipesets_sweep", "remake_pipesets"
    if a.only:
        want = {l.strip() for l in open(a.only, encoding="utf-8") if l.strip()}
        rs = [r for r in rs if r in want]
        prefix, group = "pipesets_fill", "remake_pipesets_fill"
    out_dir = os.path.join(ROOT, "tests", "port", "testpass")
    for old in glob.glob(os.path.join(out_dir, prefix + "_*.json")):
        os.remove(old)
    chunks = [rs[i:i + a.per] for i in range(0, len(rs), a.per)]
    for n, chunk in enumerate(chunks):
        steps = ["wait 600", "press b", "wait 30", "press b", "wait 120"]  # (fixed waits: a room that never gives control, hei_13, held press_until_control past the timeout)
        for r in chunk[1:]:
            steps += [f"practice warp {r}", "wait 300", "press b", "wait 30", "press b", "wait 30"]
        steps.append("end")
        row = {
            "desc": f"The remake rooms' pipeline set sweep ({n + 1} of {len(chunks)}): {chunk[0]} to {chunk[-1]}, each "
                    f"remake room visited by warp and shown about 5 s, so Aurora records its pipeline set in the "
                    f"row's own cache folder (TTYD_CACHE_DIR), for the bundled seed (tools/port/"
                    f"gen_pipeset_sweep_rows.py has the steps). A warp refused or a room that holds Mario only "
                    f"leaves that room out",
            "groups": [group],
            "versions": ["us"],
            "backend": "offscreen",
            "new": True,
            "user_from": "remake2d_prepare",
            "env": {
                "TTYD_MAP": chunk[0], "TTYD_STORY": "405", "TTYD_EXIT_FRAMES": 30000, "TTYD_WINDOW_SIZE": "640x360",
                "TTYD_REMAKE_ROOT": "{remakedir}", "TTYD_REMAKE_ROOMS_DEV": "1", "TTYD_REMAKE_TEXPACK": "0",
                "TTYD_CACHE_DIR": "{out}/cache",
            },
            "settings": {"skip_scenes": 1, "skip_any_scene": 1, "background_input": 1, "remake_models_on": 1,
                         "remake_maps_on": 1},
            "input": steps,
            "log_must": [r"^\[input\] end$"],
            "log_must_not": ["OSPanic"],
            "timeout": 2400,
            "shots_unchecked": True,
        }
        with open(os.path.join(out_dir, f"{prefix}_{n + 1:02d}.json"), "w", encoding="utf-8",
                  newline="\n") as f:
            f.write(json.dumps(row, indent=1) + "\n")
    print(f"{len(rs)} rooms in {len(chunks)} rows")


if __name__ == "__main__":
    main()
