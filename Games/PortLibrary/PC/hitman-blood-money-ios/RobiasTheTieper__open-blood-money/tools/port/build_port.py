#!/usr/bin/env python3
import argparse
from pathlib import Path
import shutil
import subprocess
import sys

sys.path.insert(0, str(Path(__file__).resolve().parent))
from port_units import ROOT, load_port_config
from setup_port import (
    build_tools, compiler_environment, emscripten_environment, emscripten_toolchain, ffmpeg_prefix, sdl_prefix,
    web_imgui_prefix, web_prefix, windows_prefix, windows_toolchain, macos_target_flags, zlib_prefix, zlib_source,
)

BUILD = ROOT / "build/port/cmake"
WINDOWS_BUILD = ROOT / "build/port/windows"
WEB_BUILD = ROOT / "build/port/web"


def find_ctest(cmake):
    sibling = Path(cmake).with_name("ctest")
    if sibling.exists():
        return str(sibling)
    return shutil.which("ctest") or "ctest"


def main():
    parser = argparse.ArgumentParser(description="Configure and build the native port")
    parser.add_argument("--config", default="RelWithDebInfo")
    parser.add_argument("--target", choices=("host", "windows", "web"), default="host",
                        help="windows: cross-compile build/port/windows/openbloodmoney.exe (setup_port.py --target windows first); "
                             "web: build/port/web/openbloodmoney.html for WebGPU browsers (setup_port.py --target web first)")
    parser.add_argument("--tests", action="store_true",
                        help="build the port test targets and run ctest")
    parser.add_argument("--version", default=None,
                        help="version string embedded into binary metadata (defaults to port/port.json)")
    parser.add_argument("-D", dest="definitions", action="append", default=[], metavar="NAME=VALUE",
                        help="a CMake cache entry, such as -D OB_WITH_FFMPEG=OFF")
    parser.add_argument("targets", nargs="*")
    arguments = parser.parse_args()
    if arguments.tests and arguments.target != "host":
        sys.exit("--tests is only supported for host builds")
    config = load_port_config()
    version = arguments.version or config["version"]
    cmake, ninja = build_tools(config)
    zlib_source(config)
    directory = BUILD
    configure = [
        f"-DCMAKE_PREFIX_PATH={sdl_prefix(config)};{zlib_prefix(config)};{ffmpeg_prefix(config)}",
        "-DZLIB_USE_STATIC_LIBS=ON", *macos_target_flags(),
    ]
    environment = compiler_environment()
    if arguments.target == "windows":
        if not windows_toolchain(config).exists():
            sys.exit("run tools/port/setup_port.py --target windows first")
        directory = WINDOWS_BUILD
        configure = [f"-DCMAKE_TOOLCHAIN_FILE={windows_toolchain(config)}", f"-DCMAKE_PREFIX_PATH={windows_prefix(config)}"]
        environment = None
    if arguments.target == "web":
        if not emscripten_toolchain(config).exists():
            sys.exit("run tools/port/setup_port.py --target web first")
        directory = WEB_BUILD
        prefix = web_prefix(config)
        configure = [f"-DCMAKE_TOOLCHAIN_FILE={emscripten_toolchain(config)}", f"-DCMAKE_PREFIX_PATH={prefix}",
                     f"-DCMAKE_FIND_ROOT_PATH={prefix}", f"-DOB_FFMPEG_ROOT={prefix}", "-DZLIB_USE_STATIC_LIBS=ON",
                     f"-DOB_IMGUI_DIR={web_imgui_prefix(config)}"]
        environment = emscripten_environment(config)
    configure = [cmake, "-S", str(ROOT / "port"), "-B", str(directory), "-G", "Ninja",
                 f"-DCMAKE_MAKE_PROGRAM={ninja}", f"-DCMAKE_BUILD_TYPE={arguments.config}",
                 f"-DOB_VERSION={version}", *configure,
                 *(f"-D{definition}" for definition in arguments.definitions)]
    subprocess.run(configure, check=True, env=environment)
    build = [cmake, "--build", str(directory)]
    if arguments.tests:
        targets = arguments.targets
    else:
        # The openbloodmoney executable is EXCLUDE_FROM_ALL so that the object libraries
        # can be reused by tests; building it is still what "make port" should do.
        targets = arguments.targets or ["openbloodmoney"]
    for target in targets:
        build += ["--target", target]
    subprocess.run(build, check=True, env=environment)
    if arguments.tests:
        subprocess.run([find_ctest(cmake), "--test-dir", str(directory), "--output-on-failure"], check=True)


if __name__ == "__main__":
    main()
