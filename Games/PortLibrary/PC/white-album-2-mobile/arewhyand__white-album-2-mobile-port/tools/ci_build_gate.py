#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Fail closed before scheduling a paid runner. Never dispatches or retries jobs."""
import json
import os
import re
import urllib.parse
import urllib.request
from pathlib import Path


def validate(event, env, previous):
    data = event.get('inputs', {})
    if env.get('GITHUB_EVENT_NAME') != 'workflow_dispatch':
        raise ValueError('Only explicit manual dispatch is allowed.')
    if str(data.get('approved', '')).lower() != 'true':
        raise ValueError('Fresh user approval is required.')
    if env.get('GITHUB_RUN_ATTEMPT') != '1':
        raise ValueError('Reruns are disabled. Diagnose locally and request a newly approved dispatch.')
    sha = data.get('approved_sha', '')
    if not re.fullmatch(r'[0-9a-f]{40}', sha) or sha != env.get('GITHUB_SHA'):
        raise ValueError('Approved revision does not match the selected workflow revision.')
    kind = data.get('build_kind')
    if kind not in ('ipa', 'native-ui'):
        raise ValueError('Approve exactly one IPA or UIKit check.')
    for field in ('approval_note', 'local_validation'):
        if len(data.get(field, '').strip()) < 20:
            raise ValueError(f'{field} must identify the approval/purpose or local evidence.')
    minutes = float(data.get('estimated_macos_minutes', 0))
    if not 1 <= minutes <= 15:
        raise ValueError('Disclose a realistic estimate between 1 and 15 Mac minutes.')
    matching = [run for run in previous if str(run['id']) != env.get('GITHUB_RUN_ID')
                and run.get('head_sha') == sha and run.get('display_title') == f'ios:{kind}:{sha}']
    if matching and len(data.get('rebuild_reason', '').strip()) < 20:
        raise ValueError('This revision/mode was already requested. Reuse its artifact, or document '
                         'a local failure diagnosis/necessary rebuild with fresh approval.')
    return {'revision': sha, 'mode': kind, 'estimated_macos_minutes': minutes,
            'approval_note': data['approval_note'], 'local_validation': data['local_validation']}


def main():
    event = json.loads(Path(os.environ['GITHUB_EVENT_PATH']).read_text(encoding='utf-8'))
    env = os.environ
    validate(event, env, [])
    repo = env['GITHUB_REPOSITORY']
    query = urllib.parse.urlencode({'head_sha': env['GITHUB_SHA'], 'per_page': 100})
    url = f'https://api.github.com/repos/{repo}/actions/workflows/ios-device.yml/runs?{query}'
    request = urllib.request.Request(url, headers={
        'Authorization': 'Bearer ' + env['GH_TOKEN'],
        'Accept': 'application/vnd.github+json', 'User-Agent': 'WA2-build-policy'})
    with urllib.request.urlopen(request, timeout=30) as response:
        runs = json.load(response)['workflow_runs']
    result = validate(event, env, runs)
    print(json.dumps(result, indent=2))
    if summary := env.get('GITHUB_STEP_SUMMARY'):
        with open(summary, 'a', encoding='utf-8') as out:
            out.write('Approval gate passed for ' + result['mode'] + ' at `' + result['revision'] + '`.\n')
            out.write('Disclosed Mac estimate: ' + str(result['estimated_macos_minutes']) + ' minutes.\n')


if __name__ == '__main__':
    main()
