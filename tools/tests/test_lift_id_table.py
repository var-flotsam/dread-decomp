"""tools/gen_lift.py: the game manager's id table guard is the hand-written GameManagerIdTable(), whose header
only the files that read it include. No game data. Skipped when pyelftools or capstone is not installed."""

import unittest

from tools.tests import _path  # noqa: F401

try:
    import gen_lift
except ImportError:  # pyelftools or capstone missing
    gen_lift = None


@unittest.skipIf(gen_lift is None, "gen_lift needs pyelftools and capstone")
class IdTable(unittest.TestCase):
    def test_guard_statement_is_the_helper(self):
        stmt, calls = gen_lift.GUARDS[0x7101cbbb20]
        self.assertEqual(stmt, "(void)GameManagerIdTable();")
        self.assertEqual(calls, [])
        self.assertIn(0x7101cbbb20, gen_lift.UNNAMED_GUARDS)

    def test_header_only_for_readers(self):
        reader = "void fn_7100000010() {\n    (void)GameManagerIdTable();\n    return;\n}"
        other = "void fn_7100000020() {\n    return;\n}"
        self.assertEqual(gen_lift.head_lines([other]), gen_lift.HEADER)
        head = gen_lift.head_lines([other, reader])
        self.assertEqual(head[0], gen_lift.HEADER[0])
        self.assertEqual(head[1], gen_lift.ID_TABLE_INCLUDE)
        self.assertEqual(head[2:], gen_lift.HEADER[1:])

    def test_no_own_singleton(self):
        self.assertFalse(any("Singleton" in line for line in gen_lift.HEADER))


if __name__ == "__main__":
    unittest.main()
