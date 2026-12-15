#!/usr/bin/env python3
"""List what the scene script modules on the user's disc contain.

Each level's scripts are one relocatable MIPS module, SCRIPTCS/_GAMEREL/<LEVEL>.PS2,
loaded by ScriptEngine::AttachSceneScripts. This tool loads a module the way the
engine does, walks the script tables the engine walks (SCRIPTCREATOR,
STATECONTROLLER, FUNCTIONCONTROLLER) and reads the code for the engine calls,
messages, state changes and resource names of every script. The format is in
docs/internals/formats/script-modules.md.

Everything it writes is derived from the disc, so it goes under build/scripts/
and is never committed.
"""
import argparse
import bisect
import collections
import hashlib
import json
import re
import struct
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import disc  # noqa: E402

SCRIPTC = ROOT / 'src/engine/zstdlib/zscriptc.cpp'
OUTPUT = ROOT / 'build/scripts'
MODULE_DIRECTORY = 'SCRIPTCS/_GAMEREL/'

HEADER_SIZE = 16
CREATOR_SIZE = 0x38
STATE_SIZE = 0x20
FUNCTION_CONTROLLER_SIZE = 0xc

# RelocInfo.m_lType values AttachSceneScripts accepts. The shipped modules use
# only R_32, R_26, R_HI16 and R_LO16.
R_NONE, R_32, R_REL32, R_26, R_HI16, R_LO16, R_GPREL16, R_LITERAL = 0, 2, 3, 4, 5, 6, 7, 8

# The loader resolves a module's undefined symbols against its Symbols table.
# Here each one gets an address far outside any image, so a resolved address
# names the table and the entry it points at.
EXTERNAL_BASES = {
    'ScriptImports': 0x70000000,
    'SF': 0x71000000,
    'ISF': 0x72000000,
    'fptoui': 0x73000000,
    'memset': 0x74000000,
}
# What a mod module built with the script SDK imports from the level's module:
# the translator's runtime (tools/port/script_sdk.py finds it).
RUNTIME_IMPORTS = [
    '__ob_rt_frame', '__ob_rt_return', '__ob_rt_call', '__ob_rt_call_state', '__ob_rt_call_any',
    '__ob_rt_queue_call', '__ob_rt_check_timeout', '__ob_rt_alien_call', '__ob_rt_unwind',
    '__ob_rt_state_distance', '__ob_rt_free_async', '__ob_rt_copy_async', '__ob_rt_change_state_function',
    '__ob_rt_transition_function', '__ob_rt_change_state', '__ob_rt_transition',
]
for _index, _name in enumerate(RUNTIME_IMPORTS):
    EXTERNAL_BASES[_name] = 0x75000000 + _index * 0x00100000
EXTERNAL_SIZE = 0x00100000

PROPERTY_TYPES = ['byte', 'short', 'long', 'float', 'string', 'ref']
PROPERTY_END = 6
SAVED_STATIC_TYPES = ['raw', 'string', 'thread', 'stateref', 'eventref']
SAVED_STATIC_END = 5

# _ScriptState.m_pNextStateController: a script changes state by storing the
# new controller there.
NEXT_STATE_OFFSET = 0x1c

MESSAGE = ('message',)
MAXIMUM_VALUES = 8

CALLER_SAVED = {2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 24, 25}
ARGUMENT_1 = 5


def fail(message):
    sys.exit(f'script_explorer.py: {message}')


def word(data, offset):
    return struct.unpack_from('<I', data, offset)[0]


# Values that may differ between two paths and still mean something where
# they meet: GCC merges identical call tails, so one jalr can call either of two
# engine functions, and one SendCommand either of two messages. A base address
# that differs between paths is a combination no real path takes.
UNION_KINDS = {'interface', 'service', 'immediate'}


def merge_registers(left, right):
    """Where two paths meet: the values each register can still hold."""
    merged = {}
    for register, values in left.items():
        other = right.get(register)
        if other is None:
            continue
        if values == other:
            merged[register] = values
        elif all(value[0] in UNION_KINDS for value in values | other):
            combined = values | other
            if len(combined) <= MAXIMUM_VALUES:
                merged[register] = combined
    return merged


# ---------------------------------------------------------------------------
# Names from the engine sources

def message_tables(path=SCRIPTC):
    """The message trie ScriptEngine::GetRegisterZMessageID walks: Uniques and the ZScriptC_ZMessages nodes.

    Each node is (keys, entries); entry i belongs to keys[i] and is
    (m_lNextIndex, m_lUniqueText, m_lZMsgID).
    """
    text = path.read_text()
    uniques_body = text[text.index('static const char *Uniques['):]
    uniques_body = uniques_body[uniques_body.index('{') + 1:uniques_body.index('};')]
    uniques = re.findall(r'"([^"]*)"', uniques_body)
    indexes = {}
    for name, body in re.findall(r'static const ZScriptC_Indexes (Index\d+)\[\] = \{(.*?)\};', text):
        indexes[name] = [tuple(int(value) for value in entry)
                         for entry in re.findall(r'\{\s*(\d+),\s*(\d+),\s*(\d+)\s*\}', body)]
    table = text[text.index('static const ZScriptC_ZMessage ZScriptC_ZMessages[]'):]
    table = table[:table.index('};')]
    nodes = [(keys, indexes[index]) for keys, index in re.findall(r'\{\s*"([^"]*)",\s*(Index\d+)\s*\}', table)]
    return uniques, nodes


def message_names(path=SCRIPTC):
    """ZMSG id -> name: every name the message trie leads to."""
    uniques, nodes = message_tables(path)
    names = {}
    pending = [(0, '')]
    while pending:
        node, prefix = pending.pop()
        keys, entries = nodes[node]
        for character, (next_index, unique, message) in zip(keys, entries):
            name = prefix + character
            if unique:
                name += uniques[unique - 1]
            if message:
                names[message] = name
            if next_index:
                pending.append((next_index, name))
    return names


def service_names(path=SCRIPTC):
    """The SF table's entries in order, from _SCRIPTFUNCTIONS."""
    text = path.read_text()
    body = text[text.index('struct _SCRIPTFUNCTIONS {'):]
    body = body[:body.index('};')]
    return re.findall(r'\(\*(\w+)\)', body)


def interface_names():
    import script_thunks
    _, interfaces = script_thunks.load_interfaces()
    return [interface['name'] for interface in interfaces]


class Names:
    def __init__(self):
        self.messages = message_names()
        self.services = service_names()
        self.interfaces = interface_names()

    def message(self, value):
        return self.messages.get(value, f'msg_{value:#x}')


# ---------------------------------------------------------------------------
# Loading

