"""Decompile Reprisal's Android game library into a searchable tree (docs/development/reprisal-differences/).

    1. Ghidra import and auto-analysis      -> build/reprisal/ghidra-proj        (~12 min)
    2. ExportPcFunctions.java records+decomp -> build/reprisal/ghidra-raw/*.jsonl (~40 min, resumable)
    3. vtables.py                           -> build/reprisal/ghidra-raw/vtables.tsv
    4. prefs.py                             -> build/reprisal/prefs.tsv
    5. build_tree.py                        -> build/reprisal/ghidra/{decomp/,index.tsv,names.tsv}

Steps 1 and 2 are skipped when their output exists (step 2 resumes an interrupted export).

usage: python -I tools/reprisal/run_all.py PATH/TO/libHitmanBloodMoney.so
Needs Linux (the decompiler watchdog reads /proc), Ghidra 12.2 (GHIDRA, default
build/pc-recon/ghidra_12.2_PUBLIC) and JDK 25 (JAVA_HOME). GHIDRA_HEADLESS_MAXMEM (default 6G)
and CPUS (default 6) bound the export: a few functions make the decompiler grow past 10 GB, so a
watchdog kills any decompiler process above 2 GB and Ghidra records that function as failed.
"""
import os
import pathlib
import shutil
import subprocess
import sys
import threading
import time

HERE = pathlib.Path(__file__).resolve().parent
REPO = HERE.parents[1]
OUT = REPO / 'build' / 'reprisal'
GHIDRA = pathlib.Path(os.environ.get('GHIDRA', REPO / 'build' / 'pc-recon' / 'ghidra_12.2_PUBLIC'))
EXPORT_SCRIPT_DIR = REPO / 'tools' / 'pccompare' / 'ghidra'
DECOMPILER_LIMIT_KB = 2_000_000


def run(*args, log=None, env=None):
    print('==>', ' '.join(str(a) for a in args), flush=True)
    with open(log, 'w') if log else open(os.devnull, 'w') as fo:
        r = subprocess.call([str(a) for a in args], env=env, stdout=fo if log else None,
                            stderr=subprocess.STDOUT if log else None)
    if r:
        sys.exit(f'failed ({r}); see {log}' if log else f'failed ({r})')


def watchdog(stop):
    while not stop.is_set():
        for pid in filter(str.isdigit, os.listdir('/proc')):
            try:
                status = open(f'/proc/{pid}/status').read()
            except OSError:
                continue
            if 'Name:\tdecompile\n' not in status:
                continue
            rss = next((int(l.split()[1]) for l in status.splitlines() if l.startswith('VmRSS:')), 0)
            if rss > DECOMPILER_LIMIT_KB:
                os.kill(int(pid), 9)
                print(f'watchdog: killed decompiler {pid} at {rss // 1024} MB', flush=True)
        time.sleep(1)


def main():
    lib = OUT / 'libHitmanBloodMoney.so'
    if not lib.exists():
        shutil.copyfile(sys.argv[1], lib)
    env = dict(os.environ)
    env.setdefault('GHIDRA_HEADLESS_MAXMEM', '6G')
    headless = GHIDRA / 'support' / 'analyzeHeadless'
    proj, raw = OUT / 'ghidra-proj', OUT / 'ghidra-raw'
    proj.mkdir(parents=True, exist_ok=True)
    raw.mkdir(parents=True, exist_ok=True)
    cpus = env.get('CPUS', '6')

    if not (proj / 'rep.gpr').exists():
        run(headless, proj, 'rep', '-import', lib, '-max-cpu', cpus, log=OUT / 'analyze.log', env=env)
    # The export skips functions decomp.jsonl already holds, so rerunning after an interruption
    # resumes it; the marker records a completed export.
    done = raw / 'export.done'
    if not done.exists():
        stop = threading.Event()
        threading.Thread(target=watchdog, args=(stop,), daemon=True).start()
        what = 'decomp' if (raw / 'records.jsonl').exists() else 'all'
        run(headless, proj, 'rep', '-process', lib.name, '-noanalysis', '-readOnly',
            '-scriptPath', EXPORT_SCRIPT_DIR, '-postScript', 'ExportPcFunctions.java', raw, what,
            '/nonexistent', '-max-cpu', cpus, log=OUT / 'export.log', env=env)
        stop.set()
        done.touch()
    py = [sys.executable, '-I']
    run(*py, HERE / 'vtables.py', lib, raw / 'vtables.tsv')
    with open(OUT / 'prefs.tsv', 'w') as fo:
        subprocess.check_call(py + [str(HERE / 'prefs.py'), str(raw / 'decomp.jsonl')], stdout=fo)
    run(*py, HERE / 'build_tree.py', OUT / 'ghidra', raw / 'records.jsonl', raw / 'decomp.jsonl',
        raw / 'vtables.tsv', OUT / 'prefs.tsv')


if __name__ == '__main__':
    main()
