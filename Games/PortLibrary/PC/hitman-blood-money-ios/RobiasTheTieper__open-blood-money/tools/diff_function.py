#!/usr/bin/env python3
import argparse
import difflib
import json
import os
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))


def ensure_helpers():
    try:
        import rabbitizer
    except ImportError:
        venv = ROOT / "tools/third_party/venv/bin/python"
        if venv.exists() and Path(sys.executable).resolve() != venv.resolve():
            os.execv(str(venv), [str(venv), *sys.argv])
        raise SystemExit("rabbitizer is missing: run make helpers")


ensure_helpers()

from matching.disasm import classify, render, symbol_table
from matching.elf import ELF
from matching.source_tree import compose_unit
from tools.compile_unit import compile_unit, default_output, errors_only
from tools.match import load

WEIGHTS = {" ": 0, "r": 1, "i": 2, "|": 5, "<": 5, ">": 5}


def find_row(manifest, key):
    rows = [row for row in manifest["ranges"] if row["kind"] == "function" and key in (row["id"], row["symbol"])]
    if len(rows) != 1:
        choices = ", ".join(f"{row['id']} {row['source']}" for row in rows[:8])
        raise SystemExit(f"{key}: {len(rows)} functions match; pass the id. {choices}")
    return rows[0]


def reference_code(reference, row):
    text = next(section for section in reference.sections if section.name == ".text")
    return reference.slice(text.offset + row["address"] - text.address, row["size"])


def candidate_code(reference, manifest, row, candidate, alternates=None, function_flags=None):
    unit_rows = [other for other in manifest["ranges"] if other["source"] == row["source"]]
    owner = {other["symbol"]: other["source"] for other in manifest["ranges"] if other["kind"] == "function"}
    names = {symbol.name for symbol in reference.symbols if symbol.kind == 2}
    try:
        placements, _, _ = compose_unit(reference, row["source"], unit_rows, candidate, names, owner,
                                        alternates, function_flags)
        problem = None
    except ValueError as error:
        placements, problem = [], str(error)
    for placement in placements:
        if placement["row"]["id"] == row["id"] and not placement["error"]:
            return {"code": placement["code"], "relocations": None, "problem": None, "asm": placement["asm"]}
        if placement["row"]["id"] == row["id"]:
            problem = placement["error"]
    for name in (row["symbol"], row["id"]):
        try:
            _, code, relocations = candidate.function(name)
        except ValueError:
            continue
        return {"code": code, "relocations": relocations, "problem": problem, "asm": name == row["id"]}
    return {"code": None, "relocations": None, "asm": False,
            "problem": problem or "no C/C++ definition with this mangled name"}


def aligned(reference_lines, candidate_lines):
    matcher = difflib.SequenceMatcher(None, [line["mnemonic"] for line in reference_lines],
                                      [line["mnemonic"] for line in candidate_lines], autojunk=False)
    pairs = []
    for tag, r0, r1, c0, c1 in matcher.get_opcodes():
        if tag in ("equal", "replace"):
            for offset in range(max(r1 - r0, c1 - c0)):
                left = reference_lines[r0 + offset] if r0 + offset < r1 else None
                right = candidate_lines[c0 + offset] if c0 + offset < c1 else None
                mark = classify(left, right) if left and right else ("<" if left else ">")
                pairs.append((mark, left, right))
        elif tag == "delete":
            pairs.extend(("<", line, None) for line in reference_lines[r0:r1])
        else:
            pairs.extend((">", None, line) for line in candidate_lines[c0:c1])
    return pairs


def score(pairs):
    return sum(WEIGHTS[mark] for mark, _, _ in pairs)


def visible(pairs, context):
    if context is None:
        return set(range(len(pairs)))
    shown = set()
    for index, (mark, _, _) in enumerate(pairs):
        if mark != " ":
            shown.update(range(max(0, index - context), min(len(pairs), index + context + 1)))
    return shown


def print_pairs(pairs, context, width):
    shown = visible(pairs, context)
    previous = -1
    for index, (mark, left, right) in enumerate(pairs):
        if index not in shown:
            continue
        if previous >= 0 and index != previous + 1:
            print("     ...")
        previous = index
        left_text = f"{left['offset']:04x} {left['text']}" if left else ""
        right_text = f"{right['offset']:04x} {right['text']}" if right else ""
        print(f"{mark} {left_text[:width]:<{width}}  {right_text[:width]}")


def target(key):
    manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    row = find_row(manifest, key)
    reference = ELF(ROOT / manifest["reference"])
    table = symbol_table(reference)
    expected = reference_code(reference, row)
    return {"manifest": manifest, "row": row, "reference": reference, "table": table, "expected": expected,
            "expected_lines": render(expected, row["address"], table)}