class Module:
    """A script module relocated to address 0, so every pointer is an image offset."""

    def __init__(self, name, data):
        self.name = name
        if len(data) < HEADER_SIZE:
            fail(f'{name}: {len(data)} bytes is shorter than the header')
        self.scripts_offset, self.code_size, self.gp_start, self.alignment = struct.unpack_from('<4I', data, 0)
        self.image = bytearray(data[HEADER_SIZE:HEADER_SIZE + self.code_size])
        position = HEADER_SIZE + self.code_size
        count = word(data, position)
        self.symbol_offsets = struct.unpack_from(f'<{count}I', data, position + 4)
        self.symbols = list(self.symbol_offsets)
        position += 4 + 4 * count
        self.externals = {}
        self.import_layout = []
        self.external_bases = EXTERNAL_BASES.copy()
        import_count = word(data, position)
        position += 4
        for _ in range(import_count):
            index, length = struct.unpack_from('<2I', data, position)
            symbol = data[position + 8:position + 8 + length].split(b'\0')[0].decode('ascii')
            if symbol.startswith('@'):
                # A mod module's reference into the level's module.
                self.external_bases[symbol] = 0x7a000000 + int(symbol[1:], 16)
            if symbol not in self.external_bases:
                fail(f'{name}: the engine cannot resolve the import {symbol}')
            self.externals[index] = symbol
            self.import_layout.append((index, length, symbol))
            self.symbols[index] = self.external_bases[symbol]
            position += 8 + length
        self.external_names = {base: symbol for symbol, base in self.external_bases.items()}
        self.external_starts = sorted(self.external_names)
        self.relocations = []
        relocation_count = word(data, position)
        position += 4
        for _ in range(relocation_count):
            self.relocations.append(struct.unpack_from('<3I', data, position))
            position += 12
        if position != len(data):
            fail(f'{name}: {len(data) - position} bytes follow the relocations')
        self.pointers = {}
        self.calls = {}
        self.addresses = {}
        self.high_parts = {}
        self.relocate()

    def relocate(self):
        """Apply the relocations exactly as AttachSceneScripts does, with the image at 0."""
        high = None
        high_symbol = None
        for symbol, offset, kind in self.relocations:
            if offset >= self.code_size:
                fail(f'{self.name}: relocation at {offset:#x} is outside the image')
            target = self.symbols[symbol]
            if kind == R_NONE:
                continue
            if kind == R_32:
                value = (word(self.image, offset) + target) & 0xffffffff
                struct.pack_into('<I', self.image, offset, value)
                self.pointers[offset] = value
            elif kind == R_26:
                instruction = word(self.image, offset) & 0xfc000000
                struct.pack_into('<I', self.image, offset, instruction | ((target >> 2) & 0x3ffffff))
                self.calls[offset] = target
            elif kind == R_HI16:
                if high is not None:
                    fail(f'{self.name}: two HI16 relocations in a row at {offset:#x}')
                high, high_symbol = offset, symbol
            elif kind == R_LO16:
                if high is None or symbol != high_symbol:
                    fail(f'{self.name}: LO16 at {offset:#x} has no matching HI16')
                upper = struct.unpack_from('<H', self.image, high)[0]
                lower = struct.unpack_from('<H', self.image, offset)[0]
                address = (target + ((upper << 16) | lower)) & 0xffffffff
                # The instruction adds the low half signed, so a set bit 15
                # carries into the high half.
                carried = (address + 0x8000) & 0xffffffff if address & 0x8000 else address
                struct.pack_into('<H', self.image, offset, address & 0xffff)
                struct.pack_into('<H', self.image, high, carried >> 16)
                self.addresses[offset] = address
                self.high_parts[high] = address
                high = None
            else:
                fail(f'{self.name}: relocation type {kind} at {offset:#x} is not supported by the engine')
        if high is not None:
            fail(f'{self.name}: HI16 at {high:#x} has no LO16')

    def word(self, offset):
        return word(self.image, offset)

    def half(self, offset):
        return struct.unpack_from('<H', self.image, offset)[0]

    def external(self, address):
        """(table, byte offset) for an address inside an imported symbol, else None."""
        index = bisect.bisect_right(self.external_starts, address) - 1
        if index >= 0:
            base = self.external_starts[index]
            if address - base < EXTERNAL_SIZE:
                return self.external_names[base], address - base
        return None

    def string_at(self, offset, limit=512):
        """The NUL-terminated text at offset, or None if it is not printable text."""
        if not 0 <= offset < self.code_size:
            return None
        end = self.image.find(b'\0', offset, min(self.code_size, offset + limit))
        if end <= offset + 1:
            return None
        text = bytes(self.image[offset:end])
        if not all(0x20 <= byte < 0x7f or byte in (9, 10, 13) for byte in text):
            return None
        return text.decode('ascii')


def load_disc_modules(iso, wanted=None):
    """{module name: bytes} for the script modules on the disc."""
    modules = {}
    with open(iso, 'rb') as stream:
        for path, extent, size in disc.walk(stream):
            upper = path.upper()
            if not (upper.startswith(MODULE_DIRECTORY) and upper.endswith('.PS2')):
                continue
            name = upper[len(MODULE_DIRECTORY):-len('.PS2')]
            if wanted and name not in wanted:
                continue
            modules[name] = disc.read_sectors(stream, extent, size)
    if not modules:
        fail(f'no script modules under {MODULE_DIRECTORY} on {iso}')
    return dict(sorted(modules.items()))


# ---------------------------------------------------------------------------
# Script tables

