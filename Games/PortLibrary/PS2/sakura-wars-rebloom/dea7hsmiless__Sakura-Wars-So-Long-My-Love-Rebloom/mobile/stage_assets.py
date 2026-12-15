#!/usr/bin/env python3
"""Put the two subtitle assets that mobile builds need into a build folder.

The Arimo subtitle atlas is a derived asset: it is rebuilt from the game's own
font and a local TTF by tools/subtitle-font/build_subtitle_font.py, and its
provenance is still under review, so it is not in the repository (.gitignore
excludes *.dds). The same atlas ships inside every release package, so a build
can always be made from a package plus this tree.

Resolution order for each asset:

    1. an explicit environment variable (REBLOOM_SUBTITLE_ATLAS / _SHADER)
    2. the in-repo copy, if one is present
    3. a sibling release package's copy, if the tree sits next to one

If nothing is found the caller gets SystemExit with the paths it tried, rather
than a build that silently produces an app with no clean subtitles.
"""
import os
import shutil
from pathlib import Path

ATLAS_NAME = "27ff11f6317f47e4-20c700f0a35a9eeb-00001e54.dds"
SHADER_NAME = "blit-subtitles-gentle.wgsl"

# Set this to the release packages the tree is usually built beside. Only used as
# a last resort, so a fresh clone on a machine with a package still builds.
PACKAGE_HINTS = ("Rebloom-0.4-Windows-x86_64", "Rebloom-0.4-Linux-x86_64")


def _candidates(explicit, repo_paths, package_rel):
    if explicit:
        yield Path(explicit)
    for path in repo_paths:
        yield path
    for root in _search_roots():
        for package in PACKAGE_HINTS:
            yield root / package / package_rel


def _search_roots():
    here = Path(__file__).resolve()
    # mobile/stage_assets.py -> repository root, then two levels above it.
    for up in (2, 3, 4):
        yield here.parents[up]


def stage_atlas(dest_dir: Path, source_root: Path) -> Path:
    """Copy the atlas .dds into dest_dir. Returns the file it wrote."""
    dest_dir.mkdir(parents=True, exist_ok=True)
    explicit = os.environ.get("REBLOOM_SUBTITLE_ATLAS")
    repo_paths = [
        dest_dir / ATLAS_NAME,
        source_root / "mobile" / "android" / "app" / "src" / "main" / "assets" / "subtitles" / "font" / ATLAS_NAME,
        source_root / "mobile" / "ios" / "assets" / "subtitles" / "font" / ATLAS_NAME,
    ]
    tried = []
    for candidate in _candidates(explicit, repo_paths, Path("subtitles") / "font"):
        if candidate is None:
            continue
        if candidate.is_file():
            target = dest_dir / ATLAS_NAME
            shutil.copy2(candidate, target)
            return target
        if candidate.is_dir():
            found = sorted(candidate.glob("*.dds"))
            if found:
                target = dest_dir / found[0].name
                shutil.copy2(found[0], target)
                return target
        tried.append(str(candidate))
    raise SystemExit(
        "missing subtitle atlas. Tried:\n  " + "\n  ".join(tried) +
        "\nSet REBLOOM_SUBTITLE_ATLAS to a folder holding the .dds atlas; it ships inside\n"
        "every release package under subtitles/font, and can be rebuilt with\n"
        "tools/subtitle-font/build_subtitle_font.py from your own disc's font.")


def stage_shader(dest_dir: Path, source_root: Path) -> Path:
    """Copy blit-subtitles-gentle.wgsl into dest_dir. Returns the file it wrote."""
    dest_dir.mkdir(parents=True, exist_ok=True)
    explicit = os.environ.get("REBLOOM_SUBTITLE_SHADER")
    repo_paths = [
        dest_dir / SHADER_NAME,
        source_root / "tools" / "subtitle-font" / SHADER_NAME,
        source_root / "game" / SHADER_NAME,
    ]
    tried = []
    for candidate in _candidates(explicit, repo_paths, Path("game")):
        if candidate is None:
            continue
        if candidate.is_file():
            target = dest_dir / SHADER_NAME
            shutil.copy2(candidate, target)
            return target
        tried.append(str(candidate))
    raise SystemExit(
        "missing the gentle subtitle shader. Tried:\n  " + "\n  ".join(tried) +
        "\nIt is versioned at tools/subtitle-font/" + SHADER_NAME)


def stage_all(assets_root: Path, source_root: Path) -> tuple[Path, Path]:
    """Stage both assets under an app's `assets/` root, where the packages expect them.

    The atlas goes to `subtitles/font/` (PS2_SUBTITLE_PACK points at that folder) and
    the shader sits beside blit-dedither.wgsl at the top level.
    """
    atlas = stage_atlas(assets_root / "subtitles" / "font", source_root)
    shader = stage_shader(assets_root, source_root)
    return atlas, shader


if __name__ == "__main__":
    root = Path(__file__).resolve().parents[1]
    atlas, shader = stage_all(root / "mobile" / "build-assets", root)
    print(f"atlas:  {atlas}")
    print(f"shader: {shader}")
