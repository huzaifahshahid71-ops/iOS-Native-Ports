#!/usr/bin/env python3
"""An achievements record as releases before the numbered ids wrote it ("<name key> <date>" lines), for the
migration test (tests/port/testpass/achv_migrate_ids.json): the game must read it and write it back under the
numbers (Castle Crasher 2, Happily Ever After 10), counters kept.
usage: achv_old_record.py DEST   (a testpass row's user_gen)"""
import os
import sys

dest = sys.argv[1]
os.makedirs(os.path.dirname(dest), exist_ok=True)
with open(dest, "w", encoding="utf-8", newline="\n") as f:
    # (name=*: taken as the loaded file's, whatever its player's name)
    f.write("name=*\nchapter1 2026-01-01\ncredits 2026-01-02\nc tower_floor 12\n")
