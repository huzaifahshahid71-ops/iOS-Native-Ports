#!/usr/bin/env python3
import argparse
import json
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.build_sources import docker_command, unit_command
from matching.fallbacks import missing

SCRATCH = ROOT / "build/units"


def load_json(relative):
    return json.loads((ROOT / relative).read_text())


def image_id(toolchain):
    return subprocess.check_output(["docker", "image", "inspect", "--format", "{{.Id}}", toolchain["image"]],
                                   text=True).strip()


DUMPS = ROOT / "build/units/dumps"


def compile_command(source, output, path=None, defines=(), assembly=False, image=None, flags=(), dump=None,
                    compiler=None):
    toolchain = load_json("tools/config/toolchain.json")
    output.parent.mkdir(parents=True, exist_ok=True)
    output.unlink(missing_ok=True)
    dump_flags = [f"-d{dump}", "-Wa,-I/work"] if dump else []
    command = unit_command(toolchain, source, output, output.with_suffix(".d"), path, defines, assembly,
                           list(flags) + dump_flags, compiler)
    if not dump:
        return docker_command(image or image_id(toolchain)) + command
    DUMPS.mkdir(parents=True, exist_ok=True)
    relative = {str(output.relative_to(ROOT)), str(output.with_suffix(".d").relative_to(ROOT)), path or source}
    absolute = ["/work/" + argument if argument in relative else
                ("-I/work/src" if argument == "-Isrc" else argument) for argument in command]
    return docker_command(image or image_id(toolchain), workdir="/work/" + str(DUMPS.relative_to(ROOT))) + absolute


def compile_unit(source, output, path=None, defines=(), assembly=False, flags=(), dump=None, compiler=None):
    absent = missing([path or source])
    if absent:
        return False, f"{absent[0]} is missing; run make extract"
    if typed_build(source, path, defines, assembly, flags, dump, compiler):
        return compile_typed(source, output)
    result = subprocess.run(compile_command(source, output, path, defines, assembly, flags=flags, dump=dump,
                                            compiler=compiler),
                            capture_output=True, text=True)
    return result.returncode == 0 and output.exists(), result.stdout + result.stderr

def typed_build(source, path, defines, assembly, flags, dump, compiler):
    from matching.typed_buffer import SOURCE
    if source != SOURCE or path is not None or defines or assembly or flags or dump:
        return False
    pinned = load_json("tools/config/toolchain.json").get("unit_compilers", {}).get(source)
    return compiler is None or compiler == pinned

def compile_typed(source, output):
    from matching.build_provenance import compile_typed_unit
    toolchain = load_json("tools/config/toolchain.json")
    integrity = load_json("tools/config/toolchain-files.json")
    output.parent.mkdir(parents=True, exist_ok=True)
    image = image_id(toolchain)
    try:
        compile_typed_unit(source, output, output.with_suffix(".d"), toolchain, integrity, image,
                           docker_command(image))
    except ValueError as error:
        return False, str(error)
    return True, ""


def errors_only(log):
    kept = []
    for line in log.splitlines():
        if "offsetof" in line or "pointer to member" in line or "In file included" in line:
            continue
        if line.startswith("   ") and kept and not line.strip().startswith("from "):
            kept[-1] += " " + line.strip()
        elif not line.strip().startswith("from "):
            kept.append(line)
    return "\n".join(line for line in kept if "warning:" not in line)


def unit_for(manifest, key):
    if key.startswith("src/"):
        return key
    rows = [row for row in manifest["ranges"] if key in (row["id"], row["symbol"])]
    sources = sorted({row["source"] for row in rows})
    if len(sources) != 1:
        raise SystemExit(f"{key}: matches {len(sources)} translation units {sources[:5]}")
    return sources[0]


def default_output(source, assembly):
    return SCRATCH / (source.removeprefix("src/") + (".s" if assembly else ".o"))


def function_flag_groups(source, toolchain=None):
    toolchain = toolchain or load_json("tools/config/toolchain.json")
    return [list(flags) for flags in sorted({tuple(flags) for flags in
            (toolchain.get("function_flags") or {}).get(source, {}).values()})]


def compile_function_flag_alternates(source, defines=(), compiler=None, suffix=".fnflags"):
    """Compile the unit once per configured function-flag group; returns alternates for compose_unit."""
    manifest = load_json("tools/config/source-tree.json")
    toolchain = load_json("tools/config/toolchain.json")
    entries = (toolchain.get("function_flags") or {}).get(source)
    if not entries:
        return []
    by_key = {}
    for key, flags in entries.items():
        matches = [row for row in manifest["ranges"]
                   if row["kind"] == "function" and row["source"] == source and key in (row["id"], row["symbol"])]
        if len(matches) != 1:
            raise SystemExit(f"function_flags {source} {key}: matches {len(matches)} functions")
        by_key[key] = list(flags)
    alternates = []
    for index, flags in enumerate(function_flag_groups(source, toolchain)):
        keys = [key for key, group in by_key.items() if group == flags]
        rows = [row for row in manifest["ranges"] if row["kind"] == "function" and row["source"] == source
                and row["id"] in keys]
        output = default_output(source, False).with_suffix(f"{suffix}{index}.o")
        drafts = () if "-UNON_MATCHING" in flags else ("NON_MATCHING",)
        ok, log = compile_unit(source, output, defines=tuple(defines) + drafts, flags=flags, compiler=compiler)
        if not ok:
            raise SystemExit(f"{source}: function-flag compile with {' '.join(flags)} failed\n{errors_only(log)}")
        alternates.append({"flags": tuple(flags), "path": output, "rows": rows})
    return alternates


def main():
    parser = argparse.ArgumentParser(description="Compile one translation unit with the pinned EE GCC")
    parser.add_argument("unit", help="source path, function id or mangled symbol")
    parser.add_argument("-S", dest="assembly", action="store_true", help="write compiler assembly")
    parser.add_argument("-D", dest="defines", action="append", default=[], help="extra preprocessor define")
    parser.add_argument("-f", dest="flags", action="append", default=[], help="extra compiler flag, such as -f=-fno-elide-constructors")
    parser.add_argument("-o", dest="output", type=Path)
    parser.add_argument("--path", help="compile this copy instead, with the unit's flags")
    parser.add_argument("-v", dest="verbose", action="store_true", help="print every compiler message")
    parser.add_argument("--dump", help="GCC -d letters, such as r or a; dumps go to build/units/dumps")
    parser.add_argument("--compiler", help="compiler id from tools/config/toolchain.json, such as ee-gcc3.2-030926")
    args = parser.parse_args()
    source = unit_for(load_json("tools/config/source-tree.json"), args.unit)
    output = (args.output or default_output(source, args.assembly)).resolve()
    ok, log = compile_unit(source, output, args.path, args.defines, args.assembly, args.flags, args.dump,
                           args.compiler)
    if args.verbose or not ok:
        print(log if args.verbose else errors_only(log), file=sys.stderr)
    print(output if ok else f"compile failed: {source}")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
