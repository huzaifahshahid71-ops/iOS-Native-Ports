#!/usr/bin/env python3
"""A stand-in music file made from nothing, as a FLAC with loop tags: the same seeded plucked notes as
gen_test_music_wav.py (none of anyone's music), stored uncompressed in FLAC frames, with LOOPSTART and LOOPLENGTH
in its Vorbis comment, the way the player's own looping files (RPG Maker's, many game rips') carry their loop. The
rows that put a file in place of a linked game's song use it (docs/SOUND.md "Paper Mario 64 and Super Paper Mario"):
the log names the file and the loop it read; the audio oracle reads it back with its loop.

  gen_test_music_flac.py OUT.flac [--seconds 20] [--rate 44100] [--loop 4.0,18.0] [--seed NAME] [--level -16]
"""
import argparse
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import gen_test_music_wav  # noqa: E402  (its notes)

BLOCK = 4096


def crc8(data):
    c = 0
    for b in data:
        c ^= b
        for _ in range(8):
            c = ((c << 1) ^ 0x07) & 0xFF if c & 0x80 else (c << 1) & 0xFF
    return c


def crc16(data):
    c = 0
    for b in data:
        c ^= b << 8
        for _ in range(8):
            c = ((c << 1) ^ 0x8005) & 0xFFFF if c & 0x8000 else (c << 1) & 0xFFFF
    return c


def utf8_number(n):
    """a frame's number as FLAC writes it (UTF-8's way, up to 36 bits)"""
    if n < 0x80:
        return bytes([n])
    for length, top in ((2, 0xC0), (3, 0xE0), (4, 0xF0), (5, 0xF8), (6, 0xFC), (7, 0xFE)):
        if n < 1 << (5 * length + 1 if length < 7 else 36):
            out = []
            for _ in range(length - 1):
                out.append(0x80 | (n & 0x3F))
                n >>= 6
            out.append(top | n)
            return bytes(reversed(out))
    raise ValueError("frame number too large")


def write_flac(path, left, right, rate, tags):
    n = len(left)
    info = struct.pack(">HH", BLOCK, BLOCK) + b"\x00\x00\x00" + b"\x00\x00\x00"
    # sample rate (20 bits), channels - 1 (3), bits - 1 (5), total samples (36)
    packed = (rate << 44) | (1 << 41) | (15 << 36) | n
    info += packed.to_bytes(8, "big") + bytes(16)
    vendor = b"Paper Cut test music"
    comment = struct.pack("<I", len(vendor)) + vendor + struct.pack("<I", len(tags))
    for t in tags:
        e = t.encode("utf-8")
        comment += struct.pack("<I", len(e)) + e
    out = bytearray(b"fLaC")
    out += bytes([0x00]) + len(info).to_bytes(3, "big") + info
    out += bytes([0x80 | 4]) + len(comment).to_bytes(3, "big") + comment
    for frame, start in enumerate(range(0, n, BLOCK)):
        count = min(BLOCK, n - start)
        # sync and fixed blocking; block size from 16 bits after the header (0111), rate from STREAMINFO (0000);
        # two independent channels (0001), 16 bits (100)
        head = bytearray(b"\xFF\xF8") + bytes([0x70, 0x18]) + utf8_number(frame) + struct.pack(">H", count - 1)
        head.append(crc8(head))
        body = bytearray()
        for chan in (left, right):
            body.append(0x02)  # a verbatim subframe, no wasted bits
            body += struct.pack(">%dh" % count, *chan[start:start + count])
        f = head + body
        f += struct.pack(">H", crc16(f))
        out += f
    with open(path, "wb") as fh:
        fh.write(out)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("--seconds", type=float, default=20.0)
    ap.add_argument("--rate", type=int, default=44100)
    ap.add_argument("--loop", default="4.0,18.0", help="loop start,end in seconds ('none': no loop tags)")
    ap.add_argument("--seed", default=None)
    ap.add_argument("--level", type=float, default=-16.0, help="RMS level in dBFS")
    a = ap.parse_args()
    seed = a.seed if a.seed is not None else os.path.basename(a.out)
    left, right = gen_test_music_wav.make(a.seconds, a.rate, seed, a.level)
    left = [max(-32768, min(32767, v)) for v in left]
    right = [max(-32768, min(32767, v)) for v in right]
    tags = []
    if a.loop != "none":
        s, e = (float(x) for x in a.loop.split(","))
        start, end = int(round(s * a.rate)), int(round(e * a.rate))
        tags = ["LOOPSTART=%d" % start, "LOOPLENGTH=%d" % (end - start)]
    out_dir = os.path.dirname(os.path.abspath(a.out))
    os.makedirs(out_dir, exist_ok=True)
    write_flac(a.out, left, right, a.rate, tags)
    print("%s: %d frames at %d Hz%s" % (a.out, len(left), a.rate, (", " + ", ".join(tags)) if tags else ""))


if __name__ == "__main__":
    main()
