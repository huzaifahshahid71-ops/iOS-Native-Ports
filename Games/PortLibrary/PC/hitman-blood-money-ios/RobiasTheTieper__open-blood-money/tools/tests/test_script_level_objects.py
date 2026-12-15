import re
import shutil
import struct
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/port"))

import native_scripts
import script_level_objects

CLANG = shutil.which("clang")

FIRST = """
int shared_counter = 5;
int shared_zero;
static int file_zero;
const char *const shared_name = "first";
int *const shared_table[] = {&shared_counter, &shared_zero, &file_zero};
extern int engine_value;
int second_function(void);
int first_function(void) { return shared_counter + file_zero + engine_value + second_function(); }
"""

SECOND = """
extern int shared_counter;
extern int *const shared_table[];
const double second_constant = 2.5;
int second_function(void) { return shared_counter + *shared_table[1] + (int)second_constant; }
"""

ENGINE = """
#include <stdio.h>
extern char __start_obm_scripts_T[], __stop_obm_scripts_T[];
extern int __obm_T_shared_counter, __obm_T_shared_zero;
extern int *const __obm_T_shared_table[];
extern const char *const __obm_T_shared_name;
extern const double __obm_T_second_constant;
int __obm_T_first_function(void);
int engine_value = 1;
static int inside(const void *p) { return (const char *)p >= __start_obm_scripts_T && (const char *)p < __stop_obm_scripts_T; }
int main(void)
{
    if (!inside(&__obm_T_shared_counter) || !inside(&__obm_T_shared_zero) || !inside(__obm_T_shared_table) ||
        !inside(__obm_T_shared_table[2]) || !inside(__obm_T_shared_name) || !inside(&__obm_T_second_constant) ||
        inside(&engine_value))
        return 1;
    __obm_T_shared_zero = 3;
    return __obm_T_first_function() == 5 + 0 + 1 + 5 + 3 + 2 ? 0 : 2;
}
"""


PATCH = """
void OpenBloodScriptAbsent(void) {}
extern int __obm_level_T__shared_counter;
extern int __obm_level_OTHER__other_counter;
int *const patch_targets[] = {&__obm_level_T__shared_counter, &__obm_level_OTHER__other_counter};
"""

PATCH_ENGINE = """
extern int __obm_T_shared_counter;
extern int *const __obm_T_patch_targets[];
void __obm_T_OpenBloodScriptAbsent(void);
int main(void)
{
    return __obm_T_patch_targets[0] == &__obm_T_shared_counter &&
        __obm_T_patch_targets[1] == (int *)(void *)__obm_T_OpenBloodScriptAbsent ? 0 : 1;
}
"""


def compile_objects(work, target=None, extra=()):
    objects = []
    for name, text in (("first", FIRST), ("second", SECOND), *extra):
        source = work / f"{name}.c"
        source.write_text(text)
        output = work / f"{name}.o"
        command = [CLANG, "-c", "-O2", "-fno-common", str(source), "-o", str(output)]
        if target:
            command[1:1] = [f"--target={target}"]
        subprocess.run(command, check=True)
        objects.append(output)
    return objects


def prepare(work, objects):
    result = script_level_objects.main(["T", str(work / "out"), *map(str, objects)])
    if result:
        raise AssertionError(f"script_level_objects.py failed with {result}")
    return [work / "out" / path.name for path in objects]


def elf_section_names(data):
    sections, shstrndx = script_level_objects.elf_sections(data)
    table = data[sections[shstrndx][4]:]
    return [(script_level_objects.c_string(table, s[0]), s) for s in sections]


def coff_sections(data):
    nsections, symptr, nsyms, headers = script_level_objects.coff_header(data)
    strings = data[symptr + 18 * nsyms:]
    result = []
    for index in range(nsections):
        at = headers + 40 * index
        name = script_level_objects.coff_section_name(data[at:at + 8], strings)
        result.append((name, struct.unpack_from("<I", data, at + 36)[0]))
    return result


def coff_external_names(data):
    _, symptr, nsyms, _ = script_level_objects.coff_header(data)
    strings = data[symptr + 18 * nsyms:]
    names = []
    i = 0
    while i < nsyms:
        at = symptr + 18 * i
        storage, aux = struct.unpack_from("<BB", data, at + 16)
        if storage == script_level_objects.IMAGE_SYM_CLASS_EXTERNAL:
            names.append(script_level_objects.coff_symbol_name(data[at:at + 8], strings))
        i += 1 + aux
    return names


