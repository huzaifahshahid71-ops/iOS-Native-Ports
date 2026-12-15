"""Strict composition of independently compiled INCLUDE_ASM translation units."""

from bisect import bisect_right
from collections import defaultdict
import hashlib
from itertools import product
import json
from pathlib import Path, PurePosixPath
import re
import struct
from collections import Counter

from matching.elf import Symbol
from matching.hybrid import Replacement, text_section


SHN_ABS = 0xFFF1
STB_WEAK = 2
TYPED_BUFFER_SOURCE = "src/engine/system/sysinput.cpp"


def _symbols_named(reference, name):
    index = getattr(reference, "symbols_by_name", None)
    if index is None or index[0] is not reference.symbols:
        table = defaultdict(list)
        for symbol in reference.symbols:
            table[symbol.name].append(symbol)
        index = (reference.symbols, table)
        reference.symbols_by_name = index
    return index[1].get(name, ())


def _anonymous_namespace_key(name):
    """The function part of a mangled name that lives in an anonymous namespace.

    GCC builds that component from the input path, so the reference names it after
    IOI's `Z:/code/...` file and this build names it after `src/...`. Everything
    after the path is the ordinary `<len><name>E<params>` encoding, which is what
    identifies the function.
    """
    if "_GLOBAL__N_" not in name:
        return None
    key = None
    index = 0
    while index < len(name):
        if name[index].isdigit():
            end = index
            while end < len(name) and name[end].isdigit():
                end += 1
            length = int(name[index:end])
            if length and end + length < len(name) and name[end + length] == "E":
                key = name[index:]
        index += 1
    return key

def _anonymous_reference_values(reference, key):
    values = set()
    for symbol in reference.symbols:
        if symbol.kind != 2 or not (0 < symbol.section < len(reference.sections)):
            continue
        if _anonymous_namespace_key(symbol.name) == key:
            values.add(symbol.value)
    return values

def _reference_values(reference, name):
    values = {symbol.value for symbol in _symbols_named(reference, name)
              if symbol.name == name and ((0 < symbol.section < len(reference.sections)
              and (symbol.kind in (1, 2)
                   or (symbol.kind == 0 and not reference.sections[symbol.section].flags & 4)))
                  or (symbol.section == SHN_ABS and symbol.kind in (0, 1)))}
    if values:
        return values
    key = _anonymous_namespace_key(name)
    if key is not None:
        anonymous = _anonymous_reference_values(reference, key)
        if anonymous:
            return anonymous
    return _reference_untyped_code_values(reference, name)


def _reference_untyped_code_values(reference, name):
    """VU microcode program labels, which the reference records as STT_NOTYPE.

    Only .vutext is consulted: it holds labelled microcode blobs rather than
    functions, so its entry points carry no type. Untyped symbols elsewhere in
    executable sections stay rejected.
    """
    return {symbol.value for symbol in _symbols_named(reference, name)
            if symbol.name == name and 0 < symbol.section < len(reference.sections)
            and symbol.kind == 0
            and reference.sections[symbol.section].flags & 4
            and reference.sections[symbol.section].name == ".vutext"}


def _reference_address(reference, name):
    values = _reference_values(reference, name)
    if len(values) != 1:
        raise ValueError(f"{name}: relocation target is not one defined reference symbol")
    return values.pop()


def _patched_word(kind, target, word):
    if kind == 4:
        return (word & 0xFC000000) | (((target + ((word & 0x03FFFFFF) << 2)) >> 2) & 0x03FFFFFF)
    if kind == 5:
        return (word & 0xFFFF0000) | (((target + ((word & 0xFFFF) << 16) + 0x8000) >> 16) & 0xFFFF)
    if kind == 6:
        return (word & 0xFFFF0000) | ((target + _signed16(word & 0xFFFF)) & 0xFFFF)
    if kind == 2:
        return (target + word) & 0xFFFFFFFF
    return None


def _disambiguated_address(reference, relocation, word, reference_code):
    values = _reference_values(reference, relocation["symbol"])
    if len(values) <= 1 or reference_code is None or relocation["offset"] + 4 > len(reference_code):
        return _reference_address(reference, relocation["symbol"])
    expected = struct.unpack_from("<I", reference_code, relocation["offset"])[0]
    agreeing = sorted(value for value in values if _patched_word(relocation["type"], value, word) == expected)
    return agreeing[0] if agreeing else min(values)


_STRUCTOR_VARIANT = re.compile(r"(C[123]|D[012])(?=E)")


_TCF_TRAMPOLINE = re.compile(r"^__tcf_(\d+)$")

def _reference_function_bytes(reference, address, size):
    for section in reference.sections:
        if section.flags & 4 and section.kind != 8 and section.address <= address < section.address + section.size:
            offset = section.offset + (address - section.address)
            return reference.slice(offset, size)
    return None

def _reference_relocations(reference, address, size):
    targets = {}
    for index, section in enumerate(reference.sections):
        if section.flags & 4 or section.kind == 8:
            continue
        if not section.address <= address < section.address + section.size:
            continue
        for rel in reference.sections:
            if rel.kind not in (4, 9) or rel.info != index:
                continue
            width = 12 if rel.kind == 4 else 8
            if rel.entry_size != width or rel.size % width:
                continue
            for pos in range(rel.offset, rel.offset + rel.size, width):
                entry, info = struct.unpack_from("<II", reference.data, pos)
                if not section.address <= entry < section.address + section.size:
                    continue
                relative = entry - section.address
                if not 0 <= relative < size:
                    continue
                target = reference.symbol_entry(rel.link, info >> 8)
                targets[relative] = target.name or reference.sections[target.section].name
    return targets

def _local_target_name(candidate, relocation, code):
    """Name of the symbol a section-relative relocation in the candidate resolves to."""
    section = relocation["symbol_section"]
    addend = struct.unpack_from("<I", code, relocation["offset"])[0] & 0xFFFF
    names = {symbol.name for symbol in candidate.symbols
             if symbol.name and symbol.section == section and symbol.value == addend}
    return names

def _reference_target_name(reference, original, offset):
    """Name of the symbol the reference's lui/addiu pair at offset resolves to."""
    high = None
    for back in range(offset - 4, offset - 16, -4):
        if back < 0:
            break
        word, = struct.unpack_from("<I", original, back)
        if word >> 26 == 0x0F:
            high = word & 0xFFFF
            break
    if high is None:
        return set()
    low = struct.unpack_from("<I", original, offset)[0] & 0xFFFF
    address = ((high << 16) + (low - 0x10000 if low >= 0x8000 else low)) & 0xFFFFFFFF
    return {symbol.name for symbol in reference.symbols
            if symbol.name and symbol.section and symbol.value == address}

def _trampoline_matches(reference, candidate, name, row):
    """Compare a candidate trampoline to the reference row, ignoring relocated words."""
    symbol, code, relocations = candidate.function(name)
    if symbol.size != row["size"] or len(code) != row["size"]:
        return False
    original = _reference_function_bytes(reference, row["address"], row["size"])
    if original is None or len(original) != len(code):
        return False
    relocated = {relocation["offset"] for relocation in relocations}
    for offset in range(0, len(code), 4):
        if offset in relocated:
            continue
        if code[offset:offset + 4] != original[offset:offset + 4]:
            return False
    expected = _reference_relocations(reference, row["address"], row["size"])
    actual = {relocation["offset"]: (relocation["symbol"] or "") for relocation in relocations}
    for offset, target in expected.items():
        if offset in actual and target and actual[offset] and target != actual[offset]:
            return False
    for relocation in relocations:
        if not (relocation["symbol"] or "").startswith("."):
            continue
        local = _local_target_name(candidate, relocation, code)
        original_names = _reference_target_name(reference, original, relocation["offset"])
        if local and original_names and not (local & original_names):
            return False
    return True

def _tcf_row(rows, symbol):
    for row in rows:
        if row["symbol"] == symbol:
            return row
    return None

