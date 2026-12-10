"""tools/equiv_test.py's lock on data/equivalence.csv (table_lock(): tools/dread/runlock.py under another name):
a writer holds `<table>.lock` while it reads, changes and rewrites the table, and a second writer waits or fails
clearly. A temporary table only; no game data."""

import os
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import equiv_test
from dread import runlock


class TableLock(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.table = Path(self.tmp.name) / "equivalence.csv"
        equiv_test.write_table({0x7100000100: {"address": "0x7100000100", "digest": "d", "verdict": "fail",
                                               "rules": "1", "detail": ""}}, self.table)
        env = mock.patch.dict(os.environ)
        env.start()
        os.environ.pop(runlock.ENV, None)
        self.addCleanup(env.stop)

    def lockfile(self) -> Path:
        return self.table.with_name(self.table.name + ".lock")

    def test_a_second_writer_fails_clearly(self):
        lines = []
        with equiv_test.table_lock(self.table):
            self.assertTrue(self.lockfile().exists())
            with self.assertRaises(runlock.Busy) as e:
                with equiv_test.table_lock(self.table, wait=0, say=lines.append):
                    pass
        msg = str(e.exception)
        self.assertIn("equivalence.csv.lock", msg)
        self.assertIn("equiv_test.py (writing equivalence.csv)", msg)
        self.assertNotIn("--wait", msg)   # equiv_test.py has no such option
        self.assertFalse(self.lockfile().exists())

    def test_the_table_lock_exports_no_token_and_is_not_check_lock(self):
        with equiv_test.table_lock(self.table) as lk:
            self.assertNotIn(runlock.ENV, os.environ)
            self.assertFalse((self.table.parent / runlock.LOCK_NAME).exists())
            # check.py's lock on the same directory is a separate lock
            with runlock.RunLock(self.table.parent, "check.py", wait=0) as other:
                self.assertEqual(os.environ.get(runlock.ENV), other.token)
            self.assertIsNotNone(lk.token)
        self.assertNotIn(runlock.ENV, os.environ)

    def test_record_and_prune_write_under_the_lock(self):
        seen = []
        real = equiv_test.write_table

        def spy(rows, path=equiv_test.TABLE):
            seen.append(self.lockfile().exists())
            real(rows, path)
        out = [{"file": "src/x.cpp", "address": "0x7100000200", "digest": "e", "verdict": "proved", "detail": "",
                "rules": equiv_test.RULES, "proof": "walk", "crosscheck": "pass"}]
        with mock.patch.object(equiv_test, "write_table", spy):
            equiv_test.record(out, self.table)
        self.assertEqual(seen, [True])
        self.assertEqual(sorted(equiv_test.read_table(self.table)), [0x7100000100, 0x7100000200])
        self.assertFalse(self.lockfile().exists())

    def test_record_waits_for_a_held_table(self):
        out = [{"file": "src/x.cpp", "address": "0x7100000200", "digest": "e", "verdict": "proved", "detail": ""}]
        with equiv_test.table_lock(self.table):
            with mock.patch.object(equiv_test, "TABLE_WAIT", 0):
                with self.assertRaises(runlock.Busy):
                    equiv_test.record(out, self.table)
        self.assertEqual(sorted(equiv_test.read_table(self.table)), [0x7100000100])   # nothing written


if __name__ == "__main__":
    unittest.main()
