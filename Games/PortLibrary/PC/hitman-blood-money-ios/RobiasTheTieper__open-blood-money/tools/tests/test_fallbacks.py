import sys
import tempfile
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools"))

from matching.fallbacks import assembly, fallbacks, missing

ROW = {"id": "ob_gap_00100000", "symbol": "<gap_00100000>", "display_name": "Unattributed code or padding",
       "address": 0x100000, "size": 8}


def tree(text):
    directory = tempfile.TemporaryDirectory()
    root = Path(directory.name)
    (root / "src").mkdir()
    (root / "src/unit.c").write_text(text)
    return directory, root


class Fallbacks(unittest.TestCase):
    def test_include_asm_lines_name_their_ranges(self):
        directory, root = tree('INCLUDE_ASM("asm/gaps/00100000.s", ob_gap_00100000);\nint f(void) { return 0; }\n')
        self.addCleanup(directory.cleanup)
        manifest = {"units": [{"source": "src/unit.c"}], "ranges": [ROW]}
        self.assertEqual(fallbacks(manifest, root), {"asm/gaps/00100000.s": ROW})
        self.assertEqual(missing(["src/unit.c"], root), ["asm/gaps/00100000.s"])
        (root / "asm/gaps").mkdir(parents=True)
        (root / "asm/gaps/00100000.s").write_text(assembly(ROW, bytes(8)))
        self.assertEqual(missing(["src/unit.c"], root), [])

    def test_paths_stay_under_asm(self):
        directory, root = tree('INCLUDE_ASM("asm/../tools/x.s", ob_gap_00100000);\n')
        self.addCleanup(directory.cleanup)
        with self.assertRaises(ValueError):
            fallbacks({"units": [{"source": "src/unit.c"}], "ranges": [ROW]}, root)

    def test_assembly_keeps_words_and_addresses(self):
        text = assembly(ROW, bytes.fromhex("f0ffbd27") + bytes.fromhex("0800e003"))
        self.assertIn(".word 0x27bdfff0 # 00100000\n", text)
        self.assertIn(".word 0x03e00008 # 00100004\n", text)


if __name__ == "__main__":
    unittest.main()
