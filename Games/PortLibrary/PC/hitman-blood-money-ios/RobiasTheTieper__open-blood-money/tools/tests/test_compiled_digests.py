import json
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools/port"))

import build_sources
import compiled_digests
import match_scripts
from matching.fallbacks import stand_in

SOURCE = """namespace {
int Scale(int lValue) { return lValue * 3; }
}

int Probe(int lValue)
{
    static const char *s_pszName = "probe";
    return Scale(lValue) + s_pszName[0];
}
"""


def compiler_ready():
    try:
        compiled_digests.docker_image()
    except (OSError, ValueError, subprocess.CalledProcessError):
        return False
    return True


class CompiledDigests(unittest.TestCase):
    def test_recorded_digests_cover_every_unit_and_script(self):
        recorded = json.loads(compiled_digests.DIGESTS.read_text())
        units = {unit["source"] for unit in build_sources.load("tools/config/source-tree.json")["units"]}
        self.assertEqual({key.split(compiled_digests.FLAG_SEPARATOR)[0] for key in recorded["decomp"]}, units)
        scripts = {compiled_digests.script_key(level, path) for level in match_scripts.LEVELS
                   for path in compiled_digests.script_sources(level)}
        self.assertEqual(set(recorded["scripts"]), scripts)

    @unittest.skipUnless(compiler_ready(), "the EE GCC runtime is not installed (make setup)")
    def test_digest_ignores_lines_and_sees_code(self):
        (ROOT / "build").mkdir(exist_ok=True)
        directory = tempfile.TemporaryDirectory(dir=ROOT / "build")
        self.addCleanup(directory.cleanup)
        work = Path(directory.name)
        tc = build_sources.load("tools/config/toolchain.json")
        image = compiled_digests.docker_image()
        digests = {}
        variants = {"base": SOURCE, "moved": "\n\n\n" + SOURCE.replace("{ return", "{\n    return"),
                    "changed": SOURCE.replace("* 3", "* 5")}
        for name, text in variants.items():
            path = work / f"{name}.cpp"
            path.write_text(text)
            obj = work / f"{name}.o"
            command = build_sources.unit_command(tc, "src/probe.cpp", obj, obj.with_suffix(".d"),
                                                 path=str(path.relative_to(ROOT)))
            subprocess.run(build_sources.docker_command(image) + command, check=True, capture_output=True)
            digests[name] = compiled_digests.object_digest(obj)
        self.assertEqual(digests["base"], digests["moved"])
        self.assertNotEqual(digests["base"], digests["changed"])

    @unittest.skipUnless(compiler_ready(), "the EE GCC runtime is not installed (make setup)")
    def test_digest_sees_fallback_size_and_not_words(self):
        (ROOT / "build").mkdir(exist_ok=True)
        directory = tempfile.TemporaryDirectory(dir=ROOT / "build")
        self.addCleanup(directory.cleanup)
        work = Path(directory.name)
        tc = build_sources.load("tools/config/toolchain.json")
        image = compiled_digests.docker_image()
        source = work / "probe.cpp"
        source.write_text('#include "openblood/include_asm.h"\n'
                          'INCLUDE_ASM("asm/openblood-digest-probe.s", ob_00100000);\n')
        fallbacks = {"words": ".word 0x27bdfff0\n.word 0x03e00008\n", "stand-in": stand_in({"size": 8}),
                     "shorter": stand_in({"size": 4})}
        digests = {}
        for name, text in fallbacks.items():
            path = work / name / "asm/openblood-digest-probe.s"
            path.parent.mkdir(parents=True)
            path.write_text(text)
            obj = work / f"{name}.o"
            command = build_sources.unit_command(tc, "src/probe.cpp", obj, obj.with_suffix(".d"),
                                                 path=str(source.relative_to(ROOT)),
                                                 extra_flags=[f"-Wa,-I/work/{(work / name).relative_to(ROOT)}"])
            subprocess.run(build_sources.docker_command(image) + command, check=True, capture_output=True)
            digests[name] = compiled_digests.object_digest(obj)
        self.assertEqual(digests["words"], digests["stand-in"])
        self.assertNotEqual(digests["words"], digests["shorter"])


if __name__ == "__main__":
    unittest.main()
