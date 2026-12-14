import importlib.util
import struct
import unittest

from tools.port.script_explorer import (EXTERNAL_BASES, R_26, R_32, R_HI16, R_LO16, Explorer, Module, Names,
                                        message_names, message_tables, text_report)

HAVE_RABBITIZER = importlib.util.find_spec('rabbitizer') is not None

ZERO, V0, A0, A1, T6, T7, S0, RA = 0, 2, 4, 5, 14, 15, 16, 31
MESSAGE = 0x946


def lui(rt, value):
    return (0x0f << 26) | (rt << 16) | (value & 0xffff)


def addiu(rt, rs, value):
    return (0x09 << 26) | (rs << 21) | (rt << 16) | (value & 0xffff)


def andi(rt, rs, value):
    return (0x0c << 26) | (rs << 21) | (rt << 16) | value


def lw(rt, offset, rs):
    return (0x23 << 26) | (rs << 21) | (rt << 16) | (offset & 0xffff)


def sw(rt, offset, rs):
    return (0x2b << 26) | (rs << 21) | (rt << 16) | (offset & 0xffff)


def bne(rs, rt, words):
    return (0x05 << 26) | (rs << 21) | (rt << 16) | (words & 0xffff)


def daddu(rd, rs, rt):
    return (rs << 21) | (rt << 16) | (rd << 11) | 0x2d


def jalr(rs):
    return (rs << 21) | (RA << 11) | 0x09


def jr(rs):
    return (rs << 21) | 0x08


def jal(target):
    return (0x03 << 26) | ((target >> 2) & 0x3ffffff)


NOP = 0


class ModuleBuilder:
    """A module in the AttachSceneScripts format: header, image, symbols, imports, relocations."""

    SYMBOLS = ['image', 'ScriptImports', 'SF', 'memset']

    def __init__(self, size):
        self.image = bytearray(size)
        self.relocations = []

    def word(self, offset, value):
        struct.pack_into('<I', self.image, offset, value & 0xffffffff)

    def half(self, offset, value):
        struct.pack_into('<H', self.image, offset, value)

    def text(self, offset, value):
        self.image[offset:offset + len(value) + 1] = value.encode() + b'\0'

    def pointer(self, offset, target):
        self.word(offset, target)
        self.relocations.append((0, offset, R_32))

    def address(self, offset, rt, target, symbol=0):
        """lui rt, %hi(target); addiu rt, rt, %lo(target), relocated against symbol."""
        self.word(offset, lui(rt, target >> 16))
        self.word(offset + 4, addiu(rt, rt, target & 0xffff))
        self.relocations.append((symbol, offset, R_HI16))
        self.relocations.append((symbol, offset + 4, R_LO16))

    def call(self, offset, target):
        self.word(offset, jal(0))
        self.relocations.append((self.SYMBOLS.index('image'), offset, R_26))
        self.call_targets = getattr(self, 'call_targets', {})
        self.call_targets[offset] = target

    def build(self, scripts):
        # Internal symbols resolve to image offsets; a jal names its target
        # through a symbol of its own.
        symbols = [0, 0, 0, 0]
        relocations = []
        for symbol, offset, kind in self.relocations:
            if kind == R_26:
                symbols.append(self.call_targets[offset])
                symbol = len(symbols) - 1
            relocations.append((symbol, offset, kind))
        data = struct.pack('<4I', scripts, len(self.image), 0, 0) + bytes(self.image)
        data += struct.pack('<I', len(symbols)) + struct.pack(f'<{len(symbols)}I', *symbols)
        imports = [(index, name) for index, name in enumerate(self.SYMBOLS)
                   if name in EXTERNAL_BASES or name.startswith('@')]
        data += struct.pack('<I', len(imports))
        for index, name in imports:
            encoded = name.encode() + b'\0'
            data += struct.pack('<2I', index, len(encoded)) + encoded
        data += struct.pack('<I', len(relocations))
        for relocation in relocations:
            data += struct.pack('<3I', *relocation)
        return data