def _tcf_aliases(rows, functions, reference_names, reference=None, candidate=None):
    """Pair the reference's __tcf rows with the trampolines this source emits.

    GCC numbers function-local-static destructor trampolines per translation unit,
    and the original TU expanded a different number of discarded destructible
    statics than the reconstructed source. The number carries no information, so a
    row may take a spare trampoline of the same size. Several rows and several
    spares are disambiguated by comparing the emitted body to the row's reference
    bytes outside relocated words; a pairing that is still ambiguous is left out,
    and the row then reports different instead of placing the wrong trampoline.

    A row that still carries its own assembly fallback is never a candidate: it already
    has an implementation, so giving it an emitted trampoline as well would place two
    bodies at one address.
    """
    listed = {row["symbol"] for row in rows}
    pending = [row for row in rows if _TCF_TRAMPOLINE.match(row["symbol"])
               and row["symbol"] not in functions and row.get("id") not in functions]
    spare = [name for name in functions
             if _TCF_TRAMPOLINE.match(name)
             and (name not in listed or (reference is not None and candidate is not None
                                         and not _trampoline_matches(reference, candidate, name,
                                                                     _tcf_row(rows, name))))]
    aliases = {}
    claimed = set()
    for row in sorted(pending, key=lambda item: item["address"]):
        candidates = [name for name in sorted(spare)
                      if name not in claimed and functions[name][0].size == row["size"]]
        if len(candidates) == 1:
            aliases[row["symbol"]] = candidates[0]
            claimed.add(candidates[0])
            continue
        if not candidates or reference is None or candidate is None:
            continue
        matched = [name for name in candidates if _trampoline_matches(reference, candidate, name, row)]
        if len(matched) == 1:
            aliases[row["symbol"]] = matched[0]
            claimed.add(matched[0])
    if reference is None or candidate is None:
        return aliases
    named = [row for row in rows if _TCF_TRAMPOLINE.match(row["symbol"])
             and row["symbol"] in functions and row.get("id") not in functions]
    for row in sorted(named, key=lambda item: item["address"]):
        if _trampoline_matches(reference, candidate, row["symbol"], row):
            continue
        candidates = [name for name in sorted(functions)
                      if _TCF_TRAMPOLINE.match(name) and name != row["symbol"]
                      and name not in claimed and functions[name][0].size == row["size"]]
        matched = [name for name in candidates if _trampoline_matches(reference, candidate, name, row)]
        if len(matched) == 1:
            aliases[row["symbol"]] = matched[0]
            claimed.add(matched[0])
    for _ in range(len(pending)):
        progressed = False
        for row in sorted(pending, key=lambda item: item["address"]):
            if row["symbol"] in aliases:
                continue
            candidates = [name for name in sorted(spare)
                          if name not in claimed and functions[name][0].size == row["size"]]
            if len(candidates) == 1:
                aliases[row["symbol"]] = candidates[0]
                claimed.add(candidates[0])
                progressed = True
        if not progressed:
            break
    return aliases

def _anonymous_aliases(rows, functions, reference_names):
    """Map a reference anonymous-namespace symbol to the one this build emits.

    The namespace component is derived from the input path, so the reference calls
    the function after IOI's file and this build after `src/...`. The rest of the
    mangled name identifies the function, and a unit cannot hold two functions with
    the same key.
    """
    spares = defaultdict(list)
    for name in functions:
        key = _anonymous_namespace_key(name)
        if key is not None:
            spares[key].append(name)
    aliases = {}
    for row in rows:
        name = row["symbol"]
        if name in functions or name not in reference_names:
            continue
        key = _anonymous_namespace_key(name)
        if key is None:
            continue
        candidates = [spare for spare in spares.get(key, ()) if spare not in aliases.values()]
        if len(candidates) == 1:
            aliases[name] = candidates[0]
    return aliases

def _discarded_structor_variant(name, used, reference_names):
    """GCC emits every constructor/destructor variant; the original link kept only the referenced ones."""
    if name in reference_names:
        return False
    for match in _STRUCTOR_VARIANT.finditer(name):
        kind = match.group(1)[0]
        for variant in (("C1", "C2", "C3") if kind == "C" else ("D0", "D1", "D2")):
            sibling = name[:match.start()] + variant + name[match.end():]
            if sibling != name and sibling in used:
                return True
    return False


def _discarded_initializer_key(name, rows, reference_names):
    """The unit's static initializer is named after its first global; the original link dropped that function."""
    if name in reference_names:
        return False
    return any(row["symbol"] == f"_GLOBAL__I_{name}" for row in rows)


def _reached_from(candidate, functions, roots):
    """Symbol and section names that the root functions reach through relocations, following data."""
    relocations = {}

    def section_relocations(index):
        if index not in relocations:
            relocations[index] = _section_relocations(candidate, index)
        return relocations[index]

    defined = {}
    for symbol in candidate.symbols:
        if symbol.name and 0 < symbol.section < len(candidate.sections):
            defined.setdefault(symbol.name, symbol)
    reached = set()
    seen_data = set()
    pending = [symbol for name in roots for symbol in functions.get(name, ())]
    while pending:
        symbol = pending.pop()
        if symbol.kind == 2:
            targets = [rel for rel in section_relocations(symbol.section)
                       if symbol.value <= rel["offset"] < symbol.value + symbol.size]
        elif symbol.section in seen_data:
            continue
        else:
            seen_data.add(symbol.section)
            targets = section_relocations(symbol.section)
        for rel in targets:
            name = rel["symbol"]
            if name in reached:
                continue
            reached.add(name)
            if rel["section_symbol"]:
                index = rel["symbol_section"]
                if not candidate.sections[index].flags & 4:
                    pending.append(Symbol(name, 0, 0, 1, index))
            elif name in defined:
                pending.append(defined[name])
    return reached


def _link_once_name(section):
    """The symbol a .gnu.linkonce section was emitted for, or None."""
    parts = section.name.split(".", 4)
    return parts[4] if len(parts) == 5 and parts[1:3] == ["gnu", "linkonce"] else None


def _discarded_link_once_data(candidate, reference, functions, roots):
    """Template data only a discarded function reaches: the original link dropped it with that function."""
    reached = None
    discarded = set()
    for index, section in enumerate(candidate.sections):
        name = _link_once_name(section)
        if name is None or section.flags & 4 or not section.flags & 2 or _symbols_named(reference, name):
            continue
        if reached is None:
            reached = _reached_from(candidate, functions, roots)
        if name not in reached and section.name not in reached:
            discarded.add(index)
    return discarded


def _signed16(value):
    return value - 0x10000 if value & 0x8000 else value


def _relocation_addend(code, relocation):
    offset = relocation["offset"]
    if offset + 4 > len(code):
        return None
    word = struct.unpack_from("<I", code, offset)[0]
    if relocation["type"] == 6:
        return _signed16(word & 0xffff)
    if relocation["type"] == 2:
        return word
    return None


def _low_addends(code, relocations):
    """Full addend of every R_MIPS_LO16, taking the upper half from the R_MIPS_HI16 before it."""
    highs = {}
    addends = {}
    for relocation in sorted(relocations, key=lambda relocation: relocation["offset"]):
        offset = relocation["offset"]
        if relocation["type"] not in (5, 6) or offset < 0 or offset + 4 > len(code):
            continue
        key = (relocation["symbol"], relocation.get("symbol_value"))
        word = struct.unpack_from("<I", code, offset)[0]
        if relocation["type"] == 5:
            highs[key] = word & 0xffff
        else:
            addends[offset] = (highs.get(key, 0) << 16) + _signed16(word & 0xffff)
    return addends


def _placed_reference_code(reference, code_layout, symbol):
    for start, size, address in (code_layout or {}).get(symbol.section, ()):
        if start == symbol.value and size == symbol.size:
            text = text_section(reference)
            if text.address <= address and address + size <= text.address + text.size:
                return reference.slice(text.offset + address - text.address, size)
    return None


def _data_hints(candidate, reference, sections, code_layout=None):
    hints = defaultdict(lambda: defaultdict(set))
    for symbol in candidate.symbols:
        if symbol.kind != 2 or not (0 < symbol.section < len(candidate.sections)):
            continue
        try:
            _, code, relocations = candidate.function(symbol.name)
            reference_code = _placed_reference_code(reference, code_layout, symbol)
            if reference_code is None:
                _, reference_code, _ = reference.function(symbol.name)
        except ValueError:
            continue
        low_addends = _low_addends(code, relocations)
        for relocation in relocations:
            if relocation["symbol"] not in sections:
                continue
            addend = _relocation_addend(code, relocation)
            offset = relocation["offset"]
            if relocation["type"] == 6:
                addend = low_addends.get(offset, addend)
            if relocation["type"] == 5:
                lows = [low for low in relocations
                        if low["symbol"] == relocation["symbol"] and low["type"] == 6
                        and low["offset"] > offset]
                if not lows:
                    lows = [low for low in relocations
                            if low["symbol"] == relocation["symbol"] and low["type"] == 6]
                    lows = [max(lows, key=lambda low: low["offset"])] if lows else []
                if lows:
                    low = min(lows, key=lambda low: low["offset"])
                    addend = _relocation_addend(code, low)
                    if addend is not None and offset + 4 <= len(code):
                        addend += (struct.unpack_from("<I", code, offset)[0] & 0xffff) << 16
            if offset + 4 > len(reference_code):
                continue
            hints[relocation["symbol"]][addend].add(
                (relocation["type"], struct.unpack_from("<I", reference_code, offset)[0], addend))
    _named_pointer_hints(candidate, reference, sections, hints)
    return hints


