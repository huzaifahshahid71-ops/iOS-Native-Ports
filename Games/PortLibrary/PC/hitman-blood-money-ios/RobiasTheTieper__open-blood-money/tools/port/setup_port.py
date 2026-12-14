#!/usr/bin/env python3
import argparse
import hashlib
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tarfile
import urllib.request
import zipfile

sys.path.insert(0, str(Path(__file__).resolve().parent))
from port_units import ROOT, load_port_config

PORT_TOOLS = ROOT / "tools/third_party/port"
# port/patches/<dependency>/*.patch: changes to a dependency's release source,
# applied in name order with patch -p1 when the source is extracted.
PATCHES = ROOT / "port/patches"
PATCH_STAMP = ".openblood-patches"
VENV = PORT_TOOLS / "venv"


def sha256(path):
    digest = hashlib.sha256()
    with path.open("rb") as stream:
        for chunk in iter(lambda: stream.read(1 << 20), b""):
            digest.update(chunk)
    return digest.hexdigest()


def download(url, destination, expected):
    if destination.exists() and sha256(destination) == expected:
        return
    destination.parent.mkdir(parents=True, exist_ok=True)
    partial = destination.with_suffix(".part")
    request = urllib.request.Request(url, headers={"User-Agent": "OpenBloodMoney"})
    with urllib.request.urlopen(request, timeout=120) as source, partial.open("wb") as target:
        shutil.copyfileobj(source, target)
    if sha256(partial) != expected:
        partial.unlink()
        sys.exit(f"Checksum mismatch for {url}")
    partial.replace(destination)


def extract_archive(archive, destination):
    if archive.suffix == ".zip":
        with zipfile.ZipFile(archive) as packed:
            packed.extractall(destination)
        return
    with tarfile.open(archive) as tar:
        if sys.version_info >= (3, 12):
            tar.extractall(destination, filter="data")
        else:
            tar.extractall(destination)


def find_uv():
    found = shutil.which("uv")
    if found:
        return found
    for candidate in sorted((ROOT / "tools/third_party/helpers").glob("uv-*/uv")):
        return str(candidate)
    sys.exit("cmake and ninja are missing and no uv was found; install them or run make helpers")


def venv_binary(name):
    return VENV / ("Scripts" if os.name == "nt" else "bin") / name


def build_tools(config):
    if shutil.which("cmake") and shutil.which("ninja"):
        return shutil.which("cmake"), shutil.which("ninja")
    cmake = venv_binary("cmake")
    ninja = venv_binary("ninja")
    if not cmake.exists() or not ninja.exists():
        uv = find_uv()
        subprocess.run([uv, "venv", str(VENV)], check=True)
        packages = [f"cmake=={config['cmake_version']}", f"ninja=={config['ninja_version']}"]
        subprocess.run([uv, "pip", "install", "--python", str(venv_binary("python")), *packages], check=True)
    return str(cmake), str(ninja)


def sdl_prefix(config):
    return PORT_TOOLS / f"sdl3-{config['sdl3']['version']}"


def zlib_prefix(config):
    return PORT_TOOLS / f"zlib-{config['zlib']['version']}"


def patch_files(name):
    return sorted((PATCHES / name).glob("*.patch"))


def patch_stamp(name):
    """A digest of the dependency's patches, "" for none: the source and anything built from it record the one they have."""
    if not patch_files(name):
        return ""
    digest = hashlib.sha256()
    for patch in patch_files(name):
        digest.update(patch.name.encode())
        digest.update(patch.read_bytes().replace(b"\r\n", b"\n"))
    return digest.hexdigest()


def read_stamp(directory):
    stamp = directory / PATCH_STAMP
    return stamp.read_text().strip() if stamp.exists() else ""


def dependency_source(config, name, directory_name):
    package = config[name]
    source = PORT_TOOLS / "src" / directory_name
    stamp = patch_stamp(name)
    if (source / "CMakeLists.txt").exists() and read_stamp(source) != stamp:
        # Extracted before these patches: start again from the release.
        shutil.rmtree(source)
    if not (source / "CMakeLists.txt").exists():
        archive = PORT_TOOLS / "downloads" / package["url"].rsplit("/", 1)[1]
        download(package["url"], archive, package["sha256"])
        source.parent.mkdir(parents=True, exist_ok=True)
        extract_archive(archive, source.parent)
        for patch in patch_files(name):
            subprocess.run(["patch", "-p1", "--batch", "--forward", "-i", str(patch)], cwd=source, check=True)
        if stamp:
            (source / PATCH_STAMP).write_text(stamp + "\n")
    return source


