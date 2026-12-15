#!/usr/bin/env python3
"""A test's user folder made to hold the remake sound tables a phone could be left with (tests/port/testpass
aoracle_remake_town_nostems): the cache (remake_sound_tables.txt, written by an earlier row of the same run from
the tester's own remake files) kept, its stem rows ("T ...") taken out, as 0.6.0 wrote it when the remake's names
weren't made yet (the music's voice file unread: tables with presets and rooms but no stems).

  remake_tables_no_stems.py DEST     (DEST: the user folder's remake_sound_tables.txt, rewritten in place)

Nothing of the remake's is committed or copied anywhere: the file is the run's own.
"""
import sys


def main():
    dest = sys.argv[1]
    try:
        lines = open(dest, encoding="utf-8").read().splitlines(True)
    except OSError as e:
        sys.exit(f"no tables cache to rewrite ({e}): the row's user_from must have written one")
    kept = [ln for ln in lines if not ln.startswith("T ")]
    if len(kept) == len(lines):
        sys.exit("the cache has no stem rows to take out")
    open(dest, "w", encoding="utf-8").write("".join(kept))
    print(f"{len(lines) - len(kept)} stem rows taken out")


if __name__ == "__main__":
    main()
