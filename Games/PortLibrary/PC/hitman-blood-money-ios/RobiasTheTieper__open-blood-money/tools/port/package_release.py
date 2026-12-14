#!/usr/bin/env python3
import argparse
import plistlib
import shutil
import subprocess
import sys
import tarfile
import zipfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from app_icons import DESKTOP_ID, install_apple_icon, stage_linux_icon
from port_units import ROOT, load_port_config
from setup_port import (FFMPEG_OPTIONS, PORT_TOOLS, astcenc_prefix, emsdk_root, imgui_prefix, lua_prefix,
                        web_imgui_prefix)

DESCRIPTION = """Package a built port for a release: the executable, what it needs beside it, and the
third-party licences.

Every package carries the built-in mods (port/builtin_mods) and the mods shipped for the MODS
screen (port/bundled_mods) where the executable looks for them: beside it, or in a macOS
bundle's Resources. The Lua type definitions for mod authors
(port/modsdk) go into modsdk/ at the top of the package.

  linux    build/port/cmake/openbloodmoney without debug sections (SDL3, zlib and FFmpeg linked
           statically), as openbloodmoney-VERSION-linux-x86_64.tar.gz
  windows  build/port/windows/openbloodmoney.exe (SDL3, zlib and FFmpeg linked in) and
           openbloodmoney.pdb beside it, which the crash handler reads for its backtrace, as
           openbloodmoney-VERSION-windows-x86_64.zip
  macos    OpenBloodMoney.app (build/port/cmake/openbloodmoney without debug information, SDL3,
           zlib and FFmpeg linked statically), signed ad hoc, as
           openbloodmoney-VERSION-macos-arm64.zip
  web      build/port/web/openbloodmoney.html with its .js, .wasm (without debug sections) and .data
           (the built-in and bundled mods), as openbloodmoney-VERSION-web.zip
"""

README = """Open Blood Money {version}

A native port of Hitman: Blood Money.

Start {executable} and point the launcher at your Steam or retail PC
installation of Hitman: Blood Money (either the installed folder or a ZIP
archive of it). If Steam or a local installation is found automatically, you
can press Play right away.

The cutscenes play through FFmpeg {ffmpeg}, linked into the executable; its
licence, source and configuration are in licences/FFmpeg.txt.

modsdk/obm.lua declares the mod API's types for the Lua language server, so an
editor can complete and check mod scripts.
{notes}"""

MACOS_NOTES = """
OpenBloodMoney.app is not signed by an Apple developer. macOS blocks the first start of
an app downloaded from the internet: open it from Finder with Control-click, Open,
or clear the download flag in Terminal:

    xattr -dr com.apple.quarantine OpenBloodMoney.app
"""

WEB_NOTES = """
The web build runs in a browser with WebGPU and JavaScript Promise Integration
(JSPI), such as a current Chrome or Edge. Browsers do not run it from a file://
address: serve this folder over HTTP and open openbloodmoney.html, for example

    python3 -m http.server 8000

and then http://localhost:8000/openbloodmoney.html. In a browser the launcher
takes a ZIP archive of the installation. Settings and saves stay in the
browser's storage for that address. Chrome and Edge open the same ZIP again on
the next visit, after a click to allow it; other browsers ask for it each time.
"""

LINUX_NOTES = """
The share directory contains a freedesktop application entry and hicolor icon.
For desktop-menu integration, install that directory to a desktop data prefix
and put openbloodmoney on PATH.
"""


def lua_licence(config):
    header = (lua_prefix(config) / "src/lua.h").read_text().splitlines()
    start = next(index for index, line in enumerate(header) if "Copyright (C) 1994" in line and line.startswith("*"))
    end = next(index for index in range(start, len(header)) if header[index].startswith("******"))
    return "\n".join(line.removeprefix("*").removeprefix(" ") for line in header[start:end]).strip() + "\n"


def ffmpeg_licence(config):
    ffmpeg = config["ffmpeg"]
    lgpl = (PORT_TOOLS / "src" / f"ffmpeg-{ffmpeg['version']}" / "COPYING.LGPLv2.1").read_text()
    header = [
        f"FFmpeg {ffmpeg['version']} (libavformat, libavcodec, libswscale, libavutil), linked statically.",
        "Licence: GNU Lesser General Public License, version 2.1 or later (below).",
        f"Source: {ffmpeg['url']}",
        f"SHA-256: {ffmpeg['sha256']}",
        "Configured with: " + " ".join(FFMPEG_OPTIONS),
        "",
        "",
    ]
    return "\n".join(header) + lgpl


