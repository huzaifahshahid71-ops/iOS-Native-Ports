#!/usr/bin/env python3
"""Every remake music file against what Paper Cut mixes for it (docs/REMAKE_MUSIC.md; the remake_music_audit row).

The game writes what it would mix for each of the folder's remake music files ($TTYD_REMAKE_MUSIC_AUDIT=<file>,
remake_music_pc.c portRemakeMusicAuditFrame): its loop, whether it plays once, its own volume and every file mixed
with it. This checks that against the remake's own data, read here on its own from the tester's extracted folder
(nothing copied, nothing written but the verdict):

- the files: sound/stream/BGM_*_opus.opus (not the original-sound set, BGM/O)
- the loops: sound/sound.bfsar's stream sounds (remake_music_check.read_streams): a looping sound's start and end,
  in 48 kHz samples, must be the file's loop as mixed; a sound that plays once must not loop
- the parts played together: the Sound Gallery's groups in the music's voice file in sound/data/voice (s_voiceData_SG_<X>:
  the files the remake's gallery plays together as one piece). A group named after one of its files is that file's
  whole piece: every other file of it (but a battle's intro, laid over the start by the battle's own path) must be
  mixed with it, at a gain above nothing. A file mixed with one that no group of it names fails, but for the
  remake's own syncs the game code makes (Rogueport's town stems, the Waltz: listed below with why). A group named
  after none of its files (SG_<X>_A2, the whole piece) must be mixed whole on the file the game's track plays (the
  port's map, remake_tracks_pc.c): a pair the wrong way round (the other file given it) fails

  remake_music_audit.py AUDIT --remake DIR [--verdict OUT] [--md OUT]   (or --audit AUDIT)
  remake_music_audit.py --data-only --remake DIR      the groups and loops alone (no game run)

Exit 0 all match, 1 a mismatch, 2 no input. OUT gets "PASS ..." or "FAIL ..." and the mismatches.
"""
import argparse
import glob
import io
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)

# the remake's syncs its game code makes, not its gallery groups, by the files' keys (port/remake_names.h: the
# remake's names are never written here): (file, member) -> why
SYNCED = {
    ("#he03a73a4ee66f031", "#he03a71a4ee66eccb"): "Rogueport's town: Podley's stem, faded in at his doors",
    ("#he03a73a4ee66f031", "#he03a76a4ee66f54a"): "Rogueport's town: the shops' stem, faded in at their doors",
    ("#he03a73a4ee66f031", "#h92eed9279d0e9362"): "Rogueport's town: the harbour's stem after Fair Winds",
    ("#h359ecae709c16466", "#h359ecde709c1697f"): "the Waltz's parts, synced by the remake's ctrl_bgm",
    ("#h359ecae709c16466", "#h359ecce709c167cc"): "the Waltz's parts, synced by the remake's ctrl_bgm",
    ("#h359ecae709c16466", "#h359ecbe709c16619"): "the Waltz's parts, synced by the remake's ctrl_bgm",
    ("#h359ec9e709c162b3", "#h359ecde709c1697f"): "the Waltz's parts, synced by the remake's ctrl_bgm",
    ("#h359ec9e709c162b3", "#h359ecce709c167cc"): "the Waltz's parts, synced by the remake's ctrl_bgm",
    ("#h359ec9e709c162b3", "#h359ecbe709c16619"): "the Waltz's parts, synced by the remake's ctrl_bgm",
}


