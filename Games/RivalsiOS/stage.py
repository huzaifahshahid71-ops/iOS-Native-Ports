#!/usr/bin/env python3
"""Stage the verified Rivals executables for local ReXGlue code generation."""

import argparse
import hashlib
import json
import sys
from pathlib import Path
from tempfile import TemporaryDirectory


PROJECT = Path(__file__).resolve().parent
sys.path.insert(0, str(PROJECT / "tools"))
from verify_disc import DiscImage, verify


def stage(iso: Path, work: Path) -> None:
    manifest = json.loads((PROJECT / "disc-manifest.json").read_text(encoding="utf-8"))
    disc_number = verify(iso, manifest)
    executables = manifest["discs"][str(disc_number)]["executables"]
    work.mkdir(mode=0o700, parents=True, exist_ok=True)
    with TemporaryDirectory(dir=work) as scratch, iso.open("rb") as stream:
        image = DiscImage(stream, iso.stat().st_size)
        staged = Path(scratch)
        for name, expected in executables.items():
            entry = image.find_file(name)
            executable = image.read(entry.offset, entry.length)
            if hashlib.sha256(executable).hexdigest() != expected:
                raise ValueError(f"{name} changed after disc verification")
            (staged / name).write_bytes(executable)

        (work / "input").mkdir(exist_ok=True)
        for name in executables:
            update(staged / name, work / "input" / name)

        files = (Path("nfs_rivals_manifest.toml"), Path("templates/codegen/register_cpp.inja"))
        for relative in files:
            source = staged / relative.name
            target = work / relative
            source.write_bytes((PROJECT / relative).read_bytes())
            target.parent.mkdir(parents=True, exist_ok=True)
            update(source, target)


def update(source: Path, target: Path) -> None:
    if not target.is_file() or source.read_bytes() != target.read_bytes():
        source.replace(target)


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("iso", type=Path, help="path to the original Rivals ISO")
    parser.add_argument("--work-dir", type=Path, default=PROJECT / "local")
    args = parser.parse_args()
    try:
        stage(args.iso, args.work_dir)
    except (OSError, ValueError) as exc:
        parser.exit(1, f"FAIL Need for Speed Rivals: {exc}\n")
    print(f"Staged Rivals executables in {args.work_dir.resolve()}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
