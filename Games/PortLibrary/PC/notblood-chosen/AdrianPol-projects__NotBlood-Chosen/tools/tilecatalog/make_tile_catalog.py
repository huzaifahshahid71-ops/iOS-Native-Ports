#!/usr/bin/env python3
"""Picture catalog of Blood's tiles (textures), with each tile's number written next to it.

  python3 -I make_tile_catalog.py ART_DIR PALETTE OUT_DIR [NOTE]
    ART_DIR  folder with TILES000.ART ... TILES017.ART (from your Blood folder)
    PALETTE  BLOOD.RFF (the palette is read out of it) or a BLOOD.PAL (768 bytes)
    OUT_DIR  where to write:
      sheets/TILES000.png ...  one picture per ART file: every tile in it, its number under it
      sheets/TEXTURES_1.png ...  only the wall/floor/ceiling textures (both sides 32-256, powers of 2)
      tiles.tsv                number, size, average colour, file (one line per tile)
      index.html               all sheets on one page

Nothing of Blood is in this repository: run it on your own game files.
"""
import glob
import os
import struct
import sys

from PIL import Image, ImageDraw, ImageFont

CELL = 112          # picture area per tile
LABEL = 20          # text under it
COLS = 16


def read_arts(d):
    tiles = {}
    for fn in sorted(glob.glob(os.path.join(d, '*.ART')) + glob.glob(os.path.join(d, '*.art'))):
        b = open(fn, 'rb').read()
        if b[:8] == b'BUILDART':
            b = b[8:]
        ver, _, start, end = struct.unpack_from('<4i', b, 0)
        if ver != 1:
            continue
        n = end - start + 1
        xs = struct.unpack_from('<%dh' % n, b, 16)
        ys = struct.unpack_from('<%dh' % n, b, 16 + 2 * n)
        anm = struct.unpack_from('<%dI' % n, b, 16 + 4 * n)
        o = 16 + 8 * n
        for i in range(n):
            w, h = xs[i], ys[i]
            if w > 0 and h > 0:
                tiles[start + i] = dict(w=w, h=h, px=b[o:o + w * h], anm=anm[i], file=os.path.basename(fn).upper(), first=start)
                o += w * h
    return tiles


def rff_crypt(data, key):
    out = bytearray(data)
    for i in range(len(out)):
        out[i] ^= (key >> 1) & 0xff
        key = (key + 1) & 0xffff
    return bytes(out)


def read_palette(path):
    b = open(path, 'rb').read()
    if b[:4] == b'RFF\x1a':   # Blood's archive (resource.cpp), as gamefiles.js reads it
        version, = struct.unpack_from('<H', b, 4)
        offset, count = struct.unpack_from('<II', b, 8)
        d = b[offset:offset + count * 48]
        if version & 0xff00 == 0x300:
            d = rff_crypt(d, (offset + (version & 0xff) * offset) & 0xffff)
        pal = None
        for i in range(count):
            e = d[i * 48:(i + 1) * 48]
            typ = e[33:36].split(b'\0')[0].decode('latin1').upper()
            name = e[36:44].split(b'\0')[0].decode('latin1').upper()
            flags = e[32]
            at, size = struct.unpack_from('<II', e, 16)
            if typ == 'PAL' and name == 'BLOOD':
                data = b[at:at + size]
                if flags & 16:
                    data = rff_crypt(data[:256], 0) + data[256:]
                pal = data[:768]
                break
        if pal is None:
            sys.exit('BLOOD.PAL is not in ' + path)
    else:
        pal = b[:768]
    if len(pal) < 768:
        sys.exit('palette too short')
    if all(v < 64 for v in pal):
        pal = bytes((v << 2) | (v >> 4) for v in pal)
    return [tuple(pal[i * 3:i * 3 + 3]) for i in range(256)]


def tile_image(t, pal):
    w, h, px = t['w'], t['h'], t['px']
    im = Image.new('RGBA', (w, h))
    data = []
    for y in range(h):
        for x in range(w):
            c = px[x * h + y]          # ART pixels go column by column
            data.append((0, 0, 0, 0) if c == 255 else pal[c] + (255,))
    im.putdata(data)
    return im


