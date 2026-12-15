#!/usr/bin/env python3
"""Device audio check: is what a phone (or any device) plays the same music as the PC mix?

Input: a screen recording (iPhone .mp4/.mov), any video or any audio file. ffmpeg pulls out its audio at 48 kHz stereo.
There is no game log: the tracks are found by matching the recording against the audio oracle's references
(tools/port/audio_oracle.py and audio_refs.py: the decode, the matching and the loudness code are the oracle's own,
nothing is duplicated; the references are the cache in $PAPERCUT_AUDIO_REFS built from each game's own files).

Per matched track it reports: the seconds heard; loop seams passed of those heard; gaps (the music silent where the
reference is not, the underrun signature) and jumps (the place moving by other than the time: a skip or a stall);
a second copy playing; clicks (isolated high-frequency spikes the reference does not have); the level against the
reference (a warning only, the soundtracks' levels are a choice).

Sound effects over the music are tolerated: only the music is judged. A click, gap or seam near a sound effect (the
mix well over the music's own model for a few tens of ms) is not judged, as the oracle's scene rows mask them. The
capture is a digital one resampled, so it is treated as clean: nothing here needs the phone's speaker.

  audio_device_check.py check FILE [--refs DIR] [--only REGEX] [--json OUT]
  audio_device_check.py selftest RUN_DIR_OR_WAV --out DIR     a PC headless mix resampled 48>44.1>48 as a device
                                                              (must pass), then 3 dropouts and 2 clicks put in (each
                                                              must be caught)

Exit 0 pass, 1 fail, 2 no input or no references. Needs numpy and scipy (the oracle's venv), ffmpeg on the PATH.
"""
import argparse
import glob
import json
import os
import re
import subprocess
import sys
import tempfile
import wave

import numpy as np

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import audio_oracle as AO  # noqa: E402  (the oracle's matching, loudness and signal helpers)
import audio_refs as AR  # noqa: E402

RATE = AO.RATE
DEC = AO.DEC
R12 = RATE // DEC  # 12 kHz search rate

C = dict(
    coarse_win=2.0, coarse_hop=6.0,  # s: the identification pass (a whole-file search per reference)
    win=0.5, hop=0.25,  # s: tracking windows
    acquire=0.6, keep=0.5, restart_corr=0.7,
    span_ms=150.0,  # how far a place may move between windows and still be followed
    jump_ms=8.0,  # a place off the time by more: a skip or a stall
    floor_dbfs=-50.0,  # the music is judged where the model is louder than this (per 1 ms frame)
    gap_db=-26.0, gap_min_ms=10,  # the mix this far under the model, for this long: a gap
    click_x=16.0, click_floor=300.0,  # high-frequency frame energy this many times the music's and the mix's around
    sfx_x=4.0,  # a 10 ms frame with the mix this many times the music's power: a sound effect, masked +- 30 ms
    twice_gain=0.2, twice_corr=0.7, twice_far_ms=20.0,
    seam_drop=0.15,  # a seam window's correlation no worse than the track's median by more
    level_warn_db=3.0,
)


# ================================================================ input

def extract(path, out_dir):
    wav = os.path.join(out_dir, "capture48.wav")
    p = subprocess.run(["ffmpeg", "-y", "-v", "error", "-i", path, "-vn", "-ac", "2", "-ar", str(RATE),
                        "-c:a", "pcm_s16le", wav], capture_output=True, text=True)
    if p.returncode != 0 or not os.path.isfile(wav):
        raise SystemExit(f"{path}: no audio could be read ({p.stderr.strip()[:300]})")
    return wav


def read_wav(path):
    w = wave.open(path)
    return np.frombuffer(w.readframes(w.getnframes()), dtype="<i2").reshape(-1, w.getnchannels()).astype(np.float64)


def ref_name(meta):
    k = str(meta.get("key", "?"))
    parts = k.split("|")
    return os.path.basename(parts[1].replace("\\", "/")) if len(parts) > 1 else k


