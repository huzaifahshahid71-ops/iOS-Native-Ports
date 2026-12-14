#!/usr/bin/env python3
"""Is the music Paper Cut plays as bright as its file? (a tester report: "the music is muffled")

  music_brightness.py GAME_WAV SOURCE [--from S] [--to S] [--max-loss DB]

GAME_WAV  a run's audio.wav ($TTYD_AUDIO_WAV: the mix at 32 kHz; every other sound at 0)
SOURCE    the file it played: a remake Switch Opus (decoded in memory, remake_music_check.decode) or a WAV; read
          in place, nothing copied

Each one's long-term spectrum (Hann, 8192) is taken in bands, relative to its own 250 Hz - 2 kHz; the game's is
then compared with the file's, band by band. Content above the mixer's 16 kHz can't be there, so the bands stop at
14.5 kHz. Exit 1 when any band from 8 kHz up has lost more than --max-loss dB (default 1.5): a straight-line rate
conversion, a short filter or a low-pass shows up there first.
"""
import argparse
import os
import sys
import wave

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

BANDS = [(2000, 4000), (4000, 8000), (8000, 10000), (10000, 12000), (12000, 13000), (13000, 14000), (14000, 14500)]


def load(path):
    if path.lower().endswith((".opus", ".lopus")):
        import remake_music_check as rmc
        pcm, _ = rmc.decode(path)
        return pcm, 48000
    w = wave.open(path, "rb")
    ch, rate, n = w.getnchannels(), w.getframerate(), w.getnframes()
    x = np.frombuffer(w.readframes(n), dtype="<i2").reshape(-1, ch).astype(np.float64)
    return (x[:, :2] if ch >= 2 else np.repeat(x, 2, axis=1)), rate


def levels(x, rate, n=8192):
    m = x.mean(axis=1)
    win = np.hanning(n)
    acc, k = np.zeros(n // 2 + 1), 0
    for at in range(0, len(m) - n, n // 2):
        seg = m[at:at + n]
        if np.abs(seg).max() < 30:  # (silence: not the music)
            continue
        acc += np.abs(np.fft.rfft(seg * win)) ** 2
        k += 1
    if k == 0:
        return None
    f = np.fft.rfftfreq(n, 1.0 / rate)

    def lv(a, b):
        return 10 * np.log10(acc[(f >= a) & (f < b)].mean() / k + 1e-12)

    ref = lv(250, 2000)
    return [lv(a, b) - ref for a, b in BANDS]


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("game")
    ap.add_argument("source")
    ap.add_argument("--from", dest="t0", type=float, default=2.0, help="seconds into GAME_WAV (default 2)")
    ap.add_argument("--to", dest="t1", type=float, default=None)
    ap.add_argument("--max-loss", type=float, default=1.5)
    a = ap.parse_args()
    g, gr = load(a.game)
    g = g[int(a.t0 * gr):int(a.t1 * gr) if a.t1 else None]
    s, sr = load(a.source)
    lg, ls = levels(g, gr), levels(s, sr)
    if lg is None:
        print("the game's sound is silent")
        return 1
    worst = 0.0
    print("band          file    game    loss")
    for (lo, hi), vs, vg in zip(BANDS, ls, lg):
        loss = vs - vg
        if lo >= 8000:
            worst = max(worst, loss)
        print(f"{lo / 1000:5.1f}-{hi / 1000:<5.1f}k {vs:7.1f} {vg:7.1f} {loss:7.1f}")
    ok = worst <= a.max_loss
    print(f"worst loss from 8 kHz up: {worst:.1f} dB ({'OK' if ok else 'MUFFLED'}, limit {a.max_loss} dB)")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
