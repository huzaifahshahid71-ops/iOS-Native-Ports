#!/usr/bin/env python3
import argparse
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.elf import ELF
from matching.source_tree import compose_unit, text_section
from tools.compile_unit import (compile_function_flag_alternates, compile_unit, default_output, errors_only,
                                unit_for)


def unit_results(manifest, reference, source, obj, alternates=None, function_flags=None):
    rows = [row for row in manifest["ranges"] if row["source"] == source]
    owner = {row["symbol"]: row["source"] for row in manifest["ranges"] if row["kind"] == "function"}
    names = {symbol.name for symbol in reference.symbols if symbol.kind == 2}
    data_checks = []
    placements, missing, extra = compose_unit(reference, source, rows, ELF(obj), names, owner, alternates,
                                              function_flags, data_checks)
    text = text_section(reference)
    results = []
    for placement in placements:
        row = placement["row"]
        expected = reference.slice(text.offset + row["address"] - text.address, row["size"])
        state = "asm" if placement["asm"] else ("exact" if placement["code"] == expected and not placement["error"]
                                                else "different")
        results.append({"id": row["id"], "symbol": row["symbol"], "size": row["size"], "state": state,
                        "error": placement["error"]})
    results.extend({"id": row["id"], "symbol": row["symbol"], "size": row["size"], "state": "missing",
                    "error": None} for row in missing)
    by_name = {}
    for row in rows:
        by_name[row["id"]] = row["id"]
        by_name.setdefault(row["symbol"], row["id"])
    data = [dict(mismatch, referenced_by=[by_name.get(name, name) for name in mismatch["referenced_by"]])
            for check in data_checks for mismatch in check["mismatches"]
            if mismatch["referenced"] and not mismatch["padding_only"]]
    return results, extra, data


def main():
    parser = argparse.ArgumentParser(description="Compile one unit once and report every function's match state")
    parser.add_argument("unit", help="source path, function id or mangled symbol")
    parser.add_argument("-D", dest="defines", action="append", default=[])
    parser.add_argument("--non-matching", action="store_true", help="define NON_MATCHING")
    parser.add_argument("-f", dest="flags", action="append", default=[], help="extra compiler flag")
    parser.add_argument("--path", help="compile this copy instead")
    parser.add_argument("--compiler", help="compiler id from tools/config/toolchain.json")
    parser.add_argument("--all", action="store_true", help="also list assembly fallbacks")
    parser.add_argument("--json", action="store_true")
    args = parser.parse_args()
    manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    source = unit_for(manifest, args.unit)
    obj = default_output(source, False).with_suffix(".check.o")
    defines = args.defines + (["NON_MATCHING"] if args.non_matching else [])
    ok, log = compile_unit(source, obj, args.path, defines, flags=args.flags, compiler=args.compiler)
    if not ok:
        print(errors_only(log), file=sys.stderr)
        return 2
    alternates = []
    for entry in compile_function_flag_alternates(source, defines, args.compiler, ".check.fnflags"):
        alternates.append({"flags": entry["flags"], "elf": ELF(entry["path"]), "rows": entry["rows"]})
    function_flags = {}
    entries = json.loads((ROOT / "tools/config/toolchain.json").read_text()).get("function_flags") or {}
    for key, flags in entries.get(source, {}).items():
        row = next(item for item in manifest["ranges"] if item["kind"] == "function"
                   and item["source"] == source and key in (item["id"], item["symbol"]))
        function_flags[row["id"]] = list(flags)
    results, extra, data = unit_results(manifest, ELF(ROOT / manifest["reference"]), source, obj, alternates,
                                  function_flags)
    if args.json:
        print(json.dumps({"source": source, "functions": results, "unlisted": extra, "data": data}, indent=1))
    else:
        counts = {}
        for result in results:
            counts[result["state"]] = counts.get(result["state"], 0) + 1
        print(f"{source}: " + ", ".join(f"{state} {count}" for state, count in sorted(counts.items())))
        for result in results:
            if result["state"] != "exact" and (args.all or result["state"] != "asm"):
                print(f"  {result['state']:<9} {result['id']} {result['size']:>6} {result['symbol']}"
                      + (f"  {result['error']}" if result["error"] else ""))
        if extra:
            print(f"  unlisted functions: {', '.join(extra)}")
        for mismatch in data:
            print(f"  data      {mismatch['section']}+{mismatch['offset']:#x} at {mismatch['address']}: "
                  f"{mismatch['actual']} where the original has {mismatch['reference']} "
                  f"({', '.join(mismatch['referenced_by'])})")
    return 0 if all(result["state"] in ("exact", "asm") for result in results) and not extra else 1


if __name__ == "__main__":
    sys.exit(main())
