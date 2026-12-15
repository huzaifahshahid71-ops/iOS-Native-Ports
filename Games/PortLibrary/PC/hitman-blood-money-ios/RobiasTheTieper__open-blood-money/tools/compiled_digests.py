#!/usr/bin/env python3
import argparse
import hashlib
import json
import os
import shlex
import shutil
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/port"))
from matching.elf import ELF
from matching.fallbacks import fallbacks, stand_in
from matching.source_tree import _anonymous_namespace_key
import build_sources
import match_scripts

DESCRIPTION = """Prove that the sources still compile to the objects of a verified matching build,
without the disc.

  record   run the matching build (complete .text EXACT, no referenced data differing)
           and the 14 script modules (byte-identical rebuilds) against the user's disc,
           then write tools/config/compiled-digests.json from the objects they compiled
  check    compile every unit and script with the pinned compilers, no game data
           needed, and compare with tools/config/compiled-digests.json

A digest covers what the matcher places and compares: the allocated sections, their
relocations and the named symbols, with anonymous-namespace names reduced to the
function part as the matcher reads them (GCC derives the rest from the file). Debug
sections are left out, so reformatting or commenting a source keeps its digest; any
change to code, data or relocations does not.

The assembly fallbacks under asm/ hold the disc's opcode words, which make extract
writes and the repository does not track. Their section is digested by its size, and
when asm/ is absent the compile assembles a same-size stand-in for each INCLUDE_ASM.
"""

DIGESTS = ROOT / "tools/config/compiled-digests.json"
WORK = ROOT / "build/compiled-digests"
STAND_INS = WORK / "stand-ins"
STAND_IN_FLAG = "-Wa,-I/work/" + str(STAND_INS.relative_to(ROOT))
FALLBACK_SECTION = ".text.openblood_asm"
VERIFIED_OBJECTS = ROOT / "build/source-tree/obj"
VERIFIED_SCRIPTS = match_scripts.BUILD / "objects"
VENV_PYTHON = ROOT / "tools/third_party/venv/bin/python"
SCRIPT_FLAGS = ("-DOPENBLOOD_ORIGINAL_SCRIPT_IMAGE",)
FLAG_SEPARATOR = "\x1f"

SHF_ALLOC = 0x2
SHT_RELA = 4
SHT_NOBITS = 8
SHT_REL = 9
STB_LOCAL = 0
STT_OBJECT = 1
STT_FUNC = 2
STT_SECTION = 3
STT_FILE = 4


def section_name(elf, index):
    return elf.sections[index].name if 0 < index < len(elf.sections) else f"#{index}"


def symbol_name(name):
    key = _anonymous_namespace_key(name)
    return name if key is None else f"_GLOBAL__N_{key}"


def is_named(symbol):
    return symbol.binding != STB_LOCAL or symbol.kind in (STT_OBJECT, STT_FUNC)


def relocation_target(elf, symbol):
    if is_named(symbol) or symbol.section == 0:
        return ["symbol", symbol_name(symbol.name)]
    return ["at", section_name(elf, symbol.section), symbol.value]


def relocations(elf, section):
    width = 12 if section.kind == SHT_RELA else 8
    rows = []
    for at in range(section.offset, section.offset + section.size, width):
        offset, info = struct.unpack_from("<II", elf.data, at)
        addend = struct.unpack_from("<i", elf.data, at + 8)[0] if width == 12 else None
        rows.append([offset, info & 0xFF, relocation_target(elf, elf.symbol_entry(section.link, info >> 8)), addend])
    return rows


def object_digest(path):
    elf = ELF(path)
    sections = []
    for index, section in enumerate(elf.sections):
        if section.flags & SHF_ALLOC:
            unread = section.kind == SHT_NOBITS or section.name == FALLBACK_SECTION
            contents = b"" if unread else elf.slice(section.offset, section.size)
            sections.append([index, section.name, section.kind, section.flags, section.size, section.alignment,
                             hashlib.sha256(contents).hexdigest()])
        elif section.kind in (SHT_REL, SHT_RELA) and elf.sections[section.info].flags & SHF_ALLOC:
            sections.append([index, "relocations", section.info, relocations(elf, section)])
    symbols = [[symbol_name(s.name), s.kind, s.binding, section_name(elf, s.section), s.value, s.size]
               for s in elf.symbols if s.kind not in (STT_SECTION, STT_FILE) and is_named(s)]
    return hashlib.sha256(json.dumps([sections, symbols]).encode()).hexdigest()