def sdl_source(config):
    return dependency_source(config, "sdl3", f"SDL3-{config['sdl3']['version']}")


def zlib_source(config):
    return dependency_source(config, "zlib", f"zlib-{config['zlib']['version']}")


def macos_target_flags():
    arch = os.environ.get("OB_MACOS_TARGET_ARCH")
    if sys.platform == "darwin" and arch:
        return ["-DCMAKE_SYSTEM_NAME=Darwin", f"-DCMAKE_SYSTEM_PROCESSOR={arch}", f"-DCMAKE_OSX_ARCHITECTURES={arch}"]
    return []


def build_sdl(config, cmake, ninja):
    prefix = sdl_prefix(config)
    if ((prefix / "include/SDL3/SDL.h").exists() and any(prefix.glob("lib*/libSDL3.a"))
            and read_stamp(prefix) == patch_stamp("sdl3")):
        return prefix
    source = sdl_source(config)
    build = PORT_TOOLS / "build" / f"sdl3-{config['sdl3']['version']}"
    shutil.rmtree(prefix, ignore_errors=True)
    shutil.rmtree(build, ignore_errors=True)
    configure = [cmake, "-S", str(source), "-B", str(build), "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={ninja}",
                 "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_INSTALL_PREFIX={prefix}",
                 "-DCMAKE_POSITION_INDEPENDENT_CODE=ON",
                 "-DSDL_SHARED=OFF", "-DSDL_STATIC=ON", "-DSDL_TESTS=OFF", "-DSDL_EXAMPLES=OFF",
                 "-DSDL_UNIX_CONSOLE_BUILD=ON", *macos_target_flags()]
    subprocess.run(configure, check=True, env=compiler_environment())
    subprocess.run([cmake, "--build", str(build)], check=True)
    subprocess.run([cmake, "--install", str(build)], check=True)
    (prefix / PATCH_STAMP).write_text(patch_stamp("sdl3") + "\n")
    return prefix


def build_host_zlib(config, cmake, ninja):
    prefix = zlib_prefix(config)
    if (prefix / "lib/libz.a").exists() and (prefix / "include/zlib.h").exists():
        return prefix
    source = zlib_source(config)
    build = PORT_TOOLS / "build" / source.name
    shutil.rmtree(build, ignore_errors=True)
    configure = [cmake, "-S", str(source), "-B", str(build), "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={ninja}",
                 "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_POSITION_INDEPENDENT_CODE=ON", *macos_target_flags()]
    subprocess.run(configure, check=True, env=compiler_environment())
    subprocess.run([cmake, "--build", str(build), "--target", "zlibstatic"], check=True)
    (prefix / "lib").mkdir(parents=True, exist_ok=True)
    (prefix / "include").mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source / "zlib.h", prefix / "include/zlib.h")
    shutil.copyfile(build / "zconf.h", prefix / "include/zconf.h")
    archive = build / "libz.a" if (build / "libz.a").exists() else build / "libzlibstatic.a"
    shutil.copyfile(archive, prefix / "lib/libz.a")
    return prefix


def imgui_prefix(config):
    return PORT_TOOLS / f"imgui-{config['imgui']['version']}"


def install_imgui(config):
    prefix = imgui_prefix(config)
    if (prefix / "imgui.cpp").exists():
        return prefix
    imgui = config["imgui"]
    archive = PORT_TOOLS / "downloads" / f"imgui-{imgui['version']}.tar.gz"
    download(imgui["url"], archive, imgui["sha256"])
    PORT_TOOLS.mkdir(parents=True, exist_ok=True)
    extract_archive(archive, PORT_TOOLS)
    if not (prefix / "imgui.cpp").exists():
        sys.exit(f"Dear ImGui archive did not extract to {prefix}")
    return prefix


def dxc_prefix(config):
    return PORT_TOOLS / f"dxc-{config['dxc']['version']}"


def install_dxc(config):
    prefix = dxc_prefix(config)
    if (prefix / "bin" / "dxc").exists():
        return prefix
    dxc = config["dxc"]
    archive = PORT_TOOLS / "downloads" / dxc["url"].rsplit("/", 1)[1]
    download(dxc["url"], archive, dxc["sha256"])
    prefix.mkdir(parents=True, exist_ok=True)
    extract_archive(archive, prefix)
    nested = prefix / "dxc"
    if nested.is_dir():
        for item in nested.iterdir():
            item.replace(prefix / item.name)
        nested.rmdir()
    return prefix


