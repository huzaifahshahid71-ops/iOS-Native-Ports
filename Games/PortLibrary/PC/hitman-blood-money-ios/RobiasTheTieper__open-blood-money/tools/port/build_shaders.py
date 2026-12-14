#!/usr/bin/env python3
import argparse
import difflib
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from port_units import ROOT, load_port_config
from setup_port import dxc_prefix, naga_prefix, spirv_cross_prefix

STAGES = (('vertex', 'vs_6_0'), ('fragment', 'ps_6_0'))
COUNTS = ('samplers', 'storage_textures', 'storage_buffers', 'uniform_buffers')


def compile_stage(dxc, source, entry, profile, output):
    command = [str(dxc), '-spirv', '-T', profile, '-E', entry, '-fspv-target-env=vulkan1.1',
               '-O3', '-Fo', str(output), str(source)]
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode != 0:
        sys.exit(f'dxc failed for {source} {entry}:\n{result.stderr}')
    return output.read_bytes()


def compile_dxil(dxc, source, entry, profile, output):
    # Direct3D 12: the same HLSL, whose registers follow SDL GPU's spaces (the
    # vertex stage's textures and samplers in space0 and uniforms in space1, the
    # fragment stage's in space2 and space3). dxc validates and signs it with
    # the libdxil beside it.
    command = [str(dxc), '-T', profile, '-E', entry, '-O3', '-Fo', str(output), str(source)]
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode != 0:
        sys.exit(f'dxc (DXIL) failed for {source} {entry}:\n{result.stderr}')
    return output.read_bytes()


def validate_uniform_bindings(spirv_cross, spirv_path, stage, uniform_buffers):
    reflection = subprocess.run([str(spirv_cross), str(spirv_path), '--reflect'],
                                capture_output=True, text=True)
    if reflection.returncode != 0:
        sys.exit(f'spirv-cross reflection failed for {spirv_path}:\n{reflection.stderr}')
    # SDL GPU assigns distinct Vulkan descriptor sets to vertex and fragment
    # uniform buffers. Metal flattens each stage's bindings into buffer slots.
    expected_set = 1 if stage == 'vertex' else 3
    for buffer in json.loads(reflection.stdout).get('ubos', []):
        binding = buffer['binding']
        if buffer['set'] != expected_set or binding >= uniform_buffers:
            sys.exit(f"{spirv_path.name}: {buffer['name']} uses uniform set {buffer['set']}, binding {binding}; "
                     f"SDL GPU expects set {expected_set} with {uniform_buffers} declared uniform buffer(s)")


def convert_msl(spirv_cross, spirv_path, output):
    command = [str(spirv_cross), str(spirv_path), '--msl', '--msl-version', '20100', '--msl-decoration-binding',
               '--output', str(output)]
    result = subprocess.run(command, capture_output=True, text=True)
    if result.returncode != 0:
        sys.exit(f'spirv-cross failed for {spirv_path}:\n{result.stderr}')
    return output.read_text()


COMBINED = re.compile(r'\s*\[\[vk::combinedImageSampler\]\]\s*\[\[vk::binding\((\d+),\s*(\d+)\)\]\]\s*$')


def wgsl_hlsl(text):
    lines = []
    pending = None
    for line in text.splitlines():
        match = COMBINED.match(line)
        if match:
            pending = (int(match.group(1)), int(match.group(2)))
            continue
        if pending:
            slot, group = pending
            binding = 2 * slot + (1 if line.lstrip().startswith('SamplerState') else 0)
            lines.append(f'[[vk::binding({binding}, {group})]]')
            pending = None
        lines.append(line)
    return '\n'.join(lines) + '\n'


def convert_wgsl(naga, spirv_path, output):
    result = subprocess.run([str(naga), "--keep-coordinate-space", str(spirv_path), str(output)], capture_output=True, text=True)
    if result.returncode != 0:
        sys.exit(f'naga failed for {spirv_path}:\n{result.stderr}')
    return 'diagnostic(off, derivative_uniformity);\n' + output.read_text()


