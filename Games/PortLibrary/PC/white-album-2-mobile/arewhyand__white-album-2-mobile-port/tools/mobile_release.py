#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Build iOS and Android from one release revision and stage the public packages."""
import argparse
import configparser
import hashlib
import json
import os
from pathlib import Path, PurePosixPath
import re
import shutil
import struct
import subprocess
import sys
import tempfile
import zipfile


ROOT = Path(__file__).resolve().parents[1]
MANIFEST = Path('tools/mobile_release.json')
PRESETS = Path('export_presets.cfg')
CHAPTER_INDEX = Path('assets/metadata/chapter-addresses.json.gz')
RECEIPT = 'release-inputs.json'
PUBLIC_REPOSITORY = 'arewhyand/white-album-2-mobile-port'


def read_manifest(root=ROOT):
    with (root / MANIFEST).open(encoding='utf-8') as stream:
        data = json.load(stream)
    if not re.fullmatch(r'[0-9]+\.[0-9]+\.[0-9]+', data['version']):
        raise ValueError('Use a three-part numeric mobile version.')
    if type(data['build']) is not int or not 1 <= data['build'] <= 2_100_000_000:
        raise ValueError('Use a positive Android-compatible mobile build number.')
    for field in ('chapter_index_sha256', 'ffmpeg_sha256', 'ffmpeg_signature_sha256'):
        if not re.fullmatch(r'[0-9a-f]{64}', data[field]):
            raise ValueError(f'{field} must be a SHA-256 digest.')
    if not re.fullmatch(r'ffmpeg-[0-9]+\.[0-9]+\.[0-9]+\.tar\.xz', data['ffmpeg_source']):
        raise ValueError('Use the upstream FFmpeg release archive filename.')
    return data


def read_presets(text):
    config = configparser.ConfigParser(interpolation=None)
    config.optionxform = str
    config.read_string(text)
    return config


def named_preset(config, name):
    matches = [section for section in config if re.fullmatch(r'preset\.\d+', section)
               and config[section].get('name') == json.dumps(name)]
    if len(matches) != 1:
        raise ValueError(f'Expected exactly one Godot preset named {name}.')
    return matches[0] + '.options'


def version_fields(config, release):
    android = {'version/name': json.dumps(release['version']), 'version/code': str(release['build']),
               'package/unique_name': json.dumps(release['package_id'])}
    ios = {'application/short_version': json.dumps(release['version']),
           'application/version': json.dumps(str(release['build'])),
           'application/bundle_identifier': json.dumps(release['package_id'])}
    return {named_preset(config, 'Android'): android,
            named_preset(config, 'Android Emulator'): android,
            named_preset(config, 'iOS'): ios}


def check(root=ROOT):
    release = read_manifest(root)
    config = read_presets((root / PRESETS).read_text(encoding='utf-8'))
    for section, fields in version_fields(config, release).items():
        for key, expected in fields.items():
            if config[section].get(key) != expected:
                raise ValueError(f'{section} {key} differs from {MANIFEST}; run mobile_release.py sync.')
    return release


def sync(root=ROOT):
    release = read_manifest(root)
    filename = root / PRESETS
    text = filename.read_text(encoding='utf-8')
    config = read_presets(text)
    fields = version_fields(config, release)
    identities = ('application/bundle_identifier', 'package/unique_name')
    for header, options in fields.items():
        for key in options.keys() & set(identities):
            if config[header].get(key) != options[key]:
                raise ValueError(f'{header} {key} does not match the shared app identity.')
    sections = re.split(r'(?m)(?=^\[preset\.\d+(?:\.options)?\]$)', text)
    for index, section in enumerate(sections):
        header = section.split('\n', 1)[0].strip('[]')
        for key, value in fields.get(header, {}).items():
            if key in identities:
                continue
            section, count = re.subn(rf'(?m)^{re.escape(key)}=.*$', lambda _: f'{key}={value}', section)
            if count != 1:
                raise ValueError(f'Expected one {key} in {header}.')
        sections[index] = section
    updated = ''.join(sections)
    if updated != text:
        filename.write_text(updated, encoding='utf-8', newline='\n')
    check(root)


