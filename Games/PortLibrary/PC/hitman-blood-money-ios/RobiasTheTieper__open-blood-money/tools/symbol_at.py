#!/usr/bin/env python3
import argparse
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.diff_function import ensure_helpers

ensure_helpers()

from matching.disasm import address_name, section_at, symbol_table
from matching.elf import ELF


def main():
    parser = argparse.ArgumentParser(description="Name the reference symbol at one or more addresses")
    parser.add_argument("addresses", nargs="+", help="hex addresses such as 0x4a6fb4")
    args = parser.parse_args()
    table = symbol_table(ELF(ROOT / "extracted/HITMAN3.ELF"))
    for text in args.addresses:
        address = int(text, 16)
        print(f"0x{address:08x}  {section_at(table, address) or '-':<8}  {address_name(table, address)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
