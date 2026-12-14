#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Prepare the pinned Godot Gradle template and export an Android APK."""
import argparse
import json
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import zipfile

from mobile_release import check as check_mobile_release

ROOT = Path(__file__).resolve().parents[1]
VERSION = '4.5.1.stable.mono'
BRIDGE = ROOT / 'native/android'
MARKER = 'org.godotengine.plugin.v2.Wa2Android'
FFMPEG = ('avcodec', 'avformat', 'avutil', 'swresample', 'swscale')
PLAYBACK = ROOT / 'addons/wmv_video/bin/android'
MEDIA_SOURCE_SET = "            jniLibs.srcDir 'wa2-media-libs'"
ANDROID_ARCHITECTURES = {
    'x86_64': ('x86_64', 2, 62),
    'arm64-v8a': ('arm64', 2, 183),
    'armeabi-v7a': ('arm32', 1, 40),
}
PHONE_ABIS = ('arm64-v8a', 'armeabi-v7a')


def prepare(source, state):
    if source.with_name('version.txt').read_text(encoding='ascii').strip() != VERSION:
        raise RuntimeError(f'Use the Godot {VERSION} export templates.')
    android = ROOT / 'android'
    gradle = android / 'build'
    marker = android / '.build_version'
    if gradle.exists() and (not marker.is_file() or marker.read_text().strip() != VERSION):
        raise RuntimeError('Move the existing android/build directory aside before installing the pinned Gradle template.')
    if not gradle.is_dir():
        gradle.mkdir(parents=True)
        with zipfile.ZipFile(source) as template:
            template.extractall(gradle)
        marker.write_text(VERSION + '\n', encoding='ascii')
        if os.name != 'nt':
            (gradle / 'gradlew').chmod(0o755)
    (android / '.gdignore').touch()
    package = gradle / 'src/org/wa2player/android'
    package.mkdir(parents=True, exist_ok=True)
    for java in BRIDGE.glob('*.java'):
        shutil.copy2(java, package)
    manifest = gradle / 'AndroidManifest.xml'
    xml = manifest.read_text(encoding='utf-8')
    if MARKER not in xml:
        sentinel = '        <profileable'
        if xml.count(sentinel) != 1:
            raise RuntimeError('Could not identify the application block in the Android template.')
        xml = xml.replace(sentinel, f'''        <meta-data android:name="{MARKER}"
                   android:value="org.wa2player.android.Wa2Android" />
{sentinel}''')
        manifest.write_text(xml, encoding='utf-8')
    build_file = gradle / 'build.gradle'
    dsl = build_file.read_text(encoding='utf-8')
    if MEDIA_SOURCE_SET not in dsl:
        sentinel = "            assets.srcDirs = ['assets']"
        if dsl.count(sentinel) != 1:
            raise RuntimeError('Could not identify the main Android source set in the pinned template.')
        build_file.write_text(dsl.replace(sentinel, f'{sentinel}\n{MEDIA_SOURCE_SET}'), encoding='utf-8')
    templates = state / ('Godot' if os.name == 'nt' else 'godot') / 'export_templates' / VERSION
    templates.mkdir(parents=True, exist_ok=True)
    for name in ('android_source.zip', 'android_debug.apk', 'android_release.apk', 'version.txt'):
        original = source.with_name(name)
        destination = templates / name
        if original.is_file() and (not destination.is_file() or original.stat().st_size != destination.stat().st_size):
            shutil.copy2(original, destination)


