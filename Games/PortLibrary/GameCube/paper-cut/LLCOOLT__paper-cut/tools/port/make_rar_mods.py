#!/usr/bin/env python3
"""Synthetic .rar mods for the RAR row (tests/port/testpass/mods_archive_rar.json, its "user_gen"), written by a
small writer of its own (files stored, not compressed: no RAR tool needed): made at test time in DEST, nothing
committed, every file a line of made-up text, no game data.

  DEST/rarmod.rar     a mod (RarMod/mod.json and an overlay file), RAR 5 (WinRAR's default)
  DEST/rardisc.rar    an extracted disc's files in Dolphin's layout (Wrapper/DATA/files/...), a folder entry and a
                      readme beside them, RAR 4 (the older format)
  DEST/broken.rar     rarmod.rar cut short (a download that stopped)

  make_rar_mods.py DEST"""
import os
import struct
import sys
import zlib

MOD = [
    ("RarMod/mod.json", b'{\n  "id": "test.rarmod",\n  "name": "Rar Mod",\n  "description": "A synthetic test mod."\n}\n'),
    ("RarMod/overlay/msg/US/zz_rar.txt", b"synthetic msg/US file from a RAR mod\n"),
]
DISC = [
    ("Wrapper/readme.txt", b"Synthetic test archive for Paper Cut (no game data).\n"),
    ("Wrapper/DATA/files/msg/US/zz_rardisc.txt", b"synthetic msg/US file from a RAR disc tree\n"),
    ("Wrapper/DATA/files/a/zz_rardisc.bin", b"synthetic a/ file from a RAR disc tree\n"),
    ("Wrapper/DATA/files/empty_dir/", None),
]
DOS_TIME = (45 << 25) | (1 << 21) | (1 << 16)  # 2025-01-01 00:00


def rar4(path, files):
    def block(kind, flags, fields, extra=b""):
        size = 7 + len(fields)
        body = struct.pack("<BHH", kind, flags, size) + fields
        return struct.pack("<H", zlib.crc32(body) & 0xFFFF) + body + extra

    out = b"Rar!\x1a\x07\x00"
    out += block(0x73, 0, struct.pack("<HI", 0, 0))
    for name, data in files:
        directory = data is None
        name = name.rstrip("/").encode()
        data = data or b""
        attr = 0o40755 if directory else 0o100644
        fields = struct.pack("<IIBIIBBHI", len(data), len(data), 3, zlib.crc32(data), DOS_TIME, 20, 0x30,
                             len(name), attr) + name
        out += block(0x74, 0x8000 | (0xE0 if directory else 0), fields, data)
    out += block(0x7B, 0x4000, b"")
    with open(path, "wb") as f:
        f.write(out)


def vint(n):
    out = b""
    while True:
        byte = n & 0x7F
        n >>= 7
        if n:
            out += bytes([byte | 0x80])
        else:
            return out + bytes([byte])


def rar5(path, files):
    def header(fields, data=b""):
        size = vint(len(fields))
        return struct.pack("<I", zlib.crc32(size + fields)) + size + fields + data

    out = b"Rar!\x1a\x07\x01\x00"
    out += header(vint(1) + vint(0) + vint(0))  # main archive header: no flags
    for name, data in files:
        directory = data is None
        name = name.rstrip("/").encode()
        data = data or b""
        file_flags = 0x1 if directory else 0x4  # a folder, or a file with its CRC32
        fields = vint(len(data))  # data size (header flag 0x2)
        fields += vint(file_flags) + vint(len(data)) + vint(0o40755 if directory else 0o100644)
        if not directory:
            fields += struct.pack("<I", zlib.crc32(data))
        fields += vint(0) + vint(1) + vint(len(name)) + name  # stored, 128 KB window; made on Unix
        out += header(vint(2) + vint(0x2) + fields, data)
    out += header(vint(5) + vint(0) + vint(0))  # end of archive
    with open(path, "wb") as f:
        f.write(out)


def main():
    dest = sys.argv[1]
    os.makedirs(dest, exist_ok=True)
    rar5(os.path.join(dest, "rarmod.rar"), MOD)
    rar4(os.path.join(dest, "rardisc.rar"), DISC)
    whole = open(os.path.join(dest, "rarmod.rar"), "rb").read()
    with open(os.path.join(dest, "broken.rar"), "wb") as f:
        f.write(whole[:60])


if __name__ == "__main__":
    main()
