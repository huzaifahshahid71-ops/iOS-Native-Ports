#!/usr/bin/env python3
"""Generate the editable source/header/INCLUDE_ASM tree from local debug exports.

Existing files are preserved, including functions already converted to C/C++.
Linked SDK, runtime and library objects, unattributed functions and gaps get no
source file: the manifest lists them as reference ranges the build copies from
the original executable. No copyrighted disc or compiler downloads are performed.
"""

import hashlib
import json
from pathlib import Path, PurePosixPath
import re
import subprocess
import sys
from collections import Counter

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.hybrid import text_section
from matching.scope import classify_object, dependency_origin, load_scope, normalize_origin
from tools.match import load, reference, write_json


def normalize_path(name):
    """Map historical Windows/relative paths beneath the project, never outside it."""
    name = name.replace("\\", "/")
    name = re.sub(r"^[zZ]:/+code/+", "", name)
    name = re.sub(r"^([A-Za-z]):/+", lambda m: "external/" + m[1].lower() + "/", name)
    parts = [re.sub(r"[^A-Za-z0-9_.+-]", "_", p) for p in name.split("/")
             if p not in ("", ".", "..")]
    if not parts:
        raise ValueError(f"Empty source path: {name!r}")
    return PurePosixPath(*parts).as_posix()


def write_new(path, text):
    path = ROOT / path
    if not path.exists():
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)


def prepare_debug_exports():
    """Recreate ignored analysis inputs using the installed local CCC utilities."""
    analysis = ROOT / "analysis"
    analysis.mkdir(exist_ok=True)
    ccc = ROOT / "tools/third_party/ccc-v2.1/ccc_v2.1_mac"
    exports = [("json", "debug-symbols.json"), ("files", "debug-source-files.txt"),
               ("functions", "debug-function-signatures.cpp"), ("includes", "debug-includes.txt")]
    for command, filename in exports:
        output = analysis / filename
        if output.is_file():
            continue
        executable = ccc / "stdump"
        if not executable.is_file():
            raise ValueError("Install CCC v2.1 Mac tools in tools/third_party/ccc-v2.1/ccc_v2.1_mac first")
        flags = ["--unique-functions", "--no-optimized-out-functions"] if command in ("json", "functions") else []
        temporary = output.with_suffix(output.suffix + ".tmp")
        with (analysis / f"ccc-{command}.log").open("w") as log:
            subprocess.run([str(executable), command, *flags, "--output", str(temporary),
                            str(ROOT / "extracted/HITMAN3.ELF")], stdout=log, stderr=log, check=True)
        temporary.replace(output)
    recovery = analysis / "uncc"
    recovery.mkdir(exist_ok=True)
    if not (recovery / ".complete").exists():
        paths = []
        for line in (analysis / "debug-source-files.txt").read_text().splitlines():
            name = re.sub(r"^/\*.*?\*/\s*", "", line)
            # uncc matches basenames in order: renaming pseudo-files would stop it.
            if not name.startswith("<"):
                paths.append(normalize_path(name))
        (recovery / "SOURCES.txt").write_text("\n".join(paths) + "\n")
        with (analysis / "ccc-uncc.log").open("w") as log:
            subprocess.run([str(ccc / "uncc"), "--unique-functions", "--no-optimized-out-functions",
                            str(ROOT / "extracted/HITMAN3.ELF"), str(recovery)], stdout=log, stderr=log, check=True)
        (recovery / ".complete").write_text("CCC v2.1; normalized source paths\n")


def reference_row(row, unit):
    moved = {}
    for key, value in row.items():
        if key == "source":
            moved["object"] = unit["original_source"]
        else:
            moved[key] = value
    return moved


def recovered_header(path, original, recovery):
    guard = "OPENBLOOD_" + re.sub(r"[^A-Za-z0-9]", "_", path).upper()
    text = (f"#ifndef {guard}\n#define {guard}\n\n"
            f"// Recovered header scaffold: {original}\n"
            "// Add validated declarations above the disabled recovery block.\n"
            "// Debug symbols do not preserve the complete original headers.\n")
    if recovery:
        text += ("// CCC's type ownership is heuristic; these declarations need review.\n"
                 "#if 0 // Unverified debug declarations, retained as reconstruction notes.\n"
                 + recovery + "\n#endif\n")
    else:
        text += "// No declarations could be assigned to this header automatically.\n"
    return text + "\n#endif\n"


