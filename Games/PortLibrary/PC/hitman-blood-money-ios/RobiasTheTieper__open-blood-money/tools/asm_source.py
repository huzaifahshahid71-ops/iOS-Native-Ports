#!/usr/bin/env python3
import argparse
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.diff_function import ensure_helpers, reference_code

ensure_helpers()

from matching.disasm import address_name, decode, section_at, symbol_table, words
from matching.elf import ELF

GPR = re.compile(r"\$(zero|at|v[01]|a[0-3]|t[0-9]|s[0-8]|k[01]|gp|sp|fp|ra)\b")
UNNAMED = re.compile(r"^(\.\w+|D)_[0-9a-f]{8}$")


def label(function_index, offset):
    return f".L{function_index}_{offset:03x}"


def operand_name(table, address, problems):
    name = address_name(table, address)
    base = name.split("+")[0]
    if UNNAMED.match(base):
        problems.append(f"unnamed address 0x{address:08x}")
    return name


def address_overrides(instructions, table, problems):
    pending = {}
    overrides = {}
    for index, instruction in enumerate(instructions):
        if instruction.canBeHi():
            pending[instruction.rt] = index
            continue
        if instruction.canBeLo() and instruction.rs in pending and instruction.getOpcodeName() != "ori":
            high_index = pending[instruction.rs]
            address = ((instructions[high_index].getProcessedImmediate() << 16)
                       + instruction.getProcessedImmediate()) & 0xFFFFFFFF
            if section_at(table, address):
                name = operand_name(table, address, problems)
                overrides[high_index] = f"%hi({name})"
                overrides[index] = f"%lo({name})"
        if instruction.modifiesRt():
            pending.pop(instruction.rt, None)
        if instruction.modifiesRd():
            pending.pop(instruction.rd, None)
    return overrides


def embedded_word(word, text):
    alternative = text.split("# ", 1)[1].split(" # ")[0].strip() if "# " in text else ""
    if alternative and not alternative.startswith("INVALID") and alternative.split(" ")[0] in ("cvt.w.s",):
        return GPR.sub(r"\1", alternative)
    exponent = (word >> 23) & 0xFF
    if 100 <= exponent <= 160:
        value = struct.unpack("<f", struct.pack("<I", word))[0]
        rendered = f"{value:.9g}"
        if struct.unpack("<I", struct.pack("<f", float(rendered)))[0] == word:
            return f".float {rendered}"
    return f".word 0x{word:08X}"


def original_labels(reference, row):
    labels = {}
    for symbol in reference.symbols:
        if (symbol.name and not symbol.name.startswith("$") and symbol.name != row["symbol"]
                and row["address"] <= symbol.value < row["address"] + row["size"]):
            labels.setdefault(symbol.value - row["address"], []).append(symbol)
    return labels


