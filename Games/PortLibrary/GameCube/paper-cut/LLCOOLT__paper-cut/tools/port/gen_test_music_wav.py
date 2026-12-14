#!/usr/bin/env python3
"""A stand-in music file made from nothing, for the audio oracle's rows (tools/port/audio_oracle.py): a WAV of
plucked notes picked at random from a seed (every file different, none of anyone's music), with a loop in a smpl
chunk the way the player's own looping files carry one. Its reference is itself: the oracle reads it back with its
loop, so the rows can prove the player's-own-music path plays it, loops it and keeps its level.

  gen_test_music_wav.py OUT.wav [--seconds 20] [--rate 44100] [--loop 4.0,18.0] [--seed NAME] [--level -16]
"""
import argparse
import math
import random
import struct
import zlib


def make(seconds, rate, seed, level_db):
    rnd = random.Random(zlib.crc32(seed.encode("utf-8")))
    n = int(seconds * rate)
    left = [0.0] * n
    right = [0.0] * n
    t = 0.0
    scale = [0, 2, 4, 5, 7, 9, 11, 12, 14, 16]
    base = rnd.choice([45, 48, 50, 52, 53, 55])
    while t < seconds:
        dur = rnd.choice([0.125, 0.25, 0.25, 0.375, 0.5])
        for voice in range(rnd.choice([1, 2, 2, 3])):
            note = base + rnd.choice(scale) + 12 * rnd.choice([0, 0, 1])
            f = 440.0 * 2 ** ((note - 69) / 12 + rnd.uniform(-0.01, 0.01))  # (detuned a little: no two alike)
            pan = rnd.random()
            amp = 0.25 + 0.2 * rnd.random()
            i0 = int(t * rate)
            m = min(n - i0, int((dur + 0.3) * rate))
            for i in range(m):
                tt = i / rate
                env = math.exp(-tt * 5.0) * min(1.0, tt * 200)
                v = amp * env * (math.sin(2 * math.pi * f * tt) + 0.3 * math.sin(4 * math.pi * f * tt))
                left[i0 + i] += v * (1 - pan)
                right[i0 + i] += v * pan
        t += dur
    # a quiet bed of seeded noise, gently low-passed: notes repeat, the bed never does, so every place in the file
    # is unique to a correlation (the oracle can tell 18.43 s from 18.48 s)
    al = ar = 0.0
    for i in range(n):
        al = 0.7 * al + 0.3 * rnd.uniform(-1.0, 1.0)
        ar = 0.7 * ar + 0.3 * rnd.uniform(-1.0, 1.0)
        left[i] += 0.05 * al
        right[i] += 0.05 * ar
    peak = max(max(abs(x) for x in left), max(abs(x) for x in right), 1e-9)
    rms = math.sqrt(sum(x * x for x in left + right) / (2 * n))
    k = min(0.95 / peak, (10 ** (level_db / 20)) / max(rms, 1e-9))
    return [int(x * k * 32767) for x in left], [int(x * k * 32767) for x in right]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("out")
    ap.add_argument("--seconds", type=float, default=20.0)
    ap.add_argument("--rate", type=int, default=44100)
    ap.add_argument("--loop", default="4.0,18.0", help="loop start,end in seconds ('none': no smpl chunk)")
    ap.add_argument("--seed", default=None)
    ap.add_argument("--level", type=float, default=-16.0, help="RMS level, dBFS")
    a = ap.parse_args()
    seed = a.seed or a.out.replace("\\", "/").split("/")[-1]
    left, right = make(a.seconds, a.rate, seed, a.level)
    data = b"".join(struct.pack("<hh", max(-32768, min(32767, l)), max(-32768, min(32767, r)))
                    for l, r in zip(left, right))
    chunks = [b"fmt " + struct.pack("<IHHIIHH", 16, 1, 2, a.rate, a.rate * 4, 4, 16), b"data" +
              struct.pack("<I", len(data)) + data]
    if a.loop != "none":
        ls, le = (int(float(x) * a.rate) for x in a.loop.split(","))
        smpl = struct.pack("<9I", 0, 0, int(1e9 / a.rate), 60, 0, 0, 0, 1, 0)
        smpl += struct.pack("<6I", 0, 0, ls, le - 1, 0, 0)  # (smpl's end is the last frame played, inclusive)
        chunks.insert(1, b"smpl" + struct.pack("<I", len(smpl)) + smpl)
    body = b"WAVE" + b"".join(chunks)
    with open(a.out, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", len(body)) + body)


if __name__ == "__main__":
    main()
