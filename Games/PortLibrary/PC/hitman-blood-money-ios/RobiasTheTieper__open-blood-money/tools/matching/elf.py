"""Small, dependency-free ELF32/MIPS reader for strict function comparisons.

Only little-endian ELF32 relocatable objects and executables are supported.
Relocations are detected, never silently masked or treated as matching bytes.
"""

from dataclasses import dataclass
from pathlib import Path
import struct


@dataclass(frozen=True)
class Section:
    name: str
    kind: int
    flags: int
    address: int
    offset: int
    size: int
    link: int
    info: int
    alignment: int
    entry_size: int


@dataclass(frozen=True)
class Symbol:
    name: str
    value: int
    size: int
    kind: int
    section: int
    binding: int = 1


class ELF:
    def __init__(self, path):
        self.path = Path(path)
        self.data = self.path.read_bytes()
        if len(self.data) < 52 or self.data[:7] != b"\x7fELF\x01\x01\x01":
            raise ValueError(f"{path}: expected little-endian ELF32")
        header = struct.unpack_from("<16sHHIIIIIHHHHHH", self.data)
        self.kind, machine, version = header[1:4]
        self.entry = header[4]
        self.flags = header[7]
        if machine != 8 or self.kind not in (1, 2) or version != 1:
            raise ValueError(f"{path}: expected a MIPS object or executable")
        shoff, shentsize, shnum, shstrndx = header[6], *header[11:14]
        if shentsize != 40 or not shnum or shstrndx >= shnum:
            raise ValueError(f"{path}: unsupported section table")
        self.slice(shoff, shnum * shentsize)
        raw = [struct.unpack_from("<10I", self.data, shoff + i * 40)
               for i in range(shnum)]
        names = self.slice(raw[shstrndx][4], raw[shstrndx][5])
        self.sections = [Section(self.string(names, row[0]), *row[1:])
                         for row in raw]
        self.symbols = []
        for section in self.sections:
            if section.kind != 8:  # SHT_NOBITS has no file contents.
                self.slice(section.offset, section.size)
            if section.kind != 2:
                continue
            if section.entry_size != 16 or section.size % 16:
                raise ValueError("Malformed symbol table")
            if section.link >= len(self.sections):
                raise ValueError("Invalid symbol string table")
            string_section = self.sections[section.link]
            strings = self.slice(string_section.offset, string_section.size)
            for offset in range(section.offset, section.offset + section.size, 16):
                name, value, size, info, _, index = struct.unpack_from(
                    "<IIIBBH", self.data, offset)
                self.symbols.append(Symbol(self.string(strings, name), value,
                                           size, info & 15, index, info >> 4))

    def slice(self, offset, size):
        if offset < 0 or size < 0 or offset + size > len(self.data):
            raise ValueError(f"{self.path}: truncated or invalid ELF range")
        return self.data[offset:offset + size]

    @staticmethod
    def string(data, offset):
        if not 0 <= offset < len(data):
            raise ValueError("Invalid ELF string offset")
        end = data.find(b"\0", offset)
        if end < 0:
            raise ValueError("Unterminated ELF string")
        return data[offset:end].decode("utf-8", "replace")

    def symbol_entry(self, table_index, symbol_index):
        section = self.sections[table_index]
        if section.kind != 2 or section.entry_size != 16:
            raise ValueError("Invalid symbol table for relocation")
        offset = section.offset + symbol_index * 16
        if offset + 16 > section.offset + section.size:
            raise ValueError("Relocation symbol index out of range")
        name, value, size, info, _, index = struct.unpack_from("<IIIBBH", self.data, offset)
        strings = self.sections[section.link]
        return Symbol(self.string(self.slice(strings.offset, strings.size), name),
                      value, size, info & 15, index, info >> 4)

    def function(self, name):
        found = [s for s in self.symbols if s.name == name and s.kind == 2
                 and 0 < s.section < len(self.sections)]
        if len(found) != 1:
            raise ValueError(f"{name}: expected one defined function, got {len(found)}")
        symbol = found[0]
        section = self.sections[symbol.section]
        relative = symbol.value - (section.address if self.kind == 2 else 0)
        if not section.flags & 4 or section.kind == 8 or symbol.size <= 0:
            raise ValueError(f"{name}: not a nonempty code symbol")
        if relative < 0 or relative + symbol.size > section.size:
            raise ValueError(f"{name}: function extends beyond its section")
        relocations = []
        for rel in self.sections:
            if rel.kind not in (4, 9) or rel.info != symbol.section:
                continue
            width = 12 if rel.kind == 4 else 8
            if rel.entry_size != width or rel.size % width:
                raise ValueError("Malformed relocation table")
            for pos in range(rel.offset, rel.offset + rel.size, width):
                address, info = struct.unpack_from("<II", self.data, pos)
                if self.kind == 2:
                    address -= section.address
                if relative <= address < relative + symbol.size:
                    target = self.symbol_entry(rel.link, info >> 8)
                    symbol_name = target.name
                    if not symbol_name and 0 < target.section < len(self.sections):
                        symbol_name = self.sections[target.section].name
                    relocations.append({"offset": address - relative,
                                        "type": info & 255, "symbol_index": info >> 8,
                                        "symbol": symbol_name, "symbol_value": target.value,
                                        "symbol_section": target.section,
                                        "section_symbol": not target.name})
        return symbol, self.slice(section.offset + relative, symbol.size), relocations


def compare_functions(reference, candidate, name):
    ref_symbol, expected, ref_relocs = reference.function(name)
    symbol, actual, relocations = candidate.function(name)
    if ref_relocs or relocations:
        status = "unresolved_relocations"
    else:
        status = "exact" if actual == expected else "different"
    return {
        "symbol": name, "status": status,
        "reference_address": f"0x{ref_symbol.value:08x}",
        "reference_size": len(expected), "candidate_size": symbol.size,
        "first_difference": next((i for i in range(max(len(expected), len(actual)))
                                  if expected[i:i+1] != actual[i:i+1]), None),
        "reference_hex": expected.hex(), "candidate_hex": actual.hex(),
        "reference_relocations": ref_relocs, "candidate_relocations": relocations,
    }

