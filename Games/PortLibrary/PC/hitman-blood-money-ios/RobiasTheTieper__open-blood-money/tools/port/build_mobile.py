#!/usr/bin/env python3
"""Build an Open Blood Money IPA (unsigned) or APK (signed) using the pinned port dependencies.

Android refuses to install an unsigned APK ("package appears to be invalid"), so the APK is
signed with apksigner. Set OB_ANDROID_KEYSTORE, OB_ANDROID_KEYSTORE_PASSWORD, OB_ANDROID_KEY_ALIAS
and optionally OB_ANDROID_KEY_PASSWORD (defaults to the keystore password) to sign with the
release key; without them the APK is signed with the local Android debug key. Every release must
use the same key, or Android refuses to install it over the previous one.
"""
import argparse
import os
from pathlib import Path
import re
import shutil
import subprocess
import tempfile

from app_icons import ICONS, install_apple_icon
from package_release import copy_shipped_mods, licences
from setup_port import (
    PORT_TOOLS, ROOT, build_ffmpeg, build_tools, ffmpeg_source, install_astcenc, install_imgui, install_lua,
    load_port_config, sdl_source, zlib_source,
)

NDK_VERSION = "28.2.13676358"
BUILD_TOOLS_VERSION = "35.0.0"
DEBUG_KEYSTORE = Path.home() / ".android/debug.keystore"
ANDROID_API = 30
IOS_VERSION = "16.0"
BUILD = ROOT / "build/port/mobile"


def ios_flags():
    sdk = subprocess.check_output(["xcrun", "--sdk", "iphoneos", "--show-sdk-path"], text=True).strip()
    target = f"-target arm64-apple-ios{IOS_VERSION}"
    return [
        "-DCMAKE_SYSTEM_NAME=iOS", "-DCMAKE_OSX_SYSROOT=iphoneos",
        "-DCMAKE_OSX_ARCHITECTURES=arm64", f"-DCMAKE_OSX_DEPLOYMENT_TARGET={IOS_VERSION}",
    ], [
        "--target-os=darwin", "--arch=arm64", "--cc=xcrun --sdk iphoneos clang",
        f"--sysroot={sdk}", f"--extra-cflags={target}", f"--extra-ldflags={target}",
    ], "ios"


def android_flags(ndk):
    sdk_root = os.environ.get("ANDROID_HOME") or os.environ.get("ANDROID_SDK_ROOT")
    if not ndk and not sdk_root:
        raise SystemExit("Set ANDROID_HOME or pass --ndk with the Android NDK directory")
    ndk = Path(ndk).resolve() if ndk else Path(sdk_root) / "ndk" / NDK_VERSION
    toolchain = ndk / "build/cmake/android.toolchain.cmake"
    if not toolchain.is_file():
        raise SystemExit(f"Android NDK missing at {ndk}")
    tools, = (ndk / "toolchains/llvm/prebuilt").glob("*/bin")
    version = next(line.split("=", 1)[1].strip() for line in (ndk / "source.properties").read_text().splitlines()
                   if line.startswith("Pkg.Revision"))
    return [
        f"-DCMAKE_TOOLCHAIN_FILE={toolchain}", "-DANDROID_ABI=arm64-v8a",
        f"-DANDROID_PLATFORM=android-{ANDROID_API}", "-DANDROID_STL=c++_static",
    ], [
        "--target-os=android", "--arch=aarch64", f"--cc={tools}/aarch64-linux-android{ANDROID_API}-clang",
        f"--ar={tools}/llvm-ar", f"--nm={tools}/llvm-nm", f"--ranlib={tools}/llvm-ranlib",
    ], f"android-{version}"


def android_build_tools():
    sdk_root = os.environ.get("ANDROID_HOME") or os.environ.get("ANDROID_SDK_ROOT")
    if not sdk_root:
        raise SystemExit("Set ANDROID_HOME to sign the APK with the SDK's apksigner")
    tools = Path(sdk_root) / "build-tools" / BUILD_TOOLS_VERSION
    if not (tools / "apksigner").is_file():
        raise SystemExit(f"Android build-tools {BUILD_TOOLS_VERSION} missing at {tools}")
    return tools


