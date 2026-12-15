import re
import unittest
from types import SimpleNamespace

from tools.port import match_scripts
from tools.port import script_saved_storage as storage

C_TOKEN = re.compile(r'"(?:[^"\\]|\\.)*"|//[^\n]*|/\*.*?\*/', re.S)

LWC1, SWC1, SW, LBU, SB, LW = 0x31, 0x39, 0x2B, 0x24, 0x28, 0x23


def scalar_module(accesses, size=4, contents=b''):
    """One script with one raw saved static at 0x300, accessed by the given
    (opcode, rt) instructions from code at 0x200."""
    address = 0x300
    words = {0x20: 0x100}
    addresses = {}
    for number, (opcode, rt) in enumerate(accesses):
        site = 0x200 + number * 4
        words[site] = opcode << 26 | rt << 16
        addresses[site] = address
    image = bytearray(0x400)
    image[address:address + len(contents)] = contents
    module = SimpleNamespace(word=lambda site: words.get(site, 0), addresses=addresses, pointers={0x104: address},
                             image=bytes(image))
    creator = {'name': 'M11_M11_Shark', 'address': 0,
               'saved_statics': [{'type': 'raw', 'size': size, 'address': address}]}
    return SimpleNamespace(module=module, creators=[creator], is_code=lambda site: 0x200 <= site < 0x300)


class ModuleScalarTests(unittest.TestCase):
    def test_raw_storage_leaves_initialized_and_named_bytes_to_their_definitions(self):
        module = scalar_module([], contents=b'\1').module
        slots = ((1, {0x300, 0x301}), (2, {0x302, 0x308}), (4, {0x30c}))
        named = {'AlreadyRecovered': (0x303, 1)}
        self.assertEqual(match_scripts.zero_saved_scalar_storage(module, slots, named),
                         {'D_301': (0x301, 1), 'D_308': (0x308, 2), 'D_30c': (0x30c, 4)})

    def test_known_record_retains_the_descriptor_symbol(self):
        explorer = scalar_module([], size=200)
        explorer.module.name = 'M08'
        creator = explorer.creators[0]
        creator['name'] = 'M08_Socializingtourist'
        record, = storage.module_record_objects(explorer.module, creator)
        self.assertEqual(record.declaration(), 'REF M08_Socializingtourist_savedTouristScripts[50]; extern u8 D_300[];')
        self.assertEqual(record.metadata_pointer(), 'D_300')
        creator['saved_statics'][0]['size'] = 196
        self.assertEqual(storage.module_record_objects(explorer.module, creator), [])

    def test_a_float_read_and_written_as_one_is_typed_beside_its_bytes(self):
        explorer = scalar_module([(LWC1, 0), (SWC1, 0), (SW, 0)])
        obj, = storage.module_scalars(explorer, set())
        self.assertEqual((obj.address, obj.kind, obj.size), (0x300, 'f32', 4))
        self.assertEqual(obj.name, 'M11_M11_Shark_savedFedCount')
        self.assertEqual(obj.declaration(), 'f32 M11_M11_Shark_savedFedCount; extern u8 D_300[];')
        # The save descriptor table keeps pointing at the module's bytes.
        self.assertEqual(obj.metadata_pointer(), 'D_300')

    def test_unknown_or_mixed_types_stay_bytes(self):
        # An integer word store of a register, a non-zero initial value, a claimed
        # address and an unnamed index each keep the byte array.
        self.assertEqual(storage.module_scalars(scalar_module([(LWC1, 0), (SW, 2)]), set()), [])
        self.assertEqual(storage.module_scalars(scalar_module([(LWC1, 0), (LW, 2)]), set()), [])
        self.assertEqual(storage.module_scalars(scalar_module([(LWC1, 0)], contents=b'\1'), set()), [])
        self.assertEqual(storage.module_scalars(scalar_module([(LWC1, 0)]), {0x300}), [])
        self.assertEqual(storage.module_scalars(scalar_module([(LBU, 0), (SB, 0)], size=1), set()), [])
        self.assertEqual(storage.module_scalars(scalar_module([(0x25, 0), (0x29, 0)], size=2), set()), [])

    def test_a_sign_extended_saved_byte_is_signed(self):
        # lbu $t7, D; addiu $t7, $t7, 1; sb $t7, D; sll $t7, $t7, 24; sra $t7, $t7, 24
        explorer = scalar_module([(LBU, 15)], size=1)
        module = explorer.module
        words = {0x20: 0x100, 0x200: 0x900f0000 | 0, 0x204: 0x25ef0001, 0x208: 0xa02f0000,
                 0x20c: 0x000f7e00, 0x210: 0x000f7e03}
        module.word = lambda site: words.get(site, 0)
        module.addresses = {0x200: 0x300, 0x208: 0x300}
        self.assertTrue(storage.sign_extended(module, 0x200))
        obj, = storage.module_scalars(explorer, set(), saved_bytes={0x300})
        self.assertEqual(obj.kind, 's8')
        # Without the extension the decompiler's own u8 saved byte stands.
        words[0x20c] = 0
        self.assertFalse(storage.sign_extended(module, 0x200))
        self.assertEqual(storage.module_scalars(explorer, set(), saved_bytes={0x300}), [])

    def test_direct_form_names_the_scalar_and_keeps_other_views(self):
        obj = storage.SavedObject(0x11770, 'M11_M11_Shark_savedFedCount', 'f32', 4, module_bytes='D_11770')
        objects = {'D_11770': obj}
        text = ('    temp_f1 = (*(f32 *)D_11770) + temp_f20;\n'
                '    (*(f32 *)D_11770) = temp_f1;\n'
                '    (*(s32 *)D_11770) = 0;\n'
                '    pointer = D_11770;\n')
        direct = storage.use_objects(text, objects, C_TOKEN, direct=True)
        self.assertIn('temp_f1 = M11_M11_Shark_savedFedCount + temp_f20;', direct)
        self.assertIn('M11_M11_Shark_savedFedCount = temp_f1;', direct)
        self.assertIn('M11_M11_Shark_savedFedCount = 0.0f;', direct)
        self.assertIn('pointer = D_11770;', direct)
        # m2c's own form is kept unchanged as the other candidate.
        self.assertEqual(storage.use_objects(text, objects, C_TOKEN, direct=False), text)


