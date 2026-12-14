import hashlib
import json
import pathlib
import shutil

INPUTS = ['src', 'asm', 'tools', 'extracted/HITMAN3.ELF']
# The compilers under tools/third_party are inputs; the downloaded port and
# helper tools (and the venv's symlinks) are not.
EXCLUDED = ('tools/third_party/venv', 'tools/third_party/helpers', 'tools/third_party/port', 'tools/third_party/downloads')


def input_files(root):
    files = []
    for relative in INPUTS:
        path = root / relative
        entries = [path] if path.is_file() else path.rglob('*')
        for entry in entries:
            if any(entry.relative_to(root).as_posix().startswith(prefix + '/') for prefix in EXCLUDED):
                continue
            if entry.is_symlink():
                raise ValueError('symlink in fixture inputs: ' + str(entry))
            if entry.is_file() and '__pycache__' not in entry.parts:
                files.append(entry)
    return sorted(files)


def hashes(root):
    return {str(path.relative_to(root)): hashlib.sha256(path.read_bytes()).hexdigest() for path in input_files(root)}


def copy_inputs(root, destination):
    if destination.exists() or not destination.resolve().is_relative_to(root / 'build'):
        raise ValueError('fixture destination must be new and below build')
    destination.mkdir()
    for source in input_files(root):
        target = destination / source.relative_to(root)
        target.parent.mkdir(parents=True, exist_ok=True)
        shutil.copyfile(source, target)
        shutil.copymode(source, target)
        if target.is_symlink() or target.stat().st_nlink != 1 or target.stat().st_ino == source.stat().st_ino:
            raise ValueError('fixture must contain independent regular copies')
    (destination / 'build').mkdir()
    (destination / 'build/disposable-fixture.json').write_text(json.dumps(dict(root=str(destination), parent=str(root))))


def mutate_then_fail(root, failure):
    tc = json.loads((root / 'tools/config/toolchain.json').read_text())
    paths = [root / 'src/engine/system/sysinput.cpp', root / tc['directory'] / tc['compiler'],
             root / 'tools/build_sources.py', root / 'src/engine/system/sysinput.h',
             root / 'src/engine/system/static-buffer-local.h', root / 'build/static-buffer-generated.h',
             root / 'build/probe.d', root / 'build/probe.o']
    saved = [(path, path.read_bytes() if path.exists() else None) for path in paths]
    try:
        for path in paths:
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_bytes(b'forced fixture mutation\n')
        if failure == 'assertion':
            raise AssertionError('deliberate cleanup assertion')
        raise RuntimeError('deliberate unexpected exception')
    finally:
        for path, data in saved:
            if data is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(data)


def apply_readable_body(root):
    source = root / 'src/engine/system/sysinput.cpp'
    original = 'INCLUDE_ASM("asm/nonmatchings/engine/system/sysinput/0013049c.s", ob_0013049c);'
    text = source.read_text()
    body = (root / 'tools/tests/fixtures/get_device_name.cpp').read_text().rstrip()
    if text.count(original) == 1:
        source.write_text(text.replace(original, body))
    elif text.count(body) != 1:
        raise ValueError('fixture requires the original fallback or reviewed readable body')
