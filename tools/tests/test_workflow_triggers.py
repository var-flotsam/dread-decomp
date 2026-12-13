"""The workflows' triggers, concurrency and derived-file comparison (review of 2026-12-08, R2-3, R2-11, R2-19, R2-20).

- R2-19: a change of a pull request's base is an `edited` event, which `pull_request` does not run on by default, so
  every workflow lists it; a base change cancels a running check or compile on the old base, while a title or
  description edit (also `edited`) must not, only wait behind it.
- R2-20: a push run of the self-hosted check decides from the tree, not from the pushed range (the filter sets
  `paths=true` for a push, so the recorded-pass lookup decides), and a push run is never cancelled.
- R2-3: after `check.py --update` the self-hosted job compares every file it derives with the committed one.
- R2-11: the tracked ruleset requires a branch to be up to date. The live ruleset is the authority
  (`gh api repos/var-flotsam/dread-decomp/rulesets/<id>`); this reads the tracked file only, with no network.

Read without a YAML library, which the CI image lacks. The push branch of the filter is also run, under bash, in
a made-up repository (skipped where no bash is found).
"""

import json
import os
import re
import shutil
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
DERIVED = ("data/functions", "data/inline_statics.csv", "data/reloc_ceiling.csv")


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
    def test_every_pull_request_workflow_runs_on_edited(self):
        for name in PULL_REQUEST_WORKFLOWS:
            types = pull_request_types(text(name))
            self.assertIsNotNone(types, f"{name}: pull_request has no `types:`")
            self.assertEqual(sorted(types), sorted(["opened", "synchronize", "reopened", "edited"]), name)

    def test_reader(self):
        src = ("on:\n  pull_request:\n    # a comment\n    types: [opened, edited]\n  push:\n    branches: [main]\n"
               "concurrency:\n  group: g\n  cancel-in-progress: ${{ x }}\njobs:\n")
        self.assertEqual(pull_request_types(src), ["opened", "edited"])
        self.assertIsNone(pull_request_types("on:\n  pull_request:\n  push:\n    branches: [main]\n"))
        self.assertEqual(cancel_in_progress(src), "${{ x }}")

    EDITED = "github.event.action != 'edited' || github.event.changes.base != null"

    def test_only_a_base_change_among_edits_cancels(self):
        # A title or description edit waits behind a running run; a base change (`changes.base` in the event's
        # payload) cancels the run on the old base.
        self.assertEqual(cancel_in_progress(text("build.yml")), "${{ " + self.EDITED + " }}")

    def test_a_push_check_is_never_cancelled(self):
        self.assertEqual(cancel_in_progress(text("check-local.yml")),
                         "${{ github.event_name == 'pull_request' && (" + self.EDITED + ") }}")


class DerivedFiles(unittest.TestCase):
    def test_the_comparison_after_update_names_every_derived_file(self):
        script = step_run(text("check-local.yml"),
                          "- name: Committed derived files match (data/functions, data/inline_statics.csv, "
                          "data/reloc_ceiling.csv)")
        self.assertIn("git diff --stat --exit-code", script)
        missing = [p for p in DERIVED if f"'{p}'" not in script]
        self.assertEqual(missing, [], "compare these after check.py --update as well")
        self.assertIn("check.py --version 2.1.0 --update", script)   # the message names the fixing command


class Ruleset(unittest.TestCase):
    def test_tracked_ruleset_requires_an_up_to_date_branch(self):
        # The live ruleset is the authority; this file is to say exactly what it says (read back 2026-12-09).
        rules = json.loads((ROOT / ".github" / "rulesets" / "main.json").read_text(encoding="utf-8"))["rules"]
        checks, = [r["parameters"] for r in rules if r["type"] == "required_status_checks"]
        self.assertIs(checks["strict_required_status_checks_policy"], True)
        self.assertEqual({c["context"] for c in checks["required_status_checks"]}, {"policy", "compile", "check"})


class PushFilter(unittest.TestCase):
    """The `changes` job's diff step, run as the workflow runs it."""

    @classmethod
    def setUpClass(cls):
        cls.bash = find_bash()
        cls.script = step_run(text("check-local.yml"), "- id: diff")

    def test_the_push_branch_is_in_the_script(self):
        self.assertRegex(self.script, r'elif \[ "\$EVENT" = push \]; then\n\s*echo .*\n\s*echo "paths=true"')

    def run_filter(self, repo: Path, **env) -> dict[str, str]:
        out = repo.parent / "output.txt"
        out.write_text("", encoding="utf-8")
        wf = text("check-local.yml")
        full = {**os.environ, "GITHUB_OUTPUT": str(out), "RUNNER_TEMP": str(repo.parent),
                "DECOMP_PATHS": decomp_paths(wf), "ABI_PATHS": decomp_paths(wf, "ABI_PATHS"),
                "FNLIST_PATHS": decomp_paths(wf, "FNLIST_PATHS"), "PR_BASE": "", "PR_HEAD": "", "BEFORE": "",
                "AFTER": "", **env}
        script = repo.parent / "diff.sh"
        script.write_text(self.script, encoding="utf-8", newline="\n")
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
        subprocess.run([self.bash, "-e", script.as_posix()], cwd=repo, env=full, check=True, capture_output=True)
        return dict(ln.split("=", 1) for ln in out.read_text(encoding="utf-8").splitlines() if "=" in ln)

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

            # A documents-only push still asks the recorded-pass lookup; the optional steps follow the range.
            got = self.run_filter(repo, EVENT="push", BEFORE=first, AFTER=docs)
            self.assertEqual(got, {"paths": "true", "abi": "false", "fnlist": "false"})
            got = self.run_filter(repo, EVENT="push", BEFORE=docs, AFTER=source)
            self.assertEqual(got["paths"], "true")
            # A push git cannot diff runs everything.
            got = self.run_filter(repo, EVENT="push", BEFORE="0" * 40, AFTER=source)
            self.assertEqual(got, {"paths": "true", "abi": "true", "fnlist": "true"})
            # A pull request that changes only documents still skips.
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=first, PR_HEAD=docs)
            self.assertEqual(got["paths"], "false")
            got = self.run_filter(repo, EVENT="pull_request", PR_BASE=docs, PR_HEAD=source)
            self.assertEqual(got["paths"], "true")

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


if __name__ == "__main__":
    unittest.main()
