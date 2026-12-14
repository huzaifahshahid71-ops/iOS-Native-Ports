#!/usr/bin/env python3
"""Compile the entire editable source tree and compare real C/C++ and ASM bytes."""

import argparse
import hashlib
import json
import os
from collections import defaultdict
from pathlib import Path
import shlex
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.elf import ELF
from matching.fallbacks import missing
from matching.source_tree import compose, validate_manifest
from tools.match import load, reference, sha256, write_json
from matching.preload import compiler_preload


def digest_files(paths):
    digest = hashlib.sha256()
    for path in sorted(set(paths)):
        digest.update(str(path).encode() + b"\0")
        digest.update(path.read_bytes())
        digest.update(b"\0")
    return digest.hexdigest()


def dependencies(path, root=ROOT):
    """Read GCC's Make-format dependencies (the headers a unit includes)."""
    if not path.is_file():
        return []
    text = path.read_text().replace("\\\n", " ")
    return [root / p.removeprefix("/work/") for p in shlex.split(text.split(":", 1)[1])]


# Headers live beside the units in src/; the units themselves are fingerprinted one by one.
UNIT_SUFFIXES = (".c", ".cpp", ".s", ".S")


def common_fingerprint(toolchain, integrity, image_id, root=ROOT):
    """Shared build inputs, also used to detect stale progress reports offline."""
    return hashlib.sha256(json.dumps({"toolchain": toolchain, "integrity": integrity,
        "image": image_id, "builder_version": 1, "inputs": digest_files(
            [p for directory in ("src", "asm") for p in (root / directory).rglob("*")
             if p.is_file() and not (directory == "src" and p.suffix in UNIT_SUFFIXES)])},
        sort_keys=True).encode()).hexdigest()


def unit_fingerprint(common, source, dependency_file, root=ROOT):
    paths = [root / source] + dependencies(dependency_file, root)
    if not all(path.is_file() for path in paths):
        return None  # a dependency was moved or deleted, so the unit is stale
    return hashlib.sha256((common + digest_files(paths)).encode()).hexdigest()


def compilers(tc):
    found = {tc["id"]: tc}
    found.update(tc.get("alternates", {}))
    return found


def function_flag_entries(tc, manifest):
    """Validate tools/config/toolchain.json `function_flags` against manifest rows.

    Returns {source: [{"flags": [...], "key": (source, index), "rows": [row, ...]}]} where each
    entry compiles the unit once with those extra flags (plus NON_MATCHING) and the listed rows
    take their code from that object. A flag list that contains -UNON_MATCHING compiles without
    the drafts, so their data cannot shift the variant's data sections.
    """
    entries = {}
    by_source = defaultdict(list)
    for row in manifest["ranges"]:
        by_source[row["source"]].append(row)
    for source, functions in (tc.get("function_flags") or {}).items():
        if source not in by_source:
            raise ValueError(f"function_flags names unknown unit {source}")
        grouped = defaultdict(list)
        for key, flags in functions.items():
            flags = list(flags)
            matches = [row for row in by_source[source]
                       if row["kind"] == "function" and key in (row["id"], row["symbol"])]
            if len(matches) != 1:
                raise ValueError(f"function_flags {source} {key}: matches {len(matches)} functions")
            grouped[tuple(flags)].extend(matches)
        entries[source] = [{"flags": list(flags), "key": (source, index), "rows": rows}
                           for index, (flags, rows) in enumerate(sorted(grouped.items()))]
    return entries


def compiler_for(tc, source, language):
    if language == "assembler-with-cpp" and tc.get("assembler_compiler"):
        return compilers(tc)[tc["assembler_compiler"]]
    return compilers(tc)[tc.get("unit_compilers", {}).get(source, tc["id"])]


def verify_compilers(tc, integrity, root=ROOT):
    pinned = {tc["id"]: integrity}
    pinned.update(integrity.get("alternates", {}))
    for name, compiler in compilers(tc).items():
        if name not in pinned or pinned[name]["archive_sha256"] != compiler["archive_sha256"]:
            raise ValueError(f"Toolchain integrity manifests disagree for {name}")
        for path, expected in pinned[name]["files"].items():
            if sha256(root / compiler["directory"] / path) != expected:
                raise ValueError(f"Pinned compiler file changed: {name} {path}")


