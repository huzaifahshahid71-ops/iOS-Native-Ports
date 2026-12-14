#!/usr/bin/env python3
import argparse
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
ELF_CANDIDATES = [ROOT / 'extracted' / 'HITMAN3.ELF']

PROGRAMS = [
    {'name': 'VU_LoaderSeq', 'begin': 'VU_LoaderSeq_Begin', 'end': 'VU_LoaderSeq_End', 'unit': 'VU1'},
    {'name': 'newlight', 'begin': 'newlight_begin', 'end': 'newlight_end', 'unit': 'VU0'},
    {'name': 'VLightTest', 'begin': 'VLightTest_Begin', 'end': 'VLightTest_End', 'unit': 'VU0'},
    {'name': 'MatMulMat', 'begin': 'MatMulMat_Begin', 'end': 'MatMulMat_End', 'unit': 'VU0'},
    {'name': 'MatToParent', 'begin': 'MatToParent_Begin', 'end': 'MatToParent_End', 'unit': 'VU0'},
    {'name': 'VColClipBone', 'begin': 'VColClipBone_Begin', 'end': 'VColClipBone_End', 'unit': 'VU1'},
    {'name': 'VClipBone_Coded', 'begin': 'VClipBone_Begin_Coded', 'end': 'VClipBone_End_Coded', 'unit': 'VU1'},
    {'name': 'VClipBone_Wired', 'begin': 'VClipBone_Begin_Wired', 'end': 'VClipBone_End_Wired', 'unit': 'VU1'},
    {'name': 'VColClip_Wired', 'begin': 'VColClip_Begin_Wired', 'end': 'VColClip_End_Wired', 'unit': 'VU1'},
    {'name': 'VUScrPass', 'begin': 'VUScrPass_Begin', 'end': 'VUScrPass_End', 'unit': 'VU1'},
    {'name': 'SnowDraw', 'begin': 'SnowDraw_Begin', 'end': 'SnowDraw_End', 'unit': 'VU1'},
    {'name': 'VU_SplashDraw', 'begin': 'VU_SplashDraw_CodeStart', 'end': 'VU_SplashDraw_CodeEnd', 'unit': 'VU1'},
    {'name': 'VLineClip', 'begin': 'VLineClip_Begin', 'end': 'VLineClip_End', 'unit': 'VU1'},
    {'name': 'VColClip', 'begin': 'VColClip_Begin', 'end': 'VColClip_End', 'unit': 'VU1'},
    {'name': 'VUStaticShadowDraw', 'begin': 'VUStaticShadowDraw_Begin', 'end': 'VUStaticShadowDraw_End', 'unit': 'VU1'},
    {'name': 'VUStaticShadowDrawTex', 'begin': 'VUStaticShadowDrawTex_Begin', 'end': 'VUStaticShadowDrawTex_End', 'unit': 'VU1'},
    {'name': 'VProjClip', 'begin': 'VProjClip_Begin', 'end': 'VProjClip_End', 'unit': 'VU1'},
    {'name': 'VU_GrassDraw', 'begin': 'VU_GrassDraw_CodeStart', 'end': 'VU_GrassDraw_CodeEnd', 'unit': 'VU1'},
    {'name': 'VUWaterRender', 'begin': 'VUWaterRender_Begin', 'end': 'VUWaterRender_End', 'unit': 'VU1'},
    {'name': 'VU_LoadScreen', 'begin': 'VU_LoadScreen_CodeStart', 'end': 'VU_LoadScreen_CodeEnd', 'unit': 'VU1'},
    {'name': 'VU_dot3render', 'begin': 'VU_dot3render_start', 'end': 'VU_dot3render_end', 'unit': 'VU1'},
]

END_LABELS = {program['end'] for program in PROGRAMS} | {'newlight_end'}
FIELDS = 'xyzw'
BROADCAST = 'xyzw'
MICRO_MASK = {'VU0': 0x1ff, 'VU1': 0x7ff}
DATA_MASK = {'VU0': 0xff, 'VU1': 0x3ff}

UPPER_MAIN = {
    0x1c: ('mulq', 'q'), 0x1d: ('maxi', 'i'), 0x1e: ('muli', 'i'), 0x1f: ('minii', 'i'),
    0x20: ('addq', 'q'), 0x21: ('maddq', 'q'), 0x22: ('addi', 'i'), 0x23: ('maddi', 'i'),
    0x24: ('subq', 'q'), 0x25: ('msubq', 'q'), 0x26: ('subi', 'i'), 0x27: ('msubi', 'i'),
    0x28: ('add', 'v'), 0x29: ('madd', 'v'), 0x2a: ('mul', 'v'), 0x2b: ('max', 'v'),
    0x2c: ('sub', 'v'), 0x2d: ('msub', 'v'), 0x2e: ('opmsub', 'v'), 0x2f: ('mini', 'v'),
}
UPPER_BC = {0: 'add', 1: 'sub', 2: 'madd', 3: 'msub', 4: 'max', 5: 'mini', 6: 'mul'}

