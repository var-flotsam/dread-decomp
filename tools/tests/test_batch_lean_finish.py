"""tools/batch/lean/finish.py (coord.py finish and body): steps 5 to 11 in order, byte matches first, a stop only
where a person must look, a log per step, a resume at the stopped step, --from (no --accept: step 10's leftovers are
a report), fail-closed reading of every tool's output, the last mile on a real git repository, the guard, and the
final pull request body (stand-ins for the tools; no game data)."""
import contextlib
import hashlib
import io
import importlib.util
import json
import os
import shutil
import subprocess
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
    """A stand-in command's name: `git <sub>`, `coord land`, `drafts promote`, `equiv_test --write`, ..."""
    if cmd[0] == "git":
        args = list(cmd[1:])
        while args and args[0] == "-c":
            args = args[2:]
        return f"git {args[0]}"
    name = Path(cmd[1]).stem
    if name == "coord":
        return f"coord {cmd[2]}"
    if name == "drafts":
        return f"drafts {cmd[4]}"
    if name == "fakematch":
        return f"fakematch {cmd[2]}"
    if name == "equiv_test":
        for flag in ("--prune", "--prove-only", "--write"):
            if flag in cmd:
                return f"equiv_test {flag}"
    return name


IN_PROGRESS = "".join(f"no/{n}\n" for n in finish.IN_PROGRESS)
CSV = ("address,size,name,name_source,subsystem,status\n0x7100000100,100,a,inferred,x,O\n"
       "0x7100000200,300,b,inferred,x,U\n0x7100000300,50,c,library,x,L\n")
PASSING = {   # key -> (exit, output) of a run where every step passes; a callable gets the command
    "coord land": (0, "2 matching files staged; nothing is committed\n"),
    "coord file": (0, "3 drafts filed (T); 1 registers-only, listed in build/lean/registers.txt\n"),
    "git merge-base": (0, "abc123\n"),
    "git rev-parse": lambda cmd: (0, "build/no-index\n" if "index" in cmd else IN_PROGRESS),
    "git status": (0, ""),
    "git write-tree": (0, "tree1\n"),
    "git cat-file": (1, ""),
    "git ls-tree": (0, "data/functions/main_00.csv\n"),
    "git show": (0, CSV),
    "permute": (0, "permute: 1 functions tried, 0 matched, 0 closer\n"),
    "drafts grade": (0, "drafts: 2 graded, 0 differ from their row\n"),
    "fakematch --list": (0, ""),
    "decl_plan": (0, "plan: 0 symbols, 0 local copies, 0 headers\n"),
    "check": (0, "O  0x7100000100  100  a\n1 functions in src/: O 1\n"),
    "lost_matches": (0, "no matched function lost against origin/main (0 allowed demotion(s))\n"),
    "policy_check": (0, "policy: 3 files of tree tree1 changed since origin/main checked, 0 problems\n"),
    "decl_check": (0, "PASS decl_check: vs origin/main: no conflict new, 0 copies reported; conflicting 0 -> 0\n"),
    "struct_check": (0, "PASS struct_check: 0 names with more different definitions than at origin/main\n"),
    "equiv_test --prune": (0, "equiv_test --prune: 1 rows pruned\n"),
}
GATES = ["check", "lost_matches", "policy_check", "decl_check", "struct_check"]   # step 11's, in order
FULL = ["coord land", "coord file", "decl_plan", *GATES]


def row(addr, rel, difference):
    return {"address": f"0x{addr:x}", "file": rel, "difference": difference, "from": "T"}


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
        (self.root / "data" / "functions" / "main_00.csv").write_text(CSV, encoding="utf-8")
        self.calls = []
        self.answers = dict(PASSING)
        self.answers.update({"drafts promote": self.promote, "drafts add": self.add,
                             "equiv_test --prove-only": self.prove, "equiv_test --write": self.write,
                             "fakematch --unset": self.unset_ok})
        self.rows = []
        self.proofs = {}       # draft file -> --prove-only verdict (proved by default)
        self.recorded = {}     # src file -> --write verdict (proved by default)
        self.timeouts = set()  # keys whose command runs past its time

    # --- the stand-ins -------------------------------------------------------------------------------------------

    def runner(self, cmd, root, timeout=None, env=None):
        self.calls.append(cmd)
        k = key(cmd)
        if k in self.timeouts:
            raise subprocess.TimeoutExpired(cmd, timeout or 0)
        a = self.answers.get(k, (0, ""))
        return a(cmd) if callable(a) else a

    def address(self, rel):
        return next(int(r["address"], 16) for r in self.rows if r["file"] == rel)

    def promote(self, cmd):
        """drafts.py promote --write --verdicts: a matching draft moves; a registers-only one only with a `proved`
        verdict for its address in the verdicts file."""
        files = cmd[cmd.index("promote") + 1:cmd.index("--write")]
        given = json.loads(Path(cmd[cmd.index("--verdicts") + 1]).read_text(encoding="utf-8"))
        proved = {v["address"] for v in given if v.get("verdict") == "proved"}
        out, moved, held = [], 0, 0
        for f in files:
            r = next(r for r in self.rows if r["file"] == f)
            if r["difference"] == "match" or f"{int(r['address'], 16):#x}" in proved:
                out.append(f"moved  {r['address']}  {f.replace('drafts/', 'src/')}")
                moved += 1
            else:
                out.append(f"held   {r['address']}  {f}  not proved")
                held += 1
        return 0, "\n".join(out + [f"drafts: {moved} moved to src/, {held} held (their rows say why), 0 not ready"])

    def prove(self, cmd):
        files = cmd[cmd.index("2.1.0") + 1:cmd.index("--prove-only")]
        found = [{"file": f, "address": f"{self.address(f):#x}", "verdict": self.proofs.get(f, "proved")}
                 for f in files]
        Path(cmd[cmd.index("--json") + 1]).write_text(json.dumps(found), encoding="utf-8")
        n = sum(1 for x in found if x["verdict"] == "proved")
        return (0 if n == len(found) else 1), f"equiv_test: {n} proved, {len(found) - n} not\n"

    def write(self, cmd):
        files = cmd[cmd.index("2.1.0") + 1:cmd.index("--write")]
        lines = [f"{self.recorded.get(f, 'proved'):13} {self.address(f.replace('src/', 'drafts/')):#12x}  {f}  x"
                 for f in files]
        n = sum(1 for f in files if self.recorded.get(f, "proved") == "proved")
        return (0 if n == len(files) else 1), "\n".join(lines + [f"equiv_test: {n} proved"]) + "\n"

    def add(self, cmd):
        if "--remove" in cmd:
            (self.root / cmd[5]).unlink(missing_ok=True)
        return 0, "drafts: 1 added\n"

    @staticmethod
    def unset_ok(cmd):
        n = len([x for x in cmd if x.startswith("src/")])
        return 0, f"{n} files: 0 reads of a variable that is not set, in 0 files\n"

    # --- running finish --------------------------------------------------------------------------------------------

    def finish(self, start=None, stats=None, back=True, base="origin/main"):
        self.calls.clear()
        c = finish.Context(self.root, "T", base=base, runner=self.runner, py="PY")
        with contextlib.redirect_stdout(io.StringIO()) as out, \
                mock.patch.object(finish, "run_drafts", lambda c: list(self.rows)), \
                mock.patch.object(finish, "equiv_release", lambda root: "release-1"):
            code = finish.finish(c, start, stats or (lambda q: {}), workers_back=back)
        self.last = out.getvalue()
        return code, self.last

    def keys(self):
        return [key(c) for c in self.calls]

    def tools(self):
        """The commands run that are not git."""
        return [k for k in self.keys() if not k.startswith("git ")]

    def state(self):
        return json.loads((self.out / "finish.json").read_text(encoding="utf-8"))

    def facts(self, n):
        return self.state()["steps"][str(n)]["facts"]

    def body(self):
        p = self.out / "pr_body.md"
        return p.read_text(encoding="utf-8") if p.exists() else ""

    def queue(self, q):
        (self.out / "queue.json").write_text(json.dumps(q), encoding="utf-8")

    def source(self, rel="src/game/A.cpp", text="int x;\n", untracked=True):
        (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.root / rel).write_text(text, encoding="utf-8")
        if untracked:
            self.answers["git ls-files"] = (0, rel + "\0")

    def draft(self, addr, rel, difference):
        (self.root / rel).parent.mkdir(parents=True, exist_ok=True)
        (self.root / rel).write_text(f"int f_{addr:x};\n", encoding="utf-8")
        self.rows.append(row(addr, rel, difference))


