"""Tests for tools/dread/loaded_code.py: a key of code reads each tools/ module as this process imported it, and the
process runs exactly those bytes (review of #1278)."""

import hashlib
import importlib
import importlib.util
import itertools
import marshal
import os
import shutil
import subprocess
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import loaded_code

TOOLS = Path(__file__).resolve().parents[1]
_names = itertools.count()


class Fixture(unittest.TestCase):
    """A folder standing for tools/ (loaded_code.TOOLS), on sys.path, with loaded_code's record of it empty."""

    def setUp(self):
        self.tools = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, self.tools, True)
        sys.path.insert(0, str(self.tools))
        self.addCleanup(sys.path.remove, str(self.tools))
        for name, value in (("TOOLS", self.tools), ("_imported", {}), ("_digests", {}), ("_used", {}), ("_paths", {}),
                            ("_keys", {}), ("_noted", 0), ("_verified", (-1, False))):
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

    def test_strict_a_module_no_key_read_fails(self):
        # (run as a program, the process's key must hold every tools/ module it imported: one imported by a string,
        # which no import statement names, is code the key does not describe)
        name, path = self.module("W = 1\n")
        self.load(name)
        loaded_code.verify()
        with self.assertRaises(loaded_code.Changed):
            loaded_code.verify(strict=True)
        loaded_code.data(path)   # (a key reads it)
        loaded_code.verify(strict=True)


class Key(Fixture):
    def test_every_byte_of_every_module_imported_is_in_the_key(self):
        _, helper = self.module("import json\nVALUE = 1\n")
        root, _ = self.module(f"import {helper.stem}\n\ndef late():\n    import {helper.stem}_late\n")
        (self.tools / f"{helper.stem}_late.py").write_text("LATE = 1\n", encoding="utf-8")
        path = self.tools / f"{root}.py"
        files, packages = loaded_code.code(path)
        self.assertEqual([p.name for p in files], sorted([path.name, helper.name, f"{helper.stem}_late.py"]))
        self.assertEqual(packages, [])   # (json: the standard library)
        base = loaded_code.key(path)
        self.assertEqual(base, loaded_code.key(path))
        loaded_code._keys.clear()
        for edit in (b"import json\nVALUE = 1\n\n", b"# -*- coding: latin-1 -*-\nimport json\nVALUE = 1\n"):
            with mock.patch.object(loaded_code, "data", lambda p, e=edit: e if Path(p) == helper else
                                   Path(p).read_bytes()):
                self.assertNotEqual(base, loaded_code.key(path), edit)
                loaded_code._keys.clear()


CHILD = """
import sys
from pathlib import Path
sys.path.insert(0, sys.argv[1])
sys.path.insert(0, sys.argv[2])
from dread import loaded_code
loaded_code.TOOLS = Path(sys.argv[2]).resolve()
if sys.argv[3] == "install first":
    loaded_code.install()
    import probe
    print("ran", probe.X, loaded_code.data(Path(probe.__file__)).decode().strip())
else:
    import probe   # (imported before install, as loaded_code's own package is)
    try:
        loaded_code.install()
        print("ran", probe.X, loaded_code.data(Path(probe.__file__)).decode().strip())
    except loaded_code.Changed:
        print("refused")
"""


class Bytecode(unittest.TestCase):
    """CPython runs a module's __pycache__ file while its recorded size and modification second match the source: a
    same-size edit within that second ran the old code under the new bytes' key (the second review of #1278). The
    process now runs what the key holds, or refuses. In a child process, with a folder standing for tools/."""

    def run_child(self, order: str) -> tuple[str, Path]:
        tmp = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, tmp, True)
        source = tmp / "probe.py"
        source.write_bytes(b"X = 1\n")
        stat = source.stat()
        stale = compile(b"X = 2\n", str(source), "exec", dont_inherit=True)   # (the same size: a one-byte edit)
        cache = Path(importlib.util.cache_from_source(str(source)))
        cache.parent.mkdir(parents=True, exist_ok=True)
        cache.write_bytes(importlib.util.MAGIC_NUMBER + (0).to_bytes(4, "little")
                          + (int(stat.st_mtime) & 0xFFFFFFFF).to_bytes(4, "little")
                          + (stat.st_size & 0xFFFFFFFF).to_bytes(4, "little") + marshal.dumps(stale))
        env = {k: v for k, v in os.environ.items() if k not in ("PYTHONDONTWRITEBYTECODE", "PYTHONPYCACHEPREFIX")}
        out = subprocess.run([sys.executable, "-c", CHILD, str(TOOLS), str(tmp), order], capture_output=True,
                             text=True, env=env, timeout=120)
        self.assertEqual(out.returncode, 0, out.stderr)
        return out.stdout.strip(), cache

    def test_a_module_imported_after_install_runs_the_bytes_recorded(self):
        found, cache = self.run_child("install first")
        self.assertEqual(found, "ran 1 X = 1")   # (CPython alone: 2, the __pycache__ file's)
        self.assertEqual(marshal.loads(cache.read_bytes()[16:]).co_consts[0], 2)   # (and it wrote none)

    def test_a_module_imported_before_install_from_a_stale_pycache_file_is_refused(self):
        self.assertEqual(self.run_child("import first")[0], "refused")

    def test_the_running_module_whose_file_changed_before_install_is_refused(self):
        # (the script itself: Python compiled it at its start, install() reads it later)
        tmp = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, tmp, True)
        script = tmp / "script.py"
        script.write_text(textwrap.dedent(f"""
            import sys
            from pathlib import Path
            here = Path(__file__)
            here.write_bytes(here.read_bytes().replace(b"Y = " + b"1", b"Y = " + b"2"))
            sys.path.insert(0, {str(TOOLS)!r})
            from dread import loaded_code
            loaded_code.TOOLS = here.parent.resolve()
            try:
                loaded_code.install()
                print("ran", Y if "Y" in globals() else None)
            except loaded_code.Changed:
                print("refused")
            Y = 1
            """), encoding="utf-8")
        out = subprocess.run([sys.executable, str(script)], capture_output=True, text=True, timeout=120)
        self.assertEqual((out.returncode, out.stdout.strip()), (0, "refused"), out.stderr)


if __name__ == "__main__":
    unittest.main()
