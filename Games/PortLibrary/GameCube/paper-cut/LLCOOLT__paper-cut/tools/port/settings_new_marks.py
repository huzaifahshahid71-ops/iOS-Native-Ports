#!/usr/bin/env python3
"""The settings page's "new" marks mean new in this version: a row is NEW in port/settings/settings_layout.cpp's
kLayout only when the last release (a git tag, v0.5.1 by default) had no such setting: the same label added to the
same tab, listed in its kLayout or added by a feature (portSettingsAdd*). Re-run after a merge (rows come and go):

  settings_new_marks.py [--tag v0.5.1]          take the mark off each row the release had (NEW -> ITEM)
  settings_new_marks.py --check [--tag v0.5.1]  fail if a row the release had is marked

Only marks come off: a row a feature adds from a table (its label not a literal) can't be told new from here.
A row renamed since the release is new by this rule: list it in RENAMED to keep it unmarked."""
import argparse
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
LAYOUT = os.path.join(ROOT, "port", "settings", "settings_layout.cpp")
# label now -> its label in the release (a rename, or one moved under a new name: not new to a player)
RENAMED = {
    # Plan 1 T3: one name each (the same settings, the same keys)
    "Setup codes": "Settings presets",
    "Rule sets": "Presets",
    "Battles that play themselves": "Story mode",
    "Use a character pack": "Character pack",
    "Daily shop specials: today's": "Today's specials",
    "Paper Mario 64 bosses: list": "Paper Mario 64 boss list",
    "Paper Mario 64 bosses: level": "Bosses: Scale to your level",
    "Paper Mario 64 bosses: in the story": "Paper Mario 64 bosses in the story",
    "Paper Mario 64 bosses: in their chapters": "Paper Mario 64 boss places",
    "Paper Mario 64 bosses: in Star Haven": "Paper Mario 64 bosses in Star Haven",
    "Paper Mario 64 bosses: music": "Bosses play their own music",
}
# Plan 1 T2: each mode's on/off moved from Enhancements > Field to Modes > Show or hide modes as "Show <mode>"
# (its label in the release: the mode's name on Enhancements; Curtain call's switch had a longer one)
SHOWN_WAS = {"Curtain call": "Curtain call after the credits"}


def release_pair(tab, label):
    """(tab, label) as the release had this row"""
    if tab == "Modes" and label.startswith("Show "):
        name = label[len("Show "):]
        return "Enhancements", SHOWN_WAS.get(name, name)
    return tab, RENAMED.get(label, label)

TOKEN = re.compile(r'\b(TAB|PAGE|NEW_FROM|NEW|ITEM|FROM|REMAKE_NEW|REMAKE)\("((?:[^"\\]|\\.)*)"(?:,\s*("[^"]*"|\w+))?')
ADD = re.compile(r'portSettingsAdd\w*\(\s*("[^"]*"|[^,()]+),\s*"((?:[^"\\]|\\.)*)"')
UNMARK = {"NEW": "ITEM", "NEW_FROM": "FROM", "REMAKE_NEW": "REMAKE"}


def git(*args):
    return subprocess.run(["git", "-C", ROOT, *args], capture_output=True, text=True, encoding="utf-8",
                          errors="replace", check=True).stdout


def rows_of(layout):
    """each row of a kLayout as (the tab its feature adds it to, label, match): a setting is that pair (a label
    alone can be two rows: a mode's switch on Enhancements and the mode's own row on Modes)"""
    out, tab = [], None
    for m in TOKEN.finditer(layout):
        kind, label, arg = m.groups()
        if kind == "TAB":
            tab = label
        elif kind != "PAGE":
            t = "Enhancements" if kind.startswith("REMAKE") else arg.strip('"') if arg else tab
            out.append((t, label, m))
    return out


def old_settings(tag):
    pairs = {(t, l) for t, l, _ in rows_of(git("show", f"{tag}:port/settings/settings_layout.cpp"))}
    loose = set()
    files = [f.split(":", 1)[1] for f in git("grep", "-l", "portSettingsAdd", tag, "--", "port").splitlines()]
    blobs = "".join(tag + ":" + f + "\n" for f in files)
    out = subprocess.run(["git", "-C", ROOT, "cat-file", "--batch"], input=blobs.encode(), capture_output=True,
                         check=True).stdout.decode("utf-8", "replace")
    for m in ADD.finditer(out):
        tab, label = m.groups()
        if tab.startswith('"'):
            pairs.add((tab.strip('"'), label))
        else:
            loose.add(label)  # (its tab a name in the code: by label alone)
    return pairs, loose


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--tag", default="v0.5.1")
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    pairs, loose = old_settings(a.tag)
    text = open(LAYOUT, encoding="utf-8").read()
    start = text.index("const Row kLayout[] = {")
    end = text.index("\n};", start)
    body = text[start:end]
    wrong, parts, at, marked = [], [], 0, 0
    for tab, label, m in rows_of(body):
        kind = m.group(1)
        was_tab, was_label = release_pair(tab, label)
        if kind not in UNMARK:
            continue
        if (was_tab, was_label) in pairs or was_label in loose:
            wrong.append((tab, label))
            parts += [body[at:m.start()], UNMARK[kind]]
            at = m.start() + len(kind)
        else:
            marked += 1
    body2 = "".join(parts) + body[at:]
    for tab, label in wrong:
        print(f"in {a.tag} already: {tab} / {label}")
    print(f"{marked} rows new since {a.tag}; {len(wrong)} marks {'wrong' if a.check else 'taken off'}")
    if a.check:
        return 1 if wrong else 0
    if wrong:
        with open(LAYOUT, "w", encoding="utf-8", newline="") as f:
            f.write(text[:start] + body2 + text[end:])
    return 0


if __name__ == "__main__":
    sys.exit(main())
