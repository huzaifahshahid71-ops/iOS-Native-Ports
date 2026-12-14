"""Fixed-address hybrid code construction; unknown instructions remain opcodes."""

from dataclasses import dataclass
import hashlib
from pathlib import Path
import struct


@dataclass(frozen=True)
class Replacement:
    name: str
    offset: int
    original: bytes
    compiled: bytes


def text_section(elf):
    sections = [s for s in elf.sections if s.name == ".text"]
    if len(sections) != 1 or sections[0].kind != 1 or not sections[0].flags & 4:
        raise ValueError("Expected exactly one executable .text section")
    return sections[0]


def plan_replacements(reference, candidate, names):
    if reference.kind != 2 or candidate.kind != 1:
        raise ValueError("Hybrid input must be a reference executable and compiled object")
    if not names or len(names) != len(set(names)):
        raise ValueError("Replacement symbols must be nonempty and unique")
    extra = {s.name for s in candidate.symbols
             if s.kind == 2 and 0 < s.section < len(candidate.sections)} - set(names)
    if extra:
        raise ValueError("Object defines unlisted functions; configure them explicitly: "
                         + ", ".join(sorted(extra)))
    section = text_section(reference)
    original_text = reference.slice(section.offset, section.size)
    replacements = []
    for name in names:
        original_symbol, original, original_relocs = reference.function(name)
        _, compiled, compiled_relocs = candidate.function(name)
        if reference.sections[original_symbol.section] != section:
            raise ValueError(f"{name}: replacement is outside .text")
        if original_relocs or compiled_relocs:
            raise ValueError(f"{name}: unresolved relocations require a future linker stage")
        if len(original) != len(compiled):
            raise ValueError(f"{name}: size changed from {len(original)} to {len(compiled)} bytes")
        offset = original_symbol.value - section.address
        if offset % 4 or len(original) % 4:
            raise ValueError(f"{name}: replacement is not instruction-aligned")
        replacements.append(Replacement(name, offset, original, compiled))
    replacements.sort(key=lambda item: item.offset)
    cursor = 0
    for item in replacements:
        if item.offset < cursor:
            raise ValueError("Replacement function ranges overlap")
        cursor = item.offset + len(item.original)
    planned = bytearray(original_text)
    for item in replacements:
        planned[item.offset:item.offset + len(item.compiled)] = item.compiled
    return original_text, bytes(planned), replacements


def emit_assembly(original_text, replacements, root, directory):
    """Emit real assembler input: original .word encodings plus compiled .incbin.

    Original branch/jump operands remain valid because every range keeps its
    original virtual address. This is intentionally not an independent relink.
    """
    root, directory = Path(root), Path(directory)
    blobs = directory / "compiled"
    blobs.mkdir(parents=True, exist_ok=True)
    assembly = directory / "hybrid_text.s"
    with assembly.open("w") as stream:
        stream.write('# Generated fallback assembly; original instruction encodings.\n'
                     '.section .openblood_text,"ax",@progbits\n'
                     '.set noreorder\n.set noat\n.balign 4\n'
                     '.global openblood_text\n.type openblood_text,@object\n'
                     'openblood_text:\n')

        def words(begin, end):
            if (end - begin) % 4:
                raise ValueError("Original .text range is not word-aligned")
            if begin != end:
                stream.write(f"# Original .text + 0x{begin:x} through 0x{end:x}\n")
            for position in range(begin, end, 32):
                data = original_text[position:min(position + 32, end)]
                values = struct.unpack(f"<{len(data) // 4}I", data)
                stream.write(".word " + ", ".join(f"0x{x:08x}" for x in values) + "\n")

        cursor = 0
        for index, item in enumerate(replacements):
            words(cursor, item.offset)
            blob = blobs / f"{index:04}.bin"
            blob.write_bytes(item.compiled)
            relative = blob.relative_to(root).as_posix()
            stream.write(f"# Compiled C++: {item.name}; .text + 0x{item.offset:x}\n")
            stream.write(f'.incbin "{relative}"\n')
            cursor = item.offset + len(item.original)
        words(cursor, len(original_text))
        stream.write('.size openblood_text, .-openblood_text\n')
    return assembly


def assembled_text(elf, expected):
    found = [s for s in elf.symbols if s.name == "openblood_text"]
    if len(found) != 1 or found[0].size != len(expected):
        raise ValueError("Assembler output has the wrong text size or marker")
    symbol = found[0]
    if elf.kind != 1 or not 0 < symbol.section < len(elf.sections):
        raise ValueError("Assembler output must contain a defined object marker")
    section = elf.sections[symbol.section]
    if (section.name != ".openblood_text" or section.kind != 1
            or not section.flags & 4 or symbol.value + symbol.size > section.size):
        raise ValueError("Assembler output has an unexpected section layout")
    if any(s.kind in (4, 9) and s.info == symbol.section and s.size for s in elf.sections):
        raise ValueError("Fallback assembly unexpectedly contains relocations")
    # EE binutils can prefix the section with padding before the named object.
    # Use the actual marker range, then verify every extracted byte below.
    data = elf.slice(section.offset + symbol.value, symbol.size)
    if data != expected:
        raise ValueError("Assembler output differs from the planned C++/assembly composition")
    return data


def rebuild_executable(template, original_text, new_text):
    section = text_section(template)
    if template.kind != 2 or template.slice(section.offset, section.size) != original_text:
        raise ValueError("Executable template does not contain the reference .text")
    if len(new_text) != section.size:
        raise ValueError("Rebuilt .text size changed")
    result = bytearray(template.data)
    result[section.offset:section.offset + section.size] = new_text
    return bytes(result)


def provenance(replacements):
    return [{"symbol": item.name, "text_offset": item.offset,
             "size": len(item.compiled), "exact": item.original == item.compiled,
             "original_sha256": hashlib.sha256(item.original).hexdigest(),
             "compiled_sha256": hashlib.sha256(item.compiled).hexdigest()}
            for item in replacements]