def sample_module(controller_at_start=False):
    """One script with a root state, a nested state, a message handler and a virtual function."""
    builder = ModuleBuilder(0x200)
    scripts, name, creator, properties = 0x00, 0x10, 0x20, 0x58
    root, child, run_controller, child_controller, table, animation = 0x60, 0x80, 0xa0, 0xb0, 0xc0, 0xd0
    if controller_at_start:
        scripts, run_controller = 0xe0, 0
    root_run, handler, child_run, initialize, helper = 0x100, 0x140, 0x160, 0x180, 0x190
    builder.pointer(scripts + 4, creator)
    builder.text(name, 'Test_Script')
    builder.text(animation, '/Anim/Test')
    builder.pointer(creator + 0x00, name)
    builder.word(creator + 0x04, 0x10)
    builder.word(creator + 0x08, 0x8)
    builder.pointer(creator + 0x0c, root)
    builder.pointer(creator + 0x1c, initialize)
    builder.pointer(creator + 0x34, properties)
    builder.half(properties, (1 << 3) | 3)
    builder.half(properties + 2, (2 << 3) | 5)
    builder.half(properties + 4, 6)
    builder.pointer(root + 0x00, run_controller)
    builder.pointer(root + 0x0c, handler)
    builder.pointer(root + 0x10, table)
    builder.word(root + 0x14, (1 << 16) | 1)
    builder.pointer(child + 0x00, child_controller)
    builder.word(child + 0x14, (1 << 16) | 2)
    builder.pointer(child + 0x18, root)
    builder.pointer(run_controller, root_run)
    builder.word(run_controller + 4, (0x4 << 16) | 0x14)
    builder.pointer(child_controller, child_run)
    builder.word(child_controller + 4, 0x14)
    builder.pointer(table, child_controller)
    # root.run: calls ScriptImports[2], names an animation, enters the child state.
    builder.address(root_run, T7, 8, ModuleBuilder.SYMBOLS.index('ScriptImports'))
    builder.word(root_run + 0x08, lw(V0, 0, T7))
    builder.word(root_run + 0x0c, jalr(V0))
    builder.word(root_run + 0x10, NOP)
    builder.address(root_run + 0x14, A0, animation)
    builder.address(root_run + 0x1c, T7, child)
    builder.word(root_run + 0x24, sw(T7, 0x1c, S0))
    builder.call(root_run + 0x28, helper)
    builder.word(root_run + 0x2c, NOP)
    builder.word(root_run + 0x30, jr(RA))
    builder.word(root_run + 0x34, NOP)
    # root's message handler: if (msg == MESSAGE) ...
    builder.word(handler + 0x00, daddu(T7, A1, ZERO))
    builder.word(handler + 0x04, andi(T6, T7, 0xffff))
    builder.word(handler + 0x08, addiu(T7, ZERO, MESSAGE))
    builder.word(handler + 0x0c, bne(T6, T7, 2))
    builder.word(handler + 0x10, NOP)
    builder.word(handler + 0x14, jr(RA))
    builder.word(handler + 0x18, NOP)
    # state1.run: SF.SendCommand(..., MESSAGE, ...), the message set in the delay slot.
    builder.address(child_run, T7, 4 * 7, ModuleBuilder.SYMBOLS.index('SF'))
    builder.word(child_run + 0x08, lw(V0, 0, T7))
    builder.word(child_run + 0x0c, jalr(V0))
    builder.word(child_run + 0x10, addiu(A1, ZERO, MESSAGE))
    builder.word(child_run + 0x14, jr(RA))
    builder.word(child_run + 0x18, NOP)
    builder.word(initialize, jr(RA))
    builder.word(initialize + 4, NOP)
    builder.word(helper, jr(RA))
    builder.word(helper + 4, NOP)
    return builder.build(scripts)


