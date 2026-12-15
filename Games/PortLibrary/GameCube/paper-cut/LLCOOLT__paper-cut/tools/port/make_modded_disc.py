#!/usr/bin/env python3
"""A synthetic modded disc for the modded-disc rows (tests/port/testpass/launcher_moddisc_*.json, their "user_gen"):
a copy of the tester's own plain disc image from orig/<id>/ with one byte of rel/aaa.rel flipped (a code file Paper
Cut doesn't run: the launcher's notice counts it) and one letter of msg/US/aaa_00.txt changed (a data file:
Make it a mod keeps it). Made at test time in the run's folder and deleted with it; nothing committed.

  make_modded_disc.py DEST REPO VERSION     (VERSION: us)"""
import glob
import os
import shutil
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from gcdisc import Disc  # noqa: E402

IDS = {"us": "G8ME01", "jp": "G8MJ01", "eu": "G8MP01"}


def main():
    if len(sys.argv) < 4:
        print(__doc__)
        return 2
    dest, repo, version = sys.argv[1], sys.argv[2], sys.argv[3]
    gid = IDS.get(version, version)
    found = [p for p in glob.glob(os.path.join(repo, "orig", gid, "*.iso")) if os.path.getsize(p) > 1 << 30]
    if not found:
        print(f"no plain disc image of {gid} in {repo}/orig/{gid}")
        return 1
    disc = Disc(found[0])
    rel_at, rel_size = disc.files["rel/aaa.rel"]
    msg_at, _ = disc.files["msg/US/aaa_00.txt"]
    text = disc.read("msg/US/aaa_00.txt")
    letter = next(i for i in range(64, len(text)) if 0x61 <= text[i] <= 0x7A)  # a lowercase letter in the text
    os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
    shutil.copyfile(found[0], dest)
    with open(dest, "r+b") as f:
        f.seek(rel_at + rel_size // 2)
        b = f.read(1)[0]
        f.seek(rel_at + rel_size // 2)
        f.write(bytes([b ^ 0xFF]))
        f.seek(msg_at + letter)
        f.write(bytes([text[letter] - 0x20]))  # (its capital)
    print(f"{dest}: {gid}, rel/aaa.rel byte {rel_size // 2:#x} flipped, msg/US/aaa_00.txt byte {letter:#x} capitalised")
    return 0


if __name__ == "__main__":
    sys.exit(main())
