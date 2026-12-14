"""Turn the Ghidra export of Reprisal's game library into a tree that grep and an editor can read.

usage: python -I tools/reprisal/build_tree.py OUTDIR records.jsonl decomp.jsonl vtables.tsv prefs.tsv

Inputs are the output of tools/pccompare/ghidra/ExportPcFunctions.java run on the library
(records.jsonl, decomp.jsonl), tools/reprisal/vtables.py and tools/reprisal/prefs.py.
Writes:

    OUTDIR/decomp/<addr>.c   Ghidra's C, ~250 functions per file in address order. Each function
                             starts with a comment: its names, callers, callees (named where
                             known), the preference keys it reads, its strings and float constants.
    OUTDIR/index.tsv         addr  size  names  ncallers  prefs  strings
    OUTDIR/names.tsv         addr  names (only functions that have one)

Names are: Ghidra's own (exports, JNI entry points, _INIT_ static initialisers), the vtable
slots `Class::vN` of a function that sits in at most three vtables, and `pref:<Key>` for the
small cached getters of Feral preference keys.
"""
import collections
import json
import os
import sys

CHUNK = 250


def main():
    out, records_path, decomp_path, vtables_path, prefs_path = sys.argv[1:6]
    records = {}
    for line in open(records_path):
        r = json.loads(line)
        records[r['addr']] = r
    decomp = {}
    for line in open(decomp_path):
        r = json.loads(line)
        decomp[r['addr']] = r['c']
    slots = collections.defaultdict(list)
    for line in open(vtables_path):
        func, cls, slot, _ = line.rstrip('\n').split('\t')
        slots[func].append(f'{cls}::v{slot}')
    keys = {}
    for line in open(prefs_path):
        key, key_addr = line.split('\t')[:2]
        keys[key_addr] = key

    callers = collections.defaultdict(set)
    for addr, r in records.items():
        for call in r['calls']:
            callers[call.split('@')[0]].add(addr)

    def prefs_of(r):
        return sorted({keys[g] for g in r['globals'] if g in keys})

    names = {}
    for addr, r in records.items():
        n = [] if r['name'].startswith('FUN_') else [r['name']]
        v = slots.get(addr, [])
        if 0 < len(v) <= 3:
            n += v
        elif v:
            n.append(f'shared-vslot x{len(v)} e.g. {v[0]}')
        if prefs_of(r) and r['size'] < 400:
            n.append('pref:' + ','.join(prefs_of(r)))
        names[addr] = '; '.join(n)

    os.makedirs(os.path.join(out, 'decomp'), exist_ok=True)
    order = sorted(records)
    with open(os.path.join(out, 'index.tsv'), 'w') as ix, open(os.path.join(out, 'names.tsv'), 'w') as nm:
        ix.write('addr\tsize\tnames\tncallers\tprefs\tstrings\n')
        for addr in order:
            r = records[addr]
            strings = ' | '.join(s.replace('\t', ' ').replace('\n', '\\n')[:80] for s in r['strings'][:12])
            ix.write(f"{addr}\t{r['size']}\t{names[addr]}\t{len(callers[addr])}\t{','.join(prefs_of(r))}\t{strings}\n")
            if names[addr]:
                nm.write(f'{addr}\t{names[addr]}\n')

    def header(addr):
        r = records[addr]
        lines = [f"/* ==== {addr} size={r['size']} {names[addr]}"]
        cl = sorted(callers[addr])
        lines.append(f"   callers({len(cl)}): {' '.join(cl[:15])}")
        callees = list(dict.fromkeys(c.split('@')[0] for c in r['calls']))
        lines.append('   calls: ' + ' '.join(
            t + (f"({names[t].split(';')[0]})" if names.get(t) else '') for t in callees[:40]))
        if prefs_of(r):
            lines.append(f"   prefs: {','.join(prefs_of(r))}")
        if r['strings']:
            lines.append('   strings: ' + ' | '.join(
                s.replace('*/', '* /').replace('\n', '\\n')[:100] for s in r['strings'][:30]))
        if r['floats']:
            lines.append(f"   floats: {r['floats'][:30]}")
        return '\n'.join(lines) + '\n*/\n'

    for i in range(0, len(order), CHUNK):
        chunk = order[i:i + CHUNK]
        with open(os.path.join(out, 'decomp', f'{chunk[0]}.c'), 'w') as fo:
            for addr in chunk:
                fo.write('\n' + header(addr))
                fo.write(decomp.get(addr, '/* no decompilation */\n'))
    print(len(order), 'functions')


if __name__ == '__main__':
    main()
