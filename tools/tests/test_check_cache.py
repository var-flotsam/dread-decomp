"""tools/check.py's caches: the depfile parser, the object cache and the diff cache.

The compile and diff tests build a small fixture with the project compiler and diff it against its
own code (as test_asmdiff.py does), so no game data is involved. Skipped when the project compiler
(tools/fetch_toolchains.py 9.0.1) or pyelftools is not installed; the hosted build job has both.
"""

import contextlib
import io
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
        # clang's own spellings: relative to the root it ran in, `..`, and on Windows mixed separators (elsewhere a
        # backslash is part of a name)
        if os.name == "nt":
            self.assertEqual(check.key_path("include\\game/a.h", self.a), "include/game/a.h")
        else:
            self.assertEqual(check.key_path("include\\game/a.h", self.a), "include\\game/a.h")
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
        check.new_run()

    def build(self, expect_compile: bool) -> Path:
        real = subprocess.run
        calls = []

        def run(cmd, *a, **kw):
            if "-c" in cmd:   # a compile, not search_path's `clang -v`
                calls.append(cmd)
            return real(cmd, *a, **kw)
        with mock.patch.object(check.subprocess, "run", run):
            obj = check.build("test", self.src)
        self.assertEqual(bool(calls), expect_compile)
        check.new_run()  # a new run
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
        def diffing(inputs: str, made_with=original) -> check.Diffing:
            return check.Diffing(made_with, {}, True, inputs)
        first, reused = check.diff_all(pairs, diffing("inputs-a"), cache=True)
        self.assertEqual(reused, 0)
        self.assertTrue(all(e["matching"] for e in first[self.src]))
        again, reused = check.diff_all(pairs, diffing("inputs-a"), cache=True)
        self.assertEqual((again, reused), (first, 1))
        _, reused = check.diff_all(pairs, diffing("inputs-b"), cache=True)   # other inputs
        self.assertEqual(reused, 0)
        _, reused = check.diff_all(pairs, diffing("inputs-b"), cache=False)  # --no-cache
        self.assertEqual(reused, 0)
        # The cache is keyed on the object's bytes: a different object is diffed again.
        changed = {a: bytes([c[0] ^ 1]) + c[1:] for a, c in original.code.items()}
        obj.write_bytes(obj.read_bytes() + b"\0")
        fresh, reused = check.diff_all(pairs, diffing("inputs-b", FakeOriginal(changed)), cache=True)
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
        check.new_run()

    def build(self, root: Path, expect_compile: bool, cache: bool = True) -> bytes:
        real = subprocess.run
        calls = []

        def run(cmd, *a, **kw):
            if "-c" in cmd:   # a compile, not search_path's `clang -v`
                calls.append(cmd)
            return real(cmd, *a, **kw)
        with mock.patch.object(check, "ROOT", root), mock.patch.object(check.subprocess, "run", run):
            obj, ran = check.compile_source("test", root / "src" / "fixture.cpp", cache)
        self.assertEqual((bool(calls), ran), (expect_compile, expect_compile))
        check.new_run()  # a new run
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