def _named_pointer_hints(candidate, reference, sections, hints):
    reference_symbols = _reference_data_symbols(reference)
    for index, section in enumerate(candidate.sections):
        if not section.flags & 2 or section.flags & 4 or section.kind == 8 or section.name not in sections:
            continue
        named = _named_data_offsets(candidate, reference_symbols, index, section.size)
        if not named:
            continue
        raw = candidate.slice(section.offset, section.size)
        for relocation in _section_relocations(candidate, index):
            if (relocation["type"] != 2 or not relocation.get("section_symbol")
                    or relocation["symbol"] not in sections or relocation["symbol"] == section.name):
                continue
            original = _named_address(named, relocation["offset"])
            if original is None:
                continue
            word = _reference_data_bytes(reference, original, 4)
            if word is None:
                continue
            addend = relocation["symbol_value"] + struct.unpack_from("<I", raw, relocation["offset"])[0]
            hints[relocation["symbol"]][addend].add((2, struct.unpack("<I", word)[0], addend))


_UNALIGNED_LEFT_OPCODES = {0x1a: 7, 0x2c: 7, 0x22: 3, 0x2a: 3}


def _unaligned_left_half(addend_hints):
    lows = [word for kind, word, _ in addend_hints if kind == 6]
    return bool(lows) and all((word >> 26) in _UNALIGNED_LEFT_OPCODES for word in lows)


def _placement_matches(hints, address, base=0):
    for kind, word, addend in hints:
        target = address + (addend or 0) - base
        if kind == 5 and (((target + 0x8000) >> 16) & 0xFFFF) != (word & 0xFFFF):
            return False
        if kind == 6 and (target & 0xFFFF) != (word & 0xFFFF):
            return False
        if kind == 2 and target != word:
            return False
    return True


def _section_relocations(candidate, index):
    relocations = []
    for rel in candidate.sections:
        if rel.kind not in (4, 9) or rel.info != index:
            continue
        width = 12 if rel.kind == 4 else 8
        if rel.entry_size != width or rel.size % width:
            raise ValueError("Malformed relocation table")
        for pos in range(rel.offset, rel.offset + rel.size, width):
            address, info = struct.unpack_from("<II", candidate.data, pos)
            target = candidate.symbol_entry(rel.link, info >> 8)
            name = target.name
            if not name and 0 < target.section < len(candidate.sections):
                name = candidate.sections[target.section].name
            relocations.append({"offset": address, "type": info & 255,
                                "symbol": name, "symbol_value": target.value,
                                "symbol_section": target.section,
                                "section_symbol": not target.name})
    return relocations


def _reference_occurrences(reference, content):
    found = getattr(reference, "occurrences_by_content", None)
    if found is None or found[0] is not reference.sections:
        found = (reference.sections, {})
        reference.occurrences_by_content = found
    key = bytes(content)
    if key not in found[1]:
        found[1][key] = tuple(_search_reference(reference, key))
    return found[1][key]


def _search_reference(reference, content):
    matches = []
    for reference_section in reference.sections:
        if (not reference_section.flags & 2 or reference_section.kind == 8
                or reference_section.size < len(content)):
            continue
        data = reference.slice(reference_section.offset, reference_section.size)
        start = 0
        while True:
            found = data.find(content, start)
            if found < 0:
                break
            matches.append(reference_section.address + found)
            start = found + 1
    return matches


def _content_matches(reference, content, hints, strict=False, base=0):
    matches = _reference_occurrences(reference, content)
    if hints and (strict or len(matches) != 1):
        matches = [m for m in matches if _placement_matches(hints, m, base)]
    return matches


def _best_supported_placement(reference, content, hints, base):
    if not hints:
        return None
    scores = {}
    for address in _reference_occurrences(reference, content):
        scores[address] = sum(1 for hint in hints if _placement_matches([hint], address, base))
    if not scores:
        return None
    best = max(scores.values())
    winners = [address for address, value in scores.items() if value == best]
    if best == 0 or len(winners) != 1:
        return None
    return winners[0]


def _fallback_placement(reference, content, start, end):
    """Data that only non-matching code refers to: any placement, since exactness is checked on .text."""
    for length in range(end - start, 3, -4):
        matches = _reference_occurrences(reference, content[start:start + length])
        if matches:
            return matches[0]
    return None


def _hinted_address(hints, base):
    highs, lows, words = {}, {}, set()
    for kind, word, addend in hints:
        if kind == 5:
            highs.setdefault(addend, set()).add(word & 0xFFFF)
        elif kind == 6:
            lows.setdefault(addend, set()).add(word & 0xFFFF)
        elif kind == 2:
            words.add((word - (addend or 0) + base) & 0xFFFFFFFF)
    found = set(words)
    for addend, high_values in highs.items():
        if len(high_values) == 1 and len(lows.get(addend, ())) == 1:
            target = ((next(iter(high_values)) << 16) + _signed16(next(iter(lows[addend])))) & 0xFFFFFFFF
            found.add((target - (addend or 0) + base) & 0xFFFFFFFF)
    if len(found) == 1:
        return found.pop()
    return None


def _reference_data_symbols(reference):
    found = defaultdict(set)
    for symbol in reference.symbols:
        if (symbol.name and symbol.kind in (0, 1) and 0 < symbol.section < len(reference.sections)
                and reference.sections[symbol.section].flags & 2
                and not reference.sections[symbol.section].flags & 4):
            found[symbol.name].add((symbol.value, symbol.kind, symbol.size))
    return found


def _named_reference_address(reference_symbols, symbol):
    """The one reference address for a candidate data symbol, or None.

    A name the reference defines twice (an object in one unit, an untyped label in another)
    resolves to the object of the candidate's size when the candidate defines a sized object.
    """
    found = reference_symbols.get(symbol.name, ())
    values = {value for value, _, _ in found}
    if len(values) > 1 and symbol.kind == 1 and symbol.size:
        values = {value for value, kind, size in found if kind == 1 and size == symbol.size}
    return next(iter(values)) if len(values) == 1 else None


def _named_data_offsets(candidate, reference_symbols, index, size):
    offsets = {}
    for symbol in candidate.symbols:
        if (symbol.section == index and symbol.name and symbol.kind in (0, 1) and not symbol.name.startswith("_ZTV")
                and 0 <= symbol.value < size):
            address = _named_reference_address(reference_symbols, symbol)
            if address is not None:
                offsets[symbol.value] = (address, max(symbol.size, 1))
    return offsets


def _named_address(named_offsets, start):
    for offset, (address, size) in named_offsets.items():
        if offset <= start < offset + size:
            return address + (start - offset)
    return None


def _named_neighbour_address(named_offsets, start, end):
    following = named_offsets.get(end)
    if following is not None:
        return following[0] - (end - start)
    for offset, (address, size) in named_offsets.items():
        if offset + size == start:
            return address + size
    return None


def _aligned_after(raw, end):
    aligned = (end + 7) & ~7
    if aligned > len(raw) or any(raw[end:aligned]):
        return end
    return aligned


def _first_nobits_address(reference):
    for section in reference.sections:
        if section.kind == 8 and section.flags & 2 and section.address and section.size:
            return section.address
    return None


def _layout_address(layout, offset):
    start, address = layout[0]
    for candidate_start, candidate_address in layout:
        if candidate_start > offset:
            break
        start, address = candidate_start, candidate_address
    return address + (offset - start)


def _data_section_indices(candidate):
    return [index for index, section in enumerate(candidate.sections)
            if section.flags & 2 and not section.flags & 4 and section.kind != 8 and section.size
            and section.name != ".reginfo"]


def _incoming_data_offsets(candidate):
    """Offsets in each section that a word in some data section points to."""
    found = defaultdict(set)
    for index in _data_section_indices(candidate):
        section = candidate.sections[index]
        raw = candidate.slice(section.offset, section.size)
        for relocation in _section_relocations(candidate, index):
            addend = _relocation_addend(raw, relocation)
            target = relocation["symbol_section"]
            if relocation["type"] == 2 and addend is not None and 0 < target < len(candidate.sections):
                found[target].add(relocation["symbol_value"] + addend)
    return found


def _data_pointer_hints(candidate, reference, reference_symbols, sections):
    """Hints from pointers inside named data whose original address is known."""
    hints = defaultdict(lambda: defaultdict(set))
    for index in _data_section_indices(candidate):
        section = candidate.sections[index]
        raw = candidate.slice(section.offset, section.size)
        named = []
        for symbol in candidate.symbols:
            if symbol.section == index and symbol.name and symbol.kind in (0, 1) and symbol.size:
                address = _named_reference_address(reference_symbols, symbol)
                if address is not None:
                    named.append((symbol.value, symbol.value + symbol.size, address))
        if not named:
            continue
        for relocation in _section_relocations(candidate, index):
            offset = relocation["offset"]
            addend = _relocation_addend(raw, relocation)
            if relocation["type"] != 2 or addend is None or relocation["symbol"] not in sections:
                continue
            holder = next((entry for entry in named if entry[0] <= offset and offset + 4 <= entry[1]), None)
            if holder is None:
                continue
            word = _reference_data_bytes(reference, holder[2] + offset - holder[0], 4)
            if word is not None:
                hints[relocation["symbol"]][addend].add((2, struct.unpack("<I", word)[0], addend))
    return hints


