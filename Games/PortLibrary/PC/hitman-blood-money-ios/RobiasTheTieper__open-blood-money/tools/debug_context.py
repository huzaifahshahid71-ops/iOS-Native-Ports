#!/usr/bin/env python3
import argparse
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from matching.elf import ELF

REFERENCE = ROOT / 'extracted/HITMAN3.ELF'
MANIFEST = ROOT / 'tools/config/source-tree.json'
SIGNATURES = ROOT / 'analysis/debug-function-signatures.cpp'

GPR_NAMES = ('zero', 'at', 'v0', 'v1', 'a0', 'a1', 'a2', 'a3', 't0', 't1', 't2', 't3', 't4', 't5', 't6', 't7',
             's0', 's1', 's2', 's3', 's4', 's5', 's6', 's7', 't8', 't9', 'k0', 'k1', 'gp', 'sp', 'fp', 'ra')
FIRST_FLOAT_DEBUG_REGISTER = 38
FLOAT_REGISTER_COUNT = 32
STAB_MARK = 0x8f300
INDEX_NIL = 0xfffff
MISSING_LABEL = 0xffffffff
N_FUN = 0x24
N_SO = 0x64
N_STSYM = 0x26
N_LCSYM = 0x28
N_RSYM = 0x40
N_LSYM = 0x80
N_SOL = 0x84
N_PSYM = 0xa0
N_LBRAC = 0xc0
N_RBRAC = 0xe0
VARIABLE_STABS = (N_STSYM, N_LCSYM, N_RSYM, N_LSYM, N_PSYM)
ST_LABEL = 5
ST_PROC = 6
ST_END = 8
ST_STATIC_PROC = 14
SC_TEXT = 1
PARAMETER_DESCRIPTORS = ('p', 'P', 'R', 'v', 'a')
REGISTER_DESCRIPTORS = ('r', 'P', 'R', 'a')
STATIC_DESCRIPTORS = ('V', 'S')
VARIABLE_STAB = re.compile(r'([^:]*):([A-Za-z]?)(\d+)')
TYPE_NAME = re.compile(r'([^:]+(?:::[^:]+)*):(Tt|t|T)(\d+)')
TYPE_DEFINITION = re.compile(r'(?:(?<=/[0-9])|(?<![0-9/]))(\d+)=')
LEADING_NUMBER = re.compile(r'-?\d+')
ARRAY = re.compile(r'ar(\d+)(?:=r\d+;-?\d+;-?\d+;)?;(-?\d+);(-?\d+);(\d+)')
TYPE_ATTRIBUTES = re.compile(r'(?:@s\d+;)+')
LIVE_LABEL = re.compile(r'#(\d+)=')
LIVE_RANGE = re.compile(r';l\(#(\d+),#(\d+)\)')
UNKNOWN_PARAMETERS = '(/* parameters unknown */)'
SIGNATURE_STORAGE = re.compile(r'/\* ((?:[A-Za-z0-9$]+ -?[0-9a-f]+)|(?:-?0x[0-9a-f]+\([a-z]+\))) \*/ ')
SIGNATURE_LOCAL = re.compile(r'\t' + SIGNATURE_STORAGE.pattern + r'(.*);$')
SIGNATURE_TAIL = re.compile(r'\)\s*(?:const\s*)?\{\}?\s*$')


def signed(value):
    return value - 0x100000000 if value & 0x80000000 else value


def hex_offset(value):
    return ('-' if value < 0 else '+') + f'0x{abs(value):x}'


def read_string(data, offset):
    end = data.find(b'\0', offset)
    return data[offset:end].decode('utf-8', 'replace')


def mdebug_tables(elf):
    sections = [section for section in elf.sections if section.name == '.mdebug' and section.size]
    if len(sections) != 1:
        raise SystemExit('reference ELF has no single .mdebug section')
    magic, = struct.unpack_from('<H', elf.data, sections[0].offset)
    if magic != 0x7009:
        raise SystemExit('unsupported .mdebug magic')
    header = struct.unpack_from('<23I', elf.data, sections[0].offset + 4)
    return {'procedures': header[6], 'symbols': header[8], 'strings': header[14],
            'files': header[18], 'file_count': header[17]}


