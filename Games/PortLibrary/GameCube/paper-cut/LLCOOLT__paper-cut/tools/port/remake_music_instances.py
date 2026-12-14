#!/usr/bin/env python3
"""How many copies of each remake track a game run's mix holds, second by second: the one-instance check
(tests/port/testpass/rmmusic_one_instance.json).

  remake_music_instances.py RUN_DIR REMAKE_DIR [--wav audio.wav] [--log log.txt] [--step 2.0] [--win 1.0]

RUN_DIR      a testpass result folder: its audio.wav (48 kHz, $TTYD_AUDIO_RATE=48000, other sounds at 0) and its log
             ($TTYD_MUSIC_LOG=1: the "[music log] frame N: heard: ..." lines name the files heard)
REMAKE_DIR   the tester's own extracted remake (sound/stream/*.opus), read in place, never copied

Each window of the mix is explained greedily by the files the log heard around then: the best match (file, place,
gain by least squares) is taken out, then the next, until what is left is near silence. Two matches of the same file
at places more than 10 ms apart in one window are the track over itself: a FAIL. Also reported: each window's level,
how much of it the matches explain (dB), and the places' steps from window to window (a jump not by the window's own
step is a restart or a seam; a seam's jump is the loop's length back). The files are decoded by the port's own reader
(remake_music_seam.c, --seam EXE) when given, else by remake_music_check.py's reference decode.

Exit 0: no window with the same file twice; 1 otherwise."""
import argparse
import glob
import os
import re
import subprocess
import sys
import wave

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import remake_music_check as R  # noqa: E402

RATE = 48000
DEC = 4  # the search at 12 kHz


def load_wav(path):
    w = wave.open(path)
    if w.getframerate() != RATE or w.getnchannels() != 2:
        raise SystemExit(f"{path}: {w.getframerate()} Hz {w.getnchannels()} ch, not 48 kHz stereo")
    return np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").reshape(-1, 2).astype(np.float64)


def heard_spans(log_path, fps):
    """[(t0, t1, set of keys)] from the log's heard lines (frame -> seconds at fps)"""
    spans, last_t, last = [], 0.0, set()
    for line in open(log_path, encoding="utf-8", errors="replace"):
        m = re.match(r"\[music log\] frame (\d+): heard: (.*)$", line.rstrip())
        if not m:
            continue
        t = int(m.group(1)) / fps
        spans.append((last_t, t, last))
        last_t = t
        last = set(re.findall(r"Remake: (#h[0-9a-f]{16}|[^ ,()]+)", m.group(2)))
    spans.append((last_t, 1e9, last))
    return spans


def files_by_key(remake_dir):
    out = {}
    for p in glob.glob(os.path.join(remake_dir, "sound", "stream", "*.opus")):
        b = os.path.basename(p)[:-5]
        out[R.name_key(b)] = p
        out[b] = p
        for t in ("_opus_f", "_opus"):
            if b.endswith(t):
                out[R.name_key(b[: -len(t)])] = p
                out[b[: -len(t)]] = p
    return out


class Track:
    def __init__(self, path, seam_exe):
        if seam_exe:
            self.x = R.port_full(seam_exe, path)
        else:
            self.x, _ = R.decode(path)
        self.m = self.x.mean(1)
        n = len(self.m) // DEC * DEC
        self.d = self.m[:n].reshape(-1, DEC).mean(1)
        self.d2 = np.concatenate([[0.0], np.cumsum(self.d ** 2)])
        self.name = os.path.basename(path)
        self._F = {}

    def ncc(self, w):
        """normalized correlation of the 12 kHz window w at every place of the track"""
        n = len(w)
        size = 1 << int(np.ceil(np.log2(len(self.d) + n)))
        if size not in self._F:
            self._F[size] = np.fft.rfft(self.d, size)
        c = np.fft.irfft(self._F[size] * np.conj(np.fft.rfft(w, size)), size)[: len(self.d) - n + 1]
        e = self.d2[n:] - self.d2[:-n]
        return c / (np.sqrt(np.maximum(e, 1e-9)) * max(np.sqrt(np.sum(w ** 2)), 1e-9))


