#!/usr/bin/env python3
"""Write port/engine/drawing/old/_sdl/pipelineseedsdl.h from pipelines.txt files.

  pipeline_seed.py PIPELINES.TXT [...]

A pipelines.txt is what the port keeps in the user's cache folder: the draw
states it made pipelines for (drawlistsdl.cpp). Play every mission with an
empty one, then give it here: the states are built into the executable and made
when the renderer opens, so no player meets one first in play.
"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUTPUT = ROOT / "port/engine/drawing/old/_sdl/pipelineseedsdl.h"
HEADER = "openblood pipelines "


def main():
    if len(sys.argv) < 2:
        sys.exit(__doc__)
    states, header = set(), None
    for path in sys.argv[1:]:
        lines = Path(path).read_text().splitlines()
        if not lines or not lines[0].startswith(HEADER):
            sys.exit(f"{path}: not a pipelines.txt")
        if header and lines[0] != header:
            sys.exit(f"{path}: {lines[0]!r}, the others are {header!r}")
        header = lines[0]
        states.update(line.strip() for line in lines[1:] if line.strip())
    out = [
        "#ifndef OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PIPELINESEEDSDL_H",
        "#define OPENBLOOD_PORT_ENGINE_DRAWING_OLD__SDL_PIPELINESEEDSDL_H",
        "",
        "// The draw states (SDrawStateSDL) a play through every mission made pipelines",
        "// for, in pipelines.txt's line format (drawlistsdl.cpp): made when the draw",
        "// list opens, so a player meets none of them first in play. Written by",
        f"// tools/port/pipeline_seed.py ({header}).",
        "static const char *const s_apPipelineSeed[] = {",
        *(f'    "{state}",' for state in sorted(states)),
        "};",
        "",
        "#endif",
        "",
    ]
    # Keep the checkout's line endings (CRLF in a Windows working tree).
    newline = "\r\n" if OUTPUT.exists() and b"\r\n" in OUTPUT.read_bytes() else "\n"
    OUTPUT.write_text("\n".join(out), newline=newline)
    print(f"{OUTPUT}: {len(states)} states")


if __name__ == "__main__":
    main()
