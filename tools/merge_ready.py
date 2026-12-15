#!/usr/bin/env python3
"""Decide whether the coordinator may merge a pull request now, from `gh pr view --json` output on stdin.

The decision behind .claude/skills/dread-merge/merge.sh (CLAUDE.md, "Pushing and merging"; docs/maintaining.md,
"Merging a pull request"), kept apart so it can be tested without GitHub. It prints one line,
`<VERDICT> <head sha> <reason>`, and exits 0 (on malformed input too: the verdict is then STOP); VERDICT is one of

  MERGE   policy, compile and check finished SUCCESS on the head (or a skip that counts, below) and
          mergeStateStatus is CLEAN: merge with `gh pr merge N --merge --match-head-commit <sha>`
  UPDATE  the branch is behind main (BEHIND), or GitHub's line merge conflicts with main (DIRTY), no required check
          has failed, and the branch is a claude/* branch of var-flotsam/dread-decomp itself: merge main into it
          locally with the table driver and push (tools/merge_main.py update: a keyed table that GitHub reports as a
          conflict merges row by row there; a conflict it cannot settle stops there), then wait
  WAIT    a required check has not finished, or has not started while GitHub reports BLOCKED or UNKNOWN, or every
          check finished and GitHub has not computed the merge state (reason `UNKNOWN: ...`, which merge.sh waits
          on for a short time only)
  STOP    anything else: closed or merged, a draft, a head that is not a 40-hex commit, a required check that
          failed, was cancelled or is missing, a skip that does not count, a branch behind or in conflict with main
          that is a fork's or not claude/* (ask the owner), BLOCKED once every check finished (review threads or a
          later run), malformed input, or any other state

Checked in this order: the pull request, the head, the input's shape, failed required checks and skips that do not
count, DIRTY, a missing check (unless GitHub is still queuing it), then BEHIND, then running checks, then the merge
state.

The required checks are the ruleset's: policy, compile and check. When a name has several runs (a re-run), any of
them still running means WAIT; otherwise the run started last decides, and when runs cannot be ordered (equal or
missing start times) any of those that is not SUCCESS decides. The job that decides a skip is read the same way.

Skips (friction audit A04, 2026-12-15: the operator's read of a log added nothing, since the skip is the workflow's
own deterministic rule; tools/tests/test_decomp_paths.py and test_workflow_triggers.py guard the rules):
  - check SKIPPED counts when the `changes` job of the workflow "check (self-hosted)" finished SUCCESS on the head
    (no input of the matching build changed, or a check with the same inputs already passed) and the head is not a
    fork's (isCrossRepository false: a fork's pull request skips check by its own condition while `changes`
    succeeds; run tools/check.py by hand on a fork's branch).
  - compile SKIPPED counts when the `docs-only` job of the workflow "build" finished SUCCESS on the head (it skips
    compile only when every changed path is documentation).
  - policy SKIPPED never counts.
Anything else about a skip (the deciding job missing, failed, of another workflow) is a STOP; the deciding job still
running is a WAIT. --allow-skip is accepted and changes nothing (merge.sh of an older checkout passes it).

Usage:
  python tools/merge_ready.py < pr.json   # pr.json: gh pr view N --json "$(python tools/merge_ready.py --fields)"
  python tools/merge_ready.py --fields    # the gh fields it reads
"""

from __future__ import annotations

import argparse
import json
import re
import sys

REQUIRED = ("policy", "compile", "check")
REPOSITORY = ("var-flotsam", "dread-decomp")
FIELDS = ("state,isDraft,mergeStateStatus,headRefOid,headRefName,headRepository,headRepositoryOwner,"
          "isCrossRepository,statusCheckRollup")
# A skipped required check counts when this job (name, workflow name) finished SUCCESS on the head: the workflow's own
# rule for the skip (build.yml's compile `if`; check-local.yml's check `if`).
SKIP_DECIDED_BY = {"compile": ("docs-only", "build"), "check": ("changes", "check (self-hosted)")}
SHA = re.compile(r"^[0-9a-f]{40}$")
# Merge states GitHub reports while it is still working the state out, or while a required check is queued.
TRANSIENT = {"UNKNOWN", "BLOCKED", ""}


class Malformed(ValueError):
    pass


def _name(run: dict) -> str:
    return run.get("name") or run.get("context") or ""