def file_descriptor(elf, tables, index):
    fields = struct.unpack_from('<10I2H7I', elf.data, tables['files'] + index * 72)
    return {'index': index, 'address': fields[0],
            'name': read_string(elf.data, tables['strings'] + fields[2] + fields[1]),
            'string_base': fields[2], 'symbol_base': fields[4], 'symbol_count': fields[5],
            'first_procedure': fields[10], 'procedure_count': fields[11]}


def procedure_descriptor(elf, tables, index):
    fields = struct.unpack_from('<9I2H3I', elf.data, tables['procedures'] + index * 52)
    return {'relative_address': fields[0], 'symbol': fields[1],
            'saved_gpr_mask': fields[3], 'saved_gpr_offset': signed(fields[4]),
            'saved_fpr_mask': fields[6], 'saved_fpr_offset': signed(fields[7]),
            'frame_size': fields[8], 'frame_register': fields[9], 'return_register': fields[10]}


def find_procedure(elf, tables, address, mangled):
    fallback = (None, None)
    for index in range(tables['file_count']):
        descriptor = file_descriptor(elf, tables, index)
        first = descriptor['first_procedure']
        for procedure in range(first, first + descriptor['procedure_count']):
            symbol_index, = struct.unpack_from('<I', elf.data, tables['procedures'] + procedure * 52 + 4)
            position = tables['symbols'] + (descriptor['symbol_base'] + symbol_index) * 12
            name, value, bits = struct.unpack_from('<III', elf.data, position)
            if value != address or bits & 63 not in (ST_PROC, ST_STATIC_PROC):
                continue
            if read_string(elf.data, tables['strings'] + descriptor['string_base'] + name) == mangled:
                return descriptor, procedure_descriptor(elf, tables, procedure)
            if fallback[0] is None:
                fallback = (descriptor, procedure_descriptor(elf, tables, procedure))
    return fallback


def read_symbols(elf, tables, descriptor):
    strings = tables['strings'] + descriptor['string_base']
    start = tables['symbols'] + descriptor['symbol_base'] * 12
    raw = elf.data[start:start + descriptor['symbol_count'] * 12]
    symbols = []
    for position, (name, value, bits) in enumerate(struct.iter_unpack('<III', raw)):
        index = bits >> 12
        symbols.append({'position': position, 'name': read_string(elf.data, strings + name),
                        'value': value, 'st': bits & 63, 'sc': (bits >> 6) & 31, 'index': index,
                        'stab': index - STAB_MARK if index & 0xfff00 == STAB_MARK else None})
    return symbols


def is_line_label(symbol):
    return (symbol['stab'] is None and symbol['st'] == ST_LABEL and symbol['sc'] == SC_TEXT
            and symbol['index'] != INDEX_NIL and symbol['name'].startswith('$LM'))


def live_range_labels(symbols):
    labels = {}
    for symbol in symbols:
        found = LIVE_LABEL.fullmatch(symbol['name']) if symbol['stab'] is None else None
        if found and symbol['st'] == ST_LABEL and symbol['sc'] == SC_TEXT:
            labels[int(found[1])] = symbol['value']
    return labels


def unit_text_start(symbols, descriptor, procedure):
    start = descriptor['address']
    for symbol in symbols[:procedure]:
        if symbol['stab'] == N_SO and symbol['st'] == ST_LABEL and symbol['sc'] == SC_TEXT:
            start = symbol['value']
    return start


def register_name(number):
    if signed(number) == -1:
        return 'optimized out'
    if 0 <= number < len(GPR_NAMES):
        return '$' + GPR_NAMES[number]
    if FIRST_FLOAT_DEBUG_REGISTER <= number < FIRST_FLOAT_DEBUG_REGISTER + FLOAT_REGISTER_COUNT:
        return f'$f{number - FIRST_FLOAT_DEBUG_REGISTER}'
    return f'debug register {number}'


