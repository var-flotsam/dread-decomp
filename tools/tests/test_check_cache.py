"""tools/check.py's caches: the depfile parser, the object cache and the diff cache.

The compile and diff tests build a small fixture with the project compiler and diff it against its
own code (as test_asmdiff.py does), so no game data is involved. Skipped when the project compiler
(tools/fetch_toolchains.py 9.0.1) or pyelftools is not installed; the hosted build job has both.
"""

import json
import os
import shutil
import subprocess
import tempfile
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import buildcfg
import fetch_toolchains

try:
    import asmdiff
    import check
except ImportError:  # pyelftools missing
    asmdiff = check = None

HEADER = "extern \"C\" int fn_7100000200(int);\n"
FIXTURE = """
#include "fixture.h"
extern "C" int fn_7100000100(int x) { return fn_7100000200(x + 1) * 3; }
extern "C" int fn_7100000200(int x) { return x ^ 0x55; }
"""


class FakeOriginal:
    def __init__(self, code: dict[int, bytes]):
        self.code = code
        self.sizes = {a: len(c) for a, c in code.items()}

    def function(self, address: int) -> bytes:
        return self.code[address]


@unittest.skipUnless(check, "needs pyelftools")
class Depfile(unittest.TestCase):
    def test_posix(self):
        text = "/b/x.o: /s/x.cpp /i/a.h \\\n  /i/with\\ space.h /i/hash\\#.h /i/dollar$$.h\n"
        self.assertEqual(check.depfile_inputs(text),
                         ["/s/x.cpp", "/i/a.h", "/i/with space.h", "/i/hash#.h", "/i/dollar$.h"])

    def test_windows_target_and_backslashes(self):
        # A drive letter's colon is not the rule's separator; path backslashes stay.
        text = "C:\\b\\x.o: C:\\s\\x.cpp \\\n  C:\\Program\\ Files\\i\\a.h\n"
        self.assertEqual(check.depfile_inputs(text), ["C:\\s\\x.cpp", "C:\\Program Files\\i\\a.h"])

    def test_relative_paths_stay_relative(self):
        # check.py runs clang in the repository's root with relative paths: key_path, not the parser, resolves them.
        text = "build/check/x.o: src/game/x.cpp include\\game/a.h\n"
        self.assertEqual(check.depfile_inputs(text), ["src/game/x.cpp", "include\\game/a.h"])

    def test_no_rule(self):
        self.assertEqual(check.depfile_inputs(""), [])


