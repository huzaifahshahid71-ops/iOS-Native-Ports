#!/usr/bin/env python3
"""The audio oracle's references (tools/port/audio_oracle.py, docs/dev/AUDIO_ORACLE.md): each soundtrack source's own
files decoded offline, independently of the port, with the loop points each format's own metadata gives.

Sources, read in place on this machine (nothing copied into the repo; decodes are cached as .npy under the refs
folder, $PAPERCUT_AUDIO_REFS, else the path in <repos>/papercut-audio-refs.txt, else <repos>/papercut-audio-refs, outside
every checkout):

  remake   the Switch remake's extracted folder ($PAPERCUT_REMAKE_DIR): sound/stream/*.opus decoded by ffmpeg's
           libopus (remake_music_check.decode), loops from sound/sound.bfsar's stream info (read_streams); BFSTM/BWAV
           by ffmpeg's bfstm demuxer and this file's header reader
  spm      Super Paper Mario's extracted disc ($PAPERCUT_SPM_DISC, a folder with files/ or DATA/files/): the
           log's "spm:<path>" files, BRSTM, the loop from the RSTM HEAD chunk; decoded by ffmpeg's brstm demuxer
  ss       Sticker Star's decrypted .3ds/.cci (or extracted RomFS folder; $PAPERCUT_SS_DISC, else the first in
           <repos>/paper-ss): the log's "ss:<path>" files read out of the RomFS by this file's own NCSD/NCCH/IVFC
           reader, BCSTM, the loop from the CSTM INFO block; decoded by ffmpeg's bfstm demuxer
  file     a plain file (the player's own music, another soundtrack's folder): WAV (smpl loop), OGG (LOOPSTART /
           LOOPLENGTH or LOOPEND tags), FLAC, MP3, and BFSTM/BCSTM/BRSTM/Opus by their headers
  pm64     Paper Mario 64's songs: the port's own sequence player rendered offline ($TTYD_PM64_SONG_DUMP, a dump
           folder: <id>_<name>.wav + .loops); not independent of the port (no second N64 synth exists here), so
           pm64 checks are about the in-game path against the offline render and the render's own seams

Every reference is returned at 48 kHz stereo float64 (the headless mix's rate): resampled by scipy's polyphase
filter when the file's own rate differs (the loop points scaled with it, kept exact in the file's own frames too).
"""
import glob
import hashlib
import json
import os
import re
import struct
import subprocess
import sys
import wave

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.dirname(os.path.dirname(HERE))
REPOS = os.path.dirname(os.path.realpath(TREE))
sys.path.insert(0, HERE)

RATE = 48000


def refs_dir():
    # $PAPERCUT_AUDIO_REFS, else the folder named in papercut-audio-refs.txt beside the checkout (one line: the refs
    # kept on another drive for every caller, testpass's and a shell's alike), else papercut-audio-refs there
    d = os.environ.get("PAPERCUT_AUDIO_REFS", "")
    if not d:
        try:
            d = open(os.path.join(REPOS, "papercut-audio-refs.txt"), encoding="utf-8").readline().strip()
        except OSError:
            d = ""
    d = d or os.path.join(REPOS, "papercut-audio-refs")
    os.makedirs(d, exist_ok=True)
    return d


# ---- the sources' folders on this machine ----


# (unset, each looks beside the checkout under its own name, then its older one: paper-switch, paper-spm and
# paper-ss, the names testpass.py's {ssdisc} and the docs still use; renaming only the first left the oracle with no
# references for a game the run itself had linked, every window "unexplained")
def _near(*names):
    return [os.path.join(REPOS, n) for n in names]


def remake_dir():
    d = os.environ.get("PAPERCUT_REMAKE_DIR", "")
    for c in [d] if d else _near("papercut-remake", "paper-switch"):
        if os.path.isdir(os.path.join(c, "sound")):
            return c
    return ""


