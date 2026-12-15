#!/usr/bin/env python3
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.diff_function import ensure_helpers, find_row, reference_code

ensure_helpers()

from matching.disasm import render, symbol_table
from matching.elf import ELF

M2C = ROOT / "tools/third_party/helpers/m2c/m2c.py"
BRANCH_LABEL = re.compile(r"\.L([0-9a-f]+)\b")


def m2c_assembly(row, code, table):
    lines = render(code, row["address"], table)
    targets = {int(match, 16) for line in lines for match in BRANCH_LABEL.findall(line["text"])}
    output = [".set noat", ".set noreorder", "", f"glabel {row['symbol']}"]
    for line in lines:
        if line["offset"] in targets:
            output.append(f".L{line['offset']:03x}:")
        output.append(f"    {line['text']}")
    output.append(f".size {row['symbol']}, . - {row['symbol']}")
    return "\n".join(output) + "\n"


def draft(key, context=None, extra=()):
    manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    row = find_row(manifest, key)
    reference = ELF(ROOT / manifest["reference"])
    source = m2c_assembly(row, reference_code(reference, row), symbol_table(reference))
    work = ROOT / "build/m2c"
    work.mkdir(parents=True, exist_ok=True)
    path = work / f"{row['id']}.s"
    path.write_text(source)
    command = [sys.executable, str(M2C), "-t", "mipsee-gcc-c++", "--valid-syntax", *extra, str(path)]
    if context:
        command[2:2] = ["--context", str(context)]
    result = subprocess.run(command, capture_output=True, text=True)
    return row, path, result


def main():
    parser = argparse.ArgumentParser(description="Draft C for one original function with m2c; never commit drafts")
    parser.add_argument("function", help="manifest id (ob_...) or mangled symbol")
    parser.add_argument("--context", type=Path, help="preprocessed C context for m2c types and signatures")
    parser.add_argument("--asm-only", action="store_true", help="only write the m2c input assembly")
    parser.add_argument("m2c_args", nargs="*", help="extra m2c options after --")
    args = parser.parse_args()
    if args.asm_only:
        manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
        row = find_row(manifest, args.function)
        reference = ELF(ROOT / manifest["reference"])
        print(m2c_assembly(row, reference_code(reference, row), symbol_table(reference)), end="")
        return 0
    row, path, result = draft(args.function, args.context, args.m2c_args)
    print(f"// m2c draft of {row['symbol']} ({row['id']}), input {path.relative_to(ROOT)}")
    print(result.stdout, end="")
    if result.returncode:
        print(result.stderr, file=sys.stderr)
    return result.returncode


if __name__ == "__main__":
    sys.exit(main())
