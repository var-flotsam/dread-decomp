"""tools/trymatch.py's main(): object placement, exit status and the RELOC check, with the compiler,
the function list and the original binary replaced by stand-ins (no game data, no toolchain). check.py's
per-object checks themselves (check.diff_entries) are a stand-in here; tools/tests/test_trymatch_checks.py runs
them for real on synthetic objects.
"""

import contextlib
import dataclasses
import io
import subprocess
import tempfile
import types
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
import asmdiff
import trymatch

RET, BL = bytes.fromhex("c0035fd6"), bytes.fromhex("00000094")  # ret; bl (little-endian words)


def res(symbol, address, matching=True):
    return asmdiff.FunctionResult(symbol, address, 8, 8, [] if matching else [1])


class Harness(unittest.TestCase):
    def setUp(self):
        self.tmp = tempfile.TemporaryDirectory()
        self.addCleanup(self.tmp.cleanup)
        self.root = Path(self.tmp.name)
        self.src = self.root / "scratch.cpp"
        self.src.write_text("// made up\n")
        self.build = subprocess.CompletedProcess([], 0, "", "")
        self.objects = [asmdiff.ObjFunction("fn_7100000100", b"\0" * 8, {}),
                        asmdiff.ObjFunction("helper", b"\0" * 8, {})]
        self.results = [res("fn_7100000100", 0x7100000100)]
        self.reloc_mismatches = []
        self.commands = []
        self.limits = []

        def cxx_command(src, obj, extra):
            self.commands.append((src, obj, extra))
            return ["clang", str(src), "-o", str(obj)]

        def diff_with_targets(funcs, original, by_name, source=None):
            return self.results, {}, {}, None

        def diff_entries(src, funcs, full_names, original, by_name, no_reloc, statics=None, diffed=None):
            wrong = [] if no_reloc else [dataclasses.asdict(m) for m in self.reloc_mismatches]
            return [{"address": r.address, "name": r.symbol, "full": r.symbol, "tag": None, "tag_refs": [],
                     "mismatches": wrong if r.matching else []} for r in diffed[0]]

        for p in (mock.patch.object(trymatch, "ROOT", self.root),
                  mock.patch.object(trymatch.buildcfg, "cxx_command", cxx_command),
                  mock.patch.object(trymatch.limited, "run", self.compile),
                  mock.patch.object(trymatch.check, "load_csv", lambda: ({}, {})),
                  mock.patch.object(trymatch.asmdiff, "read_object", lambda obj, statics=None: self.objects),
                  mock.patch.object(trymatch.asmdiff, "Original",
                                    lambda v: types.SimpleNamespace(function=lambda a: RET,
                                                                    region=lambda a, size=1: None)),
                  # check.py's tree-wide checks find nothing here (tools/tests/test_trymatch_tree_checks.py)
                  mock.patch.object(trymatch.check, "object_checks",
                                    lambda *a, **k: trymatch.check.ObjectChecks({}, {}, {}, {}, True)),
                  mock.patch.object(trymatch.check, "diff_with_targets", diff_with_targets),
                  mock.patch.object(trymatch.check, "diff_entries", diff_entries),
                  mock.patch.object(trymatch.check, "read_tag_index", lambda version: {"rows": []}),
                  mock.patch.object(trymatch.asmdiff, "format_mismatch", lambda m, sym: f"{sym} differs")):
            p.start()
            self.addCleanup(p.stop)

    def compile(self, cmd, timeout, memory=None, **kw):
        self.limits.append((timeout, memory))
        build = self.build.pop(0) if isinstance(self.build, list) else self.build
        if isinstance(build, Exception):
            raise build
        return build

    def run_main(self, *argv):
        out = io.StringIO()
        with mock.patch("sys.argv", ["trymatch.py", "--version", "9.9.9", *argv]), contextlib.redirect_stdout(out):
            rc = trymatch.main()
        return rc, out.getvalue()


