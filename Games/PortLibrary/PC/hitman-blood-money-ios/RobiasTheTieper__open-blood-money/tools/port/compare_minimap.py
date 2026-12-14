"""Compare aligned minimap regions in two lossless screenshots.

Example for the desktop HUD with a 200 pixel minimap:
    python tools/port/compare_minimap.py reference.png port.png diff.png --rect 40 840 200
The output shows absolute RGB differences, scaled by --gain. Alpha is ignored.
"""
import argparse
from pathlib import Path

from scene.glb import png_decode
from pc_texture_pack import png_bytes


def crop(path, x, y, side):
    w, h, rgba = png_decode(path.read_bytes())
    if side <= 0 or x < 0 or y < 0 or x + side > w or y + side > h:
        raise ValueError(f'Minimap region outside {path} ({w}x{h})')
    return b''.join(rgba[(row * w + x) * 4:(row * w + x + side) * 4] for row in range(y, y + side))


def compare(reference, actual, gain):
    if len(reference) != len(actual) or not reference or gain < 1:
        raise ValueError('Expected equally sized nonempty RGBA regions and positive gain')
    diff = bytearray(len(actual))
    total = peak = changed = 0
    for i in range(0, len(actual), 4):
        delta = [abs(reference[j] - actual[j]) for j in range(i, i + 3)]
        total += sum(delta)
        peak = max(peak, *delta)
        changed += any(delta)
        diff[i:i + 3] = bytes(min(255, gain * d) for d in delta)
        diff[i + 3] = 255
    return diff, changed, total / (len(actual) // 4 * 3), peak


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('reference', type=Path)
    parser.add_argument('actual', type=Path)
    parser.add_argument('diff', type=Path)
    parser.add_argument('--rect', type=int, nargs=3, required=True, metavar=('X', 'Y', 'SIDE'))
    parser.add_argument('--actual-origin', type=int, nargs=2, metavar=('X', 'Y'),
                        help='Use when the port displays its minimap in a different corner')
    parser.add_argument('--gain', type=int, default=4)
    args = parser.parse_args()
    if args.diff.resolve() in (args.reference.resolve(), args.actual.resolve()):
        parser.error('Choose an output path distinct from both inputs')
    x, y, side = args.rect
    reference = crop(args.reference, x, y, side)
    actual = crop(args.actual, *(args.actual_origin or (x, y)), side)
    diff, changed, mean, peak = compare(reference, actual, args.gain)
    args.diff.write_bytes(png_bytes(side, side, diff))
    print(f'{changed}/{side * side} pixels differ, mean absolute RGB error {mean:.4f}, peak {peak}/255')


if __name__ == '__main__':
    main()
