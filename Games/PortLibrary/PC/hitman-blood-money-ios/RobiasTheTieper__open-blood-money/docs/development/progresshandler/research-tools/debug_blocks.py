#!/usr/bin/env python3
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools"))
import debug_context as dc
from matching.elf import ELF

REGS = ["zero", "at", "v0", "v1", "a0", "a1", "a2", "a3", "t0", "t1", "t2", "t3", "t4", "t5", "t6", "t7",
        "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7", "t8", "t9", "k0", "k1", "gp", "sp", "fp", "ra"]


def reg_name(number):
    if number < 32:
        return "$" + REGS[number]
    if 38 <= number < 70:
        return f"$f{number - 38}"
    return f"r{number}"


def original():
    elf = ELF(dc.REFERENCE)
    tables = dc.mdebug_tables(elf)
    fd = dc.file_descriptor(elf, tables, 846)
    symbols = dc.read_symbols(elf, tables, fd)
    blocks, pending, inside = [], [], False
    for symbol in symbols:
        name = symbol["name"]
        if symbol["stab"] == 0x24:
            if name.startswith("_Z15ProgressHandleri"):
                inside = True
                continue
            if inside:
                break
        if not inside or symbol["stab"] is None:
            continue
        if symbol["stab"] == 0x40:
            pending.append((name.split(":")[0], reg_name(symbol["value"])))
        elif symbol["stab"] in (0x80, 0xa0):
            pending.append((name.split(":")[0], f"sp{symbol['value']}"))
        elif symbol["stab"] == 0xc0:
            blocks.append((int(name[4:]), pending))
            pending = []
    return blocks


def ours(path, include=None):
    output = ROOT / "build/w" / (Path(path).stem + ".g.s")
    command = [sys.executable, str(ROOT / "tools/compile_unit.py"), "src/hitman3/gui/mcprogressps2.cpp", "--path",
               str(path), "-D", "NON_MATCHING", "-S", "-f=-g", "-o", str(output)]
    if include:
        command.append(f"-f=-I/work/{include}")
    output.parent.mkdir(parents=True, exist_ok=True)
    result = subprocess.run(command, capture_output=True, text=True, cwd=ROOT)
    if not output.exists():
        raise SystemExit("compile failed\n" + result.stdout[-2000:] + result.stderr[-2000:])
    lines = output.read_text().splitlines()
    start = next(i for i, line in enumerate(lines) if line.startswith("_Z15ProgressHandleri:"))
    end = next(i for i in range(start, len(lines)) if lines[i].startswith("\t.ent\t") and i > start + 5)
    blocks, pending = [], []
    for line in lines[start:end]:
        match = re.match(r'\t\.stabs\t"([^:"]+):[^"]*",(\d+),0,\d+,(-?\d+)', line)
        if match:
            kind, value = int(match.group(2)), int(match.group(3))
            if kind == 64:
                pending.append((match.group(1), reg_name(value)))
            elif kind in (128, 160):
                pending.append((match.group(1), f"sp{value}"))
            continue
        match = re.match(r"\t\.stabn\t192,0,0,\$LBB(\d+)", line)
        if match:
            blocks.append((int(match.group(1)), pending))
            pending = []
    return blocks


def main():
    path = Path(sys.argv[1]).resolve().relative_to(ROOT)
    include = sys.argv[2] if len(sys.argv) > 2 else None
    reference = original()
    candidate = ours(path, include)
    shift = reference[0][0] - candidate[0][0]
    candidate = {number + shift: variables for number, variables in candidate}
    reference = dict(reference)
    differences = 0
    for number in sorted(set(reference) | set(candidate)):
        left, right = reference.get(number), candidate.get(number)
        left_registers = None if left is None else [register for _, register in left]
        right_registers = None if right is None else [register for _, register in right]
        if left_registers != right_registers:
            differences += 1
            print(f"LBB{number}: original {left} ours {right}")
    print(f"{len(reference)} original blocks, {len(candidate)} ours, {differences} differ")


if __name__ == "__main__":
    main()
