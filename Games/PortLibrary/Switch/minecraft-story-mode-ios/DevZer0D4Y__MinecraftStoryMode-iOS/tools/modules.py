"""What a game's NSO modules need from each other: the first look at a new dump.

Usage: modules.py <exefs folder> [--hle runtime] [--all]

For every module (main, sdk, subsdk*): its size, build ID and, per providing module, the symbols it imports. A module
that main only takes a few symbols from (a driver, libcurl, nn::vi on hosbinder) needn't be lifted: its exports become
host functions (HLE_FUNC). With --hle <runtime folder>, each import is also marked when the runtime already has a host
function of that name, so the list left is the work: "MISSING" imports from unloaded modules.
"""
import argparse
import os
import re
import sys
from collections import defaultdict

from nso import Nso

LIFTED = ('main', 'sdk')  # the modules the generator lifts (Makefile gen)


def hle_names(runtime):
    names = set()
    for root, _, files in os.walk(runtime):
        for f in files:
            if f.endswith(('.c', '.m')):
                with open(os.path.join(root, f), errors='replace') as fh:
                    names.update(re.findall(r'HLE_FUNC\("([^"]+)"', fh.read()))
    return names


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('exefs')
    ap.add_argument('--hle', help='runtime folder: mark imports with a host function')
    ap.add_argument('--all', action='store_true', help='list imports from lifted modules too')
    a = ap.parse_args()
    mods = {}
    for f in sorted(os.listdir(a.exefs)):
        if f in ('main', 'sdk') or re.fullmatch(r'subsdk\d+', f):
            mods[f] = Nso(os.path.join(a.exefs, f))
    defs = defaultdict(list)
    for m, n in mods.items():
        for name, info, shndx, value, size in n.syms:
            if shndx and name:
                defs[name].append(m)
    hle = hle_names(a.hle) if a.hle else set()
    for m, n in mods.items():
        imports = [s[0] for s in n.syms if not s[2] and s[0] and not s[0].startswith('__rel_')]
        by = defaultdict(list)
        for name in imports:
            prov = [d for d in defs.get(name, []) if d != m]
            by[prov[0] if prov else 'NONE'].append(name)
        print(f'== {m}: text {n.text[1]:#x}, build {n.build_id[:16]}, {len(imports)} imports '
              f'({", ".join(f"{k} {len(v)}" for k, v in sorted(by.items()))}){"  [lifted]" if m in LIFTED else ""}')
        if m not in LIFTED:
            continue  # (an unloaded module's own imports don't matter)
        for prov, names in sorted(by.items()):
            if prov in LIFTED and not a.all:
                continue
            for name in sorted(names):
                mark = 'host' if name in hle else ('MISSING' if prov not in LIFTED else '')
                print(f'   {prov:8} {mark:7} {name}')


if __name__ == '__main__':
    sys.exit(main())