@unittest.skipUnless(check, "needs pyelftools")
class KeyPaths(unittest.TestCase):
    """The compile cache's key is relative to the repository's root, so two worktrees with the same files share it;
    a path outside the root stays as it is."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp, True)
        self.a, self.b = self.tmp / "dread-a", self.tmp / "dread-b"
        self.outside = self.tmp / "toolchain"

    def key(self, root: Path, flags=()) -> list[str]:
        def command(src: Path, obj: Path, extra=None) -> list[str]:   # buildcfg.cxx_command's shape
            return [str(self.outside / "bin" / "clang++"), "-O3", *flags, "-isystem", str(self.outside / "include"),
                    "-I", str(root / "include"), *(extra or []), "-c", str(src), "-o", str(obj)]
        src = root / "src" / "game" / "x.cpp"
        with mock.patch.object(buildcfg, "cxx_command", command):
            return check.compile_command(src, root / "build" / "check" / "9.9.9" / "game" / "x.o", root)

    def test_inside_the_root_is_relative(self):
        self.assertEqual(check.key_path(str(self.a / "include" / "game" / "a.h"), self.a), "include/game/a.h")
        # clang's own spellings: relative to the root it ran in, mixed separators, `..`
        self.assertEqual(check.key_path("include\\game/a.h", self.a), "include/game/a.h")
        self.assertEqual(check.key_path("src/game/../../include/a.h", self.a), "include/a.h")
        self.assertEqual(check.input_file("include/a.h", self.a), os.path.join(str(self.a), "include/a.h"))

    def test_two_roots_share_the_key(self):
        self.assertEqual(self.key(self.a), self.key(self.b))
        cmd = self.key(self.a)
        self.assertEqual(cmd[cmd.index("-I") + 1], "include")
        self.assertEqual(cmd[cmd.index("-c") + 1], "src/game/x.cpp")
        self.assertEqual(cmd[cmd.index("-o") + 1], "build/check/9.9.9/game/x.o")

    def test_a_flag_changes_the_key(self):
        self.assertNotEqual(self.key(self.a), self.key(self.a, ["-fstrict-aliasing"]))

    def test_a_path_outside_the_root_is_not_collapsed(self):
        cmd = self.key(self.a)
        self.assertEqual(cmd[0], str(self.outside / "bin" / "clang++"))                 # the compiler: exact
        self.assertEqual(cmd[cmd.index("-isystem") + 1], str(self.outside / "include"))
        # A sibling whose name begins with the root's, and `..` out of the root, stay absolute.
        sibling = self.tmp / "dread-a-other" / "a.h"
        self.assertEqual(check.key_path(str(sibling), self.a), os.path.normpath(str(sibling)))
        self.assertEqual(check.key_path("../dread-b/include/a.h", self.a),
                         os.path.normpath(str(self.b / "include" / "a.h")))
        self.assertTrue(os.path.isabs(check.key_path(str(self.outside / "include" / "vector"), self.a)))
        self.assertEqual(check.input_file(str(sibling), self.a), str(sibling))


@unittest.skipUnless(check and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class Caches(unittest.TestCase):
    def setUp(self):
        self.dir = Path(tempfile.mkdtemp())
        self.src, self.header = self.dir / "fixture.cpp", self.dir / "fixture.h"
        self.obj = self.dir / "out" / "fixture.o"
        self.src.write_text(FIXTURE, encoding="utf-8")
        self.header.write_text(HEADER, encoding="utf-8")
        cxx = buildcfg.cxx_command
        patches = [mock.patch.object(check, "object_path", lambda version, src: self.obj),
                   mock.patch.object(buildcfg, "cxx_command",
                                     lambda src, obj, extra=None: [*cxx(src, obj, extra), "-I", str(self.dir)])]
        for p in patches:
            p.start()
            self.addCleanup(p.stop)
        check._input_digests.clear()

    def build(self, expect_compile: bool) -> Path:
        real = subprocess.run
        calls = []

        def run(cmd, *a, **kw):
            calls.append(cmd)
            return real(cmd, *a, **kw)
        with mock.patch.object(check.subprocess, "run", run):
            obj = check.build("test", self.src)
        self.assertEqual(bool(calls), expect_compile)
        check._input_digests.clear()  # a new run
        return obj

    def test_object_cache(self):
        self.build(expect_compile=True)
        self.assertTrue(check.inputs_path(self.obj).is_file())
        self.build(expect_compile=False)
        self.header.write_text(HEADER + "// changed\n", encoding="utf-8")   # an included header
        self.build(expect_compile=True)
        self.build(expect_compile=False)
        self.obj.write_bytes(self.obj.read_bytes() + b"\0")                 # the object itself
        self.build(expect_compile=True)
        with mock.patch.object(check.subprocess, "run", wraps=subprocess.run) as run:
            check.build("test", self.src, cache=False)                      # --no-cache
        self.assertTrue(run.called)

    def test_diff_cache(self):
        obj = self.build(expect_compile=True)
        fns = asmdiff.read_object(obj)
        original = FakeOriginal({int(f.symbol[3:], 16): f.code for f in fns})
        pairs = [(self.src, obj)]
        first, reused = check.diff_all(pairs, original, {}, "inputs-a", True, cache=True)
        self.assertEqual(reused, 0)
        self.assertTrue(all(e["matching"] for e in first[self.src]))
        again, reused = check.diff_all(pairs, original, {}, "inputs-a", True, cache=True)
        self.assertEqual((again, reused), (first, 1))
        _, reused = check.diff_all(pairs, original, {}, "inputs-b", True, cache=True)   # other inputs
        self.assertEqual(reused, 0)
        _, reused = check.diff_all(pairs, original, {}, "inputs-b", True, cache=False)  # --no-cache
        self.assertEqual(reused, 0)
        # The cache is keyed on the object's bytes: a different object is diffed again.
        changed = {a: bytes([c[0] ^ 1]) + c[1:] for a, c in original.code.items()}
        obj.write_bytes(obj.read_bytes() + b"\0")
        fresh, reused = check.diff_all(pairs, FakeOriginal(changed), {}, "inputs-b", True, cache=True)
        self.assertEqual(reused, 0)
        self.assertFalse(any(e["matching"] for e in fresh[self.src]))


@unittest.skipUnless(check and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class SharedRoots(unittest.TestCase):
    """Two worktrees with the same files and one cache (build/ is a junction): the second takes the first's object;
    a changed source, header, flag or compiler is compiled again, in either."""

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp, True)
        self.a, self.b = self.tmp / "dread-a", self.tmp / "dread-b"
        for root in (self.a, self.b):
            (root / "src").mkdir(parents=True)
            (root / "inc").mkdir()
            (root / "src" / "fixture.cpp").write_text(FIXTURE, encoding="utf-8")
            (root / "inc" / "fixture.h").write_text(HEADER, encoding="utf-8")
        self.obj = self.tmp / "shared" / "fixture.o"   # one cache for both, as through the build/ junction
        self.obj.parent.mkdir()
        self.extra: list[str] = []
        cxx = buildcfg.cxx_command

        def command(src, obj, extra=None):
            return [*cxx(src, obj, extra), "-I", str(src.parents[1] / "inc"), *self.extra]
        patches = [mock.patch.object(check, "object_path", lambda version, src: self.obj),
                   mock.patch.object(buildcfg, "cxx_command", command)]
        for p in patches:
            p.start()
            self.addCleanup(p.stop)
        check._input_digests.clear()

    def build(self, root: Path, expect_compile: bool, cache: bool = True) -> bytes:
        real = subprocess.run
        calls = []

        def run(cmd, *a, **kw):
            calls.append(cmd)
            return real(cmd, *a, **kw)
        with mock.patch.object(check, "ROOT", root), mock.patch.object(check.subprocess, "run", run):
            obj, ran = check.compile_source("test", root / "src" / "fixture.cpp", cache)
        self.assertEqual((bool(calls), ran), (expect_compile, expect_compile))
        check._input_digests.clear()  # a new run
        return obj.read_bytes()

    def test_second_root_takes_the_object(self):
        first = self.build(self.a, expect_compile=True)
        keys = json.loads(check.inputs_path(self.obj).read_text(encoding="utf-8"))
        self.assertIn("src/fixture.cpp", keys["inputs"])
        self.assertIn("inc/fixture.h", keys["inputs"])
        self.assertFalse(any(str(self.a) in arg for arg in keys["cmd"]))
        self.build(self.b, expect_compile=False)
        # The object names neither root: compiled again in the other root, it is the same bytes.
        self.assertEqual(self.build(self.b, expect_compile=True, cache=False), first)

    def test_a_changed_header_source_flag_or_compiler_compiles_again(self):
        self.build(self.a, expect_compile=True)
        (self.b / "inc" / "fixture.h").write_text(HEADER + "// changed\n", encoding="utf-8")
        self.build(self.b, expect_compile=True)      # B's header differs from what A compiled
        self.build(self.a, expect_compile=True)      # and A's from what B compiled
        self.build(self.a, expect_compile=False)
        (self.a / "src" / "fixture.cpp").write_text(FIXTURE + "// changed\n", encoding="utf-8")
        self.build(self.a, expect_compile=True)
        self.extra = ["-fstrict-aliasing"]
        self.build(self.a, expect_compile=True)
        self.build(self.a, expect_compile=False)
        keys = json.loads(check.inputs_path(self.obj).read_text(encoding="utf-8"))
        check.write_json(check.inputs_path(self.obj), {**keys, "compiler": "another compiler's digest"})
        self.build(self.a, expect_compile=True)

    def test_a_header_found_at_another_path_compiles_again(self):
        self.build(self.a, expect_compile=True)
        (self.b / "inc" / "fixture.h").rename(self.b / "src" / "fixture.h")   # found beside the source instead
        self.build(self.b, expect_compile=True)
        keys = json.loads(check.inputs_path(self.obj).read_text(encoding="utf-8"))
        self.assertIn("src/fixture.h", keys["inputs"])
        self.assertNotIn("inc/fixture.h", keys["inputs"])


if __name__ == "__main__":
    unittest.main()
