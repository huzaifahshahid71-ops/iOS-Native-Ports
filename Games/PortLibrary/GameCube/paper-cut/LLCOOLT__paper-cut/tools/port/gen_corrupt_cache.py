#!/usr/bin/env python3
"""A damaged cache database for the test pass (the corrupt-cache row): gen_corrupt_cache.py DEST dawn|pipeline

Made at test time into the run's fresh user folder (user_gen), nothing committed. The file is a real SQLite database
whose header and schema read (it opens, its tables are there) but one table's root page is overwritten, so the first
statement that reaches that table fails with SQLITE_CORRUPT ("database disk image is malformed"), as a player's file
damaged by a full disk or a crash mid-write does.

  dawn      dawn_cache.db with Aurora's schema (aurora_schema 2, cache): it opens and passes the schema check; the first
            shader load or store reaches the damaged cache table (the damage found on a read or write, not at open)
  pipeline  pipeline_cache.db: a damaged table the pipeline cache's open check (quick_check) finds
"""
import os
import sqlite3
import sys


def make(dest, kind):
    os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
    for suffix in ("", "-wal", "-shm"):
        if os.path.exists(dest + suffix):
            os.remove(dest + suffix)
    db = sqlite3.connect(dest)
    db.execute("PRAGMA page_size=4096")
    db.execute("PRAGMA journal_mode=DELETE")
    if kind == "dawn":
        db.execute("CREATE TABLE aurora_schema(value INTEGER)")
        db.execute("INSERT INTO aurora_schema VALUES (2)")
        db.execute("CREATE TABLE cache (key BLOB PRIMARY KEY NOT NULL, value BLOB NOT NULL, size INTEGER NOT NULL, "
                   "compressed INTEGER NOT NULL)")
        table = "cache"
        rows = [(os.urandom(16), os.urandom(600), 600, 0) for _ in range(400)]
        db.executemany("INSERT INTO cache VALUES (?, ?, ?, ?)", rows)
    else:
        db.execute("CREATE TABLE filler (k INTEGER PRIMARY KEY, v BLOB)")
        table = "filler"
        db.executemany("INSERT INTO filler VALUES (?, ?)", [(i, os.urandom(600)) for i in range(400)])
    db.commit()
    root = db.execute("SELECT rootpage FROM sqlite_master WHERE name = ?", (table,)).fetchone()[0]
    db.close()
    with open(dest, "r+b") as f:
        f.seek((root - 1) * 4096)
        f.write(b"\xA5" * 4096)  # (the table's root page: not a b-tree page any more)
    print(f"damaged {kind} database at {dest} (table {table}, root page {root} overwritten)")


def main():
    if len(sys.argv) != 3 or sys.argv[2] not in ("dawn", "pipeline"):
        print(__doc__)
        return 2
    make(sys.argv[1], sys.argv[2])
    return 0


if __name__ == "__main__":
    sys.exit(main())
