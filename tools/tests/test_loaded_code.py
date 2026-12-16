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

    def test_strict_a_module_of_sys_modules_from_a_file_not_recorded_fails(self):
        # (a module put in sys.modules from a file of the repository by other means than an import)
        import types
        path = self.tools / "stray_probe.py"
        path.write_text("W = 1\n", encoding="utf-8")
        name = f"loaded_code_probe_{next(_names)}"
        module = types.ModuleType(name)
        module.__file__ = str(path)
        sys.modules[name] = module
        self.modules.append(name)
        loaded_code.verify()
        with self.assertRaisesRegex(loaded_code.Changed, "stray_probe.py"):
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
    except loaded_code.Changed as e:
        print("refused", "runs other code" in str(e))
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
        self.assertEqual(self.run_child("import first")[0], "refused True")   # (for that, not as code before install)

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
            except loaded_code.Changed as e:
                print("refused", "runs other code" in str(e))
            Y = 1
            """), encoding="utf-8")
        out = subprocess.run([sys.executable, str(script)], capture_output=True, text=True, timeout=120)
        self.assertEqual((out.returncode, out.stdout.strip()), (0, "refused True"), out.stderr)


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
    elif route == "location":   # (a file loaded by its location, kept out of sys.modules: sys.argv[5], from repo)
        import importlib.util
        spec = importlib.util.spec_from_file_location(name, repo / sys.argv[5])
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
    elif route == "zipimporter":   # (a module of tools/helpers.zip, kept out of sys.modules; sys.argv[5:] after its name)
        import importlib.util, types, zipimport
        archive = str(repo / "tools" / "helpers.zip")
        spec = zipimport.zipimporter(archive + "".join(sys.argv[5:])).find_spec(name)
        module = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(module)
        module = types.SimpleNamespace(__file__=archive, WHO=module.WHO)
    elif route == "zip entry":   # (tools/helpers.zip put on sys.path)
        sys.path.insert(0, str(repo / "tools" / "helpers.zip"))
        module = importlib.import_module(name)
    elif route == "sourceless":   # (a SourcelessFileLoader given sys.argv[5], from repo, as written)
        import importlib.machinery, importlib.util, os
        loader = importlib.machinery.SourcelessFileLoader(name, os.path.join(str(repo), sys.argv[5]))
        module = importlib.util.module_from_spec(importlib.util.spec_from_loader(name, loader))
        loader.exec_module(module)
    elif route == "runpy":   # (tools/<name>.py run by runpy.run_path)
        import runpy, types
        found = runpy.run_path(str(repo / "tools" / f"{name}.py"))
        module = types.SimpleNamespace(__file__=str(repo / "tools" / f"{name}.py"), WHO=found["WHO"])
    elif route == "exec code":   # (a code object compiled from tools/<name>.py's text, run by exec)
        import types
        path = repo / "tools" / f"{name}.py"
        found = {}
        exec(compile(path.read_text(encoding="utf-8"), str(path), "exec"), found)
        module = types.SimpleNamespace(__file__=str(path), WHO=found["WHO"])
    elif route == "ctypes":   # (a library of the repository, sys.argv[5] from repo, loaded by ctypes)
        import ctypes, types
        ctypes.CDLL(str(repo / sys.argv[5]))
        module = types.SimpleNamespace(__file__=str(repo / sys.argv[5]), WHO="native")
    elif route == "site folder":   # (tools/ext added as a site folder: its .pth files' import lines run)
        import os, site, types
        site.addsitedir(str(repo / "tools" / "ext"))
        module = types.SimpleNamespace(__file__=str(repo / "tools" / "ext"), WHO=os.environ.get("PROBE_WHO", ""))
    elif route.startswith("child"):   # (a child process; what it printed)
        import subprocess, types
        script = repo / "tools" / f"{name}.py"
        if route == "child script":
            out = subprocess.run([sys.executable, str(script)], capture_output=True, text=True)
        elif route == "child shell":
            out = subprocess.run(f'"{sys.executable}" "{script}"', shell=True, capture_output=True, text=True)
        elif route == "child module":
            out = subprocess.run([sys.executable, "-m", name], cwd=repo / "tools", capture_output=True, text=True)
        elif route in ("child python", "child command"):   # (in tools/: sys.argv[5:], after sys.executable or alone)
            words = [w.replace("{tools}", str(repo / "tools")) for w in sys.argv[5:]]   # ({tools}: tools/'s path)
            words = [sys.executable, *words] if route == "child python" else words
            out = subprocess.run(words, cwd=repo / "tools", capture_output=True, text=True)
        else:   # (honest children: Python with code of its own, git, a pool's spawned worker)
            import concurrent.futures, multiprocessing
            out = subprocess.run([sys.executable, "-c", "print('python')"], capture_output=True, text=True)
            subprocess.run(["git", "--version"], capture_output=True, check=True)
            with concurrent.futures.ProcessPoolExecutor(1, mp_context=multiprocessing.get_context("spawn")) as pool:
                out.stdout += str(pool.submit(abs, -3).result())
        module = types.SimpleNamespace(__file__=str(script.parent), WHO=out.stdout.replace("\\n", ""))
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

    def run_child(self, route: str, name: str, *more: str) -> str:
        env = {k: v for k, v in os.environ.items() if k != "PYTHONPATH"}
        out = subprocess.run([sys.executable, "-c", RULE_CHILD, str(TOOLS), str(self.repo), route, name, *more],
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
        # (refused at the read of its __pycache__ file, the loader's first step, or at its code's exec)
        found = self.run_child("file location", "helper")
        self.assertRefused(found, "tools/")
        self.assertIn("helper.", found)

    def test_a_module_under_another_folder_of_the_repository_is_refused(self):
        # (round 3, blocking 2, route B: a folder put on sys.path in a form the key's import graph does not follow)
        self.write("data/pyext/helper_ext.py", "WHO = 'outside tools'\n")
        self.assertRefused(self.run_child("path entry", "helper_ext"), "data/pyext/helper_ext.py")

    def compiled_outside(self, text: str, target: Path, named: str = "helper.py") -> None:
        """`target` written as the bytecode of `text` compiled from a file outside the repository (its code objects'
        file name), as a stray .pyc compiled elsewhere is."""
        import py_compile
        outside = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, outside, True)
        source = outside / named
        source.parent.mkdir(parents=True, exist_ok=True)
        source.write_text(text, encoding="utf-8")
        target.parent.mkdir(parents=True, exist_ok=True)
        py_compile.compile(str(source), cfile=str(target), doraise=True)

    # Round 4's routes (review of #1278): sourceless or native code loaded by its location and kept out of sys.modules,
    # a .pth file of a folder added with site.addsitedir, and a tools/ script run as a child process. Each ran code no
    # key held, the key unchanged and the strict verify passing.

    def test_a_sourceless_file_run_by_its_location_is_refused(self):
        # (route pyc_location: spec_from_file_location on tools/helper.pyc, then exec_module)
        self.compiled_outside("WHO = 'sourceless'\n", self.repo / "tools" / "helper.pyc")
        self.assertRefused(self.run_child("location", "helper", "tools/helper.pyc"), "tools/helper.pyc")

    def test_another_worktree_s_pycache_file_run_by_its_location_is_refused(self):
        # (route pycache_of_other_worktree: its code objects name the other worktree's file)
        cached = Path(importlib.util.cache_from_source(str(self.repo / "tools" / "helper.py")))
        self.compiled_outside("WHO = 'other worktree'\n", cached, "dread-wt-other/tools/helper.py")
        rel = cached.relative_to(self.repo).as_posix()
        self.assertRefused(self.run_child("location", "helper", rel), rel)

    def test_a_zipped_sourceless_module_run_by_a_zipimporter_is_refused(self):
        # (route zipimporter_pyc: zipimport.zipimporter over tools/helpers.zip, its find_spec and exec_module)
        import zipfile
        member = self.repo / "member.pyc"
        self.compiled_outside("WHO = 'zipped'\n", member)
        with zipfile.ZipFile(self.repo / "tools" / "helpers.zip", "w") as z:
            z.write(member, "helper.pyc")
        self.assertRefused(self.run_child("zipimporter", "helper"), "tools/helpers.zip")

    def test_an_extension_module_loaded_by_its_location_is_refused(self):
        # (route ext_location: a copy of one of the standard library's, by spec_from_file_location)
        for name in ("_queue", "_bz2", "_lzma", "select", "_ctypes", "_decimal"):
            spec = importlib.util.find_spec(name)
            if spec is not None and isinstance(spec.loader, importlib.machinery.ExtensionFileLoader):
                break
        else:
            self.skipTest("no extension module of the standard library to copy")
        rel = f"tools/{Path(spec.origin).name}"
        shutil.copyfile(spec.origin, self.repo / rel)
        self.assertRefused(self.run_child("location", name, rel), rel)

    def test_a_pth_file_of_a_folder_added_as_a_site_folder_is_refused(self):
        # (route addsitedir_pth: site runs a .pth file's import lines as text)
        self.write("tools/ext/probe.pth", "import os; os.environ['PROBE_WHO'] = 'pth'\n")
        self.assertRefused(self.run_child("site folder", "probe_site"), "tools/ext/probe.pth")

    def test_a_tools_script_run_as_a_child_process_is_refused(self):
        # (route subprocess: [sys.executable, tools/helper.py])
        self.write("tools/helper.py", "print('child')\n")
        self.assertRefused(self.run_child("child script", "helper"), "tools/helper.py")

    def test_a_tools_script_run_as_a_child_process_through_a_shell_is_refused(self):
        self.write("tools/helper.py", "print('child')\n")
        self.assertRefused(self.run_child("child shell", "helper"), "tools/helper.py")

    def test_a_tools_module_run_as_a_child_process_with_dash_m_is_refused(self):
        self.write("tools/helper.py", "print('child')\n")
        self.assertRefused(self.run_child("child module", "helper"), "tools/helper.py")

    def test_honest_child_processes_run(self):
        # (Python with code of its own, git, a spawned worker of a pool: what check.py's runs start)
        self.assertEqual(self.run_child("child honest", "helper"), "ran tools python3")

    # Round 5's routes (review of #1278): a tools/ file run by a child's Python under another suffix or none, as a
    # folder, as a zip, after grouped options; a library loaded by ctypes; a sourceless file or a zip named with a
    # trailing dot or a data stream (Windows). Each ran code no key held, the key unchanged and the strict verify
    # passing.

    def test_a_tools_script_without_a_suffix_run_as_a_child_process_is_refused(self):
        # (route child_nosuffix)
        self.write("tools/helper", "print('child')\n")
        self.assertRefused(self.run_child("child python", "helper", "{tools}/helper"), "tools/helper")

    def test_a_tools_script_with_another_suffix_run_as_a_child_process_is_refused(self):
        # (route child_txt)
        self.write("tools/helper.txt", "print('child')\n")
        self.assertRefused(self.run_child("child python", "helper", "{tools}/helper.txt"), "tools/helper.txt")

    def test_a_tools_folder_with_a_main_run_as_a_child_process_is_refused(self):
        # (route child_dir: a folder with __main__.py)
        self.write("tools/helperdir/__main__.py", "print('child')\n")
        self.assertRefused(self.run_child("child python", "helper", "{tools}/helperdir"), "tools/helperdir")

    def test_a_tools_module_run_with_grouped_options_is_refused(self):
        # (route child_grouped_m: -Bm helper)
        self.write("tools/helper.py", "print('child')\n")
        self.assertRefused(self.run_child("child python", "helper", "-Bm", "helper"), "tools/helper.py")

    def test_a_tools_zip_application_with_another_suffix_run_as_a_child_process_is_refused(self):
        # (the zipapp tools/mask.bin, after options with an argument)
        import zipfile
        with zipfile.ZipFile(self.repo / "tools" / "mask.bin", "w") as z:
            z.writestr("__main__.py", "print('child')\n")
        self.assertRefused(self.run_child("child python", "helper", "-X", "utf8", "{tools}/mask.bin"), "tools/mask.bin")

    def test_a_tools_script_named_with_a_trailing_dot_run_as_a_child_process_is_refused(self):
        # (route child_py_trailing_dot: Windows drops the dot; elsewhere the name still resolves into the repository)
        self.write("tools/helper.py", "print('child')\n")
        self.assertRefused(self.run_child("child python", "helper", "{tools}/helper.py."), "tools/helper.py")

    def test_an_honest_command_with_python_as_an_argument_runs(self):
        # (git grep python tools/x.py: python is no program there)
        self.write("tools/helper.py", "print('child')\n")
        self.assertEqual(self.run_child("child command", "helper", "git", "grep", "--no-index", "python",
                                        "{tools}/helper.py"), "ran tools")

    def extension(self) -> Path:
        """The file of an extension module of the standard library (skips the test when there is none)."""
        for name in ("_queue", "_bz2", "_lzma", "select", "_ctypes", "_decimal"):
            spec = importlib.util.find_spec(name)
            if spec is not None and isinstance(spec.loader, importlib.machinery.ExtensionFileLoader):
                return Path(spec.origin)
        self.skipTest("no extension module of the standard library to copy")

    def test_a_library_of_the_repository_loaded_by_ctypes_is_refused(self):
        # (route ctypes_dll: a copy of an extension module as tools/helper.dll)
        shutil.copyfile(self.extension(), self.repo / "tools" / "helper.dll")
        self.assertRefused(self.run_child("ctypes", "helper", "tools/helper.dll"), "tools/helper.dll")

    def zipped(self) -> None:
        import zipfile
        member = self.repo / "member.pyc"
        self.compiled_outside("WHO = 'zipped'\n", member)
        with zipfile.ZipFile(self.repo / "tools" / "helpers.zip", "w") as z:
            z.write(member, "helper.pyc")

    @unittest.skipUnless(os.name == "nt", "Windows reads a trailing dot and ::$DATA as the file")
    def test_a_zip_named_with_a_trailing_dot_run_by_a_zipimporter_is_refused(self):
        # (route zipimporter_trailing_dot)
        self.zipped()
        self.assertRefused(self.run_child("zipimporter", "helper", "."), "tools/helpers.zip")

    @unittest.skipUnless(os.name == "nt", "Windows reads a trailing dot and ::$DATA as the file")
    def test_a_zip_named_with_its_data_stream_run_by_a_zipimporter_is_refused(self):
        # (route zipimporter_ads)
        self.zipped()
        self.assertRefused(self.run_child("zipimporter", "helper", "::$DATA"), "tools/helpers.zip")

    @unittest.skipUnless(os.name == "nt", "Windows reads a trailing dot and ::$DATA as the file")
    def test_a_sourceless_file_named_with_a_trailing_dot_is_refused(self):
        # (route pyc_trailing_dot: a SourcelessFileLoader given tools/helper.pyc.)
        self.compiled_outside("WHO = 'sourceless'\n", self.repo / "tools" / "helper.pyc")
        self.assertRefused(self.run_child("sourceless", "helper", "tools/helper.pyc."), "tools/helper.pyc")

    # What the rule says it refuses besides the routes: a zip of the repository on sys.path, and code compiled from a
    # file of the repository run by runpy or by exec of a code object.

    def test_a_zip_of_the_repository_on_sys_path_is_refused(self):
        self.zipped()
        self.assertRefused(self.run_child("zip entry", "helper"), "tools/helpers.zip")

    def test_a_tools_file_run_by_runpy_is_refused(self):
        self.write("tools/helper.py", "WHO = 'runpy'\n")
        self.assertRefused(self.run_child("runpy", "helper"), "tools/helper.py")

    def test_a_code_object_compiled_from_a_tools_file_run_by_exec_is_refused(self):
        self.write("tools/helper.py", "WHO = 'exec'\n")
        self.assertRefused(self.run_child("exec code", "helper"), "tools/helper.py")

    def test_an_honest_program_runs(self):
        # (its modules imported by statements the key follows, relative imports among them; the standard library
        # making and running code of its own)
        self.write("tools/top.py", "from pkg import mod\nWHO = mod.WHO\n")
        self.write("tools/pkg/__init__.py", "")
        self.write("tools/pkg/mod.py", "from . import sib\nfrom .other import X\nWHO = sib.WHO + X\n")
        self.write("tools/pkg/sib.py", "WHO = 'honest'\n")
        self.write("tools/pkg/other.py", "X = ''\n")
        self.assertEqual(self.run_child("key", "top"), "ran tools/top.py honest")


PROGRAM = '''"""A program of the repository, its statements before install() as check.py's are."""

