#!/usr/bin/env python3
"""Build and verify the decompiled scene scripts in src/scripts/.

  match      compile src/scripts/<LEVEL>/*.c with ee-gcc and verify instructions,
             relocations, metadata (--data), and byte-identical .PS2 rebuilds (--image)

tools/port/native_scripts.py runs the port and compares its script traces.
"""
import argparse
import collections
import itertools
import json
import os
import re
import struct
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))

import script_data_match  # noqa: E402
import script_explorer  # noqa: E402
import script_image_match  # noqa: E402
import script_relocations  # noqa: E402
import script_saved_storage  # noqa: E402
import script_sdk  # noqa: E402
import script_thunks  # noqa: E402

SOURCES = ROOT / 'src/scripts'
BUILD = ROOT / 'build/scripts'
LEVELS = ('HIDEOUT', 'M00', 'M01', 'M02', 'M03', 'M04', 'M05', 'M06', 'M08', 'M09', 'M10', 'M11', 'M12', 'M13')

MODULE_SUPPORT = 'module-support'
SHARED_MANIFEST = 'shared-scripts.json'
SAVED_DIFFICULTY = 'Alllevels_Perceptionconverter_savedDifficultySettings'
DIFFICULTY_SIZE = 0xA4
SAVED_BLOOD_TRAILS = 'Alllevels_Perceptionconverter_savedBloodTrails'
BLOOD_TRAIL_COUNT = 5
BLOOD_TRAIL_SIZE = 12
LWC1 = 0x31
NAMES_FILE = ROOT / 'tools/config/script-names.json'

RELOCATED_FIELDS = {
    script_explorer.R_26: 0x3ffffff,
    script_explorer.R_HI16: 0xffff,
    script_explorer.R_LO16: 0xffff,
    script_explorer.R_32: 0xffffffff,
}
KEPT = re.compile(r'^/\* (\w+): the original instructions \(', re.M)



def fail(message):
    sys.exit(f'match_scripts.py: {message}')


def identifier(text):
    text = re.sub(r'[^A-Za-z0-9_]', '_', text)
    return text if not text[:1].isdigit() else '_' + text


def source_stem(name):
    return name if name == MODULE_SUPPORT else identifier(name)


def load_shared_manifest(src_root=SOURCES):
    path = src_root / SHARED_MANIFEST
    if not path.exists():
        return {}
    return json.loads(path.read_text())


def level_script_sources(level, src_root=SOURCES):
    sources = {path.stem: path for path in (src_root / level).glob('*.c')}
    for stem in load_shared_manifest(src_root).get(level, ()):
        if stem in sources:
            fail(f'{level}/{stem}.c exists both locally and in {SHARED_MANIFEST}')
        shared = src_root / 'Alllevels' / f'{stem}.c'
        if not shared.exists():
            fail(f'{level}: missing shared script {shared}')
        sources[stem] = shared
    return [sources[stem] for stem in sorted(sources)]


def resolve_script_source(src_root, level, stem):
    local = src_root / level / f'{stem}.c'
    if local.exists():
        return local
    shared = src_root / 'Alllevels' / f'{stem}.c'
    if shared.exists():
        return shared
    return local


def source_units(explorer, requested=()):
    units = {identifier(creator['name']): creator['name'] for creator in explorer.creators}
    if len({stem.casefold() for stem in units}) != len(explorer.creators):
        fail('two script creators have the same C filename')
    if explorer.script_functions(None):
        units[MODULE_SUPPORT] = None
    if not requested:
        return units
    stems = [source_stem(name) for name in requested]
    unknown = set(stems) - units.keys()
    if unknown:
        fail('unknown script source: ' + ', '.join(sorted(unknown)))
    return {stem: units[stem] for stem in stems}


def load_shared_flags(level_dir):
    header = Path(level_dir) / 'shared-scripts.h'
    defined = set()
    if not header.exists():
        return defined
    for line in header.read_text(encoding='latin-1').splitlines():
        m = re.match(r'^\s*#define\s+([A-Za-z_]\w*)(?:\s+(\S+))?\s*$', line)
        if not m:
            continue
        name, value = m.group(1), m.group(2)
        if name.endswith('_H') and value is None:
            continue
        defined.add(name)
    return defined


def apply_shared_flags(text, defined):
    out = []
    skip_stack = []
    for line in text.splitlines(keepends=True):
        m_ifndef = re.match(r'^\s*#ifndef\s+([A-Za-z_]\w*)\b', line)
        m_ifdef = re.match(r'^\s*#ifdef\s+([A-Za-z_]\w*)\b', line)
        m_if = re.match(r'^\s*#if\b', line)
        m_else = re.match(r'^\s*#else\b', line)
        m_endif = re.match(r'^\s*#endif\b', line)
        if m_ifndef:
            skip_stack.append(m_ifndef.group(1) in defined)
            out.append('\n')
            continue
        if m_ifdef:
            skip_stack.append(m_ifdef.group(1) not in defined)
            out.append('\n')
            continue
        if m_if:
            skip_stack.append(False)
            out.append('\n')
            continue
        if m_else and skip_stack:
            skip_stack[-1] = not skip_stack[-1]
            out.append('\n')
            continue
        if m_endif and skip_stack:
            skip_stack.pop()
            out.append('\n')
            continue
        out.append('\n' if any(skip_stack) else line)
    return ''.join(out)