def android_signing_arguments(require_release_key):
    """apksigner's key options; passwords are passed through the environment, not the command line."""
    keystore = os.environ.get("OB_ANDROID_KEYSTORE")
    if keystore:
        missing = [name for name in ("OB_ANDROID_KEYSTORE_PASSWORD", "OB_ANDROID_KEY_ALIAS") if not os.environ.get(name)]
        if missing:
            raise SystemExit(f"OB_ANDROID_KEYSTORE is set but {' and '.join(missing)} is not")
        if not Path(keystore).is_file():
            raise SystemExit(f"Android release keystore missing at {keystore}")
        key_password = "OB_ANDROID_KEY_PASSWORD" if os.environ.get("OB_ANDROID_KEY_PASSWORD") else "OB_ANDROID_KEYSTORE_PASSWORD"
        return ["--ks", keystore, "--ks-key-alias", os.environ["OB_ANDROID_KEY_ALIAS"],
                "--ks-pass", "env:OB_ANDROID_KEYSTORE_PASSWORD", "--key-pass", f"env:{key_password}"]
    if require_release_key:
        raise SystemExit("--require-release-key: set OB_ANDROID_KEYSTORE, OB_ANDROID_KEYSTORE_PASSWORD and OB_ANDROID_KEY_ALIAS")
    if not DEBUG_KEYSTORE.is_file():
        DEBUG_KEYSTORE.parent.mkdir(parents=True, exist_ok=True)
        subprocess.run([
            "keytool", "-genkeypair", "-keystore", str(DEBUG_KEYSTORE), "-storepass", "android",
            "-alias", "androiddebugkey", "-keypass", "android", "-keyalg", "RSA", "-keysize", "2048",
            "-validity", "10000", "-dname", "CN=Android Debug,O=Android,C=US",
        ], check=True)
    print(f"Signing the APK with the debug key in {DEBUG_KEYSTORE}; it will not install over a release build")
    return ["--ks", str(DEBUG_KEYSTORE), "--ks-key-alias", "androiddebugkey",
            "--ks-pass", "pass:android", "--key-pass", "pass:android"]


def sign_android(unsigned, destination, require_release_key):
    tools = android_build_tools()
    key = android_signing_arguments(require_release_key)
    with tempfile.TemporaryDirectory(prefix="apk-") as temporary:
        aligned = Path(temporary) / "aligned.apk"
        # Keep the uncompressed native libraries on 16 KB page boundaries for Android 15+.
        subprocess.run([str(tools / "zipalign"), "-f", "-P", "16", "4", str(unsigned), str(aligned)], check=True)
        subprocess.run([str(tools / "apksigner"), "sign", *key, "--out", str(destination), str(aligned)], check=True)
    destination.with_name(destination.name + ".idsig").unlink(missing_ok=True)
    subprocess.run([str(tools / "apksigner"), "verify", str(destination)], check=True)


def write_licences(destination, target):
    config = load_port_config()
    if not (PORT_TOOLS / "src" / f"ffmpeg-{config['ffmpeg']['version']}" / "COPYING.LGPLv2.1").is_file():
        ffmpeg_source(config)
    destination.mkdir(parents=True, exist_ok=True)
    for name, text in licences(config, target).items():
        (destination / name).write_text(text)


def package_ios(build, destination):
    with tempfile.TemporaryDirectory(prefix="ipa-", dir=build) as temporary:
        payload = Path(temporary) / "Payload"
        app = payload / "OpenBloodMoney.app"
        shutil.copytree(build / app.name, app)
        install_apple_icon(app / "Info.plist", app, "iphoneos", IOS_VERSION)
        write_licences(app / "licences", "ios")
        subprocess.run(["ditto", "-c", "-k", "--norsrc", "--keepParent", str(payload), str(destination)], check=True)


def parse_version_numbers(version):
    match = re.match(r"^v?(\d+)(?:\.(\d+))?(?:\.(\d+))?(?:\.(\d+))?(?:[-+].*)?$", version.strip())
    if not match:
        return None
    return tuple(int(part) if part is not None else 0 for part in match.groups())


def android_version(version):
    cleaned = re.sub(r"^v(?=\d)", "", version.strip()) or "dev"
    numbers = parse_version_numbers(version)
    if not numbers:
        return cleaned, 1
    code = max(1, numbers[0] * 10000 + numbers[1] * 100 + numbers[2])
    return cleaned, code