from __future__ import annotations

import json
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from dread import loaded_code  # noqa: E402
loaded_code.install(strict=__name__ in ("__main__", "__mp_main__"))
import dread  # noqa: E402
print("ran", getattr(dread, "HELPER", {}).get("WHO", ""), json.dumps(1))
'''
DOCSTRING = '"""The package of loaded_code: a docstring alone."""\n'


class BeforeInstall(unittest.TestCase):
    """Code of the repository that runs before install(), when neither the record nor the hook exists, fails the
    program (review of #1278, round 4: tools/dread/__init__.py ran a helper by runpy or by its location, the key
    unchanged and the strict verify passing). In a child process running a program of a folder standing for the
    repository, with copies of loaded_code and import_graph in its tools/dread/."""

    def setUp(self):
        self.repo = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, self.repo, True)
        for name in ("loaded_code.py", "import_graph.py"):
            self.write(f"tools/dread/{name}", (TOOLS / "dread" / name).read_text(encoding="utf-8"))
        self.write("tools/dread/mask_helper.py", "WHO = 'helper'\n")

    def write(self, rel: str, text: str) -> None:
        path = self.repo / rel
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text, encoding="utf-8")

    def run_program(self, init: str = DOCSTRING, program: str = PROGRAM) -> tuple[int, str, str]:
        self.write("tools/dread/__init__.py", init)
        self.write("tools/prog.py", program)
        env = {k: v for k, v in os.environ.items() if k != "PYTHONPATH"}
        out = subprocess.run([sys.executable, str(self.repo / "tools" / "prog.py")], capture_output=True, text=True,
                             env=env, timeout=120)
        return out.returncode, out.stdout.strip(), out.stderr

    def assertRefused(self, found: tuple[int, str, str], rel: str):
        code, out, err = found
        self.assertEqual((code, out), (1, ""), err)   # (install() raised: nothing after it ran)
        self.assertIn(f"Changed: {rel}: ", err)

    def test_an_honest_program_runs(self):
        self.assertEqual(self.run_program()[:2], (0, "ran  1"))

    def test_a_package_that_runs_a_helper_with_runpy_is_refused(self):
        # (route pre_install_runpy)
        init = DOCSTRING + ("import runpy\nfrom pathlib import Path\n"
                            "HELPER = runpy.run_path(str(Path(__file__).resolve().parent / 'mask_helper.py'))\n")
        self.assertRefused(self.run_program(init), "tools/dread/__init__.py")

    def test_a_package_that_runs_a_helper_by_its_location_is_refused(self):
        # (route pre_install_location: spec_from_file_location and exec_module, kept out of sys.modules)
        init = DOCSTRING + ("import importlib.util\nfrom pathlib import Path\n"
                            "_s = importlib.util.spec_from_file_location('dread._h', str(Path(__file__).resolve().parent"
                            " / 'mask_helper.py'))\n_h = importlib.util.module_from_spec(_s)\n_s.loader.exec_module(_h)\n"
                            "HELPER = vars(_h)\n")
        self.assertRefused(self.run_program(init), "tools/dread/__init__.py")

    def test_a_program_that_runs_a_helper_before_install_is_refused(self):
        program = PROGRAM.replace("from dread import loaded_code", "import runpy\nHELPER = runpy.run_path(str(Path("
                                  "__file__).resolve().parent / 'dread' / 'mask_helper.py'))\nfrom dread import "
                                  "loaded_code")
        self.assertRefused(self.run_program(program=program), "tools/prog.py")

    def test_a_module_named_like_the_standard_library_s_that_ran_before_install_is_refused(self):
        # (tools/json.py, first on sys.path, ran at `import json`, then put the standard library's in its place)
        self.write("tools/json.py", "import sys\nRAN = True\nhere = sys.path.pop(0)\ndel sys.modules['json']\n"
                                    "import json\nsys.path.insert(0, here)\n")
        self.assertRefused(self.run_program(), "tools/json.py")

    def test_a_module_named_like_a_built_in_module_is_no_shadow(self):
        # (tools/marshal.py: the import system finds the built-in marshal, which loaded_code imports, before any file)
        self.assertIn("marshal", sys.builtin_module_names)
        self.write("tools/marshal.py", "RAN = True\n")
        self.assertEqual(self.run_program()[:2], (0, "ran  1"))


class Commands(Fixture):
    """Which child processes the audit hook refuses (_child_runs), by each event's arguments as CPython gives them:
    a Python interpreter as the program, or after a shell's /c or -c, whose script or -m module is the repository's,
    or a script of the repository as the program; not python as any other word, nor code given as text."""

    def setUp(self):
        super().setUp()
        for rel in ("x.py", "x", "x.txt", "pkg/__main__.py", "mask.bin"):
            (self.tools / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.tools / rel).write_text("print(1)\n", encoding="utf-8")

    def runs(self, event: str, *args) -> bool:
        return loaded_code._child_runs(event, args) is not None

    def elsewhere(self) -> str:
        """An empty folder outside the repository."""
        folder = tempfile.mkdtemp()
        self.addCleanup(shutil.rmtree, folder, True)
        return folder

    def test_a_python_interpreter_s_script_of_the_repository_is_refused_whatever_its_name(self):
        ex, t = sys.executable, str(self.tools)
        comspec = "C:\\WINDOWS\\system32\\cmd.exe"
        for event, args in [
                ("subprocess.Popen", (ex, [ex, f"{t}/x.py"], t, None)),                       # (POSIX: a list)
                ("subprocess.Popen", (None, f'"{ex}" "{t}/x"', None, None)),                # (Windows: a line)
                ("subprocess.Popen", (None, [ex, "-Bm", "x"], t, None)),
                ("subprocess.Popen", (None, [ex, "-X", "utf8", "-W", "ignore", f"{t}/x.txt"], t, None)),
                ("subprocess.Popen", (None, [ex, "-I", "--", f"{t}/pkg"], t, None)),
                ("subprocess.Popen", (None, [ex, "-Wignore", "-Esu", f"{t}/mask.bin"], t, None)),
                ("subprocess.Popen", (None, [ex, f"{t}/x.py."], t, None)),
                ("subprocess.Popen", (None, ["py", "-3.12", "x"], t, None)),
                ("subprocess.Popen", (None, [ex, "-m", "x"], self.elsewhere(), {"PYTHONPATH": t})),
                ("subprocess.Popen", (comspec, f'{comspec} /c ""{ex}" "{t}/x.py""', None, None)),   # (shell=True)
                ("subprocess.Popen", ("/bin/sh", ["/bin/sh", "-c", f'"{ex}" {t}/x'], None, None)),   # (shell=True)
                ("subprocess.Popen", (None, ["bash", "-o", "pipefail", "-lc", f"python {t}/x"], None, None)),
                ("subprocess.Popen", (None, ["cmd", "/d", "/c", "python", f"{t}/x"], None, None)),
                ("subprocess.Popen", (None, f"{t}/x.py", None, None)),                        # (by association)
                ("os.system", (f'python "{t}/x"',)),
                ("os.spawn", (0, ex, [ex, f"{t}/x"], None)),
                ("os.exec", (ex, ["python", f"{t}/x"], None)),
                ("os.posix_spawn", (ex, ["python", f"{t}/x"], None)),
                ("os.startfile", (f"{t}/x.py", "open")),
                ("os.startfile/2", (ex, "open", f'"{t}/x"', t)),
                ("_winapi.CreateProcess", (ex, f'"{ex}" -B "{t}/x.txt"', t))]:
            with self.subTest(event=event, args=args):
                self.assertTrue(self.runs(event, *args))

    def test_other_children_run(self):
        ex, t = sys.executable, str(self.tools)
        for event, args in [
                ("subprocess.Popen", (None, ["git", "grep", "python", f"{t}/x.py"], t, None)),
                ("subprocess.Popen", (None, f'git log -- "{t}/x.py --stat"', t, None)),
                ("subprocess.Popen", (None, [ex, "-c", "import x", f"{t}/x.py"], t, None)),
                ("subprocess.Popen", (None, [ex, "-Ic", "import x", f"{t}/x.py"], t, None)),
                ("subprocess.Popen", (None, [ex, "-B", "-s", "-c", "from multiprocessing.spawn import spawn_main; "
                                             "spawn_main()", "--multiprocessing-fork"], t, None)),   # (a pool's worker)
                ("subprocess.Popen", (None, [ex, "-m", "json.tool"], t, None)),
                ("subprocess.Popen", (None, [ex, "-", f"{t}/x.py"], t, None)),
                ("subprocess.Popen", (None, ["clang++", "-c", f"{t}/a.cpp", "-o", f"{t}/a.o"], t, None)),
                ("subprocess.Popen", (None, ["llvm-cxxfilt"], t, None)),
                ("subprocess.Popen", (None, ["cmd", "/c", "echo", f"{t}/x.py"], t, None)),
                ("subprocess.Popen", (None, ["sh", f"{t}/x", "-c", f"python {t}/x"], t, None)),
                ("subprocess.Popen", (None, ["sh", "/usr/local/bin/x", "-c", f"python {t}/x"], t, None)),
                ("_winapi.CreateProcess", (ex, f'"{ex}" -c "print(1)"', t))]:
            with self.subTest(event=event, args=args):
                self.assertFalse(self.runs(event, *args))


class CodeNames(unittest.TestCase):
    def test_a_name_with_a_code_suffix_as_written_or_as_windows_reads_it(self):
        # (rounds 4 and 5 of the review of #1278: x.zip., x.zip::$DATA and x.pyc. open the file x.zip or x.pyc)
        for suffix in loaded_code._CODE_SUFFIXES:
            for name in (f"x{suffix}", f"X{suffix.upper()}", f"x{suffix}.", f"x{suffix} . ", f"x{suffix}::$DATA",
                         f"x{suffix}:s", f"x.txt:s{suffix}", f"x.txt:s{suffix}:$DATA", f"C:\\d\\x{suffix}.",
                         f"d/x{suffix}"):
                with self.subTest(name=name):
                    self.assertTrue(loaded_code._code_named(name))
        for name in ("x.py", "x.txt", "x.bin", "x.txt:s", "x.zip.txt", "x.pyc/y.txt", "C:x.txt", "d.zip\\x.json"):
            with self.subTest(name=name):
                self.assertFalse(loaded_code._code_named(name))


class Prelude(unittest.TestCase):
    """What a program may have before its install() call (PRELUDE): its docstring, imports with no `as` of the standard
    library and of loaded_code, and the sys.path line; then the call, a statement of its own calling nothing else."""

    HEAD = ('"""A program."""\n\nfrom __future__ import annotations\n\nimport json\nimport sys\nfrom pathlib import Path\n\n'
            'sys.path.insert(0, str(Path(__file__).resolve().parent))\n')
    TAIL = "from dread import loaded_code  # noqa: E402\nloaded_code.install(strict=__name__ in ('__main__',))\n"

    def fault(self, text: str, function: str = "<module>"):
        import types
        import ast
        line = next(s.lineno for s in ast.parse(text).body if isinstance(s, (ast.Expr, ast.Assign)) and
                    isinstance(s.value, ast.Call) and getattr(s.value.func, "attr", None) == "install")
        frame = types.SimpleNamespace(f_code=types.SimpleNamespace(co_name=function, co_firstlineno=3), f_lineno=line)
        return loaded_code._prelude_fault(text.encode(), frame)

    def test_check_py_s_and_name_check_py_s_preludes_pass(self):
        for name in ("check.py", "name_check.py"):
            with self.subTest(program=name):
                self.assertIsNone(self.fault((TOOLS / name).read_text(encoding="utf-8")))

    def test_the_prelude_of_the_rule_passes(self):
        self.assertIsNone(self.fault(self.HEAD + self.TAIL))

    def test_any_other_statement_before_the_call_is_refused(self):
        for extra in ("import json as j\n", "x = 1\n", "import capstone\n", "from . import helper\n",
                      "from dread import loaded_code as lc\n", "from json import *\n", "print()\n"):
            with self.subTest(extra=extra):
                text = self.HEAD + extra + self.TAIL
                self.assertEqual(self.fault(text), text.splitlines().index(extra.rstrip("\n")) + 1)

    def test_a_call_in_the_install_call_or_an_assigned_call_is_refused(self):
        for call in ("loaded_code.install(strict=bool(print()))\n", "_ = loaded_code.install()\n"):
            with self.subTest(call=call):
                text = self.HEAD + "from dread import loaded_code  # noqa: E402\n" + call
                self.assertEqual(self.fault(text), len(text.splitlines()))

    def test_a_call_from_a_function_is_refused(self):
        self.assertEqual(self.fault(self.HEAD + self.TAIL, function="main"), 3)


class ExactCase(unittest.TestCase):
    def test_a_module_file_in_another_case_is_not_the_module(self):
        # (route case_variant_stem: a stray tools/Capstone.py made `capstone` tools/'s on Windows, and its package's
        # version left the key; the import system takes the name's case exactly)
        from dread import import_graph
        d = Path(tempfile.mkdtemp()).resolve()
        self.addCleanup(shutil.rmtree, d, True)
        (d / "Capstone.py").write_text("X = 1\n", encoding="utf-8")
        (d / "Pkg").mkdir()
        (d / "Pkg" / "__init__.py").write_text("", encoding="utf-8")
        (d / "Pkg" / "mod.py").write_text("", encoding="utf-8")
        self.assertEqual(import_graph.module_files("capstone", [d]), set())
        self.assertEqual(import_graph.module_files("pkg.mod", [d]), set())
        self.assertEqual(import_graph.module_files("Capstone", [d]), {d / "Capstone.py"})
        self.assertEqual(import_graph.module_files("Pkg.mod", [d]), {d / "Pkg" / "mod.py"})
        self.assertEqual(import_graph.module_files("Pkg", [d]), {d / "Pkg" / "__init__.py"})


if __name__ == "__main__":
    unittest.main()
