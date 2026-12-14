#!/usr/bin/env python3
"""make_ss_test.py DEST: a made-up encrypted 3DS game file for the Sticker Star link's tests (ss_link_*.json):
an NCSD whose one partition's NCCH says nothing of NoCrypto and has no plain RomFS, the shape of a dump nobody
decrypted. Nothing from any game is in it: only the containers' magic words and a test product code, so the
link must refuse it as encrypted (port/src/common/ctr_rom_pc.c; tests/port/ctr_rom_test.c makes the same)."""
import os
import sys

dest = sys.argv[1]
d = bytearray(0x8000)
d[0x100:0x104] = b"NCSD"
d[0x104] = 0x40  # (its size in media units)
d[0x120] = 0x10  # partition 0 at 0x2000
d[0x124] = 0x30
d[0x2100:0x2104] = b"NCCH"
d[0x2150:0x215A] = b"CTR-P-TEST"
d[0x21B0] = 0x8  # its RomFS at 0x1000 in, encrypted (no IVFC there)
d[0x21B4] = 0x8
os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
with open(dest, "wb") as f:
    f.write(d)
