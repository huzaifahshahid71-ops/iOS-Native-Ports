#!/usr/bin/env python3
"""Build the two iOS static libraries (libps2runtime.a and libps2game.a) with the
Swift toolchain's clang, using the same flags the app's build_ios.py uses.

This exists because build_ios.py links against prebuilt libs but shipped nothing that
builds them. It works straight from the sources, so no CMake toolchain file is needed
(a missing one used to stop the build dead).
"""
import os
import shutil
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
RECOMP = Path(os.environ.get("REBLOOM_ROOT", r"C:\recomp\rebloom04-freezefix"))
SDK = Path(os.environ.get("IOS_SDK", r"C:\Users\Donte\OpenFruit-iOS-SDK-27.3\Xcode-beta.app\Contents\Developer\Platforms\iPhoneOS.platform\Developer\SDKs\iPhoneOS.sdk"))
LLVM = Path(os.environ.get("IOS_LLVM", r"C:\Users\Donte\AppData\Local\Programs\Swift\Toolchains\6.4.1+Asserts\usr"))
OUT = Path(os.environ.get("IOS_RUNTIME", str(Path(os.environ["TEMP"]) / "opencode" / "ios-runtime")))
WORK = OUT / "objs"

CLANGXX = LLVM / "bin" / "clang++.exe"
AR = LLVM / "bin" / "llvm-ar.exe"
DEPLOY = "16.4"
TARGET = f"arm64-apple-ios{DEPLOY}"

BASE = [
    "-target", TARGET,
    "-isysroot", str(SDK),
    f"-miphoneos-version-min={DEPLOY.split('.')[0]}",
    "-ffp-contract=off", "-O3", "-DNDEBUG", "-std=gnu++20",
    "-D_GNU_SOURCE", "-DPS2_GPU",
    "-Wall", "-Wextra", "-Wno-unused-parameter",
    "-I", str(RECOMP / "runtime" / "include"),
    "-I", str(RECOMP / "runtime" / "src"),
    "-I", str(RECOMP / "recomp"),
    "-I", str(RECOMP / "generated" / "sakura5"),
    "-I", str(RECOMP / "host"),
    "-I", str(RECOMP / "third_party" / "wgpu-native-ios-aarch64" / "include"),
]

# The runtime library: everything under runtime/ plus the recompiler tables. The dev-only
# command-line tools live in recomp/ too but are not part of a game build. main.cpp,
# vurecomp.cpp and vujit_dump.cpp are the eerecomp/vurecomp tool entry points: building
# any of them into the archive puts a second _main on the link line that can satisfy the
# entry symbol before SDL's main hook, which made the shipped iOS app print "usage:
# eerecomp" and exit (the 0.4 force-close). Keep them out.
SKIP = {"main.cpp", "vurecomp.cpp", "vujit_dump.cpp", "port.cpp"}

# CMake generates these into the build folder (WGSL shader blobs and the live-translation
# headers); the app links symbols from them, so they must go into the library too.
GENERATED = ["gs_wgsl.cpp", "blit_wgsl.cpp", "hw_wgsl.cpp", "hw_sync_wgsl.cpp", "cache_wgsl.cpp",
             "live_hdr_cpu.cpp", "live_hdr_fpu.cpp", "live_hdr_vu.cpp", "live_hdr_vu_ops.cpp",
             "live_hdr_memory.cpp", "live_hdr_mmi.cpp", "live_hdr_generated.cpp",
             "live_hdr_ee_live_abi.cpp"]


def runtime_sources():
    srcs = sorted((RECOMP / "runtime" / "src").rglob("*.cpp"))
    srcs += sorted(p for p in (RECOMP / "recomp").glob("*.cpp") if p.name not in SKIP)
    for name in GENERATED:
        p = OUT / name
        if not p.exists():
            raise SystemExit(f"missing generated source: {p}\n"
                             f"it is produced by the CMake build; copy it next to IOS_RUNTIME or rebuild there")
        srcs.append(p)
    return srcs


def game_sources():
    return sorted((RECOMP / "generated" / "sakura5").glob("*.cpp"))


def obj_for(src: Path) -> Path:
    """A stable object path for a source, whether it lives in the recomp tree or the build folder."""
    try:
        rel = src.relative_to(RECOMP)
    except ValueError:
        rel = Path("generated") / src.name
    return WORK / "runtime" / (str(rel).replace("\\", "_").replace("/", "_") + ".o")


def compile_one(src: Path) -> tuple[Path, str | None]:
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
            print(f"  --- {src.relative_to(RECOMP)} ---\n{err}", flush=True)
        return 1
    out = OUT / libname
    if out.exists():
        out.unlink()
    # llvm-ar over a response file keeps the command line short for 200+ objects.
    rsp = WORK / (libname + ".rsp")
    rsp.write_text("\n".join(str(o) for o in objs), encoding="utf-8")
    p = subprocess.run([str(AR), "rcs", str(out), f"@{rsp}"], capture_output=True, text=True)
    if p.returncode:
        print("  ar failed:", p.stderr[-800:], flush=True)
        return 1
    print(f"  {out} ({out.stat().st_size:,} bytes)", flush=True)
    return 0


def main() -> int:
    for p in (SDK, CLANGXX, AR):
        if not p.exists():
            raise SystemExit(f"missing: {p}")
    WORK.mkdir(parents=True, exist_ok=True)
    OUT.mkdir(parents=True, exist_ok=True)
    if build(runtime_sources(), "libps2runtime.a"):
        return 1
    if build(game_sources(), "libps2game.a"):
        return 1
    print("both libraries built")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
