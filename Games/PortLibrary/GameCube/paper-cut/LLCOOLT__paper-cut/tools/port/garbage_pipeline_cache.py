#!/usr/bin/env python3
"""Writes the caches a crash, a power loss or a full disk can leave, for the test pass's gfx_cache_garbage_boots
scenario (a testpass user_gen script: its first argument is where the pipeline cache goes, the user folder's
cache/pipeline_cache.db). Beside it:
  pipeline_cache.db      a real database cut off part way (a write torn by a power loss or a full disk)
  pipeline_cache.db-wal  garbage (a log never finished)
  dawn_cache.db          garbage, not a database at all
  dawn_cache.db-wal      cut off after its header
The game must start and play with these, each cache found bad, put aside and made again.

usage: garbage_pipeline_cache.py DEST
"""
import os
import random
import sqlite3
import sys


def main():
    dest = sys.argv[1]
    folder = os.path.dirname(dest)
    for name in ("pipeline_cache.db", "pipeline_cache.db-wal", "pipeline_cache.db-shm", "dawn_cache.db",
                 "dawn_cache.db-wal", "dawn_cache.db-shm"):
        try:
            os.remove(os.path.join(folder, name))
        except FileNotFoundError:
            pass
    db = sqlite3.connect(dest)
    db.executescript("""
        CREATE TABLE aurora_schema(value INTEGER);
        INSERT INTO aurora_schema VALUES (0);
        CREATE TABLE pipeline_cache (type INTEGER NOT NULL, hash INTEGER NOT NULL, config_version INTEGER NOT NULL,
          config_size INTEGER NOT NULL, config BLOB NOT NULL, first_frame_used INTEGER NOT NULL,
          PRIMARY KEY (type, hash));
    """)
    db.executemany("INSERT INTO pipeline_cache VALUES (?, ?, ?, ?, ?, ?)",
                   [(1, i, 1, 256, bytes([i % 251]) * 256, i) for i in range(2000)])
    db.commit()
    db.close()
    size = os.path.getsize(dest)
    with open(dest, "r+b") as f:
        f.truncate(size * 3 // 5)  # (the header says more pages than the file has)
    rng = random.Random(1126)
    with open(dest + "-wal", "wb") as f:
        f.write(bytes(rng.randrange(256) for _ in range(40000)))
    with open(os.path.join(folder, "dawn_cache.db"), "wb") as f:
        f.write(bytes(rng.randrange(256) for _ in range(100000)))
    with open(os.path.join(folder, "dawn_cache.db-wal"), "wb") as f:
        f.write(b"\x37\x7f\x06\x82" + bytes(28))
    print(f"{folder}: pipeline cache cut to {size * 3 // 5} of {size} bytes, garbage log and Dawn cache")


if __name__ == "__main__":
    main()