UPPER_SPECIAL = {
    0x10: ('itof0', 'conv'), 0x11: ('itof4', 'conv'), 0x12: ('itof12', 'conv'), 0x13: ('itof15', 'conv'),
    0x14: ('ftoi0', 'conv'), 0x15: ('ftoi4', 'conv'), 0x16: ('ftoi12', 'conv'), 0x17: ('ftoi15', 'conv'),
    0x1c: ('mulaq', 'aq'), 0x1d: ('abs', 'conv'), 0x1e: ('mulai', 'ai'), 0x1f: ('clipw', 'clip'),
    0x20: ('addaq', 'aq'), 0x21: ('maddaq', 'aq'), 0x22: ('addai', 'ai'), 0x23: ('maddai', 'ai'),
    0x24: ('subaq', 'aq'), 0x25: ('msubaq', 'aq'), 0x26: ('subai', 'ai'), 0x27: ('msubai', 'ai'),
    0x28: ('adda', 'av'), 0x29: ('madda', 'av'), 0x2a: ('mula', 'av'), 0x2c: ('suba', 'av'),
    0x2d: ('msuba', 'av'), 0x2e: ('opmula', 'av'), 0x2f: ('nop', 'none'),
}
UPPER_SPECIAL_BC = {0: 'adda', 1: 'suba', 2: 'madda', 3: 'msuba', 6: 'mula'}

LOWER_MAIN = {
    0x00: 'lq', 0x01: 'sq', 0x04: 'ilw', 0x05: 'isw', 0x08: 'iaddiu', 0x09: 'isubiu',
    0x10: 'fceq', 0x11: 'fcset', 0x12: 'fcand', 0x13: 'fcor', 0x14: 'fseq', 0x15: 'fsset',
    0x16: 'fsand', 0x17: 'fsor', 0x18: 'fmeq', 0x1a: 'fmand', 0x1b: 'fmor', 0x1c: 'fcget',
    0x20: 'b', 0x21: 'bal', 0x24: 'jr', 0x25: 'jalr', 0x28: 'ibeq', 0x29: 'ibne',
    0x2c: 'ibltz', 0x2d: 'ibgtz', 0x2e: 'iblez', 0x2f: 'ibgez',
}
LOWER_OP = {0x30: 'iadd', 0x31: 'isub', 0x32: 'iaddi', 0x34: 'iand', 0x35: 'ior'}
LOWER_SPECIAL = {
    0x30: 'move', 0x31: 'mr32', 0x34: 'lqi', 0x35: 'sqi', 0x36: 'lqd', 0x37: 'sqd',
    0x38: 'div', 0x39: 'sqrt', 0x3a: 'rsqrt', 0x3b: 'waitq', 0x3c: 'mtir', 0x3d: 'mfir',
    0x3e: 'ilwr', 0x3f: 'iswr', 0x40: 'rnext', 0x41: 'rget', 0x42: 'rinit', 0x43: 'rxor',
    0x64: 'mfp', 0x68: 'xtop', 0x69: 'xitop', 0x6c: 'xgkick', 0x70: 'esadd', 0x71: 'ersadd',
    0x72: 'eleng', 0x73: 'erleng', 0x74: 'eatanxy', 0x75: 'eatanxz', 0x76: 'esum',
    0x78: 'esqrt', 0x79: 'ersqrt', 0x7a: 'ercpr', 0x7b: 'waitp', 0x7c: 'esin', 0x7d: 'eatan',
    0x7e: 'eexp',
}
BRANCHES = {'b', 'bal', 'ibeq', 'ibne', 'ibltz', 'ibgtz', 'iblez', 'ibgez'}
CONDITIONS = {'ibeq': '==', 'ibne': '!=', 'ibltz': '< 0', 'ibgtz': '> 0', 'iblez': '<= 0', 'ibgez': '>= 0'}


def find_elf(path):
    if path:
        return Path(path)
    for candidate in ELF_CANDIDATES:
        if candidate.exists():
            return candidate
    raise SystemExit('HITMAN3.ELF not found; pass --elf')


def read_elf(path):
    data = Path(path).read_bytes()
    if data[:4] != b'\x7fELF':
        raise SystemExit(f'{path}: not an ELF file')
    shoff, = struct.unpack_from('<I', data, 0x20)
    shnum, shstrndx = struct.unpack_from('<HH', data, 0x30)
    rows = [struct.unpack_from('<10I', data, shoff + i * 40) for i in range(shnum)]
    names = rows[shstrndx]
    sections = []
    for row in rows:
        name = data[names[4] + row[0]:data.index(b'\0', names[4] + row[0])].decode()
        sections.append({'name': name, 'type': row[1], 'address': row[3], 'offset': row[4], 'size': row[5],
                         'link': row[6], 'entsize': row[9]})
    symbols = []
    for section in sections:
        if section['type'] != 2:
            continue
        strings = sections[section['link']]['offset']
        for offset in range(section['offset'], section['offset'] + section['size'], 16):
            name, value, size, info, other, index = struct.unpack_from('<IIIBBH', data, offset)
            text = data[strings + name:data.index(b'\0', strings + name)].decode('latin-1')
            symbols.append({'name': text, 'value': value, 'size': size, 'type': info & 15,
                            'bind': info >> 4, 'other': other, 'section': index})
    return {'data': data, 'sections': sections, 'symbols': symbols}


