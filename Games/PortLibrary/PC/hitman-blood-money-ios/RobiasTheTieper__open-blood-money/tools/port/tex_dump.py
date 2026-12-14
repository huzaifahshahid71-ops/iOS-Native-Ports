#!/usr/bin/env python3
import argparse
import collections
import concurrent.futures
import io
import json
import struct
import zipfile
import zlib
from pathlib import Path

import disc

HEADER = struct.Struct('<4I')
HANDLE = struct.Struct('<4I')
RECORD = struct.Struct('<2H2f2f24sIIIIfHHIIIIB3x2I')

PSMCT32 = 0x00
PSMT8 = 0x13
PSMT4 = 0x14

FORMAT_NAMES = {0: 'ZPF1555', 1: 'ZPF4444', 2: 'ZPF0888', 3: 'ZPF8888', 4: 'ZPFABGR', 5: 'ZPFP256', 6: 'ZPFP16'}
PSM_NAMES = {PSMCT32: 'PSMCT32', PSMT8: 'PSMT8', PSMT4: 'PSMT4'}
MIN_FILTERS = {
    0: ('nearest', 'none'),
    1: ('linear', 'none'),
    2: ('nearest', 'nearest'),
    3: ('nearest', 'linear'),
    4: ('linear', 'nearest'),
    5: ('linear', 'linear'),
}


def block_ct32(bx, by):
    return (bx & 1) | ((by & 1) << 1) | ((bx & 2) << 1) | ((by & 2) << 2) | ((bx & 4) << 2)


def block_t4(bx, by):
    return (by & 1) | ((bx & 1) << 1) | ((by & 2) << 1) | ((bx & 2) << 2) | ((by & 4) << 2)


def column_word(cx, cy, column):
    return column * 16 + (cx & 1) + ((cy & 1) << 1) + ((cx >> 1) << 2)


def address_ct32(x, y, bw):
    page = (y >> 5) * bw + (x >> 6)
    block = block_ct32((x >> 3) & 7, (y >> 3) & 3)
    word = column_word(x & 7, y & 1, (y >> 1) & 3)
    return ((page * 32 + block) * 64 + word) * 8


def address_t8(x, y, bw):
    page = (y >> 6) * (bw >> 1) + (x >> 7)
    block = block_ct32((x >> 4) & 7, (y >> 4) & 3)
    column = (y >> 2) & 3
    row = y & 3
    cx = ((x & 7) + 4 * ((row >> 1) ^ (column & 1))) & 7
    word = column_word(cx, row & 1, column)
    byte = (row >> 1) | (((x >> 3) & 1) << 1)
    return (((page * 32 + block) * 64 + word) * 4 + byte) * 2


def address_t4(x, y, bw):
    page = (y >> 7) * (bw >> 1) + (x >> 7)
    block = block_t4((x >> 5) & 3, (y >> 4) & 7)
    column = (y >> 2) & 3
    row = y & 3
    cx = ((x & 7) + 4 * ((row >> 1) ^ (column & 1))) & 7
    word = column_word(cx, row & 1, column)
    nibble = (row >> 1) | (((x >> 3) & 3) << 1)
    return ((page * 32 + block) * 64 + word) * 8 + nibble


ADDRESS = {PSMCT32: address_ct32, PSMT8: address_t8, PSMT4: address_t4}
NIBBLES = {PSMCT32: 8, PSMT8: 2, PSMT4: 1}


def make_buf_width(dim_x, index_color):
    if index_color:
        return (dim_x + 127) // 128 * 2
    return (dim_x + 63) // 64


def texture_psm(paletted, colors):
    if not paletted:
        return PSMCT32
    return PSMT4 if colors < 17 else PSMT8


def location_mode(psm):
    return {PSMCT32: 0, PSMT8: 2, PSMT4: 3}[psm]


