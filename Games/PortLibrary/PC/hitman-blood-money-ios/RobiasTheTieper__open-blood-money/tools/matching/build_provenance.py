import hashlib
import json
import pathlib
import os
import subprocess

from matching.preload import compiler_preload

ROOT = pathlib.Path(__file__).resolve().parents[2]
SOURCE = 'src/engine/system/sysinput.cpp'
_issued = {}


def digest(path):
    return hashlib.sha256(path.read_bytes()).hexdigest()


def tool_state(tc, integrity, image):
    if tc['archive_sha256'] != integrity['archive_sha256']:
        raise ValueError('compiler manifests disagree')
    for name, expected in integrity['files'].items():
        if digest(ROOT / tc['directory'] / name) != expected:
            raise ValueError('compiler integrity mismatch')
    actual = subprocess.check_output(['docker', 'image', 'inspect', '--format', '{{.Id}}', tc['image']], text=True).strip()
    if actual != image:
        raise ValueError('runtime identity changed')
    paths = [ROOT / 'tools/config/toolchain.json', ROOT / 'tools/config/toolchain-files.json']
    paths += list((ROOT / 'tools/matching').glob('*.py')) + [ROOT / 'tools/build_sources.py']
    paths += [p for p in (ROOT / 'asm').rglob('*') if p.is_file()]
    return {str(p.relative_to(ROOT)): digest(p) for p in sorted(paths)}


def dependency_state(dep):
    from tools.build_sources import dependencies
    paths = dependencies(dep)
    if not paths or ROOT / SOURCE not in paths:
        raise ValueError('missing source dependency')
    result = {}
    for path in paths:
        if path.is_symlink() or not path.resolve().is_relative_to(ROOT) or not path.is_file():
            raise ValueError('dependency outside private build root')
        result[str(path.relative_to(ROOT))] = digest(path)
    return result


def runtime_command(image):
    return ['docker', 'run', '--rm', '--platform', 'linux/amd64', '--network', 'none',
            '--user', str(os.getuid()) + ':' + str(os.getgid()),
            '--mount', 'type=bind,src=' + str(ROOT) + ',dst=/work,readonly',
            '--mount', 'type=bind,src=' + str(ROOT / 'build') + ',dst=/work/build',
            '--workdir', '/work', *compiler_preload(ROOT), image]


def compile_typed_unit(source, obj, dep, tc, integrity, image, docker):
    from tools.build_sources import unit_command
    if source != SOURCE:
        raise ValueError('unsupported typed build source')
    _issued.pop(str(obj.resolve()), None)
    if docker != runtime_command(image):
        raise ValueError('runtime command differs from verified image and mounts')
    obj.unlink(missing_ok=True)
    command = unit_command(tc, source, obj, dep)
    scan_obj = obj.with_suffix('.scan.o')
    scan = command[:]
    scan[scan.index('-o') + 1] = str(scan_obj.relative_to(ROOT))
    scan[scan.index('-MF') + 2:scan.index('-MF') + 2] = ['-MT', str(obj.relative_to(ROOT))]
    before_tools = tool_state(tc, integrity, image)
    commands = []
    for argv in [scan, command, scan]:
        result = subprocess.run(docker + argv, capture_output=True, text=True)
        commands.append(dict(argv=docker + argv, exit=result.returncode, stdout=result.stdout, stderr=result.stderr))
        if result.returncode:
            raise ValueError('typed compilation failed: ' + result.stderr)
        state = dependency_state(dep)
        if len(commands) == 1:
            before = state
        elif state != before:
            raise ValueError('dependency graph or contents changed during compile')
    scan_obj.unlink(missing_ok=True)
    if tool_state(tc, integrity, image) != before_tools:
        raise ValueError('build tools changed during compile')
    receipt = dict(source=source, output=str(obj.relative_to(ROOT)), object_sha256=digest(obj),
                   inputs=before, tools=before_tools, argv=command, image=image, commands=commands,
                   dependency_sha256=digest(dep), dependency_file=str(dep.relative_to(ROOT)))
    obj.with_suffix('.evidence.json').write_text(json.dumps(receipt, indent=2))
    _issued[str(obj.resolve())] = receipt
    return receipt


def live_receipt(path, source):
    from tools.build_sources import unit_command
    receipt = _issued.get(str(path.resolve()))
    if receipt is None or receipt['source'] != source:
        raise ValueError('missing live canonical build provenance')
    tc = json.loads((ROOT / 'tools/config/toolchain.json').read_text())
    integrity = json.loads((ROOT / 'tools/config/toolchain-files.json').read_text())
    dep = ROOT / receipt['dependency_file']
    if (digest(path) != receipt['object_sha256'] or digest(dep) != receipt['dependency_sha256']
            or dependency_state(dep) != receipt['inputs']
            or tool_state(tc, integrity, receipt['image']) != receipt['tools']
            or unit_command(tc, source, path, dep) != receipt['argv']):
        raise ValueError('stale canonical build provenance')
    return receipt
