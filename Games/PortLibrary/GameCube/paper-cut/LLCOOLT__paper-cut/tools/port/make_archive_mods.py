#!/usr/bin/env python3
"""Synthetic .7z mods for the archive rows (tests/port/testpass/mods_archive_*.json, their "user_gen"), written by a
small 7z writer of its own over Python's raw LZMA (no 7-Zip needed): made at test time in DEST, nothing committed,
every file a line of made-up text, no game data.

  DEST/sevenmod.7z    a mod (SevenMod/mod.json and an overlay file) in one LZMA2 folder, its header plain
  DEST/sevendisc.7z   an extracted disc's files in Dolphin's layout (Wrapper/DATA/files/...), an empty folder and an
                      empty file beside them, in one LZMA folder, its header itself LZMA-packed (as 7-Zip writes it)
  DEST/broken.7z      sevenmod.7z cut short (a download that stopped)

  make_archive_mods.py DEST"""
import lzma
import os
import struct
import sys
import zlib

MOD = [
    ("SevenMod/mod.json", b'{\n  "id": "test.sevenmod",\n  "name": "Seven Mod",\n  "description": "A synthetic test mod."\n}\n'),
    ("SevenMod/overlay/msg/US/zz_seven.txt", b"synthetic msg/US file from a 7z mod\n"),
]
DISC = [
    ("Wrapper/readme.txt", b"Synthetic test archive for Paper Cut (no game data).\n"),
    ("Wrapper/DATA/files/msg/US/zz_sevendisc.txt", b"synthetic msg/US file from a 7z disc tree\n"),
    ("Wrapper/DATA/files/a/zz_sevendisc.bin", b"synthetic a/ file from a 7z disc tree\n"),
    ("Wrapper/DATA/files/empty_dir/", None),
    ("Wrapper/DATA/files/a/zz_empty.bin", b""),
]


def num(n):
    for i in range(9):
        if i == 8 or n < (1 << (7 * (i + 1))):
            first = (0xFF << (8 - i)) & 0xFF
            if i < 8:
                first |= n >> (8 * i)
            return bytes([first]) + (n & ((1 << (8 * i)) - 1)).to_bytes(i, "little") if i else bytes([first])
    raise ValueError(n)


def pack(data, lzma2):
    if lzma2:
        f = {"id": lzma.FILTER_LZMA2, "dict_size": 1 << 20}
        return lzma.compress(data, format=lzma.FORMAT_RAW, filters=[f]), b"\x21", bytes([16])  # 16: a 1 MiB dictionary
    f = {"id": lzma.FILTER_LZMA1, "dict_size": 1 << 20, "lc": 3, "lp": 0, "pb": 2}
    props = bytes([(2 * 5 + 0) * 9 + 3]) + struct.pack("<I", 1 << 20)
    return lzma.compress(data, format=lzma.FORMAT_RAW, filters=[f]), b"\x03\x01\x01", props


def streams(pack_pos, packed_size, method, props, unpacked, sizes):
    out = b"\x06" + num(pack_pos) + num(1) + b"\x09" + num(packed_size) + b"\x00"
    out += b"\x07\x0b" + num(1) + b"\x00" + num(1) + bytes([len(method) | 0x20]) + method + num(len(props)) + props
    out += b"\x0c" + num(unpacked) + b"\x00"
    if sizes is not None:
        out += b"\x08\x0d" + num(len(sizes)) + b"\x09" + b"".join(num(s) for s in sizes[:-1]) + b"\x00"
    return out + b"\x00"


def bits(flags):
    out = bytearray((len(flags) + 7) // 8)
    for i, f in enumerate(flags):
        if f:
            out[i // 8] |= 0x80 >> (i % 8)
    return bytes(out)


def write(path, files, lzma2, encode_header):
    data = b"".join(d for _, d in files if d)
    with_data = [d for _, d in files if d]
    packed, method, props = pack(data, lzma2)
    header = b"\x01\x04" + streams(0, len(packed), method, props, len(data), [len(d) for d in with_data])
    names = b"\x00" + b"".join(n.rstrip("/").encode("utf-16-le") + b"\x00\x00" for n, _ in files)
    info = num(len(files))
    empty = [not d for _, d in files]
    if any(empty):
        e = bits(empty)
        info += b"\x0e" + num(len(e)) + e
        f = bits([d is not None for _, d in files if not d])  # (an empty file, not a folder)
        info += b"\x0f" + num(len(f)) + f
    info += b"\x11" + num(len(names)) + names + b"\x00"
    header += b"\x05" + info + b"\x00"
    body = packed
    if encode_header:
        hpacked, hmethod, hprops = pack(header, False)
        header = b"\x17" + streams(len(packed), len(hpacked), hmethod, hprops, len(header), None)
        body = packed + hpacked
    start = struct.pack("<QQI", len(body), len(header), zlib.crc32(header))
    with open(path, "wb") as f:
        f.write(b"7z\xbc\xaf\x27\x1c\x00\x04" + struct.pack("<I", zlib.crc32(start)) + start + body + header)


def main():
    dest = sys.argv[1]
    os.makedirs(dest, exist_ok=True)
    write(os.path.join(dest, "sevenmod.7z"), MOD, True, False)
    write(os.path.join(dest, "sevendisc.7z"), DISC, False, True)
    whole = open(os.path.join(dest, "sevenmod.7z"), "rb").read()
    with open(os.path.join(dest, "broken.7z"), "wb") as f:
        f.write(whole[:40])


if __name__ == "__main__":
    main()
