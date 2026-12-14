#!/usr/bin/env python3
"""Show verified C/C++ recovery progress without Docker or an ISO rebuild.

make progress                       Last build's progress, checked for source edits
make match progress                 Rebuild first, then show updated progress
python3 tools/progress.py --files    Also show files with C/C++ implementations
python3 tools/progress.py --json     Machine-readable progress
"""

import argparse
from collections import defaultdict
from datetime import datetime, timezone
import json
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.build_sources import common_fingerprint, unit_fingerprint
from tools.match import sha256
from matching.scope import CATEGORIES, classify_function, load_scope
from tools.drafts import matched_ids, scan as scan_drafts, summary as draft_summary


def percentage(numerator, denominator):
    return 100 * numerator / denominator if denominator else 0.0


def summarize(manifest, report, scope=None, include_all=False):
    """Count actual matched source functions, never ASM bytes or absent includes."""
    described = manifest["ranges"] + manifest["reference_ranges"]
    expected = {row["id"]: row for row in described}
    rows = report["ranges"]
    if (len(expected) != len(described) or len(rows) != len(expected)
            or len({row["id"] for row in rows}) != len(rows)
            or set(expected) != {row["id"] for row in rows}):
        raise ValueError("Build report does not cover each manifest range exactly once; run make match")
    if report["reference_sha256"] != manifest["reference_sha256"]:
        raise ValueError("Build report names a different reference executable; run make match")
    for row in rows:
        if any(row.get(key) != expected[row["id"]].get(key)
               for key in ("symbol", "source", "object", "kind", "address", "size")):
            raise ValueError("Build report's function layout differs from the manifest; run make match")
        if row["mode"] not in ("c", "cpp", "s", "asm", "reference") or type(row["exact"]) is not bool:
            raise ValueError("Invalid function status in build report")
        if (row["mode"] == "reference") != ("object" in expected[row["id"]]):
            raise ValueError("Build report copies a range the manifest does not list as a reference range")
        if row["kind"] == "gap" and row["mode"] != "reference":
            raise ValueError("Gap ranges must not be counted as C/C++ functions")
    all_functions = [row for row in rows if row["kind"] == "function"]
    categories = {row["id"]: classify_function(expected[row["id"]], scope) if scope else "game"
                  for row in all_functions}
    all_selected = include_all or scope is None
    functions = [row for row in all_functions if all_selected or categories[row["id"]] == "game"]
    source = [row for row in functions if row["mode"] in ("c", "cpp")]
    matched = [row for row in source if row["exact"]]
    assembly = [row for row in functions if row["mode"] == "asm"]
    copied = [row for row in functions if row["mode"] == "reference"]
    assembly_source = [row for row in functions if row["mode"] == "s" and row["exact"]]
    total_bytes = sum(row["size"] for row in functions)
    matched_bytes = sum(row["size"] for row in matched)
    assembly_source_bytes = sum(row["size"] for row in assembly_source)
    by_source = defaultdict(list)
    for row in functions:
        if row["mode"] != "reference":
            by_source[row["source"]].append(row)
    files = []
    for path, file_rows in sorted(by_source.items()):
        file_matched = [row for row in file_rows if row["mode"] in ("c", "cpp") and row["exact"]]
        file_source = [row for row in file_rows if row["mode"] in ("c", "cpp")]
        files.append({"source": path, "total_functions": len(file_rows),
                      "source_functions": len(file_source), "matched_functions": len(file_matched),
                      "total_bytes": sum(row["size"] for row in file_rows),
                      "matched_bytes": sum(row["size"] for row in file_matched)})
    return {
        "scope": "all" if all_selected else "game",
        "scope_goal": scope["goal"] if scope else "All executable functions",
        "scope_categories": {
            category: {"functions": sum(categories[row["id"]] == category for row in all_functions),
                       "bytes": sum(row["size"] for row in all_functions if categories[row["id"]] == category)}
            for category in CATEGORIES
        },
        "executable_functions": len(all_functions),
        "total_functions": len(functions), "matched_functions": len(matched),
        "function_percent": percentage(len(matched), len(functions)),
        "source_functions": len(source), "nonmatching_source_functions": len(source) - len(matched),
        "asm_functions": len(assembly), "nonmatching_asm_functions": sum(not row["exact"] for row in assembly),
        "reference_functions": len(copied), "reference_function_bytes": sum(row["size"] for row in copied),
        "total_function_bytes": total_bytes, "matched_bytes": matched_bytes,
        "byte_percent": percentage(matched_bytes, total_bytes),
        "assembly_source_functions": len(assembly_source), "assembly_source_bytes": assembly_source_bytes,
        "recovered_functions": len(matched) + len(assembly_source),
        "recovered_bytes": matched_bytes + assembly_source_bytes,
        "recovered_function_percent": percentage(len(matched) + len(assembly_source), len(functions)),
        "recovered_byte_percent": percentage(matched_bytes + assembly_source_bytes, total_bytes),
        "zero_size_symbols": len(manifest.get("zero_size_symbols", [])),
        "gap_bytes": sum(row["size"] for row in rows if row["kind"] == "gap"),
        "text_exact": all(row["exact"] for row in rows),
        "files": files,
    }


