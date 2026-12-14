#!/usr/bin/env python3
"""Checks the remake's music as Paper Cut plays it (docs/REMAKE_MUSIC.md): every stream's loop, its seams,
its rate, and (optionally) the game's own output around its loop seams.

Everything is read in place from the player's own extracted folder; nothing is copied or written anywhere. Each Opus
file is decoded independently of the port: its packets are wrapped as an Ogg Opus stream in memory and piped through
ffmpeg (libopus) to raw PCM in memory.

  remake_music_check.py DUMP [--tracks FILE] [--md OUT] [--port-seam EXE] [--dumps DIR] [--only NAME,...]

DUMP         the extracted remake folder (the one with sound/sound.bfsar and sound/stream)
--tracks     port/src/common/remake_tracks_pc.c (default: beside this script's tree): the files Paper Cut maps
--md OUT     the per-track table as Markdown
--port-seam  the port's own Opus reader built as a seam player (tools/port/remake_music_seam.c): each loop seam it
             plays is compared sample by sample with the reference decode's ideal splice
--dumps DIR  $TTYD_REMAKE_MUSIC_DUMP's WAVs from a game run (<track>_seam<N>_<from>_<to>.wav, port/music.h): each is
             compared with the ideal splice of the same file
--all        every music stream, not only the mapped ones
--stems [INC] find the pieces the remake plays as stems (X_A, X_B... played together) and write the port's
             table of them (default port/src/common/remake_music_stems.inc; the names' keys)

Per stream it reports:
- loop: the archive's (sound.bfsar's stream info: flag, start, end) against the file's decoded length; the
  remake's Opus files carry no loop of their own (no context chunk), so a stream with no archive row loops whole
- tail: when the file runs on past its loop end (the encoder's tail), how closely that tail matches the loop's
  start (correlation; the loop points are right when it is high), and the best shift (0: sample-exact)
- seam: the jump at the splice (loop end -> loop start) against the music's own sample-to-sample steps (a click
  stands out above the 99.9th percentile)
- rate and channels, loudness (RMS dBFS), and the intro+main pairs (X_Intro... then X) the port chains
"""
import argparse
import glob
import os
import re
import struct
import subprocess
import sys
import wave

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
TREE = os.path.dirname(os.path.dirname(HERE))

# ---- sound.bfsar: stream sounds and their loops (as nx_sound_archive_pc.c reads them) ----


def read_streams(bfsar_path):
    d = open(bfsar_path, "rb").read()
    u16 = lambda o: struct.unpack_from("<H", d, o)[0]
    u32 = lambda o: struct.unpack_from("<I", d, o)[0]
    if d[:4] != b"FSAR":
        raise SystemExit(f"{bfsar_path}: not a sound archive")
    blocks = {}
    for i in range(u16(0x10)):
        blocks[u16(0x14 + i * 12)] = (u32(0x14 + i * 12 + 4), u32(0x14 + i * 12 + 8))
    so, _ = blocks[0x2000]
    io, _ = blocks[0x2001]
    sb = so + 8
    stab = sb + u32(sb + 4)
    names = []
    for i in range(u32(stab)):
        e = stab + 4 + i * 12
        off, ln = u32(e + 4), u32(e + 8)
        names.append(d[stab + off:stab + off + ln - 1].decode("latin1"))
    ib = io + 8
    st = ib + u32(ib + 4)
    out = {}
    for i in range(u32(st)):
        e = st + u32(st + 4 + i * 8 + 4)
        if u16(e + 0x0C) != 0x2201 or not (u32(e + 0x14) & 1):
            continue
        name = names[u32(e + 0x18)]
        det = e + u32(e + 0x10)
        if u16(det + 0x18) != 0x2210:
            out[name] = None
            continue
        ext = det + u32(det + 0x1C)
        typ, ls, le = struct.unpack_from("<III", d, ext)
        out[name] = dict(loops=((typ >> 8) & 0xFF) != 0, start=ls, end=le, channels=u16(det + 2), volume=d[e + 8])
    return out


# ---- Switch Opus -> PCM, independently (ffmpeg's libopus) ----


