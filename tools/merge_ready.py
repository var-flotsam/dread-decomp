#!/usr/bin/env python3
"""Decide whether the coordinator may merge a pull request now, from `gh pr view --json` output on stdin.

The decision behind .claude/skills/dread-merge/merge.sh (CLAUDE.md, "Pushing and merging"; docs/maintaining.md,
"Merging a pull request"), kept apart so it can be tested without GitHub. It prints one line,
`<VERDICT> <head sha> <reason>`, and exits 0; VERDICT is one of

  MERGE   policy, compile and check finished SUCCESS on the head (or an allowed skip, below) and
          mergeStateStatus is CLEAN: merge with `gh pr merge N --merge --match-head-commit <sha>`
  UPDATE  the branch is behind main (BEHIND): `gh pr update-branch N`, then wait for the new runs
  WAIT    a required check has not finished, or GitHub has not computed the merge state yet
  STOP    anything else: closed or merged, a draft, conflicts (DIRTY), a required check that failed, was
          cancelled or is missing, a skip that is not allowed, or a state other than CLEAN once all are done

The required checks are the ruleset's: policy, compile and check. When a name has several runs (a re-run, an
`edited` event), the one started last decides, and any of them still running means WAIT.

Skips (docs/maintaining.md: "Two skips are normal and count as passing, but the merging session confirms the
reason before it merges"):
  - check SKIPPED counts only with --allow-skip, which the operator passes after reading the `changes` job's log
    and finding the documented reason (no checked input changed, or a check with the same inputs already passed).
  - compile SKIPPED counts only with --allow-skip and only when this tool can see that every changed path is
    documentation by the `docs-only` job's own rule (under docs/ or ending .md): the file list must be complete
    (as many files as changedFiles) and hold no rename, whose old path gh does not list.
  - policy SKIPPED never counts.

Usage:
  python tools/merge_ready.py [--allow-skip] < pr.json   # pr.json: gh pr view N --json state,isDraft,mergeStateStatus,headRefOid,statusCheckRollup,files,changedFiles
"""

from __future__ import annotations

import argparse
import json
import re
import sys

REQUIRED = ("policy", "compile", "check")
FIELDS = "state,isDraft,mergeStateStatus,headRefOid,statusCheckRollup,files,changedFiles"
DOCS_PATH = re.compile(r"^docs/|\.md$")   # build.yml, job docs-only: grep -Ev '^docs/|\.md$'
# Merge states GitHub reports while it is still working the state out.
TRANSIENT = {"UNKNOWN", "BLOCKED"}


def _name(run: dict) -> str:
    return run.get("name") or run.get("context") or ""


def _status(run: dict) -> tuple[str, str]:
    """(status, conclusion) of a CheckRun or a StatusContext, upper case."""
    if run.get("__typename") == "StatusContext" or ("state" in run and "status" not in run):
        state = (run.get("state") or "").upper()
        return ("IN_PROGRESS", "") if state in ("PENDING", "EXPECTED", "") else ("COMPLETED", state)
    return (run.get("status") or "").upper(), (run.get("conclusion") or "").upper()


def required_runs(rollup: list[dict]) -> dict[str, tuple[str, str] | None]:
    """name -> (status, conclusion) of the required check's deciding run (None when it has no run). A name with a
    run that is not completed reads as in progress; otherwise the run started (or completed) last decides."""
    out: dict[str, tuple[str, str] | None] = {}
    for name in REQUIRED:
        runs = [r for r in rollup or [] if _name(r) == name]
        if not runs:
            out[name] = None
            continue
        statuses = [_status(r) for r in runs]
        if any(s != "COMPLETED" for s, _ in statuses):
            out[name] = ("IN_PROGRESS", "")
            continue
        last = max(range(len(runs)), key=lambda i: (runs[i].get("startedAt") or "", runs[i].get("completedAt") or ""))
        out[name] = statuses[last]
    return out


