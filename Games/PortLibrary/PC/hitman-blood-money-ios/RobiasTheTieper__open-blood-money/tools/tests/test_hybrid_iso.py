"""Integration boundaries: replacement bytes must really reach the disc image."""

from pathlib import Path
from dataclasses import replace
import tempfile
import unittest

from matching.disc import BLOCK, compare_files, root_files, write_hybrid_iso
from matching.elf import ELF, Symbol
from matching.hybrid import assembled_text, emit_assembly, plan_replacements, rebuild_executable
from test_matching import CODE, NAME, fixture


def both(value, width):
    return value.to_bytes(width, "little") + value.to_bytes(width, "big")


def record(name, lba, size, flags=0):
    row = bytearray(33 + len(name) + (1 if len(name) % 2 == 0 else 0))
    row[0] = len(row)
    row[2:10] = both(lba, 4)
    row[10:18] = both(size, 4)
    row[25] = flags
    row[28:32] = both(1, 2)
    row[32] = len(name)
    row[33:33 + len(name)] = name
    return row


def iso_fixture(path, payload=b"original program"):
    blob = bytearray(b"\x6b" * (26 * BLOCK))
    primary = bytearray(BLOCK)
    primary[:7] = b"\x01CD001\x01"
    primary[128:132] = both(BLOCK, 2)
    root = record(b"\0", 20, BLOCK, 2)
    primary[156:156 + len(root)] = root
    blob[16 * BLOCK:17 * BLOCK] = primary
    blob[17 * BLOCK:17 * BLOCK + 7] = b"\xffCD001\x01"
    directory = root + record(b"\1", 20, BLOCK, 2)
    directory += record(b"GAME.ELF;1", 21, len(payload))
    directory += record(b"OTHER.DAT;1", 22, 8)
    directory += bytes(BLOCK - len(directory))
    blob[20 * BLOCK:21 * BLOCK] = directory
    blob[21 * BLOCK:21 * BLOCK + len(payload)] = payload
    blob[22 * BLOCK:22 * BLOCK + 8] = b"KEEPDATA"
    path.write_bytes(blob)
    return root_files(path)["GAME.ELF;1"]


class HybridTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.reference = fixture(self.root / "reference.elf", kind=2)

    def candidate(self, **kwargs):
        return fixture(self.root / "candidate.o", **kwargs)

    def test_exact_object_reconstructs_the_complete_executable(self):
        original, new, _ = plan_replacements(self.reference, self.candidate(), [NAME])
        self.assertEqual(rebuild_executable(self.reference, original, new), self.reference.data)

    def test_different_compiled_bytes_are_used_not_restored_from_original(self):
        changed = CODE[:4] + bytes.fromhex("21104000")
        original, new, replacements = plan_replacements(
            self.reference, self.candidate(code=changed), [NAME])
        self.assertEqual(new, bytes(4) + changed)
        rebuilt = rebuild_executable(self.reference, original, new)
        self.assertNotEqual(rebuilt, self.reference.data)
        path = emit_assembly(original, replacements, self.root, self.root / "hybrid")
        self.assertIn('.incbin "hybrid/compiled/0000.bin"', path.read_text())
        self.assertEqual((self.root / "hybrid/compiled/0000.bin").read_bytes(), changed)

    def test_size_changes_are_rejected(self):
        with self.assertRaisesRegex(ValueError, "size changed"):
            plan_replacements(self.reference, self.candidate(code=CODE + bytes(4)), [NAME])

    def test_relocations_are_rejected_even_if_placeholder_bytes_match(self):
        with self.assertRaisesRegex(ValueError, "unresolved relocations"):
            plan_replacements(self.reference, self.candidate(relocation=True), [NAME])

    def test_unconfigured_compiled_functions_are_rejected(self):
        with self.assertRaisesRegex(ValueError, "unlisted functions"):
            plan_replacements(self.reference, self.candidate(name="extra"), [NAME])

    def test_overlapping_reference_functions_are_rejected(self):
        candidate = self.candidate()
        for elf in (self.reference, candidate):
            old = elf.function(NAME)[0]
            elf.symbols.append(Symbol("overlap", old.value, old.size, old.kind, old.section))
        with self.assertRaisesRegex(ValueError, "overlap"):
            plan_replacements(self.reference, candidate, [NAME, "overlap"])

    def test_wrong_executable_template_is_rejected(self):
        original, new, _ = plan_replacements(self.reference, self.candidate(), [NAME])
        other = fixture(self.root / "other.elf", kind=2, code=bytes(8))
        with self.assertRaisesRegex(ValueError, "reference .text"):
            rebuild_executable(other, original, new)

    def test_assembler_prefix_padding_is_outside_the_named_code_range(self):
        assembled = self.candidate()
        assembled.sections[1] = replace(assembled.sections[1], name=".openblood_text")
        assembled.symbols.append(Symbol("openblood_text", 4, len(CODE), 1, 1))
        self.assertEqual(assembled_text(assembled, CODE), CODE)

    def test_assembler_cannot_silently_change_code(self):
        assembled = self.candidate(code=CODE[:-1] + b"\x01")
        assembled.sections[1] = replace(assembled.sections[1], name=".openblood_text")
        assembled.symbols.append(Symbol("openblood_text", 4, len(CODE), 1, 1))
        with self.assertRaisesRegex(ValueError, "differs from the planned"):
            assembled_text(assembled, CODE)

    def test_compiled_mismatch_propagates_through_elf_and_iso(self):
        changed = CODE[:-1] + b"\x01"
        original, new, _ = plan_replacements(self.reference, self.candidate(code=changed), [NAME])
        executable = rebuild_executable(self.reference, original, new)
        source, output = self.root / "original.iso", self.root / "rebuilt.iso"
        entry = iso_fixture(source, self.reference.data)
        write_hybrid_iso(source, output, [(entry, self.reference.data, executable)])
        result = compare_files(source, output)
        self.assertFalse(result["exact"])
        self.assertEqual(result["different_bytes"], 1)
        self.assertEqual(output.read_bytes()[entry.offset:entry.offset + entry.size], executable)


class DiscTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.source = self.root / "original.iso"
        self.output = self.root / "rebuilt.iso"
        self.payload = b"original program"
        self.entry = iso_fixture(self.source, self.payload)
        self.original = self.source.read_bytes()

    def test_identical_replacement_keeps_every_iso_byte(self):
        write_hybrid_iso(self.source, self.output, [(self.entry, self.payload, self.payload)])
        self.assertEqual(self.output.read_bytes(), self.original)
        self.assertTrue(compare_files(self.source, self.output)["exact"])

    def test_changed_payload_is_visible_and_original_is_untouched(self):
        changed = b"X" + self.payload[1:]
        write_hybrid_iso(self.source, self.output, [(self.entry, self.payload, changed)])
        report = compare_files(self.source, self.output)
        self.assertEqual(report["different_bytes"], 1)
        self.assertEqual(report["first_difference"], self.entry.offset)
        self.assertEqual(self.source.read_bytes(), self.original)
        self.assertEqual(self.output.read_bytes()[:self.entry.offset], self.original[:self.entry.offset])
        self.assertEqual(self.output.read_bytes()[self.entry.offset + 1:], self.original[self.entry.offset + 1:])

    def test_wrong_template_bytes_are_rejected(self):
        with self.assertRaisesRegex(ValueError, "disc contents differ"):
            write_hybrid_iso(self.source, self.output, [(self.entry, b"X" * self.entry.size, self.payload)])
        self.assertFalse(self.output.exists())

    def test_different_size_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "same-size"):
            write_hybrid_iso(self.source, self.output, [(self.entry, self.payload, self.payload + b"x")])

    def test_overwrite_original_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "different from the original"):
            write_hybrid_iso(self.source, self.source, [])
        self.assertEqual(self.source.read_bytes(), self.original)

    def test_hard_link_to_original_is_rejected(self):
        self.output.hardlink_to(self.source)
        with self.assertRaisesRegex(ValueError, "different from the original"):
            write_hybrid_iso(self.source, self.output, [])

    def test_overlapping_replacements_are_rejected(self):
        item = (self.entry, self.payload, self.payload)
        with self.assertRaisesRegex(ValueError, "overlap"):
            write_hybrid_iso(self.source, self.output, [item, item])

    def test_image_truncation_is_detected(self):
        self.output.write_bytes(self.original[:-9])
        result = compare_files(self.source, self.output)
        self.assertFalse(result["exact"])
        self.assertEqual(result["different_bytes"], 9)
        self.assertEqual(result["first_difference"], len(self.original) - 9)

    def test_change_outside_executable_is_detected(self):
        changed = bytearray(self.original)
        changed[-2] ^= 1
        self.output.write_bytes(changed)
        result = compare_files(self.source, self.output)
        self.assertEqual(result["different_bytes"], 1)
        self.assertEqual(result["first_difference"], len(changed) - 2)

    def test_inconsistent_endian_metadata_is_rejected(self):
        changed = bytearray(self.original)
        changed[16 * BLOCK + 130] ^= 1
        self.source.write_bytes(changed)
        with self.assertRaisesRegex(ValueError, "endian fields disagree"):
            root_files(self.source)

    def test_multi_extent_file_is_rejected(self):
        changed = bytearray(self.original)
        # Skip the two 34-byte dot-directory records.
        changed[20 * BLOCK + 68 + 25] |= 128
        self.source.write_bytes(changed)
        with self.assertRaisesRegex(ValueError, "multiple extents"):
            root_files(self.source)


if __name__ == "__main__":
    unittest.main()