def _chunk_starts(size, incoming):
    return sorted({0, size} | {offset for offset in incoming if 0 < offset < size})


def _same_bytes(reference, content, start, end, address):
    return _reference_data_bytes(reference, address, end - start) == content[start:end]


def _anchored_guesses(reference, content, layout, guessed):
    """Move a chunk placed at an arbitrary copy next to the placed chunk the original keeps beside it."""
    anchors = [(start, address) for start, address in layout if start not in guessed]
    placed = []
    for start, address in layout:
        if start in guessed:
            later = next(((anchor, value) for anchor, value in anchors if anchor > start), None)
            earlier = next(((anchor, value) for anchor, value in reversed(anchors) if anchor < start), None)
            end = next((other for other, _ in layout if other > start), len(content))
            options = []
            if later:
                options.append((later[1] - (later[0] - start), start, later[0]))
            if earlier:
                options.append((earlier[1] + (start - earlier[0]), earlier[0], end))
            for option, first, last in options:
                if (_placement_matches(guessed[start], option, start)
                        and _same_bytes(reference, content, first, last, option - (start - first))):
                    address = option
                    break
        placed.append((start, address))
    return placed


def _code_address(code_layout, section, offset, name):
    for start, size, address in code_layout.get(section, ()):
        if start <= offset < start + size:
            return address + (offset - start)
    raise ValueError(f"{name}: local code relocation does not land in a placed function")


def _named_vtable_placement(candidate, reference, index, content):
    section = candidate.sections[index]
    section_symbols = [symbol for symbol in candidate.symbols
               if symbol.section == index and symbol.name]
    named = [symbol for symbol in section_symbols
             if symbol.kind == 1 and symbol.name.startswith("_ZTV") and symbol.value == 0 and symbol.size > 0
             and 0 <= len(content) - symbol.size < section.alignment
             and not any(content[symbol.size:])]
    names = {(symbol.name, symbol.size) for symbol in named}
    if len(names) != 1:
        return None
    name, size = names.pop()
    if any(symbol.name != name or symbol.value != 0 or symbol.size != size for symbol in section_symbols):
        return None
    symbols = [symbol for symbol in reference.symbols
               if symbol.name == name and symbol.kind == 1
               and 0 < symbol.section < len(reference.sections)
               and reference.sections[symbol.section].flags & 2
               and not reference.sections[symbol.section].flags & 4
               and reference.sections[symbol.section].kind != 8]
    if not symbols:
        return None
    addresses = {symbol.value for symbol in symbols}
    if len(addresses) != 1:
        raise ValueError(f"{name}: named vtable has multiple reference addresses")
    address = addresses.pop()
    for symbol in symbols:
        section = reference.sections[symbol.section]
        offset = address - section.address
        if symbol.size != size or offset < 0 or offset + len(content) > section.size:
            continue
        if reference.slice(section.offset + offset, len(content)) == content:
            return address
    raise ValueError(f"{name}: named vtable content or size differs from the reference")


def _self_referencing_data_layout(candidate, reference, index, section, raw, relocations,
                                  section_hints, code_layout=None, incoming=()):
    local = [relocation for relocation in relocations
             if relocation.get("section_symbol") and relocation["symbol_section"] == index]
    if any(relocation["type"] != 2 for relocation in local):
        raise ValueError(f"{candidate.path}: unsupported self-referencing data relocation")
    if any(relocation["offset"] < 0 or relocation["offset"] % 4
           or relocation["offset"] + 4 > len(raw) for relocation in relocations):
        raise ValueError(f"{candidate.path}: invalid self-referencing data relocation offset")
    starts = set(_chunk_starts(len(raw), incoming))
    starts.update(offset for offset, values in section_hints.items()
                  if offset is not None and 0 < offset < len(raw) and not _unaligned_left_half(values))
    starts.update(symbol.value for symbol in candidate.symbols
                  if symbol.section == index and symbol.name and 0 < symbol.value < len(raw))
    starts.update(relocation["symbol_value"] + struct.unpack_from("<I", raw, relocation["offset"])[0]
                  for relocation in local)
    previous = None
    for offset in sorted(relocation["offset"] for relocation in relocations):
        if previous is None or offset != previous + 4:
            starts.add(offset)
        previous = offset
    if any(start < 0 or start > len(raw) for start in starts):
        raise ValueError(f"{candidate.path}: self-referencing data target outside section")
    starts = sorted(starts)
    chunks = {}
    domains = {}
    tables = []
    for start, end in zip(starts, starts[1:]):
        chunk_relocations = [dict(relocation, offset=relocation["offset"] - start)
                             for relocation in relocations if start <= relocation["offset"] < end]
        if any(relocation["offset"] % 4 or relocation["offset"] + 4 > end - start
               for relocation in chunk_relocations):
            raise ValueError(f"{candidate.path}: invalid self-referencing data relocation offset")
        local_relocations = [relocation for relocation in chunk_relocations
                             if relocation.get("section_symbol") and relocation["symbol_section"] == index]
        external_relocations = [relocation for relocation in chunk_relocations if relocation not in local_relocations]
        content = resolve_relocations(reference, section.name, raw[start:end], external_relocations,
                                      code_layout=code_layout)
        chunk_hints = {hint for offset, values in section_hints.items()
                       if offset is not None and start <= offset < end
                       for hint in values}
        chunks[start] = {"end": end, "content": content, "local": local_relocations,
                         "hints": chunk_hints}
        if local_relocations:
            tables.append(start)
        else:
            domains[start] = set(_content_matches(reference, content, chunk_hints,
                                                 strict=bool(chunk_hints), base=start))
            if not domains[start]:
                raise ValueError(f"{candidate.path}: self-referencing data chunk has no original placement at offset {start:#x}")
    for start in tables:
        dependencies = set()
        for relocation in chunks[start]["local"]:
            offset = relocation["symbol_value"] + struct.unpack_from("<I", raw, start + relocation["offset"])[0]
            target = next((key for key, chunk in chunks.items() if key <= offset < chunk["end"]), None)
            if target is None:
                raise ValueError(f"{candidate.path}: self-referencing data target outside section")
            if chunks[target]["local"]:
                raise ValueError(f"{candidate.path}: pointer table depends on a relocatable chunk")
            relocation["target_chunk"] = target
            relocation["target_offset"] = offset - target
            dependencies.add(target)
        chunks[start]["dependencies"] = sorted(dependencies)
    def take_contiguous_copies(targets):
        offsets = Counter(next(iter(values)) - start for start, values in domains.items() if len(values) == 1)
        if not offsets:
            return
        offset = offsets.most_common(1)[0][0]
        for start in targets:
            if len(domains[start]) != 1 and start + offset in domains[start]:
                domains[start] = {start + offset}

    def propagate():
        changed = True
        while changed:
            changed = False
            for start in tables:
                chunk = chunks[start]
                dependencies = chunk["dependencies"]
                combinations = 1
                for target in dependencies:
                    combinations *= len(domains[target])
                if combinations > 4096:
                    take_contiguous_copies(dependencies)
                    combinations = 1
                    for target in dependencies:
                        combinations *= len(domains[target])
                if combinations > 4096:
                    raise ValueError(f"{candidate.path}: self-referencing data placement exceeds ambiguity budget")
                supported = {target: set() for target in dependencies}
                positions = set()
                for values in product(*(sorted(domains[target]) for target in dependencies)):
                    bindings = dict(zip(dependencies, values))
                    content = bytearray(chunk["content"])
                    for relocation in chunk["local"]:
                        address = bindings[relocation["target_chunk"]] + relocation["target_offset"]
                        struct.pack_into("<I", content, relocation["offset"], address & 0xffffffff)
                    found = set(_content_matches(reference, bytes(content), chunk["hints"],
                                                 strict=bool(chunk["hints"]), base=start))
                    if start in domains:
                        found.intersection_update(domains[start])
                    if found:
                        positions.update(found)
                        for target, address in bindings.items():
                            supported[target].add(address)
                supported[start] = positions
                for target, values in supported.items():
                    if target in domains:
                        values.intersection_update(domains[target])
                    if not values:
                        raise ValueError(f"{candidate.path}: self-referencing data has no consistent original placement")
                    if domains.get(target) != values:
                        domains[target] = values
                        changed = True

    propagate()
    if any(len(values) != 1 for values in domains.values()):
        take_contiguous_copies(list(domains))
        propagate()
    if any(len(values) != 1 for values in domains.values()):
        raise ValueError(f"{candidate.path}: ambiguous self-referencing data placement")
    return [(start, next(iter(domains[start]))) for start in starts[:-1]]