def vutext(elf):
    for index, section in enumerate(elf['sections']):
        if section['name'] == '.vutext':
            return index, section
    raise SystemExit('no .vutext section')


def vutext_labels(elf):
    index, _ = vutext(elf)
    labels = []
    for symbol in elf['symbols']:
        if symbol['section'] == index and symbol['type'] == 0 and symbol['name']:
            labels.append({'name': symbol['name'], 'address': symbol['value'], 'global': symbol['bind'] == 1})
    return labels


def global_address(labels, name):
    found = [label['address'] for label in labels if label['name'] == name and label['global']]
    if len(found) != 1:
        raise SystemExit(f'label {name}: {len(found)} global definitions')
    return found[0]


def program_ranges(elf):
    labels = vutext_labels(elf)
    ranges = []
    for program in PROGRAMS:
        begin = global_address(labels, program['begin'])
        end = global_address(labels, program['end'])
        inside = sorted((label for label in labels if begin <= label['address'] < end and
                         not (label['global'] and label['name'] in END_LABELS) and
                         not (label['address'] == begin and not label['global'] and '_End' in label['name'])),
                        key=lambda label: (label['address'], not label['global'], label['name']))
        ranges.append(dict(program, start=begin, stop=end, labels=inside))
    return ranges


def signed(value, bits):
    return value - (1 << bits) if value & (1 << (bits - 1)) else value


def dest_text(word):
    mask = (word >> 21) & 15
    return ''.join(field for bit, field in zip((8, 4, 2, 1), FIELDS) if mask & bit)


def field_one(value):
    return FIELDS[value & 3]


def vf(index):
    return f'vf{index:02d}'


def vi(index):
    return f'vi{index:02d}'


def float_text(word):
    value, = struct.unpack('<f', struct.pack('<I', word))
    return f'{value:.9g}'


def decode_upper(word):
    dest = dest_text(word)
    ft = (word >> 16) & 31
    fs = (word >> 11) & 31
    fd = (word >> 6) & 31
    opcode = word & 63
    flags = {'i': bool(word >> 31 & 1), 'e': bool(word >> 30 & 1), 'm': bool(word >> 29 & 1),
             'd': bool(word >> 28 & 1), 't': bool(word >> 27 & 1)}
    bc = BROADCAST[opcode & 3]
    if opcode < 0x1c:
        base = UPPER_BC[opcode >> 2]
        return dict(flags, op=base + bc, kind='bc', base=base, bc=bc, dest=dest, fd=fd, fs=fs, ft=ft)
    if opcode in UPPER_MAIN:
        name, kind = UPPER_MAIN[opcode]
        return dict(flags, op=name, kind=kind, base=name if kind == 'v' else name[:-1],
                    dest=dest, fd=fd, fs=fs, ft=ft)
    if opcode >= 0x3c:
        index = (fd << 2) | (opcode & 3)
        if index < 0x10:
            base = UPPER_SPECIAL_BC[index >> 2]
            return dict(flags, op=base + bc, kind='abc', base=base, bc=bc, dest=dest, fs=fs, ft=ft)
        if index >= 0x18 and index < 0x1c:
            return dict(flags, op='mula' + bc, kind='abc', base='mula', bc=bc, dest=dest, fs=fs, ft=ft)
        if index in UPPER_SPECIAL:
            name, kind = UPPER_SPECIAL[index]
            base = name[:-1] if kind in ('aq', 'ai') else name
            return dict(flags, op=name, kind=kind, base=base, dest=dest, fs=fs, ft=ft)
    return dict(flags, op=f'upper?{word:08x}', kind='unknown', dest=dest)