def explain(seg, tracks, keys):
    """greedy: [(key, place in 48 kHz frames, gain, ncc)] and the residual's level against the window's (dB). On the
    channels' mean: the game's own Sound option may be mono (both sides the middle), so a stereo fit would leave the
    side signal unexplained"""
    res = seg.mean(1, keepdims=True)
    seg = res.copy()
    total = float(np.sum(seg ** 2))
    found = []
    for _ in range(4):
        rm = res.mean(1)
        n = len(rm) // DEC * DEC
        w = rm[:n].reshape(-1, DEC).mean(1)
        if np.sum(w ** 2) < 1e-3 * len(w) or np.sum(res ** 2) < total * 0.003:
            break
        best = None
        for k in keys:
            t = tracks[k]
            if len(t.d) <= len(w):
                continue
            c = t.ncc(w)
            i = int(np.argmax(c))
            if best is None or c[i] > best[2]:
                best = (k, i, float(c[i]))
        if best is None or best[2] < 0.35:
            break
        k, i, c = best
        t = tracks[k]
        # refined at 48 kHz around the 12 kHz place
        p0, bp, berr, bg = i * DEC, None, None, 0.0
        for p in range(max(0, p0 - DEC * 2), p0 + DEC * 2 + 1):
            ref = t.m[p:p + len(res), None]
            if len(ref) < len(res):
                continue
            g = float(np.sum(ref * res) / max(np.sum(ref * ref), 1e-9))
            err = float(np.sum((res - g * ref) ** 2))
            if berr is None or err < berr:
                bp, berr, bg = p, err, g
        if bp is None or bg < 0.02:
            break
        res = res - bg * t.m[bp:bp + len(res), None]
        found.append((k, bp, bg, c))
    left = 10 * np.log10(max(float(np.sum(res ** 2)), 1e-9) / max(total, 1e-9))
    return found, left


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("run")
    ap.add_argument("remake")
    ap.add_argument("--wav", default="audio.wav")
    ap.add_argument("--log", default=None)
    ap.add_argument("--step", type=float, default=2.0)
    ap.add_argument("--win", type=float, default=1.0)
    ap.add_argument("--fps", type=float, default=60.0)
    ap.add_argument("--seam", help="the port's reader (tools/port/remake_music_seam.c built): decode as the game does")
    ap.add_argument("--csv")
    a = ap.parse_args()
    log = a.log or next((p for p in (os.path.join(a.run, n) for n in ("log.txt", "stdout.txt", "game.log"))
                         if os.path.exists(p)), None)
    if log is None:
        cands = sorted(glob.glob(os.path.join(a.run, "*.txt")) + glob.glob(os.path.join(a.run, "*.log")),
                       key=os.path.getsize, reverse=True)
        log = cands[0] if cands else None
    if log is None:
        raise SystemExit("no log in " + a.run)
    y = load_wav(os.path.join(a.run, a.wav))
    spans = heard_spans(log, a.fps)
    keys_all = set().union(*(s[2] for s in spans))
    byk = files_by_key(a.remake)
    tracks = {}
    for k in sorted(keys_all):
        if k in byk:
            tracks[k] = Track(byk[k], a.seam)
        else:
            print(f"(no file for {k} in {a.remake}: left out)")
    # each file's loop, from the remake's sound archive (as the game reads it): a place back by exactly its length
    # between two windows is its seam, in step
    loops = {}
    try:
        streams = R.read_streams(os.path.join(a.remake, "sound", "sound.bfsar"))
        for k, t in tracks.items():
            base = re.sub(r"(_opus_f|_opus)?\.opus$", "", t.name)
            s = streams.get(base)
            if s and s["loops"]:
                loops[k] = (s["start"], s["end"])
    except (OSError, SystemExit, KeyError):
        pass
    rows, twice, prev = [], 0, {}
    win, step = int(a.win * RATE), int(a.step * RATE)
    for at in range(0, len(y) - win, step):
        t0, t1 = at / RATE, (at + win) / RATE
        keys = set()
        for s0, s1, ks in spans:
            if s1 >= t0 - 2 and s0 <= t1 + 2:
                keys |= ks
        keys = [k for k in keys if k in tracks]
        seg = y[at:at + win]
        level = 10 * np.log10(max(float(np.mean(seg ** 2)), 1e-9) / 32768.0 ** 2)
        if not keys or level < -60:
            rows.append((t0, level, [], 0.0, ""))
            continue
        found, left = explain(seg, tracks, keys)
        # (a fade across the window leaves a ramp the fit can't take out: the greedy's weak leftovers, under a
        # tenth of the window's main match or loosely alike, are that ramp, not a copy)
        top = max((g for k, p, g, c in found), default=0.0)
        found = [m for m in found if m[2] >= 0.1 * top and m[3] >= 0.6]
        note = ""
        seen = {}
        for k, p, g, c in found:
            if k in seen and abs(seen[k] - p) > RATE // 100:
                note = f"TWICE: {k} at {seen[k] / RATE:.3f} s and {p / RATE:.3f} s of it"
                twice += 1
            seen.setdefault(k, p)
        for k, p, g, c in found:
            if k in prev and not note:
                d = (p - prev[k][0]) / RATE - (t0 - prev[k][1])
                lp = loops.get(k)
                if lp is not None and abs(d + (lp[1] - lp[0]) / RATE) <= 0.005:
                    note = f"seam: back by the loop ({lp[0]}-{lp[1]}), in step"
                elif abs(d) > 0.005:
                    note = (note + "; " if note else "") + f"{k} moved {d:+.3f} s against the clock"
        prev.update({k: (p, t0) for k, p, g, c in found})
        rows.append((t0, level, found, left, note))
    print("| t (s) | level dBFS | matches (file @ place s, gain, ncc) | unexplained dB | note |")
    print("|---|---|---|---|---|")
    for t0, level, found, left, note in rows:
        m = "; ".join(f"{tracks[k].name.replace('_opus.opus', '')} @{p / RATE:.2f}, {g:.2f}, {c:.2f}" for k, p, g, c in found)
        print(f"| {t0:.1f} | {level:.1f} | {m} | {left:.1f} | {note} |")
    print(f"\n{len(rows)} windows, {twice} with a track over itself: {'FAIL' if twice else 'PASS'}")
    if a.csv:
        with open(a.csv, "w", encoding="utf-8") as f:
            for t0, level, found, left, note in rows:
                f.write(f"{t0:.2f},{level:.1f},{left:.1f},{len(found)},{note}\n")
    return 1 if twice else 0


if __name__ == "__main__":
    sys.exit(main())
