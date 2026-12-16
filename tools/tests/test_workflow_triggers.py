"""The workflows' triggers, concurrency and derived-file comparison (review of 2026-12-08, R2-3, R2-11, R2-19, R2-20).

- R2-19, then the CI cuts (2026-12-14): no workflow runs on `edited` (a title or description edit re-ran all three);
  a base change is followed by a push or a re-run by hand, and no job reads a value a person edits after the push
  from the event.
- R2-20: a push run of the self-hosted check decides from the tree, not from the pushed range (the filter sets
  `paths=true` for a push, so the recorded-pass lookup decides), and a push run is never cancelled.
- R2-3: after `check.py --update` the self-hosted job compares every file it derives with the committed one.

Read without a YAML library, which the CI image lacks. The push branch of the filter is also run, under bash, in
a made-up repository (skipped where no bash is found).
"""

import os
import re
import shutil
import stat
import subprocess
import sys
import tempfile
import textwrap
import unittest
from pathlib import Path

from tools.tests.test_decomp_paths import decomp_paths

ROOT = Path(__file__).resolve().parents[2]
WORKFLOWS = ROOT / ".github" / "workflows"
PULL_REQUEST_WORKFLOWS = ("check-local.yml", "build.yml", "policy.yml")
DERIVED = ("data/functions", "data/inline_statics.csv", "data/reloc_ceiling.csv", "data/equivalence.csv")


def text(name: str) -> str:
    return (WORKFLOWS / name).read_text(encoding="utf-8")


def block(lines: list[str], start: int) -> list[str]:
    """The lines indented deeper than lines[start], up to the next line that is not (blank lines kept)."""
    indent = len(lines[start]) - len(lines[start].lstrip())
    out = []
    for nxt in lines[start + 1:]:
        if nxt.strip() and len(nxt) - len(nxt.lstrip()) <= indent:
            break
        out.append(nxt)
    return out


def top_level(src: str, key: str) -> list[str]:
    """The block of the top-level `key:` (no comments)."""
    lines = src.splitlines()
    i = next(n for n, ln in enumerate(lines) if ln.rstrip() == f"{key}:")
    return [ln for ln in block(lines, i) if ln.strip() and not ln.strip().startswith("#")]


def pull_request_types(src: str) -> list[str] | None:
    """`on.pull_request.types` as a list, or None when the key is missing."""
    on = top_level(src, "on")
    for i, ln in enumerate(on):
        if ln.strip() == "pull_request:":
            for sub in block(on, i):
                m = re.fullmatch(r"\s*types:\s*\[(.*)\]\s*", sub)
                if m:
                    return [t.strip() for t in m.group(1).split(",")]
            return None
    return None


def cancel_in_progress(src: str) -> str:
    for ln in top_level(src, "concurrency"):
        m = re.fullmatch(r"\s*cancel-in-progress:\s*(.*?)\s*", ln)
        if m:
            return m.group(1)
    raise AssertionError("no concurrency.cancel-in-progress")


def step_run(src: str, step_marker: str) -> str:
    """The dedented `run: |` script of the step whose line matches `step_marker` (e.g. `- id: diff`)."""
    lines = src.splitlines()
    start = next(n for n, ln in enumerate(lines) if ln.strip() == step_marker)
    indent = len(lines[start]) - len(lines[start].lstrip())
    for n in range(start + 1, len(lines)):
        ln = lines[n]
        if ln.strip() and len(ln) - len(ln.lstrip()) <= indent:
            break
        if re.fullmatch(r"\s*run:\s*\|\s*", ln):
            return textwrap.dedent("\n".join(block(lines, n))) + "\n"
    raise AssertionError(f"no `run: |` under {step_marker}")


def find_bash() -> str | None:
    if os.name != "nt":
        return shutil.which("bash")
    git = shutil.which("git")   # Git for Windows: <Git>\bin\bash.exe above <Git>\cmd or <Git>\<env>\bin (not WSL's)
    if git:
        for parent in Path(git).resolve().parents:
            bash = parent / "bin" / "bash.exe"
            if bash.is_file() and (parent / "cmd").is_dir():
                return str(bash)
    return None


