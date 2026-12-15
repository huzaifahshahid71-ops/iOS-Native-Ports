#!/usr/bin/env python3
"""A made-up Paper Mario 64 save for the PM64 save bonus's scenarios (port/include/port/pm64_save.h):
the save block's magic ("Mario Story 006") at the places the game writes its globals and two saves, and
nothing else of a save, in the byte order and file kind an emulator keeps it. Made at test time into the
run's user folder (testpass user_gen); nothing of anyone's save is in it.

usage: gen_pm64_test_save.py DEST [--order z64|v64|n64] [--kind fla|srm] [--none] [--badges]
  --order  z64: as the game wrote it (Project64), v64: 16-bit swapped, n64: 32-bit swapped (some mupen64plus builds)
  --kind   fla: the 128 KB FlashRAM alone; srm: RetroArch's file of every save kind, the FlashRAM at 0x28800
  --none   the same file with no Paper Mario save in it (another game's)
  --badges the two saves also a file's level (5) and a badge list of 128 made-up entries, every item number from
           0xE0 on, so a linked ROM's item table finds each of its badges there (Rowf's parcel,
           port/include/port/pm64_gift.h)
"""
import argparse
import os

MAGIC = b"Mario Story 006"
FLASH = 0x20000
SRM = 0x48800
SRM_FLASH = 0x28800


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dest")
    ap.add_argument("--order", choices=("z64", "v64", "n64"), default="z64")
    ap.add_argument("--kind", choices=("fla", "srm"), default="fla")
    ap.add_argument("--none", action="store_true")
    ap.add_argument("--badges", action="store_true")
    a = ap.parse_args()
    flash = bytearray(FLASH)
    if not a.none:
        for at in (0x0000, 0x2000, 0x6000):
            flash[at:at + len(MAGIC)] = MAGIC
            if a.badges and at != 0x0000:
                flash[at + 0x40 + 0x09] = 5  # (PlayerData's level)
                for i in range(128):  # (PlayerData's badges, big-endian item numbers)
                    q = at + 0x40 + 0xB4 + i * 2
                    flash[q:q + 2] = (0xE0 + i).to_bytes(2, "big")
    else:
        flash[0:16] = b"ANOTHER GAME 001"
    swap = {"z64": 0, "v64": 1, "n64": 3}[a.order]
    if swap:
        out = bytearray(FLASH)
        for i, b in enumerate(flash):
            out[i ^ swap] = b
        flash = out
    if a.kind == "srm":
        data = bytearray(b"\xff" * SRM)
        data[SRM_FLASH:SRM_FLASH + FLASH] = flash
    else:
        data = flash
    os.makedirs(os.path.dirname(os.path.abspath(a.dest)), exist_ok=True)
    with open(a.dest, "wb") as f:
        f.write(data)
    print(f"{a.dest}: {len(data)} bytes ({a.kind}, {a.order}{', no save' if a.none else ''})")


if __name__ == "__main__":
    main()
