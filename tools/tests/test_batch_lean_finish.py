"""tools/batch/lean/finish.py (coord.py finish and body): steps 5 to 11 in order, a stop at the first that needs a
decision, a log per step, a resume at the stopped step, fail-closed reading of every tool's output, the tree's
content fingerprint against stale passes (on real git repositories), --accept, the last mile, the gate list against
CI's workflows, and the pull request body (stand-ins for the tools; no game data)."""
import contextlib
import hashlib
import importlib.util
import io
import json
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import unittest
from pathlib import Path
from unittest import mock

from tools.tests import _path  # noqa: F401

ROOT = Path(__file__).resolve().parents[2]
KIT = ROOT / "tools" / "batch" / "lean"


def load(name):
    spec = importlib.util.spec_from_file_location(f"lean_{name}", KIT / f"{name}.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


finish = load("finish")
coord = load("coord")


def key(cmd):
    """A stand-in command's name: `git <sub>`, `unittest`, `coord land`, `drafts promote`, `fakematch --list`, ..."""
    if cmd[0] == "git":
        return f"git {cmd[1]}"
    if "-m" in cmd and "unittest" in cmd:
        return "unittest"
    name = Path(cmd[1]).stem
    if name == "coord":
        return f"coord {cmd[2]}"
    if name == "drafts":
        return f"drafts {cmd[4]}"
    if name == "fakematch":
        return f"fakematch {cmd[2]}"
    if name == "equiv_test" and "--prune" in cmd:
        return "equiv_test --prune"
    return name


PASSING = {   # key -> (exit, output) of a run where every step passes; a callable gets the command
    "coord land": (0, "2 matching files staged; nothing is committed\n"),
    "coord file": (0, "3 drafts filed (T); 1 registers-only, listed in build/lean/registers.txt\n"),
    "git merge-base": (0, "abc123\n"),
    "git rev-parse": (0, "build/no-index\nbase1\nclaude/run\n"),
    "drafts grade": (0, "drafts: 2 graded, 0 differ from their row\n"),
    "fakematch --unneeded-barriers": (0, "0 barriers: 0 not needed, 0 needed, 0 not tried\n"),
    "fakematch --unset": (0, "1 files: 0 reads of a variable that is not set, in 0 files; 0 marked as the "
                             "original's own; 0 files not compiled\n"),
    "fakematch --ratchet": (0, "PASS fakematch ratchet: no more uncommented barriers or gotos than at origin/main\n"),
    "decl_plan": (0, "plan: 0 symbols, 0 local copies, 0 headers\n"),
    "check": (0, "O  0x7100000100  100  a\n1 functions in src/: O 1\n"),
    "decl_check": (0, "decl_check: HEAD     10 files: 5 symbols declared\nPASS decl_check: vs origin/main\n"),
    "struct_check": (0, "struct_check: 3 names\nPASS struct_check: 0 names with more different definitions\n"),
    "name_check": (0, "name_check: 0 GOT cells\nname_check: 0 references under 0 names that check.py cannot\n"),
    "policy_check": (0, "policy: 4 files checked, 0 problems\npolicy: 2 blobs added by x..HEAD checked, 0 problems\n"),
    "lost_matches": (0, "no matched function lost against origin/main (0 allowed demotion(s))\n"),
    "fnlist_check": (0, "counted (not L): 1 functions, 100 bytes at the merge base\n"),
    "ceiling_check": (0, "data/reloc_ceiling.csv: 0 rows added or raised, 0 lowered or dropped\n"),
    "family_read": (0, "data/family_reads.csv: ok\n"),
    "rename": (0, "rename --check: 1 names in data/names.csv, 0 problems\n"),
    "rename_global": (0, "rename_global --check: 1 names in data/global_names.csv, 0 problems\n"),
    "documented_unknowns": (0, "data/documented_unknowns.csv: 1 row(s), each agreeing with the source\n"),
    "gen_commands": (0, "gen_commands: docs/commands.md is current\n"),
    "gen_classes": (0, ""),
    "doc_sizes": (0, "| **Read before the first command** | 464 | 40,886 |\n"),
    "port_sweep": (0, "files: 10 compiled 10, failed 0\n"),
    "unittest": (0, "....\n------\nRan 4 tests in 0.1s\n\nOK\n"),
}
FORM = (0, "src/game/A.cpp:1  barrier             fn_7100000100\n")


class Base(unittest.TestCase):
    """Stand-ins for every command, git included."""

    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.root = Path(tmp.name).resolve()
        self.out = self.root / "build" / "lean"
        self.out.mkdir(parents=True)
        (self.out / "queue.json").write_text("[]", encoding="utf-8")
        (self.out / "registers.txt").write_text("", encoding="utf-8")
        (self.root / "data" / "functions").mkdir(parents=True)
        self.csv = ("address,size,name,name_source,subsystem,status\n0x7100000100,100,a,inferred,x,O\n"
                    "0x7100000200,300,b,inferred,x,U\n0x7100000300,50,c,library,x,L\n")
        (self.root / "data" / "functions" / "main_00.csv").write_text(self.csv, encoding="utf-8")
        self.calls = []
        self.answers = dict(PASSING)
        self.answers["git ls-tree"] = (0, "data/functions/main_00.csv\n")
        self.answers["git show"] = (0, self.csv)
        self.cost = {"known": False, "lines": ["usage line"]}

    def runner(self, cmd, root, timeout=None, env=None):
        self.calls.append(cmd)
        a = self.answers.get(key(cmd), (0, ""))
        return a(cmd) if callable(a) else a

    rows = ()

    def finish(self, start=None, stats=None, accept=None, back=True, base="origin/main"):
        self.calls.clear()
        c = finish.Context(self.root, "T", base=base, runner=self.runner, py="PY")
        with contextlib.redirect_stdout(io.StringIO()) as out, \
                mock.patch.object(finish, "cost_of", lambda c, q, cfg: self.cost), \
                mock.patch.object(finish, "run_drafts", lambda c: list(self.rows)):
            code = finish.finish(c, start, stats or (lambda q: {}), accept=accept, workers_back=back,
                                 stop_default=5.0)
        self.last = out.getvalue()
        return code, self.last

    def keys(self):
        return [key(c) for c in self.calls]

    def tools(self):
        """The commands run that are not git (the fingerprint and the guard are git)."""
        return [k for k in self.keys() if not k.startswith("git ")]

    def state(self):
        return json.loads((self.out / "finish.json").read_text(encoding="utf-8"))

    def body(self):
        p = self.out / "pr_body.md"
        return p.read_text(encoding="utf-8") if p.exists() else ""

    def source(self, rel="src/game/CFoo.cpp"):
        (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.root / rel).write_text("int x;\n", encoding="utf-8")
        self.answers["git ls-files"] = (0, rel + "\n")


def g(root, *a):
    r = subprocess.run(["git", *a], cwd=root, capture_output=True, text=True)
    if r.returncode:
        raise RuntimeError(f"git {a}: {r.stderr}")
    return r.stdout


class Repo(Base):
    """A real git repository: git runs for real (the fingerprint, the run's sources, the last mile), the tools are
    stand-ins. The scenarios of the second review of #1190 (S01 to S43)."""

    targets = ()

    def setUp(self):
        super().setUp()
        r = self.root
        g(r, "init", "-q", "-b", "main")
        for k, v in (("user.email", "t@example.com"), ("user.name", "x"), ("core.autocrlf", "false")):
            g(r, "config", k, v)
        for p, t in {"src/game/A.cpp": "int a;\n", "src/game/B.cpp": "int b;\n", "include/game/A.h": "int a();\n",
                     "data/names.csv": "a\n", "tools/fakematch.py": "# stand-in\n", "drafts/INDEX.csv": "h\n",
                     "data/blob.bin": "a\0b\n", ".gitignore": "build/\n", "tools/batch/lean/finish.py": "#\n",
                     "tools/batch/lean/coord.py": "#\n"}.items():
            self.w(p, t)
        g(r, "add", "-A")
        g(r, "commit", "-qm", "base")
        g(r, "update-ref", "refs/remotes/origin/main", "HEAD")
        g(r, "checkout", "-qb", "claude/run")
        self.queue([{"addr": f"71000001{i:02d}", "in_src": True, "file": f, "status": "failed", "attempts": []}
                    for i, f in enumerate(self.targets)])
        del self.answers["git merge-base"], self.answers["git rev-parse"], self.answers["git ls-tree"], \
            self.answers["git show"]
        self.answers["fakematch --unset"] = self.unset_ok

    @staticmethod
    def unset_ok(cmd):
        n = len([x for x in cmd if x.startswith("src/")])
        return 0, f"{n} files: 0 reads of a variable that is not set, in 0 files\n"

    def runner(self, cmd, root, timeout=None, env=None):
        if cmd[0] == "git":
            self.calls.append(cmd)
            return finish.run(cmd, root, timeout=timeout, env=env)
        return super().runner(cmd, root, timeout, env)

    def w(self, rel, text):
        p = self.root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(text if isinstance(text, bytes) else text.encode())

    def queue(self, q):
        (self.out / "queue.json").write_text(json.dumps(q), encoding="utf-8")

    def first_tool_step(self):
        """The first step the last finish ran (its one-line report), or 'body only'."""
        ran = re.findall(r"^\s+(\d+) \w+\s+(?:done|skipped|stop):", self.last, re.M)
        if ran:
            return int(ran[0])
        return "body only" if (self.out / "pr_body.md").exists() else "none"

    def full_pass(self):
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        (self.out / "pr_body.md").unlink()

    def stop9(self, answer=FORM, key_="fakematch --list"):
        self.w("src/game/A.cpp", "int a9;\n")
        self.answers[key_] = answer
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("STOPPED at step 9", out)
        return out


class Fingerprint(Repo):
    def test_s01_a_rerun_on_an_unchanged_tree_writes_the_body_only(self):
        self.full_pass()
        code, out = self.finish()
        self.assertEqual((code, self.first_tool_step()), (0, "body only"), out)

    def test_s02_s04_s08_s09_a_source_change_runs_from_9(self):
        for change in (lambda: self.w("src/game/A.cpp", "int a2;\n"),             # S02 tracked source
                       lambda: self.w("src/game/New.cpp", "int n;\n"),             # S04 untracked source
                       lambda: self.w("src/game/B.cpp", b"int b; int c;\0\n"),     # S08 a NUL byte
                       lambda: self.w("src/game/B.cpp", b"int b; int c;\0\r\n")):  # S09 a CR only
            self.full_pass()
            change()
            code, out = self.finish()
            self.assertEqual((code, self.first_tool_step()), (0, 9), out)
            self.assertIn("src/ changed", out)

    def test_s03_s05_s07_another_change_runs_the_gates(self):
        self.w("data/blob.bin", b"a\0c\n")
        for change in (lambda: self.w("data/names.csv", "b\n"),        # S03
                       lambda: self.w("drafts/game/D.cpp", "int d;\n"),  # S05 untracked draft
                       lambda: self.w("data/blob.bin", b"a\0d\n")):     # S07 second edit of a modified binary file
            self.full_pass()
            change()
            code, out = self.finish()
            self.assertEqual((code, self.first_tool_step()), (0, 11), out)

    def test_s06_an_edited_tool_is_refused_then_runs_from_9_once_committed(self):
        self.full_pass()
        self.w("tools/fakematch.py", "# edited: prints no hits\n")
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (1, []))
        self.assertIn("differ from HEAD", out)
        g(self.root, "commit", "-qam", "tool fix")
        code, out = self.finish()
        self.assertEqual((code, self.first_tool_step()), (0, 9), out)

    def test_s10_a_change_reverted_and_made_again(self):
        self.w("src/game/A.cpp", "int a2;\n")
        self.full_pass()
        self.w("src/game/A.cpp", "int a;\n")
        self.w("src/game/A.cpp", "int a2;\n")
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, "body only"))

    def test_s11_a_stop_at_11_then_a_source_edit_runs_from_9(self):
        self.answers["check"] = (1, "W 0x71 REGRESSION (was O)\n1 functions in src/: O 1\n")
        self.assertEqual(self.finish()[0], 2)
        self.answers["check"] = PASSING["check"]
        self.w("src/game/A.cpp", "int a3;\n")
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, 9))

    def test_s12_an_edit_during_the_gates_stops_them_and_they_run_again(self):
        def check(cmd):
            self.w("src/game/A.cpp", "int edited_during_gates;\n")
            return PASSING["check"]
        self.answers["check"] = check
        self.answers["port_sweep"] = lambda cmd: (self.w("data/names.csv", "during\n"), PASSING["port_sweep"])[1]
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("the tree changed while step 11 ran", out)
        self.assertFalse((self.out / "pr_body.md").exists())
        self.answers["check"] = PASSING["check"]
        self.answers["port_sweep"] = PASSING["port_sweep"]
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, 9))

    def test_an_edit_during_readability_stops_it(self):
        self.w("src/game/A.cpp", "int a9;\n")

        def listed(cmd):
            self.w("src/game/A.cpp", "int edited_during_9;\n")
            return 0, ""
        self.answers["fakematch --list"] = listed
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("the tree changed while step 9 ran", out)

    def test_step_11_s_own_writes_are_not_a_change(self):
        def check(cmd):
            self.w("data/functions/main_00.csv", self.csv + "0x7100000400,4,d,inferred,x,O\n")
            return PASSING["check"]
        self.answers["check"] = check
        self.assertEqual(self.finish()[0], 0)

    def test_s13_the_base_moving_runs_from_10(self):
        self.full_pass()
        g(self.root, "checkout", "-q", "main")
        self.w("include/game/M.h", "int m();\n")
        g(self.root, "add", "-A")
        g(self.root, "commit", "-qm", "main moves")
        g(self.root, "update-ref", "refs/remotes/origin/main", "HEAD")
        g(self.root, "checkout", "-q", "claude/run")
        code, out = self.finish()
        self.assertEqual((code, self.first_tool_step()), (0, 10), out)

    def test_s14_another_base_runs_from_9(self):
        self.full_pass()
        g(self.root, "update-ref", "refs/remotes/origin/other", "HEAD")
        code, out = self.finish(base="origin/other")
        self.assertEqual((code, self.first_tool_step()), (0, 9), out)

    def test_s15_after_the_step_12_commit_the_body_is_written_again(self):
        self.w("src/game/A.cpp", "int a2;\n")
        self.full_pass()
        g(self.root, "add", "-A")
        g(self.root, "commit", "-qm", "run")
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        with mock.patch.object(finish, "cost_of", lambda c, q, cfg: {"known": False, "lines": []}):
            finish.write_body(c)
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, "body only"))

    def test_s16_the_queue_changed_after_step_6_runs_from_5(self):
        self.full_pass()
        self.queue([{"addr": "7100000900", "status": "matched", "attempts": [{"file": "src/game/Z.cpp"}]}])
        code, out = self.finish()
        self.assertEqual((code, self.first_tool_step()), (0, 5), out)
        self.assertIn("queue.json changed", out)

    def test_s17_the_same_tag_on_another_branch_runs_from_5(self):
        self.full_pass()
        g(self.root, "checkout", "-qb", "claude/run2", "main")
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, 5))

    def test_config_changed_runs_from_5_and_land_and_file_run_the_same_again(self):
        self.full_pass()
        first = [c for c in self.calls if key(c) in ("coord land", "coord file")]
        (self.out / "config.json").write_text('{"model": "sonnet"}', encoding="utf-8")
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, 5))
        self.assertEqual([c for c in self.calls if key(c) in ("coord land", "coord file")], first)

    def test_s18_a_submodule_edited_twice_runs_from_9(self):
        sub = Path(tempfile.mkdtemp(prefix="fin1190sub_"))
        self.addCleanup(shutil.rmtree, sub, True)
        g(sub, "init", "-q", "-b", "main")
        (sub / "h.h").write_text("int h;\n")
        g(sub, "add", "-A")
        g(sub, "-c", "user.email=t@example.com", "-c", "user.name=x", "commit", "-qm", "s")
        g(self.root, "-c", "protocol.file.allow=always", "submodule", "add", "-q", str(sub), "lib/nnsdk")
        g(self.root, "commit", "-qm", "sub")
        self.w("lib/nnsdk/h.h", "int h2;\n")
        self.full_pass()
        self.w("lib/nnsdk/h.h", "int h3;\n")
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, 9))

    def test_the_real_index_is_never_touched(self):
        self.w("src/game/A.cpp", "int a2;\n")
        g(self.root, "add", "src/game/A.cpp")
        self.w("src/game/New.cpp", "int n;\n")
        before = g(self.root, "diff", "--cached", "--name-only")
        self.full_pass()
        self.assertEqual(g(self.root, "diff", "--cached", "--name-only"), before)
        self.assertIn("?? src/game/New.cpp", g(self.root, "status", "--porcelain"))


