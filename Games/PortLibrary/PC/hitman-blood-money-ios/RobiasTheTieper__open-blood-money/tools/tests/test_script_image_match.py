import struct
import unittest
from pathlib import Path
from types import SimpleNamespace

from tools.port import match_scripts
from tools.tests.test_script_explorer import ModuleBuilder, T7, addiu, jal, lui

image_match = match_scripts.script_image_match
fmt = match_scripts.script_explorer


class ScriptImageTests(unittest.TestCase):
    def layout(self):
        builder = ModuleBuilder(24)
        sf = ModuleBuilder.SYMBOLS.index('SF')
        builder.address(0, T7, 0x18002, sf)
        builder.call(8, 20)
        builder.pointer(12, 20)
        builder.word(20, 0x12345678)
        reference = builder.build(16)
        return image_match.ImageMatch(fmt.Module('TEST', reference), reference)

    def test_rebuilds_compiled_bytes_at_original_addresses_and_serializes_layout(self):
        audit = self.layout()
        # ELF uses the carried high half. The module file uses the uncarried one.
        compiled = struct.pack('<3I', lui(T7, 2), addiu(T7, T7, 0x8002), jal(4))
        target = fmt.EXTERNAL_BASES['SF'] + 0x18002
        audit.place(image_match.CompiledSpan(0, compiled, {0: target, 4: target, 8: 20}), 'code')
        audit.place(image_match.CompiledSpan(12, bytes(4), {0: 20}), 'pointer')
        self.assertTrue(audit.layout_matches)
        self.assertEqual(audit.coverage([(0, 24)]), {
            'matched': 16, 'size': 24, 'uncovered': [{'address': 16, 'size': 8}],
        })
        self.assertIsNone(audit.rebuild())
        audit.place(image_match.CompiledSpan(16, struct.pack('<2I', 0, 0x12345678)), 'data')
        self.assertEqual(audit.rebuild(), audit.reference)

    def test_missing_or_wrong_targets_cannot_cover_original_bytes(self):
        audit = self.layout()
        audit.place(image_match.CompiledSpan(12, struct.pack('<I', 20)), 'no pointer relocation')
        audit.place(image_match.CompiledSpan(12, bytes(4), {0: 16}), 'wrong pointer')
        audit.place(image_match.CompiledSpan(13, bytes(3)), 'partial pointer')
        self.assertEqual(audit.coverage([(12, 16)])['matched'], 0)
        self.assertEqual(len(audit.errors), 3)
        self.assertIsNone(audit.rebuild())

    def test_places_saved_reference_from_compiled_bss(self):
        audit = self.layout()
        sdk = match_scripts.script_sdk
        obj = SimpleNamespace(
            path=Path('module-support.o'),
            symbols=[{'name': 'savedHitman', 'section': 1, 'type': sdk.STT_OBJECT, 'value': 0, 'size': 4}],
            sections=[{}, {'type': sdk.SHT_NOBITS, 'data': b'', 'size': 4, 'flags': sdk.SHF_ALLOC}],
            relocations={},
        )
        audit.place_saved_storage(obj, {'savedHitman': (16, 4)})
        self.assertEqual(audit.coverage([(16, 24)]), {
            'matched': 4, 'size': 8, 'uncovered': [{'address': 20, 'size': 4}],
        })
        self.assertEqual(audit.errors, [])

    def test_places_bounded_linker_alignment_fill_only_when_justified(self):
        builder = ModuleBuilder(24)
        builder.word(0, 0x11223344)
        # 4..8 is unreferenced zero alignment fill before the 8-byte-aligned object at 8.
        builder.word(8, 0x55667788)
        builder.word(12, 0x99aabbcc)
        # 16..20 is non-zero (must not be filled); 20..24 is zero.
        builder.word(16, 0x00000001)
        reference = builder.build(8)
        audit = image_match.ImageMatch(fmt.Module('TEST', reference), reference)
        audit.place(image_match.CompiledSpan(0, struct.pack('<I', 0x11223344), alignment=4), 'first')
        audit.place(image_match.CompiledSpan(8, struct.pack('<2I', 0x55667788, 0x99aabbcc), alignment=8), 'second')
        audit.place_alignment_fill([(0, 24)])
        self.assertEqual(audit.coverage([(0, 24)]), {
            'matched': 16, 'size': 24, 'uncovered': [{'address': 16, 'size': 8}],
        })
        self.assertEqual(audit.errors, [])

    def test_rejects_alignment_fill_when_referenced_or_underaligned(self):
        builder = ModuleBuilder(16)
        builder.word(0, 0x11223344)
        builder.pointer(0, 4)  # References address 4 inside the zero gap.
        builder.word(8, 0x55667788)
        reference = builder.build(8)
        audit = image_match.ImageMatch(fmt.Module('TEST', reference), reference)
        audit.place(image_match.CompiledSpan(0, bytes(4), {0: 4}, alignment=8), 'first')
        audit.place(image_match.CompiledSpan(8, struct.pack('<I', 0x55667788), alignment=8), 'second')
        audit.place_alignment_fill([(0, 16)])
        self.assertEqual(audit.coverage([(0, 12)])['uncovered'], [{'address': 4, 'size': 4}])

        # Also reject a 4-byte gap when adjacent sections only require 4-byte alignment.
        builder2 = ModuleBuilder(12)
        builder2.word(0, 0x11223344)
        builder2.word(8, 0x55667788)
        reference2 = builder2.build(4)
        audit2 = image_match.ImageMatch(fmt.Module('TEST', reference2), reference2)
        audit2.place(image_match.CompiledSpan(0, struct.pack('<I', 0x11223344), alignment=4), 'first')
        audit2.place(image_match.CompiledSpan(8, struct.pack('<I', 0x55667788), alignment=4), 'second')
        audit2.place_alignment_fill([(0, 12)])
        self.assertEqual(audit2.coverage([(0, 12)])['uncovered'], [{'address': 4, 'size': 4}])

    def test_places_rodata_const_float_and_formats_exact_literal(self):
        saved = match_scripts.script_saved_storage
        for value in (1.0, 26.0, 150.0, 5.0, 1.1):
            raw = struct.pack('<f', value)
            literal = saved.format_f32_literal(raw)
            self.assertTrue(literal.endswith('f'))
            self.assertEqual(struct.pack('<f', float(literal[:-1])), raw)

        builder = ModuleBuilder(16)
        raw_one = struct.pack('<f', 1.0)
        raw_delay = struct.pack('<f', 26.0)
        builder.word(0, struct.unpack('<I', raw_one)[0])
        builder.word(4, struct.unpack('<I', raw_delay)[0])
        reference = builder.build(8)
        audit = image_match.ImageMatch(fmt.Module('TEST', reference), reference)
        sdk = match_scripts.script_sdk
        obj = SimpleNamespace(
            path=Path('M10_M10_Levelcontrol.o'),
            symbols=[
                {'name': 'constSpeed', 'section': 1, 'type': sdk.STT_OBJECT, 'value': 0, 'size': 4},
                {'name': 'constDelay', 'section': 1, 'type': sdk.STT_OBJECT, 'value': 4, 'size': 4},
            ],
            sections=[{}, {'type': 1, 'data': raw_one + raw_delay, 'size': 8, 'flags': sdk.SHF_ALLOC, 'align': 8}],
            relocations={},
        )
        audit.place_saved_storage(obj, {'constSpeed': (0, 4), 'constDelay': (4, 4)})
        self.assertEqual(audit.coverage([(0, 8)])['matched'], 8)
        self.assertEqual(audit.errors, [])
