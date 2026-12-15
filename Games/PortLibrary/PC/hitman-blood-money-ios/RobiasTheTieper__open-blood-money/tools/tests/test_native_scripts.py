import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/port'))

import native_scripts
import script_thunks

DECOMPILED = ROOT / 'port/scriptsdk/include/openblood/decompiled.h'
MEMBER = re.compile(r'^\s*(.+?)\(\*(\w+)\)\((.*)\);$')
POINTER = 'pointer'


def kind(type_name):
    type_name = type_name.replace('const ', '').strip()
    if type_name in ('', 'void'):
        return None
    if type_name == '...' or '*' in type_name:
        return POINTER if type_name != '...' else '...'
    if type_name == 'float':
        return 'float'
    if type_name in ('u64', 'ScriptTask', 'sGQCTask'):
        return 'word64'
    if type_name in ('ZSC_EVENT', 'ScriptEventArgument'):
        return 'event'
    return 'word'


def parameter_type(text):
    text = text.strip()
    if text == '...':
        return '...'
    return re.sub(r'\b\w+$', '', text).strip()


class NativeScriptsTest(unittest.TestCase):
    def test_adapters_take_the_scripts_declarations(self):
        declared = {}
        table = DECOMPILED.read_text().split('struct ScriptImportsTable {', 1)[1].split('\n};', 1)[0]
        for line in table.splitlines():
            match = MEMBER.match(line)
            if match:
                parameters = [kind(parameter_type(part)) for part in match.group(3).split(',')]
                declared[match.group(2)] = (kind(match.group(1)), [p for p in parameters if p])
        _, interfaces = script_thunks.load_interfaces()
        self.assertEqual(len(interfaces), 716)
        for function in interfaces:
            name = function['name']
            memory = script_thunks.return_kind(name, function['return']) == 'memory'
            parameters = [POINTER] if memory else []
            parameters += ['...' if p['type'] == '...' else kind(script_thunks.script_type(p['type']))
                           for p in function['parameters']]
            result = None if memory else kind(function['return'] if function['return'] in ('void', 'float')
                                              else script_thunks.script_type(function['return']))
            typed = declared.get(name + '_with_event', declared.get(name))
            self.assertEqual(typed, (result, parameters), name)

    def test_generated_thunks_are_current(self):
        self.assertEqual(script_thunks.OUTPUT.read_text(), script_thunks.generate())

    def test_scripts_pass_events_typed(self):
        events = [name[:-len('_with_event')] for name in re.findall(r'\(\*(\w+_with_event)\)', DECOMPILED.read_text())]
        untyped = re.compile(r'ScriptImports\.(' + '|'.join(events) + r')\(')
        found = []
        for level in native_scripts.LEVELS:
            for source in native_scripts.level_sources(level):
                for number, line in enumerate(source.read_text().splitlines(), 1):
                    if untyped.search(line):
                        found.append(f'{level}/{source.name}:{number}')
        self.assertEqual(found, [])

    def test_interface_pointers_take_no_struct_by_value(self):
        by_value = re.compile(r'\(\*[^)]*\)\([^;]*\b(v3|sCover|sDifficultySettings)\b [A-Za-z_,)]')
        found = []
        for level in native_scripts.LEVELS:
            for source in native_scripts.level_sources(level):
                for number, line in enumerate(source.read_text().splitlines(), 1):
                    if by_value.search(line):
                        found.append(f'{level}/{source.name}:{number}')
        self.assertEqual(found, [])

    def test_every_level_has_sources(self):
        for level in native_scripts.LEVELS:
            self.assertTrue(native_scripts.level_sources(level), level)

    def test_first_difference(self):
        self.assertIsNone(native_scripts.first_difference(['a', 'b'], ['a', 'b']))
        self.assertEqual(native_scripts.first_difference(['a', 'b'], ['a', 'c']), 1)
        self.assertEqual(native_scripts.first_difference(['a'], ['a', 'b']), 1)


if __name__ == '__main__':
    unittest.main()
