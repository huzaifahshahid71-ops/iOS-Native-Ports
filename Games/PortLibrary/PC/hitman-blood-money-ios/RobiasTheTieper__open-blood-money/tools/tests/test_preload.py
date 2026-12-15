import hashlib
import json
from pathlib import Path
import tempfile
import unittest

from matching.preload import compiler_preload


def tree(root, preload):
    (root / "tools/config").mkdir(parents=True)
    toolchain = {"id": "test"}
    if preload is not None:
        toolchain["compiler_preload"] = preload
    (root / "tools/config/toolchain.json").write_text(json.dumps(toolchain))


class PreloadTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)

    def test_no_preload_adds_nothing(self):
        tree(self.root, None)
        self.assertEqual(compiler_preload(self.root), [])

    def test_source_must_match_its_pinned_hash(self):
        (self.root / "shim.c").write_text("int value;\n")
        tree(self.root, {"source": "shim.c", "sha256": "0" * 64})
        with self.assertRaisesRegex(ValueError, "does not match"):
            compiler_preload(self.root)

    def test_preload_selects_the_library_by_loader_lib_directory(self):
        source = self.root / "shim.c"
        source.write_text("int value;\n")
        digest = hashlib.sha256(source.read_bytes()).hexdigest()
        tree(self.root, {"source": "shim.c", "sha256": digest})
        directory = self.root / "build/runtime" / digest[:16]
        for name in ("lib32", "lib/x86_64-linux-gnu"):
            (directory / name).mkdir(parents=True)
            (directory / name / "libopenblood_preload.so").write_bytes(b"")
        self.assertEqual(compiler_preload(self.root),
                         ["-e", f"LD_PRELOAD=/work/build/runtime/{digest[:16]}/$LIB/libopenblood_preload.so"])


if __name__ == "__main__":
    unittest.main()