def spirv_cross_prefix(config):
    return PORT_TOOLS / f"spirv-cross-{config['spirv_cross']['version']}"


def build_spirv_cross(config, cmake, ninja):
    prefix = spirv_cross_prefix(config)
    if (prefix / "bin" / "spirv-cross").exists():
        return prefix
    spirv_cross = config["spirv_cross"]
    archive = PORT_TOOLS / "downloads" / f"SPIRV-Cross-{spirv_cross['version']}.tar.gz"
    download(spirv_cross["url"], archive, spirv_cross["sha256"])
    sources = PORT_TOOLS / "src"
    sources.mkdir(parents=True, exist_ok=True)
    extract_archive(archive, sources)
    source = sources / f"SPIRV-Cross-{spirv_cross['version']}"
    build = PORT_TOOLS / "build" / f"spirv-cross-{spirv_cross['version']}"
    configure = [cmake, "-S", str(source), "-B", str(build), "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={ninja}",
                 "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_INSTALL_PREFIX={prefix}",
                 "-DSPIRV_CROSS_SHARED=OFF", "-DSPIRV_CROSS_STATIC=ON", "-DSPIRV_CROSS_CLI=ON",
                 "-DSPIRV_CROSS_ENABLE_TESTS=OFF"]
    subprocess.run(configure, check=True, env=compiler_environment())
    subprocess.run([cmake, "--build", str(build)], check=True)
    subprocess.run([cmake, "--install", str(build)], check=True)
    return prefix


def compiler_environment():
    environment = dict(os.environ)
    if "CC" not in environment and shutil.which("clang"):
        environment["CC"] = "clang"
    if "CXX" not in environment and shutil.which("clang++"):
        environment["CXX"] = "clang++"
    if sys.platform == "darwin":
        # SDL3, FFmpeg and the port all target the oldest macOS the release supports.
        environment.setdefault("MACOSX_DEPLOYMENT_TARGET", load_port_config()["macos_deployment_target"])
    return environment


FFMPEG_OPTIONS = [
    "--enable-static", "--disable-shared", "--disable-programs", "--disable-doc", "--disable-network",
    "--disable-autodetect", "--disable-avdevice", "--disable-avfilter", "--disable-swresample", "--disable-x86asm",
    "--disable-everything",
    "--enable-demuxer=mpegps,mpegvideo,bink,ogg",
    "--enable-decoder=mpeg1video,mpeg2video,bink,binkaudio_rdft,binkaudio_dct,vorbis",
    "--enable-parser=mpegvideo,vorbis",
    "--enable-protocol=file",
]


def ffmpeg_prefix(config):
    return PORT_TOOLS / f"ffmpeg-{config['ffmpeg']['version']}"


def ffmpeg_source(config):
    ffmpeg = config["ffmpeg"]
    archive = PORT_TOOLS / "downloads" / f"ffmpeg-{ffmpeg['version']}.tar.xz"
    download(ffmpeg["url"], archive, ffmpeg["sha256"])
    sources = PORT_TOOLS / "src"
    sources.mkdir(parents=True, exist_ok=True)
    extract_archive(archive, sources)
    return sources / f"ffmpeg-{ffmpeg['version']}"


def make_tool(config):
    if shutil.which("make"):
        return shutil.which("make")
    package = config["make"]
    directory = PORT_TOOLS / f"make-{package['version']}"
    if (directory / "make").exists():
        return str(directory / "make")
    archive = PORT_TOOLS / "downloads" / f"make-{package['version']}.tar.gz"
    download(package["url"], archive, package["sha256"])
    extract_archive(archive, PORT_TOOLS)
    environment = compiler_environment()
    subprocess.run(["sh", "./configure", "--disable-nls", "--disable-dependency-tracking"], cwd=directory, check=True, env=environment)
    subprocess.run(["sh", "./build.sh"], cwd=directory, check=True, env=environment)
    return str(directory / "make")


def build_ffmpeg(config, prefix, build, options, environment=None):
    if (prefix / "lib/libavformat.a").exists():
        return prefix
    make = make_tool(config)
    source = ffmpeg_source(config)
    shutil.rmtree(build, ignore_errors=True)
    build.mkdir(parents=True)
    subprocess.run([str(source / "configure"), f"--prefix={prefix}", *FFMPEG_OPTIONS, *options], cwd=build, check=True,
                   env=environment)
    subprocess.run([make, f"-j{os.cpu_count() or 4}"], cwd=build, check=True, env=environment)
    subprocess.run([make, "install"], cwd=build, check=True, env=environment)
    return prefix