def decode_lower(word):
    opcode = word >> 25
    dest = dest_text(word)
    it = (word >> 16) & 31
    is_ = (word >> 11) & 31
    id_ = (word >> 6) & 31
    imm11 = signed(word & 0x7ff, 11)
    if opcode == 0x40:
        low = word & 63
        if low in LOWER_OP:
            name = LOWER_OP[low]
            if name == 'iaddi':
                return {'op': name, 'it': it, 'is': is_, 'imm': signed(id_, 5)}
            return {'op': name, 'id': id_, 'is': is_, 'it': it}
        if low >= 0x3c:
            index = (id_ << 2) | (low & 3)
            name = LOWER_SPECIAL.get(index)
            if name:
                return {'op': name, 'dest': dest, 'ft': it, 'fs': is_, 'it': it, 'is': is_,
                        'fsf': field_one(word >> 21), 'ftf': field_one(word >> 23)}
        return {'op': f'lower?{word:08x}'}
    name = LOWER_MAIN.get(opcode)
    if name is None:
        return {'op': f'lower?{word:08x}'}
    if name in ('iaddiu', 'isubiu'):
        return {'op': name, 'it': it, 'is': is_, 'imm': ((word >> 10) & 0x7800) | (word & 0x7ff)}
    if name.startswith('fc'):
        return {'op': name, 'it': 1, 'imm': word & 0xffffff}
    if name in ('fseq', 'fsset', 'fsand', 'fsor'):
        return {'op': name, 'it': it, 'imm': ((word >> 10) & 0x800) | (word & 0x7ff)}
    return {'op': name, 'dest': dest, 'it': it, 'is': is_, 'ft': it, 'fs': is_, 'imm': imm11}


def upper_text(upper):
    kind = upper['kind']
    op = upper['op']
    dest = upper.get('dest', '')
    suffix = f'.{dest}' if dest and kind not in ('none', 'clip') else ''
    if kind == 'none':
        return 'nop'
    if kind == 'unknown':
        return op
    if kind == 'bc':
        return f"{op}{suffix} {vf(upper['fd'])}, {vf(upper['fs'])}, {vf(upper['ft'])}{upper['bc']}"
    if kind == 'q':
        return f"{op}{suffix} {vf(upper['fd'])}, {vf(upper['fs'])}, Q"
    if kind == 'i':
        return f"{op}{suffix} {vf(upper['fd'])}, {vf(upper['fs'])}, I"
    if kind == 'v':
        return f"{op}{suffix} {vf(upper['fd'])}, {vf(upper['fs'])}, {vf(upper['ft'])}"
    if kind == 'abc':
        return f"{op}{suffix} ACC, {vf(upper['fs'])}, {vf(upper['ft'])}{upper['bc']}"
    if kind == 'aq':
        return f"{op}{suffix} ACC, {vf(upper['fs'])}, Q"
    if kind == 'ai':
        return f"{op}{suffix} ACC, {vf(upper['fs'])}, I"
    if kind == 'av':
        return f"{op}{suffix} ACC, {vf(upper['fs'])}, {vf(upper['ft'])}"
    if kind == 'conv':
        return f"{op}{suffix} {vf(upper['ft'])}, {vf(upper['fs'])}"
    if kind == 'clip':
        return f"clipw.xyz {vf(upper['fs'])}, {vf(upper['ft'])}w"
    return op



