"""Fetch what the iOS app carries besides its own code, each download pinned
by SHA-256 and unpacked into tools/ios (ignored by Git):

  MoltenVK.framework   Vulkan on Metal (Plume loads it, patches/plume-ios.patch)
  fonts/               Roboto for the launcher (iOS has no static system faces
                       ImGui can read)
  shaders.pack, pipelines-vulkan.manifest
                       the shaders the game uses, translated, and its pipeline
                       list, from the upstream release whose shader ABI this
                       runtime has (12, Free Riders Recompiled v0.9.0): the
                       phone cannot translate shaders itself

Usage: python3 scripts/fetch_ios_dependencies.py
"""
import hashlib
import io
import shutil
import sys
import tarfile
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DESTINATION = ROOT / 'tools/ios'
MOLTENVK = {
    'version': '1.4.1',
    'url': 'https://github.com/KhronosGroup/MoltenVK/releases/download/v1.4.1/MoltenVK-ios.tar',
    'sha256': '54336b90212c390ed5935c96460aed3bf651ad7d3c0f0e956586ce18e9c0b701',
    'framework': 'MoltenVK/MoltenVK/dynamic/MoltenVK.xcframework/ios-arm64/MoltenVK.framework/',
}
ROBOTO = {
    'version': '2.138',
    'url': 'https://github.com/googlefonts/roboto/releases/download/v2.138/roboto-unhinted.zip',
    'sha256': '70f64c718510a601fbcf752aafe644314dacaeb85474dc689c89787c4a72a728',
    'files': ['Roboto-Regular.ttf', 'Roboto-Medium.ttf', 'Roboto-BlackItalic.ttf', 'LICENSE'],
}
SHADERS = {
    'version': '0.9.0',
    'url': 'https://github.com/YuutaTsubasa/Free-Riders-Recompiled/releases/download/v0.9.0/'
           'FreeRidersRecompiled-0.9.0-linux-x64.tar.gz',
    'sha256': None,  # from the release's SHA256SUMS.txt, read below
    'sums': 'https://github.com/YuutaTsubasa/Free-Riders-Recompiled/releases/download/v0.9.0/SHA256SUMS.txt',
    'files': ['shaders.pack', 'pipelines-vulkan.manifest'],
}


def download(url, sha256):
    with urllib.request.urlopen(url, timeout=600) as response:
        data = response.read()
    digest = hashlib.sha256(data).hexdigest()
    if digest != sha256:
        raise ValueError(f'{url} has SHA-256 {digest}, expected {sha256}')
    return data


def stamp(name):
    return DESTINATION / f'{name}.version'


def current(name, version, paths):
    marker = stamp(name)
    return marker.is_file() and marker.read_text().strip() == version and all(p.exists() for p in paths)


def safe(relative):
    path = Path(relative)
    if path.is_absolute() or '..' in path.parts:
        raise ValueError(f'unsafe archive path: {relative}')
    return path


def fetch_moltenvk():
    framework = DESTINATION / 'MoltenVK.framework'
    if current('moltenvk', MOLTENVK['version'], [framework / 'MoltenVK']):
        return
    data = download(MOLTENVK['url'], MOLTENVK['sha256'])
    shutil.rmtree(framework, ignore_errors=True)
    with tarfile.open(fileobj=io.BytesIO(data)) as archive:
        for member in archive.getmembers():
            if not member.name.startswith(MOLTENVK['framework']) or not member.isfile():
                continue
            target = framework / safe(member.name[len(MOLTENVK['framework']):])
            target.parent.mkdir(parents=True, exist_ok=True)
            with archive.extractfile(member) as source, open(target, 'wb') as out:
                shutil.copyfileobj(source, out)
            if member.mode & 0o111:
                target.chmod(0o755)
        with archive.extractfile('MoltenVK/LICENSE') as source:
            (DESTINATION / 'MoltenVK-LICENSE.txt').write_bytes(source.read())
    stamp('moltenvk').write_text(MOLTENVK['version'] + '\n')


def fetch_roboto():
    fonts = DESTINATION / 'fonts'
    if current('roboto', ROBOTO['version'], [fonts / name for name in ROBOTO['files']]):
        return
    data = download(ROBOTO['url'], ROBOTO['sha256'])
    fonts.mkdir(parents=True, exist_ok=True)
    with zipfile.ZipFile(io.BytesIO(data)) as archive:
        for name in ROBOTO['files']:
            (fonts / name).write_bytes(archive.read(name))
    stamp('roboto').write_text(ROBOTO['version'] + '\n')


def fetch_shaders():
    targets = [DESTINATION / name for name in SHADERS['files']]
    if current('shaders', SHADERS['version'], targets):
        return
    with urllib.request.urlopen(SHADERS['sums'], timeout=120) as response:
        sums = response.read().decode('utf-8')
    archive_name = SHADERS['url'].rsplit('/', 1)[1]
    expected = next((line.split()[0] for line in sums.splitlines() if line.strip().endswith(archive_name)), None)
    if not expected:
        raise ValueError(f'{archive_name} is not listed in the release checksums')
    data = download(SHADERS['url'], expected)
    with tarfile.open(fileobj=io.BytesIO(data), mode='r:gz') as archive:
        for member in archive.getmembers():
            name = member.name.rsplit('/', 1)[-1]
            if member.isfile() and name in SHADERS['files']:
                with archive.extractfile(member) as source:
                    (DESTINATION / name).write_bytes(source.read())
    missing = [p.name for p in targets if not p.exists()]
    if missing:
        raise ValueError(f'the release archive lacks {", ".join(missing)}')
    stamp('shaders').write_text(SHADERS['version'] + '\n')


def main():
    DESTINATION.mkdir(parents=True, exist_ok=True)
    fetch_moltenvk()
    fetch_roboto()
    fetch_shaders()
    print(f'iOS dependencies in {DESTINATION}')


if __name__ == '__main__':
    try:
        main()
    except (OSError, ValueError, tarfile.TarError, zipfile.BadZipFile) as error:
        sys.exit(f'fetch_ios_dependencies: {error}')
