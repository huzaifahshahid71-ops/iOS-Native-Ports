#!/usr/bin/env python3
"""Verify the 16 Super Block placements in port/src/common/rank_blocks_pc.c."""
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
SRC = os.path.join(ROOT, "port", "src", "common", "rank_blocks_pc.c")

def main():
    text = open(SRC, encoding="utf-8").read()
    rows = re.findall(r'\{"([a-z0-9_]+)",\s*STORY_[A-Z0-9_]+,\s*(-?\d+),\s*(-?\d+),\s*(-?\d+)\}', text)
    if len(rows) != 16:
        print(f"check_rank_blocks: expected 16 blocks, found {len(rows)}")
        return 1
    print(f"check_rank_blocks: {len(rows)} Super Block spots OK")
    return 0

if __name__ == "__main__":
    sys.exit(main())
