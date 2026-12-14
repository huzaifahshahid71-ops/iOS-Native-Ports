import pathlib
import json
import sys
import tempfile
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/tests'))
from static_buffer_fixture import copy_inputs, hashes, mutate_then_fail
from matching.debug_reader import debug_string
from matching.original_type import debug_extent


def cleanup_failure(failure):
    before = hashes(ROOT)
    (ROOT / 'build').mkdir(exist_ok=True)
    temporary = tempfile.TemporaryDirectory(prefix='failure-proof-', dir=ROOT / 'build')
    fixture = pathlib.Path(temporary.name) / 'inputs'
    caught = False
    initial = None
    final = None
    try:
        copy_inputs(ROOT, fixture)
        initial = hashes(fixture)
        try:
            mutate_then_fail(fixture, failure)
        except (AssertionError, RuntimeError) as error:
            assert str(error).startswith('deliberate ')
            caught = True
        assert caught
        final = hashes(fixture)
        assert initial == final
        assert not (fixture / 'src/engine/system/static-buffer-local.h').exists()
        assert not (fixture / 'build/static-buffer-generated.h').exists()
        assert not (fixture / 'build/probe.o').exists()
        assert not (fixture / 'build/probe.d').exists()
    finally:
        temporary.cleanup()
        assert before == hashes(ROOT)
        assert not fixture.parent.exists()
        output = ROOT / "build/static-buffer-cleanup"
        output.mkdir(exist_ok=True)
        (output / (failure + ".json")).write_text(json.dumps(dict(failure=failure, caught=caught, fixture_before=initial, fixture_after=final, trusted_before=before, trusted_after=hashes(ROOT), removed=not fixture.parent.exists(), source_local_header_leaked=(ROOT / "src/engine/system/static-buffer-local.h").exists()), indent=2))


def test_assertion_cleanup():
    cleanup_failure('assertion')


def test_exception_cleanup():
    cleanup_failure('exception')


def test_ambiguous_original_scope():
    row = dict(name='fn:F2', is_stab=True, stab=36, value=4)
    try:
        debug_extent([row, dict(row)], 'fn', 'buffer')
    except ValueError as error:
        assert str(error) == 'missing or ambiguous original function scope'
        return
    raise AssertionError('accepted ambiguous scope')


def test_string_bounds_before_data_access():
    try:
        debug_string(None, 0, 2, 2)
    except ValueError as error:
        assert str(error) == 'debug string outside declared unit'
        return
    raise AssertionError('accepted out of bounds string')


def load_tests(loader, tests, pattern):
    for function in [test_assertion_cleanup, test_exception_cleanup, test_ambiguous_original_scope, test_string_bounds_before_data_access]:
        tests.addTest(unittest.FunctionTestCase(function))
    return tests
