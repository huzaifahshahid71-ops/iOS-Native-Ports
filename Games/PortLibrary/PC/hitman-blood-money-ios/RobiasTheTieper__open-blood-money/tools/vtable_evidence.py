"""Report reference vtable slot contents and their recovered signatures."""

import argparse
import json
from pathlib import Path
import re
import struct
import sys

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT))

from matching.elf import ELF


def signatures(path):
    table = {}
    for line in path.read_text(errors="ignore").splitlines():
        match = re.match(r"/\* ([0-9a-f]{8}) [0-9a-f]{8} \*/ (.*)", line)
        if match:
            table[int(match.group(1), 16)] = match.group(2).rstrip()
    return table


def vtable(reference, name):
    symbol_name = name if name.startswith("_ZTV") else f"_ZTV{len(name)}{name}"
    for symbol in reference.symbols:
        if symbol.name != symbol_name:
            continue
        section = next(s for s in reference.sections
                       if s.address <= symbol.value < s.address + s.size)
        offset = section.offset + (symbol.value - section.address)
        data = reference.slice(offset, symbol.size)
        return struct.unpack_from(f"<{len(data) // 4}I", data), symbol.value
    return None, None


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("classes", nargs="+", help="class names, or mangled _ZTV symbols for nested and template classes")
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--declarations", action="store_true")
    parser.add_argument("--through", type=int, default=-1)
    parser.add_argument("--elf", default=str(ROOT / "extracted/HITMAN3.ELF"))
    parser.add_argument("--signatures", default=str(ROOT / "analysis/debug-function-signatures.cpp"))
    args = parser.parse_args()
    reference = ELF(args.elf)
    table = signatures(Path(args.signatures))
    output = {}
    for name in args.classes:
        entries, address = vtable(reference, name)
        if entries is None:
            output[name] = {"error": "no vtable symbol"}
            continue
        slots = []
        for index in range(2, len(entries)):
            target = entries[index]
            symbols = [s.name for s in reference.symbols
                       if s.value == target and s.name and s.kind in (1, 2)]
            symbol = symbols[0] if symbols else ""
            slots.append({"slot": index - 2, "offset": (index - 2) * 4,
                          "target": target, "symbol": symbol,
                          "signature": table.get(target, "")})
        output[name] = {"vtable": address, "slots": slots}
    if args.declarations:
        for name, data in output.items():
            if "error" in data:
                print(name, data["error"])
                continue
            seen = {}
            for slot in data["slots"]:
                if args.through >= 0 and slot["slot"] > args.through:
                    break
                signature = slot["signature"]
                match = re.match(r"([\w:<>,\*& ]+?)\s+[\w:~]+::(~?\w+)\s*\((.*)\)", signature)
                if not match:
                    print(f"// slot {slot['slot']}: unparsed {signature[:60]}")
                    continue
                result, method, params = match.group(1), match.group(2), match.group(3)
                is_const = slot["symbol"].startswith("_ZNK")
                if method.startswith("~"):
                    if slot["slot"] == 0:
                        print(f"    virtual ~{name}();")
                    continue
                parts, depth, current = [], 0, ""
                for character in params:
                    if character in "<(":
                        depth += 1
                    elif character in ">)":
                        depth -= 1
                    if character == "," and depth == 0:
                        parts.append(current)
                        current = ""
                    else:
                        current += character
                if current.strip():
                    parts.append(current)
                types = []
                for part in parts:
                    part = re.sub(r"/\*.*?\*/", "", part).strip()
                    if not part or part.endswith("*this"):
                        continue
                    kind = re.sub(r"\s*\b\w+$", "", part).strip()
                    if kind == "void" and len(parts) == 1:
                        continue
                    types.append(kind)
                key = (method, tuple(types), is_const)
                if key in seen:
                    print(f"// slot {slot['slot']}: duplicate of slot {seen[key]}: {method}")
                    continue
                seen[key] = slot["slot"]
                suffix = " const" if is_const else ""
                print(f"    virtual {result} {method}({', '.join(types)}){suffix};")
        return
    if args.json:
        print(json.dumps(output, indent=1))
        return
    for name, data in output.items():
        if "error" in data:
            print(name, data["error"])
            continue
        print(f"{name} vtable {data['vtable']:#x} slots {len(data['slots'])}")
        for slot in data["slots"]:
            print(f"  {slot['slot']:3} +{slot['offset']:#05x} {slot['symbol']}")
            if slot["signature"]:
                print(f"      {slot['signature'][:150]}")


if __name__ == "__main__":
    main()