def upload_locations(width, height, mode):
    locations = []
    w = width
    h = height
    while True:
        up_mode = 0
        up_w = w
        up_h = h
        b4h = (w & 0x7f) == 0 or ((w & 0x1f) == 0 and w < 0x80)
        b4v = (h & 0x7f) == 0 or ((h & 0xf) == 0 and h < 0x80)
        b8h = (w & 0xf) == 0
        b8v = (h & 0x3) == 0
        if mode == 3:
            if b4h and b4v:
                up_w = h >> 1
                up_h = w >> 2
            else:
                up_mode = PSMT4
        elif mode == 2:
            if b8h and b8v:
                up_w = w >> 1
                up_h = h >> 1
            else:
                up_mode = PSMT8
        buffer_width = make_buf_width(up_w, ((up_mode - 2) & 0xffff) < 2)
        locations.append((up_mode, up_w, up_h, buffer_width))
        w >>= 1
        h >>= 1
        if w < 8 or h < 8:
            return locations


def level_location(width, height, psm, level):
    locations = upload_locations(width, height, location_mode(psm))
    if level < len(locations):
        return locations[level]
    w = max(width >> level, 1)
    h = max(height >> level, 1)
    return psm, w, h, make_buf_width(w, psm != PSMCT32)


PERMUTATIONS = {}


