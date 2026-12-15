import unittest

from tools.port import script_sdk


class EngineHeaderTests(unittest.TestCase):
    def test_generated_headers_are_up_to_date(self):
        for path, generate in script_sdk.GENERATED_HEADERS:
            self.assertEqual(path.read_text(), generate(), path.name)


if __name__ == '__main__':
    unittest.main()
