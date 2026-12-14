#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Validate every workflow against the approval-only paid-build policy."""
from pathlib import Path
import yaml


def validate(workflows):
    errors, paid_jobs = [], []
    for filename, workflow in workflows.items():
        jobs = workflow.get('jobs', {})
        for name, job in jobs.items():
            runner = str(job.get('runs-on', ''))
            if '${{' in runner:
                errors.append(f'{filename}/{name}: dynamic runner selection needs an explicit cost-policy audit')
            if 'macos' not in runner:
                continue
            paid_jobs.append((filename, name))
            if set(workflow.get('on', {})) != {'workflow_dispatch'}:
                errors.append(f'{filename}: Mac jobs must be manual-only')
            inputs = workflow.get('on', {}).get('workflow_dispatch', {}).get('inputs', {})
            approval = inputs.get('approved', {})
            if approval.get('default') != 'false' or approval.get('type') != 'boolean':
                errors.append(f'{filename}: approval must default to false')
            for key in ('approved_sha', 'approval_note', 'local_validation', 'estimated_macos_minutes'):
                if inputs.get(key, {}).get('required') != 'true':
                    errors.append(f'{filename}: missing required {key}')
            lock = workflow.get('concurrency', {})
            if lock != {'group': 'wa2-macos-paid', 'cancel-in-progress': 'false'}:
                errors.append(f'{filename}: paid runs require a single cross-branch concurrency group')
            for key in ('preflight', name):
                condition = jobs.get(key, {}).get('if', '')
                if 'inputs.approved' not in condition or 'github.run_attempt == 1' not in condition:
                    errors.append(f'{filename}/{key}: approval and no-rerun gates required')
            if job.get('needs') != 'preflight' or jobs.get('preflight', {}).get('runs-on') != 'ubuntu-24.04':
                errors.append(f'{filename}: cheap preflight must finish before Mac allocation')
            if not 1 <= int(job.get('timeout-minutes', '360')) <= 15:
                errors.append(f'{filename}: Mac job must have a 15-minute-or-shorter limit')
            if not any('tools/ci_build_gate.py' in step.get('run', '') for step in jobs.get('preflight', {}).get('steps', [])):
                errors.append(f'{filename}: missing revision/duplicate approval validator')
            for step in job.get('steps', []):
                command = step.get('run', '')
                if any(word in command for word in ('unittest discover', 'tests/LaunchOptions', 'phone_surround_', 'build_ios_ffmpeg', 'scons ')):
                    errors.append(f'{filename}: routine tests/native dependency rebuild found on the paid runner')
    if len(paid_jobs) != 1:
        errors.append('Exactly one paid job must serve IPA OR UIKit, never both in parallel')
    return errors


def main():
    root = Path(__file__).resolve().parents[1]
    workflows = {file.name: yaml.load(file.read_text(encoding='utf-8-sig'), Loader=yaml.BaseLoader)
                 for file in (root / '.github/workflows').glob('*.y*ml')}
    errors = validate(workflows)
    if errors:
        raise SystemExit('\n'.join(errors))
    print(f'CI policy passed: {len(workflows)} workflow(s), manual approval, one serial Mac job, no automatic retries.')


if __name__ == '__main__':
    main()
