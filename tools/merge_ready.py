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
          conflict merges row by row there; a conflict it cannot settle stops there), then wait. A skip that does
          not count is no reason to stop here: the update runs every workflow again, main's rules included
  FILES   the verdict would be MERGE, and a skip counts only by the pull request's changed files (below), which the
          input does not hold: ask again with --files (merge.sh fetches GitHub's list once per head)
  WAIT    a required check has not finished, or has not started while GitHub reports BLOCKED or UNKNOWN, or every
          check finished and GitHub has not computed the merge state (reason `UNKNOWN: ...`, which merge.sh waits
          on for a short time only)
  STOP    anything else: closed or merged, a draft, a head that is not a 40-hex commit, a required check that
          failed, was cancelled or is missing, a skip that does not count, a branch behind or in conflict with main
          that is a fork's or not claude/* (ask the owner), BLOCKED once every check finished (review threads or a
          later run), malformed input, or any other state

Checked in this order: the pull request, the head, the input's shape, failed required checks, DIRTY, skips that do
not count (unless BEHIND on our own branch), a missing check (unless GitHub is still queuing it), then BEHIND, then
running checks, then the merge state, and last the changed files a skip needs.

The required checks are the ruleset's: policy, compile and check. When a name has several runs (a re-run), any of
them still running means WAIT; otherwise the run started last decides, and when runs cannot be ordered (equal or
missing start times) any of those that is not SUCCESS decides. The job that witnesses a skip is read the same way.

