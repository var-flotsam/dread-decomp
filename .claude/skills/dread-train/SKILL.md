---
name: dread-train
description: Use when the operator types /dread-train [tools|matching|all] [pr numbers] to land several ready dread-decomp pull requests together with one run of the checks.
disable-model-invocation: true
---

# Landing a train

Several ready pull requests landed through one short-lived branch, so the checks run once for all of them instead
of once per pull request per merge of `main` (docs/maintaining.md, "Landing several at once"; `tools/train.py`,
whose docstring has the rules). The merging session runs it; a session that only coordinates its own piece of work
merges that piece with /dread-merge as before.

Arguments: `$ARGUMENTS` (the lane, then optionally the pull requests to board; all open ones when none is named).

## Before building

1. **Is it yours to land?** A train merges other sessions' pull requests. Only the merging session builds one. It
   may board a sweeping revision of `main` and says so in the train's pull request (the owner's decision of
   2026-12-15 on the friction audit's 2.9), but leaves out what stays the owner's (/dread-merge, step 1): a pull
   request that touches `.claude/settings.json` or `tools/hooks/` before the owner reviewed it, and one that decides
   an L or S matter or a new relocation class (name the numbers to board, and ask).
2. **Nothing else is merging.** No other train is open and no merge.sh run is alive (it holds
   `dread-merge.lock` in the git common directory). While the train is open, merge nothing else into `main`.
3. **The table driver.** `python tools/table_merge.py --check`. Without it two members that add rows to one
   table conflict and the second stays behind.
4. **Read the plan.** `python tools/train.py plan` changes nothing: it lists what may board in each lane and what
   stays behind with its reason. One lane a train: `tools` (a pull request that changes a tool the check runs) or
   `matching` (everything else). Tool changes land together at the times the owner set; matching trains run
   between them.

## Building and landing

```sh
python tools/train.py build --lane <tools|matching> --open [N ...]
bash .claude/skills/dread-merge/merge.sh <the train's number>      # in the background: it polls, as for any merge
python tools/train.py status <the train's number>                  # after MERGED
```

`build` works in a scratch worktree (this session's checkout is not touched), pushes only the new
`claude/train-<date>-<k>` branch, and never forces anything. A member boards once its own policy passed: its
compile and check need not have run, since the train's run covers the whole tree (one check.py on the final tree;
a member whose compile or check finished failing stays behind). `merge.sh` merges the train's pull request only
when policy, compile and check finished on the train's head and GitHub says `CLEAN`; a skip there counts by the
same rule as for any pull request (/dread-merge, "Skips").

| What happens | What to do |
|---|---|
| a member stays behind with "it conflicts with the train so far" | nothing now: after the train lands, its own session merges `main` and it boards the next train |
| a member stays behind with "it conflicts with main by GitHub's line merge" | `python tools/merge_main.py update <n> --expect <sha>` (the command the reason prints) merges `main` into it with the table driver and pushes; a real conflict stops there and is its session's |
| the train's check fails | close the train's pull request, say which member the failure names, and build the next train without it (`build ... N ...` with the numbers to board). Never rewrite or force-push a train branch |
| `main` moved while the train waited | `merge.sh` merges `main` into the train once (here, with the table driver) and waits for the new run; find out what merged and why |
| `status` says a member is not merged | its branch was pushed after it boarded: what was pushed since is still open and lands later; or GitHub has not caught up, so look again in a minute; "closed, not merged": someone closed it, and its work is in `main` through the train: say so to its session |
| a member stays behind with "its head contains the head of #N" | board #N with it, or land #N first: landing it alone would land #N's work unreviewed |
| `build` refuses: the lock exists or another train is open | wait for that merge run or train; a stale lock (no live pid) is removed by hand |

## After the train lands

- The round's refresh, as after any merge (/dread-merge, "After a merge"). Until #1282 lands, its journal step
  gives each member an entry and the train none; after it, each member's description is its record. Either way the
  train's own pull request only lists them.
- `merge.sh` fast-forwards the main checkout when that is safe; if it printed why not, run the command it printed
  once the reason is gone (or `python tools/merge_main.py fast-forward`).
- Report: the train's number and merge commit, the members that landed, and each one left behind with its reason.