def registered_message_id(uniques, nodes, message):
    """ScriptEngine::GetRegisterZMessageID, line for line, over the parsed tables."""
    node = 0
    index = 0
    position = 0
    while True:
        keys, entries = nodes[node]
        if index >= len(keys):
            return 0
        if position < len(message) and keys[index] == message[position]:
            next_index, unique, value = entries[index]
            position += 1
            if unique:
                tail = uniques[unique - 1]
                if message[position:position + len(tail)] != tail:
                    return 0
                position += len(tail)
            if value and position == len(message):
                return value
            if not next_index:
                return 0
            node = next_index
            index = 0
        else:
            index += 1


class MessageNameTests(unittest.TestCase):
    def test_trie_names_are_unique_and_include_known_messages(self):
        names = message_names()
        self.assertGreater(len(names), 700)
        self.assertEqual(len(set(names.values())), len(names))
        for known in ('itemplaced', 'firealarm', 'levelctrl_lightswitchchanged'):
            self.assertIn(known, names.values())

    def test_every_name_leads_back_to_its_id_in_the_engine_lookup(self):
        uniques, nodes = message_tables()
        for value, name in message_names().items():
            self.assertEqual(registered_message_id(uniques, nodes, name), value, name)
        self.assertEqual(registered_message_id(uniques, nodes, 'notamessage'), 0)


