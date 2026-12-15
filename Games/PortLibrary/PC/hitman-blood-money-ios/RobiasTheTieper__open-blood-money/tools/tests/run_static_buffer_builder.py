import json
import pathlib
import shutil
import subprocess
import sys
import tempfile

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / 'tools/tests'))
from static_buffer_fixture import apply_readable_body, copy_inputs, hashes


def main():
    before = hashes(ROOT)
    (ROOT / 'build').mkdir(exist_ok=True)
    output = ROOT / 'build/static-buffer-tests'
    output.mkdir(exist_ok=True)
    temporary = tempfile.TemporaryDirectory(prefix='static-buffer-', dir=ROOT / 'build')
    fixture = pathlib.Path(temporary.name) / 'inputs'
    try:
        copy_inputs(ROOT, fixture)
        apply_readable_body(fixture)
        result = subprocess.run([sys.executable, 'tools/tests/static_buffer_worker.py', '--disposable-worker'], cwd=fixture, capture_output=True, text=True)
        (output / 'focused.log').write_text(result.stdout + result.stderr)
        evidence = fixture / 'build/static-buffer-tests'
        if evidence.exists():
            shutil.copytree(evidence, output, dirs_exist_ok=True)
        if result.returncode:
            raise RuntimeError('disposable focused suite failed; see ' + str(output / 'focused.log'))
        rows = json.loads((output / 'results.json').read_text())
        if len(rows) != 51 or any(row['result'] != 'PASS' for row in rows):
            raise AssertionError('expected 51 focused checks')
        print('51 focused integration checks PASS; separate from unittest discovery')
    finally:
        temporary.cleanup()
        after = hashes(ROOT)
        evidence = dict(before=before, after=after, unchanged=before == after,
                        removed=not fixture.parent.exists(), fixture=str(fixture))
        (output / 'trusted-root-cleanup.json').write_text(json.dumps(evidence, indent=2))
        if before != after or fixture.parent.exists():
            raise AssertionError('trusted root changed or disposable cleanup incomplete')


if __name__ == '__main__':
    main()
