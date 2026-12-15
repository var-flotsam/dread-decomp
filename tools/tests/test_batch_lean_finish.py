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
trymod = load("try")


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
    "git rev-parse": (0, "no/MERGE_HEAD\nno/CHERRY_PICK_HEAD\nno/REVERT_HEAD\nno/rebase-merge\nno/rebase-apply\n"
                         "build/no-index\nbase1\nhead1\nclaude/run\n"),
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
    "policy_check": (0, "policy: 4 files checked, 0 problems\npolicy: 2 blobs added by x..HEAD checked, 0 problems\n"
                        "policy: 3 files of tree abc changed since origin/main checked, 0 problems\n"),
    "lost_matches": (0, "no matched function lost against origin/main (0 allowed demotion(s))\n"),
    "fnlist_check": (0, "counted (not L): 1 functions, 100 bytes at the merge base\n"
                        "data/functions/ agrees with the dump\n"),
    "gen_vtable_classes": (0, "data/vtable_classes.csv: up to date (10 tables)\n"),
    # one stand-in for both of its gates (--check-form and --version --check)
    "gen_vtable_addresses": (0, "data/vtable_addresses.csv: in form (7 classes)\n"
                                "data/vtable_addresses.csv: up to date (7 classes)\n"),
    "unflippable": (0, "8 rows, 0 problems\n"),
    "abi_facts": (0, "9 functions, 2 indirect targets; answers 9; 0 differ from the whole-graph fixed point, 0 of "
                     "them answered\n"),
    "equiv_audit": (0, "equiv_audit: 2 claim rows added or changed, and 0 whose digest format alone changed, empty "
                       "evidence columns perhaps filled\n0x7100000100 0x7100000200\n"),
    "ceiling_check": (0, "data/reloc_ceiling.csv: 0 rows added or raised, 0 lowered or dropped\n"),
    "source_debt": (0, "PASS source debt against origin/main (abc123): no new address-named file or directory, and"
                       " no debt added without a match (placeholder-types +0, address-files +0, address-dirs +0;"
                       " generated placeholder-types +0; no function newly done; 0 newly matched or verified)\n"),
    "family_read": (0, "data/family_reads.csv: ok\n"),
    "verdict_runs": (0, "verdict_runs: 2 rows, 2 with a run record, 0 without; 0 problems\n"),
    "rename": (0, "rename --check: 1 names in data/names.csv, 0 problems\n"),
    "rename_global": (0, "rename_global --check: 1 names in data/global_names.csv, 0 problems\n"),
    "documented_unknowns": (0, "data/documented_unknowns.csv: 1 row(s), each agreeing with the source\n"),
    "gen_commands": (0, "gen_commands: docs/commands.md is current\n"),
    "gen_classes": (0, ""),
    "doc_sizes": (0, "| **Read before the first command** | 464 | 40,886 |\n"),
    "port_sweep": (0, "files: 10 compiled 10, failed 0\n"),
    "one_definition": (0, "one definition: STRONG 0, BODIES 0, TYPES 0, SIGNATURES 0, STALE 0, NOT COMPILED 0;"
                          " 24 known (data/one_definition_known.csv)\n"
                          "one definition --base: 24 rows, 0 added or raised, 0 lowered or removed, against abc123\n"),
    "unittest": (0, "....\n------\nRan 4 tests in 0.1s\n\nOK\n"),
}
FORM = (0, "src/game/A.cpp:1  barrier             fn_7100000100\n")
CSV = ("address,size,name,name_source,subsystem,status\n0x7100000100,100,a,inferred,x,O\n"
       "0x7100000200,300,b,inferred,x,U\n0x7100000300,50,c,library,x,L\n")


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
        self.csv = CSV
        (self.root / "data" / "functions" / "main_00.csv").write_text(self.csv, encoding="utf-8")
        (self.root / "tools").mkdir()
        (self.root / "tools" / "equiv_audit.py").write_text("CAP = 12\n", encoding="utf-8")   # the cap's one line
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
                mock.patch.object(finish, "session_line", lambda c: "Cost: the session line"), \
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
        self.answers["git ls-files"] = (0, rel + "\0")


def git_env():
    """The environment every git call of these tests runs in: no GIT_* variable another test may have left in
    os.environ (an index, a directory, a work tree), no global or system configuration, no optional locks."""
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GIT_")}
    env.update(GIT_CONFIG_NOSYSTEM="1", GIT_CONFIG_GLOBAL=os.devnull, GIT_OPTIONAL_LOCKS="0")
    return env


def g(root, *a, check=True):
    r = subprocess.run(["git", *a], cwd=Path(root).resolve(), capture_output=True, text=True, env=git_env())
    if r.returncode and check:
        raise RuntimeError(f"git {a}: {r.stderr}")
    return r.stdout


def rm_tree(path):
    """shutil.rmtree, read-only files (git's objects on Windows) included."""
    def writable(fn, p, _):
        os.chmod(p, 0o700)
        fn(p)
    shutil.rmtree(path, onerror=writable)


class Repo(Base):
    """A real git repository: git runs for real (the fingerprint, the run's sources, the last mile), the tools are
    stand-ins. The scenarios of the second and third reviews of #1190 (S01 to S43, N01 to N30). Each class builds
    its repository once and each test starts from a copy (and passed() from a copy taken after the class's first
    full pass), which keeps the file under a minute on Windows."""

    targets = ()

    @classmethod
    def setUpClass(cls):
        super().setUpClass()
        tmp = tempfile.TemporaryDirectory()
        cls.addClassCleanup(tmp.cleanup)
        cls.template = Path(tmp.name).resolve() / "repo"
        cls.passed_template = None
        r = cls.template
        r.mkdir()
        g(r, "init", "-q", "-b", "main")
        for k, v in (("user.email", "t@example.com"), ("user.name", "x"), ("core.autocrlf", "false")):
            g(r, "config", k, v)
        for p, t in {"src/game/A.cpp": "int a;\n", "src/game/B.cpp": "int b;\n", "include/game/A.h": "int a();\n",
                     "data/names.csv": "a\n", "tools/fakematch.py": "# stand-in\n", "drafts/INDEX.csv": "h\n",
                     "data/blob.bin": "a\0b\n", ".gitignore": "build/\n", "tools/batch/lean/finish.py": "#\n",
                     "tools/batch/lean/coord.py": "#\n", "tools/equiv_audit.py": "CAP = 12\n",
                     "data/functions/main_00.csv": CSV}.items():
            (r / p).parent.mkdir(parents=True, exist_ok=True)
            (r / p).write_bytes(t.encode())
        g(r, "add", "-A")
        g(r, "commit", "-qm", "base")
        g(r, "update-ref", "refs/remotes/origin/main", "HEAD")
        g(r, "checkout", "-qb", "claude/run")

    def setUp(self):
        super().setUp()
        shutil.copytree(self.template, self.root, dirs_exist_ok=True)   # over Base's files (data/functions/ stays)
        self.queue([{"addr": f"71000001{i:02d}", "in_src": True, "file": f, "status": "failed", "attempts": []}
                    for i, f in enumerate(self.targets)])
        del self.answers["git merge-base"], self.answers["git rev-parse"], self.answers["git ls-tree"], \
            self.answers["git show"]
        self.answers["fakematch --unset"] = self.unset_ok

    def passed(self):
        """full_pass(), from a copy of the repository as the class's first full pass left it."""
        cls = type(self)
        if cls.passed_template is None:
            self.full_pass()
            cls.passed_template = cls.template.parent / "passed"
            shutil.copytree(self.root, cls.passed_template)
            return
        rm_tree(self.root)
        shutil.copytree(cls.passed_template, self.root)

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

    def starts(self, **kw):
        """The step the next finish starts at ('body only' when it runs nothing): every step's first tool stops it,
        so the run ends at the first step that runs one, and the record of the last pass stays as it was."""
        saved = dict(self.answers)
        for k in ("coord land", "fakematch --unneeded-barriers", "decl_plan", "check"):
            self.answers[k] = (1, "a stand-in stop\n")
        try:
            self.finish(**kw)
        finally:
            self.answers = saved
        return self.first_tool_step()

    def full_pass(self):
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        (self.out / "pr_body.md").unlink()

    def stop9(self, answer=FORM, key_="fakematch --list", from_pass=True):
        """A stop at step 9 on an edit of A.cpp (after the class's full pass, unless the test set the tree up)."""
        if from_pass:
            self.passed()
        self.w("src/game/A.cpp", "int a9;\n")
        self.answers[key_] = answer
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("STOPPED at step 9", out)
        return out