def reachable(instructions):
    seen = set()
    work = [0]
    while work:
        index = work.pop()
        while 0 <= index < len(instructions) and index not in seen:
            seen.add(index)
            instruction = instructions[index]
            if instruction.isBranch():
                work.append(index + instruction.getBranchOffsetGeneric() // 4)
            ends = instruction.isReturn() or instruction.isJrNotRa() or (
                instruction.isJump() and not instruction.doesLink()) or instruction.isUnconditionalBranch()
            if ends:
                seen.add(index + 1)
                break
            index += 1
    return seen


def function_lines(row, code, function_index, table, labels, problems):
    instructions = [decode(word, row["address"] + 4 * index) for index, word in enumerate(words(code))]
    overrides = address_overrides(instructions, table, problems)
    reached = reachable(instructions)
    data_start = max(reached) + 1 if reached else 0
    names = {offset: symbols[0].name for offset, symbols in labels.items()}
    branch_targets = set()
    for index, instruction in enumerate(instructions):
        if index >= data_start:
            continue
        if instruction.isBranch():
            target = 4 * index + instruction.getBranchOffsetGeneric()
            if 0 <= target < len(code):
                branch_targets.add(target)
                overrides[index] = names.get(target, label(function_index, target))
            else:
                overrides[index] = operand_name(table, row["address"] + target, problems)
        elif instruction.isJumpWithAddress():
            overrides[index] = operand_name(table, instruction.getInstrIndexAsVram(), problems)
    lines = []
    for index, instruction in enumerate(instructions):
        offset = 4 * index
        for symbol in labels.get(offset, ()):
            if symbol.binding == 1:
                lines.append(f".globl {symbol.name}")
            lines.append(f"{symbol.name}:")
        if offset in branch_targets and offset not in names:
            lines.append(f"{label(function_index, offset)}:")
        if index >= data_start:
            text = embedded_word(instruction.getRaw(), "")
        else:
            override = overrides.get(index)
            text = instruction.disassemble(immOverride=override) if override else instruction.disassemble()
            text = GPR.sub(r"\1", " ".join(text.split())).replace("$ACC", "ACC").replace("$FpcCsr", "$31")
            if text.startswith(".word"):
                text = embedded_word(instruction.getRaw(), text)
        if text.startswith(".word") and index < data_start:
            problems.append(f"{row['symbol']}+0x{offset:x}: undecodable word {text}")
        lines.append(f"    {text}")
    return lines


def unit_source(manifest, reference, source):
    table = symbol_table(reference)
    exported = {symbol.name for symbol in reference.symbols if symbol.kind == 2 and symbol.name and symbol.binding == 1}
    rows = sorted((row for row in manifest["ranges"] if row["source"] == source and row["kind"] == "function"),
                  key=lambda row: row["address"])
    problems = []
    lines = ['#include "openblood/regdef.h"', "", ".set noat", ".set noreorder", ".text"]
    for function_index, row in enumerate(rows):
        name = row["symbol"]
        lines.append("")
        if name in exported:
            lines.append(f".globl {name}")
        lines.append(f".type {name}, @function")
        lines.append(f"{name}:")
        lines.extend(function_lines(row, reference_code(reference, row), function_index, table,
                                    original_labels(reference, row), problems))
        lines.append(f".size {name}, . - {name}")
    return "\n".join(lines) + "\n", rows, problems


def check(manifest, reference, source, path):
    from matching.source_tree import compose_unit
    from tools.compile_unit import compile_unit, errors_only
    obj = ROOT / "build/asm-source" / (Path(source).relative_to("src").as_posix() + ".check.o")
    ok, log = compile_unit(source, obj, str(path.relative_to(ROOT)))
    if not ok:
        return [errors_only(log) or log[-2000:]]
    rows = [row for row in manifest["ranges"] if row["source"] == source]
    owner = {row["symbol"]: row["source"] for row in manifest["ranges"] if row["kind"] == "function"}
    names = {symbol.name for symbol in reference.symbols if symbol.kind == 2}
    placements, missing, extra = compose_unit(reference, source, rows, ELF(obj), names, owner)
    failures = [f"missing {row['symbol']}" for row in missing] + [f"unlisted {name}" for name in extra]
    for placement in placements:
        row = placement["row"]
        if placement["asm"] or placement["error"] or placement["code"] != reference_code(reference, row):
            failures.append(f"{row['id']} {row['symbol']} differs {placement['error'] or ''}")
    return failures


def main():
    parser = argparse.ArgumentParser(description="Write an original-assembly unit as symbolic GNU assembly")
    parser.add_argument("unit", help="current source path of the unit, such as src/engine/zstdlib/_ps2/zmathps2asm.cpp")
    parser.add_argument("-o", dest="output", type=Path, help="output .s path")
    parser.add_argument("--check", action="store_true", help="assemble the output and compare every function")
    args = parser.parse_args()
    manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    reference = ELF(ROOT / manifest["reference"])
    text, rows, problems = unit_source(manifest, reference, args.unit)
    output = args.output or (ROOT / "build/asm-source" / Path(args.unit).with_suffix(".s").relative_to("src"))
    output.parent.mkdir(parents=True, exist_ok=True)
    output.write_text(text)
    print(f"{output.resolve().relative_to(ROOT)}: {len(rows)} functions")
    for problem in problems:
        print(f"  {problem}")
    if args.check:
        failures = check(manifest, reference, args.unit, output.resolve())
        print("  EXACT" if not failures else "\n".join(f"  {failure}" for failure in failures))
        problems += failures
    return 1 if problems else 0


if __name__ == "__main__":
    sys.exit(main())
