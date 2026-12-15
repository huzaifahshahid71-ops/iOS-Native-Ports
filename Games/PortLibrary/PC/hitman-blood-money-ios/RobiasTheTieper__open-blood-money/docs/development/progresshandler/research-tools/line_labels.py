#!/usr/bin/env python3
import re, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / 'tools'))
import debug_context as dc

def original():
    elf = dc.ELF(dc.REFERENCE)
    fn = dc.function_identity('ob_003bc914', elf)
    tables = dc.mdebug_tables(elf)
    unit, proc = dc.find_procedure(elf, tables, fn['address'], fn['symbol'])
    symbols = dc.read_symbols(elf, tables, unit)
    start, end = fn['address'], fn['address'] + fn['size']
    rows, cur, inside = [], 'cpp', False
    for s in symbols:
        if s['stab'] == dc.N_SOL:
            cur = 'h:' + s['name'].split('/')[-1].lower() if s['name'].endswith('.h') else 'cpp'
        if s['stab'] is None and s['name'].startswith('$LM') and start <= s['value'] < end + 4:
            rows.append((s['value'] - start, cur, s['index']))
    return rows

def ours(path, include=None):
    out = ROOT / 'build/w' / (Path(path).stem + '.g.s')
    cmd = [sys.executable, str(ROOT / 'tools/compile_unit.py'), 'src/hitman3/gui/mcprogressps2.cpp', '--path', str(path),
           '-D', 'NON_MATCHING', '-S', '-f=-g', '-o', str(out)]
    if include:
        cmd.append(f'-f=-I/work/{include}')
    out.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    rows, started, cur, offset = [], False, 'cpp', 0
    for l in out.read_text().split('\n'):
        if l.startswith('_Z15ProgressHandleri:'):
            started = True
            continue
        if not started:
            continue
        if '.end\t_Z15ProgressHandleri' in l:
            break
        m = re.match(r'\t\.stabs\t"([^"]+)",132,', l)
        if m:
            cur = 'h:' + Path(m.group(1)).name.lower() if m.group(1).endswith('.h') else 'cpp'
            continue
        m = re.search(r'\.stabn\s+68,0,(\d+),', l)
        if m:
            rows.append((offset, cur, int(m.group(1))))
            continue
        if re.match(r'^\t[a-z]', l) and not re.match(r'^\t\.', l):
            offset += 4
    return rows

if __name__ == '__main__':
    path = Path(sys.argv[1]).resolve().relative_to(ROOT)
    include = sys.argv[2] if len(sys.argv) > 2 else None
    a, b = original(), ours(path, include)
    print(len(a), 'original labels,', len(b), 'ours')
    def group(rows):
        g = {}
        for off, f, line in rows:
            g.setdefault(off, []).append((f, line))
        return g
    ga, gb = group(a), group(b)
    for off in sorted(set(ga) | set(gb)):
        la, lb = ga.get(off, []), gb.get(off, [])
        if len(la) != len(lb) or [f for f, _ in la] != [f for f, _ in lb]:
            print('%04x original %s | ours %s' % (off, la, lb))
