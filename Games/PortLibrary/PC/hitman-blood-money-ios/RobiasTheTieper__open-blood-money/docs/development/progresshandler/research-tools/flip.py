#!/usr/bin/env python3
import os, re, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT)); sys.path.insert(0, str(ROOT / 'tools'))
from tools.compile_unit import compile_command
UNIT = 'src/hitman3/gui/mcprogressps2.cpp'
SHIM = '/work/build/ph/shim/$LIB/libph.so'

def score(path, include, env, tag):
    output = ROOT / 'build/ph/out' / f'flip_{tag}.o'
    flags = [f'-I/work/{include}'] if include else []
    command = compile_command(UNIT, output, path=path, defines=('NON_MATCHING',), flags=flags)
    command = [f'LD_PRELOAD={SHIM}' if part.startswith('LD_PRELOAD=') else part for part in command]
    extra = []
    for name, value in env.items():
        extra += ['-e', f'{name}={value}']
    index = command.index('-e')
    command = command[:index] + extra + command[index:]
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode != 0 or not output.exists():
        return None
    out = subprocess.run([sys.executable, str(ROOT / 'tools/diff_function.py'), 'ob_003bc914', '--object',
                          str(output.relative_to(ROOT)), '--score'], capture_output=True, text=True, cwd=ROOT).stdout.strip()
    output.unlink(missing_ok=True)
    output.with_suffix('.d').unlink(missing_ok=True)
    try:
        return int(out.splitlines()[-1])
    except (ValueError, IndexError):
        return None

def search(path, include, order, window=12, limit=46, jobs=10):
    tasks = []
    for i in range(1, min(limit, len(order))):
        for j in range(max(0, i - window), i):
            tasks.append((order[i], order[j]))
    def run(task):
        a, b = task
        return task, score(path, include, {'PH_ABOVE': f'{a}:{b}'}, f'{a}_{b}')
    results = {}
    with ThreadPoolExecutor(jobs) as pool:
        for task, value in pool.map(run, tasks):
            results[task] = value
    return results

if __name__ == '__main__':
    path = sys.argv[1]
    order = [int(x) for x in sys.argv[2].split(',')]
    base = score(path, None, {}, 'base')
    print('base', base)
    results = search(path, None, order)
    from collections import Counter
    print(Counter(results.values()).most_common(12))
    for (a, b), value in sorted(results.items(), key=lambda item: (item[1] if item[1] is not None else 9999)):
        if value is not None and value < base:
            print(f'{a} above {b}: score {value}')
