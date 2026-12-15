"""Build God of War (SCUS-97399) native ARM64 iOS IPA on Windows."""
import argparse
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import plistlib
import shutil
import subprocess
import sys
import zipfile

GOW_ROOT = Path(r"C:\GOW")
IOS_DIR = GOW_ROOT / "ios"
RT_ROOT = GOW_ROOT / "references" / "GOW-Optimized" / "engine" / "runtime" / "PS2Recomp"
VU1_GEN_DIR = Path(r"C:\gow-build-clang\ps2xRuntime\vu1_generado")
VU1N_GEN_DIR = Path(r"C:\gow-build-clang\ps2xRuntime\vu1n_generado")

RUNTIME_EXCLUDED = {
    "ps2_android_runtime.cpp",
    "ps2_vita_runtime.cpp",
    "ps2_debug_panel.cpp",
    "ps2_audio_device.cpp",
    "ps2_pad.cpp",
    "ps2_pad_rumble_win.cpp",
    "gs_gl.cpp",
    "gs_host_present.cpp",
    "gs_threaded_backend.cpp",
    "gow_integracion.cpp",
    "gow_trucos.cpp",
    "gow_iconos.cpp",
    "gow_fijar.cpp",
}


def needs_rebuild(source: Path, obj: Path, header_mtime: float = 0.0) -> bool:
    if not obj.exists():
        return True
    obj_mtime = obj.stat().st_mtime
    return source.stat().st_mtime > obj_mtime or header_mtime > obj_mtime


def archive_objects(llvm_ar: Path, archive_path: Path, objects: list[Path], out_dir: Path) -> None:
    if archive_path.exists():
        archive_path.unlink()
    rsp = out_dir / (archive_path.stem + ".rsp")
    rsp.write_text("\n".join(str(o).replace("\\", "/") for o in objects), encoding="utf-8")
    subprocess.run([str(llvm_ar), "rcs", str(archive_path), "@" + str(rsp)], check=True)