def generate_wgsl(dxc, naga, manifest, work):
    shaders = json.loads(manifest.read_text())
    sources = work / 'wgsl'
    sources.mkdir(parents=True, exist_ok=True)
    for header in manifest.parent.glob('*.hlsli'):
        (sources / header.name).write_text(header.read_text())
    lines = ['#include "engine/drawing/old/_sdl/shaderssdl.h"', '']
    records = []
    for shader in shaders:
        # Rewritten on every run: the work directory outlives a build, and a copy
        # left from an earlier one would compile the shader as it was then.
        source = sources / shader['source']
        write_if_changed(source, wgsl_hlsl((manifest.parent / shader['source']).read_text()))
        names = []
        for stage, profile in STAGES:
            name = f"{shader['name']}_{stage}"
            spirv_path = sources / f'{name}.spv'
            compile_stage(dxc, source, shader[stage]['entry'], profile, spirv_path)
            wgsl = convert_wgsl(naga, spirv_path, sources / f'{name}.wgsl')
            lines.append(f'static const char {name}_wgsl[] =')
            lines.extend(string_rows(wgsl))
            lines.append('    ;')
            lines.append('')
            names.append(f'{name}_wgsl')
        records.append('    { %s, %s },' % tuple(names))
    lines.append('const SShaderWgslSDL g_aShaderWgsl[] = {')
    lines.extend(records)
    lines.append('};')
    return '\n'.join(lines) + '\n'


def string_rows(text):
    for line in text.splitlines():
        escaped = line.replace('\\', '\\\\').replace('"', '\\"')
        yield f'    "{escaped}\\n"'


def byte_rows(data):
    for start in range(0, len(data), 16):
        yield '    ' + ', '.join(str(value) for value in data[start:start + 16]) + ','


def stage_counts(shader, stage):
    counts = shader.get(stage, {})
    return [str(counts.get(name, 0)) for name in COUNTS]


def generate_shaders(dxc, spirv_cross, manifest, work):
    shaders = json.loads(manifest.read_text())
    work.mkdir(parents=True, exist_ok=True)
    lines = ['#include "engine/drawing/old/_sdl/shaderssdl.h"', '']
    records = []
    for shader in shaders:
        source = manifest.parent / shader['source']
        names = []
        for stage, profile in STAGES:
            entry = shader[stage]['entry']
            name = f"{shader['name']}_{stage}"
            spirv_path = work / f'{name}.spv'
            data = compile_stage(dxc, source, entry, profile, spirv_path)
            validate_uniform_bindings(spirv_cross, spirv_path, stage, shader[stage].get('uniform_buffers', 0))
            msl = convert_msl(spirv_cross, spirv_path, work / f'{name}.metal')
            dxil = compile_dxil(dxc, source, entry, profile, work / f'{name}.dxil')
            lines.append(f'static const uint8 {name}[] = {{')
            lines.extend(byte_rows(data))
            lines.append('};')
            lines.append('')
            lines.append(f'static const char {name}_msl[] =')
            lines.extend(string_rows(msl))
            lines.append('    ;')
            lines.append('')
            lines.append(f'static const uint8 {name}_dxil[] = {{')
            lines.extend(byte_rows(dxil))
            lines.append('};')
            lines.append('')
            names.append(name)
        vertex, fragment = names
        records.append('    { "%s", "%s", %s, sizeof(%s), %s_msl, %s_dxil, sizeof(%s_dxil), %s, '
                       '"%s", %s, sizeof(%s), %s_msl, %s_dxil, sizeof(%s_dxil), %s },' % (
                           shader['name'], shader['vertex']['entry'], vertex, vertex, vertex, vertex, vertex,
                           ', '.join(stage_counts(shader, 'vertex')),
                           shader['fragment']['entry'], fragment, fragment, fragment, fragment, fragment,
                           ', '.join(stage_counts(shader, 'fragment'))))
    lines.append('const SShaderBlobSDL g_aShaderBlobs[] = {')
    lines.extend(records)
    lines.append('};')
    lines.append('')
    lines.append(f'const uint32 g_lNrShaderBlobs = {len(records)};')
    return '\n'.join(lines) + '\n'


