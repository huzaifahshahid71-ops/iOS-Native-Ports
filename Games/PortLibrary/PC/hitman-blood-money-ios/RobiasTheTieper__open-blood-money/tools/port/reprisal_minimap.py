"""Make a local, asset-only HUD mod from a Reprisal Android assets folder.

Run with Python 3 and the Arm astcenc CLI. Only the two HUD texture archives
are read. The output belongs in the user's mods directory, outside the port.
"""
import argparse
import io
import json
import math
import struct
import subprocess
import tempfile
import zipfile
from pathlib import Path

from pc_texture_pack import parse_pc_tex, png_bytes
from scene.glb import png_decode

# Match CMapObject::EIconType. The status icons use otherwise unused cells.
ICONS = {
    'ladder': 1, 'interestpoint': 2, 'powerswitch': 3, 'elevator': 4, 'vehicle': 5,
    'exitpoint': 8, 'hitman': 10, 'enemy': 11, 'neutral': 12, 'target': 13,
    'enemydead': 16, 'neutraldead': 17, 'targetdead': 18, 'police': 20,
    'policedead': 21, 'vip': 23, 'vipdead': 24, 'staircase': 25, 'ica': 26,
    'guardquarters': 27, 'optionaltarget': 28, 'optionaltargetdead': 29,
}
STATUS = {'camera': 0, 'trespassing': 6, 'not_trespassing': 7}
SCENES = {'/scenes/hitmanbloodmoney_tex.zip': 'HITMANBLOODMONEY.tex',
          '/scenes/shared/osd.zip': 'OSD.tex'}
CELL = 504
WIDTH, HEIGHT = 4032, 3024


def scene_textures(assets):
    """Read the v1 volume index, or take the two TEX members directly."""
    if all((assets / name).is_file() for name in SCENES.values()):
        for name in SCENES.values():
            yield from parse_pc_tex((assets / name).read_bytes())
        return
    with (assets / 'data_core.pack').open('rb') as index:
        magic, _, version, count, volumes = struct.unpack('<5Q', index.read(40))
        if magic != 0xaaaabbbbccccdddd or version != 1 or volumes != 4 or count > 100000:
            raise ValueError('Unsupported Reprisal pack header')
        index.seek(0xa8)
        for _ in range(count):
            length, = struct.unpack('<Q', index.read(8))
            if length > 4096:
                raise ValueError('Invalid pack entry name')
            name = index.read(length).decode()
            kind, volume, offset = struct.unpack('<BIQ', index.read(13))
            if kind:
                index.seek(offset * 8, 1)
                continue
            size, = struct.unpack('<Q', index.read(8))
            if name not in SCENES:
                continue
            if volume >= volumes or size > 128 << 20:
                raise ValueError(f'Invalid pack entry for {name}')
            pack = f'data_support{volume}.pack' if volume else 'data_core.pack'
            with (assets / pack).open('rb') as source:
                source.seek(offset)
                archive = source.read(size)
            with zipfile.ZipFile(io.BytesIO(archive)) as z:
                member = z.getinfo('SCENES/' + ('SHARED/' if 'shared' in name else '') + SCENES[name])
                if member.file_size > 128 << 20:
                    raise ValueError(f'Unexpected texture archive size for {name}')
                yield from parse_pc_tex(z.read(member))


def decode_icon(texture, cli, tmp):
    pixels = texture['levels'][0]
    if (texture['format'], texture['width'], texture['height'], len(pixels)) != ('AS88', 420, 420, 53 * 53 * 16):
        raise ValueError(f"Unexpected icon format for {texture['name']}")
    # AS88 stores raw 8x8 ASTC blocks. Supply the standard ASTC file header.
    src, dst = tmp / 'icon.astc', tmp / 'icon.png'
    header = struct.pack('<I3B', 0x5ca1ab13, 8, 8, 1) + b''.join(n.to_bytes(3, 'little') for n in (420, 420, 1))
    src.write_bytes(header + pixels)
    subprocess.run([cli, '-dl', str(src), str(dst), '-silent', '-j', '1'], check=True)
    return png_decode(dst.read_bytes())[2]


