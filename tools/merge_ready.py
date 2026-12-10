#!/usr/bin/env python3
"""Decide whether the coordinator may merge a pull request now, from `gh pr view --json` output on stdin.

The decision behind .claude/skills/dread-merge/merge.sh (CLAUDE.md, "Pushing and merging"; docs/maintaining.md,
"Merging a pull request"), kept apart so it can be tested without GitHub. It prints one line,
`<VERDICT> <head sha> <reason>`, and exits 0 (on malformed input too: the verdict is then STOP); VERDICT is one of

  MERGE   policy, compile and check finished SUCCESS on the head (or an allowed skip, below) and
          mergeStateStatus is CLEAN: merge with `gh pr merge N --merge --match-head-commit <sha>`
  UPDATE  the branch is behind main (BEHIND), no required check has failed, and the branch is a claude/* branch of
          var-flotsam/dread-decomp itself: `gh pr update-branch N` (a merge commit on that branch), then wait
  WAIT    a required check has not finished, or has not started while GitHub reports BLOCKED or UNKNOWN, or every
          check finished and GitHub has not computed the merge state (reason `UNKNOWN: ...`, which merge.sh waits
          on for a short time only)
  STOP    anything else: closed or merged, a draft, conflicts (DIRTY), a head that is not a 40-hex commit, a
          required check that failed, was cancelled or is missing, a skip that is not allowed, a branch behind main
          that is a fork's or not claude/* (ask the owner), BLOCKED once every check finished (review threads or a
          later run), malformed input, or any other state

Checked in this order: the pull request, the head, the input's shape, failed or disallowed required checks, a
missing one (unless GitHub is still queuing it), then BEHIND, then running checks, then the merge state.

The required checks are the ruleset's: policy, compile and check. When a name has several runs (a re-run, an
`edited` event), any of them still running means WAIT; otherwise the run started last decides, and when runs
cannot be ordered (equal or missing start times) any of those that is not SUCCESS decides.

Skips (docs/maintaining.md: "Two skips are normal and count as passing, but the merging session confirms the
reason before it merges"):
  - check SKIPPED counts only with --allow-skip, which the operator passes after reading the `changes` job's log
    and finding the documented reason (no checked input changed, or a check with the same inputs already passed).
  - compile SKIPPED counts only with --allow-skip and only when this tool can see that every changed path is
    documentation by the `docs-only` job's own rule (under docs/ or ending .md): the file list must be complete
    (as many files as changedFiles), hold no rename, whose old path gh does not list, and no path with a `..`
    segment, a backslash or a leading slash.
  - policy SKIPPED never counts.

Usage:
  python tools/merge_ready.py [--allow-skip] < pr.json   # pr.json: gh pr view N --json "$(python tools/merge_ready.py --fields)"
  python tools/merge_ready.py --fields                   # the gh fields it reads
"""

from __future__ import annotations

import argparse
import json
import re
import sys

REQUIRED = ("policy", "compile", "check")
REPOSITORY = ("var-flotsam", "dread-decomp")
FIELDS = ("state,isDraft,mergeStateStatus,headRefOid,headRefName,headRepository,headRepositoryOwner,"
          "isCrossRepository,statusCheckRollup,files,changedFiles")
DOCS_PATH = re.compile(r"^docs/|\.md$")   # build.yml, job docs-only: grep -Ev '^docs/|\.md$'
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


def required_runs(rollup) -> dict[str, tuple[str, str] | None]:
    """name -> (status, conclusion) of the required check's deciding run (None when it has no run). Raises
    Malformed when the rollup is not a list of named objects."""
    if not isinstance(rollup, list):
        raise Malformed("statusCheckRollup is not a list")
    for r in rollup:
        if not isinstance(r, dict):
            raise Malformed("a statusCheckRollup entry is not an object")
        if not isinstance(_name(r), str) or not _name(r):
            raise Malformed("a statusCheckRollup entry has no name")
    out: dict[str, tuple[str, str] | None] = {}
    for name in REQUIRED:
        runs = [r for r in rollup if _name(r) == name]
        if not runs:
            out[name] = None
            continue
        statuses = [_status(r) for r in runs]
        if any(s != "COMPLETED" for s, _ in statuses):
            out[name] = ("IN_PROGRESS", "")
            continue
        dated = [i for i, r in enumerate(runs) if isinstance(r.get("startedAt"), str) and r["startedAt"]]
        undated = [i for i in range(len(runs)) if i not in dated]
        latest = max((runs[i]["startedAt"] for i in dated), default=None)
        candidates = [i for i in dated if runs[i]["startedAt"] == latest] + undated
        out[name] = _worst([statuses[i] for i in candidates])
    return out


def docs_only(pr: dict) -> tuple[bool, str]:
    """(every changed path is documentation by the docs-only job's rule, why not)."""
    files = pr.get("files")
    if not isinstance(files, list) or not files:
        return False, "no file list (ask gh for the `files` and `changedFiles` fields)"
    if pr.get("changedFiles") != len(files):
        return False, f"gh listed {len(files)} of {pr.get('changedFiles')} changed files"
    for f in files:
        if not isinstance(f, dict) or not isinstance(f.get("path"), str):
            return False, "a file entry has no path"
        path = f["path"]
        if str(f.get("changeType") or "").upper() == "RENAMED":
            return False, f"{path} is a rename (its old path is not listed)"
        if "\\" in path or path.startswith("/") or ".." in path.split("/"):
            return False, f"{path!r} is not a plain repository path"
        if not DOCS_PATH.search(path):
            return False, f"{path} is not documentation"
    return True, ""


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
    """(verdict, head sha, reason) for one `gh pr view --json` object."""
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
    if merge_state == "DIRTY":
        return "STOP", sha, "DIRTY: it conflicts with main; resolve that on the branch first"
    try:
        runs = required_runs(pr.get("statusCheckRollup"))
    except Malformed as e:
        return "STOP", sha, f"malformed statusCheckRollup: {e}"
    for name, r in runs.items():
        if r is None or r[0] != "COMPLETED" or r[1] == "SUCCESS":
            continue
        conclusion = r[1]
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
    pending = [n for n, r in runs.items() if r is not None and r[0] != "COMPLETED"]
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
                    help="count a SKIPPED check (and a docs-only SKIPPED compile) whose reason the operator confirmed")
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
