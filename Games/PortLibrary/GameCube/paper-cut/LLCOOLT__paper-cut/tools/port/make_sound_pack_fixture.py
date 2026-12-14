#!/usr/bin/env python3
"""A test sound pack (testpass user_gen): DEST is a mod folder made with a mod.json and sounds/NAME.wav for each
NAME given, each a short generated tone (16-bit stereo PCM at 22050 Hz, so the game resamples it; loud, so its
loudness cap acts). Nothing from the game: the tones are made here.

  make_sound_pack_fixture.py DEST SFX_MARIO_JUMP1 SFX_MARIO_LANDING1
"""
import json
import math
import os
import struct
import sys


def tone(path, freq, seconds=0.25, rate=22050):
    frames = int(rate * seconds)
    data = bytearray()
    for i in range(frames):
        fade = min(1.0, i / 200.0, (frames - i) / 200.0)
        v = int(32000 * fade * math.sin(2 * math.pi * freq * i / rate))
        data += struct.pack("<hh", v, v)
    with open(path, "wb") as f:
        f.write(b"RIFF" + struct.pack("<I", 36 + len(data)) + b"WAVE")
        f.write(b"fmt " + struct.pack("<IHHIIHH", 16, 1, 2, rate, rate * 4, 4, 16))
        f.write(b"data" + struct.pack("<I", len(data)) + data)


def main():
    dest, names = sys.argv[1], sys.argv[2:]
    os.makedirs(os.path.join(dest, "sounds"), exist_ok=True)
    with open(os.path.join(dest, "mod.json"), "w", encoding="utf-8") as f:
        json.dump({"id": "test.sound-pack", "name": "Test sound pack", "version": "1.0", "author": "Paper Cut tests",
                   "description": "Generated tones in place of a few of the game's sounds."}, f, indent=1)
    for k, name in enumerate(names):
        tone(os.path.join(dest, "sounds", name + ".wav"), 440.0 * (1 + k * 0.5))
    return 0


if __name__ == "__main__":
    sys.exit(main())
