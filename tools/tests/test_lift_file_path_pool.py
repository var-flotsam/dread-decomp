"""The lifted code's file-path pool guard is base::global::EnsureFilePathPool, the hand-written inline helper,
not a copy of it: one helper, so its static and guard have one name in the whole tree (tools/gen_lift.py)."""
import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))

from tools import gen_lift  # noqa: E402


class FilePathPoolHelperTest(unittest.TestCase):
    def test_prelude_defines_no_copy_of_the_helper(self):
        text = "\n".join(gen_lift.HEADER)
        self.assertNotIn("EnsureFilePathPool", text)
        self.assertNotIn("fn_7100080570", text)
        self.assertIn("EnsureStringPool", text)  # the string pool's stays

    def test_use_is_found_outside_comments_only(self):
        self.assertTrue(gen_lift.uses_file_path_pool("    lift_guard::EnsureFilePathPool();"))
        self.assertFalse(gen_lift.uses_file_path_pool("    // lift_guard::EnsureFilePathPool();"))
        self.assertFalse(gen_lift.uses_file_path_pool("    lift_guard::EnsureStringPool();"))

    def test_a_user_includes_the_header_and_names_the_helper(self):
        head = gen_lift.head_lines(["    lift_guard::EnsureFilePathPool();"])
        self.assertIn(gen_lift.FILE_PATH_INCLUDE, head)
        self.assertEqual(head[-1], gen_lift.FILE_PATH_USING)
        self.assertLess(head.index(gen_lift.FILE_PATH_INCLUDE), head.index("namespace lift_guard {"))

    def test_others_include_neither(self):
        head = gen_lift.head_lines(["    lift_guard::EnsureStringPool();"])
        self.assertEqual(head, gen_lift.HEADER)

    def test_guard_table_still_names_the_helper(self):
        self.assertEqual(gen_lift.GUARDS[0x7101cba0c0][0], "lift_guard::EnsureFilePathPool();")


if __name__ == "__main__":
    unittest.main()