class Triggers(unittest.TestCase):
    def test_no_pull_request_workflow_runs_on_edited(self):
        # (2026-12-14, the CI cuts: a title or description edit re-ran all three workflows, 28% of the runs; a base
        # change is pushed or re-run by hand instead)
        for name in PULL_REQUEST_WORKFLOWS:
            types = pull_request_types(text(name))
            self.assertIsNotNone(types, f"{name}: pull_request has no `types:`")
            self.assertEqual(sorted(types), sorted(["opened", "synchronize", "reopened"]), name)

    def test_no_job_reads_the_title_body_or_labels_from_the_event(self):
        # without `edited`, a value of the event that a person changes after the push would be stale in a re-run
        for name in PULL_REQUEST_WORKFLOWS:
            code = "\n".join(ln for ln in text(name).splitlines() if not ln.lstrip().startswith("#"))
            self.assertNotRegex(code, r"github\.event\.pull_request\.(title|body|labels)", name)

    def test_no_label_is_read_any_more(self):
        # (the over-cap label went with the cap, 2026-12-15: the owner's decision 6)
        script = step_run(text("check-local.yml"), "- id: equiv")
        self.assertNotIn("labels", script)
        self.assertNotIn("equiv-full-rejudge-read", text("check-local.yml"))

    def test_reader(self):
        src = ("on:\n  pull_request:\n    # a comment\n    types: [opened, edited]\n  push:\n    branches: [main]\n"
               "concurrency:\n  group: g\n  cancel-in-progress: ${{ x }}\njobs:\n")
        self.assertEqual(pull_request_types(src), ["opened", "edited"])
        self.assertIsNone(pull_request_types("on:\n  pull_request:\n  push:\n    branches: [main]\n"))
        self.assertEqual(cancel_in_progress(src), "${{ x }}")

    def test_the_tool_tests_follow_their_paths_and_run_when_the_decision_failed(self):
        src = text("build.yml")
        run = "needs.docs-only.result != 'success' || needs.docs-only.outputs.tools == 'true'"
        # a failed `docs-only` runs them, and so does a skipped one: that is how they run on a push, the nightly run
        # and a manual run, where `docs-only` does not run
        steps = step_conditions(src)
        self.assertEqual(steps["Tool tests (tools/tests, with the project compiler)"], run)
        self.assertEqual(steps["Tool tests not run (no path they read changed)"],
                         "needs.docs-only.result == 'success' && needs.docs-only.outputs.tools != 'true'")
        # the Linux step only: the Windows job runs on a push, the nightly run and a manual run (friction audit A74)
        self.assertEqual(src.count(run), 1)

    def test_the_compile_steps_follow_their_paths_and_run_when_the_decision_failed(self):
        steps = step_conditions(text("build.yml"))
        run = "needs.docs-only.result != 'success' || needs.docs-only.outputs.compile == 'true'"
        for name in ("No unset reads (tools/fakematch.py --unset --strict)",
                     "Compiler cache for the port sweep (ccache)", "Port sweep, x86-64 Linux (tools/port_sweep.py)"):
            with self.subTest(step=name):
                self.assertEqual(steps[name], run)
        self.assertEqual(steps["Compile steps not run (no compile input changed)"],
                         "needs.docs-only.result == 'success' && needs.docs-only.outputs.compile != 'true'")
        self.assertIn(f"({run})", steps["Compiler cache statistics"])
        lines = text("build.yml").splitlines()
        at = next(i for i, ln in enumerate(lines) if ln.strip() == "- name: Matching build (tools/check.py --compile-only)")
        matching = " ".join(ln.strip() for ln in block(lines, at)[:4])
        self.assertIn(f"({run}) &&", matching)
        self.assertIn("vars.SELF_HOSTED_CHECK != 'true'", matching)

    def test_compile_paths_cover_what_the_compile_steps_load_and_compile(self):
        from tools.tests.test_decomp_paths import closure, decomp_paths
        pattern = re.compile(decomp_paths(text("build.yml"), "COMPILE_PATHS"))
        tools = ROOT / "tools"
        starts = [tools / n for n in ("check.py", "port_sweep.py", "fakematch.py", "fetch_toolchains.py",
                                      "fetch_sources.py", "buildcfg.py")]
        loaded = {p.relative_to(ROOT).as_posix() for p in closure(*starts, at_load=True)}
        inputs = loaded | {"src/game/a.cpp", "include/game/a.h", "lib/lua/x.c", "lib/nnsdk", "port/CMakeLists.txt",
                           "data/toolchains.json", "data/sources.json", ".gitmodules", ".gitattributes",
                           ".github/workflows/build.yml"}
        missing = sorted(p for p in inputs if not pattern.search(p))
        self.assertEqual(missing, [], "add these to COMPILE_PATHS in .github/workflows/build.yml: a pull request that "
                                      "changes them would compile nothing")
        for p in ("docs/a.md", "data/functions/main_00.csv", "data/names.csv", "tools/train.py", "tools/drafts.py",
                  "drafts/game/a.cpp", "drafts/index/0x7100000100.csv", ".claude/skills/x.md"):
            with self.subTest(path=p):
                self.assertIsNone(pattern.search(p))

    def test_the_required_compile_job_does_not_follow_the_tool_tests(self):
        # the required compile job still reports: the Linux tool tests are a step, never the job's own condition
        lines = text("build.yml").splitlines()
        at = next(i for i, ln in enumerate(lines) if ln.strip() == "compile:")
        cond = next(ln for ln in lines[at:] if ln.strip().startswith("if:"))
        self.assertNotIn("tools", " ".join(lines[lines.index(cond, at):lines.index(cond, at) + 3]))
        # nor the compile steps': a pull request that compiles nothing still gets a compile result (package 9)
        self.assertNotIn("outputs.compile", " ".join(lines[lines.index(cond, at):lines.index(cond, at) + 3]))

    def test_a_newer_compile_cancels_the_running_one(self):
        self.assertEqual(cancel_in_progress(text("build.yml")), "true")

    def test_a_push_check_is_never_cancelled(self):
        self.assertEqual(cancel_in_progress(text("check-local.yml")), "${{ github.event_name == 'pull_request' }}")


def step_conditions(src: str) -> dict[str, str]:
    """`- name:` of each step -> its `if:` ('' when it has none)."""
    lines = src.splitlines()
    out = {}
    for i, ln in enumerate(lines):
        m = re.fullmatch(r"(\s*)- name:\s*(.+?)\s*", ln)
        if not m:
            continue
        cond = ""
        for nxt in lines[i + 1:]:
            if nxt.strip() and len(nxt) - len(nxt.lstrip()) <= len(m.group(1)):
                break
            c = re.fullmatch(r"\s*if:\s*(.+?)\s*", nxt)
            if c and len(nxt) - len(nxt.lstrip()) == len(m.group(1)) + 2:
                cond = c.group(1)
                break
        out[m.group(2)] = cond
    return out


def jobs_of(src: str) -> dict[str, dict[str, str]]:
    """job id -> {'if': its condition (a folded one's lines joined), 'name', 'needs', 'runs-on'} ('' when absent)."""
    lines = src.splitlines()
    at = next(i for i, ln in enumerate(lines) if ln.rstrip() == "jobs:")
    out = {}
    for i, ln in enumerate(lines[at + 1:], at + 1):
        m = re.fullmatch(r"  ([A-Za-z0-9_-]+):\s*", ln)
        if not m:
            continue
        body = block(lines, i)
        job = {"if": "", "name": "", "needs": "", "runs-on": ""}
        for j, b in enumerate(body):
            k = re.fullmatch(r"    (if|name|needs|runs-on):\s*(.*?)\s*", b)
            if not k:
                continue
            value = k.group(2)
            if value == ">-":
                value = " ".join(x.strip() for x in block(body, j) if x.strip())
            job[k.group(1)] = value
        out[m.group(1)] = job
    return out


