"""Recover the C++ vtables of Reprisal's stripped arm64 game library from its RTTI.

The library keeps RTTI. Its data holds no absolute pointers: every pointer is an
R_AARCH64_RELATIVE relocation whose addend is the target. So the relocations alone give

    typeinfo object   [vptr of the typeinfo class, pointer to the mangled name "<len><Name>"]
    vtable            [offset to top, pointer to a typeinfo, function pointer, ...]

and every function pointer that follows a typeinfo pointer is a virtual function of that class.
Slot 0 is the first function after the typeinfo pointer (the complete destructor in the Itanium
ABI, slot 1 the deleting destructor). Secondary vtables (negative offset to top) are tagged
`Class@<offset>`.

Addresses are written as Ghidra shows them: ELF virtual address + 0x100000, Ghidra's image base
for a shared object.

usage: python -I tools/reprisal/vtables.py libHitmanBloodMoney.so OUT.tsv
Output columns: function  class  slot  vtable (address of slot 0)
"""
import re
import struct
import sys

GHIDRA_BASE = 0x100000
SHT_RELA = 4
SHT_NOBITS = 8
R_AARCH64_RELATIVE = 1027
R_AARCH64_ABS64 = 257
R_AARCH64_GLOB_DAT = 1025


def sections(data):
    shoff = struct.unpack_from('<Q', data, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from('<HHH', data, 0x3a)
    out = []
    for i in range(shnum):
        name, kind, _, addr, offset, size = struct.unpack_from('<IIQQQQ', data, shoff + i * shentsize)
        out.append({'name': name, 'type': kind, 'addr': addr, 'offset': offset, 'size': size})
    names = out[shstrndx]['offset']
    for s in out:
        s['name'] = data[names + s['name']:data.index(b'\0', names + s['name'])].decode()
    return out


def demangle_type(name):
    """'20FeralInstinctTracker' -> FeralInstinctTracker, 'N3Foo3BarE' -> Foo::Bar."""
    parts, i = [], 1 if name.startswith('N') else 0
    while i < len(name) and name[i] != 'E':
        m = re.match(r'\d+', name[i:])
        if not m:
            break
        length = int(m.group(0))
        i += len(m.group(0))
        parts.append(name[i:i + length])
        i += length
        if not name.startswith('N'):
            break
    return '::'.join(parts) or name


def main():
    data = open(sys.argv[1], 'rb').read()
    secs = sections(data)

    def file_offset(vaddr):
        for s in secs:
            if s['type'] != SHT_NOBITS and s['addr'] and s['addr'] <= vaddr < s['addr'] + s['size']:
                return vaddr - s['addr'] + s['offset']
        return None

    def c_string(vaddr):
        off = file_offset(vaddr)
        if off is None:
            return None
        try:
            return data[off:data.index(b'\0', off)].decode()
        except (UnicodeDecodeError, ValueError):
            return None

    # Pointer slots: address -> target (-1 for a pointer to an imported symbol).
    pointer = {}
    for s in secs:
        if s['type'] != SHT_RELA:
            continue
        for i in range(0, s['size'], 24):
            where, info, addend = struct.unpack_from('<QQq', data, s['offset'] + i)
            kind = info & 0xffffffff
            if kind == R_AARCH64_RELATIVE:
                pointer[where] = addend
            elif kind in (R_AARCH64_ABS64, R_AARCH64_GLOB_DAT):
                pointer.setdefault(where, -1)

    text = next(s for s in secs if s['name'] == '.text')

    def is_code(vaddr):
        return text['addr'] <= vaddr < text['addr'] + text['size']

    typeinfo = {}
    for where, target in pointer.items():
        if (where - 8) in pointer and target > 0:
            name = c_string(target)
            if name and len(name) > 1 and name[0] in '0123456789N':
                typeinfo[where - 8] = demangle_type(name)

    rows = []
    for where, target in pointer.items():
        if target not in typeinfo or (where - 8) in pointer:
            continue
        off = file_offset(where - 8)
        if off is None:
            continue
        offset_to_top = struct.unpack_from('<q', data, off)[0]
        if not -0x10000 < offset_to_top <= 0:
            continue
        cls = typeinfo[target] + (f'@{-offset_to_top}' if offset_to_top else '')
        slot, p = 0, where + 8
        while p in pointer and (pointer[p] <= 0 or is_code(pointer[p])):
            if pointer[p] > 0:
                rows.append((pointer[p], cls, slot, where + 8))
            slot += 1
            p += 8
            if pointer.get(p + 8) in typeinfo:  # the next vtable starts here
                break

    with open(sys.argv[2], 'w') as fo:
        for func, cls, slot, vtable in sorted(rows):
            fo.write(f'{func + GHIDRA_BASE:08x}\t{cls}\t{slot}\t{vtable + GHIDRA_BASE:08x}\n')
    print(f'{len(typeinfo)} typeinfos, {len({r[3] for r in rows})} vtables, {len(rows)} slots')


if __name__ == '__main__':
    main()
