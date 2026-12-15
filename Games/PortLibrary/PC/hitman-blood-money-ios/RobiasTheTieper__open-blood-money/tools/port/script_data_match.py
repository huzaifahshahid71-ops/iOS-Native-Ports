"""Check the compiled script metadata at its original image addresses."""

from bisect import bisect_left, bisect_right
from collections import defaultdict
from dataclasses import dataclass
import re
import struct

import script_explorer
import script_sdk
from script_image_match import CompiledSpan


@dataclass(frozen=True)
class Record:
    address: int
    size: int
    name_pointer: bool = False


def expected_records(decompiler):
    """The metadata inventory from the original module, including table terminators."""
    explorer = decompiler.explorer
    module = decompiler.module
    names = decompiler.names.by_address
    records = {script_sdk.CREATOR_TABLE_SYMBOL: Record(module.scripts_offset, 4 * (len(explorer.creators) + 2))}

    def strings(name, pointer):
        if pointer:
            end = pointer
            while module.half(end):
                end += 6  # code, first offset, second offset
            records[name + '_strings'] = Record(pointer, end + 2 - pointer)

    def table(address, entries):
        if address:
            records[names[address]] = Record(address, 4 * max(len(entries), 1))

    for creator in explorer.creators:
        address = creator['address']
        name = names[address]
        records[name] = Record(address, script_explorer.CREATOR_SIZE, name_pointer=True)
        stem = name.removeprefix(script_sdk.SCRIPT_PREFIX)
        statics = module.word(address + 32)
        if statics:
            records[stem + '_statics'] = Record(statics, 8 * (len(creator['saved_statics']) + 1))
        properties = module.word(address + 52)
        if properties:
            records[stem + '_properties'] = Record(properties, 2 * (len(creator['properties']) + 1))
        table(creator['states_table'], creator['virtual_states'])
    for address, state in explorer.states.items():
        name = names[address]
        records[name] = Record(address, script_explorer.STATE_SIZE)
        strings(name, module.word(address + 28))
        virtual = state['functions_table']
        if virtual:
            table(virtual, explorer.read_table(virtual, explorer.function_controller_shape))
    for address in explorer.function_controllers:
        name = names[address]
        records[name] = Record(address, script_explorer.FUNCTION_CONTROLLER_SIZE)
        strings(name, module.word(address + 8))
    return records


