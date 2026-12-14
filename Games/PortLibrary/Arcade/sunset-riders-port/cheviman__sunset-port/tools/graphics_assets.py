"""
Name:        graphics_assets.py
Description: Sunset Riders' tiles and sprite cells as PNG sheets by subject, in the colours the game shows them with,
             and back byte for byte
Version:     0.3.0
Created:     27-11-2026
Modified:    08-12-2026
Author:      Sebastian Toyos

Usage: python tools/graphics_assets.py [rom folder or .zip] [--out FOLDER] [--check]
Writes assets/tiles/NAME.png and assets/sprites/NAME.png, a sheet for each of graphics_subjects.txt's (written by
tools/graphics_subjects.py from what the scenarios show), and assets/tiles/tiles.txt and assets/sprites/sprites.txt,
a line a sheet: NAME CODE ..., its codes in hex in the sheet's order (what the game reads them by:
runtime/src/assets_graphics.c); --check gives the regions back from those listings and the sheets and compares them
with the ROM set's (the tiles' 064e12.16k and 064e11.12k, 1 MB, and the sprites' 064e09.7l and 064e07.3l, 2 MB,
each a word of each chip in turn: tools/ssriders_rom.py).

A sheet is an 8-bit indexed PNG 256 pixels wide: its codes in the ROM's order, 32 tiles of 8 x 8 or 16 cells of
16 x 16 a row (tools/core/konami/graphics.py lays them out), the last row filled with blank ones. Its palette is 16
slots of 16 colours: slot 0 a grey ramp (17 times the pen), slots 1 to 15 the colours of the palettes its codes show
with in the game (graphics_subjects.txt's KIND_colours lines for the sheet, in their order: the program's 16 words
at an address, or the words themselves), the rest black; pen 0 of every slot is see-through, as the chips leave it. A pixel is its pen plus 16 times its
code's slot: 0 for a code no scenario shows (or blank, or shown only as a flash's fill), so the pens come back
whatever the colours.
"""
import sys
from pathlib import Path

TOOLS = Path(__file__).resolve().parent
sys.path[:0] = [str(TOOLS / "core"), str(TOOLS)]
import game_profile  # noqa: E402  (the game's: its root, its ROM set)
import asset_formats  # noqa: E402  (the core's: the PNG sheets as bytes and back)
from konami import graphics  # noqa: E402  (the core's: the tiles and cells as bytes and back)

ROOT = game_profile.ROOT
OUT = ROOT / "assets"
SUBJECTS = ROOT / "graphics_subjects.txt"
GREY = [(17 * pen,) * 3 for pen in range(16)]
SLOTS = 16
SEE_THROUGH = [0 if index % 16 == 0 else 255 for index in range(SLOTS * 16)]   # pen 0: the chips do not draw it
# kind: its lines' word, its folder, its size in pixels, its codes a row, its pens and bytes
KINDS = {
    "tile": ("tiles", 8, 32, graphics.tile_pens, graphics.tile_bytes, graphics.TILE_BYTES),
    "sprite": ("sprites", 16, 16, graphics.cell_pens, graphics.cell_bytes, graphics.CELL_BYTES),
}


def codes_of(fields):
    """The codes of 'CODE' and 'FIRST-LAST' fields (hex)"""
    codes = []
    for field in fields:
        first, _, last = field.partition("-")
        codes.extend(range(int(first, 16), int(last or first, 16) + 1))
    return codes


def rgb(word):
    """An xBGR 555 colour word as (red, green, blue), each 5-bit part widened to 8 bits"""
    return tuple((part << 3 | part >> 2) for part in (word & 31, word >> 5 & 31, word >> 10 & 31))


def load_subjects(program):
    """{kind: {sheet: [codes]}}, {kind: {code: palette}}, {kind: {sheet: [(palette, [16 colours])]}}"""
    if not SUBJECTS.exists():
        raise SystemExit(f"{SUBJECTS}: missing (python tools/graphics_subjects.py)")
    sheets = {kind: {} for kind in KINDS}
    palette_of = {kind: {} for kind in KINDS}
    colours = {kind: {} for kind in KINDS}
    folder_kind = {folder: kind for kind, (folder, *_) in KINDS.items()}
    for line in SUBJECTS.read_text(encoding="ascii").splitlines():
        fields = line.split()
        if not fields or fields[0].startswith("#"):
            continue
        if fields[0] in folder_kind:
            sheets[folder_kind[fields[0]]][fields[1]] = sorted(codes_of(fields[2:]))
        elif fields[0].endswith("_palette"):
            kind = fields[0][:-len("_palette")]
            palette_of[kind].update(dict.fromkeys(codes_of(fields[2:]), int(fields[1])))
        elif fields[0].endswith("_colours"):
            kind = fields[0][:-len("_colours")]
            if fields[3] == "=":
                words = [int(word, 16) for word in fields[4:20]]
            else:
                at = int(fields[3], 16)
                words = [int.from_bytes(program[at + 2 * pen:at + 2 * pen + 2], "big") for pen in range(16)]
            colours[kind].setdefault(fields[1], []).append((int(fields[2]), [rgb(word) for word in words]))
    for kind, named in colours.items():
        for name, palettes in named.items():
            if len(palettes) >= SLOTS:
                raise SystemExit(f"{SUBJECTS}: {kind} sheet {name} has {len(palettes)} palettes, {SLOTS - 1} at most")
    return sheets, palette_of, colours


