"""port/modsdk/obm.lua must declare every function, event and constant the Lua runtime registers."""

from pathlib import Path
import re
import unittest

ROOT = Path(__file__).resolve().parents[2]
BINDINGS = sorted((ROOT / "port/engine/mods/_sdl").glob("modlua*.cpp"))
TYPES = ROOT / "port/modsdk/obm.lua"


def registration_tables(text):
    tables = {}
    for match in re.finditer(r"luaL_Reg\s+(\w+)\[\]\s*=\s*\{(.*?)\n\};", text, re.S):
        tables[match.group(1)] = re.findall(r'\{\s*"(\w+)"\s*,\s*\w+\s*\}', match.group(2))
    return tables


def registered_functions():
    texts = [path.read_text() for path in BINDINGS]
    tables = {}
    for text in texts:
        tables.update(registration_tables(text))
    names = set()
    for text in texts:
        for namespace, table in re.findall(r'ModLuaAddNamespace\(L,\s*"(\w+)",\s*(\w+)\)', text):
            names.update(f"obm.{namespace}.{name}" for name in tables[table])
        for table in re.findall(r"luaL_setfuncs\(L,\s*(s_\w+)", text):
            names.update(f"obm.{name}" for name in tables[table])
    mission = (ROOT / "port/engine/mods/_sdl/modluamission.cpp").read_text()
    names.update(f"obm.mission.{name}" for name in re.findall(r"^function M\.(\w+)\(", mission, re.M))
    return names


def fired_events():
    return {name for path in BINDINGS for name in re.findall(r'FireEvent\("(\w+)"', path.read_text())}


def declared_functions(text):
    return set(re.findall(r"^function (obm(?:\.\w+)+)\(", text, re.M))


def declared_events(text):
    alias = re.search(r"^---@alias obm\.Event\n((?:---\| .*\n)+)", text, re.M).group(1)
    return set(re.findall(r'"(\w+)"', alias))


def overloaded_events(text):
    return set(re.findall(r'^---@overload fun\(event: "(\w+)"', text, re.M))


class LuaTypeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.text = TYPES.read_text()

    def test_every_registered_function_is_declared(self):
        self.assertEqual(sorted(registered_functions() - declared_functions(self.text)), [])

    def test_every_declared_function_is_registered(self):
        self.assertEqual(sorted(declared_functions(self.text) - registered_functions()), [])

    def test_every_fired_event_is_declared_with_its_callback(self):
        self.assertEqual(declared_events(self.text), fired_events())
        self.assertEqual(overloaded_events(self.text), fired_events())

    def test_constants_and_the_api_table_are_declared(self):
        self.assertIn('obm.scripts.BLOCK = "__OBM_BLOCK__"', self.text)
        self.assertIn("__OBM_BLOCK__", (ROOT / "port/engine/mods/_sdl/modluascripts.cpp").read_text())
        self.assertRegex(self.text, r"---@type table<string, fun\(.*>\nobm\.api = \{\}\n")

    def test_every_function_documents_its_parameters(self):
        lines = self.text.splitlines()
        for index, line in enumerate(lines):
            match = re.match(r"function ([\w.:]+)\((.*)\) end$", line)
            if not match or not match.group(2):
                continue
            documented = set()
            cursor = index - 1
            while cursor >= 0 and lines[cursor].startswith("---"):
                param = re.match(r"---@param (\w+)\??", lines[cursor])
                if param:
                    documented.add(param.group(1))
                cursor -= 1
            with self.subTest(function=match.group(1)):
                self.assertEqual(documented, {name.strip() for name in match.group(2).split(",")})


if __name__ == "__main__":
    unittest.main()
