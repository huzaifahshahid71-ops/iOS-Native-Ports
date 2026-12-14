import copy
import hashlib
import json
import os
import pathlib
import struct
import subprocess
import sys
from unittest.mock import patch

ROOT = pathlib.Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT))
sys.path.insert(0, str(ROOT / 'tools'))
sys.path.insert(0, str(ROOT / 'tools/tests'))
from matching import build_provenance as provenance
from matching import typed_buffer as typed
from matching.debug_reader import debug_units
from matching.elf import ELF
from matching.source_tree import compose, validate_manifest
from tools.build_sources import unit_command
from static_buffer_harness import compose_unit

RESULTS = []
WORK = ROOT / 'build/static-buffer-tests'
SOURCE = typed.SOURCE


def passed(name, **evidence):
    RESULTS.append(dict(name=name, result='PASS', **evidence))


def reject(name, function, *args):
    try:
        function(*args)
    except (ValueError, KeyError) as error:
        passed(name, rejection=str(error))
        return str(error)
    raise AssertionError('accepted ' + name)


def snapshot(path):
    elf = ELF(path)
    result = []
    for index, section in enumerate(elf.sections):
        if not section.flags & 2:
            continue
        relocations = []
        for table in elf.sections:
            if table.kind != 9 or table.info != index:
                continue
            for position in range(table.offset, table.offset + table.size, 8):
                offset, info = struct.unpack_from('<II', elf.data, position)
                symbol = elf.symbol_entry(table.link, info >> 8)
                target = elf.sections[symbol.section].name if 0 < symbol.section < len(elf.sections) else symbol.section
                binding, visibility = struct.unpack_from('BB', elf.data, elf.sections[table.link].offset + (info >> 8) * 16 + 12)
                relocations.append([offset, info & 255, symbol.name, symbol.kind, symbol.value, symbol.size, target, binding >> 4, visibility])
        result.append(dict(name=section.name, kind=section.kind, flags=section.flags, size=section.size,
                           alignment=section.alignment, contents=None if section.kind == 8 else elf.slice(section.offset, section.size).hex(), relocations=relocations))
    return result


def issue(name, tc, integrity, image, docker):
    obj = WORK / (name + '.o')
    provenance.compile_typed_unit(SOURCE, obj, obj.with_suffix('.d'), tc, integrity, image, docker)
    return ELF(obj)