class DataCheck:
    def __init__(self, module, records, addresses, saved_starts=()):
        self.module = module
        self.records = records
        self.addresses = self.module.external_bases | addresses
        self.addresses.update({name: record.address for name, record in self.records.items()})
        self.pointers = sorted(self.module.pointers)
        self.record_starts = sorted({record.address for record in records.values()}.union(saved_starts))
        self.referenced = set(module.pointers.values()) | set(module.addresses.values())
        self.relocation_sites = {address for _, address, kind in module.relocations if kind}

    def target_error(self, obj, symbol_index, addend, expected, anchors, check_string, spans=None):
        symbol = obj.symbols[symbol_index]
        name = symbol['name']
        section = symbol['section']
        offset = (symbol['value'] + addend) & 0xffffffff
        if check_string:
            literal = self.module.string_at(expected)
            if literal is None or not 0 < section < len(obj.sections):
                return f'unresolved script name at {expected:#x}'
            content = literal.encode('ascii') + b'\0'
            candidate = obj.sections[section]['data'][offset:offset + len(content)]
            if candidate != content:
                return f'wrong script name bytes at {expected:#x}'
            if spans is not None:
                spans.append(CompiledSpan(expected, candidate, alignment=obj.sections[section].get('align', 1)))

        address = self.addresses.get(name)
        if address is None:
            numbered = re.fullmatch(r'(?:D|str)_([0-9a-f]+)', name)
            if numbered:
                address = int(numbered[1], 16)
        if address is not None:
            actual = (address + addend) & 0xffffffff
            if actual != expected:
                return f'{name} resolves to {actual:#x}, expected {expected:#x}'
            return None

        attached = {record.address + offset - start for start, record in anchors.get(section, ())
                    if start <= offset < start + record.size}
        if attached:
            if attached != {expected}:
                addresses = ', '.join(hex(value) for value in sorted(attached))
                return f'section-relative pointer resolves to {addresses}, expected {expected:#x}'
            return None
        if check_string:
            return None
        return f'unresolved data pointer to {expected:#x}'

    def record_errors(self, obj, symbol, record, relocations, anchors, spans=None):
        section = symbol['section']
        offset, size = symbol['value'], symbol['size']
        data = obj.sections[section]['data']
        if size != record.size:
            return {0: f'size {size}, expected {record.size}'}
        if offset + size > len(data):
            return {0: 'compiled record has no initialized bytes'}
        start = record.address
        if start + size > len(self.module.image):
            return {0: 'original record extends past its image'}
        original = self.module.image[start:start + size]
        compiled = data[offset:offset + size]
        actual = bytearray(compiled)
        pointers = self.pointers[bisect_left(self.pointers, start):bisect_left(self.pointers, start + size)]
        expected = {site - start: self.module.pointers[site] for site in pointers}
        errors = {}
        targets = {}
        for site, kind, index in relocations:
            if not offset <= site < offset + size or not kind:
                continue
            relative = site - offset
            if kind != script_explorer.R_32 or relative + 4 > size or relative not in expected:
                errors[relative] = 'unexpected data relocation'
                continue
            addend, = struct.unpack_from('<I', actual, relative)
            target = expected.pop(relative)
            error = self.target_error(obj, index, addend, target, anchors,
                                      record.name_pointer and relative == 0, spans)
            if error:
                errors[relative] = error
            elif spans is not None:
                targets[relative] = target
            struct.pack_into('<I', actual, relative, target)
        for relative in expected:
            errors[relative] = 'missing 32-bit pointer relocation'
            actual[relative:relative + 4] = original[relative:relative + 4]
        for relative, (before, after) in enumerate(zip(original, actual)):
            if before != after and relative not in errors:
                errors[relative] = f'byte {after:#04x}, expected {before:#04x}'
        if spans is not None and not errors:
            spans.append(CompiledSpan(start, compiled, targets, alignment=obj.sections[section].get('align', 1)))
        return errors

    def check(self, obj, image=None):
        objects = [symbol for symbol in obj.symbols if symbol['type'] == script_sdk.STT_OBJECT
                   and 0 < symbol['section'] < len(obj.sections) and symbol['name'] in self.records]
        anchors = defaultdict(list)
        for symbol in objects:
            anchors[symbol['section']].append((symbol['value'], self.records[symbol['name']]))
        results = {}
        for symbol in objects:
            name = symbol['name']
            spans = [] if image is not None else None
            errors = self.record_errors(obj, symbol, self.records[name],
                                        obj.relocations.get(symbol['section'], ()), anchors, spans)
            results[name] = errors
            if spans is not None and not errors:
                for span in spans:
                    image.place(span, f'{obj.path.stem}:{name}')
        if image is not None:
            self.place_padding(obj, results, image)
        return results

    def place_padding(self, obj, results, image):
        """Place compiled padding after a verified metadata object."""
        sections = defaultdict(list)
        labels = defaultdict(set)
        for symbol in obj.symbols:
            if symbol['type'] != script_sdk.STT_SECTION:
                labels[symbol['section']].add(symbol['value'])
            if symbol['type'] == script_sdk.STT_OBJECT and symbol['size']:
                sections[symbol['section']].append(symbol)
        for index, symbols in sections.items():
            if not 0 < index < len(obj.sections):
                continue
            section = obj.sections[index]
            symbols.sort(key=lambda item: item['value'])
            for left, right in zip(symbols, symbols[1:] + [None]):
                if results.get(left['name']) != {}:
                    continue
                first = left['value'] + left['size']
                last = right['value'] if right is not None else len(section['data'])
                size = last - first
                alignment = section['align']
                if not 0 < size < alignment:
                    continue
                record = self.records[left['name']]
                start = record.address + record.size
                end = start + size
                next_record_matches = (right is not None and results.get(right['name']) == {}
                                       and end == self.records[right['name']].address)
                if not next_record_matches:
                    # Reordered objects and section ends can still supply the
                    # alignment fill before the next original object.
                    successor = bisect_right(self.record_starts, record.address)
                    if (size != -first % alignment or start % alignment != first % alignment
                            or successor == len(self.record_starts) or self.record_starts[successor] != end
                            or any(site in self.referenced for site in range(start, end))
                            or any(site in labels[index] for site in range(first, last))):
                        continue
                data = section['data'][first:last]
                if len(data) != size or any(data) or data != self.module.image[start:end]:
                    continue
                if any(first - 3 <= offset < last and kind for offset, kind, _ in obj.relocations.get(index, ())):
                    continue
                if any(site in self.relocation_sites for site in range(start - 3, end)):
                    continue
                image.place(CompiledSpan(start, data), f'{obj.path.stem}: padding after {left["name"]}')