class SkipRules(unittest.TestCase):
    """What tools/merge_ready.py counts a skip by is what the workflows do (review of #1277): a skip counts only where
    neither the repository variable nor the pull request's own copy of a workflow can have caused it."""

    # The check job's condition and the witness's: the same first three clauses, then opposite ones.
    COMMON = ("!cancelled() && vars.SELF_HOSTED_CHECK == 'true' && "
              "(github.event_name != 'pull_request' || github.event.pull_request.head.repo.full_name == "
              "github.repository) && ")
    RUNS = "(needs.changes.result != 'success' || needs.changes.outputs.decomp == 'true')"
    SKIPS = "(needs.changes.result == 'success' && needs.changes.outputs.decomp != 'true')"

    def test_the_check_job_s_condition(self):
        jobs = jobs_of(text("check-local.yml"))
        self.assertEqual(jobs["check"]["name"], "check")
        self.assertEqual(jobs["check"]["needs"], "changes")
        self.assertEqual(jobs["check"]["if"], self.COMMON + self.RUNS)

    def test_the_witness_runs_exactly_when_the_check_is_skipped_by_its_rule(self):
        import merge_ready
        src = text("check-local.yml")
        name, workflow = merge_ready.CHECK_WITNESS
        self.assertEqual(next(ln for ln in src.splitlines() if ln.startswith("name:")), f"name: {workflow}")
        witness = [j for j in jobs_of(src).values() if j["name"] == name]
        self.assertEqual(len(witness), 1, f"one job named {name!r} in check-local.yml")
        self.assertEqual(witness[0]["if"], self.COMMON + self.SKIPS)
        self.assertEqual(witness[0]["needs"], "changes")
        self.assertEqual(witness[0]["runs-on"], "ubuntu-latest")   # it holds no self-hosted runner

    def test_the_files_that_decide_the_check_skip(self):
        import merge_ready
        from tools.tests.test_decomp_paths import closure
        helper = ROOT / "tools" / "changed_paths.py"
        src = text("check-local.yml")
        self.assertIn("python3 tools/changed_paths.py", src)
        deciding = {".github/workflows/check-local.yml"} | {
            p.relative_to(ROOT).as_posix() for p in closure(helper, at_load=True)}
        self.assertEqual(sorted(deciding - merge_ready.CHECK_RULES), [],
                         "add these to CHECK_RULES in tools/merge_ready.py: they decide whether the check is skipped")
        # each is an input of the check, so a pull request that changes one runs it, and refusing its skip costs nothing
        pattern = re.compile(decomp_paths(src))
        self.assertEqual(sorted(p for p in merge_ready.CHECK_RULES if not pattern.search(p)), [])

    def test_documentation_is_build_s_docs_only_rule(self):
        import merge_ready
        script = step_run(text("build.yml"), "- id: diff")
        m = re.search(r"changed_paths\.py match --invert --list \"\$RUNNER_TEMP/changed\.txt\" '([^']+)'", script)
        self.assertIsNotNone(m, "build.yml's docs-only step no longer matches documentation as it did")
        self.assertEqual(merge_ready.DOCS.pattern, m.group(1))
        self.assertEqual(jobs_of(text("build.yml"))["compile"]["if"],
                         "!cancelled() && (needs.docs-only.result != 'success' || "
                         "needs.docs-only.outputs.docs_only != 'true')")


class MovedGates(unittest.TestCase):
    """2026-12-14, the CI cuts: the gates that never failed a pull request run on a push to main, the nightly run and
    a manual run only; the ones that protect the project stay on every pull request. (Which steps moved is not
    asserted, only that the protecting ones stay: friction audit B51.) build.yml's two run on every pull request that
    changes what they compile (COMPILE_PATHS, package 9: Triggers above)."""

    KEPT = {
        "policy.yml": ("Content policy (whole tree)", "Content policy (changed files)", "Content policy (every commit)",
                       "Conflicting declarations (vs base branch)", "Type definitions (vs base branch)",
                       "Source debt (vs base branch)",
                       "No lost matches (vs base branch)", "Function list (vs base branch)",
                       "Relocation ceiling (vs base branch)", "Family reads", "Name map", "Global name map"),
        "build.yml": ("Port sweep, x86-64 Linux (tools/port_sweep.py)",
                      "No unset reads (tools/fakematch.py --unset --strict)"),
        "check-local.yml": ("Build check (tools/check.py --update)", "Unresolved names (tools/name_check.py --strict)",
                            "Committed derived files match (data/functions, data/inline_statics.csv, "
                            "data/reloc_ceiling.csv, data/equivalence.csv)", "Function list (tools/fnlist_check.py)",
                            "Vtable addresses (tools/gen_vtable_addresses.py --check)"),
    }

    def test_the_protecting_gates_run_on_every_pull_request(self):
        for wf, names in self.KEPT.items():
            conds = step_conditions(text(wf))
            for name in names:
                with self.subTest(wf=wf, step=name):
                    self.assertNotIn("pull_request", conds[name].replace("github.event_name == 'pull_request'", ""))
                    self.assertNotIn("!= 'pull_request'", conds[name])

    def test_the_moved_gates_have_a_nightly_run(self):
        for wf in ("policy.yml", "build.yml", "check-local.yml"):
            self.assertRegex("\n".join(top_level(text(wf), "on")), r"\n\s*schedule:\n\s*- cron:", wf)

    def test_unset_reads_on_a_pull_request_are_its_own_sources(self):
        script = step_run(text("build.yml"), "- name: No unset reads (tools/fakematch.py --unset --strict)")
        self.assertIn("--unset --strict --base HEAD^1", script)
        self.assertIn("fetch-depth: 2", text("build.yml"))


class DerivedFiles(unittest.TestCase):
    def test_the_comparison_after_update_names_every_derived_file(self):
        script = step_run(text("check-local.yml"),
                          "- name: Committed derived files match (data/functions, data/inline_statics.csv, "
                          "data/reloc_ceiling.csv, data/equivalence.csv)")
        self.assertIn("git diff --stat --exit-code", script)
        missing = [p for p in DERIVED if f"'{p}'" not in script]
        self.assertEqual(missing, [], "compare these after check.py --update as well")
        self.assertIn("check.py --version 2.1.0 --update", script)   # the message names the fixing command

    def test_a_passing_check_still_shows_its_warnings(self):
        # (REFS, EQUIV-STALE and EQUIV-DEMOTE fail nothing since 2026-12-15: an annotation and the step summary say
        # them, read from the log before it is deleted)
        script = step_run(text("check-local.yml"), "- name: Build check (tools/check.py --update)")
        self.assertIn("foreach ($kind in @('REFS', 'EQUIV-STALE', 'EQUIV-DEMOTE'))", script)
        self.assertIn("::warning::", script)
        self.assertIn("GITHUB_STEP_SUMMARY", script)
        self.assertLess(script.index("::warning::"), script.index("Remove-Item $log"))
        self.assertLess(script.index("Remove-Item $log"), script.index("exit $rc"))


