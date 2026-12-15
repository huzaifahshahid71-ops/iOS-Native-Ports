"""Place compiled script bytes in the shipped module's linker layout."""

from bisect import bisect_left
from dataclasses import dataclass, field
from itertools import groupby
import struct

import script_explorer as fmt
import script_sdk


@dataclass(frozen=True)
class CompiledSpan:
    address: int
    data: bytes
    # Resolved relocation targets, keyed by byte offset within the span.
    targets: dict[int, int] = field(default_factory=dict)
    # Alignment of the compiled ELF section supplying this span.
    alignment: int = 1


def framing(module):
    """Serialize the reference linker layout independently of the image payload."""
    header = struct.pack('<4I', module.scripts_offset, module.code_size, module.gp_start, module.alignment)
    trailer = bytearray(struct.pack('<I', len(module.symbol_offsets)))
    trailer += struct.pack(f'<{len(module.symbol_offsets)}I', *module.symbol_offsets)
    trailer += struct.pack('<I', len(module.import_layout))
    for index, length, name in module.import_layout:
        trailer += struct.pack('<2I', index, length)
        trailer += name.encode('ascii').ljust(length, b'\0')
    trailer += struct.pack('<I', len(module.relocations))
    for relocation in module.relocations:
        trailer += struct.pack('<3I', *relocation)
    return header, bytes(trailer)


class ImageMatch:
    def __init__(self, module, reference):
        self.module = module
        self.reference = reference
        self.original = memoryview(reference)[fmt.HEADER_SIZE:fmt.HEADER_SIZE + module.code_size]
        self.image = bytearray(module.code_size)
        self.covered = bytearray(module.code_size)
        self.relocations = {address: (index, kind) for index, address, kind in module.relocations if kind}
        self.sites = sorted(self.relocations)
        self.references = set(module.addresses.values()) | set(module.pointers.values())
        self.header, self.trailer = framing(module)
        self.layout_matches = (self.header == reference[:fmt.HEADER_SIZE] and
                               self.trailer == reference[fmt.HEADER_SIZE + module.code_size:])
        self.start_alignments = {}
        self.end_alignments = {}
        self.errors = []

    def encode(self, span):
        """Re-encode verified targets as addends against the original symbol indices."""
        start, end = span.address, span.address + len(span.data)
        if not 0 <= start <= end <= len(self.image):
            raise ValueError('span extends outside the image')
        sites = self.sites[bisect_left(self.sites, start - 3):bisect_left(self.sites, end)]
        if any(site < start or site + 4 > end for site in sites):
            raise ValueError('span cuts through a relocation')
        if set(span.targets) != {site - start for site in sites}:
            raise ValueError('compiled targets do not cover the original relocation sites')
        data = bytearray(span.data)
        for site in sites:
            offset = site - start
            index, kind = self.relocations[site]
            target = span.targets[offset]
            base = self.module.symbols[index]
            addend = (target - base) & 0xffffffff
            if kind == fmt.R_32:
                struct.pack_into('<I', data, offset, addend)
            elif kind == fmt.R_26:
                if target != base:
                    raise ValueError(f'jump at {site:#x} requires a different symbol')
                word, = struct.unpack_from('<I', data, offset)
                struct.pack_into('<I', data, offset, word & 0xfc000000)
            elif kind in (fmt.R_HI16, fmt.R_LO16):
                part = addend >> 16 if kind == fmt.R_HI16 else addend & 0xffff
                struct.pack_into('<H', data, offset, part)
            else:
                raise ValueError(f'unsupported relocation type {kind} at {site:#x}')
        return data

    def place(self, span, owner):
        start = span.address
        try:
            data = self.encode(span)
        except ValueError as error:
            self.errors.append({'source': owner, 'address': start, 'reason': str(error)})
            return
        end = start + len(data)
        original = self.original[start:end]
        if original != data:
            first = next(i for i, (a, b) in enumerate(zip(original, data)) if a != b)
            self.errors.append({'source': owner, 'address': start + first,
                                'reason': f'compiled byte {data[first]:#04x}, expected {original[first]:#04x}'})
            return
        self.image[start:end] = data
        self.covered[start:end] = b'\1' * len(data)
        if span.alignment > 1:
            self.start_alignments[start] = max(self.start_alignments.get(start, 1), span.alignment)
            self.end_alignments[end] = max(self.end_alignments.get(end, 1), span.alignment)

    def place_alignment_fill(self, ranges):
        """Place zero linker alignment fill strictly between verified data spans."""
        for gap in self.coverage(ranges)['uncovered']:
            start = gap['address']
            size = gap['size']
            stop = start + size
            if start <= 0 or not self.covered[start - 1]:
                continue
            if stop < len(self.image) and not self.covered[stop]:
                continue
            limit = max(
                self.start_alignments.get(stop, 1),
                self.end_alignments.get(start, 1),
                self.module.alignment if stop == len(self.image) else 1,
            )
            if not any(align <= limit and stop % align == 0 and size == (-start) % align
                       for align in (2, 4, 8, 16)):
                continue
            if (any(site in self.references for site in range(start, stop))
                    or any(site in self.relocations for site in range(start - 3, stop))):
                continue
            if any(self.original[start:stop]):
                continue
            self.place(CompiledSpan(start, bytes(size)), 'linker alignment fill')

    def coverage(self, ranges):
        gaps = []
        checked = total = 0
        for start, end in ranges:
            total += end - start
            address = start
            for covered, group in groupby(self.covered[start:end]):
                size = sum(1 for _ in group)
                if covered:
                    checked += size
                else:
                    gaps.append({'address': address, 'size': size})
                address += size
        return {'matched': checked, 'size': total, 'uncovered': gaps}

    def place_saved_storage(self, obj, storage):
        for symbol in obj.symbols:
            name = symbol['name']
            index = symbol['section']
            if name not in storage or not 0 < index < len(obj.sections):
                continue
            section = obj.sections[index]
            start, size = symbol['value'], symbol['size']
            end = start + size
            address, expected_size = storage[name]
            owner = f'{obj.path.stem}:{name}'
            if (symbol['type'] != script_sdk.STT_OBJECT or size != expected_size or
                    not section['flags'] & script_sdk.SHF_ALLOC or not 0 <= start < end <= section['size']):
                self.errors.append({'source': owner, 'address': address,
                                    'reason': f'expected an allocated {expected_size}-byte saved object'})
                continue
            if any(start - 3 <= offset < end and kind for offset, kind, _ in obj.relocations.get(index, ())):
                self.errors.append({'source': owner, 'address': address,
                                    'reason': 'saved object initializer has a relocation'})
                continue
            data = bytes(size) if section['type'] == script_sdk.SHT_NOBITS else section['data'][start:end]
            if len(data) != size:
                self.errors.append({'source': owner, 'address': address,
                                    'reason': 'saved object initializer is truncated'})
                continue
            self.place(CompiledSpan(address, data, alignment=section.get('align', 1)), owner)

    def rebuild(self):
        if self.errors or not self.layout_matches or not all(self.covered):
            return None
        assembled = self.header + self.image + self.trailer
        return assembled if assembled == self.reference else None