def level_permutation(psm, w, h, tbw, up_mode, up_w, up_h, dbw):
    key = (psm, w, h, tbw, up_mode, up_w, up_h, dbw)
    if key in PERMUTATIONS:
        return PERMUTATIONS[key]
    if up_mode == psm and up_w == w and up_h == h and dbw == tbw:
        PERMUTATIONS[key] = None
        return None
    write = ADDRESS[up_mode]
    width = NIBBLES[up_mode]
    memory = {}
    for y in range(up_h):
        for x in range(up_w):
            base = write(x, y, dbw)
            source = (y * up_w + x) * width
            for i in range(width):
                memory[base + i] = source + i
    read = ADDRESS[psm]
    unit = NIBBLES[psm]
    permutation = []
    for y in range(h):
        for x in range(w):
            nibble = memory.get(read(x, y, tbw), -unit)
            permutation.append(nibble // unit)
    PERMUTATIONS[key] = permutation
    return permutation


def parse_texture_buffer(data):
    texture_list, handle_table, used_size, handle_count = HEADER.unpack_from(data, 0)
    handles = [HANDLE.unpack_from(data, handle_table + i * HANDLE.size) for i in range(handle_count)]
    list_offset = handles[texture_list][0]
    count, = struct.unpack_from('<I', data, list_offset)
    record_handles = struct.unpack_from(f'<{count}I', data, list_offset + 4)
    textures = []
    for index, record_handle in enumerate(record_handles):
        if not record_handle:
            continue
        fields = RECORD.unpack_from(data, handles[record_handle][0])
        textures.append(record_from_fields(index, record_handle, fields, handles))
    return textures


def handle_offset(handles, handle):
    return handles[handle][0] if handle else 0


def record_from_fields(index, record_handle, fields, handles):
    (size_x, size_y, offset_x, offset_y, speed_x, speed_y, name, user_data, anim_data, fmt, data_size,
     scale, texture_id, draw_entry_id, flags, palette, texture, material, mips, pad0, pad1) = fields
    return {
        'index': index,
        'handle': record_handle,
        'id': texture_id,
        'name': name.split(b'\0')[0].decode('latin-1'),
        'format': fmt,
        'width': size_x,
        'height': size_y,
        'offset': [offset_x, offset_y],
        'move_speed': [speed_x, speed_y],
        'scale': scale,
        'data_size': data_size,
        'flags': flags,
        'material': material,
        'mips': mips,
        'user_data_handle': user_data,
        'anim_data_handle': anim_data,
        'palette_handle': palette,
        'data_handle': texture,
        'palette_offset': handle_offset(handles, palette),
        'data_offset': handle_offset(handles, texture),
        'palette_size': handles[palette][1] if palette else 0,
        'data_handle_size': handles[texture][1] if texture else 0,
    }


def flag_fields(flags):
    return {
        'colors': flags & 0x1fff,
        'normal_map': (flags >> 13) & 1,
        'L': (flags >> 14) & 3,
        'K': (flags >> 16) & 0xfff,
        'mmag': (flags >> 28) & 1,
        'mmin': (flags >> 29) & 7,
    }


def signed_k(k):
    return k - 0x1000 if k & 0x800 else k


def sampler_hints(fields, mips):
    min_filter, mip_filter = MIN_FILTERS.get(fields['mmin'], ('linear', 'none'))
    if mips < 2:
        mip_filter = 'none'
    return {
        'mag': 'linear' if fields['mmag'] else 'nearest',
        'min': min_filter,
        'mip': mip_filter,
        'lod_shift': fields['L'],
        'lod_bias': signed_k(fields['K']) / 16.0,
    }


def level_sizes(texture):
    sizes = []
    for level in range(max(texture['mips'], 1)):
        sizes.append((max(texture['width'] >> level, 1), max(texture['height'] >> level, 1)))
    return sizes


def level_byte_size(psm, width, height, level):
    shift = {PSMCT32: 2, PSMT8: 4, PSMT4: 5}[psm]
    return (((width * height) >> shift) >> (2 * level)) * 16


def read_padded(data, offset, size):
    chunk = data[offset:offset + size]
    return chunk + bytes(size - len(chunk))


NORMAL_CLUT_BLOCKS = {PSMT8: [0, 4, 8, 12, 16], PSMT4: [0, 1, 4, 5, 16]}


def clut_raster(psm, normal_map):
    if psm == PSMT8:
        return (48, 32) if normal_map else (16, 16)
    return (40, 2) if normal_map else (8, 2)


def clut_memory(width, height):
    memory = {}
    for y in range(height):
        for x in range(width):
            memory[address_ct32(x, y, 1) // 8] = y * width + x
    return memory


def csm1_point(entry):
    columns = entry & 7
    halves = (entry >> 4) & 1
    rows = (entry >> 3) & 1
    pairs = entry >> 5
    return columns + 8 * halves, rows + 2 * pairs


def clut_entry_raster(memory, entry, block):
    x, y = csm1_point(entry)
    return memory[block * 64 + address_ct32(x, y, 1) // 8]


def decode_palette(data, texture, psm, normal_map):
    count = 256 if psm == PSMT8 else 16
    width, height = clut_raster(psm, normal_map)
    raw = read_padded(data, texture['palette_offset'], width * height * 4)
    memory = clut_memory(width, height)
    palette = []
    for entry in range(count):
        if normal_map:
            alphas = [raw[clut_entry_raster(memory, entry, block) * 4 + 3] for block in NORMAL_CLUT_BLOCKS[psm][:4]]
            palette.append(bytes(alphas))
            continue
        p = clut_entry_raster(memory, entry, 0) * 4
        palette.append(bytes(raw[p:p + 4]))
    return palette


LOW_NIBBLE = bytes(i & 15 for i in range(256))
HIGH_NIBBLE = bytes(i >> 4 for i in range(256))


def level_elements(raw, psm):
    if psm == PSMT4:
        out = bytearray(len(raw) * 2)
        out[0::2] = raw.translate(LOW_NIBBLE)
        out[1::2] = raw.translate(HIGH_NIBBLE)
        return bytes(out)
    return raw


def gather(elements, order, width):
    blank = bytes(width)
    count = len(elements) // width
    return b''.join(elements[i * width:(i + 1) * width] if 0 <= i < count else blank for i in order)


def decode_level(data, texture, psm, palette, level, offset):
    w, h = level_sizes(texture)[level]
    tbw = make_buf_width(w, psm != PSMCT32)
    up_mode, up_w, up_h, dbw = level_location(texture['width'], texture['height'], psm, level)
    size = level_byte_size(psm, texture['width'], texture['height'], level)
    raw = read_padded(data, texture['data_offset'] + offset, size)
    permutation = level_permutation(psm, w, h, tbw, up_mode, up_w, up_h, dbw)
    order = range(w * h) if permutation is None else permutation
    swizzled = up_mode != psm
    if psm == PSMCT32:
        return gather(raw, order, 4), size, swizzled
    elements = level_elements(raw, psm)
    indices = bytes(elements[i] if 0 <= i < len(elements) else 0 for i in order)
    return b''.join(map(palette.__getitem__, indices)), size, swizzled


def decode_texture(data, texture):
    fields = flag_fields(texture['flags'])
    psm = texture_psm(texture['palette_handle'] != 0, fields['colors'])
    normal_map = psm != PSMCT32 and fields['normal_map'] == 1
    palette = decode_palette(data, texture, psm, normal_map) if psm != PSMCT32 else None
    levels = []
    offset = 0
    for level, (w, h) in enumerate(level_sizes(texture)):
        rgba, size, swizzled = decode_level(data, texture, psm, palette, level, offset)
        levels.append({'width': w, 'height': h, 'source_offset': offset, 'source_size': size,
                       'swizzled': swizzled, 'rgba': rgba})
        offset += size
    return psm, fields, levels


def png_bytes(width, height, rgba):
    stride = width * 4
    rows = b''.join(b'\0' + rgba[y * stride:(y + 1) * stride] for y in range(height))
    chunks = [
        (b'IHDR', struct.pack('>IIBBBBB', width, height, 8, 6, 0, 0, 0)),
        (b'IDAT', zlib.compress(rows, 6)),
        (b'IEND', b''),
    ]
    out = bytearray(b'\x89PNG\r\n\x1a\n')
    for kind, body in chunks:
        out += struct.pack('>I', len(body)) + kind + body
        out += struct.pack('>I', zlib.crc32(kind + body) & 0xffffffff)
    return bytes(out)


def checker(x, y):
    return 0xcc if ((x >> 3) ^ (y >> 3)) & 1 else 0x99


def contact_sheet(images, cell, columns):
    rows = (len(images) + columns - 1) // columns
    width = columns * (cell + 2)
    height = max(rows, 1) * (cell + 2)
    sheet = bytearray(width * height * 4)
    for i in range(0, len(sheet), 4):
        sheet[i:i + 4] = b'\x20\x20\x20\xff'
    for n, (w, h, rgba) in enumerate(images):
        scale = max(1, (max(w, h) + cell - 1) // cell)
        ox = (n % columns) * (cell + 2) + 1
        oy = (n // columns) * (cell + 2) + 1
        for y in range(min(cell, h // scale + (1 if h % scale else 0))):
            sy = min(y * scale, h - 1)
            for x in range(min(cell, w // scale + (1 if w % scale else 0))):
                sx = min(x * scale, w - 1)
                p = (sy * w + sx) * 4
                r, g, b, a = rgba[p:p + 4]
                c = checker(x, y)
                q = ((oy + y) * width + ox + x) * 4
                sheet[q] = (r * a + c * (255 - a)) // 255
                sheet[q + 1] = (g * a + c * (255 - a)) // 255
                sheet[q + 2] = (b * a + c * (255 - a)) // 255
                sheet[q + 3] = 255
    return width, height, bytes(sheet)


def safe_name(name):
    return ''.join(c if c.isalnum() or c in '-_.' else '_' for c in name).strip('_') or 'texture'


def load_input(path, iso):
    local = Path(path)
    if local.exists():
        return local.read_bytes(), local.stem
    with open(iso, 'rb') as image:
        data = disc.read_path(image, path)
    if path.upper().endswith('.ZIP'):
        return scene_texture(data), Path(path).stem
    return data, Path(path).stem


def scene_texture(archive):
    with zipfile.ZipFile(io.BytesIO(archive)) as bundle:
        for info in bundle.infolist():
            if info.filename.upper().endswith('.TEX'):
                return bundle.read(info)
    return None


def texture_entry(texture, psm, fields, levels):
    return {
        'index': texture['index'],
        'handle': texture['handle'],
        'id': texture['id'],
        'name': texture['name'],
        'format': FORMAT_NAMES.get(texture['format'], str(texture['format'])),
        'psm': PSM_NAMES[psm],
        'width': texture['width'],
        'height': texture['height'],
        'mips': texture['mips'],
        'colors': fields['colors'],
        'flags': f"0x{texture['flags']:08x}",
        'normal_map': fields['normal_map'],
        'L': fields['L'],
        'K': fields['K'],
        'mmag': fields['mmag'],
        'mmin': fields['mmin'],
        'sampler': sampler_hints(fields, texture['mips']),
        'material': texture['material'],
        'data_size': texture['data_size'],
        'palette_size': texture['palette_size'],
        'scale': texture['scale'],
        'offset': texture['offset'],
        'move_speed': texture['move_speed'],
        'anim_data_handle': texture['anim_data_handle'],
        'levels': [{'width': level['width'], 'height': level['height'], 'swizzled': level['swizzled'],
                    'source_offset': level['source_offset'], 'source_size': level['source_size'],
                    'crc32': f"{zlib.crc32(level['rgba']) & 0xffffffff:08x}"} for level in levels],
    }


def dump(arguments):
    data, stem = load_input(arguments.input, arguments.iso)
    out = arguments.out or Path('build/tex') / stem
    out.mkdir(parents=True, exist_ok=True)
    textures = parse_texture_buffer(data)
    entries = []
    sheet_images = []
    raw = open(arguments.raw, 'wb') if arguments.raw else None
    raw_offset = 0
    for texture in textures:
        psm, fields, levels = decode_texture(data, texture)
        entry = texture_entry(texture, psm, fields, levels)
        stem_name = f"{texture['index']:04d}_{texture['id']}_{safe_name(texture['name'])}"
        if not arguments.no_png:
            for n, level in enumerate(levels if arguments.mips else levels[:1]):
                suffix = f'_mip{n}' if n else ''
                (out / f'{stem_name}{suffix}.png').write_bytes(png_bytes(level['width'], level['height'], level['rgba']))
        entry['png'] = f'{stem_name}.png'
        if raw:
            entry['raw_offset'] = raw_offset
            for level in levels:
                raw.write(level['rgba'])
                raw_offset += len(level['rgba'])
        sheet_images.append((levels[0]['width'], levels[0]['height'], levels[0]['rgba']))
        entries.append(entry)
    if raw:
        raw.close()
    if arguments.crc:
        with open(arguments.crc, 'w') as listing:
            for e in entries:
                for level, info in enumerate(e['levels']):
                    listing.write(f"{e['index']} {level} {info['width']} {info['height']} {info['crc32']}\n")
    if arguments.sheet:
        width, height, sheet = contact_sheet(sheet_images, arguments.cell, arguments.columns)
        (out / 'sheet.png').write_bytes(png_bytes(width, height, sheet))
    (out / 'textures.json').write_text(json.dumps(entries, indent=1))
    with open(out / 'textures.csv', 'w') as table:
        table.write('index,id,name,format,psm,width,height,mips,colors,flags,normal_map,mag,min,mip,lod_bias\n')
        for e in entries:
            s = e['sampler']
            name = e['name'].replace('"', '""')
            table.write(f"{e['index']},{e['id']},\"{name}\",{e['format']},{e['psm']},{e['width']},{e['height']},"
                        f"{e['mips']},{e['colors']},{e['flags']},{e['normal_map']},{s['mag']},{s['min']},{s['mip']},{s['lod_bias']}\n")
    print(f'{len(entries)} textures -> {out}')


def survey_scene(path, iso):
    with open(iso, 'rb') as image:
        data = scene_texture(disc.read_path(image, path))
    if data is None:
        return path, None, []
    rows = []
    for texture in parse_texture_buffer(data):
        psm, fields, levels = decode_texture(data, texture)
        rows.append({
            'scene': path,
            'index': texture['index'],
            'id': texture['id'],
            'name': texture['name'],
            'format': FORMAT_NAMES.get(texture['format'], str(texture['format'])),
            'psm': PSM_NAMES[psm],
            'colors': fields['colors'],
            'normal_map': fields['normal_map'],
            'mips': texture['mips'],
            'width': texture['width'],
            'height': texture['height'],
            'mmag': fields['mmag'],
            'mmin': fields['mmin'],
            'L': fields['L'],
            'K': signed_k(fields['K']),
            'palette_size': texture['palette_size'],
            'animated': texture['anim_data_handle'] != 0,
            'scrolling': texture['move_speed'] != [0.0, 0.0],
            'levels': [(level['width'], level['height'], level['swizzled']) for level in levels],
            'notes': texture_notes(texture, psm, fields),
            'crc32': [f"{zlib.crc32(level['rgba']) & 0xffffffff:08x}" for level in levels],
        })
    return path, len(data), rows


def texture_notes(texture, psm, fields):
    notes = []
    expected = sum(level_byte_size(psm, texture['width'], texture['height'], level)
                   for level in range(len(level_sizes(texture))))
    if expected != texture['data_size']:
        notes.append(f"data_size {texture['data_size']} != levels {expected}")
    if texture['data_offset'] and expected > texture['data_handle_size']:
        notes.append(f"levels {expected} > handle {texture['data_handle_size']}")
    locations = upload_locations(texture['width'], texture['height'], location_mode(psm))
    if texture['mips'] > len(locations):
        notes.append(f'mips {texture["mips"]} > located {len(locations)}')
    pal_need = (256 if psm == PSMT8 else 16) * 4 if psm != PSMCT32 else 0
    if fields['normal_map']:
        pal_need = 6144 if psm == PSMT8 else 320
    if pal_need and texture['palette_size'] < pal_need:
        notes.append(f"palette {texture['palette_size']} < {pal_need}")
    if psm == PSMCT32 and fields['colors']:
        notes.append(f"colors {fields['colors']} without palette")
    if psm != PSMCT32 and texture['format'] not in (5, 6):
        notes.append('paletted with direct format')
    if psm == PSMCT32 and texture['format'] in (5, 6):
        notes.append('palette format without palette')
    if psm == PSMT8 and texture['format'] == 6 or psm == PSMT4 and texture['format'] == 5:
        notes.append('colour count disagrees with format')
    for level, (w, h) in enumerate(level_sizes(texture)):
        up_mode, up_w, up_h, dbw = level_location(texture['width'], texture['height'], psm, level)
        tbw = make_buf_width(w, psm != PSMCT32)
        page_h = {PSMCT32: 32, PSMT8: 64, PSMT4: 128}[psm]
        if up_mode == psm and psm != PSMCT32 and h > page_h and (dbw >> 1) != (tbw >> 1):
            notes.append(f'level {level} {w}x{h} buffer width {dbw} vs {tbw}')
        if w * h * {PSMCT32: 32, PSMT8: 8, PSMT4: 4}[psm] % 128:
            notes.append(f'level {level} {w}x{h} not whole qwords')
    return notes


def counted(counter, names):
    return [dict(zip(names, key if isinstance(key, tuple) else (key,)), count=count)
            for key, count in sorted(counter.items(), key=lambda kv: (-kv[1], str(kv[0])))]


def power_of_two(value):
    return value & (value - 1) == 0


def survey(arguments):
    with open(arguments.iso, 'rb') as image:
        scenes = sorted(name for name, _, _ in disc.walk(image)
                        if name.upper().startswith('SCENES/') and name.upper().endswith('.ZIP'))
    rows = []
    sizes = {}
    with concurrent.futures.ProcessPoolExecutor(arguments.jobs) as pool:
        for path, size, scene_rows in pool.map(survey_scene, scenes, [arguments.iso] * len(scenes)):
            sizes[path] = size
            rows.extend(scene_rows)
    formats = collections.Counter()
    mips = collections.Counter()
    samplers = collections.Counter()
    uploads = collections.Counter()
    palettes = collections.Counter()
    shapes = collections.Counter()
    extras = collections.Counter()
    notes = collections.Counter()
    note_examples = {}
    for row in rows:
        formats[(row['format'], row['psm'], row['colors'], row['normal_map'])] += 1
        mips[(row['psm'], row['normal_map'], row['mips'])] += 1
        samplers[(row['mmag'], row['mmin'], row['L'], row['K'])] += 1
        palettes[(row['psm'], row['normal_map'], row['palette_size'])] += 1
        shapes[(row['psm'], power_of_two(row['width']) and power_of_two(row['height']),
                row['width'] == row['height'])] += 1
        extras[('animated', row['animated'])] += 1
        extras[('scrolling', row['scrolling'])] += 1
        for w, h, swizzled in row['levels']:
            uploads[(row['psm'], 'swizzled as PSMCT32' if swizzled else 'native PSM', f'{w}x{h}')] += 1
        for note in row['notes']:
            notes[note] += 1
            note_examples.setdefault(note, f"{row['scene']} #{row['index']} {row['name']}")
    report = {
        'scenes': len(scenes),
        'scenes_with_tex': sum(1 for size in sizes.values() if size),
        'textures': len(rows),
        'formats': counted(formats, ['format', 'psm', 'colors', 'normal_map']),
        'mips': counted(mips, ['psm', 'normal_map', 'mips']),
        'samplers': counted(samplers, ['mmag', 'mmin', 'L', 'K']),
        'palettes': counted(palettes, ['psm', 'normal_map', 'palette_size']),
        'shapes': counted(shapes, ['psm', 'power_of_two', 'square']),
        'extras': counted(extras, ['kind', 'value']),
        'uploads': counted(uploads, ['psm', 'upload', 'size']),
        'notes': [{'note': k, 'count': v, 'example': note_examples[k]} for k, v in sorted(notes.items(), key=lambda kv: -kv[1])],
        'scene_sizes': sizes,
    }
    out = arguments.out or Path('build/tex/survey.json')
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_text(json.dumps(report, indent=1))
    crc_out = out.with_name(out.stem + '-crc.json')
    crc_out.write_text(json.dumps([{k: row[k] for k in ('scene', 'index', 'id', 'name', 'crc32')} for row in rows]))
    print(f"{report['textures']} textures in {report['scenes_with_tex']} of {report['scenes']} scenes -> {out}")
    for table in ('formats', 'mips', 'samplers', 'palettes', 'shapes', 'extras'):
        print(f'\n{table}')
        for entry in report[table]:
            print('  ' + ', '.join(f'{k}={v}' for k, v in entry.items()))
    print(f"\nnotes: {sum(notes.values())}")
    for entry in report['notes']:
        print(f"  {entry['count']} {entry['note']} (e.g. {entry['example']})")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--iso', type=Path, default=disc.default_iso())
    commands = parser.add_subparsers(dest='command', required=True)
    dumping = commands.add_parser('dump')
    dumping.add_argument('input')
    dumping.add_argument('--out', type=Path)
    dumping.add_argument('--mips', action='store_true')
    dumping.add_argument('--no-png', action='store_true')
    dumping.add_argument('--sheet', action='store_true')
    dumping.add_argument('--cell', type=int, default=128)
    dumping.add_argument('--columns', type=int, default=12)
    dumping.add_argument('--raw', type=Path)
    dumping.add_argument('--crc', type=Path)
    surveying = commands.add_parser('survey')
    surveying.add_argument('--out', type=Path)
    surveying.add_argument('--jobs', type=int, default=12)
    arguments = parser.parse_args()
    if arguments.command == 'dump':
        dump(arguments)
    else:
        survey(arguments)


if __name__ == '__main__':
    main()