def sha256(filename):
    digest = hashlib.sha256()
    with filename.open('rb') as stream:
        for chunk in iter(lambda: stream.read(1024 * 1024), b''):
            digest.update(chunk)
    return digest.hexdigest()


def require_digest(filename, expected):
    if sha256(filename) != expected:
        raise ValueError(f'{filename.name} differs from the shared mobile release input.')


def source_revision(reference):
    def git(*args):
        return subprocess.check_output(['git', *args], cwd=ROOT, text=True).strip()

    revision = git('rev-parse', '--verify', '--end-of-options', reference + '^{commit}')
    if revision != git('rev-parse', 'HEAD') or git('status', '--porcelain'):
        raise ValueError('Use a clean worktree checked out at the requested release revision.')
    return revision


def artifact_name(platform, release):
    if platform == 'ios':
        return 'WA2-Mobile.ipa'
    return f'WA2-Mobile-{release["version"]}-build{release["build"]}-Android.apk'


def public_tag(release):
    return f'v{release["version"]}-build.{release["build"]}'


def public_artifact_name(platform, release):
    basename = f'WA2-Mobile-{release["version"]}-build{release["build"]}'
    return basename + {'ios': '.ipa', 'android': '.apk', 'source': '-source.zip'}[platform]


def packed_resource_names(stream, size):
    # Godot 4.5 stores the file directory after the resource data in a v3 PCK.
    header = stream.read(40)
    if len(header) != 40:
        raise ValueError('Truncated Godot pack header.')
    magic, version, _, _, _, flags, _, directory = struct.unpack('<4s5I2Q', header)
    if magic != b'GDPC' or version != 3 or flags & 1 or not 40 <= directory <= size - 4:
        raise ValueError('Cannot inspect the Godot resource directory.')
    stream.seek(directory)
    count, = struct.unpack('<I', stream.read(4))
    for _ in range(count):
        length = stream.read(4)
        if len(length) != 4:
            raise ValueError('Truncated Godot resource directory.')
        length, = struct.unpack('<I', length)
        if not 0 < length <= 65536 or length + 36 > size - stream.tell():
            raise ValueError('Invalid Godot resource directory entry.')
        yield stream.read(length).rstrip(b'\0').decode('utf-8')
        stream.read(36)  # Offset, size, MD5 and file flags.


def check_player_package(filename, chapter_index=None):
    private_dirs = {'.claude', '.codex', '.cursor', 'docs', 'tests', 'tools'}
    private_names = {'agents.md', 'claude.md', 'skill.md', 'copilot-instructions.md', MANIFEST.name, RECEIPT}
    def check_path(name):
        path = PurePosixPath(name.lower())
        if path.parts and (private_dirs.intersection(path.parts[:-1]) or path.name in private_names
                           or path.suffix in {'.md', '.rst', '.docx', '.pdf'}):
            raise ValueError(f'{filename.name} contains development material: {name}')

    with zipfile.ZipFile(filename) as archive:
        for item in archive.infolist():
            check_path(item.filename)
            if filename.suffix == '.ipa' and item.filename.endswith('.pck'):
                with archive.open(item) as stream:
                    for name in packed_resource_names(stream, item.file_size):
                        check_path(name)
        if chapter_index is not None:
            suffix = '/wa2.dll' if filename.suffix == '.apk' else '/wa2.framework/wa2'
            runtimes = [name for name in archive.namelist() if name.lower().endswith(suffix)]
            if (not runtimes or (filename.suffix == '.ipa' and len(runtimes) != 1)
                    or any(chapter_index not in archive.read(runtime) for runtime in runtimes)):
                raise ValueError(f'{filename.name} does not embed the shared chapter index.')


def shared_inputs(args):
    release = check()
    revision = source_revision(args.revision)
    require_digest(args.ffmpeg_source, release['ffmpeg_sha256'])
    return release, {'revision': revision, **release}