class Explorer:
    """The scripts, states and functions of one module, and what their code does."""

    def __init__(self, module, names):
        self.module = module
        self.names = names
        self.creators = self.read_creators()
        self.text_start = self.find_text_start()
        self.code_regions = self.find_code_regions()
        self.function_controllers = {}
        self.states = {}
        self.virtual_tables = {}
        self.read_states()
        self.functions = {}
        self.read_functions()
        self.analyse()
        self.assign_owners()

    # Tables -------------------------------------------------------------

    def is_code(self, address):
        index = bisect.bisect_right(self.code_regions, (address, self.module.code_size)) - 1
        return index >= 0 and self.code_regions[index][0] <= address < self.code_regions[index][1]

    def is_data(self, address):
        return 0 <= address < self.module.code_size and not self.is_code(address)

    def data_ranges(self):
        start = 0
        for code_start, code_end in self.code_regions:
            yield start, code_start
            start = code_end
        yield start, self.module.code_size

    def is_data_pointer(self, offset):
        value = self.module.pointers.get(offset)
        return value is not None and self.is_data(value)

    def is_code_pointer(self, offset):
        value = self.module.pointers.get(offset)
        return value is not None and self.is_code(value)

    def read_creators(self):
        module = self.module
        creators = []
        # Entry 0 is not a script: InitializeScripts and FindScript start at 1.
        index = 1
        while True:
            offset = module.scripts_offset + 4 * index
            address = module.word(offset)
            if not address:
                break
            if offset not in module.pointers or address + CREATOR_SIZE > module.code_size:
                fail(f'{module.name}: script table entry {index} is not a pointer to a script')
            fields = struct.unpack_from('<14I', module.image, address)
            name = module.string_at(fields[0]) or f'script_{address:#x}'
            # FindScript takes the first script of a name, so a later one with
            # the same name (an original a mod replaces) is never used.
            if any(creator['name'].lower() == name.lower() for creator in creators):
                name += ' (replaced)'
            creators.append({
                'address': address,
                'name': name,
                'script_variables': fields[1],
                'state_variables': fields[2],
                'root_state': fields[3],
                'base': fields[4] or None,
                'states_table': fields[5] or None,
                'callbacks': {
                    'ProcessMessage': fields[6] or None,
                    'Initialize': fields[7] or None,
                    'Imports': fields[9] or None,
                    'StaticImports': fields[10] or None,
                    'UnpackResources': fields[11] or None,
                    'UnpackStaticResources': fields[12] or None,
                },
                'saved_statics': self.read_saved_statics(fields[8]),
                'properties': self.read_properties(fields[13]),
            })
            index += 1
        return creators

    def read_properties(self, address):
        """The SCRIPTIMPORT list: the values a level gives each instance of the script."""
        properties = []
        if not address:
            return properties
        while address + 2 <= self.module.code_size:
            value = self.module.half(address)
            kind, amount = value & 7, value >> 3
            if kind == PROPERTY_END:
                break
            if kind >= len(PROPERTY_TYPES):
                fail(f'{self.module.name}: property type {kind} at {address:#x}')
            properties.append({'type': PROPERTY_TYPES[kind], 'count': amount})
            address += 2
        return properties

    def read_saved_statics(self, address):
        statics = []
        if not address:
            return statics
        while address + 8 <= self.module.code_size:
            value = self.module.word(address)
            kind, size = value & 0xff, value >> 8
            if kind == SAVED_STATIC_END:
                break
            if kind >= len(SAVED_STATIC_TYPES):
                fail(f'{self.module.name}: saved static type {kind} at {address:#x}')
            statics.append({'type': SAVED_STATIC_TYPES[kind], 'size': size, 'address': self.module.word(address + 4)})
            address += 8
        return statics

    def find_text_start(self):
        """The data comes first and the code after it; the lowest code address splits them."""
        module = self.module
        starts = list(module.calls.values()) + list(module.calls) + list(module.addresses) + list(module.high_parts)
        for creator in self.creators:
            starts += [value for value in creator['callbacks'].values() if value]
        starts = [value for value in starts if value < module.code_size]
        if not starts:
            fail(f'{module.name}: no code found')
        start = min(starts)
        # The first relocation may be a call inside a function reached only
        # through its controller. Follow the contiguous stack saves back to
        # the frame allocation and require a relocated pointer to that entry.
        cursor = start
        while cursor >= 4:
            word = module.word(cursor - 4)
            if word >> 26 not in (0x1f, 0x2b, 0x39, 0x3d, 0x3f) or (word >> 21) & 31 != 29:
                break
            cursor -= 4
        entry = cursor - 4
        if entry >= 0 and module.word(entry) & 0xffff8000 == 0x27bd8000 and entry in module.pointers.values():
            return entry
        return start

    def find_code_regions(self):
        """Where the code is: from the first code up to the next pointer word, and so on.

        The shipped modules are their data followed by their code. A module the
        script SDK linked has more after that, so the image can alternate; a
        word the loader relocates as a whole pointer is always data.
        """
        module = self.module
        data_sites = sorted(module.pointers)
        code_sites = sorted(set(module.calls) | set(module.addresses) | set(module.high_parts))
        entries = sorted(set(value for value in module.calls.values() if value < module.code_size))
        regions = []
        start = self.text_start
        while start < module.code_size:
            index = bisect.bisect_right(data_sites, start)
            end = data_sites[index] if index < len(data_sites) else module.code_size
            if end < module.code_size:
                # Read-only data can sit between the last function and the
                # first pointer: the code ends after its last jump.
                last = bisect.bisect_left(code_sites, end) - 1
                floor = code_sites[last] if last >= 0 and code_sites[last] >= start else start
                for offset in range(end - 4, floor - 4, -4):
                    value = module.word(offset)
                    if (value & 0xfc1fffff) == 0x08 or (value >> 26) == 0x02:
                        end = offset + 8
                        break
            regions.append((start, end))
            index = bisect.bisect_left(code_sites, end)
            if index == len(code_sites):
                break
            following = code_sites[index]
            # The region begins at the first function entry before its first relocated instruction.
            first = bisect.bisect_left(entries, end)
            candidates = [entry for entry in entries[first:] if entry <= following]
            if candidates:
                start = candidates[0]
            else:
                start = following
                while start - 4 >= end and (module.word(start) & 0xffff8000) != 0x27bd8000:
                    start -= 4
        return regions

    def function_controller_shape(self, address):
        module = self.module
        if address % 4 or not (self.is_data(address) and self.is_data(address + FUNCTION_CONTROLLER_SIZE - 1)):
            return False
        if not self.is_code_pointer(address):
            return False
        if address + 4 in module.pointers:
            return False
        strings = module.word(address + 8)
        return strings == 0 or self.is_data_pointer(address + 8)

    def state_shape(self, address):
        module = self.module
        if address % 4 or not (self.is_data(address) and self.is_data(address + STATE_SIZE - 1)):
            return False
        for field in (0, 4, 8):
            target = module.word(address + field)
            if (target or address + field in module.pointers) and not self.is_level_pointer(address + field) and \
                    not (self.is_data_pointer(address + field) and self.function_controller_shape(target)):
                return False
        handler = module.word(address + 12)
        if handler and not (self.is_code_pointer(address + 12) or self.is_level_pointer(address + 12)):
            return False
        for field in (16, 24, 28):
            if module.word(address + field) and not (self.is_data_pointer(address + field) or
                                                     self.is_level_pointer(address + field)):
                return False
        return address + 20 not in module.pointers

    def is_level_pointer(self, offset):
        """A mod module's pointer into the level's module, through an @offset import."""
        value = self.module.pointers.get(offset)
        located = self.module.external(value) if value is not None else None
        return bool(located and located[0].startswith('@'))

    def read_function_controller(self, address):
        if address in self.function_controllers:
            return self.function_controllers[address]
        module = self.module
        controller = {
            'address': address,
            'entry': module.word(address),
            'input_size': module.half(address + 4),
            'data_size': module.half(address + 6),
            'roles': [],
            'owner': None,
        }
        self.function_controllers[address] = controller
        return controller

    def read_table(self, address, shape):
        entries = []
        while self.is_data(address) and address in self.module.pointers:
            target = self.module.word(address)
            if not shape(target):
                break
            entries.append(target)
            address += 4
        return entries

    def standalone_run_states(self, candidates):
        """Run-only states outside a creator's hierarchy, used as state-change targets."""
        import rabbitizer
        module = self.module

        def instruction_at(site):
            return rabbitizer.Instruction(module.word(site), vram=site, category=rabbitizer.InstrCategory.R5900)

        possible = {address for address in candidates if self.is_data_pointer(address)
                    and not any(module.image[address + 4:address + STATE_SIZE])}
        found = set()
        for offset, address in module.addresses.items():
            if address not in possible or address in found:
                continue
            load = instruction_at(offset)
            if load.getOpcodeName() != 'addiu':
                continue
            if self.is_code(offset - 4):
                previous = instruction_at(offset - 4)
                if previous.isBranch() or previous.isJump():
                    continue
            # Follow the materialized address through this straight-line block.
            # A pointer to a function controller alone could also be a table.
            register = load.rt
            site = offset + 4
            while self.is_code(site):
                instruction = instruction_at(site)
                if instruction.getOpcodeName() == 'sw' and instruction.rt == register and \
                        instruction.getProcessedImmediate() == NEXT_STATE_OFFSET:
                    found.add(address)
                    break
                if instruction.getDestinationGpr() == register or instruction.isBranch() or instruction.isJump():
                    break
                site += 4
        return found

    def read_states(self):
        module = self.module
        roots = {}
        for creator in self.creators:
            root = creator['root_state']
            if not self.state_shape(root):
                fail(f'{module.name}: {creator["name"]} has no root state at {root:#x}')
            roots[root] = creator
        known = set(roots)
        for creator in self.creators:
            if creator['states_table']:
                creator['virtual_states'] = self.read_table(creator['states_table'], self.state_shape)
                known.update(creator['virtual_states'])
            else:
                creator['virtual_states'] = []
        # States reach their script through m_pParent: a nested state points to
        # the state around it, and a derived script's root to its base's root.
        candidates = [address for start, end in self.data_ranges() for address in range(start, end, 4)
                      if self.state_shape(address)]
        # The shared, parentless state has only a run controller. Scripts take
        # its address to request a state change, but no creator lists it. Its
        # run callback can be a leaf with no stack prologue.
        known.update(self.standalone_run_states(candidates))
        changed = True
        while changed:
            changed = False
            for address in candidates:
                if address not in known and module.word(address + 24) in known:
                    known.add(address)
                    changed = True
        for address in sorted(known):
            # A mod module's state can point into the level's module (an
            # inherited function, the base's root); those count as absent here.
            fields = [value if value < module.code_size else 0
                      for value in struct.unpack_from('<8I', module.image, address)]

            def controller_pointer(index):
                value = fields[index]
                # A relocation can point at the first controller in the image.
                return value if value or module.pointers.get(address + 4 * index) == 0 else None

            state = {
                'address': address,
                'run': controller_pointer(0),
                'enter': controller_pointer(1),
                'destroy': controller_pointer(2),
                'handler': fields[3] or None,
                'functions_table': fields[4] or None,
                'level': fields[5] & 0xffff,
                'script_level': fields[5] >> 16,
                'parent': fields[6] or None,
                'owner': None,
                'name': None,
            }
            self.states[address] = state
        for address, state in self.states.items():
            owner = address
            while owner is not None and owner not in roots:
                owner = self.states[owner]['parent'] if owner in self.states else None
            state['owner'] = roots[owner]['name'] if owner is not None else None
        # States are numbered in tree order: each state's children, in address
        # order, follow it.
        children = collections.defaultdict(list)
        for address in sorted(self.states):
            children[self.states[address]['parent']].append(address)
        for creator in self.creators:
            root = creator['root_state']
            self.states[root]['name'] = f'{creator["name"]}:root'
            number = 0
            pending = list(reversed(children[root]))
            while pending:
                address = pending.pop()
                if self.states[address]['owner'] != creator['name']:
                    continue
                number += 1
                self.states[address]['name'] = f'{creator["name"]}:state{number}'
                pending.extend(reversed(children[address]))
        for state in self.states.values():
            if state['name'] is None:
                state['name'] = f'state_{state["address"]:#x}'
            for role in ('enter', 'run', 'destroy'):
                if state[role] is not None:
                    controller = self.read_function_controller(state[role])
                    controller['roles'].append(f'{state["name"]}.{role}')
                    controller['owner'] = controller['owner'] or state['owner']
            table = state['functions_table']
            if table and table not in self.virtual_tables:
                self.virtual_tables[table] = self.read_table(table, self.function_controller_shape)
        for creator in self.creators:
            table = self.states[creator['root_state']]['functions_table']
            creator['functions_table'] = table
            for slot, address in enumerate(self.virtual_tables.get(table, [])):
                controller = self.read_function_controller(address)
                controller['roles'].append(f'{creator["name"]}:F{slot}')
                if controller['owner'] is None:
                    controller['owner'] = self.inherited_owner(creator, address)
        # A few states carry a functions table of their own.
        for state in self.states.values():
            for slot, address in enumerate(self.virtual_tables.get(state['functions_table'], [])):
                controller = self.read_function_controller(address)
                if not controller['roles']:
                    controller['roles'].append(f'{state["name"]}.F{slot}')
                    controller['owner'] = controller['owner'] or state['owner']

    def inherited_owner(self, creator, controller):
        """The base-most script whose own functions table has this function."""
        owner = creator['name']
        base = self.creator_at(creator['base'])
        while base is not None:
            if controller in self.virtual_tables.get(self.states[base['root_state']]['functions_table'], []):
                owner = base['name']
            base = self.creator_at(base['base'])
        return owner

    def creator_at(self, address):
        for creator in self.creators:
            if creator['address'] == address:
                return creator
        return None

    def virtual_slot_fits(self, creator, slot, minimum):
        """Check the slot in every state table reachable by this creator or a derived one."""
        addresses = {creator['address']}
        while True:
            derived = {item['address'] for item in self.creators if item['base'] in addresses}
            if derived <= addresses:
                break
            addresses.update(derived)
        creators = [item for item in self.creators if item['address'] in addresses]
        tables = {item['functions_table'] for item in creators}
        if not tables or None in tables or 0 in tables:
            return False
        owners = {item['name'] for item in creators}
        tables.update(state['functions_table'] for state in self.states.values()
                      if state['owner'] in owners and state['functions_table'])
        for address in tables:
            table = self.virtual_tables.get(address, ())
            if not 0 <= slot < len(table) or self.function_controllers[table[slot]]['input_size'] < minimum:
                return False
        return True

    # Code ---------------------------------------------------------------

    def read_functions(self):
        """Every code entry point: script functions, message handlers, callbacks and call targets."""
        def add(entry, role=None):
            if not self.is_code(entry):
                return
            function = self.functions.setdefault(entry, {'entry': entry, 'roles': [], 'owner': None})
            if role:
                function['roles'].append(role)
        for controller in self.function_controllers.values():
            for role in controller['roles']:
                add(controller['entry'], role)
        for state in self.states.values():
            if state['handler']:
                add(state['handler'], f'{state["name"]}.messages')
        for creator in self.creators:
            for callback, entry in creator['callbacks'].items():
                if entry:
                    add(entry, f'{creator["name"]}.{callback}')
        # Every jal and j target is an entry: a j is a tail call, and GCC's block
        # ordering often ends a function with a branch rather than a return.
        for target in self.module.calls.values():
            add(target)
        # Script functions that only a script call names: their controllers
        # are in the data, found by shape. Any other code pointer in the data
        # that lands on a prologue is a function too; the rest are jump tables.
        for address in (address for start, end in self.data_ranges() for address in range(start, end, 4)):
            if address in self.function_controllers or address in self.states:
                continue
            if self.function_controller_shape(address) and self.is_prologue(self.module.word(address)):
                self.read_function_controller(address)
                add(self.module.word(address))
        for offset, value in self.module.pointers.items():
            if self.is_data(offset) and self.is_code(value) and self.is_prologue(value):
                add(value)
        entries = sorted(self.functions)
        for start, end in self.code_regions:
            region = entries[bisect.bisect_left(entries, start):bisect.bisect_left(entries, end)]
            for entry, following in zip(region, region[1:] + [end]):
                self.functions[entry]['end'] = following

    def is_prologue(self, entry):
        """addiu $sp, $sp, -N: how every function with a frame starts."""
        return self.is_code(entry) and (self.module.word(entry) & 0xffff8000) == 0x27bd8000

    def analyse(self):
        import rabbitizer
        for function in self.functions.values():
            function.update(self.read_code(rabbitizer, function['entry'], function['end'],
                                           is_handler=any(role.endswith('.messages') or role.endswith('.ProcessMessage')
                                                          for role in function['roles'])))
        for controller in self.function_controllers.values():
            if not controller['roles']:
                controller['roles'].append(f'function_{controller["address"]:#x}')
            function = self.functions.get(controller['entry'])
            if function is not None:
                function['controller'] = controller['address']
                for role in controller['roles']:
                    if role not in function['roles']:
                        function['roles'].append(role)

    def read_code(self, rabbitizer, start, end, is_handler):
        """What one function does, from a forward pass over its basic blocks.

        Register values (an address, an immediate, an engine table entry, the
        message being handled) flow along the branches. Each register holds the
        set of values its paths give it: GCC merges the tails of two calls to
        different engine functions into one jalr, which then calls either. A
        register some path knows nothing about is unknown. The facts come from
        a last pass with each block's settled entry values.
        """
        module = self.module
        instructions = {}
        for offset in range(start, end, 4):
            instructions[offset] = rabbitizer.Instruction(module.word(offset), vram=offset,
                                                          category=rabbitizer.InstrCategory.R5900)
        leaders = {start}
        successors = {}
        for offset, instruction in instructions.items():
            if not (instruction.isBranch() or instruction.isJump()) or instruction.doesLink():
                continue
            leaders.add(offset + 8)
            targets = []
            if instruction.isBranch():
                target = instruction.getBranchVramGeneric()
                if start <= target < end:
                    leaders.add(target)
                    targets.append(target)
            if not (instruction.isUnconditionalBranch() or instruction.isJump()):
                targets.append(offset + 8)
            successors[offset] = targets
        blocks = sorted(leader for leader in leaders if leader < end)
        block_ends = {}
        for index, leader in enumerate(blocks):
            block_end = blocks[index + 1] if index + 1 < len(blocks) else end
            block_ends[leader] = block_end
        # A message handler is ProcessMessage(pSS, msg, pData): the message arrives in $a1.
        entry_state = {ARGUMENT_1: frozenset([MESSAGE])} if is_handler else {}
        states = {start: entry_state}
        jump_states = []
        pending = [start]
        visits = collections.Counter()
        while pending:
            leader = pending.pop()
            visits[leader] += 1
            if visits[leader] > 64:
                continue
            registers = dict(states[leader])
            exits = self.run_block(instructions, leader, block_ends[leader], registers, None, is_handler, successors)
            for target, state in exits:
                if target is None:
                    jump_states.append(state)
                    continue
                if target not in block_ends:
                    continue
                if target not in states:
                    states[target] = dict(state)
                    pending.append(target)
                else:
                    merged = merge_registers(states[target], state)
                    if merged != states[target]:
                        states[target] = merged
                        pending.append(target)
        # Blocks reached only through a jump table start from what the
        # registers held at the indirect jump.
        fallback = {}
        if jump_states:
            fallback = jump_states[0]
            for state in jump_states[1:]:
                fallback = merge_registers(fallback, state)
        facts = {
            'interfaces': collections.Counter(),
            'services': collections.Counter(),
            'calls': collections.Counter(),
            'memset': 0,
            'strings': [],
            'state_references': set(),
            'state_changes': set(),
            'function_references': set(),
            'messages_handled': set(),
            'messages_sent': set(),
            'unresolved_tables': 0,
            'indirect_calls': 0,
            'call_sites': {},
        }
        for leader in blocks:
            registers = dict(states.get(leader, fallback))
            self.run_block(instructions, leader, block_ends[leader], registers, facts, is_handler, successors)
        for key in ('state_references', 'state_changes', 'function_references', 'messages_handled', 'messages_sent'):
            facts[key] = sorted(facts[key])
        return facts

    def run_block(self, instructions, leader, block_end, registers, facts, is_handler, successors):
        """Step through one block; returns (successor, registers) pairs, None for an indirect jump."""
        offset = leader
        while offset < block_end:
            instruction = instructions[offset]
            name = instruction.getOpcodeName()
            delay = instructions.get(offset + 4) if instruction.hasDelaySlot() else None
            if instruction.doesLink():
                if delay is not None:
                    self.step(delay, offset + 4, registers, facts, is_handler)
                if facts is not None:
                    self.record_call(instruction, offset, registers, facts)
                for register in CALLER_SAVED:
                    registers.pop(register, None)
                offset += 8
                continue
            if instruction.isBranch() or instruction.isJump():
                # The branch reads its operands before the delay slot runs.
                self.step(instruction, offset, registers, facts, is_handler)
                before_delay = dict(registers)
                if delay is not None:
                    self.step(delay, offset + 4, registers, facts, is_handler)
                if name == 'j' and facts is not None:
                    target = self.module.calls.get(offset)
                    if target in self.functions:
                        facts['calls'][target] += 1
                if instruction.isJrRa() or name == 'j':
                    return []
                if name == 'jr':
                    targets = self.jump_table_targets(registers.get(instruction.rs.value, ()), instructions)
                    if not targets:
                        if facts is not None:
                            facts['unresolved_tables'] += 1
                        return [(None, registers)]
                    if facts is not None and is_handler:
                        self.note_switch(registers, registers.get(instruction.rs.value, ()), facts)
                    return [(target, dict(registers)) for target in targets]
                exits = []
                for target in successors.get(offset, []):
                    # A likely branch runs its delay slot only when taken.
                    taken = target != offset + 8
                    state = before_delay if instruction.isBranchLikely() and not taken else registers
                    exits.append((target, dict(state)))
                return exits
            self.step(instruction, offset, registers, facts, is_handler)
            offset += 4
        return [(block_end, registers)]

    def jump_table_targets(self, values, instructions):
        """The case labels of a switch: lw $t, %lo(table)($at); jr $t reads a table of code pointers."""
        targets = []
        for value in values:
            if value[0] != 'table' or not self.is_data(value[1]):
                return []
            address = value[1]
            while address in self.module.pointers and self.module.word(address) in instructions:
                if self.module.word(address) not in targets:
                    targets.append(self.module.word(address))
                address += 4
        return targets

    def note_switch(self, registers, tables, facts):
        """Messages a handler's jump table dispatches; the cases that reach the default are not handled."""
        for base, count in registers.get('switch', ()):
            for value in tables:
                address = value[1]
                entries = [self.module.word(address + 4 * index) for index in range(count)]
                default = collections.Counter(entries).most_common(1)[0][0] if entries else None
                for index, entry in enumerate(entries):
                    if entry != default:
                        facts['messages_handled'].add((base + index) & 0xffff)

    def record_call(self, instruction, offset, registers, facts):
        module = self.module
        if instruction.getOpcodeName() == 'jal':
            target = module.calls.get(offset)
            if target is None:
                return
            located = module.external(target)
            if located and located[0] == 'memset':
                facts['memset'] += 1
            elif target in self.functions:
                facts['calls'][target] += 1
            return
        found = registers.get(instruction.rs.value, ())
        facts['call_sites'][offset] = sorted(
            self.interface_name(value[1]) if value[0] == 'interface' else self.service_name(value[1])
            for value in found if value[0] in ('interface', 'service'))
        if not any(value[0] in ('interface', 'service') for value in found):
            # A call through a pointer the script reads at run time, such as
            # the next handler in a message chain.
            facts['indirect_calls'] += 1
        for value in found:
            if value[0] == 'interface':
                facts['interfaces'][value[1]] += 1
            elif value[0] == 'service':
                facts['services'][value[1]] += 1
                service = self.names.services[value[1]] if value[1] < len(self.names.services) else ''
                if service in ('SendCommand', 'SendScriptCommand'):
                    for message in registers.get(ARGUMENT_1, ()):
                        if message[0] == 'immediate':
                            facts['messages_sent'].add(message[1] & 0xffff)

    def note_address(self, facts, address, loads_word):
        """An address the code computes, or loads a word from when loads_word is set."""
        if facts is None:
            return
        module = self.module
        if address in self.states:
            facts['state_references'].add(address)
        elif address in self.function_controllers or (
                self.is_data(address) and self.function_controller_shape(address)
                and module.word(address) in self.functions):
            facts['function_references'].add(address)
        elif self.is_data(address):
            if loads_word:
                strings = self.strings_at(module.word(address)) if address in module.pointers else []
            else:
                strings = self.strings_at(address)
            for text in strings:
                if text not in facts['strings']:
                    facts['strings'].append(text)

    def loaded(self, address):
        """The register value a word load from address gives."""
        located = self.module.external(address)
        if located:
            table, offset = located
            if table == 'ScriptImports':
                return ('interface', offset // 4)
            if table == 'SF':
                return ('service', offset // 4)
            return ('external', table)
        return ('loaded', address)

    def step(self, instruction, offset, registers, facts, is_handler):
        """Track the few register values the report needs through one instruction."""
        module = self.module
        name = instruction.getOpcodeName()
        destination = instruction.getDestinationGpr()
        destination = destination.value if destination is not None else None

        def values(register):
            return registers.get(register.value, frozenset())

        def single(register):
            found = values(register)
            return next(iter(found)) if len(found) == 1 else None

        def assign(register, found):
            if found:
                registers[register] = frozenset(found)
            else:
                registers.pop(register, None)

        if offset in module.addresses:
            address = module.addresses[offset]
            if instruction.doesLoad():
                # A float or other non-word load reads a constant, not text.
                if name in ('lw', 'ld'):
                    self.note_address(facts, address, True)
                if destination is not None:
                    assign(destination, [self.loaded(address)])
            elif not instruction.doesStore() and destination is not None:
                self.note_address(facts, address, False)
                assign(destination, [('address', address)])
            return
        if offset in module.high_parts:
            assign(instruction.rt.value, [('high', module.high_parts[offset])])
            return
        if name in ('addiu', 'daddiu', 'ori') and instruction.rs.value == 0:
            assign(instruction.rt.value, [('immediate', instruction.getProcessedImmediate())])
            return
        if name in ('lw', 'ld') and values(instruction.rs) \
                and all(value[0] == 'address' for value in values(instruction.rs)):
            found = []
            for value in values(instruction.rs):
                address = value[1] + instruction.getProcessedImmediate()
                self.note_address(facts, address, True)
                found.append(self.loaded(address))
            assign(instruction.rt.value, found)
            return
        if name in ('lw', 'ld') and values(instruction.rs) \
                and all(value[0] == 'indexed' for value in values(instruction.rs)):
            # A load from table + index: a jump table or a table of pointers.
            found = []
            for value in values(instruction.rs):
                address = value[1] + instruction.getProcessedImmediate()
                self.note_address(facts, address, True)
                found.append(('table', address))
            assign(instruction.rt.value, found)
            return
        if name in ('daddu', 'addu', 'or') and destination is not None:
            if instruction.rt.value == 0:
                assign(destination, values(instruction.rs))
            elif instruction.rs.value == 0:
                assign(destination, values(instruction.rt))
            else:
                bases = [value for register in (instruction.rs, instruction.rt) for value in values(register)
                         if value[0] == 'address']
                assign(destination, [('indexed', value[1]) for value in bases])
            return
        if is_handler and name == 'andi' and instruction.getProcessedImmediate() == 0xffff:
            assign(instruction.rt.value, [MESSAGE] if single(instruction.rs) == MESSAGE else [])
            return
        if is_handler and name in ('addiu', 'daddiu') and single(instruction.rs) == MESSAGE:
            assign(instruction.rt.value, [('message_offset', -instruction.getProcessedImmediate())])
            return
        if is_handler and name == 'sltiu' and single(instruction.rs) \
                and single(instruction.rs)[0] == 'message_offset':
            registers.pop(instruction.rt.value, None)
            registers['switch'] = frozenset([(single(instruction.rs)[1], instruction.getProcessedImmediate())])
            return
        if is_handler and name in ('beq', 'bne') and facts is not None:
            for left, right in ((instruction.rs, instruction.rt), (instruction.rt, instruction.rs)):
                if single(left) == MESSAGE:
                    for value in values(right):
                        if value[0] == 'immediate':
                            facts['messages_handled'].add(value[1] & 0xffff)
            return
        if name == 'sw' and instruction.getProcessedImmediate() == NEXT_STATE_OFFSET:
            if facts is not None:
                for value in values(instruction.rt):
                    if value[0] == 'address' and value[1] in self.states:
                        facts['state_changes'].add(value[1])
            return
        if destination is not None and not instruction.doesStore():
            registers.pop(destination, None)

    def strings_at(self, address):
        """The text an address names: a string, or the strings of a pointer table."""
        text = self.module.string_at(address)
        if text is not None:
            return [text]
        strings = []
        while address in self.module.pointers and len(strings) < 64:
            text = self.module.string_at(self.module.word(address))
            if text is None:
                break
            strings.append(text)
            address += 4
        return strings

    # Ownership ----------------------------------------------------------

    def assign_owners(self):
        """Give every function a script: from its role, or from the scripts that call it."""
        for controller in self.function_controllers.values():
            function = self.functions.get(controller['entry'])
            if function is not None and controller['owner']:
                function['owner'] = controller['owner']
        for state in self.states.values():
            if state['handler'] in self.functions:
                self.functions[state['handler']]['owner'] = state['owner']
        for creator in self.creators:
            for entry in creator['callbacks'].values():
                if entry in self.functions:
                    self.functions[entry]['owner'] = creator['name']
        # A function referenced only from one script's code belongs to it; one
        # called from several scripts is shared, which is how the runtime
        # helpers linked into every module show up.
        callers = collections.defaultdict(set)
        for function in self.functions.values():
            for target in function['calls']:
                callers[target].add(function['entry'])
            for controller in function['function_references']:
                entry = self.function_controllers[controller]['entry'] if controller in self.function_controllers \
                    else self.module.word(controller)
                callers[entry].add(function['entry'])
        reached = collections.defaultdict(set)
        for function in self.functions.values():
            if function['owner']:
                pending = [function['entry']]
                seen = set()
                while pending:
                    entry = pending.pop()
                    if entry in seen:
                        continue
                    seen.add(entry)
                    reached[entry].add(function['owner'])
                    current = self.functions.get(entry)
                    if current is None:
                        continue
                    pending.extend(target for target in current['calls'] if not self.functions[target]['owner'])
                    for controller in current['function_references']:
                        target = self.module.word(controller)
                        if target in self.functions and not self.functions[target]['owner']:
                            pending.append(target)
        for entry, function in self.functions.items():
            if function['owner']:
                continue
            owners = reached.get(entry, set())
            if len(owners) == 1:
                function['owner'] = next(iter(owners))
            elif owners:
                function['owner'] = None
                function['shared_by'] = sorted(owners)
            function['callers'] = len(callers.get(entry, ()))
        for controller in self.function_controllers.values():
            if controller['owner'] is None and controller['entry'] in self.functions:
                controller['owner'] = self.functions[controller['entry']]['owner']
        # The translator writes each script's tables together, so a function
        # nothing calls, or one several scripts share, is defined by the script
        # whose records surround its controller.
        placed = sorted([(creator['address'], creator['name']) for creator in self.creators] +
                        [(state['address'], state['owner']) for state in self.states.values() if state['owner']] +
                        [(controller['address'], controller['owner'])
                         for controller in self.function_controllers.values() if controller['owner']])
        addresses = [address for address, _ in placed]
        for controller in self.function_controllers.values():
            function = self.functions.get(controller['entry'])
            if function is None or function['owner']:
                continue
            index = bisect.bisect_left(addresses, controller['address'])
            before = placed[index - 1][1] if index > 0 else None
            after = placed[index][1] if index < len(placed) else None
            neighbour = before if before == after else None
            if function.get('shared_by'):
                if neighbour:
                    function['owner'] = controller['owner'] = neighbour
                    function['called_by'] = function.pop('shared_by')
            else:
                function['owner'] = controller['owner'] = neighbour
                function['unused'] = True

    def enclosed_controller_units(self):
        """Find a private controller's defining unit from its neighbours in the data and code."""
        records = sorted(self.function_controllers.values(), key=lambda record: record['address'])
        units = {}
        for left, record, right in zip(records, records[1:], records[2:]):
            owner = left['owner']
            if not owner or owner != right['owner'] or owner == record['owner']:
                continue
            private = [f'function_{record["address"]:#x}']
            function = self.functions.get(record['entry'])
            if not function or record['roles'] != private or function['roles'] != private:
                continue
            if any(all(role.startswith('function_0x') for role in anchor['roles']) for anchor in (left, right)):
                continue
            # Consecutive controllers have a 16-byte stride in the original table.
            # A larger gap can contain a creator or a state.
            if (left['address'] + 16 == record['address'] == right['address'] - 16 and
                    left['entry'] < record['entry'] < right['entry']):
                units[record['address']] = owner
        return units

    # Reports ------------------------------------------------------------

    def function_name(self, entry):
        function = self.functions.get(entry)
        if function and function['roles']:
            return function['roles'][0]
        if function and function.get('shared_by'):
            # Code the translator links into every module: frames, resuming,
            # calls between scripts and string copies.
            return f'runtime_{entry:06x}'
        return f'function_{entry:06x}'

    def interface_name(self, index):
        names = self.names.interfaces
        return names[index] if index < len(names) else f'ScriptImports[{index}]'

    def service_name(self, index):
        names = self.names.services
        return f'SF.{names[index]}' if index < len(names) else f'SF[{index}]'

    def script_functions(self, name):
        return sorted((function for function in self.functions.values() if function['owner'] == name),
                      key=lambda function: function['entry'])

    def summary(self, functions):
        total = {
            'interfaces': collections.Counter(), 'services': collections.Counter(), 'memset': 0,
            'strings': [], 'messages_handled': set(), 'messages_sent': set(), 'state_changes': set(),
            'code_size': 0,
        }
        for function in functions:
            total['interfaces'].update(function['interfaces'])
            total['services'].update(function['services'])
            total['memset'] += function['memset']
            total['code_size'] += function['end'] - function['entry']
            for text in function['strings']:
                if text not in total['strings']:
                    total['strings'].append(text)
            total['messages_handled'].update(function['messages_handled'])
            total['messages_sent'].update(function['messages_sent'])
            total['state_changes'].update(function['state_changes'])
        return total

    def fingerprint(self, functions):
        """A hash of a script's code with every relocated field masked, to compare modules."""
        digest = hashlib.sha256()
        module = self.module
        for function in functions:
            for offset in range(function['entry'], function['end'], 4):
                value = module.word(offset)
                if offset in module.calls:
                    value &= 0xfc000000
                elif offset in module.addresses or offset in module.high_parts:
                    value &= 0xffff0000
                digest.update(struct.pack('<I', value))
        return digest.hexdigest()[:16]

    def to_json(self):
        scripts = []
        for creator in self.creators:
            functions = self.script_functions(creator['name'])
            total = self.summary(functions)
            base = self.creator_at(creator['base'])
            scripts.append({
                'name': creator['name'],
                'address': creator['address'],
                'base': base['name'] if base else None,
                'script_variables': creator['script_variables'],
                'state_variables': creator['state_variables'],
                'properties': creator['properties'],
                'saved_statics': creator['saved_statics'],
                'callbacks': {key: value for key, value in creator['callbacks'].items() if value},
                'virtual_states': [self.states[address]['name'] for address in creator['virtual_states']],
                'functions_table': [{'slot': slot, 'function': self.function_controllers[address]['roles'][0],
                                     'entry': self.function_controllers[address]['entry']}
                                    for slot, address in enumerate(self.virtual_tables.get(creator['functions_table'], []))],
                'states': [self.state_json(state) for state in self.script_states(creator['name'])],
                'functions': [self.function_json(function) for function in functions],
                'code_size': total['code_size'],
                'fingerprint': self.fingerprint(functions),
                'interfaces': self.counter_json(total['interfaces'], self.interface_name),
                'services': self.counter_json(total['services'], self.service_name),
                'messages_handled': [self.names.message(value) for value in sorted(total['messages_handled'])],
                'messages_sent': [self.names.message(value) for value in sorted(total['messages_sent'])],
                'strings': total['strings'],
            })
        shared = [function for function in self.functions.values() if function.get('shared_by')]
        unowned = [function for function in self.functions.values()
                   if not function['owner'] and not function.get('shared_by')]
        functions = self.functions.values()
        return {
            'module': self.module.name,
            'code_size': self.module.code_size,
            'text_start': self.text_start,
            'relocations': len(self.module.relocations),
            'interface_calls': sum(sum(function['interfaces'].values()) for function in functions),
            'interfaces_used': len({index for function in functions for index in function['interfaces']}),
            'service_calls': sum(sum(function['services'].values()) for function in functions),
            'indirect_calls': sum(function['indirect_calls'] for function in functions),
            'unresolved_jump_tables': sum(function['unresolved_tables'] for function in functions),
            'scripts': scripts,
            'shared_functions': [self.function_json(function) for function in sorted(shared, key=lambda f: f['entry'])],
            'unowned_functions': [self.function_json(function) for function in sorted(unowned, key=lambda f: f['entry'])],
        }

    def script_states(self, name):
        return sorted((state for state in self.states.values() if state['owner'] == name),
                      key=lambda state: (state['name'] != f'{name}:root', state['address']))

    def state_json(self, state):
        functions = [self.functions[self.function_controllers[state[role]]['entry']]
                     for role in ('enter', 'run', 'destroy') if state[role] is not None]
        if state['handler'] in self.functions:
            functions.append(self.functions[state['handler']])
        handled = set()
        changes = set()
        for function in functions:
            handled.update(function['messages_handled'])
            changes.update(function['state_changes'])
        parent = self.states.get(state['parent'])
        result = {
            'name': state['name'],
            'address': state['address'],
            'level': state['level'],
            'script_level': state['script_level'],
            'parent': parent['name'] if parent else None,
        }
        for role in ('enter', 'run', 'destroy'):
            if state[role] is not None:
                controller = self.function_controllers[state[role]]
                result[role] = {'entry': controller['entry'], 'input_size': controller['input_size'],
                                'data_size': controller['data_size']}
        if state['handler']:
            result['message_handler'] = state['handler']
        result['messages_handled'] = [self.names.message(value) for value in sorted(handled)]
        result['state_changes'] = [self.states[address]['name'] for address in sorted(changes)]
        return result

    def function_json(self, function):
        result = {
            'name': self.function_name(function['entry']),
            'entry': function['entry'],
            'size': function['end'] - function['entry'],
            'roles': function['roles'],
        }
        controller = self.function_controllers.get(function.get('controller'))
        if controller:
            result['input_size'] = controller['input_size']
            result['data_size'] = controller['data_size']
        if function.get('shared_by'):
            result['shared_by'] = function['shared_by']
        if function.get('called_by'):
            result['called_by'] = function['called_by']
        if function.get('unused'):
            result['unused'] = True
        result['interfaces'] = self.counter_json(function['interfaces'], self.interface_name)
        result['services'] = self.counter_json(function['services'], self.service_name)
        if function['memset']:
            result['memset'] = function['memset']
        result['calls'] = [self.function_name(entry) for entry in sorted(function['calls'])]
        result['script_functions'] = [self.controller_name(address) for address in function['function_references']]
        result['state_changes'] = [self.states[address]['name'] for address in function['state_changes']]
        result['messages_handled'] = [self.names.message(value) for value in function['messages_handled']]
        result['messages_sent'] = [self.names.message(value) for value in function['messages_sent']]
        result['strings'] = function['strings']
        return result

    def controller_name(self, address):
        controller = self.function_controllers.get(address)
        if controller:
            return controller['roles'][0]
        return self.function_name(self.module.word(address))

    @staticmethod
    def counter_json(counter, name):
        return {name(key): value for key, value in sorted(counter.items(), key=lambda item: (-item[1], item[0]))}


# ---------------------------------------------------------------------------
# Text output

def counted(mapping, limit=None):
    items = list(mapping.items())
    shown = items if limit is None else items[:limit]
    text = ', '.join(f'{name} x{count}' if count > 1 else name for name, count in shown)
    if limit is not None and len(items) > limit:
        text += f', and {len(items) - limit} more'
    return text


def wrap(prefix, items, width=110):
    lines = []
    line = prefix
    for index, item in enumerate(items):
        piece = item + (', ' if index + 1 < len(items) else '')
        if len(line) + len(piece) > width and line.strip():
            lines.append(line.rstrip())
            line = ' ' * len(prefix)
        line += piece
    if line.strip():
        lines.append(line.rstrip())
    return lines


def state_tree(states):
    """States in tree order: each after the state that contains it."""
    names = {state['name'] for state in states}
    children = collections.defaultdict(list)
    for state in states:
        children[state['parent'] if state['parent'] in names else None].append(state)
    ordered = []
    pending = [(state, 0) for state in reversed(children[None])]
    while pending:
        state, depth = pending.pop()
        ordered.append((state, depth))
        pending.extend((child, depth + 1) for child in reversed(children[state['name']]))
    return ordered


def text_report(report):
    lines = []
    scripts = report['scripts']
    states = sum(len(script['states']) for script in scripts)
    functions = sum(len(script['functions']) for script in scripts)
    lines.append(f'{report["module"]}.PS2: {len(scripts)} scripts, {states} states, {functions} functions in scripts, '
                 f'{len(report["shared_functions"])} runtime functions')
    lines.append(f'  image 0x{report["code_size"]:x} bytes, code from 0x{report["text_start"]:x}, '
                 f'{report["relocations"]} relocations')
    lines.append(f'  {report["interface_calls"]} engine call sites to {report["interfaces_used"]} interfaces, '
                 f'{report["service_calls"]} service calls, {report["indirect_calls"]} calls through run-time '
                 f'pointers, {report["unresolved_jump_tables"]} unresolved jump tables')
    if report['unowned_functions']:
        lines.append(f'  {len(report["unowned_functions"])} unused functions between two scripts\' tables: '
                     + ', '.join(f'0x{function["entry"]:x}' for function in report['unowned_functions']))
    for script in scripts:
        lines.append('')
        heading = f'Script {script["name"]}'
        if script['base']:
            heading += f' (extends {script["base"]})'
        lines.append(heading)
        lines.append(f'  variables: script 0x{script["script_variables"]:x} bytes, '
                     f'state 0x{script["state_variables"]:x} bytes; code 0x{script["code_size"]:x} bytes '
                     f'in {len(script["functions"])} functions; fingerprint {script["fingerprint"]}')
        if script['properties']:
            lines += wrap('  properties: ', [f'{item["type"]} x{item["count"]}' if item['count'] != 1 else item['type']
                                             for item in script['properties']])
        if script['saved_statics']:
            lines += wrap('  saved statics: ', [f'{item["type"]} 0x{item["size"]:x}' for item in script['saved_statics']])
        script_functions = [function for function in script['functions'] if 'input_size' in function
                            and not any(role.rsplit('.', 1)[-1] in ('enter', 'run', 'destroy')
                                        for role in function['roles'])]
        if script_functions:
            lines.append('  functions:')
            for function in script_functions:
                name = function['name'].split(':', 1)[-1]
                detail = (f'    {name} 0x{function["entry"]:x}: arguments 0x{function["input_size"]:x}, '
                          f'locals 0x{function["data_size"]:x}')
                inherited = [role.split(':', 1)[0] for role in function['roles'][1:] if ':' in role]
                if inherited:
                    detail += '; also in the table of ' + ', '.join(sorted(set(inherited)))
                if function.get('called_by'):
                    others = [name for name in function['called_by'] if name != script['name']]
                    if others:
                        detail += '; called by ' + ', '.join(others)
                if function.get('unused'):
                    detail += '; never called'
                lines.append(detail)
        if script['virtual_states']:
            lines += wrap('  virtual states: ', script['virtual_states'])
        lines.append('  states:')
        for state, depth in state_tree(script['states']):
            indent = '    ' + '  ' * depth
            short = state['name'].split(':', 1)[-1]
            parts = []
            for role in ('enter', 'run', 'destroy'):
                if role in state:
                    parts.append(f'{role} 0x{state[role]["entry"]:x}')
            if 'message_handler' in state:
                parts.append(f'messages 0x{state["message_handler"]:x}')
            lines.append(f'{indent}{short} @0x{state["address"]:x} level {state["level"]}: ' + ', '.join(parts))
            if state['messages_handled']:
                lines += wrap(indent + '  handles: ', state['messages_handled'])
            if state['state_changes']:
                lines += wrap(indent + '  goes to: ', [name.split(':', 1)[-1] for name in state['state_changes']])
        if script['messages_handled']:
            lines += wrap('  messages handled: ', script['messages_handled'])
        if script['messages_sent']:
            lines += wrap('  messages sent: ', script['messages_sent'])
        if script['interfaces']:
            lines += wrap('  engine calls: ', [f'{name} x{count}' if count > 1 else name
                                               for name, count in script['interfaces'].items()])
        if script['services']:
            lines += wrap('  service calls: ', [f'{name} x{count}' if count > 1 else name
                                                for name, count in script['services'].items()])
        if script['strings']:
            lines += wrap('  strings: ', [json.dumps(text) for text in script['strings']])
    if report['shared_functions']:
        lines.append('')
        lines.append('Runtime functions (linked into every module, called from many scripts):')
        for function in report['shared_functions']:
            detail = f'  {function["name"]} 0x{function["size"]:x} bytes, used by {len(function["shared_by"])} scripts'
            calls = counted(function['interfaces'], 4)
            if calls:
                detail += f'; calls {calls}'
            lines.append(detail)
    return '\n'.join(lines) + '\n'


def index_report(reports):
    """Which scripts appear in which modules, and whether their code is the same."""
    seen = collections.defaultdict(list)
    for report in reports:
        for script in report['scripts']:
            seen[script['name']].append((report['module'], script['fingerprint'], script['code_size']))
    lines = [f'{len(seen)} scripts in {len(reports)} modules', '']
    shared = {name: rows for name, rows in seen.items() if len(rows) > 1}
    lines.append(f'In more than one module ({len(shared)}):')
    for name, rows in sorted(shared.items(), key=lambda item: (-len(item[1]), item[0])):
        variants = collections.Counter(fingerprint for _, fingerprint, _ in rows)
        sizes = sorted({size for _, _, size in rows})
        same = 'same code' if len(variants) == 1 else f'{len(variants)} variants'
        size_text = f'0x{sizes[0]:x}' if len(sizes) == 1 else f'0x{sizes[0]:x}-0x{sizes[-1]:x}'
        lines.append(f'  {name}: {len(rows)} modules, {same}, {size_text} bytes')
    lines.append('')
    lines.append('Per module:')
    for report in reports:
        own = [script for script in report['scripts'] if len(seen[script['name']]) == 1]
        size = sum(script['code_size'] for script in own)
        lines.append(f'  {report["module"]}: {len(report["scripts"])} scripts, {len(own)} only here (0x{size:x} bytes)')
    return '\n'.join(lines) + '\n'


# ---------------------------------------------------------------------------
# Disassembly

def disassembly(explorer, script_name):
    """Annotated assembly of one script's functions, with engine names in place of addresses."""
    import rabbitizer
    module = explorer.module
    lines = [f'# {script_name} in {module.name}.PS2, from the user\'s disc. Not for committing.', '']

    def describe(address):
        located = module.external(address)
        if located:
            table, offset = located
            if table == 'ScriptImports':
                return f'ScriptImports[{offset // 4}] {explorer.interface_name(offset // 4)}'
            if table == 'SF':
                return f'{explorer.service_name(offset // 4)}'
            return table
        if address in explorer.states:
            return explorer.states[address]['name']
        if address in explorer.function_controllers:
            return f'&{explorer.function_controllers[address]["roles"][0]}'
        if address in explorer.functions:
            return explorer.function_name(address)
        strings = explorer.strings_at(address) if explorer.is_data(address) else []
        if strings:
            return ' | '.join(json.dumps(text) for text in strings[:4]) + (' ...' if len(strings) > 4 else '')
        return f'data_{address:06x}'

    for function in explorer.script_functions(script_name):
        lines.append(f'{explorer.function_name(function["entry"])}:  # 0x{function["entry"]:06x}')
        for role in function['roles'][1:]:
            lines.append(f'  # also {role}')
        controller = explorer.function_controllers.get(function.get('controller'))
        if controller:
            lines.append(f'  # input 0x{controller["input_size"]:x} bytes, locals 0x{controller["data_size"]:x} bytes')
        for offset in range(function['entry'], function['end'], 4):
            instruction = rabbitizer.Instruction(module.word(offset), vram=offset,
                                                 category=rabbitizer.InstrCategory.R5900)
            comment = ''
            if function['call_sites'].get(offset):
                comment = ' or '.join(function['call_sites'][offset])
            elif offset in module.calls:
                comment = describe(module.calls[offset])
            elif offset in module.addresses:
                comment = describe(module.addresses[offset])
            elif instruction.getOpcodeName() in ('addiu', 'ori') and instruction.rs.value == 0 \
                    and instruction.getProcessedImmediate() in explorer.names.messages:
                comment = f'message {explorer.names.message(instruction.getProcessedImmediate())}?'
            text = f'  {offset:06x}: {instruction.disassemble()}'
            lines.append(f'{text:<56} # {comment}' if comment else text)
        lines.append('')
    return '\n'.join(lines)


# ---------------------------------------------------------------------------

def safe_name(name):
    return re.sub(r'[^A-Za-z0-9_.-]', '_', name)


def main():
    parser = argparse.ArgumentParser(description='List the scripts in the scene script modules on the disc.')
    parser.add_argument('modules', nargs='*', help='module names such as M00 or HIDEOUT (default: all)')
    parser.add_argument('--iso', type=Path, default=disc.default_iso())
    parser.add_argument('--module-file', type=Path, action='append', default=[],
                        help='read a .PS2 module from a file instead of the disc')
    parser.add_argument('--out', type=Path, default=OUTPUT)
    parser.add_argument('--script', action='append', default=[], help='print only these scripts')
    parser.add_argument('--disasm', action='store_true',
                        help='also write annotated assembly per script under OUT/<MODULE>/')
    arguments = parser.parse_args()

    if arguments.module_file:
        modules = {path.stem.upper(): path.read_bytes() for path in arguments.module_file}
    else:
        modules = load_disc_modules(arguments.iso, {name.upper() for name in arguments.modules})
    names = Names()
    arguments.out.mkdir(parents=True, exist_ok=True)
    reports = []
    for name, data in modules.items():
        explorer = Explorer(Module(name, data), names)
        report = explorer.to_json()
        reports.append(report)
        (arguments.out / f'{name}.json').write_text(json.dumps(report, indent=1) + '\n')
        (arguments.out / f'{name}.txt').write_text(text_report(report))
        if arguments.disasm:
            directory = arguments.out / name
            directory.mkdir(exist_ok=True)
            for script in report['scripts']:
                if arguments.script and script['name'] not in arguments.script:
                    continue
                (directory / f'{safe_name(script["name"])}.s').write_text(disassembly(explorer, script['name']))
        scripts = report['scripts']
        print(f'{name}: {len(scripts)} scripts, {sum(len(s["states"]) for s in scripts)} states, '
              f'{sum(len(s["functions"]) for s in scripts)} functions, '
              f'{len(report["shared_functions"])} runtime functions, {len(report["unowned_functions"])} unplaced')
        if arguments.script:
            wanted = dict(report, scripts=[script for script in scripts if script['name'] in arguments.script])
            if wanted['scripts']:
                sys.stdout.write(text_report(wanted))
    if len(reports) > 1:
        (arguments.out / 'index.txt').write_text(index_report(reports))
    print(f'Wrote {arguments.out}')
    return 0


if __name__ == '__main__':
    sys.exit(main())
