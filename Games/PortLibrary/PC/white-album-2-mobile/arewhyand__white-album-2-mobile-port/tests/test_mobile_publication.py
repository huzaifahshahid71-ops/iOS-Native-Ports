# SPDX-License-Identifier: Apache-2.0
import json
from pathlib import Path
import tempfile
from types import SimpleNamespace
import unittest
from unittest.mock import patch

from tools import mobile_release as release


class PublicationTests(unittest.TestCase):
    def setUp(self):
        temp = tempfile.TemporaryDirectory()
        self.addCleanup(temp.cleanup)
        folder = Path(temp.name)
        (folder / 'notes.md').write_text('Mobile release notes.')
        self.sha = 'f' * 40
        self.args = SimpleNamespace(revision=self.sha, assets=folder, notes=folder / 'notes.md', dry_run=False)
        self.hashes = {'i.ipa': 'a' * 64, 'a.apk': 'b' * 64}
        self.tag = 'v0.5.0-build.62'
        self.draft = dict(id=123, tag_name=self.tag, draft=True, target_commitish=self.sha,
                          assets=[dict(name='i.ipa', digest='sha256:' + self.hashes['i.ipa'])])
        for name, value in [('check', dict(version='0.5.0', build=62)), ('source_revision', self.sha),
                            ('verify_public_files', self.hashes)]:
            mock = patch.object(release, name, return_value=value)
            mock.start()
            self.addCleanup(mock.stop)

    def test_dry_run_never_contacts_github(self):
        self.args.dry_run = True
        with patch.object(release, 'gh') as gh:
            release.publish(self.args)
            gh.assert_not_called()

    def test_published_release_or_different_draft_revision_is_preserved(self):
        for draft in [dict(self.draft, draft=False), dict(self.draft, target_commitish='a' * 40)]:
            with self.subTest(draft=draft), patch.object(release, 'remote_release', return_value=draft), \
                    patch.object(release, 'gh') as gh:
                with self.assertRaisesRegex(ValueError, 'already exists'):
                    release.publish(self.args)
                gh.assert_not_called()

    def test_existing_conflicting_tag_is_never_moved(self):
        replies = ['identical', json.dumps([{'ref': 'refs/tags/' + self.tag}]), 'a' * 40]
        with patch.object(release, 'remote_release', return_value=None), patch.object(release, 'gh', side_effect=replies) as gh:
            with self.assertRaisesRegex(ValueError, 'different revision'):
                release.publish(self.args)
            self.assertFalse(any('--method' in call.args or call.args[0] == 'release' for call in gh.call_args_list))

    def test_retry_uploads_only_missing_files_and_verifies_before_publishing(self):
        verified = dict(self.draft, assets=[dict(name=n, digest='sha256:' + h) for n, h in self.hashes.items()])
        replies = ['ahead', json.dumps([{'ref': 'refs/tags/' + self.tag}]), self.sha, '', json.dumps(verified), 'published']
        with patch.object(release, 'remote_release', return_value=self.draft), patch.object(release, 'gh', side_effect=replies) as gh:
            release.publish(self.args)
            upload = [call for call in gh.call_args_list if call.args[:2] == ('release', 'upload')][0]
            self.assertEqual(upload.args[-1], str(self.args.assets / 'a.apk'))
            self.assertNotIn(str(self.args.assets / 'i.ipa'), upload.args)
            self.assertIn('--draft=false', gh.call_args.args)

    def test_new_release_creates_exact_tag_and_uploads_to_draft_first(self):
        empty = dict(self.draft, assets=[])
        complete = dict(self.draft, assets=[dict(name=n, digest='sha256:' + h) for n, h in self.hashes.items()])
        replies = ['identical', '[]', 'created tag', 'created draft', '', json.dumps(complete), 'published']
        with patch.object(release, 'remote_release', side_effect=[None, empty]), patch.object(release, 'gh', side_effect=replies) as gh:
            release.publish(self.args)
            calls = [call.args for call in gh.call_args_list]
            self.assertIn('sha=' + self.sha, calls[2])
            self.assertIn('--draft', calls[3])
            self.assertEqual(calls[4][:2], ('release', 'upload'))
            self.assertIn('--draft=false', calls[-1])

    def test_incomplete_upload_does_not_publish(self):
        replies = ['ahead', json.dumps([{'ref': 'refs/tags/' + self.tag}]), self.sha, '', json.dumps(self.draft)]
        with patch.object(release, 'remote_release', return_value=self.draft), patch.object(release, 'gh', side_effect=replies) as gh:
            with self.assertRaisesRegex(ValueError, 'Draft verification failed'):
                release.publish(self.args)
            self.assertFalse(any('--draft=false' in call.args for call in gh.call_args_list))