def load_refs(d, only=None):
    """every reference the oracle's cache holds, as the oracle's Ref (the pcm stays on disk, int16)"""
    refs = []
    for js in sorted(glob.glob(os.path.join(d, "*.json"))):
        h = js[:-5]
        try:
            meta = json.load(open(js))
            if "rate" not in meta or not os.path.exists(h + ".npy"):
                continue
            nm = ref_name(meta)
            if only and not re.search(only, nm):
                continue
            own = np.load(h + "_own.npy") if meta["rate"] != RATE and os.path.exists(h + "_own.npy") else None
            if meta["rate"] != RATE and own is None:
                continue
            ref = AR.Ref(meta["key"], np.load(h + ".npy", mmap_mode="r"), meta["rate"], meta, own)
        except (OSError, ValueError, KeyError):
            continue
        ref.name = nm
        ref.dec = ref.mono_dec(DEC)
        ref.fc = None
        refs.append(ref)
    return refs


def fc(ref, maxwin):
    if ref.fc is None:
        ref.fc = AO.FftCorr(ref.dec, maxwin)
    return ref.fc


def seg48(ref, p, n):
    return np.asarray(AO.seg(ref, p, n), dtype=np.float64)


# ================================================================ the check

def identify(m12, refs, cfg):
    """coarse pass: each reference searched (whole file) in a few windows; {ref index: [(t, place12, corr)]}"""
    hits = {}
    cw, step = int(cfg["coarse_win"] * R12), int(cfg["coarse_hop"] * R12)
    for t0 in range(0, max(1, len(m12) - cw + 1), step):
        w = m12[t0:t0 + cw]
        if len(w) < cw or 10 * np.log10(max(np.mean(w ** 2), 1e-12) / 32768.0 ** 2) < -60:
            continue
        for i, r in enumerate(refs):
            if len(r.dec) <= cw:
                continue
            k, c = fc(r, cw + 8).search(w)
            if c >= cfg["acquire"]:
                hits.setdefault(i, []).append((t0 / R12, k, c))
    return hits


