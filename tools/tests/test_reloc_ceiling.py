"""The ratchet on unchecked relocations: tools/dread/reloc_ceiling.py and check.py's use of it (review of
2026-12-01, V1). A count above its ceiling fails, an equal one passes, a lower one lowers the ceiling under
--update and never raises it. No game data or compiler: the relocation is hand-assembled."""

import argparse
import contextlib
import io
import struct
import tempfile
import unittest
from collections import Counter
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import reloc_ceiling

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

FN = "0x7100001000"
GEN = reloc_ceiling.GENERATED


class Ceiling(unittest.TestCase):
    def test_equal_passes(self):
        c = {(FN, "unresolved"): 2, (GEN, "unresolved"): 10}
        self.assertEqual(reloc_ceiling.rises(dict(c), c), [])
        self.assertEqual(reloc_ceiling.falls(dict(c), c), [])
        self.assertEqual(reloc_ceiling.lowered(dict(c), c), c)

    def test_rise_fails(self):
        c = {(FN, "unresolved"): 2, (GEN, "unresolved"): 10}
        now = {(FN, "unresolved"): 3, (GEN, "unresolved"): 11, ("0x7100002000", "section"): 1}
        self.assertEqual(reloc_ceiling.rises(now, c), [(GEN, "unresolved", 11, 10), (FN, "unresolved", 3, 2),
                                                       ("0x7100002000", "section", 1, 0)])
        # --update never raises: the rises stay rises against what it would write.
        self.assertEqual(reloc_ceiling.lowered(now, c), c)
        self.assertEqual(len(reloc_ceiling.rises(now, reloc_ceiling.lowered(now, c))), 3)

    def test_fall_lowers_under_update(self):
        c = {(FN, "unresolved"): 4, (FN, "section"): 1, (GEN, "unresolved"): 10}
        now = {(FN, "unresolved"): 1, (GEN, "unresolved"): 7}
        self.assertEqual(reloc_ceiling.falls(now, c), [(GEN, "unresolved", 7, 10), (FN, "section", 0, 1),
                                                       (FN, "unresolved", 1, 4)])
        self.assertEqual(reloc_ceiling.lowered(now, c), {(FN, "unresolved"): 1, (GEN, "unresolved"): 7})

    def test_raise_names_scopes(self):
        c = {(FN, "unresolved"): 1, (GEN, "unresolved"): 10}
        now = {(FN, "unresolved"): 2, (GEN, "unresolved"): 12, ("0x7100002000", "unresolved"): 1}
        self.assertEqual(reloc_ceiling.lowered(now, c, {FN}), {(FN, "unresolved"): 2, (GEN, "unresolved"): 10})
        self.assertEqual(reloc_ceiling.lowered(now, c, {"all"}), now)

    def test_file_round_trip(self):
        c = {("0x7100002000", "unresolved"): 1, (FN, "unresolved"): 3, (FN, "section"): 1, (GEN, "string"): 2,
             (GEN, "unresolved"): 9, ("0x7100003000", "unresolved"): 0}
        with tempfile.TemporaryDirectory() as d:
            p = Path(d) / "ceiling.csv"
            self.assertEqual(reloc_ceiling.read(p), {})
            reloc_ceiling.write(c, p)
            self.assertEqual(reloc_ceiling.read(p), {k: v for k, v in c.items() if v})
            self.assertEqual(p.read_text(encoding="utf-8").splitlines(),
                             ["scope,kind,count", "generated,string,2", "generated,unresolved,9",
                              "0x7100001000,section,1", "0x7100001000,unresolved,3", "0x7100002000,unresolved,1"])


class FakeOriginal:
    """One function's code and no imports."""

    def __init__(self, code: bytes):
        self.code = code

    def function(self, address: int) -> bytes:
        return self.code

    def plt_import(self, address: int):
        return None


@unittest.skipIf(asmdiff is None, "pyelftools not installed")
class MadeUpCallee(unittest.TestCase):
    """A matched function that calls a name with no address: counted unresolved, named, and the ratchet fails."""

    def report(self):
        relocs = {0: asmdiff.ObjReloc(asmdiff.CALL26, "_Z9MadeUpFnv", 0)}
        res = asmdiff.FunctionResult("fn_7100001000", int(FN, 16), 8, 8, relocs=relocs)
        code = struct.pack("<II", 0x94000010, 0xD65F03C0)  # bl +0x40; ret
        return asmdiff.check_relocs(res, FakeOriginal(code), lambda sym: None)

    def test_counted_and_named(self):
        rep = self.report()
        self.assertEqual((dict(rep.unchecked), rep.unresolved), ({"unresolved": 1}, [("_Z9MadeUpFnv", "call")]))

    def run_ratchet(self, ceiling: dict, update: bool, raise_scopes=None):
        rep = self.report()
        unchecked = Counter({(FN, k): n for k, n in rep.unchecked.items()})
        unresolved_of = {FN: [f"{use} MadeUpFn" for _, use in rep.unresolved]}
        args = argparse.Namespace(update=update, raise_reloc_ceiling=raise_scopes, version="2.1.0")
        out = io.StringIO()
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "reloc_ceiling.csv"
            reloc_ceiling.write(ceiling, path)
            with mock.patch.object(reloc_ceiling, "PATH", path), contextlib.redirect_stdout(out):
                rises = check.unchecked_ratchet(unchecked, unresolved_of, {FN: ("O", "fn_7100001000", 1.0)}, args,
                                                failed=False)
            return rises, out.getvalue(), reloc_ceiling.read(path)

    def test_new_unresolved_fails_with_its_target(self):
        rises, out, written = self.run_ratchet({}, update=True)
        self.assertEqual(rises, [(FN, "unresolved", 1, 0)])
        self.assertIn("UNCHECKED  0x7100001000  fn_7100001000  unresolved 1 > ceiling 0: call MadeUpFn", out)
        self.assertIn("name that resolves to its address", out)
        # The exact command that allows this one function, for a target that cannot carry an address.
        self.assertIn("  python tools/check.py --version 2.1.0 --update --raise-reloc-ceiling 0x7100001000\n", out)
        self.assertEqual(written, {})  # --update did not raise it

    def test_equal_passes_and_fall_is_written(self):
        rises, out, written = self.run_ratchet({(FN, "unresolved"): 1}, update=False)
        self.assertEqual((rises, written), ([], {(FN, "unresolved"): 1}))
        rises, out, written = self.run_ratchet({(FN, "unresolved"): 3}, update=False)
        self.assertEqual(rises, [])
        self.assertIn("--update` lowers", out)
        self.assertEqual(written, {(FN, "unresolved"): 3})
        rises, out, written = self.run_ratchet({(FN, "unresolved"): 3}, update=True)
        self.assertEqual((rises, written), ([], {(FN, "unresolved"): 1}))

    def test_raise_by_address(self):
        rises, out, written = self.run_ratchet({}, update=True, raise_scopes=[FN])
        self.assertEqual((rises, written), ([], {(FN, "unresolved"): 1}))
        self.assertEqual(check.raise_scopes("7100001000,generated"), [FN, GEN])
        with self.assertRaises(argparse.ArgumentTypeError):
            check.raise_scopes("fn_x")


if __name__ == "__main__":
    unittest.main()
