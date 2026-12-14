#!/usr/bin/env python3
"""Find a function's editable source, assembly, and recovered signature.

Examples:
    python3 tools/find_function.py ZActor::GetPathFinder4
    python3 tools/find_function.py 001a0e7c
    python3 tools/find_function.py ZActor --max-size 32
"""

import argparse
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.scope import classify_function, load_scope


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("query")
    parser.add_argument("--max-size", type=int)
    parser.add_argument("--limit", type=int, default=20)
    parser.add_argument("--all", action="store_true", help="Also inspect linked SDK/runtime/library and unclassified functions")
    args = parser.parse_args()
    manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    scope = load_scope()
    query = args.query.lower().removeprefix("0x")
    rows = [r for r in manifest["ranges"] + manifest["reference_ranges"] if r["kind"] == "function"
            and (args.all or classify_function(r, scope) == "game")
            and (query in r["display_name"].lower() or query in r["symbol"].lower()
                 or query in f"{r['address']:08x}")
            and (args.max_size is None or r["size"] <= args.max_size)]
    for row in rows[:max(0, args.limit)]:
        print(f"0x{row['address']:08x}  {row['display_name']}  ({row['size']} bytes)")
        print(f"  Symbol: {row['symbol']}")
        if args.all:
            print(f"  Scope:  {classify_function(row, scope)}")
        if "object" in row:
            print(f"  Object: {row['object']} (code copied from the original executable)")
        else:
            lines = (ROOT / row["source"]).read_text().splitlines()
            line = next((i for i, text in enumerate(lines, 1) if row["id"] in text and "INCLUDE_ASM(" in text), None)
            print(f"  Source: {row['source']}" + (f":{line}" if line else " (no INCLUDE_ASM line; inspect implementation)"))
        if row.get("debug_path"):
            print(f"  Origin: {row['debug_path']}")
        if row.get("signature"):
            print(f"  Debug:  {row['signature']}")
    print(f"{len(rows)} {'executable' if args.all else 'game'} result(s)" + (f"; showing first {args.limit}" if len(rows) > args.limit else ""))
    if not rows and not args.all:
        print("Use --all to inspect linked dependencies and unclassified functions.")
    return 0 if rows else 1


if __name__ == "__main__":
    raise SystemExit(main())
