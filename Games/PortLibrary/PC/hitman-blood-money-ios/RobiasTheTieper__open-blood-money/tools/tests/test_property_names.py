"""The property name table obm.world.props reads must match the game's property definitions."""

import re
import sys
import unittest
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(ROOT / "tools/port"))

import property_names


class PropertyNameTests(unittest.TestCase):
    def test_table_is_current(self):
        expected = property_names.render(property_names.SOURCE.read_text())
        self.assertEqual(property_names.OUTPUT.read_text(), expected, "run tools/port/property_names.py")

    def test_every_property_is_listed(self):
        text = property_names.SOURCE.read_text()
        definitions = re.findall(r"^(?:RTP::)?Z\w*Property\b.*? cProperties::NamespaceItem_\d+ = ", text, re.M)
        self.assertEqual(len(property_names.entries(text)), len(definitions))

    def test_stub_getters_are_marked(self):
        rows = {(row[1], row[2]): row for row in property_names.entries(property_names.SOURCE.read_text())}
        self.assertTrue(rows[("ZLNKOBJ", "AnimCollectionProperty")][6])
        self.assertTrue(rows[("ZInfoDisplay", "rText")][6])
        self.assertTrue(rows[("ZCHAROBJ", "Color")][6])
        self.assertFalse(rows[("ZLNKOBJ", "AnimCollectionProperty")][7])


if __name__ == "__main__":
    unittest.main()
