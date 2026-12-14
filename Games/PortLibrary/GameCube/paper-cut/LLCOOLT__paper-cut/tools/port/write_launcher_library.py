#!/usr/bin/env python3
"""Test helper (a scenario's user_gen): write DEST as the launcher's library.txt naming the given disc images, so the
launcher starts with them already listed (no 'Found ...' note from Add a game)."""
import os
import sys

dest = sys.argv[1]
os.makedirs(os.path.dirname(dest) or ".", exist_ok=True)
with open(dest, "w", encoding="utf-8") as f:
    f.write("".join(p + "\n" for p in sys.argv[2:]))