class ScriptLevelObjects(unittest.TestCase):
    def work(self):
        (ROOT / "build").mkdir(exist_ok=True)
        directory = tempfile.TemporaryDirectory(dir=ROOT / "build")
        self.addCleanup(directory.cleanup)
        return Path(directory.name)

    @unittest.skipUnless(CLANG and sys.platform.startswith("linux"), "needs clang on Linux")
    def test_elf_level_links_into_one_range(self):
        work = self.work()
        prepared = prepare(work, compile_objects(work))
        for path in prepared:
            for name, section in elf_section_names(path.read_bytes()):
                if section[2] & script_level_objects.SHF_ALLOC:
                    self.assertFalse(name.startswith(script_level_objects.ELF_DATA_PREFIXES), name)
                if name == "obm_scripts_T":
                    self.assertEqual(section[1], script_level_objects.SHT_PROGBITS)
                    self.assertTrue(section[2] & script_level_objects.SHF_WRITE)
                    self.assertFalse(section[2] & script_level_objects.SHF_MERGE)
        engine = work / "engine.c"
        engine.write_text(ENGINE)
        program = work / "program"
        subprocess.run([CLANG, "-O2", str(engine), *map(str, prepared), "-o", str(program)], check=True)
        self.assertEqual(subprocess.run([str(program)]).returncode, 0)

    @unittest.skipUnless(CLANG, "needs clang")
    def test_coff_level_moves_to_its_data_group(self):
        work = self.work()
        prepared = prepare(work, compile_objects(work, "x86_64-pc-windows-msvc"))
        names = set()
        for path in prepared:
            data = path.read_bytes()
            for name, flags in coff_sections(data):
                self.assertNotIn(name, script_level_objects.COFF_DATA_SECTIONS)
                if name == ".data$obm_scripts_T_m":
                    self.assertEqual(flags & script_level_objects.IMAGE_SCN_TYPE_AND_PERMISSIONS,
                                     script_level_objects.IMAGE_SCN_CNT_INITIALIZED_DATA
                                     | script_level_objects.IMAGE_SCN_MEM_READ | script_level_objects.IMAGE_SCN_MEM_WRITE)
            names.update(coff_external_names(data))
        self.assertIn("__obm_T_shared_counter", names)
        self.assertIn("__obm_T_second_function", names)
        self.assertIn("engine_value", names)
        self.assertNotIn("shared_counter", names)

    @unittest.skipUnless(CLANG and sys.platform.startswith("linux"), "needs clang on Linux")
    def test_elf_level_symbols_bind_to_their_level(self):
        work = self.work()
        prepared = prepare(work, compile_objects(work, extra=(("patch", PATCH),)))
        engine = work / "engine.c"
        engine.write_text(ENGINE.replace("int main(void)", "int engine_main(void)") + PATCH_ENGINE)
        program = work / "program"
        subprocess.run([CLANG, "-O2", str(engine), *map(str, prepared), "-o", str(program)], check=True)
        self.assertEqual(subprocess.run([str(program)]).returncode, 0)

    @unittest.skipUnless(CLANG, "needs clang")
    def test_coff_level_symbols_bind_to_their_level(self):
        work = self.work()
        prepared = prepare(work, compile_objects(work, "x86_64-pc-windows-msvc", (("patch", PATCH),)))
        names = set(coff_external_names(prepared[-1].read_bytes()))
        self.assertIn("__obm_T_shared_counter", names)
        self.assertIn("__obm_T_OpenBloodScriptAbsent", names)
        self.assertFalse([name for name in names if name.startswith("__obm_level_")])

    def test_level_symbol_names(self):
        names = {"shared_counter", "OpenBloodScriptAbsent"}
        self.assertEqual(script_level_objects.level_symbol("__obm_level_T__shared_counter", "T", names),
                         "__obm_T_shared_counter")
        self.assertEqual(script_level_objects.level_symbol("__obm_level_M02____ob_rt_call", "T", names),
                         "__obm_T_OpenBloodScriptAbsent")
        self.assertIsNone(script_level_objects.level_symbol("shared_counter", "T", names))
        with self.assertRaises(ValueError):
            script_level_objects.level_symbol("__obm_level_T__missing", "T", names)
        with self.assertRaises(ValueError):
            script_level_objects.level_symbol("__obm_level_T", "T", names)

    def test_every_level_is_built_and_listed(self):
        directories = sorted(p.name for p in (ROOT / "src/scripts").iterdir() if p.is_dir() and p.name != "Alllevels")
        cmake = (ROOT / "port/CMakeLists.txt").read_text()
        built = re.search(r"set\(OB_SCRIPT_LEVELS ([^)]*)\)", cmake).group(1).split()
        table = (ROOT / "port/engine/zstdlib/_sdl/scriptlevelsdl.cpp").read_text()
        listed = re.findall(r"LEVEL\((\w+)\)", table.split("#define SCRIPT_LEVELS(LEVEL)")[1].split("\n\n")[0])
        self.assertEqual(sorted(built), directories)
        self.assertEqual(sorted(listed), directories)
        self.assertEqual(sorted(native_scripts.LEVELS), directories)


if __name__ == "__main__":
    unittest.main()