Skips (friction audit A04, 2026-12-15: the operator's read of a log added nothing, since the skip is the workflow's
own deterministic rule). On a pull request GitHub runs the pull request's own copy of each workflow, and the check
job is also skipped while the repository variable SELF_HOSTED_CHECK is unset, so a skip counts only where neither
can have caused it (review of #1277):
  - compile SKIPPED counts when every path the pull request changes (GitHub's list, a rename's old path too) is
    documentation by build.yml's `docs-only` rule (DOCS below). A pull request that changes the workflow, or
    tools/changed_paths.py that the rule runs, is not documentation, so its skip never counts.
  - check SKIPPED counts when the job `check not needed` of the workflow "check (self-hosted)" finished SUCCESS on
    the head (it runs exactly when the check is skipped by its own rule: the variable set, the code this
    repository's own, and no input of the matching build changed or a check with the same inputs already passed;
    the variable unset or a fork's pull request leaves it skipped), the head is not a fork's (isCrossRepository
    false), and the pull request changes none of CHECK_RULES, the files that decide that skip (each an input of the
    check, so a pull request that changes one runs it).
  - policy SKIPPED never counts.
Anything else about a skip (the witness missing, failed, of another workflow; an incomplete file list) is a STOP;
the witness still running is a WAIT. tools/tests/test_workflow_triggers.py keeps DOCS, the witness and CHECK_RULES
the same as the workflows. --allow-skip is accepted and changes nothing (merge.sh of an older checkout passes it).

Usage:
  python tools/merge_ready.py [--files LIST] < pr.json   # pr.json: gh pr view N --json "$(python tools/merge_ready.py --fields)"
  python tools/merge_ready.py --fields                   # the gh fields it reads
LIST: the pull request's changed files, one JSON array `[path, old path or null]` a line, as
  gh api --paginate repos/var-flotsam/dread-decomp/pulls/N/files -q '.[] | [.filename, .previous_filename] | tojson'
writes them (the API stops at 3000 files; a list that is not whole, by the count changedFiles, decides no skip).
"""

from __future__ import annotations

import argparse
import json
import re
import sys

REQUIRED = ("policy", "compile", "check")
REPOSITORY = ("var-flotsam", "dread-decomp")
FIELDS = ("state,isDraft,mergeStateStatus,headRefOid,headRefName,headRepository,headRepositoryOwner,"
          "isCrossRepository,statusCheckRollup,changedFiles")
# Documentation by build.yml's `docs-only` job (its `match --invert` pattern): a pull request that changes only these
# paths skips compile.
DOCS = re.compile(r"^docs/|^CLAUDE\.md$|^port/.*\.md$")
# The job (name, workflow name) that runs exactly when check-local.yml skips the check by its own rule.
CHECK_WITNESS = ("check not needed", "check (self-hosted)")
# The files that decide whether the check is skipped: the workflow, and tools/changed_paths.py with the modules it
# loads. Each is in DECOMP_PATHS, so a pull request that changes one runs the check.
CHECK_RULES = frozenset({".github/workflows/check-local.yml", "tools/changed_paths.py", "tools/equiv_audit.py"})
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


def listed_paths(pr: dict, files: str) -> tuple[list[str] | None, str]:
    """Every path in the changed-file list `files` (one JSON array a line, [path, old path or null], as merge.sh
    writes it from GitHub's files API), a rename's old path too: (paths, '') when the list is whole, that is holds
    as many entries as GitHub's changedFiles, else (None, why)."""
    paths, entries = [], 0
    for n, line in enumerate(files.splitlines(), 1):
        if not line.strip():
            continue
        try:
            item = json.loads(line)
        except ValueError:
            return None, f"line {n} of the changed-file list is not JSON"
        if (not isinstance(item, list) or not 1 <= len(item) <= 2 or not isinstance(item[0], str) or not item[0]
                or (len(item) == 2 and item[1] is not None and (not isinstance(item[1], str) or not item[1]))):
            return None, f"line {n} of the changed-file list is not [path, old path or null]"
        entries += 1
        paths += [p for p in item if p]
    total = pr.get("changedFiles")
    if not isinstance(total, int) or isinstance(total, bool) or total != entries or not entries:
        return None, (f"the changed-file list holds {entries} files where GitHub counts {total!r} (the files API "
                      "stops at 3000; or the head moved): run again, or read the skip and merge by hand")
    return paths, ""


def documentation(path: str) -> bool:
    """`path` is documentation by build.yml's docs-only rule (no control character: the rule's `$` would let one
    through)."""
    return bool(DOCS.search(path)) and not any(ord(c) < 32 for c in path)


def skip_counts(pr: dict, name: str, files: str | None = None) -> tuple[str, str]:
    """Whether required check `name`, SKIPPED on the head, counts as passing: ('', '') when it does, else (WAIT,
    STOP or FILES, why). Never from a person's reading of a log, and never from a job whose success the variable or
    the pull request's own workflow could cause (the module docstring, "Skips"): policy never; compile when every
    path in the changed-file list `files` is documentation; check when check (self-hosted)'s witness job finished
    SUCCESS, the head is this repository's own and `files` holds none of CHECK_RULES. FILES: the answer needs
    `files`, which is None."""
    if name not in ("compile", "check"):
        return "STOP", f"{name} was skipped, which never counts"
    if name == "check":
        if pr.get("isCrossRepository") is not False:
            return "STOP", "check was skipped on a fork's pull request: run tools/check.py on its branch by hand"
        job, workflow = CHECK_WITNESS
        rollup = _checked(pr.get("statusCheckRollup"))
        run = _deciding([r for r in rollup if _name(r) == job and r.get("workflowName") == workflow])
        if run is None:
            return "STOP", (f"check was skipped and no run of {workflow}'s `{job}` job is on the head (the variable "
                            "SELF_HOSTED_CHECK unset, or a run from before that job: merging main into the branch "
                            "runs main's workflows again)")
        if run[0] != "COMPLETED":
            return "WAIT", f"check was skipped and {workflow}'s `{job}` job has not finished"
        if run[1] != "SUCCESS":
            return "STOP", f"check was skipped and {workflow}'s `{job}` job finished {run[1] or 'with no conclusion'}"
    if files is None:
        return "FILES", f"{name} was skipped: the pull request's changed files decide whether that counts"
    paths, why = listed_paths(pr, files)
    if paths is None:
        return "STOP", f"{name} was skipped and {why}"
    if name == "compile":
        other = next((p for p in paths if not documentation(p)), None)
        if other is not None:
            return "STOP", (f"compile was skipped but {other!r} is not documentation by build.yml's docs-only rule: "
                            "find out why it was skipped")
        return "", ""
    rule = next((p for p in paths if p in CHECK_RULES), None)
    if rule is not None:
        return "STOP", (f"check was skipped on a pull request that changes {rule}, which decides that skip (and is an "
                        "input of the check, so the check should have run): find out why, and run it")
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


def decide(pr: dict, allow_skip: bool = False, files: str | None = None) -> tuple[str, str, str]:
    """(verdict, head sha, reason) for one `gh pr view --json` object; `files`, the changed-file list (main()'s
    --files), or None. `allow_skip` is accepted and changes nothing (a skip counts by skip_counts() alone since
    2026-12-15)."""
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
        waiting, uncounted, unlisted = [], "", ""
        for name, r in runs.items():
            if r is None or r[0] != "COMPLETED" or r[1] == "SUCCESS":
                continue
            conclusion = r[1]
            if conclusion != "SKIPPED":
                return "STOP", sha, f"{name} finished {conclusion or 'with no conclusion'}"
            verdict, why = skip_counts(pr, name, files)
            if verdict == "STOP":
                uncounted = uncounted or why
            elif verdict == "FILES":
                unlisted = unlisted or why
            elif verdict:
                waiting.append(name)
    except Malformed as e:
        return "STOP", sha, f"malformed statusCheckRollup: {e}"
    if merge_state == "DIRTY":
        ok, why = own_branch(pr)
        if not ok:
            return "STOP", sha, f"DIRTY (conflicts with main by GitHub's line merge), and {why}: ask the owner"
        return "UPDATE", sha, ("DIRTY: GitHub's line merge conflicts with main; merge main into the branch here with "
                               "the table driver")
    if uncounted and not (merge_state == "BEHIND" and own_branch(pr)[0]):
        return "STOP", sha, uncounted
    pending = [n for n, r in runs.items() if r is not None and r[0] != "COMPLETED"] + waiting
    missing = [n for n, r in runs.items() if r is None]
    if missing and merge_state not in TRANSIENT:
        return "STOP", sha, f"no run of {', '.join(missing)} on the head, merge state {merge_state}"
    if merge_state == "BEHIND":
        ok, why = own_branch(pr)
        if not ok:
            return "STOP", sha, f"BEHIND, and {why}: ask the owner"
        return "UPDATE", sha, "BEHIND: the branch is behind main" + (
            f" (and {uncounted}; the update runs the workflows again)" if uncounted else "")
    if pending:
        return "WAIT", sha, f"not finished: {', '.join(pending)}"
    if missing:
        return "WAIT", sha, f"no run yet: {', '.join(missing)} (merge state {merge_state or 'not reported'})"
    if merge_state == "CLEAN":
        if unlisted:
            return "FILES", sha, unlisted
        return "MERGE", sha, "policy, compile and check finished on the head and the merge state is CLEAN"
    if merge_state == "BLOCKED":
        return "STOP", sha, "BLOCKED with every required check finished: check review threads and the latest runs"
    if merge_state in ("UNKNOWN", ""):
        return "WAIT", sha, f"UNKNOWN: checks finished, merge state {merge_state or 'not reported'}"
    return "STOP", sha, f"checks finished but the merge state is {merge_state}, not CLEAN"


def main(argv: list[str] | None = None) -> int:
    ap = argparse.ArgumentParser(description=__doc__.split("\n\n")[0])
    ap.add_argument("--allow-skip", action="store_true",
                    help="accepted and ignored: a skip counts by this tool's rule alone (an older merge.sh passes it)")
    ap.add_argument("--files", metavar="LIST",
                    help="the pull request's changed files, one JSON array [path, old path or null] a line (the "
                         "docstring has the gh command); a skip counts only by them")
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
    files = None
    if args.files is not None:
        try:
            with open(args.files, "rb") as fh:
                files = fh.read().decode("utf-8", "replace")
        except OSError as e:
            print(f"STOP - the changed-file list cannot be read ({e})")
            return 0
    try:
        verdict, sha, reason = decide(pr, args.allow_skip, files)
    except Exception as e:  # a decision tool: anything unexpected is a stop, never a merge
        verdict, sha, reason = "STOP", "-", f"unexpected input ({type(e).__name__}: {e})"
    print(f"{verdict} {sha} {reason}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