def _data_section_order(candidate, reference_symbols=None):
    pending = {index for index, section in enumerate(candidate.sections)
               if section.flags & 2 and not section.flags & 4 and section.size
               and section.name != ".reginfo"}

    def named_once(relocation):
        if relocation.get("section_symbol") or reference_symbols is None:
            return False
        return len({value for value, _, _ in reference_symbols.get(relocation["symbol"], ())}) == 1

    dependencies = {}
    for index in pending:
        dependencies[index] = {relocation["symbol_section"]
                               for relocation in _section_relocations(candidate, index)
                               if relocation.get("symbol_section") in pending
                               and relocation["symbol_section"] != index
                               and not named_once(relocation)}
    ordered = []
    while pending:
        ready = sorted(index for index in pending if not dependencies[index] & pending)
        if not ready:
            raise ValueError("cyclic cross-section data relocations have no supported placement")
        ordered.extend(ready)
        pending.difference_update(ready)
    return ordered


def _data_addresses(candidate, reference, code_layout=None, source=None, discarded=()):
    addresses = {}
    layouts = {}
    sections = {section.name for section in candidate.sections
                if section.flags & 2 and not section.flags & 4 and section.size
                and section.name != ".reginfo"}
    hints = _data_hints(candidate, reference, sections, code_layout)
    reference_symbols = _reference_data_symbols(reference)
    for name, pointer_hints in _data_pointer_hints(candidate, reference, reference_symbols, sections).items():
        for addend, values in pointer_hints.items():
            hints[name][addend].update(values)
    incoming = _incoming_data_offsets(candidate)
    for index in _data_section_order(candidate, reference_symbols):
        if index in discarded:
            continue
        section = candidate.sections[index]
        if section.kind == 8 and source == TYPED_BUFFER_SOURCE:
            from matching.typed_buffer import place
            address = place(candidate, reference, index, source)
            flat = [hint for group in hints.get(section.name, {}).values() for hint in group]
            if not _placement_matches(flat, address):
                raise ValueError("typed buffer contradicts reference relocation hints")
            addresses[section.name] = address
            layouts[section.name] = [(0, address)]
            for symbol in candidate.symbols:
                if symbol.section == index and symbol.name:
                    addresses[symbol.name] = address + symbol.value
            continue
        nobits = section.kind == 8
        raw = bytes(section.size) if nobits else candidate.slice(section.offset, section.size)
        content = raw
        relocations = _section_relocations(candidate, index)
        section_hints = hints.get(section.name, {})
        local = [relocation for relocation in relocations
                 if relocation.get("section_symbol") and relocation["symbol_section"] == index]
        self_referencing = bool(local)
        if relocations and not self_referencing:
            content = resolve_relocations(reference, section.name, content, relocations,
                                          data_addresses=addresses, data_layouts=layouts,
                                          code_layout=code_layout)
        flat_hints = [hint for addend_hints in section_hints.values() for hint in addend_hints]
        named = None if self_referencing or nobits else _named_vtable_placement(candidate, reference, index, content)
        if named is not None and not _placement_matches(flat_hints, named):
            raise ValueError(f"{section.name}: named vtable contradicts reference relocation hints")
        named_offsets = {} if named is not None else _named_data_offsets(candidate, reference_symbols, index, len(raw))
        if named is not None:
            matches = [named]
        elif named_offsets or nobits:
            matches = []
        else:
            matches = _content_matches(reference, content, flat_hints, strict=bool(flat_hints))
        layout = None
        if self_referencing:
            try:
                layout = _self_referencing_data_layout(candidate, reference, index, section, raw,
                                                       relocations, section_hints, code_layout, incoming[index])
            except ValueError:
                if any(_named_address(named_offsets, relocation["offset"]) is None for relocation in local):
                    raise
                content = resolve_relocations(reference, section.name, raw,
                                              [relocation for relocation in relocations if relocation not in local],
                                              data_addresses=addresses, data_layouts=layouts,
                                              code_layout=code_layout)
        if layout is not None:
            pass
        elif len(matches) == 1:
            layout = [(0, matches[0])]
        else:
            starts = set(_chunk_starts(len(raw), incoming[index]))
            starts.update(addend for addend, addend_hints in section_hints.items()
                          if addend is not None and 0 < addend < len(content)
                          and not _unaligned_left_half(addend_hints))
            starts.update(offset for offset in named_offsets if 0 < offset < len(content))
            starts.update(offset + size for offset, (_, size) in named_offsets.items() if 0 < offset + size < len(content))
            starts.update(_aligned_after(raw, offset + size) for offset, (_, size) in named_offsets.items()
                          if 0 < _aligned_after(raw, offset + size) < len(content))
            starts = sorted(starts)
            referenced = set(section_hints) | incoming[index]
            symbol_offsets = {symbol.value for symbol in candidate.symbols
                              if symbol.section == index and symbol.name}
            layout = []
            guessed = {}
            for start, end in zip(starts, starts[1:]):
                chunk_hints = {hint for addend, addend_hints in section_hints.items()
                               if addend is not None and start <= addend < end
                               for hint in addend_hints}
                by_name = _named_address(named_offsets, start)
                if by_name is not None:
                    layout.append((start, by_name))
                    continue
                hinted = _hinted_address(chunk_hints, start) if chunk_hints else None
                if nobits:
                    needed = start in referenced or any(start <= value < end for value in symbol_offsets)
                    if hinted is not None:
                        layout.append((start, hinted))
                    elif needed or start == 0:
                        layout.append((start, _first_nobits_address(reference)))
                    continue
                found = []
                for length in range(end - start, 3, -4):
                    found = _content_matches(reference, content[start:start + length],
                                             chunk_hints, strict=bool(chunk_hints), base=start)
                    if len(found) == 1:
                        break
                if len(found) == 1:
                    layout.append((start, found[0]))
                    continue
                supported = _best_supported_placement(reference, content[start:end], chunk_hints, start)
                if supported is not None:
                    layout.append((start, supported))
                    continue
                needed = start in referenced or any(start <= value < end for value in symbol_offsets)
                if not needed and start != 0:
                    continue
                fallback = found[0] if found else (hinted if hinted is not None else
                                                   _fallback_placement(reference, content, start, end))
                if fallback is None:
                    fallback = _named_neighbour_address(named_offsets, start, end)
                if fallback is None:
                    if not needed:
                        continue
                    raise ValueError(f"{candidate.path}: data section {section.name} has no original placement")
                if fallback != hinted:
                    guessed[start] = chunk_hints
                layout.append((start, fallback))
            if not layout:
                raise ValueError(f"{candidate.path}: data section {section.name} has no original placement")
            layout = _anchored_guesses(reference, content, layout, guessed)
        layouts[section.name] = layout
        addresses[section.name] = layout[0][1]
        for symbol in candidate.symbols:
            if symbol.section == index and symbol.name:
                addresses[symbol.name] = _layout_address(layout, symbol.value)
    return addresses, layouts


def _reference_data_bytes(reference, address, size):
    for section in reference.sections:
        if (section.flags & 2 and section.address <= address
                and address + size <= section.address + section.size):
            if section.kind == 8:
                return bytes(size)
            return reference.slice(section.offset + address - section.address, size)
    return None


def _target_addend(code, relocation, low_addends):
    offset = relocation["offset"]
    if relocation["type"] == 6:
        return low_addends.get(offset)
    if relocation["type"] == 2 and offset + 4 <= len(code):
        return struct.unpack_from("<I", code, offset)[0]
    return None


def _relocation_owners(candidate, index, relocations):
    functions = sorted((symbol.value, symbol.value + symbol.size, symbol.name) for symbol in candidate.symbols
                       if symbol.kind == 2 and symbol.section == index and symbol.size > 0)
    starts = [start for start, _, _ in functions]
    owners = []
    for relocation in relocations:
        position = bisect_right(starts, relocation["offset"]) - 1
        if position >= 0 and relocation["offset"] < functions[position][1]:
            owners.append(functions[position][2])
        else:
            owners.append(None)
    return owners


def _data_references(candidate, sections):
    objects = {symbol.name: symbol for symbol in candidate.symbols
               if symbol.name and symbol.kind in (0, 1) and 0 < symbol.section < len(candidate.sections)}
    found = defaultdict(set)
    for index, section in enumerate(candidate.sections):
        executable = section.flags & 4 and section.kind != 8
        if not executable and (section.name not in sections or section.kind == 8):
            continue
        code = candidate.slice(section.offset, section.size)
        relocations = _section_relocations(candidate, index)
        owners = (_relocation_owners(candidate, index, relocations) if executable
                  else [f"data {section.name}"] * len(relocations))
        low_addends = _low_addends(code, relocations)
        for relocation, name in zip(relocations, owners):
            addend = _target_addend(code, relocation, low_addends)
            target = relocation["symbol"]
            if name is None or addend is None:
                continue
            if relocation.get("section_symbol") and target in sections:
                found[target].add((relocation["symbol_value"] + addend, name))
            elif target in objects:
                owner = objects[target]
                found[candidate.sections[owner.section].name].add((owner.value + addend, name))
    return found


