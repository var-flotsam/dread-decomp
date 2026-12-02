"""tools/check.py's NOTE-STALE warning: a NON_MATCHING note left on a function that matches (review, 2026-12-01)."""

import tempfile
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401

try:
    import check
except ImportError:  # pyelftools missing
    check = None


@unittest.skipIf(check is None, "pyelftools is not installed")
class StaleNotes(unittest.TestCase):
    MARKED = {"0x100": ("minor", "src/a.cpp"), "0x200": ("major", "src/a.cpp"),
              "0x300": ("functional", "src/b.cpp"), "0x400": ("minor", "src/b.cpp")}

    def test_only_a_note_on_a_matching_function_is_stale(self):
        statuses = {"0x100": "O", "0x200": "M", "0x300": "O", "0x400": "m", "0x500": "O"}
        self.assertEqual(check.stale_notes(statuses, self.MARKED),
                         [("0x100", "minor", "src/a.cpp"), ("0x300", "functional", "src/b.cpp")])

    def test_none_when_every_noted_function_differs(self):
        self.assertEqual(check.stale_notes({"0x100": "m", "0x200": "M", "0x300": "M", "0x400": "W"}, self.MARKED),
                         [])

    def test_the_annotations_it_reads_name_the_function_below_the_note(self):
        text = ("// NON_MATCHING(minor): registers\n"
                "int fn_7100000100(int x) { return x; }\n"
                "int fn_7100000200(int x) { return x; }\n")
        with tempfile.TemporaryDirectory() as tmp:
            src = Path(tmp) / "a.cpp"
            src.write_text(text, encoding="utf-8")
            self.assertEqual(check.annotations(src), {"fn_7100000100": "m"})


if __name__ == "__main__":
    unittest.main()
