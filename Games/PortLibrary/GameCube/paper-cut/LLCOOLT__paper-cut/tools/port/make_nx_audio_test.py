#!/usr/bin/env python3
"""Tiny synthetic BFSTM, BWAV and BARS files (and a WAV, as a converted rip) for the remake-music tests (docs/REMAKE_MUSIC.md), made from nothing:
no game audio, laid out from the public format notes (as port/src/common/nx_audio_pc.c reads them). The sound is a
quiet tone (PCM16) or pseudo-random DSP-ADPCM frames from a fixed seed (with zero coefficients any bytes decode),
the same every run.

    make_nx_audio_test.py DEST --kind bfstm|bwav|bars|packed|wav [--seconds S] [--channels 1|2] [--rate R]
                          [--codec pcm16|dsp] [--loop START END] [--names A,B,...] [--big-endian] [--broken]

bars: one BWAV per name in --names, each named in its AMTA (and hashed, CRC-32, in the archive's table).
packed: a file of random bytes under a packed game file's name (.nsp): Paper Cut must never open it.
--broken: the container's first bytes and nothing it can read after them (the folder check's "can't read")."""
import argparse
import math
import random
import struct
import sys
import zlib


def pack_samples(codec, frames, channel, rnd, rate):
    """one channel's samples: PCM16 little-endian, or DSP-ADPCM frames (8 bytes per 14 samples)"""
    if codec == "pcm16":
        out = bytearray()
        for i in range(frames):
            v = int(3000 * math.sin(2 * math.pi * (220 + 110 * channel) * i / rate))
            out += struct.pack("<h", v)
        return bytes(out)
    out = bytearray()
    for _ in range((frames + 13) // 14):
        out.append(0x02)  # predictor 0 (zero coefficients), scale 1 << 2
        out += bytes(rnd.randrange(256) for _ in range(7))
    return bytes(out)


def align(n, a):
    return (n + a - 1) // a * a


def bwav(codec, channels, frames, rate, loop, seed, broken=False):
    rnd = random.Random(seed)
    head = bytearray(b"BWAV" + b"\xff\xfe" + struct.pack("<HIHH", 1, 0, 0, channels))
    if broken:
        return bytes(head[:8])
    at = align(0x10 + 0x4C * channels, 0x40)
    bodies = []
    infos = bytearray()
    for c in range(channels):
        body = pack_samples(codec, frames, c, rnd, rate)
        ls, le = loop if loop else (0, 0)
        info = struct.pack("<HHIII", 0 if codec == "pcm16" else 1, 0, rate, frames, frames)
        info += b"\x00" * 32  # coefficients: all zero
        info += struct.pack("<IIIII", at, at, 1 if loop else 0, le, ls)
        info += struct.pack("<hhhh", 0, 0, 0, 0)
        assert len(info) == 0x4C
        infos += info
        bodies.append((at, body))
        at = align(at + len(body), 0x40)
    out = bytearray(head + infos)
    for off, body in bodies:
        out += b"\x00" * (off - len(out)) + body
    out += b"\x00" * (align(len(out), 0x40) - len(out))
    return bytes(out)


def bfstm(codec, channels, frames, rate, loop, seed, big_endian, broken=False):
    rnd = random.Random(seed)
    e = ">" if big_endian else "<"
    bom = b"\xfe\xff" if big_endian else b"\xff\xfe"
    block_frames = 14 * 1024 if codec == "dsp" else 4096
    per = (lambda n: n * 2) if codec == "pcm16" else (lambda n: (n + 13) // 14 * 8)
    block_size = per(block_frames)
    blocks = max(1, (frames + block_frames - 1) // block_frames)
    last_frames = frames - (blocks - 1) * block_frames
    last_size = per(last_frames)
    last_padded = align(last_size, 0x20)
    info_at, base = 0x40, 0x48
    si = base + 0x18
    ct = si + 0x40
    cinfo = ct + 4 + 8 * channels
    dsp = cinfo + 8 * channels
    info_end = align(dsp + 0x30 * channels, 0x20)
    data_at = info_end
    if broken:
        return b"FSTM" + bom + b"\x00" * 10
    chans = [pack_samples(codec, frames, c, rnd, rate) for c in range(channels)]
    data = bytearray()
    for k in range(blocks):
        n_bytes = block_size if k + 1 < blocks else last_size
        stride = block_size if k + 1 < blocks else last_padded
        for c in range(channels):
            piece = chans[c][k * block_size:k * block_size + n_bytes]
            data += piece + b"\x00" * (stride - len(piece))
    out = bytearray(b"\x00" * info_end)
    out[0:4] = b"FSTM"
    out[4:6] = bom
    struct.pack_into(e + "HIIHH", out, 6, 0x40, 0x00060100, 0, 2, 0)
    struct.pack_into(e + "HHII", out, 0x14, 0x4000, 0, info_at, info_end - info_at)
    struct.pack_into(e + "HHII", out, 0x20, 0x4002, 0, data_at, 0x20 + len(data))
    out[info_at:info_at + 4] = b"INFO"
    struct.pack_into(e + "I", out, info_at + 4, info_end - info_at)
    struct.pack_into(e + "HHiHHiHHi", out, base, 0x4100, 0, si - base, 0, 0, -1, 0x0101, 0, ct - base)
    ls = loop[0] if loop else 0
    struct.pack_into(e + "BBBB", out, si, 1 if codec == "pcm16" else 2, 1 if loop else 0, channels, 0)
    struct.pack_into(e + "IIIIIIIIIIII", out, si + 4, rate, ls, frames, blocks, block_size, block_frames,
                     last_size, last_frames, last_padded, 0, 0, 0)
    struct.pack_into(e + "HHi", out, si + 0x30, 0x1F00, 0, 0x18)
    struct.pack_into(e + "I", out, ct, channels)
    for c in range(channels):
        struct.pack_into(e + "HHi", out, ct + 4 + 8 * c, 0x4102, 0, cinfo + 8 * c - ct)
        struct.pack_into(e + "HHi", out, cinfo + 8 * c, 0x0300, 0, dsp + 0x30 * c - (cinfo + 8 * c))
    out += b"DATA" + struct.pack(e + "I", 0x20 + len(data)) + b"\x00" * 0x18 + data
    struct.pack_into(e + "I", out, 0x0C, len(out))
    return bytes(out)


def bars(names, wave):
    count = len(names)
    hashes = [zlib.crc32(n.encode("ascii")) & 0xFFFFFFFF for n in names]
    out = bytearray(b"BARS" + struct.pack("<I", 0) + b"\xff\xfe" + struct.pack("<HI", 0x0102, count))
    for h in hashes:
        out += struct.pack("<I", h)
    table = len(out)
    out += b"\x00" * (8 * count)
    for k, name in enumerate(names):
        out += b"\x00" * (align(len(out), 0x40) - len(out))
        amta = len(out)
        body = name.encode("ascii") + b"\x00"
        out += b"AMTA" + b"\xff\xfe" + struct.pack("<HI", 0x0500, 0x40 + len(body)) + b"\x00" * 0x34 + body
        out += b"\x00" * (align(len(out), 0x40) - len(out))
        at = len(out)
        out += wave(k)
        struct.pack_into("<II", out, table + 8 * k, amta, at)
    out += b"\x00" * (align(len(out), 0x40) - len(out))
    struct.pack_into("<I", out, 4, len(out))
    return bytes(out)


def wav(channels, frames, rate, loop):
    """a PCM16 WAV of the tone (a rip converted to WAV), its loop in a sampler chunk when given (as converters write
    one: the loop's last frame inclusive)"""
    rnd = random.Random(0)
    chans = [pack_samples("pcm16", frames, c, rnd, rate) for c in range(channels)]
    body = bytearray()
    for i in range(frames):
        for c in range(channels):
            body += chans[c][2 * i:2 * i + 2]
    fmt = struct.pack("<HHIIHH", 1, channels, rate, rate * 2 * channels, 2 * channels, 16)
    chunks = b"fmt " + struct.pack("<I", len(fmt)) + fmt
    if loop:
        smpl = struct.pack("<IIIIIIIII", 0, 0, 1000000000 // rate, 60, 0, 0, 0, 1, 0)
        smpl += struct.pack("<IIIIII", 0, 0, loop[0], loop[1] - 1, 0, 0)
        chunks += b"smpl" + struct.pack("<I", len(smpl)) + smpl
    chunks += b"data" + struct.pack("<I", len(body)) + bytes(body)
    return b"RIFF" + struct.pack("<I", 4 + len(chunks)) + b"WAVE" + chunks


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("dest")
    ap.add_argument("--kind", choices=["bfstm", "bwav", "bars", "packed", "wav"], required=True)
    ap.add_argument("--seconds", type=float, default=2.0)
    ap.add_argument("--channels", type=int, default=2)
    ap.add_argument("--rate", type=int, default=48000)
    ap.add_argument("--codec", choices=["pcm16", "dsp"], default="dsp")
    ap.add_argument("--loop", type=int, nargs=2)
    ap.add_argument("--names", default="")
    ap.add_argument("--big-endian", action="store_true")
    ap.add_argument("--broken", action="store_true")
    ap.add_argument("--seed", type=int, default=7)
    a = ap.parse_args()
    frames = max(14, int(a.seconds * a.rate))
    if a.kind == "bwav":
        data = bwav(a.codec, a.channels, frames, a.rate, a.loop, a.seed, a.broken)
    elif a.kind == "bfstm":
        data = bfstm(a.codec, a.channels, frames, a.rate, a.loop, a.seed, a.big_endian, a.broken)
    elif a.kind == "bars":
        names = [n for n in a.names.split(",") if n]
        if not names:
            sys.exit("--names: at least one")
        data = bars(names, lambda k: bwav(a.codec, a.channels, frames, a.rate, a.loop, a.seed + k))
    elif a.kind == "wav":
        data = wav(a.channels, frames, a.rate, a.loop)
    else:
        rnd = random.Random(a.seed)
        data = bytes(rnd.randrange(256) for _ in range(4096))
    import os
    os.makedirs(os.path.dirname(os.path.abspath(a.dest)), exist_ok=True)
    with open(a.dest, "wb") as f:
        f.write(data)


if __name__ == "__main__":
    main()
