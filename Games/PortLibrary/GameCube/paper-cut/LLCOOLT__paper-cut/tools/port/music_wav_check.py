#!/usr/bin/env python3
"""Checks a run's audio.wav for the music's 48 kHz path (hw_pc.c, music_pc.c portMusicMix48), as a row's mid_gen
(testpass.py runs it as "script DEST args..."; DEST gets the report, and the exit goes in mid_gen.txt).

  music_wav_check.py REPORT WAV bright SOURCE [--from S] [--to S] [--top-khz K] [--max-loss DB]
      the music as bright as its file up to K kHz (default 19.5): tools/port/music_brightness.py's bands, on to 20 kHz
  music_wav_check.py REPORT WAV top [--from S] [--to S] [--top-khz K] [--floor DB]
      the music's top is there (a file of the player's own: no file to compare with): every band up to K kHz (default
      19.5) above DB (default -70) against 250 Hz - 2 kHz (the 32 kHz mixer leaves nothing above 16 kHz)
  music_wav_check.py REPORT WAV level SOURCE --gain G [--base DB] [--from S] [--to S] [--tol DB]
      the music's level against its file's: the RMS ratio within DB (default 1.5) of G (the music volume's gain;
      0: below -70 dBFS) on top of BASE (default 0: the game's own stream volume and the file's, at Music 100)
"""
import argparse
import os
import sys

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import music_brightness as mb  # noqa: E402

BANDS = [(2000, 4000), (4000, 8000), (8000, 10000), (10000, 12000), (12000, 14000), (14000, 16000),
         (16000, 17000), (17000, 18000), (18000, 19000), (19000, 19500), (19500, 20000)]


def cut(x, rate, t0, t1):
    return x[int(t0 * rate):int(t1 * rate) if t1 else None]


def bands(x, rate, top, n=8192):
    m = x.mean(axis=1)
    win = np.hanning(n)
    acc, k = np.zeros(n // 2 + 1), 0
    for at in range(0, len(m) - n, n // 2):
        seg = m[at:at + n]
        if np.abs(seg).max() < 30:
            continue
        acc += np.abs(np.fft.rfft(seg * win)) ** 2
        k += 1
    if k == 0:
        return None
    f = np.fft.rfftfreq(n, 1.0 / rate)
    ref = 10 * np.log10(acc[(f >= 250) & (f < 2000)].mean() / k + 1e-12)
    out = []
    for a, b in BANDS:
        if b > top or b > rate / 2:
            break
        out.append(((a, b), 10 * np.log10(acc[(f >= a) & (f < b)].mean() / k + 1e-12) - ref))
    return out


def bright(a, g, gr, say):
    s, sr = mb.load(a.source)
    top = a.top_khz * 1000
    lg, ls = bands(g, gr, top), bands(s, sr, top)
    if lg is None:
        say("the game's sound is silent")
        return 1
    worst, worst_band = 0.0, None
    say(f"audio.wav {gr} Hz; bands against 250 Hz - 2 kHz")
    say("band            file    game    loss")
    for ((lo, hi), vs), (_, vg) in zip(ls, lg):
        loss = vs - vg
        if lo >= 8000 and loss > worst:
            worst, worst_band = loss, (lo, hi)
        say(f"{lo / 1000:5.1f}-{hi / 1000:<5.1f}k {vs:7.1f} {vg:7.1f} {loss:7.1f}")
    reach = max((hi for (lo, hi), _ in lg), default=0)
    ok = worst <= a.max_loss and reach >= top
    say(f"bright: reaches {reach / 1000:.1f} kHz, worst loss from 8 kHz up {worst:.1f} dB"
        f"{f' ({worst_band[0] / 1000:.1f}-{worst_band[1] / 1000:.1f} kHz)' if worst_band else ''}: "
        f"{'OK' if ok else 'DULL'} (limit {a.max_loss} dB to {top / 1000:.1f} kHz)")
    return 0 if ok else 1


def top(a, g, gr, say):
    lg = bands(g, gr, a.top_khz * 1000)
    if lg is None:
        say("the game's sound is silent")
        return 1
    say(f"audio.wav {gr} Hz; bands against 250 Hz - 2 kHz")
    for (lo, hi), v in lg:
        say(f"{lo / 1000:5.1f}-{hi / 1000:<5.1f}k {v:7.1f}")
    reach = max(hi for (lo, hi), _ in lg)
    low = min(v for _, v in lg)
    ok = reach >= a.top_khz * 1000 and low > a.floor
    say(f"top: reaches {reach / 1000:.1f} kHz, its lowest band {low:.1f} dB: {'OK' if ok else 'DULL'} "
        f"(above {a.floor} dB to {a.top_khz} kHz)")
    return 0 if ok else 1


def level(a, g, gr, say):
    s, sr = mb.load(a.source)
    rg = float(np.sqrt((g ** 2).mean())) if len(g) else 0.0
    rs = float(np.sqrt((s ** 2).mean()))
    if a.gain <= 0:
        db = 20 * np.log10(rg / 32768 + 1e-12)
        ok = db < -70
        say(f"level: {db:.1f} dBFS, want silence (< -70): {'OK' if ok else 'HEARD'}")
        return 0 if ok else 1
    want = 20 * np.log10(a.gain) + a.base
    got = 20 * np.log10(rg / rs + 1e-12)
    ok = abs(got - want) <= a.tol
    say(f"level: {got:+.1f} dB against the file, want {want:+.1f} (gain {a.gain}) within {a.tol}: "
        f"{'OK' if ok else 'OFF'}")
    return 0 if ok else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("report")
    ap.add_argument("wav")
    ap.add_argument("mode", choices=["bright", "top", "level"])
    ap.add_argument("source", nargs="?")
    ap.add_argument("--from", dest="t0", type=float, default=2.0)
    ap.add_argument("--to", dest="t1", type=float, default=None)
    ap.add_argument("--top-khz", type=float, default=19.5)
    ap.add_argument("--max-loss", type=float, default=1.5)
    ap.add_argument("--floor", type=float, default=-70.0)
    ap.add_argument("--gain", type=float, default=1.0)
    ap.add_argument("--tol", type=float, default=1.5)
    ap.add_argument("--base", type=float, default=0.0)
    a = ap.parse_args()
    lines = []

    def say(t):
        lines.append(t)
        print(t)

    g, gr = mb.load(a.wav)
    g = cut(g, gr, a.t0, a.t1)
    if a.mode in ("bright", "level") and not a.source:
        ap.error("SOURCE needed")
    r = {"bright": bright, "top": top, "level": level}[a.mode](a, g, gr, say)
    with open(a.report, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    return r


if __name__ == "__main__":
    sys.exit(main())