def controller_source_units(context, directory, selected, *, match_existing=False):
    """Resolve which translation unit defines each function controller."""
    units = context.preferred_controller_units.copy()
    definitions = {}
    defined = load_shared_flags(directory)

    def defines(owner, symbol):
        if owner not in definitions:
            path = resolve_script_source(directory.parent, directory.name, source_stem(owner or MODULE_SUPPORT))
            if path.exists():
                text = path.read_text()
                if path.parent.name == 'Alllevels':
                    text = apply_shared_flags(text, defined)
                definitions[owner] = set(re.findall(r'^const FUNCTIONCONTROLLER (\w+) =', text, re.M))
            else:
                definitions[owner] = None
        names = definitions[owner]
        return symbol in names if names is not None else None

    for address, new in units.items():
        old = context.explorer.function_controllers[address]['owner']
        symbol = context.names.by_address[address]
        if (old in selected) == (new in selected):
            if match_existing and old in selected and defines(old, symbol) and not defines(new, symbol):
                units[address] = old
            continue
        changed, other = (old, new) if old in selected else (new, old)
        existing = defines(other, symbol)
        if existing is not None:
            units[address] = other if existing else changed
        else:
            existing = defines(changed, symbol)
            if existing is not None:
                units[address] = changed if existing else other
    return units


def load_chosen_names(level):
    if not NAMES_FILE.exists():
        return {}
    return {int(address, 16): name for address, name in json.loads(NAMES_FILE.read_text()).get(level, {}).items()}


class Names:
    """A C name for every table and function of a module.

    A function in a functions table is named after the base-most script whose
    table holds it, and tools/config/script-names.json gives chosen names by
    image offset; a function's controller follows its function's chosen name."""

    def __init__(self, explorer, runtime, chosen=None):
        self.explorer = explorer
        self.module = explorer.module
        self.by_address = {}
        self.kinds = {}
        self.depths = self.creator_depths()
        for name, address in runtime.items():
            self.set(address, name, 'runtime')
        for creator in explorer.creators:
            self.set(creator['address'], script_sdk.SCRIPT_PREFIX + identifier(creator['name']), 'script')
        for state in explorer.states.values():
            self.set(state['address'], identifier(state['name']), 'state')
        for address, controller in explorer.function_controllers.items():
            role = self.primary_role(controller['roles']) if controller['roles'] else f'function_{address:x}'
            self.set(address, identifier(role) + '_fc', 'controller')
        for entry, function in explorer.functions.items():
            role = self.primary_role(function['roles']) if function['roles'] else explorer.function_name(entry)
            self.set(entry, identifier(role), 'function')
        tables = []
        for creator in explorer.creators:
            stem = identifier(creator['name'])
            tables += [(creator['states_table'], stem + '_virtual_states'), (creator['functions_table'], stem + '_functions')]
        tables += [(state['functions_table'], identifier(state['name']) + '_functions') for state in explorer.states.values()]
        for address, name in tables:
            if address:
                self.set(address, name, 'table')
        self.generated = {name: address for address, name in self.by_address.items()}
        self.choose(chosen or {})
        self.by_name = {name: address for address, name in self.by_address.items()}

    def creator_depths(self):
        by_address = {creator['address']: creator for creator in self.explorer.creators}
        depths = {}
        for creator in self.explorer.creators:
            depth, base = 0, by_address.get(creator['base'])
            while base is not None:
                depth, base = depth + 1, by_address.get(base['base'])
            depths[creator['name']] = depth
        return depths

    def primary_role(self, roles):
        slots = [role for role in roles if re.fullmatch(r'\w+:F\d+', role) and role.split(':')[0] in self.depths]
        if roles[0] not in slots:
            return roles[0]
        return min(slots, key=lambda role: self.depths[role.split(':')[0]])

    def choose(self, chosen):
        controllers = {function['controller']: entry for entry, function in self.explorer.functions.items()
                       if function.get('controller') is not None}
        renamed = dict(chosen)
        for controller, entry in controllers.items():
            if entry in chosen and controller not in chosen and controller in self.by_address and \
                    self.by_address[controller] == self.by_address[entry] + '_fc':
                renamed[controller] = chosen[entry] + '_fc'
        for address, name in renamed.items():
            if address not in self.by_address:
                fail(f'{self.module.name}: {NAMES_FILE.name} names {address:#x}, which has no symbol')
            self.by_address[address] = name
        taken = collections.Counter(self.by_address.values())
        clashes = sorted(name for name, count in taken.items() if count > 1)
        if clashes:
            fail(f'{self.module.name}: {NAMES_FILE.name} gives two symbols the name ' + ', '.join(clashes[:5]))

    def set(self, address, name, kind):
        if address in self.by_address:
            return
        used = set(self.by_address.values())
        candidate = name
        number = 2
        while candidate in used:
            candidate = f'{name}_{number}'
            number += 1
        self.by_address[address] = candidate
        self.kinds[address] = kind


def float_constants(module):
    """Addresses of GCC's float constant pool (loaded only with lwc1, not pointed to)."""
    loads = {}
    for offset, address in module.addresses.items():
        loads.setdefault(address, set()).add(module.word(offset) >> 26)
    pointed = set(module.pointers.values())
    return {address for address, opcodes in loads.items() if opcodes == {LWC1} and address not in pointed}


