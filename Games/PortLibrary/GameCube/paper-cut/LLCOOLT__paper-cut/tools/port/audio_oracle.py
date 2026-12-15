#!/usr/bin/env python3
"""The audio oracle: proves a game run's sound right without anyone listening (docs/dev/AUDIO_ORACLE.md).

A headless run records its 48 kHz mix ($TTYD_AUDIO_WAV with $TTYD_AUDIO_RATE=48000) and its music log
($TTYD_MUSIC_LOG=1: each file opened with its loop and its file, each seam, what is heard; $TTYD_SFX_LOG=1: each
sound effect started). The oracle builds a reference for every music file the log names from that file's own data
(tools/port/audio_refs.py: the remake's Opus + sound.bfsar loops, SPM's BRSTM, Sticker Star's BCSTM out of the
.3ds, the player's own files with their loop tags; PM64 from the port's own player rendered offline), aligns the mix
to it (cross-correlation, then a fit per window) and fails on:

  twice      a track over itself (two copies of one file at once), or the log's TWICE
  restart    a track heard again from its start (or anywhere but on) while it was playing, unasked
  seam       a loop seam that lands in the wrong place, breaks the music (the mix against the ideal splice) or
             clicks (a transient in what the ideal splice does not explain); the log's loop points against the
             file's own metadata
  stems      a stem the remake's tables say plays with the file missing, or one that should not be there
  loudness   the mix's level off from the expected (the GC level of the same track: an anchor from a GameCube
             run, or the row's own numbers) by more than the tolerance in LU
  duck       the remake's ducking missing (the music not brought down when its sounds fire) or wrong in depth
  gap        silence where the music should play (the log says a file is heard, its reference is not silent)
  unexplained the mix not the expected file (another track, the game's own stream not silenced)
  clip       clipped samples
  drift      the place in the file drifting against the mix's clock
  track      the wrong file for the game's track (the row's expect list)
  sfx        a logged sound effect with no onset in the mix (missing), or one heard twice (doubled)
  balance    (spec "balance", the game's Mono) a window with left and right more than max_db apart

  audio_oracle.py check RUN_DIR [--spec JSON|FILE] [--out DIR] [--pm64-dump DIR] [--anchor FILE] [--no-media]
  audio_oracle.py seams SOURCE [--md OUT] [--only REGEX]     every track's seam offline (remake, spm, ss, pm64 DIR)
  audio_oracle.py anchor RUN_DIR [--out FILE]                each tour track's level (a GameCube tour: the anchor)

RUN_DIR is a testpass result folder (audio.wav and log.txt). check writes RUN_DIR/audio_oracle/report.json and, for
each failing or borderline window, a side-by-side spectrogram PNG (reference | game) and a short 720p H.264
faststart MP4 with the game's sound then the reference's, to hear on a phone. Exit 0 pass, 1 fail, 2 no input.
"""
import argparse
import glob
import json
import math
import os
import re
import subprocess
import sys
import wave

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import audio_refs as AR  # noqa: E402

RATE = 48000
DEC = 4  # searches at 12 kHz
FPS = 60.0  # VI retraces a second (US): audio.wav is made per retrace

# ---- thresholds (docs/dev/AUDIO_ORACLE.md; a row's "audio_oracle" can override each) ----
DEFAULTS = dict(
    win=1.0,              # s, the analysis window
    hop=0.5,              # s
    match_corr=0.6,       # normalised correlation for "this file is playing here"
    explain_db=10.0,      # dB of the window's energy the matched files must explain (else: unexplained)
    twice_gain=0.2,       # a second copy at least this share of the first's gain: twice
    twice_corr=0.7,       # ... found at this correlation with what the first leaves at least
    cont_ms=6.0,          # place steps within this of the hop: continuous
    judge_db=-45.0,       # dBFS: a window quieter than this isn't judged for places (twice, restart, jump)
    seam_pos_ms=2.0,      # a seam's landing off by more: wrong place
    seam_resid_db=12.0,   # the mix against the ideal splice around a seam: at least this SNR (dB) ...
    seam_resid_drop=6.0,  # ... and no worse than the window before by more than this
    click_db=-10.0,
    click_excess_db=12.0,  # (a click also stands this far out of the residual around the seam)       # a 2.5 ms burst of unexplained high frequencies at a seam within this of the music's own: click
    file_click_db=14.0,   # offline: the file's own splice's high frequencies this far over the music around it
    stem_present=0.3,     # an expected stem's gain at least this share of the file's own
    stem_absent=0.12,     # an unexpected one's at most this share
    lufs_tol=4.0,         # LU from the anchor per track
    lufs_median_tol=2.0,  # LU, the median over a source's tracks
    duck_tol_db=3.0,      # dB from the rule's depth
    gap_db=-60.0,         # dBFS: a window this quiet ...
    gap_ref_db=-40.0,     # ... while the reference at that place is louder than this: a gap
    clip_runs=0,          # runs of 3+ clipped samples allowed
    drift_ppm=300.0,
    drift_ms=30.0,
    log_drift_ms=50.0,    # the log's own clock lines
    sfx_window_ms=(-40, 90),
    sfx_missing_share=0.10,
    sfx_double_corr=0.7,
    sfx_wave_corr=0.5,  # (an effect whose own dumped wave matches the mix at its event this well is heard: one
    # absent (a muted ambience) scores 0.08; one under the game's own "!" with two others scores 0.52)
    borderline=0.75,      # a value within this share of its limit is drawn too
    tone_level_db=-40.0,  # (with "tone": true) windows at least this loud are judged for tone ...
    tone_hf_db=3.0,       # ... their highs (5-16 kHz) no more than this under the file's, against the mids: muffle
    tone_hi_hz=16000,     # ... the highs' top (14000 for a 32 kHz output, whose rate conversion is flat to ~14.5 kHz)
    tone_snr_db=20.0,     # ... and the placed files explain at least this much of the mix (dB): squash
    sfx_loud_db=6.0,      # (with sfx_baseline) a sound's median level this many dB over the baseline's: too loud
    sfx_quiet_db=10.0,    # ... or this many dB under it: too quiet
)


# ================================================================ input


def _fast_len(n):
    """the smallest length >= n made of 2s, 3s and 5s (a fast FFT)"""
    best = 1 << max(0, (n - 1).bit_length())
    p5 = 1
    while p5 < best:
        p35 = p5
        while p35 < best:
            q = p35
            while q < n:
                q *= 2
            best = min(best, q)
            p35 *= 3
        p5 *= 5
    return best


# the last recording load_wav read: its clipped frames at its own rate ({"mask": bool per frame, "rate": Hz}).
# Clipping is a property of the samples the game wrote: a 32 kHz mix held under full scale overshoots it between
# its samples once brought to 48 kHz (a boss's blast limited to 32000 read as 32790 there), which is no clip
RAW_CLIP = {}