def write_sheets(kind, region, sheets, palette_of, colours, out):
    """The kind's sheets as PNGs in its folder, the old ones deleted; how many codes show in their colours"""
    folder_name, size, columns, pens_of, _, _ = KINDS[kind]
    folder = out / folder_name
    folder.mkdir(parents=True, exist_ok=True)
    for old in folder.glob("*.png"):
        old.unlink()
    coloured = 0
    blank = [[0] * size for _ in range(size)]
    for name, codes in sheets.items():
        palettes = colours.get(name, [])
        slot_of = {palette: slot for slot, (palette, _) in enumerate(palettes, 1)}
        cells = []
        for code in codes:
            slot = slot_of.get(palette_of.get(code), 0)
            coloured += slot != 0
            cells.append([[16 * slot + pen for pen in row] for row in pens_of(region, code)])
        cells += [blank] * (-len(cells) % columns)
        table = GREY + [colour for _, entries in palettes for colour in entries]
        table += [(0, 0, 0)] * (SLOTS * 16 - len(table))
        asset_formats.write_png_indexed(folder / f"{name}.png", graphics.sheet_rows(cells, size, columns), table, 8,
                                        alphas=SEE_THROUGH)
    return coloured


def write_listing(kind, sheets, out):
    """The kind's listing, KIND/KIND.txt: a line a sheet, its name and its codes in hex in the sheet's order"""
    folder_name = KINDS[kind][0]
    lines = [f"# The {folder_name}' sheets (tools/graphics_assets.py): a line a sheet, NAME CODE ..., its codes in hex "
             f"in the order the sheet lays them out, {KINDS[kind][2]} a row"]
    lines += [" ".join([name] + [f"{code:04X}" for code in codes]) for name, codes in sheets.items()]
    (out / folder_name / f"{folder_name}.txt").write_text("\n".join(lines) + "\n", encoding="ascii")


def read_listing(kind, out):
    """{sheet: [codes]} from the kind's listing, KIND/KIND.txt"""
    folder_name = KINDS[kind][0]
    path = out / folder_name / f"{folder_name}.txt"
    if not path.exists():
        raise SystemExit(f"{path}: missing (python tools/graphics_assets.py)")
    sheets = {}
    for line in path.read_text(encoding="ascii").splitlines():
        fields = line.split()
        if fields and not fields[0].startswith("#"):
            sheets[fields[0]] = [int(field, 16) for field in fields[1:]]
    return sheets


def read_sheets(kind, sheets, out, length):
    """The kind's region rebuilt from its sheets: each pixel's pen at its code's place"""
    folder_name, size, columns, _, bytes_of, entry = KINDS[kind]
    region = bytearray(length)
    for name, codes in sheets.items():
        path = out / folder_name / f"{name}.png"
        if not path.exists():
            raise SystemExit(f"{path}: missing")
        rows, _ = asset_formats.read_png_indexed(path)
        pens = [[pixel & 15 for pixel in row] for row in rows]
        for code, cell in zip(codes, graphics.sheet_cells(pens, size, columns, len(codes))):
            region[code * entry:(code + 1) * entry] = bytes_of(cell)
    return bytes(region)


def main():
    arguments = sys.argv[1:]
    check = "--check" in arguments
    if check:
        arguments.remove("--check")
    out = OUT
    if "--out" in arguments:
        position = arguments.index("--out")
        out = Path(arguments[position + 1])
        del arguments[position:position + 2]
    source = Path(arguments[0]) if arguments else ROOT / "rom"
    sets = game_profile.rom.load_set(source)
    regions = {"tile": game_profile.rom.build_tiles(sets), "sprite": game_profile.rom.build_sprites(sets)}
    if check:
        differ = False
        for kind, original in regions.items():
            rebuilt = read_sheets(kind, read_listing(kind, out), out, len(original))
            if rebuilt != original:
                places = [place for place in range(len(original)) if rebuilt[place] != original[place]]
                print(f"the {KINDS[kind][0]}: {len(places)} bytes differ from the ROM set's, the first at {places[0]:06X}")
                differ = True
        if differ:
            return 1
        print(f"the tiles and the sprites ({out}): the same as the ROM set's, byte for byte")
        return 0
    sheets, palette_of, colours = load_subjects(game_profile.rom.build_program(sets))
    report = []
    for kind, region in regions.items():
        coloured = write_sheets(kind, region, sheets[kind], palette_of[kind], colours[kind], out)
        write_listing(kind, sheets[kind], out)
        report.append(f"{len(sheets[kind])} {KINDS[kind][0]} sheets ({coloured} of "
                      f"{len(region) // KINDS[kind][5]} codes in their colours)")
    print(f"{out}: " + ", ".join(report))
    return 0


if __name__ == "__main__":
    sys.exit(main())
