#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Check or refresh the current release references in the player README."""
import argparse
import re

from mobile_release import ROOT, public_artifact_name, public_tag, read_manifest


RELEASES = 'https://github.com/arewhyand/white-album-2-mobile-port/releases'
VERSION = r'\d+\.\d+\.\d+'


def current_readme(text, release):
    tag = public_tag(release)
    download = f'{RELEASES}/download/{tag}'
    urls = {
        'wa2-ios': f'{download}/{public_artifact_name("ios", release)}',
        'wa2-android': f'{download}/{public_artifact_name("android", release)}',
        'wa2-release': f'{RELEASES}/tag/{tag}',
        'wa2-checksums': f'{download}/SHA256SUMS.txt',
        'wa2-ffmpeg': f'{download}/{release["ffmpeg_source"]}',
    }

    def replace_once(pattern, value, label):
        nonlocal text
        text, count = re.subn(pattern, lambda _: value, text, flags=re.MULTILINE)
        if count != 1:
            raise ValueError(f'Expected one {label} in README.md, found {count}.')

    for label, url in urls.items():
        if f'][{label}]' not in text:
            raise ValueError(f'Missing [{label}] link in README.md.')
        replace_once(rf'^\[{label}\]:[^\r\n]*', f'[{label}]: {url}', f'[{label}] reference')

    version = f'{release["version"]} Build {release["build"]}'
    replace_once(rf'(?<=\[iOS IPA for ){VERSION} Build \d+(?=\]\[wa2-ios\])', version, 'iOS version label')
    replace_once(rf'(?<=\*\*Android ){VERSION} Build \d+(?=\*\*)', version, 'Android version label')
    ffmpeg_version = release['ffmpeg_source'].removeprefix('ffmpeg-').removesuffix('.tar.xz')
    replace_once(rf'(?<=The iOS app uses FFmpeg ){VERSION}(?= under )', ffmpeg_version, 'FFmpeg version label')
    return text


def update(root, write=False):
    file = root / 'README.md'
    original = file.read_bytes()
    result = current_readme(original.decode('utf-8'), read_manifest(root)).encode('utf-8')
    if result != original:
        if not write:
            raise ValueError('The README release links are stale. Run python tools/release_links.py sync.')
        file.write_bytes(result)


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('command', choices=('check', 'sync'))
    args = parser.parse_args()
    try:
        update(ROOT, write=args.command == 'sync')
    except (ValueError, OSError) as error:
        parser.exit(1, f'{error}\n')
