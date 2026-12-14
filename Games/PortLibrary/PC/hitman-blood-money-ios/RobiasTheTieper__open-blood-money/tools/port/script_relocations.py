"""Verify the operands of a script function whose unrelocated instructions match."""
from collections import defaultdict
import re
import struct

import script_explorer
import script_sdk
from script_image_match import CompiledSpan


# Width in bytes of a direct load from a literal pool, by MIPS opcode.
LOAD_WIDTH = {0x20: 1, 0x24: 1, 0x21: 2, 0x25: 2, 0x23: 4, 0x27: 4, 0x31: 4,
              0x37: 8, 0x35: 8, 0x1e: 16}


def resume_switch_dispatch(word, high, low, start, end):
    """Fingerprint the contiguous ee-gcc resume dispatch around a table address."""
    first = high - 24
    if low != high + 4 or first < start or low + 20 > end:
        return None
    words = tuple(word(site) for site in range(first, low + 20, 4))
    mask, index, bounds, outside, _, scale, base, address, add, load, jump, delay = words
    if (tuple(value >> 26 for value in (mask, index, bounds, outside, scale, base, address, add, load, jump))
            != (0x0c, 0x0c, 0x0b, 0x04, 0, 0x0f, 0x09, 0, 0x23, 0)):
        return None
    if (mask & 0xffff != 0x7fff or index & 0xffff != 0xffff or scale & 0x7ff != 2 << 6
            or add & 0x7ff != 0x21 or load & 0xffff or jump & 0x1fffff != 8 or delay):
        return None

    def rs(value):
        return value >> 21 & 31

    def rt(value):
        return value >> 16 & 31

    def rd(value):
        return value >> 11 & 31

    if (rt(mask) != rs(index) or rt(index) != rs(bounds) or rt(bounds) != rs(outside) or rt(outside)
            or rs(scale) or rt(index) != rt(scale) or rt(base) != rs(address) or rt(base) != rt(address)
            or {rs(add), rt(add)} != {rd(scale), rt(base)}
            or rd(add) != rs(load) or rt(load) != rs(jump)):
        return None
    # Keep the selector masks, bound and register flow. The table address and
    # the branch's exit can move.
    return tuple(value & 0xffff0000 if position in (3, 6, 7) else value
                 for position, value in enumerate(words)), bounds & 0xffff