class Main(Harness):
    def test_all_match(self):
        rc, out = self.run_main(str(self.src))
        self.assertEqual(rc, 0)
        self.assertIn("MATCH  0x7100000100  fn_7100000100", out)
        self.assertIn("1/1 functions match (1 not mapped to an address)", out)

    def test_default_object_path(self):
        self.run_main(str(self.src))
        src, obj, extra = self.commands[0]
        self.assertEqual(src, self.src.resolve())
        self.assertEqual(obj, self.root / "build" / "trymatch" / "9.9.9" / "scratch.o")
        self.assertTrue(obj.parent.is_dir())
        self.assertEqual(extra, [])

    def test_obj_dir_and_extra_flags(self):
        objdir = self.root / "objs"
        self.run_main("--obj-dir", str(objdir), str(self.src), "--", "-fno-inline", "-O2")
        _, obj, extra = self.commands[0]
        self.assertEqual(obj, objdir / "scratch.o")
        self.assertEqual(extra, ["-fno-inline", "-O2"])

    def test_build_failure_is_exit_2(self):
        self.build = subprocess.CompletedProcess([], 1, "", "scratch.cpp:1: error: oops\n")
        rc, out = self.run_main(str(self.src))
        self.assertEqual(rc, 2)
        self.assertIn("error: oops", out)

    def test_mismatch_is_exit_1(self):
        self.results = [res("fn_7100000100", 0x7100000100), res("fn_7100000200", 0x7100000200, False)]
        self.objects.append(asmdiff.ObjFunction("fn_7100000200", BL + RET, {}))
        rc, out = self.run_main(str(self.src))
        self.assertEqual(rc, 1)
        self.assertIn("50.0%  0x7100000200", out)
        self.assertIn("KIND   calls (original 0, ours 1)", out)
        self.assertIn("1/2 functions match", out)

    def test_wrong_relocation_target_counts_as_mismatch(self):
        self.reloc_mismatches = [asmdiff.RelocMismatch(0, "call26", "fn_7100000300", 0, 0x7100000300, 0x7100000400)]
        rc, out = self.run_main(str(self.src))
        self.assertEqual(rc, 1)
        self.assertIn("  RELOC  fn_7100000300 differs", out)
        self.assertIn("0/1 functions match", out)
        self.assertIn("1 with a wrong relocation target", out)

    def test_no_reloc_skips_check(self):
        self.reloc_mismatches = [asmdiff.RelocMismatch(0, "call26", "fn_7100000300", 0, 0x7100000300, 0x7100000400)]
        rc, out = self.run_main("--no-reloc", str(self.src))
        self.assertEqual(rc, 0)
        self.assertNotIn("RELOC", out)

    def test_nothing_mapped_is_exit_1(self):
        self.results = []
        rc, out = self.run_main(str(self.src))
        self.assertEqual(rc, 1)
        self.assertIn("0/0 functions match (2 not mapped to an address)", out)



