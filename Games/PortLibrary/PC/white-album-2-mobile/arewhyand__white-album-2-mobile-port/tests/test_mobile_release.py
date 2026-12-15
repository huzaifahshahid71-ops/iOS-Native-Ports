import json
from pathlib import Path
import shutil
import struct
import subprocess
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch
import zipfile

from tools import mobile_release


ROOT = Path(__file__).resolve().parents[1]


class MobileReleaseTests(unittest.TestCase):
    def setUp(self):
        temporary = tempfile.TemporaryDirectory()
        self.addCleanup(temporary.cleanup)
        self.root = Path(temporary.name)
        for name in (mobile_release.MANIFEST, mobile_release.PRESETS):
            destination = self.root / name
            destination.parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(ROOT / name, destination)

    def test_one_version_update_syncs_only_the_mobile_presets(self):
        presets = self.root / 'export_presets.cfg'
        before = mobile_release.read_presets(presets.read_text(encoding='utf-8'))
        manifest = self.root / mobile_release.MANIFEST
        release = mobile_release.read_manifest(self.root)
        release.update(version='0.5.0', build=62)
        manifest.write_text(json.dumps(release), encoding='utf-8')
        with self.assertRaisesRegex(ValueError, 'differs from'):
            mobile_release.check(self.root)
        mobile_release.sync(self.root)
        self.assertEqual(mobile_release.check(self.root), release)
        after = mobile_release.read_presets(presets.read_text(encoding='utf-8'))
        mac = mobile_release.named_preset(before, 'macOS')
        self.assertEqual(dict(before[mac]), dict(after[mac]))
        ios = mobile_release.named_preset(before, 'iOS')
        for key in ('application/bundle_identifier', 'application/app_store_team_id', 'custom_template/release'):
            self.assertEqual(before[ios][key], after[ios][key])

    def test_package_check_requires_index_and_rejects_instructions(self):
        filename = self.root / 'WA2-Mobile.ipa'
        index = b'shared chapter index'
        with zipfile.ZipFile(filename, 'w') as archive:
            archive.writestr('Payload/WA2.app/Frameworks/wa2.framework/wa2', b'executable' + index)
            archive.writestr('Payload/WA2.app/THIRD_PARTY_LICENSES.txt', b'license')
        mobile_release.check_player_package(filename, index)
        with self.assertRaisesRegex(ValueError, 'shared chapter index'):
            mobile_release.check_player_package(filename, b'different index')
        with zipfile.ZipFile(filename, 'a') as archive:
            archive.writestr('Payload/WA2.app/mobile_release.json', b'development manifest')
        with self.assertRaisesRegex(ValueError, 'development material'):
            mobile_release.check_player_package(filename, index)

    def test_universal_apk_checks_the_index_in_each_runtime(self):
        filename = self.root / 'WA2-Mobile.apk'
        index = b'shared chapter index'
        for arm32_payload in (index, b'missing index'):
            with self.subTest(arm32_payload=arm32_payload):
                with zipfile.ZipFile(filename, 'w') as archive:
                    archive.writestr('assets/.godot/mono/publish/arm64/wa2.dll', index)
                    archive.writestr('assets/.godot/mono/publish/arm32/wa2.dll', arm32_payload)
                if arm32_payload == index:
                    mobile_release.check_player_package(filename, index)
                else:
                    with self.assertRaisesRegex(ValueError, 'shared chapter index'):
                        mobile_release.check_player_package(filename, index)

    def test_ios_checks_resources_inside_the_godot_pack(self):
        filename = self.root / 'WA2-Mobile.ipa'
        for path, rejected in [('scene/Launcher.tscn', False), ('tools/mobile_release.json', True)]:
            with self.subTest(path=path):
                name = path.encode()
                name += b'\0' * (-len(name) % 4)
                pack = struct.pack('<4s5I2Q', b'GDPC', 3, 4, 5, 1, 2, 112, 112) + bytes(72)
                pack += struct.pack('<II', 1, len(name)) + name + bytes(36)
                with zipfile.ZipFile(filename, 'w', zipfile.ZIP_DEFLATED) as archive:
                    archive.writestr('Payload/WA2.app/WA2.pck', pack)
                if rejected:
                    with self.assertRaisesRegex(ValueError, 'tools/mobile_release.json'):
                        mobile_release.check_player_package(filename)
                else:
                    mobile_release.check_player_package(filename)

    def test_release_rejects_packages_from_different_source_revisions(self):
        inputs = dict(mobile_release.read_manifest(self.root), revision='a' * 40)
        filename = self.root / mobile_release.artifact_name('android', inputs)
        with zipfile.ZipFile(filename, 'w') as archive:
            archive.writestr('AndroidManifest.xml', b'manifest')
        digest = mobile_release.sha256(filename)
        receipt = dict(inputs, platform='android', artifact=filename.name, sha256=digest)
        record = self.root / mobile_release.RECEIPT
        record.write_text(json.dumps(receipt), encoding='utf-8')
        self.assertEqual(mobile_release.input_package(self.root, 'android', inputs), (filename, digest))
        receipt['revision'] = 'b' * 40
        record.write_text(json.dumps(receipt), encoding='utf-8')
        with self.assertRaisesRegex(ValueError, 'different mobile release inputs'):
            mobile_release.input_package(self.root, 'android', inputs)

    def test_assembly_stages_only_phone_packages_and_publishable_support_files(self):
        def git(*args):
            return subprocess.check_output(['git', *args], cwd=self.root, text=True).strip()
        git('init', '--quiet')
        git('add', 'tools/mobile_release.json', 'export_presets.cfg')
        git('-c', 'user.name=Test', '-c', 'user.email=test@example.invalid', 'commit', '-qm', 'fixture')
        revision = git('rev-parse', 'HEAD')
        source = self.root / 'ffmpeg.tar.xz'
        signature = self.root / 'ffmpeg.tar.xz.asc'
        source.write_bytes(b'FFmpeg source fixture')
        signature.write_bytes(b'FFmpeg signature fixture')
        inputs = dict(mobile_release.read_manifest(self.root), revision=revision,
                      ffmpeg_sha256=mobile_release.sha256(source),
                      ffmpeg_signature_sha256=mobile_release.sha256(signature))
        for platform in ('ios', 'android'):
            folder = self.root / platform
            folder.mkdir()
            filename = folder / mobile_release.artifact_name(platform, inputs)
            with zipfile.ZipFile(filename, 'w') as archive:
                archive.writestr('fixture.bin', b'application package')
            receipt = dict(inputs, platform=platform, artifact=filename.name, sha256=mobile_release.sha256(filename))
            (folder / mobile_release.RECEIPT).write_text(json.dumps(receipt), encoding='utf-8')
            (folder / 'emulator.apk').write_bytes(b'local QA')
        output = self.root / 'public'
        args = SimpleNamespace(ios=self.root / 'ios', android=self.root / 'android', output=output,
                               ffmpeg_source=source, ffmpeg_signature=signature)
        with patch.object(mobile_release, 'shared_inputs', return_value=(inputs, inputs)), patch.object(mobile_release, 'ROOT', self.root):
            mobile_release.assemble(args)
        expected = {mobile_release.public_artifact_name(platform, inputs) for platform in ('ios', 'android', 'source')}
        expected.update({'SHA256SUMS.txt', inputs['ffmpeg_source'], inputs['ffmpeg_source'] + '.asc'})
        self.assertEqual({path.name for path in output.iterdir()}, expected)
        args.assets = output
        archive = output / mobile_release.public_artifact_name('source', inputs)
        with zipfile.ZipFile(archive) as z:
            self.assertEqual(z.comment.decode(), revision)
            entries = [name for name in z.namelist() if not name.endswith('/')]
            self.assertEqual(len(entries), 2, entries)  # no untracked inputs or receipts
        with patch.object(mobile_release, 'ROOT', self.root):
            self.assertEqual(set(mobile_release.verify_public_files(args, inputs, revision)), expected)
            extra = output / mobile_release.RECEIPT
            extra.write_text('{}')
            with self.assertRaisesRegex(ValueError, 'exactly the six'):
                mobile_release.verify_public_files(args, inputs, revision)
            extra.unlink()
            with zipfile.ZipFile(archive, 'a') as z:
                z.writestr('local-private-file', b'extra')
            with self.assertRaisesRegex(ValueError, 'Source archive'):
                mobile_release.verify_public_files(args, inputs, revision)


if __name__ == '__main__':
    unittest.main()
