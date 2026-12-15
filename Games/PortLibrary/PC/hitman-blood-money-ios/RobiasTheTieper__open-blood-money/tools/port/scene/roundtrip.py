"""Parse and rewrite every scene member on the disc and compare the bytes.

    python -I tools/port/scene/roundtrip.py [--ext BUF] [--corpus build/scene-corpus]

The corpus is the extracted scene archives, one directory per archive
(`build/scene-corpus/<ARCHIVE>/Scenes/<mission>/<scene>.<EXT>`). For each
extension in FORMATS the script finds every instance, runs `parse` and
`write`, and prints `N/M identical`, with the first differing offset of each
failure.

FORMATS maps an extension to its module. A module either has `parse(data)`
and `write(obj)`, or a `HANDLERS` dict mapping extensions to (parse, write)
pairs (small.py handles three members). A module may also define
`parse_with_context(data, path)` when it needs sibling members (`.BUF` reads
the scene's `.GMS` to find its blocks); the script then calls that instead.
To add a member, import its module and add a row.
"""
import argparse
import glob
import importlib
import os
import sys
import time
import traceback

_REPO = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))))
sys.path.insert(0, _REPO)

# extension -> module name under tools.port.scene
FORMATS = {
    "SUP": "small",
    "ZGF": "small",
    "SGD": "small",
    "GMS": "gms",
    "BUF": "buf",
    "SGP": "sgp",
    "PRP": "prp",
    "OCT": "oct",
    "RMC": "rooms",
    "RMI": "rooms",
    "PRM": "prm",
    "TEX": "tex",
    "ANM": "anm",
    "LOC": "loc",
    "SND": "snd",
    "WHD": "snd",
    "WAV": "snd",
}


def handlers(ext):
    module = importlib.import_module("tools.port.scene." + FORMATS[ext])
    table = getattr(module, "HANDLERS", None)
    if table and ext in table:
        parse, write = table[ext]
    else:
        parse, write = module.parse, module.write
    contextual = getattr(module, "parse_with_context", None)
    return parse, write, contextual


def find_files(corpus, ext):
    paths = glob.glob(os.path.join(corpus, "**", "*"), recursive=True)
    return sorted(p for p in paths if os.path.isfile(p) and p.upper().endswith("." + ext))


def first_difference(a, b):
    for i, (x, y) in enumerate(zip(a, b)):
        if x != y:
            return i
    return min(len(a), len(b))


def check(ext, corpus, verbose, limit):
    parse, write, contextual = handlers(ext)
    files = find_files(corpus, ext)
    same = 0
    failures = []
    start = time.time()
    for path in files:
        data = open(path, "rb").read()
        try:
            obj = contextual(data, path) if contextual else parse(data)
            out = write(obj)
        except Exception as exc:  # report and keep going
            failures.append((path, f"error: {type(exc).__name__}: {exc}"))
            if verbose:
                traceback.print_exc()
            continue
        if out == data:
            same += 1
        else:
            off = first_difference(data, out)
            failures.append((path, f"differs at {off:#x} (sizes {len(data):#x} vs {len(out):#x})"))
    print(f"{ext}: {same}/{len(files)} identical ({time.time() - start:.1f}s)")
    for path, why in failures[:limit]:
        print(f"    {os.path.relpath(path, corpus)}: {why}")
    if len(failures) > limit:
        print(f"    ... {len(failures) - limit} more")
    return same == len(files)


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--ext", action="append", help="extension to check (repeatable); default all")
    parser.add_argument("--corpus", default=os.path.join(_REPO, "build", "scene-corpus"))
    parser.add_argument("--verbose", action="store_true", help="print tracebacks")
    parser.add_argument("--limit", type=int, default=10, help="failures listed per extension")
    args = parser.parse_args(argv)
    exts = [e.upper().lstrip(".") for e in args.ext] if args.ext else list(FORMATS)
    ok = True
    for ext in exts:
        if ext not in FORMATS:
            print(f"{ext}: no module registered")
            ok = False
            continue
        ok &= check(ext, args.corpus, args.verbose, args.limit)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
