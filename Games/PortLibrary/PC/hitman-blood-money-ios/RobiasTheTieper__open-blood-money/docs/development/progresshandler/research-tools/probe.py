#!/usr/bin/env python3
import argparse
import math
import os
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
from tools.compile_unit import compile_command

UNIT = "src/hitman3/gui/mcprogressps2.cpp"
SHIM = "/work/build/ph/shim/$LIB/libph.so"


def run(path, flags, dump="a", defines=("NON_MATCHING",), preload=SHIM):
    output = ROOT / "build/ph/out" / (Path(path).stem + ".o")
    command = compile_command(UNIT, output, path=path, defines=defines, flags=flags, dump=dump)
    command = [f"LD_PRELOAD={preload}" if part.startswith("LD_PRELOAD=") else part for part in command]
    extra = []
    for name in ("PH_CROSS", "PH_FREQ", "PH_FREQ_DELTA", "PH_DEPS", "PH_ABOVE", "PH_PRIO", "PH_FL"):
        if os.environ.get(name):
            extra += ["-e", f"{name}={os.environ[name]}"]
    index = command.index("-e")
    command = command[:index] + extra + command[index:]
    result = subprocess.run(command, capture_output=True, text=True)
    return result, output


def function_text(dump_path):
    text = dump_path.read_text(errors="replace")
    start = text.index(";; Function int ProgressHandler")
    end = text.find(";; Function", start + 10)
    return text[start:end if end > 0 else len(text)]


def find_regs(lreg):
    adv = re.search(r"\(set \(reg(?:/\w)*:SF (\d+)\)\s+\(mem[^\n]*\n[^\n]*g_advancespeed", lreg)
    width = re.search(r"\(set \(reg(?:/\w)*:SF (\d+)\)\s+\(float:SF \(mem[^\n]*\n[^\n]*g_width", lreg)
    product = None
    if width:
        product = re.search(r"\(set \(reg(?:/\w)*:SF (\d+)\)\s+\(mult:SF \(reg(?:/\w)*:SF \d+\)\s+\(reg(?:/\w)*:SF %s\)" % width.group(1), lreg)
    return (adv and int(adv.group(1)), width and int(width.group(1)), product and int(product.group(1)))


def qty_rows(stderr):
    blocks, current = [], None
    for line in stderr.splitlines():
        if line.startswith("QTY-SORT pri"):
            current = []
            blocks.append(current)
        elif line.startswith("QTY-SORT"):
            current = None
        elif line.startswith("Q ") and current is not None:
            numbers = [int(x) for x in re.findall(r"-?\d+", line)]
            current.append(dict(zip(("q", "reg", "refs", "freq", "birth", "death", "size", "phys"), numbers)))
    return blocks


def priority(row):
    span = row["death"] - row["birth"]
    return int(math.floor(math.log2(row["refs"])) * row["freq"] * row["size"] / span * 10000) if span else 0


def tie(stderr, lreg):
    lo = re.search(r"\(insn (\d+) \d+ \d+ \(set \(reg(?:/\w)*:SI \d+\)\s+\(lo_sum:SI \(reg(?:/\w)*:SI (\d+)\)\s+\(symbol_ref:SI \(\"g_GifTagRegsAD", lreg)
    hi = re.search(r"\(insn \d+ \d+ \d+ \(set \(reg(?:/\w)*:SI (\d+)\)\s+\(high:SI \(symbol_ref:SI \(\"g_startx", lreg)
    if not lo or not hi:
        print("tie: insns not found")
        return
    lo_uid = int(lo.group(1))
    rows = {}
    for line in stderr.splitlines():
        if line.startswith("RI "):
            numbers = [int(x) for x in re.findall(r"-?\d+", line)]
            rows.setdefault(numbers[0], {})[numbers[1]] = numbers[2:]
    calls = {}
    for line in stderr.splitlines():
        m = re.match(r"R sched1 (\d+) .* calls (\d+)", line)
        if m:
            calls[int(m.group(1))] = int(m.group(2))
    shown = 0
    for sort, entries in sorted(rows.items()):
        if lo_uid in entries:
            others = {uid: v for uid, v in entries.items() if v[0] == entries[lo_uid][0] and uid != lo_uid}
            print(f"sort {sort}: lo_sum {lo_uid} (prio, weight, deps, luid) {entries[lo_uid]} src r{lo.group(2)} calls {calls.get(int(lo.group(2)))}; same prio: {others}")
            shown += 1
            if shown >= 3:
                break


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("path")
    parser.add_argument("-f", dest="flags", action="append", default=[])
    parser.add_argument("--sched", action="store_true", help="print sched1 picks t=0..14 of the big block")
    parser.add_argument("--all", action="store_true", help="print every FP quantity row")
    parser.add_argument("--inc", help="scratch include root searched before src, relative to the repo")
    args = parser.parse_args()
    if args.inc:
        args.flags = [f"-I/work/{args.inc}"] + args.flags
    path = str(Path(args.path).resolve().relative_to(ROOT))
    flags = list(args.flags) + (["-fsched-verbose=5"] if args.sched else [])
    result, output = run(path, flags)
    if result.returncode != 0:
        print("COMPILE FAILED")
        print("\n".join(line for line in (result.stdout + result.stderr).splitlines() if "error" in line)[:3000])
        return 1
    stem = Path(path).name
    dumps = ROOT / "build/units/dumps"
    lreg = function_text(dumps / f"{stem}.22.lreg")
    adv, width, product = find_regs(lreg)
    blocks = qty_rows(result.stderr)
    big = max(blocks, key=len) if blocks else []
    by_reg = {row["reg"]: (rank, row) for rank, row in enumerate(big)}
    for name, reg in (("adv", adv), ("width", product if product in by_reg else width)):
        if reg in by_reg:
            rank, row = by_reg[reg]
            print(f"{name:5} reg {reg} rank {rank} refs {row['refs']} freq {row['freq']} span {row['birth']}..{row['death']}"
                  f" ({row['death'] - row['birth']}) pri {priority(row)} phys {row['phys']}")
        else:
            print(f"{name:5} reg {reg} not a block quantity head (adv {adv} width {width} product {product})")
    score = subprocess.run([sys.executable, str(ROOT / "tools/diff_function.py"), "ob_003bc914", "--object",
                            str(output.relative_to(ROOT)), "--score"], capture_output=True, text=True, cwd=ROOT)
    print("score", score.stdout.strip().splitlines()[-1] if score.stdout.strip() else score.stderr.strip()[-300:])
    tie(result.stderr, lreg)
    if os.environ.get("PH_DEPS"):
        wanted = set(os.environ["PH_DEPS"].split(","))
        seen = set()
        for line in result.stderr.splitlines():
            if line.startswith("RD "):
                parts = line.split()
                key = (parts[3], parts[5])
                if parts[3] in wanted and key not in seen:
                    seen.add(key)
                    print("dep", parts[3], "->", parts[5], "kind", parts[7])
    if args.sched:
        sched = function_text(dumps / f"{stem}.20.sched")
        start = sched.index("-- basic block 3 ")
        for line in sched[start:].splitlines():
            match = re.match(r";;\tReady list \(t = *(\d+)\):(.*)", line)
            if match:
                clock = int(match.group(1))
                if clock > 14:
                    break
                print(f"t{clock:2}: ready {match.group(2).split()[-8:]}")
            match = re.match(r";;\t\t--> scheduling insn <<<(\d+)>>> on unit (.*)", line)
            if match:
                print(f"       pick {match.group(1)} {match.group(2)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