def unit_command(tc, source, obj, dep, path=None, defines=(), assembly=False, extra_flags=(), compiler=None):
    language = "assembler-with-cpp" if (path or source).endswith(".s") else ("c" if source.endswith(".c") else "c++")
    flags = [flag for flag in tc["flags"] if language == "c++" or flag not in ("-fno-rtti", "-fno-exceptions", "-fno-elide-constructors")]
    if language == "assembler-with-cpp":
        flags = ["-G0"]
    flags += tc.get("unit_flags", {}).get(source, [])
    if source == "src/engine/system/sysinput.cpp":
        flags += ["-g"]
    flags += [f"-D{define}" for define in defines] + list(extra_flags)
    chosen = compilers(tc)[compiler] if compiler else compiler_for(tc, source, language)
    command = [f"/work/{chosen['directory']}/{chosen['compiler']}", "-x", language, *flags,
               "-Isrc", "-MMD", "-MF", str(dep.relative_to(ROOT)), "-S" if assembly else "-c",
               path or source, "-o", str(obj.relative_to(ROOT))]
    return command


def docker_command(image_id, root=ROOT, workdir="/work"):
    return ["docker", "run", "--rm", "--platform", "linux/amd64", "--network", "none",
            "--user", f"{os.getuid()}:{os.getgid()}",
            "--mount", f"type=bind,src={root},dst=/work,readonly",
            "--mount", f"type=bind,src={root / 'build'},dst=/work/build",
            "--workdir", workdir, *compiler_preload(root), image_id]


def strict_data_requested():
    return os.environ.get("OPENBLOOD_STRICT_DATA", "") not in ("", "0")