def unit_jobs(work):
    tc = build_sources.load("tools/config/toolchain.json")
    manifest = build_sources.load("tools/config/source-tree.json")
    jobs = []
    for unit in manifest["units"]:
        source = unit["source"]
        obj = work / (source.removeprefix("src/") + ".o")
        jobs.append((source, obj, build_sources.unit_command(tc, source, obj, obj.with_suffix(".d"),
                                                             extra_flags=[STAND_IN_FLAG])))
    for source, entries in build_sources.function_flag_entries(tc, manifest).items():
        if source == "src/engine/system/sysinput.cpp":
            continue
        for entry in entries:
            index = entry["key"][1]
            obj = work / f"{source.removeprefix('src/')}.flag{index}.o"
            drafts = [] if "-UNON_MATCHING" in entry["flags"] else ["-DNON_MATCHING"]
            command = build_sources.unit_command(tc, source, obj, obj.with_suffix(".d"),
                                                 extra_flags=entry["flags"] + drafts + [STAND_IN_FLAG])
            jobs.append((f"{source}{FLAG_SEPARATOR}flag{index}", obj, command))
    return jobs


def docker_image():
    tc = build_sources.load("tools/config/toolchain.json")
    build_sources.verify_compilers(tc, build_sources.load("tools/config/toolchain-files.json"))
    return subprocess.check_output(["docker", "image", "inspect", "--format", "{{.Id}}", tc["image"]], text=True).strip()


def compile_units(work, jobs):
    commands = work / "commands"
    commands.mkdir(parents=True, exist_ok=True)
    for old in commands.glob("*.sh"):
        old.unlink()
    units = unit_jobs(work / "obj")
    for number, (key, obj, command) in enumerate(units):
        obj.parent.mkdir(parents=True, exist_ok=True)
        obj.unlink(missing_ok=True)
        log = obj.with_suffix(".log").relative_to(ROOT)
        (commands / f"{number:05}.sh").write_text(f"{shlex.join(command)} > {shlex.quote(str(log))} 2>&1\n"
                                                   f"echo \"$? {number}\"\n")
    run = f"ls /work/{commands.relative_to(ROOT)}/*.sh | xargs -P {jobs} -n 1 sh"
    result = subprocess.run(build_sources.docker_command(docker_image()) + ["sh", "-c", run],
                            capture_output=True, text=True)
    if result.returncode:
        raise ValueError(f"the compile batch failed: {result.stderr.strip()}")
    failed = [units[int(number)][0] for status, number in (line.split() for line in result.stdout.splitlines())
              if status != "0"]
    if failed:
        raise ValueError("units do not compile: " + ", ".join(sorted(failed)))
    return {key: obj for key, obj, _ in units}


def script_sources(level):
    return match_scripts.level_script_sources(level)


def script_key(level, path):
    return f"src/scripts/{level}/{path.name}"


def compile_scripts(work, jobs):
    objects = {}
    for level in match_scripts.LEVELS:
        paths = script_sources(level)
        errors = match_scripts.compile_units(paths, work / "scripts" / level, jobs, SCRIPT_FLAGS,
                                             include_dirs=(match_scripts.SOURCES / level,))
        broken = sorted(stem for stem, found in errors.items() if found)
        if broken:
            raise ValueError(f"{level} scripts do not compile: " + ", ".join(broken))
        objects.update({script_key(level, path): work / "scripts" / level / f"{path.stem}.o" for path in paths})
    return objects


def write_stand_ins():
    shutil.rmtree(STAND_INS, ignore_errors=True)
    for path, row in fallbacks(build_sources.load("tools/config/source-tree.json")).items():
        target = STAND_INS / path
        target.parent.mkdir(parents=True, exist_ok=True)
        target.write_text(stand_in(row))


