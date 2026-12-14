"""tools/dread/limited.py: a compile past its time limit is killed with every process it started, a compile past its
memory limit is stopped and reported as such (on POSIX and on Windows, every process of the tree), one under both
limits is returned as subprocess.run returns it, and the tools that compile a model's text record a compile past
either limit as not building, each with its own reason. Python stands in for the compiler (no game data)."""
import os
import re
import stat
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401
from dread import limited

# A parent that starts a child writing a heartbeat to a file, then waits: the clang driver and its cc1.
PARENT = """\
import subprocess, sys, time
child = "import sys, time\\nwhile True:\\n    open(sys.argv[1], 'a').write('.')\\n    time.sleep(0.1)\\n"
subprocess.Popen([sys.executable, "-c", child, sys.argv[1]])
time.sleep(60)
"""

# Takes argv[1] MiB and touches it, then says so; the compiler proper on a large text.
TAKE = """\
import sys
block = bytearray(int(sys.argv[1]) << 20)
block[::4096] = b"x" * len(block[::4096])
print("took", sys.argv[1])
"""

# A small parent whose child takes argv[1] MiB; the parent fails when the child does, as the clang driver does
# when its cc1 fails (with its own message, not the child's).
DRIVER = """\
import subprocess, sys
r = subprocess.run([sys.executable, "-c", sys.argv[1], sys.argv[2]])
print("child", r.returncode)
sys.exit(1 if r.returncode else 0)
"""

LIMIT = 256       # MiB: far below what TAKE asks of it past the limit, far above a bare interpreter
PAST = 1024       # MiB
UNDER = 32        # MiB


def limits_here() -> bool:
    return os.name == "nt" or limited.posix_limit_applies()


PRODUCTION_PATTERN = limited.OUT_OF_MEMORY


