#!/usr/bin/env python3
"""A cheap guard for port/archipelago/ttyd_ap_data.h: its script targets are word offsets into the PC build's
scripts, lined up past Paper Cut's own lines (#ifdef TARGET_PC) by gen_ttyd_ap.py. A script edited afterwards moves
its words and the table silently points at the wrong ones (0.6.0: six US targets, master_talk's Old Letter among
them, after Paper Cut's own lines went into their scripts). Regenerating needs clang and the three Aurora builds
configured, too heavy for a lint; this only fingerprints each target script's source (EVT_BEGIN..EVT_END) as it
was when the table was made, so a later edit of one is caught by `testpass.py lint` at once.

  ap_drift.py write    (gen_ttyd_ap.py does it after writing the table)
  ap_drift.py check    exit 1 and one line per script edited since
"""
import glob
import hashlib
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
TABLE = os.path.join(ROOT, "port", "archipelago", "ttyd_ap_data.h")
PRINTS = os.path.join(ROOT, "port", "archipelago", "ttyd_ap_scripts.txt")


def _scripts():
    """the table's script targets' names ("file::script"), sorted"""
    text = open(TABLE, encoding="utf-8").read()
    return sorted(set(re.findall(r'\{"([A-Za-z0-9_]+::[A-Za-z0-9_]+)", "[a-z0-9]+", 0x[0-9A-Fa-f]+, TTYD_AP_SCRIPT', text)))


def _sources():
    out = {}
    for p in glob.glob(os.path.join(ROOT, "rels", "*", "src", "**", "*.c"), recursive=True) + \
             glob.glob(os.path.join(ROOT, "src", "**", "*.c"), recursive=True):
        out.setdefault(os.path.splitext(os.path.basename(p))[0], p)
    return out


def fingerprints():
    """{"file::script": sha1 of its EVT_BEGIN..EVT_END text, or "missing"}"""
    src, out = _sources(), {}
    for name in _scripts():
        stem, script = name.split("::")
        path = src.get(stem)
        m = None
        if path:
            m = re.search(r"\bEVT_BEGIN\(\s*" + re.escape(script) + r"\s*\)(.*?)\bEVT_END\b",
                          open(path, encoding="utf-8", errors="replace").read(), re.S)
        out[name] = hashlib.sha1(m.group(1).replace("\r\n", "\n").encode()).hexdigest()[:16] if m else "missing"
    return out


def write():
    with open(PRINTS, "w", encoding="utf-8", newline="\n") as f:
        f.write("# ap_drift.py: each script target's source as it was when ttyd_ap_data.h was generated\n")
        for k, v in fingerprints().items():
            f.write(f"{k} {v}\n")


def check():
    """the problems, one line each ([] when the table still matches its scripts)"""
    if not os.path.exists(PRINTS):
        return [f"{os.path.relpath(PRINTS, ROOT)} missing: run tools/port/ap_drift.py write after gen_ttyd_ap.py"]
    was = dict(l.split() for l in open(PRINTS, encoding="utf-8") if l.strip() and not l.startswith("#"))
    out = []
    for k, v in fingerprints().items():
        if was.get(k) != v:
            out.append(f"Archipelago target script {k} changed since ttyd_ap_data.h was made: its offsets may have "
                       f"moved; rerun tools/port/gen_ttyd_ap.py (US, JP and EU Aurora builds configured, in vcvars)")
    return out


if __name__ == "__main__":
    if sys.argv[1:] == ["write"]:
        write()
        sys.exit(0)
    bad = check()
    for b in bad:
        print(b)
    sys.exit(1 if bad else 0)
