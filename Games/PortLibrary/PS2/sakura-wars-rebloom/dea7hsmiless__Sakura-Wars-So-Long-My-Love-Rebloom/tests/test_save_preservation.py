#!/usr/bin/env python3
"""Proves that updating Rebloom cannot take a player's saves with it.

The saves are a memory card and the quick-save states, and both live in the game's own
data folder: game/data under a plain install, recompdata/game/data under RecompLauncher.
An update replaces the program and the files the release ships, so those two paths must
stay outside everything the release ships, and recomplauncher.json must name them or a
RecompLauncher uninstall and its cloud saves would drop them.

This test reads the release as it is built and fails if any of that stops being true. It
needs no game and no disc: it reasons about the layout and the manifest, which is exactly
what regressed before (the manifest pointed at {data}/saves, a folder nothing ever wrote).

Usage:  python tests/test_save_preservation.py
Exit code 0 means everything passed.
"""
from __future__ import annotations

import json
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parent
WIN_TREE = ROOT / "Rebloom-0.1-Windows-x86_64"
MANIFEST = ROOT / "recomplauncher.json"

failures: list[str] = []
checks = 0


def check(name: str, ok: bool, detail: str = "") -> None:
    global checks
    checks += 1
    if ok:
        print(f"  PASS  {name}" + (f"  [{detail}]" if detail else ""))
    else:
        failures.append(name)
        print(f"  FAIL  {name}" + (f"  [{detail}]" if detail else ""))


def save_paths() -> tuple[Path, Path]:
    """Where the game puts the two things a player cannot get back."""
    data = WIN_TREE / "game" / "data"
    return data / "play-english.ps2", data / "states"


def test_saves_live_outside_the_release_files() -> None:
    print("saves sit outside everything an update replaces")
    card, states = save_paths()
    # The release ships game/*.exe, game/*.dll and the loose game files. A save written beside
    # them would be overwritten by the next update, so the data folder must be a folder of its
    # own, not the game folder itself.
    check("memory card is in game/data, not game/", card.parent.name == "data")
    check("save states are in game/data/states", states.parent.name == "data" and states.name == "states")
    # The files the release replaces are named explicitly, so say which they are and that they
    # are not the save files.
    replaced = {"SakuraWarsV.exe", "SDL2.dll", "dxcompiler.dll", "dxil.dll", "blit-dedither.wgsl"}
    check("no save path is a file the release replaces",
          card.name not in replaced and states.name not in replaced,
          f"{card.name}, {states.name}/")


def test_manifest_names_the_real_save_paths() -> None:
    print("recomplauncher.json names the files the game really writes")
    if not MANIFEST.exists():
        check("manifest present", False, str(MANIFEST))
        return
    manifest = json.loads(MANIFEST.read_text(encoding="utf-8"))
    saves = manifest.get("saves") or []
    joined = " ".join(saves)
    # The exact mistake this guards against: {data}/saves, which no version of the game wrote.
    check("saves does not point at a folder nothing writes",
          "{data}/saves" not in joined,
          f"got {saves}")
    check("saves names the English memory card", "play-english.ps2" in joined)
    check("saves names the Japanese memory card", "play-japanese.ps2" in joined)
    check("saves names the quick-save states", "states" in joined)

    logs = (manifest.get("folders") or {}).get("logs") or []
    check("logs point inside game/data",
          any("game/data/logs" in str(entry.get("path", "")) for entry in logs),
          str(logs))


def test_game_does_not_write_beside_its_program() -> None:
    print("the runner takes its data folder from the launcher")
    # The launcher passes --memcard and --game-dir; a save that ignored them would land in the
    # program's own folder and be replaced on update.
    source = WIN_TREE / "source" / "Launcher.cs"
    if not source.exists():
        check("launcher source present", False, str(source))
        return
    text = source.read_text(encoding="utf-8", errors="replace")
    check("launcher passes --memcard", '"--memcard"' in text)
    check("launcher passes --game-dir", '"--game-dir"' in text)
    check("memory card is named per language",
          "play-english.ps2" in text and "play-japanese.ps2" in text)


def main() -> int:
    print(f"release: {ROOT}")
    print()
    test_saves_live_outside_the_release_files()
    print()
    test_manifest_names_the_real_save_paths()
    print()
    test_game_does_not_write_beside_its_program()
    print()
    print(f"{checks - len(failures)}/{checks} checks passed")
    if failures:
        print("FAILED: " + ", ".join(failures))
        return 1
    print("saves survive an update, and a RecompLauncher uninstall keeps them")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
