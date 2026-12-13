#!/usr/bin/env python3
"""Copy the Game of the Year add-on packages off a verified Batman: Arkham City Disc 2.

Disc 2 of the Game of the Year Edition carries the add-ons as five Xbox content
packages in content/0000000000000000/57520802/00000002/. The app installs any
file it finds in Documents/DLC at launch, so copy the files this tool writes
there. The packages are game data: keep them private.
"""

import argparse
import json
from pathlib import Path
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from verify_disc import DiscImage, verify

PROJECT = Path(__file__).resolve().parents[1]
CHUNK = 8 * 1024 * 1024


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("disc2", type=Path, help="the Disc 2 ISO")
    parser.add_argument("--out", type=Path, default=PROJECT / "local" / "dlc")
    args = parser.parse_args()

    try:
        manifest = json.loads((PROJECT / "disc-manifest.json").read_text(encoding="utf-8"))
        if verify(args.disc2, manifest) != 2:
            raise ValueError("this is not Disc 2")
        packages = manifest["discs"]["2"]["required_files"]
        args.out.mkdir(mode=0o700, parents=True, exist_ok=True)
        with args.disc2.open("rb") as stream:
            image = DiscImage(stream, args.disc2.stat().st_size)
            for path, size in packages.items():
                entry = image.find_file(path)
                target = args.out / Path(path).name
                if target.is_file() and target.stat().st_size == size:
                    print(f"kept   {target.name}")
                    continue
                partial = target.with_suffix(".partial")
                with partial.open("wb") as output:
                    end = entry.offset + entry.length
                    for offset in range(entry.offset, end, CHUNK):
                        output.write(image.read(offset, min(CHUNK, end - offset)))
                partial.replace(target)
                print(f"copied {target.name} ({size:,} bytes)")
    except (OSError, ValueError, KeyError) as exc:
        parser.exit(1, f"FAIL: {exc}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
