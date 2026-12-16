"""tools/check.py run()'s wiring of its warnings (owner, 2026-12-15, the friction audit's package 13): a REFS line no
longer fails the run, and a claim row whose code changed is written `stale` only by --update and never after a
failed compile (whose objects are missing, so every function would look changed).

Every step of run() that compiles, diffs or reads the tree is a stand-in: no toolchain, dump or source is read."""

import argparse
import contextlib
import io
import types
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

try:
    import check
except ImportError:  # pyelftools missing
    check = None

ROW = {"address": "0x7100000100", "digest": "a3:old", "verdict": "proved", "rules": "14", "detail": ""}


@unittest.skipIf(check is None, "pyelftools is not installed")
class RunWiring(unittest.TestCase):
    def setUp(self):
        self.refs = []          # what wrong_references() finds
        self.to_demote = {}     # what stale_verdicts() puts in its `demote` sink
        self.demoted = []       # each call of equiv_test.demote()
        self.objects = []       # compile_all()'s objects (None: a source that did not compile)

    def stale_verdicts(self, table, statuses, where, functional=frozenset(), warned=None, demote=None):
        demote.update(self.to_demote)
        return []

    def demote(self, rows):
        self.demoted.append(dict(rows))
        return sorted(rows)

    def run_check(self, update: bool) -> tuple[int, str]:
        args = argparse.Namespace(no_cache=False, compile_only=False, version="2.1.0", jobs=1, no_reloc=True,
                                  update=update, all=False)
        tree = types.SimpleNamespace(statics_ok=0, statics_problems=[], owned_ok=0, owned_problems=[],
                                     statics_uses={}, owned_found={}, instances={}, statics_recordable={})
        srcs = [Path(f"src/game/S{i}.cpp") for i in range(len(self.objects))]
        stand_ins = {
            "load_csv": lambda: ({}, {}), "csv_by_name": lambda rows: {}, "sources": lambda: srcs,
            "compile_all": lambda version, s, jobs, cache: (list(self.objects), 0),
            "diff_all": lambda *a: ({}, 0), "diff_inputs": lambda *a: "", "sample_dirs": lambda: [],
            "write_tag_index": lambda *a: None, "tree_verdicts": lambda *a: tree, "tag_findings": lambda *a: ({}, {}),
            "wrong_references": lambda *a: list(self.refs), "stale_verdicts": self.stale_verdicts,
            "prune_orphans": lambda version: 0,
        }
        with contextlib.ExitStack() as stack:
            for name, fn in stand_ins.items():
                stack.enter_context(mock.patch.object(check, name, fn))
            stack.enter_context(mock.patch.object(check.asmdiff, "Original",
                                                  lambda version: types.SimpleNamespace(region=None)))
            stack.enter_context(mock.patch.object(check.inline_statics, "read", lambda: {}))
            stack.enter_context(mock.patch.object(check.equiv_test, "read_table", lambda *a: {}))
            stack.enter_context(mock.patch.object(check.equiv_test, "demote", self.demote))
            out = stack.enter_context(contextlib.redirect_stdout(io.StringIO()))
            code = check.run(args)
        return code, out.getvalue()

    def test_a_refs_line_is_a_warning_not_a_failure(self):
        self.refs = [("0x7100000200", "fn_7100000200", "calls fn_1 where the original calls fn_2")]
        code, out = self.run_check(update=False)
        self.assertEqual(code, 0, out)
        self.assertIn("REFS  0x7100000200  fn_7100000200: calls fn_1", out)
        self.assertIn("(a warning:", out)

    def test_update_writes_a_changed_claim_stale(self):
        self.to_demote = {0x7100000100: ROW}
        code, out = self.run_check(update=True)
        self.assertEqual(code, 0, out)
        self.assertEqual(self.demoted, [{0x7100000100: ROW}])
        self.assertIn("EQUIV-DEMOTE  0x7100000100  its code changed since it was judged `proved`: written `stale`",
                      out)
        self.assertIn("commit data/equivalence.csv", out)

    def test_without_update_nothing_is_written(self):
        self.to_demote = {0x7100000100: ROW}
        code, out = self.run_check(update=False)
        self.assertEqual(code, 0, out)
        self.assertEqual(self.demoted, [])
        self.assertIn("EQUIV-DEMOTE  0x7100000100  its code changed since it was judged `proved`: --update writes "
                      "it `stale`", out)

    def test_a_failed_compile_demotes_nothing_even_with_update(self):
        self.to_demote = {0x7100000100: ROW}
        self.objects = [None]   # one source that did not compile
        code, out = self.run_check(update=True)
        self.assertEqual(code, 1, out)   # (the failed compile fails the run)
        self.assertEqual(self.demoted, [])
        self.assertNotIn("EQUIV-DEMOTE", out)


if __name__ == "__main__":
    unittest.main()