class Nightly(unittest.TestCase):
    def test_a_failure_on_main_opens_or_updates_an_issue(self):
        src = text("nightly.yml")
        on = "\n".join(top_level(src, "on"))
        for wf in ('"checks"', '"build"', '"check (self-hosted)"'):
            self.assertIn(wf, on)   # the names the three workflows give themselves
        for name in ("policy.yml", "build.yml", "check-local.yml"):
            first = next(ln for ln in text(name).splitlines() if ln.startswith("name:"))
            self.assertIn(f'"{first.split(":", 1)[1].strip()}"', on, name)
        self.assertIn("github.event.workflow_run.conclusion == 'failure'", src)
        self.assertIn("issues: write", src)
        self.assertEqual(src.count('gh issue create --title "$title"'), 1)

    def jobs(self) -> dict[str, str]:
        """job id -> its `if:` (folded lines joined), read from nightly.yml."""
        return {job: j["if"] for job, j in jobs_of(text("nightly.yml")).items()}

    def test_every_trigger_starts_a_job(self):
        # (until package 9 the schedule and the manual trigger started none: friction audit, "empty triggers")
        on = "\n".join(top_level(text("nightly.yml"), "on"))
        events = re.findall(r"^  ([a-z_]+):", on, re.M)
        self.assertEqual(sorted(events), ["schedule", "workflow_dispatch", "workflow_run"])
        conds = " ".join(self.jobs().values())
        for event in events:
            with self.subTest(event=event):
                self.assertIn(f"github.event_name == '{event}'", conds)

    def test_the_regrade_job_reports_the_drafts_that_would_land(self):
        jobs = self.jobs()
        self.assertIn("regrade", jobs)
        self.assertIn("vars.SELF_HOSTED_CHECK == 'true'", jobs["regrade"])
        self.assertNotIn("pull_request", jobs["regrade"])
        lines = text("nightly.yml").splitlines()
        at = next(i for i, ln in enumerate(lines) if ln.rstrip() == "  regrade:")
        body = "\n".join(block(lines, at))
        self.assertIn("runs-on: [self-hosted, heavy]", body)
        script = step_run(text("nightly.yml"), "- name: Drafts that would land now (tools/drafts_regrade.py --all)")
        self.assertIn("tools/drafts_regrade.py --version 2.1.0 --all", script)
        self.assertIn("--summary $env:GITHUB_STEP_SUMMARY", script)
        for never in ("--write", "git push", "git commit", "promote"):
            self.assertNotIn(never, script)

    def test_the_regrade_leaves_no_untracked_source(self):
        # (review of #1277: a stopped promote dry run left its copy in src/, which the next check on that runner,
        # clean: false, compiled)
        conds = step_conditions(text("nightly.yml"))
        self.assertEqual(conds["Untracked files under src/ removed (before)"], "")
        self.assertEqual(conds["Untracked files under src/ removed (after)"], "always()")
        lines = text("nightly.yml").splitlines()
        order = [ln.strip() for ln in lines if ln.strip().startswith("- name: ")]
        self.assertEqual(order[-3:], ["- name: Untracked files under src/ removed (before)",
                                      "- name: Drafts that would land now (tools/drafts_regrade.py --all)",
                                      "- name: Untracked files under src/ removed (after)"])
        for when in ("before", "after"):
            script = step_run(text("nightly.yml"), f"- name: Untracked files under src/ removed ({when})")
            self.assertIn("ls-files --others --exclude-standard -- src", script)   # untracked, not ignored, src/ only
            self.assertIn("Remove-Item -LiteralPath $f -Force", script)
            self.assertNotIn("-Recurse", script)
            self.assertNotIn("clean", script)


