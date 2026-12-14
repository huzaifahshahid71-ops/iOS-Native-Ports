#!/usr/bin/env python3
"""A native mod's library from an Aurora build, put in a mod folder's lib/<platform>/ (a testpass scenario's
user_gen: tests/port/testpass/modsdk_*.json).

  stage_mod_lib.py DEST TREE VERSION NAME

DEST is a file in the mod's lib/ folder (its name doesn't matter: user_gen makes its folder), TREE the checkout
whose build runs ({tree}), VERSION us, jp or eu, NAME the library's name without its extension (the
CMakeLists.txt target: hello-native, my_mod, api-future). It is copied from
TREE/build-pc-VERSION-aurora/mods/NAME.<dll|so|dylib> to <DEST's folder>/<platform>/, the folder Paper Cut looks
in (port/mods/mods.cpp, libraryOf: windows-x64, macos, linux-x64...)."""
import glob
import os
import platform
import shutil
import sys


def mod_platform():
    """A code mod's lib/<platform>/ folder for this machine (CMakeLists.txt, TTYD_MOD_PLATFORM)."""
    arch = "arm64" if platform.machine().lower() in ("arm64", "aarch64") else "x64"
    if sys.platform == "win32":
        return f"windows-{arch}"
    return "macos" if sys.platform == "darwin" else f"linux-{arch}"


def main():
    if len(sys.argv) != 5:
        sys.exit(__doc__)
    dest, tree, version, name = sys.argv[1:]
    build = os.path.join(tree, f"build-pc-{version}-aurora", "mods")
    libs = [p for p in glob.glob(os.path.join(build, name + ".*")) if p.endswith((".dll", ".so", ".dylib"))]
    if not libs:
        sys.exit(f"no {name} library in {build} (built with the game: CMakeLists.txt's code mods)")
    out = os.path.join(os.path.dirname(dest), mod_platform())
    os.makedirs(out, exist_ok=True)
    shutil.copy(libs[0], out)
    print(f"{libs[0]} -> {out}")


if __name__ == "__main__":
    main()
