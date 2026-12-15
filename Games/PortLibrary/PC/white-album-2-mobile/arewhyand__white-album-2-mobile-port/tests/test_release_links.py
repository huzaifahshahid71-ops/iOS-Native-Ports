# SPDX-License-Identifier: Apache-2.0
import json
from pathlib import Path
import shutil
import sys
import tempfile
import unittest

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / 'tools'))
import mobile_release
import release_links


class ReadmeReleaseLinks(unittest.TestCase):
    def test_checked_in_readme_matches_manifest(self):
        release_links.update(ROOT)

    def test_version_bump_changes_only_release_fields(self):
        with tempfile.TemporaryDirectory() as folder:
            root = Path(folder)
            manifest = root / mobile_release.MANIFEST
            manifest.parent.mkdir()
            shutil.copyfile(ROOT / mobile_release.MANIFEST, manifest)
            release = mobile_release.read_manifest(root)
            release.update(version='1.2.3', build=914, ffmpeg_source='ffmpeg-8.0.1.tar.xz')
            manifest.write_text(json.dumps(release), encoding='utf-8')
            file = root / 'README.md'
            original = (ROOT / 'README.md').read_text(encoding='utf-8')
            history = '\nAn older post: [original release](https://example.com/v0.4.0-build.61/WA2-Mobile.ipa).\n'
            original = (original + history).replace('\n', '\r\n').encode()
            file.write_bytes(original)
            with self.assertRaisesRegex(ValueError, 'stale'):
                release_links.update(root)
            self.assertEqual(original, file.read_bytes())
            release_links.update(root, write=True)
            revised = file.read_bytes()
            for suffix in (b'WA2-Mobile-1.2.3-build914.ipa', b'WA2-Mobile-1.2.3-build914.apk',
                           b'ffmpeg-8.0.1.tar.xz', b'SHA256SUMS.txt'):
                self.assertIn(b'/download/v1.2.3-build.914/' + suffix + b'\r\n', revised)
            self.assertIn(b'/tag/v1.2.3-build.914\r\n', revised)
            self.assertIn(b'iOS IPA for 1.2.3 Build 914', revised)
            self.assertIn(b'**Android 1.2.3 Build 914**', revised)
            self.assertIn(b'FFmpeg 8.0.1 under', revised)
            self.assertTrue(revised.endswith(history.replace('\n', '\r\n').encode()))
            self.assertEqual(original.count(b'\r\n'), revised.count(b'\r\n'))
            release_links.update(root)
            release_links.update(root, write=True)
            self.assertEqual(revised, file.read_bytes())

    def test_reports_lost_references_without_recreating_prose(self):
        readme = (ROOT / 'README.md').read_text(encoding='utf-8')
        release = mobile_release.read_manifest(ROOT)
        with self.assertRaisesRegex(ValueError, 'wa2-ios'):
            release_links.current_readme(readme.replace('[wa2-ios]:', '[missing]:'), release)
        with self.assertRaisesRegex(ValueError, 'wa2-android'):
            release_links.current_readme(readme.replace('][wa2-android]', ']'), release)
