import struct


def debug_string(elf, base, size, offset):
    if offset < 0 or offset >= size:
        raise ValueError('debug string outside declared unit')
    end = elf.data.find(b'\0', base + offset, base + size)
    if end < 0:
        raise ValueError('unterminated debug string')
    return elf.data[base + offset:end].decode('utf-8', 'strict')


def debug_units(elf, sources):
    sections = [s for s in elf.sections if s.name == '.mdebug' and s.size]
    if len(sections) != 1:
        raise ValueError('one .mdebug section required')
    section = sections[0]
    if section.size < 96:
        raise ValueError('truncated .mdebug header')
    magic, version, *header = struct.unpack('<HH23I', elf.slice(section.offset, 96))
    if magic != 0x7009 or version not in (0, 0x20b):
        raise ValueError('unsupported .mdebug header')
    for offset, size in ((header[8], header[7] * 12),
                         (header[14], header[13]), (header[18], header[17] * 72)):
        if offset < section.offset or offset + size > section.offset + section.size:
            raise ValueError('debug table outside .mdebug')
    units = []
    for index in range(header[17]):
        offset = header[18] + index * 72
        fields = struct.unpack_from('<10I2H7I', elf.data, offset)
        if fields[2] + fields[3] > header[13] or fields[4] + fields[5] > header[7]:
            raise ValueError('debug unit outside declared tables')
        strings = header[14] + fields[2]
        filename = debug_string(elf, strings, fields[3], fields[1])
        if filename not in sources:
            continue
        symbols = []
        for local in range(fields[5]):
            position = header[8] + (fields[4] + local) * 12
            name, value, bits = struct.unpack_from('<III', elf.data, position)
            symbols.append({'name': debug_string(elf, strings, fields[3], name), 'value': value,
                            'st': bits & 63, 'sc': (bits >> 6) & 31,
                            'index': bits >> 12})
        units.append({'file': filename, 'symbols': symbols, 'fdr': index})
    return units



def owned_procedure(units, source, name, value, size):
    paths = {source, source.removeprefix('src/')}
    owners = [u for u in units if u['file'] in paths]
    if len(owners) != 1:
        raise ValueError('translation unit ownership is ambiguous or absent')
    symbols = owners[0]['symbols']
    starts = [i for i, s in enumerate(symbols)
              if s['name'] == name and s['value'] == value and s['st'] == 6 and s['sc'] == 1]
    if len(starts) != 1:
        raise ValueError('owned procedure start absent or ambiguous')
    start = starts[0]
    ends = [s for s in symbols if s['name'] == name and s['value'] == size
            and s['st'] == 8 and s['sc'] == 1 and s['index'] == start]
    signatures = [s for s in symbols if s['name'].startswith(name + ':F') and s['value'] == value]
    if len(ends) != 1 or len(signatures) != 1:
        raise ValueError('procedure extent or debug signature absent or ambiguous')
    return owners[0]['fdr']