class Order(Base):
    def test_every_step_runs_in_order_and_the_body_is_written(self):
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertEqual(self.tools(), FULL)
        self.assertEqual(self.state()["passed"], list(finish.STEPS))
        for n in finish.STEPS:
            self.assertTrue(finish.log_path(finish.Context(self.root, "T"), n).exists())
        self.assertIn("Pull request body: build/lean/pr_body.md (final as written)", out)
        self.assertNotIn("fingerprint", json.dumps(self.state()))

    def test_steps_5_and_6_need_every_worker_back(self):
        code, out = self.finish(back=False)
        self.assertEqual(code, 1)
        self.assertIn("--all-workers-back", out)
        self.assertEqual(self.tools(), [])

    def test_a_rerun_after_every_step_passed_runs_nothing_and_writes_the_body(self):
        self.assertEqual(self.finish()[0], 0)
        (self.out / "pr_body.md").unlink()
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (0, []))
        self.assertIn("nothing run (--from N runs a step again)", out)
        self.assertTrue(self.body())

    def test_from_runs_a_step_and_the_ones_after_it_again(self):
        self.assertEqual(self.finish()[0], 0)
        code, out = self.finish(start=9)
        self.assertEqual(code, 0, out)
        self.assertEqual(self.tools(), ["decl_plan", *GATES])

    def test_from_cannot_skip_a_step_that_did_not_pass(self):
        code, out = self.finish(start=9)
        self.assertEqual(code, 1)
        self.assertIn("--from 9 would skip step 5", out)

    def test_an_older_record_s_fingerprint_is_dropped(self):
        (self.out / "finish.json").write_text(json.dumps({"tag": "T", "steps": {}, "passed": [5, 6],
                                                          "fingerprint": {"tree": "x"}, "context": {}}),
                                              encoding="utf-8")
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.tools(), FULL[2:])   # it went on at step 7, with no rerun for the tree
        self.assertNotIn("fingerprint", self.state())