class PushFilter(unittest.TestCase):
    """The `changes` job's diff step, run as the workflow runs it."""

    @classmethod
    def setUpClass(cls):
        cls.bash = find_bash()
        cls.script = step_run(text("check-local.yml"), "- id: diff")

    def test_the_push_branch_is_in_the_script(self):
        self.assertRegex(self.script, r'elif \[ "\$EVENT" = push \]; then\n\s*echo .*\n\s*echo "paths=true"')

    def run_filter(self, repo: Path, **env) -> dict[str, str]:
        return self.run_step(self.script, repo, **env)[1]

    def run_step(self, script_text: str, repo: Path, check: bool = True, **env) -> tuple[int, dict[str, str]]:
        """A workflow step's script under `bash -e` in `repo`, as the runner runs it: (exit status, the
        GITHUB_OUTPUT lines)."""
        out = repo.parent / "output.txt"
        out.write_text("", encoding="utf-8")
        wf = text("check-local.yml")
        full = {**os.environ, "GITHUB_OUTPUT": str(out), "RUNNER_TEMP": str(repo.parent),
                "DECOMP_PATHS": decomp_paths(wf), "ABI_PATHS": decomp_paths(wf, "ABI_PATHS"),
                "EQUIV_TOOLS": decomp_paths(wf, "EQUIV_TOOLS"), "PR_BASE": "", "PR_HEAD": "", "BEFORE": "",
                "AFTER": "", **env}
        script = repo.parent / "step.sh"
        script.write_text(script_text, encoding="utf-8", newline="\n")
        # the workflow's checkout has tools/; the made-up repository gets the helper and the module it imports
        (repo / "tools").mkdir(exist_ok=True)
        for name in ("changed_paths.py", "equiv_audit.py"):
            shutil.copyfile(ROOT / "tools" / name, repo / "tools" / name)
        # `python3` of the workflow is this interpreter (a Windows machine has a stub of that name)
        shim = repo.parent / "shim"
        shim.mkdir(exist_ok=True)
        (shim / "python3").write_text(f'#!/bin/sh\nexec "{Path(sys.executable).as_posix()}" "$@"\n',
                                      encoding="utf-8", newline="\n")
        full["PATH"] = shim.as_posix() + os.pathsep + full["PATH"]
        r = subprocess.run([self.bash, "-e", script.as_posix()], cwd=repo, env=full, capture_output=True)
        if check and r.returncode:
            raise AssertionError(f"step failed ({r.returncode}): {r.stderr.decode(errors='replace')[-500:]}")
        return r.returncode, dict(ln.split("=", 1) for ln in out.read_text(encoding="utf-8").splitlines()
                                  if "=" in ln)

    def test_a_push_decides_from_the_tree(self):
        if not self.bash:
            self.skipTest("no bash")
        with tempfile.TemporaryDirectory() as tmp:
            repo = Path(tmp) / "repo"
            (repo / "src").mkdir(parents=True)
            (repo / "docs").mkdir()

            def git(*args):
                return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com",
                                       "-c", "core.autocrlf=false", *args], cwd=repo, check=True,
                                      capture_output=True, text=True).stdout.strip()
            git("init", "-q")
            (repo / "src" / "a.cpp").write_text("int a;\n", encoding="utf-8")
            (repo / "docs" / "a.md").write_text("a\n", encoding="utf-8")
            git("add", "-A")
            git("commit", "-qm", "one")
            first = git("rev-parse", "HEAD")
            (repo / "docs" / "a.md").write_text("b\n", encoding="utf-8")
            git("commit", "-qam", "documents only")
            docs = git("rev-parse", "HEAD")
            (repo / "src" / "a.cpp").write_text("int b;\n", encoding="utf-8")
            git("commit", "-qam", "a source")
            source = git("rev-parse", "HEAD")

            # A documents-only push still asks the recorded-pass lookup; the optional step follows the range.
            got = self.run_filter(repo, EVENT="push", BEFORE=first, AFTER=docs)
            self.assertEqual(got, {"paths": "true", "abi": "false"})
            got = self.run_filter(repo, EVENT="push", BEFORE=docs, AFTER=source)
            self.assertEqual(got["paths"], "true")
            # A push git cannot diff runs everything.
            got = self.run_filter(repo, EVENT="push", BEFORE="0" * 40, AFTER=source)
            self.assertEqual(got, {"paths": "true", "abi": "true"})
            # A pull request that changes only documents still skips.
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=first, PR_HEAD=docs)
            self.assertEqual(got["paths"], "false")
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=docs, PR_HEAD=source)
            self.assertEqual(got["paths"], "true")
            # the result-used facts follow their own paths (a source is none of them; nor is the workflow: A41)
            self.assertEqual(got["abi"], "false")
            (repo / ".github" / "workflows").mkdir(parents=True)
            (repo / ".github" / "workflows" / "check-local.yml").write_text("x\n", encoding="utf-8")
            git("add", ".github")
            git("commit", "-qm", "the workflow")
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=source, PR_HEAD=git("rev-parse", "HEAD"))
            self.assertEqual((got["paths"], got["abi"]), ("true", "false"))

    def test_a_pull_request_sees_a_non_ascii_path_and_an_ignored_submodule(self):
        # (`git diff --name-only` quoted the first and `.gitmodules` `ignore = all` hid the second: the check skipped)
        if not self.bash:
            self.skipTest("no bash")
        with tempfile.TemporaryDirectory() as tmp:
            repo = Path(tmp) / "repo"
            (repo / "docs").mkdir(parents=True)

            def git(*args):
                return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com",
                                       "-c", "core.autocrlf=false", *args], cwd=repo, check=True,
                                      capture_output=True, text=True, encoding="utf-8").stdout.strip()
            git("init", "-q")
            (repo / "docs" / "a.md").write_text("a\n", encoding="utf-8")
            git("config", "-f", ".gitmodules", "submodule.lib/nnsdk.path", "lib/nnsdk")
            git("config", "-f", ".gitmodules", "submodule.lib/nnsdk.url", "./nnsdk")
            git("config", "-f", ".gitmodules", "submodule.lib/nnsdk.ignore", "all")
            git("add", "-A")
            git("update-index", "--add", "--cacheinfo", f"160000,{'1' * 40},lib/nnsdk")
            git("commit", "-qm", "one")
            first = git("rev-parse", "HEAD")
            (repo / "src" / "game").mkdir(parents=True)
            (repo / "src" / "game" / "Ünk.cpp").write_text("int u;\n", encoding="utf-8")
            git("add", "-A")   # (drops the gitlink: no checkout of it)
            git("update-index", "--add", "--cacheinfo", f"160000,{'1' * 40},lib/nnsdk")
            git("commit", "-qm", "a non-ASCII source")
            unicode_head = git("rev-parse", "HEAD")
            git("update-index", "--cacheinfo", f"160000,{'2' * 40},lib/nnsdk")
            git("commit", "-qm", "the submodule's pointer")
            bump = git("rev-parse", "HEAD")
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=first, PR_HEAD=unicode_head)
            self.assertEqual(got["paths"], "true")
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=unicode_head, PR_HEAD=bump)
            self.assertEqual(got["paths"], "true")

    # main's pipeline before tools/changed_paths.py, as its workflow text had it
    OLD_INPUTS = r"""git ls-tree -r HEAD | awk -F '\t' '$2 ~ ENVIRON["DECOMP_PATHS"]' | sha256sum | cut -c1-64"""

    def repo_with(self, tmp: str, files: dict[str, str], odd: tuple[str, ...] = ()):
        """A repository (the made-up kind of run_step) with `files` committed, then `odd` names (a quote, a
        backslash, a tab, a newline: not creatable as files on Windows) added to the index of a second commit;
        returns (repo, git, first commit, second commit)."""
        repo = Path(tmp) / "repo"
        repo.mkdir()

        def git(*args):
            return subprocess.run(["git", "-c", "user.name=t", "-c", "user.email=t@example.com",
                                   "-c", "core.autocrlf=false", *args], cwd=repo, check=True,
                                  capture_output=True, text=True, encoding="utf-8").stdout.strip()
        git("init", "-q")
        for rel, body in files.items():
            (repo / rel).parent.mkdir(parents=True, exist_ok=True)
            (repo / rel).write_text(body, encoding="utf-8", newline="\n")
        git("add", "-A")
        git("commit", "-qm", "one")
        first = git("rev-parse", "HEAD")
        if odd:
            blob = git("rev-parse", "HEAD:" + next(iter(files)))
            for name in odd:
                git("-c", "core.protectNTFS=false", "update-index", "--add", "--cacheinfo", f"100644,{blob},{name}")
            git("commit", "-qm", "two")
        return repo, git, first, git("rev-parse", "HEAD")

    def test_an_empty_list_for_a_pull_request_runs_everything(self):
        if not self.bash:
            self.skipTest("no bash")
        with tempfile.TemporaryDirectory() as tmp:
            repo, _, first, _ = self.repo_with(tmp, {"docs/a.md": "a\n"})
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=first, PR_HEAD=first)
            self.assertEqual(got, {"paths": "true", "abi": "true"})

    def test_a_failing_helper_fails_the_step_never_a_skip(self):
        if not self.bash:
            self.skipTest("no bash")
        with tempfile.TemporaryDirectory() as tmp:
            repo, _, first, _ = self.repo_with(tmp, {"docs/a.md": "a\n"})
            # a range git cannot read
            rc, got = self.run_step(self.script, repo, check=False, EVENT="pull_request", PR_BASE="f" * 40,
                                    PR_HEAD=first)
            self.assertNotEqual(rc, 0)
            self.assertEqual(got, {})

    def test_a_pattern_that_fails_is_an_error_not_a_skip(self):
        if not self.bash:
            self.skipTest("no bash")
        with tempfile.TemporaryDirectory() as tmp:
            repo, git, first, _ = self.repo_with(tmp, {"docs/a.md": "a\n"})
            (repo / "docs" / "a.md").write_text("b\n", encoding="utf-8")
            git("commit", "-qam", "documents only")
            head = git("rev-parse", "HEAD")
            rc, got = self.run_step(self.script, repo, check=False, EVENT="pull_request", PR_BASE=first,
                                    PR_HEAD=head)
            self.assertEqual((rc, got["paths"]), (0, "false"))
            for key in ("DECOMP_PATHS", "ABI_PATHS"):
                with self.subTest(key=key):
                    rc, got = self.run_step(self.script, repo, check=False, EVENT="pull_request", PR_BASE=first,
                                            PR_HEAD=head, **{key: "("})
                    self.assertNotEqual(rc, 0)

    def test_the_docs_only_step_of_the_compile_workflow(self):
        if not self.bash:
            self.skipTest("no bash")
        script = step_run(text("build.yml"), "- id: diff")
        with tempfile.TemporaryDirectory() as tmp:
            repo, git, first, _ = self.repo_with(tmp, {"docs/a.md": "a\n", "README.md": "r\n"})

            def commit(files: dict[str, str]) -> str:
                for rel, body in files.items():
                    (repo / rel).parent.mkdir(parents=True, exist_ok=True)
                    (repo / rel).write_text(body, encoding="utf-8", newline="\n")
                # only these files: run_step copies tools/changed_paths.py in, and Python may rewrite its
                # tools/__pycache__ on any run, which `add -A` would commit as a change that is not documentation
                git("add", "--", *files)
                git("commit", "-qm", "c")
                return git("rev-parse", "HEAD")

            tool_paths = decomp_paths(text("build.yml"), "TOOL_TEST_PATHS")
            compile_paths = decomp_paths(text("build.yml"), "COMPILE_PATHS")

            def step(base: str, head: str, **env) -> tuple[int, dict]:
                return self.run_step(script, repo, check=False, BASE=base, HEAD=head, TOOL_TEST_PATHS=tool_paths,
                                     **{"COMPILE_PATHS": compile_paths, **env})

            def compiles(base: str, head: str) -> str | None:
                return step(base, head)[1].get("compile")

            def docs_only(base: str, head: str, **env) -> tuple[int, str | None]:
                rc, got = step(base, head, **env)
                return rc, got.get("docs_only")

            def tools(base: str, head: str) -> str | None:
                return step(base, head)[1].get("tools")
            docs = commit({"docs/b.md": "b\n", "docs/Ünk.md": "u\n"})
            self.assertEqual(docs_only(first, docs), (0, "true"))
            # the tool tests read docs/ (issue #1173); a documents-only pull request skips the compile job, so main and
            # the nightly run test it
            self.assertEqual(tools(first, docs), "true")
            # only docs/, CLAUDE.md and port/'s .md files are documentation: the tool tests read documents
            # elsewhere, under tools/ and .claude/ among them (issue #1173)
            tool_doc = commit({"tools/batch/README.md": "t\n", "docs/c.md": "c\n"})
            self.assertEqual(docs_only(docs, tool_doc), (0, "false"))
            agent = commit({".claude/agents/worker.md": "a\n"})
            self.assertEqual(docs_only(tool_doc, agent), (0, "false"))
            readme = commit({"README.md": "r2\n"})
            self.assertEqual(docs_only(agent, readme), (0, "false"))
            nested = commit({"docs/tools/d.md": "d\n", "port/tools.md": "p\n", "CLAUDE.md": "c\n"})
            self.assertEqual(docs_only(readme, nested), (0, "true"))
            source = commit({"src/game/Ünk.cpp": "int u;\n"})
            self.assertEqual(docs_only(nested, source), (0, "false"))
            self.assertEqual(docs_only(first, source), (0, "false"))
            self.assertEqual(docs_only(source, source), (0, "false"))   # nothing listed: compile anyway
            self.assertEqual(tools(source, source), "true")             # and test
            # a matching pull request (sources and the data it derives) does not run the tool tests (the CI cuts)
            self.assertEqual(tools(nested, source), "false")
            matching = commit({"include/game/A.h": "int a;\n", "data/functions/main_00.csv": "x\n",
                               "data/equivalence.csv": "e\n", "data/inline_statics.csv": "i\n",
                               "data/reloc_ceiling.csv": "r\n"})
            self.assertEqual(tools(source, matching), "false")
            for path in ("tools/x.py", ".github/workflows/x.yml", ".claude/agents/w.md", "data/names.csv",
                         "lib/sub2/x.h", "CONTRIBUTING.md"):
                with self.subTest(path=path):
                    before = git("rev-parse", "HEAD")
                    self.assertEqual(tools(before, commit({path: path + "\n"})), "true")
            # the compile steps (package 9): a source compiles, a matching pull request's data and a tool the
            # compile steps do not load do not; nothing listed compiles anyway
            self.assertEqual(compiles(nested, source), "true")
            self.assertEqual(compiles(first, docs), "false")
            self.assertEqual(compiles(source, source), "true")
            for path, want in (("tools/train.py", "false"), ("data/functions/main_01.csv", "false"),
                               ("drafts/index/0x7100000100.csv", "false"), ("tools/buildcfg.py", "true"),
                               ("tools/dread/new.py", "true"), ("port/x.h", "true"), ("data/toolchains.json", "true"),
                               (".github/workflows/build.yml", "true")):
                with self.subTest(path=path):
                    before = git("rev-parse", "HEAD")
                    self.assertEqual(compiles(before, commit({path: path + "\n"})), want)
            # a submodule bump `ignore = all` hides from git diff
            git("config", "-f", ".gitmodules", "submodule.lib/sub.path", "lib/sub")
            git("config", "-f", ".gitmodules", "submodule.lib/sub.url", "./sub")
            git("config", "-f", ".gitmodules", "submodule.lib/sub.ignore", "all")
            git("add", ".gitmodules")
            git("update-index", "--add", "--cacheinfo", f"160000,{'1' * 40},lib/sub")
            git("commit", "-qm", "sub")
            sub1 = git("rev-parse", "HEAD")
            git("update-index", "--cacheinfo", f"160000,{'2' * 40},lib/sub")
            git("commit", "-qm", "bump")
            self.assertEqual(docs_only(sub1, git("rev-parse", "HEAD")), (0, "false"))
            # a git failure fails the step, so the compile job still runs (it is skipped only on "true")
            rc, out = docs_only("f" * 40, source)
            self.assertNotEqual(rc, 0)
            self.assertIsNone(out)

    def test_the_inputs_step_hashes_what_the_old_pipeline_did(self):
        if not self.bash:
            self.skipTest("no bash")
        script = step_run(text("check-local.yml"), "- id: inputs")
        with tempfile.TemporaryDirectory() as tmp:
            # names git quotes, all outside the watched paths, and plain ones inside
            repo, git, _, head = self.repo_with(
                tmp, {"src/a.cpp": "int a;\n", "include/a.h": "int a;\n", "docs/a.md": "a\n", "docs/Ünk.md": "u\n",
                      "tools/check.py": "#\n"},
                odd=('docs/q"uote.md', "docs/back\\slash.md", "docs/t\tab.md"))   # (a newline name always counts: not here)
            rc, got = self.run_step(script, repo)
            old = subprocess.run([self.bash, "-c", self.OLD_INPUTS], cwd=repo, capture_output=True, text=True,
                                 env={**os.environ, "DECOMP_PATHS": decomp_paths(text("check-local.yml"))})
            self.assertEqual(old.returncode, 0, old.stderr)
            # (the quoted-name docs files are not inputs; the new step and the old one agree on the tree)
            self.assertRegex(got["hash"], r"^[0-9a-f]{64}$")
            self.assertEqual(got["hash"], old.stdout.strip())
            # a watched path git quotes: the old pipeline never saw it, the new step does (the one-time change)
            (repo / "src" / "Ünk.cpp").write_text("int u;\n", encoding="utf-8")
            git("add", "src")   # (not -A: run_step put untracked copies of the helper in tools/)
            git("commit", "-qm", "a watched non-ASCII path")
            rc, got2 = self.run_step(script, repo)
            old2 = subprocess.run([self.bash, "-c", self.OLD_INPUTS], cwd=repo, capture_output=True, text=True,
                                  env={**os.environ, "DECOMP_PATHS": decomp_paths(text("check-local.yml"))})
            self.assertEqual(old2.stdout.strip(), old.stdout.strip())
            self.assertNotEqual(got2["hash"], got["hash"])