def package_android(build, sdl, destination, ndk_version, version, require_release_key):
    project = build / "apk"
    main = project / "src/main"
    sdl_project = sdl / "android-project"
    sdl_main = sdl_project / "app/src/main"
    mobile = ROOT / "port/mobile/android"
    if main.exists():
        shutil.rmtree(main)
    main.mkdir(parents=True)
    for path in ("settings.gradle", "build.gradle"):
        shutil.copyfile(mobile / path, project / path)
    shutil.copyfile(mobile / "AndroidManifest.xml", main / "AndroidManifest.xml")
    shutil.copytree(mobile / "res", main / "res")
    drawables = main / "res/drawable-nodpi"
    drawables.mkdir()
    for asset in ("background", "foreground", "monochrome"):
        name = f"openbloodmoney_{asset}.png"
        shutil.copyfile(ICONS / "android" / name, drawables / name)
    shutil.copytree(sdl_main / "java", main / "java")
    activity = main / "java/org/openbloodmoney/openbloodmoney"
    activity.mkdir(parents=True)
    shutil.copyfile(mobile / "OpenBloodActivity.java", activity / "OpenBloodActivity.java")
    copy_shipped_mods(ROOT / "port/builtin_mods", main / "assets/builtin_mods")
    copy_shipped_mods(ROOT / "port/bundled_mods", main / "assets/bundled_mods")
    write_licences(main / "assets/licences", "android")
    libraries = main / "jniLibs/arm64-v8a"
    libraries.mkdir(parents=True)
    shutil.copyfile(build / "libopenbloodmoney.so", libraries / "libopenbloodmoney.so")
    shutil.copyfile(build / "sdl/libSDL3.so", libraries / "libSDL3.so")

    shutil.copytree(sdl_project / "gradle", project / "gradle", dirs_exist_ok=True)
    shutil.copy2(sdl_project / "gradlew", project / "gradlew")
    wrapper = project / "gradle/wrapper/gradle-wrapper.properties"
    wrapper.write_text(wrapper.read_text().replace("gradle-8.12-bin.zip", "gradle-8.13-bin.zip"))
    version_name, version_code = android_version(version)
    subprocess.run([
        str(project / "gradlew"), "--no-daemon", f"-PopenbloodmoneyNdk={ndk_version}",
        f"-PopenbloodmoneyVersionName={version_name}", f"-PopenbloodmoneyVersionCode={version_code}",
        "assembleRelease",
    ], cwd=project, check=True)
    apk, = (project / "build/outputs/apk/release").glob("*-unsigned.apk")
    sign_android(apk, destination, require_release_key)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("platform", choices=("ios", "android"))
    parser.add_argument("--version", default=None)
    parser.add_argument("--ndk", help="Override the Android NDK directory")
    parser.add_argument("--build-only", action="store_true", help="Compile the native target and skip packaging")
    parser.add_argument("--require-release-key", action="store_true",
                        help="android: fail instead of signing with the debug key when no release key is set")
    args = parser.parse_args()

    config = load_port_config()
    raw_version = args.version or config["version"]
    cmake, ninja = build_tools(config)
    sdl = sdl_source(config)
    zlib_source(config)
    install_imgui(config)
    install_lua(config)
    install_astcenc(config)
    ios = args.platform == "ios"
    if not ios and not args.build_only:
        # Fail before the long native build when the APK could not be signed.
        android_build_tools()
        if args.require_release_key and not os.environ.get("OB_ANDROID_KEYSTORE"):
            android_signing_arguments(True)
    cmake_flags, ffmpeg_flags, target = ios_flags() if ios else android_flags(args.ndk)
    prefix = PORT_TOOLS / "mobile" / target / f"ffmpeg-{config['ffmpeg']['version']}"
    build_ffmpeg(config, prefix, prefix.parent / "ffmpeg-build", ["--enable-cross-compile", "--enable-pic", *ffmpeg_flags])

    build = BUILD / target
    subprocess.run([
        cmake, "-S", str(ROOT / "port"), "-B", str(build), "-G", "Ninja",
        f"-DCMAKE_MAKE_PROGRAM={ninja}", "-DCMAKE_BUILD_TYPE=Release", f"-DOB_SDL_SOURCE={sdl}",
        "-DOB_REQUIRE_FFMPEG=ON", f"-DOB_FFMPEG_ROOT={prefix}", f"-DOB_VERSION={raw_version}", *cmake_flags,
    ], check=True)
    subprocess.run([cmake, "--build", str(build), "--target", "openbloodmoney"], check=True)
    if args.build_only:
        return

    output = ROOT / "build/release"
    output.mkdir(parents=True, exist_ok=True)
    extension = "ipa" if ios else "apk"
    version = re.sub(r"[^A-Za-z0-9._-]", "-", raw_version)
    suffix = "-unsigned" if ios else ""
    destination = output / f"openbloodmoney-{version}-{args.platform}-arm64{suffix}.{extension}"
    if ios:
        package_ios(build, destination)
    else:
        package_android(build, sdl, destination, target.removeprefix("android-"), raw_version, args.require_release_key)
    print(destination)


if __name__ == "__main__":
    main()
