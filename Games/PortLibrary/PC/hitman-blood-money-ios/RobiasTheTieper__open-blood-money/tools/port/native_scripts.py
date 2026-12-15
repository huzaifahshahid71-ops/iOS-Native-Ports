#!/usr/bin/env python3
"""Run the port's native scene scripts and compare what they did.

Each level's scripts, src/scripts/LEVEL, are built into the port's executable
(port/CMakeLists.txt, docs/development/port/native-scripts.md). A
traced run records every engine interface and service a script calls and
every script function the engine runs with the value it returns.

  run     LEVEL [--frames N] [--log FILE] [--port EXE] [--iso ISO] [--input FILE]
                                             a deterministic traced run of a level
  compare A.log B.log [--ignore-allocs]      the first event two traced runs differ at
  stress  LEVEL... [--frames N] [--jobs N] [--check N] [--redzone] [--trace]
                                             the view test on each level: report crashes
                                             and what the script checks found

run and stress take --viewtest (the test mod in tools/port/mods/viewtest, which puts
47 next to one actor after another every 150 frames from frame 450 and makes a noise
there), --check N (OPENBLOOD_SCRIPT_CHECK), --redzone (OPENBLOOD_SCRIPT_REDZONE) and
--watch SCRIPT (OPENBLOOD_SCRIPT_WATCH); see docs/development/port/native-scripts.md,
"Finding a damaged pointer". stress always uses the test mod.

--port and --iso default to the CMake build and the checkout's disc image; pass the
Windows build (build/port/windows/openbloodmoney.exe) with --port. A run keeps its settings and
saves in build/port/native-runs/LEVEL/user (OPENBLOOD_USER_DIR), never the player folder.

A run is repeatable: two runs of the same build record the same events, so a
change to the scripts or the engine shows as the first event that moved.
"""
import argparse
import os
from pathlib import Path
import subprocess
import sys

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(Path(__file__).resolve().parent))
import match_scripts  # noqa: E402

SOURCES = ROOT / 'src/scripts'
BUILD = ROOT / 'build/port/native-runs'
PORT = ROOT / 'build/port/cmake/openbloodmoney'
ISO = ROOT / 'Hitman - Blood Money (Europe).iso'
LEVELS = ('HIDEOUT', 'M00', 'M01', 'M02', 'M03', 'M04', 'M05', 'M06', 'M08', 'M09', 'M10', 'M11', 'M12', 'M13')

VIEWTEST = Path(__file__).resolve().parent / 'mods'
DEFAULT_INPUT = '60 1000000 right 1 40 8\n400 1000000 triangle 1 120 8\n'
EVENTS = ('script call ', 'script sf ', 'script ran ')


def fail(message):
    sys.exit(f'native_scripts.py: {message}')


def level_sources(level):
    return match_scripts.level_script_sources(level, SOURCES)


def trace_events(path, ignore_allocs=False):
    events = []
    with open(path, errors='replace') as lines:
        for line in lines:
            if not line.startswith(EVENTS):
                continue
            if ignore_allocs and line.startswith('script sf ') and line.split()[3] == 'Alloc':
                continue
            events.append(line.rstrip('\n'))
    return events


def first_difference(left, right):
    for index, (a, b) in enumerate(zip(left, right)):
        if a != b:
            return index
    return None if len(left) == len(right) else min(len(left), len(right))


def debug_environment(arguments):
    """The environment the test mod and the script checks need."""
    environment = {}
    if getattr(arguments, 'viewtest', False):
        environment.update(OPENBLOOD_MODS_DIR=str(VIEWTEST), OPENBLOOD_ENABLE_MOD='viewtest', OPENBLOOD_ONLY_MODS='1',
                           OPENBLOOD_NO_MOVIES='1')
    if getattr(arguments, 'check', 0):
        environment['OPENBLOOD_SCRIPT_CHECK'] = str(arguments.check)
    if getattr(arguments, 'redzone', False):
        environment['OPENBLOOD_SCRIPT_REDZONE'] = '1'
    if getattr(arguments, 'watch', None):
        environment['OPENBLOOD_SCRIPT_WATCH'] = arguments.watch
    return environment


def traced_run(level, frames, log, input_path, timeout, port=PORT, iso=ISO, user_dir=None, extra=None, trace=True,
               allow_crash=False):
    user_dir = user_dir or BUILD / level / 'user'
    user_dir.mkdir(parents=True, exist_ok=True)
    environment = dict(os.environ, OPENBLOOD_DETERMINISTIC='1', OPENBLOOD_FRAMES=str(frames), OPENBLOOD_DEBUG_UI='0',
                       OPENBLOOD_INPUT_SCRIPT=str(input_path),
                       OPENBLOOD_USER_DIR=str(user_dir))
    if trace:
        environment.update(OPENBLOOD_TRACE_SCRIPT_CALLS='1', OPENBLOOD_TRACE_SCRIPT_RUNS='1')
    environment.update(extra or {})
    environment.setdefault('SDL_VIDEO_DRIVER', 'offscreen')
    with log.open('w') as output:
        result = subprocess.run([str(port), str(iso), f'DefaultScene={level}/{level}_Main'], env=environment,
                                stdout=output, stderr=subprocess.STDOUT, timeout=timeout, cwd=user_dir)
    if result.returncode and not allow_crash:
        fail(f'{log.name}: the port exited with status {result.returncode}; see {log}')
    if 'as native code' not in log.read_text(errors='replace'):
        fail(f'{log.name}: the level did not load its scripts; see {log}')
    return trace_events(log)


