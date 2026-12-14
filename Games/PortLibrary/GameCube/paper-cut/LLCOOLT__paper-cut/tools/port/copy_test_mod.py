#!/usr/bin/env python3
"""A third-party test mod the tester downloaded themselves (the modrows_real_* rows' "user_gen"), copied into the
row's fake Downloads folder at test time with a fresh time, as a browser's finished download has. Never downloads,
never commits: the file stays where the tester keeps it ({testmods}: $PAPERCUT_TEST_MODS, else local-docs/test-mods).

  copy_test_mod.py DEST FILE    DEST (a folder) gets FILE's copy under its own name"""
import os
import shutil
import sys
import time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import local_paths  # noqa: E402,F401  (this machine's paths: git-ignored local-docs/paths.env)


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    dest, src = sys.argv[1], sys.argv[2]
    os.makedirs(dest, exist_ok=True)
    out = os.path.join(dest, os.path.basename(src))
    shutil.copyfile(src, out)
    now = time.time()
    os.utime(out, (now, now))


if __name__ == "__main__":
    main()