def input_status(root, manifest, report):
    """Check source/config dependencies against the recorded build, without Docker.

    This checks whether the last verified numbers describe current source inputs.
    It does not reverify the compiler installation, executable, or full disc image.
    """
    build = report.get("build", {})
    try:
        if build.get("source_manifest_sha256") != sha256(root / "tools/config/source-tree.json"):
            return {"state": "stale", "reason": "The source manifest changed."}
        toolchain = json.loads((root / "tools/config/toolchain.json").read_text())
        integrity = json.loads((root / "tools/config/toolchain-files.json").read_text())
        common = common_fingerprint(toolchain, integrity, build["runtime_image_id"], root)
        if common != build["common_input_sha256"]:
            return {"state": "stale", "reason": "Headers, assembly, or toolchain configuration changed."}
        changed = []
        for unit in manifest["units"]:
            source = unit["source"]
            dep = root / "build/source-tree/obj" / (source.removeprefix("src/") + ".d")
            if not dep.is_file():
                return {"state": "unknown", "reason": f"Build dependency record is missing for {source}."}
            if unit_fingerprint(common, source, dep, root) != build["objects"][source]["input"]:
                changed.append(source)
        if changed:
            return {"state": "stale", "reason": f"{len(changed)} source unit(s) changed.", "changed_sources": changed}
        return {"state": "current", "reason": "Source inputs match the last verified build."}
    except (OSError, KeyError, ValueError, IndexError) as error:
        return {"state": "unknown", "reason": f"Could not check build inputs: {error}"}


def render(summary):
    verification = summary["verification"]
    print(f"Last verified build: {summary['verified_at']}")
    print(verification["reason"])
    if verification["state"] != "current":
        print("These are the previous build's figures. Run make match progress to refresh.")
    print()
    print("Scope: " + (summary["scope_goal"] if summary["scope"] == "game" else "All executable functions (diagnostic view)"))
    print(f"Matching C/C++ functions: {summary['matched_functions']:,} / {summary['total_functions']:,} "
          f"({summary['function_percent']:.4f}%)")
    print(f"Matching C/C++ code:      {summary['matched_bytes']:,} / {summary['total_function_bytes']:,} bytes "
          f"({summary['byte_percent']:.4f}%)")
    if summary.get("assembly_source_functions"):
        print(f"Original assembly units: {summary['assembly_source_functions']:,} functions, "
              f"{summary['assembly_source_bytes']:,} bytes of original IOI assembly")
        print(f"Recovered in total:       {summary['recovered_functions']:,} functions "
              f"({summary['recovered_function_percent']:.4f}%), {summary['recovered_bytes']:,} bytes "
              f"({summary['recovered_byte_percent']:.4f}%)")
    print(f"C/C++ needing a match:    {summary['nonmatching_source_functions']:,}")
    print(f"Assembly functions left: {summary['asm_functions']:,}")
    if summary["nonmatching_asm_functions"]:
        print(f"Changed assembly:        {summary['nonmatching_asm_functions']:,} functions differ from the reference")
    if summary["reference_functions"]:
        print(f"Copied from the original: {summary['reference_functions']:,} functions, "
              f"{summary['reference_function_bytes']:,} bytes")
    print(f"Last build's full .text: {'EXACT' if summary['text_exact'] else 'DIFFERENT'}")
    print(f"Excluded from percentages: {summary['zero_size_symbols']} zero-size symbols and {summary['gap_bytes']:,} gap/padding bytes.")
    if summary.get("drafts", {}).get("functions"):
        print(f"NON_MATCHING drafts:     {summary['drafts']['functions']:,} functions, "
              f"{summary['drafts']['bytes']:,} bytes (readable, not matching, not counted)")
    if summary["scope"] == "game":
        categories = summary["scope_categories"]
        dependencies = sum(categories[key]["functions"] for key in ("sdk", "runtime", "third_party"))
        print(f"Outside the game goal: {dependencies:,} linked SDK/runtime/library functions; "
              f"{categories['unclassified']['functions']:,} unclassified functions.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--files", action="store_true", help="List source files with C/C++ implementations")
    parser.add_argument("--json", action="store_true", help="Write machine-readable progress to stdout")
    parser.add_argument("--all", action="store_true", help="Diagnostic view including linked dependencies")
    args = parser.parse_args()
    report_path = ROOT / "build/source-tree-report.json"
    try:
        if not report_path.is_file():
            print("No verified build report. Run make match, then make progress.", file=sys.stderr)
            return 1
        manifest = json.loads((ROOT / "tools/config/source-tree.json").read_text())
        report = json.loads(report_path.read_text())
        scope = load_scope()
        summary = summarize(manifest, report, scope, args.all)
        summary["scope_config_sha256"] = sha256(ROOT / "tools/config/decomp-scope.json")
        summary["verified_at"] = datetime.fromtimestamp(report_path.stat().st_mtime, timezone.utc).isoformat(timespec="seconds")
        summary["verification"] = input_status(ROOT, manifest, report)
        matched = matched_ids()
        drafts = {marker: source for marker, source in scan_drafts().items() if marker not in matched}
        summary["drafts"] = draft_summary(manifest, drafts)
        if args.json:
            print(json.dumps(summary, indent=2))
        else:
            render(summary)
            if args.files:
                print("\nFiles with C/C++ implementations (matched / total functions):")
                for row in summary["files"]:
                    if row["source_functions"]:
                        print(f"  {row['matched_functions']:>5} / {row['total_functions']:<5} "
                              f"{row['source']}  ({row['matched_bytes']:,} / {row['total_bytes']:,} bytes)")
        return 0
    except (OSError, KeyError, ValueError, TypeError) as error:
        print(f"Progress unavailable: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