@unittest.skipUnless(check, "needs pyelftools")
class IncludeDirectives(unittest.TestCase):
    def test_names_macros_and_defines(self):
        tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, tmp, True)
        f = tmp / "a.h"
        f.write_bytes(b'#include "q.h"  // a comment\r\n  #  include <sub/a.h>\n#include_next <n.h>\n#import "i.h"\n'
                      b"#if __has_include(<h.h>)\n#endif\n#if defined(USER_H)\n#include USER_H\n#endif\n"
                      b"#define LOCAL 1\n// #include \"commented.h\"\n#includex \"no.h\"\n")
        check.new_run()
        inc = check.includes_of(str(f))
        self.assertEqual(inc.names, (('"', "q.h"), ("<", "sub/a.h"), ("<", "n.h"), ('"', "i.h"), ("<", "h.h")))
        self.assertEqual(inc.macros, ("USER_H",))
        self.assertEqual(inc.defines, frozenset({"LOCAL"}))
        self.assertFalse(inc.unknown)
        self.assertIsNone(check.includes_of(str(tmp / "missing.h")))
        # An include of anything but a header name or one identifier: the scan cannot name the file.
        self.assertTrue(check.scan_includes(b"#include MAKE(x)\n").unknown)
        self.assertTrue(check.scan_includes(b'#include "unterminated.h\n').unknown)

    def test_spellings_clang_reads_as_an_include(self):
        # Each is `#include "fixture.h"` to clang: its first steps drop a leading BOM, end lines at a lone CR, join a
        # backslash-newline (spaces may come between), make a comment a space; `%:` is `#`; a form feed, a vertical
        # tab and NUL are spaces in a directive.
        for label, text in {"BOM": b'\xef\xbb\xbf#include "fixture.h"\n',
                            "comment after #": b'#/**/include "fixture.h"\n',
                            "comment before #": b'/* x */ #include "fixture.h"\n',
                            "comment over a line end": b'#/*\n*/include "fixture.h"\n',
                            "digraph": b'%:include "fixture.h"\n',
                            "splice in the keyword": b'#inc\\\nlude "fixture.h"\n',
                            "splice after #": b'#\\\ninclude "fixture.h"\n',
                            "splice with spaces": b'#inc\\  \nlude "fixture.h"\n',
                            "splice before the operand": b'#include \\\n"fixture.h"\n',
                            "comment before the operand": b'#include /*c*/ "fixture.h"\n',
                            "form feed before #": b'\f#include "fixture.h"\n',
                            "vertical tab after #": b'#\vinclude "fixture.h"\n',
                            "NUL after #": b'#\0include "fixture.h"\n',
                            "lone CR line ends": b'// c\r#include "fixture.h"\r'}.items():
            with self.subTest(label):
                inc = check.scan_includes(text)
                self.assertEqual((inc.names, inc.unknown), ((('"', "fixture.h"),), False))

    def test_header_names_are_lexed_as_clang_lexes_them(self):
        # A backslash escapes the next character, in either kind.
        self.assertEqual(check.scan_includes(b'#include "a\\"b.h"\n#include <c\\>d.h>\n').names,
                         (('"', 'a\\"b.h'), ("<", "c\\>d.h")))

    def test_comments_say_nothing(self):
        inc = check.scan_includes(b"// #include_next GCC's limits.h\n/* try to #include_next GCC's limits.h */\n"
                                  b"#endif /* __has_include_next */\n/* #include \"commented.h\" */\n"
                                  b"// #define USER_H 1\n/*\n#include USER_H\n*/\n")
        self.assertEqual((inc.names, inc.macros, inc.defines, inc.unknown), ((), (), frozenset(), False))

    def test_text_clang_does_not_read_as_a_comment(self):
        # A `/*` that is text to clang starts no comment, so the include after it is still seen.
        for label, text in {"a string": b'const char* s = "/*";\n#include "fixture.h"\n// */\n',
                            "a character": b"int c = '/*';\n#include \"fixture.h\"\n// */\n",
                            "a digit separator": b"int n = 0x1'f; int c = '/*';\n#include \"fixture.h\"\n// */\n",
                            "a raw string": b'auto s = R"(/*)";\n#include "fixture.h"\n// */\n',
                            "a raw string over lines": b'auto s = u8R"x(\n/*)x";\n#include "fixture.h"\n// */\n',
                            "a raw string after a kept //": b'auto s = "a // b"; auto t = R"(\n/*)";\n'
                                                            b'#include "fixture.h"\n// */\n',
                            # The /* after the string is kept, so the // after it may be inside a comment that ends
                            # there, before a raw string that hides the next /*.
                            "a // holding */": b'int x = 1; const char* q = "q"; /*\n// */ const char* s = R"(\n'
                                               b'/* )";\n#include "fixture.h"\n*/\n',
                            "#warning": b'#warning a /* b\n#include "fixture.h"\n*/\n',
                            "#error": b'#error a /* b\n#include "fixture.h"\n*/\n',
                            "a header name": b'#include <a/*b.h>\n#include "fixture.h"\n*/\n',
                            "an escape in a header name": b'#include <a\\>/*b.h>\n#include "fixture.h"\n*/\n'}.items():
            with self.subTest(label):
                self.assertIn(('"', "fixture.h"), check.scan_includes(text).names)
        # After a plain header name, a comment is one in every reading.
        inc = check.scan_includes(b"#include <vector>  // before #include it all\n")
        self.assertEqual((inc.names, inc.unknown), ((("<", "vector"),), False))

    def test_has_include_of_anything_but_a_header_name(self):
        for label, text in {"a macro": b'#define H "fixture.h"\n#if __has_include(H)\n#endif\n',
                            "through a wrapper": b'#define HI(x) __has_include(x)\n#if HI("fixture.h")\n#endif\n',
                            "split by a splice": b'#if __has_in\\\nclude(H)\n#endif\n',
                            "_next, a macro": b'#if __has_include_next(H)\n#endif\n',
                            "an operand on the next line": b'#if __has_include(\n"fixture.h")\n#endif\n'}.items():
            with self.subTest(label):
                self.assertTrue(check.scan_includes(text).unknown)
        for label, text in {"a comment before the operand": b'#if __has_include /**/ ("fixture.h")\n#endif\n',
                            "a comment inside": b'#if __has_include(/**/"fixture.h")\n#endif\n',
                            "a splice": b'#if __has_inc\\\nlude("fixture.h")\n#endif\n'}.items():
            with self.subTest(label):
                inc = check.scan_includes(text)
                self.assertEqual((inc.names, inc.unknown), ((('"', "fixture.h"),), False))
        # Asking whether it is defined, or defining it, looks nothing up (libc++'s __config).
        inc = check.scan_includes(b"#ifndef __has_include\n#define __has_include(...) 0\n#endif\n"
                                  b"#if defined(__has_include) && defined __has_include_next\n#endif\n")
        self.assertEqual((inc.names, inc.unknown), ((), False))

    def test_defines_in_any_spelling(self):
        for label, text in {"comment after #": b'#/**/define H "fixture.h"\n',
                            "digraph": b'%:define H "fixture.h"\n',
                            "splice in the keyword": b'#def\\\nine H "fixture.h"\n',
                            "splice before the name": b'#define \\\nH "fixture.h"\n',
                            "comment before the name": b'#define/**/H "fixture.h"\n',
                            "BOM": b'\xef\xbb\xbf#define H "fixture.h"\n'}.items():
            with self.subTest(label):
                inc = check.scan_includes(text + b"#include H\n")
                self.assertEqual((inc.macros, "H" in inc.defines), (("H",), True))

    def test_pragma_dependency_is_a_lookup(self):
        inc = check.scan_includes(b'#pragma GCC dependency "dep.txt"\n#pragma clang dependency <dep2.txt>\n'
                                  b'_Pragma("GCC dependency \\"dep3.txt\\"")\n')
        self.assertEqual(inc.names, (('"', "dep.txt"), ("<", "dep2.txt"), ('"', "dep3.txt")))

    def test_absolute_names(self):
        # LLVM's rule: on Windows, a drive (or a share) and then a root; `/x.h` and `\x.h` are looked for in every
        # folder (Python's os.path.isabs counts them absolute), and the scan leaves such a name alone (plain).
        self.assertTrue(check.plain("sub/x.h"))
        self.assertTrue(check.plain("../x.h"))
        if os.name == "nt":
            for name in ("C:\\x.h", "C:/x.h", "\\\\server\\share\\x.h"):
                self.assertTrue(check.absolute(name), name)
            for name in ("/x.h", "\\x.h", "C:x.h"):
                self.assertFalse(check.absolute(name), name)
                self.assertFalse(check.plain(name), name)
        else:
            self.assertTrue(check.absolute("/x.h"))
            self.assertFalse(check.absolute("\\x.h"))
            self.assertTrue(check.plain("\\x.h"))

    def test_flags_the_record_does_not_follow(self):
        base = ["clang++", "-std=c++1z", "-c", "x.cpp"]
        self.assertFalse(check.unmodelled(base))
        self.assertFalse(check.unmodelled(["clang++", "-std=gnu++14"]))
        self.assertFalse(check.unmodelled(["clang++"]))
        for extra in (["-include", "x.h"], ["-imacros", "x.h"], ["-ftrigraphs"], ["-trigraphs"], ["-std=c++14"],
                      ["-std=c11"], ["-fms-extensions"], ["-ivfsoverlay", "o.yaml"]):
            with self.subTest(extra):
                self.assertTrue(check.unmodelled([*base, *extra]))

    def test_an_angle_name_is_looked_for_in_the_quoted_only_folders_too(self):
        # `#include_next <y.h>` in a header found in the first -iquote folder goes on from the second.
        tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, tmp, True)
        for rel in ("q1/x.h", "inc/y.h"):
            (tmp / rel).parent.mkdir(parents=True, exist_ok=True)
            (tmp / rel).write_text("#include_next <y.h>\n" if rel == "q1/x.h" else "", encoding="utf-8")
        (tmp / "q2").mkdir()
        search = (("q1", "q2"), ("inc",))

        def record() -> str:
            check.new_run()
            with mock.patch.object(check, "ROOT", tmp):
                return check.found_by("q1/x.h", search)[0]
        self.assertEqual(record(), "<y.h\tinc/y.h")
        (tmp / "q2" / "y.h").write_text("", encoding="utf-8")
        self.assertEqual(record(), "<y.h\tq2/y.h\tinc/y.h")

    def test_the_compiler_runs_by_its_full_path(self):
        # A compiler inside the repository is named relative to it in the key; Windows would look for a relative
        # program from this process's folder, not from cwd.
        with mock.patch.object(check.subprocess, "run") as run:
            check.run_compiler(["bin/clang++", "-c", "src/x.cpp"])
        self.assertEqual(run.call_args.kwargs["executable"], os.path.join(str(check.ROOT), "bin/clang++"))
        self.assertEqual(run.call_args.kwargs["cwd"], check.ROOT)