def docs_only(pr: dict) -> tuple[bool, str]:
    """(every changed path is documentation by the docs-only job's rule, why not)."""
    files = pr.get("files")
    if not isinstance(files, list) or not files:
        return False, "no file list (ask gh for the `files` and `changedFiles` fields)"
    if pr.get("changedFiles") != len(files):
        return False, f"gh listed {len(files)} of {pr.get('changedFiles')} changed files"
    for f in files:
        path = f.get("path") or ""
        if (f.get("changeType") or "").upper() == "RENAMED":
            return False, f"{path} is a rename (its old path is not listed)"
        if not DOCS_PATH.search(path):
            return False, f"{path} is not documentation"
    return True, ""


def decide(pr: dict, allow_skip: bool = False) -> tuple[str, str, str]:
    """(verdict, head sha, reason) for one `gh pr view --json` object."""
    sha = pr.get("headRefOid") or "-"
    state = (pr.get("state") or "").upper()
    merge_state = (pr.get("mergeStateStatus") or "").upper()
    if state != "OPEN":
        return "STOP", sha, f"the pull request is {state or 'of unknown state'}"
    if pr.get("isDraft"):
        return "STOP", sha, "the pull request is a draft"
    if merge_state == "DIRTY":
        return "STOP", sha, "DIRTY: it conflicts with main; resolve that on the branch first"
    if merge_state == "BEHIND":
        return "UPDATE", sha, "BEHIND: the branch is behind main"
    runs = required_runs(pr.get("statusCheckRollup") or [])
    pending = [n for n, r in runs.items() if r is not None and r[0] != "COMPLETED"]
    missing = [n for n, r in runs.items() if r is None]
    for name, r in runs.items():
        if r is None or r[0] != "COMPLETED":
            continue
        conclusion = r[1]
        if conclusion == "SUCCESS":
            continue
        if conclusion != "SKIPPED":
            return "STOP", sha, f"{name} finished {conclusion or 'with no conclusion'}"
        if name == "policy":
            return "STOP", sha, "policy was skipped, which never counts"
        if not allow_skip:
            return "STOP", sha, (f"{name} was skipped: confirm the documented reason, then run again with allowskip"
                                 if name == "check" else
                                 "compile was skipped (docs-only): confirm the changed paths, then run again with "
                                 "allowskip")
        if name == "compile":
            ok, why = docs_only(pr)
            if not ok:
                return "STOP", sha, f"compile was skipped but the change is not docs-only as far as gh shows: {why}"
    if pending:
        return "WAIT", sha, f"not finished: {', '.join(pending)}"
    if missing:
        # A required check that never reported: GitHub may still be queuing it; once the state is settled it is
        # a stop, never a pass.
        if merge_state in TRANSIENT or not merge_state:
            return "WAIT", sha, f"no run yet: {', '.join(missing)}"
        return "STOP", sha, f"no run of {', '.join(missing)} on the head, merge state {merge_state}"
    if merge_state == "CLEAN":
        return "MERGE", sha, "policy, compile and check finished on the head and the merge state is CLEAN"
    if merge_state in TRANSIENT or not merge_state:
        return "WAIT", sha, f"checks finished, merge state {merge_state or 'not reported'}"
    return "STOP", sha, f"checks finished but the merge state is {merge_state}, not CLEAN"


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--allow-skip", action="store_true",
                    help="count a SKIPPED check (and a docs-only SKIPPED compile) whose reason the operator confirmed")
    args = ap.parse_args(argv)
    raw = sys.stdin.buffer.read().decode("utf-8", "replace").lstrip(chr(0xFEFF))
    try:
        pr = json.loads(raw)
    except ValueError as e:
        print(f"STOP - gh's output is not JSON ({e})")
        return 0
    if not isinstance(pr, dict):
        print("STOP - gh's output is not a JSON object")
        return 0
    verdict, sha, reason = decide(pr, args.allow_skip)
    print(f"{verdict} {sha} {reason}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
