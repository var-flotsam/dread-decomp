---
name: dread-merge
description: Use when the operator types /dread-merge <pr number> to merge one dread-decomp pull request the session coordinates.
disable-model-invocation: true
---

# Merging one pull request

The coordinator's merge procedure (CLAUDE.md, "Pushing and merging"; docs/maintaining.md, "Merging a pull
request" and "Bypass"). The ruleset's admin bypass merges a pull request that is behind `main`, or whose checks
have not passed, without saying so, so the merge is made only when GitHub itself says `CLEAN`, and only at the
head commit that was checked.

Arguments: `$ARGUMENTS` (the pull request's number; a trailing `allowskip` from an older habit is accepted and
changes nothing).

Several ready pull requests can land together with one run of the checks: /dread-train builds the train, and this
procedure then merges the train's own pull request like any other.

## Before running it

1. **Is it yours to merge?** The coordinator of a piece of work merges it, a sweeping revision of `main`
   included: say in the pull request that it is one and why it merges (the owner's decision of 2026-12-15 on the
   friction audit's 2.9; CLAUDE.md's older line, that the owner merges them, goes with #1283). Two kinds stay the
   owner's: a pull request that touches `.claude/settings.json` or `tools/hooks/` waits for the owner's review,
   and one that decides an L or S matter (what keeps game data, keys and listings out of git and releases; the
   owner's own hooks, permission mode and deny lists) or a new relocation class is the owner's call. When unsure,
   ask, and do not run the script.
2. **Skips** need no reading of logs (friction audit A04, 2026-12-15). `tools/merge_ready.py` counts one only where
   neither the repository variable nor the pull request's own copy of a workflow can have caused it (GitHub runs
   the pull request's copy; review of #1277):
   - `compile` SKIPPED counts when every path the pull request changes (GitHub's list, a rename's old path too) is
     documentation by `build`'s `docs-only` rule: under `docs/`, `CLAUDE.md`, or a `.md` under `port/`.
   - `check` SKIPPED counts when the job `check not needed` of `check (self-hosted)` succeeded on the head (it runs
     exactly when the check is skipped by its own rule; the variable `SELF_HOSTED_CHECK` unset leaves it skipped),
     the pull request is not a fork's, and it changes none of the files that decide that skip (`check-local.yml`,
     `tools/changed_paths.py` and what it loads). On a fork's pull request, run the check by hand
     (`check-local.yml`, workflow_dispatch on the branch) or ask.
   - `policy` SKIPPED never counts.
   The script fetches the changed files (GitHub's files API, once per head) only when a skip needs them. A pull
   request whose checks ran before `check not needed` existed stops on its skipped check: merging `main` into it
   (`python tools/merge_main.py update <n> --expect <sha>`, which the script does by itself while it is `BEHIND`)
   runs the workflows again.
3. **A changed base.** After changing a stacked pull request's base to `main`, wait for the new runs; the script
   reads only the current head's checks.

## Running it

From a checkout of var-flotsam/dread-decomp (any worktree on any branch; it refuses any other repository), as a
background command, since it polls every minute for up to six hours:

```sh
bash .claude/skills/dread-merge/merge.sh <n>
```

The decision is `tools/merge_ready.py` (tested in `tools/tests/test_merge_ready.py`), and the branch update and the
fast-forward are `tools/merge_main.py` (`tools/tests/test_merge_main.py`), as **origin/main** has them: the script
fetches `main` and runs those copies, never the checkout's, so a branch cannot change the rule that merges it; it
refuses while `origin/main` has no `merge_ready.py`. One run at a time per clone: a lock folder `dread-merge.lock`
in the git common directory (a stale one is reported with its pid; remove it by hand once no run is alive). Just
before `gh pr merge` it reads the state again and goes on only if it is still `CLEAN` at the same head.

| State | Action |
|---|---|
| policy, compile and check finished SUCCESS on the head (or a skip that counts), `CLEAN` | `gh pr merge <n> --merge --match-head-commit <sha>`; prints `MERGED`; then the main checkout fast-forwarded if safe |
| a required check failed, was cancelled or is missing (even when `BEHIND`), a skip that does not count (unless `BEHIND` or `DIRTY` on a `claude/*` branch of this repository: then the update below) | stops |
| `BEHIND` or `DIRTY`, on a `claude/*` branch of var-flotsam/dread-decomp | `merge_main.py update`: `main` merged into the branch in a scratch worktree with the table driver and pushed, then waits for the new runs; a conflict the driver cannot settle stops, naming the files |
| `BEHIND` or `DIRTY`, on a fork's branch or any other branch | stops: ask the owner |
| a required check running or not yet queued | waits |
| `UNKNOWN` with every check finished | waits, at most 10 minutes |
| `BLOCKED` with every check finished | stops: check review threads and the latest runs |
| a draft, closed, a head that is not a commit id, malformed output, any other state | stops: `NOT MERGED: <reason>` |

It never passes `--admin` and never force-pushes. Its one write besides the merge is the update: a merge commit of
`main` (subject `Merge branch 'main' into <branch>`, as GitHub writes it) pushed to the pull request's own
`claude/*` branch, only while the branch is still at the head it decided on; git runs the hooks for it. The update
needs this clone's `merge.table.driver` (`python tools/table_merge.py --check`); without it the keyed tables merge
by line and the update says so. If it stops, report the reason; fix nothing on someone else's branch. If the head
moved, run the script again: it checks the new head from the start.

## After a merge

- The script fast-forwards the main checkout to `origin/main` (desktop worktree sessions load `.claude/` from
  there) only when it is on `main`, no tracked file in it is changed and no `check.py` of its own holds the check
  lock; otherwise it prints why and the command (`git -C <main checkout> merge --ff-only origin/main`) for later.
  It never resets or checks out anything. `python tools/merge_main.py fast-forward` does the same by hand.
- After a round of merges comes the merging session's refresh (`tools/refresh.py`). Until #1282 lands, it runs as
  docs/maintaining.md, "Merging a pull request", describes it: `tools/journal_sync.py` first (the merged pull
  requests' descriptions into `docs/JOURNAL.md`), then the handoff, the status card and `data/tu_status.csv`, and
  the journal's findings index by hand after it. #1282 (the friction audit's package 15) takes the journal step out
  of `refresh.py` and freezes the journal: from then on a pull request's description is its only record, and the
  merging session refreshes the three figures inside a pull request it lands anyway, never in one of their own.
- Report: the pull request, the merged head and the merge commit (`gh pr view <n> --json mergeCommit`).