def _status(run: dict) -> tuple[str, str]:
    """(status, conclusion) of a CheckRun or a StatusContext, upper case."""
    if run.get("__typename") == "StatusContext" or ("state" in run and "status" not in run):
        state = str(run.get("state") or "").upper()
        return ("IN_PROGRESS", "") if state in ("PENDING", "EXPECTED", "") else ("COMPLETED", state)
    if "status" not in run:
        raise Malformed(f"a run of {_name(run)!r} has no status")
    return str(run.get("status") or "").upper(), str(run.get("conclusion") or "").upper()


def _worst(statuses: list[tuple[str, str]]) -> tuple[str, str]:
    """Of runs that cannot be ordered: a failure first, then a skip, then SUCCESS."""
    for status in statuses:
        if status[1] not in ("SUCCESS", "SKIPPED"):
            return status
    for status in statuses:
        if status[1] == "SKIPPED":
            return status
    return statuses[0]


def _checked(rollup) -> list[dict]:
    """The rollup, refused (Malformed) when it is not a list of named objects."""
    if not isinstance(rollup, list):
        raise Malformed("statusCheckRollup is not a list")
    for r in rollup:
        if not isinstance(r, dict):
            raise Malformed("a statusCheckRollup entry is not an object")
        if not isinstance(_name(r), str) or not _name(r):
            raise Malformed("a statusCheckRollup entry has no name")
    return rollup


def _deciding(runs: list[dict]) -> tuple[str, str] | None:
    """(status, conclusion) of the run that decides among a name's runs: any still running, else the one started
    last (the worst of those that cannot be ordered); None when there is none."""
    if not runs:
        return None
    statuses = [_status(r) for r in runs]
    if any(s != "COMPLETED" for s, _ in statuses):
        return ("IN_PROGRESS", "")
    dated = [i for i, r in enumerate(runs) if isinstance(r.get("startedAt"), str) and r["startedAt"]]
    undated = [i for i in range(len(runs)) if i not in dated]
    latest = max((runs[i]["startedAt"] for i in dated), default=None)
    candidates = [i for i in dated if runs[i]["startedAt"] == latest] + undated
    return _worst([statuses[i] for i in candidates])


def required_runs(rollup) -> dict[str, tuple[str, str] | None]:
    """name -> (status, conclusion) of the required check's deciding run (None when it has no run). Raises
    Malformed when the rollup is not a list of named objects."""
    rollup = _checked(rollup)
    return {name: _deciding([r for r in rollup if _name(r) == name]) for name in REQUIRED}


def skip_counts(pr: dict, name: str) -> tuple[str, str]:
    """Whether required check `name`, SKIPPED on the head, counts as passing: ('', '') when it does, else (WAIT or
    STOP, why). Read from the job whose result the workflow's skip follows (SKIP_DECIDED_BY), never from a person's
    reading of a log: policy never; compile when build's docs-only job finished SUCCESS; check when the job `changes`
    of check (self-hosted) finished SUCCESS and the head is this repository's own (a fork's skips check by its own
    condition, whatever `changes` says)."""
    if name not in SKIP_DECIDED_BY:
        return "STOP", f"{name} was skipped, which never counts"
    job, workflow = SKIP_DECIDED_BY[name]
    rollup = _checked(pr.get("statusCheckRollup"))
    run = _deciding([r for r in rollup if _name(r) == job and r.get("workflowName") == workflow])
    if run is None:
        return "STOP", f"{name} was skipped and no run of {workflow}'s {job} job is on the head to say why"
    if run[0] != "COMPLETED":
        return "WAIT", f"{name} was skipped and {workflow}'s {job} job has not finished"
    if run[1] != "SUCCESS":
        return "STOP", f"{name} was skipped and {workflow}'s {job} job finished {run[1] or 'with no conclusion'}"
    if name == "check" and pr.get("isCrossRepository") is not False:
        return "STOP", "check was skipped on a fork's pull request: run tools/check.py on its branch by hand"
    return "", ""


def own_branch(pr: dict) -> tuple[bool, str]:
    """(the head is a claude/* branch of var-flotsam/dread-decomp itself, why not)."""
    name = pr.get("headRefName")
    owner = pr.get("headRepositoryOwner")
    repo = pr.get("headRepository")
    owner = owner.get("login") if isinstance(owner, dict) else None
    repo = repo.get("name") if isinstance(repo, dict) else None
    if not isinstance(name, str) or not name.startswith("claude/"):
        return False, f"the head branch {name!r} is not a claude/* branch"
    if pr.get("isCrossRepository") is not False or (owner, repo) != REPOSITORY:
        return False, f"the head is in {owner}/{repo}, not {'/'.join(REPOSITORY)} (a fork's branch)"
    return True, ""


