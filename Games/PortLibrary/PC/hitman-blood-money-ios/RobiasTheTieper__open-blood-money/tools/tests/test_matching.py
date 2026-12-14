"""Regression tests for conditions that must never be called exact matches."""

from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
import unittest

from matching.elf import ELF, compare_functions

ROOT = Path(__file__).resolve().parents[2]
NAME = "_Z5probev"
CODE = bytes.fromhex("0800e00300000000")


def fixture(path, code=CODE, kind=1, relocation=False, duplicate=False, name=NAME):
    # Generate a real ELF32 symbol table, with a function offset inside .text.
    base = 0x100000 if kind == 2 else 0
    names = ["", ".text", ".symtab", ".strtab", ".shstrtab", ".rel.text"]
    shstrings = b"\0"
    offsets = {"": 0}
    for item in names[1:]:
        offsets[item] = len(shstrings)
        shstrings += item.encode() + b"\0"
    strings = b"\0" + name.encode() + b"\0"
    symbol = struct.pack("<IIIBBH", 1, base + 4, len(code), 0x12, 0, 1)
    symtab = bytes(16) + symbol * (2 if duplicate else 1)
    rel = struct.pack("<II", base + 4, (1 << 8) | 2) if relocation else b""
    payloads = [b"", b"\0" * 4 + code, symtab, strings, shstrings, rel]
    blob = bytearray(52)
    headers = [bytes(40)]
    for index in range(1, len(payloads)):
        while len(blob) % 4:
            blob.append(0)
        offset = len(blob)
        data = payloads[index]
        blob.extend(data)
        types = {1: 1, 2: 2, 3: 3, 4: 3, 5: 9}
        headers.append(struct.pack("<10I", offsets[names[index]], types[index],
            6 if index == 1 else 0, base if index == 1 else 0,
            offset, len(data), 3 if index == 2 else (2 if index == 5 else 0),
            1 if index in (2, 5) else 0, 4,
            16 if index == 2 else (8 if index == 5 else 0)))
    while len(blob) % 4:
        blob.append(0)
    shoff = len(blob)
    blob.extend(b"".join(headers))
    ident = b"\x7fELF\x01\x01\x01" + bytes(9)
    blob[:52] = struct.pack("<16sHHIIIIIHHHHHH", ident, kind, 8, 1,
        base + 4, 0, shoff, 0x20924001, 52, 0, 0, 40, 6, 4)
    path.write_bytes(blob)
    return ELF(path)


class MatchingTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.reference = fixture(self.root / "reference.elf", kind=2)

    def compare(self, **kwargs):
        return compare_functions(self.reference, fixture(self.root / "candidate.o", **kwargs), NAME)

    def test_executable_and_object_use_different_address_bases(self):
        result = self.compare()
        self.assertEqual(result["status"], "exact")
        self.assertEqual(result["reference_address"], "0x00100004")

    def test_register_only_difference_is_not_exact(self):
        result = self.compare(code=CODE[:4] + bytes.fromhex("21104000"))
        self.assertEqual(result["status"], "different")
        self.assertEqual(result["first_difference"], 4)

    def test_size_difference_is_not_exact(self):
        self.assertEqual(self.compare(code=CODE + bytes(4))["status"], "different")

    def test_equal_placeholder_bytes_with_relocation_are_rejected(self):
        self.assertEqual(self.compare(relocation=True)["status"], "unresolved_relocations")

    def test_duplicate_function_names_are_rejected(self):
        with self.assertRaisesRegex(ValueError, "got 2"):
            self.compare(duplicate=True)

    def test_missing_function_is_rejected(self):
        with self.assertRaisesRegex(ValueError, "got 0"):
            self.compare(name="other")

    def test_truncated_input_is_rejected(self):
        path = self.root / "truncated.elf"
        path.write_bytes(self.reference.data[:-20])
        with self.assertRaisesRegex(ValueError, "truncated"):
            ELF(path)

    def test_wrong_architecture_is_rejected(self):
        path = self.root / "arm.elf"
        data = bytearray(self.reference.data)
        struct.pack_into("<H", data, 18, 40)
        path.write_bytes(data)
        with self.assertRaisesRegex(ValueError, "MIPS"):
            ELF(path)

    def test_native_class_offsets_and_recovered_behavior(self):
        compiler = shutil.which("clang++") or shutil.which("c++")
        if not compiler:
            self.skipTest("A native C++ compiler is needed for layout and behavior checks")
        binary = self.root / "zactor-test"
        subprocess.run([compiler, "-std=c++98", "-Wall", "-Wextra", "-Werror",
            "-DOPENBLOOD_HOST_TEST", "-I" + str(ROOT / "src"), str(ROOT / "tools/tests/zactor_behavior.cpp"),
            str(ROOT / "src/engine/geomsextend/zactor.cpp"), "-o", str(binary)], check=True)
        subprocess.run([str(binary)], check=True)


    def test_rtstring_reference_counted_lifetimes(self):
        compiler = shutil.which("clang++") or shutil.which("c++")
        if not compiler:
            self.skipTest("A native C++ compiler is needed for lifetime checks")
        binary = self.root / "rtstring-test"
        subprocess.run([compiler, "-std=c++98", "-Wall", "-Wextra", "-Werror",
            "-DOPENBLOOD_HOST_TEST", "-I" + str(ROOT / "src"), str(ROOT / "tools/tests/rtstring_behavior.cpp"),
            str(ROOT / "src/common/basic/list.cpp"), "-o", str(binary)], check=True)
        subprocess.run([str(binary)], check=True)


if __name__ == "__main__":
    unittest.main()

