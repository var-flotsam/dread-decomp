"""Tests for tools/dread/loaded_code.py: a key of code reads each tools/ module as this process imported it, and the
process runs exactly those bytes (review of #1278)."""

import hashlib
import importlib
import importlib.machinery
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
    """A folder standing for tools/ (loaded_code.TOOLS) and for the repository (loaded_code.ROOTS), on sys.path, with
    loaded_code's record of it empty."""

    def setUp(self):
        self.tools = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, self.tools, True)
        sys.path.insert(0, str(self.tools))
        self.addCleanup(sys.path.remove, str(self.tools))
        for name, value in (("TOOLS", self.tools), ("ROOTS", (self.tools,)), ("_imported", {}), ("_digests", {}),
                            ("_used", {}), ("_paths", {}), ("_kinds", {}), ("_refused", {}), ("_strict", False),
                            ("_keys", {}), ("_noted", 0), ("_verified", (None, False))):
            p = mock.patch.object(loaded_code, name, value, create=True)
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

    def test_a_package_s_module_named_like_a_package_keeps_that_package_s_version(self):
        # Review of #1278, round 3 (minor): every closure file's stem counted as tools/'s own, so tools/dread/capstone.py
        # (imported as `from dread import capstone`) dropped capstone's version from the key, while `import capstone`
        # still loaded the installed one
        (self.tools / "pkg").mkdir()
        (self.tools / "pkg" / "__init__.py").write_text("", encoding="utf-8")
        (self.tools / "pkg" / "capstone.py").write_text("X = 1\n", encoding="utf-8")
        top = self.tools / "top.py"
        top.write_text("import capstone\nfrom pkg import capstone as ours\n", encoding="utf-8")
        files, packages = loaded_code.code(top)
        self.assertEqual({p.relative_to(self.tools).as_posix() for p in files},
                         {"top.py", "pkg/__init__.py", "pkg/capstone.py"})
        self.assertEqual([name for name, _versions in packages], ["capstone"])
        # (a top-level module of tools/ is its own: the closure holds its bytes)
        (self.tools / "capstone.py").write_text("Y = 1\n", encoding="utf-8")
        files, packages = loaded_code.code(top)
        self.assertIn("capstone.py", {p.name for p in files if p.parent == self.tools})
        self.assertEqual(packages, [])


class RelativeImports(unittest.TestCase):
    def test_the_closure_follows_relative_imports(self):
        # Review of #1278, round 3 (minor): import_graph skipped `from . import x`, so a strict verify refused every
        # honest run whose closure had one
        from dread import import_graph
        d = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, d, True)
        (d / "pkg" / "deep").mkdir(parents=True)
        for name, text in (("top.py", "from pkg import mod\n"), ("pkg/__init__.py", ""),
                           ("pkg/mod.py", "from . import sib\nfrom .other import X\n\ndef late():\n"
                                          "    from .deep import leaf\n"),
                           ("pkg/sib.py", ""), ("pkg/other.py", "X = 1\n"), ("pkg/unused.py", ""),
                           ("pkg/deep/__init__.py", ""), ("pkg/deep/leaf.py", "from .. import other\n")):
            (d / name).write_text(text, encoding="utf-8")
        found = {p.relative_to(d).as_posix() for p in import_graph.closure(d / "top.py", tools=d)}
        self.assertEqual(found, {"top.py", "pkg/__init__.py", "pkg/mod.py", "pkg/sib.py", "pkg/other.py",
                                 "pkg/deep/__init__.py", "pkg/deep/leaf.py"})


CHILD = """
import sys
from pathlib import Path
sys.path.insert(0, sys.argv[1])
sys.path.insert(0, sys.argv[2])
from dread import loaded_code
loaded_code.TOOLS = Path(sys.argv[2]).resolve()
loaded_code.ROOTS = (loaded_code.TOOLS,)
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
            loaded_code.ROOTS = (loaded_code.TOOLS,)
            try:
                loaded_code.install()
                print("ran", Y if "Y" in globals() else None)
            except loaded_code.Changed:
                print("refused")
            Y = 1
            """), encoding="utf-8")
        out = subprocess.run([sys.executable, str(script)], capture_output=True, text=True, timeout=120)
        self.assertEqual((out.returncode, out.stdout.strip()), (0, "refused"), out.stderr)


