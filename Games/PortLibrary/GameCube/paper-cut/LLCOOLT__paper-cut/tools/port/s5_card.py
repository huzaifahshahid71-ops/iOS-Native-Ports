#!/usr/bin/env python3
"""A card for the Adventure setup step 2 rows (tests/port/testpass/s5_*.json): a full-run segment's checkpoint in
each of the card's first files, each with a Paper Cut block of its own (port/include/port/cardsave_pc.h: text at
0x3800 of the slot, which the game neither fills nor checksums), written to DEST.

Each --file gives one file's block as lines joined by '|' ("id=...|s.playable_luigi=1|run.rando=PC1-..."); the
magic line comes first by itself. "keep" leaves the checkpoint's own block; "none" clears it (a GameCube or Dolphin
save). "{user}" in a block stands for the user folder (DEST's, two folders up from "USA/Card A"), with forward
slashes. --one N writes a card file holding only file N (1-4) as file 1, for a save warp ($TTYD_LOAD_SAVE).

usage: s5_card.py DEST SEGMENT --file SPEC [--file SPEC ...] [--one N] [--region us]
"""
import argparse
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import full_run  # noqa: E402

EXTRA_AT, EXTRA_SIZE, MAGIC = 0x3800, 0x7F0, b"pcx1\n"


def with_block(slot, spec):
    if spec == "keep":
        return slot
    image = bytearray(slot)
    image[EXTRA_AT:EXTRA_AT + EXTRA_SIZE] = bytes(EXTRA_SIZE)
    if spec != "none":
        text = MAGIC + "".join(line + "\n" for line in spec.split("|") if line).encode()
        if len(text) >= EXTRA_SIZE:
            sys.exit(f"s5_card: block too long ({len(text)} bytes)")
        image[EXTRA_AT:EXTRA_AT + len(text)] = text
    return bytes(image)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("dest")
    ap.add_argument("segment", help="its name (02_frankly) or index")
    ap.add_argument("--file", action="append", default=[], help="a file's block (see above), in order")
    ap.add_argument("--one", type=int, default=0, help="only this file (1-4), as file 1")
    ap.add_argument("--region", default="us", choices=sorted(full_run.REGIONS))
    a = ap.parse_args()
    if not 1 <= len(a.file) <= 4:
        sys.exit("s5_card: one to four --file")
    segs = [s for s in full_run.segments() if a.segment in (s[1], str(s[0]))]
    if not segs or segs[0][0] == 0:
        sys.exit(f"s5_card: no checkpoint segment {a.segment}")
    idx, name, script = segs[0]
    ck = full_run.checkpoint(a.region, name, script)
    if ck is None:
        sys.exit(f"s5_card: {name} has no checkpoint (full_run.py --record, or --gen)")
    with open(ck, "rb") as f:
        slot = f.read()
    user = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(a.dest)))).replace(os.sep, "/")
    files = [with_block(slot, spec.replace("{user}", user)) for spec in a.file]
    if a.one:
        files = [files[a.one - 1]]
    card = bytearray(full_run.gci_from_slot(files[0], a.region))
    head = full_run.GCI_HEADER + full_run.META
    for i, image in enumerate(files):
        for copy in (0, 4):  # the file and its backup
            at = head + (i + copy) * full_run.SLOT
            card[at:at + full_run.SLOT] = image
    os.makedirs(os.path.dirname(os.path.abspath(a.dest)), exist_ok=True)
    with open(a.dest, "wb") as f:
        f.write(bytes(card))


if __name__ == "__main__":
    main()
