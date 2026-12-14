# SPDX-License-Identifier: Apache-2.0
import copy
import hashlib
import importlib.util
import io
import json
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch
import zipfile
import yaml

ROOT = Path(__file__).resolve().parents[1]
def module(name):
    spec = importlib.util.spec_from_file_location(name, ROOT / 'tools' / (name + '.py'))
    value = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(value)
    return value

gate, policy, toolchain = module('ci_build_gate'), module('check_ci_policy'), module('prepare_ci_ios')
ffmpeg = module('build_ios_ffmpeg')


class BuildPolicyTests(unittest.TestCase):
    def setUp(self):
        self.sha = 'a' * 40
        self.event = {'inputs': {'approved': 'true', 'approved_sha': self.sha, 'build_kind': 'ipa',
            'approval_note': 'User-approved test milestone and disclosed runner cost',
            'local_validation': 'Isolated local regression and visual review evidence', 'estimated_macos_minutes': '5'}}
        self.env = {'GITHUB_EVENT_NAME': 'workflow_dispatch', 'GITHUB_RUN_ATTEMPT': '1', 'GITHUB_SHA': self.sha, 'GITHUB_RUN_ID': '2'}

    def test_only_explicit_matching_first_attempt_is_allowed(self):
        self.assertEqual('ipa', gate.validate(self.event, self.env, [])['mode'])
        for changes in ({'GITHUB_EVENT_NAME': 'push'}, {'GITHUB_RUN_ATTEMPT': '2'}, {'GITHUB_SHA': 'b'*40}):
            with self.subTest(changes=changes), self.assertRaises(ValueError):
                gate.validate(self.event, self.env | changes, [])
        for key, value in [('approved', 'false'), ('approval_note', ''), ('local_validation', ''),
                           ('estimated_macos_minutes', '0'), ('estimated_macos_minutes', '16'), ('build_kind', 'both')]:
            event = copy.deepcopy(self.event); event['inputs'][key] = value
            with self.subTest(key=key, value=value), self.assertRaises(ValueError):
                gate.validate(event, self.env, [])

    def test_duplicate_or_failed_revision_requires_new_justification(self):
        old = {'id': 1, 'head_sha': self.sha, 'display_title': 'ios:ipa:' + self.sha}
        for result in ('success', 'failure', 'cancelled'):
            with self.subTest(result=result), self.assertRaises(ValueError):
                gate.validate(self.event, self.env, [old | {'conclusion': result}])
        self.event['inputs']['rebuild_reason'] = 'Failure diagnosed locally; new explicit approval recorded.'
        gate.validate(self.event, self.env, [old])

    @unittest.skipUnless((ROOT / '.github/workflows/ios-device.yml').is_file(), 'Source-only distribution uses local builds')
    def test_workflows_reject_cost_regressions(self):
        original = yaml.load((ROOT / '.github/workflows/ios-device.yml').read_text(encoding='utf-8-sig'), Loader=yaml.BaseLoader)
        self.assertEqual([], policy.validate({'ios-device.yml': original}))
        for change in ('push', 'approval', 'concurrency', 'retry', 'timeout', 'duplicate'):
            workflow = copy.deepcopy(original)
            if change == 'push': workflow['on']['push'] = {}
            elif change == 'approval': workflow['on']['workflow_dispatch']['inputs']['approved']['default'] = 'true'
            elif change == 'concurrency': workflow['concurrency']['group'] += '-${{ github.ref }}'
            elif change == 'retry': workflow['jobs']['apple']['if'] = 'inputs.approved'
            elif change == 'timeout': workflow['jobs']['apple']['timeout-minutes'] = '45'
            elif change == 'duplicate': workflow['jobs']['another-mac'] = copy.deepcopy(workflow['jobs']['apple'])
            with self.subTest(change=change):
                self.assertTrue(policy.validate({'ios-device.yml': workflow}))

    def test_verified_download_reuse_and_corruption_repair(self):
        blob = b'official editor archive'
        asset = {'name': 'editor.zip', 'digest': 'sha256:' + hashlib.sha256(blob).hexdigest(), 'browser_download_url': 'https://example.invalid/editor'}
        with tempfile.TemporaryDirectory() as temporary:
            path = Path(temporary) / 'editor.zip'; path.write_bytes(blob)
            with patch.object(toolchain.urllib.request, 'urlopen', side_effect=AssertionError('downloaded cache hit')):
                toolchain.download(asset, path)
            path.write_bytes(b'corrupt')
            with patch.object(toolchain.urllib.request, 'urlopen', return_value=io.BytesIO(blob)):
                toolchain.download(asset, path)
            self.assertEqual(blob, path.read_bytes())

    def test_device_template_preserves_release_version_and_application_identity(self):
        source = (ROOT / 'export_presets.cfg').read_text(encoding='utf-8')
        preset = toolchain.device_preset(source)
        self.assertEqual(source.replace('res://build/templates/ios-mono-arm64.zip',
                                        'res://build/templates/ios-device.zip', 1), preset)

    def test_template_cache_invalidates_on_corruption_or_release_change(self):
        stream = io.BytesIO()
        with zipfile.ZipFile(stream, 'w') as archive: archive.writestr('templates/ios.zip', b'ios template')
        blob = stream.getvalue()
        asset = {'name': 'templates.tpz', 'digest': 'sha256:' + hashlib.sha256(blob).hexdigest(), 'browser_download_url': 'https://example.invalid/templates'}
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary) / 'templates'
            with patch.object(toolchain.urllib.request, 'urlopen', return_value=io.BytesIO(blob)):
                toolchain.device_template(asset, root)
            with patch.object(toolchain.urllib.request, 'urlopen', side_effect=AssertionError('downloaded cache hit')):
                toolchain.device_template(asset, root)
            (root / 'ios-device.zip').write_bytes(b'bad')
            with patch.object(toolchain.urllib.request, 'urlopen', return_value=io.BytesIO(blob)):
                toolchain.device_template(asset, root)
            self.assertEqual(b'ios template', (root / 'ios-device.zip').read_bytes())
            data = json.loads((root / 'provenance.json').read_text()); data['release_digest'] = 'old'
            (root / 'provenance.json').write_text(json.dumps(data))
            with patch.object(toolchain.urllib.request, 'urlopen', return_value=io.BytesIO(blob)) as request:
                toolchain.device_template(asset, root)
                self.assertEqual(1, request.call_count)

    def test_native_sdk_cache_requires_complete_matching_outputs(self):
        with tempfile.TemporaryDirectory() as temporary:
            root = Path(temporary)
            (root / 'include/libavformat').mkdir(parents=True)
            (root / 'include/libavformat/avformat.h').write_text('header')
            (root / 'lib').mkdir()
            for component in ffmpeg.COMPONENTS:
                (root / 'lib' / ('lib' + component + '.a')).write_bytes(b'library')
            self.assertFalse(ffmpeg.cache_valid(root, 'recipe-v1'))
            (root / '.wa2-build.json').write_text(json.dumps({'key': 'recipe-v1', 'artifacts': ffmpeg.artifacts(root)}))
            self.assertTrue(ffmpeg.cache_valid(root, 'recipe-v1'))
            self.assertFalse(ffmpeg.cache_valid(root, 'recipe-v2'))
            (root / 'include/libavformat/avformat.h').write_text('corrupt header')
            self.assertFalse(ffmpeg.cache_valid(root, 'recipe-v1'))
            (root / 'lib/libavcodec.a').unlink()
            self.assertIsNone(ffmpeg.artifacts(root))
