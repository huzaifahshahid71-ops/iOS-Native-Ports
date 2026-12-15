"""Progress must count verified source recovery and identify stale build figures."""

from copy import deepcopy
import json
from pathlib import Path
import tempfile
import unittest

from tools.build_sources import common_fingerprint, unit_fingerprint
from tools.match import sha256
from tools.progress import input_status, summarize


class ProgressTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        rows = [
            {"id": "one", "symbol": "matched", "source": "src/one.cpp", "kind": "function",
             "address": 0x100000, "size": 8, "mode": "cpp", "exact": True},
            {"id": "two", "symbol": "working", "source": "src/two.c", "kind": "function",
             "address": 0x100008, "size": 16, "mode": "c", "exact": False},
            {"id": "three", "symbol": "fallback", "source": "src/two.c", "kind": "function",
             "address": 0x100018, "size": 24, "mode": "asm", "exact": True},
            {"id": "four", "symbol": "changed_fallback", "source": "src/two.c", "kind": "function",
             "address": 0x100030, "size": 32, "mode": "asm", "exact": False},
            {"id": "gap", "symbol": "gap", "object": "<unattributed .text ranges>", "kind": "gap",
             "address": 0x100050, "size": 4, "mode": "reference", "exact": True},
            {"id": "linked", "symbol": "sceTtyInit", "object": "tty.c", "kind": "function",
             "address": 0x100054, "size": 12, "mode": "reference", "exact": True},
        ]
        self.manifest = {"reference_sha256": "reference",
                         "ranges": [row for row in deepcopy(rows) if "source" in row],
                         "reference_ranges": [row for row in deepcopy(rows) if "object" in row],
                         "zero_size_symbols": [{"symbol": "unknown", "address": 0x100054}],
                         "units": [{"source": source} for source in sorted({r["source"] for r in rows if "source" in r})]}
        self.report = {"reference_sha256": "reference", "ranges": rows,
                       "source_exact": 999, "source_code_bytes": 999}  # Summary fields are not trusted.
        self.write("tools/config/source-tree.json", json.dumps(self.manifest))
        self.write("tools/config/toolchain.json", "{}")
        self.write("tools/config/toolchain-files.json", "{}")
        self.write("src/test.h", "// header\n")
        self.write("asm/test.s", ".word 0\n")
        common = common_fingerprint({}, {}, "image-id", self.root)
        build = {"runtime_image_id": "image-id", "common_input_sha256": common,
                 "source_manifest_sha256": sha256(self.root / "tools/config/source-tree.json"), "objects": {}}
        for unit in self.manifest["units"]:
            source = unit["source"]
            self.write(source, "// source\n")
            dep = self.root / "build/source-tree/obj" / (source.removeprefix("src/") + ".d")
            dep.parent.mkdir(parents=True, exist_ok=True)
            dep.write_text(f"output.o: {source} src/test.h\n")
            build["objects"][source] = {"input": unit_fingerprint(common, source, dep, self.root)}
        self.report["build"] = build

    def write(self, name, text):
        path = self.root / name
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)

    def test_only_exact_source_functions_count_as_recovered(self):
        summary = summarize(self.manifest, self.report)
        self.assertEqual(summary["matched_functions"], 1)
        self.assertEqual(summary["source_functions"], 2)
        self.assertEqual(summary["nonmatching_source_functions"], 1)
        self.assertEqual(summary["asm_functions"], 2)
        self.assertEqual(summary["nonmatching_asm_functions"], 1)
        self.assertEqual(summary["reference_functions"], 1)
        self.assertEqual(summary["matched_bytes"], 8)
        self.assertEqual(summary["function_percent"], 20)
        self.assertAlmostEqual(summary["byte_percent"], 100 * 8 / 92)
        self.assertFalse(summary["text_exact"])

    def test_unknown_sizes_and_gaps_are_not_in_percentage_denominators(self):
        summary = summarize(self.manifest, self.report)
        self.assertEqual(summary["total_functions"], 5)
        self.assertEqual(summary["total_function_bytes"], 92)
        self.assertEqual(summary["zero_size_symbols"], 1)
        self.assertEqual(summary["gap_bytes"], 4)
        self.assertEqual(len(summary["files"]), 2)

    def test_assembly_can_match_every_byte_without_any_source_progress(self):
        for row in self.report["ranges"]:
            if row["mode"] != "reference":
                row.update(mode="asm", exact=True)
        summary = summarize(self.manifest, self.report)
        self.assertTrue(summary["text_exact"])
        self.assertEqual(summary["matched_functions"], 0)
        self.assertEqual(summary["matched_bytes"], 0)

    def test_duplicate_missing_and_changed_layout_reports_are_rejected(self):
        for mutation in ("duplicate", "missing", "address", "reference", "copied", "compiled_gap"):
            with self.subTest(mutation=mutation):
                report = deepcopy(self.report)
                if mutation == "duplicate":
                    report["ranges"][0] = report["ranges"][1]
                elif mutation == "missing":
                    report["ranges"].pop()
                elif mutation == "address":
                    report["ranges"][0]["address"] += 4
                elif mutation == "copied":
                    report["ranges"][0]["mode"] = "reference"
                elif mutation == "compiled_gap":
                    report["ranges"][4]["mode"] = "asm"
                else:
                    report["reference_sha256"] = "different"
                with self.assertRaises(ValueError):
                    summarize(self.manifest, report)

    def test_unchanged_inputs_are_current_without_docker(self):
        self.assertEqual(input_status(self.root, self.manifest, self.report)["state"], "current")

    def test_source_edits_mark_the_previous_build_stale(self):
        self.write("src/one.cpp", "// edited implementation\n")
        status = input_status(self.root, self.manifest, self.report)
        self.assertEqual(status["state"], "stale")
        self.assertEqual(status["changed_sources"], ["src/one.cpp"])

    def test_header_assembly_and_toolchain_edits_mark_reports_stale(self):
        for filename in ("src/test.h", "asm/test.s", "tools/config/toolchain.json"):
            with self.subTest(filename=filename):
                path = self.root / filename
                before = path.read_bytes()
                try:
                    path.write_text('{"edited": true}')
                    self.assertEqual(input_status(self.root, self.manifest, self.report)["state"], "stale")
                finally:
                    path.write_bytes(before)

    def test_missing_dependency_record_is_not_called_current(self):
        (self.root / "build/source-tree/obj/one.cpp.d").unlink()
        self.assertEqual(input_status(self.root, self.manifest, self.report)["state"], "unknown")

    def test_changed_manifest_is_not_called_current(self):
        self.write("tools/config/source-tree.json", "{}")
        self.assertEqual(input_status(self.root, self.manifest, self.report)["state"], "stale")


if __name__ == "__main__":
    unittest.main()
