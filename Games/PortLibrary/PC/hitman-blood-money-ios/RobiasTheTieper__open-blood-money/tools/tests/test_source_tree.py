"""Source-tree integration must detect missing code and propagate real edits."""

from copy import deepcopy
from dataclasses import replace
import hashlib
from pathlib import Path
import struct
import tempfile
import unittest
from unittest import mock

from matching.elf import Section, Symbol
from types import SimpleNamespace
from matching.source_tree import _anchored_guesses, _named_neighbour_address, _incoming_data_offsets, _reference_address, _reference_values, _disambiguated_address, _hinted_address, _named_vtable_placement, _data_addresses, _self_referencing_data_layout, _placement_matches, _unaligned_left_half, compose, data_content_checks, resolve_relocations, validate_manifest
from matching.hybrid import rebuild_executable
from tools.generate_sources import normalize_path
from test_matching import CODE, NAME, fixture


class SourceTreeTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.reference = fixture(self.root / "reference.elf", kind=2)
        self.manifest = {"version": 1, "text_address": 0x100000, "text_size": 12,
            "units": [{"source": "src/game.cpp", "functions": ["ob_00100004"]}],
            "ranges": [
                {"id": "ob_00100004", "symbol": NAME, "address": 0x100004, "size": 8,
                 "source": "src/game.cpp", "kind": "function",
                 "sha256": hashlib.sha256(CODE).hexdigest()}],
            "reference_ranges": [
                {"id": "ob_gap_00100000", "symbol": "<gap>", "address": 0x100000, "size": 4,
                 "object": "<unattributed .text ranges>", "kind": "gap",
                 "sha256": hashlib.sha256(bytes(4)).hexdigest()}]}
        self.objects = {"src/game.cpp": fixture(self.root / "game.o", name="ob_00100004")}

    def compose(self):
        return compose(self.reference, self.manifest, self.objects)

    def test_asm_only_tree_reconstructs_every_text_byte(self):
        old, new, cpp, rows = self.compose()
        self.assertEqual(old, new)
        self.assertEqual(cpp, [])
        self.assertEqual([r["mode"] for r in rows], ["reference", "asm"])

    def test_reference_ranges_copy_the_original_bytes(self):
        text = next(section for section in self.reference.sections if section.name == ".text")
        data = bytearray(self.reference.data)
        data[text.offset:text.offset + 4] = bytes.fromhex("0800e003")
        self.reference.data = bytes(data)
        self.manifest["reference_ranges"][0]["sha256"] = hashlib.sha256(bytes.fromhex("0800e003")).hexdigest()
        old, new, _, rows = self.compose()
        self.assertEqual(new[:4], bytes.fromhex("0800e003"))
        self.assertEqual(old, new)
        self.assertEqual(rows[0]["object"], "<unattributed .text ranges>")
        self.assertNotIn("source", rows[0])

    def test_reference_range_cannot_name_a_source_unit(self):
        self.manifest["reference_ranges"][0]["source"] = "src/game.cpp"
        with self.assertRaisesRegex(ValueError, "original object"):
            self.compose()

    def test_unit_range_cannot_move_into_reference_ranges_without_its_unit_list(self):
        moved = dict(self.manifest["ranges"].pop(), object="game.cpp")
        del moved["source"]
        self.manifest["reference_ranges"].append(moved)
        with self.assertRaisesRegex(ValueError, "range lists disagree"):
            self.compose()

    def test_replacing_one_include_with_cpp_is_discovered_without_editing_manifest(self):
        self.objects["src/game.cpp"] = fixture(self.root / "cpp.o")
        old, new, cpp, rows = self.compose()
        self.assertEqual(old, new)
        self.assertEqual(len(cpp), 1)
        self.assertEqual(rows[1]["mode"], "cpp")
        self.assertEqual(rebuild_executable(self.reference, old, new), self.reference.data)

    def test_original_assembly_in_cpp_keeps_its_mode_and_compiled_bytes(self):
        self.manifest["units"][0]["original_assembly"] = True
        changed = CODE[:-1] + b"\x01"
        self.objects["src/game.cpp"] = fixture(self.root / "assembly.o", code=changed)
        _, rebuilt, _, rows = self.compose()
        self.assertEqual(rows[1]["mode"], "s")
        self.assertFalse(rows[1]["exact"])
        self.assertEqual(rebuilt[4:], changed)

    def test_changed_assembly_reaches_rebuilt_executable(self):
        changed = CODE[:-1] + b"\x01"
        self.objects["src/game.cpp"] = fixture(self.root / "changed.o", code=changed, name="ob_00100004")
        old, new, _, rows = self.compose()
        self.assertEqual(new[4:], changed)
        self.assertFalse(rows[1]["exact"])
        self.assertNotEqual(rebuild_executable(self.reference, old, new), self.reference.data)

    def test_changed_cpp_is_not_replaced_by_reference_bytes(self):
        self.objects["src/game.cpp"] = fixture(self.root / "changed.o", code=CODE[:-1] + b"\x01")
        old, new, cpp, rows = self.compose()
        self.assertNotEqual(old, new)
        self.assertEqual(cpp[0].compiled, new[4:])
        self.assertEqual(rows[1]["mode"], "cpp")

    def test_missing_function_is_reported_with_its_unlisted_suspect(self):
        self.objects["src/game.cpp"] = fixture(self.root / "missing.o", name="other")
        old, new, _, rows = self.compose()
        self.assertTrue(rows[1]["missing"])
        self.assertFalse(rows[1]["exact"])
        self.assertEqual(rows[1]["unlisted"], ["other"])
        self.assertNotEqual(old, new)

    def test_compose_cache_reuses_unchanged_units(self):
        cache = {}
        first = compose(self.reference, self.manifest, self.objects, cache=cache)
        self.assertEqual(set(cache), {"src/game.cpp"})
        with mock.patch("matching.source_tree.compose_unit", side_effect=AssertionError("recomposed")):
            self.assertEqual(compose(self.reference, self.manifest, self.objects, cache=cache), first)

    def test_compose_cache_keeps_the_data_report(self):
        cache = {}
        first, second = [], []
        compose(self.reference, self.manifest, self.objects, cache=cache, data_report=first)
        with mock.patch("matching.source_tree.compose_unit", side_effect=AssertionError("recomposed")):
            compose(self.reference, self.manifest, self.objects, cache=cache, data_report=second)
        self.assertEqual(first, second)
        self.assertEqual([unit["unit"] for unit in first], ["src/game.cpp"])

    def test_compose_cache_recomposes_a_changed_object(self):
        cache = {}
        compose(self.reference, self.manifest, self.objects, cache=cache)
        changed = CODE[:-1] + b"\x01"
        self.objects["src/game.cpp"] = fixture(self.root / "changed.o", code=changed, name="ob_00100004")
        old, new, _, rows = compose(self.reference, self.manifest, self.objects, cache=cache)
        self.assertEqual(new[4:], changed)
        self.assertFalse(rows[1]["exact"])

    def test_compose_cache_recomposes_after_a_manifest_change(self):
        cache = {}
        compose(self.reference, self.manifest, self.objects, cache=cache)
        self.manifest["ranges"][0]["display_name"] = "renamed"
        with mock.patch("matching.source_tree.compose_unit", side_effect=AssertionError("recomposed")):
            with self.assertRaisesRegex(AssertionError, "recomposed"):
                compose(self.reference, self.manifest, self.objects, cache=cache)

    def test_cpp_and_asm_for_same_function_fails(self):
        obj = self.objects["src/game.cpp"]
        obj.symbols.append(replace(obj.function("ob_00100004")[0], name=NAME))
        with self.assertRaisesRegex(ValueError, "both implementations"):
            self.compose()

    def test_new_unmapped_helper_fails(self):
        obj = self.objects["src/game.cpp"]
        obj.symbols.append(replace(obj.function("ob_00100004")[0], name="unmapped_helper"))
        with self.assertRaisesRegex(ValueError, "unlisted functions"):
            self.compose()

    def test_unreached_weak_template_function_absent_from_reference_is_ignored(self):
        """A template member only a discarded constructor variant calls was dropped by the original link."""
        obj = self.objects["src/game.cpp"]
        obj.symbols.append(replace(obj.function("ob_00100004")[0], name="_ZN4ListIiE5ClearEv", binding=2))
        _, _, cpp, rows = self.compose()
        self.assertEqual(len(rows), len(self.manifest["ranges"]) + len(self.manifest["reference_ranges"]))

    def test_unreferenced_structor_variant_absent_from_reference_is_ignored(self):
        self.reference.symbols = [replace(symbol, name="_ZN5ProbeC1Ev") if symbol.name == NAME else symbol
                                  for symbol in self.reference.symbols]
        for row in self.manifest["ranges"]:
            if row["symbol"] == NAME:
                row["symbol"] = "_ZN5ProbeC1Ev"
        obj = fixture(self.root / "ctor.o", name="_ZN5ProbeC1Ev")
        obj.symbols.append(replace(obj.function("_ZN5ProbeC1Ev")[0], name="_ZN5ProbeC2Ev"))
        self.objects["src/game.cpp"] = obj
        _, _, cpp, rows = self.compose()
        self.assertEqual(rows[1]["mode"], "cpp")
        self.assertEqual(len(cpp), 1)

    def test_function_local_static_trampoline_matches_across_numbering(self):
        """GCC numbers __tcf_N per translation unit; the number carries no information."""
        from matching.source_tree import _tcf_aliases
        rows = [{"symbol": "__tcf_1", "size": 28, "kind": "function", "address": 0x1000}]
        def symbol(size):
            return SimpleNamespace(size=size)
        candidate = {"__tcf_0": [symbol(28)]}
        self.assertEqual(_tcf_aliases(rows, candidate, {"__tcf_1"}), {"__tcf_1": "__tcf_0"})
        self.assertEqual(_tcf_aliases(rows, {"__tcf_0": [symbol(32)]}, {"__tcf_1"}), {})
        self.assertEqual(_tcf_aliases(rows, {"__tcf_0": [symbol(28)], "__tcf_2": [symbol(28)]},
                                      {"__tcf_1"}), {})
        two = [{"symbol": "__tcf_1", "size": 28, "kind": "function", "address": 0x1000},
               {"symbol": "__tcf_2", "size": 28, "kind": "function", "address": 0x1020}]
        self.assertEqual(_tcf_aliases(two, {"__tcf_0": [symbol(28)], "__tcf_3": [symbol(28)]},
                                      {"__tcf_1", "__tcf_2"}), {})
        self.assertEqual(_tcf_aliases(two, {"__tcf_0": [symbol(28)], "__tcf_3": [symbol(32)]},
                                      {"__tcf_1", "__tcf_2"}), {"__tcf_1": "__tcf_0"})

    def test_stubbed_trampoline_row_never_takes_an_emitted_one(self):
        """A row that still has its assembly fallback already has a body at its address."""
        from matching.source_tree import _tcf_aliases
        def symbol(size):
            return SimpleNamespace(size=size)
        stubbed = [{"id": "ob_00100000", "symbol": "__tcf_1", "size": 28, "kind": "function",
                    "address": 0x1000},
                   {"id": "ob_00100020", "symbol": "__tcf_2", "size": 28, "kind": "function",
                    "address": 0x1020}]
        emitted = {"__tcf_0": [symbol(28)], "ob_00100020": [symbol(28)]}
        self.assertEqual(_tcf_aliases(stubbed, emitted, {"__tcf_1", "__tcf_2"}),
                         {"__tcf_1": "__tcf_0"})

    def test_structor_variant_present_in_reference_must_be_listed(self):
        obj = self.objects["src/game.cpp"]
        obj.symbols.append(replace(obj.function("ob_00100004")[0], name="_ZN5ProbeC2Ev"))
        with self.assertRaisesRegex(ValueError, "unlisted functions"):
            self.compose()

    def test_two_high_relocations_share_one_low_relocation(self):
        code = struct.pack("<III", 0x3C0F0000, 0x3C0F0000, 0x25EF0010)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".rodata", "symbol_value": 0, "symbol_section": 2},
            {"offset": 4, "type": 5, "symbol": ".rodata", "symbol_value": 0, "symbol_section": 2},
            {"offset": 8, "type": 6, "symbol": ".rodata", "symbol_value": 0, "symbol_section": 2},
        ]
        layout = {".rodata": [(0, 0x5A0000), (0x10, 0x5B8000)]}
        patched = resolve_relocations(self.reference, "shared", code, relocations,
                                      {".rodata": 0x5A0000}, layout)
        high = ((0x5B8000 + 0x8000) >> 16) & 0xFFFF
        self.assertEqual(struct.unpack("<III", patched),
                         (0x3C0F0000 | high, 0x3C0F0000 | high, 0x25EF0000 | 0x8000))

    def test_low_relocation_after_its_pair_keeps_the_high_half_of_a_large_section(self):
        relocations = [
            {"offset": 4, "type": 5, "symbol": ".data", "symbol_value": 0, "symbol_section": 2},
            {"offset": 8, "type": 6, "symbol": ".data", "symbol_value": 0, "symbol_section": 2},
            {"offset": 0, "type": 5, "symbol": ".data", "symbol_value": 0, "symbol_section": 2},
            {"offset": 12, "type": 6, "symbol": ".data", "symbol_value": 0, "symbol_section": 2},
        ]
        code = struct.pack("<IIII", 0x3C110002, 0x3C110002, 0x922F8520, 0xA2208520)
        layout = {".data": [(0, 0x4E6288), (0x18520, 0x4E67B8)]}
        patched = resolve_relocations(self.reference, "statics", code, relocations,
                                      {".data": 0x4E6288}, layout)
        self.assertEqual(struct.unpack("<IIII", patched),
                         (0x3C11004E, 0x3C11004E, 0x922F67B8, 0xA22067B8))

    def test_second_low_relocation_takes_its_upper_half_from_the_high_before_it(self):
        code = struct.pack("<III", 0x3C110002, 0x922F8520, 0xA2208520)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".data", "symbol_value": 0, "symbol_section": 3},
            {"offset": 4, "type": 6, "symbol": ".data", "symbol_value": 0, "symbol_section": 3},
            {"offset": 8, "type": 6, "symbol": ".data", "symbol_value": 0, "symbol_section": 3},
        ]
        layout = {".data": [(0, 0x4D0000), (0x18520, 0x4E67B8)]}
        patched = resolve_relocations(self.reference, "statics", code, relocations,
                                      {".data": 0x4D0000}, layout)
        self.assertEqual(struct.unpack("<III", patched),
                         (0x3C11004E, 0x922F67B8, 0xA22067B8))

    def test_local_code_hi_lo_uses_placed_function(self):
        code = struct.pack("<II", 0x3C040000, 0x24840024)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        patched = resolve_relocations(self.reference, "finalizer", code, relocations,
                                      code_layout={1: [(0x20, 0x10, 0x39A244)]})
        self.assertEqual(struct.unpack("<II", patched), (0x3C04003A, 0x2484A248))

    def test_local_code_hi_lo_preserves_signed_low_addend(self):
        code = struct.pack("<II", 0x3C040002, 0x2484FFFC)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        patched = resolve_relocations(self.reference, "finalizer", code, relocations,
                                      code_layout={1: [(0x1FFF0, 0x20, 0x4FFFF0)]})
        self.assertEqual(struct.unpack("<II", patched), (0x3C040050, 0x2484FFFC))

    def test_local_code_highs_can_share_one_low(self):
        code = struct.pack("<III", 0x3C040000, 0x3C050001, 0x24840010)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 8, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        patched = resolve_relocations(self.reference, "finalizer", code, relocations,
                                      code_layout={1: [(0, 0x20, 0x100000), (0x10000, 0x20, 0x200000)]})
        self.assertEqual(struct.unpack("<III", patched), (0x3C040010, 0x3C050020, 0x24840010))

    def test_local_code_shared_low_rejects_incompatible_placement(self):
        code = struct.pack("<III", 0x3C040000, 0x3C050001, 0x24840010)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 8, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        with self.assertRaisesRegex(ValueError, "incompatible placed addresses"):
            resolve_relocations(self.reference, "finalizer", code, relocations,
                                code_layout={1: [(0, 0x20, 0x100000), (0x10000, 0x20, 0x200040)]})

    def test_local_code_high_can_follow_its_low(self):
        code = struct.pack("<II", 0x2484FFFC, 0x3C040002)
        relocations = [
            {"offset": 0, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        patched = resolve_relocations(self.reference, "finalizer", code, relocations,
                                      code_layout={1: [(0x1FFF0, 0x20, 0x4FFFF0)]})
        self.assertEqual(struct.unpack("<II", patched), (0x2484FFFC, 0x3C040050))

    def test_local_code_hi_lo_rejects_target_outside_placed_functions(self):
        code = struct.pack("<II", 0x3C040000, 0x24840030)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        with self.assertRaisesRegex(ValueError, "does not land in a placed function"):
            resolve_relocations(self.reference, "finalizer", code, relocations,
                                code_layout={1: [(0x20, 0x10, 0x39A244)]})

    def test_local_code_high_rejects_missing_low(self):
        code = struct.pack("<I", 0x3C040000)
        relocations = [{"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
                        "symbol_section": 1, "section_symbol": True}]
        with self.assertRaisesRegex(ValueError, "high relocation without a low pair"):
            resolve_relocations(self.reference, "finalizer", code, relocations,
                                code_layout={1: [(0, 0x10, 0x39A244)]})

    def test_local_code_high_does_not_pair_with_another_section(self):
        code = struct.pack("<II", 0x3C040000, 0x24840000)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 2, "section_symbol": True},
        ]
        with self.assertRaisesRegex(ValueError, "high relocation without a low pair"):
            resolve_relocations(self.reference, "finalizer", code, relocations,
                                code_layout={1: [(0, 0x10, 0x39A244)], 2: [(0, 0x10, 0x49A244)]})

    def test_local_code_low_without_high_uses_placed_function(self):
        code = struct.pack("<I", 0x24840024)
        relocations = [{"offset": 0, "type": 6, "symbol": ".text", "symbol_value": 0,
                        "symbol_section": 1, "section_symbol": True}]
        patched = resolve_relocations(self.reference, "finalizer", code, relocations,
                                      code_layout={1: [(0x20, 0x10, 0x39A244)]})
        self.assertEqual(struct.unpack("<I", patched), (0x2484A248,))

    def test_local_code_pair_rejects_invalid_low_offset(self):
        code = struct.pack("<II", 0x3C040000, 0x24840000)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 12, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        with self.assertRaisesRegex(ValueError, "invalid relocation offset"):
            resolve_relocations(self.reference, "finalizer", code, relocations,
                                code_layout={1: [(0, 0x10, 0x39A244)]})

    def test_function_section_relocation_preserves_local_code_identity(self):
        obj = fixture(self.root / "section-target.o", code=struct.pack("<I", 4),
                      relocation=True, duplicate=True)
        data = bytearray(obj.data)
        struct.pack_into("<IIIBBH", data, obj.sections[2].offset + 32, 0, 0, 0, 3, 0, 1)
        struct.pack_into("<I", data, obj.sections[5].offset + 4, (2 << 8) | 2)
        obj.path.write_bytes(data)
        obj = type(obj)(obj.path)
        _, code, relocations = obj.function(NAME)
        self.assertTrue(relocations[0]["section_symbol"])
        self.assertEqual(relocations[0]["symbol"], ".text")
        patched = resolve_relocations(self.reference, "finalizer", code, relocations,
                                      code_layout={1: [(4, 4, 0x39A244)]})
        self.assertEqual(struct.unpack("<I", patched), (0x39A244,))

    def test_function_named_relocation_is_not_a_section_symbol(self):
        obj = fixture(self.root / "named-target.o", relocation=True)
        self.assertFalse(obj.function(NAME)[2][0]["section_symbol"])

    def test_local_code_hi_lo_rejects_unplaced_section(self):
        code = struct.pack("<II", 0x3C040000, 0x24840004)
        relocations = [
            {"offset": 0, "type": 5, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
            {"offset": 4, "type": 6, "symbol": ".text", "symbol_value": 0,
             "symbol_section": 1, "section_symbol": True},
        ]
        with self.assertRaisesRegex(ValueError, "relocation target"):
            resolve_relocations(self.reference, "finalizer", code, relocations,
                                code_layout={2: [(0, 0x10, 0x39A244)]})

    def pointer_table_fixture(self, raw, placed, relocation_offsets=(8, 12), hints=None, relocation_kind=2):
        candidate = self.objects["src/game.cpp"]
        index = len(candidate.sections)
        section = replace(candidate.sections[1], name=".rodata", flags=2, size=len(raw))
        reference_section = replace(section, address=0x600000, offset=len(self.reference.data), size=len(placed))
        self.reference.sections.append(reference_section)
        self.reference.data += placed
        relocations = [{"offset": offset, "type": relocation_kind, "symbol": ".rodata", "symbol_value": 0,
                        "symbol_section": index, "section_symbol": True} for offset in relocation_offsets]
        return _self_referencing_data_layout(candidate, self.reference, index, section, raw,
                                             relocations, hints or {})

    def test_pointer_table_selects_duplicate_literal_by_full_content(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0Bbb\0" + struct.pack("<III", 0x600000, 0x600008, 0)
        self.assertEqual(self.pointer_table_fixture(raw, placed),
                         [(0, 0x600000), (4, 0x600008), (8, 0x60000C)])

    def test_duplicate_pointer_tables_take_the_contiguous_copy(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        table = struct.pack("<III", 0x600000, 0x600004, 0)
        placed = b"Aaa\0Bbb\0" + table + table
        self.assertEqual(self.pointer_table_fixture(raw, placed),
                         [(0, 0x600000), (4, 0x600004), (8, 0x600008)])

    def test_duplicate_pointer_tables_without_a_contiguous_copy_stay_ambiguous(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        table = struct.pack("<III", 0x600000, 0x600004, 0)
        placed = b"Aaa\0Bbb\0" + bytes(4) + table + bytes(4) + table
        with self.assertRaisesRegex(ValueError, "ambiguous self-referencing data placement"):
            self.pointer_table_fixture(raw, placed)

    def test_pointer_table_placement_obeys_code_hint(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        table = struct.pack("<III", 0x600000, 0x600004, 0)
        placed = b"Aaa\0Bbb\0" + table + table
        self.assertEqual(self.pointer_table_fixture(raw, placed, hints={8: {(2, 0x600008, 8)}}),
                         [(0, 0x600000), (4, 0x600004), (8, 0x600008)])

    def test_pointer_table_rejects_contradictory_code_hint(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 0)
        with self.assertRaisesRegex(ValueError, "no consistent original placement"):
            self.pointer_table_fixture(raw, placed, hints={8: {(2, 0x600010, 8)}})

    def test_pointer_table_rejects_changed_literal(self):
        raw = b"Aaa\0Bbx\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 0)
        with self.assertRaisesRegex(ValueError, "chunk has no original placement"):
            self.pointer_table_fixture(raw, placed)

    def test_pointer_table_compares_unrelocated_bytes(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 1)
        with self.assertRaisesRegex(ValueError, "no consistent original placement"):
            self.pointer_table_fixture(raw, placed)

    def test_pointer_table_rejects_changed_target_order(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 4, 0, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 0)
        with self.assertRaisesRegex(ValueError, "no consistent original placement"):
            self.pointer_table_fixture(raw, placed)

    def test_pointer_table_rejects_out_of_section_target(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 99, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 0)
        with self.assertRaisesRegex(ValueError, "target outside section"):
            self.pointer_table_fixture(raw, placed)

    def test_pointer_table_rejects_relocatable_target_chunk(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 8, 4, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600008, 0x600004, 0)
        with self.assertRaisesRegex(ValueError, "depends on a relocatable chunk"):
            self.pointer_table_fixture(raw, placed)

    def test_pointer_table_rejects_invalid_relocation_offset(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 0)
        with self.assertRaisesRegex(ValueError, "invalid self-referencing data relocation offset"):
            self.pointer_table_fixture(raw, placed, relocation_offsets=(9, 12))

    def test_pointer_table_rejects_excessive_ambiguity_without_truncation(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0" + bytes(4) + b"Bbb\0" * 4097 + struct.pack("<III", 0x600000, 0x600008, 0)
        with self.assertRaisesRegex(ValueError, "exceeds ambiguity budget"):
            self.pointer_table_fixture(raw, placed)

    def test_pointer_table_takes_the_contiguous_copy_of_a_frequent_literal(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0" + b"Bbb\0" * 4097 + struct.pack("<III", 0x600000, 0x600004, 0)
        self.assertEqual(self.pointer_table_fixture(raw, placed)[:2], [(0, 0x600000), (4, 0x600004)])

    def test_data_addresses_places_same_section_pointer_table(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0Bbb\0" + struct.pack("<III", 0x600000, 0x600008, 0)
        candidate = fixture(self.root / "pointer-table.o", duplicate=True)
        index = len(candidate.sections)
        data = bytearray(candidate.data)
        struct.pack_into("<IIIBBH", data, candidate.sections[2].offset + 32, 0, 0, 0, 3, 0, index)
        candidate.symbols[2] = Symbol("", 0, 0, 3, index)
        data_offset = len(data)
        data.extend(raw)
        relocation_offset = len(data)
        data.extend(struct.pack("<IIII", 8, (2 << 8) | 2, 12, (2 << 8) | 2))
        candidate.data = bytes(data)
        section = replace(candidate.sections[1], name=".rodata", flags=2,
                          offset=data_offset, size=len(raw))
        candidate.sections.append(section)
        candidate.sections.append(replace(candidate.sections[5], name=".rel.rodata", info=index,
                                          offset=relocation_offset, size=16))
        self.reference.sections.append(replace(section, address=0x600000,
                                               offset=len(self.reference.data), size=len(placed)))
        self.reference.data += placed
        addresses, layouts = _data_addresses(candidate, self.reference)
        self.assertEqual(addresses[".rodata"], 0x600000)
        self.assertEqual(layouts[".rodata"], [(0, 0x600000), (4, 0x600008), (8, 0x60000C)])

    def test_pointer_table_rejects_unsupported_self_relocation(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 0)
        for kind in (4, 5, 6):
            with self.subTest(kind=kind):
                with self.assertRaisesRegex(ValueError, "unsupported self-referencing data relocation"):
                    self.pointer_table_fixture(raw, placed, relocation_kind=kind)

    def cross_section_pointer_fixture(self):
        candidate = fixture(self.root / "cross-section.o", duplicate=True)
        data_index = len(candidate.sections)
        literal_index = data_index + 1
        data = bytearray(candidate.data)
        struct.pack_into("<IIIBBH", data, candidate.sections[2].offset + 32,
                         0, 0, 0, 3, 0, literal_index)
        candidate.symbols[2] = Symbol("", 0, 0, 3, literal_index)
        pointer_offset = len(data)
        data.extend(struct.pack("<I", 5))
        literal_offset = len(data)
        literal = b"Left\0Right\0\0"
        data.extend(literal)
        relocation_offset = len(data)
        data.extend(struct.pack("<II", 0, (2 << 8) | 2))
        candidate.data = bytes(data)
        candidate.sections.extend([
            replace(candidate.sections[1], name=".data", flags=3,
                    offset=pointer_offset, size=4),
            replace(candidate.sections[1], name=".rodata", flags=2,
                    offset=literal_offset, size=len(literal)),
            replace(candidate.sections[5], name=".rel.data", info=data_index,
                    offset=relocation_offset, size=8)])
        reference = fixture(self.root / "cross-section.elf", kind=2)
        reference.sections.extend([
            replace(candidate.sections[data_index], address=0x700000,
                    offset=len(reference.data)),
            replace(candidate.sections[literal_index], address=0x600000,
                    offset=len(reference.data) + 4)])
        reference.data += struct.pack("<I", 0x600005) + literal
        return candidate, reference

    def test_data_pointer_resolves_later_literal_section_with_addend(self):
        candidate, reference = self.cross_section_pointer_fixture()
        addresses, layouts = _data_addresses(candidate, reference)
        self.assertEqual(addresses[".rodata"], 0x600000)
        self.assertEqual(addresses[".data"], 0x700000)
        self.assertEqual(layouts[".data"], [(0, 0x700000)])

    def test_data_contents_match_after_resolving_relocations(self):
        candidate, reference = self.cross_section_pointer_fixture()
        addresses, layouts = _data_addresses(candidate, reference)
        self.assertEqual(data_content_checks(candidate, reference, addresses, layouts), (3, []))

    def test_data_contents_report_a_literal_that_differs_at_its_placed_address(self):
        candidate, reference = self.cross_section_pointer_fixture()
        addresses, layouts = _data_addresses(candidate, reference)
        literal = reference.sections[-1]
        data = bytearray(reference.data)
        data[literal.offset + 5:literal.offset + 10] = b"Wrong"
        reference.data = bytes(data)
        checked, mismatches = data_content_checks(candidate, reference, addresses, layouts)
        self.assertEqual(checked, 3)
        self.assertEqual([(m["section"], m["address"], m["actual"], m["reference"], m["first_difference"],
                           m["padding_only"], m["referenced_by"]) for m in mismatches],
                         [(".rodata", "0x600005", '"Right"', '"Wrong"', 0, False, ["data .data"])])

    def test_incoming_offsets_come_from_pointers_into_the_section(self):
        candidate, _ = self.cross_section_pointer_fixture()
        literal_index = len(candidate.sections) - 2
        self.assertEqual(dict(_incoming_data_offsets(candidate)), {literal_index: {5}})

    def test_named_data_pointer_selects_the_literal_copy_it_points_to(self):
        candidate, reference = self.cross_section_pointer_fixture()
        data_index = len(candidate.sections) - 3
        candidate.symbols.append(Symbol("gTable", 0, 4, 1, data_index))
        literal = reference.sections[-1]
        reference.sections[-1] = replace(literal, size=0x1c)
        reference.data += bytes(4) + b"Left\0Right\0\0"
        data = bytearray(reference.data)
        struct.pack_into("<I", data, reference.sections[-2].offset, 0x600015)
        reference.data = bytes(data)
        reference.symbols.append(Symbol("gTable", 0x700000, 4, 1, len(reference.sections) - 2))
        addresses, layouts = _data_addresses(candidate, reference)
        self.assertEqual(addresses[".rodata"], 0x600010)
        self.assertEqual(data_content_checks(candidate, reference, addresses, layouts)[1], [])

    def test_guessed_chunk_moves_next_to_its_placed_neighbour(self):
        _, reference = self.cross_section_pointer_fixture()
        content = b"Left\0Right\0\0"
        self.assertEqual(_anchored_guesses(reference, content, [(0, 0x123), (5, 0x600005)], {0: set()}),
                         [(0, 0x600000), (5, 0x600005)])
        self.assertEqual(_anchored_guesses(reference, b"Lost\0Right\0\0", [(0, 0x123), (5, 0x600005)],
                                           {0: set()}),
                         [(0, 0x123), (5, 0x600005)])

    def test_data_pointer_rejects_missing_literal_placement(self):
        candidate, reference = self.cross_section_pointer_fixture()
        literal = candidate.sections[-2]
        data = bytearray(candidate.data)
        data[literal.offset:literal.offset + literal.size] = b"MissingText\0"
        candidate.data = bytes(data)
        with self.assertRaisesRegex(ValueError, "no original placement"):
            _data_addresses(candidate, reference)

    def test_cross_section_pointer_cycle_is_rejected(self):
        candidate, reference = self.cross_section_pointer_fixture()
        data_index = len(candidate.sections) - 3
        literal_index = data_index + 1
        data = bytearray(candidate.data)
        struct.pack_into("<IIIBBH", data, candidate.sections[2].offset + 16,
                         0, 0, 0, 3, 0, data_index)
        candidate.symbols[1] = Symbol("", 0, 0, 3, data_index)
        relocation_offset = len(data)
        data.extend(struct.pack("<II", 0, (1 << 8) | 2))
        candidate.data = bytes(data)
        candidate.sections.append(replace(candidate.sections[5], name=".rel.rodata",
                                           info=literal_index, offset=relocation_offset, size=8))
        with self.assertRaisesRegex(ValueError, "cyclic cross-section"):
            _data_addresses(candidate, reference)

    def test_named_pointer_table_is_placed_by_name_when_its_copies_are_ambiguous(self):
        candidate = fixture(self.root / "named-table.o", duplicate=True)
        index = len(candidate.sections)
        data = bytearray(candidate.data)
        struct.pack_into("<IIIBBH", data, candidate.sections[2].offset + 32, 0, 0, 0, 3, 0, index)
        candidate.symbols[2] = Symbol("", 0, 0, 3, index)
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        section_offset = len(data)
        data.extend(raw)
        relocation_offset = len(data)
        data.extend(struct.pack("<IIII", 8, (2 << 8) | 2, 12, (2 << 8) | 2))
        candidate.data = bytes(data)
        candidate.sections.extend([
            replace(candidate.sections[1], name=".rodata", flags=2, offset=section_offset, size=len(raw)),
            replace(candidate.sections[5], name=".rel.rodata", info=index, offset=relocation_offset, size=16)])
        candidate.symbols.append(Symbol("gTable", 8, 12, 1, index))
        reference = fixture(self.root / "named-table.elf", kind=2)
        table = struct.pack("<III", 0x600000, 0x600004, 0)
        placed = b"Aaa\0Bbb\0" + bytes(4) + table + bytes(4) + table
        reference.sections.append(replace(candidate.sections[index], address=0x600000,
                                          offset=len(reference.data), size=len(placed)))
        reference.data += placed
        with self.assertRaisesRegex(ValueError, "ambiguous self-referencing"):
            _data_addresses(candidate, reference)
        reference.symbols.append(Symbol("gTable", 0x60001c, 12, 1, len(reference.sections) - 1))
        addresses, layouts = _data_addresses(candidate, reference)
        self.assertEqual(layouts[".rodata"], [(0, 0x600000), (4, 0x600004), (8, 0x60001c)])
        self.assertEqual(data_content_checks(candidate, reference, addresses, layouts)[1], [])

    def test_small_anonymous_object_is_placed_beside_a_named_neighbour(self):
        named = {1: (0x700001, 1), 8: (0x700010, 4)}
        self.assertEqual(_named_neighbour_address(named, 0, 1), 0x700000)
        self.assertEqual(_named_neighbour_address(named, 2, 3), 0x700002)
        self.assertEqual(_named_neighbour_address(named, 12, 16), 0x700014)
        self.assertIsNone(_named_neighbour_address(named, 4, 6))

    def test_named_pointer_does_not_order_data_sections(self):
        candidate, reference = self.cross_section_pointer_fixture()
        data_index = len(candidate.sections) - 3
        literal_index = data_index + 1
        name = NAME[1:]
        data = bytearray(candidate.data)
        struct.pack_into("<IIIBBH", data, candidate.sections[2].offset + 16,
                         2, 0, 4, 0x11, 0, data_index)
        candidate.symbols[1] = Symbol(name, 0, 4, 1, data_index)
        literal = candidate.sections[literal_index]
        data[literal.offset:literal.offset + 4] = bytes(4)
        relocation_offset = len(data)
        data.extend(struct.pack("<II", 0, (1 << 8) | 2))
        candidate.data = bytes(data)
        candidate.sections.append(replace(candidate.sections[5], name=".rel.rodata",
                                           info=literal_index, offset=relocation_offset, size=8))
        original = bytearray(reference.data)
        struct.pack_into("<I", original, reference.sections[-1].offset, 0x700000)
        reference.data = bytes(original)
        reference.symbols.append(Symbol(name, 0x700000, 4, 1, len(reference.sections) - 2))
        addresses, layouts = _data_addresses(candidate, reference)
        self.assertEqual(addresses[".rodata"], 0x600000)
        self.assertEqual(addresses[".data"], 0x700000)
        self.assertEqual(data_content_checks(candidate, reference, addresses, layouts)[1], [])

    def test_pointer_table_rejects_out_of_bounds_relocation_offsets(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0" + struct.pack("<III", 0x600000, 0x600004, 0)
        for offset in (-4, len(raw)):
            with self.subTest(offset=offset):
                with self.assertRaisesRegex(ValueError, "invalid self-referencing data relocation offset"):
                    self.pointer_table_fixture(raw, placed, relocation_offsets=(offset, 12))

    def test_pointer_table_ignores_unpaired_hint_without_addend(self):
        raw = b"Aaa\0Bbb\0" + struct.pack("<III", 0, 4, 0)
        placed = b"Aaa\0Bbb\0Bbb\0" + struct.pack("<III", 0x600000, 0x600008, 0)
        self.assertEqual(self.pointer_table_fixture(raw, placed, hints={None: {(5, 0x3C040060, None)}}),
                         [(0, 0x600000), (4, 0x600008), (8, 0x60000C)])

    def test_duplicate_data_hint_uses_reference_immediate(self):
        self.assertTrue(_placement_matches([(6, 0x7420, 0)], 0x587420))
        self.assertFalse(_placement_matches([(6, 0x7420, 0)], 0x5874F0))
        self.assertTrue(_placement_matches([(5, 0x0058, 0), (6, 0x7420, 0)], 0x587420))
        self.assertFalse(_placement_matches([(5, 0x0059, 0)], 0x587420))

    def test_data_hint_checks_its_own_addend(self):
        self.assertTrue(_placement_matches([(6, 0x7427, 7)], 0x587420))
        self.assertTrue(_placement_matches([(6, 0x7427, 0x17)], 0x587420, base=0x10))
        self.assertFalse(_placement_matches([(6, 0x7420, 7)], 0x587420))

    def test_unaligned_left_half_is_not_a_chunk_start(self):
        ldl = (0x1a << 26) | 0x7427
        ldr = (0x1b << 26) | 0x7420
        self.assertTrue(_unaligned_left_half({(6, ldl, 7), (5, 0x0058, 7)}))
        self.assertFalse(_unaligned_left_half({(6, ldr, 0)}))
        self.assertFalse(_unaligned_left_half({(5, 0x0058, 7)}))

    def test_hinted_address_comes_from_original_high_and_low_words(self):
        hints = {(5, 0x3C0F0051, 0), (6, 0xADE0C400, 0)}
        self.assertEqual(_hinted_address(hints, 0), 0x50C400)
        self.assertEqual(_hinted_address({(5, 0x3C0F0051, 8), (6, 0xADE0C408, 8)}, 8), 0x50C408)

    def test_hinted_address_rejects_disagreeing_words(self):
        self.assertIsNone(_hinted_address({(5, 0x3C0F0051, 0), (6, 0xADE0C400, 0), (6, 0xADE0C410, 0)}, 0))
        self.assertEqual(_hinted_address({(2, 0x50C404, 4)}, 0), 0x50C400)

    def test_repeated_reference_name_uses_the_address_the_original_encodes(self):
        data = Section(".data", 1, 3, 0x500000, 0, 0x1000, 0, 0, 4, 0)
        reference = SimpleNamespace(sections=[Section("", 0, 0, 0, 0, 0, 0, 0, 0, 0), data],
                                    symbols=[Symbol("MSG_GETNAME", 0x500010, 4, 1, 1),
                                             Symbol("MSG_GETNAME", 0x500800, 4, 1, 1)])
        relocation = {"symbol": "MSG_GETNAME", "type": 6, "offset": 0}
        original = struct.pack("<I", 0x8C820800)
        self.assertEqual(_disambiguated_address(reference, relocation, 0x8C820000, original), 0x500800)
        with self.assertRaisesRegex(ValueError, "not one defined"):
            _disambiguated_address(reference, relocation, 0x8C820000, None)

    def test_untyped_vutext_symbol_is_a_relocation_target(self):
        vutext = Section(".vutext", 1, 6, 0x488000, 0, 0x1000, 0, 0, 4, 0)
        reference = SimpleNamespace(
            sections=[Section("", 0, 0, 0, 0, 0, 0, 0, 0, 0), vutext],
            symbols=[Symbol("VColClip_Begin", 0x488FD0, 0, 0, 1)])
        self.assertEqual(_reference_values(reference, "VColClip_Begin"), {0x488FD0})

    def test_untyped_text_symbol_stays_rejected(self):
        text = Section(".text", 1, 6, 0x100000, 0, 0x1000, 0, 0, 4, 0)
        reference = SimpleNamespace(
            sections=[Section("", 0, 0, 0, 0, 0, 0, 0, 0, 0), text],
            symbols=[Symbol("label", 0x100004, 0, 0, 1)])
        with self.assertRaisesRegex(ValueError, "not one defined"):
            _reference_address(reference, "label")

    def test_typed_data_symbol_wins_over_a_vutext_label(self):
        data = Section(".data", 1, 3, 0x500000, 0, 0x1000, 0, 0, 4, 0)
        vutext = Section(".vutext", 1, 6, 0x488000, 0, 0x1000, 0, 0, 4, 0)
        reference = SimpleNamespace(
            sections=[Section("", 0, 0, 0, 0, 0, 0, 0, 0, 0), data, vutext],
            symbols=[Symbol("g_Value", 0x500010, 4, 0, 1),
                     Symbol("g_Value", 0x488100, 0, 0, 2)])
        self.assertEqual(_reference_values(reference, "g_Value"), {0x500010})

    def test_missing_name_still_fails_with_a_vutext_section_present(self):
        vutext = Section(".vutext", 1, 6, 0x488000, 0, 0x1000, 0, 0, 4, 0)
        reference = SimpleNamespace(
            sections=[Section("", 0, 0, 0, 0, 0, 0, 0, 0, 0), vutext],
            symbols=[Symbol("VColClip_Begin", 0x488FD0, 0, 0, 1)])
        with self.assertRaisesRegex(ValueError, "not one defined"):
            _reference_address(reference, "Missing")

    def test_unplaceable_data_section_only_affects_functions_using_it(self):
        obj = self.objects["src/game.cpp"]
        obj.sections.append(replace(obj.sections[1], name=".rodata", flags=2,
                                    offset=0, size=1, kind=1))
        old, new, _, rows = self.compose()
        self.assertEqual(old, new)
        self.assertTrue(all(row["exact"] for row in rows))

    def vtable_objects(self, name="_ZTV5Probe", content=None):
        if content is None:
            content = struct.pack("<IIII", 0, 0, 0x100004, 0x100004)
        reference = fixture(self.root / "vtable-reference.elf", kind=2)
        candidate = fixture(self.root / "vtable-candidate.o")
        reference_data = content + bytes(0x40 - len(content)) + content + bytes(16)
        reference_index = len(reference.sections)
        reference.sections.append(replace(reference.sections[1], name=".rodata", flags=2,
                                          address=0x200000, offset=len(reference.data),
                                          size=len(reference_data), kind=1))
        reference.data += reference_data
        reference.symbols.extend([
            Symbol("_ZTV4Base", 0x200000, len(content), 1, reference_index),
            Symbol(name, 0x200040, len(content), 1, reference_index)])
        candidate_index = len(candidate.sections)
        candidate.sections.append(replace(candidate.sections[1], name=".gnu.linkonce.d." + name,
                                          flags=3, address=0, offset=len(candidate.data),
                                          size=len(content), kind=1))
        candidate.data += content
        candidate.symbols.append(Symbol(name, 0, len(content), 1, candidate_index))
        return candidate, reference

    def test_named_vtable_selects_its_identity_among_equal_tables(self):
        candidate, reference = self.vtable_objects()
        addresses, layouts = _data_addresses(candidate, reference)
        self.assertEqual(addresses["_ZTV5Probe"], 0x200040)
        self.assertEqual(layouts[".gnu.linkonce.d._ZTV5Probe"], [(0, 0x200040)])
        code = struct.pack("<II", 0x3C040000, 0x24840008)
        relocations = [
            {"offset": 0, "type": 5, "symbol": "_ZTV5Probe"},
            {"offset": 4, "type": 6, "symbol": "_ZTV5Probe"}]
        self.assertEqual(struct.unpack("<II", resolve_relocations(reference, "constructor", code,
                         relocations, addresses, layouts)), (0x3C040020, 0x24840048))

    def test_named_vtable_validates_relocated_content(self):
        candidate, reference = self.vtable_objects()
        data_index = len(candidate.sections) - 1
        section = candidate.sections[data_index]
        data = bytearray(candidate.data)
        struct.pack_into("<I", data, section.offset + 8, 0)
        candidate.data = bytes(data)
        relocation = struct.pack("<II", 8, (1 << 8) | 2)
        candidate.sections.append(replace(candidate.sections[5], name=".rel.vtable", info=data_index,
                                          offset=len(candidate.data), size=len(relocation)))
        candidate.data += relocation
        addresses, _ = _data_addresses(candidate, reference)
        self.assertEqual(addresses["_ZTV5Probe"], 0x200040)

    def test_named_vtable_rejects_different_content_even_if_another_table_matches(self):
        candidate, reference = self.vtable_objects()
        changed = struct.pack("<IIII", 0, 0, 0x100008, 0x100004)
        section = candidate.sections[-1]
        candidate.data = candidate.data[:section.offset] + changed
        section = reference.sections[-1]
        data = bytearray(reference.data)
        data[section.offset:section.offset + len(changed)] = changed
        reference.data = bytes(data)
        with self.assertRaisesRegex(ValueError, "named vtable content or size differs"):
            _data_addresses(candidate, reference)

    def test_named_vtable_rejects_reference_size_mismatch(self):
        candidate, reference = self.vtable_objects()
        reference.symbols = [replace(symbol, size=8) if symbol.name == "_ZTV5Probe" else symbol
                             for symbol in reference.symbols]
        with self.assertRaisesRegex(ValueError, "named vtable content or size differs"):
            _data_addresses(candidate, reference)

    def test_named_vtable_rejects_multiple_reference_addresses(self):
        candidate, reference = self.vtable_objects()
        reference.symbols.append(Symbol("_ZTV5Probe", 0x200000, 16, 1, len(reference.sections) - 1))
        with self.assertRaisesRegex(ValueError, "multiple reference addresses"):
            _data_addresses(candidate, reference)

    def test_named_vtable_preserves_duplicate_symbols_at_one_address(self):
        candidate, reference = self.vtable_objects()
        reference.symbols.append(reference.symbols[-1])
        self.assertEqual(_data_addresses(candidate, reference)[0]["_ZTV5Probe"], 0x200040)

    def test_named_vtable_requires_complete_candidate_object(self):
        candidate, reference = self.vtable_objects()
        candidate.symbols = [replace(symbol, size=8) if symbol.name == "_ZTV5Probe" else symbol
                             for symbol in candidate.symbols]
        self.assertIsNone(_named_vtable_placement(candidate, reference, len(candidate.sections) - 1,
                                                candidate.data[-16:]))

    def test_named_vtable_does_not_anchor_unknown_symbols(self):
        candidate, reference = self.vtable_objects()
        reference.symbols = [symbol for symbol in reference.symbols if symbol.name != "_ZTV5Probe"]
        self.assertIsNone(_named_vtable_placement(candidate, reference, len(candidate.sections) - 1,
                                                candidate.data[-16:]))

    def test_named_vtable_does_not_change_ordinary_data_placement(self):
        candidate, reference = self.vtable_objects(name="gData")
        data = bytearray(reference.data)
        data[reference.sections[-1].offset] = 1
        reference.data = bytes(data)
        self.assertIsNone(_named_vtable_placement(candidate, reference, len(candidate.sections) - 1,
                                                candidate.data[-16:]))
        self.assertEqual(_data_addresses(candidate, reference)[0]["gData"], 0x200040)

    def test_named_vtable_requires_allocated_reference_data(self):
        candidate, reference = self.vtable_objects()
        reference.sections[-1] = replace(reference.sections[-1], flags=0)
        self.assertIsNone(_named_vtable_placement(candidate, reference, len(candidate.sections) - 1,
                                                candidate.data[-16:]))

    def test_named_vtable_includes_bounded_zero_alignment_padding(self):
        candidate, reference = self.vtable_objects()
        candidate.sections[-1] = replace(candidate.sections[-1], size=20, alignment=8)
        candidate.data += bytes(4)
        addresses, layouts = _data_addresses(candidate, reference)
        self.assertEqual(addresses["_ZTV5Probe"], 0x200040)
        self.assertEqual(layouts[".gnu.linkonce.d._ZTV5Probe"], [(0, 0x200040)])

    def test_named_vtable_does_not_treat_nonzero_tail_as_padding(self):
        candidate, reference = self.vtable_objects()
        candidate.sections[-1] = replace(candidate.sections[-1], size=20, alignment=8)
        candidate.data += b"\x01\0\0\0"
        self.assertIsNone(_named_vtable_placement(candidate, reference, len(candidate.sections) - 1,
                                                candidate.data[-20:]))

    def test_named_vtable_does_not_ignore_excessive_zero_tail(self):
        candidate, reference = self.vtable_objects()
        candidate.sections[-1] = replace(candidate.sections[-1], size=24, alignment=8)
        candidate.data += bytes(8)
        self.assertIsNone(_named_vtable_placement(candidate, reference, len(candidate.sections) - 1,
                                                candidate.data[-24:]))

    def test_named_vtable_does_not_absorb_another_named_object(self):
        for kind in (0, 1):
            candidate, reference = self.vtable_objects()
            index = len(candidate.sections) - 1
            candidate.sections[index] = replace(candidate.sections[index], size=20, alignment=8)
            candidate.data += bytes(4)
            candidate.symbols.append(Symbol("unknownData", 16, 4, kind, index))
            self.assertIsNone(_named_vtable_placement(candidate, reference, index, candidate.data[-20:]))

    def test_named_vtable_validates_reference_padding_bytes(self):
        candidate, reference = self.vtable_objects()
        candidate.sections[-1] = replace(candidate.sections[-1], size=20, alignment=8)
        candidate.data += bytes(4)
        data = bytearray(reference.data)
        data[reference.sections[-1].offset + 0x50] = 1
        reference.data = bytes(data)
        with self.assertRaisesRegex(ValueError, "named vtable content or size differs"):
            _data_addresses(candidate, reference)

    def vtable_objects_with_hint(self, address):
        candidate, reference = self.vtable_objects()
        index = len(candidate.sections) - 1
        symbol = candidate.symbols[1]
        data = bytearray(candidate.data)
        struct.pack_into("<I", data, candidate.sections[1].offset + symbol.value, 0)
        table = candidate.sections[2]
        symbols = candidate.slice(table.offset, table.size) + struct.pack("<IIIBBH", 0, 0, 0, 3, 0, index)
        candidate.sections[2] = replace(table, offset=len(data), size=len(symbols))
        data.extend(symbols)
        relocation = struct.pack("<II", symbol.value, (2 << 8) | 2)
        candidate.sections[5] = replace(candidate.sections[5], offset=len(data), size=len(relocation))
        data.extend(relocation)
        candidate.data = bytes(data)
        candidate.symbols.append(Symbol("", 0, 0, 3, index))
        data = bytearray(reference.data)
        struct.pack_into("<I", data, reference.sections[1].offset + 4, address)
        reference.data = bytes(data)
        return candidate, reference

    def test_named_vtable_preserves_matching_section_relocation_hints(self):
        candidate, reference = self.vtable_objects_with_hint(0x200040)
        self.assertEqual(_data_addresses(candidate, reference)[0]["_ZTV5Probe"], 0x200040)

    def test_named_vtable_rejects_contradictory_section_relocation_hints(self):
        candidate, reference = self.vtable_objects_with_hint(0x200000)
        with self.assertRaisesRegex(ValueError, "contradicts reference relocation hints"):
            _data_addresses(candidate, reference)

    def test_named_vtable_rejects_changed_unreferenced_final_slot(self):
        candidate, reference = self.vtable_objects()
        section = candidate.sections[-1]
        data = bytearray(candidate.data)
        struct.pack_into("<I", data, section.offset + section.size - 4, 0x100008)
        candidate.data = bytes(data)
        with self.assertRaisesRegex(ValueError, "named vtable content or size differs"):
            _data_addresses(candidate, reference)

    def test_mips_call_relocation_uses_reference_address(self):
        self.reference.symbols = [Symbol("_Z6Targeti", 0x123454, 8, 2, 1)]
        code = struct.pack("<I", 0x0C000000)
        relocation = [{"offset": 0, "type": 4, "symbol": "_Z6Targeti",
                       "symbol_index": 1, "symbol_value": 0, "symbol_section": 0}]
        expected = struct.pack("<I", 0x0C000000 | ((0x123454 >> 2) & 0x03FFFFFF))
        self.assertEqual(resolve_relocations(self.reference, "caller", code, relocation), expected)

    def test_mips_hi_lo_relocations_use_reference_address(self):
        self.reference.symbols = [Symbol("gValue", 0x12345678, 4, 1, 1)]
        code = struct.pack("<II", 0x3C0F0000, 0x8DE20000)
        relocations = [
            {"offset": 0, "type": 5, "symbol": "gValue", "symbol_index": 1,
             "symbol_value": 0, "symbol_section": 0},
            {"offset": 4, "type": 6, "symbol": "gValue", "symbol_index": 1,
             "symbol_value": 0, "symbol_section": 0},
        ]
        high = ((0x12345678 + 0x8000) >> 16) & 0xFFFF
        low = 0x12345678 & 0xFFFF
        expected = struct.pack("<II", 0x3C0F0000 | high, 0x8DE20000 | low)
        self.assertEqual(resolve_relocations(self.reference, "load", code, relocations), expected)

    def test_untyped_data_symbol_links_by_name(self):
        self.reference.sections.append(replace(self.reference.sections[1], name=".bss", flags=3, kind=8))
        bss = len(self.reference.sections) - 1
        self.reference.symbols = [Symbol("g_msgValue", 0x5d47c0, 0, 0, bss), Symbol("label", 0x100004, 0, 0, 1)]
        code = struct.pack("<I", 0x3C0F0000)
        relocation = [{"offset": 0, "type": 5, "symbol": "g_msgValue", "symbol_index": 1,
                       "symbol_value": 0, "symbol_section": 0}]
        high = ((0x5d47c0 + 0x8000) >> 16) & 0xFFFF
        self.assertEqual(resolve_relocations(self.reference, "load", code, relocation),
                         struct.pack("<I", 0x3C0F0000 | high))
        relocation[0]["symbol"] = "label"
        with self.assertRaisesRegex(ValueError, "relocation target"):
            resolve_relocations(self.reference, "load", code, relocation)

    def test_unknown_relocation_target_fails(self):
        code = struct.pack("<I", 0x0C000000)
        relocation = [{"offset": 0, "type": 4, "symbol": "missing",
                       "symbol_index": 1, "symbol_value": 0, "symbol_section": 0}]
        with self.assertRaisesRegex(ValueError, "relocation target"):
            resolve_relocations(self.reference, "caller", code, relocation)

    def test_size_change_is_reported_as_a_nonmatching_function(self):
        self.objects["src/game.cpp"] = fixture(self.root / "long.o", code=CODE + bytes(4))
        old, new, _, rows = self.compose()
        self.assertFalse(rows[1]["exact"])
        self.assertEqual(rows[1]["compiled_size"], len(CODE) + 4)
        self.assertEqual(len(new), len(old))

    def test_changed_assembly_size_still_fails(self):
        self.objects["src/game.cpp"] = fixture(self.root / "long.o", code=CODE + bytes(4), name="ob_00100004")
        with self.assertRaisesRegex(ValueError, "size changed"):
            self.compose()

    def test_manifest_cannot_drop_or_overlap_code(self):
        for key, value in (("size", 4), ("address", 0x100000)):
            with self.subTest(key=key):
                altered = deepcopy(self.manifest)
                altered["ranges"][0][key] = value
                with self.assertRaises(ValueError):
                    validate_manifest(self.reference, altered)

    def test_manifest_cannot_reclassify_function_as_gap(self):
        self.manifest["ranges"][0]["kind"] = "gap"
        with self.assertRaisesRegex(ValueError, "every reference function"):
            self.compose()

    def test_duplicate_local_names_in_different_units_are_independent(self):
        self.reference = fixture(self.root / "two.elf", code=CODE + CODE, kind=2)
        self.reference.symbols = [Symbol(NAME, 0x100004, 8, 2, 1), Symbol(NAME, 0x10000c, 8, 2, 1)]
        self.manifest["text_size"] = 20
        row = dict(self.manifest["ranges"][0], id="ob_0010000c", address=0x10000c, source="src/second.cpp")
        self.manifest["ranges"].append(row)
        self.manifest["units"].append({"source": "src/second.cpp", "functions": [row["id"]]})
        self.objects["src/game.cpp"] = fixture(self.root / "first.o")
        self.objects["src/second.cpp"] = fixture(self.root / "second.o")
        old, new, cpp, _ = self.compose()
        self.assertEqual(old, new)
        self.assertEqual(len(cpp), 2)

    def test_historical_paths_stay_within_project(self):
        self.assertEqual(normalize_path(r"Z:\code\engine\geomsextend\zactor.cpp"), "engine/geomsextend/zactor.cpp")
        self.assertEqual(normalize_path("../../src/gcc/crtstuff.c"), "src/gcc/crtstuff.c")
        self.assertEqual(normalize_path("E:/usr/local/sce/header.h"), "external/e/usr/local/sce/header.h")


if __name__ == "__main__":
    unittest.main()