def minizip_licence(config):
    header = (PORT_TOOLS / "src" / f"zlib-{config['zlib']['version']}" / "contrib/minizip/unzip.h").read_text().splitlines()
    start = next(index for index, line in enumerate(header) if "part of the MiniZip project" in line)
    first_rule = next(index for index in range(start, len(header)) if "--------" in header[index])
    end = next(index for index in range(first_rule + 1, len(header)) if "--------" in header[index])
    return "\n".join(line.rstrip() for line in header[start:end]).strip() + "\n"


def licences(config, target):
    sources = PORT_TOOLS / "src"
    # The web build compiles its own SDL3 commit and patched Dear ImGui (setup_port.py --target web).
    sdl3 = f"SDL-{config['sdl3_web']['version']}" if target == "web" else f"SDL3-{config['sdl3']['version']}"
    imgui = web_imgui_prefix(config) if target == "web" else imgui_prefix(config)
    return {
        "LICENSE": (ROOT / "LICENSE").read_text(),
        "LICENSE-SCOPE.md": (ROOT / "LICENSE-SCOPE.md").read_text(),
        "THIRD-PARTY-NOTICES.md": (ROOT / "THIRD-PARTY-NOTICES.md").read_text(),
        "SDL3.txt": (sources / sdl3 / "LICENSE.txt").read_text(),
        "Dear-ImGui.txt": (imgui / "LICENSE.txt").read_text(),
        "Lua.txt": lua_licence(config),
        "astc-encoder.txt": (astcenc_prefix(config) / "LICENSE.txt").read_text(),
        "zlib.txt": (sources / f"zlib-{config['zlib']['version']}/LICENSE").read_text(),
        "minizip.txt": minizip_licence(config),
        "Barlow-OFL.txt": (ROOT / "port/launcher/assets/Barlow-OFL.txt").read_text(),
        "Inter-OFL.txt": (ROOT / "port/launcher/assets/Inter-OFL.txt").read_text(),
        "FFmpeg.txt": ffmpeg_licence(config),
    }


BUILTIN_MODS = ROOT / "port/builtin_mods"
BUNDLED_MODS = ROOT / "port/bundled_mods"
MODSDK = ROOT / "port/modsdk"


def copy_shipped_mods(source, destination):
    """Copy a folder of mods shipped with the port, with shipped.txt naming its mods: the game
    loads only those, so folders an older version left there when this one was unpacked over it
    (a mod since moved or dropped) do not load in place of the shipped ones."""
    shutil.copytree(source, destination, ignore=shutil.ignore_patterns(".*"))
    names = sorted(path.name for path in source.iterdir() if path.is_dir() and not path.name.startswith("."))
    (destination / "shipped.txt").write_text("".join(f"{name}\n" for name in names), newline="\n")


def copy_builtin_mods(destination):
    copy_shipped_mods(BUILTIN_MODS, destination / "builtin_mods")
    # The mods that ship with the port but are enabled on the MODS screen like any other.
    copy_shipped_mods(BUNDLED_MODS, destination / "bundled_mods")


def stage(directory, executable, extra, config, target, version, start=None, notes=""):
    shutil.rmtree(directory, ignore_errors=True)
    (directory / "licences").mkdir(parents=True)
    if executable:
        shutil.copy2(executable, directory / executable.name)
        copy_builtin_mods(directory)
    for path in extra:
        shutil.copyfile(path, directory / path.name)
    shutil.copytree(MODSDK, directory / "modsdk")
    for name, text in licences(config, target).items():
        (directory / "licences" / name).write_text(text)
    (directory / "README.txt").write_text(README.format(version=version, executable=start or executable.name,
                                                        ffmpeg=config["ffmpeg"]["version"], notes=notes))


def package_linux(config, version, output):
    name = f"openbloodmoney-{version}-linux-x86_64"
    directory = output / name
    stage(directory, ROOT / "build/port/cmake/openbloodmoney", [],
          config, "linux", version, notes=LINUX_NOTES)
    stage_linux_icon(directory)
    subprocess.run(["strip", "--strip-debug", str(directory / "openbloodmoney")], check=True)
    archive = output / f"{name}.tar.gz"
    with tarfile.open(archive, "w:gz") as packed:
        packed.add(directory, arcname=name)
    return [archive]


def zip_directory(archive, directory, name):
    with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as packed:
        for path in sorted(directory.rglob("*")):
            if path.is_file():
                packed.write(path, f"{name}/{path.relative_to(directory).as_posix()}")


def package_windows(config, version, output):
    name = f"openbloodmoney-{version}-windows-x86_64"
    build = ROOT / "build/port/windows"
    directory = output / name
    # The crash handler reads openbloodmoney.pdb from beside the executable to name a backtrace.
    stage(directory, build / "openbloodmoney.exe", [build / "openbloodmoney.pdb"], config, "windows", version)
    archive = output / f"{name}.zip"
    zip_directory(archive, directory, name)
    return [archive]