def spm_root():
    d = os.environ.get("PAPERCUT_SPM_DISC", "")
    for root in [d] if d else _near("papercut-spm-disc", "paper-spm"):
        for sub in ("files", os.path.join("DATA", "files"), ""):
            p = os.path.join(root, sub)
            if os.path.isdir(os.path.join(p, "sound")):
                return p
    return ""


def ss_disc():
    d = os.environ.get("PAPERCUT_SS_DISC", "")
    if d and os.path.exists(d):
        return d
    for near in _near("papercut-ss-disc", "paper-ss"):
        try:
            for n in sorted(os.listdir(near)):
                if n.lower().endswith((".3ds", ".cci")):
                    return os.path.join(near, n)
        except OSError:
            pass
    return ""


# ---- format headers: loop points from each format's own metadata ----


def brstm_info(b):
    """RSTM (Wii, big-endian): HEAD chunk's stream info: codec, loop flag, channels, rate, loop start, frames"""
    if b[:4] != b"RSTM":
        return None
    head = struct.unpack_from(">I", b, 0x10)[0]
    if b[head:head + 4] != b"HEAD":
        return None
    off1 = struct.unpack_from(">I", b, head + 0x0C)[0]
    p = head + 8 + off1
    codec, loop, ch = b[p], b[p + 1], b[p + 2]
    rate = struct.unpack_from(">H", b, p + 4)[0]
    ls, n = struct.unpack_from(">II", b, p + 8)
    return dict(format="BRSTM", codec=codec, loops=bool(loop), channels=ch, rate=rate, loop_start=ls,
                loop_end=n if loop else 0, frames=n)


def cstm_info(b):
    """CSTM/FSTM (3DS little-endian / Wii U-Switch either, by its BOM): the INFO block's stream info"""
    if b[:4] not in (b"CSTM", b"FSTM"):
        return None
    e = "<" if b[4:6] == b"\xff\xfe" else ">"
    nblocks = struct.unpack_from(e + "H", b, 0x10)[0]
    info = None
    for i in range(nblocks):
        t, off = struct.unpack_from(e + "H2xI", b, 0x14 + i * 12)
        if t == 0x4000:
            info = off
    if info is None or b[info:info + 4] != b"INFO":
        return None
    t, off = struct.unpack_from(e + "H2xi", b, info + 8)
    p = info + 8 + off
    codec, loop, ch = b[p], b[p + 1], b[p + 2]
    rate, ls, le = struct.unpack_from(e + "III", b, p + 4)
    return dict(format=b[:4].decode() and ("BCSTM" if b[:4] == b"CSTM" else "BFSTM"), codec=codec, loops=bool(loop),
                channels=ch, rate=rate, loop_start=ls, loop_end=le if loop else 0, frames=le)


def wav_smpl_loop(path):
    """a WAV's smpl chunk loop (start, end exclusive) or None"""
    try:
        b = open(path, "rb").read()
    except OSError:
        return None
    i = 12
    while i + 8 <= len(b):
        cid, n = b[i:i + 4], struct.unpack_from("<I", b, i + 4)[0]
        if cid == b"smpl" and n >= 36 + 24 and struct.unpack_from("<I", b, i + 8 + 28)[0] > 0:
            s, e = struct.unpack_from("<II", b, i + 8 + 36 + 8)
            return s, e + 1
        i += 8 + n + (n & 1)
    return None


def tag_loop(path):
    """LOOPSTART/LOOPLENGTH (or LOOPEND) tags (OGG, FLAC, MP3) through ffprobe, or None"""
    r = subprocess.run(["ffprobe", "-v", "error", "-show_entries", "format_tags:stream_tags", "-of", "json", path],
                       capture_output=True, text=True)
    try:
        j = json.loads(r.stdout)
    except ValueError:
        return None
    tags = {}
    for d in [j.get("format", {}).get("tags", {})] + [s.get("tags", {}) for s in j.get("streams", [])]:
        tags.update({k.upper(): v for k, v in d.items()})
    if "LOOPSTART" not in tags:
        return None
    s = int(tags["LOOPSTART"])
    if "LOOPLENGTH" in tags:
        return s, s + int(tags["LOOPLENGTH"])
    if "LOOPEND" in tags:
        return s, int(tags["LOOPEND"])
    return None


