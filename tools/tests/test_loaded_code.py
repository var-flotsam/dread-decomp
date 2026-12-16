"""Tests for tools/dread/loaded_code.py: a key of code reads each tools/ module as this process imported it, and a
definition the key leaves out does not start while the guard is on (review of #1278)."""

import hashlib
import importlib
import itertools
import shutil
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import loaded_code

_names = itertools.count()


class Fixture(unittest.TestCase):
    """A folder standing for tools/ (loaded_code.TOOLS), on sys.path, with loaded_code's record of it empty."""

    def setUp(self):
        self.tools = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, self.tools, True)
        sys.path.insert(0, str(self.tools))
        self.addCleanup(sys.path.remove, str(self.tools))
        for name, value in (("TOOLS", self.tools), ("_imported", {}), ("_digests", {}), ("_used", {}), ("_paths", {}),
                            ("_guarded", {}), ("_noted", 0), ("_verified", -1)):
            p = mock.patch.object(loaded_code, name, value)
            p.start()
            self.addCleanup(p.stop)
        loaded_code.install()
        self.modules: list[str] = []
        self.addCleanup(self.forget)

    def forget(self):
        for name in self.modules:
            sys.modules.pop(name, None)

    def module(self, text: str, folder: str = "") -> tuple[str, Path]:
        """A new module's name (unique in this process) and its file, written with `text`."""
        name = f"loaded_code_probe_{next(_names)}"
        path = self.tools / folder / f"{name}.py"
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_bytes(textwrap.dedent(text).encode())   # (its bytes as given: no line ends translated)
        self.modules.append(name)
        importlib.invalidate_caches()
        return name, path

    def load(self, name: str):
        importlib.invalidate_caches()
        return importlib.import_module(name)


class ImportedBytes(Fixture):
    def test_a_key_reads_the_code_imported_not_the_file_now(self):
        # Review of #1278 (finding 1): check.py took its key after the lock's wait, from the files then, while it runs
        # the code it imported before; a fast-forward of tools/ during the wait gave the new code's key to the old
        # code's diffs
        name, path = self.module("X = 1\n")
        mod = self.load(name)
        path.write_bytes(b"X = 2\n")
        self.assertEqual(mod.X, 1)
        self.assertEqual(loaded_code.data(path), b"X = 1\n")
        self.assertEqual(loaded_code.text(path), "X = 1\n")
        self.assertEqual(loaded_code.digest(path), hashlib.sha256(b"X = 1\n").hexdigest())
        loaded_code.verify()

    def test_a_module_imported_after_the_key_with_other_bytes_fails(self):
        # (a module a function imports at its first call: the key read its file before the process ran its code)
        name, path = self.module("Y = 1\n")
        self.assertEqual(loaded_code.data(path), b"Y = 1\n")   # the key, before the import
        path.write_bytes(b"Y = 2\n")
        self.load(name)
        with self.assertRaises(loaded_code.Changed):
            loaded_code.verify()

    def test_a_module_imported_after_the_key_with_the_same_bytes_passes(self):
        name, path = self.module("Y = 1\n")
        loaded_code.data(path)
        self.load(name)
        loaded_code.verify()
        self.assertEqual(loaded_code.data(path), b"Y = 1\n")

    def test_one_file_imported_twice_with_other_bytes_fails(self):
        name, path = self.module("Z = 1\n", "pkg")
        (self.tools / "pkg" / "__init__.py").write_text("", encoding="utf-8")
        self.modules.append("pkg")
        sys.path.insert(0, str(self.tools / "pkg"))
        self.addCleanup(sys.path.remove, str(self.tools / "pkg"))
        self.load(name)
        loaded_code.data(path)
        path.write_bytes(b"Z = 2\n")
        self.modules.append(f"pkg.{name}")
        self.load(f"pkg.{name}")   # (the same file, under another name: other code)
        with self.assertRaises(loaded_code.Changed):
            loaded_code.verify()
        with self.assertRaises(loaded_code.Changed):
            loaded_code.data(path)

    def test_a_file_outside_tools_is_read_as_it_is(self):
        outside = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, outside, True)
        (outside / "data.txt").write_bytes(b"one")
        self.assertEqual(loaded_code.data(outside / "data.txt"), b"one")
        (outside / "data.txt").write_bytes(b"two")
        self.assertEqual(loaded_code.data(outside / "data.txt"), b"two")
        loaded_code.verify()


REGISTRY = '''
HOOKS = []


def hook(f):
    HOOKS.append(f)
    return f


@hook
def report(x):
    return [x]


class Report:
    def show(self):
        return 1


def made():
    def inner():
        return 2
    return inner


def steps():
    yield 1
    yield 2


def run(again=False):
    return run() if again else 0


def diff(x):
    return [h(x) for h in HOOKS]
'''


class Guard(Fixture):
    """While the guard is on, a definition left out starts by no name: it stops the run (finding 2's other side)."""

    def setUp(self):
        super().setUp()
        name, self.path = self.module(REGISTRY)
        self.mod = self.load(name)
        self.name = name
        self.left = {self.path: (frozenset({"report", "Report", "made", "steps"}), frozenset({"run"}))}

    def test_code_left_out_reached_through_a_registry_stops_the_run(self):
        with self.assertRaises(loaded_code.LeftOutRan) as caught:
            with loaded_code.guard(self.left):
                self.mod.diff(1)
        self.assertIn("report", str(caught.exception))
        self.assertEqual(self.mod.diff(1), [[1]])   # (the guard off: as before)

    def test_what_a_left_out_definition_holds_is_watched_too(self):
        inner = self.mod.made()
        gen = self.mod.steps()
        next(gen)
        obj = self.mod.Report()
        for call in (inner, lambda: next(gen), obj.show, lambda: self.mod.run(again=True)):
            with self.assertRaises(loaded_code.LeftOutRan):
                with loaded_code.guard(self.left):
                    call()
        self.assertEqual((inner(), obj.show(), self.mod.run()), (2, 1, 0))

    def test_code_held_runs(self):
        with loaded_code.guard({self.path: (frozenset({"report"}), frozenset())}):
            self.assertEqual(self.mod.hook(len), len)
            self.assertEqual(self.mod.HOOKS[-1], len)

    def test_an_import_that_would_load_a_watched_file_again_stops_the_run(self):
        # (its definitions would be new code, unwatched: here the module taken out of sys.modules and imported again)
        saved = sys.modules.pop(self.name)
        self.addCleanup(sys.modules.__setitem__, self.name, saved)
        with self.assertRaises(loaded_code.LeftOutRan):
            with loaded_code.guard(self.left):
                self.load(self.name)
        self.assertNotIn(self.name, sys.modules)
        self.assertEqual(loaded_code._guarded, {self.path: 0})
        self.assertIsNot(self.load(self.name), saved)   # (the guard off: as before)


if __name__ == "__main__":
    unittest.main()