def _data_preview(data):
    if data is None:
        return None
    text = data.rstrip(b"\0")
    if text and all(32 <= byte < 127 or byte in (0, 9, 10) for byte in text):
        return '"' + text.decode("ascii").replace("\n", "\\n").replace("\t", "\\t").replace("\0", "\\0") + '"'
    return data[:64].hex() + ("..." if len(data) > 64 else "")


def _masked(data, offsets):
    masked = bytearray(data)
    for offset in offsets:
        masked[offset:offset + 4] = bytes(4)
    return bytes(masked)


def _item_size(actual, sizes):
    if sizes:
        return max(sizes)
    terminator = actual.find(b"\0")
    if terminator > 0 and all(32 <= byte < 127 or byte in (9, 10) for byte in actual[:terminator]):
        return terminator + 1
    return max(4, (len(actual.rstrip(b"\0")) + 3) & ~3)


def _padding_only(actual, first, sizes):
    return first >= _item_size(actual, sizes) and not any(actual[first:])


def data_content_checks(candidate, reference, addresses, layouts, code_layout=None, discarded=(),
                        placed=None, referencing=None, superseded=()):
    references = _data_references(candidate, set(layouts))
    checked = 0
    mismatches = []
    for index, section in enumerate(candidate.sections):
        layout = layouts.get(section.name)
        if (layout is None or index in discarded or section.kind == 8 or not section.flags & 2
                or section.flags & 4 or not section.size):
            continue
        raw = candidate.slice(section.offset, section.size)
        relocations = _section_relocations(candidate, index)
        named = [symbol for symbol in candidate.symbols if symbol.section == index and symbol.name]
        starts = {start for start, _ in layout} | {symbol.value for symbol in named}
        starts.update(offset for offset, _ in references.get(section.name, ()))
        starts = sorted(start for start in starts if layout[0][0] <= start < len(raw)) + [len(raw)]
        for start, end in zip(starts, starts[1:]):
            address = _layout_address(layout, start)
            referrers = sorted({name for offset, name in references.get(section.name, ())
                                if start <= offset < end
                                and (placed is None or name in placed or name.startswith("data "))})
            if referencing and not set(referrers) & set(referencing):
                continue
            if referrers and set(referrers) <= set(superseded):
                continue
            checked += 1
            span = [dict(relocation, offset=relocation["offset"] - start)
                    for relocation in relocations if start <= relocation["offset"] < end]
            expected = _reference_data_bytes(reference, address, end - start)
            actual = raw[start:end]
            resolution = "resolved" if span else "none"
            if span:
                try:
                    actual = resolve_relocations(reference, section.name, actual, span, addresses, layouts,
                                                 code_layout, expected)
                except ValueError:
                    resolution = "masked"
                    actual = _masked(actual, [relocation["offset"] for relocation in span])
                    if expected is not None:
                        expected = _masked(expected, [relocation["offset"] for relocation in span])
            if actual == expected:
                continue
            first = (next((i for i, (a, b) in enumerate(zip(actual, expected)) if a != b), len(actual))
                     if expected is not None else 0)
            symbols = [symbol for symbol in named if start <= symbol.value < end]
            sizes = [symbol.value - start + symbol.size for symbol in symbols if symbol.size]
            mismatches.append({
                "section": section.name, "offset": start, "size": end - start, "address": f"{address:#x}",
                "symbols": sorted({symbol.name for symbol in symbols}),
                "actual": _data_preview(actual), "reference": _data_preview(expected),
                "first_difference": first, "relocations": resolution,
                "padding_only": expected is not None and _padding_only(actual, first, sizes),
                "referenced": bool(referrers or symbols), "referenced_by": referrers})
    return checked, mismatches


def resolve_relocations(reference, name, code, relocations, data_addresses=None, data_layouts=None,
                        code_layout=None, reference_code=None):
    """Patch MIPS absolute relocations with the original reference addresses."""
    data = bytearray(code)
    resolved = set()
    low_addends = _low_addends(code, relocations)
    code_lows = {index for index, relocation in enumerate(relocations)
                 if relocation["type"] == 6 and relocation.get("section_symbol")
                 and relocation["symbol_section"] in (code_layout or {})}
    order = sorted(range(len(relocations)),
                   key=lambda index: (index in code_lows, relocations[index]["offset"]))
    code_low_values = {}
    for position in order:
        relocation = relocations[position]
        if position in resolved:
            continue
        offset = relocation["offset"]
        if offset % 4 or offset + 4 > len(data):
            raise ValueError(f"{name}: invalid relocation offset")
        if (relocation.get("section_symbol") and code_layout
                and relocation["symbol_section"] in code_layout):
            word = struct.unpack_from("<I", code, offset)[0]
            kind = relocation["type"]
            if kind == 2:
                address = _code_address(code_layout, relocation["symbol_section"],
                                        relocation["symbol_value"] + word, name)
                struct.pack_into("<I", data, offset, address)
                continue
            if kind == 4:
                address = _code_address(code_layout, relocation["symbol_section"],
                                        relocation["symbol_value"] + ((word & 0x03FFFFFF) << 2), name)
                struct.pack_into("<I", data, offset, (word & 0xFC000000) | ((address >> 2) & 0x03FFFFFF))
                continue
            if kind == 5:
                lows = [index for index in code_lows
                        if relocations[index]["symbol_section"] == relocation["symbol_section"]
                        and relocations[index]["symbol_value"] == relocation["symbol_value"]]
                later = [index for index in lows if relocations[index]["offset"] > offset]
                pair = min(later, key=lambda index: relocations[index]["offset"], default=None)
                if pair is None:
                    pair = max(lows, key=lambda index: relocations[index]["offset"], default=None)
                if pair is None:
                    raise ValueError(f"{name}: high relocation without a low pair")
                low_offset = relocations[pair]["offset"]
                if low_offset < 0 or low_offset % 4 or low_offset + 4 > len(data):
                    raise ValueError(f"{name}: invalid relocation offset")
                low_word = struct.unpack_from("<I", code, low_offset)[0]
                addend = ((word & 0xffff) << 16) + _signed16(low_word & 0xffff)
                address = _code_address(code_layout, relocation["symbol_section"],
                                        relocation["symbol_value"] + addend, name)
                low_value = address & 0xffff
                if pair in code_low_values and code_low_values[pair] != low_value:
                    raise ValueError(f"{name}: shared low relocation has incompatible placed addresses")
                code_low_values[pair] = low_value
                struct.pack_into("<I", data, offset,
                                 (word & 0xffff0000) | (((address + 0x8000) >> 16) & 0xffff))
                struct.pack_into("<I", data, low_offset, (low_word & 0xffff0000) | low_value)
                resolved.add(pair)
                continue
            if kind == 6:
                address = _code_address(code_layout, relocation["symbol_section"],
                                        relocation["symbol_value"] + low_addends[offset], name)
                struct.pack_into("<I", data, offset,
                                 (word & 0xffff0000) | (address & 0xffff))
                continue
        word = struct.unpack_from("<I", code, offset)[0]
        target = (data_addresses or {}).get(relocation["symbol"])
        if target is None:
            target = _disambiguated_address(reference, relocation, word, reference_code)
        kind = relocation["type"]
        layout = (data_layouts or {}).get(relocation["symbol"])
        if layout is not None and len(layout) > 1:
            if kind == 5:
                lows = [index for index, low in enumerate(relocations)
                        if low["symbol"] == relocation["symbol"] and low["type"] == 6
                        and low["offset"] > offset]
                pair = min(lows, key=lambda index: relocations[index]["offset"], default=None)
                if pair is None:
                    earlier = [index for index, low in enumerate(relocations)
                               if low["symbol"] == relocation["symbol"] and low["type"] == 6]
                    pair = max(earlier, key=lambda index: relocations[index]["offset"], default=None)
                if pair is None:
                    raise ValueError(f"{name}: high relocation without a low pair")
                low = relocations[pair]
                low_word = struct.unpack_from("<I", code, low["offset"])[0]
                addend = ((word & 0xffff) << 16) + _signed16(low_word & 0xffff)
                address = _layout_address(layout, addend)
                struct.pack_into("<I", data, offset,
                                 (word & 0xffff0000) | (((address + 0x8000) >> 16) & 0xffff))
                struct.pack_into("<I", data, low["offset"],
                                 (low_word & 0xffff0000) | (address & 0xffff))
                resolved.add(pair)
                continue
            if kind == 6:
                address = _layout_address(layout, low_addends[offset])
                struct.pack_into("<I", data, offset,
                                 (word & 0xffff0000) | (address & 0xffff))
                continue
            if kind == 2:
                address = _layout_address(layout, word)
                struct.pack_into("<I", data, offset, address & 0xFFFFFFFF)
                continue
        if kind == 4:  # R_MIPS_26
            value = target + ((word & 0x03FFFFFF) << 2)
            if value & 3:
                raise ValueError(f"{name}: unaligned call target")
            word = (word & 0xFC000000) | ((value >> 2) & 0x03FFFFFF)
        elif kind == 5:  # R_MIPS_HI16
            value = target + ((word & 0xFFFF) << 16)
            word = (word & 0xFFFF0000) | (((value + 0x8000) >> 16) & 0xFFFF)
        elif kind == 6:  # R_MIPS_LO16
            value = target + _signed16(word & 0xFFFF)
            word = (word & 0xFFFF0000) | (value & 0xFFFF)
        elif kind == 2:  # R_MIPS_32
            word = (target + word) & 0xFFFFFFFF
        else:
            raise ValueError(f"{name}: unsupported relocation type {kind}")
        struct.pack_into("<I", data, offset, word)
    return bytes(data)