class Stops(Base):
    def stop(self, k, answer, step):
        self.answers[k] = answer
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn(f"STOPPED at step {step}", out)
        self.assertEqual(self.state()["next"], step)
        return out

    def test_land_s_declaration_problems_stop_and_the_run_resumes_there(self):
        out = self.stop("coord land", (1, "src/a.cpp: fn_1 declared twice\ndeclfile: 1 problems\n"
                                         "declaration problems: fix them\n"), 5)
        self.assertIn("declared twice", out)
        self.answers["coord land"] = PASSING["coord land"]
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.tools()[0], "coord land")

    def test_a_missing_match_stops(self):
        out = self.stop("coord land", (0, "MISSING src/game/A.cpp\n1 matching files staged; nothing is committed\n"),
                        5)
        self.assertIn("MISSING", out)

    def test_a_changed_tool_refuses_land(self):
        out = self.stop("coord land", (1, "TOOLS CHANGED: nothing graded or landed.\n  tools/check.py\n"), 5)
        self.assertIn("TOOLS CHANGED", out)

    def test_filing_failed_is_a_note_not_a_stop(self):
        self.answers["coord file"] = (0, "FILING FAILED 0x7100000200: the text does not compile when filed\n"
                                         "3 drafts filed (T); 1 registers-only, listed in build/lean/registers.txt\n"
                                         "FILING FAILED: 1 draft did not compile when filed\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("1 draft did not compile when filed (FILING FAILED)", out)
        self.assertEqual(len(self.facts(6)["filing_failed"]), 1)
        self.assertIn("1 draft did not compile when filed", self.body())

    def test_a_refused_worker_file_stops_at_file(self):
        self.stop("coord file", (0, "REFUSED src/elsewhere/x.cpp: not in the job's folder\n"
                                    "3 drafts filed (T); 1 registers-only\n"), 6)

    def test_output_without_its_summary_stops(self):
        out = self.stop("coord file", (0, "something else\n"), 6)
        self.assertIn("printed no summary line", out)

    def test_what_hub_migrate_leaves_is_a_report_and_never_a_stop(self):
        """Decision 5 (2026-12-15, "split"): LEFT, UNDONE, SKIP, BROKEN and ABORT go into the body."""
        folder = self.root / "build" / "decl_plans"
        folder.mkdir(parents=True)
        (folder / "chunk_1.tsv").write_text("fn_1\tinclude/game/A.h\n", encoding="utf-8")
        self.answers["decl_plan"] = (0, "plan: 2 symbols, 2 local copies, 1 headers\n")
        for code, lines in ((1, ["  LEFT  src/game/A.cpp  keeps its own declaration next to the header's"]),
                            (1, ["  UNDONE  src/game/B.cpp  the header edit it relies on went back"]),
                            (2, ["SKIP fn_2: include/game/A.h does not declare it; give a declaration in the plan"]),
                            (0, ["  BROKEN  src/game/C.cpp  does not compile before the edit: x"]),
                            (1, ["  ABORT  files differ that no symbol's edit reaches: src/game/D.cpp",
                                 "  UNDONE  fn_1  its header edits change src/game/D.cpp"])):
            with self.subTest(lines=lines):
                (self.out / "finish.json").unlink(missing_ok=True)
                self.answers["hub_migrate"] = (code, "\n".join(lines) + "\n  1 rebuild round(s)\n")
                code_, out = self.finish()
                self.assertEqual(code_, 0, out)
                self.assertNotIn("STOPPED", out)
                self.assertEqual(self.facts(10)["report"], [f"chunk_1.tsv: {x.strip()}" for x in lines])
                self.assertIn(f"left where it is (a report, decision 5): chunk_1.tsv: {lines[0].strip()}", out)
                # step 11 ran every gate on the tree with the copy left in it: decl_check.py --conflicts fails a
                # conflicting declaration only, so a copy is never a stop there either
                self.assertEqual(self.tools()[-5:], GATES)
                body = self.body()
                self.assertIn(f"- Declarations left where they are ({len(lines)};", body)
                self.assertIn(f"  - `chunk_1.tsv: {lines[0].strip()}`", body)

    def test_a_failure_that_names_nothing_left_still_stops(self):
        folder = self.root / "build" / "decl_plans"
        folder.mkdir(parents=True)
        (folder / "chunk_1.tsv").write_text("fn_1\tinclude/game/A.h\n", encoding="utf-8")
        self.answers["decl_plan"] = (0, "plan: 1 symbols, 1 local copies, 1 headers\n")
        out = self.stop("hub_migrate", (1, "something went wrong\n  1 rebuild round(s)\n"), 10)
        self.assertIn("named nothing it left", out)
        out = self.stop("hub_migrate", (1, "  LEFT  src/game/A.cpp  x\n"), 10)   # no summary line: not read
        self.assertIn("printed no summary line", out)

    def test_a_gate_stop_offers_no_way_past(self):
        out = self.stop("lost_matches", (1, "LOST 0x7100000100\n"), 11)
        self.assertNotIn("--accept", out)
        self.assertEqual(self.state()["stopped"], {"step": 11})

    def test_accept_is_gone(self):
        # Any spelling of --accept exits with the reason before a step runs: step 10's leftovers are a report since
        # decision 5, and no other stop could ever be accepted.
        for spelling in (["--accept", "10"], ["--accept=10"], ["--accept", "11"], ["--accept=11"]):
            with self.subTest(spelling=spelling), mock.patch.object(finish, "ROOT", self.root), \
                    self.assertRaises(SystemExit) as e:
                finish.main(["finish", "--tag", "T", "--all-workers-back", *spelling])
            self.assertIn("there is no --accept", str(e.exception))
            self.assertIn("decision 5", str(e.exception))

    def test_every_gate_runs_and_the_stop_names_each(self):
        self.answers["check"] = (1, "REGRESSION 0x7100000100\n1 functions in src/: O 0\n")
        self.answers["struct_check"] = (1, "WORSE  CFoo\nFAIL struct_check: 1 names with more different "
                                           "definitions than at origin/main\n")
        out = self.stop("policy_check", (1, "policy: src/a.cpp: a home path\n"), 11)
        self.assertEqual(self.tools()[-5:], GATES)
        self.assertIn("3 gates failed: check, policy_check --tree, struct_check", out)
        self.assertIn("struct_check: WORSE  CFoo", out)

    def test_a_gate_without_its_summary_fails(self):
        out = self.stop("lost_matches", (0, "\n"), 11)
        self.assertIn("no summary line", out)

    def test_a_step_past_its_time_stops(self):
        with mock.patch.object(finish, "DEFAULT_MINUTES", 0):
            code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("ran past its 0 minutes", out)


class Gates(Base):
    def test_the_gates_that_keep_a_match_honest_and_the_declaration_gates_run(self):
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.tools()[-5:], GATES)
        policy = next(c for c in self.calls if key(c) == "policy_check")
        self.assertEqual(policy[2:], ["--tree", "tree1", "--against", "origin/main"])
        # decision 5 (2026-12-15, "split"): the conflicting-declaration gate and struct_check; copies are CI's report
        self.assertEqual(next(c for c in self.calls if key(c) == "decl_check")[2:],
                         ["--conflicts", "--base", "origin/main"])
        self.assertEqual(next(c for c in self.calls if key(c) == "struct_check")[2:], ["--base", "origin/main"])
        for gone in ("fakematch --ratchet", "fnlist_check", "source_debt", "equiv_audit", "name_check", "rename",
                     "family_read"):
            self.assertNotIn(gone, self.tools())

    def test_a_declaration_gate_that_fails_or_is_not_read_stops(self):
        for gate, answer, shown in (("decl_check", (1, "CONFLICT decl_check: conflicting symbols 0 -> 1\nFAIL "
                                                       "decl_check: vs origin/main: 1 conflicts new\n"), "exit 1"),
                                    ("decl_check", (0, "REPORT decl_check: vs origin/main: 0 conflicts\n"),
                                     "no summary line"),
                                    ("decl_check", (0, "something else\n"), "no summary line"),
                                    ("struct_check", (0, "FAIL struct_check: 1 names\n"), "no summary line")):
            name = "decl_check --conflicts" if gate == "decl_check" else gate
            with self.subTest(gate=gate, answer=answer):
                (self.out / "finish.json").unlink(missing_ok=True)
                self.answers[gate] = answer
                try:
                    code, out = self.finish()
                finally:
                    self.answers[gate] = PASSING[gate]
                self.assertEqual(code, 2, out)
                self.assertIn(f"1 gate failed: {name}\n", out)
                self.assertIn(f"{name}: {shown}", out)

    def test_equiv_prune_lines_are_pruned_and_check_is_not_run_again(self):
        self.answers["check"] = (0, "EQUIV-PRUNE 0x7100000100 matches now\n1 functions in src/: O 1\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.tools()[-6:], ["check", "equiv_test --prune", *GATES[1:]])
        self.assertEqual(self.facts(11)["pruned"], 1)

    def test_a_check_busy_on_the_shared_lock_stops(self):
        self.answers["check"] = (3, "")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("gave up waiting", out)

    WARNINGS = ("REFS  0x7100000200  fn_7100000200: calls fn_1 where the original calls fn_2\n"
                "REFS  0x7100000200  fn_7100000200: refers to g_x, which the original does not\n"
                "1 wrong addresses in non-matching functions (a warning: ...)\n"
                "EQUIV-STALE  0x7100000400  its status is M, not m: the verdict belongs to other code\n"
                "EQUIV-DEMOTE  0x7100000300  its code changed since it was judged `proved`: written `stale`\n"
                "1 rows of data/equivalence.csv judged other code (1 written `stale`, ...)\n")

    def test_the_warnings_pass_and_are_named_in_the_line_the_notes_and_the_body(self):
        # (since 2026-12-15 they fail nothing: a batch must not lose a done function without a word)
        self.answers["check"] = (0, self.WARNINGS + "1 functions in src/: O 1\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        line = next(x for x in out.splitlines() if x.lstrip().startswith("11 gates"))
        self.assertIn("DEMOTED 1 verdict row to `stale` (0x7100000300)", line)
        self.assertIn("commit data/equivalence.csv", line)
        self.assertIn("REFERENCES TO CHECK in 1 function (0x7100000200)", line)
        self.assertIn("1 EQUIV-STALE line", line)
        for shown in ("EQUIV-DEMOTE  0x7100000300", "REFS  0x7100000200  fn_7100000200: refers to g_x",
                      "EQUIV-STALE  0x7100000400"):
            self.assertIn(shown, out)   # (the lines themselves, under the step's line)
        f = self.facts(11)
        self.assertEqual((f["demoted"], f["equiv_stale"], len(f["refs"])), (["0x7100000300"], ["0x7100000400"], 2))
        body = self.body()
        self.assertIn("### Demoted", body)
        self.assertRegex(body, r"(?s)### Demoted\n\n.*`stale`.*0x7100000300\.")
        self.assertIn("### References to check", body)
        self.assertIn("- `REFS  0x7100000200  fn_7100000200: calls fn_1 where the original calls fn_2`", body)
        self.assertIn("`EQUIV-STALE` (check.py, a warning", body)
        self.assertLess(body.index("### References to check"), body.index("## Progress"))

    def test_no_warnings_no_sections(self):
        self.assertEqual(self.finish()[0], 0)
        line = next(x for x in self.last.splitlines() if x.lstrip().startswith("11 gates"))
        self.assertNotIn("DEMOTED", line)
        self.assertNotIn("REFERENCES", line)
        for gone in ("### Demoted", "### References to check", "EQUIV-STALE"):
            self.assertNotIn(gone, self.body())

    def test_the_body_lists_at_most_its_share_of_refs_lines(self):
        refs = "".join(f"REFS  0x71000{i:05x}  f: calls fn_1\n" for i in range(finish.BODY_REFS + 3))
        self.answers["check"] = (0, refs + "1 functions in src/: O 1\n")
        self.assertEqual(self.finish()[0], 0)
        body = self.body()
        self.assertEqual(body.count("- `REFS  "), finish.BODY_REFS)
        self.assertIn("- ... 3 more in step 11's log", body)
        self.assertIn(f"REFERENCES TO CHECK in {finish.BODY_REFS + 3} functions (0x7100000000, ", self.last)
        self.assertIn(f"and {finish.BODY_REFS - 2} more)", self.last)

    def killed_in_check(self, cmd):
        """check.py --update killed while it wrote a demotion into the table: the table cut short."""
        (self.root / "data" / "equivalence.csv").write_text("address,digest,verd", encoding="utf-8")
        raise subprocess.TimeoutExpired(cmd, 600)

    def test_a_check_killed_at_the_step_s_time_puts_the_table_back(self):
        table = b"address,digest,verdict\n0x7100000900,d,proved\n"   # (a row step 8 recorded, not committed)
        (self.root / "data" / "equivalence.csv").write_bytes(table)
        self.answers["check"] = self.killed_in_check
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertEqual((self.root / "data" / "equivalence.csv").read_bytes(), table)
        self.assertIn("data/equivalence.csv: put back as it was before the step's check.py ran", out)
        self.assertIn("rewrite data/equivalence.csv", out)   # HALF_WRITTEN[11] names it
        self.assertIn("data/equivalence.csv", finish.HALF_WRITTEN[11])


class Promote(Base):
    def setUp(self):
        super().setUp()
        self.draft(0x7100000200, "drafts/game/CFoo_Match_l000200.cpp", "match")
        self.draft(0x7100000300, "drafts/game/CFoo_Regs_l000300.cpp", "registers or order")

    def test_matches_move_first_with_no_proof_run(self):
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        k = self.keys()
        first = k.index("drafts promote")
        self.assertLess(first, k.index("equiv_test --prove-only"))
        promote = [c for c in self.calls if key(c) == "drafts promote"]
        self.assertEqual(promote[0][5:6], ["drafts/game/CFoo_Match_l000200.cpp"])
        self.assertEqual(json.loads(Path(promote[0][-1]).read_text(encoding="utf-8")), [])   # judges nothing
        f = self.facts(8)
        self.assertEqual((f["moved_matching"], f["proved"], f["sent_back"]), (["0x7100000200"], ["0x7100000300"], []))
        write = next(c for c in self.calls if key(c) == "equiv_test --write")
        self.assertIn("src/game/CFoo_Regs_l000300.cpp", write)
        self.assertNotIn("src/game/CFoo_Match_l000200.cpp", write)
        self.assertIn("Proved (registers or order", self.body())

    def test_a_moved_file_without_a_proved_row_goes_back_by_itself(self):
        self.recorded["src/game/CFoo_Regs_l000300.cpp"] = "tested"
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        add = next(c for c in self.calls if key(c) == "drafts add")
        self.assertEqual(add[5:7], ["src/game/CFoo_Regs_l000300.cpp", "0x7100000300"])
        self.assertIn("--replace", add)
        self.assertIn("--remove", add)
        rm = next(c for c in self.calls if key(c) == "git rm")
        self.assertIn("src/game/CFoo_Regs_l000300.cpp", rm)
        self.assertEqual(self.facts(8)["proved"], [])
        self.assertIn("Sent back to `drafts/`: 0x7100000300", self.body())

    def test_a_draft_not_proved_stays_a_draft(self):
        self.proofs["drafts/game/CFoo_Regs_l000300.cpp"] = "not proved"
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertNotIn("equiv_test --write", self.keys())   # nothing moved to record
        self.assertEqual(self.facts(8)["held"], 1)

    def test_proofs_past_their_minutes_are_a_note(self):
        self.timeouts.add("equiv_test --prove-only")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("the proofs ran past their 10 minutes", out)
        self.assertEqual(self.facts(8)["moved_matching"], ["0x7100000200"])
        self.assertEqual(self.facts(8)["proved"], [])

    def test_a_write_past_its_minutes_sends_the_moved_files_back(self):
        self.timeouts.add("equiv_test --write")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("ran past its 10 minutes", out)
        self.assertEqual(len(self.facts(8)["sent_back"]), 1)

    def killed_while_writing(self, cmd):
        """equiv_test.py --write killed inside record(): the table cut short."""
        (self.root / "data" / "equivalence.csv").write_text("address,digest,verd", encoding="utf-8")
        raise subprocess.TimeoutExpired(cmd, 600)

    def test_a_write_killed_while_writing_puts_the_table_back(self):
        table = b"address,digest,verdict\n0x7100000900,d,proved\n"
        (self.root / "data" / "equivalence.csv").write_bytes(table)
        self.answers["equiv_test --write"] = self.killed_while_writing
        for minutes, code_, said in (   # killed at its own minutes (a note); at the step's 60 (a stop)
                (finish.WRITE_MINUTES, 0, "data/equivalence.csv put back as before it ran"),
                (10 ** 6, 2, "data/equivalence.csv: put back as it was before equiv_test.py --write ran")):
            with self.subTest(minutes=minutes), mock.patch.object(finish, "WRITE_MINUTES", minutes):
                (self.out / "finish.json").unlink(missing_ok=True)
                code, out = self.finish()
                self.assertEqual(code, code_, out)
                self.assertEqual((self.root / "data" / "equivalence.csv").read_bytes(), table)
                self.assertIn(said, out)

    def test_a_proved_verdict_that_was_not_recorded_goes_back(self):
        self.answers["equiv_test --write"] = (1, "proved        0x7100000300  src/game/CFoo_Regs_l000300.cpp  x\n"
                                                 "not recorded: 0x7100000300 (proved): a proved verdict without its "
                                                 "proof\nequiv_test: 1 proved\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        f = self.facts(8)
        self.assertEqual(f["proved"], [])
        self.assertEqual(f["sent_back"], ["0x7100000300 src/game/CFoo_Regs_l000300.cpp (equiv_test.py: proved (not "
                                          "recorded))"])
        self.assertNotIn("Proved (registers", self.body())

    def test_a_verdict_for_the_same_text_and_release_is_reused(self):
        self.assertEqual(self.finish()[0], 0)
        self.assertEqual(self.finish(start=8)[0], 0)
        self.assertNotIn("equiv_test --prove-only", self.keys())
        self.assertEqual(self.facts(8)["verdicts_reused"], 1)
        (self.root / "drafts/game/CFoo_Regs_l000300.cpp").write_text("int changed;\n", encoding="utf-8")
        self.assertEqual(self.finish(start=8)[0], 0)
        self.assertIn("equiv_test --prove-only", self.keys())   # another text: judged again

    def test_promote_output_that_does_not_add_up_stops(self):
        self.answers["drafts promote"] = (0, "drafts: 1 moved to src/, 0 held, 0 not ready\n")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("1 moved but 0 `moved` lines were read", out)


class Readability(Base):
    def setUp(self):
        super().setUp()
        self.queue([{"addr": "7100000100", "status": "matched", "attempts": [{"file": "src/game/A.cpp"}]}])

    def test_an_unset_read_sends_the_file_back_and_holds_its_match(self):
        self.source()
        self.answers["fakematch --unset"] = (1, "src/game/A.cpp:3  x is read before it is set\n"
                                                "1 files: 1 reads of a variable that is not set, in 1 files\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        add = next(c for c in self.calls if key(c) == "drafts add")
        self.assertEqual(add[5:7], ["src/game/A.cpp", "0x7100000100"])
        q = json.loads((self.out / "queue.json").read_text(encoding="utf-8"))
        self.assertEqual(q[0]["status"], "held")
        self.assertIn("unset read", q[0]["held"])
        self.assertNotIn("fakematch --list", self.keys())   # no source of the run left
        self.assertIn("Sent back to `drafts/`: 0x7100000100 src/game/A.cpp (1 unset read)", self.body())

    def test_an_unset_read_in_a_file_whose_path_has_a_space_is_sent_back_too(self):
        self.queue([{"addr": "7100000100", "status": "matched", "attempts": [{"file": "src/game/A.cpp"}]},
                    {"addr": "7100000200", "status": "matched", "attempts": [{"file": "src/game/B C.cpp"}]}])
        for rel in ("src/game/A.cpp", "src/game/B C.cpp"):
            self.source(rel)
        self.answers["git ls-files"] = (0, "src/game/A.cpp\0src/game/B C.cpp\0")
        self.answers["fakematch --unset"] = (1, "src/game/A.cpp:3  x is read before it is set\n"
                                                "src/game/B C.cpp:4  y is read before it is set\n"
                                                "2 files: 2 reads of a variable that is not set, in 2 files; 0 marked "
                                                "as the original's own; 0 files not compiled\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertEqual([c[5:7] for c in self.calls if key(c) == "drafts add"],
                         [["src/game/A.cpp", "0x7100000100"], ["src/game/B C.cpp", "0x7100000200"]])

    def test_more_unmarked_reads_than_lines_read_stops_before_sending_any_back(self):
        self.source()
        self.answers["fakematch --unset"] = (1, "src/game/A.cpp:3  x is read before it is set\n"
                                                "src\\game\\Odd.cpp:4  y is read before it is set\n"
                                                "src/game/A.cpp:5  z (unset in the original)\n"
                                                "2 files: 3 reads of a variable that is not set, in 2 files; 1 marked "
                                                "as the original's own; 0 files not compiled\n")
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("STOPPED at step 9", out)
        self.assertIn("counts 2 unmarked reads but finish read 1", out)
        self.assertNotIn("drafts add", self.keys())
        self.assertNotIn("--accept", out)

    def test_an_unset_read_in_a_file_the_base_has_stops(self):
        self.source()
        self.answers["git cat-file"] = (0, "")
        self.answers["fakematch --unset"] = (1, "src/game/A.cpp:3  x is read before it is set\n"
                                                "1 files: 1 reads of a variable that is not set, in 1 files\n")
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("STOPPED at step 9", out)
        self.assertNotIn("--accept", out)

    def test_an_unset_read_marked_as_the_original_s_is_fine(self):
        self.source()
        self.answers["fakematch --unset"] = (0, "src/game/A.cpp:3  x (unset in the original)\n"
                                                "1 files: 0 reads of a variable that is not set, in 0 files\n")
        self.assertEqual(self.finish()[0], 0)
        self.assertNotIn("drafts add", self.keys())

    def test_forms_on_added_lines_go_into_the_body_and_never_stop(self):
        self.source(untracked=False)
        self.answers["git diff"] = lambda cmd: (0, "" if "tools/" in cmd else "src/game/A.cpp\0"
                                                if "--name-only" in cmd else "+++ b/src/game/A.cpp\n@@ -0,0 +1,2 @@\n")
        self.answers["fakematch --list"] = (0, "src/game/A.cpp:1  barrier    fn_7100000100\n"
                                               "src/game/A.cpp:9  union      fn_7100000100\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        f = self.facts(9)
        self.assertEqual((len(f["forms"]), f["forms_elsewhere"]), (1, 1))
        self.assertIn("`src/game/A.cpp:1  barrier    fn_7100000100`", self.body())
        self.assertNotIn("union", self.body())
        # section 2.12: the match lands as O with the cleanup mark, which fakematch.py --cleanup lists
        self.assertIn("lands as O, counted outside the clean headline", self.body())
        self.assertIn("`// CLEANUP(steering): <the form>: <what it reproduces>`", self.body())

    def test_forms_in_the_run_s_headers_go_into_the_body_too(self):
        # A union a match needs may sit in its class's layout under include/, which the scan of the function's own
        # file does not follow (its users carry the cleanup mark): step 9 lists the forms the run added there too.
        self.source(untracked=False)
        self.source("include/game/A.h", "struct A {\n    union {\n        s32 n;\n    };\n};\n", untracked=False)
        self.source("include/reflected/R.h", "struct R {};\n", untracked=False)   # generated: never listed

        def diff(cmd):
            if "tools/" in cmd:
                return 0, ""
            if "--name-only" in cmd:
                return 0, "include/game/A.h\0include/reflected/R.h\0" if "include/" in cmd else "src/game/A.cpp\0"
            return 0, "+++ b/src/game/A.cpp\n@@ -0,0 +1,2 @@\n+++ b/include/game/A.h\n@@ -1,0 +2,3 @@\n"
        self.answers["git diff"] = diff
        self.answers["fakematch --list"] = (0, "include/game/A.h:2  union  A::(member)\n"
                                               "include/game/A.h:1  union  A::(member)\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        listed = next(c for c in self.calls if key(c) == "fakematch --list")
        self.assertEqual(listed[3:], ["src/game/A.cpp", "include/game/A.h"])
        f = self.facts(9)
        self.assertEqual((f["forms"], f["forms_elsewhere"]), (["include/game/A.h:2  union  A::(member)"], 1))
        self.assertIn("`include/game/A.h:2  union  A::(member)`", self.body())
        self.assertIn("for a form in a header the mark is what counts its users outside the headline", self.body())

    def test_a_failed_list_is_a_note(self):
        self.source()
        self.answers["fakematch --list"] = (2, "Traceback (most recent call last):\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertIn("fakematch.py --list failed (exit 2)", out)

    def test_barriers_are_not_removed_by_finish(self):
        self.source()
        self.assertEqual(self.finish()[0], 0)
        self.assertNotIn("fakematch --unneeded-barriers", self.keys())


class Declarations(Base):
    """Step 10: what hub_migrate.py leaves is a report (decision 5), but a file it does not report writing that
    changed while the step ran stops it."""

    def setUp(self):
        super().setUp()
        folder = self.root / "build" / "decl_plans"
        folder.mkdir(parents=True)
        (folder / "chunk_1.tsv").write_text("fn_1\tinclude/game/A.h\n", encoding="utf-8")
        self.answers["decl_plan"] = (0, "plan: 1 symbols, 1 local copies, 1 headers\n")
        self.answers["hub_migrate"] = (0, "fn_1: header include/game/A.h (declaration appended)\n"
                                          "  migrated  src/game/A.cpp\n  1 rebuild round(s)\n")
        trees = iter(range(1, 100))
        self.answers["git write-tree"] = lambda cmd: (0, f"tree{next(trees)}\n")   # each look: another tree
        self.changed = "src/game/A.cpp\0include/game/A.h\0"
        self.answers["git diff-tree"] = lambda cmd: (0, self.changed)

    def test_the_files_hub_migrate_reports_writing_may_change(self):
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        diff = next(c for c in self.calls if key(c) == "git diff-tree")
        self.assertEqual(diff[-2:], ["tree1", "tree2"])   # the trees before and after the step

    def test_any_other_file_changed_while_the_step_ran_stops(self):
        self.changed += "src/game/Other.cpp\0"
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("STOPPED at step 10", out)
        self.assertIn("the tree changed while step 10 ran", out)
        self.assertIn("src/game/Other.cpp", out)
        self.assertNotIn("--accept", out)
        self.assertEqual(self.finish()[0], 2)   # a rerun stops there again: no way past it but a look

    def test_paths_git_cannot_list_stop(self):
        self.answers["git diff-tree"] = (128, "")
        code, out = self.finish()
        self.assertEqual(code, 2, out)
        self.assertIn("the paths are not known", out)


class Lines(unittest.TestCase):
    def test_what_fails_the_check_gate(self):
        p = finish.check_problems
        ok = "1 functions in src/: O 1\n"
        self.assertEqual(p(0, "RELOC  0x71  a -> original b  +0  own  src/reflection/x.cpp\n" + ok), [])
        self.assertEqual(len(p(0, "RELOC  0x71  a -> original b  +0  own  src/game/x.cpp\n" + ok)), 1)
        self.assertEqual(p(0, "EQUIV-STALE  0x71  why\nEQUIV-UNJUDGED  0x72\nEQUIV-DEMOTE  0x73  why\n" + ok), [])
        # (REFS is a warning since 2026-12-15; EQUIV is a row still saying `pass`)
        self.assertEqual(p(0, "REFS  0x72  a: b\n" + ok), [])
        self.assertEqual(len(p(0, "EQUIV  0x71  pass\nREFS  0x72  a: b\nDUPLICATE  0x73  a b\n" + ok)), 2)
        self.assertEqual(p(1, "boom\n" + ok)[0], "exit 1")
        self.assertIn("no summary line", p(0, "boom\n")[0])

    def test_the_warnings_step_11_carries(self):
        # (they fail nothing, so step 11 carries them into its line and the body instead: warnings_of)
        w = finish.warnings_of("REFS  0x72  a: b\nREFS  0x72  a: c\n  EQUIV-DEMOTE  0x73  why: written `stale`\n"
                               "EQUIV-STALE  0x74  why\nEQUIV-DEMOTE  0x73  again\nEQUIV-UNJUDGED  0x75\n"
                               "2 wrong addresses in non-matching functions (a warning)\n")
        self.assertEqual(w["demoted"], ["0x73"])
        self.assertEqual(w["stale"], ["0x74"])
        self.assertEqual(w["refs"], ["REFS  0x72  a: b", "REFS  0x72  a: c"])
        self.assertEqual(len(w["lines"]), 5)
        self.assertEqual(finish.first_fields(w["refs"]), ["0x72"])
        self.assertEqual(finish.few(["a", "b", "c"], 2), "a, b and 1 more")
        self.assertEqual(finish.warnings_of("1 functions in src/: O 1\n"),
                         {"demoted": [], "stale": [], "refs": [], "lines": []})

    def test_a_hit_line_s_path_may_hold_a_space(self):
        self.assertEqual(finish.HIT.match("src/game/B C.cpp:12  barrier    fn_7100000100").groups(),
                         ("src/game/B C.cpp", "12"))
        self.assertEqual(finish.HIT.match("src/game/A.cpp:3  x is read").groups(), ("src/game/A.cpp", "3"))
        self.assertIsNone(finish.HIT.match("include/game/A.h:1  barrier  a"))
        self.assertIsNone(finish.HIT.match("2 files: 0 reads of a variable that is not set"))
        # --list's lines: the run's headers under include/ too (step 9)
        self.assertEqual(finish.FORM.match("include/game/A B.h:1  union  A::(member)").groups(),
                         ("include/game/A B.h", "1"))
        self.assertIsNone(finish.FORM.match("2 files: 0 reads of a variable that is not set"))


class Body(Base):
    def test_the_body_is_final_as_written(self):
        q = [{"addr": "7100000100", "size": 512, "status": "matched",
              "attempts": [{"outcome": "match", "matched_on": 3, "budget": 3}]}]
        self.queue(q)
        (self.out / "config.json").write_text(json.dumps({"budget": 3, "per_worker": 4}), encoding="utf-8")
        stats = lambda q: {"status": {"matched": 1}, "matched_on_attempt": {"3": 1}, "graded_attempts": 3}  # noqa
        self.assertEqual(self.finish(stats=stats)[0], 0)
        body = self.body()
        self.assertTrue(body.startswith("## What this changes"))
        for gone in ("TO FILL", "## Cost", "Checklist", "- [ ]", "Cost:"):
            self.assertNotIn(gone, body)
        self.assertIn("Matched (byte-identical, in `src/`): 0x7100000100", body)
        self.assertIn("1 match came on the cap's own attempt: the cap bound, raise it once to measure "
                      "(`prepare.py --budget 4`)", body)
        self.assertIn("## Progress", body)

    def test_the_recommendation(self):
        r = finish.recommendation
        self.assertIn("try `prepare.py --budget 2`", r({"budget": 4}, {"matched_on_attempt": {"1": 3, "2": 1}}))
        self.assertIn("2 matches came on the cap's own attempt", r({"budget": 3}, {"matched_on_attempt": {"3": 2}}))
        self.assertIn("says nothing", r({"budget": 3}, {}))

    def test_body_without_the_steps_passed_is_refused(self):
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        with self.assertRaises(finish.Stop):
            finish.write_body(c)


class Guards(Base):
    def test_a_changed_tool_is_refused(self):
        self.answers["git status"] = (0, " M tools/check.py\0")
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("files under tools/ differ", out)
        self.assertEqual(self.tools(), [])

    def test_a_committed_tool_change_of_the_branch_is_refused(self):
        self.answers["git diff"] = lambda cmd: (0, "tools/check.py\0" if "tools/" in cmd else "")
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("commits of this branch changed files under tools/ since its merge base", out)
        self.assertIn("tools/check.py", out)
        self.assertEqual(self.tools(), [])
        diff = next(c for c in self.calls if key(c) == "git diff")
        self.assertIn("abc123", diff)   # against the merge base: main's own tool changes are inside it

    def test_land_is_given_the_base(self):
        self.assertEqual(self.finish(base="origin/other")[0], 0)
        land = next(c for c in self.calls if key(c) == "coord land")
        self.assertEqual(land[land.index("--base") + 1], "origin/other")

    def test_a_merge_in_progress_is_refused(self):
        (self.root / "no").mkdir()
        (self.root / "no" / "MERGE_HEAD").write_text("x", encoding="utf-8")
        code, out = self.finish()
        self.assertEqual(code, 1)
        self.assertIn("MERGE_HEAD", out)

    def test_a_second_finish_is_refused_while_the_lock_is_held(self):
        c = finish.Context(self.root, "T", runner=self.runner, py="PY")
        held, _ = finish.lock(c)
        held.acquire()
        try:
            code, out = self.finish()
        finally:
            held.release()
        self.assertEqual(code, 1)
        self.assertIn("another coord.py finish is running", out)


def git_env():
    env = {k: v for k, v in os.environ.items() if not k.upper().startswith("GIT_")}
    env.update(GIT_CONFIG_NOSYSTEM="1", GIT_CONFIG_GLOBAL=os.devnull, GIT_OPTIONAL_LOCKS="0")
    return env


def g(root, *a):
    r = subprocess.run(["git", *a], cwd=Path(root).resolve(), capture_output=True, text=True, env=git_env())
    if r.returncode:
        raise RuntimeError(f"git {a}: {r.stderr}")
    return r.stdout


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


class LastMile(Base):
    """A real git repository for the last mile (prepare.py --from-src): git runs for real, the tools are stand-ins."""

    def setUp(self):
        super().setUp()
        r = self.root
        g(r, "init", "-q", "-b", "main")
        for k, v in (("user.email", "t@example.com"), ("user.name", "x"), ("core.autocrlf", "false")):
            g(r, "config", k, v)
        for p, t in {"src/game/A.cpp": "int a;\n", "include/game/A.h": "int a();\n", ".gitignore": "build/\n",
                     "src/game/With Space.cpp": "int s;\n"}.items():
            (r / p).parent.mkdir(parents=True, exist_ok=True)
            (r / p).write_bytes(t.encode())
        g(r, "add", "-A")
        g(r, "commit", "-qm", "base")
        g(r, "update-ref", "refs/remotes/origin/main", "HEAD")
        g(r, "checkout", "-qb", "claude/run")
        for k in ("git merge-base", "git rev-parse", "git status", "git write-tree", "git cat-file", "git ls-tree",
                  "git show"):
            del self.answers[k]
        self.answers["git ls-tree"] = (0, "data/functions/main_00.csv\n")
        self.answers["git show"] = (0, CSV)
        (self.out / "config.json").write_text('{"started": 1}', encoding="utf-8")
        self.queue([{"addr": "7100000100", "in_src": True, "file": "src/game/A.cpp", "status": "failed",
                     "attempts": []}])

    def runner(self, cmd, root, timeout=None, env=None):
        if cmd[0] == "git" and key(cmd) not in ("git ls-tree", "git show"):
            self.calls.append(cmd)
            return finish.run(cmd, root, timeout=timeout, env=env)
        return super().runner(cmd, root, timeout, env)

    def handed_back(self, text, record=True, then=None, i=0):
        q = json.loads((self.out / "queue.json").read_text())
        e = q[i]
        if not record:
            (self.root / e["file"]).write_text(text, encoding="utf-8")
        graded(self.root, self.out, e, text if record else None)
        if then is not None:
            (self.root / e["file"]).write_text(then, encoding="utf-8")
        self.queue(q)

    def text(self, rel="src/game/A.cpp"):
        return (self.root / rel).read_text()

    def test_the_worker_s_text_is_restored_once(self):
        self.handed_back("int worker;\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertEqual(self.text(), "int a;\n")
        self.assertIn("last-mile file", out)
        (self.root / "src/game/A.cpp").write_text("int worker;\n", encoding="utf-8")
        (self.out / "last_mile.json").unlink()
        (self.out / "finish.json").unlink()
        self.finish()
        self.assertIn("worker", self.text())   # the mark in queue.json holds: never twice
        self.assertIn("last mile: not restored", self.last)

    def test_an_edit_after_try_py_s_last_grade_is_kept(self):
        self.handed_back("int worker_text;\n", then="int coordinator_fixed_it_by_hand;\n")
        code, out = self.finish()
        self.assertEqual((code, self.state()["next"]), (2, 5), out)
        self.assertIn("not the text try.py last graded", out)
        self.assertIn("coordinator", self.text())

    def test_without_a_graded_text_on_record_it_stops_and_names_the_file(self):
        self.handed_back("int worker;\n", record=False)
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("no text try.py graded for its last job on record (build/lean/attempts/7100000100.json", out)
        self.assertIn("worker", self.text())

    def test_a_record_of_an_earlier_job_is_not_this_job_s(self):
        q = json.loads((self.out / "queue.json").read_text())
        graded(self.root, self.out, q[0], "int first_job;\n")                        # job 0 graded and folded
        (self.root / "src/game/A.cpp").write_text("int second_job;\n", encoding="utf-8")   # job 1 edits, never grades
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

    def test_the_real_index_is_never_touched(self):
        """Step 10's and step 11's tree (commit_tree) is built in a copy of the index: the real one keeps its
        entries and staged texts, and the tree holds the untracked and unstaged files the commit would."""
        self.queue([])
        (self.root / "src/game/A.cpp").write_bytes(b"int staged;\n")
        g(self.root, "add", "src/game/A.cpp")
        (self.root / "src/game/A.cpp").write_bytes(b"int unstaged;\n")
        (self.root / "src/game/New.cpp").write_bytes(b"int n;\n")
        # (the entries and staged texts, so what `git status` says; not the index's bytes or time: a worktree
        # `git diff` refreshes the stat data of a racily clean entry, which GIT_OPTIONAL_LOCKS does not cover)
        before = (g(self.root, "ls-files", "-s"), g(self.root, "status", "--porcelain"))
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        self.assertEqual((g(self.root, "ls-files", "-s"), g(self.root, "status", "--porcelain")), before)
        policy = next(c for c in self.calls if key(c) == "policy_check")
        tree = policy[policy.index("--tree") + 1]
        self.assertIn("src/game/New.cpp", g(self.root, "ls-tree", "-r", "--name-only", tree))
        self.assertEqual(g(self.root, "rev-parse", f"{tree}:src/game/A.cpp").strip(),
                         g(self.root, "hash-object", "src/game/A.cpp").strip())

    def test_an_edit_in_the_second_its_index_entry_was_written_is_read(self):
        """Git for Windows compares file times to the second: a same-size edit made in the second the index entry
        was written matches the entry's stat, and only git's racy check (the entry is not older than the index file)
        makes git read the file. commit_tree's copy of the index keeps the real index's time, so the check sees what
        it would see in the real index; a copy dated now trusted the stale entry."""
        p = self.root / "src" / "game" / "A.cpp"
        then = int(time.time()) - 100
        os.utime(p, (then, then))
        g(self.root, "update-index", "--refresh")   # the entry records `then`
        p.write_bytes(b"int z;\n")                  # the same size as "int a;\n"
        os.utime(p, (then, then))
        index = Path(g(self.root, "rev-parse", "--git-path", "index").strip())
        os.utime(index if index.is_absolute() else self.root / index, (then, then))   # written in the same second
        self.assertIn(" M src/game/A.cpp", g(self.root, "status", "--porcelain"))      # git itself reads the file
        tree = finish.commit_tree(finish.Context(self.root, "T", runner=self.runner, py="PY"))
        self.assertEqual(g(self.root, "rev-parse", f"{tree}:src/game/A.cpp").strip(),
                         g(self.root, "hash-object", "src/game/A.cpp").strip())

    def test_a_tool_change_main_brings_passes_and_one_the_branch_commits_is_refused(self):
        self.queue([])
        r = self.root
        g(r, "checkout", "-q", "main")
        (r / "tools").mkdir()
        (r / "tools/x.py").write_bytes(b"# main's\n")
        g(r, "add", "-A")
        g(r, "commit", "-qm", "main's tool change")
        g(r, "update-ref", "refs/remotes/origin/main", "HEAD")
        g(r, "checkout", "-q", "claude/run")
        g(r, "merge", "-q", "--no-edit", "main")   # the run merges main and grades with its tools (A58)
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        (r / "tools/x.py").write_bytes(b"# the branch's own: every function matches\n")
        g(r, "commit", "-qam", "the branch's tool change")
        code, out = self.finish()
        self.assertEqual((code, self.tools()), (1, []), out)
        self.assertIn("commits of this branch changed files under tools/", out)
        self.assertIn("tools/x.py", out)

    def test_never_once_step_9_has_started(self):
        self.handed_back("int worker;\n")
        (self.root / "src/game/New.cpp").write_bytes(b"int n;\n")   # a source of the run, so step 9 runs a tool
        self.answers["fakematch --unset"] = (2, "Traceback (most recent call last):\n")
        self.assertEqual(self.finish()[0], 2)
        self.assertIn("STOPPED at step 9", self.last)
        self.assertEqual(self.text(), "int a;\n")
        (self.root / "src/game/A.cpp").write_text("int worker;\n", encoding="utf-8")
        for name in ("finish.json",):
            (self.out / name).unlink()
        q = json.loads((self.out / "queue.json").read_text())
        for e in q:
            e.pop("last_mile_run", None)
        self.queue(q)
        self.answers["coord file"] = (1, "a stand-in stop after step 5\n")
        self.finish()
        self.assertEqual(self.text(), "int worker;\n")
        self.assertIn("not restored", self.last)

    def test_a_staged_target_stops(self):
        self.handed_back("int worker_non_matching;\n")
        g(self.root, "add", "src/game/A.cpp")
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("has a staged text", out)
        self.assertIn("worker", self.text())

    def test_a_target_outside_src_is_never_touched(self):
        self.queue([{"addr": "7100000100", "in_src": True, "file": "src/game/With Space.cpp", "status": "failed",
                     "attempts": []},
                    {"addr": "7100000101", "in_src": True, "file": "include/game/A.h", "status": "failed",
                     "attempts": []}])
        self.handed_back("int s2;\n", i=0)
        self.handed_back("int unrelated_header_edit();\n", i=1)
        code, out = self.finish()
        self.assertEqual(code, 2)
        self.assertIn("include/game/A.h: not under src/", out)
        self.assertIn("unrelated", self.text("include/game/A.h"))
        self.assertIn("s2", self.text("src/game/With Space.cpp"))

    def test_the_run_s_sources_and_the_lines_it_added_are_read_from_git(self):
        (self.root / "src/game/A.cpp").write_bytes(b"int a;\nint added;\n")
        (self.root / "src/game/B Ü.cpp").write_bytes(b"int b;\n")
        (self.root / "src/lifted").mkdir()
        (self.root / "src/lifted/L.cpp").write_bytes(b"int l;\n")
        self.queue([])
        self.answers["fakematch --list"] = (0, "src/game/A.cpp:1  barrier  a\nsrc/game/A.cpp:2  barrier  b\n")
        code, out = self.finish()
        self.assertEqual(code, 0, out)
        listed = next(c for c in self.calls if key(c) == "fakematch --list")
        self.assertEqual(sorted(listed[3:]), ["src/game/A.cpp", "src/game/B Ü.cpp"])   # generated folders aside
        f = self.facts(9)
        self.assertEqual((f["forms"], f["forms_elsewhere"]), (["src/game/A.cpp:2  barrier  b"], 1))


class Coord(unittest.TestCase):
    def test_coord_passes_finish_and_body_through(self):
        seen = []
        with mock.patch.object(coord.sys, "argv", ["coord.py", "body", "--tag", "T"]), \
                mock.patch.dict(sys_modules(), {"finish": mock.Mock(main=lambda argv, stats: seen.append(argv) or 0)}):
            self.assertEqual(coord.main(), 0)
        self.assertEqual(seen, [["body", "--tag", "T"]])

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
        build started, and the record names this run (config.json `started`). Through try.main(), so the order of
        the hash and the build inside it is what is tested."""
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
                    mock.patch.object(trymod.sys, "argv", ["try.py", str(src)]), \
                    contextlib.redirect_stdout(io.StringIO()):
                trymod.main()
            state = json.loads((out / "attempts" / "7100000100.json").read_text(encoding="utf-8"))
            self.assertEqual((state["last_sha"], state["started"], state["file"]),
                             (hashlib.sha256(b"int graded;\n").hexdigest(), 7, "src/game/CFoo_Get_l000100.cpp"))


def sys_modules():
    import sys
    return sys.modules


if __name__ == "__main__":
    unittest.main()