def build_host_ffmpeg(config):
    environment = compiler_environment()
    options = ["--enable-pic", f"--cc={environment.get('CC', 'cc')}", f"--cxx={environment.get('CXX', 'c++')}"]
    arch = environment.get("OB_MACOS_TARGET_ARCH")
    if sys.platform == "darwin" and arch:
        options.extend(["--enable-cross-compile", "--target-os=darwin", f"--arch={arch}",
                        f"--extra-cflags=-arch {arch}", f"--extra-ldflags=-arch {arch}"])
    return build_ffmpeg(config, ffmpeg_prefix(config), PORT_TOOLS / "build" / f"ffmpeg-{config['ffmpeg']['version']}",
                        options, environment)


def lua_prefix(config):
    return PORT_TOOLS / f"lua-{config['lua']['version']}"


def install_lua(config):
    prefix = lua_prefix(config)
    if (prefix / "src/lua.h").exists():
        return prefix
    lua = config["lua"]
    archive = PORT_TOOLS / "downloads" / f"lua-{lua['version']}.tar.gz"
    download(lua["url"], archive, lua["sha256"])
    PORT_TOOLS.mkdir(parents=True, exist_ok=True)
    extract_archive(archive, PORT_TOOLS)
    if not (prefix / "src/lua.h").exists():
        sys.exit(f"Lua archive did not extract to {prefix}")
    return prefix


def astcenc_prefix(config):
    return PORT_TOOLS / f"astc-encoder-{config['astcenc']['version']}"


def install_astcenc(config):
    """ARM's ASTC encoder, compiled into the port (port/CMakeLists.txt) to convert textures for phone GPUs."""
    prefix = astcenc_prefix(config)
    if (prefix / "Source/astcenc.h").exists():
        return prefix
    astcenc = config["astcenc"]
    archive = PORT_TOOLS / "downloads" / f"astc-encoder-{astcenc['version']}.tar.gz"
    download(astcenc["url"], archive, astcenc["sha256"])
    PORT_TOOLS.mkdir(parents=True, exist_ok=True)
    extract_archive(archive, PORT_TOOLS)
    if not (prefix / "Source/astcenc.h").exists():
        sys.exit(f"astc-encoder archive did not extract to {prefix}")
    return prefix


WINDOWS_TARGET = "x86_64-windows-gnu"
WINDOWS_WRAPPERS = {
    "cc": ["cc", "-target", WINDOWS_TARGET],
    "c++": ["c++", "-target", WINDOWS_TARGET],
    "ar": ["ar"],
    "ranlib": ["ranlib"],
    "rc": ["rc"],
}


def windows_root(config):
    return PORT_TOOLS / f"windows-zig-{config['zig']['version']}"


def windows_prefix(config):
    return windows_root(config) / "prefix"


def windows_toolchain(config):
    return windows_root(config) / "toolchain.cmake"


def install_zig(config):
    zig = config["zig"]
    name = zig["url"].rsplit("/", 1)[1]
    directory = PORT_TOOLS / name.removesuffix(".tar.xz")
    if (directory / "zig").exists():
        return directory / "zig"
    archive = PORT_TOOLS / "downloads" / name
    download(zig["url"], archive, zig["sha256"])
    extract_archive(archive, PORT_TOOLS)
    if not (directory / "zig").exists():
        sys.exit(f"zig archive did not extract to {directory}")
    return directory / "zig"


def write_windows_toolchain(config, zig):
    tools = windows_root(config) / "bin"
    tools.mkdir(parents=True, exist_ok=True)
    for name, arguments in WINDOWS_WRAPPERS.items():
        wrapper = tools / name
        wrapper.write_text(f'#!/bin/sh\nexec "{zig}" {" ".join(arguments)} "$@"\n')
        wrapper.chmod(0o755)
    prefix = windows_prefix(config)
    lines = [
        "set(CMAKE_SYSTEM_NAME Windows)",
        "set(CMAKE_SYSTEM_PROCESSOR x86_64)",
        f'set(CMAKE_C_COMPILER "{tools / "cc"}")',
        f'set(CMAKE_CXX_COMPILER "{tools / "c++"}")',
        f'set(CMAKE_AR "{tools / "ar"}")',
        f'set(CMAKE_RANLIB "{tools / "ranlib"}")',
        f'set(CMAKE_RC_COMPILER "{tools / "rc"}")',
        f'set(CMAKE_FIND_ROOT_PATH "{prefix}")',
        "set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)",
        "set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)",
        "set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)",
        "set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE ONLY)",
    ]
    windows_toolchain(config).write_text("\n".join(lines) + "\n")
    return windows_toolchain(config)