def validate_manifest(reference, manifest):
    section = text_section(reference)
    if (manifest["version"] != 1 or manifest["text_address"] != section.address
            or manifest["text_size"] != section.size):
        raise ValueError("Source manifest does not describe this .text section")
    units = {u["source"]: u for u in manifest["units"]}
    if len(units) != len(manifest["units"]):
        raise ValueError("Duplicate translation unit in source manifest")
    reference_functions = {(s.value, s.name, s.size) for s in reference.symbols
                           if s.kind == 2 and s.size and 0 < s.section < len(reference.sections)}
    for row in manifest["ranges"]:
        if row["source"] not in units or row["id"] not in units[row["source"]]["functions"]:
            raise ValueError(f"Missing translation unit ownership for {row['id']}")
        path = PurePosixPath(row["source"])
        if path.is_absolute() or ".." in path.parts:
            raise ValueError("Source manifest path must stay inside the project")
    for row in manifest["reference_ranges"]:
        if "source" in row or not row.get("object"):
            raise ValueError(f"Reference range {row['id']} must name its original object and no source unit")
    described = set()
    ids = set()
    cursor = section.address
    for row in sorted(manifest["ranges"] + manifest["reference_ranges"], key=lambda r: r["address"]):
        if row["id"] in ids:
            raise ValueError("Duplicate range identity")
        ids.add(row["id"])
        if row["address"] != cursor or row["size"] <= 0 or row["size"] % 4 or cursor % 4:
            raise ValueError("Source ranges overlap, leave holes, or are not instruction-aligned")
        offset = row["address"] - section.address
        data = reference.slice(section.offset + offset, row["size"])
        if hashlib.sha256(data).hexdigest() != row["sha256"]:
            raise ValueError(f"Reference bytes changed for {row['id']}")
        if row["kind"] == "function":
            described.add((row["address"], row["symbol"], row["size"]))
        elif row["kind"] != "gap":
            raise ValueError("Unknown source range kind")
        cursor += row["size"]
    if cursor != section.address + section.size or described != reference_functions:
        raise ValueError("Source manifest does not cover every reference function and .text byte")
    listed = [marker for u in units.values() for marker in u["functions"]]
    if len(listed) != len(manifest["ranges"]) or set(listed) != {row["id"] for row in manifest["ranges"]}:
        raise ValueError("Translation unit range lists disagree with the source manifest")


def _row_reference_code(reference, row):
    text = text_section(reference)
    return reference.slice(text.offset + row["address"] - text.address, row["size"])


def _require_identical_data_sections(candidate, alternate, source):
    """The flag compile may add link-once sections (drafts construct more objects); every
    placed data section the base also has must stay identical so the base data placement
    stays valid. Sections are selected exactly as _data_addresses selects them."""
    def placed(elf):
        return {section.name: section for section in elf.sections
                if section.flags & 2 and not section.flags & 4 and section.size and section.name != ".reginfo"}
    other = placed(alternate)
    for base_section in placed(candidate).values():
        other_section = other.get(base_section.name)
        if other_section is None:
            raise ValueError(f"{source}: function-flag compile loses section {base_section.name}")
        if base_section.kind != other_section.kind:
            raise ValueError(f"{source}: function-flag compile changes section {base_section.name}")
        if base_section.kind == 8:
            continue
        if candidate.slice(base_section.offset, base_section.size) != alternate.slice(other_section.offset,
                                                                                      other_section.size):
            raise ValueError(f"{source}: function-flag compile changes section {base_section.name} content")


def _alternate_code_layout(alternate, name_addresses, flagged_ranges):
    layout = defaultdict(list)
    for symbol in alternate.symbols:
        if symbol.section <= 0 or symbol.section >= len(alternate.sections):
            continue
        section = alternate.sections[symbol.section]
        if not section.flags & 4 or section.kind == 8:
            continue
        address = name_addresses.get(symbol.name)
        if address is None:
            if symbol.name or not any(start <= symbol.value < end for start, end, _ in flagged_ranges):
                continue
            start, _, base_address = next(entry for entry in flagged_ranges if entry[0] <= symbol.value < entry[1])
            address = base_address + (symbol.value - start)
        layout[symbol.section].append((symbol.value, symbol.size, address))
    return layout


def compose_unit(reference, source, rows, candidate, reference_names, owner, alternates=None,
                 function_flags=None, data_checks=None):
    if candidate.kind != 1:
        raise ValueError(f"{source}: expected a relocatable object")
    functions = defaultdict(list)
    for symbol in candidate.symbols:
        if symbol.kind == 2 and 0 < symbol.section < len(candidate.sections):
            functions[symbol.name].append(symbol)
    aliases = {row: name for row, name in _tcf_aliases(rows, functions, reference_names,
                                                       reference, candidate).items()
               if row not in functions or name != row}
    anonymous = _anonymous_aliases(rows, functions, reference_names)
    for row, name in anonymous.items():
        aliases.setdefault(row, name)
    code_layout = defaultdict(list)
    for row in rows:
        namesake = row["symbol"]
        if (_TCF_TRAMPOLINE.match(namesake) and namesake in functions
                and not _trampoline_matches(reference, candidate, namesake, row)):
            namesake = None
        for selected in (row["id"], namesake, aliases.get(row["symbol"])):
            for symbol in functions.get(selected, ()):
                code_layout[symbol.section].append((symbol.value, symbol.size, row["address"]))
    kept = [selected for row in rows for selected in (row["id"], row["symbol"], aliases.get(row["symbol"]))
            if selected in functions]
    discarded_data = _discarded_link_once_data(candidate, reference, functions, kept)
    try:
        data_addresses, data_layouts = _data_addresses(candidate, reference, code_layout, source, discarded_data)
        data_error = None
    except ValueError as error:
        if source == TYPED_BUFFER_SOURCE:
            raise
        data_addresses, data_layouts, data_error = {}, {}, str(error)
    if data_checks is not None:
        superseded = {row["symbol"] for row in rows
                      if (function_flags or {}).get(row["id"]) or (function_flags or {}).get(row["symbol"])}
        checked, mismatches = data_content_checks(candidate, reference, data_addresses, data_layouts,
                                                  code_layout, discarded_data, set(kept), superseded=superseded)
        data_checks.append({"checked": checked, "mismatches": mismatches, "unplaced": data_error})
    flagged = {}
    for row in rows:
        flags = (function_flags or {}).get(row["id"]) or (function_flags or {}).get(row["symbol"])
        if not flags:
            continue
        entry = next((item for item in (alternates or ()) if tuple(item["flags"]) == tuple(flags)), None)
        if entry is None:
            raise ValueError(f"{source}: no function-flag compile for {row['id']} with {' '.join(flags)}")
        flagged[row["id"]] = entry["elf"]
    name_addresses = {}
    for row in rows:
        for selected in (row["id"], row["symbol"]):
            for symbol in functions.get(selected, ()):
                name_addresses[symbol.name] = row["address"]
    alternate_layouts = {}
    alternate_data = {}
    for row_id, alternate in flagged.items():
        row = next(item for item in rows if item["id"] == row_id)
        try:
            symbol, code, relocations = alternate.function(row["symbol"])
        except ValueError as error:
            alternate_layouts[row_id] = (None, None, str(error))
            continue
        ranges = [(symbol.value, symbol.value + symbol.size, row["address"])]
        layout = _alternate_code_layout(alternate, name_addresses, ranges)
        if id(alternate) not in alternate_data:
            try:
                alternate_data[id(alternate)] = _data_addresses(alternate, reference, layout, source) + (None,)
            except ValueError as error:
                alternate_data[id(alternate)] = ({}, {}, str(error))
        addresses, layouts, placement_error = alternate_data[id(alternate)]
        alternate_layouts[row_id] = (code, relocations, layout, addresses, layouts, placement_error)
        if data_checks is not None and placement_error is None:
            checked, mismatches = data_content_checks(alternate, reference, addresses, layouts, layout,
                                                      referencing=[row["symbol"]])
            data_checks.append({"checked": checked, "unplaced": None,
                                "mismatches": [dict(mismatch, function_flags=(function_flags or {}).get(row_id)
                                                    or (function_flags or {}).get(row["symbol"]))
                                               for mismatch in mismatches]})
    used = set()
    missing = []
    placements = []
    for row in rows:
        marker, name = row["id"], row["symbol"]
        has_asm = marker in functions
        if row["kind"] == "function" and aliases.get(name):
            name = aliases[name]
        has_source = row["kind"] == "function" and name in functions
        if has_asm and has_source:
            raise ValueError(f"{source}: remove INCLUDE_ASM for {name}; both implementations exist")
        if not has_asm and not has_source:
            if row["kind"] != "function":
                raise ValueError(f"{source}: missing {name} ({marker}); no assembly or C/C++ definition")
            missing.append(row)
            continue
        if marker in flagged:
            code, relocations, layout, alt_addresses, alt_layouts, placement_error = alternate_layouts[marker]
            if code is None:
                placements.append({"row": row, "code": b"", "asm": False, "error": f"function flags: {placement_error}",
                                   "flags": (function_flags or {}).get(marker)
                                   or (function_flags or {}).get(name)})
                used.add(marker if has_asm else name)
                continue
            error = placement_error
            if relocations and not error:
                try:
                    code = resolve_relocations(reference, name, code, relocations, alt_addresses, alt_layouts,
                                               layout, _row_reference_code(reference, row))
                except ValueError as failure:
                    error = str(failure)
            used.add(marker if has_asm else name)
            placements.append({"row": row, "code": code, "asm": False, "error": error,
                               "flags": (function_flags or {}).get(marker)
                               or (function_flags or {}).get(name)})
            continue
        selected = marker if has_asm else name
        if selected in used:
            raise ValueError(f"{source}: ambiguous repeated function name {selected}")
        used.add(selected)
        symbol, code, relocations = candidate.function(selected)
        error = None
        if relocations:
            try:
                code = resolve_relocations(reference, name, code, relocations, data_addresses, data_layouts,
                                           code_layout, _row_reference_code(reference, row))
            except ValueError as failure:
                error = "; ".join(str(part) for part in (data_error, failure) if part)
        if len(code) != row["size"] and has_asm:
            raise ValueError(f"{source}: {name} size changed from {row['size']} to {len(code)} bytes")
        placements.append({"row": row, "code": code, "asm": has_asm, "error": error})
    extra = sorted(name for name in set(functions) - used
                   if not _discarded_structor_variant(name, used, reference_names)
                   and not _discarded_initializer_key(name, rows, reference_names)
                   and owner.get(name, source) == source)
    if extra and not missing:
        reached = _reached_from(candidate, functions, used)
        extra = [name for name in extra if name in reference_names or name in reached
                 or any(symbol.binding != STB_WEAK for symbol in functions[name])]
    if extra and not missing:
        raise ValueError(f"{source}: unlisted functions: {', '.join(extra)}")
    return placements, missing, extra


