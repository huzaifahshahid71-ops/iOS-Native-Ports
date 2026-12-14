#!/usr/bin/env python3
import argparse
import json
from pathlib import Path
import re
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

OPEN = re.compile(r"^\s*#\s*(?:ifdef\s+NON_MATCHING\b|if\s+defined\s*\(\s*NON_MATCHING\s*\))")
CONDITIONAL = re.compile(r"^\s*#\s*if")
ELSE = re.compile(r"^\s*#\s*else\b")
END = re.compile(r"^\s*#\s*endif\b")
MARKER = re.compile(r"INCLUDE_ASM\(\s*\"[^\"]+\"\s*,\s*(ob_[0-9a-f]+)\s*\)")


def draft_markers(text):
    markers = []
    depth = 0
    state = None
    for line in text.splitlines():
        if state is None:
            if OPEN.match(line):
                state, depth = "draft", 0
            continue
        if CONDITIONAL.match(line):
            depth += 1
        elif END.match(line):
            if depth == 0:
                state = None
            else:
                depth -= 1
        elif ELSE.match(line) and depth == 0:
            state = "fallback"
        elif state == "fallback":
            markers.extend(MARKER.findall(line))
    return markers


def scan(root=ROOT):
    found = {}
    for path in sorted((root / "src").rglob("*")):
        if "scripts" in path.relative_to(root / "src").parts:
            continue
        if path.suffix in (".c", ".cpp") and path.is_file():
            text = path.read_text(errors="replace")
            if "NON_MATCHING" in text:
                for marker in draft_markers(text):
                    found[marker] = str(path.relative_to(root))
    return found


def summary(manifest, drafts):
    sizes = {row["id"]: row["size"] for row in manifest["ranges"]}
    return {"functions": len(drafts), "bytes": sum(sizes.get(marker, 0) for marker in drafts)}


def scores(drafts):
    from tools.diff_function import compile_and_evaluate, target
    by_unit = {}
    for marker, source in drafts.items():
        by_unit.setdefault(source, []).append(marker)
    results = []
    for source, markers in sorted(by_unit.items()):
        for marker in markers:
            goal = target(marker)
            obj = ROOT / "build/drafts" / (source.removeprefix("src/") + ".o")
            result = compile_and_evaluate(goal, obj, defines=["NON_MATCHING"])
            results.append({"id": marker, "symbol": goal["row"]["symbol"], "source": source,
                            "size": goal["row"]["size"], "score": result["score"], "exact": result["exact"],
                            "compiled": result["compiled"]})
    return results


def parallel_scores(drafts, jobs):
    sources = sorted(set(drafts.values()))
    results = []
    for start in range(0, len(sources), jobs):
        batch = [subprocess.Popen([sys.executable, str(ROOT / "tools/drafts.py"), "--score", "--json",
                                   "--source", source], cwd=ROOT, stdout=subprocess.PIPE, text=True)
                 for source in sources[start:start + jobs]]
        for process in batch:
            output, _ = process.communicate()
            if process.returncode:
                raise RuntimeError("draft scoring failed")
            results.extend(json.loads(output)["drafts"])
    return [row for _, _, row in sorted((row["source"], row["id"], row) for row in results)]


def matched_ids():
    report = json.loads((ROOT / "build/source-tree-report.json").read_text())
    return {row["id"] for row in report["ranges"] if row["mode"] in ("c", "cpp") and row["exact"]}


def markdown(rows):
    matched = matched_ids()
    ordered = sorted((row["score"] if row["compiled"] else 10 ** 9, -row["size"], row["id"], row)
                     for row in rows if row["id"] not in matched)
    lines = ["| Function | Unit | Bytes | Score |", "| --- | --- | ---: | ---: |"]
    for _, _, _, row in ordered:
        state = "exact alone" if row["exact"] else (str(row["score"]) if row["compiled"] else "does not compile")
        unit = row["source"].removeprefix("src/")
        lines.append(f"| `{row['id']}` {row['symbol']} | {unit} | {row['size']} | {state} |")
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description="List readable NON_MATCHING drafts and optionally score them")
    parser.add_argument("--score", action="store_true", help="compile each draft and diff it against the original")
    parser.add_argument("--json", action="store_true")
    parser.add_argument("--markdown", action="store_true", help="with --score, print the scores as a Markdown table")
    parser.add_argument("--source", action="append", default=[], help="only drafts in this source file")
    parser.add_argument("--jobs", type=int, default=1, help="score this many units at once")
    args = parser.parse_args()
    manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
    drafts = {marker: source for marker, source in scan().items() if not args.source or source in args.source}
    if args.score and args.jobs > 1:
        rows = parallel_scores(drafts, args.jobs)
    elif args.score:
        rows = scores(drafts)
    else:
        rows = [{"id": marker, "source": source} for marker, source in drafts.items()]
    if args.markdown and args.score:
        print(markdown(rows))
        return 0
    if args.json:
        print(json.dumps({"summary": summary(manifest, drafts), "drafts": rows}, indent=2))
        return 0
    totals = summary(manifest, drafts)
    print(f"NON_MATCHING drafts: {totals['functions']} functions, {totals['bytes']:,} bytes")
    for row in rows:
        if args.score:
            state = "EXACT" if row["exact"] else ("compile error" if not row["compiled"] else f"score {row['score']}")
            print(f"  {row['id']} {row['size']:>6}  {state:<14} {row['symbol']}  {row['source']}")
        else:
            print(f"  {row['id']}  {row['source']}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