def evaluate(goal, obj, alternates=None, function_flags=None):
    row = goal["row"]
    found = candidate_code(goal["reference"], goal["manifest"], row, ELF(obj), alternates, function_flags)
    result = {"row": row, "compiled": True, "asm": found["asm"], "problem": found["problem"], "pairs": []}
    code = found["code"]
    if code is None:
        result.update(score=None, exact=False)
        return result
    if found["asm"]:
        result.update(score=None, exact=False, size=len(code),
                      problem=found["problem"] or "the candidate is the INCLUDE_ASM fallback, not a C/C++ body")
        return result
    candidate_lines = render(code, row["address"], goal["table"], found["relocations"])
    pairs = aligned(goal["expected_lines"], candidate_lines)
    result.update(pairs=pairs, score=score(pairs), size=len(code),
                  exact=code == goal["expected"] and found["relocations"] is None,
                  marks={mark: sum(1 for m, _, _ in pairs if m == mark) for mark in WEIGHTS})
    return result


def compile_and_evaluate(goal, obj, path=None, defines=(), flags=(), compiler=None):
    ok, log = compile_unit(goal["row"]["source"], obj, path, defines, flags=flags, compiler=compiler)
    if not ok:
        return {"row": goal["row"], "compiled": False, "score": None, "exact": False, "log": log, "pairs": []}
    alternates, function_flags = configured_alternates(goal["row"]["source"], defines, compiler)
    return evaluate(goal, obj, alternates, function_flags)


def configured_alternates(source, defines=(), compiler=None):
    from tools.compile_unit import compile_function_flag_alternates
    alternates = [{"flags": entry["flags"], "elf": ELF(entry["path"]), "rows": entry["rows"]}
                  for entry in compile_function_flag_alternates(source, defines, compiler)]
    manifest = load("tools/config/source-tree.json")
    toolchain = load("tools/config/toolchain.json")
    function_flags = {}
    for key, group in (toolchain.get("function_flags") or {}).get(source, {}).items():
        row = next(item for item in manifest["ranges"] if item["kind"] == "function"
                   and item["source"] == source and key in (item["id"], item["symbol"]))
        function_flags[row["id"]] = list(group)
    return alternates, function_flags


def report(result, context=None, width=56):
    row = result["row"]
    if not result["compiled"]:
        print(errors_only(result["log"]), file=sys.stderr)
        return
    if result["score"] is None:
        print(f"{row['id']} {row['symbol']}: {result['problem']}")
        return
    status = "EXACT" if result["exact"] else "DIFFERENT"
    print(f"{row['id']} {row['symbol']} {row['source']}")
    print(f"reference 0x{row['size']:x} bytes, candidate 0x{result['size']:x} bytes, {status}, score {result['score']}"
          + ("  (still INCLUDE_ASM)" if result["asm"] else ""))
    if result["problem"]:
        print(f"unit placement failed, symbols shown from relocations: {result['problem']}")
    counts = ", ".join(f"{mark.strip() or 'same'}={count}" for mark, count in result["marks"].items() if count)
    print(f"marks: {counts}   r=registers i=immediate/symbol |=instruction <=reference only >=candidate only")
    print_pairs(result["pairs"], context, width)


def main():
    parser = argparse.ArgumentParser(description="Compile one unit and diff a function against the original")
    parser.add_argument("function", help="manifest id (ob_...) or mangled symbol")
    parser.add_argument("-D", dest="defines", action="append", default=[], help="extra preprocessor define")
    parser.add_argument("--non-matching", action="store_true", help="define NON_MATCHING")
    parser.add_argument("-f", dest="flags", action="append", default=[], help="extra compiler flag, such as -f=-O2")
    parser.add_argument("--compiler", help="compiler id from tools/config/toolchain.json")
    parser.add_argument("--path", help="compile this copy of the unit instead")
    parser.add_argument("--object", type=Path, help="diff an existing object instead of compiling")
    parser.add_argument("-c", "--context", type=int, help="show only differences with this many lines around them")
    parser.add_argument("-w", "--width", type=int, default=56)
    parser.add_argument("--score", action="store_true", help="print only the score (0 means exact)")
    args = parser.parse_args()
    defines = args.defines + (["NON_MATCHING"] if args.non_matching else [])
    goal = target(args.function)
    if args.object:
        result = evaluate(goal, args.object)
    else:
        obj = default_output(goal["row"]["source"], False).with_suffix(".diff.o")
        result = compile_and_evaluate(goal, obj, args.path, defines, args.flags, args.compiler)
    if not args.score:
        report(result, args.context, args.width)
    if args.score:
        print(result["score"] if result["score"] is not None else "error")
    return 0 if result["exact"] else 1


if __name__ == "__main__":
    sys.exit(main())