def saved_gprs(mask):
    names = []
    for number in range(32):
        if mask & (1 << number):
            names.append('$' + GPR_NAMES[number])
    return names


def saved_fprs(mask):
    names = []
    for number in range(32):
        if mask & (1 << number):
            names.append(f'$f{number}')
    return names


def type_table(symbols):
    types = {}
    for symbol in symbols:
        text = symbol['name']
        if symbol['stab'] is None or ('=' not in text and ':t' not in text and ':T' not in text):
            continue
        named = TYPE_NAME.match(text) if symbol['stab'] == N_LSYM else None
        if named:
            entry = types.setdefault(int(named[3]), {'name': None, 'tag': None, 'text': None})
            if entry['name'] is None:
                entry['name'] = named[1]
                entry['tag'] = named[2]
        for found in TYPE_DEFINITION.finditer(text):
            entry = types.setdefault(int(found[1]), {'name': None, 'tag': None, 'text': None})
            body = text[found.end():found.end() + 240]
            if entry['text'] is None or entry['text'].startswith('x') and not body.startswith('x'):
                entry['text'] = body
    return types


def leading_number(text):
    found = LEADING_NUMBER.match(text)
    return int(found[0]) if found else None


def tagged_name(entry):
    text = entry['text'] or ''
    if entry['tag'] == 'T' and text[:1] in ('s', 'u'):
        return ('struct ' if text[0] == 's' else 'union ') + entry['name']
    if entry['tag'] == 'T' and text.startswith('e'):
        return 'enum ' + entry['name']
    return entry['name']


def pointer_parts(target, mark):
    prefix, suffix = target
    if suffix:
        return prefix + ' (' + mark, ')' + suffix
    if prefix.endswith('*') or prefix.endswith('&'):
        return prefix + mark, ''
    return prefix + ' ' + mark, ''


def qualified_parts(target, qualifier):
    prefix, suffix = target
    if prefix.endswith('*') or prefix.endswith('&'):
        return prefix + qualifier, suffix
    return qualifier + ' ' + prefix, suffix


def type_parts(types, type_id, depth=0):
    entry = types.get(type_id)
    if entry is None or depth > 32:
        return None
    if entry['name']:
        return tagged_name(entry), ''
    text = TYPE_ATTRIBUTES.sub('', entry['text'] or '', count=1)
    head = text[:1]
    if head.isdigit() or head == '-':
        alias = leading_number(text)
        return ('void', '') if alias == type_id else type_parts(types, alias, depth + 1)
    if head in ('*', '&'):
        target = type_parts(types, leading_number(text[1:]), depth + 1)
        return None if target is None else pointer_parts(target, head)
    if head in ('k', 'B'):
        target = type_parts(types, leading_number(text[1:]), depth + 1)
        return None if target is None else qualified_parts(target, 'const' if head == 'k' else 'volatile')
    if text.startswith('xs') or text.startswith('xu') or text.startswith('xe'):
        return text[2:text.find(':')], ''
    array = ARRAY.match(text)
    if array:
        element = type_parts(types, int(array[4]), depth + 1)
        count = int(array[3]) - int(array[2]) + 1
        if element is None:
            return None
        return element[0], (f'[{count}]' if count > 0 else '[]') + element[1]
    if head == 'f':
        returned = type_parts(types, leading_number(text[1:]), depth + 1)
        return None if returned is None else (type_string(returned), UNKNOWN_PARAMETERS)
    return None


def type_string(parts):
    return parts[0] + parts[1]


def declaration_string(parts, name):
    prefix, suffix = parts
    separator = '' if prefix.endswith('*') or prefix.endswith('&') else ' '
    return prefix + separator + name + suffix


def storage_text(storage):
    if storage['kind'] == 'register':
        return storage['register']
    if storage['kind'] == 'stack':
        return f"sp+0x{storage['sp_offset']:x}" if storage['sp_offset'] >= 0 else f"sp-0x{-storage['sp_offset']:x}"
    if storage.get('address') is not None:
        return f"static 0x{storage['address']:08x}"
    if storage['debug_value'] == MISSING_LABEL:
        return 'static ?'
    return f"static {storage['section_hint']}+0x{storage['debug_value']:x}"