class Limited(unittest.TestCase):
    def setUp(self):
        # Python stands in for the compiler here, and reports its allocation failure as Python does; the
        # production pattern (the compiler's own lines) has no such line, so the stand-in adds it.
        patch = mock.patch.object(limited, "OUT_OF_MEMORY",
                                  re.compile(PRODUCTION_PATTERN.pattern + r"|^MemoryError\b", re.M))
        patch.start()
        self.addCleanup(patch.stop)

    def test_the_whole_tree_is_killed_at_the_limit(self):
        for memory in (None, limited.COMPILE_MEMORY):   # the memory limit's launcher or job keeps the tree whole
            with self.subTest(memory=memory), tempfile.TemporaryDirectory() as tmp:
                beat = Path(tmp) / "beat"
                start = time.time()
                with self.assertRaises(subprocess.TimeoutExpired):
                    limited.run([sys.executable, "-c", PARENT, str(beat)], 2.0, memory)
                self.assertLess(time.time() - start, 20)
                time.sleep(0.5)
                size = beat.stat().st_size if beat.exists() else 0
                self.assertGreater(size, 0)                  # the child ran
                time.sleep(1.0)
                self.assertEqual(beat.stat().st_size, size)  # and was killed with its parent

    def test_within_the_limit_it_is_subprocess_run(self):
        r = limited.run([sys.executable, "-c", "import sys; print('out'); sys.exit(3)"], 30, text=True)
        self.assertEqual((r.returncode, r.stdout.strip()), (3, "out"))

    def test_under_the_memory_limit_the_result_is_the_same(self):
        cmd = [sys.executable, "-c", "import sys; print('out'); print('error: x', file=sys.stderr); sys.exit(3)"]
        plain = limited.run(cmd, 30, text=True)
        for memory in (LIMIT, limited.COMPILE_MEMORY):
            with self.subTest(memory=memory):
                got = limited.run(cmd, 30, memory, text=True)
                self.assertEqual((got.args, got.returncode, got.stdout, got.stderr),
                                 (plain.args, plain.returncode, plain.stdout, plain.stderr))
        ok = limited.run([sys.executable, "-c", TAKE, str(UNDER)], 30, LIMIT, text=True)
        self.assertEqual((ok.returncode, ok.stdout.strip()), (0, f"took {UNDER}"))

    @unittest.skipUnless(limits_here(), "this system does not enforce RLIMIT_AS (macOS)")
    def test_past_the_memory_limit_it_is_stopped_and_reported(self):
        with self.assertRaises(limited.MemoryLimitExceeded) as e:
            limited.run([sys.executable, "-c", TAKE, str(PAST)], 60, LIMIT, text=True)
        self.assertEqual(e.exception.limit, LIMIT)
        self.assertNotIn(f"took {PAST}", e.exception.output or "")
        # without the limit the same command takes it and succeeds: the limit, not the machine, stopped it
        r = limited.run([sys.executable, "-c", TAKE, str(PAST)], 60, text=True)
        self.assertEqual(r.returncode, 0)

    @unittest.skipUnless(limits_here(), "this system does not enforce RLIMIT_AS (macOS)")
    def test_every_process_of_the_tree_is_limited(self):
        with self.assertRaises(limited.MemoryLimitExceeded) as e:
            limited.run([sys.executable, "-c", DRIVER, TAKE, str(PAST)], 60, LIMIT, text=True)
        self.assertRegex(e.exception.output, r"child [^0]")      # the child was stopped, not the parent
        r = limited.run([sys.executable, "-c", DRIVER, TAKE, str(UNDER)], 60, LIMIT, text=True)
        self.assertEqual((r.returncode, r.stdout.split()), (0, ["took", str(UNDER), "child", "0"]))

    def test_a_failure_that_is_not_memory_is_returned(self):
        r = limited.run([sys.executable, "-c", "import sys; print('a.cpp:1:1: error: no', file=sys.stderr); "
                         "sys.exit(1)"], 30, LIMIT, text=True)
        self.assertEqual(r.returncode, 1)

    def test_a_success_is_returned_whatever_it_printed(self):
        r = limited.run([sys.executable, "-c", "import sys; print('MemoryError', file=sys.stderr)"],
                        30, LIMIT, text=True)
        self.assertEqual(r.returncode, 0)

    def test_the_out_of_memory_reports(self):
        for text in ("LLVM ERROR: out of memory\nclang-9: error: unable to execute command: Aborted\n",
                     "terminate called after throwing an instance of 'std::bad_alloc'\n",
                     b"LLVM ERROR: out of memory\r\n"):
            self.assertTrue(limited.reports_out_of_memory(text), text)
        self.assertTrue(limited.reports_out_of_memory("Traceback (most recent call last):\nMemoryError\n"))  # stand-in
        for text in (None, "", "a.cpp:3:1: error: unknown type name 'MemoryErrorHandler'\n",
                     "a.cpp:3:1: error: use of undeclared identifier 'out_of_memory'\n"):
            self.assertFalse(limited.reports_out_of_memory(text), text)

    def test_a_source_line_the_compiler_echoes_is_not_a_report(self):
        with mock.patch.object(limited, "OUT_OF_MEMORY", PRODUCTION_PATTERN):   # as the tools have it
            for text in ("a.cpp:3:1: error: unknown type name 'MemoryError'\nMemoryError x;\n^\n1 error generated.\n",
                         "a.cpp:3:1: error: expected unqualified-id\nLLVM ERROR: out of memory\n^~~~\n",
                         "a.cpp:3:1: error: x\nterminate called after throwing an instance of 'std::bad_alloc'\n"
                         "  ^\n"):
                self.assertFalse(limited.reports_out_of_memory(text), text)
            self.assertFalse(limited.reports_out_of_memory("Traceback (most recent call last):\nMemoryError\n"))
            # and a whole failing compile whose echoed source has those words is a plain failure
            echoed = ("import sys; sys.stderr.write('a.cpp:3:1: error: unknown type name\\nMemoryError x;\\n^\\n"
                      "LLVM ERROR: out of memory\\n^\\n'); sys.exit(1)")
            r = limited.run([sys.executable, "-c", echoed], 30, LIMIT, text=True)
            self.assertEqual(r.returncode, 1)

    @unittest.skipUnless(os.name == "nt", "the job object is Windows only")
    def test_a_failed_assignment_to_the_job_is_a_recorded_failure(self):
        from dread import winjob
        with mock.patch.object(winjob.Job, "adopt", side_effect=OSError("assignment refused")):
            with self.assertRaises(limited.LimitSetupFailed) as e:
                limited.run([sys.executable, "-c", "import time; time.sleep(30)"], 60, LIMIT)
        self.assertEqual(e.exception.reason, "assignment refused")
        self.assertIsInstance(e.exception, subprocess.SubprocessError)
        with mock.patch.object(winjob, "Job", side_effect=OSError("no job")):
            with self.assertRaises(limited.LimitSetupFailed):
                limited.run([sys.executable, "-c", "pass"], 60, LIMIT)

    def test_the_callers_record_a_failed_setup_and_go_on(self):
        import match_batch as mb
        import drafts

        def refused(cmd, timeout, memory=None, **kw):
            raise limited.LimitSetupFailed(cmd, "assignment refused")
        reason = "could not be put under the memory limit (assignment refused)"
        cfg = mock.Mock(cxx_command=lambda src, obj: ["clang"])
        state = {"buildcfg": cfg, "compile_timeout": 7.0, "compile_memory": 300, "asmdiff": None, "check": None}
        with mock.patch.object(limited, "run", refused), mock.patch.dict(mb._state, state), \
                mock.patch.dict(drafts._state, state), \
                mock.patch.object(drafts, "syntax_command", lambda rel, root: ["clang", rel]), \
                tempfile.TemporaryDirectory() as tmp:
            self.assertEqual(mb.compile_source(Path(tmp) / "a.cpp", "src/a.cpp", Path(tmp) / "a.o"), reason)
            self.assertEqual(drafts.functions(drafts.ROOT / "drafts" / "made_up_for_a_test.cpp"), reason)
            self.assertEqual(drafts.build_errors(Path(tmp), ["drafts/a.cpp", "drafts/b.cpp"], 2),
                             {"drafts/a.cpp": reason, "drafts/b.cpp": reason})

    def test_the_program_is_found_as_popen_finds_it(self):
        with tempfile.TemporaryDirectory() as tmp:
            name = "mytool" + (".exe" if os.name == "nt" else "")
            tool = Path(tmp) / name
            tool.write_text("#!/bin/sh\nexit 7\n", encoding="utf-8", newline="\n")
            tool.chmod(tool.stat().st_mode | stat.S_IXUSR)
            self.assertTrue(os.path.samefile(limited._resolve("mytool", None, {"PATH": tmp}), tool))   # env's PATH
            self.assertTrue(os.path.samefile(limited._resolve(tool, None), tool))                      # a Path
            with self.assertRaises(FileNotFoundError):
                limited._resolve("mytool", None, {"PATH": os.path.join(tmp, "elsewhere")})
            if limited.posix_limit_applies():   # and run() runs it, with the limit, by the env's PATH or as a Path
                for cmd, env in ((["mytool"], {"PATH": tmp}), ([tool], None)):
                    with self.subTest(cmd=cmd):
                        self.assertEqual(limited.run(cmd, 30, LIMIT, env=env).returncode, 7)

    def test_a_missing_program_is_still_an_error_of_the_caller(self):
        for memory in (None, LIMIT):
            with self.subTest(memory=memory), self.assertRaises(FileNotFoundError):
                limited.run(["no-such-compiler-for-a-test"], 5, memory)

    def test_a_candidate_past_either_limit_does_not_build(self):
        import match_batch as mb
        import drafts

        def slow(cmd, timeout, memory=None, **kw):
            raise subprocess.TimeoutExpired(cmd, timeout)

        def large(cmd, timeout, memory=None, **kw):
            raise limited.MemoryLimitExceeded(cmd, memory)
        cfg = mock.Mock(cxx_command=lambda src, obj: ["clang"])
        state = {"buildcfg": cfg, "compile_timeout": 7.0, "compile_memory": 300, "asmdiff": None, "check": None}
        for fake, reason in ((slow, "did not compile in 7 s (killed)"),
                             (large, "exceeded the memory limit (300 MiB)")):
            with self.subTest(reason=reason), mock.patch.object(limited, "run", fake), \
                    mock.patch.dict(mb._state, state), mock.patch.dict(drafts._state, state), \
                    mock.patch.object(drafts, "syntax_command", lambda rel, root: ["clang", rel]), \
                    tempfile.TemporaryDirectory() as tmp:
                got = mb.compile_source(Path(tmp) / "a.cpp", "src/a.cpp", Path(tmp) / "a.o")
                self.assertEqual(got, reason)
                src = drafts.ROOT / "drafts" / "made_up_for_a_test.cpp"
                self.assertEqual(drafts.functions(src), reason)
                self.assertEqual(drafts.build_errors(Path(tmp), ["drafts/a.cpp"], 1), {"drafts/a.cpp": reason})

    def test_the_limits_reach_the_compile(self):
        import match_batch as mb
        import drafts
        seen = []

        def record(cmd, timeout, memory=None, **kw):
            seen.append((timeout, memory))
            raise subprocess.TimeoutExpired(cmd, timeout)
        cfg = mock.Mock(cxx_command=lambda src, obj: ["clang"])
        base = {"buildcfg": cfg, "asmdiff": None, "check": None}
        with mock.patch.object(limited, "run", record), tempfile.TemporaryDirectory() as tmp:
            for state in ({}, {"compile_timeout": 7.0, "compile_memory": 300}):
                with mock.patch.dict(mb._state, {**base, **state}, clear=False), \
                        mock.patch.dict(drafts._state, {**base, **state}, clear=False):
                    for k in ("compile_timeout", "compile_memory"):
                        if k not in state:
                            mb._state.pop(k, None)
                            drafts._state.pop(k, None)
                    mb.compile_source(Path(tmp) / "a.cpp", "src/a.cpp", Path(tmp) / "a.o")
                    drafts.functions(drafts.ROOT / "drafts" / "made_up_for_a_test.cpp")
        self.assertEqual(seen, [(limited.COMPILE_TIMEOUT, limited.COMPILE_MEMORY)] * 2 + [(7.0, 300)] * 2)


    def test_run_or_reason_gives_each_limit_its_own_reason(self):
        ok = limited.run_or_reason([sys.executable, "-c", "print('out')"], 30, LIMIT, text=True)
        self.assertEqual((ok[0].returncode, ok[0].stdout.strip(), ok[1]), (0, "out", None))
        failed = limited.run_or_reason([sys.executable, "-c", "import sys; sys.exit(2)"], 30, LIMIT)
        self.assertEqual((failed[0].returncode, failed[1]), (2, None))   # a failure is the compiler's, not a limit
        slow = limited.run_or_reason([sys.executable, "-c", "import time; time.sleep(30)"], 1.0, LIMIT)
        self.assertEqual(slow, (None, "did not compile in 1 s (killed)"))
        for err, reason in ((limited.MemoryLimitExceeded(["clang"], 300), "exceeded the memory limit (300 MiB)"),
                            (limited.LimitSetupFailed(["clang"], "no job"),
                             "could not be put under the memory limit (no job)")):
            with self.subTest(reason=reason), mock.patch.object(limited, "run", side_effect=err):
                self.assertEqual(limited.run_or_reason(["clang"], 60, 300), (None, reason))

    def test_a_model_s_text_has_the_short_limit_and_the_tree_s_files_the_long_one(self):
        import match_batch as mb
        self.assertEqual((limited.MODEL_COMPILE_TIMEOUT, limited.COMPILE_TIMEOUT), (10.0, 60.0))
        seen = []

        def record(cmd, timeout, memory=None, **kw):
            seen.append((timeout, memory))
            raise subprocess.TimeoutExpired(cmd, timeout)
        cfg = mock.Mock(cxx_command=lambda src, obj: ["clang"])
        with mock.patch.object(limited, "run", record), tempfile.TemporaryDirectory() as tmp:
            for state in ({}, {"compile_timeout": 30.0, "model_compile_timeout": 5.0, "compile_memory": 300}):
                with mock.patch.dict(mb._state, {"buildcfg": cfg, "asmdiff": None, "check": None}):
                    for k in ("compile_timeout", "model_compile_timeout", "compile_memory"):
                        mb._state.pop(k, None)
                    mb._state.update(state)
                    tree = mb.compile_source(Path(tmp) / "a.cpp", "src/a.cpp", Path(tmp) / "a.o")
                    model = mb.compile_text("int x;\n", "src/a.cpp", Path(tmp) / "cand", model=True)
                    self.assertEqual((tree, model), (limited.timed_out_text(seen[-2][0]),
                                                     limited.timed_out_text(seen[-1][0])))
        self.assertEqual(seen, [(60.0, 4096), (10.0, 4096), (30.0, 300), (5.0, 300)])

    def test_every_compile_of_a_model_s_text_in_match_batch_takes_the_short_limit(self):
        # each compile_text() of a text made with a model's answer passes model=True; the one that compiles a tree
        # file with a barrier taken out (a person's text, in context()) keeps the long limit
        import ast
        import match_batch as mb
        calls = {}
        for fn in ast.walk(ast.parse(Path(mb.__file__).read_text(encoding="utf-8"))):
            if isinstance(fn, ast.FunctionDef):
                for c in ast.walk(fn):
                    if isinstance(c, ast.Call) and getattr(c.func, "id", None) == "compile_text":
                        calls.setdefault(fn.name, []).append(any(
                            k.arg == "model" and getattr(k.value, "value", None) is True for k in c.keywords))
        self.assertEqual(calls, {"context": [False], "judge_first": [True], "write_first_match": [True],
                                 "judge": [True]})

    def test_the_options_set_both_limits(self):
        import match_batch as mb
        with mock.patch.dict(mb._state), mock.patch.object(mb, "cmd_cost", lambda args: 0):
            self.assertEqual(mb.main(["--model-compile-timeout", "4", "--compile-timeout", "40", "cost"]), 0)
            self.assertEqual((mb._state["model_compile_timeout"], mb._state["compile_timeout"]), (4.0, 40.0))
            mb.main(["cost"])
            self.assertEqual((mb._state["model_compile_timeout"], mb._state["compile_timeout"]), (10.0, 60.0))


