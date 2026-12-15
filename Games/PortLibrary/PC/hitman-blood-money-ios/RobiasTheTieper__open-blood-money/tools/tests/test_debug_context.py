import json
import unittest

from tools.debug_context import (REFERENCE, debug_context, declaration_string, function_identity, register_name,
                                 text_report, type_parts, type_string, type_table)
from matching.elf import ELF

CAN_OPERATE_OBJECT = '_ZN8ZHitman316CanOperateObjectEP7ZActionPA9_fPA3_fb'


def all_blocks(block, found):
    found.append(block)
    for child in block['blocks']:
        all_blocks(child, found)
    return found


def block_named(report, label):
    for block in all_blocks(report['scopes'], []):
        if block['label'] == label:
            return block
    raise AssertionError(f'{label} missing')


def local_named(block, name):
    for variable in block['locals']:
        if variable['name'] == name:
            return variable
    raise AssertionError(f'{name} missing from {block["label"]}')


def storage_summary(variable):
    storage = variable['storage']
    if storage['kind'] == 'register':
        return storage['register']
    if storage['kind'] == 'stack':
        return storage['sp_offset']
    return storage['address']


def entry(text, name=None, tag=None):
    return {'name': name, 'tag': tag, 'text': text}


class TypeRenderingTests(unittest.TestCase):
    def setUp(self):
        self.types = {1: entry('r1;4;0;', 'float', 't'), 2: entry('ar3;0;8;1'), 3: entry('r3;0;-1;', 'int', 't'),
                      4: entry('*2'), 5: entry('5'), 6: entry('*7'), 7: entry('f5'), 8: entry('k9'), 9: entry('*10'),
                      10: entry('xsZItem:'), 11: entry('k12'), 12: entry('*13'), 13: entry('k14'),
                      14: entry('r14;0;127;', 'char', 't'), 15: entry('&2'), 16: entry('B17'),
                      17: entry('@s8;-16;', 'bool', 't'), 18: entry('ar3;0;2;2')}

    def rendered(self, type_id):
        return type_string(type_parts(self.types, type_id))

    def test_pointers_references_and_arrays_use_c_declarator_order(self):
        self.assertEqual(self.rendered(2), 'float[9]')
        self.assertEqual(self.rendered(4), 'float (*)[9]')
        self.assertEqual(self.rendered(15), 'float (&)[9]')
        self.assertEqual(self.rendered(18), 'float[3][9]')
        self.assertEqual(declaration_string(type_parts(self.types, 4), 'm'), 'float (*m)[9]')
        self.assertEqual(declaration_string(type_parts(self.types, 2), 'm'), 'float m[9]')

    def test_const_binds_to_what_the_stab_qualifies(self):
        self.assertEqual(self.rendered(8), 'ZItem *const')
        self.assertEqual(self.rendered(11), 'const char *const')
        self.assertEqual(self.rendered(16), 'volatile bool')

    def test_void_and_function_pointers(self):
        self.assertEqual(self.rendered(5), 'void')
        self.assertEqual(declaration_string(type_parts(self.types, 6), 'fn'), 'void (*fn)(/* parameters unknown */)')

    def test_unknown_type_is_unresolved(self):
        self.assertIsNone(type_parts(self.types, 99))

    def test_visibility_digit_is_not_part_of_a_type_number(self):
        symbols = [{'stab': 0x80, 'name': 'ZFilePath:Tt1451=s264m_Value:/11452=ar71;0;259;2,0,2080;;'}]
        types = type_table(symbols)
        self.assertEqual(types[1451]['name'], 'ZFilePath')
        self.assertTrue(types[1452]['text'].startswith('ar71;0;259;2'))
        self.assertNotIn(11452, types)

    def test_debug_register_numbers(self):
        self.assertEqual(register_name(16), '$s0')
        self.assertEqual(register_name(30), '$fp')
        self.assertEqual(register_name(38), '$f0')
        self.assertEqual(register_name(58), '$f20')
        self.assertEqual(register_name(0xffffffff), 'optimized out')