def _crc_table():
    t = []
    for i in range(256):
        r = i << 24
        for _ in range(8):
            r = ((r << 1) ^ 0x04C11DB7) & 0xFFFFFFFF if r & 0x80000000 else (r << 1) & 0xFFFFFFFF
        t.append(r)
    return t


_T = _crc_table()


def _crc(b):
    c = 0
    for x in b:
        c = ((c << 8) & 0xFFFFFFFF) ^ _T[((c >> 24) ^ x) & 0xFF]
    return c


def _page(seq, gran, flags, packets):
    lac = b""
    for p in packets:
        n = len(p)
        while n >= 255:
            lac += b"\xff"
            n -= 255
        lac += bytes([n])
    pg = b"OggS" + bytes([0, flags]) + struct.pack("<qII", gran, 1, seq) + b"\0\0\0\0" + bytes([len(lac)]) + lac
    pg += b"".join(packets)
    return pg[:22] + struct.pack("<I", _crc(pg)) + pg[26:]


def _toc_samples(p):
    c, s = p[0] >> 3, p[0] & 3
    per = (480, 960, 1920, 2880)[c & 3] if c < 12 else ((480, 960)[c & 1] if c < 16 else (120, 240, 480, 960)[c & 3])
    return per * (1 if s == 0 else 2 if s in (1, 2) else (p[1] & 0x3F))


def opus_info(path):
    d = open(path, "rb").read()
    if struct.unpack_from("<I", d, 0)[0] != 0x80000001:
        raise ValueError("not Switch Opus")
    ch, rate = d[9], struct.unpack_from("<I", d, 0x0C)[0]
    data, ctx, skip = struct.unpack_from("<I", d, 0x10)[0], struct.unpack_from("<I", d, 0x18)[0], struct.unpack_from("<H", d, 0x1C)[0]
    size = struct.unpack_from("<I", d, data + 4)[0]
    at, end, pk = data + 8, data + 8 + size, []
    while at + 8 <= end:
        n = struct.unpack_from(">I", d, at)[0]
        if n == 0 or n > end - at - 8:
            break
        pk.append(d[at + 8:at + 8 + n])
        at += 8 + n
    return dict(channels=ch, rate=rate, skip=skip, context=ctx, packets=pk)


def decode(path):
    info = opus_info(path)
    head = b"OpusHead" + bytes([1, info["channels"]]) + struct.pack("<HIhB", info["skip"], 48000, 0, 0)
    tags = b"OpusTags" + struct.pack("<I", 4) + b"chk " + struct.pack("<I", 0)
    pages = [_page(0, 0, 2, [head]), _page(1, 0, 0, [tags])]
    gran, seq, cur, pk = 0, 2, [], info["packets"]
    for i, p in enumerate(pk):
        gran += _toc_samples(p)
        cur.append(p)
        if len(cur) >= 50 or i == len(pk) - 1:
            pages.append(_page(seq, gran, 4 if i == len(pk) - 1 else 0, cur))
            seq += 1
            cur = []
    # (the file's own channels: ffmpeg's own up-mix of a mono file came out near silent; mono is doubled here, as the
    # port does)
    r = subprocess.run(["ffmpeg", "-v", "error", "-f", "ogg", "-i", "pipe:0", "-f", "s16le", "pipe:1"],
                       input=b"".join(pages), capture_output=True)
    if r.returncode != 0:
        raise ValueError("ffmpeg: " + r.stderr.decode(errors="replace").strip())
    pcm = np.frombuffer(r.stdout, dtype="<i2").reshape(-1, info["channels"]).astype(np.float64)
    pcm = np.repeat(pcm, 2, axis=1) if info["channels"] == 1 else pcm[:, :2]
    return pcm, info


# ---- the measures ----