# ---- Sticker Star: a decrypted .3ds's RomFS, read in place ----


class RomFs:
    """NCSD -> partition 0's NCCH -> RomFS (IVFC level 3): its files by path (decrypted dumps only: NoCrypto)"""

    def __init__(self, path):
        self.path = path
        self.files = {}
        if os.path.isdir(path):
            self.base = None
            return
        f = open(path, "rb")
        h = f.read(0x200)
        if h[0x100:0x104] == b"NCSD":
            p0 = struct.unpack_from("<I", h, 0x120)[0] * 0x200
        else:
            p0 = 0
        f.seek(p0)
        n = f.read(0x200)
        if n[0x100:0x104] != b"NCCH":
            raise ValueError(f"{path}: no NCCH")
        rom = p0 + struct.unpack_from("<I", n, 0x1B0)[0] * 0x200
        f.seek(rom)
        iv = f.read(0x60)
        if iv[:4] != b"IVFC":
            raise ValueError(f"{path}: no IVFC (an encrypted dump? decrypted ones only)")
        master = struct.unpack_from("<I", iv, 0x08)[0]
        l3log = struct.unpack_from("<I", iv, 0x4C)[0]
        blk = 1 << l3log
        l3 = rom + ((0x60 + master + blk - 1) // blk) * blk
        f.seek(l3)
        hd = f.read(0x28)
        _, dho, dhl, dmo, dml, fho, fhl, fmo, fml, data = struct.unpack("<10I", hd)
        f.seek(l3 + dmo)
        dm = f.read(dml)
        f.seek(l3 + fmo)
        fm = f.read(fml)
        self.data = l3 + data
        self.f = f

        def walk_dir(off, prefix):
            parent, sib, child, cfile, _, nl = struct.unpack_from("<6I", dm, off)
            fo = cfile
            while fo != 0xFFFFFFFF:
                _, fsib, doff, dsize, _, fnl = struct.unpack_from("<IIQQII", fm, fo)
                name = fm[fo + 0x20:fo + 0x20 + fnl].decode("utf-16-le")
                self.files[(prefix + name).lower()] = (doff, dsize)
                fo = fsib
            co = child
            while co != 0xFFFFFFFF:
                _, csib, _, _, _, cnl = struct.unpack_from("<6I", dm, co)
                cname = dm[co + 0x18:co + 0x18 + cnl].decode("utf-16-le")
                walk_dir(co, prefix + cname + "/")
                co = csib

        walk_dir(0, "")

    def read(self, rel):
        rel = rel.replace("\\", "/").lstrip("/")
        if os.path.isdir(self.path):
            return open(os.path.join(self.path, rel), "rb").read()
        off, size = self.files[rel.lower()]
        self.f.seek(self.data + off)
        return self.f.read(size)

    def list(self, pattern):
        rx = re.compile(pattern, re.I)
        if os.path.isdir(self.path):
            out = []
            for r, _, fs in os.walk(self.path):
                out += [os.path.relpath(os.path.join(r, x), self.path).replace("\\", "/") for x in fs]
            return sorted(x for x in out if rx.search(x))
        return sorted(k for k in self.files if rx.search(k))


_romfs = {}


def ss_romfs():
    d = ss_disc()
    if not d:
        return None
    if d not in _romfs:
        _romfs[d] = RomFs(d)
    return _romfs[d]


# ---- decoding ----


def ffmpeg_pcm(data_or_path, fmt=None, channels=None):
    """(pcm float64 frames x ch, rate, ch) by ffmpeg from a path or bytes (fmt: the demuxer for bytes)"""
    src = ["-i", data_or_path] if isinstance(data_or_path, str) else ["-f", fmt, "-i", "pipe:0"]
    pr = subprocess.run(["ffprobe", "-v", "error", "-show_entries", "stream=sample_rate,channels", "-of", "json"]
                        + ([data_or_path] if isinstance(data_or_path, str) else ["-f", fmt, "pipe:0"]),
                        input=None if isinstance(data_or_path, str) else data_or_path, capture_output=True)
    st = json.loads(pr.stdout or b"{}").get("streams", [{}])[0]
    rate, ch = int(st.get("sample_rate", RATE)), int(st.get("channels", 2))
    r = subprocess.run(["ffmpeg", "-v", "error"] + src + ["-f", "s16le", "-acodec", "pcm_s16le", "pipe:1"],
                       input=None if isinstance(data_or_path, str) else data_or_path, capture_output=True)
    if r.returncode != 0:
        raise ValueError("ffmpeg: " + r.stderr.decode(errors="replace").strip()[:300])
    pcm = np.frombuffer(r.stdout, dtype="<i2").astype(np.float64)
    return pcm.reshape(-1, ch), rate, ch


def to_stereo(pcm):
    """the first two channels (a stream's first track, as the port plays it); mono doubled"""
    if pcm.shape[1] == 1:
        return np.repeat(pcm, 2, axis=1)
    return pcm[:, :2]


def resample(x, rate, to=RATE):
    if rate == to:
        return x
    from math import gcd
    g = gcd(int(rate), int(to))
    up, down = to // g, int(rate) // g
    try:
        from scipy.signal import resample_poly
        return resample_poly(x, up, down, axis=0)
    except ImportError:  # (numpy only: an FFT resample, fine for references)
        n = int(round(len(x) * to / rate))
        X = np.fft.rfft(x, axis=0)
        m = n // 2 + 1
        Y = np.zeros((m, x.shape[1]), dtype=complex)
        k = min(m, X.shape[0])
        Y[:k] = X[:k]
        return np.fft.irfft(Y, n=n, axis=0) * (n / len(x))


class Ref:
    """one reference: pcm (48 kHz stereo float64, int16 scale), its own rate, loop (48 kHz frames) and meta"""

    def __init__(self, key, pcm, rate, meta, own=None):
        self.key = key
        self.pcm = pcm
        self.rate = rate
        self.meta = meta
        self.own = own  # (the decode at its own rate, int16 frames x 2: seams are spliced there; None at 48 kHz)
        k = RATE / rate
        self.loop_start = meta.get("loop_start", 0) * k
        self.loop_end = (meta.get("loop_end") or 0) * k
        self.loops = bool(meta.get("loops")) and self.loop_end > self.loop_start
        if self.loops and len(pcm) < int(round(self.loop_end)) <= len(pcm) + RATE // 10:
            # (ffmpeg's bfstm demuxer drops a CSTM's last part-block: SS's STRM_BGM_BOSS_BATTLE_3_NORMAL1 decodes
            # 438906 of its 440490 frames. The port plays them all, so a reference that wrapped where its decode
            # ended ran 48 ms ahead of every pass after the first and a window across the seam read as a jump: the
            # missing frames as silence, the loop where the file puts it)
            self.pcm = np.concatenate([pcm, np.zeros((int(round(self.loop_end)) - len(pcm), pcm.shape[1]))])
        self.tail_missing = max(0, len(self.pcm) - len(pcm))  # (48 kHz frames before its seam it can't judge)
        self._mono_dec = None

    @property
    def seconds(self):
        return len(self.pcm) / RATE

    def mono_dec(self, dec):
        if self._mono_dec is None or self._mono_dec[0] != dec:
            m = self.pcm.mean(1)
            if self.loops and self.loop_end > self.loop_start:
                # (as the port plays it: from its loop end on, its loop start again, 3 s of it. A window across the
                # seam of a file whose loop ends on its last frame matched nothing there, and a repeat of the music
                # elsewhere won: aoracle_tour_ss_1's EVT_MINIGAME, read at 16.96 s for 60.16 s, then a "jump")
                le = min(int(round(self.loop_end)), len(m))
                m = np.concatenate([m[:le], self.at(le, 3 * 48000).mean(1)])
            n = len(m) // dec * dec
            self._mono_dec = (dec, m[:n].reshape(-1, dec).mean(1))
        return self._mono_dec[1]

    def at(self, t0, n, played_loops=True, seq_jump=True):
        """n frames of what the file plays from its frame t0 (48 kHz), following its loop as the port does"""
        if (seq_jump and self.meta.get("loop_jumps") and self.loops and 0 <= t0 < self.loop_end <= t0 + n
                and int(round(t0)) + n <= len(self.pcm)):
            # a PM64 song across its loop: the render's own jump, read straight through. A sequencer doesn't splice:
            # the notes before the jump ring on over the loop's first ones, and the jump lands on a tick (the
            # render's loops are 698080 and 698240 frames by turns in Pleasant Path), so the render's loop start
            # spliced after its loop end is not what any pass of the song sounds like
            p = int(round(t0))
            return self.pcm[p:p + n].copy()
        if (self.own is not None and self.loops and self.rate != RATE and 0 <= t0 < self.loop_end <= t0 + n
                and int(self.meta.get("loop_end") or 0) <= len(self.own)):
            return self.splice_at(t0, n)
        out = np.zeros((n, 2))
        pos, i = float(t0), 0
        if pos < 0:
            # (before the file's first frame: silence. A window that holds a file's start fits it at a place below 0)
            i = min(n, int(round(-pos)))
            pos = 0.0
        # (one whole frame for each loop point: a file at a rate 48 kHz is no multiple of, as SPM's 22050, puts them
        # between frames, and a copy that ended at int(loop_end) never reached the wrap: silence after every seam)
        le, ls = int(round(self.loop_end)), int(round(self.loop_start))
        le = min(le, len(self.pcm))  # (a decoder that dropped the file's last block: its loop wraps where it ends)
        while i < n:
            p = int(round(pos))
            if self.loops and p >= le:
                p = ls + (p - le)
                pos = p
            end = le if self.loops and p < le else len(self.pcm)
            take = min(n - i, end - p)
            if take <= 0 or p >= len(self.pcm):
                break
            out[i:i + take] = self.pcm[p:p + take]
            i += take
            pos = p + take
        return out


    def splice_at(self, t0, n):
        """n frames from 48 kHz place t0 (before the loop end) across the seam, as the port plays a file at another
        rate: the file's own frames spliced at its own rate (loop end, then loop start) and only then resampled, one
        continuous conversion as the port's. Resampling the whole file first and splicing the 48 kHz copy (at()) puts
        the loop points between frames and joins two filter edges (the end's ring into what follows the loop end in
        the file, the start's into what precedes the loop start): a burst of highs ~2.5 ms long at every seam of a
        22050/32728/44100 Hz file and never a 48 kHz one, which is the reference's, not the game's"""
        from math import ceil, gcd
        g = gcd(int(self.rate), RATE)
        q, Q = int(self.rate) // g, RATE // g  # (q own frames are exactly Q 48 kHz frames: the grids meet there)
        le, ls = int(self.meta["loop_end"]), int(self.meta["loop_start"])
        own = self.own
        pad = q * max(1, -(-512 // q))  # (the filter's edge kept out of the window)
        s0 = max(0, int(t0 * self.rate / RATE) // q * q - pad)
        i0 = s0 // q * Q  # (s0's place on the 48 kHz grid: whole, so the copy lines up with self.pcm before the seam)
        need = int(ceil((t0 + n - i0) * self.rate / RATE)) + 2 * pad
        parts, p, have = [], s0, 0
        while have < need:
            take = own[p:min(le, len(own))][:need - have]
            if len(take) == 0:
                break
            parts.append(take)
            have += len(take)
            p += len(take)
            if p >= le:
                p = ls
        seq = np.concatenate(parts).astype(np.float64)
        y = resample(seq, self.rate)
        off = int(round(t0)) - i0
        out = np.zeros((n, 2))
        got = y[off:off + n]
        out[:len(got)] = got
        return out


CACHE = True  # (the offline seam sweeps turn it off: hundreds of files, decoded once each)


def _prune(d, cap_mb):
    """the cache kept under cap_mb: the least recently used decodes go first"""
    fs = [os.path.join(d, f) for f in os.listdir(d) if f.endswith(".npy")]
    fs = [(os.path.getatime(p), os.path.getsize(p), p) for p in fs if os.path.isfile(p)]
    total = sum(s for _, s, _ in fs)
    for _, s, p in sorted(fs):
        if total <= cap_mb * 1e6:
            break
        for q in (p, p[:-4] + ".json"):
            try:
                os.remove(q)
            except OSError:
                pass
        total -= s


def _cache(key, build):
    """(pcm48, rate, meta, own) of key, from the cache or build(); own: the decode at its own rate (int16 stereo), None
    for a 48 kHz file. The cache holds int16 decodes, at most $PAPERCUT_AUDIO_REFS_MB (default 1500) MB: a full
    soundtrack at 48 kHz is ~10 GB, never all kept"""
    h = hashlib.sha1(key.encode("utf-8")).hexdigest()[:16]
    d = refs_dir()
    npy, js, onpy = os.path.join(d, h + ".npy"), os.path.join(d, h + ".json"), os.path.join(d, h + "_own.npy")
    if CACHE and os.path.exists(npy) and os.path.exists(js):
        meta = json.load(open(js))
        if meta["rate"] == RATE or os.path.exists(onpy):
            own = np.load(onpy) if meta["rate"] != RATE else None
            return np.load(npy).astype(np.float64), meta["rate"], meta, own
    pcm, rate, meta = build()
    pcm = to_stereo(pcm)
    pcm48 = resample(pcm, rate)
    own = np.clip(np.round(pcm), -32768, 32767).astype(np.int16) if rate != RATE else None
    meta = dict(meta, rate=rate, key=key, frames_own=int(len(pcm)))
    if CACHE:
        try:
            np.save(npy, np.clip(np.round(pcm48), -32768, 32767).astype(np.int16))
            if own is not None:
                np.save(onpy, own)
            with open(js, "w") as f:
                json.dump(meta, f)
            _prune(d, float(os.environ.get("PAPERCUT_AUDIO_REFS_MB", "1500")))
        except OSError:
            # (a full disk: the reference is still good for this run, only not kept; a half-written one is dropped)
            for q in (js, npy, onpy):
                try:
                    os.remove(q)
                except OSError:
                    pass
    return pcm48, rate, meta, own


def _remake_loops():
    if not hasattr(_remake_loops, "v"):
        import remake_music_check as R
        d = remake_dir()
        _remake_loops.v = R.read_streams(os.path.join(d, "sound", "sound.bfsar")) if d else {}
    return _remake_loops.v


def _remake_stream_name(path):
    b = os.path.splitext(os.path.basename(path))[0]
    for t in ("_opus_f", "_opus"):
        if b.endswith(t):
            return b[: -len(t)]
    return b


def build_bytes(data, name_hint):
    """(pcm, rate, meta) of a stream's bytes by its header"""
    info = brstm_info(data) or cstm_info(data)
    if info is not None:
        fmt = "brstm" if info["format"] == "BRSTM" else "bfstm"
        pcm, rate, ch = ffmpeg_pcm(data, fmt)
        return pcm, rate, info
    raise ValueError(f"{name_hint}: not a BRSTM/BCSTM/BFSTM")


def build_file(path):
    with open(path, "rb") as f:
        head = f.read(64)
    if head[:4] in (b"RSTM", b"CSTM", b"FSTM"):
        return build_bytes(open(path, "rb").read(), path)
    if path.lower().endswith(".opus") and head[:4] != b"OggS":  # the remake's Switch Opus
        import remake_music_check as R
        pcm, info = R.decode(path)
        lp = _remake_loops().get(_remake_stream_name(path))
        meta = dict(format="Switch Opus", channels=info["channels"], loops=bool(lp and lp["loops"]),
                    loop_start=lp["start"] if lp else 0, loop_end=lp["end"] if lp and lp["loops"] else 0,
                    volume=lp["volume"] if lp else None, archive_row=lp is not None)
        return pcm, 48000, meta
    pcm, rate, ch = ffmpeg_pcm(path)
    lp = wav_smpl_loop(path) if head[:4] == b"RIFF" else tag_loop(path)
    meta = dict(format=os.path.splitext(path)[1].lstrip(".").upper(), channels=ch, loops=lp is not None,
                loop_start=lp[0] if lp else 0, loop_end=lp[1] if lp else 0)
    return pcm, rate, meta


def pm64_loop(pcm, jumps, rate=32000):
    """(loop start, loop end, corr) in the render's frames: the first endless-loop jump's frame is the loop's end, and
    the music after it is found earlier in the render (its start); None without a jump or a clear match.
    With two jumps or more the loop's length is their spacing (each pass of the loop is one), and its start is
    looked for only near the first jump less that length. The best match anywhere before the jump was often a phrase
    the song plays twice: Pleasant Path's start read at 10.91 s for its true 7.28 s (a loop of 18.18 s for the
    render's 21.82 s), so every place past its loop end was put a loop's difference off, a "jump" each time the song
    went round; and a stretch of near silence in the render scored over 1 (General Guy 1.64, Chapter Start 3.37)"""
    if not jumps:
        return None
    j = jumps[0]
    n = int(0.75 * rate)
    if j + n > len(pcm) or j < int(1.0 * rate):
        return None
    m = pcm.mean(1)
    from scipy.signal import fftconvolve

    def best(x0, x1, off):
        """the place in m[x0:x1] the music 0.75 s long from off after the jump matches best, and how well"""
        w = m[j + off:j + off + n]
        ew = float(np.sum(w ** 2))
        x = m[x0 + off:x1 + off + n]
        if ew < 1e3 or len(x) < n or len(w) < n:
            return None, 0.0
        c = fftconvolve(x, w[::-1], "valid")
        cs = np.concatenate([[0.0], np.cumsum(x ** 2)])
        e = cs[n:] - cs[:-n]
        q = np.where(e > 1e-3 * ew, c / np.sqrt(np.maximum(e * ew, 1e-9)), 0.0)
        k = int(np.argmax(q))
        return x0 + k, float(q[k])
    if len(jumps) >= 2:
        # (the loop's length is the passes' own; its start, the first jump less that, put on the best match near
        # it. A sequencer's first pass is not its later ones (the notes before the jump ring on over its first
        # beats: Toad Town's first 0.75 s past the jump match its loop start at 0.56, from 0.5 s on at 0.995), so
        # the match is looked for half a second in, and the spacing is the start when nothing matches well)
        c0 = j - (jumps[1] - jumps[0])
        if c0 < 0:
            return None
        k, q = best(max(0, c0 - int(0.05 * rate)), c0 + int(0.05 * rate), int(0.5 * rate))
        if k is None or q < 0.8 or abs(k - c0) > int(0.05 * rate):
            return c0, j, round(q, 3)
        return k, j, round(q, 3)
    # (one jump: its start is the best match anywhere before it, from half a second past the jump as above; Bowser's
    # Theme's 0.75 s right after its jump match its loop start at under 0.95, from 0.5 s on plainly)
    k, q = best(0, j - n - int(0.5 * rate), int(0.5 * rate))
    if k is None or q < 0.9:
        return None
    return k, j, round(q, 3)


def resolve(spec, pm64_dump=None):
    """a Ref for a log's file spec ("spm:...", "ss:...", "Paper Mario 64: NAME", or a path), or None"""
    spec = spec.strip()
    if spec.startswith("spm:"):
        root = spm_root()
        if not root:
            return None
        p = os.path.join(root, spec[4:].lstrip("/"))
        key = "spm|" + spec[4:].lstrip("/") + "|played"

        def spm_build():
            pcm, rate, meta = build_file(p)
            if rate == 44100:
                # (SPM's own BGM player, spsndBGMMain, sets a 44100 Hz stream's pitch to 0.5: they hold the music
                # at twice its speed, and the Speed Flower slides them back up)
                return pcm, 22050, dict(meta, played_at="half the header's 44100 Hz, as SPM's BGM player")
            return pcm, rate, meta
        pcm, rate, meta, own = _cache(key, spm_build)
    elif spec.startswith("ss:"):
        fs = ss_romfs()
        if fs is None:
            return None
        rel = spec[3:]
        key = "ss|" + rel
        pcm, rate, meta, own = _cache(key, lambda: build_bytes(fs.read(rel), rel))
    elif spec.startswith("Paper Mario 64: "):
        if not pm64_dump:
            return None
        name = re.sub(r"[^A-Za-z0-9]", "_", spec[len("Paper Mario 64: "):])
        # (the song id, then exactly its name: "*_Bowser_Battle" also matched Final and Fake Bowser Battle, and the
        # first of them, Final Bowser Battle, stood in for Bowser Battle in tour_pm64_3)
        hits = [h for h in glob.glob(os.path.join(pm64_dump, f"*_{name}.wav"))
                if re.fullmatch(r"[0-9A-Fa-f]+_" + re.escape(name) + r"\.wav", os.path.basename(h))]
        if not hits:
            return None
        w = wave.open(hits[0])
        pcm = np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").reshape(-1, 2).astype(np.float64)
        loops = [int(x) for x in open(hits[0][:-4] + ".loops").read().split()]
        meta = dict(format="PM64 sequence (the port's player, offline)", loops=False, loop_jumps=loops)
        lp = pm64_loop(pcm, loops)
        if lp is not None:
            # (the song's endless loop, found in its own render. Kept as a note, not followed: the render is the song
            # read straight through, and the game's from its start is that, sample for sample (scene_pm64's Pleasant
            # Path: 65 dB SNR at 44.48 s, its second pass). Folded at a loop, the places of later passes were matched
            # against the first pass, which a sequencer never repeats exactly (the notes before the jump ring on over
            # the loop's first beats, the jump lands on a tick), and read as jumps and unexplained windows. A row
            # renders as long as it holds a song: $TTYD_PM64_LOUDNESS)
            meta.update(song_loop_start=lp[0], song_loop_end=lp[1], loop_corr=lp[2])
        return Ref("pm64|" + name, resample(pcm, 32000), 32000, meta, np.round(pcm).astype(np.int16))
    else:
        p = spec
        if not os.path.isfile(p):
            return None
        st = os.stat(p)
        key = f"file|{os.path.abspath(p)}|{st.st_size}|{int(st.st_mtime)}"
        pcm, rate, meta, own = _cache(key, lambda: build_file(p))
    return Ref(meta["key"], pcm, rate, meta, own)


def source_tracks(source):
    """every music file of a source present on this machine, as log-style specs"""
    if source == "remake":
        d = remake_dir()
        return sorted(glob.glob(os.path.join(d, "sound", "stream", "*.opus"))) if d else []
    if source == "spm":
        r = spm_root()
        return ["spm:" + os.path.relpath(p, r).replace("\\", "/")
                for p in sorted(glob.glob(os.path.join(r, "sound", "*.brstm")))] if r else []
    if source == "ss":
        fs = ss_romfs()
        return ["ss:" + p for p in fs.list(r"\.bcstm$")] if fs else []
    return []


if __name__ == "__main__":
    import argparse
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("what", choices=["list", "info"])
    ap.add_argument("source_or_spec")
    a = ap.parse_args()
    if a.what == "list":
        for t in source_tracks(a.source_or_spec):
            print(t)
    else:
        r = resolve(a.source_or_spec)
        print(json.dumps(r.meta if r else None, indent=1))
