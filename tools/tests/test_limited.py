"""tools/dread/limited.py: a compile past its time limit is killed with every process it started, and the tools
that compile a model's text record it as not building. Python stands in for the compiler (no game data)."""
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


class Limited(unittest.TestCase):
    def test_the_whole_tree_is_killed_at_the_limit(self):
        with tempfile.TemporaryDirectory() as tmp:
            beat = Path(tmp) / "beat"
            start = time.time()
            with self.assertRaises(subprocess.TimeoutExpired):
                limited.run([sys.executable, "-c", PARENT, str(beat)], 2.0)
            self.assertLess(time.time() - start, 20)
            time.sleep(0.5)
            size = beat.stat().st_size if beat.exists() else 0
            self.assertGreater(size, 0)                  # the child ran
            time.sleep(1.0)
            self.assertEqual(beat.stat().st_size, size)  # and was killed with its parent

    def test_within_the_limit_it_is_subprocess_run(self):
        r = limited.run([sys.executable, "-c", "import sys; print('out'); sys.exit(3)"], 30, text=True)
        self.assertEqual((r.returncode, r.stdout.strip()), (3, "out"))

    def test_a_candidate_past_the_limit_does_not_build(self):
        import match_batch as mb
        import drafts

        def slow(cmd, timeout, **kw):
            raise subprocess.TimeoutExpired(cmd, timeout)
        cfg = mock.Mock(cxx_command=lambda src, obj: ["clang"])
        state = {"buildcfg": cfg, "compile_timeout": 7.0, "asmdiff": None, "check": None}
        with mock.patch.object(limited, "run", slow), mock.patch.dict(mb._state, state), \
                mock.patch.dict(drafts._state, state), \
                tempfile.TemporaryDirectory() as tmp:
            got = mb.compile_source(Path(tmp) / "a.cpp", "src/a.cpp", Path(tmp) / "a.o")
            self.assertEqual(got, "did not compile in 7 s (killed)")
            src = drafts.ROOT / "drafts" / "made_up_for_a_test.cpp"
            self.assertEqual(drafts.functions(src), "did not compile in 7 s (killed)")


if __name__ == "__main__":
    unittest.main()