def static_address(elf_symbols, mangled, name, value, sections):
    if mangled.startswith('_Z'):
        local = '_ZZ' + mangled[2:] + 'E' + str(len(name)) + name
        found = elf_symbols.get(local)
        if found is not None:
            return found, local
    for section in sections:
        if section.address and section.flags & 2 and section.address <= value < section.address + section.size:
            return value, None
    return None, None


def variable_record(symbol, context):
    parsed = VARIABLE_STAB.match(symbol['name'])
    if parsed is None:
        return None
    name, descriptor, type_id = parsed[1], parsed[2], int(parsed[3])
    if descriptor in ('t', 'T', 'F', 'f', 'G'):
        return None
    stab = symbol['stab']
    if descriptor in REGISTER_DESCRIPTORS and stab == N_RSYM:
        storage = {'kind': 'register', 'register': register_name(symbol['value']), 'number': symbol['value']}
    elif descriptor in STATIC_DESCRIPTORS or stab in (N_STSYM, N_LCSYM):
        address, elf_name = static_address(context['elf_symbols'], context['function']['symbol'], name,
                                           symbol['value'], context['sections'])
        storage = {'kind': 'static', 'address': address, 'elf_symbol': elf_name, 'debug_value': symbol['value'],
                   'section_hint': 'bss' if stab == N_LCSYM else 'data'}
    else:
        entry_offset = signed(symbol['value'])
        storage = {'kind': 'stack', 'sp_offset': entry_offset + context['frame_size'], 'entry_sp_offset': entry_offset}
    parts = type_parts(context['types'], type_id)
    live = LIVE_RANGE.search(symbol['name'])
    live_range = None
    if live:
        live_range = {'start': context['live_labels'].get(int(live[1])), 'end': context['live_labels'].get(int(live[2])),
                      'labels': [int(live[1]), int(live[2])]}
    return {'name': name, 'descriptor': descriptor, 'stab': stab, 'type_id': type_id,
            'parameter': descriptor in PARAMETER_DESCRIPTORS, 'storage': storage, 'live_range': live_range,
            'type': type_string(parts) if parts else None,
            'declaration': declaration_string(parts, name) if parts else None,
            'type_source': 'stabs' if parts else None}


def function_extent(symbols, procedure, address, mangled):
    entry = procedure['symbol']
    if entry >= len(symbols) or symbols[entry]['st'] not in (ST_PROC, ST_STATIC_PROC):
        raise SystemExit('procedure descriptor does not point at a procedure symbol')
    if symbols[entry]['value'] != address:
        raise SystemExit('procedure symbol address disagrees with the function address')
    end = entry + 1
    while end < len(symbols) and not (symbols[end]['st'] == ST_END and symbols[end]['index'] == entry
                                      and symbols[end]['stab'] is None):
        end += 1
    if end == len(symbols):
        return {'procedure': entry, 'end': entry + 1, 'size': None, 'stab_start': None, 'stab_end': None,
                'stab_name': None, 'stab_matches': False}
    stab_start = None
    stab_end = None
    position = end + 1
    while position < len(symbols) and symbols[position]['st'] not in (ST_PROC, ST_STATIC_PROC):
        symbol = symbols[position]
        if symbol['stab'] == N_FUN and stab_start is None and symbol['name']:
            stab_start = position
        elif symbol['stab'] == N_FUN and stab_start is not None:
            stab_end = position
            break
        position += 1
    if stab_start is not None and stab_end is None:
        stab_end = position
    stab_name = symbols[stab_start]['name'].split(':')[0] if stab_start is not None else None
    return {'procedure': entry, 'end': end, 'size': symbols[end]['value'],
            'stab_start': stab_start, 'stab_end': stab_end, 'stab_name': stab_name,
            'stab_matches': stab_name == mangled and symbols[stab_start]['value'] == address}


