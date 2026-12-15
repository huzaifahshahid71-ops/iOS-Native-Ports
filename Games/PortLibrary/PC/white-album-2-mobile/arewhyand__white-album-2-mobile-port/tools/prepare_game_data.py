#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Prepare a local Finder file-sharing folder from user-owned game resources."""
import argparse
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path


def copy_resource(source, destination):
    destination.parent.mkdir(parents=True, exist_ok=True)
    if sys.platform == "darwin":
        result = subprocess.run(["/bin/cp", "-c", str(source), str(destination)], capture_output=True)
        if result.returncode == 0:
            return
    shutil.copy2(source, destination)


def prepare(source, destination, subtitles=None, chapter_progress=None):
    if destination.exists():
        raise FileExistsError("Refusing to replace existing game data: " + str(destination))
    if not source.is_dir():
        raise FileNotFoundError("Game source folder does not exist: " + str(source))
    resources = []
    for path in sorted(source.rglob("*")):
        if not path.is_file() or path.is_symlink():
            continue
        relative = path.relative_to(source)
        top, suffix = relative.parts[0].lower(), path.suffix.lower()
        english_subtitles = relative.as_posix().lower() == "todokanai/subtitles"
        edition_document = (len(relative.parts) == 2 and top == "digital novel" and path.name.lower() in {
            "his god, her savior.html", "after the festival - setsuna's 30 minutes.html",
            "twinkle snow - delusions.html", "the ordeals of princess setsuna.html",
            "sunny spring after the typhoon.html", "it's no longer the season of white album.html", "todokanai koi.html",
            "the snow melts and until it falls again.pdf", "the idol who forgot how to sing.pdf"})
        drama_captions = relative.as_posix().lower()=="subtitles/special.en.json"
        alternate_patch = (len(relative.parts) == 3 and top == "translations"
                           and relative.parts[1].lower() in {"mao", "todokanai"}
                           and path.name.lower() in {"en.pak", "subtitles", "special.en.json"})
        if edition_document or alternate_patch or drama_captions or (suffix == ".pak" and (len(relative.parts) == 1 or top == "ic")) or (top == "grp" and suffix == ".tga") or (top == "languages" and suffix == ".cfg") or (top == "subtitles" and suffix == ".yaml") or english_subtitles:
            resources.append(path)
    if not resources:
        raise ValueError("No game archives were found in " + str(source))
    if subtitles is not None and not subtitles.is_file():
        raise FileNotFoundError("Subtitle YAML does not exist: " + str(subtitles))
    if chapter_progress is not None and not chapter_progress.is_file():
        raise FileNotFoundError("Chapter progress index does not exist: " + str(chapter_progress))
    destination.parent.mkdir(parents=True, exist_ok=True)
    # Build one complete edition beside its destination. A failed copy leaves
    # the destination available for a retry and the original files untouched.
    with tempfile.TemporaryDirectory(prefix=destination.name + "-staging-", dir=destination.parent) as temporary:
        staged = Path(temporary) / destination.name
        for path in resources:
            copy_resource(path, staged / path.relative_to(source))
        if subtitles is not None:
            copy_resource(subtitles, staged / "subtitles" / "zh-Hans.yaml")
        if chapter_progress is not None:
            copy_resource(chapter_progress, staged / "chapter-progress.json")
        if destination.exists():
            raise FileExistsError("Refusing to replace existing game data: " + str(destination))
        staged.rename(destination)
    print(f"Prepared {destination}: {len(resources)} resource files. Original files are unchanged.")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("source", type=Path)
    parser.add_argument("destination", type=Path)
    parser.add_argument("--chinese-subtitles", type=Path)
    parser.add_argument("--chapter-progress", type=Path)
    args = parser.parse_args()
    prepare(args.source.resolve(), args.destination.resolve(), args.chinese_subtitles, args.chapter_progress)