def verify_apk(apk, abis, sdk, *, release=False):
    with zipfile.ZipFile(apk) as archive:
        names = set(archive.namelist())
        libraries = [name for name in sorted(names) if name.startswith('lib/') and name.endswith('.so')]
        if {name.split('/')[1] for name in libraries} != set(abis):
            raise RuntimeError(f'Expected native libraries for {", ".join(abis)}.')
        for name in libraries:
            _, elf_class, machine = ANDROID_ARCHITECTURES[name.split('/')[1]]
            check_elf_alignment(name, archive.read(name), elf_class, machine)
    for abi in abis:
        arch, _, _ = ANDROID_ARCHITECTURES[abi]
        prefix = f'lib/{abi}/'
        required = {f'{prefix}lib{name}.so' for name in (*FFMPEG, 'godot_android', 'monosgen-2.0')}
        mode = 'release' if release else 'debug'
        required.add(f'{prefix}libwmv_video_v0_6.android.template_{mode}.{arch}.so')
        if missing := required - names:
            raise RuntimeError('The APK is missing native libraries:\n' + '\n'.join(sorted(missing)))
        managed = f'assets/.godot/mono/publish/{arch}/wa2.dll'
        if managed not in names and not any(name.startswith(prefix + 'lib_assemblies') for name in names):
            raise RuntimeError(f'The APK is missing the managed payload for {abi}.')
    if any(Path(name).suffix.lower() in {'.pak', '.sav', '.wa2save', '.ipa', '.jks', '.keystore'} for name in names):
        raise RuntimeError('The APK includes a game archive, save or signing asset.')
    if any(name.startswith(('assets/tests/', 'assets/tools/', 'assets/docs/')) or 'SavLoadTest' in name for name in names):
        raise RuntimeError('The APK includes a development resource.')
    suffix = '.exe' if os.name == 'nt' else ''
    tools = sdk / 'build-tools/35.0.0'
    subprocess.run([tools / f'zipalign{suffix}', '-c', '-P', '16', '4', apk], check=True)
    aapt = tools / f'aapt{suffix}'
    permissions = subprocess.check_output([aapt, 'dump', 'permissions', apk], text=True)
    for permission in ('MANAGE_EXTERNAL_STORAGE', 'READ_EXTERNAL_STORAGE', 'WRITE_EXTERNAL_STORAGE'):
        if 'android.permission.' + permission in permissions:
            raise RuntimeError(f'Unexpected storage permission in APK: {permission}')
    if 'android.permission.INTERNET' not in permissions:
        raise RuntimeError('The APK is missing the permission for a user-started local Wi-Fi transfer.')
    if 'android.permission.VIBRATE' not in permissions:
        raise RuntimeError('The APK is missing its story haptics permission.')
    details = subprocess.check_output([aapt, 'dump', 'badging', apk], text=True, encoding='utf-8')
    if release and 'application-debuggable' in details:
        raise RuntimeError('A release APK must not be debuggable.')
    return parse_identity(details)


def parse_identity(badging):
    package = re.search(r"^package: name='([^']+)' versionCode='(\d+)' versionName='([^']*)'", badging, re.MULTILINE)
    if package is None:
        raise RuntimeError('Could not read the APK identity.')
    return package[1], int(package[2]), package[3]


def signing_certificates(apk, sdk, env):
    tool = sdk / 'build-tools/35.0.0' / ('apksigner.bat' if os.name == 'nt' else 'apksigner')
    details = subprocess.check_output([tool, 'verify', '--print-certs', apk], env=env, text=True)
    certificates = set(re.findall(r'^Signer #\d+ certificate SHA-256 digest: ([a-fA-F0-9]+)$', details, re.MULTILINE))
    if not certificates:
        raise RuntimeError('Could not read the verified APK signing certificate.')
    return certificates


def verify_update(previous, identity, certificates, sdk, env):
    aapt = sdk / 'build-tools/35.0.0' / ('aapt.exe' if os.name == 'nt' else 'aapt')
    details = subprocess.check_output([aapt, 'dump', 'badging', previous], text=True, encoding='utf-8')
    old_package, old_build, old_name = parse_identity(details)
    package, build, name = identity
    version_pattern = r'([0-9]+\.[0-9]+)\.([0-9]+)'
    old_patch, patch = re.fullmatch(version_pattern, old_name), re.fullmatch(version_pattern, name)
    newer_patch = (build == old_build and old_patch and patch and patch[1] == old_patch[1]
                   and int(patch[2]) > int(old_patch[2]))
    if old_package != package or not (build > old_build or newer_patch):
        raise RuntimeError('An update must keep the application ID and increase the build or patch version.')
    if certificates != signing_certificates(previous, sdk, env):
        raise RuntimeError('The signing certificate differs from the previous APK.')