def saved_ref_getter(module, initialize, store, interfaces):
    """Recognize a straight-line initializer storing a no-argument engine getter's REF result."""
    import rabbitizer
    if store - 24 < initialize['entry'] or store >= initialize['end']:
        return None

    def decode(site):
        return rabbitizer.Instruction(module.word(site), category=rabbitizer.InstrCategory.R5900)

    load, call, high, write = [decode(store - distance) for distance in (16, 12, 4, 0)]
    if (load.getOpcodeName() != 'lw' or load.getProcessedImmediate() or call.getOpcodeName() != 'jalr' or
            call.rs != load.rt or module.word(store - 8) or high.getOpcodeName() != 'lui' or
            module.high_parts.get(store - 4) != module.addresses[store] or
            high.rt.value == 2 or write.getOpcodeName() != 'sw' or write.rs != high.rt or write.rt.value != 2):
        return None
    if any(decode(site).isBranch() or decode(site).getOpcodeName() in ('j', 'jr')
           for site in range(initialize['entry'], store, 4)):
        return None
    low = store - 20
    while low >= initialize['entry'] and decode(low).getOpcodeName() == 'sd' and decode(low).rs.value == 29:
        low -= 4
    if low < initialize['entry'] or low not in module.addresses:
        return None
    pointer = decode(low)
    imported = module.external(module.addresses[low])
    if low - 4 < initialize['entry'] or module.high_parts.get(low - 4) != module.addresses[low]:
        return None
    base = decode(low - 4)
    if (base.getOpcodeName() != 'lui' or pointer.getOpcodeName() != 'addiu' or
            pointer.rs != base.rt or pointer.rt != load.rs or not imported or
            imported[0] != 'ScriptImports' or imported[1] % 4 or not 0 <= imported[1] // 4 < len(interfaces)):
        return None
    getter = interfaces[imported[1] // 4]
    if getter['return'] == 'REF' and not getter['parameters']:
        return getter['name'].split('__')[-1]
    return None


def saved_scalar_sites(module, creators, size, opcodes):
    """Saved scalars with one descriptor and accesses of the declared width."""
    accesses = collections.defaultdict(list)
    for site, address in module.addresses.items():
        accesses[address].append(site)
    pointers = collections.defaultdict(set)
    for site, address in module.pointers.items():
        pointers[address].add(site)
    slots = {}
    for creator in creators:
        descriptors = module.word(creator['address'] + 8 * 4)
        for index, item in enumerate(creator['saved_statics']):
            address = item['address']
            if (item['type'] != 'raw' or item['size'] != size or address % size or
                    pointers[address] != {descriptors + index * 8 + 4} or
                    any(address + i in accesses or address + i in pointers for i in range(1, size))):
                continue
            sites = accesses[address]
            if sites and all(module.word(site) >> 26 in opcodes for site in sites):
                slots[address] = (creator, sites)
    return slots


def saved_word_sites(module, creators):
    return saved_scalar_sites(module, creators, 4, (0x23, 0x27, 0x2B))


def saved_byte_sites(module, creators):
    return saved_scalar_sites(module, creators, 1, (0x24, 0x28))


def zero_saved_scalar_storage(module, sized_slots, named_storage):
    """Keep the storage width of zero-initialized slots whose meanings are unresolved."""
    claimed = {byte for address, size in named_storage.values() for byte in range(address, address + size)}
    return {f'D_{address:x}': (address, size)
            for size, slots in sized_slots for address in slots
            if module.image[address:address + size] == bytes(size)
            and claimed.isdisjoint(range(address, address + size))}


def unclaimed_zero_saved_storage(module, creators, claimed_storage):
    """Define remaining zero-initialized SGST_RAW save slots as aligned byte arrays."""
    claimed = {byte for address, size in claimed_storage.values() for byte in range(address, address + size)}
    storage = {}
    for creator in creators:
        for index, item in enumerate(creator['saved_statics']):
            address, size = item['address'], item['size']
            if (item['type'] == 'raw' and size > 0 and claimed.isdisjoint(range(address, address + size))
                    and script_saved_storage.empty_saved_object(module, creator, index, size)):
                storage[f'D_{address:x}'] = (address, size)
                claimed.update(range(address, address + size))
    return storage


def saved_references(module, creators, functions, interfaces, words=None):
    if words is None:
        words = saved_word_sites(module, creators)
    references = {}
    for address, (creator, sites) in words.items():
        initialize = functions.get(creator['callbacks'].get('Initialize'))
        stores = [site for site in sites if module.word(site) >> 26 == 0x2b]
        if not initialize or len(stores) != 1:
            continue
        getter = saved_ref_getter(module, initialize, stores[0], interfaces)
        if getter and getter.startswith('Get') and getter[3:]:
            references[address] = identifier(creator['name']) + '_saved' + getter[3].upper() + getter[4:]
    counts = collections.Counter(references.values())
    return {address: name for address, name in references.items() if counts[name] == 1}


def saved_cover_list(explorer, words, interfaces):
    module = explorer.module
    matches = set()
    for function in explorer.functions.values():
        for call, imports in function['call_sites'].items():
            if imports != ['Silevelcontrol__Getcoverlist']:
                continue
            store = call + 12
            address = module.addresses.get(store)
            if address not in words or not function['entry'] <= call - 12 < store < function['end']:
                continue
            creator, references = words[address]
            writes = [site for site in references if module.word(site) >> 26 == 0x2B]
            if (creator['name'] != 'Alllevels_Basefunc' or writes != [store] or
                    module.word(address) != 0):
                continue
            block = {'entry': call - 12, 'end': store + 4}
            if saved_ref_getter(module, block, store, interfaces) == 'Getcoverlist':
                matches.add(address)
    if len(matches) == 1:
        address, = matches
        return script_saved_storage.SavedObject(address, 'Alllevels_Basefunc_savedCoverList', 'REF', 4)
    return None


def saved_animation_names(explorer):
    module = explorer.module
    slots = saved_scalar_sites(module, explorer.creators, 2, (0x21, 0x25, 0x29))
    empty = {address for address in slots
             if 0 <= address < address + 2 <= len(module.image) and module.half(address) == 0}
    paths = script_saved_storage.saved_animation_paths(explorer, empty)
    names = {}
    used = set()
    for address, path in sorted(paths.items()):
        creator = identifier(slots[address][0]['name'])
        stem = f'{creator}_savedAnim_{identifier(path.lstrip("/"))}'
        name = stem
        for index in itertools.count(2):
            if name not in used:
                break
            name = f'{stem}_{index}'
        names[address] = name
        used.add(name)
    return names


def empty_perception_storage(module, creators, size):
    matches = [item['address'] for creator in creators if creator['name'] == 'Alllevels_Perceptionconverter'
               for item in creator['saved_statics'] if item['type'] == 'raw' and item['size'] == size]
    if len(matches) != 1:
        return None
    address = matches[0]
    end = address + size
    if (not 0 <= address < end <= len(module.image) or any(module.image[address:end]) or
            any(site in module.pointers for site in range(address - 3, end))):
        return None
    return address


def saved_difficulty_settings(module, creators, functions):
    address = empty_perception_storage(module, creators, DIFFICULTY_SIZE)
    if address is None:
        return None
    getter = 'Silevelcontrol__Getdifficultysettings'
    for function in functions.values():
        if any(getter in calls for calls in function['call_sites'].values()) and any(
                module.addresses.get(site) == address and module.word(site) >> 26 == 0x09
                for site in range(function['entry'], function['end'], 4)):
            return address
    return None


def saved_blood_trails(module, creators, functions):
    address = empty_perception_storage(module, creators, BLOOD_TRAIL_COUNT * BLOOD_TRAIL_SIZE)
    if address is None:
        return None
    for function in functions.values():
        imports = {call for calls in function['call_sites'].values() for call in calls}
        if {'Bloodtrail__Gettrailnumber', 'Bloodtrail__Deactivatetrail'} <= imports and any(
                module.addresses.get(site) in (address, address + 4)
                for site in range(function['entry'], function['end'], 4)):
            return address
    return None


class ModuleContext:
    """Reference module inventory and symbol map for verifying compiled script units."""

    def __init__(self, module, names):
        self.module = module
        self.explorer = script_explorer.Explorer(module, names)
        self.runtime = script_sdk.find_runtime(self.explorer)
        self.names = Names(self.explorer, self.runtime, load_chosen_names(module.name))
        self.infection_forks = self.find_infection_forks()
        self.camera_request_forks = self.find_camera_request_forks()
        self.basefunc_forks = self.infection_forks | self.camera_request_forks
        self.preferred_controller_units = self.explorer.enclosed_controller_units()
        for entry in self.basefunc_forks:
            controller = self.explorer.functions[entry]['controller']
            if self.explorer.function_controllers[controller]['owner'] != 'Alllevels_Basefunc':
                self.preferred_controller_units[controller] = 'Alllevels_Basefunc'
        self.controller_units = self.preferred_controller_units
        _, self.interfaces = script_thunks.load_interfaces()
        words = saved_word_sites(module, self.explorer.creators)
        self.saved_refs = saved_references(module, self.explorer.creators, self.explorer.functions,
                                           self.interfaces, words)
        self.saved_words = {f'D_{address:x}' for address in words.keys() - self.saved_refs.keys()}
        bytes_ = saved_byte_sites(module, self.explorer.creators)
        self.saved_bytes = {f'D_{address:x}' for address in bytes_
                            if f'D_{address:x}' not in self.saved_words and address not in self.saved_refs}
        self.saved_animations = saved_animation_names(self.explorer)
        self.animation_symbols = {f'D_{address:x}': name for address, name in self.saved_animations.items()}
        saved_objects = []
        for creator in self.explorer.creators:
            saved_objects.extend(script_saved_storage.module_record_objects(module, creator))
            if creator['name'] in ('Alllevels_Basefunc', 'Alllevels_Human', 'Alllevels_Guard'):
                saved_objects.extend(script_saved_storage.shared_actor_scalars(self.explorer, creator))
            if creator['name'] == 'Alllevels_Basefunc':
                entry = self.names.generated.get('Alllevels_Basefunc_state10_run')
                saved_objects.extend(script_saved_storage.camera_objects(
                    self.explorer, creator, self.explorer.functions.get(entry)))
            elif creator['name'] == 'Alllevels_Perceptionconverter':
                entry = self.names.generated.get('Alllevels_Perceptionconverter_root_enter')
                enter = self.explorer.functions.get(entry)
                difficulty = script_saved_storage.difficulty_level_object(self.explorer, creator, enter)
                hitman = script_saved_storage.perception_hitman_reference(module, creator, enter, words)
                saved_objects.extend(obj for obj in (difficulty, hitman) if obj is not None)
            elif creator['name'] == script_saved_storage.TOURIST_PREFIX:
                entry = self.names.generated.get('M06_M06_Socializingtouristlistscript_root_enter')
                saved_objects.extend(script_saved_storage.tourist_objects(
                    self.explorer, creator, self.explorer.functions.get(entry)))
            elif creator['name'] == script_saved_storage.HAPPY_RAT_PREFIX:
                saved_objects.extend(script_saved_storage.happy_rat_objects(self.explorer, creator))
        cover_list = saved_cover_list(self.explorer, words, self.interfaces)
        if cover_list is not None:
            saved_objects.append(cover_list)
        claimed = words.keys() | self.saved_animations.keys() | {obj.address for obj in saved_objects}
        saved_objects.extend(script_saved_storage.module_scalars(
            self.explorer, claimed, self.names.by_name, {int(name[2:], 16) for name in self.saved_bytes}))
        saved_objects.extend(script_saved_storage.direct_saved_animations(
            self.explorer, claimed | {obj.address for obj in saved_objects},
            self.names.by_name.keys() | {obj.name for obj in saved_objects}))
        self.saved_objects = {f'D_{obj.address:x}': obj for obj in saved_objects}
        self.saved_difficulty = saved_difficulty_settings(module, self.explorer.creators, self.explorer.functions)
        self.saved_trails = saved_blood_trails(module, self.explorer.creators, self.explorer.functions)
        self.saved_storage = {name: (address, 4) for address, name in self.saved_refs.items()}
        self.saved_storage.update({name: (address, 2) for address, name in self.saved_animations.items()})
        self.saved_storage.update({obj.name: (obj.address, obj.size) for obj in saved_objects})
        if self.saved_difficulty is not None:
            self.saved_storage[SAVED_DIFFICULTY] = self.saved_difficulty, DIFFICULTY_SIZE
        if self.saved_trails is not None:
            self.saved_storage[SAVED_BLOOD_TRAILS] = self.saved_trails, BLOOD_TRAIL_COUNT * BLOOD_TRAIL_SIZE
        halfwords = saved_scalar_sites(module, self.explorer.creators, 2, (0x21, 0x25, 0x29))
        self.raw_saved_storage = zero_saved_scalar_storage(
            module, ((1, bytes_), (2, halfwords), (4, words)), self.saved_storage)
        self.saved_storage.update(self.raw_saved_storage)
        self.raw_saved_byte_arrays = unclaimed_zero_saved_storage(
            module, self.explorer.creators, self.saved_storage)
        self.saved_storage.update(self.raw_saved_byte_arrays)
        self.script_const_floats = script_saved_storage.script_const_floats(self.explorer)
        for entries in self.script_const_floats.values():
            for address, name, _ in entries:
                self.saved_storage[name] = (address, 4)
        self.saved_storage = script_saved_storage.saved_storage_names(self.explorer.creators, self.saved_storage)
        self.names.by_name.update({name: address for name, (address, _) in self.saved_storage.items()})
        self.float_constants = float_constants(module)
        self.relocation_symbols = {offset: symbol for symbol, offset, _ in module.relocations}
        self.relocation_kinds = {offset: kind for _, offset, kind in module.relocations}

    def find_infection_forks(self):
        """Identify F57 and its adjacent private copy in the Basefunc records."""
        functions = self.explorer.functions
        state = self.names.generated.get('Alllevels_Basefunc_state7')
        public = [fn for fn in functions.values() if 'Alllevels_Basefunc:F57' in fn['roles']]
        if state is None or len(public) != 1:
            return set()
        anchor, = public
        entry = anchor['entry']
        size = anchor['end'] - entry
        if (anchor['owner'] != 'Alllevels_Basefunc' or state not in anchor['state_references'] or
                not any(calls == ['SF.SetForkStateController'] for calls in anchor['call_sites'].values())):
            return set()
        entries = {entry}
        address = anchor.get('controller')
        record = self.explorer.function_controllers.get(address)
        if not record or record['input_size'] != 0x18 or record['data_size']:
            return entries
        previous = self.explorer.function_controllers.get(address - 16)
        copy = functions.get(entry - size)
        if (previous and copy and copy.get('controller') == address - 16 and
                copy['roles'] == [f'function_{address - 16:#x}'] and
                previous['input_size'] == record['input_size'] and previous['data_size'] == record['data_size'] and
                copy['end'] == entry and copy['state_references'] == anchor['state_references'] and
                self.explorer.fingerprint([copy]) == self.explorer.fingerprint([anchor])):
            entries.add(copy['entry'])
        return entries

    def find_camera_request_forks(self):
        """Identify the two private request layouts for Basefunc's camera state."""
        state = self.names.generated.get('Alllevels_Basefunc_state10')
        requests = set()
        for entry, function in self.explorer.functions.items():
            if function['end'] - entry not in (392, 412) or state not in function['state_references']:
                continue
            address = function.get('controller')
            controller = self.explorer.function_controllers.get(address)
            if (not controller or function['roles'] != [f'function_{address:#x}'] or
                    controller['input_size'] != 0x28 or controller['data_size']):
                continue
            calls = function['call_sites']
            if list(calls.values()) != [['SF.SendCommand'], ['SF.SetForkStateController'], ['SF.GetForkThread']]:
                continue
            _, fork, _ = calls
            delay_slot = fork + 4
            if self.module.addresses.get(delay_slot) == state and self.module.word(delay_slot) >> 16 == 0x2484:
                requests.add(entry)
        return requests

    def script_functions(self, owner):
        """Return the functions belonging to this translation unit."""
        functions = []
        for function in self.explorer.functions.values():
            unit = function['owner']
            if function['entry'] in self.basefunc_forks:
                unit = self.controller_units.get(function['controller'], unit)
            if unit == owner:
                functions.append(function)
        return sorted(functions, key=lambda function: function['entry'])

    def symbol_table(self):
        """Map every module symbol name to its image offset for script_sdk.py mod."""
        symbols = {name: address for address, name in self.names.by_address.items()
                   if self.names.kinds[address] != 'runtime'}
        symbols.update({name: address for name, (address, _) in self.saved_storage.items()})
        return symbols


# ---------------------------------------------------------------------------
# Compilation and matching

def compile_units(paths, objects_dir, jobs=8, flags=(), include_dirs=()):
    """Compile script C files with ee-gcc in one container; returns {stem: errors}."""
    objects_dir.mkdir(parents=True, exist_ok=True)
    commands_dir = objects_dir / 'commands'
    commands_dir.mkdir(exist_ok=True)
    for old in commands_dir.glob('*.sh'):
        old.unlink()
    prefix, config = script_sdk.docker_prefix([])
    compiler = f'/work/{config["directory"]}/{config["compiler"]}'
    includes = [f'-I/work/{Path(directory).resolve().relative_to(ROOT).as_posix()}' for directory in include_dirs]
    options = ' '.join([*script_sdk.CFLAGS, *flags])
    include_flags = ' '.join(['-I/work/port/scriptsdk/include', *includes, '-I/work/src/scripts'])
    for path in paths:
        relative = path.resolve().relative_to(ROOT).as_posix()
        obj_rel = (objects_dir / f'{path.stem}.o').resolve().relative_to(ROOT).as_posix()
        err_rel = (objects_dir / f'{path.stem}.err').resolve().relative_to(ROOT).as_posix()
        (commands_dir / f'{path.stem}.sh').write_text(
            f'{compiler} {options} {include_flags} -c /work/{relative} '
            f'-o /work/{obj_rel} 2> /work/{err_rel}\n'
            f'echo "{path.stem} $?"\n')
    commands_rel = commands_dir.resolve().relative_to(ROOT).as_posix()
    run = f'ls /work/{commands_rel}/*.sh | xargs -P {jobs} -n 1 sh'
    result = subprocess.run(prefix[:-1] + ['--entrypoint', '/bin/sh', prefix[-1], '-c', run],
                            capture_output=True, text=True)
    if result.returncode:
        fail(f'script compiler batch failed ({result.returncode}): {result.stderr.strip()}')
    errors = {}
    for line in result.stdout.splitlines():
        stem, code = line.rsplit(' ', 1)
        text = (objects_dir / f'{stem}.err').read_text()
        diagnostics = [(int(line_no), error) for line_no, error in re.findall(r':(\d+): (.*)', text)
                       if not error.startswith('warning')]
        errors[stem] = (diagnostics or [(0, text.strip() or f'compiler exited with {code}')]) if code != '0' else []
    missing = {path.stem for path in paths} - errors.keys()
    if missing:
        fail('compiler returned no status for ' + ', '.join(sorted(missing)))
    return errors


def compiled_functions(object_path):
    return object_functions(script_sdk.Object(object_path))


def object_functions(obj):
    functions = {}
    relocated_by_section = {section: {where: kind for where, kind, _ in relocations}
                            for section, relocations in obj.relocations.items()}
    for symbol in obj.symbols:
        if symbol['type'] != script_sdk.STT_FUNC or not 0 < symbol['section'] < len(obj.sections):
            continue
        section = obj.sections[symbol['section']]
        relocated = relocated_by_section.get(symbol['section'], {})
        offsets = range(symbol['value'], symbol['value'] + symbol['size'], 4)
        functions[symbol['name']] = ([struct.unpack_from('<I', section['data'], offset)[0] for offset in offsets],
                                     [relocated.get(offset, 0) for offset in offsets])
    return functions


def original_function(context, entry):
    module = context.module
    offsets = range(entry, context.explorer.functions[entry]['end'], 4)
    return [module.word(offset) for offset in offsets], [context.relocation_kinds.get(offset, 0) for offset in offsets]


def instruction_differences(original, compiled):
    (words, kinds), (other_words, other_kinds) = original, compiled
    differences = []
    for index in range(max(len(words), len(other_words))):
        if index >= len(words) or index >= len(other_words):
            differences.append(index)
            continue
        mask = ~(RELOCATED_FIELDS.get(kinds[index], 0) | RELOCATED_FIELDS.get(other_kinds[index], 0))
        if (words[index] ^ other_words[index]) & mask & 0xffffffff:
            differences.append(index)
    return differences


def opcode_differences(original, compiled):
    import difflib
    import rabbitizer

    def names(words):
        return [rabbitizer.Instruction(word, 0).getOpcodeName() for word in words]

    matcher = difflib.SequenceMatcher(None, names(original[0]), names(compiled[0]), autojunk=False)
    same = sum(block.size for block in matcher.get_matching_blocks())
    return max(len(original[0]), len(compiled[0])) - same


def match_object(object_path, context, relocation_errors=None, entries=None, image=None, kept=()):
    """{name: (differing insns, original count, compiled count, differing ops)}."""
    results = {}
    obj = script_sdk.Object(object_path)
    operands = script_relocations.RelocationCheck(obj, context)
    for name, compiled in object_functions(obj).items():
        entry = context.names.by_name.get(name)
        if entry not in context.explorer.functions or (entries is not None and entry not in entries):
            continue
        original = original_function(context, entry)
        differ = len(instruction_differences(original, compiled))
        operations = opcode_differences(original, compiled) if differ else 0
        if not differ:
            spans = [] if image is not None and name not in kept else None
            errors = operands.differences(name, entry, spans)
            if errors and relocation_errors is not None:
                relocation_errors[name] = errors
            if spans is not None and not errors:
                for span in spans:
                    image.place(span, f'{object_path.stem}:{name}')
            differ = len(errors)
        if image is not None and differ and name not in kept:
            end = context.explorer.functions[entry]['end']
            for span in operands.pool_spans(name, entry, end, context.float_constants):
                image.place(span, f'{object_path.stem}:{name} read-only data')
        results[name] = (differ, len(original[0]), len(compiled[0]), operations)
    if image is not None:
        for span in operands.pool_padding(image.references, image.relocations):
            if all(context.explorer.is_data(site) for site in range(span.address, span.address + len(span.data))):
                image.place(span, f'{object_path.stem}: read-only alignment padding')
    return results


def show_differences(original, compiled):
    import rabbitizer
    differing = set(instruction_differences(original, compiled))
    print(f'  {"original":40} compiled')
    for index in range(max(len(original[0]), len(compiled[0]))):
        left, right = (rabbitizer.Instruction(words[index], 0).disassemble() if index < len(words) else ''
                       for words in (original[0], compiled[0]))
        print(f'{"*" if index in differing else " "} {left:40} {right}')


def report_metadata(out_dir, module_name, metadata, results, show_details):
    checked = sum(len(unit) for unit in results.values())
    different = sum(bool(errors) for unit in results.values() for errors in unit.values())
    missing = metadata.records.keys() - {name for unit in results.values() for name in unit}
    print(f'{module_name}: {checked - different} of {checked} compiled metadata records match '
          f'({different} different, {len(missing)} missing)')
    if show_details:
        for unit, records in sorted(results.items()):
            for name, errors in sorted(records.items()):
                for offset, error in sorted(errors.items()):
                    print(f'  {unit}: {name}+{offset:#x}: {error}')
        for name in sorted(missing):
            print(f'  {name}: missing metadata record')
    (out_dir / 'data-match.json').write_text(json.dumps({
        'records': {name: {'address': record.address, 'size': record.size}
                    for name, record in metadata.records.items()},
        'objects': results,
        'missing': sorted(missing),
    }, indent=1, sort_keys=True) + '\n')
    return not (different or missing), (checked - different, checked)


def report_image(out_dir, module_name, image, explorer, source_ok):
    code = image.coverage(explorer.code_regions)
    data_ranges = list(explorer.data_ranges())
    image.place_alignment_fill(data_ranges)
    data = image.coverage(data_ranges)
    print(f'{module_name}: {code["matched"]} of {code["size"]} original code bytes and '
          f'{data["matched"]} of {data["size"]} original data bytes rebuilt at their original offsets')
    print(f'  Header and linker tables: {"match" if image.layout_matches else "differ"}'
          f' ({len(image.errors)} compiled spans could not be placed)')
    rebuilt = image.rebuild() if source_ok else None
    path = out_dir / f'{module_name}.rebuilt.PS2'
    if rebuilt is not None:
        path.write_bytes(rebuilt)
        print(f'  Byte-identical module: {path}')
    else:
        path.unlink(missing_ok=True)
    (out_dir / 'image-match.json').write_text(json.dumps({
        'code': code, 'data': data, 'layout_matches': image.layout_matches,
        'placement_errors': image.errors, 'rebuilt': path.name if rebuilt is not None else None,
    }, indent=1, sort_keys=True) + '\n')
    return rebuilt is not None, code, data


def match_module(module_name, data, arguments, check_data=False, check_image=False, quiet_units=False):
    src_dir = arguments.src / module_name
    out_dir = arguments.out / module_name
    out_dir.mkdir(parents=True, exist_ok=True)
    objects_dir = arguments.out / 'objects' / module_name
    context = ModuleContext(script_explorer.Module(module_name, data), script_explorer.Names())
    if not arguments.scripts:
        for start, end in context.explorer.code_regions:
            if start not in context.explorer.functions:
                fail(f'{module_name}: no function covers the start of code region {start:#x}..{end:#x}')
    scripts = source_units(context.explorer, arguments.scripts)
    context.controller_units = controller_source_units(context, src_dir, set(scripts.values()), match_existing=True)
    paths = [resolve_script_source(arguments.src, module_name, stem) for stem in sorted(scripts)]
    missing = [path for path in paths if not path.exists()]
    if not paths or missing:
        fail(f'missing script sources in {src_dir}: ' + ', '.join(p.name for p in missing))
    if not arguments.scripts and (arguments.src / SHARED_MANIFEST).exists():
        listed = level_script_sources(module_name, arguments.src)
        if paths != listed:
            expected_stems = {p.stem for p in paths}
            listed_stems = {p.stem for p in listed}
            fail(f'{module_name}: {SHARED_MANIFEST} disagrees with module units '
                 f'(missing: {sorted(expected_stems - listed_stems)}, extra: {sorted(listed_stems - expected_stems)})')
    flags = ('-DOPENBLOOD_ORIGINAL_SCRIPT_IMAGE',) if check_image else ()
    errors = compile_units(paths, objects_dir, arguments.jobs, flags, include_dirs=(src_dir,))
    metadata = None
    if check_data or check_image:
        saved_starts = (address for address, _ in context.saved_storage.values())
        metadata = script_data_match.DataCheck(context.module, script_data_match.expected_records(context),
                                               context.names.by_name, saved_starts)
    image = script_image_match.ImageMatch(context.module, data) if check_image else None
    data_results = {}
    report = {}
    exact = total = kept_total = missing_total = matched_size = size = 0
    broken = []
    for path in paths:
        if errors.get(path.stem):
            line, error = errors[path.stem][0]
            print(f'{path.stem}: does not compile ({len(errors[path.stem])} errors, first: line {line}: {error})')
            broken.append(path.stem)
            continue
        if metadata is not None:
            obj = script_sdk.Object(objects_dir / f'{path.stem}.o')
            data_results[path.stem] = metadata.check(obj, image)
            if image is not None:
                image.place_saved_storage(obj, context.saved_storage)
        kept = set(KEPT.findall(path.read_text()))
        relocation_errors = {}
        entries = {f['entry'] for f in context.script_functions(scripts[path.stem])}
        expected = {context.names.by_address[entry]: entry for entry in entries}
        results = match_object(objects_dir / f'{path.stem}.o', context, relocation_errors, entries, image, kept)
        absent = expected.keys() - results.keys()
        in_c = {name: result for name, result in results.items() if name not in kept}
        matching = [name for name, (differ, *_) in in_c.items() if not differ]
        if not quiet_units or len(matching) != len(in_c) or absent or kept & set(results):
            print(f'{path.stem}: {len(matching)} of {len(in_c)} functions match'
                  + (f', {len(kept & set(results))} kept as assembly' if kept & set(results) else ''))
        if absent:
            print('  missing from object: ' + ', '.join(sorted(absent)))
            missing_total += len(absent)
        if arguments.list:
            for name, (differ, original, compiled, operations) in sorted(in_c.items(),
                                                                         key=lambda item: (item[1][0], item[0])):
                print(f'  {name}: {differ} of {original} instructions differ ({compiled} compiled, '
                      f'{operations} in their operation)')
        exact += len(matching)
        total += len(in_c)
        kept_total += len(kept & set(results))
        matched_size += sum(results[name][1] for name in matching)
        size += sum(result[1] for result in in_c.values())
        report[path.stem] = {name: {'differ': differ, 'original': original, 'compiled': compiled,
                                    'operations': operations, 'assembly': name in kept}
                             for name, (differ, original, compiled, operations) in sorted(results.items())}
        for name in absent:
            entry = expected[name]
            count = (context.explorer.functions[entry]['end'] - entry) // 4
            report[path.stem][name] = {'differ': count, 'original': count, 'compiled': 0, 'operations': count,
                                       'assembly': name in kept, 'missing': True}
        for name, errors_by_offset in relocation_errors.items():
            report[path.stem][name]['relocation_errors'] = errors_by_offset
            if arguments.list or arguments.diff == name:
                for offset, reason in errors_by_offset.items():
                    print(f'  {name}+{offset:#x}: {reason}')
        if arguments.diff in results:
            print(f'{arguments.diff}:')
            show_differences(original_function(context, context.names.by_name[arguments.diff]),
                             compiled_functions(objects_dir / f'{path.stem}.o')[arguments.diff])
    print(f'{module_name}: {exact} of {total} functions in C match the original '
          f'({matched_size} of {size} instructions)' + (f'; {kept_total} kept as assembly' if kept_total else '')
          + (f'; {missing_total} functions missing from objects' if missing_total else '')
          + (f'; {len(broken)} files do not compile' if broken else ''))
    if not arguments.scripts:
        (out_dir / 'match.json').write_text(json.dumps(report, indent=1, sort_keys=True) + '\n')
    meta_counts = (0, 0)
    if metadata is None:
        metadata_ok = True
    else:
        metadata_ok, meta_counts = report_metadata(out_dir, module_name, metadata, data_results, arguments.list)
    source_ok = exact == total and metadata_ok and not (kept_total or missing_total or broken)
    code_cov = data_cov = None
    if image is None:
        image_ok = True
    else:
        image_ok, code_cov, data_cov = report_image(out_dir, module_name, image, context.explorer, source_ok)
    return {
        'ok': source_ok and image_ok,
        'exact': exact, 'total': total,
        'meta_matched': meta_counts[0], 'meta_total': meta_counts[1],
        'code': code_cov, 'data': data_cov,
        'rebuilt': image is not None and image_ok,
    }


def command_match(arguments, check_data=False, check_image=False):
    if arguments.module == 'ALL':
        if arguments.scripts:
            fail('script filters cannot be used with ALL')
        modules = script_explorer.load_disc_modules(arguments.iso, set(LEVELS))
        summaries = {}
        for level in LEVELS:
            summaries[level] = match_module(level, modules[level], arguments,
                                            check_data=check_data, check_image=check_image, quiet_units=True)
        exact = sum(s['exact'] for s in summaries.values())
        total = sum(s['total'] for s in summaries.values())
        print(f'TOTAL: {exact} / {total} exact functions across {len(LEVELS)} modules')
        if check_data or check_image:
            meta_ok = sum(s['meta_matched'] for s in summaries.values())
            meta_total = sum(s['meta_total'] for s in summaries.values())
            print(f'TOTAL metadata: {meta_ok} / {meta_total} records match')
        if check_image:
            code_ok = sum(s['code']['matched'] for s in summaries.values())
            code_total = sum(s['code']['size'] for s in summaries.values())
            data_ok = sum(s['data']['matched'] for s in summaries.values())
            data_total = sum(s['data']['size'] for s in summaries.values())
            rebuilt = sum(1 for s in summaries.values() if s['rebuilt'])
            print(f'TOTAL image: {code_ok:,} / {code_total:,} code bytes, '
                  f'{data_ok:,} / {data_total:,} data bytes, {rebuilt} / {len(LEVELS)} byte-identical .PS2 modules')
        return 0 if all(s['ok'] for s in summaries.values()) else 1
    data = script_explorer.load_disc_modules(arguments.iso, {arguments.module})[arguments.module]
    summary = match_module(arguments.module, data, arguments, check_data=check_data, check_image=check_image)
    return 0 if summary['ok'] else 1


# ---------------------------------------------------------------------------
def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)

    p_match = sub.add_parser('match', help='Compile and verify scripts against the original disc module(s).')
    p_match.add_argument('module', type=str.upper, help='level module (e.g. M00, HIDEOUT) or all')
    p_match.add_argument('scripts', nargs='*', help='script names or module-support (default: entire module)')
    p_match.add_argument('--list', action='store_true', help="list every function's differing instruction count")
    p_match.add_argument('--data', action='store_true', help='also compare compiled metadata records')
    p_match.add_argument('--image', action='store_true', help='place compiled code/data and rebuild .rebuilt.PS2')
    p_match.add_argument('--diff', metavar='FUNCTION', help='show one function side by side with the original')
    p_match.add_argument('--jobs', type=int, default=8, help='compiles in parallel (default 8)')
    p_match.add_argument('--src', type=Path, default=SOURCES, help='script source root (default src/scripts)')
    p_match.add_argument('--out', type=Path, default=BUILD, help='build/report output root (default build/scripts)')
    p_match.add_argument('--iso', type=Path, default=script_explorer.disc.default_iso())

    arguments = parser.parse_args()
    if arguments.command == 'match':
        if (arguments.data or arguments.image) and arguments.scripts:
            p_match.error('--data and --image require the entire module')
        return command_match(arguments, check_data=arguments.data, check_image=arguments.image)
    return 1


if __name__ == '__main__':
    sys.exit(main())
