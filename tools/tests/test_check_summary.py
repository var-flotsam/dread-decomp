"""tools/check.py's summary line counts as tools/progress.py does: rows of status L (library) are left out and
reported apart (2026-12-07)."""

import unittest

from tools.tests import _path  # noqa: F401

try:
    import check
except ImportError:  # pyelftools missing
    check = None


def result(status: str):
    return (status, "name", 1.0)


@unittest.skipIf(check is None, "pyelftools is not installed")
class SummaryCounts(unittest.TestCase):
    def test_ordinary_rows_are_counted(self):
        results = {"0x1": result("O"), "0x2": result("m"), "0x3": result("M"), "0x4": result("W")}
        rows = {a: {"status": "U"} for a in results}
        counted, library = check.summary_counts(results, rows)
        self.assertEqual(counted, {"O": 1, "m": 1, "M": 1, "W": 1})
        self.assertEqual(library, {"O": 0, "m": 0, "M": 0, "W": 0})

    def test_library_rows_are_left_out_and_reported_apart(self):
        results = {"0x1": result("O"), "0x2": result("O"), "0x3": result("m"), "0x4": result("O")}
        rows = {"0x1": {"status": "O"}, "0x2": {"status": "L"}, "0x3": {"status": "L"}, "0x4": {"status": "L"}}
        counted, library = check.summary_counts(results, rows)
        self.assertEqual(counted, {"O": 1, "m": 0, "M": 0, "W": 0})
        self.assertEqual(library, {"O": 2, "m": 1, "M": 0, "W": 0})

    def test_an_address_with_no_row_is_counted(self):
        counted, library = check.summary_counts({"0x9": result("O")}, {})
        self.assertEqual(counted["O"], 1)
        self.assertEqual(sum(library.values()), 0)

    def test_clause_names_only_what_was_left_out(self):
        self.assertEqual(check.library_clause({"O": 16, "m": 2, "M": 0, "W": 0}),
                         " (library rows, not counted: O 16, m 2)")
        self.assertEqual(check.library_clause({"O": 0, "m": 0, "M": 0, "W": 0}), "")


if __name__ == "__main__":
    unittest.main()
