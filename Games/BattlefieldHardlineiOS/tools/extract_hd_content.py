#!/usr/bin/env python3
"""Copy Battlefield Hardline's two HD Content install packages out of a verified Disc 1 image.

The app installs each package on its next launch when the file is in its Documents folder under its
own name, 454109E000000001 or 454109E000000002.
"""

import argparse
import json
from pathlib import Path
import sys

TOOLS = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS))
from verify_disc import DiscImage, verify


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("disc1", type=Path, help="the Disc 1 ISO")
    parser.add_argument("destination", type=Path, help="folder to write the two packages into")
    args = parser.parse_args()
    manifest = json.loads((TOOLS.parent / "disc-manifest.json").read_text(encoding="utf-8"))
    try:
        if verify(args.disc1, manifest) != 1:
            raise ValueError("this is not Disc 1; the HD Content packages are on Disc 1")
        args.destination.mkdir(parents=True, exist_ok=True)
        with args.disc1.open("rb") as stream:
            image = DiscImage(stream, args.disc1.stat().st_size)
            for package, size in manifest["discs"]["1"]["required_files"].items():
                entry = image.find_file(package)
                if entry.length != size:
                    raise ValueError(f"unexpected package size {entry.length}")
                target = args.destination / Path(package).name
                with target.open("wb") as out:
                    stream.seek(entry.offset)
                    left = entry.length
                    while left:
                        block = stream.read(min(left, 64 << 20))
                        if not block:
                            raise ValueError("the image ended inside the package")
                        out.write(block)
                        left -= len(block)
                print(f"Wrote {target} ({size} bytes)")
    except (OSError, ValueError) as exc:
        parser.exit(1, f"FAIL: {exc}\n")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
