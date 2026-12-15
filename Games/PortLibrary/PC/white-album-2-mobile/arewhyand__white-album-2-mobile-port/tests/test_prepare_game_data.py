# SPDX-License-Identifier: Apache-2.0
import importlib.util
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

spec = importlib.util.spec_from_file_location("prepare_game_data", Path(__file__).parents[1] / "tools/prepare_game_data.py")
module = importlib.util.module_from_spec(spec)
spec.loader.exec_module(module)


class TransferTests(unittest.TestCase):
    def test_copies_resources_and_preserves_ic_without_windows_programs(self):
        with tempfile.TemporaryDirectory() as temporary:
            source = Path(temporary) / "source"
            (source / "IC").mkdir(parents=True)
            (source / "IC" / "VOICE.PAK").write_bytes(b"fixture voice")
            (source / "script.pak").write_bytes(b"fixture script")
            (source / "game.exe").write_bytes(b"not a resource")
            (source / "todokanai").mkdir()
            (source / "todokanai" / "subtitles").write_text("fixture subtitles")
            destination = Path(temporary) / "Wa2Res"
            module.prepare(source, destination)
            self.assertEqual(["IC/VOICE.PAK", "script.pak", "todokanai/subtitles"], sorted(p.relative_to(destination).as_posix() for p in destination.rglob("*") if p.is_file()))

    def test_prepared_companion_keeps_local_novels_and_both_patch_profiles(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            source = root / "Special Contents"
            files = ["en.pak", "Digital Novel/His God, Her Savior.html",
                     "Digital Novel/The Idol Who Forgot How to Sing.pdf",
                     "translations/mao/en.pak", "translations/mao/special.en.json",
                     "translations/todokanai/en.pak", "translations/todokanai/subtitles"]
            for name in files + ["Digital Novel/unrelated.html", "translations/mao/setup.exe"]:
                path = source / name
                path.parent.mkdir(parents=True, exist_ok=True)
                path.write_text(name)
            destination = root / "Wa2SC"
            module.prepare(source, destination)
            self.assertEqual(set(files), {path.relative_to(destination).as_posix()
                                         for path in destination.rglob("*") if path.is_file()})

    def test_copy_failure_keeps_source_and_allows_retry(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            source, destination = directory / "source", directory / "Wa2Res"
            source.mkdir()
            archive = source / "script.pak"
            archive.write_bytes(b"fixture")
            with patch.object(module, "copy_resource", side_effect=OSError("interrupted")):
                with self.assertRaisesRegex(OSError, "interrupted"):
                    module.prepare(source, destination)
            self.assertFalse(destination.exists())
            self.assertEqual(b"fixture", archive.read_bytes())
            module.prepare(source, destination)
            self.assertEqual(b"fixture", (destination / archive.name).read_bytes())

    def test_refuses_existing_destination(self):
        with tempfile.TemporaryDirectory() as temporary:
            directory = Path(temporary)
            with self.assertRaises(FileExistsError):
                module.prepare(directory, directory)


if __name__ == "__main__":
    unittest.main()
