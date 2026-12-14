import struct
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.port import match_scripts

match = match_scripts.script_data_match
explorer = match_scripts.script_explorer
sdk = match_scripts.script_sdk


class ScriptMetadataTests(unittest.TestCase):
    def setUp(self):
        image = bytearray(48)
        struct.pack_into('<3I', image, 0, 0, 0, 126)
        struct.pack_into('<I', image, 16, 27)
        image[40:46] = b'Scene\0'
        module = explorer.Module('test', b''.join((
            struct.pack('<4I', 0, len(image), 0, 8), image,
            struct.pack('<3I', 2, 40, 16), struct.pack('<I', 0),
            struct.pack('<7I', 2, 0, 0, explorer.R_32, 1, 4, explorer.R_32),
        )))
        self.check = match.DataCheck(module, {
            'creator': match.Record(0, 12, name_pointer=True),
            'table': match.Record(16, 4),
        }, {})

        compiled = bytearray(40)
        struct.pack_into('<3I', compiled, 0, 32, 24, 126)
        struct.pack_into('<I', compiled, 24, 27)
        compiled[32:38] = b'Scene\0'
        self.obj = SimpleNamespace(sections=[{}, {'name': '.rodata', 'data': compiled}], symbols=[
            {'name': '', 'type': sdk.STT_SECTION, 'section': 1, 'value': 0},
            {'name': 'creator', 'type': sdk.STT_OBJECT, 'section': 1, 'value': 0, 'size': 12},
            {'name': 'table', 'type': sdk.STT_OBJECT, 'section': 1, 'value': 24, 'size': 4},
        ], relocations={1: [(0, explorer.R_32, 0), (4, explorer.R_32, 0)]})

    def test_checks_pointer_targets_and_contents_at_the_original_addresses(self):
        self.assertEqual(self.check.check(self.obj), {'creator': {}, 'table': {}})
        compiled = self.obj.sections[1]['data']
        compiled[32] = ord('X')
        compiled[24] = 28
        struct.pack_into('<I', compiled, 4, 25)
        errors = self.check.check(self.obj)
        self.assertIn('wrong script name', errors['creator'][0])
        self.assertIn('resolves to 0x11, expected 0x10', errors['creator'][4])
        self.assertIn('byte 0x1c, expected 0x1b', errors['table'][0])

    def test_rejects_matching_literal_words_without_relocations_and_extra_slots(self):
        struct.pack_into('<I', self.obj.sections[1]['data'], 4, 16)
        self.obj.relocations[1].pop()
        self.obj.symbols[-1]['size'] = 8
        errors = self.check.check(self.obj)
        self.assertEqual(errors['creator'][4], 'missing 32-bit pointer relocation')
        self.assertEqual(errors['table'][0], 'size 8, expected 4')

    def test_script_names_must_come_from_compiled_storage(self):
        self.obj.symbols.append({'name': 'str_28', 'type': sdk.STT_OBJECT, 'section': 0, 'value': 0, 'size': 0})
        self.obj.relocations[1][0] = (0, explorer.R_32, 3)
        struct.pack_into('<I', self.obj.sections[1]['data'], 0, 0)
        self.assertEqual(self.check.check(self.obj)['creator'][0], 'unresolved script name at 0x28')

    def test_only_identical_padding_between_known_adjacent_objects_is_placed(self):
        self.obj.path = Path('module.o')
        self.obj.sections[1]['align'] = 8
        compiled = self.obj.sections[1]['data']
        compiled[16:20] = compiled[24:28]
        self.obj.symbols[2]['value'] = 16
        struct.pack_into('<I', compiled, 4, 16)
        image = SimpleNamespace(spans=[], place=lambda span, owner: image.spans.append(span))
        self.assertEqual(self.check.check(self.obj, image), {'creator': {}, 'table': {}})
        self.assertIn((12, bytes(4)), [(span.address, span.data) for span in image.spans])
        compiled[13] = 1
        image.spans.clear()
        self.check.check(self.obj, image)
        self.assertFalse(any(span.address == 12 for span in image.spans))

    def test_reordered_metadata_uses_verified_alignment_fill_after_the_same_record(self):
        self.obj.path = Path('module.o')
        self.obj.sections[1]['align'] = 8
        self.obj.symbols.append({'name': 'other', 'type': sdk.STT_OBJECT, 'section': 1, 'value': 16, 'size': 4})
        module = self.check.module
        records = self.check.records | {'other': match.Record(24, 4)}
        image = SimpleNamespace(spans=[], place=lambda span, owner: image.spans.append(span))

        def padding():
            image.spans.clear()
            check = match.DataCheck(module, records, {})
            self.assertEqual(check.check(self.obj, image), {'creator': {}, 'table': {}, 'other': {}})
            return [(span.address, span.data) for span in image.spans if span.address == 12]

        self.assertEqual(padding(), [(12, bytes(4))])
        module.addresses[32] = 13
        self.assertEqual(padding(), [])
        del module.addresses[32]
        self.obj.symbols.append({'name': 'local_label', 'type': 0, 'section': 1, 'value': 13, 'size': 0})
        self.assertEqual(padding(), [])

    def test_section_end_fill_before_original_saved_object(self):
        self.obj.path = Path('module.o')
        self.obj.sections[1]['align'] = 4
        self.obj.sections.append({'name': '.data', 'data': bytes(8), 'align': 8})
        self.obj.symbols.append({'name': 'state', 'type': sdk.STT_OBJECT, 'section': 2, 'value': 0, 'size': 4})
        module = self.check.module
        records = self.check.records | {'state': match.Record(24, 4)}
        image = SimpleNamespace(spans=[], place=lambda span, owner: image.spans.append(span))

        check = match.DataCheck(module, records, {}, saved_starts=[32])
        self.assertEqual(check.check(self.obj, image), {'creator': {}, 'table': {}, 'state': {}})
        self.assertIn((28, bytes(4)), [(span.address, span.data) for span in image.spans])

        image.spans.clear()
        check = match.DataCheck(module, records, {})
        check.check(self.obj, image)
        self.assertFalse(any(span.address == 28 for span in image.spans))