def checker(w, h):
    im = Image.new('RGBA', (w, h), (70, 0, 70, 255))
    d = ImageDraw.Draw(im)
    for y in range(0, h, 8):
        for x in range(0, w, 8):
            if (x // 8 + y // 8) % 2:
                d.rectangle([x, y, x + 7, y + 7], fill=(95, 20, 95, 255))
    return im


def font(size):
    for f in ('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', '/usr/share/fonts/dejavu/DejaVuSans-Bold.ttf'):
        if os.path.exists(f):
            return ImageFont.truetype(f, size)
    return ImageFont.load_default()


def draw_sheet(tiles, pal, nums, title, note, path, f_id, f_small):
    rows = (len(nums) + COLS - 1) // COLS
    head = 58 if note else 40
    sheet = Image.new('RGB', (COLS * CELL, head + rows * (CELL + LABEL)), (24, 22, 22))
    d = ImageDraw.Draw(sheet)
    d.text((8, 10), title + '   (the number under each picture is the tile id to type in)', fill=(255, 220, 120), font=f_id)
    if note:
        d.text((8, 32), note, fill=(255, 140, 140), font=f_small)
    bg = checker(CELL - 6, CELL - 6)
    for k, n in enumerate(nums):
        t = tiles[n]
        im = tile_image(t, pal)
        cx, cy = (k % COLS) * CELL, head + (k // COLS) * (CELL + LABEL)
        sheet.paste(bg, (cx + 3, cy + 3))
        s = min((CELL - 6) / t['w'], (CELL - 6) / t['h'])
        tw, th = max(1, round(t['w'] * s)), max(1, round(t['h'] * s))
        sm = im.resize((tw, th), Image.NEAREST if s >= 1 else Image.LANCZOS)
        sheet.paste(sm, (cx + 3 + (CELL - 6 - tw) // 2, cy + 3 + (CELL - 6 - th) // 2), sm)
        d.text((cx + 4, cy + CELL - 1), str(n), fill=(255, 255, 255), font=f_id)
        d.text((cx + CELL - 4, cy + CELL + 3), '%dx%d' % (t['w'], t['h']), fill=(150, 150, 150), font=f_small, anchor='ra')
    sheet.save(path, optimize=True)


def main():
    if len(sys.argv) not in (4, 5):
        sys.exit(__doc__)
    art_dir, pal_path, out = sys.argv[1:4]
    note = sys.argv[4] if len(sys.argv) == 5 else ''
    tiles = read_arts(art_dir)
    pal = read_palette(pal_path)
    os.makedirs(os.path.join(out, 'sheets'), exist_ok=True)
    f_id, f_small = font(15), font(10)
    files = {}
    for n, t in tiles.items():
        files.setdefault((t['first'], t['file']), []).append(n)
    rows_tsv = ['tile\twidth\theight\tavg_rgb\tanimated_frames\tfile']
    sheets = []
    for (first, fname), nums in sorted(files.items()):
        nums.sort()
        title = '%s   tiles %d-%d' % (fname, nums[0], nums[-1])
        name = os.path.splitext(fname)[0] + '.png'
        draw_sheet(tiles, pal, nums, title, note, os.path.join(out, 'sheets', name), f_id, f_small)
        sheets.append((name, title, len(nums)))
        for n in nums:
            t = tiles[n]
            opaque = [pal[c] for c in t['px'] if c != 255] or [(0, 0, 0)]
            avg = tuple(sum(c[i] for c in opaque) // len(opaque) for i in range(3))
            rows_tsv.append('%d\t%d\t%d\t%02x%02x%02x\t%d\t%s' % (n, t['w'], t['h'], avg[0], avg[1], avg[2], t['anm'] & 63, fname))
    pow2 = (32, 64, 128, 256)
    tex = sorted(n for n, t in tiles.items() if t['w'] in pow2 and t['h'] in pow2)
    per = COLS * 12
    for k in range(0, len(tex), per):
        part = tex[k:k + per]
        name = 'TEXTURES_%d.png' % (k // per + 1)
        title = 'Wall / floor / ceiling textures %d-%d' % (part[0], part[-1])
        draw_sheet(tiles, pal, part, title, note, os.path.join(out, 'sheets', name), f_id, f_small)
        sheets.insert(k // per, (name, title, len(part)))
    with open(os.path.join(out, 'tiles.tsv'), 'w') as f:
        f.write('\n'.join(rows_tsv) + '\n')
    with open(os.path.join(out, 'index.html'), 'w') as f:
        f.write('<!DOCTYPE html><meta charset="utf-8"><title>Blood tiles</title><style>body{background:#181616;color:#eee;font:15px sans-serif;margin:16px}'
                'img{max-width:100%%;display:block;margin:6px 0 28px}a{color:#fc8}</style><h1>Blood tiles: picture and number</h1>'
                '<p>%d tiles. The number under each picture is the tile id (floorPic, wallPic, ceilPic, doorPic). Purple checks = see-through.</p><p>' % len(tiles)
                + (('<p>' + note + '</p>') if note else '')
                + ' · '.join('<a href="#%s">%s</a>' % (s[0], s[1]) for s in sheets) + '</p>'
                + ''.join('<h2 id="%s">%s (%d)</h2><img loading="lazy" src="sheets/%s" alt="%s">' % (s[0], s[1], s[2], s[0], s[1]) for s in sheets))
    print('%d tiles, %d sheets -> %s' % (len(tiles), len(sheets), out))


if __name__ == '__main__':
    main()