def blit(atlas, x, y, w, h, rgba):
    if len(rgba) != 4 * w * h or x < 0 or y < 0 or x + w > WIDTH or y + h > HEIGHT:
        raise ValueError('Invalid atlas rectangle')
    for row in range(h):
        start = ((y + row) * WIDTH + x) * 4
        atlas[start:start + w * 4] = rgba[row * w * 4:(row + 1) * w * 4]


def arc_edges(atlas, side, bar, mask):
    """Only a narrow band changes at each of the 256 alpha-test cutoffs.

    Pack these bands next to the sprites. The HUD draws the rest of the
    filled arc from the unmodified bar. Validate the split against every
    non-transparent texel so a different mask cannot silently clip an arc.
    """
    left = 20 if side == 0 else 348
    pixels = [(i % 500, i // 500, mask[4 * i + 3], bar[4 * i:4 * i + 4])
              for i, a in enumerate(bar[3::4]) if a]
    for level in range(1, 256):
        top = 222 + round(220 * math.sin((level - 124) / 128))
        band = bytearray(132 * 36 * 4)
        for x, y, a, color in pixels:
            if not left <= x < left + 132 or (y < top and a >= level) or (y >= top + 36 and a < level):
                raise ValueError('Unsupported arc mask')
            if a >= level and top <= y < top + 36:
                p = ((y - top) * 132 + x - left) * 4
                band[p:p + 4] = color
        slot = side * 256 + level
        blit(atlas, 3024 + slot % 7 * 144 + 6, slot // 7 * 40 + 2, 132, 36, band)


def build(textures, cli):
    atlas = bytearray(WIDTH * HEIGHT * 4)
    seen, hud = set(), {}
    with tempfile.TemporaryDirectory() as tmp:
        for t in textures:
            name = t['name'].lower().removesuffix('.psd')
            if '/mapicons/mapicon_' in name:
                slot = ICONS.get(name.split('/mapicons/mapicon_')[-1])
            elif '/minimap_icon_' in name:
                slot = STATUS.get(name.split('/minimap_icon_')[-1])
            elif name.endswith('/feral/minimap_assets'):
                if (t['width'], t['height'], t['format']) != (500, 500, 'RGBA'):
                    raise ValueError('Unsupported minimap layer')
                hud[t['id']] = t['levels'][0]
                continue
            else:
                continue
            if slot is not None:
                blit(atlas, slot % 6 * CELL + 2, slot // 6 * CELL + 2, 420, 420,
                     decode_icon(t, cli, Path(tmp)))
                seen.add(slot)
    if seen != set(ICONS.values()) | set(STATUS.values()) or set(hud) != {*range(1943, 1949), 1958, 1959}:
        raise ValueError('Incomplete Reprisal minimap textures (expected Android build 86095)')
    for slot, layer in enumerate(range(1943, 1949)):
        blit(atlas, slot * CELL + 2, 5 * CELL + 2, 500, 500, hud[layer])
    for side in range(2):
        arc_edges(atlas, side, hud[1947 + side], hud[1958 + side])
    return png_bytes(WIDTH, HEIGHT, atlas)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('assets', type=Path, help='Reprisal assets directory or folder with both TEX files')
    parser.add_argument('mods', type=Path, help='Open Blood Money user mods directory')
    parser.add_argument('--astcenc', default='astcenc')
    args = parser.parse_args()
    output = args.mods / 'reprisal_minimap'
    manifest = {'schema_version': 1, 'id': 'local.reprisal_minimap', 'name': 'Reprisal minimap artwork',
                'version': '1.0.0', 'category': 'assets',
                'description': 'Locally imported map icons, frame and bars for the Reprisal HUD style.'}
    if output.exists() and (not (output / 'mod.json').is_file() or
                            json.loads((output / 'mod.json').read_text())['id'] != manifest['id']):
        raise ValueError(f'Unrelated mod already exists at {output}')
    atlas = build(scene_textures(args.assets), args.astcenc)
    (output / 'hud').mkdir(parents=True, exist_ok=True)
    (output / 'hud/reprisal_minimap_v1.png').write_bytes(atlas)
    (output / 'mod.json').write_text(json.dumps(manifest, indent=2) + '\n', encoding='utf-8')
    print(f'Created {output}. Enable {manifest["id"]} and choose the Reprisal HUD.')


if __name__ == '__main__':
    main()