def tail_match(x, ls, le, m=9600):
    """the file's tail past its loop end against its loop's start: (correlation, best shift) or None"""
    if le + m > len(x) or ls + m > len(x):
        return None
    a = x[le:le + m].mean(1)
    best, berr = 0, None
    for s in range(-400, 401):
        if ls + s < 0:
            continue
        err = np.mean((a - x[ls + s:ls + s + m].mean(1)) ** 2)
        if berr is None or err < berr:
            best, berr = s, err
    b = x[ls:ls + m].mean(1)
    c = float(np.corrcoef(a, b)[0, 1]) if a.std() > 1 and b.std() > 1 else 1.0
    return c, best


def splice_step(x, ls, le, k=32):
    """the splice against the file's own continuation (its tail past the loop end): the largest difference over the
    first k frames after the seam, in units of the music's own 99.9th-percentile sample-to-sample step; None with no
    tail"""
    if le + k > len(x):
        return None
    d = float(np.abs(x[ls:ls + k] - x[le:le + k]).max())
    st = np.abs(np.diff(x[le - 4800:le + 4800], axis=0)).max(1)
    return d / max(float(np.percentile(st, 99.9)), 1.0)


def seam_jump(before, after):
    """the splice's jump (first sample after against the line through the last two before), in units of the
    music's own 99.9th-percentile second difference around it"""
    pred = 2 * before[-1] - before[-2]
    jump = float(np.max(np.abs(after[0] - pred)))
    ctx = np.concatenate([before[-4800:], after[:4800]])
    dd = np.abs(np.diff(ctx, n=2, axis=0)).max(1)
    p = float(np.percentile(dd, 99.9)) if len(dd) else 1.0
    return jump / max(p, 1.0)


def rms_db(x):
    r = np.sqrt(np.mean(x ** 2)) if len(x) else 0
    return 20 * np.log10(max(r, 1e-9) / 32768.0)