@unittest.skipUnless(HAVE_RABBITIZER, 'rabbitizer is not installed (make helpers)')
class ExplorerTests(unittest.TestCase):
    def test_relocated_zero_is_the_first_controller(self):
        module = Module('TEST', sample_module(controller_at_start=True))
        explorer = Explorer(module, Names())
        root = explorer.states[0x60]
        self.assertEqual(root['run'], 0)
        self.assertIsNone(root['enter'])
        self.assertEqual(explorer.function_controllers[0]['entry'], 0x100)
        self.assertIn('Test_Script:root.run', explorer.function_controllers[0]['roles'])

    def test_private_record_must_be_enclosed_in_both_data_and_code(self):
        explorer = Explorer.__new__(Explorer)
        def record(address, entry, owner, role):
            return dict(address=address, entry=entry, owner=owner, roles=[role])

        left = record(16, 256, 'Home', 'Home_Start')
        middle = record(32, 272, 'Caller', 'function_0x20')
        right = record(48, 320, 'Home', 'Home_Stop')
        explorer.functions = {272: dict(owner='Caller', roles=['function_0x20'])}
        explorer.function_controllers = {v['address']: v for v in (right, left, middle)}
        self.assertEqual(explorer.enclosed_controller_units(), {32: 'Home'})
        self.assertEqual(middle['owner'], 'Caller')
        self.assertEqual(explorer.functions[272]['owner'], 'Caller')
        for item, key, value in ((right, 'address', 52), (left, 'entry', 280), (right, 'owner', 'Other'),
                                 (right, 'roles', ['function_0x30']), (middle, 'roles', ['Known']),
                                 (explorer.functions[272], 'roles', ['function_0x20', 'Known'])):
            original = item[key]
            item[key] = value
            self.assertEqual(explorer.enclosed_controller_units(), {})
            item[key] = original

    def test_controller_entry_precedes_first_relocated_call(self):
        builder = ModuleBuilder(0x80)
        builder.pointer(0, 0x40)
        builder.word(4, 20)
        builder.word(0x40, addiu(29, 29, -32))
        builder.word(0x44, sw(RA, 8, 29))
        builder.call(0x48, 0x68)
        builder.word(0x50, jr(RA))
        builder.word(0x68, jr(RA))
        explorer = Explorer(Module('test', builder.build(0x10)), Names())
        self.assertEqual(explorer.text_start, 0x40)
        self.assertEqual(explorer.function_controllers[0]['entry'], 0x40)
        self.assertEqual(explorer.functions[0x40]['end'], 0x68)

        # The same words without a relocated pointer are insufficient evidence.
        builder.relocations = [r for r in builder.relocations if r[2] != R_32]
        explorer = Explorer(Module('test', builder.build(0x10)), Names())
        self.assertEqual(explorer.text_start, 0x48)

    @classmethod
    def setUpClass(cls):
        cls.names = Names()
        cls.explorer = Explorer(Module('TEST', sample_module()), cls.names)
        cls.report = cls.explorer.to_json()

    def test_relocation_puts_pointers_at_image_offsets(self):
        module = self.explorer.module
        self.assertEqual(module.word(0x04), 0x20)
        self.assertEqual(module.word(0x20), 0x10)
        self.assertEqual(module.addresses[0x104], EXTERNAL_BASES['ScriptImports'] + 8)
        self.assertEqual(module.calls[0x128], 0x190)

    def test_level_imports_belong_to_each_module(self):
        builder = ModuleBuilder(4)
        builder.SYMBOLS = ['image', '@100', '@108']
        first = Module('first', builder.build(0))
        builder.SYMBOLS = ['image', '@104']
        second = Module('second', builder.build(0))
        self.assertEqual(first.external(second.symbols[1]), ('@100', 4))
        self.assertEqual(second.external(second.symbols[1]), ('@104', 0))
        self.assertEqual(first.external(first.symbols[2] + 4), ('@108', 4))

    def test_standalone_state_run_starts_a_new_leaf_function(self):
        b = ModuleBuilder(0x128)
        root, separate_state, controller, leaf = 0x60, 0x80, 0xa0, 0x120
        b.pointer(4, 0x20)
        b.pointer(0x20, 0x10)
        b.text(0x10, 'Test')
        b.pointer(0x2c, root)
        b.pointer(0x3c, 0x100)   # Initialize
        b.pointer(separate_state, controller)
        b.pointer(controller, leaf)
        b.word(controller + 4, 0x14)
        b.address(0x100, T7, separate_state)
        b.word(0x108, sw(T7, 0x1c, A0))
        b.word(0x118, jr(RA))
        b.word(leaf, jr(RA))
        explorer = Explorer(Module('TEST', b.build(0)), self.names)
        self.assertEqual(explorer.functions[0x100]['end'], leaf)
        self.assertIsNone(explorer.states[separate_state]['owner'])
        self.assertIn(separate_state, explorer.functions[0x100]['state_changes'])

        # Taking the address of a lookalike table does not establish a state change.
        b.word(0x108, addiu(T7, ZERO, 0))
        b.word(0x10c, sw(T7, 0x1c, A0))
        explorer = Explorer(Module('TEST', b.build(0)), self.names)
        self.assertNotIn(separate_state, explorer.states)
        self.assertNotIn(leaf, explorer.functions)

    def test_script_states_and_properties(self):
        script, = self.report['scripts']
        self.assertEqual(script['name'], 'Test_Script')
        self.assertEqual(script['script_variables'], 0x10)
        self.assertEqual(script['properties'], [{'type': 'float', 'count': 1}, {'type': 'ref', 'count': 2}])
        self.assertEqual([state['name'] for state in script['states']], ['Test_Script:root', 'Test_Script:state1'])
        root, child = script['states']
        self.assertEqual(child['parent'], 'Test_Script:root')
        self.assertEqual(root['state_changes'], ['Test_Script:state1'])
        self.assertEqual(root['messages_handled'], [self.names.message(MESSAGE)])
        self.assertEqual(script['functions_table'], [{'slot': 0, 'function': 'Test_Script:state1.run', 'entry': 0x160}])

    def test_calls_strings_and_messages(self):
        script, = self.report['scripts']
        self.assertEqual(script['interfaces'], {self.names.interfaces[2]: 1})
        self.assertEqual(script['services'], {'SF.' + self.names.services[7]: 1})
        self.assertEqual(script['messages_sent'], [self.names.message(MESSAGE)])
        self.assertIn('/Anim/Test', script['strings'])
        functions = {function['entry']: function for function in script['functions']}
        self.assertEqual(functions[0x100]['input_size'], 0x14)
        self.assertEqual(functions[0x100]['data_size'], 0x4)
        self.assertIn(0x190, functions)

    def test_text_report_names_everything(self):
        text = text_report(self.report)
        self.assertIn('Script Test_Script', text)
        self.assertIn('state1', text)
        self.assertIn(self.names.interfaces[2], text)


if __name__ == '__main__':
    unittest.main()