def generate_unity_sources(runner_dir: Path, unity_dir: Path, batch_size: int = 32, huge_bytes: int = 250_000) -> list[Path]:
    unity_dir.mkdir(parents=True, exist_ok=True)
    all_sources = sorted(p for p in runner_dir.glob("*.cpp") if p.name != "main.cpp")
    if not (runner_dir / "register_functions.cpp").exists():
        raise FileNotFoundError(f"Missing {runner_dir / 'register_functions.cpp'}")

    individual: list[Path] = []
    batchable: list[Path] = []
    for src in all_sources:
        if src.name in ("register_functions.cpp", "gow_overrides.cpp") or src.stat().st_size > huge_bytes:
            individual.append(src)
        else:
            batchable.append(src)

    unity_files: list[Path] = []
    for idx in range(0, len(batchable), batch_size):
        chunk = batchable[idx : idx + batch_size]
        unity_path = unity_dir / f"ee_unity_{idx // batch_size:04d}.cpp"
        content = "".join(f'#include "{str(p).replace(chr(92), "/")}"\n' for p in chunk)
        if not unity_path.exists() or unity_path.read_text(encoding="utf-8") != content:
            unity_path.write_text(content, encoding="utf-8")
        unity_files.append(unity_path)

    expected = {p.name for p in unity_files}
    for old in unity_dir.glob("ee_unity_*.cpp"):
        if old.name not in expected:
            old.unlink()

    return individual + unity_files


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--sdk", type=Path, default=Path(r"C:\NXNative\NXNativeWindows\win\sdk\out\iPhoneOS.sdk"))
    parser.add_argument("--llvm-bin", type=Path, default=Path(r"C:\Program Files\LLVM\bin"))
    parser.add_argument("--metal-bin", type=Path, default=Path(r"C:\Program Files\Metal Developer Tools\bin"))
    parser.add_argument("--bundle-id", default="com.gow.native.ios")
    parser.add_argument("--jobs", type=int, default=os.cpu_count() or 8)
    parser.add_argument("--clean", action="store_true")
    args = parser.parse_args()

    sdk = args.sdk.resolve()
    llvm = args.llvm_bin.resolve()
    out = IOS_DIR / "build"
    obj_dir = out / "obj"
    if args.clean and obj_dir.exists():
        shutil.rmtree(obj_dir)
    obj_dir.mkdir(parents=True, exist_ok=True)
    (GOW_ROOT / "builds").mkdir(parents=True, exist_ok=True)

    version = json.loads((sdk / "SDKSettings.json").read_text())["Version"]
    app = out / "Payload" / "GodOfWar.app"
    app.mkdir(parents=True, exist_ok=True)

    # 1. Compile Metal shaders
    print("[1/6] Compiling Metal shaders...", flush=True)
    shader_out = out / "shaders"
    shader_cache = shader_out / "cache"
    shader_cache.mkdir(parents=True, exist_ok=True)
    airs = []
    for metal_src in sorted((IOS_DIR / "shaders").glob("*.metal")):
        air = shader_out / f"{metal_src.stem}.air"
        if needs_rebuild(metal_src, air):
            cmd = [str(args.metal_bin / "metal.exe"), "-target", "air64-apple-ios15.0"]
            if metal_src.name.startswith("Gs"):
                cmd.append("-fno-fast-math")
            cmd.extend([f"-fmodules-cache-path={shader_cache}", "-c", str(metal_src), "-o", str(air)])
            subprocess.run(cmd, check=True)
        airs.append(str(air))
    metallib = app / "default.metallib"
    subprocess.run([str(args.metal_bin / "metallib.exe"), *airs, "-o", str(metallib)], check=True)

    includes = [
        str(IOS_DIR),
        str(IOS_DIR / "include"),
        str(IOS_DIR / "thirdparty" / "sse2neon"),
        str(RT_ROOT / "ps2xRuntime" / "include"),
        str(RT_ROOT / "ps2xRuntime" / "src" / "lib"),
        str(RT_ROOT / "ps2xRuntime" / "src" / "lib" / "gs" / "gpu"),
        str(RT_ROOT / "ps2xRuntime" / "src" / "lib" / "Kernel"),
        str(RT_ROOT / "ps2xRuntime" / "src" / "lib" / "vu"),
        str(RT_ROOT / "ps2xRuntime" / "src" / "runner"),
        str(RT_ROOT / "ps2xRuntime" / "third_party" / "libmpeg2"),
        str(RT_ROOT / "ps2xIOP" / "include"),
        str(RT_ROOT / "ps2xIOP" / "src"),
        r"C:\gow-build-clang\_deps\xxhash-src",
    ]

    common_flags = [
        "-target", "arm64-apple-ios15.0",
        "-isysroot", str(sdk),
        "-O2",
        "-fno-strict-aliasing",
        "-fwrapv",
        "-ffp-contract=off",
        "-DUSE_SSE2NEON",
        "-DSSE2NEON_SUPPRESS_WARNINGS",
        "-DPS2_IOS",
        "-DPS2X_HAS_FFMPEG=0",
        "-DPS2X_ENABLE_IOP_RPC_TRACE=0",
    ]
    common_flags.extend("-I" + p for p in includes)

    cxx_flags = [*common_flags, "-isystem", str(sdk / "usr" / "include" / "c++" / "v1"), "-std=c++20"]
    c_flags = [*common_flags, "-std=c11"]

    header_mtime = 0.0
    for hdr_root in (
        IOS_DIR,
        IOS_DIR / "include",
        RT_ROOT / "ps2xRuntime" / "include",
        RT_ROOT / "ps2xRuntime" / "src" / "lib",
        RT_ROOT / "ps2xIOP" / "include",
    ):
        for ext in ("*.h", "*.hpp", "*.inc", "*.inl"):
            for h in hdr_root.rglob(ext):
                header_mtime = max(header_mtime, h.stat().st_mtime)

    def compile_source(item: tuple[Path, str, bool, str | None]) -> Path:
        source, bucket, suppress_warnings, extra_opt = item
        bucket_dir = obj_dir / bucket
        bucket_dir.mkdir(parents=True, exist_ok=True)
        if bucket == "ee":
            obj_name = source.stem + ".o"
        else:
            try:
                rel = source.relative_to(RT_ROOT)
                obj_name = str(rel).replace("\\", "__").replace("/", "__") + ".o"
            except ValueError:
                obj_name = source.stem + ".o"
        obj = bucket_dir / obj_name
        bucket_hdr = 0.0 if bucket == "ee" else header_mtime
        if not needs_rebuild(source, obj, bucket_hdr):
            return obj
        cmd = [str(llvm / ("clang.exe" if source.suffix == ".c" else "clang++.exe"))]
        cmd.extend(c_flags if source.suffix == ".c" else cxx_flags)
        if source.suffix == ".mm":
            cmd.extend(["-fobjc-arc", "-fblocks"])
        if suppress_warnings:
            cmd.append("-w")
        if extra_opt:
            cmd.append(extra_opt)
        if "ee_ref" in source.parts:
            cmd.extend(["-I", str(RT_ROOT / "ps2xRuntime" / "src" / "lib" / "ee_ref")])
        cmd.extend(["-c", str(source), "-o", str(obj)])
        res = subprocess.run(cmd, capture_output=True, text=True)
        if res.returncode != 0:
            raise RuntimeError(f"Compile failed for {source}:\n{res.stdout}\n{res.stderr}")
        return obj

    vu_sources = sorted(VU1_GEN_DIR.glob("*.cpp")) + sorted(VU1N_GEN_DIR.glob("*.cpp"))
    iop_sources = [p for p in sorted((RT_ROOT / "ps2xIOP" / "src").rglob("*.cpp")) if p.name != "iop_native_none.cpp"]

    runtime_sources = []
    for ext in ("*.cpp", "*.c"):
        for p in sorted((RT_ROOT / "ps2xRuntime" / "src" / "lib").rglob(ext)):
            if p.name not in RUNTIME_EXCLUDED:
                runtime_sources.append(p)
    runtime_sources.extend(sorted((RT_ROOT / "ps2xRuntime" / "third_party" / "libmpeg2").glob("*.c")))

    ee_sources = generate_unity_sources(RT_ROOT / "ps2xRuntime" / "src" / "runner", out / "unity", batch_size=32)

    app_sources = [
        IOS_DIR / "GowApp.mm",
        IOS_DIR / "MetalGs.mm",
        IOS_DIR / "MetalHwGs.mm",
        IOS_DIR / "gow_ios_entry.cpp",
        IOS_DIR / "ios_stubs.cpp",
    ]

    with ThreadPoolExecutor(args.jobs) as pool:
        print(f"[2/6] Compiling VU1 ({len(vu_sources)} files)...", flush=True)
        vu_objs = list(pool.map(compile_source, [(p, "vu1", True, None) for p in vu_sources]))
        vu_lib = out / "libGowVU1.a"
        archive_objects(llvm / "llvm-ar.exe", vu_lib, vu_objs, out)

        print(f"[3/6] Compiling IOP ({len(iop_sources)} files)...", flush=True)
        iop_objs = list(pool.map(compile_source, [(p, "iop", True, None) for p in iop_sources]))
        iop_lib = out / "libGowIOP.a"
        archive_objects(llvm / "llvm-ar.exe", iop_lib, iop_objs, out)

        print(f"[4/6] Compiling PS2 Runtime ({len(runtime_sources)} files)...", flush=True)
        rt_objs = list(pool.map(compile_source, [(p, "runtime", True, None) for p in runtime_sources]))
        rt_lib = out / "libGowRuntime.a"
        archive_objects(llvm / "llvm-ar.exe", rt_lib, rt_objs, out)

        print(f"[5/6] Compiling EE Game Code ({len(ee_sources)} translation units)...", flush=True)
        ee_items = [
            (p, "ee", True, "-O1" if p.name == "register_functions.cpp" else None)
            for p in ee_sources
        ]
        ee_objs = list(pool.map(compile_source, ee_items))
        ee_lib = out / "libGowEE.a"
        archive_objects(llvm / "llvm-ar.exe", ee_lib, ee_objs, out)

        print(f"[6/6] Compiling App & Host ({len(app_sources)} files) and linking...", flush=True)
        app_objs = list(pool.map(compile_source, [(p, "app", False, None) for p in app_sources]))

    link_args = [
        "-arch", "arm64",
        "-platform_version", "ios", "15.0", version,
        "-syslibroot", str(sdk),
        "-dead_strip",
        "-o", str(app / "GodOfWar"),
        *[str(o) for o in app_objs],
        "-force_load", str(ee_lib),
        str(rt_lib),
        "-force_load", str(iop_lib),
        "-force_load", str(vu_lib),
        "-lc++", "-lSystem", "-lobjc",
    ]
    for framework in [
        "UIKit", "Foundation", "Metal", "MetalKit", "QuartzCore",
        "UniformTypeIdentifiers", "AudioToolbox", "GameController",
    ]:
        link_args.extend(["-framework", framework])
    link_args.extend(["-weak_framework", "MetalFX"])

    link_rsp = out / "link.rsp"
    link_rsp.write_text("\n".join(a.replace("\\", "/") for a in link_args), encoding="utf-8")
    subprocess.run([str(llvm / "ld64.lld.exe"), "@" + str(link_rsp)], check=True)

    version_file = IOS_DIR / "version.json"
    if version_file.exists():
        build_num = int(json.loads(version_file.read_text()).get("build", 1)) + 1
    else:
        build_num = 2
    version_file.write_text(json.dumps({"build": build_num}, indent=2), encoding="utf-8")
    short_ver = f"0.1.{build_num}"

    info = dict(
        CFBundleExecutable="GodOfWar",
        CFBundleIdentifier=args.bundle_id,
        CFBundleName="God of War",
        CFBundleDisplayName="God of War",
        CFBundlePackageType="APPL",
        CFBundleVersion=str(build_num),
        CFBundleShortVersionString=short_ver,
        CFBundleIcons={"CFBundlePrimaryIcon": {"CFBundleIconFiles": ["GowIcon60"]}},
        CFBundleInfoDictionaryVersion="6.0",
        MinimumOSVersion="15.0",
        UIDeviceFamily=[1, 2],
        CFBundleSupportedPlatforms=["iPhoneOS"],
        LSRequiresIPhoneOS=True,
        UIRequiresFullScreen=True,
        UIFileSharingEnabled=True,
        LSSupportsOpeningDocumentsInPlace=True,
        UISupportedInterfaceOrientations=[
            "UIInterfaceOrientationLandscapeLeft",
            "UIInterfaceOrientationLandscapeRight",
        ],
        GCSupportedGameControllers=[{"ProfileName": "ExtendedGamepad"}],
        GCSupportsControllerUserInteraction=True,
        UILaunchScreen={},
        UIApplicationSceneManifest={
            "UIApplicationSupportsMultipleScenes": False,
            "UISceneConfigurations": {
                "UIWindowSceneSessionRoleApplication": [
                    {"UISceneConfigurationName": "Default", "UISceneDelegateClassName": "GowScene"}
                ]
            },
        },
    )
    info["CFBundleIcons~ipad"] = {"CFBundlePrimaryIcon": {"CFBundleIconFiles": ["GowIcon76", "GowIcon83.5"]}}
    (app / "Info.plist").write_bytes(plistlib.dumps(info))

    artwork = sorted((IOS_DIR / "Artwork").glob("*.png"))
    for image in artwork:
        shutil.copyfile(image, app / image.name)

    ipa = GOW_ROOT / "builds" / f"GodOfWar-iOS-v{short_ver}.ipa"
    with zipfile.ZipFile(ipa, "w", zipfile.ZIP_DEFLATED) as archive:
        for name in ("GodOfWar", "Info.plist", "default.metallib", *(image.name for image in artwork)):
            member = zipfile.ZipInfo("Payload/GodOfWar.app/" + name)
            member.create_system = 3
            member.external_attr = (0o100755 if name == "GodOfWar" else 0o100644) << 16
            archive.writestr(member, (app / name).read_bytes(), zipfile.ZIP_DEFLATED)
    print(f"Built {ipa} (v{short_ver}, build {build_num}, {ipa.stat().st_size} bytes)", flush=True)


if __name__ == "__main__":
    main()
