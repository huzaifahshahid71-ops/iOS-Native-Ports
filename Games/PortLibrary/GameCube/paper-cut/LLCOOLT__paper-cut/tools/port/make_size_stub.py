#!/usr/bin/env python3
"""A file of zero bytes of a given size, for tests (testpass.py user_gen): "make_size_stub.py DEST SIZE".

The remake release check (port/src/common/remake_elf_pc.c rtRemakeVersion) looks only at a few files' sizes, so a
stub of the right size, or one byte off, stands in for one of them in a test folder: nothing of the remake is in it.
"""
import os
import sys


def main():
    if len(sys.argv) != 3:
        sys.exit("usage: make_size_stub.py DEST SIZE")
    dest, size = sys.argv[1], int(sys.argv[2])
    os.makedirs(os.path.dirname(os.path.abspath(dest)), exist_ok=True)
    with open(dest, "wb") as f:
        f.write(bytes(size))


if __name__ == "__main__":
    main()
