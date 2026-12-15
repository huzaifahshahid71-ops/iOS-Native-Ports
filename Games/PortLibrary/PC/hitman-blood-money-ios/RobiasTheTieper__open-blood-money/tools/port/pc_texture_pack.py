#!/usr/bin/env python3
"""Build a texture pack for the port from a PC (Steam) install of the game.

  pc_texture_pack.py build <pc install> <out> [--scene NAME ...]
      Decodes level 0 of every PC scene texture into <out>/<scene>/<id>.png and
      writes <out>/manifest.csv. U8V8 bump maps are skipped.
  pc_texture_pack.py compare <pc install> <ps2 scene> [--iso ISO]
      Lists one scene's PS2 and PC textures side by side by ID, to check that
      the two builds number their textures the same way. <ps2 scene> is a disc
      path such as SCENES/M00/M00_MAIN.ZIP, or a local .ZIP or .TEX.

The PC .TEX: a 16-byte header (offset of a 2048-entry table indexed by texture
ID, offset of a second table, 0, 4), then records of
  u32 size, char type[4], char type2[4] (FourCCs stored reversed), u32 id,
  u16 height, u16 width, u32 mips, u32 flags x 3, a NUL-terminated name,
  for each mip u32 size and the data, and for PALN a u32 colour count and the
  palette.
"""
import argparse
import csv
import io
import struct
import sys
import zipfile
import zlib
from pathlib import Path

RECORD = struct.Struct('<I4s4sIHHIIII')
TABLE_ENTRIES = 2048


def png_bytes(width, height, rgba):
    rows = bytearray()
    stride = width * 4
    for y in range(height):
        rows.append(0)
        rows += rgba[y * stride:(y + 1) * stride]

    def chunk(kind, payload):
        body = kind + payload
        return struct.pack('>I', len(payload)) + body + struct.pack('>I', zlib.crc32(body) & 0xffffffff)

    header = struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0)
    return b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', header) + chunk(b'IDAT', zlib.compress(bytes(rows), 6)) + chunk(b'IEND', b'')


def parse_pc_tex(data):
    table_offset, _, _, _ = struct.unpack_from('<4I', data, 0)
    table = struct.unpack_from(f'<{TABLE_ENTRIES}I', data, table_offset)
    textures = []
    for texture_id, offset in enumerate(table):
        if not offset:
            continue
        size, kind, kind2, record_id, height, width, mips, flags0, flags1, flags2 = RECORD.unpack_from(data, offset)
        position = offset + RECORD.size
        end = data.index(b'\0', position)
        name = data[position:end].decode('latin-1')
        position = end + 1
        levels = []
        for _ in range(mips):
            level_size, = struct.unpack_from('<I', data, position)
            levels.append(data[position + 4:position + 4 + level_size])
            position += 4 + level_size
        palette = b''
        fourcc = kind[::-1].decode('latin-1')
        if fourcc == 'PALN':
            count, = struct.unpack_from('<I', data, position)
            palette = data[position + 4:position + 4 + count * 4]
        textures.append({
            'id': texture_id, 'record_id': record_id, 'format': fourcc.strip(), 'width': width, 'height': height,
            'mips': mips, 'flags': (flags0, flags1, flags2), 'name': name, 'levels': levels, 'palette': palette,
        })
    return textures


def rgb565(value):
    r = (value >> 11) & 0x1f
    g = (value >> 5) & 0x3f
    b = value & 0x1f
    return (r << 3) | (r >> 2), (g << 2) | (g >> 4), (b << 3) | (b >> 2)