class Limits(Harness):
    """#1174, T6: every compile goes through tools/dread/limited.py, a person's text under the 30 s limit and a
    model's (--model-output, which tools/batch/lean/try.py passes) under the 10 s one, and a limit hit is reported
    as its own reason, not as a compiler error."""

    def test_a_person_s_text_has_the_long_limit_and_a_model_s_the_short_one(self):
        self.run_main(str(self.src))
        self.run_main("--model-output", str(self.src))
        self.run_main("--model-output", "--compile-timeout", "5", "--compile-memory", "300", str(self.src))
        self.assertEqual(self.limits, [(trymatch.limited.COMPILE_TIMEOUT, trymatch.limited.COMPILE_MEMORY),
                                       (trymatch.limited.MODEL_COMPILE_TIMEOUT, trymatch.limited.COMPILE_MEMORY),
                                       (5.0, 300)])
        self.assertEqual((trymatch.limited.COMPILE_TIMEOUT, trymatch.limited.MODEL_COMPILE_TIMEOUT), (30.0, 10.0))

    def test_a_limit_hit_is_its_own_reason_and_a_build_failure(self):
        for err, reason in ((subprocess.TimeoutExpired(["clang"], 10.0), "did not compile in 10 s (killed)"),
                            (trymatch.limited.MemoryLimitExceeded(["clang"], 4096),
                             "exceeded the memory limit (4096 MiB)"),
                            (trymatch.limited.LimitSetupFailed(["clang"], "no job"),
                             "could not be put under the memory limit (no job)")):
            with self.subTest(reason=reason):
                self.build = err
                rc, out = self.run_main("--model-output", str(self.src))
                self.assertEqual(rc, 2)
                self.assertEqual(out, f"LIMIT  {reason}\n")   # nothing graded, no compiler error line

    def test_the_alias_probe_has_the_same_limits_and_says_when_one_stopped_it(self):
        self.results = [res("fn_7100000100", 0x7100000100, False)]
        self.objects[0] = asmdiff.ObjFunction("fn_7100000100", BL + RET, {})
        ok = subprocess.CompletedProcess([], 0, "", "")
        self.build = [ok, trymatch.limited.MemoryLimitExceeded(["clang"], 300)]
        rc, out = self.run_main("--alias-probe", "--compile-memory", "300", str(self.src))
        self.assertEqual(rc, 1)
        self.assertIn("  ALIAS  not tried: exceeded the memory limit (300 MiB)", out)
        self.assertEqual(self.limits, [(30.0, 300), (30.0, 300)])
        self.assertEqual(self.commands[-1][2], ["-fstrict-aliasing"])   # the probe's compile

    def test_the_alias_probe_is_off_by_default(self):
        self.results = [res("fn_7100000100", 0x7100000100, False)]
        self.objects[0] = asmdiff.ObjFunction("fn_7100000100", BL + RET, {})
        for argv in ((), ("--no-alias-probe",)):
            with self.subTest(argv=argv):
                self.commands.clear()
                rc, out = self.run_main(*argv, str(self.src))
                self.assertEqual(rc, 1)
                self.assertNotIn("ALIAS", out)
                self.assertEqual(len(self.commands), 1)   # one compile: no probe

    def test_the_tree_wide_checks_run_only_on_a_match(self):
        calls = []

        def checks(*a, **k):
            calls.append(a)
            return trymatch.check.ObjectChecks({}, {}, {}, {}, True)
        with mock.patch.object(trymatch.check, "object_checks", checks):
            self.results = [res("fn_7100000100", 0x7100000100, False)]
            self.run_main(str(self.src))
            self.assertEqual(calls, [])   # nothing matched: the whole tree's index is not read
            self.results = [res("fn_7100000100", 0x7100000100)]
            self.run_main(str(self.src))
            self.assertEqual(len(calls), 1)

    def test_the_lean_kit_grades_a_worker_s_text_as_a_model_s(self):
        import importlib.util
        kit = Path(trymatch.__file__).resolve().parent / "batch" / "lean"
        spec = importlib.util.spec_from_file_location("lean_try_for_limits", kit / "try.py")
        mod = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(mod)
        seen = []

        def run(cmd, **kw):
            seen.append(cmd)
            return subprocess.CompletedProcess(cmd, 0, "1/1 functions match\n", "")
        with mock.patch.object(mod, "OUT", self.root / "lean"), mock.patch.object(mod.subprocess, "run", run), \
                mock.patch.object(mod.sys, "argv", ["try.py", str(self.src), "--", "-fno-inline"]), \
                contextlib.redirect_stdout(io.StringIO()):
            mod.main()
        cmd = seen[0]
        self.assertIn("--model-output", cmd)
        self.assertLess(cmd.index("--model-output"), cmd.index("--"))   # an option, not a compiler flag


if __name__ == "__main__":
    unittest.main()