def build_tree(fresh=False, jobs=4, strict_data=None):
    if not 1 <= jobs <= 16:
        raise ValueError("jobs must be between 1 and 16")
    report_path = ROOT / "build/source-tree-report.json"
    report_path.unlink(missing_ok=True)
    (ROOT / "build/source-tree/text.bin").unlink(missing_ok=True)
    manifest = load("tools/config/source-tree.json")
    original = reference(manifest)
    validate_manifest(original, manifest)
    absent = missing([unit["source"] for unit in manifest["units"]])
    if absent:
        raise ValueError(f"{len(absent)} assembly fallbacks are missing, {absent[0]} first; run make extract")
    tc = load("tools/config/toolchain.json")
    integrity = load("tools/config/toolchain-files.json")
    verify_compilers(tc, integrity)
    image_id = subprocess.check_output(
        ["docker", "image", "inspect", "--format", "{{.Id}}", tc["image"]], text=True).strip()
    work = ROOT / "build/source-tree"
    work.mkdir(parents=True, exist_ok=True)
    cache_path = work / "cache.json"
    cache = json.loads(cache_path.read_text()) if cache_path.exists() else {}
    # Assembly includes are not reported by GCC's dependency writer. Hash the
    # whole ASM tree; changing a fallback forces a complete, conservative rebuild.
    common = common_fingerprint(tc, integrity, image_id)
    pending, objects = [], {}
    flag_entries = function_flag_entries(tc, manifest)
    for unit in manifest["units"]:
        source = unit["source"]
        obj = work / "obj" / (source.removeprefix("src/") + ".o")
        obj.parent.mkdir(parents=True, exist_ok=True)
        dep = obj.with_suffix(".d")
        fingerprint = unit_fingerprint(common, source, dep)
        old = cache.get(source, {})
        objects[source] = obj
        if (source != "src/engine/system/sysinput.cpp" and not fresh and old.get("input") == fingerprint and obj.is_file()
                and dep.is_file() and old.get("object_sha256") == sha256(obj)):
            continue
        obj.unlink(missing_ok=True)
        command = unit_command(tc, source, obj, dep)
        if source != "src/engine/system/sysinput.cpp":
            pending.append((source, command, obj.with_suffix(".log")))
    alternates = {}
    for source, entries in flag_entries.items():
        if source not in objects or source == "src/engine/system/sysinput.cpp":
            continue
        alternates[source] = []
        for entry in entries:
            index = entry["key"][1]
            obj = work / "obj" / f"{source.removeprefix('src/')}.flag{index}.o"
            dep = obj.with_suffix(".d")
            fingerprint = unit_fingerprint(common, source, dep)
            old = cache.get(f"{source}\x1fflag{index}", {})
            up_to_date = (not fresh and old.get("input") == fingerprint and obj.is_file() and dep.is_file()
                          and old.get("object_sha256") == sha256(obj))
            if not up_to_date:
                obj.unlink(missing_ok=True)
                drafts = [] if "-UNON_MATCHING" in entry["flags"] else ["-DNON_MATCHING"]
                command = unit_command(tc, source, obj, dep, extra_flags=entry["flags"] + drafts)
                label = f"{source} [function flags {' '.join(entry['flags'])}]"
                pending.append((label, command, obj.with_suffix(".log")))
            alternates[source].append({"flags": entry["flags"], "object": obj, "rows": entry["rows"]})
    print(f"Compiling {len(pending)} compile jobs for {len(objects)} translation units "
          f"({len(objects) + sum(len(entries) for entries in flag_entries.values()) - len(pending) - int('src/engine/system/sysinput.cpp' in objects)} cached; "
          f"special unit compiled separately)...", flush=True)
    script = ["#!/bin/sh", "set -eu"]
    for start in range(0, len(pending), jobs):
        batch = pending[start:start + jobs]
        for index, (_, command, log) in enumerate(batch):
            script.append(shlex.join(command) + " >" + shlex.quote(str(log.relative_to(ROOT))) + " 2>&1 &")
            script.append(f"p{index}=$!")
        script.append("failed=0")
        for index in range(len(batch)):
            script.append(f'wait "$p{index}" || failed=1')
        script.append('if [ "$failed" -ne 0 ]; then')
        for source, _, log in batch:
            script.append("echo " + shlex.quote(source))
            script.append("cat " + shlex.quote(str(log.relative_to(ROOT))))
        script.append("exit 1\nfi")
    script_path = work / "compile.sh"
    script_path.write_text("\n".join(script) + "\n")
    docker = docker_command(image_id)
    if pending:
        subprocess.run(docker + ["sh", str(script_path.relative_to(ROOT))], check=True)
    typed_evidence = None
    typed_source = "src/engine/system/sysinput.cpp"
    if typed_source in objects:
        from matching.build_provenance import compile_typed_unit
        typed_obj = objects[typed_source]
        typed_evidence = compile_typed_unit(typed_source, typed_obj, typed_obj.with_suffix(".d"),
                           tc, integrity, image_id, docker)
    next_cache = {}
    for source, obj in objects.items():
        fingerprint = unit_fingerprint(common, source, obj.with_suffix(".d"))
        next_cache[source] = {"input": fingerprint, "object_sha256": sha256(obj)}
    for source, entries in flag_entries.items():
        if source not in alternates:
            continue
        for position in range(len(entries)):
            obj = alternates[source][position]["object"]
            fingerprint = unit_fingerprint(common, source, obj.with_suffix(".d"))
            next_cache[f"{source}\x1fflag{position}"] = {"input": fingerprint, "object_sha256": sha256(obj)}
    write_json(cache_path, next_cache)
    unit_alternates = {source: [{"flags": entry["flags"], "elf": ELF(entry["object"]),
                                 "rows": entry["rows"]} for entry in entries]
                       for source, entries in alternates.items() if entries}
    unit_function_flags = {source: {row["id"]: entry["flags"] for entry in entries for row in entry["rows"]}
                           for source, entries in flag_entries.items()}
    compose_cache_path = work / "compose-cache.json"
    compose_cache = {} if fresh or not compose_cache_path.exists() else json.loads(compose_cache_path.read_text())
    data_report = []
    original_text, text, replacements, rows = compose(original, manifest,
        {source: ELF(path) for source, path in objects.items()}, unit_alternates, unit_function_flags,
        cache=compose_cache, data_report=data_report)
    write_json(compose_cache_path, {source: compose_cache[source] for source in objects if source in compose_cache})
    (work / "text.bin").write_bytes(text)
    cpp = [r for r in rows if r["mode"] in ("c", "cpp")]
    asm = [r for r in rows if r["mode"] == "asm" and r["kind"] == "function"]
    copied = [r for r in rows if r["mode"] == "reference"]
    build = {"compiler_id": tc["id"], "compiler_status": tc["status"],
             "runtime_image_id": image_id, "flags": tc["flags"], "unit_flags": tc.get("unit_flags", {}),
             "function_flags": tc.get("function_flags", {}),
             "compiler_file_sha256": integrity["files"], "source_manifest_sha256": sha256(ROOT / "tools/config/source-tree.json"),
             "common_input_sha256": common, "compiled_units": len(pending) + int(typed_evidence is not None),
             "typed_debug_evidence": typed_evidence, "total_units": len(objects),
             "objects": next_cache, "compile_script_sha256": sha256(script_path)}
    report = {"mode": "INCLUDE_ASM source tree; fixed addresses, no unresolved relocations",
              "reference_sha256": manifest["reference_sha256"], "build": build,
              "exact": text == original_text, "text_size": len(text), "text_sha256": hashlib.sha256(text).hexdigest(),
              "source_function_count": len(cpp), "source_exact": sum(r["exact"] for r in cpp),
              "source_code_bytes": sum(r["size"] for r in cpp),
              "asm_function_count": len(asm), "asm_exact": sum(r["exact"] for r in asm),
              "gap_range_count": sum(r["kind"] == "gap" for r in rows),
              "reference_range_count": len(copied), "reference_bytes": sum(r["size"] for r in copied),
              "ranges": rows}
    write_json(report_path, report)
    write_json(ROOT / "build/build-manifest.json", build)
    assembly_source = [r for r in rows if r["mode"] == "s"]
    print(f"C/C++: {report['source_exact']}/{len(cpp)} exact; assembly source: "
          f"{sum(r['exact'] for r in assembly_source)}/{len(assembly_source)} exact; "
          f"assembly fallbacks: {report['asm_exact']}/{len(asm)} exact; "
          f"copied from the original executable: {len(copied)} ranges ({report['reference_bytes']:,} bytes); "
          f"complete .text: {'EXACT' if report['exact'] else 'DIFFERENT'}", flush=True)
    for row in rows:
        if not row["exact"]:
            size_note = (f" size {row['compiled_size']} vs original {row['size']}"
                         if "compiled_size" in row else "")
            if row.get("error"):
                size_note += " linking failed: " + row["error"]
            if row.get("missing"):
                size_note = " no definition with this mangled name; unlisted in unit: " + (
                    ", ".join(row["unlisted"]) or "none")
            print(f"DIFFERENT: {row['source']} {row['symbol']} ({row['id']}){size_note}", flush=True)
    differing = write_data_report(work / "data-mismatches.json", data_report, rows)
    if differing and (strict_data_requested() if strict_data is None else strict_data):
        raise ValueError(f"strict data check: {differing} referenced data chunks differ from the original; "
                         "see build/source-tree/data-mismatches.json")
    return original, original_text, text, replacements, report


