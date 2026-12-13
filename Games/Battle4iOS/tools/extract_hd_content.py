#!/usr/bin/env python3
"""Copy Battlefield 4's HD Content install package out of a verified Disc 1 image.

The app installs the package on its next launch when the file is in its Documents folder under its
own name, 454109BA00000000.
"""

import argparse
import json
from pathlib import Path
import sys

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
from verify_disc import DiscImage, verify

PACKAGE = "Content/0000000000000000/454109BA/00000002/454109BA00000000"


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("disc1", type=Path, help="the Disc 1 ISO")
    parser.add_argument("destination", type=Path, help="folder to write 454109BA00000000 into")
    args = parser.parse_args()
    manifest = json.loads((TOOLS.parent / "disc-manifest.json").read_text(encoding="utf-8"))
    try:
        if verify(args.disc1, manifest) != 1:
            raise ValueError("this is not Disc 1; the HD Content package is on Disc 1")
        size = manifest["discs"]["1"]["required_files"][PACKAGE]
        args.destination.mkdir(parents=True, exist_ok=True)
        target = args.destination / Path(PACKAGE).name
        with args.disc1.open("rb") as stream, target.open("wb") as out:
            entry = DiscImage(stream, args.disc1.stat().st_size).find_file(PACKAGE)
            if entry.length != size:
                raise ValueError(f"unexpected package size {entry.length}")
            stream.seek(entry.offset)
            left = entry.length
            while left:
                block = stream.read(min(left, 64 << 20))
                if not block:
                    raise ValueError("the image ended inside the package")
                out.write(block)
                left -= len(block)
    except (OSError, ValueError) as exc:
        parser.exit(1, f"FAIL: {exc}\n")
    print(f"Wrote {target} ({size} bytes)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