def lower_text(lower, index, names):
    op = lower['op']
    dest = lower.get('dest', '')
    suffix = f'.{dest}' if dest else ''
    if op.startswith('lower?'):
        return op
    if op == 'move' and lower['ft'] == 0 and lower['fs'] == 0 and not dest:
        return 'nop'
    if op in ('lq', 'lqi', 'lqd'):
        if op == 'lq':
            address = f"{lower['imm']}({vi(lower['is'])})"
        elif op == 'lqi':
            address = f"({vi(lower['is'])}++)"
        else:
            address = f"(--{vi(lower['is'])})"
        return f"{op}{suffix} {vf(lower['ft'])}, {address}"
    if op in ('sq', 'sqi', 'sqd'):
        if op == 'sq':
            address = f"{lower['imm']}({vi(lower['it'])})"
        elif op == 'sqi':
            address = f"({vi(lower['it'])}++)"
        else:
            address = f"(--{vi(lower['it'])})"
        return f"{op}{suffix} {vf(lower['fs'])}, {address}"
    if op in ('ilw', 'isw'):
        return f"{op}{suffix} {vi(lower['it'])}, {lower['imm']}({vi(lower['is'])})"
    if op in ('ilwr', 'iswr'):
        return f"{op}{suffix} {vi(lower['it'])}, ({vi(lower['is'])})"
    if op in ('iaddiu', 'isubiu'):
        return f"{op} {vi(lower['it'])}, {vi(lower['is'])}, 0x{lower['imm']:x}"
    if op == 'iaddi':
        return f"iaddi {vi(lower['it'])}, {vi(lower['is'])}, {lower['imm']}"
    if op in ('iadd', 'isub', 'iand', 'ior'):
        return f"{op} {vi(lower['id'])}, {vi(lower['is'])}, {vi(lower['it'])}"
    if op in BRANCHES:
        target = lower['target']
        where = names.get(target, f'0x{target:04x}')
        if op == 'b':
            return f'b {where}'
        if op == 'bal':
            return f"bal {vi(lower['it'])}, {where}"
        if op in ('ibeq', 'ibne'):
            return f"{op} {vi(lower['it'])}, {vi(lower['is'])}, {where}"
        return f"{op} {vi(lower['is'])}, {where}"
    if op == 'jr':
        return f"jr {vi(lower['is'])}"
    if op == 'jalr':
        return f"jalr {vi(lower['it'])}, {vi(lower['is'])}"
    if op in ('fceq', 'fcand', 'fcor'):
        return f"{op} vi01, 0x{lower['imm']:06x}"
    if op == 'fcset':
        return f"fcset 0x{lower['imm']:06x}"
    if op in ('fseq', 'fsand', 'fsor'):
        return f"{op} {vi(lower['it'])}, 0x{lower['imm']:03x}"
    if op == 'fsset':
        return f"fsset 0x{lower['imm']:03x}"
    if op in ('fmeq', 'fmand', 'fmor'):
        return f"{op} {vi(lower['it'])}, {vi(lower['is'])}"
    if op in ('fcget', 'xtop', 'xitop'):
        return f"{op} {vi(lower['it'])}"
    if op == 'xgkick':
        return f"xgkick {vi(lower['is'])}"
    if op in ('move', 'mr32'):
        return f"{op}{suffix} {vf(lower['ft'])}, {vf(lower['fs'])}"
    if op == 'div':
        return f"div Q, {vf(lower['fs'])}{lower['fsf']}, {vf(lower['ft'])}{lower['ftf']}"
    if op == 'rsqrt':
        return f"rsqrt Q, {vf(lower['fs'])}{lower['fsf']}, {vf(lower['ft'])}{lower['ftf']}"
    if op == 'sqrt':
        return f"sqrt Q, {vf(lower['ft'])}{lower['ftf']}"
    if op in ('waitq', 'waitp'):
        return op
    if op == 'mtir':
        return f"mtir {vi(lower['it'])}, {vf(lower['fs'])}{lower['fsf']}"
    if op == 'mfir':
        return f"mfir{suffix} {vf(lower['ft'])}, {vi(lower['is'])}"
    if op in ('rnext', 'rget'):
        return f"{op}{suffix} {vf(lower['ft'])}, R"
    if op in ('rinit', 'rxor'):
        return f"{op} R, {vf(lower['fs'])}{lower['fsf']}"
    if op == 'mfp':
        return f"mfp{suffix} {vf(lower['ft'])}, P"
    if op in ('esadd', 'ersadd', 'eleng', 'erleng', 'esum', 'eatanxy', 'eatanxz'):
        return f"{op} P, {vf(lower['fs'])}"
    if op in ('esqrt', 'ersqrt', 'ercpr', 'esin', 'eatan', 'eexp'):
        return f"{op} P, {vf(lower['fs'])}{lower['fsf']}"
    return op


def vfx(index, fields):
    if index == 0:
        return {'x': '0', 'y': '0', 'z': '0', 'w': '1'}.get(fields, f'vf00.{fields}') if len(fields) == 1 else f'vf00.{fields}'
    return f'{vf(index)}.{fields}' if fields else vf(index)


def upper_equation(upper):
    kind = upper['kind']
    if kind in ('none', 'unknown'):
        return ''
    dest = upper['dest']
    base = upper.get('base', '')
    fs = vfx(upper['fs'], dest) if kind != 'clip' else vfx(upper['fs'], 'xyz')
    if kind in ('bc', 'abc'):
        other = vfx(upper['ft'], upper['bc'])
    elif kind in ('q', 'aq'):
        other = 'Q'
    elif kind in ('i', 'ai'):
        other = 'I'
    elif kind in ('v', 'av'):
        other = vfx(upper['ft'], dest)
    else:
        other = ''
    target = f"{vf(upper['fd'])}.{dest}" if kind in ('bc', 'q', 'i', 'v') else f'ACC.{dest}'
    if base in ('add', 'adda'):
        return f'{target} = {fs} + {other}'
    if base in ('sub', 'suba'):
        return f'{target} = {fs} - {other}'
    if base in ('mul', 'mula'):
        return f'{target} = {fs} * {other}'
    if base in ('madd', 'madda'):
        return f'{target} = ACC.{dest} + {fs} * {other}'
    if base in ('msub', 'msuba'):
        return f'{target} = ACC.{dest} - {fs} * {other}'
    if base == 'max':
        return f'{target} = max({fs}, {other})'
    if base in ('mini', 'minii'):
        return f'{target} = min({fs}, {other})'
    if base == 'opmula':
        return f"ACC.xyz = {vf(upper['fs'])}.yzx * {vf(upper['ft'])}.zxy"
    if base == 'opmsub':
        return f"{vf(upper['fd'])}.xyz = ACC.xyz - {vf(upper['fs'])}.yzx * {vf(upper['ft'])}.zxy"
    op = upper['op']
    if op.startswith('itof'):
        shift = int(op[4:])
        scale = f' / {1 << shift}' if shift else ''
        return f"{vf(upper['ft'])}.{dest} = float({fs}){scale}"
    if op.startswith('ftoi'):
        shift = int(op[4:])
        scale = f' * {1 << shift}' if shift else ''
        return f"{vf(upper['ft'])}.{dest} = int({fs}{scale})"
    if op == 'abs':
        return f"{vf(upper['ft'])}.{dest} = abs({fs})"
    if op == 'clipw':
        return f"CLIP = CLIP << 6 | outside({vf(upper['fs'])}.xyz, +-|{vfx(upper['ft'], 'w')}|)"
    return ''