@unittest.skipUnless(check and fetch_toolchains.clang_path(buildcfg.COMPILER).is_file(),
                     "needs the project compiler and pyelftools")
class HeaderLookups(unittest.TestCase):
    """The dependency list names the files clang opened, not where it looked and found none. A header added under the
    same name earlier in the search order (beside the source, beside an including header, in an earlier -I folder)
    changes what compiles, in another worktree sharing the cache and in the same one."""

    SOURCE = ('#include "fixture.h"\n#include <angle.h>\n'
              'extern "C" int fn_7100000100(int x) { return fn_7100000200(x + 1) * ANGLE * DETAIL; }\n'
              'extern "C" int fn_7100000200(int x) { return x ^ 0x55; }\n')
    FILES = {"src/fixture.cpp": SOURCE,
             "inc/fixture.h": '#include "detail.h"\nextern "C" int fn_7100000200(int);\n',
             "inc2/detail.h": "#define DETAIL 3\n",
             "inc2/angle.h": "#define ANGLE 5\n"}

    def setUp(self):
        self.tmp = Path(tempfile.mkdtemp())
        self.addCleanup(shutil.rmtree, self.tmp, True)
        self.make_roots("first")
        self.extra: list[str] = []
        cxx = buildcfg.cxx_command

        def command(src, obj, extra=None):
            root = src.parents[1]
            return [*cxx(src, obj, extra), "-I", str(root / "inc"), "-I", str(root / "inc2"), *self.extra]
        patches = [mock.patch.object(check, "object_path", lambda version, src: self.obj),
                   mock.patch.object(buildcfg, "cxx_command", command)]
        for p in patches:
            p.start()
            self.addCleanup(p.stop)
        check.new_run()

    def make_roots(self, name: str, source: bytes | None = None) -> None:
        """Two worktrees A and B with FILES (src/fixture.cpp `source` when given) and one cache, in a new folder."""
        self.a, self.b = self.tmp / name / "dread-a", self.tmp / name / "dread-b"
        for root in (self.a, self.b):
            for rel, text in self.FILES.items():
                (root / rel).parent.mkdir(parents=True, exist_ok=True)
                (root / rel).write_text(text, encoding="utf-8")
            if source is not None:
                (root / "src" / "fixture.cpp").write_bytes(source)
        self.obj = self.tmp / name / "shared" / "fixture.o"   # one cache for both, as through the build/ junction
        self.obj.parent.mkdir()
        check.new_run()

    def build(self, root: Path, expect_compile: bool) -> bytes | None:
        real = subprocess.run
        calls = []

        def run(cmd, *a, **kw):
            if "-c" in cmd:
                calls.append(cmd)
            return real(cmd, *a, **kw)
        with mock.patch.object(check, "ROOT", root), mock.patch.object(check.subprocess, "run", run):
            obj, ran = check.compile_source("test", root / "src" / "fixture.cpp")
        self.assertEqual((bool(calls), ran), (expect_compile, expect_compile))
        check.new_run()  # a new run
        return obj and obj.read_bytes()

    def shadowed(self, rel: str, text: str) -> None:
        first = self.build(self.a, expect_compile=True)
        self.build(self.b, expect_compile=False)                  # the same files: shared
        (self.b / rel).write_text(text, encoding="utf-8")
        self.assertNotEqual(self.build(self.b, expect_compile=True), first)   # the new header is the one taken
        self.build(self.b, expect_compile=False)
        self.assertEqual(self.build(self.a, expect_compile=True), first)      # and A has none
        (self.a / rel).write_text(text, encoding="utf-8")                   # the same root, after its own build
        self.build(self.a, expect_compile=True)
        self.build(self.a, expect_compile=False)

    def test_a_header_beside_the_source(self):
        self.shadowed("src/fixture.h", '#define DETAIL 11\nextern "C" int fn_7100000200(int);\n')

    def test_a_header_beside_an_including_header(self):
        self.shadowed("inc/detail.h", "#define DETAIL 7\n")

    def test_a_header_in_an_earlier_include_folder(self):
        self.shadowed("inc/angle.h", "#define ANGLE 9\n")

    def test_another_name_changes_nothing(self):
        self.build(self.a, expect_compile=True)
        for rel in ("src/other.h", "src/other.cpp", "inc/other.h", "inc2/sub/angle.h"):
            (self.a / rel).parent.mkdir(parents=True, exist_ok=True)
            (self.a / rel).write_text("#define OTHER 1\n", encoding="utf-8")
        self.build(self.a, expect_compile=False)
        keys = json.loads(check.inputs_path(self.obj).read_text(encoding="utf-8"))
        self.assertNotIn(str(self.a), json.dumps(keys))           # the record names no worktree

    def test_an_include_named_by_a_macro(self):
        # Not defined anywhere: the directive cannot take effect, and the object is kept.
        (self.a / "inc2" / "detail.h").write_text("#define DETAIL 3\n#if defined(USER_H)\n#include USER_H\n#endif\n",
                                                  encoding="utf-8")
        self.build(self.a, expect_compile=True)
        self.build(self.a, expect_compile=False)
        # Defined by the command: where it looks is not known, so the object is never kept.
        self.extra = ["-DUSER_H=<angle.h>"]
        self.build(self.a, expect_compile=True)
        self.assertFalse(check.inputs_path(self.obj).exists())
        self.build(self.a, expect_compile=True)

    BODY = SOURCE.split("\n", 1)[1].encode()   # SOURCE without its first line, `#include "fixture.h"`
    SHADOW = '#define DETAIL 11\nextern "C" int fn_7100000200(int);\n'   # src/fixture.h, taken before inc/'s

    def test_spellings_clang_reads_as_an_include(self):
        for label, first in {"BOM": b'\xef\xbb\xbf#include "fixture.h"\n',
                             "comment after #": b'#/**/include "fixture.h"\n',
                             "digraph": b'%:include "fixture.h"\n',
                             "splice in the keyword": b'#inc\\\nlude "fixture.h"\n',
                             "lone CR line ends": b'// c\r#include "fixture.h"\r'}.items():
            with self.subTest(label):
                self.make_roots(label.replace(" ", "-"), first + self.BODY)
                self.shadowed("src/fixture.h", self.SHADOW)

    def never_kept(self, name: str, source: bytes) -> None:
        self.make_roots(name, source)
        self.build(self.a, expect_compile=True)
        self.assertFalse(check.inputs_path(self.obj).exists())
        self.build(self.a, expect_compile=True)

    def test_lookups_the_scan_cannot_name_are_never_kept(self):
        detail = b"#undef DETAIL\n#define DETAIL 11\n"
        cases = {
            # Adding src/opt.h would make it 11.
            "has_include-of-a-macro": b'#include "fixture.h"\n#define OPT "opt.h"\n#if __has_include(OPT)\n' + detail
                                      + b"#endif\n" + self.BODY,
            "has_include-through-a-wrapper": b'#include "fixture.h"\n#define HI(x) __has_include(x)\n'
                                             b'#if HI("opt.h")\n' + detail + b"#endif\n" + self.BODY,
            # Defined in a spelling a line-start pattern misses: the include takes effect.
            "define-after-a-comment": b'#/**/define HDR "fixture.h"\n#include HDR\n' + self.BODY,
            "define-by-digraph": b'%:define HDR "fixture.h"\n#include HDR\n' + self.BODY,
        }
        if os.name == "nt":   # `/fixture.h` is looked for in every folder on Windows (absolute elsewhere)
            cases["name-with-a-root-and-no-drive"] = b'#include "/fixture.h"\n' + self.BODY
        for label, source in cases.items():
            with self.subTest(label):
                self.never_kept(label, source)

    def test_a_pragma_dependency_is_a_lookup(self):
        # The file a `#pragma GCC dependency` names is looked up as an include: without it the source does not build.
        self.make_roots("dependency", b'#include "fixture.h"\n#pragma GCC dependency "dep.txt"\n' + self.BODY)
        (self.a / "src" / "dep.txt").write_text("", encoding="utf-8")
        self.build(self.a, expect_compile=True)
        self.build(self.a, expect_compile=False)
        (self.a / "src" / "dep.txt").unlink()
        with contextlib.redirect_stdout(io.StringIO()) as out:
            self.assertIsNone(self.build(self.a, expect_compile=True))
        self.assertIn("BUILD FAILED", out.getvalue())

    def test_the_search_path_is_clangs(self):
        cmd = check.compile_command(self.a / "src" / "fixture.cpp", self.obj, self.a)
        with mock.patch.object(check, "ROOT", self.a):
            quote, angle = check.search_path(cmd)
        self.assertEqual(quote, ())
        self.assertEqual(angle[angle.index("inc"):angle.index("inc") + 2], ("inc", "inc2"))   # in the root: relative
        self.assertTrue(all(os.path.isabs(d) for d in angle if d not in ("inc", "inc2")))      # the rest is not

    def test_threads_asking_at_once_get_one_answer(self):
        from concurrent.futures import ThreadPoolExecutor
        cmd = check.compile_command(self.a / "src" / "fixture.cpp", self.obj, self.a)
        asked = []
        real = check.run_compiler

        def run_compiler(args, **kw):
            asked.append(args)
            return real(args, **kw)
        with mock.patch.object(check, "ROOT", self.a), mock.patch.object(check, "run_compiler", run_compiler):
            with ThreadPoolExecutor(8) as pool:
                answers = list(pool.map(lambda _: check.search_path(cmd), range(32)))
        self.assertEqual(len(asked), 1)
        self.assertIsNotNone(answers[0])
        self.assertEqual(set(answers), {answers[0]})

    def test_an_answer_it_cannot_read_is_none(self):
        def answer(stderr, rc=0):
            check.new_run()
            with mock.patch.object(check, "run_compiler",
                                   lambda args, **kw: subprocess.CompletedProcess(args, rc, "", stderr)):
                return check.search_path(["clang++", "-c", "x.cpp", "-o", "x.o"])
        here = str(self.a / "inc")
        good = f'#include "..." search starts here:\n#include <...> search starts here:\n {here}\nEnd of search list.\n'
        self.assertEqual(answer(good), ((), (check.key_path(here),)))
        self.assertIsNone(answer(good, rc=1))
        self.assertIsNone(answer(good.replace(here, here + " (framework directory)")))
        self.assertIsNone(answer(good.replace("End of search list.\n", "")))
        self.assertIsNone(answer("#include <...> search starts here:\n /no/such/folder\nEnd of search list.\n"))


if __name__ == "__main__":
    unittest.main()