RULE_CHILD = """
import importlib
import sys
from pathlib import Path
sys.path.insert(0, sys.argv[1])
repo = Path(sys.argv[2]).resolve()
sys.path.insert(0, str(repo / "tools"))   # (first, as a tool puts it)
from dread import loaded_code
loaded_code.TOOLS = repo / "tools"
loaded_code.ROOTS = (repo,)
loaded_code.install()   # (this script is the program: the rule's refusals raise)
route, name = sys.argv[3], sys.argv[4]
if name in sys.modules:
    print("preloaded")
    sys.exit(0)
try:
    if route == "import":
        module = importlib.import_module(name)
    elif route == "file location":
        import importlib.util
        spec = importlib.util.spec_from_file_location(name, repo / "tools" / f"{name}.py")
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
    elif route == "path entry":
        sys.path.insert(0, str(repo / "data" / "pyext"))
        module = importlib.import_module(name)
    elif route == "key":
        module = importlib.import_module(name)
        import dataclasses, collections   # (code the standard library makes and runs: not the repository's)
        dataclasses.make_dataclass("Made", ["a"])
        collections.namedtuple("Pair", "a b")
        loaded_code.key(repo / "tools" / f"{name}.py")
    loaded_code.verify(strict=True)
    print("ran", Path(module.__file__).resolve().relative_to(repo).as_posix(), getattr(module, "WHO", ""))
except loaded_code.Changed as e:
    print("refused", getattr(e, "again", None), e)
"""


class Rule(unittest.TestCase):
    """Run as the program, no code from a file of the repository runs unless the process recorded its bytes and
    compiled the code from them, and no result is kept unless the key read every file recorded (review of #1278,
    round 3: a sourceless tools/capstone.pyc, a file loaded by its location, a module under another folder of the
    repository each ran code no key held, the key unchanged). In a child process, with a folder standing for the
    repository and its tools/."""

    def setUp(self):
        self.repo = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, self.repo, True)
        (self.repo / "tools").mkdir()

    def write(self, rel: str, text: str) -> Path:
        path = self.repo / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(textwrap.dedent(text), encoding="utf-8")
        return path

    def run_child(self, route: str, name: str) -> str:
        env = {k: v for k, v in os.environ.items() if k != "PYTHONPATH"}
        out = subprocess.run([sys.executable, "-c", RULE_CHILD, str(TOOLS), str(self.repo), route, name],
                             capture_output=True, text=True, env=env, timeout=120)
        self.assertEqual(out.returncode, 0, out.stderr)
        found = out.stdout.strip()
        if found == "preloaded":
            self.skipTest(f"{name} is imported at the interpreter's start")
        return found

    def assertRefused(self, found: str, rel: str):
        self.assertTrue(found.startswith("refused False "), found)   # (running again does not help)
        self.assertIn(rel, found)

    def test_a_sourceless_module_in_tools_that_shadows_a_package_is_refused(self):
        # (round 3, blocking 1: tools/capstone.pyc, compiled from a wrapper, was imported in place of capstone)
        import py_compile
        source = self.write("pyc_source/wrapper.py", "WHO = 'shadow'\n")
        py_compile.compile(str(source), cfile=str(self.repo / "tools" / "capstone.pyc"), doraise=True)
        self.assertRefused(self.run_child("import", "capstone"), "tools/capstone.pyc")

    def test_an_extension_module_in_tools_is_refused(self):
        # (the same route with an extension module: a copy of one of the standard library's, under its own name)
        for name in ("_queue", "_bz2", "_lzma", "select", "_ctypes", "_decimal"):
            spec = importlib.util.find_spec(name)
            if spec is not None and isinstance(spec.loader, importlib.machinery.ExtensionFileLoader):
                break
        else:
            self.skipTest("no extension module of the standard library to copy")
        target = self.repo / "tools" / Path(spec.origin).name
        shutil.copyfile(spec.origin, target)
        self.assertRefused(self.run_child("import", name), f"tools/{target.name}")

    def test_a_tools_file_run_from_its_location_is_refused(self):
        # (round 3, blocking 2, route A: importlib.util.spec_from_file_location and exec_module)
        self.write("tools/helper.py", "WHO = 'by location'\n")
        self.assertRefused(self.run_child("file location", "helper"), "tools/helper.py")

    def test_a_module_under_another_folder_of_the_repository_is_refused(self):
        # (round 3, blocking 2, route B: a folder put on sys.path in a form the key's import graph does not follow)
        self.write("data/pyext/helper_ext.py", "WHO = 'outside tools'\n")
        self.assertRefused(self.run_child("path entry", "helper_ext"), "data/pyext/helper_ext.py")

    def test_an_honest_program_runs(self):
        # (its modules imported by statements the key follows, relative imports among them; the standard library
        # making and running code of its own)
        self.write("tools/top.py", "from pkg import mod\nWHO = mod.WHO\n")
        self.write("tools/pkg/__init__.py", "")
        self.write("tools/pkg/mod.py", "from . import sib\nfrom .other import X\nWHO = sib.WHO + X\n")
        self.write("tools/pkg/sib.py", "WHO = 'honest'\n")
        self.write("tools/pkg/other.py", "X = ''\n")
        self.assertEqual(self.run_child("key", "top"), "ran tools/top.py honest")


if __name__ == "__main__":
    unittest.main()