def lower_equation(lower, index, names):
    op = lower['op']
    dest = lower.get('dest', '')
    if op in ('iadd', 'isub', 'iand', 'ior'):
        symbol = {'iadd': '+', 'isub': '-', 'iand': '&', 'ior': '|'}[op]
        return f"{vi(lower['id'])} = {vi(lower['is'])} {symbol} {vi(lower['it'])}"
    if op == 'iaddi':
        return f"{vi(lower['it'])} = {vi(lower['is'])} + {lower['imm']}"
    if op == 'iaddiu':
        return f"{vi(lower['it'])} = {vi(lower['is'])} + 0x{lower['imm']:x}"
    if op == 'isubiu':
        return f"{vi(lower['it'])} = {vi(lower['is'])} - 0x{lower['imm']:x}"
    if op == 'lq':
        return f"{vfx(lower['ft'], dest)} = mem[{vi(lower['is'])} + {lower['imm']}].{dest}"
    if op == 'sq':
        return f"mem[{vi(lower['it'])} + {lower['imm']}].{dest} = {vfx(lower['fs'], dest)}"
    if op == 'lqi':
        return f"{vfx(lower['ft'], dest)} = mem[{vi(lower['is'])}++].{dest}"
    if op == 'sqi':
        return f"mem[{vi(lower['it'])}++].{dest} = {vfx(lower['fs'], dest)}"
    if op == 'lqd':
        return f"{vfx(lower['ft'], dest)} = mem[--{vi(lower['is'])}].{dest}"
    if op == 'sqd':
        return f"mem[--{vi(lower['it'])}].{dest} = {vfx(lower['fs'], dest)}"
    if op == 'ilw':
        return f"{vi(lower['it'])} = mem[{vi(lower['is'])} + {lower['imm']}].{dest}"
    if op == 'isw':
        return f"mem[{vi(lower['is'])} + {lower['imm']}].{dest} = {vi(lower['it'])}"
    if op == 'ilwr':
        return f"{vi(lower['it'])} = mem[{vi(lower['is'])}].{dest}"
    if op == 'iswr':
        return f"mem[{vi(lower['is'])}].{dest} = {vi(lower['it'])}"
    if op == 'move':
        if lower['ft'] == 0 and lower['fs'] == 0 and not dest:
            return ''
        return f"{vfx(lower['ft'], dest)} = {vfx(lower['fs'], dest)}"
    if op == 'mr32':
        rotated = ''.join('yzwx'[FIELDS.index(field)] for field in dest)
        return f"{vfx(lower['ft'], dest)} = {vfx(lower['fs'], rotated)}"
    if op == 'div':
        return f"Q = {vfx(lower['fs'], lower['fsf'])} / {vfx(lower['ft'], lower['ftf'])}"
    if op == 'rsqrt':
        return f"Q = {vfx(lower['fs'], lower['fsf'])} / sqrt({vfx(lower['ft'], lower['ftf'])})"
    if op == 'sqrt':
        return f"Q = sqrt({vfx(lower['ft'], lower['ftf'])})"
    if op == 'mtir':
        return f"{vi(lower['it'])} = bits({vfx(lower['fs'], lower['fsf'])}) & 0xffff"
    if op == 'mfir':
        return f"{vfx(lower['ft'], dest)} = sext16({vi(lower['is'])})"
    if op == 'mfp':
        return f"{vfx(lower['ft'], dest)} = P"
    if op == 'esadd':
        return f"P = x*x + y*y + z*z of {vf(lower['fs'])}"
    if op == 'ersadd':
        return f"P = 1 / (x*x + y*y + z*z) of {vf(lower['fs'])}"
    if op == 'eleng':
        return f"P = length({vf(lower['fs'])}.xyz)"
    if op == 'erleng':
        return f"P = 1 / length({vf(lower['fs'])}.xyz)"
    if op == 'esum':
        return f"P = x + y + z + w of {vf(lower['fs'])}"
    if op == 'esqrt':
        return f"P = sqrt({vfx(lower['fs'], lower['fsf'])})"
    if op == 'ersqrt':
        return f"P = 1 / sqrt({vfx(lower['fs'], lower['fsf'])})"
    if op == 'ercpr':
        return f"P = 1 / {vfx(lower['fs'], lower['fsf'])}"
    if op == 'esin':
        return f"P = sin({vfx(lower['fs'], lower['fsf'])})"
    if op == 'eatan':
        return f"P = atan({vfx(lower['fs'], lower['fsf'])})"
    if op == 'eexp':
        return f"P = exp(-{vfx(lower['fs'], lower['fsf'])})"
    if op in ('fcand', 'fcor', 'fceq'):
        word = {'fcand': 'any', 'fcor': 'all', 'fceq': 'equal'}[op]
        return f"vi01 = {word}(CLIP, 0x{lower['imm']:06x})"
    if op == 'fcset':
        return f"CLIP = 0x{lower['imm']:06x}"
    if op == 'fcget':
        return f"{vi(lower['it'])} = CLIP & 0xfff"
    if op in ('fsand', 'fsor', 'fseq'):
        return f"{vi(lower['it'])} = STATUS {op[2:]} 0x{lower['imm']:03x}"
    if op in ('fmand', 'fmor', 'fmeq'):
        return f"{vi(lower['it'])} = MAC {op[2:]} {vi(lower['is'])}"
    if op == 'xtop':
        return f"{vi(lower['it'])} = TOP"
    if op == 'xitop':
        return f"{vi(lower['it'])} = ITOP"
    if op == 'xgkick':
        return f"GIF <- mem[{vi(lower['is'])}]"
    if op in CONDITIONS:
        target = lower['target']
        where = names.get(target, f'0x{target:04x}')
        if op in ('ibeq', 'ibne'):
            return f"if {vi(lower['it'])} {CONDITIONS[op]} {vi(lower['is'])} goto {where}"
        return f"if {vi(lower['is'])} {CONDITIONS[op]} goto {where}"
    if op == 'b':
        target = lower['target']
        return f"goto {names.get(target, f'0x{target:04x}')}"
    if op == 'bal':
        target = lower['target']
        return f"{vi(lower['it'])} = return; call {names.get(target, f'0x{target:04x}')}"
    if op == 'jr':
        return f"goto {vi(lower['is'])} * 8"
    if op == 'jalr':
        return f"{vi(lower['it'])} = return; call {vi(lower['is'])} * 8"
    return ''