def build(args):
    release, inputs = shared_inputs(args)
    if args.platform == 'ios' and sys.platform != 'darwin':
        raise ValueError('The iOS package requires the existing Apple Silicon/Xcode host.')
    require_digest(args.chapter_index, release['chapter_index_sha256'])
    output = args.output.resolve()
    if output.exists() or output.is_relative_to(ROOT) and not output.is_relative_to(ROOT / 'build/mobile'):
        raise ValueError('Choose a new output directory outside the checkout or under build/mobile.')
    index = ROOT / CHAPTER_INDEX
    if index.exists():
        require_digest(index, release['chapter_index_sha256'])
    else:
        index.parent.mkdir(parents=True, exist_ok=True)
        with tempfile.TemporaryDirectory(dir=index.parent) as temporary:
            staged_index = Path(temporary) / index.name
            shutil.copyfile(args.chapter_index, staged_index)
            require_digest(staged_index, release['chapter_index_sha256'])
            staged_index.replace(index)
    output.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=output.parent) as temporary:
        folder = Path(temporary) / 'package'
        folder.mkdir()
        package = folder / artifact_name(args.platform, release)
        export_package(args, package)
        require_digest(index, release['chapter_index_sha256'])
        check_player_package(package, index.read_bytes())
        source_revision(inputs['revision'])
        receipt = dict(inputs, platform=args.platform, artifact=package.name, sha256=sha256(package))
        (folder / RECEIPT).write_text(json.dumps(receipt, indent=2) + '\n', encoding='utf-8')
        folder.rename(output)
    print(output)


def export_package(args, package):
    if args.platform == 'android':
        command = [sys.executable, 'tools/build_android.py', '--release', '--output', str(package)]
        for option in ('godot', 'dotnet', 'java', 'sdk', 'templates', 'state', 'previous_apk'):
            command.extend(['--' + option.replace('_', '-'), str(getattr(args, option).resolve())])
        subprocess.run(command, cwd=ROOT, check=True)
    else:
        env = dict(os.environ, GODOT=str(args.godot.resolve()), FFMPEG_SOURCE=str(args.ffmpeg_source.resolve()),
                   SKIP_MACOS='1', SKIP_TVOS='1')
        subprocess.run(['bash', 'tools/build_release.sh'], cwd=ROOT, env=env, check=True)
        shutil.copyfile(ROOT / 'build/release/WA2-iPhone-iPad.ipa', package)


def input_package(folder, platform, inputs):
    receipt = json.loads((folder / RECEIPT).read_text(encoding='utf-8'))
    if receipt.get('platform') != platform or any(receipt.get(key) != value for key, value in inputs.items()):
        raise ValueError(f'{platform} package was built with different mobile release inputs.')
    name = artifact_name(platform, inputs)
    if receipt.get('artifact') != name:
        raise ValueError(f'Unexpected {platform} package filename.')
    package = folder / name
    require_digest(package, receipt['sha256'])
    check_player_package(package)
    return package, receipt['sha256']


def source_archive(path, revision):
    # git archive reads the commit, never local SDKs, signing keys or game data.
    prefix = path.name.removesuffix('-source.zip') + '/'
    # Stored entries and UTC timestamps make verification independent of the
    # assembly host's compression library and local time zone.
    subprocess.run(['git', '-c', 'core.autocrlf=false', 'archive', '-0', '--format=zip', '--prefix=' + prefix,
                    '--output=' + str(path.resolve()), revision], cwd=ROOT, env=dict(os.environ, TZ='UTC'), check=True)
    with zipfile.ZipFile(path) as archive:
        for member in archive.namelist():
            entry = PurePosixPath(member.lower())
            if (entry.suffix in {'.p12', '.p8', '.pfx', '.pem', '.key', '.jks', '.keystore', '.mobileprovision',
                                 '.pak', '.wa2save', '.sav', '.ipa', '.apk'}
                    or entry.name in {RECEIPT, 'chapter-addresses.json.gz', '.env', 'credentials.json'}
                    or {'secrets', '.git', '.codex', '.claude'}.intersection(entry.parts)):
                raise ValueError(f'Source archive contains a private release input: {member}')