def block_values(symbols, extent):
    values = []
    if extent['stab_start'] is None:
        return values
    for symbol in symbols[extent['stab_start'] + 1:extent['stab_end']]:
        if symbol['stab'] in (N_LBRAC, N_RBRAC):
            values.append(symbol['value'])
    return values


def block_base(values, text_start, address, size):
    if not values:
        return text_start, 'unit'
    relative = address - text_start
    if min(values) >= relative and max(values) <= relative + size:
        return text_start, 'unit'
    if min(values) >= 0 and max(values) <= size:
        return address, 'function'
    return text_start, 'unverified'


def lexical_scopes(symbols, extent, context):
    function = context['function']
    base = context['block_base']
    root = {'label': None, 'start': function['address'], 'end': function['address'] + function['size'],
            'locals': [], 'blocks': []}
    stack = [root]
    pending = []
    parameters = []
    locals_in_order = []
    problems = []
    if extent['stab_start'] is None:
        return root, parameters, locals_in_order, ['no stabs follow the procedure']
    for symbol in symbols[extent['stab_start'] + 1:extent['stab_end']]:
        if symbol['stab'] == N_LBRAC:
            block = {'label': symbol['name'], 'start': base + symbol['value'], 'end': None,
                     'locals': pending, 'blocks': []}
            stack[-1]['blocks'].append(block)
            stack.append(block)
            pending = []
        elif symbol['stab'] == N_RBRAC and len(stack) > 1:
            block = stack.pop()
            block['locals'] += pending
            pending = []
            block['end'] = base + symbol['value']
            if block['label'][4:] != symbol['name'][4:]:
                problems.append(f"{block['label']} closed by {symbol['name']}")
        elif symbol['stab'] == N_RBRAC:
            problems.append(f"unmatched {symbol['name']}")
        elif symbol['stab'] in VARIABLE_STABS:
            variable = variable_record(symbol, context)
            if variable is None:
                continue
            if variable['parameter']:
                parameters.append(variable)
            else:
                pending.append(variable)
                locals_in_order.append(variable)
    root['locals'] += pending
    if len(stack) > 1:
        problems.append(f'{len(stack) - 1} block(s) never closed')
    return root, parameters, locals_in_order, problems


def source_spans(symbols, extent, unit_name, start, end):
    current = unit_name
    spans = []
    for symbol in symbols[:extent['end']]:
        position = symbol['position']
        if symbol['stab'] == N_SOL:
            current = symbol['name']
            if position > extent['procedure'] and start <= symbol['value'] < end:
                spans.append({'address': symbol['value'], 'file': current, 'lines': [], 'entry': False})
        elif is_line_label(symbol) and start <= symbol['value'] < end:
            if not spans:
                spans.append({'address': start, 'file': current, 'lines': [], 'entry': True})
            spans[-1]['lines'].append(symbol['index'])
        if position == extent['procedure'] and not spans:
            spans.append({'address': start, 'file': current, 'lines': [], 'entry': True})
    for index, span in enumerate(spans):
        span['end'] = spans[index + 1]['address'] if index + 1 < len(spans) else end
        span['offset'] = span['address'] - start
        span['end_offset'] = span['end'] - start
        span['first_line'] = min(span['lines']) if span['lines'] else None
        span['last_line'] = max(span['lines']) if span['lines'] else None
    return spans


def files_in_range(spans, start, end):
    files = []
    for span in spans:
        overlaps = span['address'] < end and span['end'] > start if end > start else span['address'] <= start < span['end']
        if overlaps and span['end'] > span['address'] and span['file'] not in files:
            files.append(span['file'])
    return files


def finish_blocks(block, spans, function_start, depth):
    block['offset'] = block['start'] - function_start
    block['end_offset'] = None if block['end'] is None else block['end'] - function_start
    block['depth'] = depth
    block['files'] = files_in_range(spans, block['start'], block['end'] if block['end'] is not None else block['start'])
    for child in block['blocks']:
        finish_blocks(child, spans, function_start, depth + 1)


def signature_text():
    return SIGNATURES.read_text() if SIGNATURES.exists() else ''