def decode_program(elf, program):
    _, section = vutext(elf)
    data = elf['data']
    count = (program['stop'] - program['start'] + 7) // 8
    rows = []
    for index in range(count):
        offset = section['offset'] + program['start'] - section['address'] + index * 8
        lower_word, upper_word = struct.unpack_from('<II', data, offset)
        upper = decode_upper(upper_word)
        if upper['i']:
            lower = {'op': 'loi', 'imm': lower_word}
        else:
            lower = decode_lower(lower_word)
        if lower['op'] in BRANCHES:
            lower['target'] = (index + 1 + lower['imm']) & MICRO_MASK[program['unit']]
        rows.append({'index': index, 'address': program['start'] + index * 8, 'upper_word': upper_word,
                     'lower_word': lower_word, 'upper': upper, 'lower': lower})
    return rows


def label_names(program):
    names = {}
    for label in program['labels']:
        index = (label['address'] - program['start']) // 8
        names.setdefault(index, label['name'])
    return names


def label_lists(program):
    lists = {}
    for label in program['labels']:
        index = (label['address'] - program['start']) // 8
        lists.setdefault(index, []).append(label['name'])
    return lists


def branch_targets(rows):
    targets = set()
    for row in rows:
        lower = row['lower']
        if lower['op'] in BRANCHES:
            targets.add(lower['target'])
    return targets


def track_constants(rows, starts, unit):
    mask = DATA_MASK[unit]
    known = {}
    notes = {}
    for row in rows:
        if row['index'] in starts:
            known = {}
        lower = row['lower']
        op = lower['op']
        note = ''
        if op == 'lq' and lower['is'] in known:
            note = f"mem 0x{(known[lower['is']] + lower['imm']) & mask:03x}"
        if op == 'lq' and lower['is'] == 0:
            note = f"mem 0x{lower['imm'] & mask:03x}"
        if op == 'sq' and (lower['it'] in known or lower['it'] == 0):
            note = f"mem 0x{(known.get(lower['it'], 0) + lower['imm']) & mask:03x}"
        if op in ('ilw', 'isw') and (lower['is'] in known or lower['is'] == 0):
            note = f"mem 0x{(known.get(lower['is'], 0) + lower['imm']) & mask:03x}.{lower['dest']}"
        if op in ('lqi', 'lqd', 'ilwr', 'iswr') and lower['is'] in known:
            note = f"{vi(lower['is'])}=0x{known[lower['is']]:03x}"
        if op in ('sqi', 'sqd') and lower['it'] in known:
            note = f"{vi(lower['it'])}=0x{known[lower['it']]:03x}"
        if op == 'xgkick' and lower['is'] in known:
            note = f"kick 0x{known[lower['is']]:03x}"
        if op == 'jr' and lower['is'] in known:
            note = f"jump 0x{known[lower['is']]:04x}"
        if op == 'loi':
            note = f"I = {float_text(lower['imm'])} from the next instruction"
        notes[row['index']] = note
        written = None
        value = None
        if op == 'iaddiu':
            written = lower['it']
            if lower['is'] == 0:
                value = lower['imm']
            elif lower['is'] in known:
                value = (known[lower['is']] + lower['imm']) & 0xffff
        elif op == 'isubiu':
            written = lower['it']
            if lower['is'] == 0:
                value = (-lower['imm']) & 0xffff
            elif lower['is'] in known:
                value = (known[lower['is']] - lower['imm']) & 0xffff
        elif op == 'iaddi':
            written = lower['it']
            base = 0 if lower['is'] == 0 else known.get(lower['is'])
            if base is not None:
                value = (base + lower['imm']) & 0xffff
        elif op in ('iadd', 'isub', 'iand', 'ior'):
            written = lower['id']
        elif op in ('ilw', 'ilwr', 'mtir', 'fcand', 'fcor', 'fceq', 'fcget', 'fsand', 'fsor', 'fseq',
                    'fmand', 'fmor', 'fmeq', 'xtop', 'xitop', 'bal', 'jalr'):
            written = lower['it']
        elif op in ('lqi', 'lqd'):
            written = lower['is']
        elif op in ('sqi', 'sqd'):
            written = lower['it']
        if written is not None:
            known.pop(written, None)
            if value is not None and written != 0:
                known[written] = value
    return notes


