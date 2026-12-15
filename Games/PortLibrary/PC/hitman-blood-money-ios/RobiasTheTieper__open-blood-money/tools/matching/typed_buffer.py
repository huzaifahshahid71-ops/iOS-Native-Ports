import hashlib
import json
import pathlib
import re
import struct
import subprocess

from matching.elf import ELF
from matching.debug_reader import debug_units, owned_procedure

ROOT = pathlib.Path(__file__).resolve().parents[2]
FUNCTION = '_ZN9ZSysInput13GetDeviceNameEi'
LOCAL = '_ZZN9ZSysInput13GetDeviceNameEiE6szName'
SOURCE = 'src/engine/system/sysinput.cpp'


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def raw_symbols(elf):
    rows = []
    for section in elf.sections:
        if section.kind != 2:
            continue
        strings = elf.sections[section.link]
        data = elf.slice(strings.offset, strings.size)
        for pos in range(section.offset, section.offset + section.size, 16):
            name, value, size, info, other, index = struct.unpack_from('<IIIBBH', elf.data, pos)
            rows.append(dict(name=elf.string(data, name), value=value, size=size,
                             binding=info >> 4, kind=info & 15, other=other, section=index))
    return rows


def return_type(rows, function, value):
    signatures = [s for s in rows if s['name'].startswith(function + ':F')
                  and (s['value'], s['st'], s['sc'], s['index']) == (value, 5, 1, 0x8f324)]
    if len(signatures) != 1:
        raise ValueError('missing or ambiguous return signature')
    signature = re.fullmatch(re.escape(function) + r':F([0-9]+)', signatures[0]['name'])
    if not signature:
        raise ValueError('unsupported return signature')
    definitions = []
    for s in rows:
        if s['index'] >> 8 == 0x8f3:
            definitions += re.findall(r'(?<![0-9])' + signature[1] + r'=([^,;:]*)', s['name'])
    if len(definitions) != 1 or not re.fullmatch(r'\*[0-9]+', definitions[0]):
        raise ValueError('return is not a unique pointer type')
    element = definitions[0][1:]
    chars = [s for s in rows if s['name'] == 'char:t' + element + '=r' + element + ';0;127;'
             and s['index'] == 0x8f380]
    if len(chars) != 1:
        raise ValueError('return pointer is not ordinary char')


def local_type(units, source, function, local, value, size):
    owned_procedure(units, source, function, value, size)
    owners = [u for u in units if u['file'] == source]
    if len(owners) != 1:
        raise ValueError('one source debug scope required')
    rows = owners[0]['symbols']
    return_type(rows, function, value)
    starts = [i for i, s in enumerate(rows) if s['name'].startswith(function + ':F') and s['index'] == 0x8f324]
    if len(starts) != 1:
        raise ValueError('one function STABS scope required')
    start = starts[0]
    ends = [i for i in range(start + 1, len(rows)) if rows[i]['index'] == 0x8f324]
    if not ends or rows[ends[0]]['name'] or rows[ends[0]]['value'] != size:
        raise ValueError('function end disagrees')
    variables = [s for s in rows[start + 1:ends[0]] if s['name'].startswith(local + ':')]
    if not variables:
        raise ValueError('missing typed local static debug')
    ids = set()
    positions = set()
    for s in variables:
        match = re.fullmatch(re.escape(local) + r':V([0-9]+)(?:=(.*))?', s['name'])
        if not match or (s['st'], s['sc'], s['index']) != (2, 3, 0x8f328):
            raise ValueError('local static storage or type identity mismatch')
        ids.add(match[1])
        positions.add(s['value'])
    if len(ids) != 1 or len(positions) != 1:
        raise ValueError('ambiguous local static type or location')
    tid = ids.pop()
    definitions = []
    for s in rows:
        definitions += re.findall(r'(?<![0-9])' + tid + r'=(ar[^,]*)', s['name'])
    if len(definitions) != 1:
        raise ValueError('missing or ambiguous array definition')
    match = re.fullmatch(r'ar([0-9]+)(?:=r\1;[0-7]+;[0-7]+;)?;(-?[0-9]+);(-?[0-9]+);([0-9]+)', definitions[0])
    if not match:
        raise ValueError('unsupported array graph or extra dimensions')
    lower, upper, element = int(match[2]), int(match[3]), match[4]
    if lower != 0 or upper != 31:
        raise ValueError('array bounds differ from char[32]')
    chars = [s for s in rows if s['name'] == 'char:t' + element + '=r' + element + ';0;127;' and s['index'] == 0x8f380]
    assignments = sum(len(re.findall(r'(?<![0-9])' + element + '=', s['name'])) for s in rows if s['index'] >> 8 == 0x8f3)
    if len(chars) != 1 or assignments != 1:
        raise ValueError('element is not unique ordinary char')
    return dict(value=positions.pop(), size=32, element='ordinary char', dimensions=[32], definition=definitions[0])


