#!/usr/bin/env python3
"""A synthetic music file for the loop finder's tests (port/settings/features/loop_finder.cpp): made at test time,
no game audio. A WAV (44.1 kHz, stereo, 16-bit): a 4-second intro (a held chord), then a 12-second tune of plain
tones played twice, then a 2-second fade. The loop the finder should hear: from about 4 s to about 16 s.

  make_loop_test_wav.py <dest.wav> [seed]
"""
import math
import os
import random
import struct
import sys
import wave

RATE = 44100


def tone(freq, t):
    # a soft organ: the note and two overtones
    return (math.sin(2 * math.pi * freq * t) + 0.4 * math.sin(4 * math.pi * freq * t) +
            0.2 * math.sin(6 * math.pi * freq * t)) / 1.6


def main():
    dest = sys.argv[1]
    rng = random.Random(int(sys.argv[2]) if len(sys.argv) > 2 else 7)
    scale = [261.63, 293.66, 329.63, 349.23, 392.00, 440.00, 493.88, 523.25]
    tune = [rng.choice(scale) for _ in range(24)]  # 24 notes of half a second: 12 s
    intro, body, tail = 4.0, 12.0, 2.0
    total = int((intro + 2 * body + tail) * RATE)
    frames = bytearray()
    for i in range(total):
        t = i / RATE
        if t < intro:
            v = 0.3 * (tone(196.0, t) + tone(246.94, t)) / 2
        else:
            b = (t - intro) % body
            note = tune[min(int(b / 0.5), 23)]
            env = min(1.0, (b % 0.5) / 0.02) * max(0.0, 1.0 - (b % 0.5) / 0.6)
            v = 0.45 * env * tone(note, t) + 0.12 * tone(note / 2, t)
            if t >= intro + 2 * body:
                v *= max(0.0, 1.0 - (t - intro - 2 * body) / tail)
        s = int(max(-1.0, min(1.0, v)) * 30000)
        frames += struct.pack('<hh', s, s)
    os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
    with wave.open(dest, 'wb') as w:
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes(bytes(frames))


if __name__ == '__main__':
    main()