def package_web(config, version, output):
    name = f"openbloodmoney-{version}-web"
    build = ROOT / "build/port/web"
    directory = output / name
    # The built-in and bundled mods are preloaded into openbloodmoney.data.
    files = [build / f"openbloodmoney.{suffix}" for suffix in ("html", "js", "wasm", "data")]
    stage(directory, None, files, config, "web", version, start="openbloodmoney.html", notes=WEB_NOTES)
    # Drop the DWARF sections; the name section stays, so a backtrace still names functions.
    strip = emsdk_root(config) / "upstream/bin/llvm-strip"
    subprocess.run([str(strip), "--strip-debug", str(directory / "openbloodmoney.wasm")], check=True)
    archive = output / f"{name}.zip"
    zip_directory(archive, directory, name)
    return [archive]


def bundle_version(version):
    """CFBundleShortVersionString takes up to three numbers: v0.1.0 gives 0.1.0."""
    numbers = version.removeprefix("v").split("-")[0].split(".")
    return ".".join(numbers[:3]) if all(number.isdigit() for number in numbers) else "0"


def check_macos_libraries(executable, bundled):
    """Every library the executable loads comes with macOS or with the bundle: a library
    found in Homebrew on the build machine would be missing on the player's."""
    listing = subprocess.run(["otool", "-L", str(executable)], check=True, capture_output=True, text=True).stdout
    for line in listing.splitlines()[1:]:
        library = line.strip().split(" (")[0]
        if library.startswith(("/usr/lib/", "/System/Library/")):
            continue
        if library.startswith("@rpath/") and library.removeprefix("@rpath/") in bundled:
            continue
        sys.exit(f"{executable} loads {library}, which is neither part of macOS nor in the bundle")


def package_macos(config, version, output):
    name = f"openbloodmoney-{version}-macos-arm64"
    directory = output / name
    stage(directory, None, [], config, "macos", version, start="OpenBloodMoney.app", notes=MACOS_NOTES)
    contents = directory / "OpenBloodMoney.app/Contents"
    (contents / "MacOS").mkdir(parents=True)
    (contents / "Resources").mkdir()
    copy_builtin_mods(contents / "Resources")
    executable = contents / "MacOS/openbloodmoney"
    shutil.copy2(ROOT / "build/port/cmake/openbloodmoney", executable)
    subprocess.run(["strip", "-S", str(executable)], check=True)
    check_macos_libraries(executable, set())
    with (contents / "Info.plist").open("wb") as stream:
        plistlib.dump({
            "CFBundleDevelopmentRegion": "en",
            "CFBundleDisplayName": "Open Blood Money",
            "CFBundleExecutable": "openbloodmoney",
            "CFBundleIdentifier": DESKTOP_ID,
            "CFBundleInfoDictionaryVersion": "6.0",
            "CFBundleName": "Open Blood Money",
            "CFBundlePackageType": "APPL",
            "CFBundleShortVersionString": bundle_version(version),
            "CFBundleVersion": bundle_version(version),
            "LSApplicationCategoryType": "public.app-category.action-games",
            "LSMinimumSystemVersion": config["macos_deployment_target"],
            "NSHighResolutionCapable": True,
        }, stream)
    install_apple_icon(contents / "Info.plist", contents / "Resources", "macosx", config["macos_deployment_target"])
    # Apple silicon runs only signed code, and strip invalidated the linker's
    # signature: sign the bundle ad hoc.
    subprocess.run(["codesign", "--force", "--sign", "-", str(contents.parent)], check=True)
    archive = output / f"{name}.zip"
    archive.unlink(missing_ok=True)
    # ditto keeps the bundle's symbolic links and permissions; the build machine's
    # extended attributes stay out.
    subprocess.run(["ditto", "-c", "-k", "--norsrc", "--noextattr", "--noacl", "--keepParent", str(directory),
                    str(archive)], check=True)
    return [archive]


def main():
    parser = argparse.ArgumentParser(description=DESCRIPTION, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("target", choices=("linux", "windows", "macos", "web"))
    parser.add_argument("--version", default=None)
    parser.add_argument("--output", type=Path, default=ROOT / "build/release")
    arguments = parser.parse_args()
    arguments.output.mkdir(parents=True, exist_ok=True)
    config = load_port_config()
    version = arguments.version or f"v{config['version']}"
    if arguments.target == "linux":
        packages = package_linux(config, version, arguments.output)
    elif arguments.target == "macos":
        packages = package_macos(config, version, arguments.output)
    elif arguments.target == "web":
        packages = package_web(config, version, arguments.output)
    else:
        packages = package_windows(config, version, arguments.output)
    for path in packages:
        print(path)
    return 0


if __name__ == "__main__":
    sys.exit(main())
