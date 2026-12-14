#!/usr/bin/env python3
"""Check that files hold no console keys (docs/RELEASING.md, "Nothing from the disc").

  check_no_keys.py FILE... [--quiet]
  check_no_keys.py --zero FILE...    (zero any found, in place: cmake/NodNoKeys.cmake's copy of nod's package)

Paper Cut never ships, uses or asks for console keys. nod, Aurora's disc reader, embeds the Wii common keys;
our builds take it with them zeroed (cmake/NodNoKeys.cmake), and this check makes sure: every 16-byte window of
every file given is compared with the keys, by SHA-256 (only the hashes are here, never the keys). Exit 1 and the
file and offset of any found; tools/port/release.py runs it on every file of every package.

Fast enough for a release's packages: a window is hashed only where the keys could be. None of the six keys holds
a 0x00 or 0xff byte or two equal bytes side by side (checked when the hashes were taken), so windows that do (most
of a program: padding, tables, repeated opcodes) are skipped unhashed. Big files are split across processes.
"""
import hashlib
import os
import re
import sys
import zipfile

# SHA-256 of each 16-byte key: nod's RETAIL_COMMON_KEYS (retail, Korean, vWii) and DEBUG_COMMON_KEYS (the same three
# for development consoles), nod/src/disc/wii.rs. Each holds no 0x00 or 0xff byte and no two equal bytes in a row
# (the skip below relies on it: a hash added here must come from a key that holds the same).
KEY_SHA256 = {
    "de38aeab4fe0c36d828a47e6fd315100e7ce234d3b00aa25e6ad6f5ff2824af8": "Wii common key (retail)",
    "b9f42ca27a1e178f0f14ebf1a05d486fa8db8d08875336c4e6e8dfae29f2901c": "Wii common key (Korean)",
    "d830ec964297fdd5a23862d8c8ac851b41ec071e0039abae10f51d5cc8e74308": "vWii common key",
    "5d8ab8193c88627d542cb1130d729e632222011c851ae390976ad7fe237c3a6a": "Wii common key (debug)",
    "0782e32d34977f87fd2173c8aa151b7df75ba13430056de419195251e7506fd7": "Wii common key (Korean, debug)",
    "53eeeb878e77a8929ab8bc684fdeb621cdede69d8cc88ec8761d8609d71f12a6": "vWii common key (debug)",
}
_KEYS = {bytes.fromhex(h): name for h, name in KEY_SHA256.items()}
WINDOW = 16

# where a window can't be a key: a 0x00 or 0xff byte, or the second of two equal bytes (the window must not hold both)
_BREAK = re.compile(rb"[\x00\xff]|(?<=(.))\1", re.DOTALL)


PARALLEL_FROM = 4 << 20  # files at least this big are split across processes (a 35 MB program: ~2 s, not ~25)
_POOL = []


def _pool():
    if not _POOL:
        from concurrent.futures import ProcessPoolExecutor
        _POOL.append(ProcessPoolExecutor(max_workers=os.cpu_count() or 4))
    return _POOL[0]


def _find_part(part, base):
    return [(base + off, name) for off, name in _find_keys_serial(part)]


def find_keys(blob):
    """[(offset, key name)] of every key in blob"""
    if len(blob) < PARALLEL_FROM:
        return _find_keys_serial(blob)
    # pieces whose windows start in [a, b): each piece's bytes run WINDOW - 1 past b, so no window is missed
    # or counted twice
    step = max(1 << 20, -(-len(blob) // (4 * (os.cpu_count() or 4))))
    futures = [_pool().submit(_find_part, bytes(blob[a:a + step + WINDOW - 1]), a) for a in range(0, len(blob), step)]
    return [hit for f in futures for hit in f.result()]


def _find_keys_serial(blob):
    found = []
    sha = hashlib.sha256
    keys = _KEYS
    start = 0  # the first byte of the current run of bytes a key could span
    view = memoryview(blob)
    for m in _BREAK.finditer(blob):
        p = m.start()
        if m.group(1) is None:  # a 0x00 or 0xff at p: the run ends before it, the next starts after it
            end, nxt = p, p + 1
        else:  # p is the second of two equal bytes: the run ends with the first, the next starts at p
            end, nxt = p, p
        for i in range(start, end - WINDOW + 1):
            name = keys.get(sha(view[i:i + WINDOW]).digest())
            if name:
                found.append((i, name))
        start = nxt
    for i in range(start, len(blob) - WINDOW + 1):
        name = keys.get(sha(view[i:i + WINDOW]).digest())
        if name:
            found.append((i, name))
    return found


def check_blob(label, blob):
    """Problems (text lines) for one file's bytes"""
    return [f"{label}: {name} at offset {off:#x}" for off, name in find_keys(blob)]


def check_files(paths, into_archives=True):
    """Problems in every file given; the members of .zip, .apk and .ipa files too (into_archives)"""
    problems = []
    count = 0
    for path in paths:
        with open(path, "rb") as f:
            blob = f.read()
        problems += check_blob(path, blob)
        count += 1
        if into_archives and path.lower().endswith((".zip", ".apk", ".ipa", ".aar", ".jar")):
            with zipfile.ZipFile(path) as z:
                for info in z.infolist():
                    if not info.is_dir():
                        problems += check_blob(f"{path}:{info.filename}", z.read(info))
                        count += 1
    return problems, count


def zero_files(paths):
    """Zero every key found in the files given, in place (cmake/NodNoKeys.cmake, on its copy of nod's prebuilt
    package): (keys zeroed, files changed)"""
    keys = files = 0
    for path in paths:
        with open(path, "rb") as f:
            blob = bytearray(f.read())
        hits = find_keys(bytes(blob))
        if not hits:
            continue
        for off, _ in hits:
            blob[off:off + WINDOW] = bytes(WINDOW)
        with open(path, "wb") as f:
            f.write(blob)
        if find_keys(bytes(blob)):
            raise SystemExit(f"check_no_keys: {path}: keys still there after zeroing")
        keys += len(hits)
        files += 1
    return keys, files


def main(argv):
    if argv[:1] == ["--zero"]:
        paths = [p for p in argv[1:] if os.path.isfile(p)]
        keys, files = zero_files(paths)
        print(f"zeroed {keys} console key(s) in {files} of {len(paths)} file(s)")
        return 0
    quiet = "--quiet" in argv
    paths = [a for a in argv if a != "--quiet"]
    if not paths:
        print(__doc__.strip().splitlines()[2], file=sys.stderr)
        return 2
    missing = [p for p in paths if not os.path.isfile(p)]
    if missing:
        print("check_no_keys: no such file: " + ", ".join(missing), file=sys.stderr)
        return 2
    problems, count = check_files(paths)
    if problems:
        for line in problems:
            print("check_no_keys: " + line, file=sys.stderr)
        print(f"check_no_keys: FAIL: console keys in {len(problems)} place(s)", file=sys.stderr)
        return 1
    if not quiet:
        print(f"check_no_keys: pass: no console keys in {count} file(s)")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
