"""tools/equiv_audit.py: the paths a verdict depends on (DECOMP_PATHS and EQUIV_TOOLS, read from the workflow, which
the judgment cache and tools/ci_records.py key on), and output that never fails on the runner's code page. (The
over-cap acceptance these tests once sat beside, a full re-judge of an earlier head, is gone since 2026-12-15: the
owner's decision 6.) No game files; nothing reaches the network."""
import ast
import io
import os
import re
import subprocess
import sys
import unittest
from pathlib import Path

from tools.tests import _path  # noqa: F401
from tools.tests.test_decomp_paths import TOOLS, closure, data_files, imports
import equiv_audit

ROOT = Path(__file__).resolve().parents[2]
WF = ".github/workflows/check-local.yml"
WF_TEXT = (ROOT / WF).read_text(encoding="utf-8")


class Output(unittest.TestCase):
    """The runner's PowerShell gives Python a cp1252 stdout: a non-ASCII path must print, not raise."""

    def test_a_non_ascii_path_prints_escaped_on_a_cp1252_stream(self):
        strict = io.TextIOWrapper(io.BytesIO(), encoding="cp1252")
        with self.assertRaises(UnicodeEncodeError):
            print("  docs/あ.md  (not a verdict input)", file=strict, flush=True)
        raw = io.BytesIO()
        out = io.TextIOWrapper(raw, encoding="cp1252")
        equiv_audit.safe_output(out)
        print("  docs/あ.md  (not a verdict input)", file=out, flush=True)
        self.assertIn(b"docs/\\u3042.md", raw.getvalue())

    def test_the_command_reconfigures_its_streams_at_entry(self):
        env = {**os.environ, "PYTHONIOENCODING": "cp1252"}
        done = subprocess.run([sys.executable, str(ROOT / "tools" / "equiv_audit.py"), "あ"], env=env,
                              capture_output=True, cwd=ROOT)
        err = done.stderr.decode("cp1252", "replace")
        self.assertEqual(done.returncode, 2, err)                          # (argparse's refusal, not a traceback)
        self.assertNotIn("UnicodeEncodeError", err)
        self.assertIn("\\u3042", err)


def subprocess_scripts(modules: set[Path]) -> set[Path]:
    """The tools/ scripts `modules` run as a subprocess, spelled `ROOT / "tools" / ... / "x.py"` inside a
    subprocess.run, Popen or check_output call (how port_lift.py runs tools/ghidra/pcode.py)."""
    def path_of(node):
        parts = []
        while isinstance(node, ast.BinOp) and isinstance(node.op, ast.Div) and isinstance(node.right, ast.Constant):
            parts.append(node.right.value)
            node = node.left
        return ROOT.joinpath(*reversed(parts)) if isinstance(node, ast.Name) and node.id == "ROOT" and parts else None
    found = set()
    for m in modules:
        for call in ast.walk(ast.parse(m.read_text(encoding="utf-8"))):
            if not (isinstance(call, ast.Call) and isinstance(call.func, ast.Attribute)
                    and call.func.attr in ("run", "Popen", "check_output")
                    and ast.unparse(call.func.value) == "subprocess"):
                continue
            for node in ast.walk(call):
                p = path_of(node)
                if p and p.suffix == ".py" and p.is_file():
                    found.add(p.resolve())
    return found


class InputSet(unittest.TestCase):
    """The paths a verdict depends on are the workflow's DECOMP_PATHS and EQUIV_TOOLS, read from it, not a copy."""

    def test_every_module_equiv_test_loads_or_runs_and_every_data_file_they_name_is_an_input(self):
        inputs = equiv_audit.verdict_inputs(WF_TEXT)
        tools = re.compile(equiv_audit.workflow_pattern(WF_TEXT, "EQUIV_TOOLS"))
        mods = closure(TOOLS / "equiv_test.py")
        paths = {p.relative_to(ROOT).as_posix() for p in mods}
        for p in mods:
            paths |= data_files(p)
        # The scripts the closure runs as a subprocess, derived from the calls, and the modules beside them they load
        # (pcode.py puts its own directory on sys.path for common.py).
        scripts = subprocess_scripts(mods)
        self.assertIn(TOOLS / "ghidra" / "pcode.py", scripts,
                      "port_lift.py's subprocess call of tools/ghidra/pcode.py is no longer found: follow it here")
        for s in scripts:
            run_by = {s} | imports(ast.parse(s.read_text(encoding="utf-8")), [s.parent])
            for q in run_by:
                rel = q.relative_to(ROOT).as_posix()
                paths.add(rel)
                self.assertTrue(tools.search(rel), f"{rel}: add it to EQUIV_TOOLS")
        self.assertIn("tools/ghidra/common.py", paths)
        paths.add("data/equivalence.csv")
        self.assertEqual(sorted(p for p in paths if not inputs.search(p)), [])

    def test_the_workflow_its_auditor_and_the_build_attributes_are_listed(self):
        inputs = equiv_audit.verdict_inputs(WF_TEXT)
        for p in (WF, "tools/equiv_audit.py", ".gitattributes"):
            self.assertTrue(inputs.search(p), p)
        for p in ("docs/maintaining.md", "tools/tests/test_equiv_audit.py", "tools/batch/lean/finish.py"):
            self.assertFalse(inputs.search(p), p)

    def test_no_copy_of_the_lists_is_refused(self):
        with self.assertRaises(ValueError):
            equiv_audit.verdict_inputs()
        with self.assertRaises(ValueError):
            equiv_audit.verdict_inputs(WF_TEXT, "env:\n  OTHER: x\n")

    def test_the_workflow_has_both_lists(self):
        for key in equiv_audit.INPUT_KEYS:
            self.assertTrue(equiv_audit.workflow_pattern(WF_TEXT, key))
        self.assertEqual(equiv_audit.WORKFLOW_PATH, ROOT / WF)


if __name__ == "__main__":
    unittest.main()