def command_run(arguments):
    level = arguments.level
    if level not in LEVELS:
        fail(f'unknown level {level}')
    for path in (arguments.port, arguments.iso):
        if not path.exists():
            fail(f'{path} is missing')
    work = BUILD / level
    work.mkdir(parents=True, exist_ok=True)
    input_path = arguments.input
    if input_path is None:
        input_path = work / 'input.txt'
        input_path.write_text(DEFAULT_INPUT)
    log = arguments.log or work / 'trace.log'
    events = traced_run(level, arguments.frames, log, input_path, arguments.timeout, arguments.port.resolve(),
                        arguments.iso.resolve(), extra=debug_environment(arguments))
    print(f'{level}: {len(events):,} events in {log}')
    return 0


REPORTS = ('fatal ', 'Scripts: check', 'Scripts: red zone', 'Scripts: watch ', 'Scripts: function at', 'Scripts: frame ')


def stress_level(level, arguments):
    work = BUILD / level
    work.mkdir(parents=True, exist_ok=True)
    input_path = work / 'input.txt'
    input_path.write_text(DEFAULT_INPUT)
    log = work / 'stress.log'
    arguments.viewtest = True
    traced_run(level, arguments.frames, log, input_path, arguments.timeout, arguments.port.resolve(),
               arguments.iso.resolve(), user_dir=work / 'stress-user', extra=debug_environment(arguments),
               trace=arguments.trace, allow_crash=True)
    lines = log.read_text(errors='replace').splitlines()
    moves = sum(1 for line in lines if 'viewtest ' in line and ': 47 at ' in line)
    reports = [line for line in lines if any(key in line for key in REPORTS)]
    crashed = any(line.startswith('fatal ') or 'fatal ' in line for line in reports)
    return level, moves, crashed, reports, log


def command_stress(arguments):
    from concurrent.futures import ThreadPoolExecutor
    levels = [level.upper() for level in arguments.levels] or list(LEVELS)
    for level in levels:
        if level not in LEVELS:
            fail(f'unknown level {level}')
    failed = 0
    with ThreadPoolExecutor(max_workers=arguments.jobs) as pool:
        for level, moves, crashed, reports, log in pool.map(lambda level: stress_level(level, arguments), levels):
            state = 'CRASH' if crashed else ('reports' if reports else 'clean')
            print(f'{level}: {state}, 47 moved {moves} times, {len(reports)} report lines ({log})')
            for line in reports[:8]:
                print(f'    {line[:300]}')
            failed += 1 if crashed or reports else 0
    return 1 if failed else 0


def command_compare(arguments):
    left = trace_events(arguments.left, arguments.ignore_allocs)
    right = trace_events(arguments.right, arguments.ignore_allocs)
    position = first_difference(left, right)
    if position is None:
        print(f'{len(left):,} events are identical')
        return 0
    print(f'event {position} is the first to differ of {len(left):,} and {len(right):,}:')
    for offset in range(max(0, position - 5), position + 3):
        a = left[offset] if offset < len(left) else '-'
        b = right[offset] if offset < len(right) else '-'
        print(f'{"*" if a != b else " "} {a:70} {b}')
    return 1


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    commands = parser.add_subparsers(dest='command', required=True)
    run = commands.add_parser('run', help='a deterministic traced run of a level')
    run.add_argument('level', type=str.upper)
    run.add_argument('--frames', type=int, default=200)
    run.add_argument('--log', type=Path)
    run.add_argument('--timeout', type=int, default=1200)
    run.add_argument('--port', type=Path, default=PORT, help='the port executable')
    run.add_argument('--iso', type=Path, default=ISO, help='the PS2 disc image')
    run.add_argument('--input', type=Path, help='a pad input script (default: close the briefing)')
    stress = commands.add_parser('stress', help='the view test mod on levels, with the script checks')
    stress.add_argument('levels', nargs='*')
    stress.add_argument('--frames', type=int, default=4500)
    stress.add_argument('--jobs', type=int, default=4)
    stress.add_argument('--timeout', type=int, default=3600)
    stress.add_argument('--port', type=Path, default=PORT, help='the port executable')
    stress.add_argument('--iso', type=Path, default=ISO, help='the PS2 disc image')
    stress.add_argument('--trace', action='store_true', help='also trace the script calls (large logs)')
    for command in (run, stress):
        command.add_argument('--check', type=int, default=0, help='OPENBLOOD_SCRIPT_CHECK level (1 to 3)')
        command.add_argument('--redzone', action='store_true', help='OPENBLOOD_SCRIPT_REDZONE=1')
        command.add_argument('--watch', help='OPENBLOOD_SCRIPT_WATCH: a script whose first frame header to watch')
    run.add_argument('--viewtest', action='store_true', help='run with the view test mod')
    compare = commands.add_parser('compare', help='the first event two traced runs differ at')
    compare.add_argument('left', type=Path)
    compare.add_argument('right', type=Path)
    compare.add_argument('--ignore-allocs', action='store_true')
    arguments = parser.parse_args()
    if arguments.command == 'run':
        return command_run(arguments)
    if arguments.command == 'stress':
        return command_stress(arguments)
    return command_compare(arguments)


if __name__ == '__main__':
    raise SystemExit(main())