def build_windows_sdl(config, cmake, ninja, toolchain):
    prefix = windows_prefix(config)
    # The prefix also holds zlib and FFmpeg, so SDL's stamp has its own name.
    stamp = prefix / f"sdl3{PATCH_STAMP}"
    if (prefix / "include/SDL3/SDL.h").exists() and stamp.exists() and stamp.read_text().strip() == patch_stamp("sdl3"):
        return prefix
    source = sdl_source(config)
    build = windows_root(config) / "build" / f"sdl3-{config['sdl3']['version']}"
    shutil.rmtree(build, ignore_errors=True)
    configure = [cmake, "-S", str(source), "-B", str(build), "-G", "Ninja",
                 f"-DCMAKE_MAKE_PROGRAM={ninja}", f"-DCMAKE_TOOLCHAIN_FILE={toolchain}",
                 "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_INSTALL_PREFIX={prefix}",
                 "-DSDL_SHARED=OFF", "-DSDL_STATIC=ON", "-DSDL_TESTS=OFF", "-DSDL_EXAMPLES=OFF"]
    subprocess.run(configure, check=True)
    subprocess.run([cmake, "--build", str(build)], check=True)
    subprocess.run([cmake, "--install", str(build)], check=True)
    stamp.write_text(patch_stamp("sdl3") + "\n")
    return prefix


def build_windows_zlib(config, cmake, ninja, toolchain):
    prefix = windows_prefix(config)
    if (prefix / "lib/libz.a").exists():
        return prefix
    source = zlib_source(config)
    build = windows_root(config) / "build" / source.name
    configure = [cmake, "-S", str(source), "-B", str(build), "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={ninja}",
                 f"-DCMAKE_TOOLCHAIN_FILE={toolchain}", "-DCMAKE_BUILD_TYPE=Release"]
    subprocess.run(configure, check=True)
    subprocess.run([cmake, "--build", str(build), "--target", "zlibstatic"], check=True)
    (prefix / "lib").mkdir(parents=True, exist_ok=True)
    (prefix / "include").mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source / "zlib.h", prefix / "include/zlib.h")
    shutil.copyfile(build / "zconf.h", prefix / "include/zconf.h")
    shutil.copyfile(build / "libzlibstatic.a", prefix / "lib/libz.a")
    return prefix


def build_windows_ffmpeg(config):
    tools = windows_root(config) / "bin"
    options = ["--enable-cross-compile", "--target-os=mingw32", "--arch=x86_64",
               f"--host-cc={compiler_environment().get('CC', 'cc')}", f"--cc={tools / 'cc'}",
               f"--cxx={tools / 'c++'}", f"--ar={tools / 'ar'}", f"--ranlib={tools / 'ranlib'}"]
    return build_ffmpeg(config, windows_prefix(config),
                        windows_root(config) / "build" / f"ffmpeg-{config['ffmpeg']['version']}", options)


def setup_windows(config):
    if not sys.platform.startswith("linux"):
        sys.exit("the Windows build is cross-compiled from x86-64 Linux with zig")
    cmake, ninja = build_tools(config)
    zig = install_zig(config)
    toolchain = write_windows_toolchain(config, zig)
    build_windows_sdl(config, cmake, ninja, toolchain)
    build_windows_zlib(config, cmake, ninja, toolchain)
    prefix = build_windows_ffmpeg(config)
    imgui = install_imgui(config)
    lua = install_lua(config)
    astcenc = install_astcenc(config)
    print(f"zig:       {zig}")
    print(f"toolchain: {toolchain}")
    print(f"prefix:    {prefix} (SDL3, zlib and FFmpeg, static)")
    print(f"imgui:     {imgui}")
    print(f"lua:       {lua}")
    print(f"astcenc:   {astcenc}")


def emsdk_root(config):
    return PORT_TOOLS / f"emsdk-{config['emsdk']['version']}"