class RelocationCheck:
    def __init__(self, obj, decompiler):
        self.obj = obj
        self.module = decompiler.module
        self.names = self.module.external_bases | decompiler.names.by_name
        self.original_kinds = decompiler.relocation_kinds
        self.original_functions = decompiler.explorer.functions
        self.relocations = {section: {offset: (kind, index) for offset, kind, index in entries if kind}
                            for section, entries in obj.relocations.items()}
        self.functions = {s['name']: s for s in obj.symbols if s['type'] == script_sdk.STT_FUNC
                          and 0 < s['section'] < len(obj.sections)}
        self.pool_anchors = defaultdict(set)

    def code_address(self, symbol, addend, function, entry):
        """An offset in this matching function, or another function's entry."""
        offset = (symbol['value'] + addend) & 0xffffffff
        if symbol['section'] == function['section'] and \
                function['value'] <= offset < function['value'] + function['size']:
            return entry + offset - function['value']
        for name, other in self.functions.items():
            if other['section'] == symbol['section'] and other['value'] == offset:
                return self.names.get(name)
        return None

    def table_error(self, section, offset, target, function, entry, spans=None, anchors=None):
        relocations = self.relocations.get(section['index'], {})
        image = self.module
        cursor = target
        targets = {}
        while cursor in image.pointers and entry <= image.pointers[cursor] < entry + function['size']:
            where = offset + cursor - target
            kind, index = relocations.get(where, (0, None))
            if kind != script_explorer.R_32 or not 0 <= where <= len(section['data']) - 4:
                return f'missing switch destination at table offset {cursor - target:#x}'
            addend, = struct.unpack_from('<I', section['data'], where)
            actual = self.code_address(self.obj.symbols[index], addend, function, entry)
            if actual != image.pointers[cursor]:
                return f'wrong switch destination at table offset {cursor - target:#x}'
            if spans is not None:
                targets[cursor - target] = actual
            cursor += 4
        if cursor == target:
            return 'unresolved pointer table'
        if spans is not None:
            width = cursor - target
            spans.append(CompiledSpan(target, section['data'][offset:offset + width], targets,
                                      alignment=section.get('align', 1)))
            anchors.append((section['index'], offset, target, width))

    def target_error(self, index, addend, target, instruction, function, entry, site, spans=None, anchors=None):
        symbol = self.obj.symbols[index]
        name = symbol['name']
        address = self.names.get(name)
        if address is None:
            data = re.fullmatch(r'(?:D|str)_([0-9a-f]+)', name)
            if data:
                address = int(data[1], 16)
        section = self.obj.sections[symbol['section']] if 0 < symbol['section'] < len(self.obj.sections) else None
        if section and section['flags'] & script_sdk.SHF_EXECINSTR:
            address = self.code_address(symbol, addend, function, entry)
            if address != target:
                return f'wrong or unresolved code target (expected {target:#x})'
            return None
        if address is not None:
            if (address + addend) & 0xffffffff != target:
                return f'wrong target {name}{addend:+#x} (expected {target:#x})'
            return None
        if instruction >> 26 in (2, 3):
            return f'unresolved jump target (expected {target:#x})'
        if not section or not section['name'].startswith('.rodata'):
            return f'unresolved target {name or symbol["section"]} (expected {target:#x})'
        offset = (symbol['value'] + addend) & 0xffffffff
        if not 0 <= offset < len(section['data']) or not 0 <= target < len(self.module.image):
            return 'literal or table outside its section'
        opcode = instruction >> 26
        width = LOAD_WIDTH.get(opcode)
        if width is None and opcode not in (0x09, 0x19):  # addiu, daddiu form an address
            return 'unresolved instruction referencing anonymous read-only data'
        # A table is identified by its pointers, before considering the load
        # width. The unrelocated bytes of a table are only ELF addends.
        if target in self.module.pointers:
            return self.table_error(section, offset, target, function, entry, spans, anchors)
        if width is None:
            literal = self.module.string_at(target)
            if literal is None:
                # An empty string is indistinguishable from padding by content.
                # Verify it as a string argument to a known engine import
                # (Silevelcontrol__Missionfailed $a0, Dialog__Startdialogex $a3/$t0),
                # as an address compared against a pointer with beq/bne/beql/bnel
                # immediately (or after one intervening load into another register),
                # or as a pointer stored with sw within the same basic block
                # before the address register is overwritten.
                empty_string_call_args = {
                    'Silevelcontrol__Missionfailed': (4,),
                    'Dialog__Startdialogex': (7, 8),
                }
                calls = self.original_functions.get(entry, {}).get('call_sites', {})
                reg = instruction >> 16 & 31
                prev_calls = calls.get(site - 4) or ()
                is_empty_call_arg = any(reg in empty_string_call_args.get(c, ()) for c in prev_calls)
                is_ptr_compare = False
                is_ptr_store = False
                indexed_end = 0
                if not is_empty_call_arg and site + 4 < entry + function['size']:
                    next_word = self.module.word(site + 4)
                    if (next_word >> 26 in (0x04, 0x05, 0x14, 0x15)
                            and reg in (next_word >> 21 & 31, next_word >> 16 & 31)):
                        is_ptr_compare = True
                    elif (next_word >> 26 == 0x23 and (next_word >> 16 & 31) != reg
                            and site + 8 < entry + function['size']):
                        branch_word = self.module.word(site + 8)
                        if (branch_word >> 26 in (0x04, 0x05, 0x14, 0x15)
                                and reg in (branch_word >> 21 & 31, branch_word >> 16 & 31)):
                            is_ptr_compare = True
                    if not is_ptr_compare:
                        scan_end = min(entry + function['size'], site + 80)
                        for scan in range(site + 4, scan_end, 4):
                            word = self.module.word(scan)
                            scan_op = word >> 26
                            if scan_op in LOAD_WIDTH and (word >> 21 & 31) == reg:
                                disp = (word & 0x7fff) - (word & 0x8000)
                                if disp >= 0:
                                    indexed_end = max(indexed_end, disp + LOAD_WIDTH[scan_op])
                                if (word >> 16 & 31) == reg:
                                    break
                                continue
                            if scan < site + 36 and scan_op == 0x2b and (word >> 16 & 31) == reg and (word >> 21 & 31) != reg:
                                is_ptr_store = True
                                break
                            if scan_op in (0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x14, 0x15, 0x16, 0x17):
                                if scan + 4 < min(entry + function['size'], site + 80):
                                    delay = self.module.word(scan + 4)
                                    delay_op = delay >> 26
                                    if delay_op in LOAD_WIDTH and (delay >> 21 & 31) == reg:
                                        disp = (delay & 0x7fff) - (delay & 0x8000)
                                        if disp >= 0:
                                            indexed_end = max(indexed_end, disp + LOAD_WIDTH[delay_op])
                                    elif scan + 4 < site + 36 and delay_op == 0x2b and (delay >> 16 & 31) == reg and (delay >> 21 & 31) != reg:
                                        is_ptr_store = True
                                break
                            if scan_op == 0x00:
                                funct = word & 0x3f
                                if funct == 0x09 and any(reg in empty_string_call_args.get(c, ()) for c in (calls.get(scan) or ())):
                                    is_empty_call_arg = True
                                    break
                                if funct in (0x08, 0x09) or (word >> 11 & 31) == reg:
                                    break
                            elif scan_op not in (0x28, 0x29, 0x2a, 0x2b, 0x2e, 0x38, 0x39, 0x3f):
                                if (word >> 16 & 31) == reg:
                                    break
                if indexed_end > 0:
                    width = indexed_end
                else:
                    if self.module.image[target] != 0 or not (is_empty_call_arg or is_ptr_compare or is_ptr_store):
                        return 'unresolved read-only address'
                    width = 1
            else:
                width = len(literal.encode('ascii')) + 1
        if offset + width > len(section['data']) or target + width > len(self.module.image):
            return 'literal extends past its section'
        if any(i in self.relocations.get(section['index'], {}) for i in range(offset - 3, offset + width)) or \
                any(i in self.module.pointers for i in range(target - 3, target + width)):
            return 'literal overlaps a relocated pointer'
        literal = section['data'][offset:offset + width]
        if literal != self.module.image[target:target + width]:
            return f'wrong literal contents at {target:#x}'
        if spans is not None:
            spans.append(CompiledSpan(target, literal, alignment=section.get('align', 1)))
            anchors.append((section['index'], offset, target, width))
        return None

    def differences(self, name, entry, spans=None):
        """Errors keyed by byte offset from entry. Only compare aligned, same-size bodies."""
        function = self.functions[name]
        section = function['section']
        relocations = self.relocations.get(section, {})
        errors = {}
        high = None
        targets = {}
        data_spans = [] if spans is not None else None
        anchors = [] if spans is not None else None
        for relative in range(0, function['size'], 4):
            offset = function['value'] + relative
            site = entry + relative
            kind, index = relocations.get(offset, (0, None))
            expected = self.original_kinds.get(site, 0)
            if kind != expected:
                errors[relative] = f'relocation kind {kind}, expected {expected}'
                continue
            if not kind:
                continue
            word, = struct.unpack_from('<I', self.obj.sections[section]['data'], offset)
            if kind == script_explorer.R_HI16:
                if high is not None:
                    errors[high[0]] = 'unpaired high half'
                high = (relative, index, word & 0xffff)
                continue
            if kind == script_explorer.R_LO16:
                target = self.module.addresses[site]
                if high is None or high[1] != index or self.module.high_parts[entry + high[0]] != target:
                    errors[relative] = 'low half has no matching high half'
                    high = None
                    continue
                lower = (word & 0x7fff) - (word & 0x8000)
                addend = (high[2] << 16) + lower
                if spans is not None:
                    targets[high[0]] = target
                high = None
            elif kind == script_explorer.R_26:
                target = self.module.calls[site]
                addend = (word & 0x03ffffff) << 2
            else:
                errors[relative] = f'unsupported instruction relocation {kind}'
                continue
            error = self.target_error(index, addend, target, word, function, entry, site, data_spans, anchors)
            if error:
                errors[relative] = error
            elif spans is not None:
                targets[relative] = target
        if high is not None:
            errors[high[0]] = 'unpaired high half'
        if spans is not None and not errors:
            start = function['value']
            spans.append(CompiledSpan(entry, self.obj.sections[section]['data'][start:start + function['size']], targets))
            spans.extend(data_spans)
            for section, offset, address, width in anchors:
                self.pool_anchors[section].add((offset, address, width))
        return errors

    def pool_references(self):
        """Find compiled addresses in the read-only pools, including unnamed targets."""
        references = {section: set() for section in self.pool_anchors}
        blocked = set()
        for symbol in self.obj.symbols:
            if symbol['section'] in references and symbol['type'] != script_sdk.STT_SECTION:
                references[symbol['section']].add(symbol['value'])
        for source, entries in self.relocations.items():
            pending = {}
            data = self.obj.sections[source]['data']
            for site, (kind, index) in entries.items():
                symbol = self.obj.symbols[index]
                section = symbol['section']
                if section not in references:
                    continue
                if kind == script_explorer.R_HI16:
                    pending.setdefault(index, []).append(struct.unpack_from('<H', data, site)[0])
                elif kind == script_explorer.R_LO16 and index in pending:
                    low, = struct.unpack_from('<h', data, site)
                    references[section].update((symbol['value'] + (high << 16) + low) & 0xffffffff
                                               for high in pending.pop(index))
                elif kind == script_explorer.R_32:
                    addend, = struct.unpack_from('<I', data, site)
                    references[section].add((symbol['value'] + addend) & 0xffffffff)
                else:
                    blocked.add(section)
            blocked.update(self.obj.symbols[index]['section'] for index in pending)
        return {section: sites for section, sites in references.items() if section not in blocked}

    def pool_padding(self, original_references, original_relocations):
        """Place compiler fill between verified pool objects or at the end of a pool."""
        if not self.pool_anchors:
            return
        for index, references in self.pool_references().items():
            section = self.obj.sections[index]
            alignment = section['align']
            anchors = defaultdict(set)
            for offset, address, width in self.pool_anchors[index]:
                anchors[offset].add((address, width))
            offsets = sorted(anchors)
            end = 0
            for left, right in zip(offsets, offsets[1:] + [None]):
                end = max(end, left + max(width for _, width in anchors[left]))
                following = right if right is not None else len(section['data'])
                size = following - end
                if not 0 < size < alignment:
                    continue
                if right is None and size != -end % alignment:
                    continue
                data = section['data'][end:following]
                if len(data) != size or any(data) or any(site in references for site in range(end, following)):
                    continue
                if any(site in self.relocations.get(index, {}) for site in range(end - 3, following)):
                    continue
                right_addresses = ({address for address, _ in anchors[right]}
                                   if right is not None else original_references)
                for address, width in anchors[left]:
                    start = address + width
                    stop = start + size
                    if left + width != end or stop not in right_addresses:
                        continue
                    # At a section boundary, the next referenced object can
                    # belong to another unit. Its address must satisfy the
                    # same alignment as the compiled section end.
                    if right is None and stop % alignment:
                        continue
                    if (any(site in original_references for site in range(start, stop))
                            or any(site in original_relocations for site in range(start - 3, stop))):
                        continue
                    if data == self.module.image[start:stop]:
                        yield CompiledSpan(start, data)

    def pool_spans(self, name, entry, end, float_constants):
        """Place read-only data emitted by a function whose code differs.

        Both bodies must reference the same contents as the same kind of literal.
        The reference's offsets place the contents even when the compiler pooled
        duplicates or the loads moved. A switch entry must resolve to its
        original destination. A displaced table address also needs a uniquely
        identified resume dispatch.
        """
        function = self.functions[name]
        section = function['section']
        code = self.obj.sections[section]['data']
        relocations = self.relocations.get(section, {})
        compiled = defaultdict(set)
        table_references = []
        high = None
        for site in range(function['value'], function['value'] + function['size'], 4):
            kind, index = relocations.get(site, (0, None))
            if kind == script_explorer.R_HI16:
                high = index, site, struct.unpack_from('<H', code, site)[0]
            if kind != script_explorer.R_LO16:
                continue
            pair, high = high, None
            if pair is None or pair[0] != index:
                continue
            symbol = self.obj.symbols[index]
            if not 0 < symbol['section'] < len(self.obj.sections):
                continue
            pool = self.obj.sections[symbol['section']]
            if not pool['name'].startswith('.rodata'):
                continue
            word, = struct.unpack_from('<I', code, site)
            low = (word & 0x7fff) - (word & 0x8000)
            offset = (symbol['value'] + (pair[2] << 16) + low) & 0xffffffff
            opcode = word >> 26
            if opcode == 0x31:  # lwc1
                stop = offset + 4
            elif opcode in (0x09, 0x19):  # addiu, daddiu
                yield from self.aligned_table(pool, offset, code, pair[1], site, function, entry, end)
                if self.local_table_entry(pool, offset, function, entry) is not None:
                    table_references.append((pool, offset, pair[1], site))
                stop = pool['data'].find(b'\0', offset, offset + 512) + 1
            else:
                continue
            if not offset < stop <= len(pool['data']):
                continue
            pointers = self.relocations.get(pool['index'], {})
            if not any(byte in pointers for byte in range(offset - 3, stop)):
                literal = pool['data'][offset:stop]
                compiled[opcode == 0x31, literal].add((pool['index'], offset))

        if len(table_references) == 1:
            pool, offset, high, low = table_references[0]
            yield from self.displaced_resume_table(pool, offset, code, high, low, function, entry, end)
        if not compiled:
            return
        seen = set()
        original_addresses = defaultdict(set)
        for site in range(entry, end, 4):
            address = self.module.addresses.get(site)
            if address is None or not 0 <= address < len(self.module.image):
                continue
            opcode = self.module.word(site) >> 26
            if opcode == 0x31 and address in float_constants and address + 4 <= len(self.module.image):
                value = bytes(self.module.image[address:address + 4])
            elif opcode in (0x09, 0x19):
                literal = self.module.string_at(address)
                if literal is None:
                    continue
                value = literal.encode('ascii') + b'\0'
            else:
                continue
            key = opcode == 0x31, value
            targets = compiled.get(key)
            if not targets:
                continue
            if any(byte in self.module.pointers for byte in range(address - 3, address + len(value))):
                continue
            if len(targets) == 1:
                original_addresses[key].add(address)
            if address not in seen:
                seen.add(address)
                index, offset = next(iter(targets))
                yield CompiledSpan(address, self.obj.sections[index]['data'][offset:offset + len(value)],
                                   alignment=self.obj.sections[index].get('align', 1))

        # A repeated literal still verifies its bytes. Its placement can
        # anchor alignment fill only when this function identifies both ends.
        for key, addresses in original_addresses.items():
            if len(addresses) == 1:
                index, offset = next(iter(compiled[key]))
                self.pool_anchors[index].add((offset, next(iter(addresses)), len(key[1])))

    def aligned_table(self, pool, offset, code, high, low, function, entry, end):
        shift = entry - function['value']
        if low + shift >= end:
            return
        target = self.module.addresses.get(low + shift)
        if target not in self.module.pointers or self.module.high_parts.get(high + shift) != target:
            return
        for site in (high, low):
            instruction, = struct.unpack_from('<I', code, site)
            if (instruction ^ self.module.word(site + shift)) & 0xffff0000:
                return
        relocations = self.relocations.get(pool['index'], {})
        for address in range(target, len(self.module.image), 4):
            expected = self.module.pointers.get(address)
            if expected is None or not entry <= expected < end:
                break
            where = offset + address - target
            kind, index = relocations.get(where, (0, None))
            if kind != script_explorer.R_32 or not 0 <= where <= len(pool['data']) - 4:
                break
            data = pool['data'][where:where + 4]
            addend, = struct.unpack('<I', data)
            actual = self.code_address(self.obj.symbols[index], addend, function, entry)
            if actual == expected:
                self.pool_anchors[pool['index']].add((where, address, len(data)))
                yield CompiledSpan(address, data, {0: actual}, alignment=pool.get('align', 1))

    def local_table_entry(self, pool, where, function, entry):
        """Read an ELF table entry that points inside the compiled function."""
        kind, index = self.relocations.get(pool['index'], {}).get(where, (0, None))
        if kind != script_explorer.R_32 or not 0 <= where <= len(pool['data']) - 4:
            return None
        data = pool['data'][where:where + 4]
        addend, = struct.unpack('<I', data)
        symbol = self.obj.symbols[index]
        destination = (symbol['value'] + addend) & 0xffffffff
        if (symbol['section'] != function['section']
                or not function['value'] <= destination < function['value'] + function['size']):
            return None
        return data, entry + destination - function['value']

    def displaced_resume_table(self, pool, offset, code, high, low, function, entry, end):
        """Place entries of a uniquely identified resume table whose dispatch moved."""
        code_offset = function['value']
        dispatch = resume_switch_dispatch(lambda site: struct.unpack_from('<I', code, site)[0],
                                          high, low, code_offset, code_offset + function['size'])
        if dispatch is None or not dispatch[1]:
            return
        original = self.module
        tables = []
        for site in range(entry, end, 4):
            target = original.addresses.get(site)
            if (original.word(site) >> 26 == 0x09 and target in original.pointers
                    and entry <= original.pointers[target] < end):
                tables.append((site, target))
        if len(tables) != 1:
            return
        original_low, target = tables[0]
        if (original_low == entry + low - code_offset or original.high_parts.get(original_low - 4) != target
                or resume_switch_dispatch(original.word, original_low - 4, original_low, entry, end) != dispatch):
            return
        count = dispatch[1]
        if offset + count * 4 > len(pool['data']) or target + count * 4 > len(original.image):
            return
        spans = []
        for index in range(count):
            where, address = offset + index * 4, target + index * 4
            expected = original.pointers.get(address, -1)
            compiled = self.local_table_entry(pool, where, function, entry)
            if not entry <= expected < end or compiled is None:
                return
            data, actual = compiled
            if actual == expected:
                spans.append(CompiledSpan(address, data, {0: actual}, alignment=pool.get('align', 1)))
        for span in spans:
            where = offset + span.address - target
            self.pool_anchors[pool['index']].add((where, span.address, len(span.data)))
            yield span
