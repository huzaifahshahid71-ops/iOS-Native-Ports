#!/usr/bin/env python3
"""GH #120: ja table entries whose format is nothing but conversions ("%s" for "at %s") match every line with the
whole line as their argument. port/settings/tr.cpp's jaFormatFill rejects an argument not shorter than the line, so
these are harmless there, but list them so a new one is a known case. Exit 0 always; prints each bare format."""
import glob, os, re, sys

root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "port", "assets", "lang", "ja")
conv = re.compile(r"%[-+ #0-9.*hlLqjzt]*[a-zA-Z]")
bare = 0
for f in sorted(glob.glob(os.path.join(root, "*.txt"))):
    lines = open(f, encoding="utf-8").read().split("\n")
    for i, t in enumerate(lines):
        if "%" in t and not conv.sub("", t).strip() and conv.search(t) and not t.startswith("#"):
            bare += 1
            print("%s:%d bare format %r" % (os.path.basename(f), i + 1, t))
print("%d bare ja format(s); jaFormatFill's shorter-argument rule covers them" % bare)
