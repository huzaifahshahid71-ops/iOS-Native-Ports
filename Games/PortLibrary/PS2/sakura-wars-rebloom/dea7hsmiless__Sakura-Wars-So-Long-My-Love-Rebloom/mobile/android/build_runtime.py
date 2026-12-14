#!/usr/bin/env python3
"""Build the two Android arm64 static libraries (libps2runtime.a, libps2game.a).

The Android app links against prebuilt libraries but nothing in the repository built them: they
used to live in a temp folder and were not reproducible after it was cleared. This works straight
from the sources with the NDK's clang, the same way mobile/ios/build_runtime.py does for iOS.

    python mobile/android/build_runtime.py

Output goes to %TEMP%\\opencode\\android-runtime-arm64, which is where app/build.gradle looks.
"""
import os
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
RECOMP = Path(os.environ.get("REBLOOM_ROOT", r"C:\recomp\ps2-native-recomp"))
SDK = Path(os.environ.get("ANDROID_SDK", r"C:\Android\Sdk"))

ABI = os.environ.get("REBLOOM_ABI", "arm64-v8a")
API = "28"          # minSdk 28 in app/build.gradle
TARGETS = {"arm64-v8a": "aarch64-linux-android", "x86_64": "x86_64-linux-android"}
if ABI not in TARGETS:
    raise SystemExit(f"unsupported ABI {ABI!r}; expected one of {sorted(TARGETS)}")
TARGET = TARGETS[ABI] + API

# The output folder must follow the ABI, or the emulator build would overwrite the arm64 libraries
# that app/build.gradle reads for the real package.
DEFAULT_OUT = Path(os.environ["TEMP"]) / "opencode" / (
    "android-runtime-x86_64" if ABI == "x86_64" else "android-runtime-arm64")
OUT = Path(os.environ.get("ANDROID_RUNTIME", str(DEFAULT_OUT)))
WORK = OUT / "objs"


def find_ndk() -> Path:
    """The NDK the build actually uses, read from the app's own configuration."""
    preferred = "30.0.16248370"
    candidate = SDK / "ndk" / preferred
    if (candidate / "toolchains").is_dir():
        return candidate
    ndks = sorted(p for p in (SDK / "ndk").iterdir() if (p / "toolchains").is_dir())
    if not ndks:
        raise SystemExit(f"no NDK under {SDK / 'ndk'}")
    return ndks[-1]


NDK = find_ndk()
TOOLCHAIN = NDK / "toolchains" / "llvm" / "prebuilt" / "windows-x86_64"
CLANGXX = TOOLCHAIN / "bin" / "clang++.exe"
AR = TOOLCHAIN / "bin" / "llvm-ar.exe"

# The NDK's own sysroot; clang needs it explicitly when driven directly rather than through CMake.
SYSROOT = TOOLCHAIN / "sysroot"

# Baked-in sources that CMake generates during a normal build (WGSL shader blobs and the live
# translation headers). They contain no architecture-specific code, so the copies from a desktop
# build are correct here; the app links symbols from them.
GENERATED_DIR = RECOMP / "build" / "noavx2"
GENERATED = [
    "gs_wgsl.cpp", "blit_wgsl.cpp", "hw_wgsl.cpp", "hw_sync_wgsl.cpp", "cache_wgsl.cpp",
    "live_hdr_cpu.cpp", "live_hdr_fpu.cpp", "live_hdr_vu.cpp", "live_hdr_vu_ops.cpp",
    "live_hdr_memory.cpp", "live_hdr_mmi.cpp", "live_hdr_generated.cpp",
    "live_hdr_ee_live_abi.cpp",
]

# recomp/main.cpp, vurecomp.cpp and vujit_dump.cpp are the dev tools' own entry
# points; building any into the archive adds a second _main that can hijack the
# link entry symbol (the iOS 0.4 force-close was exactly this). Keep them out.
SKIP = {"main.cpp", "vurecomp.cpp", "vujit_dump.cpp", "port.cpp"}