# A stand-in for the gh CLI: logs its arguments and answers the two lookups of the `merged` step as its --jq filters
# would (the pull request numbers, one a line; the count of caches with the exact key), from the environment.
FAKE_GH = r'''import json, os, sys
args = sys.argv[1:]
with open(os.environ["FAKE_GH_LOG"], "a", encoding="utf-8") as fh:
    fh.write(" ".join(args) + "\n")
url = args[1]
if "/pulls" in url and not os.environ.get("FAKE_PULLS_FAIL"):
    sys.stdout.buffer.write(os.environ.get("FAKE_PULLS", "").encode())
elif "/actions/caches" in url and not os.environ.get("FAKE_CACHES_FAIL"):
    n = url.split("refs/pull/", 1)[1].split("/", 1)[0]
    sys.stdout.buffer.write(b"%d\n" % json.loads(os.environ.get("FAKE_CACHES", "{}")).get(n, 0))
else:
    sys.exit(1)
'''


class MergedPullRequest(unittest.TestCase):
    """A push run skips the check when the pull request it merged recorded a pass with exactly these inputs (friction
    audit A16): the `changes` job's `merged` and `decide` steps, run under bash with a stand-in for gh."""

    KEY = "check-passed-" + "ab" * 32

    @classmethod
    def setUpClass(cls):
        cls.bash = find_bash()
        cls.wf = text("check-local.yml")

    def run_step(self, marker: str, **env) -> tuple[int, dict[str, str], str]:
        """(exit status, GITHUB_OUTPUT lines, the gh calls logged)."""
        if not self.bash:
            self.skipTest("no bash")
        with tempfile.TemporaryDirectory() as tmp:
            t = Path(tmp)
            (t / "fake_gh.py").write_text(FAKE_GH, encoding="utf-8")
            gh = t / "gh"
            gh.write_text(f'#!/bin/sh\nexec "{Path(sys.executable).as_posix()}" "{(t / "fake_gh.py").as_posix()}" '
                          '"$@"\n', encoding="utf-8", newline="\n")
            # executable, or bash's PATH lookup on Linux passes over it to the runner's real gh (Git Bash runs any
            # file that starts with #!)
            os.chmod(gh, os.stat(gh).st_mode | stat.S_IXUSR | stat.S_IXGRP | stat.S_IXOTH)
            (t / "step.sh").write_text(step_run(self.wf, marker), encoding="utf-8", newline="\n")
            out, log = t / "output.txt", t / "gh.log"
            out.write_text("", encoding="utf-8")
            log.write_text("", encoding="utf-8")
            full = {**os.environ, "GITHUB_OUTPUT": str(out), "FAKE_GH_LOG": str(log), "GH_TOKEN": "x",
                    "REPO": "owner/repo", "AFTER": "c" * 40, "KEY": self.KEY, **env}
            full["PATH"] = t.as_posix() + os.pathsep + full["PATH"]
            # the step must reach the stand-in, never a real gh (which would call GitHub from a unit test)
            found = subprocess.run([self.bash, "-c", "command -v gh"], cwd=t, env=full, capture_output=True,
                                   text=True).stdout.strip()
            self.assertTrue(found.endswith(f"/{t.name}/gh"), f"bash resolves gh to {found!r}, not the stand-in")
            r = subprocess.run([self.bash, "-e", (t / "step.sh").as_posix()], cwd=t, env=full, capture_output=True)
            return (r.returncode, dict(ln.split("=", 1) for ln in out.read_text(encoding="utf-8").splitlines()
                                       if "=" in ln), log.read_text(encoding="utf-8"))

    def merged(self, **env) -> tuple[int, str | None, str]:
        rc, got, log = self.run_step("- id: merged", **env)
        return rc, got.get("hit"), log

    def test_the_merged_pull_requests_record_skips(self):
        rc, hit, log = self.merged(FAKE_PULLS="17\n", FAKE_CACHES='{"17": 1}')
        self.assertEqual((rc, hit), (0, "true"))
        self.assertIn("repos/owner/repo/commits/" + "c" * 40 + "/pulls", log)
        self.assertIn(f"repos/owner/repo/actions/caches?ref=refs/pull/17/merge&key={self.KEY}", log)

    def test_no_record_or_a_failed_lookup_runs_the_check(self):
        pulls = "api repos/owner/repo/commits/" + "c" * 40 + "/pulls"
        caches = "api repos/owner/repo/actions/caches?ref=refs/pull/"
        # (the environment, whether the record is looked up)
        for env, looked_up in (({"FAKE_PULLS": "17\n", "FAKE_CACHES": "{}"}, True),   # no pass with these inputs
                               ({"FAKE_PULLS": ""}, False),                           # no pull request (a direct push)
                               ({"FAKE_PULLS_FAIL": "1"}, False),                     # the API failed
                               ({"FAKE_PULLS": "17\n", "FAKE_CACHES_FAIL": "1"}, True),
                               ({"FAKE_PULLS": "17x\n", "FAKE_CACHES": '{"17x": 1}'}, False)):  # not a number
            with self.subTest(env=env):
                rc, hit, log = self.merged(**env)
                self.assertEqual((rc, hit), (0, "false"))
                # the stand-in answered: the lookup that failed or found nothing is the one this case makes
                calls = log.splitlines()
                self.assertTrue(calls and calls[0].startswith(pulls), log)
                self.assertEqual(any(c.startswith(caches) for c in calls), looked_up, log)

    def test_the_lookup_takes_only_this_repositorys_pull_request_merged_here_and_the_exact_key(self):
        script = step_run(self.wf, "- id: merged")
        self.assertIn('.merge_commit_sha == \\"$AFTER\\"', script)
        self.assertIn('.head.repo.full_name == \\"$REPO\\"', script)
        self.assertIn('select(.key == \\"$KEY\\")', script)
        # a push run only, and only when main's own scope has no record
        lines = self.wf.splitlines()
        at = next(i for i, ln in enumerate(lines) if ln.strip() == "- id: merged")
        self.assertEqual(lines[at + 1].strip(), "if: github.event_name == 'push' && steps.diff.outputs.paths == 'true' "
                                                "&& steps.passed.outputs.cache-hit != 'true'")

    def test_decide(self):
        cases = [({"PATHS": "true", "PASSED": "", "MERGED": "true"}, "false"),
                 ({"PATHS": "true", "PASSED": "true", "MERGED": ""}, "false"),
                 ({"PATHS": "true", "PASSED": "", "MERGED": "false"}, "true"),
                 ({"PATHS": "true", "PASSED": "", "MERGED": ""}, "true"),
                 ({"PATHS": "false", "PASSED": "", "MERGED": "true"}, "false")]
        for env, decomp in cases:
            with self.subTest(env=env):
                rc, got, log = self.run_step("- id: decide", **env)
                self.assertEqual((rc, got.get("decomp"), log), (0, decomp, ""))

    def test_a_skipped_push_copies_the_record_to_mains_scope(self):
        lines = self.wf.splitlines()
        at = next(i for i, ln in enumerate(lines) if ln.strip() == "record:")
        cond = " ".join(ln.strip() for ln in block(lines, at)[2:6])
        self.assertIn("!cancelled()", cond)
        self.assertIn("needs.check.result == 'success' || (github.event_name == 'push' && "
                      "needs.changes.outputs.merged == 'true')", cond)


