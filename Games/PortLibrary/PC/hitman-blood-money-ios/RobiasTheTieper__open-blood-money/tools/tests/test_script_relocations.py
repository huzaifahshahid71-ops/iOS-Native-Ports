import struct
import unittest
from types import SimpleNamespace
from unittest.mock import patch

from tools.port import match_scripts
from tools.tests.test_script_explorer import A0, T6, T7, ZERO, addiu, andi, jr, lui, lw

explorer = match_scripts.script_explorer
sdk = match_scripts.script_sdk
RelocationCheck = match_scripts.script_relocations.RelocationCheck


class ScriptRelocationTests(unittest.TestCase):
    def checker(self, words, sites, expected, data=b'', data_relocations=()):
        def section(index, name, flags, content):
            return {'index': index, 'name': name, 'flags': flags, 'data': content}

        def symbol(name, section, size=0, kind=0):
            return {'name': name, 'section': section, 'value': 0, 'type': kind, 'size': size}

        code = struct.pack(f'<{len(words)}I', *words)
        obj = SimpleNamespace(sections=[section(0, '', 0, b''), section(1, '.text', sdk.SHF_EXECINSTR, code),
                                       section(2, '.rodata', 0, data)],
                              symbols=[symbol('run', 1, len(code), sdk.STT_FUNC), symbol('callee', 0),
                                       symbol('', 2, kind=sdk.STT_SECTION), symbol('', 1, kind=sdk.STT_SECTION)],
                              relocations={1: sites, 2: data_relocations})
        module = SimpleNamespace(image=bytearray(160), calls={}, addresses={}, high_parts={}, pointers={},
                                 external_bases=explorer.EXTERNAL_BASES,
                                 string_at=lambda target: None)
        d = SimpleNamespace(module=module, names=SimpleNamespace(by_name={'run': 32, 'callee': 112}),
                            explorer=SimpleNamespace(functions={}),
                            relocation_kinds={32 + offset: kind for offset, kind in expected})
        return RelocationCheck(obj, d)

    def test_call_target_addend_and_relocation_kind(self):
        call = explorer.R_26
        check = self.checker([0x0c000001], [(0, call, 1)], [(0, call)])
        check.module.calls[32] = 116
        self.assertEqual(check.differences('run', 32), {})
        check.module.calls[32] = 112
        self.assertIn('wrong target', check.differences('run', 32)[0])
        check.original_kinds = {}
        self.assertIn('relocation kind', check.differences('run', 32)[0])

    def test_match_does_not_count_a_masked_call_with_the_wrong_target(self):
        call = explorer.R_26
        check = self.checker([0x0c000000], [(0, call, 1)], [(0, call)])
        check.module.calls[32] = 96
        check.module.word = lambda site: 0x0c000018
        d = SimpleNamespace(module=check.module, explorer=SimpleNamespace(functions={32: {'end': 36}}),
                            names=SimpleNamespace(by_name=check.names), relocation_kinds=check.original_kinds)
        errors = {}
        with patch.object(sdk, 'Object', return_value=check.obj):
            results = match_scripts.match_object('synthetic.o', d, errors)
        self.assertEqual(results['run'], (1, 1, 1, 0))
        self.assertIn('wrong target', errors['run'][0])

    def test_literal_bytes_width_and_signed_low_addend(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        check = self.checker([0x3c020001, 0x8c428000], [(0, hi, 2), (4, lo, 2)], [(0, hi), (4, lo)],
                             data=bytes(0x8000) + b'abcd')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.image[80:84] = b'abcd'
        self.assertEqual(check.differences('run', 32), {})
        check.module.image[83] = 0
        self.assertIn('wrong literal', check.differences('run', 32)[4])
        check.module.addresses[36] = 84
        self.assertIn('matching high half', check.differences('run', 32)[4])

    def test_switch_compares_every_destination_in_the_matching_function(self):
        hi, lo, ptr = explorer.R_HI16, explorer.R_LO16, explorer.R_32
        check = self.checker([0x3c020000, 0x8c420000, 0, 0], [(0, hi, 2), (4, lo, 2)], [(0, hi), (4, lo)],
                             struct.pack('<II', 8, 12), [(0, ptr, 3), (4, ptr, 3)])
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.pointers = {80: 40, 84: 44}
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.targets) for span in spans],
                         [(32, {0: 80, 4: 80}), (80, {0: 40, 4: 44})])
        check.module.pointers[84] = 40
        self.assertIn('wrong switch destination at table offset 0x4', check.differences('run', 32)[4])

    def test_strings_include_the_terminator_and_unknown_addresses_stay_unresolved(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        check = self.checker([0x3c020000, 0x24420000], [(0, hi, 2), (4, lo, 2)], [(0, hi), (4, lo)], b'catx')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.image[80:84] = b'cat\0'
        self.assertIn('unresolved', check.differences('run', 32)[4])
        check.module.string_at = lambda address: 'cat'
        self.assertIn('wrong literal', check.differences('run', 32)[4])
        check.obj.sections[2]['data'] = b'cat\0'
        self.assertEqual(check.differences('run', 32), {})
        # A store to a mutable address cannot be placed by matching initial bytes.
        check.obj.sections[1]['data'] = struct.pack('<II', 0x3c020000, 0xac420000)
        self.assertIn('unresolved instruction', check.differences('run', 32)[4])

    def test_empty_string_argument_requires_a_known_string_receiver(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        words = [lui(A0, 0), 0x0320f809, addiu(A0, A0, 0)]
        sites = [(0, hi, 2), (8, lo, 2)]
        check = self.checker(words, sites, [(0, hi), (8, lo)], b'\0')
        check.module.high_parts[32] = check.module.addresses[40] = 80
        self.assertIn('unresolved read-only address', check.differences('run', 32)[8])

        check.original_functions[32] = {'call_sites': {36: ['Silevelcontrol__Missionfailed']}}
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.data) for span in spans[1:]], [(80, b'\0')])
        check.obj.sections[2]['data'] = b'x'
        self.assertIn('wrong literal contents', check.differences('run', 32)[8])

    def test_empty_string_argument_preceding_mission_failed_call(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        ori_t7 = (0x0d << 26) | (15 << 21) | (15 << 16) | 0x20
        jalr_t7 = (15 << 21) | (31 << 11) | 0x09
        words = [lui(A0, 0), addiu(A0, A0, 0), ori_t7, jalr_t7]
        sites = [(0, hi, 2), (4, lo, 2)]
        check = self.checker(words, sites, [(0, hi), (4, lo)], b'\0')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.word = lambda addr: {40: ori_t7, 44: jalr_t7}.get(addr, 0)
        check.original_functions[32] = {'call_sites': {44: ['Silevelcontrol__Missionfailed']}}
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.data) for span in spans[1:]], [(80, b'\0')])
        # Clobbering $a0 before the call invalidates the match.
        clobber_a0 = addiu(A0, ZERO, 1)
        check.module.word = lambda addr: {40: clobber_a0, 44: jalr_t7}.get(addr, 0)
        self.assertIn('unresolved read-only address', check.differences('run', 32)[4])

    def test_empty_string_pointer_comparison_places_nul_byte(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        # addiu $t7, $t7, 0 followed by beql $t6, $t7, +1
        beql_t6_t7 = (0x14 << 26) | (14 << 21) | (15 << 16) | 1
        words = [lui(15, 0), addiu(15, 15, 0), beql_t6_t7]
        sites = [(0, hi, 2), (4, lo, 2)]
        check = self.checker(words, sites, [(0, hi), (4, lo)], b'\0')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.word = lambda addr: beql_t6_t7 if addr == 40 else 0
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.data) for span in spans[1:]], [(80, b'\0')])
        # One intervening lw into a different register before beq is also valid.
        lw_t7_a0 = lw(15, 0, A0)
        beq_t7_t6 = (0x04 << 26) | (15 << 21) | (14 << 16) | 1
        words_cse = [lui(14, 0), addiu(14, 14, 0), lw_t7_a0, beq_t7_t6]
        check_cse = self.checker(words_cse, sites, [(0, hi), (4, lo)], b'\0')
        check_cse.module.high_parts[32] = check_cse.module.addresses[36] = 80
        check_cse.module.word = lambda addr: {40: lw_t7_a0, 44: beq_t7_t6}.get(addr, 0)
        spans_cse = []
        self.assertEqual(check_cse.differences('run', 32, spans_cse), {})
        self.assertEqual([(span.address, span.data) for span in spans_cse[1:]], [(80, b'\0')])
        check.obj.sections[2]['data'] = b'x'
        self.assertIn('wrong literal contents', check.differences('run', 32)[4])

    def test_empty_string_pointer_store_places_nul_byte(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        # addiu $t6, $t6, 0 followed by unrelated instructions and sw $t6, 0x2b4($s1)
        sw_t6_s1 = (0x2b << 26) | (17 << 21) | (14 << 16) | 0x2b4
        ori_t7 = (0x0d << 26) | (15 << 21) | (15 << 16) | 0x10
        words = [lui(14, 0), addiu(14, 14, 0), ori_t7, sw_t6_s1]
        sites = [(0, hi, 2), (4, lo, 2)]
        check = self.checker(words, sites, [(0, hi), (4, lo)], b'\0')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.word = lambda addr: {40: ori_t7, 44: sw_t6_s1}.get(addr, 0)
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.data) for span in spans[1:]], [(80, b'\0')])
        # Clobbering $t6 before the store invalidates the match.
        clobber_t6 = addiu(14, ZERO, 1)
        check.module.word = lambda addr: {40: clobber_t6, 44: sw_t6_s1}.get(addr, 0)
        self.assertIn('unresolved read-only address', check.differences('run', 32)[4])

    def test_empty_string_argument_preceding_start_dialog_ex_call(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        A3 = 7
        daddu_t0_a3 = (A3 << 21) | (8 << 11) | 0x2d
        jalr_t7 = (15 << 21) | (31 << 11) | 0x09
        words = [lui(A3, 0), addiu(A3, A3, 0), daddu_t0_a3, jalr_t7]
        sites = [(0, hi, 2), (4, lo, 2)]
        check = self.checker(words, sites, [(0, hi), (4, lo)], b'\0')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.word = lambda addr: {40: daddu_t0_a3, 44: jalr_t7}.get(addr, 0)
        check.original_functions = {32: {'call_sites': {44: ['Dialog__Startdialogex']}}}
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.data) for span in spans[1:]], [(80, b'\0')])
        check.original_functions = {32: {'call_sites': {44: ['Other__Call']}}}
        self.assertIn('unresolved read-only address', check.differences('run', 32)[4])

    def test_empty_string_stored_in_branch_delay_slot(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        S1 = 17
        b_ins = (0x04 << 26) | 0x0000
        sw_t7_s1 = (0x2b << 26) | (S1 << 21) | (T7 << 16) | 0x2e8
        words = [lui(T7, 0), addiu(T7, T7, 0), b_ins, sw_t7_s1]
        sites = [(0, hi, 2), (4, lo, 2)]
        check = self.checker(words, sites, [(0, hi), (4, lo)], b'\0')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.word = lambda addr: {40: b_ins, 44: sw_t7_s1}.get(addr, 0)
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.data) for span in spans[1:]], [(80, b'\0')])

    def test_indexed_loads_from_anonymous_rodata_payload(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        lb = lambda rt, off, rs: (0x20 << 26) | (rs << 21) | (rt << 16) | (off & 0xffff)
        words = [lui(T7, 0), addiu(T7, T7, 0), lb(12, 0, T7), lb(13, 1, T7), lb(14, 2, T7)]
        sites = [(0, hi, 2), (4, lo, 2)]
        check = self.checker(words, sites, [(0, hi), (4, lo)], b'\xff\x01\x00')
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.word = lambda addr: {40: words[2], 44: words[3], 48: words[4]}.get(addr, 0)
        check.module.image[80:83] = b'\xff\x01\x00'
        spans = []
        self.assertEqual(check.differences('run', 32, spans), {})
        self.assertEqual([(span.address, span.data) for span in spans[1:]], [(80, b'\xff\x01\x00')])
        check.module.image[81] = 2
        self.assertIn('wrong literal contents', check.differences('run', 32)[4])

    def test_literal_bytes_can_be_placed_when_the_code_and_pool_order_change(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        check = self.checker([0x3c020000, 0x24420004], [(0, hi, 2), (4, lo, 2)], [], b'old\0cat\0')
        check.module.addresses[48] = 80
        check.module.word = lambda address: 0x24420000
        check.module.string_at = lambda address: 'cat'
        spans = list(check.pool_spans('run', 32, 52, set()))
        self.assertEqual([(span.address, span.data) for span in spans], [(80, b'cat\0')])
        self.assertEqual(check.pool_anchors[2], {(4, 80, 4)})
        check.pool_anchors.clear()
        check.module.addresses[44] = 84
        spans = list(check.pool_spans('run', 32, 52, set()))
        self.assertEqual([(span.address, span.data) for span in spans], [(84, b'cat\0'), (80, b'cat\0')])
        self.assertFalse(check.pool_anchors)
        check.obj.sections[2]['data'] = b'cat\0old\0'
        self.assertEqual(list(check.pool_spans('run', 32, 52, set())), [])

    def test_places_literal_padding_only_between_verified_adjacent_literals(self):
        hi, lo = explorer.R_HI16, explorer.R_LO16
        words = [lui(A0, 0), addiu(A0, A0, 0), lui(A0, 0), addiu(A0, A0, 8)]
        sites = [(0, hi, 2), (4, lo, 2), (8, hi, 2), (12, lo, 2)]
        check = self.checker(words, sites, [(offset, kind) for offset, kind, _ in sites],
                             b'cat\0' + bytes(4) + b'dog\0' + bytes(4) + struct.pack('<I', 5))
        check.obj.sections[2]['align'] = 8
        check.module.high_parts = {32: 80, 40: 88}
        check.module.addresses = {36: 80, 44: 88}
        check.module.image[80:92] = b'cat\0' + bytes(4) + b'dog\0'
        check.module.string_at = {80: 'cat', 88: 'dog'}.get

        self.assertEqual(list(check.pool_padding({80, 88}, set())), [])
        self.assertEqual(check.differences('run', 32, []), {})
        self.assertEqual([(span.address, span.data) for span in check.pool_padding({80, 88}, set())],
                         [(84, bytes(4))])
        self.assertEqual(list(check.pool_padding({80, 85, 88}, set())), [])
        check.relocations[2][16] = (explorer.R_32, 2)
        self.assertEqual(list(check.pool_padding({80, 88}, set())), [])

    def test_switch_table_can_anchor_compiled_section_end_padding(self):
        hi, lo, ptr = explorer.R_HI16, explorer.R_LO16, explorer.R_32
        sites = [(0, hi, 2), (4, lo, 2)]
        check = self.checker([0x3c020000, 0x24420000, 0], sites,
                             [(0, hi), (4, lo)], struct.pack('<II', 8, 0), [(0, ptr, 3)])
        check.obj.sections[2]['align'] = 8
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.pointers[80] = 40
        self.assertEqual(check.differences('run', 32, []), {})
        self.assertEqual([(span.address, span.data) for span in check.pool_padding({80, 88}, {80})],
                         [(84, bytes(4))])
        self.assertEqual(list(check.pool_padding({80}, {80})), [])
        self.assertEqual(list(check.pool_padding({80, 86, 88}, {80})), [])
        self.assertEqual(list(check.pool_padding({80, 88}, {80, 84})), [])
        check.module.image[86] = 1
        self.assertEqual(list(check.pool_padding({80, 88}, {80})), [])

    def test_partially_matching_function_can_supply_its_aligned_switch_table(self):
        hi, lo, ptr = explorer.R_HI16, explorer.R_LO16, explorer.R_32
        words = [0x3c020000, 0x24420000, 0, 0]
        check = self.checker(words, [(0, hi, 2), (4, lo, 2)], [(0, hi), (4, lo)],
                             struct.pack('<II', 8, 12), [(0, ptr, 3), (4, ptr, 3)])
        check.module.high_parts[32] = check.module.addresses[36] = 80
        check.module.pointers = {80: 40, 84: 44}
        check.module.word = lambda address: words[(address - 32) // 4]
        spans = list(check.pool_spans('run', 32, 48, set()))
        self.assertEqual([(span.address, span.targets) for span in spans], [(80, {0: 40}), (84, {0: 44})])
        self.assertEqual(check.pool_anchors[2], {(0, 80, 4), (4, 84, 4)})
        check.pool_anchors.clear()
        check.module.pointers[84] = 40
        spans = list(check.pool_spans('run', 32, 52, set()))
        self.assertEqual([(span.address, span.targets) for span in spans], [(80, {0: 40})])
        self.assertEqual(check.pool_anchors[2], {(0, 80, 4)})

    def test_displaced_resume_table_places_only_proven_destinations(self):
        hi, lo, ptr = explorer.R_HI16, explorer.R_LO16, explorer.R_32
        dispatch = [
            andi(T7, T7, 0x7fff), andi(T6, T7, 0xffff),
            (0x0b << 26) | (T6 << 21) | (T7 << 16) | 3,  # sltiu t7,t6,3
            (0x04 << 26) | (T7 << 21) | 10,              # beq t7,zero,default
            lw(A0, 0, A0),
            (T6 << 16) | (T7 << 11) | (2 << 6),         # sll t7,t6,2
            lui(T6, 0), addiu(T6, T6, 0),
            (T7 << 21) | (T6 << 16) | (T7 << 11) | 0x21,  # addu t7,t7,t6
            lw(T7, 0, T7), jr(T7), 0,
        ]
        original = [0, 0] + dispatch + [0] * 6
        # A second read-only address refers to an external function, outside the switch.
        compiled = [0] + dispatch + [0] * 5 + [lui(T7, 0), addiu(T7, T7, 12)]
        check = self.checker(compiled, [(28, hi, 2), (32, lo, 2), (72, hi, 2), (76, lo, 2)], [],
                             struct.pack('<4I', 64, 72, 72, 0), [(0, ptr, 3), (4, ptr, 3), (8, ptr, 3), (12, ptr, 1)])
        check.module.word = lambda address: original[(address - 32) // 4]
        check.module.high_parts[64] = check.module.addresses[68] = 144
        check.module.pointers = {144: 96, 148: 100, 152: 104}
        spans = list(check.pool_spans('run', 32, 112, set()))
        self.assertEqual([(span.address, span.targets) for span in spans], [(144, {0: 96}), (152, {0: 104})])
        self.assertEqual(check.pool_anchors[2], {(0, 144, 4), (8, 152, 4)})
        check.pool_anchors.clear()

        check.module.addresses[92] = 148
        original[15] = addiu(T7, ZERO, 148)
        self.assertEqual(list(check.pool_spans('run', 32, 112, set())), [])
        self.assertFalse(check.pool_anchors)
        del check.module.addresses[92]

        original[2] = andi(T7, T7, 0xffff)
        self.assertEqual(list(check.pool_spans('run', 32, 112, set())), [])
