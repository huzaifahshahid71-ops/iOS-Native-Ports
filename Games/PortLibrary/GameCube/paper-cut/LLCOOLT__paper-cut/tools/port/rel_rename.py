#!/usr/bin/env python3
"""Prepare one REL's objects for linking into the executable (TTYD_RELS_STATIC).

On the GameCube each REL is linked on its own, so different RELs (and the
DOL) may define the same global names. Linked into one executable they would
clash, so every global symbol a REL defines is renamed to rel_<area>__<name>
in all of that REL's objects (definitions and the REL's own references), and
the renamed objects are archived for a whole-archive link. References to
symbols the REL does not define (the DOL's) are left alone.

Mach-O (macOS, iOS): C names carry a leading underscore, so _name becomes
_rel_<area>__name (the C name rel_<area>__name the generated table uses), and
the archive is written in the Darwin format ld64 expects.

WebAssembly (web builds): wasm_redefine_syms.py renames the symbols and
moves the REL's data and bss segments to rel_<area>_data/rel_<area>_bss.

usage: rel_rename.py --rel NAME --out LIB [--nm llvm-nm] [--objcopy llvm-objcopy]
                     [--ar llvm-ar] OBJ...
"""
import argparse
import concurrent.futures
import hashlib
import json
import os
import subprocess
import sys

# nm and objcopy run once per object (2 x ~0.6 s each on a busy machine: 115 s for tou2's 50 objects in a row), so
# they run side by side, and an object whose input and rename map are unchanged since the last run keeps its renamed
# copy (stamp.json in the work dir). The archive is the same either way.
JOBS = max(1, min(8, os.cpu_count() or 1))

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import wasm_redefine_syms  # noqa: E402

# MH_MAGIC_64 and MH_MAGIC (as stored little-endian, and big-endian), FAT_MAGIC
MACHO_MAGICS = (b"\xcf\xfa\xed\xfe", b"\xfe\xed\xfa\xcf", b"\xce\xfa\xed\xfe", b"\xfe\xed\xfa\xce",
                b"\xca\xfe\xba\xbe")


def defined_globals(nm, obj):
    out = subprocess.run([nm, "--defined-only", "--extern-only", "--format=posix", obj],
                         capture_output=True, text=True, check=True).stdout
    names = set()
    for line in out.splitlines():
        parts = line.split()
        # posix format: name type [value [size]]; skip absolute/feature symbols
        if len(parts) >= 2 and parts[1] not in ("a", "A") and not parts[0].startswith("@"):
            names.add(parts[0])
    return names


def is_macho(obj):
    with open(obj, "rb") as f:
        return f.read(4) in MACHO_MAGICS


def is_wasm(obj):
    with open(obj, "rb") as f:
        return f.read(4) == b"\0asm"


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--rel", required=True)
    ap.add_argument("--out", required=True)
    ap.add_argument("--nm", default="llvm-nm")
    ap.add_argument("--objcopy", default="llvm-objcopy")
    ap.add_argument("--ar", default="llvm-ar")
    ap.add_argument("objs", nargs="+")
    a = ap.parse_args()

    def globals_of(obj):
        if is_wasm(obj):
            # llvm-nm crashes on some wasm objects; read the symbol table directly.
            return wasm_redefine_syms.defined_globals(obj)
        return defined_globals(a.nm, obj)

    names = set()
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        for found in pool.map(globals_of, a.objs):
            names |= found
    prefix = f"rel_{a.rel}__"
    macho = is_macho(a.objs[0])
    work = a.out + ".d"
    os.makedirs(work, exist_ok=True)
    mapfile = os.path.join(work, "rename.txt")
    lines = []
    for n in sorted(names):
        if macho and n.startswith("_"):
            lines.append(f"{n} _{prefix}{n[1:]}\n")
        else:
            lines.append(f"{n} {prefix}{n}\n")
    maptext = "".join(lines)
    with open(mapfile, "w", newline="\n") as f:
        f.write(maptext)
    maphash = hashlib.sha1(maptext.encode()).hexdigest()

    stampfile = os.path.join(work, "stamp.json")
    try:
        with open(stampfile) as f:
            old = json.load(f)
        if old.get("map") != maphash:
            old = {}
    except (OSError, ValueError):
        old = {}
    stamps = {"map": maphash, "objs": {}}

    wasm_tool = os.path.join(os.path.dirname(os.path.abspath(__file__)), "wasm_redefine_syms.py")

    def rename(job):
        i, obj = job
        dst = os.path.join(work, f"{i:04d}_{os.path.basename(obj)}")
        st = os.stat(obj)
        stamp = [os.path.abspath(obj), st.st_size, st.st_mtime_ns]
        if old.get("objs", {}).get(dst) == stamp and os.path.exists(dst):
            return dst, stamp
        if is_wasm(obj):
            # llvm-objcopy cannot rename wasm symbols, and clang ignores
            # #pragma clang section for wasm: the tool does both.
            subprocess.run([sys.executable, wasm_tool, "--data", f"rel_{a.rel}_data",
                            "--bss", f"rel_{a.rel}_bss", mapfile, obj, dst], check=True)
        else:
            subprocess.run([a.objcopy, f"--redefine-syms={mapfile}", obj, dst], check=True)
        return dst, stamp

    renamed = []
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        for dst, stamp in pool.map(rename, enumerate(a.objs)):
            renamed.append(dst)
            stamps["objs"][dst] = stamp
    with open(stampfile, "w") as f:
        json.dump(stamps, f)
    if os.path.exists(a.out):
        os.remove(a.out)
    fmt = ["--format=darwin"] if macho else []
    subprocess.run([a.ar, *fmt, "rcs", a.out, *renamed], check=True)
    return 0


if __name__ == "__main__":
    sys.exit(main())