def source_mode(unit):
    source = unit["source"]
    if unit.get("original_assembly") or source.endswith(".s"):
        return "s"
    return "c" if source.endswith(".c") else "cpp"


MATCHER_SOURCES = ("source_tree.py", "hybrid.py", "elf.py")


def compose_salt(reference, manifest):
    digest = hashlib.sha256()
    for name in MATCHER_SOURCES:
        digest.update((Path(__file__).parent / name).read_bytes())
    digest.update(hashlib.sha256(reference.data).digest())
    digest.update(json.dumps(manifest, sort_keys=True).encode())
    return digest.hexdigest()


def unit_compose_key(salt, rows, candidate, alternates, function_flags):
    digest = hashlib.sha256(salt.encode())
    digest.update(json.dumps([row["id"] for row in rows]).encode())
    digest.update(hashlib.sha256(candidate.data).digest())
    for alternate in alternates or ():
        digest.update(json.dumps([alternate["flags"], [row["id"] for row in alternate.get("rows", ())]]).encode())
        digest.update(hashlib.sha256(alternate["elf"].data).digest())
    digest.update(json.dumps(function_flags or {}, sort_keys=True).encode())
    return digest.hexdigest()


def stored_unit(key, placements, missing, extra, data):
    return {"key": key, "data": data,
            "placements": [{"id": placement["row"]["id"], "code": placement["code"].hex(),
                            "asm": placement["asm"], "error": placement["error"],
                            "flags": placement.get("flags")} for placement in placements],
            "missing": [row["id"] for row in missing], "extra": extra}


def cached_unit(entry, rows):
    by_id = {row["id"]: row for row in rows}
    placements = []
    for stored in entry["placements"]:
        placement = {"row": by_id[stored["id"]], "code": bytes.fromhex(stored["code"]),
                     "asm": stored["asm"], "error": stored["error"]}
        if stored["flags"]:
            placement["flags"] = stored["flags"]
        placements.append(placement)
    return placements, [by_id[row_id] for row_id in entry["missing"]], entry["extra"]


def unit_data_summary(source, checks):
    return {"unit": source, "checked": sum(check["checked"] for check in checks),
            "unplaced": [check["unplaced"] for check in checks if check["unplaced"]],
            "mismatches": [mismatch for check in checks for mismatch in check["mismatches"]]}


def compose(reference, manifest, objects, unit_alternates=None, unit_function_flags=None, cache=None,
            data_report=None):
    """Unit ranges take compiled bytes, never reference bytes; reference ranges copy the original."""
    validate_manifest(reference, manifest)
    salt = compose_salt(reference, manifest) if cache is not None else None
    section = text_section(reference)
    original = reference.slice(section.offset, section.size)
    output = bytearray(section.size)
    by_source = defaultdict(list)
    for row in manifest["ranges"]:
        by_source[row["source"]].append(row)
    results, replacements = [], []
    reference_names = {symbol.name for symbol in reference.symbols if symbol.kind == 2}
    owner = {row["symbol"]: row["source"] for row in manifest["ranges"] if row["kind"] == "function"}
    for unit in manifest["units"]:
        source = unit["source"]
        alternates = (unit_alternates or {}).get(source)
        function_flags = (unit_function_flags or {}).get(source)
        key = (unit_compose_key(salt, by_source[source], objects[source], alternates, function_flags)
               if cache is not None else None)
        if cache is not None and cache.get(source, {}).get("key") == key and "data" in cache[source]:
            placements, missing, extra = cached_unit(cache[source], by_source[source])
            data = cache[source]["data"]
        else:
            checks = []
            placements, missing, extra = compose_unit(reference, source, by_source[source], objects[source],
                                                      reference_names, owner, alternates, function_flags,
                                                      checks)
            data = unit_data_summary(source, checks)
            if cache is not None:
                cache[source] = stored_unit(key, placements, missing, extra, data)
        if data_report is not None:
            data_report.append(data)
        for placement in placements:
            row, code, has_asm = placement["row"], placement["code"], placement["asm"]
            compiled_size = len(code)
            offset = row["address"] - section.address
            expected = original[offset:offset + row["size"]]
            placed = code[:row["size"]].ljust(row["size"], b"\0")
            output[offset:offset + row["size"]] = placed
            mode = "asm" if has_asm else source_mode(unit)
            result = {"id": row["id"], "symbol": row["symbol"], "source": source, "mode": mode,
                      "kind": row["kind"], "address": row["address"], "size": row["size"],
                      "exact": code == expected and not placement["error"],
                      "compiled_sha256": hashlib.sha256(code).hexdigest()}
            if placement.get("flags"):
                result["function_flags"] = list(placement["flags"])
            if placement["error"]:
                result["error"] = placement["error"]
            if compiled_size != row["size"]:
                result["compiled_size"] = compiled_size
            if not result["exact"]:
                result["first_difference"] = next((i for i, (a, b) in enumerate(zip(code, expected)) if a != b),
                                                  min(compiled_size, row["size"]))
            results.append(result)
            if not has_asm:
                replacements.append(Replacement(row["symbol"], offset, expected, placed))
        for row in missing:
            results.append({"id": row["id"], "symbol": row["symbol"], "source": source,
                            "mode": source_mode(unit), "kind": row["kind"],
                            "address": row["address"], "size": row["size"], "exact": False,
                            "first_difference": 0, "missing": True, "unlisted": extra,
                            "compiled_sha256": hashlib.sha256(bytes(row["size"])).hexdigest()})
    for row in manifest["reference_ranges"]:
        offset = row["address"] - section.address
        output[offset:offset + row["size"]] = original[offset:offset + row["size"]]
        results.append({"id": row["id"], "symbol": row["symbol"], "object": row["object"], "mode": "reference",
                        "kind": row["kind"], "address": row["address"], "size": row["size"], "exact": True,
                        "compiled_sha256": row["sha256"]})
    return original, bytes(output), replacements, sorted(results, key=lambda r: r["address"])