BASE = [
    "-target", TARGET,
    f"--sysroot={SYSROOT}",
    "-ffp-contract=off", "-O3", "-DNDEBUG", "-std=gnu++20",
    "-D_GNU_SOURCE", "-DPS2_GPU", "-D__ANDROID__",
    "-fPIC",
    # The runtime uses try/catch (ps2/os.hpp), so exceptions must stay enabled.
    "-Wall", "-Wextra", "-Wno-unused-parameter", "-Wno-unknown-pragmas",
    "-I", str(RECOMP / "runtime" / "include"),
    "-I", str(RECOMP / "runtime" / "src"),
    "-I", str(RECOMP / "recomp"),
    "-I", str(RECOMP / "generated" / "sakura5"),
    "-I", str(RECOMP / "host"),
    "-I", str(RECOMP / "third_party" / ("wgpu-native-android-x86_64" if ABI == "x86_64" else "wgpu-native-android-aarch64") / "include"),
]


def runtime_sources():
    srcs = sorted((RECOMP / "runtime" / "src").rglob("*.cpp"))
    srcs += sorted(p for p in (RECOMP / "recomp").glob("*.cpp") if p.name not in SKIP)
    for name in GENERATED:
        p = GENERATED_DIR / name
        if not p.exists():
            raise SystemExit(f"missing generated source: {p}\n"
                             f"rebuild the desktop runtime once so CMake writes these")
        srcs.append(p)
    return srcs


def game_sources():
    return sorted((RECOMP / "generated" / "sakura5").glob("*.cpp"))


def obj_for(src: Path) -> Path:
    try:
        rel = src.relative_to(RECOMP)
    except ValueError:
        rel = Path("generated") / src.name
    return WORK / "runtime" / (str(rel).replace("\\", "_").replace("/", "_") + ".o")


def compile_one(src: Path):
    obj = obj_for(src)
    obj.parent.mkdir(parents=True, exist_ok=True)
    cmd = [str(CLANGXX), *BASE, "-c", str(src), "-o", str(obj)]
    p = subprocess.run(cmd, capture_output=True, text=True)
    if p.returncode:
        return src, p.stderr[-1500:]
    return src, None


def build(sources, libname: str) -> int:
    print(f"=== {libname}: {len(sources)} sources ===", flush=True)
    objs, failures = [], []
    with ThreadPoolExecutor(max_workers=max(4, (os.cpu_count() or 4))) as pool:
        for i, (src, err) in enumerate(pool.map(compile_one, sources), 1):
            if err:
                failures.append((src, err))
            else:
                objs.append(obj_for(src))
            if i % 40 == 0:
                print(f"  compiled {i}/{len(sources)}, failed {len(failures)}", flush=True)
    if failures:
        print(f"  {len(failures)} file(s) failed:", flush=True)
        for src, err in failures[:3]:
            print(f"  --- {src.name} ---\n{err}", flush=True)
        return 1
    out = OUT / libname
    if out.exists():
        out.unlink()
    rsp = WORK / (libname + ".rsp")
    rsp.write_text("\n".join(str(o) for o in objs), encoding="utf-8")
    p = subprocess.run([str(AR), "rcs", str(out), f"@{rsp}"], capture_output=True, text=True)
    if p.returncode:
        print("  ar failed:", p.stderr[-800:], flush=True)
        return 1
    print(f"  {out} ({out.stat().st_size:,} bytes)", flush=True)
    return 0


def main() -> int:
    for p in (CLANGXX, AR, SYSROOT):
        if not p.exists():
            raise SystemExit(f"missing: {p}")
    WORK.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    print(f"ndk:    {NDK.name}")
    print(f"target: {TARGET}")
    print(f"out:    {OUT}")
    # The app's assets folder needs the derived subtitle atlas and gentle shader. Both are
    # gitignored, so a fresh clone gets them staged here from a release package or an
    # explicit REBLOOM_SUBTITLE_ATLAS / REBLOOM_SUBTITLE_SHADER. Check both, independently:
    # staging only one leaves the other missing from the APK.
    arena = ROOT / "mobile" / "android" / "app" / "src" / "main" / "assets"
    have_atlas = (arena / "subtitles" / "font").is_dir() and any((arena / "subtitles" / "font").glob("*.dds"))
    have_shader = (arena / "blit-subtitles-gentle.wgsl").is_file()
    if not (have_atlas and have_shader):
        import sys as _sys
        _sys.path.insert(0, str(ROOT / "mobile"))
        from stage_assets import stage_all
        atlas, shader = stage_all(arena, ROOT)
        print(f"staged atlas:  {atlas}")
        print(f"staged shader: {shader}")
    if build(runtime_sources(), "libps2runtime.a"):
        return 1
    if build(game_sources(), "libps2game.a"):
        return 1
    print("both libraries built")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
