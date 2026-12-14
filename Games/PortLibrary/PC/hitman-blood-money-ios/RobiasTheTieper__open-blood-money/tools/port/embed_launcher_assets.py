"""Embed launcher art and fonts so the desktop binary can run from any folder."""
from pathlib import Path
import sys


def main():
    output, *assets = map(Path, sys.argv[1:])
    with output.open("w", encoding="ascii") as header:
        for path in assets:
            name = path.stem.replace("-", "")
            # Keep the full font notices with copies of the standalone executable.
            retain = " __attribute__((used))" if path.suffix == ".txt" else ""
            header.write(f"static const unsigned char {name}[]{retain} =\n")
            data = path.read_bytes()
            for offset in range(0, len(data), 64):
                chunk = data[offset:offset + 64]
                header.write('"' + ''.join(f'\\x{byte:02x}' for byte in chunk) + '"\n')
            header.write(";\n")


if __name__ == "__main__":
    main()
