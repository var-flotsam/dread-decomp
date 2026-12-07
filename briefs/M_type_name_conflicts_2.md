# Brief M: one definition per type name, second pass

**Budget cap: $90.** Stop and report at the cap, whatever is unfinished. Deadline: 07:30 US Eastern (12:30 UTC) on 2026-12-08; stop then whatever the spend, with everything pushed.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge, no merging at all (the maintainer merges). Generated directories change only through their generators; you cannot run the reflection generators (they need the game files).

You have no game files. You cannot run `tools/check.py` or `tools/trymatch.py`; the CI `check` job is the byte proof. Push early and read CI: a change that alters any function's bytes shows there as a `REGRESSION` or a lost match. Back that change out for the files concerned and list them; do not argue with it. One self-hosted runner serves every session, so a `check` run may queue.

## Context

`python tools/struct_check.py` (no `--base`) reports type names defined in more than one file. Today: 234 names in more than one file (397 definitions beyond the first); 117 have the same text everywhere and 117 have different texts, 61 of those with a function body in one. Earlier passes are PRs #628, #632, #635, #696 and #698; read two of those descriptions for the method (file-local copies renamed, a back-out for anything that makes `decl_check` or `struct_check` worse) before starting.

Another session (brief K) is renaming `UnkVec3f`, `UnkMatrix44` and `UnkCopyMatrix`, and another (brief N) works on `UnkRefHandle`, `UnkErasedVector` and `UnkGameLinkBase`. Do not touch those names or their headers.

## Job

1. The 117 names with the same text everywhere: move each to one header under `include/` (an existing header of its unit or class where there is one; a new one named for the type otherwise) and include it. This changes no bytes; do it first, in pull requests of at most about 40 names, so a conflict costs little.
2. The 117 with different texts, cheapest first:
   - a definition that is a prefix or a subset of another (fewer members described, the rest padding): keep the fuller one in a header, if every use compiles and CI's `check` stays green;
   - two unrelated types sharing a placeholder name: give the less used one its own placeholder name (`UnkStruct_<what distinguishes it>`), never a guessed real name;
   - a type one file completes with a function body: leave it and list it, unless the body is identical in every file that has one.
3. Never merge two layouts on a guess: a member's type or name moves into the shared definition only when a file already has it. Where two files disagree about a member (different types at the same offset), keep them apart and list the pair with the offset; that list is worth as much as the merges.
4. Before each PR: `python -m unittest discover -s tools/tests -t .`, `python tools/policy_check.py`, `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python tools/fakematch.py --unset --strict`, `python tools/rename.py --check`, `python tools/documented_unknowns.py --check`. Merge `origin/main` (never rebase) before each PR and whenever CI says the branch is behind.
5. If `check` fails only with stale rows of `data/equivalence.csv`, do not edit that file: back the change out of the functions named and list them.

## Deliver

Pull requests named `claude/type-conflicts-<n>`, each under 10 KB of description, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`. Each description gives the `struct_check.py` summary line before and after, what was backed out, and the disagreement list of step 3.

## Report

The PRs, the before and after counts, and the names left with the reason each is left.
