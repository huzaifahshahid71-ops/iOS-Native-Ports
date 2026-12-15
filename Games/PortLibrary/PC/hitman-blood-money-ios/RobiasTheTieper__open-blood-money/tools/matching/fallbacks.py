from pathlib import Path, PurePosixPath
import re
import struct

ROOT = Path(__file__).resolve().parents[2]
INCLUDE_ASM = re.compile(r'^INCLUDE_ASM\("([^"]+)", (ob_\w+)\);', re.M)


def included(sources, root=ROOT):
    found = []
    for source in sources:
        for path, marker in INCLUDE_ASM.findall((root / source).read_text(errors="replace")):
            parts = PurePosixPath(path).parts
            if parts[0] != "asm" or ".." in parts or PurePosixPath(path).suffix != ".s":
                raise ValueError(f"{source}: INCLUDE_ASM path {path} must be an .s file under asm/")
            found.append((path, marker))
    return found


def fallbacks(manifest, root=ROOT):
    rows = {row["id"]: row for row in manifest["ranges"]}
    found = {}
    for path, marker in included([unit["source"] for unit in manifest["units"]], root):
        if marker not in rows:
            raise ValueError(f"INCLUDE_ASM marker {marker} for {path} is not a source-tree range")
        found[path] = rows[marker]
    return found


def missing(sources, root=ROOT):
    return sorted(path for path, _ in included(sources, root) if not (root / path).is_file())


def assembly(row, code):
    header = (f"# {row['display_name']}\n# ELF symbol: {row['symbol']}\n"
              f"# Original address: 0x{row['address']:08x}; size: 0x{row['size']:x}\n")
    return header + "".join(f".word 0x{word:08x} # {row['address'] + 4 * index:08x}\n"
                            for index, (word,) in enumerate(struct.iter_unpack("<I", code)))


def stand_in(row):
    return f".space {row['size']}\n"
