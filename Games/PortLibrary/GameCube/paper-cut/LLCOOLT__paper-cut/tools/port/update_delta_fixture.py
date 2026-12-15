#!/usr/bin/env python3
"""A smaller-update test's files (tools/port/update_delta.py fixture), as a testpass scenario's user_gen
makes them: "update_delta_fixture.py DEST [--tamper-install | --tamper-delta]" puts install/, manifest.json
and delta.zip beside DEST, for the game's $TTYD_UPDATE_DELTA_TEST=<that folder>
(tests/port/testpass/update_delta_*.json). Made at test time; nothing of it is committed."""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import update_delta  # noqa: E402


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("dest")
    ap.add_argument("--tamper-install", action="store_true", help="a file the update keeps, changed here")
    ap.add_argument("--tamper-delta", action="store_true", help="a delta whose program isn't the release's")
    a = ap.parse_args()
    update_delta.fixture(a.dest, a.tamper_install, a.tamper_delta)
    return 0


if __name__ == "__main__":
    sys.exit(main())