def main():
    config = load("tools/config/functions.json")
    original = reference(config)
    prepare_debug_exports()
    section = text_section(original)
    text_bytes = original.slice(section.offset, section.size)
    # CCC emits occasional non-UTF8 bytes from the original debug strings.
    database = json.loads((ROOT / "analysis/debug-symbols.json").read_text(encoding="latin1"))
    debug_functions = {f["address"]: f for f in database["functions"] if "address" in f}
    output = ROOT / "tools/config/source-tree.json"
    existing = json.loads(output.read_text()) if output.is_file() else {}
    assembly_units = {u["original_source"]: u for u in existing.get("units", []) if u.get("original_assembly")}
    assembly_owners = {marker: u["source"] for u in assembly_units.values() for marker in u["functions"]}
    owners, units, used_paths = {}, {}, Counter()
    for source in database["source_files"]:
        name = source["name"]
        if name.startswith("<"):
            continue  # Compiler pseudo-files contain no independent source code.
        normalized = normalize_path(name)
        path = PurePosixPath(normalized)
        if path.suffix.lower() not in (".c", ".cpp", ".cc", ".cxx", ".s", ".asm"):
            continue
        if path.suffix.lower() in (".s", ".asm"):
            path = path.with_suffix(".c")
        used_paths[str(path)] += 1
        if used_paths[str(path)] > 1:
            path = path.with_name(path.stem + f"__tu{used_paths[str(path)]:02}" + path.suffix)
        key = assembly_units[name]["source"] if name in assembly_units else "src/" + str(path)
        units[key] = {"source": key, "original_source": name,
                      "header": "src/" + str(path.with_suffix(".h")),
                      "recovery_source": "analysis/uncc/" + normalized, "functions": []}
        if name in assembly_units:
            units[key]["original_assembly"] = True
        for index in source.get("functions", []):
            address = database["functions"][index]["address"]
            if address in owners:
                raise ValueError(f"Ambiguous source ownership at {address:x}")
            owners[address] = key

    signatures = {}
    for line in (ROOT / "analysis/debug-function-signatures.cpp").read_text(errors="replace").splitlines():
        match = re.match(r"/\* ([0-9a-fA-F]{8}) [0-9a-fA-F]{8} \*/ (.*)", line)
        if match:
            signatures[int(match[1], 16)] = match[2].split(" {")[0]
    rows, zero_symbols, asm_paths = [], [], {}
    symbols = sorted((s for s in original.symbols if s.kind == 2 and
                      0 < s.section < len(original.sections)), key=lambda s: s.value)
    for symbol in symbols:
        if original.sections[symbol.section] != section:
            raise ValueError(f"Function outside .text: {symbol.name}")
        if symbol.size == 0:
            zero_symbols.append({"symbol": symbol.name, "address": symbol.value,
                                 "note": "Unknown size; its bytes are in a gap copied from the original executable."})
            continue
        marker = f"ob_{symbol.value:08x}"
        source = owners.get(symbol.value)
        if source is None:
            source = "src/openblood/unmapped.c"
            units.setdefault(source, {"source": source, "original_source": "<unknown>",
                                     "header": "src/openblood/unmapped.h", "functions": []})
        asm_paths[marker] = "asm/nonmatchings/" + source.removeprefix("src/").rsplit(".", 1)[0] + f"/{symbol.value:08x}.s"
        source = assembly_owners.get(marker, source)
        unit = units[source]
        debug = debug_functions.get(symbol.value, {})
        row = {"id": marker, "symbol": symbol.name, "display_name": debug.get("name", symbol.name),
               "address": symbol.value, "size": symbol.size, "source": source,
               "kind": "function", "debug_path": debug.get("relative_path"),
               "signature": signatures.get(symbol.value)}
        rows.append(row)
        unit["functions"].append(marker)

    cursor = section.address
    gaps = []
    for row in rows + [{"address": section.address + section.size, "size": 0}]:
        if row["address"] < cursor:
            raise ValueError("Overlapping reference functions")
        if row["address"] > cursor:
            gaps.append({"id": f"ob_gap_{cursor:08x}", "symbol": f"<gap_{cursor:08x}>",
                         "display_name": "Unattributed code or padding", "address": cursor,
                         "size": row["address"] - cursor, "source": "src/openblood/text_gaps.c", "kind": "gap"})
            asm_paths[gaps[-1]["id"]] = f"asm/gaps/{cursor:08x}.s"
        cursor = row["address"] + row["size"]
    if gaps:
        units["src/openblood/text_gaps.c"] = {
            "source": "src/openblood/text_gaps.c", "original_source": "<unattributed .text ranges>",
            "header": "src/openblood/text_gaps.h", "functions": [r["id"] for r in gaps]}
    rows += gaps
    rows.sort(key=lambda r: r["address"])
    by_id = {r["id"]: r for r in rows}
    for row in rows:
        offset = row["address"] - section.address
        data = text_bytes[offset:offset + row["size"]]
        if offset % 4 or len(data) % 4 or len(data) != row["size"]:
            raise ValueError(f"Invalid instruction range: {row['id']}")
        row["sha256"] = hashlib.sha256(data).hexdigest()
    scope = load_scope()
    linked = {key for key, unit in units.items() if classify_object(unit["original_source"], scope) != "game"}
    reference_rows = [reference_row(row, units[row["source"]]) for row in rows if row["source"] in linked]
    rows = [row for row in rows if row["source"] not in linked]
    units = {key: unit for key, unit in units.items() if key not in linked}

    headers = {}
    for unit in units.values():
        source, header = unit["source"], unit["header"]
        recovery = ROOT / unit.get("recovery_source", "analysis/uncc/nonexistent")
        raw_header = recovery.with_suffix(".h")
        raw = raw_header.read_text(errors="replace") if raw_header.is_file() else ""
        headers[header] = unit["original_source"]
        write_new(header, recovered_header(header, unit["original_source"], raw))
        if unit.get("original_assembly"):
            if not (ROOT / source).is_file():
                raise ValueError(f"Missing original assembly implementation: {source}")
            continue
        beginning = ("// INCLUDE_ASM scaffold initialized; generation preserves subsequent edits.\n"
                     f"// Original translation unit: {unit['original_source']}\n"
                     f"// Raw recovered types/globals/locals: {unit.get('recovery_source', 'not available')}\n"
                     '#include "openblood/include_asm.h"\n'
                     f'#include "{header.removeprefix("include/")}"\n\n')
        body = ""
        for marker in unit["functions"]:
            row = by_id[marker]
            if row["symbol"] in config["symbols"]:
                if source != config["source"]:
                    raise ValueError("Previously implemented function moved to another translation unit")
                continue
            body += f"// 0x{row['address']:08x}: {row['display_name']} ({row['size']} bytes)\n"
            if row.get("signature"):
                body += "// Debug signature: " + row["signature"] + "\n"
            body += f'INCLUDE_ASM("{asm_paths[marker]}", {marker});\n\n'
        path = ROOT / source
        if source == config["source"] and not re.search(r"^// 0x[0-9a-f]{8}: ", path.read_text(), re.M):
            path.write_text(path.read_text() + "\n" + beginning + body)
        else:
            write_new(source, beginning + body)

    # Include paths survive only partially in STABS. Retain every observed header.
    observed_includes = (ROOT / "analysis/debug-includes.txt").read_text(errors="replace").splitlines()
    observed_includes += sorted({f["relative_path"] for f in database["functions"]
                                if f.get("relative_path", "").lower().endswith((".h", ".hpp"))})
    observed_includes += [s["name"] for s in database["source_files"] if s["name"].lower().endswith((".h", ".hpp"))]
    for name in observed_includes:
        normalized = normalize_path(name)
        path = "src/" + normalized
        if path in headers or dependency_origin(normalize_origin(name), scope) == "runtime":
            continue
        recovery = ROOT / "analysis/uncc" / normalized
        raw = recovery.read_text(errors="replace") if recovery.is_file() else ""
        headers[path] = name
        write_new(path, recovered_header(path, name, raw))
    lost = ROOT / "analysis/uncc/lost+found.h"
    if lost.exists():
        path = "src/recovered/unassigned_types.h"
        headers[path] = "<unassigned types>"
        write_new(path, recovered_header(path, "<unassigned types>", lost.read_text(errors="replace")))

    manifest = {"version": 1, "reference": config["reference"],
                "reference_sha256": config["reference_sha256"],
                "text_address": section.address, "text_size": section.size,
                "units": list(units.values()), "ranges": rows, "reference_ranges": reference_rows,
                "zero_size_symbols": zero_symbols,
                "headers": headers,
                "notes": "Buildable source scaffold; disabled header declarations are unverified CCC recovery. "
                         "Original header ownership is incomplete and partly heuristic."}
    if existing:
        old_headers = existing.pop("headers")
        new_without_headers = {k: v for k, v in manifest.items() if k != "headers"}
        if existing != new_without_headers or any(manifest["headers"].get(k) != v for k, v in old_headers.items()):
            raise ValueError("Existing source-tree manifest differs; refusing to replace edited metadata")
    write_json(output, manifest)
    print(f"Source tree: {len(units)} translation units, {len(headers)} headers/include scaffolds, "
          f"{len(rows)} sized functions in units, {len(reference_rows)} reference ranges "
          f"({len(gaps)} gaps), {len(zero_symbols)} zero-size labels. Existing files preserved.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
