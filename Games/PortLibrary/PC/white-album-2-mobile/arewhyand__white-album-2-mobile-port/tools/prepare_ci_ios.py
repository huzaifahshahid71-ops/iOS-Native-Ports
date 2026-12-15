#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Fetch the pinned official Godot toolchain and prepare a device-only export."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import platform
import re
import shutil
import subprocess
import tempfile
import urllib.request
import zipfile

VERSION = "4.5.1-stable"
ROOT = Path(__file__).resolve().parents[1]


def sha256(path):
    digest = hashlib.sha256()
    with path.open('rb') as stream:
        while block := stream.read(1024 * 1024):
            digest.update(block)
    return digest.hexdigest()


def download(asset, destination):
    expected = asset.get("digest", "")
    if not expected.startswith("sha256:"):
        raise ValueError("Official release asset has no SHA256 digest")
    if destination.is_file() and 'sha256:' + sha256(destination) == expected:
        print('Reusing verified download', asset['name'], flush=True)
        return
    digest = hashlib.sha256()
    pending = destination.with_suffix(destination.suffix + '.pending')
    with urllib.request.urlopen(asset["browser_download_url"], timeout=120) as response, pending.open("wb") as out:
        while block := response.read(1024 * 1024):
            digest.update(block)
            out.write(block)
    if "sha256:" + digest.hexdigest() != expected:
        raise ValueError("Toolchain checksum mismatch: " + asset["name"])
    pending.replace(destination)
    print("Verified", asset["name"], digest.hexdigest(), flush=True)


def device_template(asset, directory):
    """Cache only the device template, not the multi-platform export bundle."""
    directory.mkdir(parents=True, exist_ok=True)
    target, manifest = directory / 'ios-device.zip', directory / 'provenance.json'
    if target.is_file() and manifest.is_file():
        try:
            record = json.loads(manifest.read_text(encoding='utf-8'))
            if record.get('release_digest') == asset['digest'] and record.get('ios_sha256') == sha256(target):
                print('Reusing verified iOS device template', flush=True)
                return
        except (ValueError, OSError):
            pass
    with tempfile.TemporaryDirectory(prefix='godot-templates-', dir=directory.parent) as temporary:
        bundle = Path(temporary) / 'templates.tpz'
        download(asset, bundle)
        pending = target.with_suffix('.pending')
        with zipfile.ZipFile(bundle) as archive, archive.open('templates/ios.zip') as source, pending.open('wb') as out:
            shutil.copyfileobj(source, out)
        pending.replace(target)
    manifest.write_text(json.dumps({'release_digest': asset['digest'], 'ios_sha256': sha256(target)}, indent=2), encoding='utf-8')


def device_preset(contents):
    # Only the iOS preset shares the existing phone application's container.
    sections = re.split(r'(?=^\[preset\.\d+\]\s*$)', contents, flags=re.MULTILINE)
    for index, section in enumerate(sections):
        if '\nplatform="iOS"\n' not in section:
            continue
        section = section.replace("res://build/templates/ios-mono-arm64.zip", "res://build/templates/ios-device.zip")
        sections[index] = section
        return "".join(sections)
    raise ValueError("The iOS export preset is missing")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--templates", type=Path, help="Use a local official Godot .NET export-templates .tpz")
    args = parser.parse_args()
    if platform.system() != "Darwin":
        raise SystemExit("The iOS build requires a macOS host.")
    if args.templates:
        destination = ROOT / "build/templates/ios-device.zip"
        destination.parent.mkdir(parents=True, exist_ok=True)
        pending = destination.with_suffix(".pending")
        try:
            with zipfile.ZipFile(args.templates) as archive, archive.open("templates/ios.zip") as source, pending.open("wb") as out:
                shutil.copyfileobj(source, out)
            pending.replace(destination)
        finally:
            pending.unlink(missing_ok=True)
        print("iOS device template:", destination)
        return
    toolchain = ROOT / "build" / "toolchain"
    toolchain.mkdir(parents=True, exist_ok=True)
    request = urllib.request.Request(
        f"https://api.github.com/repos/godotengine/godot-builds/releases/tags/{VERSION}",
        headers={"Accept": "application/vnd.github+json", "User-Agent": "WA2-English-build"})
    if token := os.environ.get("GH_TOKEN"):
        request.add_header("Authorization", "Bearer " + token)
    with urllib.request.urlopen(request, timeout=60) as response:
        release = json.load(response)
    assets = {asset["name"]: asset for asset in release["assets"]}
    editor_name = f"Godot_v{VERSION}_mono_macos.universal.zip"
    templates_name = f"Godot_v{VERSION}_mono_export_templates.tpz"
    editor_zip = toolchain / "editor.zip"
    download(assets[editor_name], editor_zip)
    subprocess.run(["ditto", "-x", "-k", str(editor_zip), str(toolchain)], check=True)
    editors = list(toolchain.glob("*.app/Contents/MacOS/Godot"))
    if len(editors) != 1:
        raise ValueError("Expected one official Godot editor executable")
    editor = editors[0]
    editor.chmod(editor.stat().st_mode | 0o111)
    template_dir = ROOT / "build" / "templates"
    device_template(assets[templates_name], template_dir)
    preset = ROOT / "export_presets.cfg"
    contents = device_preset(preset.read_text(encoding="utf-8"))
    preset.write_text(contents, encoding="utf-8")
    if env_file := os.environ.get("GITHUB_ENV"):
        with open(env_file, "a", encoding="utf-8") as out:
            out.write("GODOT=" + str(editor) + "\n")
    print("Godot:", editor)


if __name__ == "__main__":
    main()
