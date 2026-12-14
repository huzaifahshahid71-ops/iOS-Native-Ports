#!/usr/bin/env python3
"""A made-up N64 "ROM" for the Paper Mario 64 link's region scenarios (port/include/port/pm64_rom_id.h): 8 KB
of a counting pattern under an N64 header that names Paper Mario's game code for one release (NMQE, NMQJ,
NMQP), in the byte order a dumper or emulator keeps it. Its SHA-1 is no release's, so linking it is refused,
and the refusal says what its header claims. Made at test time (testpass user_gen); nothing of a ROM is in it.

usage: gen_pm64_test_rom.py DEST [--region E|J|P|none] [--order z64|v64|n64]
  --region  the header's region (none: no N64 header at all, as the iQue's image)
"""
import argparse
import os

SIZE = 0x2000


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dest")
    ap.add_argument("--region", choices=("E", "J", "P", "none"), default="E")
    ap.add_argument("--order", choices=("z64", "v64", "n64"), default="z64")
    a = ap.parse_args()
    rom = bytearray((i * 7 + 3) & 0xFF for i in range(SIZE))
    if a.region == "none":
        rom[0:4] = b"\x3c\x08\xa4\x60"
    else:
        rom[0:4] = b"\x80\x37\x12\x40"
        name = b"MARIO STORY" if a.region == "J" else b"PAPER MARIO"
        rom[0x20:0x34] = name.ljust(20, b" ")
        rom[0x3B:0x3F] = b"NMQ" + a.region.encode()
    swap = {"z64": 0, "v64": 1, "n64": 3}[a.order]
    if swap:
        out = bytearray(SIZE)
        for i, b in enumerate(rom):
            out[i ^ swap] = b
        rom = out
    os.makedirs(os.path.dirname(os.path.abspath(a.dest)), exist_ok=True)
    with open(a.dest, "wb") as f:
        f.write(rom)
    print(f"{a.dest}: {SIZE} bytes (region {a.region}, {a.order})")


if __name__ == "__main__":
    main()