def install_emsdk(config):
    root = emsdk_root(config)
    version = config["emsdk"]["version"]
    if (root / "upstream/emscripten/emcc").exists() and (root / ".emscripten").exists():
        return root
    if not (root / "emsdk").exists():
        subprocess.run(["git", "clone", "--depth", "1", "--branch", version, config["emsdk"]["url"], str(root)], check=True)
    subprocess.run([str(root / "emsdk"), "install", version], check=True)
    subprocess.run([str(root / "emsdk"), "activate", version], check=True)
    return root


def emscripten_toolchain(config):
    return emsdk_root(config) / "upstream/emscripten/cmake/Modules/Platform/Emscripten.cmake"


def emscripten_environment(config):
    environment = dict(os.environ)
    root = emsdk_root(config)
    environment["EM_CONFIG"] = str(root / ".emscripten")
    environment["PATH"] = os.pathsep.join([str(root / "upstream/emscripten"), str(root / "upstream/bin"), environment["PATH"]])
    return environment


WEB_PERSISTENT_PATH = "/libsdl"


def web_root(config):
    return PORT_TOOLS / f"web-emsdk-{config['emsdk']['version']}"


def web_prefix(config):
    return web_root(config) / "prefix"


def web_sdl_source(config):
    return dependency_source(config, "sdl3_web", f"SDL-{config['sdl3_web']['version']}")


def build_web_sdl(config, cmake, ninja):
    prefix = web_prefix(config)
    stamp = prefix / f"sdl3{PATCH_STAMP}"
    version = config["sdl3_web"]["version"]
    expected = f"{version} {WEB_PERSISTENT_PATH} {patch_stamp('sdl3_web')}"
    if (prefix / "include/SDL3/SDL.h").exists() and stamp.exists() and stamp.read_text().strip() == expected:
        return prefix
    source = web_sdl_source(config)
    build = web_root(config) / "build" / "sdl3"
    shutil.rmtree(build, ignore_errors=True)
    configure = [cmake, "-S", str(source), "-B", str(build), "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={ninja}",
                 f"-DCMAKE_TOOLCHAIN_FILE={emscripten_toolchain(config)}",
                 "-DCMAKE_BUILD_TYPE=Release", f"-DCMAKE_INSTALL_PREFIX={prefix}",
                 "-DSDL_SHARED=OFF", "-DSDL_STATIC=ON", "-DSDL_TESTS=OFF", "-DSDL_EXAMPLES=OFF",
                 "-DSDL_GPU=ON", "-DSDL_WEBGPU=ON", "-DSDL_PTHREADS=OFF",
                 f"-DSDL_EMSCRIPTEN_PERSISTENT_PATH={WEB_PERSISTENT_PATH}"]
    subprocess.run(configure, check=True, env=emscripten_environment(config))
    subprocess.run([cmake, "--build", str(build)], check=True, env=emscripten_environment(config))
    subprocess.run([cmake, "--install", str(build)], check=True, env=emscripten_environment(config))
    stamp.write_text(expected + "\n")
    return prefix


def build_web_zlib(config, cmake, ninja):
    prefix = web_prefix(config)
    if (prefix / "lib/libz.a").exists():
        return prefix
    source = zlib_source(config)
    build = web_root(config) / "build" / source.name
    configure = [cmake, "-S", str(source), "-B", str(build), "-G", "Ninja", f"-DCMAKE_MAKE_PROGRAM={ninja}",
                 f"-DCMAKE_TOOLCHAIN_FILE={emscripten_toolchain(config)}", "-DCMAKE_BUILD_TYPE=Release"]
    subprocess.run(configure, check=True, env=emscripten_environment(config))
    subprocess.run([cmake, "--build", str(build), "--target", "zlibstatic"], check=True, env=emscripten_environment(config))
    (prefix / "lib").mkdir(parents=True, exist_ok=True)
    (prefix / "include").mkdir(parents=True, exist_ok=True)
    shutil.copyfile(source / "zlib.h", prefix / "include/zlib.h")
    shutil.copyfile(build / "zconf.h", prefix / "include/zconf.h")
    archive = build / "libz.a" if (build / "libz.a").exists() else build / "libzlibstatic.a"
    shutil.copyfile(archive, prefix / "lib/libz.a")
    return prefix


