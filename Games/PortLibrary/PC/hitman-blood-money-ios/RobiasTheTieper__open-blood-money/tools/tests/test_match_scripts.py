import contextlib
import tempfile
import unittest
from pathlib import Path
from types import SimpleNamespace
from unittest.mock import patch

from tools.port import match_scripts


class MatchScriptsTests(unittest.TestCase):
    def test_source_units_includes_module_support_and_rejects_unknown(self):
        explorer = SimpleNamespace(
            creators=[{'name': 'Guard'}],
            script_functions=lambda owner: [{'entry': 0}] if owner is None else [],
        )
        self.assertEqual(match_scripts.source_units(explorer), {'Guard': 'Guard', 'module-support': None})
        self.assertEqual(match_scripts.source_units(explorer, ['module-support']), {'module-support': None})
        with self.assertRaises(SystemExit):
            match_scripts.source_units(explorer, ['DoesNotExist'])

    def test_command_match_requires_all_functions_exact(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            src = root / 'src'
            out = root / 'out'
            (src / 'M00').mkdir(parents=True)
            (src / 'M00' / 'Guard.c').write_text('void f(void) {}\n')
            ctx = SimpleNamespace(
                explorer=SimpleNamespace(
                    code_regions=[(0, 16)],
                    functions={0: {'entry': 0, 'end': 16}},
                    creators=[{'name': 'Guard'}],
                    function_controllers={},
                    script_functions=lambda owner: [],
                ),
                preferred_controller_units={},
                names=SimpleNamespace(by_address={0: 'f'}, by_name={'f': 0}),
                script_functions=lambda owner: [{'entry': 0}],
            )
            args = SimpleNamespace(
                module='M00', scripts=[], list=False, diff=None, jobs=1,
                src=src, out=out, iso=Path('unused.iso'),
            )
            with contextlib.ExitStack() as stack:
                stack.enter_context(patch.object(match_scripts.script_explorer, 'load_disc_modules',
                                                 return_value={'M00': b''}))
                stack.enter_context(patch.object(match_scripts.script_explorer, 'Module'))
                stack.enter_context(patch.object(match_scripts, 'ModuleContext', return_value=ctx))
                stack.enter_context(patch.object(match_scripts, 'compile_units', return_value={'Guard': []}))
                match_obj = stack.enter_context(patch.object(match_scripts, 'match_object', return_value={}))
                # Missing function fails.
                self.assertEqual(match_scripts.command_match(args), 1)
                # Differing function fails.
                match_obj.return_value = {'f': (1, 4, 4, 1)}
                self.assertEqual(match_scripts.command_match(args), 1)
                # Exact function succeeds.
                match_obj.return_value = {'f': (0, 4, 4, 0)}
                self.assertEqual(match_scripts.command_match(args), 0)

    def test_src_scripts_contains_all_fourteen_levels(self):
        for level in match_scripts.LEVELS:
            level_dir = match_scripts.SOURCES / level
            self.assertTrue(level_dir.is_dir(), f'missing {level_dir}')
            self.assertTrue((level_dir / 'module-support.c').is_file(), f'missing module-support.c in {level}')

    def test_shared_scripts_manifest_resolves_cleanly(self):
        manifest = match_scripts.load_shared_manifest()
        self.assertEqual(set(manifest), set(match_scripts.LEVELS))
        referenced = set()
        for level in match_scripts.LEVELS:
            sources = match_scripts.level_script_sources(level)
            self.assertTrue(sources, level)
            stems = [path.stem for path in sources]
            self.assertEqual(len(stems), len(set(stems)), level)
            for stem in manifest[level]:
                referenced.add(stem)
                self.assertEqual(match_scripts.resolve_script_source(match_scripts.SOURCES, level, stem),
                                 match_scripts.SOURCES / 'Alllevels' / f'{stem}.c')
        on_disk = {path.stem for path in (match_scripts.SOURCES / 'Alllevels').glob('*.c')}
        self.assertEqual(referenced, on_disk)

    def test_shared_flags_apply_guards(self):
        with tempfile.TemporaryDirectory() as tmp:
            level_dir = Path(tmp) / 'M00'
            level_dir.mkdir()
            (level_dir / 'shared-scripts.h').write_text(
                '#ifndef M00_SHARED_SCRIPTS_H\n'
                '#define M00_SHARED_SCRIPTS_H\n'
                '#define SHARED_FLAG 1\n'
                '#endif\n'
            )
            defined = match_scripts.load_shared_flags(level_dir)
            self.assertEqual(defined, {'SHARED_FLAG'})
            source = (
                '#ifdef SHARED_FLAG\n'
                'const FUNCTIONCONTROLLER KeptIfdef = {};\n'
                '#else\n'
                'const FUNCTIONCONTROLLER DroppedElse = {};\n'
                '#endif\n'
                '#ifndef SHARED_FLAG\n'
                'const FUNCTIONCONTROLLER DroppedIfndef = {};\n'
                '#else\n'
                'const FUNCTIONCONTROLLER KeptElse = {};\n'
                '#endif\n'
                '#ifndef OTHER_FLAG\n'
                'const FUNCTIONCONTROLLER KeptIfndef = {};\n'
                '#endif\n'
            )
            expanded = match_scripts.apply_shared_flags(source, defined)
            self.assertIn('const FUNCTIONCONTROLLER KeptIfdef = {};', expanded)
            self.assertIn('const FUNCTIONCONTROLLER KeptElse = {};', expanded)
            self.assertIn('const FUNCTIONCONTROLLER KeptIfndef = {};', expanded)
            self.assertNotIn('DroppedElse', expanded)
            self.assertNotIn('DroppedIfndef', expanded)
            empty_expanded = match_scripts.apply_shared_flags(source, set())
            self.assertNotIn('KeptIfdef', empty_expanded)
            self.assertIn('DroppedElse', empty_expanded)

    def test_shared_headers_contain_only_ownership_flags(self):
        for level in match_scripts.LEVELS:
            header = match_scripts.SOURCES / level / 'shared-scripts.h'
            for line in header.read_text().splitlines():
                stripped = line.strip()
                if not stripped.startswith('#define '):
                    continue
                parts = stripped.split()
                if parts[1].endswith('_SHARED_SCRIPTS_H'):
                    self.assertEqual(len(parts), 2, f'{header}: {line}')
                else:
                    self.assertEqual(len(parts), 3, f'{header}: {line}')
                    self.assertEqual(parts[2], '1', f'{header}: {line}')


if __name__ == '__main__':
    unittest.main()