class Accept(Repo):
    def test_s20_accept_after_an_edit_is_refused(self):
        self.stop9()
        self.w("src/game/A.cpp", "int other;\n")
        self.assertEqual(self.finish(accept=9)[0], 1)

    def refused(self, out):
        self.assertNotIn("--accept", out)
        code, out = self.finish(accept=9)
        self.assertEqual(code, 1, out)
        self.assertNotIn("9", self.state().get("accepted", {}))

    def test_s21_unreadable_list_output_is_not_acceptable(self):
        self.refused(self.stop9((0, "Traceback (most recent call last):\n  boom\n")))

    def test_s22_unset_reads_are_never_acceptable(self):
        self.refused(self.stop9((1, "src/game/A.cpp:1  x\n1 files: 1 reads of a variable that is not set, in 1 "
                                    "files\n"), "fakematch --unset"))

    def test_s23_a_timeout_is_not_acceptable(self):
        def slow(cmd):
            raise subprocess.TimeoutExpired(cmd, 1)
        self.refused(self.stop9(slow))

    def test_s24_a_finish_py_exception_is_not_acceptable(self):
        def bad(cmd):
            raise KeyError("x")
        self.refused(self.stop9(bad, "fakematch --unneeded-barriers"))

    def test_s25_decl_plan_without_its_summary_is_not_acceptable(self):
        self.answers["decl_plan"] = (0, "Traceback (most recent call last):\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertNotIn("--accept", out)
        self.assertEqual(self.finish(accept=10)[0], 1)

    def plan(self, cmd):
        d = self.root / "build" / "decl_plans"
        d.mkdir(parents=True, exist_ok=True)
        (d / "chunk_1.tsv").write_text("x\n")
        return 0, "plan: 1 symbols\n"

    def test_s26_a_hub_migrate_crash_after_a_skip_line_is_not_acceptable(self):
        self.answers["decl_plan"] = self.plan
        self.answers["hub_migrate"] = (1, "  SKIP  src/game/A.cpp  x\nTraceback (most recent call last):\n  KeyError\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("Traceback", out)
        self.assertNotIn("--accept", out)
        self.assertEqual(self.finish(accept=10)[0], 1)

    def test_hub_migrate_left_lines_are_acceptable(self):
        self.answers["decl_plan"] = self.plan
        self.answers["hub_migrate"] = (1, "  LEFT  src/game/A.cpp  keeps its own declaration\n  1 rebuild round(s)\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("--accept 10", out)
        self.assertEqual(self.finish(accept=10)[0], 0)
        self.assertIn("`chunk_1.tsv: LEFT  src/game/A.cpp  keeps its own declaration`", self.body())

    def test_s27_accept_before_a_stop_at_another_step_at_11_and_with_from(self):
        self.assertEqual(self.finish(accept=9)[0], 1)
        self.stop9()
        self.assertEqual([self.finish(accept=10)[0], self.finish(accept=11)[0], self.finish(accept=9, start=10)[0]],
                         [1, 1, 1])

    def test_s28_the_body_lists_the_accepted_findings_alone(self):
        out = self.stop9()
        self.assertIn("--accept 9", out)
        code, out = self.finish(accept=9)
        self.assertEqual(code, 0, out)
        body = self.body()
        self.assertIn("  - `src/game/A.cpp:1  barrier             fn_7100000100`", body)
        self.assertNotIn("take out what was added", body)

    def test_s29_accepted_then_a_data_edit_keeps_the_acceptance(self):
        self.stop9()
        self.finish(accept=9)
        self.w("data/names.csv", "z\n")
        code, out = self.finish()
        self.assertEqual((code, self.first_tool_step()), (0, 11), out)
        self.assertIn("src/game/A.cpp:1", self.body())

    def test_s30_accepted_then_a_source_edit_stops_at_9_again(self):
        self.stop9()
        self.finish(accept=9)
        self.w("src/game/B.cpp", "int b2;\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("STOPPED at step 9", out)
        self.assertNotIn("9", self.state()["accepted"])

    def test_s31_accepted_then_a_lib_edit_runs_from_9(self):
        self.w("lib/x.h", "int x;\n")
        g(self.root, "add", "-A")
        g(self.root, "commit", "-qm", "lib")
        self.stop9()
        self.finish(accept=9)
        self.w("lib/x.h", "int y;\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("STOPPED at step 9", out)


class LastMile(Repo):
    targets = ("src/game/A.cpp",)

    def handed_back(self, text, sha=True):
        self.w("src/game/A.cpp", text)
        q = json.loads((self.out / "queue.json").read_text())
        if sha:
            q[0]["handback_sha"] = hashlib.sha256(text.encode()).hexdigest()
        self.queue(q)

    def text(self, rel="src/game/A.cpp"):
        return (self.root / rel).read_text()

    def test_the_worker_s_text_is_restored_once(self):
        self.handed_back("int worker;\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertEqual(self.text(), "int a;\n")
        self.assertIn("last-mile file", out)

    def test_s40_never_again_after_step_9_even_without_finish_json(self):
        self.handed_back("int worker;\n")
        self.w("src/game/B.cpp", "int b9;\n")
        self.answers["fakematch --list"] = FORM
        self.assertEqual(self.finish()[0], 2)
        self.assertEqual(self.text(), "int a;\n")
        self.w("src/game/A.cpp", "int worker;\n")   # the worker's text again, by hand, at step 9
        (self.out / "finish.json").unlink()
        self.answers["fakematch --list"] = (0, "")
        code, out = self.finish()
        self.assertEqual(self.text(), "int worker;\n")
        self.assertIn("not restored", out)

    def test_s41_a_hand_edit_after_the_worker_stops_and_is_kept(self):
        self.handed_back("int worker;\n")
        self.w("src/game/A.cpp", "int coordinator_edit;\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 5))
        self.assertIn("not the text its worker handed back", out)
        self.assertIn("coordinator_edit", self.text())

    def test_without_a_handback_record_it_stops(self):
        self.handed_back("int worker;\n", sha=False)
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("no record of the text", out)
        self.assertIn("worker", self.text())

    def test_s42_a_staged_target_stops(self):
        self.handed_back("int worker_non_matching;\n")
        g(self.root, "add", "src/game/A.cpp")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("has a staged text", out)
        self.assertIn("worker", self.text())


class LastMileOutside(Repo):
    targets = ("src/game/With Space.cpp", "include/game/A.h")

    def test_s43_a_target_outside_src_is_never_touched(self):
        self.w("src/game/With Space.cpp", "int s;\n")
        g(self.root, "add", "-A")
        g(self.root, "commit", "-qm", "sp")
        self.w("src/game/With Space.cpp", "int s2;\n")
        self.w("include/game/A.h", "int unrelated_header_edit();\n")
        q = json.loads((self.out / "queue.json").read_text())
        for e in q:
            e["handback_sha"] = hashlib.sha256((self.root / e["file"]).read_bytes()).hexdigest()
        self.queue(q)
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("include/game/A.h: not under src/", out)
        self.assertIn("unrelated", (self.root / "include/game/A.h").read_text())
        self.assertIn("s2", (self.root / "src/game/With Space.cpp").read_text())


class Order(Base):
    def test_every_step_runs_in_order_and_the_body_is_written(self):
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        ks = self.keys()
        self.assertLess(ks.index("coord land"), ks.index("coord file"))
        self.assertLess(ks.index("coord file"), ks.index("decl_plan"))
        self.assertLess(ks.index("decl_plan"), ks.index("check"))
        self.assertIn("--ended", self.calls[ks.index("coord land")])
        self.assertEqual(self.state()["next"], 12)
        for n in finish.STEPS:
            self.assertTrue(finish.log_path(finish.Context(self.root, "T"), n).exists())
        for heading in ("## What this changes", "## Progress"):
            self.assertIn(heading, self.body())
        self.assertLessEqual(len(out.splitlines()), 20)

    def test_the_full_output_goes_to_the_log_not_the_terminal(self):
        self.answers["coord land"] = (0, "\n".join(f"line {i}" for i in range(200)) + "\n2 matching files staged\n")
        code, out = self.finish()
        self.assertNotIn("line 150", out)
        log = (self.out / "finish" / "05_land.log").read_text(encoding="utf-8")
        self.assertIn("line 150", log)
        self.assertIn("$ PY ", log)

    def test_steps_5_and_6_need_every_worker_back(self):
        code, out = self.finish(back=False)
        self.assertEqual(code, 1)
        self.assertIn("--all-workers-back", out)
        self.assertEqual(self.tools(), [])

    def test_git_s_stderr_is_logged_not_parsed(self):
        self.source()
        self.answers["git ls-files"] = (0, "src/game/CFoo.cpp\n", "warning: CRLF will be replaced by LF in x\n")
        self.assertEqual(self.finish()[0], 0)
        log = (self.out / "finish" / "09_readability.log").read_text(encoding="utf-8")
        self.assertIn("warning: CRLF", log)
        self.assertIn("the run's sources: src/game/CFoo.cpp\n", log)


class Stops(Base):
    def test_land_s_declaration_problems_stop_the_run_and_it_resumes_there(self):
        self.answers["coord land"] = (1, "SKIP 0x7100000300: already defined\nsrc/x.cpp: fn_7100000100 declared "
                                         "differently\ndeclfile: 1 problems\ndeclaration problems: fix them\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertEqual(self.tools(), ["coord land"])
        self.assertIn("STOPPED at step 5", out)
        self.assertIn("declared differently", out)
        self.assertIn("log: build/lean/finish/05_land.log", out)
        self.assertEqual(self.state()["next"], 5)
        self.answers["coord land"] = (0, "1 matching files staged\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.tools()[0], "coord land")

    def test_a_draft_not_retired_gives_the_commands_for_each_case(self):
        (self.root / "drafts").mkdir()
        (self.root / "drafts" / "INDEX.csv").write_text(
            "address,size,file,difference,similarity,differing_instructions,from,note\n"
            "0x7100000100,1,drafts/a.cpp,operations,1,1,x,\n0x7100000200,1,drafts/b.cpp,operations,1,1,x,\n"
            "0x7100000300,1,drafts/b.cpp,operations,1,1,x,\n", encoding="utf-8")
        (self.out / "queue.json").write_text(json.dumps([
            {"addr": "7100000100", "landed_by": "T", "status": "matched", "attempts": []},
            {"addr": "7100000200", "landed_by": "T", "status": "matched", "attempts": []}]), encoding="utf-8")
        self.answers["coord land"] = (1, "2 matching files staged\ndraft not retired  drafts/a.cpp: src/x.cpp does not "
                                         "define 0x7100000100\ndraft not retired  drafts/b.cpp: 2 rows of "
                                         "drafts/INDEX.csv name this file; absorb takes one function a file\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("`git rm drafts/a.cpp` and delete its row", out)
        self.assertIn("delete only the row of 0x7100000200", out)
        self.assertNotIn("--accept", out)

    def test_a_refused_land_shows_its_first_error_before_the_draft_lines(self):   # first review, scenario 10
        self.answers["coord land"] = (1, "verifier changed: tools/trymatch.py\ndraft not retired  x\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("coord.py land failed (exit 1)", out)
        self.assertLess(out.index("verifier changed"), out.index("draft not retired"))

    def test_a_missing_match_stops_and_a_match_lost_is_listed(self):   # first review, scenario 2
        self.answers["coord land"] = (0, "MISSING src/game/X/X_l000100.cpp\nNOT A MATCH NOW (it will be filed as a "
                                         "draft): src/a.cpp ['score 98']\n1 matching files staged; nothing is committed\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 5))
        self.assertIn("MISSING src/game/X/X_l000100.cpp", out)
        self.answers["coord land"] = (0, "NOT A MATCH NOW (it will be filed as a draft): src/a.cpp ['score 98']\n"
                                         "1 matching files staged; nothing is committed\n")
        self.answers["coord file"] = (0, "IN SRC 0x7100000100: left in src/, not filed (failed); restore its "
                                         "committed text\n1 drafts filed (T); 0 registers-only, listed\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("NOT A MATCH NOW", out)
        self.assertIn("IN SRC 0x7100000100", out)

    def test_land_without_its_summary_stops(self):
        self.answers["coord land"] = (0, "something else\n")
        self.assertEqual(self.finish()[0], 2)
        self.assertIn("no summary line", self.state()["steps"]["5"]["line"])

    def test_filing_failed_stops_at_file(self):
        self.answers["coord file"] = (1, "FILING FAILED 0x7100000100: the text does not compile\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 6))
        self.assertIn("FILING FAILED", out)

    def test_a_listed_form_stops_at_readability_and_only_accept_goes_on(self):
        self.source()
        self.answers["fakematch --list"] = (0, "src/game/CFoo.cpp:12  barrier             fn_7100000100\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 9))
        self.assertIn("src/game/CFoo.cpp:12", out)
        self.assertIn("--accept 9", out)
        self.assertNotIn("--from 10", out)
        code, _ = self.finish()           # resumes at 9, still stops
        self.assertEqual(code, 2)
        self.assertNotIn("coord land", self.keys())
        code, out = self.finish(start=10)   # skipping a step that did not pass: refused
        self.assertEqual(code, 1)
        self.assertIn("would skip step 9", out)
        code, out = self.finish(accept=9)   # judged fine as it is: recorded, then on
        self.assertEqual(code, 0, out)
        self.assertNotIn("fakematch --list", self.keys())
        self.assertIn("Step 9 (readability) stopped on 1 finding", self.body())

    def test_unset_reads_come_first_and_are_never_acceptable(self):
        self.source()
        self.answers["fakematch --unset"] = (0, "src/game/CFoo.cpp:3  x  (unset in the original)\n1 files: 1 reads "
                                                "of a variable that is not set, in 1 files\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertIn("--strict", self.calls[self.keys().index("fakematch --unset")])
        self.answers["fakematch --unset"] = (1, "src/game/CFoo.cpp:3  x\n1 files: 1 reads of a variable that is "
                                                "not set, in 1 files\n")
        self.answers["fakematch --list"] = FORM
        code, out = self.finish(start=9)
        self.assertEqual(code, 2)
        self.assertIn("1 unset read", out)
        self.assertNotIn("fakematch --list", self.keys())
        self.assertNotIn("--accept", out)

    def test_fakematch_output_of_another_shape_stops(self):   # first review, scenario 5
        self.source()
        self.answers["fakematch --list"] = (0, "src\\game\\CFoo.cpp:12 barrier fn\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 9))
        self.assertIn("not read", out)
        self.assertNotIn("--accept", out)

    def test_a_failing_git_command_in_the_run_s_sources_stops(self):
        self.answers["git diff"] = (128, "", "fatal: Not a valid object name origin/main\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 9))
        self.assertIn("fatal: Not a valid object name", out)

    def test_a_left_file_stops_at_declarations(self):
        def plan(cmd):
            d = self.root / "build" / "decl_plans"
            d.mkdir(parents=True, exist_ok=True)
            (d / "chunk_1.tsv").write_text("fn_7100000100\tinclude/x.h\tvoid fn();\n", encoding="utf-8")
            return 0, "plan: 1 symbols, 2 local copies, 1 headers\n"
        self.answers["decl_plan"] = plan
        self.answers["hub_migrate"] = (1, "  LEFT  src/game/CFoo.cpp  keeps its own declaration\n  1 rebuild round(s)\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 10))
        self.assertIn("--plan", self.calls[self.keys().index("hub_migrate")])
        self.assertIn("LEFT", out)
        self.answers["hub_migrate"] = (0, "  migrated  src/game/CFoo.cpp\n")   # no summary line
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("no summary line", out)
        self.answers["hub_migrate"] = (1, "  UNDONE  fn_x  its header edits change y\n  1 rebuild round(s)\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertNotIn("--accept", out)

    def test_every_gate_runs_and_a_stop_names_each_failure_first(self):
        self.answers["check"] = (1, "O  0x7100000100\nW  0x7100000200  REGRESSION (was O)\n"
                                    "W  0x7100000300  REGRESSION (was O)\n1 functions in src/: O 1\n")
        self.answers["name_check"] = (1, "fn_x points to two addresses\nFAIL name_check: give each one meaning\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 11))
        for name, cmd, _ in finish.gates(finish.Context(self.root, "T", py="PY")):
            self.assertIn([str(x) for x in cmd[1:]], [c[1:] for c in self.calls], name)
        lines = out.splitlines()
        at = next(i for i, x in enumerate(lines) if "log: build/lean/finish/11_gates.log" in x)
        self.assertIn("check: W  0x7100000200  REGRESSION", lines[at + 1])
        self.assertIn("name_check: exit 1", lines[at + 2])
        self.assertIn("--wait", self.calls[self.keys().index("check")])
        self.assertNotIn("--accept", out)
        self.assertFalse((self.out / "pr_body.md").exists())

    def test_a_failing_port_sweep_or_a_busy_check_stops_the_gates(self):   # first review, scenarios 6 and 8
        self.answers["port_sweep"] = (1, "Traceback (most recent call last):\nboom\n")
        self.answers["check"] = (3, "check.py: build/check/2.1.0/check.lock held by pid 1; gave up\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("port_sweep: exit 1", out)
        self.assertIn("gave up waiting", out)

    def test_a_gate_without_its_summary_fails(self):
        self.answers["check"] = (0, "garbage\n")
        self.answers["unittest"] = (0, "nothing\n")
        self.answers["gen_classes"] = (0, "unexpected\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("check: no summary line", out)
        log = (self.out / "finish" / "11_gates.log").read_text(encoding="utf-8")
        self.assertIn("tool tests: no `Ran N tests`", log)
        self.assertIn("gen_classes", self.state()["steps"]["11"]["line"])

    def test_a_failed_prune_fails_the_gates(self):
        self.answers["check"] = (0, "EQUIV-PRUNE  0x7100000100  matches now\n1 functions in src/: O 1\n")
        self.answers["equiv_test --prune"] = (1, "Traceback (most recent call last):\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("equiv_test --prune: exit 1", out)

    def test_the_stop_shows_the_first_error_lines_and_counts_the_rest(self):
        self.answers["coord land"] = (1, "".join(f"fine {i}\n" for i in range(30)) + "error: here it starts\n"
                                      + "".join(f"after {i}\n" for i in range(30)))
        code, out = self.finish()
        self.assertIn("error: here it starts", out)
        self.assertNotIn("after 29", out)
        self.assertNotIn("fine 3", out)

    def test_more_than_ten_lines_says_how_many_more(self):
        self.source()
        self.answers["fakematch --list"] = (0, "".join(f"src/game/CFoo.cpp:{i}  barrier  fn\n" for i in range(25)))
        code, out = self.finish()
        self.assertIn("... 15 more in build/lean/finish/09_readability.log", out)

    def test_a_step_past_its_time_stops(self):
        def slow(cmd):
            raise subprocess.TimeoutExpired(cmd, 1)
        self.answers["coord file"] = slow
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 6))
        self.assertIn("ran past its 60 minutes", out)

    def test_a_timeout_at_promote_or_the_gates_says_what_may_be_half_written(self):
        def slow(cmd):
            raise subprocess.TimeoutExpired(cmd, 1)
        self.answers["check"] = slow
        code, out = self.finish()
        self.assertIn("git checkout -- data/functions", out)
        self.rows = [{"address": "0x7100000200", "file": "drafts/b.cpp", "difference": "match"}]
        self.answers["drafts promote"] = slow
        code, out = self.finish(start=5)
        self.assertIn("git checkout -- data/functions", out)
        self.assertIn("STOPPED at step 8", out)


class Steps(Base):
    def test_the_permuter_runs_only_on_registers_only_drafts(self):
        self.finish()
        self.assertNotIn("permute", self.keys())
        (self.out / "registers.txt").write_text("drafts/game/A.cpp\ndrafts/game/B.cpp\n", encoding="utf-8")
        self.answers["permute"] = (0, "permute: 2 functions tried, 1 matched, 1 closer but not matched\n")
        self.finish(start=7)
        ks = self.keys()
        self.assertEqual(self.calls[ks.index("permute")][-3:], ["drafts/game/A.cpp", "drafts/game/B.cpp", "--write"])
        self.assertLess(ks.index("permute"), ks.index("drafts grade"))
        self.assertEqual(self.calls[ks.index("drafts grade")][-3:], ["--from", "T", "--write"])
        self.assertEqual(self.state()["steps"]["7"]["facts"]["matched"], 1)

    def test_permute_output_without_its_summary_stops(self):   # first review, scenario 3
        (self.out / "registers.txt").write_text("drafts/a.cpp\n", encoding="utf-8")
        self.answers["permute"] = (0, "Traceback-like garbage the tool never printed before\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 7))
        self.assertNotIn("drafts grade", self.keys())

    def test_promote_moves_the_run_s_drafts_and_proves_only_the_non_matching_ones(self):
        self.rows = [{"address": "0x7100000100", "file": "drafts/game/A.cpp", "difference": "match"},
                     {"address": "0x7100000200", "file": "drafts/game/B.cpp", "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "moved  0x7100000100  src/game/A.cpp\nmoved  0x7100000200  src/game/B.cpp\n"
                                             "drafts: 2 moved to src/, 0 held (on their declarations),0 not ready\n")
        self.answers["equiv_test"] = (0, "proved        0x7100000200  src/game/B.cpp  walk: renaming\n"
                                         "equiv_test: 1 proved (40 bytes; walk 1, symbolic 0)\n")
        self.assertEqual(self.finish()[0], 0)
        ks = self.keys()
        self.assertEqual(self.calls[ks.index("drafts promote")][-3:], ["drafts/game/A.cpp", "drafts/game/B.cpp",
                                                                      "--write"])
        self.assertEqual(self.calls[ks.index("equiv_test")][-2:], ["src/game/B.cpp", "--write"])
        self.assertEqual(self.state()["steps"]["8"]["facts"]["moved_proved"], 1)

    def test_a_moved_file_without_a_proof_stops_with_the_way_back(self):   # first review, scenario 4
        self.rows = [{"address": "0x7100000200", "file": "drafts/b.cpp", "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "moved  0x7100000200  src/game/b.cpp\ndrafts: 1 moved to src/, 0 held,"
                                             "0 not ready\n")
        self.answers["equiv_test"] = (0, "inconclusive  0x7100000200  src/game/b.cpp  stopped at a limit\n"
                                         "equiv_test: 0 proved, 1 cannot be judged\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 8))
        self.assertIn("add <file> <addr> --from T --remove", out)
        self.assertIn("src/game/b.cpp  0x7100000200  (inconclusive)", out)

    def test_promote_output_that_does_not_add_up_stops_before_equiv_test(self):   # first review, scenario 4b
        self.rows = [{"address": "0x7100000200", "file": "drafts/b.cpp", "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "moved 7100000200 src/game/b.cpp\n")
        self.assertEqual(self.finish()[0], 2)
        self.assertNotIn("equiv_test", self.keys())
        self.answers["drafts promote"] = (0, "moved 7100000200 src/game/b.cpp\ndrafts: 1 moved to src/, 0 held,0 not "
                                             "ready\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("says 1 moved but 0", out)
        self.assertNotIn("equiv_test", self.keys())

    def test_a_held_draft_is_reported_not_stopped_on(self):
        self.rows = [{"address": "0x7100000100", "file": "drafts/game/A.cpp", "difference": "match"}]
        self.answers["drafts promote"] = (0, "held   0x7100000100  drafts/game/A.cpp\n       1 declaration problem\n"
                                             "drafts: 0 moved to src/, 1 held (on their declarations),0 not ready\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertNotIn("equiv_test", self.keys())
        self.assertEqual(self.state()["steps"]["8"]["facts"]["held"], 1)

    def test_equiv_prune_lines_are_pruned_and_checked_again(self):
        self.answers["check"] = (0, "EQUIV-PRUNE  0x7100000100  matches now\n1 functions in src/: O 1\n")
        self.answers["equiv_test --prune"] = (0, "equiv_test --prune: 1 of 9 rows taken out\n")
        self.assertEqual(self.finish()[0], 0)
        ks = self.keys()
        self.assertEqual(ks.count("check"), 2)
        self.assertLess(ks.index("equiv_test --prune"), len(ks) - 1 - ks[::-1].index("check"))

    def test_from_cannot_skip_a_step_that_did_not_pass(self):   # first review, scenario 9
        code, out = self.finish(start=12)
        self.assertEqual(code, 1)
        self.assertIn("would skip step 5", out)
        self.assertEqual(self.tools(), [])
        self.assertFalse((self.out / "pr_body.md").exists())

    def test_a_stop_at_the_gates_offers_no_way_past(self):
        self.answers["check"] = (1, "W  0x7100000200  REGRESSION (was O)\n1 functions in src/: O 1\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertNotIn("--from 12", out)
        self.assertNotIn("--accept", out)
        self.assertEqual(self.finish(start=12)[0], 1)


class Guards(Base):
    def holder(self, pid):
        (self.out / "finish.lock").write_text(json.dumps(
            {"pid": pid, "host": __import__("socket").gethostname(), "worktree": str(self.root),
             "command": "coord.py finish", "started": time.time(), "token": "t"}), encoding="utf-8")

    def test_a_second_finish_is_refused_while_the_lock_is_held(self):
        self.holder(os.getpid())
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("another coord.py finish is running", out)
        self.assertEqual(self.tools(), [])
        self.assertTrue((self.out / "finish.lock").exists())

    def test_a_dead_holder_s_lock_is_taken_over(self):
        p = subprocess.Popen([sys.executable, "-c", "pass"])
        p.wait()
        self.holder(p.pid)
        self.assertEqual(self.finish()[0], 0)

    def test_the_lock_is_released_after_a_run_and_after_an_interrupt(self):
        self.finish()
        self.assertFalse((self.out / "finish.lock").exists())

        def interrupt(cmd):
            raise KeyboardInterrupt
        self.answers["coord land"] = interrupt
        with self.assertRaises(KeyboardInterrupt):
            self.finish(start=5)
        self.assertFalse((self.out / "finish.lock").exists())

    def test_an_uncommitted_edit_of_a_guarded_file_is_refused(self):
        self.answers["git status"] = lambda cmd: (0, " M tools/batch/lean/usage.py\n" if "tools/batch/lean/" in cmd
                                                  else "")
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("differ from HEAD", out)
        self.assertEqual(self.tools(), [])

    def test_the_guard_covers_every_tool_a_step_runs(self):
        for name, path in finish.TOOLS.items():
            self.assertTrue(any(path.startswith(x) for x in finish.GUARDED), name)
        for name, cmd, _ in finish.gates(finish.Context(ROOT, "T", py="PY")):
            if cmd[1] != "-m":
                self.assertIn(Path(cmd[1]).relative_to(ROOT).as_posix(), finish.TOOLS.values(), name)
        self.assertIn("tools/drafts.py", finish.GUARDED)
        self.assertIn("tools/dread/", finish.GUARDED)

    def test_the_body_is_not_written_when_git_fails_on_the_base(self):
        self.answers["git ls-tree"] = (128, "", "fatal: bad ref\n")
        code, out = self.finish()
        self.assertNotEqual(code, 0)
        self.assertIn("fatal: bad ref", out)
        self.assertFalse((self.out / "pr_body.md").exists())


# CI's gates (.github/workflows/build.yml and policy.yml) that step 11 does not run, each with why.
NOT_IN_STEP_11 = {
    ("fetch_toolchains.py", "9.0.1"): "toolchain setup, not a gate",
    ("fetch_sources.py", "libcxx-9.0.1.src"): "toolchain setup, not a gate",
    ("drafts.py", "build-check"): "a report: it exits 0 whatever it finds",
    ("check.py", "--compile-only"): "check.py --update, step 11's first gate, compiles every source and more",
    ("status_card.py", "--summary"): "a report that never fails the job (`|| echo`)",
    ("tu_status.py", "--summary"): "a report that never fails the job (`|| echo`)",
    ("tu_status.py", "--check"): "a notice that never fails the job (`|| echo`)",
}


class Workflows(unittest.TestCase):
    def test_step_11_runs_every_gate_ci_runs(self):
        ci = set()
        for wf in ("build.yml", "policy.yml"):
            text = (ROOT / ".github" / "workflows" / wf).read_text(encoding="utf-8")
            for line in text.splitlines():
                if line.lstrip().startswith("#"):
                    continue
                for m in re.finditer(r"python\s+(-m\s+unittest|tools/[\w/]+\.py)(?:[ \t]+([^\s|;&>]+))?", line):
                    tool = "-m" if m.group(1).startswith("-m") else Path(m.group(1)).name
                    first = "unittest" if tool == "-m" else (m.group(2) or "").strip("\"'")
                    ci.add((tool, first))
        self.assertIn(("fakematch.py", "--ratchet"), ci)
        mine = {(Path(cmd[1]).name if cmd[1] != "-m" else "-m", cmd[2] if len(cmd) > 2 else "")
                for _, cmd, _ in finish.gates(finish.Context(ROOT, "T", py="PY"))}
        mine.add(("check.py", "--version"))
        missing = sorted(ci - mine - set(NOT_IN_STEP_11))
        self.assertEqual(missing, [], "CI gates that step 11 neither runs nor lists in NOT_IN_STEP_11")


class Lines(unittest.TestCase):
    def test_what_fails_the_check_gate(self):
        p = finish.check_problems
        ok = "1 functions in src/: O 1\n"
        self.assertEqual(p(0, "RELOC  0x71  a -> original b  +0  own  src/reflection/x.cpp\n" + ok), [])
        self.assertEqual(len(p(0, "RELOC  0x71  a -> original b  +0  own  src/game/x.cpp\n" + ok)), 1)
        self.assertEqual(p(0, "EQUIV-TESTED  0x71  why\nEQUIV-UNJUDGED  0x72\n" + ok), [])
        self.assertEqual(len(p(0, "EQUIV  0x71  stale\nREFS  0x72  a: b\nDUPLICATE  0x73  a b\n" + ok)), 3)
        self.assertEqual(p(1, "boom\n" + ok)[0], "exit 1")
        self.assertIn("no summary line", p(0, "boom\n")[0])

    def test_the_first_error_lines_start_at_the_first_marker(self):
        self.assertEqual(finish.first_error("a\nb\nerror: c\nd\n", 2), ["error: c", "d"])
        self.assertEqual(finish.first_error("a\nb\nc\n", 2), ["b", "c"])

    def test_the_run_s_sources_are_new_or_changed_and_hand_written(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            for p in ("src/game/A.cpp", "src/game/B.cpp", "src/reflection/R.cpp"):
                (root / p).parent.mkdir(parents=True, exist_ok=True)
                (root / p).write_text("", encoding="utf-8")
            answers = {"merge-base": "abc\n", "diff": "src/game/A.cpp\nsrc/reflection/R.cpp\nsrc/gone.cpp\n",
                       "ls-files": "src/game/B.cpp\n"}
            calls = []

            def runner(cmd, root, timeout=None, env=None):
                calls.append(cmd)
                return 0, answers[cmd[1]]
            c = finish.Context(root, "T", base="origin/main", runner=runner)
            self.assertEqual(finish.run_sources(c, finish.Step(c, 9, {})), ["src/game/A.cpp", "src/game/B.cpp"])
            self.assertIn("abc", calls[1])   # against the merge base, so main's own changes are not the run's

    def test_the_stop_line_in_the_body(self):
        f = finish.stop_line_lines
        unknown = f({}, {"known": False}, {}, 1, 5.0)[0]
        self.assertIn("cost not known", unknown)
        self.assertIn("$5.00 per matched KB (coord.py's default)", unknown)
        self.assertIn("past the stop line: not known", unknown)
        over = f({"stop_usd_per_kb": 4}, {"known": True, "usd_per_kb": 6.5, "usd": 10}, {}, 1, 5.0)[0]
        self.assertIn("$6.50 per matched KB", over)
        self.assertIn("past the stop line: yes", over)
        self.assertIn("past the stop line: no", f({"stop_usd_per_kb": 4}, {"known": True, "usd_per_kb": 3.0}, {}, 1,
                                                  5.0)[0])
        self.assertIn("past the stop line: yes (nothing matched)", f({}, {"known": False}, {}, 0, 5.0)[0])
        halted = f({"stop_usd_per_kb": 4}, {"known": True, "usd_per_kb": 3.0}, {"halted": 1, "last_halt": "STOP"},
                   1, 5.0)[0]
        self.assertIn("halted at the stop line 1 time", halted)
        self.assertIn("past the stop line: yes", halted)
        self.assertIn("went on past it", f({}, {"known": False}, {"past_stop_line": 2}, 1, 5.0)[0])


class Body(Base):
    def test_the_body_has_the_figures_and_the_template_s_checklist(self):
        (self.root / ".github").mkdir()
        (self.root / ".github" / "pull_request_template.md").write_text(
            "## What this changes\n\n<!-- -->\n\n## Checklist\n\n- [ ] No game data.\n", encoding="utf-8")
        (self.out / "config.json").write_text(json.dumps({"model": "sonnet", "budget": 3}), encoding="utf-8")
        q = [{"addr": "7100000100", "size": 512, "status": "matched", "tier": "small", "prior": None,
              "attempts": [{"model": "sonnet", "outcome": "match", "graded": [50, 100], "matched_on": 2}]},
             {"addr": "7100000200", "size": 300, "status": "failed", "tier": "small", "prior": None, "requeues": 1,
              "attempts": [{"model": "sonnet", "outcome": "differs", "best": 40, "recovered": True}]}]
        (self.out / "queue.json").write_text(json.dumps(q), encoding="utf-8")
        self.cost = {"known": True, "usd_per_kb": 2.0, "usd": 1.0, "lines": ["usage line"]}
        code, _ = self.finish(stats=coord.stats_data)
        self.assertEqual(code, 0)
        body = self.body()
        self.assertIn("Lean run `T`: 2 functions queued (model sonnet, budget 3); 1 matched (0.5 KB)", body)
        self.assertIn("- Matched: 0x7100000100.", body)
        self.assertIn('{"2": 1}', body)
        self.assertIn("  - usage line", body)
        self.assertIn("Stop line: $5.00 per matched KB (coord.py's default). No halt at it recorded by wave. Figure "
                      "after land: $2.00 per matched KB. Ended past the stop line: no.", body)
        self.assertIn("RECOVERED 0x7100000200", body)
        self.assertIn("REQUEUED 0x7100000200", body)
        self.assertIn("every match came by attempt 2 of 3: try `prepare.py --budget 2`", body)
        self.assertIn("- [ ] No game data.", body)
        self.assertNotIn("<!--", body)
        self.assertIn("on this branch", body)

    def test_the_body_command_refuses_before_a_pass(self):
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        with self.assertRaises(finish.Stop):
            finish.write_body(c, None, None)

    def test_the_o_count_is_progress_s_matching_line(self):
        rows = [{"status": "O", "size": "100"}, {"status": "U", "size": "300"}, {"status": "L", "size": "50"}]
        self.assertEqual(finish.o_count(rows), (1, 25.0))

    def test_the_recommendation_reads_the_attempt_each_match_came_on(self):
        r = finish.recommendation
        self.assertIn("keep the budget", r({"budget": 3}, {"matched_on_attempt": {"1": 4, "3": 1}}))
        self.assertIn("--budget 1", r({"budget": 3}, {"matched_on_attempt": {"1": 4}}))
        self.assertIn("nothing matched", r({"budget": 3}, {}))


class Runner(unittest.TestCase):
    def test_a_real_command_s_output_its_stderr_apart_and_its_timeout(self):
        code, out, err = finish.run([sys.executable, "-c", "import sys; print('out'); print('err', file=sys.stderr)"],
                                    Path.cwd(), timeout=60)
        self.assertEqual((code, out.strip(), err.strip()), (0, "out", "err"))
        t = time.monotonic()
        with self.assertRaises(subprocess.TimeoutExpired):
            finish.run([sys.executable, "-c", "import time; time.sleep(30)"], Path.cwd(), timeout=1)
        self.assertLess(time.monotonic() - t, 25)


class Coord(unittest.TestCase):
    def test_stats_prints_what_stats_data_returns(self):
        q = [{"addr": "7100000100", "size": 512, "status": "matched", "tier": "small", "prior": None,
              "attempts": [{"model": "sonnet", "outcome": "match", "graded": [100], "matched_on": 1}]}]
        with contextlib.redirect_stdout(io.StringIO()) as out:
            coord.stats(q)
        self.assertEqual(json.loads(out.getvalue()), json.loads(json.dumps(coord.stats_data(q))))
        self.assertEqual(coord.stats_data(q)["status"], {"matched": 1})

    def test_wave_s_stop_line_record(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            coord.note_stop_line("STOP LINE: over", out)
            coord.note_stop_line(None, out)
            coord.note_stop_line("STOP LINE: again", out)
            rec = json.loads((out / "stop_line.json").read_text(encoding="utf-8"))
            self.assertEqual(rec, {"halted": 2, "last_halt": "STOP LINE: again", "past_stop_line": 1})

    def test_record_keeps_the_hash_of_the_last_mile_text_the_worker_handed_back(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            (root / "src" / "A.cpp").write_bytes(b"int w;\n")
            e = {"addr": "7100000100", "in_src": True, "file": "src/A.cpp", "status": "running",
                 "running_model": "sonnet", "attempts": [], "prior": None, "tier": "small", "size": 100}
            with mock.patch.object(coord, "ROOT", root), mock.patch.object(coord, "CFG", {}):
                coord.fold(e, {"addr": "7100000100", "outcome": "differs", "best": 50},
                           {"graded": [{"score": 50.0, "match": False}], "budget": 1})
            self.assertEqual(e["handback_sha"], hashlib.sha256(b"int w;\n").hexdigest())

    def test_land_and_file_leave_this_run_s_own_entries_to_be_run_again(self):
        e = {"addr": "7100000100", "landed_by": "T", "filed_by": "T"}
        self.assertIsNone(coord.earlier_run(e, "landed_by", "T", {}))
        self.assertIsNone(coord.earlier_run(e, "filed_by", "T", {}))


if __name__ == "__main__":
    unittest.main()
