# Brief I: blind read of the names that landed overnight

**Budget cap: $25.** Deadline: 07:50 US Eastern on 2026-12-01; push what is done by then, whatever the spend.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: never `--no-verify`, never force-push, never `--admin`, no auto-merge. You need no game files: every name is judged from the repository's source.

## Context

Cloud naming sessions landed about 100 inferred function names overnight: PRs #760, #763, #764, #766, #769, #770 and #773. Earlier audits found that unaudited batches carried 10 to 30% vague or wrong names, mostly a class prefix taken from a directory, a container's function named for the unit's class, or an identity guessed from one caller. `tools/name_prefix_check.py` (PR #714) classifies a `<Class>_<Rest>` name by the evidence that the function is that class's method: (a) virtual-table neighbours, (b) first parameter typed as the class, (c) registered under it in reflection, (d) none, with risk flags.

## Job

1. List every name those seven PRs added (diff `data/names.csv` across each merge commit; drop any already reverted).
2. Run `python tools/name_prefix_check.py --origin` and note each name's class (a to d) and flags.
3. Judge every name blind, in parallel subagents of about 25 names each if your setup allows. Each judge gets only address, name and file, and is told: judge from the function's source, its callers, its unit (`python tools/tu_map.py --function <addr>`) and the class's reflected fields; do not open `data/names.csv`'s reason column; verdict **right** (the code shows it), **vague** (plausible but guessed, or the class prefix is not shown by `this`, the vtable or reflection), **wrong** (contradicts the code); one line each.
4. Revert every vague or wrong name with `python tools/rename.py --revert <addr> --reason "audit 2026-12-01: <one line>"`. If `decl_check` then reports a caller declaring the function with other types than its definition, keep that name and list it; no casts.
5. Before the PR: `python tools/rename.py --check`, `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python -m unittest discover -s tools/tests -t .`.
6. One PR (`claude/audit-names-overnight`): tallies per PR and per prefix class, every reverted name as a compact list, the patterns. Under 20 KB, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`. Merge it yourself with `gh pr merge <n> --merge` once `policy`, `compile` and `check` have all finished green on the current head; if that will not happen before the deadline, leave it open and say so.

## Report

Tallies, reverted names, the PR and its state.
