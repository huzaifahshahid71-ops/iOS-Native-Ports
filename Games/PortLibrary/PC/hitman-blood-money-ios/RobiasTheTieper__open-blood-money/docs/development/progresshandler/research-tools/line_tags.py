#!/usr/bin/env python3
import re, subprocess, sys
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]

def ours(path, include=None):
    out = ROOT / 'build/w' / (Path(path).stem + '.g.s')
    cmd = [sys.executable, str(ROOT / 'tools/compile_unit.py'), 'src/hitman3/gui/mcprogressps2.cpp', '--path', str(path),
           '-D', 'NON_MATCHING', '-S', '-f=-g', '-o', str(out)]
    if include:
        cmd.append(f'-f=-I/work/{include}')
    out.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run(cmd, capture_output=True, text=True, cwd=ROOT)
    rows, started, file, line = [], False, 'cpp', None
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
            file = 'h:' + Path(m.group(1)).name if m.group(1).endswith('.h') else 'cpp'
            continue
        m = re.search(r'\.stabn\s+68,0,(\d+),', l)
        if m:
            line = int(m.group(1))
            continue
        if re.match(r'^\t[a-z]', l) and not re.match(r'^\t\.', l):
            rows.append((l.strip().split('\t')[0].split(' ')[0], file, line))
    return rows

def original():
    rows, tag = [], None
    for l in subprocess.run([sys.executable, 'tools/lines.py', 'ob_003bc914'], capture_output=True, text=True, cwd=ROOT).stdout.split('\n'):
        m = re.match(r'([0-9a-f]{4}) ?(\S*)', l)
        if not m:
            continue
        t = re.search(r'; (\S*):(\d+)', l)
        if t:
            tag = ('h:' + Path(t.group(1)).name if t.group(1) else 'cpp', int(t.group(2)))
        rows.append((m.group(2) or 'nop', tag[0], tag[1]))
    return rows

def main():
    path = Path(sys.argv[1]).resolve().relative_to(ROOT)
    include = sys.argv[2] if len(sys.argv) > 2 and not sys.argv[2].isdigit() else None
    a, b = original(), ours(path, include)
    mapping, bad = {}, 0
    for i in range(min(len(a), len(b))):
        key = (b[i][1].lower(), b[i][2])
        value = (a[i][1].lower(), a[i][2])
        mark = ''
        if key in mapping and mapping[key] != value:
            mark = f'  <-- ours {key} already maps to {mapping[key]}'
            bad += 1
        mapping.setdefault(key, value)
        if '--all' in sys.argv or mark:
            print('%04x %-8s %-22s | %-8s %-22s%s' % (i * 4, a[i][0], '%s:%s' % a[i][1:], b[i][0], '%s:%s' % b[i][1:], mark))
    reverse = {}
    for key, value in mapping.items():
        reverse.setdefault(value, set()).add(key)
    for value, keys in sorted(reverse.items(), key=lambda item: (item[0][0], item[0][1] or 0)):
        if len(keys) > 1:
            print('original', value, 'covers ours', sorted(keys, key=str))
    print(len(a), len(b), 'conflicts', bad)

main()
