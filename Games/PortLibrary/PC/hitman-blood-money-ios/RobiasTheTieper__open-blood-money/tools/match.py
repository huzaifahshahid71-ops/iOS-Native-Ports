#!/usr/bin/env python3
"""Prepare references, compile candidates, and compare exact function bytes.

python3 tools/match.py reference
python3 tools/match.py build
python3 tools/match.py compare build/zactor.o

The initial ten functions have no code relocations. A comparison involving
relocations is rejected, not normalized. Passing proves the selected machine
code bytes, not a complete class layout, game rebuild, or native port.
"""

import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.elf import ELF, compare_functions
from matching.preload import compiler_preload


def load(path):
    return json.loads((ROOT / path).read_text())


def sha256(path):
    with Path(path).open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def write_json(path, value):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    path.write_text(json.dumps(value, indent=2) + "\n")


def reference(config):
    path = ROOT / config["reference"]
    if sha256(path) != config["reference_sha256"]:
        raise ValueError("Reference ELF checksum differs from SLES-53028; refusing comparison")
    return ELF(path)


def prepare(config):
    original = reference(config)
    output = ROOT / "build/reference"
    output.mkdir(parents=True, exist_ok=True)
    rows = []
    objdump = shutil.which("llvm-objdump")
    for name in config["symbols"]:
        symbol, code, relocations = original.function(name)
        if relocations:
            raise ValueError(f"Initial batch must be relocation-free: {name}")
        (output / (name + ".bin")).write_bytes(code)
        rows.append({"symbol": name, "address": f"0x{symbol.value:08x}",
                     "size": symbol.size, "sha256": hashlib.sha256(code).hexdigest()})
        if objdump:
            result = subprocess.run([
                objdump, "--disassemble", f"--start-address={symbol.value}",
                f"--stop-address={symbol.value + symbol.size}", str(original.path)
            ], check=True, capture_output=True, text=True)
            (output / (name + ".s")).write_text(result.stdout)
    write_json(output / "manifest.json", {
        "reference_sha256": config["reference_sha256"], "functions": rows})
    print(f"Prepared {len(rows)} functions from the hash-verified reference ELF")


def compile_candidates(config, flags):
    build = ROOT / "build"
    build.mkdir(exist_ok=True)
    output = build / "zactor.o"
    # Clear the previous result even if dependency or integrity checks fail.
    output.unlink(missing_ok=True)
    (build / "match-report.json").unlink(missing_ok=True)
    (build / "build-manifest.json").unlink(missing_ok=True)
    toolchain = load("tools/config/toolchain.json")
    compiler_root = ROOT / toolchain["directory"]
    compiler = compiler_root / toolchain["compiler"]
    if not compiler.is_file():
        raise ValueError("Compiler is missing; run python3 tools/setup_toolchain.py")
    integrity = load("tools/config/toolchain-files.json")
    if integrity["archive_sha256"] != toolchain["archive_sha256"]:
        raise ValueError("Toolchain integrity manifest names a different archive")
    for name, expected in integrity["files"].items():
        if sha256(compiler_root / name) != expected:
            raise ValueError(f"Compiler file differs from pinned toolchain: {name}")
    image_id = subprocess.check_output(
        ["docker", "image", "inspect", "--format", "{{.Id}}", toolchain["image"]],
        text=True).strip()
    command = ["docker", "run", "--rm", "--platform", "linux/amd64",
               "--network", "none", "--user", f"{os.getuid()}:{os.getgid()}",
               "--mount", f"type=bind,src={ROOT},dst=/work,readonly",
               "--mount", f"type=bind,src={build},dst=/work/build",
               "--workdir", "/work", *compiler_preload(ROOT), image_id]
    compiler_in_container = f"/work/{toolchain['directory']}/{toolchain['compiler']}"
    version = subprocess.run(command + [compiler_in_container, "-v"], check=True,
                             capture_output=True, text=True)
    chosen_flags = flags if flags is not None else toolchain["flags"]
    compile_command = command + [compiler_in_container, "-x", "c++", *chosen_flags,
                                 "-Isrc", "-c", config["source"], "-o", "build/zactor.o"]
    subprocess.run(compile_command, check=True)
    manifest = {
        "compiler_id": toolchain["id"], "compiler_status": toolchain["status"],
        "compiler_banner": (version.stdout + version.stderr).strip(),
        "runtime_image_id": image_id, "flags": chosen_flags,
        "compiler_file_sha256": {
            str(p.relative_to(compiler_root)): sha256(p)
            for p in sorted(compiler_root.rglob("*")) if p.is_file()
        },
        "source_sha256": sha256(ROOT / config["source"]),
        "header_sha256": sha256(ROOT / "src/engine/geomsextend/zactor.h"),
        "object_sha256": sha256(output),
        "command": compile_command,
    }
    write_json(build / "build-manifest.json", manifest)
    print(f"Compiled {config['source']} using {toolchain['id']}")
    return output


def compare(config, candidate_path, report_path):
    original = reference(config)
    candidate = ELF(candidate_path)
    rows = []
    for name in config["symbols"]:
        try:
            result = compare_functions(original, candidate, name)
        except ValueError as error:
            result = {"symbol": name, "status": "invalid", "error": str(error)}
        rows.append(result)
        print(f"{result['status']:24} {name}")
    count = sum(row["status"] == "exact" for row in rows)
    report = {"reference_sha256": config["reference_sha256"],
              "candidate_sha256": sha256(candidate_path),
              "scope": config["scope"], "exact": count, "total": len(rows),
              "functions": rows}
    manifest_path = ROOT / "build/build-manifest.json"
    if manifest_path.exists():
        manifest = json.loads(manifest_path.read_text())
        if manifest["object_sha256"] == report["candidate_sha256"]:
            report["build"] = manifest
    write_json(report_path, report)
    print(f"\n{count}/{len(rows)} exact function matches; report: {report_path}")
    return 0 if count == len(rows) else 1


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    sub = parser.add_subparsers(dest="command", required=True)
    sub.add_parser("reference")
    build = sub.add_parser("build")
    build.add_argument("--flags", nargs=argparse.REMAINDER,
                       help="Override experimental compiler flags")
    check = sub.add_parser("compare")
    check.add_argument("object", type=Path)
    check.add_argument("--report", type=Path, default=ROOT / "build/match-report.json")
    args = parser.parse_args()
    config = load("tools/config/functions.json")
    try:
        if args.command == "reference":
            prepare(config)
        elif args.command == "build":
            if (ROOT / "tools/config/source-tree.json").exists() and args.flags is None:
                from tools.build_sources import build_tree
                *_, report = build_tree()
                return 0 if report["exact"] else 1
            output = compile_candidates(config, args.flags)
            return compare(config, output, ROOT / "build/match-report.json")
        else:
            return compare(config, args.object, args.report)
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        print(f"match: {error}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())