def checksum_list(digests):
    return ''.join(f'{digests[name]}  {name}\n' for name in sorted(digests)).encode('ascii')


def assemble(args):
    release, inputs = shared_inputs(args)
    require_digest(args.ffmpeg_signature, release['ffmpeg_signature_sha256'])
    artifacts = {public_artifact_name(platform, release): input_package(getattr(args, platform), platform, inputs)
                 for platform in ('ios', 'android')}
    artifacts[release['ffmpeg_source']] = (args.ffmpeg_source, release['ffmpeg_sha256'])
    artifacts[release['ffmpeg_source'] + '.asc'] = (args.ffmpeg_signature, release['ffmpeg_signature_sha256'])
    destination = args.output.resolve()
    if destination.exists():
        raise ValueError('Choose a new directory for the public release files.')
    destination.parent.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory(dir=destination.parent) as temporary:
        stage = Path(temporary) / 'assets'
        stage.mkdir()
        for name, (origin, expected) in artifacts.items():
            shutil.copyfile(origin, stage / name)
            require_digest(stage / name, expected)
        source = stage / public_artifact_name('source', release)
        source_archive(source, inputs['revision'])
        digests = {name: expected for name, (_, expected) in artifacts.items()}
        digests[source.name] = sha256(source)
        (stage / 'SHA256SUMS.txt').write_bytes(checksum_list(digests))
        stage.rename(destination)
    print(destination)


def verify_public_files(args, release, revision):
    folder = args.assets.resolve()
    inputs = dict(release, revision=revision)
    digests = {public_artifact_name(platform, release): input_package(getattr(args, platform), platform, inputs)[1]
               for platform in ('ios', 'android')}
    ffmpeg = release['ffmpeg_source']
    digests.update({ffmpeg: release['ffmpeg_sha256'], ffmpeg + '.asc': release['ffmpeg_signature_sha256']})
    source = public_artifact_name('source', release)
    expected = {*digests, source, 'SHA256SUMS.txt'}
    if {p.name for p in folder.iterdir()} != expected or any(
            p.is_symlink() or not p.is_file() for p in folder.iterdir()):
        raise ValueError('The public folder must contain exactly the six assembled release files.')
    for name, expected_hash in digests.items():
        require_digest(folder / name, expected_hash)
    with tempfile.TemporaryDirectory() as temporary:
        reference = Path(temporary) / source
        source_archive(reference, revision)
        digests[source] = sha256(reference)
    if sha256(folder / source) != digests[source]:
        raise ValueError('Source archive does not match the requested Git revision.')
    checksums = folder / 'SHA256SUMS.txt'
    if checksums.read_bytes() != checksum_list(digests):
        raise ValueError('SHA256SUMS.txt does not match the verified release files.')
    digests[checksums.name] = sha256(checksums)
    return digests


def gh(*args):
    return subprocess.check_output(['gh', *args], cwd=ROOT, env=dict(os.environ, GH_HOST='github.com'),
                                   text=True, encoding='utf-8').strip()


def remote_release(tag):
    # Listing explicitly distinguishes a missing release from an auth or network failure.
    result = gh('api', '--paginate', f'repos/{PUBLIC_REPOSITORY}/releases?per_page=100',
                '--jq', f'.[] | select(.tag_name == "{tag}")')
    return json.loads(result) if result else None