def signature_entry(text, address):
    marker = f'\n/* {address:08x} '
    start = text.find(marker)
    if start < 0:
        return None
    end = text.find('\n/* ', start + 1)
    lines = text[start + 1:end if end > 0 else len(text)].splitlines()
    header = lines[0]
    parameters = []
    pieces = SIGNATURE_STORAGE.split(header[header.find('(') + 1:] if '(/* ' in header else '')
    for index in range(1, len(pieces) - 1, 2):
        declaration = pieces[index + 1].strip()
        declaration = SIGNATURE_TAIL.sub('', declaration) if index + 2 >= len(pieces) else declaration.rstrip(', ')
        parameters.append({'storage': pieces[index], 'declaration': declaration})
    locals_found = []
    body = [] if header.rstrip().endswith('{}') else lines[1:]
    for line in body:
        if line.startswith('}'):
            break
        found = SIGNATURE_LOCAL.match(line)
        if found:
            locals_found.append({'storage': found[1], 'declaration': found[2]})
    return {'header': header, 'parameters': parameters, 'locals': locals_found}


def mentions(declaration, name):
    return re.search(r'(?<![\w$])' + re.escape(name) + r'(?![\w$])', declaration) is not None


def apply_signature_types(variables, entries):
    used = set()
    for index, variable in enumerate(variables):
        if variable['type'] is not None:
            continue
        choice = None
        if index < len(entries) and mentions(entries[index]['declaration'], variable['name']):
            choice = index
        else:
            for candidate, entry in enumerate(entries):
                if candidate not in used and mentions(entry['declaration'], variable['name']):
                    choice = candidate
                    break
        if choice is None:
            continue
        used.add(choice)
        declaration = entries[choice]['declaration']
        variable['declaration'] = declaration
        variable['type'] = re.sub(r'\s+', ' ', re.sub(r'(?<![\w$])' + re.escape(variable['name']) + r'(?![\w$])',
                                                       '', declaration, count=1)).strip()
        variable['type_source'] = 'analysis/debug-function-signatures.cpp'


def manifest_row(query):
    manifest = json.loads(MANIFEST.read_text())
    rows = [row for row in manifest['ranges'] + manifest['reference_ranges'] if row['kind'] == 'function']
    for row in rows:
        if row['id'] == query or row['symbol'] == query:
            return row
    lowered = query.lower().removeprefix('0x')
    if not re.fullmatch(r'[0-9a-f]{1,8}', lowered):
        return None
    for row in rows:
        if row['address'] == int(lowered, 16):
            return row
    return None


def function_identity(query, elf):
    row = manifest_row(query)
    if row is not None:
        return {'id': row['id'], 'symbol': row['symbol'], 'display_name': row['display_name'],
                'address': row['address'], 'size': row['size'], 'source': row['source'],
                'debug_path': row.get('debug_path')}
    found = [symbol for symbol in elf.symbols if symbol.name == query and symbol.kind == 2]
    if len(found) != 1:
        raise SystemExit(f'{query}: no manifest id, symbol or address matches one function')
    return {'id': None, 'symbol': query, 'display_name': query, 'address': found[0].value,
            'size': found[0].size, 'source': None, 'debug_path': None}


def frame_record(procedure):
    size = procedure['frame_size']
    return {'size': size, 'register': register_name(procedure['frame_register']),
            'return_register': register_name(procedure['return_register']),
            'saved_gprs': saved_gprs(procedure['saved_gpr_mask']),
            'gpr_save_top': size + procedure['saved_gpr_offset'] if procedure['saved_gpr_mask'] else None,
            'saved_fprs': saved_fprs(procedure['saved_fpr_mask']),
            'fpr_save_top': size + procedure['saved_fpr_offset'] if procedure['saved_fpr_mask'] else None}


def static_symbols(elf):
    found = {}
    for symbol in elf.symbols:
        if symbol.name.startswith('_ZZ'):
            found[symbol.name] = symbol.value
    return found


def unit_data(elf, tables, unit):
    symbols = read_symbols(elf, tables, unit)
    return {'unit': unit, 'symbols': symbols, 'types': type_table(symbols), 'live_labels': live_range_labels(symbols)}