def flag_text(upper):
    return ''.join(letter.upper() if upper[letter] else '.' for letter in 'iemdt')


def listing(elf, program, equations):
    rows = decode_program(elf, program)
    names = label_names(program)
    lists = label_lists(program)
    starts = set(lists) | branch_targets(rows)
    notes = track_constants(rows, starts, program['unit'])
    lines = [f"; {program['name']} ({program['unit']}) {program['begin']}..{program['end']} "
             f"EE 0x{program['start']:08x}..0x{program['stop']:08x}, {len(rows)} instructions, loaded at VU address 0"]
    for row in rows:
        index = row['index']
        for name in lists.get(index, []):
            lines.append(f'{name}:  ; 0x{index:04x}')
        upper = row['upper']
        lower = row['lower']
        if lower['op'] == 'loi':
            low = f"loi 0x{lower['imm']:08x}"
        else:
            low = lower_text(lower, index, names)
        text = f"  {index:04x} {flag_text(upper)}  {upper_text(upper):<34} {low}"
        comment = []
        if equations:
            for part in (upper_equation(upper), '' if lower['op'] == 'loi' else lower_equation(lower, index, names)):
                if part:
                    comment.append(part)
        if notes.get(index):
            comment.append(notes[index])
        if comment:
            text = f"{text:<92} ; {' ; '.join(comment)}"
        lines.append(text.rstrip())
        if upper['e']:
            lines.append('        ; end after the next instruction')
    lines.append('')
    return '\n'.join(lines)


def summary(ranges):
    lines = []
    for program in ranges:
        size = program['stop'] - program['start']
        entries = [label['name'] for label in program['labels'] if label['global'] and label['address'] < program['stop']]
        lines.append(f"{program['name']:<22} {program['unit']} 0x{program['start']:08x} {size:6d} bytes "
                     f"{size // 8:5d} instructions  entries: " +
                     ', '.join(f"{name}@0x{(global_entry(program, name) - program['start']) // 8:04x}" for name in entries))
    return '\n'.join(lines)


def global_entry(program, name):
    for label in program['labels']:
        if label['name'] == name and label['global']:
            return label['address']
    return program['start']


def main():
    parser = argparse.ArgumentParser(description='Disassemble the VU microprograms in .vutext.')
    parser.add_argument('programs', nargs='*', help='program names (default: all)')
    parser.add_argument('--elf', help='path to HITMAN3.ELF')
    parser.add_argument('--list', action='store_true', help='list programs and their entry points')
    parser.add_argument('--eq', action='store_true', help='append each instruction as an equation')
    parser.add_argument('--out', help='write one <program>.vsm listing per program into this directory')
    args = parser.parse_args()
    elf = read_elf(find_elf(args.elf))
    ranges = program_ranges(elf)
    if args.list:
        print(summary(ranges))
        return
    wanted = set(args.programs)
    unknown = wanted - {program['name'] for program in ranges}
    if unknown:
        raise SystemExit(f"unknown program: {', '.join(sorted(unknown))}")
    chosen = [program for program in ranges if not wanted or program['name'] in wanted]
    if args.out:
        out = Path(args.out)
        out.mkdir(parents=True, exist_ok=True)
        for program in chosen:
            (out / f"{program['name']}.vsm").write_text(listing(elf, program, args.eq))
        return
    for program in chosen:
        sys.stdout.write(listing(elf, program, args.eq))


if __name__ == '__main__':
    main()