def candidate_proof(candidate, source):
    sha = hashlib.sha256(candidate.data).hexdigest()
    from matching.build_provenance import live_receipt
    receipt = live_receipt(candidate.path, source)
    if receipt is None or receipt['source'] != source:
        raise ValueError('missing, stale or unrelated live compile provenance')
    if candidate.path.resolve() != (ROOT / receipt['output']).resolve():
        raise ValueError('compile argv or object identity disagrees')
    if candidate.data != candidate.path.read_bytes() or digest(candidate.path) != sha:
        raise ValueError('object changed after compile')
    fresh = ELF(candidate.path)
    if candidate.sections != fresh.sections or candidate.symbols != fresh.symbols:
        raise ValueError('detached ELF metadata')
    funcs = [s for s in raw_symbols(candidate) if s['name'] == FUNCTION]
    if len(funcs) != 1 or (funcs[0]['binding'], funcs[0]['kind'], funcs[0]['other']) != (1, 2, 0):
        raise ValueError('wrong function identity or linkage')
    function = funcs[0]
    candidate.function(FUNCTION)
    units = debug_units(candidate, [source])
    proof = local_type(units, source, FUNCTION, 'szName', function['value'], function['size'])
    symbols = [s for s in raw_symbols(candidate) if s['name'] == LOCAL]
    if len(symbols) != 1:
        raise ValueError('missing or ambiguous static symbol')
    symbol = symbols[0]
    if (symbol['value'], symbol['size'], symbol['binding'], symbol['kind'], symbol['other']) != (proof['value'], 0, 0, 0, 0):
        raise ValueError('candidate static symbol disagrees')
    section = candidate.sections[symbol['section']]
    if section.kind != 8 or section.flags != 3 or symbol['value'] != 0 or section.size != 32:
        raise ValueError('not the isolated zero NOBITS allocation')
    neighbors = [s for s in raw_symbols(candidate) if s['section'] == symbol['section'] and s['name'] and s['kind'] != 3]
    if neighbors != [symbol]:
        raise ValueError('candidate allocation conflicts')
    return dict(**proof, section=symbol['section'], object_sha256=sha)


def original_proof(reference):
    expected = json.loads((ROOT / 'tools/config/source-tree.json').read_text())['reference_sha256']
    if hashlib.sha256(reference.data).hexdigest() != expected:
        raise ValueError('reference ELF is not pinned')
    fresh = ELF(reference.path)
    if reference.data != fresh.data or reference.sections != fresh.sections or reference.symbols != fresh.symbols:
        raise ValueError('detached reference metadata')
    units = debug_units(reference, [SOURCE[4:]])
    rows = [dict(s, is_stab=s['index'] >> 8 == 0x8f3, stab=s['index'] & 255) for s in units[0]['symbols']]
    from matching.original_type import debug_extent
    return_type(units[0]['symbols'], FUNCTION, 0x13049c)
    proof = debug_extent(rows, FUNCTION, 'szName')
    if proof != dict(address=0x5d45a8, size=32, start=0x13049c, end=364):
        raise ValueError('original typed-buffer identity changed')
    raw = raw_symbols(reference)
    targets = [s for s in raw if s['name'] == LOCAL]
    if len(targets) != 1:
        raise ValueError('original symbol ambiguous')
    symbol = targets[0]
    if (symbol['value'], symbol['size'], symbol['binding'], symbol['kind'], symbol['other']) != (proof['address'], 0, 0, 0, 0):
        raise ValueError('original symbol disagrees')
    section = reference.sections[symbol['section']]
    begin, end = proof['address'], proof['address'] + proof['size']
    if section.kind != 8 or section.flags != 3 or not section.address <= begin < end <= section.address + section.size:
        raise ValueError('original allocation exceeds writable NOBITS')
    native = [s for s in rows if s['name'] == LOCAL and not s['is_stab']]
    if len(native) != 1 or (native[0]['st'], native[0]['sc'], native[0]['value']) != (2, 3, begin):
        raise ValueError('native original disagrees')
    funcs = [s for s in raw if s['name'] == FUNCTION]
    if len(funcs) != 1 or (funcs[0]['value'], funcs[0]['size']) != (proof['start'], proof['end']):
        raise ValueError('original function ELF scope disagrees')
    for s in raw:
        if s['section'] != symbol['section'] or not s['name'] or s == symbol or s['kind'] == 3:
            continue
        if begin <= s['value'] < end or s['size'] and s['value'] < end and begin < s['value'] + s['size']:
            raise ValueError('original allocation overlap')
    nexts = [s for s in raw if s['section'] == symbol['section'] and s['value'] == end and s['name'] == '_ZZN14ZActionMapTree16GetSystemKeyNameEbE7nameBuf']
    if len(nexts) != 1:
        raise ValueError('original next boundary disagrees')
    memory = debug_units(reference, ['engine/system/sysmem.cpp'])
    if len(memory) != 1:
        raise ValueError('original predecessor source ambiguous')
    memory_rows = memory[0]['symbols']
    predecessor = [s for s in memory_rows if s['name'] == 'ZSysMemProducer:S1585'
                   and (s['value'], s['st'], s['sc'], s['index']) == (0x5d4570, 2, 3, 0x8f328)]
    types = [s for s in memory_rows if s['name'].startswith('ZComponentProducer<ZSysMem>:Tt1585=s56!')
             and s['index'] == 0x8f380]
    if len(predecessor) != 1 or len(types) != 1 or 0x5d4570 + 56 != begin:
        raise ValueError('original predecessor true extent disagrees')
    return proof


def place(candidate, reference, index, source):
    if source != SOURCE:
        raise ValueError('unsupported placement source')
    proof = candidate_proof(candidate, source)
    original = original_proof(reference)
    if proof['section'] != index or proof['size'] != original['size']:
        raise ValueError('section or true extent mismatch')
    alignment = candidate.sections[index].alignment
    if alignment <= 0 or alignment & (alignment - 1) or original['address'] % alignment:
        raise ValueError('alignment disagreement')
    return original['address']