def describe_function(elf, function, procedure, data, elf_symbols, signature):
    unit = data['unit']
    symbols = data['symbols']
    types = data['types']
    extent = function_extent(symbols, procedure, function['address'], function['symbol'])
    if extent['size'] is not None and extent['size'] != function['size']:
        raise SystemExit(f"debug size {extent['size']} disagrees with manifest size {function['size']}")
    text_start = unit_text_start(symbols, unit, extent['procedure'])
    base, base_kind = block_base(block_values(symbols, extent), text_start, function['address'], function['size'])
    frame = frame_record(procedure)
    context = {'types': types, 'frame_size': frame['size'], 'function': function, 'elf_symbols': elf_symbols,
               'sections': elf.sections, 'live_labels': data['live_labels'], 'block_base': base}
    root, parameters, locals_in_order, problems = lexical_scopes(symbols, extent, context)
    if signature is not None:
        apply_signature_types(parameters, signature['parameters'])
        apply_signature_types(locals_in_order, signature['locals'])
    start = function['address']
    end = start + function['size']
    spans = source_spans(symbols, extent, unit['name'], start, end)
    finish_blocks(root, spans, start, 0)
    returns = None
    if extent['stab_start'] is not None:
        parsed = re.match(r'.*:[Ff](\d+)', symbols[extent['stab_start']]['name'])
        parts = type_parts(types, int(parsed[1])) if parsed else None
        returns = type_string(parts) if parts else None
    return {'function': function,
            'unit': {'name': unit['name'], 'index': unit['index'], 'address': unit['address'], 'text_start': text_start},
            'returns': returns, 'frame': frame, 'block_base': base_kind, 'stab_name': extent['stab_name'],
            'stab_matches': extent['stab_matches'], 'parameters': parameters, 'scopes': root,
            'sources': spans, 'signature': signature['header'] if signature else None, 'problems': problems}


def debug_context(query, reference=REFERENCE):
    elf = ELF(reference)
    function = function_identity(query, elf)
    tables = mdebug_tables(elf)
    unit, procedure = find_procedure(elf, tables, function['address'], function['symbol'])
    if unit is None:
        raise SystemExit(f"{function['symbol']}: no .mdebug procedure at 0x{function['address']:08x}")
    return describe_function(elf, function, procedure, unit_data(elf, tables, unit), static_symbols(elf),
                             signature_entry(signature_text(), function['address']))


def label_text(number, address, function_start):
    if address is None or address == MISSING_LABEL:
        return f'#{number} (no address)'
    return f'#{number} {hex_offset(address - function_start)}'


def live_text(live_range, function_start):
    first, last = live_range['labels']
    start, end = live_range['start'], live_range['end']
    if start is None or end is None or MISSING_LABEL in (start, end) or start > end:
        return (f"  [live range {label_text(first, start, function_start)} to "
                f"{label_text(last, end, function_start)}, not an ordered address range]")
    return f"  [only {hex_offset(start - function_start)}..{hex_offset(end - function_start)}]"


def variable_line(variable, indent, function_start):
    text = variable['declaration'] or f"{variable['name']} (type {variable['type_id']} unresolved)"
    note = '' if variable['type_source'] in ('stabs', None) else '  [type from debug-function-signatures.cpp]'
    if variable['live_range']:
        note += live_text(variable['live_range'], function_start)
    if variable['storage']['kind'] == 'static' and variable['storage'].get('elf_symbol'):
        note += f"  [{variable['storage']['elf_symbol']}]"
    return f"{' ' * indent}{storage_text(variable['storage']):<12} {text}{note}"


def range_text(start, end, offset, end_offset):
    if end is None:
        return f'{hex_offset(offset)}..?  0x{start:08x}-?'
    return f'{hex_offset(offset)}..{hex_offset(end_offset)}  0x{start:08x}-0x{end:08x}'


def block_file_note(files, entry_file):
    if not files or files[0] == entry_file:
        return ''
    if len(files) == 1:
        return f'  [in {files[0]}]'
    return f'  [starts in {files[0]}]'


