"""List Reprisal's Feral preference keys, their cached getters and the defaults the getters pass.

Each key is a global object built by a static initialiser from its name
(`ctor(&key, "Name")`). Each cached getter reads the key once, on first use, through a typed
read helper `read(default, scratch, &key)` and keeps the result in a static for the rest of the
run; the literal it passes is the default used when the preference store has no value.

usage: python -I tools/reprisal/prefs.py build/reprisal/ghidra-raw/decomp.jsonl > build/reprisal/prefs.tsv
Output columns: key  key_addr  getter_addr  default (decoded: doubles from their bit pattern)
"""
import json
import re
import struct
import sys

ANCHOR = "DisableAudio"  # a key every build has
USE = re.compile(r'\(([^;()]*?)&DAT_([0-9a-f]{8})([^;()]*)\)')


def decode(lit):
    lit = lit.strip()
    if re.fullmatch(r'0x[0-9a-f]{16}', lit):
        d = struct.unpack('<d', struct.pack('<Q', int(lit, 16)))[0]
        return repr(d) if d == d else lit  # not a double: a flag or mask word
    if re.fullmatch(r'0x[0-9a-f]+|-?\d+', lit):
        v = int(lit, 0)
        return str(v)
    return lit


def main():
    funcs = {}
    for line in open(sys.argv[1]):
        r = json.loads(line)
        funcs[r['addr']] = r['c']
    # The preference-key constructor is the one that builds the key named ANCHOR (the game's
    # message names are built the same way by another constructor).
    ctor = None
    for c in funcs.values():
        m = re.search(r'(FUN_[0-9a-f]{8})\(&DAT_[0-9a-f]{8},"' + ANCHOR + r'"\);', c)
        if m:
            ctor = m.group(1)
            break
    keys = {}
    for c in funcs.values():
        for m in re.finditer(ctor + r'\(&DAT_([0-9a-f]{8}),"([A-Za-z0-9_%]+)"\);', c):
            keys[m.group(1)] = m.group(2)
    rows = []
    for a, c in funcs.items():
        if len(c) > 2500:
            continue
        found = [m for m in USE.finditer(c) if m.group(2) in keys]
        if len({m.group(2) for m in found}) != 1:
            continue
        m = found[0]
        args = [x for x in (m.group(1) + m.group(3)).split(',') if x.strip()]
        # 0xffffffff80000001 is the store's "any type" mask of the raw read, not a default;
        # getters of that shape pick their default in code after the read (shown as '?').
        lits = [x for x in args if re.fullmatch(r'\s*(0x[0-9a-f]+|-?\d+)\s*', x)
                and x.strip() != '0xffffffff80000001']
        rows.append((keys[m.group(2)], m.group(2), a, decode(lits[0]) if lits else '?'))
    seen = set()
    for k, ka, ga, d in sorted(rows):
        seen.add(k)
        print(f'{k}\t{ka}\t{ga}\t{d}')
    for ka, k in sorted(keys.items(), key=lambda x: x[1]):
        if k not in seen:
            print(f'{k}\t{ka}\t-\t-')


if __name__ == '__main__':
    main()