def track(m12, refs, hits, cfg):
    """follow each identified reference window by window; per ref a list of (k, place12 unwrapped, place12, corr,
    state), and the events (jumps, restarts)"""
    win, hop = int(cfg["win"] * R12), int(cfg["hop"] * R12)
    span = int(cfg["span_ms"] * R12 / 1000)
    jump = cfg["jump_ms"] * R12 / 1000
    nwin = max(0, (len(m12) - win) // hop + 1)
    out, events = {}, []
    for i in hits:
        r = refs[i]
        le12 = int(round(r.loop_end / DEC)) if r.loops else None
        ls12 = int(round(r.loop_start / DEC)) if r.loops else 0
        near = [h[0] for h in hits[i]]
        place, coast, rows = None, 0, []
        for k in range(nwin):
            t = k * cfg["hop"]
            w = m12[k * hop:k * hop + win]
            if place is not None:
                c = place + hop
                p, corr = AO.local_corr(r.dec, w, c, span)
                if corr >= cfg["keep"]:
                    if abs(p - c) > jump:
                        events.append(dict(kind="jump", track=r.name, t=t, ms=round((p - c) / R12 * 1000, 1)))
                    unwrapped, coast, state = p, 0, "on"
                else:
                    coast += 1
                    state, unwrapped, corr = "coast", c, 0.0
                    if coast > 12:
                        place, state = None, "lost"
                    elif len(r.dec) > win:
                        kk, cc = fc(r, win + 8).search(w)
                        if cc >= cfg["restart_corr"] and abs(kk - c) > span:
                            events.append(dict(kind="restart", track=r.name, t=t,
                                               ms=round((kk - c) / R12 * 1000, 1)))
                            unwrapped, coast, state, corr = kk, 0, "on", cc
                if state != "lost":
                    pn = unwrapped
                    if le12 is not None and pn >= le12:
                        pn = ls12 + (pn - le12)
                    rows.append((k, unwrapped, pn, corr, state))
                    place = pn
                    continue
            if place is None and any(abs(t - h) <= cfg["coarse_win"] + 2.5 for h in near) and len(r.dec) > win:
                kk, cc = fc(r, win + 8).search(w)
                if cc >= cfg["acquire"]:
                    place = kk
                    rows.append((k, kk, kk, cc, "on"))
        if rows:
            out[i] = rows
    return out, nwin


def analyse(mix, refs, tracks, nwin, cfg, events):
    """per window: gains of the matched files fitted to the mix, then the 1 ms frames of the middle 0.25 s against the
    music's model: gaps, clicks, sound effects masked. Returns per-ref gains and the seconds of sound effects"""
    m12 = AO.mono_dec(mix)
    win, hop = int(cfg["win"] * R12), int(cfg["hop"] * R12)
    gains = {i: [] for i in tracks}
    byk = {}
    for i, rows in tracks.items():
        for row in rows:
            byk.setdefault(row[0], {})[i] = row
    sfx_s = 0.0
    fr = 48
    floor = (32768 * 10 ** (cfg["floor_dbfs"] / 20)) ** 2
    for k in range(nwin):
        on = byk.get(k)
        if not on:
            continue
        xs, ids = [], []
        for i, row in on.items():
            p = int(round(row[2]))
            sg = refs[i].dec[p:p + win]
            if len(sg) == win:
                xs.append(sg)
                ids.append(i)
        if not xs:
            continue
        g, *_ = np.linalg.lstsq(np.stack(xs, 1), m12[k * hop:k * hop + win], rcond=None)
        g = np.maximum(g, 0.0)
        for i, gi in zip(ids, g):
            if on[i][4] == "on" and gi > 0:
                gains[i].append(float(gi))
        n = int(cfg["hop"] * RATE)
        off = int((cfg["win"] - cfg["hop"]) / 2 * RATE)
        s0 = int(k * cfg["hop"] * RATE) + off
        y = mix[s0:s0 + n].mean(1)
        if len(y) < n:
            continue
        model = np.zeros(n)
        for i, gi in zip(ids, g):
            model += gi * seg48(refs[i], on[i][2] * DEC + off, n).mean(1)
        main = refs[ids[int(np.argmax(g))]].name
        nf = n // fr
        ye, me = (y[:nf * fr].reshape(nf, fr) ** 2).mean(1), (model[:nf * fr].reshape(nf, fr) ** 2).mean(1)
        # sound effects: 10 ms frames with the mix well over the music's own power, masked +- 3 frames
        e10 = 480
        n10 = n // e10
        yp = (y[:n10 * e10].reshape(n10, e10) ** 2).mean(1)
        mp = (model[:n10 * e10].reshape(n10, e10) ** 2).mean(1)
        sfx = yp > cfg["sfx_x"] * mp + floor
        mask10 = sfx.copy()
        for d in (1, 2, 3):
            mask10[d:] |= sfx[:-d]
            mask10[:-d] |= sfx[d:]
        sfx_s += float(sfx.sum()) * 0.01
        mask = np.repeat(mask10, 10)[:nf]
        mask = np.concatenate([mask, np.zeros(nf - len(mask), bool)])
        t_base = k * cfg["hop"] + off / RATE
        # gaps: the music's model loud across +-2 frames, the mix far under it, for gap_min_ms in a row
        mmin = me.copy()
        for d in (1, 2):
            mmin[d:] = np.minimum(mmin[d:], me[:-d])
            mmin[:-d] = np.minimum(mmin[:-d], me[d:])
        gapf = (mmin > floor) & (ye < mmin * 10 ** (cfg["gap_db"] / 10)) & ~mask
        run = 0
        for j in range(nf + 1):
            if j < nf and gapf[j]:
                run += 1
            else:
                if run >= cfg["gap_min_ms"]:
                    events.append(dict(kind="gap", track=main, t=round(t_base + (j - run) * 0.001, 3), ms=run))
                run = 0
        # clicks: a 1 ms frame's high frequencies far over the music's model and over the mix around it
        hy = np.diff(y, prepend=y[0])
        hm = np.diff(model, prepend=model[0])
        hye = (hy[:nf * fr].reshape(nf, fr) ** 2).mean(1)
        hme = (hm[:nf * fr].reshape(nf, fr) ** 2).mean(1)
        hmax = hme.copy()
        for d in (1, 2):
            hmax[d:] = np.maximum(hmax[d:], hme[:-d])
            hmax[:-d] = np.maximum(hmax[:-d], hme[d:])
        base = np.array([np.median(hye[max(0, j - 12):j + 13]) for j in range(nf)])
        ck = (hye > cfg["click_floor"] ** 2) & (hye > cfg["click_x"] * hmax) & (hye > cfg["click_x"] * base) & ~mask
        for j in np.nonzero(ck)[0]:
            events.append(dict(kind="click", track=main, t=round(t_base + j * 0.001, 3)))
    return gains, sfx_s


def twice_check(mix, refs, tracks, cfg, events):
    """a second copy of a matched file in what the first leaves: searched in the residual every 2 s"""
    m12 = AO.mono_dec(mix)
    w1 = int(R12)
    step = int(2 / cfg["hop"])
    byk = {}
    for i, rows in tracks.items():
        for row in rows:
            byk.setdefault(row[0], {})[i] = row
    for k in range(0, max(byk) + 1 if byk else 0, step):
        act = {i: r for i, r in byk.get(k, {}).items() if r[4] == "on"}
        t0 = int(k * cfg["hop"] * R12)
        w = m12[t0:t0 + w1]
        if not act or len(w) < w1:
            continue
        xs, ids = [], []
        for i, row in act.items():
            sg = refs[i].dec[int(round(row[2])):int(round(row[2])) + w1]
            if len(sg) == w1:
                xs.append(sg)
                ids.append(i)
        if not xs:
            continue
        A = np.stack(xs, 1)
        g, *_ = np.linalg.lstsq(A, w, rcond=None)
        res = w - A @ g
        for i, gi in zip(ids, g):
            if gi <= 0 or len(refs[i].dec) <= w1:
                continue
            kk, cc = fc(refs[i], w1 + 8).search(res)
            if cc < cfg["twice_corr"] or abs(kk - act[i][2]) / R12 * 1000 < cfg["twice_far_ms"]:
                continue
            seg2 = refs[i].dec[kk:kk + w1]
            if len(seg2) < w1:
                continue
            g2, *_ = np.linalg.lstsq(np.stack(xs + [seg2], 1), w, rcond=None)
            if g2[-1] >= cfg["twice_gain"] * max(gi, 1e-9):
                events.append(dict(kind="twice", track=refs[i].name, t=round(t0 / R12, 2),
                                   at=[round(act[i][2] * DEC / RATE, 2), round(kk * DEC / RATE, 2)]))


def check(mix, refs, cfg=C):
    """mix: 48 kHz stereo int16-scale floats. Returns the report dict"""
    m12 = AO.mono_dec(mix)
    hits = identify(m12, refs, cfg)
    events = []
    tracks, nwin = track(m12, refs, hits, cfg)
    # a reference found in a coarse window and never followed is a chance fit: drop it
    tracks = {i: rows for i, rows in tracks.items() if sum(1 for r in rows if r[4] == "on") >= 3}
    gains, sfx_s = analyse(mix, refs, tracks, nwin, cfg, events)
    twice_check(mix, refs, tracks, cfg, events)
    # a reference fitted at under 1% of the loudest one's gain is a side lobe, not a track playing
    med_g = {i: float(np.median(g)) for i, g in gains.items() if g}
    top = max(med_g.values(), default=0.0)
    tracks = {i: rows for i, rows in tracks.items() if med_g.get(i, 0.0) >= 0.01 * top}
    lu = AO.lufs(mix)
    rep = dict(seconds=round(len(mix) / RATE, 1), tracks=[], events=[], warnings=[], fails=[],
               sfx_seconds=round(sfx_s, 1), lufs=None if lu is None else round(lu, 1))
    heard = set()
    for i, rows in sorted(tracks.items(), key=lambda kv: kv[1][0][0]):
        r = refs[i]
        on = [x for x in rows if x[4] == "on"]
        heard.update(x[0] for x in on)
        t_first, t_last = on[0][0] * cfg["hop"], (on[-1][0] + 1) * cfg["hop"] + cfg["win"] - cfg["hop"]
        seams = []
        if r.loops:
            le12 = int(round(r.loop_end / DEC))
            wn = int(cfg["win"] * R12)
            cur = []
            for x in [x for x in on if x[1] < le12 <= x[1] + wn]:
                if cur and x[0] - cur[-1][0] > 1:
                    seams.append(cur)
                    cur = []
                cur.append(x)
            if cur:
                seams.append(cur)
        med = float(np.median([x[3] for x in on]))
        my = [e for e in events if e["track"] == r.name]
        sres = []
        for s in seams:
            ts = s[0][0] * cfg["hop"]
            te = (s[-1][0] + 1) * cfg["hop"] + cfg["win"]
            bad = [e for e in my if e["kind"] in ("gap", "click", "jump", "restart") and ts - 0.5 <= e["t"] <= te + 0.5]
            ok = min(x[3] for x in s) >= max(cfg["acquire"], med - cfg["seam_drop"]) and not bad
            sres.append(dict(t=round(ts + cfg["win"] / 2, 2), ok=bool(ok), why="" if ok else (
                "; ".join(sorted({e["kind"] for e in bad})) or "the music does not follow the seam")))
        gdb = 20 * np.log10(np.median(gains[i])) if gains.get(i) else None
        rep["tracks"].append(dict(
            name=r.name, first=round(t_first, 2), last=round(t_last, 2), seconds=round(len(on) * cfg["hop"], 1),
            corr=round(med, 2), seams=len(sres), seams_ok=sum(1 for s in sres if s["ok"]),
            gaps=sum(1 for e in my if e["kind"] == "gap"),
            jumps=sum(1 for e in my if e["kind"] in ("jump", "restart")),
            clicks=sum(1 for e in my if e["kind"] == "click"),
            twice=sum(1 for e in my if e["kind"] == "twice"),
            level_db=None if gdb is None else round(float(gdb), 1)))
        for s in sres:
            if not s["ok"]:
                rep["fails"].append(f"seam: {r.name} at {s['t']} s: {s['why']}")
        if gdb is not None and abs(gdb) > cfg["level_warn_db"]:
            rep["warnings"].append(f"level: {r.name} {gdb:+.1f} dB against its reference (a warning only)")
    rep["events"] = sorted(events, key=lambda e: e["t"])
    for e in rep["events"]:
        if e["kind"] == "gap":
            rep["fails"].append(f"gap: {e['track']} at {e['t']} s, {e['ms']} ms of silence in the music")
        elif e["kind"] in ("jump", "restart"):
            rep["fails"].append(f"{e['kind']}: {e['track']} at {e['t']} s, the place off by {e['ms']} ms")
        elif e["kind"] == "click":
            rep["fails"].append(f"click: {e['track']} at {e['t']} s")
        elif e["kind"] == "twice":
            rep["fails"].append(f"twice: {e['track']} a second copy at {e['t']} s (places {e['at']} s)")
    if not tracks:
        rep["fails"].append("matched: no known track heard (no references, or not Paper Cut music)")
    loud = [k for k in range(nwin)
            if AO.rms_dbfs(mix[int(k * cfg["hop"] * RATE):int((k * cfg["hop"] + cfg["win"]) * RATE)]) > -50]
    unex = [k for k in loud if k not in heard]
    rep["unmatched_seconds"] = round(len(unex) * cfg["hop"], 1)
    if loud and len(unex) > 0.25 * len(loud):
        rep["warnings"].append(f"{rep['unmatched_seconds']} s of the sound match no reference "
                               f"(sound effects, a track with no reference, or the wrong file)")
    rep["pass"] = not rep["fails"]
    return rep


def print_report(rep):
    print(f"{rep['seconds']} s, {rep['lufs']} LUFS, {rep['sfx_seconds']} s of sound effects masked")
    for t in rep["tracks"]:
        print(f"  MATCHED {t['name']}: {t['first']}-{t['last']} s ({t['seconds']} s, corr {t['corr']}), seams "
              f"{t['seams_ok']}/{t['seams']}, gaps {t['gaps']}, jumps {t['jumps']}, clicks {t['clicks']}, "
              f"second copy {t['twice']}, level {t['level_db']} dB vs reference")
    for w in rep["warnings"]:
        print("  WARN", w)
    for f in rep["fails"]:
        print("  FAIL", f)
    print("PASS" if rep["pass"] else "FAIL")


def _is48(p):
    try:
        w = wave.open(p)
        return w.getframerate() == RATE and w.getsampwidth() == 2
    except (wave.Error, EOFError):
        return False


# ================================================================ self-test

def resample_device(src_wav, out_wav):
    """48 > 44.1 > 48 kHz, as a device's output path and its recording"""
    mid = out_wav + ".44100.wav"
    for a, b, rate in ((src_wav, mid, 44100), (mid, out_wav, 48000)):
        p = subprocess.run(["ffmpeg", "-y", "-v", "error", "-i", a, "-ar", str(rate), "-c:a", "pcm_s16le", b],
                           capture_output=True, text=True)
        if p.returncode:
            raise SystemExit(p.stderr)


def write_wav(path, x):
    w = wave.open(path, "wb")
    w.setnchannels(2)
    w.setsampwidth(2)
    w.setframerate(RATE)
    w.writeframes(np.clip(np.round(x), -32768, 32767).astype("<i2").tobytes())
    w.close()


def cmd_selftest(a):
    src = a.run
    if os.path.isdir(src):
        src = os.path.join(src, "audio.wav")
    os.makedirs(a.out, exist_ok=True)
    clean = os.path.join(a.out, "device_clean.wav")
    resample_device(src, clean)
    x = read_wav(clean)
    refs = load_refs(a.refs or AR.refs_dir(), a.only)
    base = check(x, refs)
    print("--- clean device capture")
    print_report(base)
    # faults go inside one track, 2 s from its edges and clear of any other track (a fault over a track change
    # proves nothing: two files play, the model is not the mix)
    segs = []
    for t in base["tracks"]:
        parts = [(t["first"] + 2, t["last"] - 2)]
        for o in base["tracks"]:
            if o is t:
                continue
            nxt = []
            for l, h in parts:
                if o["last"] + 1 < l or o["first"] - 1 > h:
                    nxt.append((l, h))
                else:
                    if l < o["first"] - 1:
                        nxt.append((l, o["first"] - 1))
                    if h > o["last"] + 1:
                        nxt.append((o["last"] + 1, h))
            parts = nxt
        segs += [(l, h) for l, h in parts if h - l >= 3]
    total = sum(h - l for l, h in segs)
    plan = [("dropout", 0.12, 0.020), ("click", 0.30, 0), ("dropout", 0.48, 0.080), ("click", 0.66, 0),
            ("stall", 0.84, 0.040)]
    f, faults, stall = x.copy(), [], None
    for kind, share, dur in plan:
        pos, t = total * share, None
        for l, h in segs:
            if pos <= h - l:
                t = l + pos
                break
            pos -= h - l
        if t is None:
            continue
        n = int(t * RATE)
        if kind == "dropout":
            f[n:n + int(dur * RATE)] = 0
        elif kind == "click":
            f[n, :], f[n + 1, :] = 20000, -20000
        else:
            stall = (n, int(dur * RATE))  # (silence put in and the music late: an underrun that waits, then goes on)
        faults.append((kind, round(t, 3), dur))
    if stall:
        n, d = stall
        f = np.concatenate([f[:n], np.zeros((d, 2)), f[n:-d]])
    write_wav(os.path.join(a.out, "device_faults.wav"), f)
    rep = check(f, refs)
    print("--- the same capture with the faults:", faults)
    print_report(rep)
    caught = []
    for kind, t, dur in faults:
        kinds = {"dropout": ("gap",), "click": ("click",), "stall": ("gap", "jump", "restart")}[kind]
        hit = any(e["kind"] in kinds and abs(e["t"] - t) <= 0.5 for e in rep["events"])
        caught.append(hit)
        print(f"  injected {kind} at {t} s ({dur * 1000:.0f} ms): {'CAUGHT' if hit else 'MISSED'}")
    extra = [e for e in rep["events"] if not any(abs(e["t"] - t) <= 0.6 for _, t, _ in faults)]
    print(f"  events away from every fault: {len(extra)}")
    json.dump(dict(faults=faults, caught=caught, extra_events=len(extra), clean=base, faulty=rep),
              open(os.path.join(a.out, "selftest.json"), "w"), indent=1)
    good = base["pass"] and len(faults) == 5 and all(caught) and not extra and not rep["pass"]
    print("SELFTEST", "PASS" if good else "FAIL")
    return 0 if good else 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    c = sub.add_parser("check")
    c.add_argument("file")
    c.add_argument("--refs")
    c.add_argument("--only")
    c.add_argument("--json")
    s = sub.add_parser("selftest")
    s.add_argument("run")
    s.add_argument("--out", required=True)
    s.add_argument("--refs")
    s.add_argument("--only")
    a = ap.parse_args()
    if a.cmd == "selftest":
        return cmd_selftest(a)
    if not os.path.isfile(a.file):
        print("no such file", a.file)
        return 2
    with tempfile.TemporaryDirectory() as tmp:
        wav = a.file if a.file.lower().endswith(".wav") and _is48(a.file) else extract(a.file, tmp)
        mix = read_wav(wav)
        if mix.shape[1] == 1:
            mix = np.repeat(mix, 2, 1)
    refs = load_refs(a.refs or AR.refs_dir(), a.only)
    if not refs:
        print("no references in", a.refs or AR.refs_dir())
        return 2
    print(f"{len(refs)} references")
    rep = check(mix, refs)
    print_report(rep)
    if a.json:
        json.dump(rep, open(a.json, "w"), indent=1)
    return 0 if rep["pass"] else 1


if __name__ == "__main__":
    sys.exit(main())
