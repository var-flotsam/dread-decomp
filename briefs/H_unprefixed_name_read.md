# Brief H: read every inferred name without a class prefix

**Budget cap: $30.** Stop and report at the cap, whatever is unfinished. Deadline: 08:00 US Eastern (13:00 UTC) on 2026-11-30; stop then whatever the spend.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: never `--no-verify`, never force-push, never `--admin`, no auto-merge.

You need no game files: every name is judged from the repository's source.

## Context

About 1,840 inferred function names are on `main` (`data/names.csv`, `name_source` `inferred`). `tools/name_prefix_check.py` tests the ones of the form `<Class>_<Rest>`, and every such name without evidence has now been read by a blind judge (PRs #715, #718, #720; 286 names taken back in all). About 520 inferred names do **not** start with a known class, mostly from naming pool 3 (PRs #690, #705, #707), and have had only 15-name samples (14 or 15 of 15 right). That sample is too small to stand for 520 names.

## Job

1. List them: `python tools/name_prefix_check.py` output, rows not starting with a known class (or filter `data/names.csv` yourself).
2. Judge every one, in parallel subagents of about 40 names each if your setup allows, each judge given only address, name and file, and told: judge from the function's source, its callers, its unit (`python tools/tu_map.py --function <addr>`); do not open `data/names.csv`'s reason column, `build/` or the prefix tool's output; verdict **right** (the code shows what the name says), **vague** (plausible, but what it touches or does is guessed from a caller or a neighbour), **wrong** (contradicts the code); one line of reason.
3. Spot-check 10 verdicts yourself (5 right, 5 not) against the source.
4. Take back every vague or wrong name with `python tools/rename.py --revert <addr> --reason "audit 2026-11-30: <one line>"`. If `decl_check` then reports a reverted function's callers declaring it with other types than its definition, that is a real mismatch the name hid: keep that name, list it, do not add casts.
5. Before the PR: `python tools/rename.py --check`, `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python -m unittest discover -s tools/tests -t .`. CI's `check` proves no bytes moved.
6. One PR (`claude/audit-names-unprefixed`). The description: tallies (right / vague / wrong), the patterns, every reverted name as a compact list (address, old name, verdict, a few words). Under 50 KB. Merge it yourself with `gh pr merge <n> --merge` once `policy`, `compile` and `check` have all finished green on the current head.

## Report

Tallies, spot-check result, names reverted, names kept for the declaration reason, the PR and its state.