def load_wav(path):
    w = wave.open(path)
    rate = w.getframerate()
    if rate not in (RATE, 32000) or w.getnchannels() != 2:
        raise SystemExit(f"{path}: {rate} Hz {w.getnchannels()} ch, not 48 or 32 kHz stereo")
    x = np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").reshape(-1, 2).astype(np.float64)
    RAW_CLIP.clear()
    RAW_CLIP.update(mask=np.abs(x).max(1) >= 32767, rate=rate)
    if rate != RATE:
        # Aurora's $TTYD_SURROUND_WAV is the 32 kHz mix (offscreen runs): brought to 48 kHz. (One FFT the length of
        # the whole recording took 281 s on a 3.4-minute boss fight, its length a product of large primes, and the
        # ssb_audit rows' oracle ran past its 30 minutes: scipy's polyphase resampler, else the FFT padded to a
        # length of small primes)
        n = len(x) * RATE // rate
        try:
            from scipy.signal import resample_poly
            g = math.gcd(RATE, rate)
            x = resample_poly(x, RATE // g, rate // g, axis=0)[:n]
        except ImportError:
            m = 2 * _fast_len((len(x) + 1) // 2)  # (even: m * 3 / 2 whole)
            x = np.stack([np.fft.irfft(np.fft.rfft(np.pad(x[:, c], (0, m - len(x)))), m * RATE // rate)[:n]
                          * (RATE / rate) for c in range(2)], axis=1)
    return x


def clip_mask(mix):
    """(clipped per frame, its rate): the recording's own samples when mix is what load_wav last read (RAW_CLIP),
    else mix's"""
    if RAW_CLIP and abs(len(RAW_CLIP["mask"]) * RATE // RAW_CLIP["rate"] - len(mix)) <= 2:
        return RAW_CLIP["mask"], RAW_CLIP["rate"]
    return np.abs(mix).max(1) >= 32767, RATE


def find_log(run_dir):
    for n in ("log.txt", "stdout.txt", "game.log", "out.txt"):
        p = os.path.join(run_dir, n)
        if os.path.isfile(p):
            return p
    logs = [x for x in os.listdir(run_dir) if x.endswith((".log", ".txt"))]
    return os.path.join(run_dir, logs[0]) if logs else None


class Log:
    """the run's music and sound log, every event with its time in audio.wav (s)"""

    def __init__(self, text):
        self.text = text
        self.r0 = None
        self.frame_map = []  # (music frame, retrace)
        self.opens, self.loops, self.near, self.heard, self.twice = [], [], [], [], []
        self.tracks, self.tour, self.sfx, self.ducks, self.duck_rules = [], [], [], [], {}
        self.clock, self.changes, self.menus, self.stems_claim = [], [], [], {}
        self.nostalgic = []
        self.clock_at = []  # (frame, name, seconds of the file played by then: its clock lines)
        self.resumes = []  # (frame, name): a file kept paused under the Journal map's music, going on again
        self.game_own = []  # [start frame, stop frame or None]: a stream playing the game's own music (no file)
        last_frame = 0
        pending = None
        stem_buf = []
        for line in text.splitlines():
            m = re.match(r"\[audio\] wav from frame (\d+)", line)
            if m:
                self.r0 = int(m.group(1))
                continue
            m = re.match(r"\[music log\] frame (\d+) is retrace (\d+)", line)
            if m:
                self.frame_map.append((int(m.group(1)), int(m.group(2))))
                continue
            m = re.match(r"\[music log\] frame (\d+): ", line)
            if m:
                last_frame = int(m.group(1))
            m = re.match(r"\[music log\] frame (\d+): open (.+?): (\d+) Hz, (.*)$", line)
            if m:
                pending = dict(frame=int(m.group(1)), name=m.group(2), rate=int(m.group(3)), what=m.group(4),
                               loop=None, file=None)
                mm = re.match(r"(\d+) frames, (.*)", m.group(4))
                if mm:
                    pending["frames"] = int(mm.group(1))
                    pending["loops"] = not mm.group(2).startswith("plays once")
                else:
                    pending["loops"] = True  # (PM64: its own sequence loops)
                    mm = re.search(r"song 0x([0-9A-F]+)", m.group(4))
                    pending["song"] = int(mm.group(1), 16) if mm else None
                if stem_buf:
                    pending["stems"] = stem_buf
                    stem_buf = []
                self.opens.append(pending)
                continue
            m = re.match(r"\[music log\]   its loop: (\d+) to (\d+)", line)
            if m and pending is not None:
                pending["loop"] = (int(m.group(1)), int(m.group(2)))
                continue
            m = re.match(r"\[music log\]   its stem: (.*)$", line)
            if m:
                # (a remake file's stems: logged as the file opens, just before its open line)
                stem_buf.append(m.group(1).strip())
                continue
            m = re.match(r"\[music log\]   its file: (.*)$", line)
            if m and pending is not None:
                parts = m.group(1).split(" | ")
                pending["file"] = parts[0]
                for p in parts[1:]:
                    k, _, v = p.partition(" ")
                    pending[k] = v
                continue
            m = re.match(r"\[music log\] near its loop: (.+?) from frame (\d+) \(its loop (\d+) to (\d+)\)", line)
            if m:
                self.near.append(dict(frame=last_frame, name=m.group(1), at=int(m.group(2)),
                                      loop=(int(m.group(3)), int(m.group(4)))))
                continue
            m = re.match(r"\[music log\] loop (\d+) of (.+?): frame (\d+) \(its loop end (\d+), its length (\d+)\) "
                         r"back to (\d+)", line)
            if m:
                self.loops.append(dict(frame=last_frame, name=m.group(2), at=int(m.group(3)), end=int(m.group(4)),
                                       to=int(m.group(6))))
                continue
            m = re.match(r"\[music log\] frame (\d+): stream (\d+) (plays|stopped:) the game's own stream", line)
            if m:
                f, ch = int(m.group(1)), int(m.group(2))
                if m.group(3) == "plays":
                    self.game_own.append([f, None, ch])
                else:
                    for g in self.game_own:
                        if g[2] == ch and g[1] is None:
                            g[1] = f
                continue
            m = re.match(r"\[music log\] frame (\d+): heard: (.*)$", line)
            if m:
                self.heard.append((int(m.group(1)), m.group(2)))
                continue
            m = re.match(r"\[music log\] frame (\d+): (.+) goes on where it was kept$", line)
            if m:
                self.resumes.append((int(m.group(1)), m.group(2)))
                continue
            m = re.match(r"\[music log\] frame (\d+): TWICE: (.*)$", line)
            if m:
                self.twice.append((int(m.group(1)), m.group(2)))
                continue
            m = re.match(r"\[music log\] frame (\d+): stream \d+ \((.+?)\) clock: (\d+) of its frames at (\d+) Hz", line)
            if m:
                self.clock_at.append((int(m.group(1)), m.group(2), int(m.group(3)) / int(m.group(4))))
            m = re.match(r"\[music log\] frame (\d+): stream (\d+) \((.+?)\) clock: .* ([+-][\d.]+) ms against", line)
            if m:
                self.clock.append((int(m.group(1)), m.group(3), float(m.group(4))))
                continue
            m = re.match(r"\[music log\] duck kinds 0x([0-9a-f]+)", line)
            if m:
                self.ducks.append((last_frame, int(m.group(1), 16)))
                continue
            m = re.match(r"\[music log\] (\S+) ducks: kind (\d+), to ([\d.]+) over (\d+) ms, back over (\d+) ms",
                         line)
            if m:
                self.duck_rules[m.group(1)] = dict(kind=int(m.group(2)), vol=float(m.group(3)),
                                                   fade=float(m.group(4)), back=float(m.group(5)))
                continue
            m = re.match(r"\[music log\] frame (\d+): a battle menu is up", line)
            if m:
                self.menus.append(int(m.group(1)))
                continue
            m = re.match(r"\[music tour\] frame (\d+): (\S+)", line)
            if m:
                self.tour.append((int(m.group(1)), m.group(2)))
                continue
            m = re.match(r"\[sfx log\] frame (\d+): (.+?), delay (-?\d+) ms \(retrace (\d+)\)", line)
            if m:
                self.sfx.append(dict(frame=int(m.group(1)), name=m.group(2), delay=int(m.group(3)),
                                     retrace=int(m.group(4))))
                continue
            m = re.match(r"\[nostalgic\] (worn|taken off)", line)
            if m:
                self.nostalgic.append((last_frame, m.group(1) == "worn"))
                continue
            m = re.match(r"\[music\] soundtrack changed: (.*)", line)
            if m:
                self.changes.append((last_frame, m.group(1)))
                continue
            m = re.match(r"\[music\] (BGM_\w+): (?:Super Paper Mario's boss theme )?(.+?)(?: \((\d+) Hz.*)?$", line)
            if m and "can't" not in line:
                self.tracks.append(dict(frame=last_frame, track=m.group(1), name=m.group(2)))
                mm = re.search(r"with ([A-Z](?:, [A-Z])*)", line)
                if mm:
                    self.stems_claim[m.group(2)] = mm.group(1).split(", ")

    def t(self, frame):
        """a music-log frame's time in audio.wav"""
        if self.r0 is None:
            return frame / FPS
        if not self.frame_map:
            return frame / FPS  # (no map: assume they count together from the start)
        fm = self.frame_map
        if frame <= fm[0][0]:
            r = fm[0][1] + (frame - fm[0][0])
        elif frame >= fm[-1][0]:
            r = fm[-1][1] + (frame - fm[-1][0])
        else:
            for (f0, r0), (f1, r1) in zip(fm, fm[1:]):
                if f0 <= frame <= f1:
                    r = r0 + (frame - f0) * (r1 - r0) / max(f1 - f0, 1)
                    break
        return (r - self.r0) / FPS

    def t_retrace(self, retrace):
        return (retrace - (self.r0 or 0)) / FPS


# ================================================================ signal helpers


def db(x):
    return 10 * math.log10(max(x, 1e-12))


def rms_dbfs(x):
    return db(float(np.mean(x ** 2)) / 32768.0 ** 2) if len(x) else -120.0


def mono_dec(x, dec=DEC):
    m = x.mean(1) if x.ndim == 2 else x
    n = len(m) // dec * dec
    return m[:n].reshape(-1, dec).mean(1)


class FftCorr:
    """normalised cross-correlation of short windows against one long signal (the reference, decimated)"""

    def __init__(self, ref, maxwin):
        self.ref = ref
        self.n = 1 << int(math.ceil(math.log2(len(ref) + maxwin)))
        self.R = np.fft.rfft(ref, self.n)
        self.c2 = np.concatenate([[0.0], np.cumsum(ref ** 2)])

    def search(self, w):
        L = len(w)
        if L >= len(self.ref):
            return 0, 0.0
        W = np.fft.rfft(w[::-1], self.n)
        c = np.fft.irfft(self.R * W, self.n)[L - 1:len(self.ref)]
        e = self.c2[L:] - self.c2[:-L]
        e = e[:len(c)]
        nc = corr_norm(c, e, w)
        k = int(np.argmax(nc))
        return k, float(nc[k])


def corr_norm(c, e, w):
    """normalised correlation from the raw one (c), the reference's energy under each place (e) and the window (w).
    A place where the reference is near silent can't be the window's music (it would need a gain over 30): it scores
    0. Without the floor, a silent stretch of a reference (a PM64 song's rest, the energy a running sum's rounding
    leaves there) divided by almost nothing scored 6 and more: Toad Town Tunnels "found" at 71.65 s under Toad Town
    with a gain of 52800, a jump every window"""
    ew = max(float(np.sum(w ** 2)), 1e-9)
    ok = e > 1e-3 * ew
    return np.where(ok, c / np.sqrt(np.maximum(e, 1e-9) * ew), 0.0)


def local_corr(ref, w, center, span):
    """the best place within center +- span (frames of ref) for w, normalised correlation"""
    lo, hi = max(0, center - span), min(len(ref) - len(w), center + span)
    if hi <= lo:
        return center, 0.0
    seg = ref[lo:hi + len(w)]
    L = len(w)
    nf = 1 << int(math.ceil(math.log2(len(seg) + L)))
    c = np.fft.irfft(np.fft.rfft(seg, nf) * np.fft.rfft(w[::-1], nf), nf)[L - 1:len(seg)]
    c2 = np.concatenate([[0.0], np.cumsum(seg ** 2)])
    e = (c2[L:] - c2[:-L])[:len(c)]
    nc = corr_norm(c, e, w)
    k = int(np.argmax(nc))
    return lo + k, float(nc[k])


def unbroken_runs(o):
    """[name, first window's time, last's] of each stretch a file was placed in every window, one after another (a
    continuous place held over a pause is two stretches)"""
    out = []
    for n, rs in getattr(o, "segs", {}).items():
        for r in rs:
            a = 0
            for i in range(1, len(r) + 1):
                if i == len(r) or r[i][0] - r[i - 1][0] > o.c["hop"] * 1.5:
                    if i - a > 1:
                        out.append([n, r[a][0], r[i - 1][0]])
                    a = i
    return out


def song_place(ref, p):
    """a place in a PM64 render as the place in the song: past the loop's first jump, the loop's start plus how far
    into its pass. The render is the song read straight through and is matched as it is (the game's play of it is
    the same, sample for sample), but a song whose passes sound alike is matched in whichever pass fits: Mario
    Bros.' House started again by the tour fit at 53.2 s of the render, its second pass, then at 1.6 s, its first:
    the same place in the song, not a jump. Any other file: its place"""
    c0, jumps = ref.meta.get("song_loop_start"), ref.meta.get("loop_jumps")
    if c0 is None or not jumps:
        return p
    k = RATE / 32000.0
    starts = [j * k for j in jumps]
    if p < starts[0]:
        return p
    L = starts[0] - c0 * k  # (a pass's length; past the render's last jump the song goes round by it)
    for a, b in zip(starts, starts[1:] + [float("inf")]):
        if a <= p < b:
            return c0 * k + ((p - a) % L if L > 0 else p - a)
    return p


def seg(ref, p, n):
    """n frames of ref.pcm from frame p as they are in the file, silence outside it (p below 0: a window that holds
    the file's start)"""
    p = int(p)
    if getattr(ref, "loops", False) and 0 <= p < ref.loop_end < p + n:
        return ref.at(p, n)  # (across its seam: its loop start after its loop end, as the port plays it)
    if 0 <= p and p + n <= len(ref.pcm):
        return ref.pcm[p:p + n]
    out = np.zeros((n, 2))
    a, b = max(p, 0), min(p + n, len(ref.pcm))
    if b > a:
        out[a - p:b - p] = ref.pcm[a:b]
    return out


def file_of(name):
    """the log's file a searched-for name stands for: a remake stem's ("<file> [stem i]") is its file's"""
    return re.sub(r" \[stem \d+\]$", "", name)


def ls_gain(y, xs):
    """least-squares gains of y (n x 2) on the columns xs (list of n x 2), and the residual"""
    A = np.stack([x.reshape(-1) for x in xs], 1)
    g, *_ = np.linalg.lstsq(A, y.reshape(-1), rcond=None)
    r = y.reshape(-1) - A @ g
    return g, r.reshape(-1, 2)


# K-weighting (ITU-R BS.1770) at 48 kHz: the two biquads' published coefficients
_KB = [np.array([1.53512485958697, -2.69169618940638, 1.19839281085285]),
       np.array([1.0, -2.0, 1.0])]
_KA = [np.array([1.0, -1.69065929318241, 0.73248077421585]),
       np.array([1.0, -1.99004745483398, 0.99007225036621])]


def lufs(x, gate=True):
    """integrated loudness (LUFS) of a 48 kHz stereo signal, BS.1770 gating (400 ms blocks, 75% overlap)"""
    if len(x) < RATE * 0.4:
        return None
    try:
        from scipy.signal import lfilter
        y = x / 32768.0
        for b, a in zip(_KB, _KA):
            y = lfilter(b, a, y, axis=0)
    except ImportError:
        y = x / 32768.0
    blk, hop = int(0.4 * RATE), int(0.1 * RATE)
    p = np.array([np.mean(np.sum(y[i:i + blk] ** 2, 1)) for i in range(0, len(y) - blk + 1, hop)])
    if not gate:
        return -0.691 + db(float(p.mean()))
    p = p[-0.691 + 10 * np.log10(np.maximum(p, 1e-12)) > -70]
    if len(p) == 0:
        return None
    rel = -0.691 + db(float(p.mean())) - 10
    p = p[-0.691 + 10 * np.log10(np.maximum(p, 1e-12)) > rel]
    return -0.691 + db(float(p.mean())) if len(p) else None


def hp_env(x, frame):
    """the energy of x's first difference (its high frequencies) in frames of `frame` samples"""
    d = np.diff(x.mean(1) if x.ndim == 2 else x)
    k = len(d) // frame
    return (d[:k * frame].reshape(k, frame) ** 2).mean(1)


# ================================================================ the music check


class Oracle:
    def __init__(self, mix, log, spec, pm64_dump=None, anchor=None):
        self.mix = mix
        self.log = log
        self.c = dict(DEFAULTS)
        self.c.update({k: v for k, v in spec.items() if k in DEFAULTS})
        self.spec = spec
        self.pm64_dump = pm64_dump
        self.anchor = anchor or {}
        self.refs = {}
        self.fails, self.notes, self.border = [], [], []
        self.warn = []  # (findings reported, not failed: the level against the GameCube anchor)
        self.past_noted = set()
        self.windows = []
        self.media = []  # (t0, t1, ref, ref_pos, title)
        self.mixd = mono_dec(mix)

    # -- references --
    def ref_for(self, name):
        if name in self.refs:
            return self.refs[name]
        op = next((o for o in reversed(self.log.opens) if o["name"] == name and o.get("file")), None)
        sm = re.match(r"(.*) \[stem (\d+)\]$", name)
        if sm:
            stems = self.stems_of(sm.group(1))
            ref = None
            try:
                ref = AR.resolve(stems[int(sm.group(2))]) if int(sm.group(2)) < len(stems) else None
            except (ValueError, OSError, KeyError) as e:
                self.notes.append(f"{name}: no reference ({e})")
            if ref is not None:
                ref.corr = FftCorr(ref.mono_dec(DEC), int(self.c["win"] * RATE / DEC) + 8)
                ref.name = name
                ref.open = None
            self.refs[name] = ref
            return ref
        think = name.endswith(" (think)")
        if think:
            op = next((o for o in reversed(self.log.opens) if o["name"] == name[:-8] and o.get("think")), None)
        ref = None
        try:
            if think:
                ref = AR.resolve(op["think"]) if op else None
            elif op is not None:
                ref = AR.resolve(op["file"], self.pm64_dump)
                meta_main = ref.meta if ref is not None else None
                if ref is not None and op.get("intro"):
                    part = AR.resolve(op["intro"])
                    if part is not None and "after its intro" in op.get("what", ""):
                        # the intro plays whole, then the music from its start (the title's)
                        k = len(part.pcm)
                        ref = AR.Ref(ref.key + "|after", np.concatenate([part.pcm, ref.pcm]), ref.rate,
                                     dict(ref.meta, loop_start=ref.meta.get("loop_start", 0) + k * ref.rate / RATE,
                                          loop_end=(ref.meta.get("loop_end") or 0) + k * ref.rate / RATE
                                          if ref.meta.get("loop_end") else 0))
                    elif part is not None:
                        # laid over the music's start (a fight's intro)
                        pcm = ref.pcm.copy()
                        m = min(len(pcm), len(part.pcm))
                        pcm[:m] += part.pcm[:m]
                        ref = AR.Ref(ref.key + "|over", pcm, ref.rate, ref.meta)
                if ref is not None:
                    ref.meta_main = meta_main  # (the file's own loop: the port logs the music's, not the joined)
            elif name.startswith("Paper Mario 64: "):
                ref = AR.resolve(name, self.pm64_dump)
        except (ValueError, OSError, KeyError) as e:
            self.notes.append(f"{name}: no reference ({e})")
        if ref is not None and not ref.loops and any(
                lp["name"] == name and lp["end"] == 0 and lp["to"] == 0 for lp in self.log.loops):
            # (a file that plays once, looped whole by the port because the game's own stream for the track loops:
            # the log's "loop N of ...: (its loop end 0 ...) back to 0". Sticker Star's BATTLE_WIN under BGM_BATTLE_WIN3,
            # judged as playing once, read its second pass as unexplained windows and a restart)
            meta = dict(ref.meta, loops=True, loop_start=0,
                        loop_end=len(ref.own) if ref.own is not None else int(round(len(ref.pcm) * ref.rate / RATE)))
            ref = AR.Ref(ref.key + "|whole", ref.pcm, ref.rate, meta, ref.own)
        if ref is not None:
            ref.corr = FftCorr(ref.mono_dec(DEC), int(self.c["win"] * RATE / DEC) + 8)
            ref.name = name
            ref.open = op
        self.refs[name] = ref
        return ref

    def stems_of(self, name):
        """the stem files a remake file plays with: the port's log (its stem lines), else the file's family in its
        folder (BGM_X_A's BGM_X_B, _C...: a log from before the stem lines)"""
        op = next((o for o in reversed(self.log.opens) if o["name"] == name and o.get("file")), None)
        if op is None:
            return []
        logged = list(op.get("stems") or [])
        f = op["file"]
        if not f.lower().endswith(".opus") or not os.path.isfile(f):
            return logged
        base = AR._remake_stream_name(f)
        m = re.match(r"(.+)_([A-Z])$", base)
        if not m:
            return logged
        d = os.path.dirname(f)
        try:
            fam = sorted(x for x in os.listdir(d) if re.match(re.escape(m.group(1)) + r"_[A-Z](_opus(_f)?)?\.opus$", x,
                                                                re.I))
        except OSError:
            return logged
        # (the logged ones first, then the family's others: a stem the port adds late, once the remake's tables are
        # read, is logged after the open: Town_S0_B on a fresh user folder)
        have = {os.path.normcase(os.path.normpath(x)) for x in logged}
        return logged + [os.path.join(d, x) for x in fam if AR._remake_stream_name(x) != base and
                         os.path.normcase(os.path.normpath(os.path.join(d, x))) not in have]

    def heard_at(self, t0, t1):
        """the file names the log says are heard during [t0, t1] (s)"""
        names, cur = set(), set()
        spans = []
        last_t = 0.0
        for f, h in self.log.heard:
            t = self.log.t(f)
            spans.append((last_t, t, cur))
            last_t = t
            cur = set() if h.strip() == "none" else set(x.strip() for x in re.split(r", (?=[A-Z])", h))
        spans.append((last_t, 1e9, cur))
        for a, b, s in spans:
            if b >= t0 and a <= t1:
                names |= s
        # the heard list's entries carry notes after the name ("Remake: X (stream 0, gain 0.45)"): cut them
        out = set()
        for n in names:
            out.add(re.sub(r" \((stream|gain|on|at)\b.*$", "", n).strip())
        return out

    def names_known(self):
        return [o["name"] for o in self.log.opens]

    def candidates(self, t0, t1):
        known = self.names_known()
        heard = self.heard_at(t0 - 1.0, t1 + 1.0)
        out = []
        for h in heard:
            # (heard entries name the file as the open line does, or a prefix of it; a name the log opened as it is
            # is that file alone: "Paper Mario 64: Toad Town" heard is not Toad Town Tunnels, a prefix of whose name
            # it is, searched for under Toad Town through the whole PM64 tour)
            exact = [k for k in known if k == h]
            for k in exact or [k for k in known if k.startswith(h) or h.startswith(k)]:
                if k not in out:
                    out.append(k)
        if not self.log.heard:  # (no heard lines: every file opened before t1 is a candidate)
            out = [o["name"] for o in self.log.opens if self.log.t(o["frame"]) <= t1 + 1.0]
            out = list(dict.fromkeys(out))
        # a remake file's stems play with it at the same place, each at its own gain (the town's street, the
        # shops' layers): each is searched for as a file of its own (Town_S0_A opens on 3 s of silence while its
        # other stems play: the file alone matched nothing in scene_remake's Rogueport)
        for k in list(out):
            for i, _p in enumerate(self.stems_of(k)):
                out.append(f"{k} [stem {i}]")
        # a file's Think layer (the remake's battle menus) is the same file's other half
        for k in list(out):
            if any(o["name"] == k and o.get("think") for o in self.log.opens):
                out.append(k + " (think)")
        return out

    # -- per window --
    def head_place(self, name, ref, wd, t0, t1):
        """(place, corr) of a file whose start the window holds (the log opened it from its top just before or in it),
        or None: its first frames against the window with silence before them, the place below 0. Searched at its
        whole places only, a window that holds a file's start fit it at some place past its start with a poor
        match (aoracle_scene_own: BGM_STG1_HEI1 heard from 10.516 s, the window at 10.5 s fit at 0.035 and 0.018
        s, two "copies", and the next window's true place read as a restart, though the mix is the file from its
        first frame on at corr 1.00 every 40 ms)"""
        name = re.sub(r" \[stem \d+\]$", "", name)
        if not any(o["name"] == name and t0 - 0.25 <= self.log.t(o["frame"]) <= t1 and
                   not any(nr["name"] == name and abs(nr["frame"] - o["frame"]) <= 2 for nr in self.log.near)
                   for o in self.log.opens):
            return None
        L = len(wd)
        rd = ref.mono_dec(DEC)[:2 * L]
        padded = np.concatenate([np.zeros(L), rd])
        # (the file's start a fifth of the window in at least: a sliver of it fits anything)
        k, c = local_corr(padded, wd, int(0.6 * L), int(0.4 * L))
        return (k - L) * DEC, c

    def fit_window(self, i0, n, prev):
        """the files playing in mix[i0:i0+n]: [(name, place (48 kHz frames), corr, gain)], residual dB"""
        y = self.mix[i0:i0 + n]
        e_mix = float(np.mean(y ** 2))
        t0, t1 = i0 / RATE, (i0 + n) / RATE
        names = self.candidates(t0, t1)
        found = []
        resid = y.copy()
        wd = mono_dec(resid)
        tried = set()
        rejected = []
        for _round in range(4):
            best = None
            for name in names:
                ref = self.ref_for(name)
                if ref is None:
                    continue
                guess = None
                for p in prev:
                    if p[0] == name:
                        guess = p[1] + self.c["hop"] * RATE
                        if ref.loops and guess >= ref.loop_end:
                            guess -= ref.loop_end - ref.loop_start
                        if guess + n > len(ref.pcm):
                            # (a PM64 song held past its render's end: on in the render's first pass, the same
                            # place in the song)
                            guess = song_place(ref, guess)
                rd = ref.mono_dec(DEC)
                k, c = (None, -1)
                need = self.c["match_corr"] * (1.0 if not found else 0.8)
                if guess is not None and (name, int(guess)) not in tried:
                    k, c = local_corr(rd, wd, int(guess / DEC), int(0.08 * RATE / DEC))
                hp = self.head_place(name, ref, wd, t0, t1) if guess is None or guess < n else None
                if hp is not None and hp[1] > c + 0.02 and hp[0] < 0 and hp[1] >= self.c["match_corr"]:
                    k, c = hp[0] // DEC, hp[1]
                elif c < self.c["match_corr"]:
                    k2, c2 = ref.corr.search(wd)
                    # (a place far off that matches only a little better than going on is the music repeating
                    # itself, which sounds the same: going on wins unless it plainly does not match)
                    if c2 > c and not (c >= 0.45 and c2 < c + 0.15):
                        k, c = k2, c2
                    elif c >= 0.45:
                        need = min(need, 0.45)
                if k is None:
                    continue
                if any(f[0] == name and abs(f[1] - k * DEC) < 0.01 * RATE for f in found + rejected):
                    continue
                if best is None or c > best[2]:
                    best = (name, k * DEC, c, need)
            if best is None or best[2] < best[3]:
                break
            name, pos, c, _need = best
            ref = self.refs[name]
            # refine at 48 kHz (+-DEC*2 frames)
            seg_best = None
            for d in range(-DEC * 2, DEC * 2 + 1):
                p = pos + d
                if p < -n or p + n > len(ref.pcm) and not (ref.loops and p < ref.loop_end) or (p < 0 <= pos):
                    continue
                x = seg(ref, p, n)
                cc = float(np.sum(x * resid)) / math.sqrt(max(float(np.sum(x ** 2)) * float(np.sum(resid ** 2)),
                                                              1e-9))
                if seg_best is None or cc > seg_best[1]:
                    seg_best = (p, cc)
            if seg_best is None:
                break
            pos = seg_best[0]
            x = seg(ref, pos, n)
            if any(f[0] == name for f in found):
                # a second place in a file already found: a copy only if what is left matches it plainly
                # (twice_corr: a real second copy is most of what is left once the first is out, and correlates as
                # well as any file does; a fading track's gain moving across the window, or a fade's tail beside the
                # next track's start, leaves residuals that shifted copies of the file fit at 0.56-0.59: SS
                # PORTTOWN's "copy" at 47.71 s in its fade's last window, the battle theme's at +-50 ms under the
                # win jingle), and, fitted with everything found so far, it takes a real share of what is left (a
                # side lobe of the first, beside some other sound, does not)
                if seg_best[1] < self.c["twice_corr"]:
                    rejected.append((name, pos))
                    continue
                xs = [seg(self.refs[f[0]], f[1], n) for f in found]
                _, r1 = ls_gain(y, xs)
                _, r2 = ls_gain(y, xs + [x])
                if db(float(np.mean(r1 ** 2)) / max(float(np.mean(r2 ** 2)), 1e-9)) < 1.5:
                    rejected.append((name, pos))
                    continue
            g, resid = ls_gain(resid, [x])
            found.append((name, pos, c, float(g[0])))
            tried.add((name, int(pos)))
            if float(np.mean(resid ** 2)) < e_mix * 10 ** (-20.0 / 10):
                break  # (what is left is under the explained bar: no second file or copy worth a search)
            wd = mono_dec(resid)
        kept = self.keep_on(y, found, prev, n)
        if kept != found:
            found = kept
            _, resid = ls_gain(y, [seg(self.refs[f[0]], f[1], n) for f in found])  # (what they explain together)
        e_res = float(np.mean(resid ** 2))
        return found, db(e_mix / max(e_res, 1e-9)) if e_mix > 0 else 0.0, e_mix

    def keep_on(self, y, found, prev, n):
        """found with a remake file's and its stems' places fitted again, each on the mix with the others taken out.
        The search fits one file at a time, each on what the ones before left: a remake file and its stems are one
        piece of music, and one of them alone, the others still in the mix, fits a few ms off (aoracle_tour_remake_1:
        Town_S0_A beside its B stem at 116.5 s 4 ms early, at 117.0 s 2 ms late, read as a "jump" from 8.00 s to
        8.01 s of the file, while the mix is A and B together at their places, unmoved, to -75 dB through it)"""
        def base(nm):
            return re.sub(r" \[stem \d+\]$", "", nm)

        fam = {}
        for f in found:
            fam[base(f[0])] = fam.get(base(f[0]), 0) + 1
        if not any(v > 1 for v in fam.values()):
            return found
        out = list(found)
        for i, (name, pos, c, g) in enumerate(found):
            ref = self.refs.get(name)
            if ref is None or fam[base(name)] < 2 or pos < 0:
                continue
            others = [seg(self.refs[f[0]], f[1], n) for k, f in enumerate(out) if k != i]
            _, r = ls_gain(y, others)
            er = float(np.sum(r ** 2))
            if er <= 0:
                continue
            cands = [pos]
            p = next((q for q in prev if q[0] == name), None)
            if p is not None:
                want = p[1] + self.c["hop"] * RATE
                if ref.loops and want >= ref.loop_end:
                    want -= ref.loop_end - ref.loop_start
                if abs(want - pos) < 0.02 * RATE:
                    cands.append(int(round(want)))
            # (at 48 kHz: the music's highs make the match one sample wide, which the 12 kHz search's lobes miss)
            rm = getattr(ref, "mono48", None)
            if rm is None:
                rm = ref.mono48 = ref.pcm.mean(1)  # (beside mono_dec's one cached rate, not in place of it)
            wm = r.mean(1)
            best = None
            for cp in cands:
                k, cc = local_corr(rm, wm, int(cp), int(0.012 * RATE))
                if best is None or cc > best[1]:
                    best = (k, cc)
            if best is not None and best[0] != pos and abs(best[0] - pos) < 0.02 * RATE:
                out[i] = (name, best[0], c, g)
        return out

    def run_windows(self):
        win, hop = int(self.c["win"] * RATE), int(self.c["hop"] * RATE)
        prev = []
        for i0 in range(0, len(self.mix) - win + 1, hop):
            found, explained, e = self.fit_window(i0, win, prev)
            self.windows.append(dict(t=i0 / RATE, found=found, explained=explained, level=db(e / 32768.0 ** 2)))
            prev = found

    # -- the checks over the windows --
    def fail(self, kind, t, msg, ref=None, pos=None, span=1.5):
        self.fails.append(dict(kind=kind, t=round(t, 3), msg=msg))
        if ref is not None:
            self.media.append((max(0.0, t - span), t + span, ref, pos, f"{kind} at {t:.2f} s: {msg}"))

    def borderline(self, kind, t, msg, ref=None, pos=None):
        self.border.append(dict(kind=kind, t=round(t, 3), msg=msg))
        if ref is not None:
            self.media.append((max(0.0, t - 1.5), t + 1.5, ref, pos, f"borderline {kind} at {t:.2f} s: {msg}"))

    def check_windows(self):
        c = self.c
        hop = c["hop"] * RATE
        last = {}  # name -> (t, pos)
        segs = {}  # name -> [[(t, pos)...], ...] continuous runs
        for wi, w in enumerate(self.windows):
            t = w["t"]
            # (a window this quiet is no place to judge a file's place in: a song's near-silent first beats or a
            # fade's last matched the render's quiet end, Toad Town Tunnels "at 146.00 s" at -56.6 dBFS, then a
            # "restart" to its true 2.28 s; what is too quiet to place is too quiet to hear jump. Gaps still are)
            placed = w["found"] if w["level"] >= c["judge_db"] else []
            names = [f[0] for f in placed]
            # twice: the same file at two places in one window
            for n in set(names):
                hits = [f for f in placed if f[0] == n]
                rf = self.refs[n]
                if len(hits) > 1 and rf.loops:
                    L = rf.loop_end - rf.loop_start
                    dd = hits[1][1] - hits[0][1]
                    if abs(dd - round(dd / L) * L) < 0.01 * RATE:
                        hits = hits[:1]  # (the same place, a loop apart: one copy)
                if len(hits) > 1 and abs(song_place(rf, hits[1][1]) - song_place(rf, hits[0][1])) < 0.01 * RATE:
                    hits = hits[:1]  # (a PM64 song's same place in two passes of its render: one copy)
                if len(hits) > 1:
                    g = sorted(abs(h[3]) for h in hits)
                    # (and a second copy goes on: the next window or the one after has two of it too. One window's
                    # second "copy" with nothing after it is the fit's, at a fade's end beside the next track)
                    if g[0] >= c["twice_gain"] * g[-1] and any(
                            sum(1 for f in self.placed_at(wi + k) if f[0] == n) > 1 for k in (1, 2)):
                        self.fail("twice", t, f"{n}: two copies at {hits[0][1] / RATE:.2f} s and "
                                  f"{hits[1][1] / RATE:.2f} s of the file (gains {g[-1]:.2f}, {g[0]:.2f})",
                                  self.refs[n], hits[0][1])
            for name, pos, corr, gain in placed:
                ref = self.refs[name]
                if self.past_render(name, last, t):
                    continue
                opened = [self.log.t(o["frame"]) for o in self.log.opens
                          if o["name"] == re.sub(r" \[stem \d+\]$", "", name)]
                if opened and min(opened) > t + c["win"] / 2:
                    # (a file placed in a window most of which is before the game first opened it is the fit's, not
                    # the file's: roomchg_doors_ss's Sticker Star desert track at 73.03 s (corr 0.59) in the window
                    # holding its first 0.1 s, then its true start read as a "jump" from there)
                    continue
                if name in last:
                    lt, lp = last[name]
                    steps = round((t - lt) / c["hop"])
                    want = lp + steps * hop
                    d = song_place(ref, pos) - song_place(ref, want)
                    L = ref.loop_end - ref.loop_start if ref.loops else 0
                    if L > 0:
                        # (music either side of a loop is the same music: a place a whole number of loops away is
                        # the same place; the file's own place is the one the loop says)
                        d -= round(d / L) * L
                    crossed = L > 0 and lp < ref.loop_end <= want
                    if abs(d) / RATE * 1000 <= c["cont_ms"]:
                        # (the measured place, not the wanted one: a slow drift then shows as a slope, not a jump)
                        canon = want + d - (L if crossed else 0)
                        if crossed:
                            self.check_seam(ref, t, lp, lt, canon)
                        segs[name][-1].append((t, canon))
                        last[name] = (t, canon)
                        continue
                    elif not self.goes_on(wi, name, pos):
                        # (a place the file doesn't go on from in the next windows is one window's misfit, not where
                        # the file is: a fading track's last window beside the next one's start, fit 60 ms off at
                        # corr 0.65 (scene_own's BGM_STG1_HEI1 under BGM_STG0_GOR1, its log's own clock continuous
                        # through it). A real jump or restart plays on from where it landed)
                        continue
                    elif steps <= 2 or steps <= int(np.ceil(c["win"] / c["hop"])) + 2 and not any(
                            lt - 0.2 <= self.log.t(o["frame"]) <= t + 0.2 for o in self.log.opens):
                        # (a splice leaves the windows across it unmatched: a place that moved behind them is
                        # still a jump unless the game opened something in between)
                        what = "restart" if pos < 2.5 * RATE or (ref.loops and abs(pos - ref.loop_start) < RATE) \
                            else "jump"
                        asked = any(o["name"] == file_of(name) and abs(self.log.t(o["frame"]) - t) < 1.5
                                    for o in self.log.opens)
                        # (the place the game's own new open of the file put it: from its top, or where the log says
                        # it opened it near its loop, played on since. The tours ask a new track of a file already
                        # playing (the Color Splash folder's six files stand for every track) and each open starts
                        # it again near its loop end: what the game asked, not a fault)
                        landed = self.open_landing(name, t, pos)
                        allowed = (what == "restart" and asked and self.spec.get("restart_ok")) or landed
                        msg = (f"{name}: from {(lp + steps * hop) / RATE:.2f} s of the file to {pos / RATE:.2f} s"
                               + (" (the game asked for a new start)" if asked else ""))
                        on_clock = self.on_clock(name, t, pos)
                        # (and a place before that its clock never agreed with is one pass that sounds alike fit for
                        # another: roomchg_parlor_pm64's Toad Town back up after the Parlor held it, fit at 84.57 s,
                        # then 140.57 s of the render while its stream went on from where it was, at 15 s; the clock
                        # agrees again a few windows on. A place the clock vouched for that moves off it still fails)
                        off_before = (self.clock_place(name, lt) is not None
                                      and not self.on_clock(name, lt, lp)
                                      and self.clock_place(name, t) is not None)
                        if allowed:
                            self.notes.append(f"{t:.2f} s: allowed {'start where the game opened it' if landed else 'restart'}: {msg}")
                        elif on_clock:
                            self.notes.append(f"{t:.2f} s: where the file's own clock says it is, played on since its "
                                              f"open: the place before was the fit's, not the file's: {msg}")
                        elif off_before:
                            self.notes.append(f"{t:.2f} s: neither place is where the file's own clock says it is "
                                              f"(a pass that sounds alike): the fit's, not the file's: {msg}")
                        else:
                            self.fail(what, t, msg, ref, lp)
                        segs[name].append([(t, pos)])
                    else:
                        segs.setdefault(name, []).append([(t, pos)])
                else:
                    segs.setdefault(name, []).append([(t, pos)])
                last[name] = (t, pos)
            # unexplained / gap
            heard = self.candidates(t, t + c["win"])
            # (a window across a track change holds the end of one and the start of the other, each too short)
            changing = any(-1.2 <= self.log.t(o["frame"]) - t <= c["win"] + 0.2 for o in self.log.opens)
            # (as is one where what the log says is heard changes: a stream coming up from silence, or going; the
            # same second of slack either side as the files searched for: candidates())
            changing = changing or any(-1.0 <= self.log.t(f) - t <= c["win"] + 1.0 for f, _h in self.log.heard)
            # (and only what the log says is heard in the window itself is missed in it: after a battle theme's stop
            # the GameCube's own win jingle plays in a folder with no jingle, "heard: none", and the slack's names
            # beside it are no music the window should have)
            if not self.heard_at(t, t + c["win"]):
                heard = []
            # (a stream playing the game's own music (no file of any soundtrack for its track: a jingle the folder
            # lacks) is music no reference explains: the files' place and copies are still judged, not the rest)
            if any(self.log.t(a) - 0.5 <= t + c["win"] and (b is None or self.log.t(b) + 0.5 >= t)
                   for a, b, _ch in self.log.game_own):
                heard = []
            # (nor one where a PM64 song plays on past its render: past_render)
            if any(self.past_render(n, last, t) for n in heard):
                changing = True
            # (nor one across a heard file's loop seam: the window is matched against the file as it lies, which
            # goes on past its loop end into its tail where the game went back to its loop start; the seam itself
            # is judged on its own, check_seam)
            for n in heard:
                rf = self.refs.get(n)
                if n in last and rf is not None and rf.loops:
                    lt, lp = last[n]
                    p = lp + (t - lt) * RATE
                    if p - 0.1 * RATE < rf.loop_end <= p + (c["win"] + 0.1) * RATE:
                        changing = True
            # (nor one across a switch from one stem of a file to another at the same place: the remake's town
            # switching to its harbour stem as the harbour loads, at once. The windows either side hold the one and
            # the other, each going on from the same place; the window across holds half of each, matching neither)
            if heard and not w["found"]:
                for kb in (1, 2):
                    for ka in (1, 2):
                        for na, pa, *_ in self.placed_at(wi - kb):
                            for nb, pb, *_ in self.placed_at(wi + ka):
                                if na != nb and re.sub(r" \[stem \d+\]$", "", na) == \
                                        re.sub(r" \[stem \d+\]$", "", nb) and \
                                        abs(pb - pa - (kb + ka) * hop) < 0.05 * RATE:
                                    changing = True
            if changing:
                heard = []
            if heard and w["level"] > -50 and w["found"] and w["explained"] < c["explain_db"] \
                    and not self.spec.get("other_sounds"):
                self.borderline("unexplained", t, f"the matched files explain {w['explained']:.1f} dB of the mix "
                                f"({', '.join(f[0] for f in w['found'])})", self.refs[w["found"][0][0]],
                                w["found"][0][1])
            if heard and not w["found"] and w["level"] > -45 and not self.spec.get("other_sounds"):
                self.fail("unexplained", t, f"the log says {', '.join(sorted(heard))} is heard but the mix matches "
                          f"none of it (level {w['level']:.1f} dBFS)")
            if heard and w["level"] < c["gap_db"]:
                # (only what the log says is heard all through the window: no slack, a stream just stopped is not)
                strict = self.heard_at(t, t + c["win"])
                for n in [k for k in heard if any(k == h or k.startswith(h) or h.startswith(k) for h in strict)]:
                    ref = self.ref_for(n)
                    if ref is not None and n in last:
                        lt, lp = last[n]
                        p = lp + (t - lt) * RATE
                        if ref.loops and p >= ref.loop_end:
                            p = ref.loop_start + (p - ref.loop_end) % (ref.loop_end - ref.loop_start)
                        if rms_dbfs(ref.at(p, int(c["win"] * RATE))) > c["gap_ref_db"]:
                            self.fail("gap", t, f"silence ({w['level']:.1f} dBFS) where {n} plays "
                                      f"({rms_dbfs(ref.at(p, int(c['win'] * RATE))):.1f} dBFS at {p / RATE:.2f} s)",
                                      ref, p)
                            break
        self.segs = segs
        # resume (spec "resume_s": rows where a track left for a moment must come back where it was, as the Journal
        # map's music does the room's): a file heard again from its top within that many seconds of its last window
        # there. The game asks for it (no jump or restart above sees it), so this is the row's own claim
        within = self.spec.get("resume_s")
        for name, runs in segs.items() if within else ():
            ref = self.refs[name]
            for a, b in zip(runs, runs[1:]):
                gap = b[0][0] - a[-1][0]
                if 0 < gap <= within and song_place(ref, b[0][1]) < 2.5 * RATE and \
                        song_place(ref, a[-1][1]) > 5 * RATE:
                    self.fail("restart", b[0][0], f"{name}: from its top again {gap:.1f} s after it was last heard "
                              f"at {a[-1][1] / RATE:.2f} s of the file", ref, b[0][1])
        # drift: each continuous run's place against the mix's clock
        for name, runs in segs.items():
            ref = self.refs[name]
            for r in runs:
                if len(r) < 20:
                    continue
                ts = np.array([x[0] for x in r])
                ps = np.array([x[1] for x in r], dtype=float)
                if ref.loops:  # unwrap seams
                    # (by the time between the two windows: a run goes on across windows nothing was placed in, a
                    # field track playing on silent under a fight, and the file can go round its loop more than once
                    # there. Unwrapped one loop at a time, a fight of 40 s over a 17.5 s loop read as a drift of
                    # exactly one loop: roomchg_trip_own's BGM_STG1_HEI1.wav, -17500 ms)
                    L = ref.loop_end - ref.loop_start
                    for i in range(1, len(ps)):
                        k = round((ps[i] - ps[i - 1] - (ts[i] - ts[i - 1]) * RATE) / L)
                        if k:
                            ps[i:] -= k * L
                slope = np.polyfit(ts, ps / RATE, 1)[0]
                ppm = (slope - 1) * 1e6
                ms = (ps[-1] - ps[0]) / RATE * 1000 - (ts[-1] - ts[0]) * 1000
                if abs(ppm) > c["drift_ppm"] or abs(ms) > c["drift_ms"]:
                    self.fail("drift", float(ts[-1]), f"{name}: {ppm:+.0f} ppm, {ms:+.1f} ms over "
                              f"{ts[-1] - ts[0]:.0f} s")
        # (the log's clock counts from the file's start: a file opened near its loop, or handed over, carries a
        # fixed offset; a drift is that offset moving between one clock line of a file and the next)
        first = {}
        for f, name, ms in self.log.clock:
            if name not in first or any(o["name"] == name and first[name][0] < o["frame"] <= f for o in self.log.opens) \
                    or any(n == name and first[name][0] < rf <= f for rf, n in self.log.resumes):
                first[name] = (f, ms)
                continue
            d = ms - first[name][1]
            if abs(d) > c["log_drift_ms"]:
                self.fail("drift", self.log.t(f), f"the log's clock: {name} moved {d:+.1f} ms against the game "
                          f"since frame {first[name][0]}")
                first[name] = (f, ms)
        for f, what in self.log.twice:
            self.fail("twice", self.log.t(f), f"the log: TWICE: {what}")

    def past_render(self, name, last, t):
        """whether a PM64 song, by its place in the last window it was placed in, plays on past its render's end at
        t: no reference there (the render is $TTYD_PM64_LOUDNESS seconds of the song read straight through, and
        after its last endless-loop jump in it the song's next pass is not in it: Bowser's Theme, held 150 s by the
        tour's tracks that all play it, matched nothing past the render's end better than 0.6). Not judged there,
        and noted"""
        ref = self.refs.get(name)
        if ref is None or ref.meta.get("loop_jumps") is None or name not in last:
            return False
        lt, lp = last[name]
        if any(o["name"] == name and lt < self.log.t(o["frame"]) <= t + self.c["win"] for o in self.log.opens):
            return False  # (opened again since: from its top)
        if lp + (t - lt + self.c["win"]) * RATE <= len(ref.pcm):
            return False
        if name not in self.past_noted:
            self.past_noted.add(name)
            self.notes.append(f"{t:.2f} s: {name} plays on past its render ({len(ref.pcm) / RATE:.0f} s): not judged "
                              f"from here")
        return True

    def open_landing(self, name, t, pos):
        """whether pos (the window at t) is where an open of the file the log has just before put it: its start
        place (its top, or the frame the log's near-loop line gives) played on to t. A stem lands with its file"""
        name = re.sub(r" \[stem \d+\]$", "", name)
        for o in self.log.opens:
            if o["name"] != name:
                continue
            to = self.log.t(o["frame"])
            # (up to 10 s after it: the place the open gives, played on, is the file playing on from its open, and
            # the places before it the misfits. A PM64 song whose first bars come back later fit there through the
            # crossfade: tour_pm64_2's Forever Forest at 7.16 s for 3 s from its open, its true place then a
            # "jump", and Lava Piranha Battle at 118 s, then a "restart" at 1.67 s, 1.73 s after its open)
            if not -1.5 <= t - to <= 10.0 or any(p["name"] == name and to < self.log.t(p["frame"]) <= t
                                                for p in self.log.opens):
                continue
            start = 0.0
            nr = next((x for x in self.log.near if x["name"] == name and 0 <= o["frame"] - x["frame"] <= 600), None)
            if nr is not None:
                start = nr["at"] * RATE / max(o.get("rate") or RATE, 1)
            # (the file starts a few frames after its open: within a tenth of a second)
            if -0.12 * RATE <= pos - (start + (t - to) * RATE) <= 0.02 * RATE:
                return True
        return False

    def on_clock(self, name, t, pos):
        """whether a PM64 song's place pos (window t) is where its log's clock puts it: the seconds of it played by
        the last clock line before t (a render is the song read straight through, so the same count), plus the time
        since, with no open of it in between. A song whose passes sound alike fits an earlier pass for a few windows
        after it comes back up from under a fight (roomchg_trip_pm64's Pleasant Path at 7-9 s, then at its true
        100 s): the place that agrees with the clock is the song's, and the move to it no jump"""
        ref = self.refs.get(name)
        want = self.clock_place(name, t)
        if want is None:
            return False
        return abs(song_place(ref, pos + self.c["win"] / 2 * RATE) - song_place(ref, want)) < 0.15 * RATE

    def clock_place(self, name, t):
        """where a PM64 song's log clock puts it in the middle of window t (frames of its render), or None: no clock
        line for it since its last open (on_clock)"""
        ref = self.refs.get(name)
        if ref is None or not ref.meta.get("loop_jumps"):
            return None
        line = None
        for f, n, sec in self.log.clock_at:
            if n == name and self.log.t(f) <= t + self.c["win"] / 2:
                line = (f, sec)
        if line is None or any(o["name"] == name and line[0] < o["frame"] for o in self.log.opens
                               if self.log.t(o["frame"]) <= t):
            return None
        return (line[1] + (t + self.c["win"] / 2 - self.log.t(line[0]))) * RATE

    def placed_at(self, i):
        """the files placed in window i (none past the end or in a window too quiet to place them)"""
        if not 0 <= i < len(self.windows):
            return []
        w = self.windows[i]
        return w["found"] if w["level"] >= self.c["judge_db"] else []

    def goes_on(self, i, name, pos):
        """whether file name, at pos in window i, is found going on from there in window i+1 or i+2"""
        ref = self.refs[name]
        hop = self.c["hop"] * RATE
        base = re.sub(r" \[stem \d+\]$", "", name)
        for k in (1, 2):
            if not 0 <= i + k < len(self.windows):
                continue
            te = self.windows[i + k]["t"] + self.c["win"]
            if not any(h == base or base.startswith(h) for h in self.heard_at(te - 0.02, te)):
                continue  # (a window the file stops in: a fit there beside the next track confirms nothing)
            for n, p, _c, _g in self.placed_at(i + k):
                if n != name:
                    continue
                d = song_place(ref, p) - song_place(ref, pos + k * hop)
                if ref.loops:
                    L = ref.loop_end - ref.loop_start
                    d -= round(d / L) * L
                if abs(d) / RATE * 1000 <= self.c["cont_ms"]:
                    return True
        return False

    def check_seam(self, ref, t, lp, lt, pos):
        """a seam between the windows at lt (place lp) and t (place pos): where it is, whether it breaks or clicks"""
        c = self.c
        if t - lt > c["win"] + 2 * c["hop"]:
            # (windows the file wasn't placed in between: played on silent under a fight, its seam was never heard.
            # Judged there, the fight's music read as a seam landing 2 ms off: roomchg_trip_remake's Plain_S1)
            return
        # the seam's time in the mix: where the place crossed the loop end
        ts = lt + (ref.loop_end - lp) / RATE
        if any(o["name"] == file_of(ref.name) and lt - 0.5 <= self.log.t(o["frame"]) <= t + 0.1
               for o in self.log.opens):
            # (the file opened again between the two windows: a start from its top, not a seam. A PM64 song whose
            # loop starts at its first frame, reopened by the tour while its last play was held, read as a seam
            # landing on its loop start with the track before still under it: aoracle_tour_pm64_1's Dry Dry Ruins,
            # its open at frame 11481 = 191.35 s, the "seam" at 191.63 s)
            return
        i0 = int(ts * RATE) - int(0.25 * RATE)
        n = int(0.5 * RATE)
        if i0 < 0 or i0 + n > len(self.mix):
            return
        p0 = lp + (i0 / RATE - lt) * RATE
        ideal = ref.at(p0, n)
        y = self.mix[i0:i0 + n]
        if ref.meta.get("loop_jumps") and ref.loops:
            # a PM64 song: its jump lands on a tick, and where a tick falls against the frames differs pass by pass
            # (the render's loops are 698080 and 698240 frames by turns): the seam heard is one of the render's own
            # jumps, read straight through, or the loop start spliced on; the one the mix is closest to
            k = RATE / 32000.0
            cands = [ideal, ref.at(p0, n, seq_jump=False)]
            for j in ref.meta["loop_jumps"][1:]:
                q = int(round(p0 + j * k - ref.loop_end))
                if 0 <= q and q + n <= len(ref.pcm):
                    cands.append(ref.pcm[q:q + n])

            def resid(xc):
                lb = best_lag(y[:n // 2 - 240], xc[:n // 2 - 240], 48)
                return float(np.mean(ls_gain(y, [np.roll(xc, lb, axis=0)])[1] ** 2))
            ideal = min(cands, key=resid)
        # fine alignment of the halves before and after the seam (where it lands)
        half = n // 2
        lag_b = best_lag(y[:half - 240], ideal[:half - 240], 48)
        lag_a = best_lag(y[half + 240:], ideal[half + 240:], 96)
        land_ms = (lag_a - lag_b) / RATE * 1000
        if abs(land_ms) > c["seam_pos_ms"]:
            self.fail("seam", ts, f"{ref.name}: the loop lands {land_ms:+.2f} ms off its loop start "
                      f"({ref.loop_start / RATE:.3f} s) in the mix", ref, p0 + 0.25 * RATE)
            return
        x = np.roll(ideal, lag_b, axis=0)
        # (a remake file's stems loop with it, at the same places: fitted with it, or each one's own seam is left in
        # the other's residual. tour_remake_1's dungeon track read a "click" -4.2 dB at 115.38 s that was its
        # B stem's seam under it, the residual a stem's music 31 dB down, flipping with the stem's own splice)
        sibs = []
        base = re.sub(r" \[stem \d+\]$", "", ref.name)
        for sn in [base] + [f"{base} [stem {i}]" for i in range(len(self.stems_of(base)))]:
            if sn == ref.name:
                continue
            sr = self.ref_for(sn)
            if sr is not None and sr.loops and abs(sr.loop_end - ref.loop_end) < 0.002 * RATE:
                sibs.append(np.roll(sr.at(p0, n), lag_b, axis=0))
        g, r = ls_gain(y, [x] + sibs)
        if sibs:
            x = x * float(g[0]) + sum(float(gi) * si for gi, si in zip(g[1:], sibs))
            g = np.array([1.0])
        snr = db(float(np.mean(y ** 2)) / max(float(np.mean(r ** 2)), 1e-9))
        r_seam = r[half - 1200:half + 1200]
        snr_seam = db(float(np.mean(y[half - 1200:half + 1200] ** 2)) / max(float(np.mean(r_seam ** 2)), 1e-9))
        # the click: the unexplained high frequencies at the seam (2.5 ms frames) against the music's own there (a
        # codec's restart after its seek leaves a trace 30 dB under the music: inaudible, not a click)
        # Frame by frame, against the ideal splice's own highs in the same frame: a loop start that opens on a hit
        # (btl_boss_stg3's highs go up 30 dB from one 2.5 ms frame to the next) raises the residual with the music,
        # and measured against medians taken across both sides of the seam that step read as a click although the
        # residual stayed 13-17 dB under the music in every frame. A click is energy the music doesn't have: the
        # residual's share of the music's highs going up at the seam.
        env = hp_env(r, 120)
        env_x = hp_env(x, 120) * float(g[0]) ** 2
        k = half // 120
        if len(env) <= k + 4:
            click, excess = -99.0, 0.0
        else:
            floor_x = max(float(np.median(env_x[max(0, k - 80):k + 80])) * 0.1, 1e-9)  # (a near-silent frame)
            share = env / np.maximum(env_x, floor_x)
            # (the frames that hold the splice, one either side: a splice's click is there. Wider, the two Opus
            # decoders' difference at a transient 7-15 ms before the seam (tour_remake_battles_dou's BGM_STG5_DOU1,
            # 52 dB down, 4 dB under the quiet loop end's own highs and 38 dB under the downbeat after it, as at the
            # music's other hits away from any seam) read as a click)
            peak = float(share[max(0, k - 1):k + 2].max())
            click = db(peak)
            # (and the share must stand out of its own level around: two resamplers' band edges leave a steady
            # residual of highs all along a 22050 Hz file, at the seam as anywhere, and that is no click)
            # (against each side's own level, the louder: a click stands out of both. A file opened near its loop
            # carries the codec's seek trace up to its seam and none after (the decode from its loop start is
            # the file's own): tour_remake_battles_dou's BGM_STG5_DOU1, the trace 52 dB down all along before the
            # seam over a quiet loop end, -94 dB after, read -6.1 dB "click" against the two sides' pooled median)
            pre, post = share[max(0, k - 80):k - 4], share[k + 4:k + 80]
            sides = [float(np.median(x)) for x in (pre, post) if len(x)]
            excess = db(peak / max(max(sides), 1e-9)) if sides else 99.0
        if excess < c["click_excess_db"]:
            click = min(click, c["click_db"] - 6.01)
        ok = True
        if getattr(ref, "tail_missing", 0):
            # (the reference lacks the file's last frames, silence in their place (audio_refs.Ref): its splice is no
            # ideal to hold the mix to, so the seam is placed and counted, not judged)
            self.seams_heard.append(dict(name=ref.name, t=round(ts, 3), land_ms=round(land_ms, 2),
                                         snr=round(snr_seam, 1), click_db=round(click, 1), ok=True,
                                         unjudged="the reference's decode ends before the loop end"))
            return
        if snr_seam < c["seam_resid_db"] and snr_seam < snr - c["seam_resid_drop"]:
            self.fail("seam", ts, f"{ref.name}: the mix around the seam is not the ideal splice (SNR {snr_seam:.1f} dB "
                      f"at the seam, {snr:.1f} dB around)", ref, p0 + 0.25 * RATE)
            ok = False
        if click > c["click_db"]:
            self.fail("seam", ts, f"{ref.name}: a click at the seam (unexplained high frequencies {click:+.1f} dB "
                      f"against the music's own)", ref, p0 + 0.25 * RATE)
            ok = False
        elif ok and click > c["click_db"] - 6:
            self.borderline("seam", ts, f"{ref.name}: seam transient {click:.1f} dB", ref, p0 + 0.25 * RATE)
        self.seams_heard.append(dict(name=ref.name, t=round(ts, 3), land_ms=round(land_ms, 2), snr=round(snr_seam, 1),
                                     click_db=round(click, 1), ok=ok))

    def check_loop_meta(self):
        """the loop the port plays (the log's) against the file's own metadata"""
        for o in self.log.opens:
            ref = self.ref_for(o["name"])
            if ref is None or o.get("song") is not None:
                continue
            meta = getattr(ref, "meta_main", None) or ref.meta
            if o.get("loop") and meta.get("loops"):
                ls, le = o["loop"]
                if (ls, le) != (meta["loop_start"], meta["loop_end"]) and o.get("rate") == ref.rate:
                    self.fail("seam", self.log.t(o["frame"]), f"{o['name']}: the port loops {ls}-{le}, the file's "
                              f"{meta['format']} says {meta['loop_start']}-{meta['loop_end']}")
            elif o.get("loops") and not o.get("loop") and meta.get("loops") and "loops whole" in o.get("what", ""):
                self.fail("seam", self.log.t(o["frame"]), f"{o['name']}: the port loops it whole, the file's "
                          f"{meta['format']} loops {meta['loop_start']}-{meta['loop_end']}")
            elif o.get("loop") and not meta.get("loops") and meta.get("format", "").startswith(("BRSTM", "BCSTM",
                                                                                               "BFSTM")):
                self.fail("seam", self.log.t(o["frame"]), f"{o['name']}: the port loops {o['loop']}, the file's "
                          f"{meta['format']} has no loop")

    def check_stems(self):
        """the remake's stems: each family member's gain against the file's (multi-regression per window)"""
        table = remake_stem_table()
        if not table:
            return
        import remake_music_check as R
        for name, runs in getattr(self, "segs", {}).items():
            ref = self.refs[name]
            if ref is None or not ref.open or not ref.open.get("file", "").lower().endswith(".opus"):
                continue
            path = ref.open["file"]
            base = AR._remake_stream_name(path)
            m = re.match(r"(.+)_([A-Z])$", base)
            if not m:
                continue
            fam = sorted(p for p in os.listdir(os.path.dirname(path))
                         if re.match(re.escape(m.group(1)) + r"_[A-Z](_opus(_f)?)?\.opus$", p, re.I))
            want = set(table.get(R.name_key(base), ""))
            members = {}
            for f in fam:
                b = AR._remake_stream_name(f)
                letter = b[-1]
                if b == base:
                    continue
                try:
                    r = AR.resolve(os.path.join(os.path.dirname(path), f))
                except (ValueError, OSError):
                    r = None
                if r is not None and abs(r.loop_end - ref.loop_end) < 2:
                    members[letter] = r
            if not members:
                continue
            gains = {k: [] for k in members}
            for run in runs:
                for t, pos in run[1:-1]:
                    i0, n = int(t * RATE), int(self.c["win"] * RATE)
                    y = self.mix[i0:i0 + n]
                    xs = [ref.at(pos, n)] + [members[k].at(pos, n) for k in members]
                    g, _ = ls_gain(y, xs)
                    if abs(g[0]) < 1e-3:
                        continue
                    for j, k in enumerate(members):
                        e_k = float(np.mean(xs[j + 1] ** 2))
                        if e_k > (10 ** (-50 / 10)) * 32768 ** 2:
                            gains[k].append(g[j + 1] / g[0])
            for k, gs in gains.items():
                if len(gs) < 3:
                    continue
                med = float(np.median(gs))
                t0 = runs[0][0][0]
                if k in want and med < self.c["stem_present"]:
                    self.fail("stems", t0, f"{name}: stem {k} missing (its gain {med:.2f} of the file's; the tables "
                              f"play it with {''.join(sorted(want))})", ref, runs[0][0][1])
                elif k not in want and med > self.c["stem_absent"]:
                    self.fail("stems", t0, f"{name}: stem {k} heard ({med:.2f} of the file's) though the tables don't "
                              f"play it", ref, runs[0][0][1])
                self.stems.append(dict(name=name, stem=k, expected=k in want, gain=round(med, 3)))

    def check_loudness(self):
        """each track's level in the mix (LUFS over its runs) against the anchor (the GameCube level)"""
        c = self.c
        tracks = {}
        for tr in self.log.tracks:
            tracks.setdefault(tr["name"], tr["track"])
        diffs = []
        for name, runs in getattr(self, "segs", {}).items():
            span = [(r[0][0], r[-1][0] + c["win"]) for r in runs if len(r) >= 4]
            if not span:
                continue
            x = np.concatenate([self.mix[int(a * RATE):int(b * RATE)] for a, b in span])
            L = lufs(x)
            track = tracks.get(name)
            self.levels.append(dict(name=name, track=track, lufs=None if L is None else round(L, 1),
                                    seconds=round(len(x) / RATE, 1)))
            want = self.spec.get("lufs", {}).get(name) or self.spec.get("lufs", {}).get(track or "")
            # (a level the row states is a check; the GameCube anchor's is a finding reported as a warning, not a
            # fail: the other soundtracks sit 3-6 LU over the GameCube's, and leveling them is a judgment call)
            stated = want is not None
            if want is None and track and track in self.anchor and not track.startswith("BGM_FF_") \
                    and self.anchor[track] > -32:
                want = self.anchor[track]  # (jingles and near-silent tracks: their holds are mostly tail, no anchor)
            if want is None or L is None:
                continue
            d = L - want
            if not stated:
                diffs.append(d)
            self.levels[-1]["anchor"] = want
            if abs(d) > c["lufs_tol"]:
                msg = f"{name} ({track}): {L:.1f} LUFS, {d:+.1f} LU from the {'row' if stated else 'anchor'} {want:.1f}"
                if stated:
                    self.fail("loudness", span[0][0], msg)
                else:
                    self.warn.append(dict(kind="loudness", t=round(span[0][0], 3), msg=msg))
            elif abs(d) > c["lufs_tol"] * c["borderline"]:
                self.borderline("loudness", span[0][0], f"{name} ({track}): {d:+.1f} LU from the anchor")
        if len(diffs) >= 5 and abs(float(np.median(diffs))) > c["lufs_median_tol"]:
            self.warn.append(dict(kind="loudness", t=0.0, msg=f"the tracks' median is {float(np.median(diffs)):+.1f} "
                                  f"LU from the anchor ({len(diffs)} tracks)"))

    def check_ducks(self):
        """each duck event: the playing file's gain brought to the rule's volume (and back)"""
        c = self.c
        for f, kinds in self.log.ducks:
            t = self.log.t(f)
            for name, runs in getattr(self, "segs", {}).items():
                ref = self.refs[name]
                base = AR._remake_stream_name(ref.open["file"]) if ref and ref.open and ref.open.get("file") else ""
                rule = self.log.duck_rules.get(base)
                if rule is None or not (kinds & (1 << rule["kind"])):
                    continue
                run = next((r for r in runs if r[0][0] <= t <= r[-1][0] + c["win"]), None)
                if run is None:
                    continue
                t0, p0 = min(run, key=lambda x: abs(x[0] - t))
                before = self.block_gain(ref, t0, p0, t - 0.6, t - 0.1)
                during = self.block_gain(ref, t0, p0, t + rule["fade"] / 1000 + 0.1, t + rule["fade"] / 1000 + 0.6)
                if before is None or during is None or before <= 0:
                    continue
                got = 20 * math.log10(max(during / before, 1e-4))
                want = 20 * math.log10(max(rule["vol"], 1e-4))
                if abs(got - want) > c["duck_tol_db"]:
                    self.fail("duck", t, f"{name}: ducked {got:+.1f} dB, the rule says {want:+.1f} dB "
                              f"(kind {rule['kind']})", ref, p0 + (t - t0) * RATE)
                self.duck_seen.append(dict(name=name, t=round(t, 2), got_db=round(got, 1), want_db=round(want, 1)))

    def block_gain(self, ref, t0, p0, a, b):
        i0, i1 = int(a * RATE), int(b * RATE)
        if i0 < 0 or i1 > len(self.mix) or i1 <= i0:
            return None
        x = ref.at(p0 + (a - t0) * RATE, i1 - i0)
        if float(np.mean(x ** 2)) < 1e3:
            return None
        g, _ = ls_gain(self.mix[i0:i1], [x])
        return abs(float(g[0]))

    def check_clip(self):
        a, rate = clip_mask(self.mix)
        if not a.any():
            return
        d = np.diff(np.concatenate([[0], a.astype(int), [0]]))
        starts, ends = np.where(d == 1)[0], np.where(d == -1)[0]
        runs = [(s, e) for s, e in zip(starts, ends) if e - s >= 3]
        if len(runs) > self.c["clip_runs"]:
            self.fail("clip", runs[0][0] / rate, f"{len(runs)} runs of clipped samples (first at "
                      f"{runs[0][0] / rate:.2f} s, {int(a.sum())} samples)")

    def check_tracks(self):
        """the row's expectations: game track -> file (regex), and the files heard where the log says"""
        for e in self.spec.get("expect", []):
            hits = [tr for tr in self.log.tracks if re.search(e["track"], tr["track"])]
            if not hits:
                self.fail("track", 0.0, f"{e['track']}: never started")
                continue
            for tr in hits:
                op = next((o for o in self.log.opens if o["name"] == tr["name"]), None)
                f = (op or {}).get("file") or tr["name"]
                if "file" in e and not re.search(e["file"], f, re.I):
                    self.fail("track", self.log.t(tr["frame"]), f"{tr['track']}: {f}, not /{e['file']}/")
        # every started file must be what the mix plays in its first seconds
        for tr in self.log.tracks:
            t = self.log.t(tr["frame"])
            # (from its open on: a window holding a file's start places it before its first frame, and a jingle of
            # two seconds is over before the second second's window: BGM_FF_GET_ITEM1's remake file)
            ws = [w for w in self.windows if t - 0.5 <= w["t"] <= t + 4.0]
            if not ws or self.ref_for(tr["name"]) is None:
                continue
            if any(0 < self.log.t(o["frame"]) - t < 4.0 for o in self.log.opens):
                continue  # (another track asked for within its first seconds: the boot's title, a tour's next)
            if not any(any(f[0] == tr["name"] or f[0].startswith(tr["name"] + " [stem ") for f in w["found"])
                       for w in ws) and \
                    all(w["level"] > -45 for w in ws) and not self.spec.get("other_sounds"):
                other = sorted({f[0] for w in ws for f in w["found"]})
                self.fail("track", t, f"{tr['track']} started {tr['name']} but the mix plays "
                          f"{', '.join(other) if other else 'none of the known files'}")

    def heard_until(self, name, t0):
        """the time the log's heard list last holds name in its run from t0 on (the end of the run: the mix's)"""
        end = len(self.mix) / RATE
        on = False
        for f, h in self.log.heard:
            t = self.log.t(f)
            have = name in {re.sub(r" \((stream|gain|on|at)\b.*$", "", x).strip()
                            for x in re.split(r", (?=[A-Za-z])", h)}
            if t < t0 - 0.5:
                continue
            if have:
                on = True
            elif on:
                return t
        return end

    def check_hold(self):
        """the row's hold list: [{"file": regex, "min_s": s, "returns": bool}]. Each file the log opens that matches is
        what the mix plays in every window (loud enough to judge) from 1 s after its open to 1 s before the log stops
        hearing it, for at least min_s; with returns, a file heard just before it is placed again after it (the field's
        music back after a boss fight). The jumps, copies, gaps and seams in that span are the usual checks'"""
        # (the last of the held files' ends: the music after them all, for returns: a boss's low-HP theme follows
        # its first, and the field's comes back after that)
        last_end = 0.0
        for h in self.spec.get("hold", []):
            for o in self.log.opens:
                if re.search(h["file"], o.get("file") or o["name"], re.I):
                    last_end = max(last_end, self.heard_until(o["name"], self.log.t(o["frame"])))
        for h in self.spec.get("hold", []):
            ops = [o for o in self.log.opens if re.search(h["file"], o.get("file") or o["name"], re.I)]
            if not ops:
                self.fail("track", 0.0, f"/{h['file']}/: never opened")
                continue
            for o in ops:
                name, t0 = o["name"], self.log.t(o["frame"])
                t1 = self.heard_until(name, t0)
                if t1 - t0 < h.get("min_s", 0):
                    self.fail("track", t0, f"{name}: heard {t1 - t0:.1f} s, under the {h['min_s']} s the fight lasts")
                miss = [w for w in self.windows if t0 + 1.0 <= w["t"] and w["t"] + self.c["win"] <= t1 - 1.0 and
                        w["level"] >= self.c["judge_db"] and
                        not any(f[0] == name or f[0].startswith(name + " [stem ") for f in w["found"])]
                if miss:
                    w = miss[0]
                    other = sorted({f[0] for f in w["found"]})
                    self.fail("track", w["t"], f"{name}: not what the mix plays at {w['t']:.1f} s ({len(miss)} windows "
                              f"from {t0:.1f} to {t1:.1f} s; there: {', '.join(other) or 'none of the known files'})")
                else:
                    self.notes.append(f"{name}: held from {t0:.1f} to {t1:.1f} s")
                if h.get("returns"):
                    before = {x for x in self.heard_at(t0 - 2.0, t0 - 0.3) if x != name}
                    after = [w for w in self.windows if last_end <= w["t"] and any(f[0] in before for f in w["found"])]
                    if before and not after:
                        self.fail("track", last_end, f"after {name}: {', '.join(sorted(before))} never heard again")

    def check_nostalgic(self):
        """Nostalgic Tunes: while the badge is worn no soundtrack file is heard; taken off, one is again within 2 s"""
        worn_at = next((self.log.t(f) for f, w in self.log.nostalgic if w), None)
        off_at = next((self.log.t(f) for f, w in self.log.nostalgic if not w), None)
        if worn_at is None:
            self.fail("track", 0.0, "Nostalgic Tunes: never worn")
            return
        end = off_at if off_at is not None else len(self.mix) / RATE
        # every soundtrack file the run opened, searched for in the worn stretch whatever the log says is heard
        names = list(dict.fromkeys(o["name"] for o in self.log.opens))
        n = int(self.c["win"] * RATE)
        t = worn_at + 1.0
        while t + self.c["win"] <= end - 0.5:
            wd = mono_dec(self.mix[int(t * RATE):int(t * RATE) + n])
            for name in names:
                ref = self.ref_for(name)
                if ref is None or float(np.sum(wd ** 2)) < 1e3:
                    continue
                k, c = ref.corr.search(wd)
                if c > self.c["match_corr"]:
                    self.fail("track", t, f"Nostalgic Tunes worn, yet {name} is heard (corr {c:.2f} at "
                              f"{k * DEC / RATE:.2f} s of the file)", ref, k * DEC)
                    return
            t += 2.0
        if off_at is not None:
            # (the nostalgic lines carry no frame of their own: the soundtrack's own open after them says when)
            off_f = next(f for f, w in self.log.nostalgic if not w)
            reopen = [o for o in self.log.opens if o["frame"] >= off_f]
            if reopen and reopen[0]["frame"] - off_f < 1200:
                off_at = self.log.t(reopen[0]["frame"])
            back = [w for w in self.windows if off_at <= w["t"] <= off_at + 2.5 and w["found"]]
            if not back:
                self.fail("track", off_at, "Nostalgic Tunes taken off: the soundtrack's file not heard within 2.5 s")

    def check_tone(self):
        """the music as bright and as whole as its file, window by window (a tester report: 'moments of
        muffling ... during the chorus'): where the files are placed, the mix against the same files at their fitted
        gains, band by band (the highs against the mids: a duller window), and how much of the mix that model
        explains (a squashed or bent loud passage leaves a residual the model can't). Per file: its worst windows"""
        c = self.c
        win = int(c["win"] * RATE)
        edges = [(500, 2000), (5000, 10000), (10000, c["tone_hi_hz"])]
        fr = np.fft.rfftfreq(win, 1.0 / RATE)
        bands = [(fr >= a) & (fr < b) for a, b in edges]
        hann = np.hanning(win)[:, None]
        duck_t = [self.log.t(f) for f, _k in self.log.ducks]
        open_t = [self.log.t(o["frame"]) for o in self.log.opens]
        per = {}
        for wi, w in enumerate(self.windows):
            if w["level"] < c["tone_level_db"] or not w["found"]:
                continue
            t = w["t"]
            # (inside an unbroken stretch of the same files: never a track change, a fade, a seam or a duck)
            if not (0 < wi < len(self.windows) - 1):
                continue
            nb = [self.windows[wi - 1], self.windows[wi + 1]]
            names = sorted(f[0] for f in w["found"])
            if any(sorted(f[0] for f in o["found"]) != names for o in nb):
                continue
            # (and at a steady level: a fade, the Think layer's crossfade or a table volume easing in moves the
            # gain across the window, and one gain can't fit it)
            gains = {f[0]: abs(f[3]) for f in w["found"]}
            if any(abs(db(max(abs(f[3]), 1e-6) ** 2 / max(gains[f[0]], 1e-6) ** 2)) > 0.5
                   for o in nb for f in o["found"]):
                continue
            if any(abs(d - t - c["win"] / 2) < 1.5 for d in duck_t) or any(0 <= t - d < 2.0 for d in open_t):
                continue  # (a duck, or a track's first 2 s: the one before still fading out under it)
            near_seam = False
            for f in w["found"]:
                ref = self.refs[f[0]]
                if getattr(ref, "loops", False) and f[1] - 0.25 * RATE < ref.loop_end < f[1] + win + 0.25 * RATE:
                    near_seam = True
            if near_seam:
                continue
            i0 = int(t * RATE)
            y = self.mix[i0:i0 + win]
            xs = [seg(self.refs[f[0]], f[1], win) for f in w["found"]]
            g, r = ls_gain(y, xs)
            # (a file and its stems play locked at one place: placed one by one, a stem sharing the file's music can
            # pull the file 73 frames off, or a loop's length back into its intro, which sounds the same and explains
            # 20 dB less (Rogueport's square, 12-06). Each member's place tried for all of them; the best fit kept)
            fam = {}
            for f in w["found"]:
                fam.setdefault(file_of(f[0]), []).append(f)
            for members in fam.values():
                if len(members) < 2:
                    continue
                for anchor in members:
                    xs2 = [seg(self.refs[f[0]], anchor[1] if f in members else f[1], win) for f in w["found"]]
                    g2, r2 = ls_gain(y, xs2)
                    if float(np.mean(r2 ** 2)) < float(np.mean(r ** 2)):
                        xs, g, r = xs2, g2, r2
            model = sum(gk * x for gk, x in zip(g, xs))
            Y = (np.abs(np.fft.rfft(y * hann, axis=0)) ** 2).sum(1)
            M = (np.abs(np.fft.rfft(model * hann, axis=0)) ** 2).sum(1)
            m_mid = float(M[bands[0]].sum())
            m_hi = float(M[bands[1]].sum() + M[bands[2]].sum())
            m_all = float(M.sum())
            hf = None
            # (the highs judged only where the file has them: 5-16 kHz no more than 40 dB under its whole)
            if m_mid > 0 and m_all > 0 and m_hi > m_all * 1e-4:
                hf = db(float(Y[bands[1]].sum() + Y[bands[2]].sum()) / m_hi) - db(float(Y[bands[0]].sum()) / m_mid)
            snr = db(float(np.mean(y ** 2)) / max(float(np.mean(r ** 2)), 1e-9))
            key = file_of(w["found"][0][0])
            p = per.setdefault(key, dict(windows=0, hf=[], snr=[], level=[]))
            p["windows"] += 1
            p["snr"].append((snr, t, w["level"]))
            if hf is not None:
                p["hf"].append((hf, t, w["level"]))
            p["level"].append(w["level"])
        for key, p in sorted(per.items()):
            row = dict(name=key, windows=p["windows"])
            if p["hf"]:
                worst = min(p["hf"])
                row.update(hf_worst_db=round(worst[0], 2), hf_worst_t=round(worst[1], 2),
                           hf_median_db=round(float(np.median([h[0] for h in p["hf"]])), 2))
                if worst[0] < -c["tone_hf_db"]:
                    self.fail("muffle", worst[1], f"{key}: its highs (5-{c['tone_hi_hz'] // 1000} kHz) {worst[0]:+.1f} dB against its mids "
                              f"at {worst[1]:.2f} s ({worst[2]:.1f} dBFS)", self.refs.get(key))
                elif worst[0] < -c["tone_hf_db"] * c["borderline"]:
                    self.borderline("muffle", worst[1], f"{key}: highs {worst[0]:+.1f} dB")
            if p["snr"]:
                worst = min(p["snr"])
                top = max(x[2] for x in p["snr"])
                loud = [s for s in p["snr"] if s[2] >= top - 6.0]
                row.update(snr_worst_db=round(worst[0], 1), snr_worst_t=round(worst[1], 2),
                           snr_median_db=round(float(np.median([s[0] for s in p["snr"]])), 1),
                           snr_loud_median_db=round(float(np.median([s[0] for s in loud])), 1),
                           level_max_dbfs=round(top, 1))
                if worst[0] < c["tone_snr_db"]:
                    self.fail("squash", worst[1], f"{key}: its file explains only {worst[0]:.1f} dB of the mix at "
                              f"{worst[1]:.2f} s ({worst[2]:.1f} dBFS): the music there isn't its file's",
                              self.refs.get(key))
            self.tone.append(row)

    def run(self):
        self.seams_heard, self.stems, self.levels, self.duck_seen = [], [], [], []
        self.tone = []
        self.run_windows()
        self.check_windows()
        self.check_loop_meta()
        self.check_stems()
        self.check_loudness()
        self.check_ducks()
        self.check_clip()
        self.check_tracks()
        self.check_hold()
        if self.spec.get("tone"):
            self.check_tone()
        if self.spec.get("nostalgic"):
            self.check_nostalgic()
        want_seams = self.spec.get("seams_min")
        if want_seams is not None and sum(1 for s in self.seams_heard if s["ok"]) < want_seams:
            self.fail("seam", 0.0, f"{len(self.seams_heard)} seams heard ({sum(1 for s in self.seams_heard if s['ok'])}"
                      f" right), {want_seams} wanted")


def best_lag(y, x, span):
    a, b = mono_dec(y, 1), mono_dec(x, 1)
    best, bl = None, 0
    for lag in range(-span, span + 1):
        if lag >= 0:
            c = float(np.dot(a[lag:], b[:len(b) - lag]))
        else:
            c = float(np.dot(a[:lag], b[-lag:]))
        if best is None or c > best:
            best, bl = c, lag
    return bl


def remake_stem_table():
    p = os.path.join(AR.TREE, "port", "src", "common", "remake_music_stems.inc")
    if not os.path.isfile(p):
        return {}
    return dict(re.findall(r'\{"(#h[0-9a-f]{16})", "([A-Z]*)"\}', open(p, encoding="utf-8").read()))


# ================================================================ sound effects


def onsets(mix, hop=240, n=1024):
    """spectral-flux onsets of the mix: (times s, strengths)"""
    m = mix.mean(1)
    frames = (len(m) - n) // hop
    if frames <= 0:
        return np.array([]), np.array([]), np.array([])
    idx = np.arange(n)[None, :] + hop * np.arange(frames)[:, None]
    S = np.abs(np.fft.rfft(m[idx] * np.hanning(n), axis=1))
    flux = np.maximum(np.diff(np.log1p(S), axis=0), 0).sum(1)
    flux = np.concatenate([[0], flux])
    med = np.convolve(flux, np.ones(41) / 41, mode="same")
    peaks = np.where((flux > med * 3 + np.percentile(flux, 50)) & (flux >= np.roll(flux, 1)) &
                     (flux >= np.roll(flux, -1)))[0]
    level = np.sqrt((m[idx] ** 2).mean(1))
    return (peaks * hop + n / 2) / RATE, flux[peaks], level


def remake_waves(log, run):
    """the remake effects' own waves the run dumped ($TTYD_REMAKE_SFX_DUMP: <run>/<key>.wav), by effect name (the
    log's "[remake sfx] NAME -> #key" lines): {name: mono 48 kHz}"""
    keys, out = {}, {}
    for line in log.text.splitlines():
        m = re.match(r"\[remake sfx\] (\S+) -> (#h[0-9a-f]{16})", line)
        if m:
            keys.setdefault(m.group(1), m.group(2))
    for name, k in keys.items():
        p = os.path.join(run, f"{k}.wav")
        if not os.path.isfile(p):
            continue
        try:
            w = wave.open(p)
            x = np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").reshape(-1, 2).astype(np.float64)
            out[name] = AR.resample(x, w.getframerate()).mean(1)
        except (OSError, EOFError, wave.Error):
            pass
    return out


def spm_waves(log, run):
    """Super Paper Mario's sounds as the run's mixer made them ($TTYD_SPM_SFX_DUMP: <run>/spm_<label>#<n>.wav, the
    first 0.75 s of the label's play n (from 0, as the log's lines count them), its own part of the mix with its
    volumes, pitch and pan): {"label#n": mono 48 kHz}. A sound at half pitch (SFX_BS_DMN_APPEAR1 rises over 100 ms)
    under the tail of the one before it leaves no onset, the disc's wave as stored is not what plays, and a
    sequence's random notes differ each play: each play's own render is what is looked for"""
    out = {}
    names = {e["name"] for e in log.sfx}
    for p in glob.glob(os.path.join(run, "spm_SFX_*#*.wav")) + glob.glob(os.path.join(run, "spm_SE*#*.wav")):
        name = os.path.basename(p)[4:-4]
        if name.rsplit("#", 1)[0] not in names:
            continue
        try:
            w = wave.open(p)
            x = np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").reshape(-1, 2).astype(np.float64)
            out[name] = AR.resample(x, w.getframerate()).mean(1)
        except (OSError, EOFError, wave.Error):
            pass
    return out


def _best_place(y, x):
    """(index, corr) of x's best place in y (normalised cross-correlation)"""
    if len(y) < len(x) or np.sum(x ** 2) < 1:
        return 0, 0.0
    # (by FFT: direct, the effect rows' joint fits ran past testpass's 30 minutes)
    nf = 1 << int(np.ceil(np.log2(len(y) + len(x))))
    c = np.fft.irfft(np.fft.rfft(y, nf) * np.conj(np.fft.rfft(x, nf)), nf)[:len(y) - len(x) + 1]
    cs = np.concatenate([[0], np.cumsum(y ** 2)])
    en = cs[len(x):] - cs[:-len(x)]
    nc = c / np.sqrt(np.maximum(en, 1e-9) * np.sum(x ** 2))
    k = int(np.argmax(nc))
    return k, float(nc[k])


def wave_body(x):
    """where the wave x's body starts (samples): its first 10 ms within 20 dB of its loudest 10 ms. 0 for an effect
    that starts at once; a swell (Count Bleck's SFX_BS_ZIGEN_HOLE1 rises from -87 dB to -23 dB over 0.75 s, his
    ANKOKU_SHOOT1 from -56 dB over 0.4 s) is looked for from where it is heard, not from its near-silent start"""
    w = int(0.01 * RATE)
    n = len(x) // w
    if n < 2:
        return 0
    e = (x[:n * w].reshape(n, w) ** 2).mean(1)
    k = int(np.argmax(e >= e.max() * 0.01))
    return k * w


def wave_in_mix(mix, x, t, others=()):
    """(corr, level dBFS) of 0.3 s of the wave x from its body (wave_body) at its best place in the mix from t - 80 ms
    to t + 450 ms after that point, once the other effects' waves started near it (others: [(wave, t)]) are fitted
    and taken out: two effects started on one frame (the Koopa's SHELL1 and MOVE1) each match the sum of both only in
    part"""
    o = wave_body(x[:int(0.75 * RATE)])
    x = x[o:o + int(0.3 * RATE)]
    t += o / RATE
    a = max(0, int((t - 1.0) * RATE))
    n = int(2.0 * RATE)
    y = mix[a:a + n].mean(1)
    if len(y) < int(1.5 * RATE) or np.sum(x ** 2) < 1:
        return 0.0, -99.0
    cols = []
    for xo, to in others:
        xo = xo[:int(0.6 * RATE)]
        b0 = int((to - 0.08) * RATE) - a
        b1 = int((to + 0.45) * RATE) - a + len(xo)
        if b1 <= 0 or b0 >= len(y):
            continue
        b0 = max(0, b0)
        k, cc = _best_place(y[b0:min(len(y), b1)], xo)
        col = np.zeros(len(y))
        q = b0 + k
        m = min(len(xo), len(y) - q)
        if m > 0 and cc > 0.1:
            col[q:q + m] = xo[:m]
            cols.append(col)
    if cols:
        A = np.stack(cols, 1)
        g, *_ = np.linalg.lstsq(A, y, rcond=None)
        y = y - A @ g
    b0 = int((t - 0.08) * RATE) - a
    seg = y[max(0, b0):max(0, b0) + int(0.53 * RATE) + len(x)]
    k, cc = _best_place(seg, x)
    z = seg[k:k + len(x)]
    return cc, rms_dbfs(np.stack([z, z], 1))


def check_sfx(mix, log, spec, report):
    c = dict(DEFAULTS)
    c.update({k: v for k, v in spec.items() if k in DEFAULTS})
    ign = re.compile(spec["sfx_ignore"]) if spec.get("sfx_ignore") else None
    plays = {}
    evs = []
    for e in log.sfx:  # (each event its name's play number, before any is left out: the dumps' numbers)
        plays[e["name"]] = plays.get(e["name"], -1) + 1
        evs.append(dict(e, play=plays[e["name"]]))
    evs = [e for e in evs if not (ign and ign.search(e["name"]))]
    evs = [dict(e, t=log.t_retrace(e["retrace"]) + e["delay"] / 1000.0) for e in evs]
    evs = [e for e in evs if 0.05 < e["t"] < len(mix) / RATE - 0.3]
    if not evs:
        return
    ts, st, _ = onsets(mix)
    # the log's clock against the mix's: the median of each event's nearest onset (within 150 ms)
    d = []
    for e in evs:
        if len(ts):
            k = np.argmin(np.abs(ts - e["t"]))
            if abs(ts[k] - e["t"]) < 0.15:
                d.append(ts[k] - e["t"])
    off = float(np.median(d)) if d else 0.0
    lo, hi = c["sfx_window_ms"]
    waves = remake_waves(log, report.get("run", "."))
    waves.update(spm_waves(log, report.get("run", ".")))

    def wave_of(e):  # (a play's own render, else its name's)
        return waves.get(f"{e['name']}#{e['play']}", waves.get(e["name"]))
    missing, doubled, rows = [], [], []
    for i, e in enumerate(evs):
        t = e["t"] + off
        near = ts[(ts >= t + lo / 1000) & (ts <= t + hi / 1000)] if len(ts) else []
        a, b = int((t + lo / 1000) * RATE), int((t + 0.35) * RATE)
        seg = mix[max(0, a):b].mean(1)
        pre = mix[max(0, a - int(0.2 * RATE)):max(0, a)].mean(1)
        rise = rms_dbfs(seg) - rms_dbfs(pre) if len(pre) else 99
        heard = len(near) > 0 or rise > 6
        # (after the onset: the upper quartile of 100 ms levels, so a loop that stops half way reads as the silence
        # it leaves, where one RMS over the window was held up by the loud part before it, and a pulsing loop (the
        # tube's roll) over a room's steady floor reads as its pulses)
        def held(a0, a1):
            w = mix[int((t + a0) * RATE):int((t + a1) * RATE)].mean(1)
            n = int(0.1 * RATE)
            if len(w) < int((a1 - a0) * RATE) - 1:
                return None
            return round(float(np.percentile([rms_dbfs(w[k:k + n]) for k in range(0, len(w) - n + 1, n)], 75)), 1)
        row = dict(name=e["name"], t=round(t, 3), heard=bool(heard), rise_db=round(rise, 1),
                   level_db=round(rms_dbfs(seg), 1), tail_db=held(0.35, 1.0), tail2_db=held(1.0, 2.5),
                   tail3_db=held(2.5, 4.0))
        if not heard and wave_of(e) is not None:
            # (the effect's own wave found in the mix where the log says: heard, though it made no onset. A remake
            # effect 250 ms after another still ringing (STATUS_WINDOW_SLIDE1 under SLIDE2's tail) or a footstep at
            # -46 dB (the GameCube's own level for CHUSAN_MOVE1L) rises out of nothing an onset can see; their waves
            # are in the mix at corr 1.00 and 0.96)
            wc, wl = wave_in_mix(mix, wave_of(e), t,
                                 [(wave_of(o), o["t"] + off) for j, o in enumerate(evs)
                                  if j != i and wave_of(o) is not None and -1.0 < o["t"] - e["t"] < 0.8])
            row.update(wave_corr=round(wc, 2), wave_db=round(wl, 1))
            heard = wc >= c["sfx_wave_corr"] and wl > -70.0
            row["heard"] = bool(heard)
        if not heard:
            missing.append(row)
        else:
            # a copy of itself 15-250 ms later (the same effect twice): the segment's autocorrelation
            others = [x for j, x in enumerate(evs) if j != i and abs(x["t"] - e["t"]) < 0.3]
            same = [x for x in others if x["name"] == e["name"]]
            if not same and len(seg) > int(0.3 * RATE):
                s = seg - seg.mean()
                n0 = int(0.3 * RATE)
                f0 = np.fft.rfft(s[:n0], _fast_len(2 * n0))  # (its autocorrelation by FFT: np.correlate took ~0.2 s
                ac = np.fft.irfft(np.abs(f0) ** 2)[:n0]       # an event, minutes over a boss fight's 900)
                ac = ac / max(ac[0], 1e-9)
                lag0, lag1 = int(0.015 * RATE), int(0.25 * RATE)
                k = lag0 + int(np.argmax(ac[lag0:lag1]))
                row["self_corr"] = round(float(ac[k]), 2)
                # (a held tone or a voice correlates with itself at every multiple of its period: one at least as
                # high under 15 ms says that, not a second copy, unless an onset of its own starts the copy. The
                # action command's SFX_AC_PI1 beep at 0.83 15.2 ms on, Mario's yawn: every boss row failed on them)
                tonal = float(np.max(ac[int(0.002 * RATE):lag0])) >= ac[k] * 0.95
                copy_onset = len(ts) and np.min(np.abs(ts - (t + k / RATE))) < 0.008
                if ac[k] > c["sfx_double_corr"] and not others and (not tonal or copy_onset):
                    row["doubled_ms"] = round(k / RATE * 1000, 1)
                    doubled.append(row)
        rows.append(row)
    report["sfx"] = dict(events=len(evs), clock_offset_ms=round(off * 1000, 1), missing=len(missing),
                         doubled=len(doubled), rows=rows[:400])
    fails = []
    want = spec.get("sfx_expect", [])
    for w in want:
        hit = [r for r in rows if re.search(w, r["name"])]
        if not hit:
            fails.append(dict(kind="sfx", t=0.0, msg=f"{w}: never logged"))
        elif not any(r["heard"] for r in hit):
            fails.append(dict(kind="sfx", t=hit[0]["t"], msg=f"{w}: logged {len(hit)}x, never heard in the mix"))
    # (spec "sfx_wave_expect": effects whose own remake wave must be in the mix at their plays, found by the wave
    # itself ($TTYD_REMAKE_SFX_DUMP), not by an onset: Mario's field jump starts on the frame his voice does, so an
    # onset passes it even when the jump itself is silent. Each name: its wave dumped (the remake's played at all)
    # and found at half its plays at least)
    for w in spec.get("sfx_wave_expect", []):
        hit = [(i, e) for i, e in enumerate(evs) if re.search(w, e["name"])]
        if not hit:
            fails.append(dict(kind="sfx", t=0.0, msg=f"{w}: never logged"))
            continue
        x = wave_of(hit[0][1])
        if x is None:
            fails.append(dict(kind="sfx", t=hit[0][1]["t"], msg=f"{w}: logged {len(hit)}x, its remake wave never "
                              "played (none dumped: the game's own plays for it)"))
            continue
        found = 0
        for i, e in hit:
            wc, wl = wave_in_mix(mix, wave_of(e), e["t"] + off,
                                 [(wave_of(o), o["t"] + off) for j, o in enumerate(evs)
                                  if j != i and wave_of(o) is not None and -1.0 < o["t"] - e["t"] < 0.8])
            found += wc >= c["sfx_wave_corr"] and wl > -70.0
        report["sfx"].setdefault("wave_expect", {})[w] = [found, len(hit)]
        if found * 2 < len(hit):
            fails.append(dict(kind="sfx", t=hit[0][1]["t"], msg=f"{w}: its remake wave found at {found} of its "
                              f"{len(hit)} plays"))
    base = None
    if spec.get("sfx_baseline"):
        # the GameCube run of the same scenario says which effects an onset can show at all (a footstep across
        # the room or a chime under loud music leaves none, there as here): one heard there and never here is missing
        bp = os.path.join(report.get("run", "."), "..", "..", spec["sfx_baseline"], "us", "audio_oracle",
                          "report.json")
        try:
            brows = json.load(open(bp))["sfx"]["rows"]
        except (OSError, KeyError, TypeError, ValueError):
            fails.append(dict(kind="sfx", t=0.0, msg=f"the baseline {spec['sfx_baseline']} has no sound effect rows"))
            brows = None
        if brows is not None:
            base = {}
            for r in brows:
                h = base.setdefault(r["name"], [0, 0])
                h[0] += bool(r["heard"])
                h[1] += 1
            lost = sorted({r["name"] for r in rows if r["name"] in base and base[r["name"]][0] >= 0.5 * base[r["name"]][1]
                           and not any(x["heard"] for x in rows if x["name"] == r["name"])})
            report["sfx"]["lost_against_baseline"] = lost
            # each sound's level against the baseline's, play for play: the same play in both runs (same name, onsets
            # within 50 ms: the runs are the same inputs frame for frame), each heard with a clear onset in both, its
            # first 350 ms there against here; the median of those differences. A remake sound far louder or quieter
            # than the GameCube's own is wrong even when it is heard. (Each run's own median over its own clear plays
            # compared different plays: COIN_LEAPED1 read +14.5 dB when each play was 1-2 dB apart)
            def clear(r):
                return r.get("heard") and r.get("level_db") is not None and r.get("rise_db", 0) > 3
            by = {}
            for r in rows:
                if not clear(r):
                    continue
                m = [x for x in brows if x["name"] == r["name"] and abs(x["t"] - r["t"]) < 0.05 and clear(x)]
                if m:
                    by.setdefault(r["name"], []).append(r["level_db"] - min(m, key=lambda x: abs(x["t"] - r["t"]))["level_db"])
            levels = {k: round(float(np.median(v)), 1) for k, v in sorted(by.items())}
            # (spec "sfx_level_except": sounds the remake plays on purpose where the GameCube's own is silent, its
            # entry's volume 0: Mario's jumps. Their levels are reported, not judged)
            report["sfx"]["level_except"] = list(spec.get("sfx_level_except", []))
            judged = {k: v for k, v in levels.items() if k not in report["sfx"]["level_except"]}
            report["sfx"]["level_vs_baseline_db"] = levels
            loud = sorted((k for k, v in judged.items() if v > c["sfx_loud_db"]), key=lambda k: -levels[k])
            quiet = sorted((k for k, v in judged.items() if v < -c["sfx_quiet_db"]), key=lambda k: levels[k])
            if loud:
                fails.append(dict(kind="sfx", t=0.0, msg=f"{len(loud)} sound effects over {c['sfx_loud_db']} dB louder "
                                  f"than in {spec['sfx_baseline']}: " + ", ".join(f"{k} {levels[k]:+.1f}" for k in loud[:12])))
            if quiet:
                fails.append(dict(kind="sfx", t=0.0, msg=f"{len(quiet)} sound effects over {c['sfx_quiet_db']} dB quieter "
                                  f"than in {spec['sfx_baseline']}: " + ", ".join(f"{k} {levels[k]:+.1f}" for k in quiet[:12])))
            # (spec "sfx_hold": sounds the game holds (a loop the game stops itself: Yoshi's flutter, the boat's
            # sailing) whose mix 350 ms to 1 s, 1 to 2.5 s and 2.5 to 4 s after the start, play for play, must not be far under the
            # baseline's where the baseline's is heard (over -60 dBFS). A held loop played as a short one-shot makes
            # its onset and then nothing: playtest 4, the flutter heard as a 0.4 s blip and then silence for the rest
            # of it, with every onset passing. Each sound's worst window counts; spec "sfx_hold_s": only the windows that start
            # before it (a row whose next move follows within 4 s: its sounds aren't the held one's))
            tails = {}
            for r in rows:
                # (play for play within 250 ms: the two runs' clock offsets differ by up to ~110 ms, the remake's
                # louder onsets moving the median the log is aligned by)
                m = [x for x in brows if x["name"] == r["name"] and abs(x["t"] - r["t"]) < 0.25]
                if not m:
                    continue
                bx = min(m, key=lambda x: abs(x["t"] - r["t"]))
                d = [r[k] - bx[k] for k, w0 in (("tail_db", 0.35), ("tail2_db", 1.0), ("tail3_db", 2.5))
                     if w0 < float(spec.get("sfx_hold_s", 4.0))
                     and r.get(k) is not None and bx.get(k) is not None and bx[k] > -60.0]
                if d:
                    tails.setdefault(r["name"], []).append(min(d))
            tail_lv = {k: round(float(np.median(v)), 1) for k, v in sorted(tails.items())}
            report["sfx"]["tail_vs_baseline_db"] = tail_lv
            hold = [re.compile(h) for h in spec.get("sfx_hold", [])]
            for h in hold:
                if not any(h.search(k) for k in tail_lv):
                    fails.append(dict(kind="sfx", t=0.0, msg=f"{h.pattern}: no play to hold against {spec['sfx_baseline']}"))
            short = sorted((k for k, v in tail_lv.items() if any(h.search(k) for h in hold) and v < -c["sfx_quiet_db"]),
                           key=lambda k: tail_lv[k])
            if short:
                fails.append(dict(kind="sfx", t=next(r["t"] for r in rows if r["name"] == short[0]),
                                  msg=f"{len(short)} held sound effects cut short (350 ms-1 s, 1-2.5 s or 2.5-4 s after the start over "
                                      f"{c['sfx_quiet_db']} dB under {spec['sfx_baseline']}): "
                                      + ", ".join(f"{k} {tail_lv[k]:+.1f}" for k in short[:12])))
            if lost:
                fails.append(dict(kind="sfx", t=next(r["t"] for r in rows if r["name"] == lost[0]),
                                  msg=f"{len(lost)} sound effects heard in {spec['sfx_baseline']} and never here: "
                                      f"{', '.join(lost[:12])}"))
    if base is None and len(missing) > c["sfx_missing_share"] * len(evs):
        fails.append(dict(kind="sfx", t=missing[0]["t"], msg=f"{len(missing)} of {len(evs)} sound effects not heard "
                          f"(first: {', '.join(m['name'] for m in missing[:6])})"))
    for r in doubled:
        fails.append(dict(kind="sfx", t=r["t"], msg=f"{r['name']}: heard twice ({r['doubled_ms']} ms apart, "
                          f"self-correlation {r['self_corr']})"))
    return fails


def check_sfx_not_like(mix, log, spec, report):
    """no effect sounds like another (a tester report: 'Attack sounds like jumping'): spec {"like": [names
    whose remake waves are looked for, e.g. Mario's jumps], "events": regex of the effects judged, "corr": 0.5}.
    At each judged effect's start, each "like" wave (dumped by the run: $TTYD_REMAKE_SFX_DUMP) must not be in the
    mix; laid into the mix on purpose, each must be found (the check can hear it at all)"""
    like = spec.get("like", [])
    corr = float(spec.get("corr", 0.5))
    pat = re.compile(spec.get("events", "."))
    waves = remake_waves(log, report.get("run", "."))
    fails, rows = [], []
    for n in like:
        if n not in waves:
            fails.append(dict(kind="sfx_like", t=0.0, msg=f"{n}: no remake wave dumped (it never played the remake's)"))
    evs = [dict(e, t=log.t_retrace(e["retrace"]) + e["delay"] / 1000.0) for e in log.sfx]
    evs = [e for e in evs if 0.05 < e["t"] < len(mix) / RATE - 1.0]
    judged = 0
    # the check can hear each "like" wave: laid into a copy of the mix in a typical 2 s (its median level) at an
    # attack's level (-25 dBFS: the remake's attack sounds play at -22 to -33 dB RMS here), it must be found there. (Played by the test hook, Mario's jumps come out
    # silent: the game's own sound is silent there too, a sound it plays only with Mario's own position)
    for n in like:
        if n not in waves:
            continue
        x = waves[n][:int(0.75 * RATE)]
        lv = [rms_dbfs(mix[i:i + 2 * RATE]) for i in range(0, max(1, len(mix) - 2 * RATE), RATE // 2)]
        i0 = int(np.argsort(lv)[len(lv) // 2]) * (RATE // 2)  # (a typical stretch: the other effects around it)
        y = mix.copy()
        g = 10 ** (-25.0 / 20) * 32768.0 / max(float(np.sqrt(np.mean(x[:int(0.3 * RATE)] ** 2))), 1e-9)
        at = i0 + RATE // 2
        m = min(len(x), len(y) - at)
        y[at:at + m] += (g * x[:m])[:, None]
        wc, wl = wave_in_mix(y, waves[n], at / RATE)
        rows.append(dict(name=n, t=round(at / RATE, 3), control=True, corr=round(wc, 2), db=round(wl, 1)))
        if wc < corr:
            fails.append(dict(kind="sfx_like", t=at / RATE, msg=f"{n}: its own remake wave laid into the mix not found "
                              f"(corr {wc:.2f}): the check can't hear it"))
    for e in evs:
        if e["name"] in like:
            continue
        if not pat.search(e["name"]):
            continue
        judged += 1
        best = (0.0, -99.0, None)
        for n in like:
            if n in waves:
                wc, wl = wave_in_mix(mix, waves[n], e["t"])
                if wc > best[0]:
                    best = (wc, wl, n)
        rows.append(dict(name=e["name"], t=round(e["t"], 3), like=best[2], corr=round(best[0], 2), db=round(best[1], 1)))
        if best[0] >= corr and best[1] > -70.0:
            fails.append(dict(kind="sfx_like", t=e["t"], msg=f"{e['name']} sounds like {best[2]} (its wave in the mix "
                              f"at corr {best[0]:.2f}, {best[1]:.1f} dBFS)"))
    if not judged:
        fails.append(dict(kind="sfx_like", t=0.0, msg="no effect judged (none logged matching the events)"))
    report["sfx_not_like"] = dict(judged=judged, rows=rows)
    return fails


# ================================================================ pictures


def spectrogram_img(x, w, h):
    """an h x w greyscale-ish (RGB) spectrogram of x (n x 2 at 48 kHz), log frequency"""
    from PIL import Image
    m = x.mean(1) if x.ndim == 2 else x
    n = 2048
    hop = max(1, (len(m) - n) // w)
    cols = []
    for i in range(w):
        seg = m[i * hop:i * hop + n]
        if len(seg) < n:
            seg = np.pad(seg, (0, n - len(seg)))
        cols.append(np.abs(np.fft.rfft(seg * np.hanning(n))))
    S = 20 * np.log10(np.array(cols).T + 1e-3)
    f = np.fft.rfftfreq(n, 1 / RATE)
    rows = np.geomspace(40, 20000, h)[::-1]
    idx = np.clip(np.searchsorted(f, rows), 0, len(f) - 1)
    S = S[idx]
    v = np.clip((S - 20) / 100, 0, 1)
    rgb = np.stack([np.clip(v * 3 - 1.2, 0, 1), np.clip(v * 2 - 0.3, 0, 1) * 0.9, np.clip(1.4 - v * 1.6, 0, 1) * v * 2],
                   2)
    return Image.fromarray((rgb * 255).astype(np.uint8))


def draw_media(mix, items, out_dir, limit=6):
    """for each (t0, t1, ref, ref_pos, title): <n>.png (reference | game) and <n>.mp4 (game then reference)"""
    try:
        from PIL import Image, ImageDraw
    except ImportError:
        return []
    os.makedirs(out_dir, exist_ok=True)
    made = []
    seen = []
    for k, (t0, t1, ref, pos, title) in enumerate(items):
        if any(abs(t0 - s) < 1.0 for s in seen) or len(made) >= limit:
            continue
        seen.append(t0)
        i0, i1 = int(t0 * RATE), min(len(mix), int(t1 * RATE))
        y = mix[i0:i1]
        x = ref.at(max(0.0, pos - (t0 - (t0 + 0)) * 0), len(y)) if pos is not None else np.zeros_like(y)
        if pos is not None:  # pos is the file's place at t0 + span/2: the reference from t0
            x = ref.at(max(0.0, pos - (t1 - t0) / 2 * RATE), len(y))
        W, H = 1280, 720
        img = Image.new("RGB", (W, H), (16, 16, 20))
        d = ImageDraw.Draw(img)
        d.text((16, 10), title[:150], fill=(235, 235, 235))
        d.text((16, 36), f"reference: {ref.name} ({ref.meta.get('format', '')})", fill=(150, 200, 255))
        d.text((656, 36), "game (headless 48 kHz mix)", fill=(255, 200, 150))
        img.paste(spectrogram_img(x, 608, 620), (16, 70))
        img.paste(spectrogram_img(y, 608, 620), (656, 70))
        for xx in (16 + 304, 656 + 304):
            d.line([(xx, 70), (xx, 690)], fill=(255, 255, 255), width=1)
        png = os.path.join(out_dir, f"{len(made):02d}_{re.sub(r'[^a-z]+', '_', title.split(' at ')[0].lower())}.png")
        img.save(png)
        wav = png[:-4] + ".wav"
        gap = np.zeros((int(0.4 * RATE), 2))
        both = np.concatenate([y, gap, x * (np.abs(y).max() / max(np.abs(x).max(), 1))]) if pos is not None else y
        w = wave.open(wav, "wb")
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes(np.clip(both, -32768, 32767).astype("<i2").tobytes())
        w.close()
        mp4 = png[:-4] + ".mp4"
        r = subprocess.run(["ffmpeg", "-v", "error", "-y", "-loop", "1", "-i", png, "-i", wav, "-c:v", "libx264",
                            "-tune", "stillimage", "-pix_fmt", "yuv420p", "-vf", "scale=1280:720", "-r", "10",
                            "-c:a", "aac", "-b:a", "160k", "-shortest", "-movflags", "+faststart", mp4],
                           capture_output=True)
        os.remove(wav)
        made.append(dict(png=png, mp4=mp4 if r.returncode == 0 else None, title=title))
    return made


# ================================================================ commands


def check_balance(mix, spec, report):
    """balance: {"max_db": 0.5, "min_dbfs": -50, "win": 0.25, "heard_s": 0.5}: the game's Mono (a row with
    game_sound_mode 0) has left and right the same everywhere: every window louder than min_dbfs within max_db,
    left over right, and at least heard_s of them (else nothing was proved). Fails: [dict]"""
    b = spec["balance"] if isinstance(spec["balance"], dict) else {}
    max_db, min_dbfs = float(b.get("max_db", 0.5)), float(b.get("min_dbfs", -50.0))
    n = max(1, int(float(b.get("win", 0.25)) * RATE))
    fails, worst, heard = [], 0.0, 0
    for i in range(0, len(mix) - n + 1, n):
        w = mix[i:i + n]
        el, er = float(np.mean(w[:, 0] ** 2)), float(np.mean(w[:, 1] ** 2))
        if 10 * math.log10((el + er) / 2 / 32768.0 ** 2 + 1e-20) < min_dbfs:
            continue
        heard += 1
        d = 10 * math.log10((el + 1e-9) / (er + 1e-9))
        worst = d if abs(d) > abs(worst) else worst
        if abs(d) > max_db and len(fails) < 20:
            fails.append(dict(kind="balance", t=round(i / RATE, 2),
                              msg=f"left/right {d:+.2f} dB (over {max_db} dB: one side louder)"))
    report["balance"] = dict(windows_heard=heard, worst_db=round(worst, 2), max_db=max_db)
    if heard * n / RATE < float(b.get("heard_s", 0.5)):
        fails.append(dict(kind="balance", t=0.0, msg=f"only {heard * n / RATE:.2f} s heard over {min_dbfs} dBFS"))
    return fails


def load_spec(s):
    if not s:
        return {}
    if os.path.isfile(s):
        j = json.load(open(s, encoding="utf-8"))
        return j.get("audio_oracle", j)
    return json.loads(s)


def check(run_dir, spec, out=None, pm64_dump=None, anchor=None, media=True):
    wavp = os.path.join(run_dir, spec.get("wav", "audio.wav"))
    logp = os.path.join(run_dir, spec["log"]) if spec.get("log") else find_log(run_dir)
    if not os.path.isfile(wavp) or not logp:
        return 2, dict(ok=False, why=[f"audio_oracle: no audio.wav or log in {run_dir}"])
    mix = load_wav(wavp)
    log = Log(open(logp, encoding="utf-8", errors="replace").read())
    pm64_dump = pm64_dump or spec.get("pm64_dump")
    if pm64_dump and not os.path.isabs(pm64_dump):
        pm64_dump = os.path.join(run_dir, pm64_dump)
    # (PM64's references are the port's own sequencer rendered offline: a tour row's dump is kept in the refs folder,
    # and any row without one of its own uses those)
    shared = os.path.join(AR.refs_dir(), "pm64")
    if pm64_dump and glob.glob(os.path.join(pm64_dump, "*.wav")):
        import shutil
        os.makedirs(shared, exist_ok=True)
        for p in glob.glob(os.path.join(pm64_dump, "*.wav")) + glob.glob(os.path.join(pm64_dump, "*.loops")):
            q = os.path.join(shared, os.path.basename(p))
            if not os.path.exists(q) or os.path.getsize(q) != os.path.getsize(p):
                shutil.copyfile(p, q)
    elif glob.glob(os.path.join(shared, "*.wav")):
        pm64_dump = shared
    anc = {}
    anchor = anchor or spec.get("anchor")
    if anchor == "gc":
        anchor = os.path.join(AR.refs_dir(), "gc_anchor.json")
    rep = dict(run=run_dir, seconds=round(len(mix) / RATE, 1), checks=spec)
    if anchor and os.path.isfile(anchor):
        anc = json.load(open(anchor)).get("tracks", {})
    elif anchor:
        rep["anchor_missing"] = f"{anchor}: not there (run aoracle_tour_gc first): no loudness check"
    fails, border = [], []
    if spec.get("write_anchor"):
        tracks = tour_levels(mix, log)
        rep["anchor_tracks"] = tracks
        j = dict(run=run_dir, tracks=tracks)
        json.dump(j, open(os.path.join(AR.refs_dir(), "gc_anchor.json"), "w"), indent=1)
        json.dump(j, open(os.path.join(run_dir, "audio_anchor.json"), "w"), indent=1)
        if len(tracks) < 20:
            fails.append(dict(kind="loudness", t=0.0, msg=f"the anchor tour measured only {len(tracks)} tracks"))
    o = None
    if spec.get("music", True) and log.opens:
        o = Oracle(mix, log, spec, pm64_dump, anc)
        o.run()
        fails += o.fails
        border += o.border
        rep["warnings"] = o.warn
        rep.update(seams=o.seams_heard, stems=o.stems, levels=o.levels, ducks=o.duck_seen, notes=o.notes, tone=o.tone,
                   windows=len(o.windows),
                   matched=sum(1 for w in o.windows if w["found"]),
                   runs=unbroken_runs(o),
                   files={n: (dict(file=r.open.get("file") if r.open else None, format=r.meta.get("format"),
                                   loop=[r.meta.get("loop_start"), r.meta.get("loop_end")] if r.meta.get("loops")
                                   else None) if r else None) for n, r in o.refs.items()})
    elif spec.get("music", True) and spec.get("need_music", False):
        fails.append(dict(kind="track", t=0.0, msg="no music file opened (no '[music log] ... open' lines)"))
    if spec.get("sfx") or spec.get("sfx_expect"):
        fails += check_sfx(mix, log, spec, rep) or []
    if spec.get("sfx_not_like"):
        fails += check_sfx_not_like(mix, log, spec["sfx_not_like"], rep)
    if spec.get("balance"):
        fails += check_balance(mix, spec, rep)
    if not o:  # clipping and silence still checked with no music references
        a, rate = clip_mask(mix)
        if a.sum() >= 3:
            fails.append(dict(kind="clip", t=float(np.argmax(a)) / rate, msg=f"{int(a.sum())} clipped samples"))
    rep["fails"] = fails
    rep["borderline"] = border
    rep["ok"] = not fails
    out = out or os.path.join(run_dir, "audio_oracle")
    os.makedirs(out, exist_ok=True)
    if media and o is not None and o.media:
        rep["media"] = draw_media(mix, o.media, out)
    json.dump(rep, open(os.path.join(out, "report.json"), "w"), indent=1, default=str)
    return (0 if not fails else 1), rep


# ---- seams offline: every track of a source, from its own metadata ----


def seam_offline(ref):
    """(verdict, numbers) of a reference's own loop: the file's tail past the loop end against its loop start,
    and the ideal splice's step at the seam"""
    import remake_music_check as R
    x = ref.pcm
    if not ref.loops:
        return "once", {}
    ls, le = int(round(ref.loop_start)), int(round(ref.loop_end))
    out = {}
    if le > len(x) + 2:
        return "FAIL", dict(why=f"loop end {le} past the file's {len(x)} frames")
    tm = R.tail_match(x, ls, le)
    if tm:
        out["tail_corr"], out["tail_shift"] = round(tm[0], 3), tm[1]
    before, after = x[le - 4800:le], x[ls:ls + 4800]
    jump = R.seam_jump(before, after) if len(before) > 2 and len(after) > 2 else 0.0
    out["seam_jump"] = round(jump, 2)
    spl = np.concatenate([before, after])
    env = hp_env(spl, 120)
    k = len(before) // 120
    around = np.concatenate([env[:k - 4], env[k + 4:]])
    out["click_db"] = round(db(float(env[k - 3:k + 4].max()) / max(float(np.median(around)), 1e-9)), 1)
    out["level_db"] = round(rms_dbfs(x), 1)
    bad = []
    if tm and tm[0] < 0.9 and abs(tm[1]) > 2:
        bad.append(f"tail matches the loop start at {tm[1]:+d} frames (corr {tm[0]:.2f})")
    if jump > 3.0 and out["click_db"] > DEFAULTS["file_click_db"]:
        bad.append(f"the splice jumps ({jump:.1f}x the music's own steps, {out['click_db']} dB)")
    if bad:
        out["why"] = "; ".join(bad)
        return "FAIL", out
    return "OK", out


def cmd_seams(a):
    rows = []
    if a.source == "pm64":
        return cmd_pm64(a)
    AR.CACHE = False  # (hundreds of files: never kept)
    specs = AR.source_tracks(a.source)
    if a.only:
        specs = [s for s in specs if re.search(a.only, s)]
    for s in specs:
        try:
            r = AR.resolve(s)
        except (ValueError, OSError) as e:
            rows.append((s, "ERROR", dict(why=str(e)), None))
            continue
        v, n = seam_offline(r)
        rows.append((s, v, n, r))
        print(f"{v:5} {os.path.basename(s)} {n}", flush=True)
    fails = [x for x in rows if x[1] in ("FAIL", "ERROR")]
    if a.md:
        with open(a.md, "w", encoding="utf-8") as f:
            f.write(f"| File | Format | Rate | Loop (own frames) | Tail corr @ shift | Seam jump | Click dB | dBFS | "
                    f"Verdict |\n|---|---|---|---|---|---|---|---|---|\n")
            for s, v, n, r in rows:
                m = r.meta if r else {}
                loop = f"{m.get('loop_start')}-{m.get('loop_end')}" if m.get("loops") else "once"
                f.write(f"| {os.path.basename(s)} | {m.get('format', '')} | {m.get('rate', '')} | {loop} | "
                        f"{n.get('tail_corr', '')} @ {n.get('tail_shift', '')} | {n.get('seam_jump', '')} | "
                        f"{n.get('click_db', '')} | {n.get('level_db', '')} | {v}{': ' + n['why'] if 'why' in n else ''}"
                        f" |\n")
    print(f"{len(rows)} tracks, {len(fails)} failing")
    return 1 if fails else 0


def cmd_pm64(a):
    """the PM64 song dumps ($TTYD_PM64_SONG_DUMP): each endless-loop jump's seam, the second pass against the first,
    the level"""
    import glob as G
    rows = []
    for wavp in sorted(G.glob(os.path.join(a.dir, "*.wav"))):
        w = wave.open(wavp)
        x = np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").reshape(-1, 2).astype(np.float64)
        jumps = [int(v) for v in open(wavp[:-4] + ".loops").read().split()] if os.path.exists(wavp[:-4] + ".loops") \
            else []
        sr = 32000
        n = dict(seconds=round(len(x) / sr, 1), jumps=len(jumps), level_db=round(rms_dbfs(x), 1))
        bad = []
        if jumps:
            j = jumps[0]
            # the click detector around the jump (the sequencer's seam: no splice, so none should show)
            env = hp_env(x[max(0, j - sr // 2):j + sr // 2], 80)
            k = min(j, sr // 2) // 80
            around = np.concatenate([env[max(0, k - 100):k - 4], env[k + 4:k + 100]])
            if len(around):
                n["click_db"] = round(db(float(env[max(0, k - 3):k + 4].max()) / max(float(np.median(around)), 1e-9)), 1)
            # the music after the jump is the music after the loop label's first time: find it (the lag of best
            # match within the song's first pass) and check the match
            post = mono_dec(x[j:j + 3 * sr], 8)
            first = mono_dec(x[:j], 8)
            if len(first) > len(post) and len(post) > 100:
                fc = FftCorr(first, len(post) + 8)
                k2, c2 = fc.search(post)
                n["label_at_s"] = round(k2 * 8 / sr, 2)
                n["pass_corr"] = round(c2, 3)
                if c2 < 0.9:
                    bad.append(f"after its loop the song is not its own first pass again (corr {c2:.2f})")
            if n.get("click_db", 0) > DEFAULTS["file_click_db"]:
                bad.append(f"a click at its loop ({n['click_db']} dB)")
        n["why"] = "; ".join(bad)
        rows.append((os.path.basename(wavp), "FAIL" if bad else ("OK" if jumps else "no loop in time"), n))
        print(rows[-1], flush=True)
    if a.md:
        with open(a.md, "w", encoding="utf-8") as f:
            f.write("| Song | Rendered s | Loop jumps | Loop label at s | Second pass corr | Click dB | dBFS | Verdict |\n"
                    "|---|---|---|---|---|---|---|---|\n")
            for nm, v, n in rows:
                f.write(f"| {nm[:-4]} | {n['seconds']} | {n['jumps']} | {n.get('label_at_s', '')} | "
                        f"{n.get('pass_corr', '')} | {n.get('click_db', '')} | {n['level_db']} | {v}"
                        f"{': ' + n['why'] if n['why'] else ''} |\n")
    return 1 if any(r[1] == "FAIL" for r in rows) else 0


def tour_levels(mix, log):
    """each tour track's level in a run (LUFS over its hold, its first second and a half left out)"""
    out = {}
    tour = log.tour + [(10 ** 9, None)]
    for (f0, tr), (f1, _) in zip(tour, tour[1:]):
        t0, t1 = log.t(f0) + 1.5, min(log.t(f1), len(mix) / RATE) - 0.2
        if t1 - t0 < 2:
            continue
        L = lufs(mix[int(t0 * RATE):int(t1 * RATE)])
        if L is not None and L > -60:
            out[tr] = round(L, 2)
    return out


def cmd_anchor(a):
    mix = load_wav(os.path.join(a.run, "audio.wav"))
    log = Log(open(find_log(a.run), encoding="utf-8", errors="replace").read())
    out = tour_levels(mix, log)
    j = dict(run=a.run, tracks=out)
    p = a.out or os.path.join(a.run, "audio_anchor.json")
    json.dump(j, open(p, "w"), indent=1)
    print(f"{len(out)} tracks -> {p}")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check")
    c.add_argument("run")
    c.add_argument("--spec")
    c.add_argument("--out")
    c.add_argument("--pm64-dump")
    c.add_argument("--anchor")
    c.add_argument("--no-media", action="store_true")
    s = sub.add_parser("seams")
    s.add_argument("source")
    s.add_argument("dir", nargs="?")
    s.add_argument("--md")
    s.add_argument("--only")
    n = sub.add_parser("anchor")
    n.add_argument("run")
    n.add_argument("--out")
    st = sub.add_parser("selftest", help="faults put into a clean run's mix: each must be caught")
    st.add_argument("run")
    st.add_argument("--out", required=True)
    st.add_argument("--spec")
    a = ap.parse_args()
    if a.cmd == "check":
        rc, rep = check(a.run, load_spec(a.spec), a.out, a.pm64_dump, a.anchor, not a.no_media)
        for f in rep.get("fails", []):
            print(f"FAIL {f['kind']} @ {f['t']} s: {f['msg']}")
        for f in rep.get("warnings", []):
            print(f"WARN {f['kind']} @ {f['t']} s: {f['msg']}")
        for f in rep.get("borderline", []):
            print(f"near {f['kind']} @ {f['t']} s: {f['msg']}")
        print(f"audio_oracle: {'PASS' if rc == 0 else 'FAIL' if rc == 1 else 'NO INPUT'} "
              f"({len(rep.get('fails', []))} fails, {len(rep.get('seams', []))} seams heard)")
        return rc
    if a.cmd == "seams":
        return cmd_seams(a)
    if a.cmd == "anchor":
        return cmd_anchor(a)
    if a.cmd == "selftest":
        return cmd_selftest(a)


def cmd_selftest(a):
    """the oracle against faults put into a clean run's own mix (each must fail as its kind, the clean one pass):
    a click at a seam, a second copy of the track, a restart, a gap, clipping, a level 6 dB off, a drift"""
    import shutil
    mix = load_wav(os.path.join(a.run, "audio.wav"))
    log_text = open(find_log(a.run), encoding="utf-8", errors="replace").read()
    rc, rep = check(a.run, load_spec(a.spec), os.path.join(a.out, "clean"), media=False)
    base = {f["kind"] for f in rep.get("fails", [])}
    seams = [s["t"] for s in rep.get("seams", [])]
    levels = rep.get("levels", [])
    t = seams[0] if seams else len(mix) / RATE / 2
    # (the faults go where one file plays on its own a while either side: the first seam inside a long run of one
    # file, else the middle of the longest run. A seam at a track's return after a fight put the restart's replay and
    # the gap's silence over the win jingle, where the log says nothing is heard: neither could show as its kind)
    runs = sorted((r for r in rep.get("runs", []) if r[2] - r[1] >= 14.0), key=lambda r: r[1] - r[2])
    inside = [x for x in seams if any(r[1] + 6.0 <= x <= r[2] - 6.0 for r in runs)]
    if inside:
        t = inside[0]
    elif runs:
        t = (runs[0][1] + runs[0][2]) / 2
    lv = {x["name"]: x["lufs"] for x in levels if x.get("lufs") is not None}
    results = [("clean", "pass", rc == 0, sorted(base))]

    def fault(name, kind, y, spec_over=None):
        d = os.path.join(a.out, name)
        os.makedirs(d, exist_ok=True)
        w = wave.open(os.path.join(d, "audio.wav"), "wb")
        w.setnchannels(2)
        w.setsampwidth(2)
        w.setframerate(RATE)
        w.writeframes(np.clip(y, -32768, 32767).astype("<i2").tobytes())
        w.close()
        open(os.path.join(d, "log.txt"), "w", encoding="utf-8").write(log_text)
        sp = dict(load_spec(a.spec), **(spec_over or {}))
        _, r = check(d, sp, os.path.join(d, "audio_oracle"), media=False)
        kinds = sorted({f["kind"] for f in r.get("fails", [])} - base)
        results.append((name, kind, kind in kinds, kinds))

    i = int(t * RATE)
    y = mix.copy()
    y[i:i + 24] += 9000 * np.sign(np.sin(np.arange(24)))[:, None]
    fault("click", "seam", y)
    y = mix.copy()
    k = int(3.0 * RATE)
    y[i + k:] += 0.6 * mix[i:len(mix) - k]  # (a copy 3 s behind, from t on)
    fault("twice", "twice", y)
    y = mix.copy()
    y[i:] = np.concatenate([mix[i - int(5 * RATE):len(mix) - int(5 * RATE)]])  # (back 5 s at t)
    fault("restart", "restart|jump", y)
    y = mix.copy()
    y[i - int(3 * RATE):i - int(1 * RATE)] = 0
    fault("gap", "gap", y)
    y = mix.copy() * 4.0
    fault("clip", "clip", y)
    if lv:
        name, L = next(iter(lv.items()))
        y = mix * 0.5
        fault("level", "loudness", y, {"lufs": {name: L}, "lufs_tol": 3.0})
    y = mix.copy()
    idx = np.arange(len(mix)) * (1 + 800e-6)  # (800 ppm fast: 0.8 ms a second)
    y = np.stack([np.interp(idx, np.arange(len(mix)), mix[:, c], right=0) for c in range(2)], 1)
    fault("drift", "drift", y)
    bad = 0
    for name, kind, ok, kinds in results:
        good = ok if name == "clean" else any(k in kinds for k in kind.split("|"))
        bad += not good
        print(f"{'OK ' if good else 'BAD'} {name:8} wants {kind:13} got {kinds}")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
