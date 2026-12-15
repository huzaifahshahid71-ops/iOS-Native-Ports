#!/usr/bin/env python3
"""A tiny synthetic Switch Opus file for the remake-music tests (docs/REMAKE_MUSIC.md), made from nothing: no game
audio, no encoder. Each packet is an Opus TOC byte for CELT-only fullband 20 ms (config 31) and a payload of
pseudo-random bytes from a fixed seed: any bytes are a valid CELT frame, so the decoder turns them into a
(noisy) sound of the right length, the same every run.

    make_nx_opus_test.py DEST [--seconds S] [--channels 1|2] [--loop START END] [--bytes N] [--seed N] [--broken]

The container: a basic-info chunk (0x80000001), a context chunk (0x80000003) with the loop when --loop is given,
and the data chunk (0x80000004) of packets, each a big-endian size and final range, then the packet.
--broken writes a file with the right first bytes and no data chunk (the folder check's "can't be read")."""
import argparse
import random
import struct
import sys


def build(seconds, channels, loop, payload, seed, broken=False):
    rnd = random.Random(seed)
    frames = max(1, int(seconds * 50))
    toc = (31 << 3) | (4 if channels == 2 else 0)  # CELT-only, fullband, 20 ms, one frame per packet
    packets = b""
    for _ in range(frames):
        body = bytes([toc]) + bytes(rnd.randrange(256) for _ in range(payload))
        packets += struct.pack(">II", len(body), 0) + body
    pre_skip = 312
    header_size = 0x20
    context_at = header_size if loop else 0
    context = b""
    if loop:
        start, end = loop
        context = struct.pack("<IIBBH", 0x80000003, 0x38, 0, 1, 0) + struct.pack("<iii", frames * 960 - pre_skip,
                                                                                   start, end)
        context += b"\0" * (0x40 - len(context))
    data_at = header_size + len(context)
    basic = struct.pack("<IIBBHIIIIHH", 0x80000001, 0x18, 0, channels, 0, 48000, data_at, 0, context_at,
                        pre_skip, 0)
    assert len(basic) == header_size
    if broken:
        return basic + b"\0" * 64
    return basic + context + struct.pack("<II", 0x80000004, len(packets)) + packets


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("dest")
    ap.add_argument("--seconds", type=float, default=2.0)
    ap.add_argument("--channels", type=int, choices=(1, 2), default=2)
    ap.add_argument("--loop", type=int, nargs=2, metavar=("START", "END"))
    ap.add_argument("--bytes", type=int, default=40, help="payload bytes per packet")
    ap.add_argument("--seed", type=int, default=6716)
    ap.add_argument("--broken", action="store_true")
    a = ap.parse_args()
    data = build(a.seconds, a.channels, a.loop, a.bytes, a.seed, a.broken)
    with open(a.dest, "wb") as f:
        f.write(data)
    print(f"{a.dest}: {len(data)} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