DAWN_ALLOCATORS = {
    "_Znwm": "obm_dawn_new",
    "_Znam": "obm_dawn_new",
    "_ZnwmSt11align_val_t": "obm_dawn_new_aligned",
    "_ZnamSt11align_val_t": "obm_dawn_new_aligned",
    "_ZdlPv": "obm_dawn_delete",
    "_ZdaPv": "obm_dawn_delete",
    "_ZdlPvm": "obm_dawn_delete2",
    "_ZdaPvm": "obm_dawn_delete2",
    "_ZdlPvSt11align_val_t": "obm_dawn_delete2",
    "_ZdaPvSt11align_val_t": "obm_dawn_delete2",
    "_ZdlPvmSt11align_val_t": "obm_dawn_delete3",
    "_ZdaPvmSt11align_val_t": "obm_dawn_delete3",
}


def web_dawn_source(config):
    return emsdk_root(config) / "upstream/emscripten/cache/ports/emdawnwebgpu/emdawnwebgpu_pkg/webgpu/src/webgpu.cpp"


def build_web_dawn(config):
    from script_level_objects import wasm_imported_names, wasm_rename_function_imports
    prefix = web_prefix(config)
    library = prefix / "lib/libobm_dawn.a"
    stamp = prefix / "obm_dawn.stamp"
    expected = f"{config['emsdk']['version']} {hashlib.sha256(repr(sorted(DAWN_ALLOCATORS.items())).encode()).hexdigest()}"
    if library.exists() and stamp.exists() and stamp.read_text().strip() == expected:
        return library
    environment = emscripten_environment(config)
    build = web_root(config) / "build" / "dawn"
    build.mkdir(parents=True, exist_ok=True)
    probe = build / "probe.cpp"
    probe.write_text("#include <webgpu/webgpu.h>\n")
    subprocess.run(["em++", "--use-port=emdawnwebgpu", "-c", str(probe), "-o", str(build / "probe.o")], check=True, env=environment)
    compiled = build / "webgpu.o"
    subprocess.run(["em++", "--use-port=emdawnwebgpu", "-std=c++20", "-fno-exceptions", "-O2", "-DNDEBUG", "-g",
                    "-c", str(web_dawn_source(config)), "-o", str(compiled)], check=True, env=environment)
    renamed = wasm_rename_function_imports(compiled.read_bytes(), DAWN_ALLOCATORS)
    left = [name for name in wasm_imported_names(renamed).values() if name.startswith(("_Znw", "_Zna", "_Zdl", "_Zda"))]
    if left:
        sys.exit(f"Dawn calls operator new or delete forms with no malloc version: {', '.join(left)}")
    (build / "webgpu-malloc.o").write_bytes(renamed)
    library.parent.mkdir(parents=True, exist_ok=True)
    library.unlink(missing_ok=True)
    subprocess.run(["emar", "rcs", str(library), str(build / "webgpu-malloc.o")], check=True, env=environment)
    stamp.write_text(expected + "\n")
    return library


def build_web_ffmpeg(config):
    root = emsdk_root(config) / "upstream/emscripten"
    # FFmpeg builds a few helpers for the build machine. Resolve that compiler before
    # the emsdk goes first on PATH: its clang targets only WebAssembly.
    host_cc = compiler_environment().get("CC", "cc")
    host_cc = shutil.which(host_cc) or host_cc
    options = ["--enable-cross-compile", "--target-os=none", "--arch=x86_32", "--disable-asm", "--disable-inline-asm",
               "--disable-pthreads", "--disable-runtime-cpudetect",
               f"--host-cc={host_cc}", f"--cc={root / 'emcc'}", f"--cxx={root / 'em++'}", f"--ar={root / 'emar'}",
               f"--ranlib={root / 'emranlib'}", f"--nm={emsdk_root(config) / 'upstream/bin/llvm-nm'}"]
    return build_ffmpeg(config, web_prefix(config), web_root(config) / "build" / f"ffmpeg-{config['ffmpeg']['version']}",
                        options, emscripten_environment(config))


def naga_prefix(config):
    return PORT_TOOLS / f"naga-{config['naga']['version']}"


def rust_root(config):
    return PORT_TOOLS / f"rust-{config['naga']['rust']}"


def install_naga(config):
    prefix = naga_prefix(config)
    if (prefix / "bin/naga").exists():
        return prefix
    rust = rust_root(config)
    environment = dict(os.environ)
    environment["RUSTUP_HOME"] = str(rust / "rustup")
    environment["CARGO_HOME"] = str(rust / "cargo")
    cargo = rust / "cargo/bin/cargo"
    if not cargo.exists():
        installer = PORT_TOOLS / "downloads" / "rustup-init.sh"
        installer.parent.mkdir(parents=True, exist_ok=True)
        request = urllib.request.Request("https://sh.rustup.rs", headers={"User-Agent": "OpenBloodMoney"})
        with urllib.request.urlopen(request, timeout=120) as source, installer.open("wb") as target:
            shutil.copyfileobj(source, target)
        subprocess.run(["sh", str(installer), "-y", "--no-modify-path", "--profile", "minimal",
                        "--default-toolchain", config["naga"]["rust"]], check=True, env=environment)
    subprocess.run([str(cargo), "install", "naga-cli", "--version", config["naga"]["version"], "--locked",
                    "--root", str(prefix)], check=True, env=environment)
    return prefix


