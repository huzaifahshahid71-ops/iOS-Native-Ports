#!/usr/bin/env python3
"""Synthetic stand-ins for cheat code lists and GameCube REL mods, for the code rows (tests/port/testpass/
mods_archive_codes.json, its "user_gen"): made at test time in DEST, nothing committed. The code lines are made-up
hex (no real code); only the names matter, as Paper Cut knows codes by their names.

  DEST/G8ME01.ini         Dolphin's game settings: [Gecko] with four codes (Infinite HP, Moon Jump, Widescreen 16:9,
                          one made-up unknown) and [Gecko_Enabled] turning on all four, one more listed but off
  DEST/codes.txt          a Gecko code list as text (Nintendont's layout): Max Coins and Infinite FP
  DEST/infinite_pit.gci   a memory card file of the game named "rel" with the comment "Infinite Pit" (made-up data)
  DEST/compiled.gct       compiled codes: the .gct header and one made-up line

  make_code_mods.py DEST"""
import os
import struct
import sys

INI = """[Gecko]
$Infinite HP [someone]
04000000 00000000
$Moon Jump (Hold A) [someone]
28000000 00000100
04000004 00000000
E0000000 80008000
$Widescreen 16:9
04000008 00000000
$Make Goombas Sparkle [someone]
0400000C 00000000
$All Badges [someone]
04000010 00000000
[Gecko_Enabled]
$Infinite HP
$Moon Jump (Hold A)
$Widescreen 16:9
$Make Goombas Sparkle
"""

TXT = """G8ME01
Paper Mario: The Thousand-Year Door (synthetic test list)

Max Coins
04000020 000003E7

Infinite FP
04000024 00000063
*a made-up note line
"""


def main():
    dest = sys.argv[1]
    os.makedirs(dest, exist_ok=True)
    with open(os.path.join(dest, "G8ME01.ini"), "w", newline="\n", encoding="utf-8") as f:
        f.write(INI)
    with open(os.path.join(dest, "codes.txt"), "w", newline="\n", encoding="utf-8") as f:
        f.write(TXT)
    header = bytearray(0x40)
    header[0:4] = b"G8ME"
    header[4:6] = b"01"
    header[8:11] = b"rel"
    header[0x3C:0x40] = struct.pack(">I", 0)  # the comment right after the header
    comment = b"Infinite Pit".ljust(32, b"\0") + b"synthetic test file".ljust(32, b"\0")
    with open(os.path.join(dest, "infinite_pit.gci"), "wb") as f:
        f.write(bytes(header) + comment + b"\0" * (0x2000 - len(comment)))
    with open(os.path.join(dest, "compiled.gct"), "wb") as f:
        f.write(bytes([0x00, 0xD0, 0xC0, 0xDE] * 2) + bytes(8) + bytes([0xF0, 0, 0, 0, 0, 0, 0, 0]))


if __name__ == "__main__":
    main()