class Alarm(unittest.TestCase):
    def test_a_timed_out_or_unstarted_run_on_main_is_reported_too(self):
        # (the push check is the guard after a merge; friction audit A22. A cancelled run is not: a newer push
        # replaces a waiting one.)
        src = text("nightly.yml")
        for conclusion in ("failure", "timed_out", "startup_failure"):
            self.assertIn(f"github.event.workflow_run.conclusion == '{conclusion}'", src)
        self.assertNotIn("conclusion == 'cancelled'", src)


class Runners(unittest.TestCase):
    """A pull request's or a push's check runs on either runner (friction audit A15), so a pull request's verdicts step
    must read and write the one history of verdict times both runners keep: a disagreement recorded on one runner
    keeps the row from being passed over on the other (the review of #1248)."""

    VERDICTS = "- name: Verdicts this pull request adds or changes (tools/equiv_audit.py)"

    def test_a_pull_request_or_push_check_takes_either_runner(self):
        lines = text("check-local.yml").splitlines()
        at = next(i for i, ln in enumerate(lines) if ln.strip() == "check:")
        runs_on = next(ln.strip() for ln in lines[at:] if ln.strip().startswith("runs-on:"))
        self.assertEqual(runs_on, "runs-on: ${{ (github.event_name == 'schedule' || github.event_name == "
                                  "'workflow_dispatch') && fromJSON('[\"self-hosted\", \"heavy\"]') || "
                                  "fromJSON('[\"self-hosted\"]') }}")

    def test_both_commands_of_the_verdicts_step_take_the_shared_times(self):
        script = step_run(text("check-local.yml"), self.VERDICTS)
        for command in ("tools/equiv_audit.py pr-rows ", "tools/equiv_audit.py run "):
            line = next(ln for ln in script.splitlines() if command in ln)
            self.assertTrue(line.rstrip().endswith("@times"), line)

    def test_the_shared_times_reach_the_script_as_two_arguments_or_none(self):
        # (as with @accept: a bare `if` yielding one string is unrolled, and splatting a string passes its characters)
        script = step_run(text("check-local.yml"), self.VERDICTS)
        line = next(ln.strip() for ln in script.splitlines() if ln.strip().startswith("$times = "))
        self.assertIn("@(if ($env:DREAD_EQUIV_TIMES)", line)
        ps = shutil.which("powershell.exe")
        if ps is None:
            self.skipTest("powershell.exe is not available")
        with tempfile.TemporaryDirectory() as tmp:
            # a native stub: a PowerShell function would bind a splatted string whole and hide the bug
            stub = Path(tmp) / "stub.py"
            stub.write_text("import sys\nfor a in sys.argv[1:]:\n    print('arg=' + a)\n", encoding="ascii")
            ps1 = Path(tmp) / "times.ps1"
            ps1.write_text(f"$py = '{sys.executable}'\n{line}\n& $py '{stub}' one @times\n", encoding="ascii")
            shared = r"D:\other runner\build\equiv-times.csv"
            for value, want in ((shared, ["arg=one", "arg=--times", "arg=" + shared]), ("", ["arg=one"])):
                env = {k: v for k, v in os.environ.items() if k != "DREAD_EQUIV_TIMES"}
                if value:
                    env["DREAD_EQUIV_TIMES"] = value
                done = subprocess.run([ps, "-NoProfile", "-NonInteractive", "-File", str(ps1)],
                                      capture_output=True, text=True, env=env)
                self.assertEqual(done.returncode, 0, done.stderr)
                self.assertEqual(done.stdout.splitlines(), want)


if __name__ == "__main__":
    unittest.main()