class Fingerprint(Repo):
    def test_s01_a_rerun_on_an_unchanged_tree_writes_the_body_only(self):
        self.passed()
        code, out = self.finish()
        self.assertEqual((code, self.first_tool_step()), (0, "body only"), out)

    def test_s02_s04_s08_s09_a_source_change_runs_from_9(self):
        self.passed()
        for change, then_pass in ((lambda: self.w("src/game/A.cpp", "int a2;\n"), False),            # S02 tracked
                                  (lambda: self.w("src/game/New.cpp", "int n;\n"), True),            # S04 untracked
                                  (lambda: self.w("src/game/B.cpp", b"int b; int c;\0\n"), True),    # S08 a NUL byte
                                  (lambda: self.w("src/game/B.cpp", b"int b; int c;\0\r\n"), False)):  # S09 a CR only
            (self.out / "pr_body.md").unlink(missing_ok=True)
            passes = len(self.state()["passed"])
            change()
            if then_pass:   # the next change is judged against this one's pass
                code, out = self.finish()
                self.assertEqual((code, self.first_tool_step()), (0, 9), out)
            else:
                self.assertEqual(self.starts(), 9, self.last)
            if passes == len(finish.STEPS):
                self.assertIn("src/ changed", self.last)

    def test_s03_s05_s07_another_change_runs_the_gates(self):
        self.passed()
        for change in (lambda: self.w("data/blob.bin", b"a\0c\n"),     # a modified binary file
                       lambda: self.w("data/names.csv", "b\n"),        # S03
                       lambda: self.w("drafts/game/D.cpp", "int d;\n"),  # S05 untracked draft
                       lambda: self.w("data/blob.bin", b"a\0d\n")):     # S07 second edit of a modified binary file
            (self.out / "pr_body.md").unlink(missing_ok=True)
            change()
            code, out = self.finish()
            self.assertEqual((code, self.first_tool_step()), (0, 11), out)

    def test_s06_an_edited_tool_is_refused_then_runs_from_9_once_committed(self):
        self.passed()
        self.w("tools/fakematch.py", "# edited: prints no hits\n")
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (1, []))
        self.assertIn("differ from HEAD", out)
        g(self.root, "commit", "-qam", "tool fix")
        self.assertEqual(self.starts(), 9, self.last)

    def test_s10_a_change_reverted_and_made_again(self):
        self.w("src/game/A.cpp", "int a2;\n")
        self.full_pass()
        self.w("src/game/A.cpp", "int a;\n")
        self.w("src/game/A.cpp", "int a2;\n")
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, "body only"))

    def test_s11_a_stop_at_11_then_a_source_edit_runs_from_9(self):
        self.passed()
        self.answers["check"] = (1, "W 0x71 REGRESSION (was O)\n1 functions in src/: O 1\n")
        self.assertEqual(self.finish(start=11)[0], 2)
        self.answers["check"] = PASSING["check"]
        self.w("src/game/A.cpp", "int a3;\n")
        self.assertEqual(self.starts(), 9, self.last)

    def test_s12_an_edit_during_the_gates_stops_them_and_they_run_again(self):
        def check(cmd):
            self.w("src/game/A.cpp", "int edited_during_gates;\n")
            return PASSING["check"]
        self.answers["check"] = check
        self.answers["rename"] = lambda cmd: (self.w("data/names.csv", "during\n"), PASSING["rename"])[1]
        self.passed()
        code, out = self.finish(start=11)
        self.assertEqual(code, 2)
        self.assertIn("the tree changed while step 11 ran", out)
        self.assertFalse((self.out / "pr_body.md").exists())
        self.answers["check"] = PASSING["check"]
        self.answers["rename"] = PASSING["rename"]
        self.assertEqual(self.starts(), 9, self.last)

    def test_an_edit_during_readability_stops_it(self):
        self.passed()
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
        self.passed()
        self.assertEqual(self.finish(start=11)[0], 0, self.last)

    def test_s13_the_base_moving_runs_from_10(self):
        self.passed()
        g(self.root, "checkout", "-q", "main")
        self.w("include/game/M.h", "int m();\n")
        g(self.root, "add", "-A")
        g(self.root, "commit", "-qm", "main moves")
        g(self.root, "update-ref", "refs/remotes/origin/main", "HEAD")
        g(self.root, "checkout", "-q", "claude/run")
        self.assertEqual(self.starts(), 10, self.last)

    def test_s14_another_base_runs_from_9(self):
        self.passed()
        g(self.root, "update-ref", "refs/remotes/origin/other", "HEAD")
        self.assertEqual(self.starts(base="origin/other"), 9, self.last)

    def test_s15_after_the_step_12_commit_the_body_is_written_again(self):
        self.w("src/game/A.cpp", "int a2;\n")
        self.full_pass()
        g(self.root, "add", "-A")
        g(self.root, "commit", "-qm", "run")
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        with mock.patch.object(finish, "cost_of", lambda c, q, cfg: {"known": False, "lines": []}), \
                mock.patch.object(finish, "session_line", lambda c: "Cost: the session line"):
            finish.write_body(c)
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, "body only"))

    def test_s16_the_queue_changed_after_step_6_runs_from_5(self):
        self.passed()
        self.queue([{"addr": "7100000900", "status": "matched", "attempts": [{"file": "src/game/Z.cpp"}]}])
        self.assertEqual(self.starts(), 5, self.last)
        self.assertIn("queue.json changed", self.last)

    def test_s17_the_same_tag_on_another_branch_runs_from_5(self):
        self.passed()
        g(self.root, "checkout", "-qb", "claude/run2", "main")
        self.assertEqual(self.starts(), 5, self.last)

    def test_config_changed_runs_from_5_and_land_and_file_run_the_same_again(self):
        self.passed()
        first = [["PY", str(self.root / finish.TOOLS["coord"]), cmd, "--tag", "T", "--ended"] for cmd in ("land", "file")]
        (self.out / "config.json").write_text('{"model": "sonnet"}', encoding="utf-8")
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, 5))
        self.assertEqual([c for c in self.calls if key(c) in ("coord land", "coord file")], first)

    # --- the third review's scenarios (N01 to N30); those it did not require are in the PR's "Known limits" ---

    def test_n01_an_edit_while_check_py_runs_stops_and_the_rerun_starts_at_9(self):
        def check(cmd):
            self.w("src/game/A.cpp", "int edited_while_check_ran;\n")
            return PASSING["check"]
        self.answers["check"] = check
        self.passed()
        code, out = self.finish(start=11)
        self.assertEqual(code, 2, out)
        self.assertIn("src/game/A.cpp", out)
        self.assertFalse((self.out / "pr_body.md").exists())
        self.answers["check"] = PASSING["check"]
        self.assertEqual(self.starts(), 9, self.last)

    def test_n02_an_edit_while_the_prune_runs_stops(self):
        self.answers["check"] = (0, "EQUIV-PRUNE  0x7100000100  matches now\n1 functions in src/: O 1\n")

        def prune(cmd):
            self.w("src/game/B.cpp", "int edited_during_prune;\n")
            self.w("data/equivalence.csv", "address\n")   # the prune's own write is allowed
            return 0, "equiv_test --prune: 1 rows\n"
        self.answers["equiv_test --prune"] = prune
        self.passed()
        code, out = self.finish(start=11)
        self.assertEqual(code, 2, out)
        self.assertIn("src/game/B.cpp", out)
        self.assertNotIn("data/equivalence.csv", out)
        self.assertFalse((self.out / "pr_body.md").exists())

    def test_n03_a_gate_whose_summary_counts_problems_stops_even_at_exit_0(self):
        self.answers["equiv_audit"] = (0, "equiv_audit: 40 claim rows added or changed, and 0 whose digest format "
                                          "alone changed\n")
        self.passed()
        code, out = self.finish(start=11)
        self.assertEqual((code, self.state()["next"]), (2, 11), out)
        self.assertIn("equivalence cap: 40 claim rows", out)

    def test_the_whole_tree_gates_ci_runs_are_not_run_here(self):   # 2026-12-14, the CI cuts
        self.finish()
        ran = set(self.keys())
        for name in ("unittest", "port_sweep", "one_definition", "abi_facts", "unflippable", "gen_vtable_classes",
                     "gen_classes", "gen_commands", "doc_sizes", "documented_unknowns"):
            self.assertNotIn(name, ran)
        self.assertNotIn(["--unset", "--strict"], [c[2:] for c in self.calls if key(c) == "fakematch --unset"])
        self.assertNotIn([], [c[2:] for c in self.calls if key(c) == "policy_check"])   # the whole-tree form

    def test_n13_an_edit_while_step_10_runs_stops_unless_hub_migrate_reports_it(self):
        def plan(cmd):
            self.w("src/game/B.cpp", "union { int b; float f; };\n")
            return 0, "plan: 0 symbols\n"
        self.answers["decl_plan"] = plan
        self.passed()
        code, out = self.finish(start=10)
        self.assertEqual((code, self.state()["next"]), (2, 10), out)
        self.assertIn("src/game/B.cpp", out)
        self.answers["decl_plan"] = PASSING["decl_plan"]
        self.assertEqual((self.finish()[0], self.first_tool_step()), (0, 9))
        # a file hub_migrate says it migrated is its own write
        (self.out / "pr_body.md").unlink()

        def chunk(cmd):
            d = self.root / "build" / "decl_plans"
            d.mkdir(parents=True, exist_ok=True)
            (d / "chunk_1.tsv").write_text("x\n")
            return 0, "plan: 1 symbols\n"

        def migrate(cmd):
            self.w("src/game/A.cpp", '#include "game/A.h"\nint a;\n')
            self.w("include/game/A.h", "int a();\nextern int a;\n")
            return 0, "fn_a: header include/game/A.h (declaration appended)\n  migrated  src/game/A.cpp\n  1 rebuild round(s)\n"
        self.answers["decl_plan"], self.answers["hub_migrate"] = chunk, migrate
        self.assertEqual(self.finish(start=10)[0], 0, self.last)

    def test_n14_the_real_index_keeps_its_entries(self):
        # finish's own git calls read os.environ: set it here, so no GIT_* variable or working directory another
        # test left behind decides what this test sees
        self.enterContext(mock.patch.dict(os.environ, git_env(), clear=True))
        self.passed()
        self.addCleanup(os.chdir, os.getcwd())
        os.chdir(self.root)
        self.w("src/game/A.cpp", "int staged;\n")
        g(self.root, "add", "src/game/A.cpp")
        self.w("src/game/A.cpp", "int unstaged;\n")
        self.w("src/game/N.cpp", "int n;\n")
        # what finish guarantees is the index's entries and staged texts, and so what `git status` says; not its
        # bytes or mtime: a worktree `git diff` (steps 7 and 9, the last mile) refreshes the stat data of a
        # "racily clean" entry (one as new as its file), which GIT_OPTIONAL_LOCKS does not cover
        before = (g(self.root, "ls-files", "-s"), g(self.root, "status", "--porcelain"))
        self.assertEqual(self.finish()[0], 0, self.last)
        self.assertEqual((g(self.root, "ls-files", "-s"), g(self.root, "status", "--porcelain")), before)

    def test_n16_n17_refused_during_a_merge_or_a_rebase(self):
        g(self.root, "checkout", "-qb", "other", "main")
        self.w("src/game/A.cpp", "int other;\n")
        g(self.root, "commit", "-qam", "o")
        g(self.root, "checkout", "-q", "claude/run")
        self.w("src/game/A.cpp", "int mine;\n")
        g(self.root, "commit", "-qam", "m")
        g(self.root, "merge", "other", check=False)
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (1, []), out)
        self.assertIn("1 unmerged path: a merge, rebase, cherry-pick or revert is in progress", out)
        g(self.root, "merge", "--abort")
        g(self.root, "rebase", "other", check=False)
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (1, []), out)
        self.assertIn("1 unmerged path", out)
        g(self.root, "rebase", "--abort")
        g(self.root, "checkout", "-qb", "clean", "main")   # a merge stopped before its commit, with no conflict
        self.w("data/names.csv", "clean\n")
        g(self.root, "commit", "-qam", "c")
        g(self.root, "checkout", "-q", "claude/run")
        g(self.root, "merge", "--no-commit", "--no-ff", "clean")
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (1, []), out)
        self.assertIn("in progress (MERGE_HEAD)", out)

    def test_n22_a_source_with_a_non_ascii_name_is_among_the_run_s_sources(self):
        self.w("src/game/Café.cpp", "int x;\n")
        self.w("src/game/With Space.cpp", "int y;\n")
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        self.assertEqual(sorted(finish.run_sources(c, finish.Step(c, 9, {}))),
                         ["src/game/Café.cpp", "src/game/With Space.cpp"])

    def test_n23_an_edit_of_any_tool_is_refused(self):
        self.w("tools/asmdiff.py", "# committed\n")
        g(self.root, "add", "-A")
        g(self.root, "commit", "-qm", "t")
        self.w("tools/asmdiff.py", "# edited: every function matches\n")
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (1, []), out)
        self.assertIn("tools/asmdiff.py", out)
        g(self.root, "checkout", "--", "tools/asmdiff.py")
        self.w("tools/new_helper.py", "# untracked\n")
        self.assertEqual(self.finish()[0], 1)
        self.assertIn("tools/new_helper.py", self.last)

    def test_n28_a_record_with_passes_and_no_tree_is_ignored(self):
        (self.out / "finish.json").write_text(json.dumps({"tag": "T", "passed": [5, 6, 7, 8, 9, 10, 11],
                                                          "steps": {}}), encoding="utf-8")
        self.assertEqual(self.starts(), 5, self.last)
        self.passed()
        state = self.state()
        state["fingerprint"] = {"entries": {"src": "x"}}   # the round-2 form, without the tree
        (self.out / "finish.json").write_text(json.dumps(state), encoding="utf-8")
        self.assertEqual(self.starts(), 5, self.last)

    def test_the_would_be_commit_s_tree_goes_to_policy_check(self):
        self.passed()
        self.w("src/game/New.cpp", "int n;\n")   # untracked: policy_check's other forms do not read it
        self.assertEqual(self.finish()[0], 0, self.last)
        cmd = next(c for c in self.calls if key(c) == "policy_check" and "--tree" in c)
        tree = cmd[cmd.index("--tree") + 1]
        self.assertIn("src/game/New.cpp", g(self.root, "ls-tree", "-r", "--name-only", tree))
        self.assertEqual(cmd[cmd.index("--against") + 1], "origin/main")

    def test_claim_rows_over_the_cap_stop_with_split_the_pull_request(self):
        self.answers["equiv_audit"] = (0, "equiv_audit: 11 claim rows added or changed, and 2 whose digest format "
                                          "alone changed\n")
        self.passed()
        code, out = self.finish(start=11)
        self.assertEqual(code, 2, out)
        self.assertIn("13 claim rows", out)
        self.assertIn("split the pull request", out)
        cmd = next(c for c in self.calls if key(c) == "equiv_audit")
        self.assertEqual(cmd[2:4], ["changed", "--base"])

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
        self.assertEqual(self.starts(), 9, self.last)

    def test_a_failed_submodule_listing_stops_the_fingerprint_instead_of_dropping_the_submodules(self):
        sub = Path(tempfile.mkdtemp(prefix="fin1190sub_"))
        self.addCleanup(rm_tree, sub)
        g(sub, "init", "-q", "-b", "main")
        (sub / "h.h").write_text("int h;\n")
        g(sub, "add", "-A")
        g(sub, "-c", "user.email=t@example.com", "-c", "user.name=x", "commit", "-qm", "s")
        g(self.root, "-c", "protocol.file.allow=always", "submodule", "add", "-q", str(sub), "lib/nnsdk")
        g(self.root, "commit", "-qm", "sub")

        def runner(cmd, root, timeout=None, env=None):
            if cmd[:2] == ["git", "config"]:   # the read of .gitmodules fails (a file another process holds)
                return 128, "", "fatal: unable to read config file\n"
            return self.runner(cmd, root, timeout, env)

        c = finish.Context(self.root, "T", base="origin/main", runner=runner, py="PY")
        with self.assertRaises(finish.Stop) as e:
            finish.fingerprint(c)
        self.assertIn("could not be listed", e.exception.line)
        self.assertTrue(finish.fingerprint(finish.Context(self.root, "T", base="origin/main", runner=self.runner,
                                                          py="PY"))["subs"])

    def test_an_edit_in_the_second_its_index_entry_was_written_is_read(self):
        """Git for Windows compares file times to the second: a same-size edit made in the second the index entry
        was written matches the entry's stat, and only git's racy check (the entry is not older than the index file)
        makes git read the file. The fingerprint's copy of the index keeps the real index's time, so the check sees
        what it would see in the real index; a copy dated now trusted the stale entry (the s18 flake)."""
        p = self.root / "src" / "game" / "A.cpp"
        then = int(time.time()) - 100
        os.utime(p, (then, then))
        g(self.root, "update-index", "--refresh")   # the entry records `then`
        self.w("src/game/A.cpp", "int z;\n")         # the same size as "int a;\n"
        os.utime(p, (then, then))
        index = Path(g(self.root, "rev-parse", "--git-path", "index").strip())
        os.utime(index if index.is_absolute() else self.root / index, (then, then))   # written in the same second
        self.assertIn(" M src/game/A.cpp", g(self.root, "status", "--porcelain"))   # git itself reads the file
        tree = finish.fingerprint(finish.Context(self.root, "T", base="origin/main", runner=self.runner,
                                                 py="PY"))["tree"]
        self.assertEqual(g(self.root, "rev-parse", f"{tree}:src/game/A.cpp").strip(),
                         g(self.root, "hash-object", "src/game/A.cpp").strip())

    def test_a_submodule_edit_during_a_step_is_named(self):
        sub = Path(tempfile.mkdtemp(prefix="fin1190sub_"))
        self.addCleanup(rm_tree, sub)
        g(sub, "init", "-q", "-b", "main")
        (sub / "h.h").write_bytes(b"int h;\n")
        g(sub, "add", "-A")
        g(sub, "-c", "user.email=t@example.com", "-c", "user.name=x", "commit", "-qm", "s")
        g(self.root, "-c", "protocol.file.allow=always", "submodule", "add", "-q", str(sub), "lib/nnsdk")
        g(self.root, "commit", "-qm", "sub")
        self.full_pass()
        self.answers["check"] = lambda cmd: (self.w("lib/nnsdk/h.h", "int edited;\n"), PASSING["check"])[1]
        code, out = self.finish(start=11)
        self.assertEqual(code, 2, out)
        self.assertIn("the tree changed while step 11 ran", out)
        self.assertIn("lib/nnsdk/h.h (in the submodule lib/nnsdk)", out)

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
        self.passed()
        self.answers["decl_plan"] = (0, "Traceback (most recent call last):\n")
        code, out = self.finish(start=10)
        self.assertEqual(code, 2)
        self.assertNotIn("--accept", out)
        self.assertEqual(self.finish(accept=10)[0], 1)

    def plan(self, cmd):
        d = self.root / "build" / "decl_plans"
        d.mkdir(parents=True, exist_ok=True)
        (d / "chunk_1.tsv").write_text("x\n")
        return 0, "plan: 1 symbols\n"

    def test_s26_a_hub_migrate_crash_after_a_skip_line_is_not_acceptable(self):
        self.passed()
        self.answers["decl_plan"] = self.plan
        self.answers["hub_migrate"] = (1, "  SKIP  src/game/A.cpp  x\nTraceback (most recent call last):\n  KeyError\n")
        code, out = self.finish(start=10)
        self.assertEqual(code, 2)
        self.assertIn("Traceback", out)
        self.assertNotIn("--accept", out)
        self.assertEqual(self.finish(accept=10)[0], 1)

    def test_hub_migrate_left_lines_are_acceptable(self):
        self.passed()
        self.answers["decl_plan"] = self.plan
        self.answers["hub_migrate"] = (1, "  LEFT  src/game/A.cpp  keeps its own declaration\n  1 rebuild round(s)\n")
        code, out = self.finish(start=10)
        self.assertEqual(code, 2)
        self.assertIn("--accept 10", out)
        self.assertEqual(self.finish(accept=10)[0], 0)
        self.assertIn("`chunk_1.tsv: LEFT  src/game/A.cpp  keeps its own declaration`", self.body())

    def test_accept_10_after_step_10_wrote_sources_says_to_run_finish_once_more(self):
        self.passed()
        self.answers["decl_plan"] = self.plan

        def migrate(cmd):
            self.w("include/game/A.h", "int a(); // moved\n")
            return 1, "  migrated include/game/A.h\n  LEFT src/game/B.cpp: copy kept\n1 rebuild round\n"
        self.answers["hub_migrate"] = migrate
        code, out = self.finish(start=10)
        self.assertEqual(code, 2, out)
        self.assertIn("--accept 10", out)
        code, out = self.finish(accept=10)
        self.assertEqual(code, 1, out)
        self.assertIn("--accept 10: step 10 changed the run's sources, so step 9 has not passed on the tree it left: "
                      "run finish once more (steps 9 and 10 rerun on the tree step 10 left), then --accept 10", out)
        self.assertNotIn(10, self.state()["passed"])

    def test_s27_accept_before_a_stop_at_another_step_at_11_and_with_from(self):
        self.assertEqual(self.finish(accept=9)[0], 1)
        self.stop9(from_pass=False)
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
        self.stop9(from_pass=False)
        self.finish(accept=9)
        self.w("lib/x.h", "int y;\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("STOPPED at step 9", out)


def graded(root, out, e, text=None):
    """What try.py records for a job that grades e's file (its count, with `file` and `last_sha`), then what coord.py
    record folds in when the worker hands back: the real functions of both, on a repository under `root`."""
    with mock.patch.object(trymod, "ROOT", root), mock.patch.object(trymod, "OUT", out):
        if text is not None:
            (root / e["file"]).write_text(text, encoding="utf-8", newline="")
            state, path = trymod.load_state({**e, "budget": 3}, out=out, cfg={})
            trymod.note_text(state, str(root / e["file"]), trymod.config().get("started"))
            path.parent.mkdir(parents=True, exist_ok=True)
            path.write_text(json.dumps(state), encoding="utf-8")
    with mock.patch.object(coord, "ROOT", root), mock.patch.object(coord, "OUT", out), \
            mock.patch.object(coord, "CFG", {}):
        e.update(status="running", running_model="sonnet", prior=None, tier="small", size=100)
        coord.fold(e, {"addr": e["addr"], "outcome": "differs", "best": 50})


class LastMile(Repo):
    targets = ("src/game/A.cpp",)

    def handed_back(self, text, record=True, then=None):
        """The worker grades `text` with try.py and hands back (`then`: the file's text after try.py's last grade);
        record folds it in."""
        q = json.loads((self.out / "queue.json").read_text())
        (self.out / "config.json").write_text('{"started": 1}', encoding="utf-8")
        if not record:
            self.w("src/game/A.cpp", text)
        graded(self.root, self.out, q[0], text if record else None)
        if then is not None:
            self.w("src/game/A.cpp", then)
        self.queue(q)

    def text(self, rel="src/game/A.cpp"):
        return (self.root / rel).read_text()

    def test_the_worker_s_text_is_restored_once(self):
        self.handed_back("int worker;\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertEqual(self.text(), "int a;\n")
        self.assertIn("last-mile file", out)

    def test_n04_an_edit_after_try_py_s_last_grade_is_kept(self):
        self.handed_back("int worker_text;\n", then="int coordinator_fixed_it_by_hand;\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 5), out)
        self.assertIn("not the text try.py last graded", out)
        self.assertIn("coordinator", self.text())

    def test_n06_deleting_last_mile_json_does_not_restore_again(self):
        self.handed_back("int worker_text;\n")
        self.answers["coord file"] = (1, "a stand-in stop after step 5\n")
        self.assertEqual(self.finish()[0], 2, self.last)
        self.assertEqual(self.text(), "int a;\n")
        self.w("src/game/A.cpp", "int worker_text;\n")   # the coordinator puts the worker's text back to work on it
        (self.out / "last_mile.json").unlink()
        (self.out / "finish.json").unlink()
        self.finish()
        self.assertIn("worker_text", self.text())
        self.assertIn("last mile: not restored", self.last)

    def test_s40_never_again_after_step_9_even_without_finish_json(self):
        self.handed_back("int worker;\n")
        self.w("src/game/B.cpp", "int b9;\n")
        self.answers["fakematch --list"] = FORM
        self.assertEqual(self.finish()[0], 2)
        self.assertEqual(self.text(), "int a;\n")
        self.w("src/game/A.cpp", "int worker;\n")   # the worker's text again, by hand, at step 9
        (self.out / "finish.json").unlink()
        self.answers["coord file"] = (1, "a stand-in stop after step 5\n")
        code, out = self.finish()
        self.assertEqual(self.text(), "int worker;\n")
        self.assertIn("not restored", out)

    def test_s41_a_hand_edit_after_the_worker_stops_and_is_kept(self):
        self.handed_back("int worker;\n")
        self.w("src/game/A.cpp", "int coordinator_edit;\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 5))
        self.assertIn("not the text try.py last graded", out)
        self.assertIn("coordinator_edit", self.text())

    def test_without_a_graded_text_on_record_it_stops_and_names_the_file(self):
        self.handed_back("int worker;\n", record=False)
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("no text try.py graded for its last job on record (build/lean/attempts/7100000100.json", out)
        self.assertIn("worker", self.text())

    def test_a_record_of_an_earlier_job_is_not_this_job_s(self):
        q = json.loads((self.out / "queue.json").read_text())
        graded(self.root, self.out, q[0], "int first_job;\n")   # job 0 graded and folded
        self.w("src/game/A.cpp", "int second_job;\n")            # job 1 edits and hands back without grading
        graded(self.root, self.out, q[0])
        self.queue(q)
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("no text try.py graded for its last job", out)
        self.assertIn("second_job", self.text())

    def test_a_record_of_another_run_or_without_its_run_is_no_record(self):
        for record in ({"started": 0}, {}):   # an earlier run's record; one an older try.py wrote
            with self.subTest(record=record):
                self.handed_back("int worker;\n")
                path = self.out / "attempts" / "7100000100.json"
                state = {k: v for k, v in json.loads(path.read_text(encoding="utf-8")).items() if k != "started"}
                path.write_text(json.dumps({**state, **record}), encoding="utf-8")
                code, out = self.finish()
                self.assertEqual(code, 2, out)
                self.assertIn("no text try.py graded for its last job on record (build/lean/attempts/7100000100.json",
                              out)
                self.assertIn("worker", self.text())
                for name in ("finish.json", "last_mile.json"):
                    (self.out / name).unlink(missing_ok=True)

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
        q = json.loads((self.out / "queue.json").read_text())
        graded(self.root, self.out, q[0], "int s2;\n")
        graded(self.root, self.out, q[1], "int unrelated_header_edit();\n")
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
        self.answers["git ls-files"] = (0, "src/game/CFoo.cpp\0", "warning: CRLF will be replaced by LF in x\n")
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
        for name, cmd, _ in finish.gates(finish.Context(self.root, "T", py="PY"), {"tree": ""}):
            self.assertIn([str(x) for x in cmd[1:]], [c[1:] for c in self.calls], name)
        lines = out.splitlines()
        at = next(i for i, x in enumerate(lines) if "log: build/lean/finish/11_gates.log" in x)
        self.assertIn("check: W  0x7100000200  REGRESSION", lines[at + 1])
        self.assertIn("name_check: exit 1", lines[at + 2])
        self.assertIn("--wait", self.calls[self.keys().index("check")])
        self.assertNotIn("--accept", out)
        self.assertFalse((self.out / "pr_body.md").exists())

    def test_new_source_debt_stops_the_gates_and_its_warning_does_not(self):   # owner, 2026-12-14
        self.answers["source_debt"] = (1, "FAIL source debt: new address-named files in src/ or include/ (1):"
                                          " src/game/fn_7100000100.cpp\nFAIL source debt against origin/main\n")
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("source_debt: exit 1", out)
        self.assertIn("FAIL source debt: new address-named files", out)
        self.answers["source_debt"] = (0, "WARNING source debt: +40 placeholder types in src/ and include/ for 2 new"
                                          " matches\n" + PASSING["source_debt"][1])
        code, out = self.finish(start=11)
        self.assertEqual(code, 0, out)
        self.assertIn("WARNING source debt: +40 placeholder types", out)

    def test_a_failing_gate_or_a_busy_check_stops_the_gates(self):   # first review, scenarios 6 and 8
        self.answers["ceiling_check"] = (1, "Traceback (most recent call last):\nboom\n")
        self.answers["check"] = (3, "check.py: build/check/2.1.0/check.lock held by pid 1; gave up\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("ceiling_check: exit 1", out)
        self.assertIn("gave up waiting", out)

    def test_a_gate_without_its_summary_fails(self):
        self.answers["check"] = (0, "garbage\n")
        self.answers["rename_global"] = (0, "nothing\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("check: no summary line", out)
        log = (self.out / "finish" / "11_gates.log").read_text(encoding="utf-8")
        self.assertIn("rename_global: no summary line", log)
        self.assertIn("rename_global", self.state()["steps"]["11"]["line"])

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
        self.assertEqual(self.calls[ks.index("drafts promote")][-5:-2], ["drafts/game/A.cpp", "drafts/game/B.cpp",
                                                                        "--write"])
        self.assertEqual(self.calls[ks.index("drafts promote")][-2:],
                         ["--verdicts", str(self.out / "promote_verdicts.json")])
        # one run judges the registers-only draft before promote, one records the moved file's verdict
        judged = [c for c, k in zip(self.calls, ks) if k == "equiv_test"]
        self.assertEqual(judged[0][-3:-2], ["drafts/game/B.cpp"])
        self.assertEqual(judged[-1][-2:], ["src/game/B.cpp", "--write"])
        self.assertLess(ks.index("equiv_test"), ks.index("drafts promote"))
        self.assertEqual(self.state()["steps"]["8"]["facts"]["moved_proved"], 1)

    def promote_draft(self, rel="drafts/game/B.cpp", text="int f() { return 1; }\n"):
        """A registers-only draft on disk, its row, and a judging stand-in that counts its runs and writes a
        verdict to the --json progress file as equiv_test.py does (`verdict`), then optionally times out."""
        (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.root / rel).write_text(text, encoding="utf-8")
        self.rows = [{"address": "0x7100000200", "file": rel, "difference": "registers or order"}]
        self.answers["drafts promote"] = (0, "not yet  0x7100000200  " + rel + "\n       b: registers or order\n"
                                             "drafts: 0 moved to src/, 0 held,1 not ready\n")
        self.judged = []

        def judge(cmd, verdict="inconclusive", timeout=False):
            if "--write" in cmd:
                return 0, "equiv_test: 0 proved\n"
            self.judged.append(cmd)
            out = Path(cmd[cmd.index("--json") + 1])
            with out.with_suffix(".jsonl").open("a", encoding="utf-8") as fh:
                fh.write(json.dumps({"file": rel, "address": "0x7100000200", "digest": "d1", "verdict": verdict,
                                     "detail": "x"}) + "\n")
            if timeout:
                raise subprocess.TimeoutExpired(cmd, 1)
            return 0, f"{verdict}  0x7100000200  {rel}  x\nequiv_test: 0 proved, 1 cannot be judged\n"
        return judge

    def test_a_rerun_of_promote_reuses_verdicts_for_the_same_text_and_release(self):
        judge = self.promote_draft()
        self.answers["equiv_test"] = judge
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(len(self.judged), 1)
        self.assertEqual(self.state()["steps"]["8"]["facts"]["judged"], 1)
        # the same text, the same tools: the inconclusive draft is not judged again, and promote gets its verdict
        self.finish(start=8)
        self.assertEqual(len(self.judged), 1)
        self.assertEqual(self.state()["steps"]["8"]["facts"]["verdicts_reused"], 1)
        given = json.loads((self.out / "promote_verdicts.json").read_text(encoding="utf-8"))
        self.assertEqual([(o["address"], o["verdict"]) for o in given], [("0x7100000200", "inconclusive")])
        # an edit of the draft, or of a tool, is judged again
        (self.root / "drafts/game/B.cpp").write_text("int f() { return 2; }\n", encoding="utf-8")
        self.finish(start=8)
        self.assertEqual(len(self.judged), 2)
        (self.root / "tools" / "equiv_test.py").write_text("RULES = 99\n", encoding="utf-8")
        self.finish(start=8)
        self.assertEqual(len(self.judged), 3)

    def test_a_header_the_draft_includes_is_part_of_its_text(self):
        judge = self.promote_draft(text='#include "game/A.h"\nint f() { return 1; }\n')
        (self.root / "include" / "game").mkdir(parents=True)
        (self.root / "include" / "game" / "A.h").write_text("struct A { int x; };\n", encoding="utf-8")
        self.answers["equiv_test"] = judge
        self.finish()
        self.finish(start=8)
        self.assertEqual(len(self.judged), 1)
        (self.root / "include" / "game" / "A.h").write_text("struct A { long x; };\n", encoding="utf-8")
        self.finish(start=8)
        self.assertEqual(len(self.judged), 2)

    def test_verdicts_a_timed_out_promote_reached_are_kept_for_the_rerun(self):
        judge = self.promote_draft()
        self.answers["equiv_test"] = lambda cmd: judge(cmd, timeout=True)
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 8))
        self.assertIn("ran past its 60 minutes", out)
        self.assertEqual(len(self.judged), 1)
        self.answers["equiv_test"] = judge
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(len(self.judged), 1)   # the verdict reached before the stop was taken, not judged again
        self.assertEqual(self.state()["steps"]["8"]["facts"]["verdicts_reused"], 1)

    def test_a_reused_proved_verdict_still_goes_through_promote_s_digest_check(self):
        judge = self.promote_draft()
        self.answers["equiv_test"] = lambda cmd: judge(cmd, verdict="proved")
        self.finish()
        self.finish(start=8)
        self.assertEqual(len(self.judged), 1)
        ks = self.keys()
        self.assertIn("--verdicts", self.calls[ks.index("drafts promote")])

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
        self.answers["equiv_test"] = (0, "proved  0x7100000200  drafts/b.cpp  walk\nequiv_test: 1 proved\n")
        self.answers["drafts promote"] = (0, "moved 7100000200 src/game/b.cpp\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("drafts.py promote printed no summary line", out)
        writes = lambda: [c for c, k in zip(self.calls, self.keys()) if k == "equiv_test" and "--write" in c]
        self.assertEqual(writes(), [])
        self.answers["drafts promote"] = (0, "moved 7100000200 src/game/b.cpp\ndrafts: 1 moved to src/, 0 held,0 not "
                                             "ready\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("says 1 moved but 0", out)
        self.assertEqual(writes(), [])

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
        self.answers["git status"] = (0, " M data/names.csv\0 M tools/batch/lean/usage.py\0")
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("differ from HEAD", out)
        self.assertEqual(self.tools(), [])

    def test_the_guard_covers_every_tool_a_step_runs(self):
        self.assertEqual(finish.GUARDED, ("tools/",))   # every tool and what it imports, tracked or not
        for name, path in finish.TOOLS.items():
            self.assertTrue(path.startswith("tools/"), name)
        for name, cmd, _ in finish.gates(finish.Context(ROOT, "T", py="PY"), {}):
            if cmd[1] != "-m":
                self.assertIn(Path(cmd[1]).relative_to(ROOT).as_posix(), finish.TOOLS.values(), name)

    def test_the_body_is_not_written_when_git_fails_on_the_base(self):
        self.answers["git ls-tree"] = (128, "", "fatal: bad ref\n")
        code, out = self.finish()
        self.assertNotEqual(code, 0)
        self.assertIn("fatal: bad ref", out)
        self.assertFalse((self.out / "pr_body.md").exists())


# CI's gates (.github/workflows/build.yml, policy.yml and check-local.yml) that step 11 does not run, each with why.
# Also not run, though its first argument is: check-local's `fnlist_check.py --version 2.1.0 --derived` (it
# regenerates the list from the Ghidra export, which only the self-hosted runner has; --version alone, run here,
# compares data/functions/ with the dump).
NOT_IN_STEP_11 = {
    ("equiv_audit.py", "pr-rows"): "needs the pull request (its label, its runs); step 11 counts the same claim rows "
                                   "(equiv_audit.py changed) against the same CAP",
    ("equiv_audit.py", "run"): "re-judges the changed rows with the P-code cache of the self-hosted runner; step 8 "
                               "wrote their verdicts and check.py fails a stale one (EQUIV)",
    ("changed_paths.py", "list"): "decides which jobs run from the pull request's changed paths, not a gate",
    ("changed_paths.py", "match"): "decides which jobs run from the pull request's changed paths, not a gate",
    ("changed_paths.py", "count"): "decides which jobs run from the pull request's changed paths, not a gate",
    ("changed_paths.py", "inputs"): "the cache key of a recorded pass, not a gate",
    ("ci_records.py", "have"): "asks the self-hosted runner's ledger whether a slow step already passed with the "
                               "inputs it has now; it decides whether that step runs, not a gate",
    ("ci_records.py", "record"): "writes that ledger after a step passed, not a gate",
    ("ci_records.py", "judged"): "takes the verdict rows the runner already judged again out of the lists the "
                                 "re-judge reads, not a gate",
    ("daily.py", "--ref"): "the daily record, a report (`continue-on-error`), not a gate",
    ("fetch_toolchains.py", "9.0.1"): "toolchain setup, not a gate",
    ("fetch_sources.py", "libcxx-9.0.1.src"): "toolchain setup, not a gate",
    ("drafts.py", "build-check"): "a report: it exits 0 whatever it finds",
    ("check.py", "--compile-only"): "check.py --update, step 11's first gate, compiles every source and more",
    ("status_card.py", "--summary"): "a report that never fails the job (`|| echo`)",
    ("tu_status.py", "--summary"): "a report that never fails the job (`|| echo`)",
    ("tu_status.py", "--check"): "a notice that never fails the job (`|| echo`)",
    # 2026-12-14, the CI cuts: whole-tree gates a run's change cannot move, or that CI repeats anyway
    ("-m", "unittest"): "finish refuses to run while tools/ differs from HEAD, so a run cannot change what they test",
    ("gen_commands.py", "--check"): "reads the tools' docstrings, which a run cannot change",
    ("policy_check.py", ""): "the whole tree; --tree, --base and --commits here cover what the run changes",
    ("fakematch.py", "--unset"): "step 9 runs it on the run's sources; CI runs it on the whole tree",
    ("port_sweep.py", "--version"): "a whole-tree x86-64 compile; CI's compile job runs it on every pull request",
    ("one_definition.py", "--jobs"): "a whole-tree x86-64 compile; CI runs it on main and nightly",
    ("one_definition.py", "--base"): "its known list, which a run does not write; CI runs it on main and nightly",
    ("abi_facts.py", "--version"): "reads the dump, the Ghidra export and tools only, none of which a run changes",
    ("unflippable.py", "--version"): "data/unflippable_branches.csv and the dump, which a run does not write",
    ("gen_vtable_classes.py", "--version"): "the dump and data a run does not write; CI runs it",
    ("gen_classes.py", "--check"): "the reflected headers and their tables, which a run does not write",
    ("doc_sizes.py", "--check"): "the documents a session reads first, which a run does not write",
    ("doc_sizes.py", "--summary"): "a report in the job summary that never fails (friction audit A68)",
    ("documented_unknowns.py", "--check"): "CI runs it on main and nightly (it never failed a pull request)",
}


def ci_gates() -> set[tuple[str, str]]:
    """(tool, first argument) of every command the three workflows run."""
    ci = set()
    for wf in ("build.yml", "policy.yml", "check-local.yml"):
        text = (ROOT / ".github" / "workflows" / wf).read_text(encoding="utf-8")
        for line in text.splitlines():
            if line.lstrip().startswith("#"):
                continue
            # `python`, `python3`, and check-local's PowerShell `& $py` and `"$py`"`
            for m in re.finditer(r"(?:\bpython3?|\$py`?\"?)\s+(-m\s+unittest|tools/[\w/]+\.py)"
                                 r"(?:[ \t]+([^\s|;&>`]+))?", line):
                tool = "-m" if m.group(1).startswith("-m") else Path(m.group(1)).name
                first = "unittest" if tool == "-m" else (m.group(2) or "").strip("\"'")
                ci.add((tool, first))
    return ci


# Step 11's gates that no workflow runs in that form, each with why.
LOCAL_ONLY = {
    ("policy_check.py", "--tree"): "the tree step 12 would commit, untracked files included: CI has the commit and runs "
                                   "policy_check.py on its tree, --base and --commits",
    ("fakematch.py", "--ratchet"): "CI dropped it (friction audit A61, 2026-12-15); step 11 drops it with the lean "
                                   "kit's own change",
}


class Workflows(unittest.TestCase):
    """Since 2026-12-14 (the CI cuts) step 11 runs a subset of CI's gates: the ones scoped to the run's change. A gate
    here that CI lacks would stop a batch on something CI never checks."""

    def mine(self) -> set[tuple[str, str]]:
        found = {(Path(cmd[1]).name if cmd[1] != "-m" else "-m", cmd[2] if len(cmd) > 2 else "")
                 for _, cmd, _ in finish.gates(finish.Context(ROOT, "T", py="PY"), {})}
        return found | {("check.py", "--version")}

    def test_every_gate_of_step_11_is_a_ci_gate(self):
        ci = ci_gates()
        for gate in (("lost_matches.py", "--base"), ("abi_facts.py", "--version"), ("equiv_audit.py", "pr-rows"),
                     ("gen_vtable_classes.py", "--version")):
            self.assertIn(gate, ci)   # each workflow was read
        extra = sorted(self.mine() - ci - set(LOCAL_ONLY))
        self.assertEqual(extra, [], "step 11 gates that no workflow runs (or list them in LOCAL_ONLY with why)")

    def test_every_ci_gate_left_out_of_step_11_says_why(self):
        missing = sorted(ci_gates() - self.mine() - set(NOT_IN_STEP_11))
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
            answers = {"merge-base": "abc\n", "diff": "src/game/A.cpp\0src/reflection/R.cpp\0src/gone.cpp\0",
                       "ls-files": "src/game/B.cpp\0"}
            calls = []

            def runner(cmd, root, timeout=None, env=None):
                calls.append(cmd)
                return 0, answers[cmd[1]]
            c = finish.Context(root, "T", base="origin/main", runner=runner)
            self.assertEqual(finish.run_sources(c, finish.Step(c, 9, {})), ["src/game/A.cpp", "src/game/B.cpp"])
            self.assertIn("abc", calls[1])   # against the merge base, so main's own changes are not the run's

    def test_the_stop_line_in_the_body(self):
        f = finish.stop_line_lines
        mine = {"run": 7, "waves": 3, "halted": 0, "past_stop_line": 0}
        unknown = f({"started": 7}, {"known": False}, mine, 1, 5.0)[0]
        self.assertIn("cost not known", unknown)
        self.assertIn("$5.00 per matched KB (coord.py's default)", unknown)
        self.assertIn("Wave did not halt at it (3 waves recorded)", unknown)
        self.assertIn("past the stop line: not known", unknown)
        cfg = {"stop_usd_per_kb": 4, "started": 7}
        over = f(cfg, {"known": True, "usd_per_kb": 6.5, "usd": 10}, mine, 1, 5.0)[0]
        self.assertIn("$6.50 per matched KB", over)
        self.assertIn("past the stop line: yes", over)
        self.assertIn("past the stop line: no", f(cfg, {"known": True, "usd_per_kb": 3.0}, mine, 1, 5.0)[0])
        self.assertIn("past the stop line: yes (nothing matched)", f({}, {"known": False}, {}, 0, 5.0)[0])
        halted = f(cfg, {"known": True, "usd_per_kb": 3.0}, {**mine, "halted": 1, "last_halt": "STOP"}, 1, 5.0)[0]
        self.assertIn("halted at the stop line 1 time", halted)
        self.assertIn("past the stop line: yes", halted)
        self.assertIn("went on past it", f(cfg, {"known": False}, {**mine, "past_stop_line": 2}, 1, 5.0)[0])

    def test_n08_n09_no_record_of_this_run_is_not_known_never_no_halt(self):
        f = finish.stop_line_lines
        cfg = {"stop_usd_per_kb": 5.0, "started": 99}
        for record in ({}, {"halted": 2, "last_halt": "STOP LINE: old run"},           # N09, the round-2 form
                       {"run": 98, "halted": 2, "last_halt": "STOP LINE: old run"}):  # N08, the previous run's
            line = f(cfg, {"known": True, "usd_per_kb": 4.0}, record, 3, 5.0)[0]
            self.assertIn("not known whether wave halted at the stop line", line)
            self.assertNotIn("halted at the stop line 2", line)
            self.assertNotIn("No halt", line)

    def test_n10_past_stop_line_under_the_line_is_not_past_it(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            coord.note_stop_line(5, None, True, out)               # --past-stop-line while under the line
            rec = json.loads((out / "stop_line.json").read_text(encoding="utf-8"))
            self.assertEqual(rec, {"run": 5, "waves": 1, "halted": 0, "past_stop_line": 0})
            line = finish.stop_line_lines({"stop_usd_per_kb": 5.0, "started": 5}, {"known": True, "usd_per_kb": 2.0},
                                          rec, 3, 5.0)[0]
            self.assertIn("Ended past the stop line: no", line)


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
        self.assertIn("Stop line: $5.00 per matched KB (coord.py's default). Waves: not known whether wave halted at the "
                      "stop line (build/lean/stop_line.json has no record of this run). Figure after land: $2.00 per "
                      "matched KB. Ended past the stop line: no.", body)
        self.assertIn("RECOVERED 0x7100000200", body)
        self.assertIn("REQUEUED 0x7100000200", body)
        self.assertIn("every match came by attempt 2 of 3: try `prepare.py --budget 2`", body)
        self.assertIn("- [ ] No game data.", body)
        self.assertIn("## Cost\n\nCost: the session line\n", body)
        self.assertLess(body.index("## Cost"), body.index("## Checklist"))
        self.assertNotIn("<!--", body)
        self.assertIn("on this branch", body)

    def test_the_body_names_the_escalation_line_among_the_setup(self):
        (self.out / "config.json").write_text(json.dumps(
            {"model": "sonnet", "budget": 3, "escalate": {"at": 80.0, "budget": 2}}), encoding="utf-8")
        q = [{"addr": "7100000100", "size": 512, "status": "matched", "tier": "small", "prior": None,
              "attempts": [{"model": "sonnet", "outcome": "match", "graded": [100], "matched_on": 1}]}]
        (self.out / "queue.json").write_text(json.dumps(q), encoding="utf-8")
        self.cost = {"known": True, "usd_per_kb": 2.0, "usd": 1.0, "lines": ["usage line"]}
        code, _ = self.finish(stats=coord.stats_data)
        self.assertEqual(code, 0)
        self.assertIn("Lean run `T`: 1 functions queued (model sonnet, budget 3, escalate at 80% to opus, budget 2);",
                      self.body())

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

    def test_wave_s_stop_line_record_is_kept_by_run(self):
        with tempfile.TemporaryDirectory() as tmp:
            out = Path(tmp)
            (out / "stop_line.json").write_text(json.dumps({"halted": 4}), encoding="utf-8")   # an older form
            coord.note_stop_line(1, "STOP LINE: over", False, out)
            coord.note_stop_line(1, None, False, out)
            coord.note_stop_line(1, "STOP LINE: past", True, out)   # --past-stop-line where the line halts
            coord.note_stop_line(1, None, True, out)                # --past-stop-line under the line
            rec = json.loads((out / "stop_line.json").read_text(encoding="utf-8"))
            self.assertEqual(rec, {"run": 1, "waves": 4, "halted": 1, "past_stop_line": 1,
                                   "last_halt": "STOP LINE: past"})
            coord.note_stop_line(2, None, False, out)   # the next run starts its own record
            self.assertEqual(json.loads((out / "stop_line.json").read_text(encoding="utf-8")),
                             {"run": 2, "waves": 1, "halted": 0, "past_stop_line": 0})

    def test_try_py_keeps_the_hash_of_the_text_it_graded_last(self):
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            (root / "src").mkdir()
            (root / "src" / "A.cpp").write_bytes(b"int w;\n")
            state = {}
            with mock.patch.object(trymod, "ROOT", root):
                trymod.note_text(state, str(root / "src" / "A.cpp"), 7)
            self.assertEqual(state, {"file": "src/A.cpp", "started": 7,
                                     "last_sha": hashlib.sha256(b"int w;\n").hexdigest()})

    def test_try_py_hashes_the_text_before_trymatch_grades_it(self):
        """An edit made while trymatch builds is not the graded text: last_sha is the bytes as they were when the
        build started, and the record names this run (config.json `started`)."""
        with tempfile.TemporaryDirectory() as tmp:
            root = Path(tmp)
            out = root / "build" / "lean"
            out.mkdir(parents=True)
            src = root / "src" / "game" / "CFoo_Get_l000100.cpp"
            src.parent.mkdir(parents=True)
            src.write_bytes(b"int graded;\n")
            (out / "config.json").write_text('{"started": 7}', encoding="utf-8")
            (out / "queue.json").write_text(json.dumps([{"addr": "7100000100", "size": 200, "status": "running",
                                                         "budget": 3, "attempts": [], "file": "src/game/x.cpp"}]),
                                            encoding="utf-8")

            def trymatch(cmd, **kw):
                src.write_bytes(b"int edited_while_it_built;\n")
                return mock.Mock(returncode=1, stderr="", stdout="  87.5%  0x7100000100  fn_7100000100  orig 200 B, "
                                 "ours 204 B, 6 differing insns\n  KIND   registers\n0/1 functions match\n")

            with mock.patch.object(trymod, "ROOT", root), mock.patch.object(trymod, "OUT", out), \
                    mock.patch.object(trymod.subprocess, "run", trymatch), \
                    mock.patch.object(trymod, "verifier_refusal", lambda: None), \
                    mock.patch.object(trymod.sys, "argv", ["try.py", str(src)]), \
                    contextlib.redirect_stdout(io.StringIO()):
                trymod.main()
            state = json.loads((out / "attempts" / "7100000100.json").read_text(encoding="utf-8"))
            self.assertEqual((state["last_sha"], state["started"], state["file"]),
                             (hashlib.sha256(b"int graded;\n").hexdigest(), 7, "src/game/CFoo_Get_l000100.cpp"))

    def test_land_and_file_leave_this_run_s_own_entries_to_be_run_again(self):
        e = {"addr": "7100000100", "landed_by": "T", "filed_by": "T"}
        self.assertIsNone(coord.earlier_run(e, "landed_by", "T", {}))
        self.assertIsNone(coord.earlier_run(e, "filed_by", "T", {}))


if __name__ == "__main__":
    unittest.main()