def block_lines(block, entry_file, function_start, lines):
    indent = 2 + 2 * block['depth']
    if block['label'] is not None:
        lines.append(f"{' ' * (indent - 2)}{block['label']}  "
                     f"{range_text(block['start'], block['end'], block['offset'], block['end_offset'])}"
                     f"{block_file_note(block['files'], entry_file)}")
    for variable in block['locals']:
        lines.append(variable_line(variable, indent, function_start))
    for child in block['blocks']:
        block_lines(child, entry_file, function_start, lines)


def line_list_text(numbers):
    compact = []
    for number in numbers:
        if not compact or compact[-1] != number:
            compact.append(number)
    if not compact:
        return 'no lines'
    words = [str(number) for number in compact]
    if len(words) > 6:
        words = words[:3] + ['..'] + words[-2:]
    return ('line ' if len(compact) == 1 else 'lines ') + ' '.join(words)


def text_report(report):
    function = report['function']
    frame = report['frame']
    start = function['address']
    lines = [f"{function['display_name']}  {function['id'] or ''}".rstrip(),
             f"  symbol   {function['symbol']}",
             f"  address  0x{start:08x}-0x{start + function['size']:08x}  {function['size']} bytes",
             f"  unit     {report['unit']['name']} (debug file {report['unit']['index']}, "
             f"object text 0x{report['unit']['text_start']:08x})"]
    if function['source']:
        lines.append(f"  source   {function['source']}")
    if report['returns']:
        lines.append(f"  returns  {report['returns']}")
    if report['stab_name'] is None:
        lines.append('  stabs    none; this procedure has only ECOFF records (assembly or no -g)')
        return '\n'.join(lines)
    saved = ' '.join(frame['saved_gprs'])
    saves = f"; saves {saved} (top slot sp+0x{frame['gpr_save_top']:x})" if saved else ''
    if frame['saved_fprs']:
        saves += f", {' '.join(frame['saved_fprs'])} (top slot sp+0x{frame['fpr_save_top']:x})"
    lines.append(f"  frame    0x{frame['size']:x} bytes on {frame['register']}{saves}")
    lines.append(f"  stack    sp+N is {frame['register']} after the prologue; the stab stores N-0x{frame['size']:x}, "
                 f"relative to {frame['register']} on entry")
    if report['block_base'] != 'unit':
        lines.append(f"  blocks   N_LBRAC values relative to the {report['block_base']} start")
    if not report['stab_matches']:
        lines.append(f"  warning  N_FUN name {report['stab_name']} does not match the symbol")
    for problem in report['problems']:
        lines.append(f'  warning  {problem}')
    lines.append('parameters')
    for variable in report['parameters']:
        lines.append(variable_line(variable, 2, start))
    if not report['parameters']:
        lines.append('  none')
    lines.append('scopes')
    entry_file = report['sources'][0]['file'] if report['sources'] else None
    block_lines(report['scopes'], entry_file, start, lines)
    lines.append('source files by address (N_SOL; entry = file active at the function start)')
    for span in report['sources']:
        size = span['end'] - span['address']
        kind = 'entry ' if span['entry'] else ''
        lines.append(f"  {hex_offset(span['offset']):>8}  0x{span['address']:08x}  {size:5d} bytes  "
                     f"{kind}{span['file']}  {line_list_text(span['lines'])}")
    return '\n'.join(lines)


def main():
    parser = argparse.ArgumentParser(description='Show the original debug scopes, locals and inline file switches of one function.')
    parser.add_argument('function', help='manifest id (ob_0019eaf4), mangled ELF symbol or hex address')
    parser.add_argument('--json', action='store_true')
    parser.add_argument('--reference', default=str(REFERENCE))
    args = parser.parse_args()
    report = debug_context(args.function, Path(args.reference))
    if args.json:
        print(json.dumps(report, indent=1))
    else:
        print(text_report(report))
    return 0


if __name__ == '__main__':
    raise SystemExit(main())