def write_data_report(path, units, rows):
    by_name = {}
    for row in rows:
        by_name[row["id"]] = f"{row['id']} {row['symbol']} [{row['mode']}]"
        by_name.setdefault(row["symbol"], f"{row['id']} {row['symbol']} [{row['mode']}]")
    mismatches = [dict(mismatch, unit=unit["unit"],
                       referenced_by=[by_name.get(name, name) for name in mismatch["referenced_by"]])
                  for unit in units for mismatch in unit["mismatches"]]
    unplaced = [{"unit": unit["unit"], "error": error} for unit in units for error in unit["unplaced"]]
    checked = sum(unit["checked"] for unit in units)
    padding = sum(mismatch["padding_only"] for mismatch in mismatches)
    unreferenced = sum(not mismatch["referenced"] and not mismatch["padding_only"] for mismatch in mismatches)
    content = len(mismatches) - padding - unreferenced
    write_json(path, {"checked": checked, "differ": len(mismatches), "content": content, "padding_only": padding,
                      "unreferenced": unreferenced, "unplaced_units": unplaced, "mismatches": mismatches})
    print(f"data contents: {checked} chunks checked, {len(mismatches)} differ ({content} in referenced content, "
          f"{padding} only in trailing padding, {unreferenced} in unreferenced chunks; "
          f"{len(unplaced)} units without data placement)", flush=True)
    return content + len(unplaced)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--fresh", action="store_true", help="Recompile every translation unit")
    parser.add_argument("--jobs", type=int, default=4)
    parser.add_argument("--strict-data", action="store_true", default=None,
                        help="Fail when referenced data differs from the original (also OPENBLOOD_STRICT_DATA=1)")
    args = parser.parse_args()
    try:
        *_, report = build_tree(args.fresh, args.jobs, args.strict_data)
        return 0 if report["exact"] else 1
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as error:
        print(f"Source build failed: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
