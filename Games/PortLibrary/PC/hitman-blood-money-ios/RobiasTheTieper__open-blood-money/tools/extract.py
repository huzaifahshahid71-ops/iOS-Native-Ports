#!/usr/bin/env python3
import hashlib
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.disc import CHUNK, root_files
from matching.fallbacks import assembly, fallbacks
from matching.hybrid import text_section
from tools.match import load, reference, sha256


def copy_extent(iso, entry, target):
    with iso.open("rb") as source, target.open("wb") as output:
        source.seek(entry.offset)
        remaining = entry.size
        while remaining:
            block = source.read(min(CHUNK, remaining))
            if not block:
                raise ValueError(f"{iso.name} ends inside {entry.name}")
            output.write(block)
            remaining -= len(block)


def extract_executables(disc):
    iso = ROOT / disc["iso"]
    files = None
    for executable in disc["executables"]:
        target = ROOT / executable["reference"]
        if target.is_file():
            if sha256(target) != executable["sha256"]:
                raise ValueError(f"{executable['reference']} differs from the disc's; remove it to extract it again")
            continue
        if files is None:
            if not iso.is_file():
                raise ValueError(f"put the original disc image in the repository root as {disc['iso']}")
            files = root_files(iso)
        entry = files[executable["disc_path"]]
        target.parent.mkdir(parents=True, exist_ok=True)
        partial = target.with_name(target.name + ".partial")
        copy_extent(iso, entry, partial)
        if sha256(partial) != executable["sha256"]:
            partial.unlink()
            raise ValueError(f"{executable['disc_path']} on the disc differs from tools/config/disc.json")
        partial.replace(target)
        print(f"{executable['reference']}: {entry.size:,} bytes from the disc")


def write_fallbacks(manifest):
    original = reference(manifest)
    text = text_section(original)
    wanted = fallbacks(manifest)
    written = 0
    for path, row in wanted.items():
        code = original.slice(text.offset + row["address"] - text.address, row["size"])
        if hashlib.sha256(code).hexdigest() != row["sha256"]:
            raise ValueError(f"reference bytes for {row['id']} differ from tools/config/source-tree.json")
        target = ROOT / path
        content = assembly(row, code)
        if not target.is_file() or target.read_text() != content:
            target.parent.mkdir(parents=True, exist_ok=True)
            target.write_text(content)
            written += 1
    directory = ROOT / "asm"
    stale = [path for path in directory.rglob("*") if path.is_file() and path.relative_to(ROOT).as_posix() not in wanted]
    for path in stale:
        path.unlink()
    for path in sorted((path for path in directory.rglob("*") if path.is_dir()), reverse=True):
        if not any(path.iterdir()):
            path.rmdir()
    size = sum(row["size"] for row in wanted.values())
    print(f"asm/: {len(wanted):,} assembly fallbacks ({size:,} bytes of opcode words), "
          f"{written:,} written, {len(stale):,} stale files removed")


def main():
    try:
        extract_executables(load("tools/config/disc.json"))
        write_fallbacks(load("tools/config/source-tree.json"))
    except (OSError, KeyError, ValueError) as error:
        print(f"extract.py: {error}", file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    sys.exit(main())