def decide(pr: dict, allow_skip: bool = False) -> tuple[str, str, str]:
    """(verdict, head sha, reason) for one `gh pr view --json` object. `allow_skip` is accepted and changes nothing
    (a skip counts by skip_counts() alone since 2026-12-15)."""
    del allow_skip
    if not isinstance(pr, dict):
        return "STOP", "-", "gh's output is not a JSON object"
    sha = pr.get("headRefOid")
    if not isinstance(sha, str) or not SHA.match(sha):
        return "STOP", "-", f"headRefOid {sha!r} is not a 40-hex commit"
    state = str(pr.get("state") or "").upper()
    merge_state = str(pr.get("mergeStateStatus") or "").upper()
    if state != "OPEN":
        return "STOP", sha, f"the pull request is {state or 'of unknown state'}"
    if pr.get("isDraft") or merge_state == "DRAFT":
        return "STOP", sha, "the pull request is a draft"
    try:
        runs = required_runs(pr.get("statusCheckRollup"))
        waiting = []
        for name, r in runs.items():
            if r is None or r[0] != "COMPLETED" or r[1] == "SUCCESS":
                continue
            conclusion = r[1]
            if conclusion != "SKIPPED":
                return "STOP", sha, f"{name} finished {conclusion or 'with no conclusion'}"
            verdict, why = skip_counts(pr, name)
            if verdict == "STOP":
                return "STOP", sha, why
            if verdict:
                waiting.append(name)
    except Malformed as e:
        return "STOP", sha, f"malformed statusCheckRollup: {e}"
    if merge_state == "DIRTY":
        ok, why = own_branch(pr)
        if not ok:
            return "STOP", sha, f"DIRTY (conflicts with main by GitHub's line merge), and {why}: ask the owner"
        return "UPDATE", sha, ("DIRTY: GitHub's line merge conflicts with main; merge main into the branch here with "
                               "the table driver")
    pending = [n for n, r in runs.items() if r is not None and r[0] != "COMPLETED"] + waiting
    missing = [n for n, r in runs.items() if r is None]
    if missing and merge_state not in TRANSIENT:
        return "STOP", sha, f"no run of {', '.join(missing)} on the head, merge state {merge_state}"
    if merge_state == "BEHIND":
        ok, why = own_branch(pr)
        if not ok:
            return "STOP", sha, f"BEHIND, and {why}: ask the owner"
        return "UPDATE", sha, "BEHIND: the branch is behind main"
    if pending:
        return "WAIT", sha, f"not finished: {', '.join(pending)}"
    if missing:
        return "WAIT", sha, f"no run yet: {', '.join(missing)} (merge state {merge_state or 'not reported'})"
    if merge_state == "CLEAN":
        return "MERGE", sha, "policy, compile and check finished on the head and the merge state is CLEAN"
    if merge_state == "BLOCKED":
        return "STOP", sha, "BLOCKED with every required check finished: check review threads and the latest runs"
    if merge_state in ("UNKNOWN", ""):
        return "WAIT", sha, f"UNKNOWN: checks finished, merge state {merge_state or 'not reported'}"
    return "STOP", sha, f"checks finished but the merge state is {merge_state}, not CLEAN"


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--allow-skip", action="store_true",
                    help="accepted and ignored: a skip counts by the job that decides it (an older merge.sh passes it)")
    ap.add_argument("--fields", action="store_true", help="print the gh fields this reads and exit")
    args = ap.parse_args(argv)
    if args.fields:
        print(FIELDS)
        return 0
    raw = sys.stdin.buffer.read().decode("utf-8", "replace").lstrip(chr(0xFEFF))
    try:
        pr = json.loads(raw)
    except ValueError as e:
        print(f"STOP - gh's output is not JSON ({e})")
        return 0
    try:
        verdict, sha, reason = decide(pr, args.allow_skip)
    except Exception as e:  # a decision tool: anything unexpected is a stop, never a merge
        verdict, sha, reason = "STOP", "-", f"unexpected input ({type(e).__name__}: {e})"
    print(f"{verdict} {sha} {reason}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