def publish(args):
    release = check()
    revision = source_revision(args.revision)
    hashes = verify_public_files(args, release, revision)
    tag = public_tag(release)
    if not args.notes.read_text(encoding='utf-8').strip():
        raise ValueError('Release notes are empty.')
    if args.dry_run:
        print(f'Verified {tag} from {revision} for {PUBLIC_REPOSITORY}:', *sorted(hashes), sep='\n')
        return

    api = 'repos/' + PUBLIC_REPOSITORY
    draft = remote_release(tag)
    if draft and (not draft['draft'] or draft['target_commitish'] != revision):
        raise ValueError(f'{tag} already exists as a published release or a draft for another revision.')
    if gh('api', f'{api}/compare/{revision}...main', '--jq', '.status') not in ('ahead', 'identical'):
        raise ValueError('The release revision must have been integrated into public main.')
    ref = f'refs/tags/{tag}'
    refs = json.loads(gh('api', f'{api}/git/matching-refs/tags/{tag}'))
    if any(entry['ref'] == ref for entry in refs):
        if gh('api', f'{api}/commits/{tag}', '--jq', '.sha') != revision:
            raise ValueError(f'Tag {tag} points to a different revision.')
    else:
        gh('api', '--method', 'POST', f'{api}/git/refs', '-f', f'ref={ref}', '-f', f'sha={revision}')
    repo = ('--repo', PUBLIC_REPOSITORY)
    if not draft:
        gh('release', 'create', tag, *repo, '--draft', '--verify-tag', '--target', revision,
           '--title', f'WHITE ALBUM 2 Mobile {release["version"]} · Build {release["build"]}',
           '--notes-file', str(args.notes.resolve()))
        draft = remote_release(tag)
    if not draft or not draft['draft'] or draft['target_commitish'] != revision:
        raise ValueError('Could not verify the release draft.')
    uploaded = {item['name']: item.get('digest') for item in draft['assets']}
    expected = {name: 'sha256:' + digest for name, digest in hashes.items()}
    if any(expected.get(name) != digest or not digest for name, digest in uploaded.items()):
        raise ValueError('The draft contains an unexpected or incomplete asset. Inspect the draft before retrying.')
    missing = sorted(expected.keys() - uploaded.keys())
    if missing:
        gh('release', 'upload', tag, *repo, *(str((args.assets / name).resolve()) for name in missing))
    verified = json.loads(gh('api', f'{api}/releases/{draft["id"]}'))
    if (not verified['draft'] or verified['tag_name'] != tag or verified['target_commitish'] != revision
            or {a['name']: a.get('digest') for a in verified['assets']} != expected):
        raise ValueError('Draft verification failed. Inspect its files before publishing.')
    print(gh('release', 'edit', tag, *repo, '--draft=false', '--notes-file', str(args.notes.resolve())))


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    commands = parser.add_subparsers(dest='command', required=True)
    commands.add_parser('check', help='Verify that the Godot mobile export presets match the manifest')
    commands.add_parser('sync', help='Update mobile export fields from the manifest')
    publication = commands.add_parser('publish', help='Verify and publish an assembled public release')
    publication.add_argument('--revision', required=True)
    for option in ('assets', 'ios', 'android', 'notes'):
        publication.add_argument('--' + option, required=True, type=Path)
    publication.add_argument('--dry-run', action='store_true', help='Verify locally without contacting GitHub')
    for platform in ('ios', 'android', 'assemble'):
        command = commands.add_parser(platform)
        command.add_argument('--revision', required=True)
        command.add_argument('--ffmpeg-source', required=True, type=Path)
        command.add_argument('--output', required=True, type=Path)
        if platform == 'assemble':
            for option in ('ios', 'android', 'ffmpeg-signature'):
                command.add_argument('--' + option, required=True, type=Path)
        else:
            command.add_argument('--chapter-index', required=True, type=Path)
            command.add_argument('--godot', required=True, type=Path)
            if platform == 'android':
                for option in ('dotnet', 'java', 'sdk', 'templates', 'state', 'previous-apk'):
                    command.add_argument('--' + option, required=True, type=Path)
            command.set_defaults(platform=platform)
    args = parser.parse_args()
    try:
        if args.command == 'check':
            release = check()
            print(f'Mobile {release["version"]} Build {release["build"]}: export presets match.')
        elif args.command == 'sync':
            sync()
        elif args.command == 'assemble':
            assemble(args)
        elif args.command == 'publish':
            publish(args)
        else:
            build(args)
    except (OSError, KeyError, ValueError, subprocess.CalledProcessError, zipfile.BadZipFile) as exc:
        parser.exit(1, f'{exc}\n')


if __name__ == '__main__':
    main()