def main():
    WORK.mkdir(parents=True, exist_ok=True)
    tc = json.loads((ROOT / 'tools/config/toolchain.json').read_text())
    integrity = json.loads((ROOT / 'tools/config/toolchain-files.json').read_text())
    image = subprocess.check_output(['docker', 'image', 'inspect', '--format', '{{.Id}}', tc['image']], text=True).strip()
    docker = ['docker', 'run', '--rm', '--platform', 'linux/amd64', '--network', 'none', '--user', str(os.getuid()) + ':' + str(os.getgid()), '--mount', 'type=bind,src=' + str(ROOT) + ',dst=/work,readonly', '--mount', 'type=bind,src=' + str(ROOT / 'build') + ',dst=/work/build', '--workdir', '/work', image]
    path = ROOT / SOURCE
    body = path.read_bytes()
    local = path.parent / 'static-buffer-local.h'
    generated = ROOT / 'build/static-buffer-generated.h'
    generated.write_text('typedef char BufferProofChar;\n')
    local.write_text('#include \"../../../build/static-buffer-generated.h\"\n')
    path.write_bytes(b'#include \"static-buffer-local.h\"\n' + body)
    body = path.read_bytes()
    reference = ELF(ROOT / 'extracted/HITMAN3.ELF')
    manifest = json.loads((ROOT / 'tools/config/source-tree.json').read_text())
    validate_manifest(reference, manifest)
    actual = issue('actual', tc, integrity, image, docker)
    proof = typed.candidate_proof(actual, SOURCE)
    rows = compose_unit(reference, manifest, SOURCE, actual)
    assert len(rows) == 85 and all(row['exact'] for row in rows)
    (WORK / 'unit-rows.json').write_text(json.dumps(rows, indent=2))
    passed('actual_readable_unit', rows=len(rows), target=next(row for row in rows if row['symbol'] == typed.FUNCTION), proof=proof)
    altered_manifest = copy.deepcopy(manifest)
    next(row for row in altered_manifest['ranges'] if row['symbol'] == typed.FUNCTION)['sha256'] = '0' * 64
    reject('whole_manifest_reference_hash', compose_unit, reference, altered_manifest, SOURCE, actual)
    reject('production_compose_requires_all_objects', compose, reference, manifest, {SOURCE: actual})
    command = unit_command(tc, SOURCE, actual.path, actual.path.with_suffix('.baseline.d'))
    command.remove('-g')
    command[-1] = str((WORK / 'actual.baseline.o').relative_to(ROOT))
    subprocess.run(docker + command, check=True, capture_output=True)
    before, after = snapshot(WORK / 'actual.baseline.o'), snapshot(actual.path)
    assert before == after
    (WORK / 'allocated-comparison.json').write_text(json.dumps(dict(baseline=before, debug=after, command=docker + command), indent=2))
    passed('actual_unit_debug_neutrality', allocated_bytes=sum(s['size'] for s in before), semantic_relocations=sum(len(s['relocations']) for s in before))
    command_tc = copy.deepcopy(tc)
    command_tc.setdefault('unit_flags', {})[SOURCE] = ['-fno-elide-constructors']
    assert '-fno-elide-constructors' in unit_command(command_tc, SOURCE, actual.path, actual.path.with_suffix('.d'))
    c_flags = unit_command(tc, 'src/probe.c', actual.path, actual.path.with_suffix('.d'))
    assert '-fno-rtti' not in c_flags and '-fno-exceptions' not in c_flags and '-g' not in c_flags
    passed('canonical_language_and_unit_flags')
    states = debug_units(actual, [SOURCE])
    symbol = next(s for s in actual.symbols if s.name == typed.FUNCTION)
    for name in ['duplicate_source', 'duplicate_procedure', 'duplicate_signature', 'duplicate_char', 'duplicate_return_graph', 'duplicate_array', 'missing_end', 'bad_end', 'bad_storage', 'overflow_bounds']:
        units = copy.deepcopy(states)
        symbols = units[0]['symbols']
        if name == 'duplicate_source': units.append(copy.deepcopy(units[0]))
        if name == 'duplicate_procedure': symbols.append(copy.deepcopy(next(s for s in symbols if s['name'] == typed.FUNCTION and s['st'] == 6)))
        if name == 'duplicate_signature': symbols.append(copy.deepcopy(next(s for s in symbols if s['name'].startswith(typed.FUNCTION + ':F'))))
        if name == 'duplicate_char': symbols.append(copy.deepcopy(next(s for s in symbols if s['name'].startswith('char:t'))))
        if name == 'duplicate_return_graph': symbols.append(dict(next(s for s in symbols if s['name'].startswith('char:t')), name='pointer:t449=*2'))
        if name == 'duplicate_array': symbols.append(copy.deepcopy(next(s for s in symbols if '=ar' in s['name'] and ';0;31;2' in s['name'])))
        if name in ['missing_end', 'bad_end']:
            start = next(i for i,s in enumerate(symbols) if s['name'].startswith(typed.FUNCTION + ':F'))
            end = next(s for s in symbols[start + 1:] if s['index'] == 0x8f324)
            if name == 'missing_end': end['name'] = 'wrong:F2'
            else: end['value'] += 4
        if name == 'overflow_bounds':
            for s in symbols:
                s['name'] = s['name'].replace(';0;31;2', ';0;4294967295;2')
        if name == 'bad_storage':
            for s in symbols:
                if s['name'].startswith('szName:'): s['sc'] = 2
        if name == 'duplicate_return_graph':
            import re
            tid = next(s['name'].split(':F')[1] for s in symbols if s['name'].startswith(typed.FUNCTION + ':F'))
            symbols[-1]['name'] = 'pointer:t' + tid + '=*2'
        reject(name, typed.local_type, units, SOURCE, typed.FUNCTION, 'szName', symbol.value, symbol.size)
    for name, declaration, extra in [
        ('short_array', 'char szName[31]', ''),
        ('int_cast', 'int szName[8]', ''),
        ('signed_cast', 'signed char szName[32]', ''),
        ('unsigned_cast', 'unsigned char szName[32]', ''),
        ('matrix_cast', 'char szName[4][8]', ''),
        ('alignment', 'char szName[32] __attribute__((aligned(16)))', ''),
        ('extra_bss', 'char szName[32]', 'static char other[16]; other[0] = id;'),
        ('nonzero', 'char szName[32] = {1}', '')]:
        text = 'struct ZSysInput { char *GetDeviceName(int); };\nchar *ZSysInput::GetDeviceName(int id) { static ' + declaration + '; ' + extra + ' ((char*)szName)[0] = id; return (char*)szName; }\n'
        path.write_text(text)
        (WORK / (name + '.cpp')).write_text(text)
        obj = issue(name, tc, integrity, image, docker)
        reason = reject(name, typed.place, obj, reference, next(i for i,s in enumerate(obj.sections) if s.name == '.bss'), SOURCE)
        if name.endswith('cast'): assert 'return' not in reason
        if name == 'alignment': assert reason == 'alignment disagreement'
    path.write_text('struct ZSysInput { char *GetDeviceName(int); };\nchar *ZSysInput::GetDeviceName(int id) { static char szName[32]; szName[0] = id; return szName; }\n')
    wrong = issue('wrong-storage-body', tc, integrity, image, docker)
    assert typed.candidate_proof(wrong, SOURCE)['size'] == 32
    reason = reject('typed_storage_does_not_override_hints', compose_unit, reference, manifest, SOURCE, wrong)
    assert reason == 'typed buffer contradicts reference relocation hints'
    path.write_bytes(body)
    actual = issue('live', tc, integrity, image, docker)
    for name, field, value in [('local_binding', 'binding', 1), ('local_kind', 'kind', 1), ('local_visibility', 'other', 2), ('local_value', 'value', 4), ('function_binding', 'binding', 0)]:
        raw = typed.raw_symbols(actual)
        target_name = typed.FUNCTION if name == 'function_binding' else typed.LOCAL
        next(row for row in raw if row['name'] == target_name)[field] = value
        with patch.object(typed, 'raw_symbols', return_value=raw):
            reason = reject(name, typed.candidate_proof, actual, SOURCE)
        assert reason in ('candidate static symbol disagrees', 'wrong function identity or linkage')
    failed = WORK / 'inner-failure.o'
    failed.write_bytes(b'untrusted prior output')
    provenance._issued[str(failed.resolve())] = dict(source=SOURCE)
    original_run = subprocess.run
    def fail_compile(argv, **kwargs):
        if '-c' in argv:
            return subprocess.CompletedProcess(argv, 1, '', 'deliberate inner compile failure')
        return original_run(argv, **kwargs)
    with patch.object(provenance.subprocess, 'run', side_effect=fail_compile):
        reason = reject('inner_compile_failure', provenance.compile_typed_unit, SOURCE, failed, failed.with_suffix('.d'), tc, integrity, image, docker)
    assert 'deliberate inner compile failure' in reason
    assert not failed.exists() and str(failed.resolve()) not in provenance._issued
    for name, target in [('stale_source', path), ('stale_source_local_header', local), ('stale_generated_header', generated), ('stale_compiler', ROOT / tc['directory'] / tc['compiler']), ('stale_dependency_file', actual.path.with_suffix('.d')), ('mutated_object', actual.path), ('stale_tool', ROOT / 'tools/build_sources.py')]:
        saved = target.read_bytes()
        target.write_bytes(saved + b'\n')
        try:
            reject(name, typed.candidate_proof, actual, SOURCE)
        finally:
            target.write_bytes(saved)
    reject('runtime_prefix_mismatch', provenance.compile_typed_unit, SOURCE, WORK / 'prefix.o', WORK / 'prefix.d', tc, integrity, image, docker[:-1] + ['unverified'])
    copied = WORK / 'copied.o'; copied.write_bytes(actual.path.read_bytes())
    reject('copied_cache_object', typed.candidate_proof, ELF(copied), SOURCE)
    issued = dict(provenance._issued); provenance._issued.clear()
    reject('receipt_json_cannot_authorize', typed.candidate_proof, actual, SOURCE)
    provenance._issued.update(issued)
    replay = subprocess.run([sys.executable, '-c', 'from matching.typed_buffer import *; candidate_proof(ELF(ROOT / "build/static-buffer-tests/live.o"), SOURCE)'], cwd=ROOT, capture_output=True, check=False)
    assert replay.returncode != 0 and b'missing live canonical build provenance' in replay.stderr
    passed('fresh_process_cannot_replay', detail='separate process rejects persisted object without live compilation')
    reject('runtime_identity', provenance.tool_state, tc, integrity, 'sha256:' + '0' * 64)
    from matching.original_type import debug_extent
    original_units = debug_units(reference, ['engine/system/sysinput.cpp'])
    original_rows = [dict(row, is_stab=row['index'] >> 8 == 0x8f3, stab=row['index'] & 255) for row in original_units[0]['symbols']]
    for name in ['original_char', 'original_array', 'original_scope', 'original_end']:
        changed = copy.deepcopy(original_rows)
        if name == 'original_char':
            for row in changed:
                if row['name'] == 'char:t2=r2;0;127;': row['name'] = 'signed char:t2=r2;0;127;'
        if name == 'original_array':
            changed.append(copy.deepcopy(next(row for row in changed if '416=ar71;0;31;2' in row['name'])))
        if name == 'original_scope':
            changed.append(copy.deepcopy(next(row for row in changed if row['name'].startswith(typed.FUNCTION + ':F'))))
        if name == 'original_end':
            start = next(i for i,row in enumerate(changed) if row['name'].startswith(typed.FUNCTION + ':F'))
            end = next(row for row in changed[start + 1:] if row['is_stab'] and row['stab'] == 36)
            end['name'] = 'other:F2'
        reject(name, debug_extent, changed, typed.FUNCTION, 'szName')
    for name in ['truncated_header', 'table_length', 'unit_string_bounds', 'invalid_utf8']:
        bad = copy.deepcopy(actual)
        section = next(section for section in bad.sections if section.name == '.mdebug')
        data = bytearray(bad.data)
        if name == 'truncated_header':
            from dataclasses import replace
            bad.sections = [replace(section, size=8) if section.name == '.mdebug' else section for section in bad.sections]
        if name == 'table_length': struct.pack_into('<I', data, section.offset + 4 + 7 * 4, 0xffffffff)
        if name == 'unit_string_bounds':
            header = struct.unpack_from('<HH23I', data, section.offset)[2:]
            struct.pack_into('<I', data, header[18] + 12, 0xffffffff)
        if name == 'invalid_utf8':
            header = struct.unpack_from('<HH23I', data, section.offset)[2:]
            data[header[14] + 1] = 0xff
        bad.data = bytes(data)
        reject(name, debug_units, bad, [SOURCE])
    restored = issue('restored', tc, integrity, image, docker)
    assert typed.candidate_proof(restored, SOURCE)['size'] == 32
    passed('fresh_recompile_after_mutation')
    (WORK / 'results.json').write_text(json.dumps(RESULTS, indent=2))
    print(json.dumps(RESULTS, indent=2))


if __name__ == '__main__':
    if len(sys.argv) != 2 or sys.argv[1] != '--disposable-worker' or not (ROOT / 'build/disposable-fixture.json').is_file():
        raise ValueError('run make test-static-buffer; worker requires a disposable fixture')
    marker = json.loads((ROOT / 'build/disposable-fixture.json').read_text())
    if marker['root'] != str(ROOT) or not ROOT.is_relative_to(pathlib.Path(marker['parent']) / 'build'):
        raise ValueError('invalid disposable fixture root')
    paths = [ROOT / SOURCE, ROOT / SOURCE.rsplit('/', 1)[0] / 'static-buffer-local.h', ROOT / 'build/static-buffer-generated.h']
    saved = [(path, path.read_bytes() if path.exists() else None) for path in paths]
    try:
        main()
    finally:
        for path, data in saved:
            if data is None:
                path.unlink(missing_ok=True)
            else:
                path.write_bytes(data)
