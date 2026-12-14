"""Keep game recovery separate from linked SDK, runtime and library code."""

from copy import deepcopy
import unittest

from matching.scope import classify_function, load_scope
from tools.progress import summarize


class ScopeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.scope = load_scope()

    def row(self, source, debug_path=None, name="example", kind="function"):
        return {"id": "function-id", "source": source, "debug_path": debug_path,
                "display_name": name, "symbol": name, "kind": kind,
                "address": 0x100000, "size": 8, "mode": "asm", "exact": True}

    def linked(self, obj, debug_path=None, name="example"):
        return {"id": "function-id", "object": obj, "debug_path": debug_path,
                "display_name": name, "symbol": name, "kind": "function",
                "address": 0x100000, "size": 8, "mode": "reference", "exact": True}

    def test_first_party_game_engine_shared_and_audio_are_targets(self):
        for source in ("src/hitman3/game.cpp", "src/engine/drawing/_ps2/device.cpp",
                       "src/common/basic/list.cpp", "src/audiolib/audio.cpp"):
            with self.subTest(source=source):
                self.assertEqual(classify_function(self.row(source), self.scope), "game")

    def test_library_inline_in_game_translation_unit_is_not_a_target(self):
        row = self.row("src/hitman3/game.cpp", "libraries/STLport-4.6.1/stlport/stl/_string.c")
        self.assertEqual(classify_function(row, self.scope), "third_party")

    def test_ioi_container_in_std_namespace_remains_game_code(self):
        row = self.row("src/engine/audio/types.cpp", "common/zstl/vectorS", "std::vectorS<int, 25>::push_back")
        self.assertEqual(classify_function(row, self.scope), "game")

    def test_runtime_and_compression_objects_are_dependencies(self):
        for obj, category in (("/gcc-3.2-ee-030926/src/gcc/libgcc2.c", "runtime"),
                              ("../../src/newlib/libc/machine/r5900/memcpy.c", "runtime"),
                              (r"Z:\code\libraries\zlib\inflate.c", "third_party")):
            with self.subTest(obj=obj):
                self.assertEqual(classify_function(self.linked(obj), self.scope), category)

    def test_reviewed_sdk_objects_are_sdk(self):
        for obj in ("klib.s", "graphdev.c", "eecdvd.c", "libpad.c"):
            with self.subTest(obj=obj):
                self.assertEqual(classify_function(self.linked(obj), self.scope), "sdk")

    def test_unfamiliar_paths_are_unclassified_not_guessed(self):
        for source in ("src/new_file.c", "src/openblood/unmapped.c", "src/other/libpad.c", "src/libpad.c"):
            with self.subTest(source=source):
                self.assertEqual(classify_function(self.row(source), self.scope), "unclassified")
        for obj in ("<unknown>", "new_file.c", "other/libpad.c"):
            with self.subTest(obj=obj):
                self.assertEqual(classify_function(self.linked(obj), self.scope), "unclassified")

    def test_first_party_object_in_reference_ranges_stays_a_game_target(self):
        row = self.linked(r"Z:\code\hitman3\gui\mcprogressps2.cpp")
        self.assertEqual(classify_function(row, self.scope), "game")

    def test_case_and_windows_paths_do_not_hide_library_origins(self):
        row = self.row("src/hitman3/game.cpp", r"Z:\code\libraries\STLport-4.6.1\stlport\stl\_string.c")
        self.assertEqual(classify_function(row, self.scope), "third_party")

    def test_explicit_review_override_can_assign_unknown_ownership(self):
        scope = deepcopy(self.scope)
        scope["function_overrides"]["function-id"] = "game"
        self.assertEqual(classify_function(self.row("src/new_file.c"), scope), "game")

    def test_progress_filters_dependency_functions_even_in_a_mixed_source_file(self):
        game = self.row("src/hitman3/game.cpp", "hitman3/game.cpp")
        game.update(id="game", mode="cpp")
        library = self.row("src/hitman3/game.cpp", "libraries/STLport-4.6.1/stlport/stl/_string.c")
        library.update(id="library", address=0x100008, size=24, mode="cpp")
        unknown = self.row("src/openblood/unknown.c")
        unknown.update(id="unknown", address=0x100020, exact=False)
        linked = self.linked("tty.c")
        linked.update(id="linked", address=0x100028)
        rows = [game, library, unknown, linked]
        manifest = {"reference_sha256": "reference", "ranges": deepcopy(rows[:3]), "reference_ranges": deepcopy(rows[3:])}
        report = {"reference_sha256": "reference", "ranges": deepcopy(rows)}
        summary = summarize(manifest, report, self.scope)
        self.assertEqual(summary["scope"], "game")
        self.assertEqual(summary["total_functions"], 1)
        self.assertEqual(summary["matched_functions"], 1)
        self.assertEqual(summary["matched_bytes"], 8)
        self.assertEqual(summary["total_function_bytes"], 8)
        self.assertEqual(summary["files"][0]["total_functions"], 1)
        self.assertEqual(summary["scope_categories"]["third_party"]["functions"], 1)
        self.assertEqual(summary["scope_categories"]["unclassified"]["functions"], 1)
        self.assertEqual(summary["scope_categories"]["sdk"]["functions"], 1)
        self.assertEqual(summary["reference_functions"], 0)
        # An excluded dependency mismatch still fails the full executable match.
        self.assertFalse(summary["text_exact"])
        diagnostic = summarize(manifest, report, self.scope, include_all=True)
        self.assertEqual(diagnostic["total_functions"], 4)
        self.assertEqual(diagnostic["matched_functions"], 2)
        self.assertEqual(diagnostic["matched_bytes"], 32)
        self.assertEqual(diagnostic["reference_functions"], 1)


if __name__ == "__main__":
    unittest.main()