@unittest.skipUnless(REFERENCE.exists(), 'extracted/HITMAN3.ELF is not present')
class ReferenceDebugTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.can_operate = debug_context(CAN_OPERATE_OBJECT)
        cls.soft_conversions = debug_context('_Z22DisableSoftConversionsb')
        cls.door_constructor = debug_context('ob_002d2494')
        cls.device_name = debug_context('_ZN9ZSysInput13GetDeviceNameEi')
        cls.fast_asin = debug_context('_Z9fast_asinf')

    def test_query_forms_name_the_same_function(self):
        elf = ELF(REFERENCE)
        by_id = function_identity('ob_003172c8', elf)
        self.assertEqual(by_id, function_identity(CAN_OPERATE_OBJECT, elf))
        self.assertEqual(by_id, function_identity('0x3172c8', elf))
        self.assertEqual((by_id['address'], by_id['size']), (0x3172c8, 5432))

    def test_can_operate_object_frame_and_parameters(self):
        report = self.can_operate
        self.assertTrue(report['stab_matches'])
        self.assertEqual(report['returns'], 'bool')
        self.assertEqual(report['frame']['size'], 0x220)
        self.assertEqual(report['frame']['gpr_save_top'], 0x208)
        self.assertEqual(report['frame']['saved_fprs'], ['$f20'])
        found = [(v['name'], storage_summary(v), v['type']) for v in report['parameters']]
        self.assertEqual(found, [('this', '$s6', 'ZHitman3 *const'), ('pAction', '$s2', 'ZAction *'),
                                 ('m0', '$a2', 'M33 *'), ('p0', '$a3', 'V3 *'), ('bUseValues', '$t0', 'bool')])

    def test_can_operate_object_scopes_match_the_assembly(self):
        report = self.can_operate
        self.assertEqual(report['block_base'], 'unit')
        self.assertEqual(report['problems'], [])
        outer = report['scopes']['blocks'][0]
        self.assertEqual((outer['label'], outer['start'], outer['end']), ('$LBB1801', 0x3172f8, 0x317510))
        self.assertEqual(storage_summary(local_named(outer, 'dwActionType')), '$s0')
        self.assertEqual(local_named(outer, 'pObject')['type'], 'ZGEOM *')
        self.assertEqual(storage_summary(local_named(block_named(report, '$LBB1812'), 'RRun')), 0x10)
        handled = local_named(block_named(report, '$LBB1816'), 'bHandled')
        self.assertEqual((handled['storage']['sp_offset'], handled['storage']['entry_sp_offset']), (0, -0x220))
        pickup = local_named(block_named(report, '$LBB1829'), 'fPickupRange')
        self.assertEqual((pickup['storage']['register'], pickup['storage']['number']), ('$f20', 58))
        inline = block_named(report, '$LBB1814')
        self.assertEqual(local_named(inline, 'this')['type'], 'ZHM3GameData *const')
        self.assertEqual(storage_summary(local_named(inline, 'this')), '$t7')
        self.assertEqual(inline['files'], ['hitman3/hitman3/hm3gamedata.h'])

    def test_blocks_nest_inside_the_function(self):
        report = self.can_operate
        start = report['function']['address']
        end = start + report['function']['size']
        for block in all_blocks(report['scopes'], []):
            self.assertTrue(start <= block['start'] <= block['end'] <= end, block['label'])
            for child in block['blocks']:
                self.assertTrue(block['start'] <= child['start'] <= child['end'] <= block['end'], child['label'])

    def test_source_switches_are_ordered_and_name_inlined_headers(self):
        sources = self.can_operate['sources']
        self.assertTrue(sources[0]['entry'])
        self.assertEqual((sources[0]['address'], sources[0]['file']), (0x3172c8, 'hitman3/characters/zhitman3.cpp'))
        addresses = [span['address'] for span in sources]
        self.assertEqual(addresses, sorted(addresses))
        game_data = [span for span in sources if span['address'] == 0x3173a8]
        self.assertEqual(game_data[0]['file'], 'hitman3/hitman3/hm3gamedata.h')
        self.assertEqual(game_data[0]['lines'], [155])
        self.assertEqual(sources[-1]['end'], 0x318800)

    def test_small_function_scopes(self):
        report = self.soft_conversions
        self.assertEqual(report['frame']['size'], 0x20)
        self.assertEqual([(v['name'], storage_summary(v), v['type']) for v in report['parameters']],
                         [('bStatus', '$a0', 'bool')])
        blocks = report['scopes']['blocks']
        self.assertEqual([(b['start'], b['end']) for b in blocks], [(0x100314, 0x100394), (0x1003a0, 0x100414)])
        for block in blocks:
            self.assertEqual([(v['declaration'], storage_summary(v)) for v in block['locals']],
                             [('volatile bool bRet', 0)])

    def test_constructor_locals_and_inlined_this(self):
        report = self.door_constructor
        self.assertEqual(report['function']['symbol'], '_ZN15CMatPosDoorAnimC1EP9ZBaseGeomS1_')
        self.assertEqual([(v['name'], storage_summary(v)) for v in report['parameters']],
                         [('this', '$s2'), ('pBaseThis', '$s0'), ('pColiObject', '$a2')])
        body = block_named(report, '$LBB2431')
        self.assertEqual([(v['declaration'], storage_summary(v)) for v in body['locals']],
                         [('CHUNKFILE *pChunk', '$v0'), ('float m0[9]', 0xa0), ('float p0[3]', 0xd0)])
        self.assertEqual(block_named(report, '$LBB2434')['files'], ['engine/timetype.h'])
        self.assertEqual(storage_summary(local_named(block_named(report, '$LBB2445'), 'this')), '$t7')

    def test_static_locals_and_live_ranges(self):
        report = self.device_name
        start = report['function']['address']
        variables = report['scopes']['locals'] + all_blocks(report['scopes'], [])[1]['locals']
        statics = [v for v in variables if v['storage']['kind'] == 'static']
        self.assertEqual(statics[0]['storage']['address'], 0x5d45a8)
        self.assertEqual(statics[0]['storage']['elf_symbol'], '_ZZN9ZSysInput13GetDeviceNameEiE6szName')
        self.assertEqual(statics[0]['type'], 'char[32]')
        ranged = [v for v in variables if v['live_range']]
        self.assertEqual(ranged[0]['name'], 'pkDevice')
        self.assertEqual(ranged[0]['storage']['register'], '$s5')
        live = ranged[0]['live_range']
        self.assertTrue(start <= live['start'] <= live['end'] <= start + report['function']['size'])

    def test_block_values_use_the_object_text_start(self):
        report = self.fast_asin
        self.assertEqual(report['unit']['text_start'], 0x121000)
        self.assertEqual(report['block_base'], 'unit')
        block = report['scopes']['blocks'][0]
        self.assertEqual((block['start'], block['end']), (0x121014, 0x1210f8))

    def test_text_and_json_output(self):
        text = text_report(self.can_operate)
        self.assertIn('$s6          ZHitman3 *const this', text)
        self.assertIn('$LBB1814  +0xe0..+0xe8  0x003173a8-0x003173b0  [in hitman3/hitman3/hm3gamedata.h]', text)
        self.assertIn('+0xe0  0x003173a8     32 bytes  hitman3/hitman3/hm3gamedata.h  line 155', text)
        self.assertEqual(json.loads(json.dumps(self.can_operate))['frame']['size'], 0x220)


if __name__ == '__main__':
    unittest.main()
