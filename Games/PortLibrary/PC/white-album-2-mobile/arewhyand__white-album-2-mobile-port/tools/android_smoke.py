#!/usr/bin/env python3
# SPDX-License-Identifier: Apache-2.0
"""Install a WA2 APK and check launch and foreground recovery on a selected emulator."""
import argparse
import os
from pathlib import Path
import re
import struct
import subprocess
import time

APP = 'org.wa2player.english'
ACTIVITY = APP + '/com.godot.game.GodotApp'


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('apk', type=Path)
    parser.add_argument('--adb', default='adb')
    parser.add_argument('--serial', required=True)
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--launch-timeout', type=int, default=180)
    parser.add_argument('--already-installed', action='store_true')
    parser.add_argument('--release', action='store_true', help='Check a release APK through its engine log and visible frames')
    parser.add_argument('--renderer', choices=('gl_compatibility', 'mobile'), help='Override the APK renderer for an emulator comparison')
    args = parser.parse_args()
    if not re.fullmatch(r'emulator-\d+', args.serial):
        parser.error('Use the adb serial for the dedicated Android Emulator.')
    args.output.mkdir(parents=True, exist_ok=True)

    def adb(*command, binary=False):
        output = subprocess.check_output([args.adb, '-s', args.serial, *command], timeout=180, stderr=subprocess.PIPE)
        return output if binary else output.decode('utf-8', errors='replace')

    def resumed():
        state = adb('shell', 'dumpsys', 'activity', 'activities')
        if not any(APP in line and ('ResumedActivity' in line or 'topResumedActivity' in line)
                   for line in state.splitlines()):
            return None
        window = adb('shell', 'dumpsys', 'window')
        if not any(APP in line and 'mCurrentFocus=' in line and 'Splash Screen' not in line
                   for line in window.splitlines()):
            return None
        pid = adb('shell', 'pidof', APP).strip()
        if not pid:
            return None
        pid = pid.split()[0]
        lifecycle = adb('logcat', '-d', f'--pid={pid}', '-s', 'Godot', 'godot')
        if 'OnGodotMainLoopStarted' not in lifecycle:
            return None
        if not args.release and 'WA2_ANDROID_FRAME_READY' not in lifecycle:
            return None
        return pid

    def start():
        options = ('--esa', 'command_line_params', f'--rendering-method,{args.renderer}') if args.renderer else ()
        result = adb('shell', 'am', 'start', '-n', ACTIVITY, *options)
        if 'Error' in result:
            raise RuntimeError(result.strip())
        deadline = time.monotonic() + args.launch_timeout
        while time.monotonic() < deadline:
            if pid := resumed():
                return pid
            time.sleep(3)
        raise RuntimeError('WA2 did not present a focused app window before the launch deadline.')

    def capture(name):
        time.sleep(1)
        deadline = time.monotonic() + args.launch_timeout
        while time.monotonic() < deadline:
            raw = adb('exec-out', 'screencap', binary=True)
            width, height, pixel_format = struct.unpack_from('<III', raw)
            offset = len(raw) - width * height * 4
            if offset not in (12, 16) or pixel_format not in (1, 2):
                raise RuntimeError('Unexpected Android screencap pixel format.')
            colors = set()
            for y in range(height // 8, height * 7 // 8, max(1, height // 30)):
                for x in range(width // 8, width * 7 // 8, max(1, width // 24)):
                    start = offset + 4 * (y * width + x)
                    colors.add(raw[start:start + 3])
            if len(colors) > 5:
                (args.output / name).write_bytes(adb('exec-out', 'screencap', '-p', binary=True))
                return
            time.sleep(4)
        raise RuntimeError('The focused app window did not render a visible interface.')

    a = adb('shell', 'getprop', 'ro.build.version.sdk').strip()
    abi = adb('shell', 'getprop', 'ro.product.cpu.abi').strip()
    print(f'API {a}, ABI {abi}')
    if not args.already_installed:
        print(adb('install', '-r', os.fspath(args.apk)).strip())
        adb('shell', 'am', 'force-stop', APP)
    first = start()
    capture('launch.png')
    adb('shell', 'input', 'keyevent', 'KEYCODE_HOME')
    time.sleep(1)
    second = start()
    capture('resume.png')
    logs = adb('logcat', '-d', '--pid', second)
    (args.output / 'app.log').write_text(logs, encoding='utf-8')
    if first != second or re.search(r'FATAL EXCEPTION|Fatal signal', logs):
        raise RuntimeError('The app did not resume in the same process or reported a fatal error.')
    print('Visible launch, screenshot capture, and foreground recovery passed.')


if __name__ == '__main__':
    main()
