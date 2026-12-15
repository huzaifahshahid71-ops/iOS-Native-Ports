#!/usr/bin/env python3
"""Packages the iOS build as an app and an IPA (docs/ios.md).

The app holds the launcher (the executable), the game library
(Frameworks/FreeRidersGame.dylib), SDL and MoltenVK, the shader pack and its
pipeline list, the launcher's fonts and the licences. It carries no game data:
the player installs the game from their own disc image in the launcher.

By default the app is signed ad hoc with ios/FreeRidersRecompiled.entitlements,
which is how sideloading tools (AltStore, SideStore, ESign...) expect an
unsigned IPA: they sign it again with the player's own certificate and keep
the entitlements it asks for. --identity and --profile sign it for a device
directly instead.

Usage:
  python3 ios/package_ios.py --build out/build/ios --output out/ios/FreeRidersRecompiled.ipa
      [--bundle-id ID] [--version X.Y.Z] [--build-number N] [--display-name NAME]
      [--identity "Apple Development: ..." --profile file.mobileprovision] [--launcher-only]
"""
import argparse
import plistlib
import shutil
import subprocess
import sys
import tempfile
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
IOS = ROOT / 'ios'
DEPENDENCIES = ROOT / 'tools/ios'
EXECUTABLE = 'FreeRidersRecompiled'
MINIMUM_OS = '15.0'


def run(*command, **options):
    subprocess.run([str(c) for c in command], check=True, **options)


def info_plist(arguments):
    return {
        'CFBundleDevelopmentRegion': 'en',
        'CFBundleDisplayName': arguments.display_name,
        'CFBundleExecutable': EXECUTABLE,
        'CFBundleIdentifier': arguments.bundle_id,
        'CFBundleInfoDictionaryVersion': '6.0',
        'CFBundleName': arguments.display_name,
        'CFBundlePackageType': 'APPL',
        'CFBundleShortVersionString': arguments.version,
        'CFBundleVersion': arguments.build_number,
        'CFBundleSupportedPlatforms': ['iPhoneOS'],
        'DTPlatformName': 'iphoneos',
        'MinimumOSVersion': MINIMUM_OS,
        'LSRequiresIPhoneOS': True,
        'UIDeviceFamily': [1, 2],
        'UIRequiredDeviceCapabilities': ['arm64', 'metal'],
        'LSApplicationCategoryType': 'public.app-category.games',
        'LSSupportsGameMode': True,
        'GCSupportsGameMode': True,
        # Controllers work in the launcher and the game; the touch controls
        # stay out of the way while one is connected.
        'GCSupportsControllerUserInteraction': True,
        'GCSupportedGameControllers': [{'ProfileName': 'ExtendedGamepad'}],
        # ProMotion displays may present above 60 Hz.
        'CADisableMinimumFrameDurationOnPhone': True,
        'UIRequiresFullScreen': True,
        'UIStatusBarHidden': True,
        'UIViewControllerBasedStatusBarAppearance': False,
        'UISupportedInterfaceOrientations': ['UIInterfaceOrientationLandscapeLeft',
                                             'UIInterfaceOrientationLandscapeRight'],
        'UISupportedInterfaceOrientations~ipad': ['UIInterfaceOrientationLandscapeLeft',
                                                  'UIInterfaceOrientationLandscapeRight'],
        # Documents (the installed game, saves, game.log, settings) shows in
        # the Files app and Finder, and a disc image can be copied there.
        'UIFileSharingEnabled': True,
        'LSSupportsOpeningDocumentsInPlace': True,
        'UIApplicationSupportsIndirectInputEvents': True,
        # Newer iOS releases only launch apps that adopt the UIScene life
        # cycle (src/ios_scene.mm).
        'UIApplicationSceneManifest': {
            'UIApplicationSupportsMultipleScenes': False,
            'UISceneConfigurations': {
                'UIWindowSceneSessionRoleApplication': [{
                    'UISceneConfigurationName': 'Default Configuration',
                    'UISceneDelegateClassName': 'SFRSceneDelegate',
                }],
            },
        },
        'UILaunchScreen': {'UIColorName': 'LaunchBackground'},
    }


def build_icon(work):
    """ios/AppIcon.png (1024 pixels, opaque), compiled into Assets.car."""
    catalog = work / 'Assets.xcassets'
    icon_set = catalog / 'AppIcon.appiconset'
    icon_set.mkdir(parents=True)
    shutil.copyfile(IOS / 'AppIcon.png', icon_set / 'Icon-1024.png')
    (catalog / 'Contents.json').write_text('{"info":{"author":"xcode","version":1}}\n')
    (icon_set / 'Contents.json').write_text(
        '{"images":[{"filename":"Icon-1024.png","idiom":"universal","platform":"ios","size":"1024x1024"}],'
        '"info":{"author":"xcode","version":1}}\n')
    color = catalog / 'LaunchBackground.colorset'
    color.mkdir()
    (color / 'Contents.json').write_text(
        '{"colors":[{"color":{"color-space":"srgb","components":{"alpha":"1.000","blue":"0.090",'
        '"green":"0.050","red":"0.030"}},"idiom":"universal"}],"info":{"author":"xcode","version":1}}\n')
    return catalog


