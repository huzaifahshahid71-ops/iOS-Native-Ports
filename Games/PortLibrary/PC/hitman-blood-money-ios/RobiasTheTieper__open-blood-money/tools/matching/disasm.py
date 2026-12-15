import bisect
import re
import struct

import rabbitizer

REGISTER = re.compile(r"\$\w+")
SYMBOL_SECTIONS = (".text", ".vutext", ".data", ".rodata", ".sdata", ".sbss", ".bss", ".ctors", ".dtors")


def symbol_table(elf):
    sized = sorted((symbol for symbol in elf.symbols if symbol.size and symbol.value and symbol.name),
                   key=lambda symbol: symbol.value)
    exact = {}
    for symbol in elf.symbols:
        if symbol.value and symbol.name and not symbol.name.startswith("$"):
            exact.setdefault(symbol.value, symbol.name)
    sections = [(section.name, section.address, section.address + section.size)
                for section in elf.sections if section.address and section.name in SYMBOL_SECTIONS]
    return {"sized": sized, "starts": [symbol.value for symbol in sized], "exact": exact, "sections": sections}


def section_at(table, address):
    for name, start, end in table["sections"]:
        if start <= address < end:
            return name
    return None


def address_name(table, address):
    if address in table["exact"]:
        return table["exact"][address]
    index = bisect.bisect_right(table["starts"], address) - 1
    if index >= 0:
        symbol = table["sized"][index]
        if symbol.value <= address < symbol.value + symbol.size:
            return f"{symbol.name}+0x{address - symbol.value:x}"
    section = section_at(table, address)
    return f"{section or 'D'}_{address:08x}"


def decode(word, address):
    return rabbitizer.Instruction(word, vram=address, category=rabbitizer.InstrCategory.R5900)


def words(code):
    return [struct.unpack_from("<I", code, offset)[0] for offset in range(0, len(code) - len(code) % 4, 4)]


def address_pairs(instructions, table):
    pending = {}
    overrides = {}
    for index, instruction in enumerate(instructions):
        if instruction.canBeHi():
            pending[instruction.rt] = index
            continue
        if instruction.canBeLo() and instruction.rs in pending and instruction.getOpcodeName() != "ori":
            high_index = pending[instruction.rs]
            high = instructions[high_index].getProcessedImmediate()
            address = ((high << 16) + instruction.getProcessedImmediate()) & 0xFFFFFFFF
            if section_at(table, address):
                name = address_name(table, address)
                overrides[high_index] = f"%hi({name})"
                overrides[index] = f"%lo({name})"
        if instruction.modifiesRt():
            pending.pop(instruction.rt, None)
        if instruction.modifiesRd():
            pending.pop(instruction.rd, None)
    return overrides


def relocation_overrides(relocations):
    overrides = {}
    for relocation in relocations:
        name = relocation["symbol"]
        index = relocation["offset"] // 4
        if relocation["type"] == 4:
            overrides[index] = name
        elif relocation["type"] == 5:
            overrides[index] = f"%hi({name})"
        elif relocation["type"] == 6:
            overrides[index] = f"%lo({name})"
    return overrides


def render(code, address, table, relocations=None):
    instructions = [decode(word, address + 4 * index) for index, word in enumerate(words(code))]
    overrides = relocation_overrides(relocations) if relocations is not None else address_pairs(instructions, table)
    lines = []
    for index, instruction in enumerate(instructions):
        override = overrides.get(index)
        if override is None and instruction.isBranch():
            override = f".L{4 * index + instruction.getBranchOffsetGeneric():03x}"
        if override is None and instruction.isJumpWithAddress() and relocations is None:
            override = address_name(table, instruction.getInstrIndexAsVram())
        text = instruction.disassemble(immOverride=override) if override else instruction.disassemble()
        text = " ".join(text.split())
        lines.append({"offset": 4 * index, "word": instruction.getRaw(), "mnemonic": text.split(" ")[0],
                      "text": text})
    return lines


def classify(reference_line, candidate_line):
    if reference_line["text"] == candidate_line["text"]:
        return " "
    if reference_line["mnemonic"] != candidate_line["mnemonic"]:
        return "|"
    if REGISTER.sub("$", reference_line["text"]) == REGISTER.sub("$", candidate_line["text"]):
        return "r"
    return "i"