def name_key(name):
    """a name's key, as the port's tables keep the remake's names (port/include/port/remake_names.h: "#h" + the
    64-bit FNV-1a of the name)"""
    h = 0xCBF29CE484222325
    for b in name.encode("latin1"):
        h = ((h ^ b) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return "#h%016x" % h


def mapped_files(tracks_c, files):
    """the files the map names (its rows hold keys: each made the folder's name again), and their game tracks"""
    text = open(tracks_c, encoding="utf-8").read()
    names = {name_key(n): n for n in files}
    out = {}
    for m in re.finditer(r'T\("(BGM_[A-Z0-9_]+)",\s*"([^"]+)"', text):
        out.setdefault(names.get(m.group(2), m.group(2)), []).append(m.group(1))
    return out


def game_kind(bgm):
    return "jingle" if bgm.startswith(("BGM_FF_", "BGM_BATTLE_")) else "loop"


def port_full(exe, path):
    r = subprocess.run([exe, "full", path], capture_output=True)
    return np.frombuffer(r.stdout, dtype="<i2").reshape(-1, 2).astype(np.float64)


def port_seam(exe, path, ls, le, n=24000):
    r = subprocess.run([exe, "seam", path, str(ls), str(le), str(n), str(n)], capture_output=True)
    return np.frombuffer(r.stdout, dtype="<i2").reshape(-1, 2).astype(np.float64)


# ---- stems: a piece the remake plays as several files at once ----


def stem_measures(x):
    """(silent share in 0.1 s windows, share of the energy below 250 Hz) of a decoded file"""
    m = x.mean(1)
    w = 4800
    k = len(m) // w
    silent = float(np.mean(np.abs(m[:k * w]).reshape(k, w).max(1) < 30)) if k else 0.0
    seg = m[min(len(m) // 4, 480000):min(len(m), 480000 + 48000 * 30)]
    spec = np.abs(np.fft.rfft(seg)) ** 2
    f = np.fft.rfftfreq(len(seg), 1 / 48000)
    total = spec.sum()
    return silent, float(spec[f < 250].sum() / total) if total > 0 else 0.0


# families whose stems add up in order (each later part adds more Punies): X_C plays with A and B (keys)
CUMULATIVE = {"#h9da65000155d4cb3"}


def find_stems(streams, files, out_inc):
    """Families X_A, X_B... with the same archive loop. A member that can't stand alone (silent for over 3% of its
    0.1 s windows, or under 3% of its energy below 250 Hz: a lead line with no bass, a bass line alone) is a stem:
    it plays with the members that share no part with it or each other (|correlation| < 0.2). Variants (whole
    mixes of the same music, correlated) stay apart, and a member that stands alone plays alone. Writes the
    port's table (remake_music_pc.c's kStems)."""
    fam = {}
    for name in files:
        m = re.match(r"(.+)_([A-Z])$", name)
        if m and name in streams and streams[name]:
            s = streams[name]
            fam.setdefault((m.group(1), s["loops"], s["start"], s["end"]), []).append(name)
    rows = []
    for (base, _, ls, le), mem in sorted(fam.items()):
        if len(mem) < 2:
            continue
        mem = sorted(mem)
        xs = {n: decode(files[n])[0] for n in mem}
        m = min(len(x) for x in xs.values())
        a, b = min(48000 * 10, m // 4), min(48000 * 40, m)
        c = np.corrcoef([xs[n][a:b].mean(1) for n in mem])
        meas = {n: stem_measures(xs[n]) for n in mem}
        alone = [n for n in mem if meas[n][0] > 0.03 or meas[n][1] < 0.03]
        print(f"{base} loop {ls}-{le}: " + ", ".join(f"{n[-1]} silent {100 * meas[n][0]:.0f}% bass "
                                                      f"{100 * meas[n][1]:.0f}%" for n in mem))
        print("   correlation " + str(np.round(c, 2).tolist()))
        for i, n in enumerate(mem):
            if name_key(base) in CUMULATIVE:
                group = [n] + mem[:i]
            else:
                ch = [i]
                for j in range(len(mem)):
                    if j != i and all(abs(c[j, k]) < 0.2 for k in ch):
                        ch.append(j)
                group = [mem[k] for k in ch] if n in alone else [n]
            if len(group) > 1:
                peak = np.abs(sum(xs[g][:m] for g in group)).max()
                rows.append((n, "".join(g[-1] for g in group[1:])))
                print(f"   {n}: with {rows[-1][1]} (peak of the mix {peak:.0f})")
        sys.stdout.flush()
        del xs
    if out_inc:
        with open(out_inc, "w", encoding="utf-8", newline="\n") as f:
            f.write("/* remake_music_pc.c's kStems: written by tools/port/remake_music_check.py DUMP --stems "
                    "(the names' keys: port/include/port/remake_names.h) */\n")
            for n, w in rows:
                f.write(f'    {{"{name_key(n)}", "{w}"}},\n')
            if not rows:
                f.write('    {"", ""},\n')
    return rows


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--stems", nargs="?", const=os.path.join(TREE, "port", "src", "common",
                                                             "remake_music_stems.inc"),
                    help="find the pieces in stems and write the port's table (default: "
                         "port/src/common/remake_music_stems.inc)")
    ap.add_argument("dump")
    ap.add_argument("--tracks", default=os.path.join(TREE, "port", "src", "common", "remake_tracks_pc.c"))
    ap.add_argument("--md")
    ap.add_argument("--port-seam")
    ap.add_argument("--dumps")
    ap.add_argument("--all", action="store_true")
    ap.add_argument("--only")
    a = ap.parse_args()
    sound = os.path.join(a.dump, "sound")
    streams = read_streams(os.path.join(sound, "sound.bfsar"))
    files = {}
    for p in glob.glob(os.path.join(sound, "stream", "*.opus")):
        base = os.path.basename(p)[:-5]
        for tail in ("_opus_f", "_opus"):
            if base.endswith(tail):
                base = base[: -len(tail)]
                break
        files[base] = p
    if a.stems:
        find_stems(streams, files, a.stems)
        return 0
    mapped = mapped_files(a.tracks, files)
    # the archive against the folder
    no_file = sorted(n for n in streams if n not in files)
    no_row = sorted(n for n in files if n not in streams)
    print(f"sound.bfsar: {len(streams)} stream sounds, {sum(1 for v in streams.values() if v and v['loops'])} loop, "
          f"{sum(1 for v in streams.values() if v and not v['loops'])} play once; folder: {len(files)} Opus files")
    print(f"  archive rows with no file: {len(no_file)} {no_file[:8]}")
    print(f"  files with no archive row (they loop whole): {len(no_row)} {no_row[:8]}")
    want = sorted(files) if a.all else sorted(mapped)
    if a.only:
        want = [w for w in want if w in a.only.split(",")]
    rows = []
    for name in want:
        path = files.get(name)
        row = dict(name=name, bgm=",".join(sorted(set(mapped.get(name, [])))), problems=[], notes=[])
        rows.append(row)
        if path is None:
            row["problems"].append("no file in the folder")
            continue
        try:
            x, info = decode(path)
        except ValueError as e:
            row["problems"].append(str(e))
            continue
        n = len(x)
        row["length"] = n
        row["rate"] = info["rate"]
        row["channels"] = info["channels"]
        row["db"] = rms_db(x)
        if info["rate"] != 48000:
            row["notes"].append(f"header rate {info['rate']} (Opus decodes at 48000)")
        if info["channels"] not in (1, 2):
            row["problems"].append(f"{info['channels']} channels")
        if info["context"]:
            row["notes"].append("has a context chunk")
        s = streams.get(name)
        kinds = {game_kind(b) for b in mapped.get(name, [])}
        if s is None:
            row["loop"] = "whole (no archive row)"
            if "loop" in kinds:
                row["problems"].append("no archive loop: loops whole")
            continue
        if not s["loops"]:
            row["loop"] = "once"
            if "loop" in kinds and not name.endswith(("_Intro", "_Win")) and "_Intro_" not in name:
                row["notes"].append("the game's track loops; the remake's plays once (the port follows the remake)")
            continue
        ls, le = s["start"], s["end"]
        row["loop"] = f"{ls}-{le}"
        if not (0 <= ls < le):
            row["problems"].append(f"loop {ls}-{le} empty")
            continue
        if le > n:
            row["problems"].append(f"loop end {le} past the file's {n} frames")
            continue
        if "jingle" in kinds:
            row["notes"].append("the game's track is a jingle (plays once); the remake's loops")
        t = tail_match(x, ls, le)
        if t is not None:
            row["tail"] = t
            if t[1] != 0 and t[0] > 0.9:
                row["problems"].append(f"tail best at shift {t[1]}")
        j = splice_step(x, ls, le)
        if j is None:
            j = seam_jump(x[le - 4800:le], x[ls:ls + 4800])
            row["notes"].append("no tail past its loop end: the seam judged by the jump alone")
        row["jump"] = j
        if j > 1.0:
            row["problems"].append(f"seam jump {j:.2f}x the music's own step")
        if a.port_seam:
            # the port's seam against the port's own decode spliced (its seek is exact) and its decode against the
            # reference's (its decoder is right)
            N = 24000
            y = port_seam(a.port_seam, path, ls, le, N)
            full = port_full(a.port_seam, path)
            ideal = np.concatenate([full[le - N:le], full[ls:ls + N]])
            if len(y) != len(ideal) or len(full) != n:
                row["problems"].append(f"port seam: {len(y)} frames, not {len(ideal)}; its decode {len(full)}, not {n}")
            else:
                d = y - ideal
                dec = full - x
                row["port"] = (float(np.sqrt(np.mean(d[N:N + 4800] ** 2))), float(np.abs(d[N - 480:N + 480]).max()),
                               float(np.sqrt(np.mean(dec ** 2))))
                if row["port"][0] > 2 or row["port"][1] > 64:
                    row["problems"].append(f"port seam differs from its own decode (rms {row['port'][0]:.1f}, max "
                                           f"{row['port'][1]:.0f})")
                # (Opus decoders agree to a quality bound, not bit for bit: RFC 6716's float reference and a current
                # libopus differ by a few LSB; a real fault (a wrong channel, a dropped packet) is tens of dB worse)
                snr = 20 * np.log10(max(float(np.sqrt(np.mean(x ** 2))), 1e-9) / max(row["port"][2], 1e-9))
                row["port"] = row["port"] + (snr,)
                if snr < 35:
                    row["problems"].append(f"port decode differs from the reference ({snr:.0f} dB SNR)")
    # intro + main pairs the port chains (battle intros; X_Intro_* then X)
    pairs = []
    for name in want:
        m = re.match(r"(.+?)_Intro(_Mario|_Enemy)?$", name)
        if m and m.group(1) in files and name in files:
            pairs.append((name, m.group(1)))
    for intro, main in pairs:
        xi, _ = decode(files[intro])
        xm, _ = decode(files[main])
        j = seam_jump(xi[-4800:], xm[:4800])
        for r in rows:
            if r["name"] == intro:
                r["chain"] = (main, j)
                if j > 1.5:
                    r["problems"].append(f"into {main}: jump {j:.2f}x")
    # a game run's seams
    if a.dumps:
        for w in sorted(glob.glob(os.path.join(a.dumps, "*_seam*_*_*.wav"))):
            m = re.match(r"(?:Remake__)?(.+)_seam(\d+)_(\d+)_(\d+)\.wav$", os.path.basename(w))
            if not m:
                continue
            name = re.sub(r"^_h([0-9a-f]{16})", r"#h\1", m.group(1))  # (the dump's file name: '#' made '_')
            keyed = {name_key(n + t): n for n in files for t in ("_opus", "_opus_f")}
            name = keyed.get(name, name)  # (the game names a remake file by its key)
            for tail in ("_opus_f", "_opus"):
                if name.endswith(tail):
                    name = name[: -len(tail)]
            if name not in files:
                print(f"{os.path.basename(w)}: no file {name}")
                continue
            frm, to = int(m.group(3)), int(m.group(4))
            ww = wave.open(w)
            y = np.frombuffer(ww.readframes(ww.getnframes()), dtype="<i2").reshape(-1, 2).astype(np.float64)
            x, _ = decode(files[name])
            before = min(len(y) // 2, frm)  # (the game writes 2 s each side: port/music.h)
            src_main = x
            if to == 0 and frm != 0:
                print(f"{os.path.basename(w)}: an intro's end into its music (checked by the pairs above)")
                continue
            ideal = np.concatenate([x[frm - before:frm], x[to:to + len(y) - before]])
            d = y[:len(ideal)] - ideal
            print(f"{os.path.basename(w)}: game output vs the ideal splice: rms {np.sqrt(np.mean(d ** 2)):.2f}, "
                  f"max {np.abs(d).max():.0f} ({'PASS' if np.sqrt(np.mean(d ** 2)) < 8 else 'FAIL'})")
    # report
    lines = ["| File | Plays for | Frames | Loop | Tail match | Seam jump | Port: seam rms vs its own decode, decode SNR vs reference | dBFS | Verdict | Notes |",
             "|---|---|---|---|---|---|---|---|---|---|"]
    npass = nfail = 0
    for r in rows:
        ok = not r["problems"]
        npass += ok
        nfail += not ok
        tail = f"{r['tail'][0]:.3f} @{r['tail'][1]}" if "tail" in r else ""
        jump = f"{r['jump']:.2f}" if "jump" in r else (f"{r['chain'][1]:.2f} into main" if "chain" in r else "")
        port = f"seam {r['port'][0]:.2f}, decode {r['port'][3]:.0f} dB" if "port" in r else ""
        lines.append(f"| {r['name']} | {r['bgm']} | {r.get('length', '')} | {r.get('loop', '')} | {tail} | {jump} | "
                     f"{port} | {r.get('db', 0):.1f} | {'PASS' if ok else 'FAIL'} | "
                     f"{'; '.join(r['problems'] + r['notes'])} |")
    text = "\n".join(lines)
    print(text)
    print(f"\n{npass} PASS, {nfail} FAIL of {len(rows)}")
    if a.md:
        open(a.md, "w", encoding="utf-8").write(text + f"\n\n{npass} PASS, {nfail} FAIL of {len(rows)}\n")
    return 1 if nfail else 0


if __name__ == "__main__":
    sys.exit(main())