def color_block(block, offset, allow_transparent):
    c0, c1, bits = struct.unpack_from('<HHI', block, offset)
    p0 = rgb565(c0)
    p1 = rgb565(c1)
    if c0 > c1 or not allow_transparent:
        palette = [p0 + (255,), p1 + (255,),
                   tuple((2 * a + b) // 3 for a, b in zip(p0, p1)) + (255,),
                   tuple((a + 2 * b) // 3 for a, b in zip(p0, p1)) + (255,)]
    else:
        palette = [p0 + (255,), p1 + (255,), tuple((a + b) // 2 for a, b in zip(p0, p1)) + (255,), (0, 0, 0, 0)]
    return [palette[(bits >> (2 * i)) & 3] for i in range(16)]


def decode_dxt(data, width, height, explicit_alpha):
    out = bytearray(width * height * 4)
    block_size = 16 if explicit_alpha else 8
    offset = 0
    for by in range(0, height, 4):
        for bx in range(0, width, 4):
            if explicit_alpha:
                alpha_bits, = struct.unpack_from('<Q', data, offset)
                texels = color_block(data, offset + 8, False)
                texels = [t[:3] + ((((alpha_bits >> (4 * i)) & 0xf) * 17),) for i, t in enumerate(texels)]
            else:
                texels = color_block(data, offset, True)
            offset += block_size
            for i, texel in enumerate(texels):
                x = bx + (i & 3)
                y = by + (i >> 2)
                if x < width and y < height:
                    p = (y * width + x) * 4
                    out[p:p + 4] = bytes(texel)
    return out


def decode_level0(texture):
    # RGBA texels and PALN palettes are stored R, G, B, A (checked against the
    # menu logo's red lettering and the red HUD arrows).
    width, height = texture['width'], texture['height']
    level = texture['levels'][0] if texture['levels'] else b''
    kind = texture['format']
    if kind == 'DXT1':
        return decode_dxt(level, width, height, False)
    if kind == 'DXT3':
        return decode_dxt(level, width, height, True)
    if kind == 'RGBA':
        return bytearray(level[:width * height * 4])
    if kind == 'I8':
        out = bytearray(width * height * 4)
        out[0::4] = level[:width * height]
        out[1::4] = level[:width * height]
        out[2::4] = level[:width * height]
        out[3::4] = b'\xff' * (width * height)
        return out
    if kind == 'PALN':
        palette = texture['palette']
        out = bytearray(width * height * 4)
        for i, index in enumerate(level[:width * height]):
            out[i * 4:i * 4 + 4] = palette[index * 4:index * 4 + 4]
        return out
    return None


def scene_archives(install):
    for path in sorted(Path(install, 'Scenes').rglob('*')):
        if path.suffix.upper() == '.ZIP':
            yield path


def archive_texture(path):
    with zipfile.ZipFile(path) as bundle:
        for info in bundle.infolist():
            if info.filename.upper().endswith('.TEX'):
                return Path(info.filename.replace('\\', '/')).stem, bundle.read(info)
    return None, None


def build(arguments):
    out = Path(arguments.out)
    wanted = {name.lower() for name in arguments.scene} if arguments.scene else None
    rows = []
    for archive in scene_archives(arguments.install):
        scene, data = archive_texture(archive)
        if not data or (wanted and scene.lower() not in wanted):
            continue
        folder = out / scene.lower()
        folder.mkdir(parents=True, exist_ok=True)
        written = 0
        for texture in parse_pc_tex(data):
            if texture['format'] == 'U8V8':
                continue
            rgba = decode_level0(texture)
            if rgba is None:
                print(f'{scene} {texture["id"]}: format {texture["format"]} not decoded', file=sys.stderr)
                continue
            (folder / f'{texture["id"]}.png').write_bytes(png_bytes(texture['width'], texture['height'], rgba))
            rows.append((scene.lower(), texture['id'], texture['name'], texture['format'], texture['width'], texture['height']))
            written += 1
        print(f'{scene}: {written} textures')
    out.mkdir(parents=True, exist_ok=True)
    manifest = out / 'manifest.csv'
    built = {row[0] for row in rows}
    if manifest.exists():
        with open(manifest, newline='') as handle:
            kept = [tuple(row) for row in list(csv.reader(handle))[1:] if row and row[0] not in built]
        rows = kept + rows
    with open(manifest, 'w', newline='') as handle:
        writer = csv.writer(handle)
        writer.writerow(('scene', 'id', 'name', 'format', 'width', 'height'))
        writer.writerows(rows)


def ps2_scene(path, iso):
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import tex_dump
    data, stem = tex_dump.load_input(path, iso)
    scene = stem
    local = Path(path)
    archive = local.read_bytes() if local.exists() and local.suffix.upper() == '.ZIP' else None
    if archive is None and path.upper().endswith('.ZIP') and not local.exists():
        import disc
        with open(iso, 'rb') as image:
            archive = disc.read_path(image, path)
    if archive is not None:
        with zipfile.ZipFile(io.BytesIO(archive)) as bundle:
            for info in bundle.infolist():
                if info.filename.upper().endswith('.SUP'):
                    scene = Path(info.filename.replace('\\', '/')).stem
    return scene, tex_dump.parse_texture_buffer(data)


def compare(arguments):
    sys.path.insert(0, str(Path(__file__).resolve().parent))
    import disc
    iso = arguments.iso or str(disc.default_iso())
    scene, ps2 = ps2_scene(arguments.ps2, iso)
    pc = None
    for archive in scene_archives(arguments.install):
        name, data = archive_texture(archive)
        if name and name.lower() == scene.lower():
            pc = {texture['id']: texture for texture in parse_pc_tex(data)}
            break
    if pc is None:
        raise SystemExit(f'no PC scene named {scene}')
    ps2_by_id = {texture['id']: texture for texture in ps2}
    matched = same_aspect = name_match = 0
    print(f'scene {scene}: {len(ps2_by_id)} PS2 textures, {len(pc)} PC textures')
    print(f'{"id":>5}  {"PS2 name":24} {"PS2 size":>9}  {"PC name tail":24} {"PC size":>9} {"PC fmt":6}')
    for texture_id in sorted(set(ps2_by_id) | set(pc)):
        a = ps2_by_id.get(texture_id)
        b = pc.get(texture_id)
        a_name = a['name'] if a else '-'
        a_size = f'{a["width"]}x{a["height"]}' if a else '-'
        b_tail = b['name'].split('/')[-1][-24:] if b else '-'
        b_size = f'{b["width"]}x{b["height"]}' if b else '-'
        if a and b:
            matched += 1
            same_aspect += a['width'] * b['height'] == a['height'] * b['width']
            name_match += bool(a['name']) and (a['name'].lower() in b['name'].lower() or b_tail.lower().startswith(a['name'].lower()[:12]))
        print(f'{texture_id:>5}  {a_name[:24]:24} {a_size:>9}  {b_tail:24} {b_size:>9} {b["format"] if b else "-":6}')
    print(f'{matched} IDs in both; {same_aspect} with the same aspect; {name_match} whose names agree')


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest='command', required=True)
    build_parser = commands.add_parser('build')
    build_parser.add_argument('install')
    build_parser.add_argument('out')
    build_parser.add_argument('--scene', action='append')
    compare_parser = commands.add_parser('compare')
    compare_parser.add_argument('install')
    compare_parser.add_argument('ps2')
    compare_parser.add_argument('--iso')
    arguments = parser.parse_args()
    if arguments.command == 'build':
        build(arguments)
    else:
        compare(arguments)


if __name__ == '__main__':
    main()