def resolve_paths(arguments):
    config = load_port_config()
    dxc = arguments.dxc or (dxc_prefix(config) / 'bin/dxc')
    spirv_cross = arguments.spirv_cross or (spirv_cross_prefix(config) / 'bin/spirv-cross')
    manifest = arguments.manifest or (ROOT / 'port/shaders/shaders.json')
    output = arguments.output or (ROOT / 'port/shaders/generated/shaderssdl_generated.cpp')
    naga = arguments.naga or (naga_prefix(config) / 'bin/naga')
    wgsl_output = arguments.wgsl_output or (ROOT / 'port/shaders/generated/shaderswgsl_generated.cpp')
    return dxc, spirv_cross, manifest, output, naga, wgsl_output


def check_output(output, text, scratch_dir):
    if not output.exists():
        sys.exit(f'generated shader file missing: {output}')
    candidate = scratch_dir / output.name
    candidate.write_text(text)
    committed = output.read_text()
    generated = candidate.read_text()
    if committed == generated:
        print(f'{output.relative_to(ROOT)} is up to date')
        return 0
    diff = list(difflib.unified_diff(
        committed.splitlines(), generated.splitlines(),
        fromfile=str(output.relative_to(ROOT)), tofile='regenerated', lineterm=''))
    added = sum(1 for line in diff if line.startswith('+') and not line.startswith('+++'))
    removed = sum(1 for line in diff if line.startswith('-') and not line.startswith('---'))
    print(f'{output.relative_to(ROOT)} is stale: -{removed}/+{added} lines ({len(committed)} vs {len(generated)} bytes)',
          file=sys.stderr)
    for line in diff[:80]:
        print(line, file=sys.stderr)
    if len(diff) > 80:
        print(f'... ({len(diff) - 80} more diff lines)', file=sys.stderr)
    return 1


def check_shaders(dxc, spirv_cross, manifest, output, naga, wgsl_output, work, wgsl_only):
    """Compare the committed shader files with freshly generated ones. The native
    blob needs dxc and SPIRV-Cross (make port-setup); the WGSL needs dxc and naga,
    which only the web setup installs, so a plain check skips it without naga and
    --check --wgsl checks it alone."""
    if not dxc.exists():
        sys.exit(f'dxc not found at {dxc}; run make port-setup')
    if not wgsl_only and not spirv_cross.exists():
        sys.exit(f'spirv-cross not found at {spirv_cross}; run make port-setup')
    check_wgsl = wgsl_only or naga.exists()
    if wgsl_only and not naga.exists():
        sys.exit(f'naga not found at {naga}; run tools/port/setup_port.py --target web')
    (ROOT / 'build').mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix='check-shaders-', dir=ROOT / 'build') as scratch:
        scratch_dir = Path(scratch)
        work_dir = work or (scratch_dir / 'work')
        status = 0
        if not wgsl_only:
            status = check_output(output, generate_shaders(dxc, spirv_cross, manifest, work_dir), scratch_dir)
        if check_wgsl:
            status = check_output(wgsl_output, generate_wgsl(dxc, naga, manifest, work_dir), scratch_dir) or status
        else:
            print(f'{wgsl_output.relative_to(ROOT)} not checked: naga is not installed '
                  '(tools/port/setup_port.py --target web installs it)')
        return status


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument('--dxc', type=Path)
    parser.add_argument('--spirv-cross', type=Path)
    parser.add_argument('--manifest', type=Path)
    parser.add_argument('--work', type=Path)
    parser.add_argument('--output', type=Path)
    parser.add_argument('--naga', type=Path)
    parser.add_argument('--wgsl-output', type=Path)
    parser.add_argument('--wgsl', action='store_true')
    parser.add_argument('--check', action='store_true')
    arguments = parser.parse_args()
    dxc, spirv_cross, manifest, output, naga, wgsl_output = resolve_paths(arguments)
    if arguments.check:
        return check_shaders(dxc, spirv_cross, manifest, output, naga, wgsl_output, arguments.work, arguments.wgsl)
    work = arguments.work or (ROOT / 'build/port/cmake/shaders')
    if arguments.wgsl:
        write_if_changed(wgsl_output, generate_wgsl(dxc, naga, manifest, work))
        return 0
    write_if_changed(output, generate_shaders(dxc, spirv_cross, manifest, work))
    return 0


def write_if_changed(output, text):
    if not output.exists() or output.read_text() != text:
        output.write_text(text)


if __name__ == '__main__':
    sys.exit(main())
