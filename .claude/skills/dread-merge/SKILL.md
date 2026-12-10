---
name: dread-merge
description: Use when the operator types /dread-merge <pr number> [allowskip] to merge one dread-decomp pull request the session coordinates.
disable-model-invocation: true
---

# Merging one pull request

The coordinator's merge procedure (CLAUDE.md, "Pushing and merging"; docs/maintaining.md, "Merging a pull
request" and "Bypass"). The ruleset's admin bypass merges a pull request that is behind `main`, or whose checks
have not passed, without saying so, so the merge is made only when GitHub itself says `CLEAN`, and only at the
head commit that was checked.

Arguments: `$ARGUMENTS` (the pull request's number, then optionally `allowskip`).

## Before running it

1. **Is it yours to merge?** The coordinator of a piece of work merges it; the owner merges major, sweeping
   revisions of `main`. When unsure whether a change is sweeping, ask, and do not run the script.
2. **Skips.** `gh pr checks <n>`. A skipped required check counts as passing on GitHub, but the merging session
   confirms the reason first (docs/maintaining.md, "Merging a pull request"):
   - `check` SKIPPED: open the `changes` job's log (`gh run view <run id> --log`, the run of the
     `check (self-hosted)` workflow on the head) and confirm it is the documented case: no input of the matching
     build changed, or a check with the same inputs already passed on this pull request or on `main` (after an
     `update-branch` of a stacked branch, find that earlier passing `check` run). Anything else (the job failed,
     the log says something else, you cannot read it): do not pass `allowskip`; run the check by hand
     (`check-local.yml`, workflow_dispatch on the branch) or ask.
   - `compile` SKIPPED: the docs-only case (only `docs/` and Markdown files changed). `allowskip` covers it, and
     `tools/merge_ready.py` also refuses it unless every changed path gh lists is documentation by the
     `docs-only` job's own rule, the list is complete and holds no rename.
   - `policy` SKIPPED never counts.
   Pass `allowskip` only after that confirmation, and say in your reply what you read.
3. **A changed base.** After changing a stacked pull request's base to `main`, wait for the new runs; the script
   reads only the current head's checks.

## Running it

From a checkout of the repository (any worktree on any branch; the script changes nothing locally), as a
background command, since it polls every minute for up to six hours:

```sh
bash .claude/skills/dread-merge/merge.sh <n> [allowskip]
```

What it does, decided by `tools/merge_ready.py` (tested in `tools/tests/test_merge_ready.py`):

| State | Action |
|---|---|
| policy, compile and check finished SUCCESS on the head (or a confirmed skip), `CLEAN` | `gh pr merge <n> --merge --match-head-commit <sha>`; prints `MERGED` |
| `BEHIND` | `gh pr update-branch <n>`, then waits for the new runs |
| a required check running, or the state `BLOCKED`/`UNKNOWN` while GitHub works it out | waits |
| `DIRTY`, a check FAILURE/CANCELLED/missing, a skip without `allowskip`, a draft, closed, any other state | stops: `NOT MERGED: <reason>` |

It never passes `--admin` and never pushes. If it stops, report the reason; fix nothing on someone else's
branch. If `gh pr merge` refuses because the head moved, run the script again: it checks the new head from the
start.

## After a merge

- If the pull request changed anything under `.claude/`, fast-forward the main checkout
  (`git -C <main checkout> pull --ff-only` on `main`): desktop worktree sessions load `.claude/` from there.
- After a round of merges comes the merging session's refresh, as docs/maintaining.md, "Merging a pull
  request", describes it (`tools/refresh.py`: the journal, the handoff, the status card and `data/tu_status.csv`;
  then the journal's findings index by hand).
- Report: the pull request, the merged head, the merge commit (`gh pr view <n> --json mergeCommit`), and any
  skip you accepted with what you read to accept it.