def sign(path, identity, entitlements=None):
    command = ['codesign', '--force', '--sign', identity, '--timestamp=none', '--generate-entitlement-der']
    if entitlements:
        command += ['--entitlements', str(entitlements)]
    run(*command, path)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--build', type=Path, default=ROOT / 'out/build/ios')
    parser.add_argument('--output', type=Path, default=ROOT / 'out/ios/FreeRidersRecompiled.ipa')
    parser.add_argument('--bundle-id', default='com.devz.freeridersrecompiled')
    parser.add_argument('--display-name', default='Free Riders')
    parser.add_argument('--version', default='0.9.0')
    parser.add_argument('--build-number', default='1')
    parser.add_argument('--identity', default='-', help='codesign identity; "-" signs ad hoc')
    parser.add_argument('--profile', type=Path, help='embedded.mobileprovision for a device build')
    parser.add_argument('--entitlements', type=Path, default=IOS / 'FreeRidersRecompiled.entitlements')
    parser.add_argument('--launcher-only', action='store_true',
                        help='package without the game library (to try the launcher)')
    arguments = parser.parse_args()

    launcher = arguments.build / f'{EXECUTABLE}.app' / EXECUTABLE
    sdl = arguments.build / 'tools/SDL/libSDL2-2.0.0.dylib'
    game = arguments.build / 'FreeRidersGame.dylib'
    required = [launcher, sdl, DEPENDENCIES / 'MoltenVK.framework/MoltenVK', DEPENDENCIES / 'shaders.pack']
    if not arguments.launcher_only:
        required.append(game)
    missing = [str(p) for p in required if not p.exists()]
    if missing:
        sys.exit('package_ios: missing ' + ', '.join(missing) +
                 '\n(build the iOS targets and run scripts/fetch_ios_dependencies.py first)')

    with tempfile.TemporaryDirectory() as temporary:
        work = Path(temporary)
        app = work / 'Payload' / f'{EXECUTABLE}.app'
        frameworks = app / 'Frameworks'
        frameworks.mkdir(parents=True)
        shutil.copy2(launcher, app / EXECUTABLE)
        shutil.copy2(sdl, frameworks / sdl.name)
        if not arguments.launcher_only:
            shutil.copy2(game, frameworks / game.name)
        shutil.copytree(DEPENDENCIES / 'MoltenVK.framework', frameworks / 'MoltenVK.framework')
        for name in ('shaders.pack', 'pipelines-vulkan.manifest'):
            if (DEPENDENCIES / name).exists():
                shutil.copy2(DEPENDENCIES / name, app / name)
        fonts = app / 'fonts'
        fonts.mkdir()
        for font in (DEPENDENCIES / 'fonts').glob('*.ttf'):
            shutil.copy2(font, fonts / font.name)
        licenses = app / 'licenses'
        licenses.mkdir()
        shutil.copy2(ROOT / 'COPYING', licenses / 'FreeRidersRecompiled-GPL-3.0.txt')
        shutil.copy2(ROOT / 'THIRD_PARTY.md', licenses / 'THIRD_PARTY.md')
        shutil.copy2(DEPENDENCIES / 'MoltenVK-LICENSE.txt', licenses / 'MoltenVK-Apache-2.0.txt')
        shutil.copy2(DEPENDENCIES / 'fonts/LICENSE', licenses / 'Roboto-Apache-2.0.txt')
        for source, name in ((ROOT / 'tools/SDL/LICENSE.txt', 'SDL-zlib.txt'),
                             (ROOT / 'tools/Plume/LICENSE', 'Plume-MIT.txt'),
                             (ROOT / 'tools/imgui/LICENSE.txt', 'DearImGui-MIT.txt'),
                             (ROOT / 'tools/XenonRecomp/LICENSE.md', 'XenonRecomp-MIT.md'),
                             (ROOT / 'tools/XenosRecomp/LICENSE.md', 'XenosRecomp-MIT.md')):
            if source.exists():
                shutil.copy2(source, licenses / name)

        catalog = build_icon(work)
        partial = work / 'assets.plist'
        run('xcrun', 'actool', '--compile', app, '--platform', 'iphoneos', '--minimum-deployment-target', MINIMUM_OS,
            '--app-icon', 'AppIcon', '--output-partial-info-plist', partial, '--target-device', 'iphone',
            '--target-device', 'ipad', '--output-format', 'human-readable-text', '--notices', '--warnings',
            catalog, stdout=subprocess.DEVNULL)
        info = info_plist(arguments)
        info.update(plistlib.loads(partial.read_bytes()))
        (app / 'Info.plist').write_bytes(plistlib.dumps(info))
        (app / 'PkgInfo').write_text('APPL????')
        if arguments.profile:
            shutil.copy2(arguments.profile, app / 'embedded.mobileprovision')

        # Inner code first, then the app with its entitlements.
        for binary in [frameworks / sdl.name, frameworks / 'MoltenVK.framework'] + \
                      ([] if arguments.launcher_only else [frameworks / game.name]):
            sign(binary, arguments.identity)
        sign(app, arguments.identity, arguments.entitlements)

        arguments.output.parent.mkdir(parents=True, exist_ok=True)
        if arguments.output.exists():
            arguments.output.unlink()
        with zipfile.ZipFile(arguments.output, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as ipa:
            for path in sorted((work / 'Payload').rglob('*')):
                relative = path.relative_to(work)
                if path.is_dir():
                    continue
                info_entry = zipfile.ZipInfo.from_file(path, str(relative))
                info_entry.compress_type = zipfile.ZIP_DEFLATED
                with open(path, 'rb') as source:
                    ipa.writestr(info_entry, source.read(), compresslevel=9)
        app_copy = arguments.output.with_suffix('.app')
        if app_copy.exists():
            shutil.rmtree(app_copy)
        shutil.copytree(app, app_copy, symlinks=True)
    print(f'{arguments.output} ({arguments.output.stat().st_size // 1048576} MB), app in {app_copy}')


if __name__ == '__main__':
    main()