def web_imgui_prefix(config):
    return web_root(config) / f"imgui-{config['imgui']['version']}"


def install_web_imgui(config):
    prefix = web_imgui_prefix(config)
    stamp = patch_stamp("imgui")
    if (prefix / "imgui.cpp").exists() and read_stamp(prefix) == stamp:
        return prefix
    if prefix.is_symlink():
        sys.exit(f"{prefix} is a symbolic link; the web build patches its own copy")
    shutil.rmtree(prefix, ignore_errors=True)
    imgui = config["imgui"]
    archive = PORT_TOOLS / "downloads" / f"imgui-{imgui['version']}.tar.gz"
    download(imgui["url"], archive, imgui["sha256"])
    web_root(config).mkdir(parents=True, exist_ok=True)
    extract_archive(archive, web_root(config))
    for patch in patch_files("imgui"):
        subprocess.run(["patch", "-p1", "--batch", "--forward", "-i", str(patch)], cwd=prefix, check=True)
    (prefix / PATCH_STAMP).write_text(stamp + "\n")
    return prefix


def setup_web(config):
    cmake, ninja = build_tools(config)
    emsdk = install_emsdk(config)
    build_web_sdl(config, cmake, ninja)
    build_web_dawn(config)
    build_web_zlib(config, cmake, ninja)
    zlib_source(config)
    prefix = build_web_ffmpeg(config)
    imgui = install_web_imgui(config)
    lua = install_lua(config)
    astcenc = install_astcenc(config)
    naga = install_naga(config)
    # dxc compiles the HLSL that naga turns into WGSL (build_shaders.py --check --wgsl).
    dxc = install_dxc(config) if sys.platform.startswith("linux") else None
    print(f"emsdk:   {emsdk}")
    print(f"prefix:  {prefix} (SDL3 with WebGPU, zlib and FFmpeg, static)")
    print(f"imgui:   {imgui}")
    print(f"lua:     {lua}")
    print(f"astcenc: {astcenc}")
    print(f"naga:    {naga / 'bin/naga'}")
    if dxc:
        print(f"dxc:     {dxc / 'bin' / 'dxc'}")


def main():
    parser = argparse.ArgumentParser(description="Install the port's build tools, pinned SDL3, a static FFmpeg for the movies, Dear ImGui, Lua, astcenc, DXC and SPIRV-Cross under tools/third_party/port/")
    parser.add_argument("--target", choices=("host", "windows", "web"), default="host",
                        help="windows: zig, a CMake toolchain and static SDL3, zlib and FFmpeg for x86_64-windows-gnu; "
                             "web: Emscripten, SDL3 with its WebGPU backend, zlib, FFmpeg and naga for WGSL")
    arguments = parser.parse_args()
    config = load_port_config()
    if arguments.target == "windows":
        setup_windows(config)
        return
    if arguments.target == "web":
        setup_web(config)
        return
    cmake, ninja = build_tools(config)
    prefix = build_sdl(config, cmake, ninja)
    zlib = build_host_zlib(config, cmake, ninja)
    ffmpeg = build_host_ffmpeg(config)
    imgui = install_imgui(config)
    lua = install_lua(config)
    astcenc = install_astcenc(config)
    dxc = install_dxc(config) if sys.platform.startswith("linux") else None
    spirv_cross = build_spirv_cross(config, cmake, ninja)
    print(f"cmake: {cmake}")
    print(f"ninja: {ninja}")
    print(f"SDL3:  {prefix} (static)")
    print(f"zlib:  {zlib} (static)")
    print(f"FFmpeg: {ffmpeg} (static)")
    print(f"imgui: {imgui}")
    print(f"lua:   {lua}")
    print(f"astcenc: {astcenc}")
    if dxc:
        print(f"dxc:   {dxc / 'bin' / 'dxc'}")
    print(f"spirv-cross: {spirv_cross / 'bin' / 'spirv-cross'}")


if __name__ == "__main__":
    main()
