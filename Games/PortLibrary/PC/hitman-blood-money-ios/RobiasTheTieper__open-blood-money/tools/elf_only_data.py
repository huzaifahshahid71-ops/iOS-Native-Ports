#!/usr/bin/env python3
import argparse
import os
from pathlib import Path
import struct
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.elf import ELF

OBJECTS = ROOT / "build/source-tree/obj"
DRAFT_OBJECTS = ROOT / "build/elf-only-data/drafts"
GAME_PREFIXES = ("engine/", "hitman3/", "common/", "audiolib/")
DATA_SECTIONS = (".data", ".sdata", ".rodata", ".bss", ".sbss")
ASSEMBLY_SECTION = ".text.openblood_asm"


def scan_object(path):
    elf = ELF(path)
    defined = set()
    for symbol in elf.symbols:
        if symbol.name and symbol.section != 0 and symbol.binding in (1, 2):
            defined.add(symbol.name)
    referenced = set()
    for section in elf.sections:
        if section.kind not in (4, 9):
            continue
        target = elf.sections[section.info].name
        if target == ASSEMBLY_SECTION or target.startswith(".mdebug"):
            continue
        width = 12 if section.kind == 4 else 8
        for position in range(section.offset, section.offset + section.size, width):
            info = struct.unpack_from("<I", elf.data, position + 4)[0]
            symbol = elf.symbol_entry(section.link, info >> 8)
            if symbol.section == 0 and symbol.name:
                referenced.add(symbol.name)
    return defined, referenced


def reference_data():
    reference = ELF(ROOT / "extracted/HITMAN3.ELF")
    data = {}
    for symbol in reference.symbols:
        if not symbol.name or not 0 < symbol.section < len(reference.sections):
            continue
        section = reference.sections[symbol.section].name
        if section in DATA_SECTIONS:
            data[symbol.name] = (section, symbol.size)
    return data


def draft_units():
    units = []
    for path in sorted((ROOT / "src").rglob("*.c*")):
        relative = path.relative_to(ROOT / "src").as_posix()
        if relative.startswith(GAME_PREFIXES) and "#ifdef NON_MATCHING" in path.read_text(errors="replace"):
            units.append("src/" + relative)
    return units


def compile_drafts(jobs):
    DRAFT_OBJECTS.mkdir(parents=True, exist_ok=True)
    pending = draft_units()
    running = []
    while pending or running:
        while pending and len(running) < jobs:
            source = pending.pop(0)
            output = DRAFT_OBJECTS / (source.replace("/", "_") + ".o")
            command = [sys.executable, str(ROOT / "tools/compile_unit.py"), "-D", "NON_MATCHING", "-o", str(output), source]
            running.append((source, subprocess.Popen(command, cwd=ROOT, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)))
        source, process = running.pop(0)
        if process.wait() != 0:
            sys.exit(f"{source}: NON_MATCHING compile failed")


def demangle(names):
    result = subprocess.run(["c++filt"], input="\n".join(names), capture_output=True, text=True)
    return result.stdout.split("\n")


def main():
    parser = argparse.ArgumentParser(description="List data symbols that game code references but no source defines")
    parser.add_argument("--drafts", action="store_true", help="also compile every unit with NON_MATCHING drafts")
    parser.add_argument("--jobs", type=int, default=os.cpu_count())
    arguments = parser.parse_args()
    if not OBJECTS.is_dir():
        sys.exit("run python3 tools/build_sources.py first")
    defined = set()
    referenced = {}
    objects = [(path, path.relative_to(OBJECTS).as_posix()) for path in sorted(OBJECTS.rglob("*.o"))]
    if arguments.drafts:
        compile_drafts(arguments.jobs)
        objects += [(path, "drafts") for path in sorted(DRAFT_OBJECTS.glob("*.o"))]
    for path, relative in objects:
        names, references = scan_object(path)
        defined |= names
        if relative == "drafts" or relative.startswith(GAME_PREFIXES):
            for name in references:
                referenced.setdefault(name, set()).add(relative)
    data = reference_data()
    missing = sorted(name for name in referenced if name not in defined and name in data)
    total = 0
    for name, pretty in zip(missing, demangle(missing)):
        section, size = data[name]
        total += size
        print(f"{section:8} {size:7}  {pretty}")
    print(f"{len(missing)} data symbols ({total} bytes) referenced by game code and defined only in the ELF")


if __name__ == "__main__":
    main()