class ProofTool(unittest.TestCase):
    """tools/equiv_test.py's compiles (#1174, T6): each goes through limited.run with the defaults for a person's
    text, a compile under the limits is subprocess.run's result, and one a limit stopped only takes evidence away:
    the source is not judged (its reason recorded), same_program() finds no sameness and ir_text() no IR. A mutant's
    stopped compile raises MutantStopped, which closes the mutation gate (test_equiv_mutation_gate.py): a mutant
    that might survive must not be skipped because the machine was loaded."""

    def setUp(self):
        import buildcfg
        import equiv_test
        self.et = equiv_test
        self.seen = []
        for patch in (mock.patch.object(buildcfg, "cxx_command",
                                        lambda src, obj, extra=None: ["clang", "-c", str(src), "-o", str(obj)]),):
            patch.start()
            self.addCleanup(patch.stop)

    def stopped(self, err):
        def run(cmd, timeout, memory=None, **kw):
            self.seen.append((timeout, memory))
            raise err
        return mock.patch.object(limited, "run", run)

    def test_the_defaults_reach_every_compile_and_a_compile_under_them_is_unchanged(self):
        done = subprocess.CompletedProcess(["clang"], 0, b"", b"")

        def run(cmd, timeout, memory=None, **kw):
            self.seen.append((timeout, memory))
            return done
        with mock.patch.object(limited, "run", run):
            self.assertEqual(self.et.compile_run(["clang"]), (done, None))
        self.assertEqual(self.seen, [(limited.COMPILE_TIMEOUT, limited.COMPILE_MEMORY)])
        # (the real thing, with Python as the compiler: the result is subprocess.run's, output and all)
        cmd = [sys.executable, "-c", "import sys; print('o'); print('e', file=sys.stderr); sys.exit(1)"]
        plain = subprocess.run(cmd, capture_output=True)
        got, why = self.et.compile_run(cmd)
        self.assertEqual((got.returncode, got.stdout, got.stderr, why), (plain.returncode, plain.stdout, plain.stderr,
                                                                         None))

    def test_a_stopped_compile_only_takes_evidence_away(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            src = tmp / "a.cpp"
            src.write_text("int f() { return 1; }\n", encoding="utf-8")
            (tmp / "work" / "mutants").mkdir(parents=True)   # (the caller's, in the mutation check)
            with mock.patch.object(self.et, "WORK", tmp / "work"), mock.patch.object(self.et, "ROOT", tmp):
                for err, reason in ((subprocess.TimeoutExpired(["clang"], 60.0), "did not compile in 60 s (killed)"),
                                    (limited.MemoryLimitExceeded(["clang"], 4096),
                                     "exceeded the memory limit (4096 MiB)")):
                    with self.subTest(reason=reason), self.stopped(err):
                        self.assertEqual(self.et.compile_all([src]),
                                         [(src, tmp / "work" / "a.o", reason)])   # not judged; why, in the detail
                        with self.assertRaises(self.et.MutantStopped) as stop:   # closes the mutation gate
                            self.et.compile_mutant(src, src, "int f() { return 2; }\n", tmp / "m.o", 0, 0x7100000100)
                        self.assertEqual(stop.exception.args, (reason,))
                        self.assertIsNone(self.et.same_program(src, src, "_Z1fv"))   # no sameness
                        self.assertIsNone(self.et.ir_text(src))
        self.assertTrue(self.seen)
        self.assertEqual(set(self.seen), {(limited.COMPILE_TIMEOUT, limited.COMPILE_MEMORY)})

    def test_a_mutant_compile_that_dies_under_the_memory_limit_stops_the_gate_on_linux(self):
        with tempfile.TemporaryDirectory() as tmp:
            tmp = Path(tmp)
            src = tmp / "a.cpp"
            src.write_text("int f() { return 1; }\n", encoding="utf-8")
            (tmp / "work" / "mutants").mkdir(parents=True)

            def result(code, err):
                return subprocess.CompletedProcess(["clang"], code, "", err)

            def run(r):
                return mock.patch.object(limited, "run", lambda cmd, timeout, memory=None, **kw: r)

            def mutant():
                return self.et.compile_mutant(src, src, "int f() { return 2; }\n", tmp / "m.o", 0, 0x7100000100)
            died = [result(-9, ""), result(137, ""), result(1, "clang: error: clang frontend command failed due to "
                                                                "signal (use -v to see invocation)\n"),
                    result(1, "error: unable to execute command: Cannot allocate memory\n")]
            with mock.patch.object(self.et, "WORK", tmp / "work"), mock.patch.object(self.et, "ROOT", tmp):
                for r in died:
                    with self.subTest(r=r.returncode, err=r.stderr), run(r):
                        with mock.patch.object(limited, "posix_limit_applies", lambda: True):
                            with self.assertRaises(self.et.MutantStopped):
                                mutant()
                        with mock.patch.object(limited, "posix_limit_applies", lambda: False):   # Windows: as before
                            self.assertIsNone(mutant())
                # an ordinary error stays a mutant that does not build; a success is a build
                with run(result(1, "a.cpp:1:1: error: expected ';'\n")), \
                        mock.patch.object(limited, "posix_limit_applies", lambda: True):
                    self.assertIsNone(mutant())
                with run(result(0, "")), mock.patch.object(limited, "posix_limit_applies", lambda: True):
                    self.assertIsNotNone(mutant())


if __name__ == "__main__":
    unittest.main()