class SignedSavedByteTests(unittest.TestCase):
    def test_a_signed_saved_byte_keeps_its_byte_declaration_and_names_the_scalar(self):
        obj = storage.SavedObject(0xbfd8, 'M09_M09_Guardhangar_savedGunTalkCount', 's8', 1,
                                  module_bytes='D_bfd8', byte_scalar=True)
        self.assertEqual(obj.declaration(), 's8 M09_M09_Guardhangar_savedGunTalkCount; extern u8 D_bfd8;')
        self.assertEqual(obj.metadata_pointer(), '&D_bfd8')
        name = obj.name
        text = ('    temp = D_bfd8 + 1;\n'
                '    D_bfd8 = temp;\n'
                '    if ((s8) D_bfd8 == 1) {\n'
                '    (*(s8 *)((u8 *)&D_bfd8)) = 0;\n'
                '    pointer = &D_bfd8;\n'
                '    other = D_bfd80;\n')
        direct = storage.use_objects(text, {'D_bfd8': obj}, C_TOKEN, direct=True)
        self.assertIn(f'temp = (*(u8 *)((u8 *)&{name})) + 1;', direct)
        self.assertIn(f'    {name} = temp;', direct)
        self.assertIn(f'if ({name} == 1)', direct)
        self.assertIn(f'    {name} = 0;', direct)
        self.assertIn('pointer = &D_bfd8;', direct)
        self.assertIn('other = D_bfd80;', direct)
        self.assertEqual(storage.use_objects(text, {'D_bfd8': obj}, C_TOKEN, direct=False), text)

    def test_direct_saved_animation_scalar_rewrites(self):
        obj = storage.SavedObject(0xe630, 'M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp',
                                  'anim', 2, module_bytes='D_e630')
        self.assertEqual(obj.declaration(),
                         'anim M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp; extern u8 D_e630[];')
        self.assertEqual(obj.metadata_pointer(), 'D_e630')
        text = (
            '    if ((s16)(*(anim *)D_e630) == 0) {\n'
            '        *(anim *)D_e630 = ScriptImports.Zlink__Getanim(actor, "/_Special/TasteWine_PickUp");\n'
            '    }\n'
            '    seg->clip = *(anim *)D_e630;\n'
        )
        direct = storage.use_objects(text, {'D_e630': obj}, C_TOKEN, direct=True)
        self.assertIn('if ((s16)M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp == 0)', direct)
        self.assertIn('M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp = ScriptImports.Zlink__Getanim(', direct)
        self.assertIn('seg->clip = M01_M01_Useable_Tastewine_savedAnim_Special_TasteWine_PickUp;', direct)
        self.assertEqual(storage.use_objects(text, {'D_e630': obj}, C_TOKEN, direct=False), text)


if __name__ == '__main__':
    unittest.main()