def check_elf_alignment(name, data, elf_class, machine):
    if data[:6] != b'\x7fELF' + bytes((elf_class, 1)) or struct.unpack_from('<H', data, 18)[0] != machine:
        raise RuntimeError(f'Unexpected ELF class or machine in {name}.')
    if elf_class == 2:
        offset, _, _, _, size, count = struct.unpack_from('<QQIHHH', data, 32)
        program_header, minimum = '<IIQQQQQQ', 16384
    else:
        offset = struct.unpack_from('<I', data, 28)[0]
        size, count = struct.unpack_from('<HH', data, 42)
        program_header, minimum = '<IIIIIIII', 4096
    for index in range(count):
        kind, *_, alignment = struct.unpack_from(program_header, data, offset + index * size)
        if kind == 1 and alignment < minimum:
            raise RuntimeError(f'ELF segment is smaller than {minimum // 1024} KB aligned: {name}')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--godot', type=Path, required=True)
    parser.add_argument('--java', type=Path, required=True)
    parser.add_argument('--sdk', type=Path, required=True)
    parser.add_argument('--templates', type=Path, required=True, help='Directory containing Godot Android export templates')
    parser.add_argument('--state', type=Path, required=True, help='Isolated Godot settings and template cache')
    parser.add_argument('--dotnet', type=Path, required=True, help='Directory containing the pinned .NET SDK launcher')
    parser.add_argument('--emulator', action='store_true')
    parser.add_argument('--release', action='store_true')
    parser.add_argument('--output', type=Path)
    parser.add_argument('--previous-apk', type=Path, help='Verify version and signing continuity with an earlier APK')
    parser.add_argument('--prepare-only', action='store_true')
    args = parser.parse_args()
    check_mobile_release()
    source = args.templates.resolve() / 'android_source.zip'
    sdk = args.sdk.resolve()
    java = args.java.resolve()
    state = args.state.resolve()
    dotnet = args.dotnet.resolve()
    prepare(source, state)
    if args.prepare_only:
        return
    if not args.output:
        parser.error('--output is required when exporting')
    if args.release:
        for name in ('PATH', 'USER', 'PASSWORD'):
            if not os.environ.get(f'GODOT_ANDROID_KEYSTORE_RELEASE_{name}'):
                parser.error('Release builds require the existing signing identity in the GODOT_ANDROID_KEYSTORE_RELEASE_* environment variables.')
    abis = ('x86_64',) if args.emulator else PHONE_ABIS
    mode = 'release' if args.release else 'debug'
    required = []
    for abi in abis:
        arch, _, _ = ANDROID_ARCHITECTURES[abi]
        native = PLAYBACK / abi
        required.extend(native / f'lib{name}.so' for name in FFMPEG)
        required.append(native / f'libwmv_video_v0_6.android.template_{mode}.{arch}.so')
    if missing := [str(path) for path in required if not path.is_file()]:
        raise RuntimeError('Build the Android playback libraries first:\n' + '\n'.join(missing))
    # Godot 4.5.1 exports only the first matching GDExtension dependency entry.
    # Give Gradle the FFmpeg libraries by ABI while Godot exports the extension.
    for abi in abis:
        destination = ROOT / 'android/build/wa2-media-libs' / abi
        destination.mkdir(parents=True, exist_ok=True)
        for name in FFMPEG:
            library = f'lib{name}.so'
            shutil.copy2(PLAYBACK / abi / library, destination / library)
    env = os.environ.copy()
    settings = state / 'Godot'
    if os.name == 'nt':
        env['APPDATA'] = str(state)
    else:
        env['XDG_CONFIG_HOME'] = str(state)
        env['XDG_DATA_HOME'] = str(state)
        settings = state / 'godot'
    env.update(JAVA_HOME=str(java), ANDROID_HOME=str(sdk), ANDROID_SDK_ROOT=str(sdk), DOTNET_ROOT=str(dotnet),
               PATH=str(dotnet) + os.pathsep + env.get('PATH', ''), DOTNET_CLI_TELEMETRY_OPTOUT='1')
    (settings / 'editor_settings-4.5.tres').write_text(
        '[gd_resource type="EditorSettings" format=3]\n\n[resource]\n'
        f'export/android/android_sdk_path = {json.dumps(sdk.as_posix())}\n'
        f'export/android/java_sdk_path = {json.dumps(java.as_posix())}\n', encoding='utf-8')
    godot = args.godot.resolve()
    # On Windows the console launcher can outlive the editor after the APK has
    # been copied. Invoke the editor directly for unattended imports/exports.
    if os.name == 'nt' and godot.name.endswith('_console.exe'):
        editor = godot.with_name(godot.name.removesuffix('_console.exe') + '.exe')
        if editor.is_file():
            godot = editor
    output = args.output.resolve()
    output.parent.mkdir(parents=True, exist_ok=True)
    subprocess.run([godot, '--headless', '--editor', '--import'], cwd=ROOT, env=env, check=True)
    preset = 'Android Emulator' if args.emulator else 'Android'
    pending = output.with_name(output.stem + '.pending.apk')
    pending.unlink(missing_ok=True)
    try:
        subprocess.run([godot, '--headless', f'--export-{mode}', preset, pending], cwd=ROOT, env=env, check=True)
        identity = verify_apk(pending, abis, sdk, release=args.release)
        certificates = signing_certificates(pending, sdk, env)
        if args.previous_apk:
            verify_update(args.previous_apk.resolve(), identity, certificates, sdk, env)
        pending.replace(output)
    finally:
        pending.unlink(missing_ok=True)
    print(output)


if __name__ == '__main__':
    main()
