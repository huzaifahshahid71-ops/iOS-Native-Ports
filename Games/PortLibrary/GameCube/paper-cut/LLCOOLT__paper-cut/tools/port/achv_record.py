#!/usr/bin/env python3
"""An achievements record (or its backup, <record>.prev) as a testpass row's user_gen writes it, for the rows
that prove a file's achievements are never lost (achv_keep_*): each argument one line of the record.
usage: achv_record.py DEST [--cut] [LINE ...]
  no lines: an empty file (as a storage fault can leave one); --cut: the last line without its end (a write cut
  short)"""
import os
import sys

dest = sys.argv[1]
args = sys.argv[2:]
cut = "--cut" in args
lines = [a for a in args if a != "--cut"]
os.makedirs(os.path.dirname(dest), exist_ok=True)
text = "\n".join(lines)
if lines and not cut:
    text += "\n"
with open(dest, "w", encoding="utf-8", newline="\n") as f:
    f.write(text)