def key(name):
    """a remake name's key, as port/src/common/remake_names_pc.c makes it (FNV-1a, 64 bits)"""
    v = 0xCBF29CE484222325
    for c in name.encode():
        v = ((v ^ c) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return "#h%016x" % v


MUSIC_VOICES = "#h638a2baca91c3f24"  # (the voice file of the music: sound/data/voice/<it>.elf.zst)


def is_intro(name):
    return re.search(r"_intro(_|$)", name, re.I) is not None


def read_groups(remake):
    """{group name (without SG_): [member file names]} from the BGM voice file's s_voiceData_SG_<X> tables (0x200-byte
    rows, the member's name at +0x08)"""
    try:
        from compression import zstd
        from elftools.elf.elffile import ELFFile
        from elftools.elf.relocation import RelocationSection
    except ImportError as e:
        sys.exit(f"remake_music_audit: needs Python 3.14+ (compression.zstd) and pyelftools: {e}")
    found = [q for q in glob.glob(os.path.join(remake, "sound", "data", "voice", "*.elf.zst"))
             if key(os.path.basename(q)[:-len(".elf.zst")]) == MUSIC_VOICES]
    if not found:
        sys.exit("remake_music_audit: the remake's music voice file isn't in sound/data/voice")
    p = found[0]
    e = ELFFile(io.BytesIO(zstd.decompress(open(p, "rb").read())))
    syms = list(e.get_section_by_name(".symtab").iter_symbols())
    rel = {}
    for s in e.iter_sections():
        if isinstance(s, RelocationSection):
            for r in s.iter_relocations():
                rel[(s["sh_info"], r["r_offset"])] = (syms[r["r_info_sym"]], r["r_addend"])
    cache = {}

    def data(i):
        if i not in cache:
            cache[i] = e.get_section(i).data()
        return cache[i]

    def string_at(sec, off):
        k = rel.get((sec, off))
        if not k or not isinstance(k[0]["st_shndx"], int):
            return ""
        d, o = data(k[0]["st_shndx"]), k[0]["st_value"] + k[1]
        return d[o:d.index(b"\0", o)].decode("latin1")

    groups = {}
    for y in syms:
        m = re.search(r"s_voiceData_SG_(.+)E$", y.name)
        if not m or not isinstance(y["st_shndx"], int) or y["st_size"] < 0x200:
            continue
        rows = range(y["st_value"], y["st_value"] + y["st_size"] - 0x1FF, 0x200)
        groups[m.group(1)] = [string_at(y["st_shndx"], r + 8) for r in rows]
    return groups


def read_loops(remake):
    import remake_music_check as R
    return R.read_streams(os.path.join(remake, "sound", "sound.bfsar"))


def stream_files(remake):
    out = {}
    for p in glob.glob(os.path.join(remake, "sound", "stream", "BGM_*_opus.opus")):
        out[os.path.basename(p)[:-len("_opus.opus")]] = p
    return out


def expected(files, groups):
    """{file: (members its own group plays with it, members any group of it plays with it)}"""
    exp = {}
    for f in files:
        own, any_ = set(), set()
        for g, members in groups.items():
            if g.startswith("BGM_O_") or f not in members:
                continue
            others = {m for m in members if m != f and not is_intro(m)}
            any_ |= others
            if g == f:
                own |= others
        exp[f] = (own, any_)
    return exp


def mapped_files(files, tracks_c=None):
    """{remake file: [the game's tracks it plays for]}: the port's map (remake_tracks_pc.c's T rows, the files by their
    keys), matched to the folder's files by key"""
    tracks_c = tracks_c or os.path.join(os.path.dirname(os.path.dirname(HERE)), "port", "src", "common",
                                        "remake_tracks_pc.c")
    by_key = {key(f): f for f in files}
    out = {}
    for bgm, k in re.findall(r'T\("([^"]+)",\s*"(#h[0-9a-f]{16})"', open(tracks_c, encoding="utf-8").read()):
        if k in by_key:
            out.setdefault(by_key[k], [])
            if bgm not in out[by_key[k]]:
                out[by_key[k]].append(bgm)
    return out


def parse_audit(path):
    head, rows = "", {}
    for line in open(path, encoding="utf-8", errors="replace"):
        line = line.rstrip("\n")
        if line.startswith("#"):
            head = line
            continue
        parts = line.split("\t")
        name = re.sub(r"_opus$", "", parts[0], flags=re.I)
        if len(parts) >= 2 and parts[1] == "FAIL":
            rows[name] = dict(fail=parts[2] if len(parts) > 2 else "")
            continue
        if len(parts) < 6:
            continue
        stems = {}
        for item in filter(None, parts[5].split(",")):
            m = re.match(r"(.+?)(?:_opus)?(?:\.opus|\.lopus)?:([0-9.]+)(\+once)?$", item, re.I)
            if m:
                stems[m.group(1)] = (float(m.group(2)), bool(m.group(3)))
        rows[name] = dict(start=int(parts[1]), end=int(parts[2]), once=int(parts[3]), vol=float(parts[4]),
                          stems=stems)
    return head, rows


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("audit", nargs="?")
    ap.add_argument("--audit", dest="audit_file", help="the audit file (over the positional one: a testpass mid_gen "
                    "row hands its script a destination first)")
    ap.add_argument("--remake", default=os.environ.get("PAPERCUT_REMAKE_DIR", ""))
    ap.add_argument("--verdict")
    ap.add_argument("--md")
    ap.add_argument("--data-only", action="store_true")
    a = ap.parse_args()
    if not a.remake or not os.path.isdir(os.path.join(a.remake, "sound")):
        print("remake_music_audit: no extracted remake folder (--remake or $PAPERCUT_REMAKE_DIR)")
        sys.exit(2)
    files = stream_files(a.remake)
    groups = read_groups(a.remake)
    loops = read_loops(a.remake)
    exp = expected(files, groups)
    layered = sorted(f for f, (own, _) in exp.items() if own)
    print(f"remake data: {len(files)} BGM files, {len(groups)} Sound Gallery groups, {len(layered)} files whose own "
          f"group plays other files with them")
    if a.data_only:
        for f in layered:
            print(f"  {f}: {', '.join(sorted(exp[f][0]))}")
        return
    if a.audit_file:
        a.audit = a.audit_file
    if not a.audit or not os.path.exists(a.audit):
        print(f"remake_music_audit: no audit file {a.audit!r} (the game's $TTYD_REMAKE_MUSIC_AUDIT)")
        sys.exit(2)
    head, rows = parse_audit(a.audit)
    fails, notes = [], []
    if "tables read" not in head or re.search(r"\b0 stem rows", head):
        fails.append(f"the sound tables: {head.lstrip('# ')} (the music's stems can't come from them)")
    stems_ok = loops_ok = 0
    for f in sorted(files):
        r = rows.get(f)
        if r is None:
            fails.append(f"{f}: not in the audit (the folder's scan left it out)")
            continue
        if "fail" in r:
            fails.append(f"{f}: can't be opened: {r['fail']}")
            continue
        own, any_ = exp[f]
        got = r["stems"]
        bad = False
        for m in sorted(own):
            if m not in got:
                fails.append(f"{f}: missing {m} (its Sound Gallery group SG_{f} plays them together)")
                bad = True
            elif got[m][0] <= 0.0:
                fails.append(f"{f}: {m} mixed at gain {got[m][0]}")
                bad = True
        for m in sorted(got):
            if m in own:
                continue
            if m in any_:
                notes.append(f"{f}: with {m} (a Sound Gallery group has both)")
            elif (key(f), key(m)) in SYNCED:
                notes.append(f"{f}: with {m} ({SYNCED[(key(f), key(m))]})")
            elif is_intro(m) or m.startswith("FF_"):
                notes.append(f"{f}: with {m} (laid over its start)")
            else:
                fails.append(f"{f}: mixed with {m}, which no Sound Gallery group of it has")
                bad = True
        stems_ok += not bad
        s = loops.get(f, "none")
        if s == "none" or s is None or not s["loops"]:
            if r["end"] != 0 and not r["once"]:
                fails.append(f"{f}: loops {r['start']}-{r['end']}, but the remake's sound archive plays it once")
            else:
                loops_ok += 1
        elif r["once"] or r["end"] == 0:
            fails.append(f"{f}: plays once, but the remake loops it at {s['start']}-{s['end']}")
        elif r["start"] != s["start"] or r["end"] != s["end"]:
            fails.append(f"{f}: loops {r['start']}-{r['end']}, the remake at {s['start']}-{s['end']}")
        else:
            loops_ok += 1
    # the gallery's whole pieces named after none of their files (SG_<X>_A2: the piece is its files together): the
    # file the game's track plays (the port's map, remake_tracks_pc.c) must be mixed with the group's others. A pair
    # the wrong way round (the other file given this one) left the track's own file alone: Fahr Outpost's
    mapped = mapped_files(files)
    whole = sorted(g for g in groups if not g.startswith("BGM_O_") and g not in files and
                   any(m in files for m in groups[g]))
    for g in whole:
        members = [m for m in groups[g] if not is_intro(m)]
        played = [m for m in members if m in mapped]
        if not played:
            notes.append(f"SG_{g} ({', '.join(members)}): no game track plays its files")
            continue
        for f in played:
            got = rows.get(f, {}).get("stems", {})
            lack = [m for m in members if m != f and m not in got]
            if not lack:
                notes.append(f"SG_{g}: {f} (played for {', '.join(mapped[f])}) with {', '.join(m for m in members if m != f)}")
                continue
            back = [m for m in lack if f in rows.get(m, {}).get("stems", {})]
            if back:
                fails.append(f"{f} (played for {', '.join(mapped[f])}): the pair runs the wrong way, {', '.join(back)} "
                             f"is given {f} but {f} isn't given it (its gallery group SG_{g} plays them together)")
            others = [m for m in lack if m not in back]
            if others:
                fails.append(f"{f} (played for {', '.join(mapped[f])}): missing {', '.join(others)} (its gallery group "
                             f"SG_{g} plays them together)")
    n = len(files)
    summary = (f"{n} remake music files: stems {stems_ok}/{n} as the remake's groups ({len(layered)} with parts "
               f"played together), loops {loops_ok}/{n} as its sound archive")
    verdict = ("PASS " if not fails else f"FAIL ({len(fails)} mismatches) ") + summary
    print(verdict)
    for x in fails:
        print("  FAIL " + x)
    for x in notes:
        print("  note " + x)
    if a.verdict:
        with open(a.verdict, "w", encoding="utf-8") as v:
            v.write(verdict + "\n" + "".join(f"FAIL {x}\n" for x in fails) + "".join(f"note {x}\n" for x in notes))
    if a.md:
        with open(a.md, "w", encoding="utf-8") as m:
            m.write(f"# Remake music audit\n\n{verdict}\n\n| file | loop | mixed with |\n|---|---|---|\n")
            for f in sorted(files):
                r = rows.get(f, {})
                m.write(f"| {f} | {r.get('start', '')}-{r.get('end', '')}{' once' if r.get('once') else ''} | "
                        f"{', '.join(sorted(r.get('stems', {})))} |\n")
    sys.exit(1 if fails else 0)


if __name__ == "__main__":
    main()
