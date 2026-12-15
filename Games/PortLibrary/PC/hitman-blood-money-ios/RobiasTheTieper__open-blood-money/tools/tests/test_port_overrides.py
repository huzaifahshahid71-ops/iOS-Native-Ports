"""The port's replacements of game functions (docs/development/port/overrides.md): every one is
marked OBM_FN in src/ and listed in port/overrides.json, and every port version
matches the game function it was made from."""
import io
import sys
import unittest
from contextlib import redirect_stdout
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/port"))

import check_overrides  # noqa: E402


class PortOverrides(unittest.TestCase):
    def test_marked_definition(self):
        # Of a PS2 definition and a portable one, the marked one is the game's
        # function; the marker does not count towards its hash.
        text = ("#if defined(OPENBLOOD_TARGET_PS2)\n"
                "int F() {\n    return 1;\n}\n"
                "#else\n"
                "OBM_FN int F() {\n    return 2;\n}\n"
                "#endif\n")
        piece = check_overrides.function_text(text, "F")
        self.assertIn("return 2;", piece)
        self.assertEqual(check_overrides.unmarked(piece), "int F() {\n    return 2;\n}")

    def test_replacements_are_marked_and_current(self):
        out = io.StringIO()
        with redirect_stdout(out):
            result = check_overrides.main([])
        self.assertEqual(result, 0, out.getvalue())


if __name__ == "__main__":
    unittest.main()
