#!/usr/bin/env python3
"""Dev-link or package the Open Blood Money Blender 4.2+ extension.

Usage:
    python tools/port/blender_addon/install_dev.py            # symlink into Blender 4.2 user extensions
    python tools/port/blender_addon/install_dev.py --version 4.3
    python tools/port/blender_addon/install_dev.py --zip build/openbloodmoney_blender.zip
"""

from __future__ import annotations

import argparse
import os
import platform
import shutil
import sys
import zipfile
from pathlib import Path

ADDON_ID = "openblood_blender"
HERE = Path(__file__).resolve().parent
SRC_DIR = HERE / ADDON_ID


def blender_extensions_dir(version: str = "4.2") -> Path:
    system = platform.system()
    home = Path.home()
    if system == "Darwin":
        base = home / "Library" / "Application Support" / "Blender" / version
    elif system == "Windows":
        appdata = Path(os.environ.get("APPDATA", str(home / "AppData" / "Roaming")))
        base = appdata / "Blender Foundation" / "Blender" / version
    else:
        xdg = Path(os.environ.get("XDG_CONFIG_HOME", str(home / ".config")))
        base = xdg / "blender" / version
    return base / "extensions" / "user_default"


def install_symlink(version: str = "4.2", copy: bool = False) -> Path:
    ext_root = blender_extensions_dir(version)
    ext_root.mkdir(parents=True, exist_ok=True)
    target = ext_root / ADDON_ID
    backup = ext_root / f".{ADDON_ID}.bak"
    if backup.is_symlink() or backup.is_file():
        backup.unlink()
    elif backup.is_dir():
        shutil.rmtree(backup)
    if target.exists() or target.is_symlink():
        target.rename(backup)
    try:
        if copy:
            shutil.copytree(SRC_DIR, target, ignore=shutil.ignore_patterns("__pycache__", "*.pyc"))
        else:
            try:
                target.symlink_to(SRC_DIR, target_is_directory=True)
            except OSError:
                # Windows without Developer Mode / Administrator privilege cannot create symlinks
                shutil.copytree(SRC_DIR, target, ignore=shutil.ignore_patterns("__pycache__", "*.pyc"))
    except Exception:
        if backup.exists() or backup.is_symlink():
            if target.is_symlink() or target.is_file():
                target.unlink()
            elif target.is_dir():
                shutil.rmtree(target)
            backup.rename(target)
        raise
    else:
        if backup.is_symlink() or backup.is_file():
            backup.unlink()
        elif backup.is_dir():
            shutil.rmtree(backup)
    return target


def build_zip(out_path: Path) -> Path:
    """Package a Blender 4.2+ extension archive with blender_manifest.toml at archive root."""
    out_path = out_path.resolve()
    out_path.parent.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(out_path, "w", zipfile.ZIP_DEFLATED) as zf:
        for file_path in sorted(SRC_DIR.rglob("*")):
            if file_path.is_dir() or "__pycache__" in file_path.parts or file_path.suffix == ".pyc":
                continue
            rel = file_path.relative_to(SRC_DIR)
            zf.write(file_path, rel.as_posix())
    return out_path


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Install or package the Open Blood Money Blender extension.")
    parser.add_argument("--version", default="4.2", help="Blender major.minor version (default: 4.2)")
    parser.add_argument("--copy", action="store_true", help="Copy files instead of symlinking")
    parser.add_argument("--zip", type=Path, default=None, help="Write a distributable extension .zip instead")
    args = parser.parse_args(argv)
    if args.zip:
        out = build_zip(args.zip)
        print(f"Wrote Blender extension archive: {out}")
        return 0
    dest = install_symlink(args.version, copy=args.copy)
    mode = "Copied" if args.copy else "Linked"
    print(f"{mode} {SRC_DIR} -> {dest}")
    print("Enable in Blender: Edit -> Preferences -> Add-ons -> Open Blood Money Level Editor")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