def compiled_digests(jobs):
    write_stand_ins()
    return {"decomp": {key: object_digest(obj) for key, obj in sorted(compile_units(WORK, jobs).items())},
            "scripts": {key: object_digest(obj) for key, obj in sorted(compile_scripts(WORK, jobs).items())}}


def verified_unit_objects():
    built = json.loads((ROOT / "build/build-manifest.json").read_text())["objects"]
    objects = {}
    for key, entry in built.items():
        source, _, flag = key.partition(FLAG_SEPARATOR)
        relative = source.removeprefix("src/") + (f".{flag}.o" if flag else ".o")
        path = VERIFIED_OBJECTS / relative
        if build_sources.sha256(path) != entry["object_sha256"]:
            raise ValueError(f"{path} is not the object the verified build compiled")
        objects[key] = path
    return objects


def verified_script_objects():
    objects = {}
    for level in match_scripts.LEVELS:
        for path in script_sources(level):
            obj = VERIFIED_SCRIPTS / level / f"{path.stem}.o"
            if not obj.is_file():
                raise ValueError(f"{script_key(level, path)} was not compiled by the verified script build")
            objects[script_key(level, path)] = obj
    return objects


def differences(expected, actual):
    rows = []
    for group in ("decomp", "scripts"):
        for key in sorted(expected.get(group, {}).keys() | actual.get(group, {}).keys()):
            want, have = expected.get(group, {}).get(key), actual.get(group, {}).get(key)
            if want != have:
                state = "not recorded" if want is None else "not compiled" if have is None else "differs"
                rows.append(f"{key.replace(FLAG_SEPARATOR, ' ')}: {state}")
    return rows


def run_verified(command):
    print("$ " + shlex.join(command), flush=True)
    if subprocess.run(command, cwd=ROOT).returncode:
        raise ValueError(f"{command[1]} did not verify the build against the disc")


def record(jobs):
    python = str(VENV_PYTHON if VENV_PYTHON.exists() else sys.executable)
    run_verified([sys.executable, "tools/build_sources.py", "--strict-data", "--jobs", str(jobs)])
    shutil.rmtree(VERIFIED_SCRIPTS, ignore_errors=True)
    run_verified([python, "tools/port/match_scripts.py", "match", "all", "--data", "--image", "--jobs", str(jobs)])
    verified = {"decomp": {key: object_digest(obj) for key, obj in sorted(verified_unit_objects().items())},
                "scripts": {key: object_digest(obj) for key, obj in sorted(verified_script_objects().items())}}
    rows = differences(verified, compiled_digests(jobs))
    if rows:
        raise ValueError("the disc-free compile does not reproduce the verified objects:\n  " + "\n  ".join(rows))
    DIGESTS.write_text(json.dumps(verified, indent=1, sort_keys=True) + "\n")
    print(f"{DIGESTS.relative_to(ROOT)}: {len(verified['decomp'])} unit objects and "
          f"{len(verified['scripts'])} script objects from the verified build")


def check(jobs):
    expected = json.loads(DIGESTS.read_text())
    actual = compiled_digests(jobs)
    rows = differences(expected, actual)
    for row in rows:
        print(row)
    if rows:
        print(f"{len(rows)} objects differ from the verified build recorded in {DIGESTS.relative_to(ROOT)}; "
              "run make digests with the disc to verify and record them")
        return 1
    print(f"{len(actual['decomp'])} unit objects and {len(actual['scripts'])} script objects "
          "compile as the verified matching build did")
    return 0


def main():
    parser = argparse.ArgumentParser(description=DESCRIPTION, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("command", choices=("record", "check"))
    parser.add_argument("--jobs", type=int, default=min(os.cpu_count() or 4, 16))
    arguments = parser.parse_args()
    try:
        if arguments.command == "record":
            record(arguments.jobs)
            return 0
        return check(arguments.jobs)
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError) as error:
        print(f"compiled_digests.py: {error}", file=sys.stderr)
        return 2


if __name__ == "__main__":
    sys.exit(main())
