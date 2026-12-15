#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Windows-first checks; also usable on Linux. Does not contact Actions or use saves."""
import argparse
import os
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--dotnet', default='dotnet')
    parser.add_argument('--godot', type=Path, help='Optional local GPU/engine regression checks')
    args = parser.parse_args()
    env = os.environ.copy()
    env.update(DOTNET_CLI_TELEMETRY_OPTOUT='1', DOTNET_NOLOGO='1', PYTHONUTF8='1')
    commands = []
    if (ROOT / '.github/workflows/ios-device.yml').is_file():
        commands.append([sys.executable, 'tools/check_ci_policy.py'])
    commands.extend([
        [args.dotnet, 'build', '--configuration', 'ExportRelease'],
        [args.dotnet, 'run', '--project', 'tests/LaunchOptions/LaunchOptions.csproj', '--configuration', 'Release'],
        [sys.executable, '-m', 'unittest', 'discover', '-s', 'tests', '-p', 'test_*.py'],
    ])
    if args.godot:
        commands.append([args.dotnet, 'build', '--configuration', 'Debug'])
        godot = str(args.godot.resolve())
        for script in ('phone_surround_render', 'phone_surround_pipeline', 'phone_dialogue_render'):
            commands.append([godot, '--path', str(ROOT), '--position', '32000,32000',
                '--rendering-method', 'gl_compatibility', '--audio-driver', 'Dummy',
                '--script', f'tests/{script}.gd'])
        commands.append([godot, '--headless', '--path', str(ROOT), '--script', 'tests/native_startup_smoke.gd'])
        env['WA2_NATIVE_UI_TEST'] = '1'
    for command in commands:
        print('Checking:', ' '.join(command), flush=True)
        subprocess.run(command, cwd=ROOT, env=env, check=True, timeout=300)
    print('Local checks passed. UI authenticity, resource integration and iOS hardware require separate evidence.')


if __name__ == '__main__':
    main()
