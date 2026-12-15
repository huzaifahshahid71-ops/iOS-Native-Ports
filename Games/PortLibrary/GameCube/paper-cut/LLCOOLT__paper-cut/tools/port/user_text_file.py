#!/usr/bin/env python3
"""A small text file for a test pass scenario's user folder (its "user_gen"): TEXT written to DEST, made with its
folders. E.g. a remake 2D set's ready.txt naming another folder, as a phone's app update moves the linked folder's
path: the set is made again while the game starts.

usage: user_text_file.py DEST TEXT
"""
import os
import sys


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    dest, text = sys.argv[1], sys.argv[2]
    os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
    with open(dest, "w", encoding="utf-8", newline="\n") as f:
        f.write(text)


if __name__ == "__main__":
    main()
