#!/usr/bin/env python3
"""Compile C++, assemble opcode fallbacks, rebuild both ELFs, and verify the ISO.

make iso             Fresh compile and full hybrid image rebuild; fails on a diff.
make verify-iso      Independently compare the existing output against the original.

The disc layout and non-text bytes are preserved. Every .text range is built
from same-size, relocation-free C/C++ code, an original assembly unit or an
INCLUDE_ASM block, except the linked SDK, runtime and library code and padding,
which are copied from the original executable. A full ISO match is an
integration check, not a claim of complete decompilation.
"""

import argparse
import hashlib
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.disc import compare_files, root_files, write_hybrid_iso
from matching.elf import ELF
from matching.hybrid import provenance, rebuild_executable, text_section
from tools.match import load, sha256, write_json
from tools.build_sources import build_tree


def finish_report(source, output, disc, report, report_path):
    print("Comparing every disc byte and computing SHA-256...", flush=True)
    comparison = compare_files(source, output)
    report["comparison"] = comparison
    report["reference_verified"] = comparison["original_sha256"] == disc["iso_sha256"]
    report["exact"] = report["reference_verified"] and comparison["exact"]
    write_json(report_path, report)
    if not report["reference_verified"]:
        raise ValueError("Original ISO no longer matches the pinned reference hash")
    if comparison["exact"]:
        print(f"EXACT: all {comparison['original_size']:,} ISO bytes match")
    else:
        print(f"DIFFERENT: {comparison['different_bytes']:,} bytes; "
              f"first difference at 0x{comparison['first_difference']:x}")
    print(f"Original SHA-256: {comparison['original_sha256']}")
    print(f"Rebuilt  SHA-256: {comparison['rebuilt_sha256']}")
    print(f"ISO: {output}\nReport: {report_path}")
    return 0 if comparison["exact"] else 1


def rebuild(disc, output, report_path):
    source = ROOT / disc["iso"]
    if output.resolve() == source.resolve() or (output.exists() and os.path.samefile(output, source)):
        raise ValueError("Refusing to overwrite the original ISO")
    if output.suffix.lower() != ".iso":
        raise ValueError("Output filename must end in .iso")
    print("Verifying the original ISO...", flush=True)
    if source.stat().st_size != disc["iso_size"] or sha256(source) != disc["iso_sha256"]:
        raise ValueError("Original ISO differs from tools/config/disc.json")
    original, original_text, new_text, replacements, tree_report = build_tree()
    work = ROOT / "build/hybrid"
    work.mkdir(parents=True, exist_ok=True)
    build = tree_report["build"]
    entries = root_files(source)
    disc_replacements, executables = [], []
    for item in disc["executables"]:
        template_path = ROOT / item["reference"]
        if sha256(template_path) != item["sha256"]:
            raise ValueError(f"Executable template changed: {template_path}")
        template = ELF(template_path)
        if text_section(template).address != text_section(original).address or template.entry != original.entry:
            raise ValueError("Executable template has a different load address or entry point")
        rebuilt = rebuild_executable(template, original_text, new_text)
        path = work / template_path.name
        path.write_bytes(rebuilt)
        entry = entries[item["disc_path"]]
        disc_replacements.append((entry, template.data, rebuilt))
        executables.append({"path": str(path), "disc_path": entry.name,
                            "disc_offset": entry.offset, "size": entry.size,
                            "original_sha256": item["sha256"],
                            "rebuilt_sha256": hashlib.sha256(rebuilt).hexdigest(),
                            "exact": rebuilt == template.data})
    print("Writing the hybrid ISO at the original disc file locations...", flush=True)
    write_hybrid_iso(source, output, disc_replacements)
    source_bytes = sum(len(item.compiled) for item in replacements)
    cpp_rows = [row for row in tree_report["ranges"] if row["mode"] == "cpp"]
    report = {
        "mode": "fixed-layout hybrid from the source tree",
        "scope": disc["scope"], "output": str(output), "build": build,
        "source_function_count": len(replacements), "source_code_bytes": source_bytes,
        "cpp_function_count": len(cpp_rows), "cpp_code_bytes": sum(row["size"] for row in cpp_rows),
        "original_text_fallback_bytes": len(original_text) - source_bytes,
        "text_size": len(new_text), "text_sha256": hashlib.sha256(new_text).hexdigest(),
        "source_tree_report": str(ROOT / "build/source-tree-report.json"),
        "asm_function_count": tree_report["asm_function_count"],
        "gap_range_count": tree_report["gap_range_count"],
        "reference_range_count": tree_report["reference_range_count"],
        "functions": provenance(replacements),
        "executables": executables,
    }
    return finish_report(source, output, disc, report, report_path)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, help="Output ISO (default: tools/config/disc.json)")
    parser.add_argument("--verify-only", action="store_true", help="Compare an existing ISO without rebuilding")
    args = parser.parse_args()
    report_path = ROOT / "build" / ("iso-verify-report.json" if args.verify_only else "iso-report.json")
    report_path.unlink(missing_ok=True)
    try:
        disc = load("tools/config/disc.json")
        output = args.output or ROOT / disc["output"]
        source = ROOT / disc["iso"]
        if output.resolve() == source.resolve() or (output.exists() and os.path.samefile(output, source)):
            raise ValueError("The rebuilt ISO must be a separate file from the original")
        if args.verify_only:
            return finish_report(source, output, disc,
                                 {"mode": "independent full-disc comparison", "output": str(output)}, report_path)
        return rebuild(disc, output, report_path)
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as error:
        print(f"ISO rebuild/verification failed: {error}", file=sys.stderr)
        print("No successful report was produced; an existing ISO may be from an earlier run.", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())

