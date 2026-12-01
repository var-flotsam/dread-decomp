# Brief F: one definition per type name

**Budget cap: $60.** Stop and report at the cap, whatever is unfinished. Deadline: 08:00 US Eastern (13:00 UTC) on 2026-11-30; stop then whatever the spend.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge. Generated directories change only through their generators.

You have no game files. You cannot run `tools/check.py` or `tools/trymatch.py`; the CI `check` job is the byte proof. Push early and read CI. A change that alters any function's bytes shows there as a `REGRESSION` or a lost match: back that change out for the files concerned, do not argue with it.

## Context

`python tools/struct_check.py` (no `--base`) reports type names defined in more than one file. Today: 301 names, 628 definitions beyond the first; 153 have the same text everywhere, 148 have different texts (81 of those with a function body in one). Earlier batches (PRs #696, #698 and the "type batch" PRs before them) brought the different-text count from 336 to 148 with a rename script and a back-out script; read two of those PR descriptions for the method.

## Job, in this order

1. **The 153 same-text duplicates.** Each is one type written out several times. Put one definition in a header under `include/` (one per symbol; a unit header stays declarations only, so a layout gets a header of its own, as `include/game/UnkBoxVector_b0236.h` did) and include it everywhere. Mechanical and safe; do these in large PRs.
2. **The 148 different-text names.** For each group decide:
   - the same type with one copy missing members another has: merge into the fuller layout, if the sizes and every shared offset agree;
   - different types that share a placeholder name: rename the file-local ones apart with the per-file suffix convention (for example `UnkRegObj_l6f8944`).
   Largest groups first. Never add a cast, union or offset to make two layouts agree.
3. Stop and report anything that needs the binary to decide (two layouts whose shared offsets disagree and no matched code shows which is right).

## Rules

- PRs of one coherent group each (`claude/types-f<n>`). Stay out of `include/base/reflection/`, `include/base/global/CStrId.h`, `CFilePathStrId.h`, `include/reflected/` and `data/class_members.csv` (local workers are there this week); `git fetch` and merge `origin/main` before each PR, since main moves every few minutes.
- Before each PR: `python tools/struct_check.py --base origin/main`, `python tools/decl_check.py --strict --base origin/main`, `python tools/rename.py --check`, `python tools/fakematch.py --base origin/main`, `python -m unittest discover -s tools/tests -t .`.
- The description is the journal entry: the `struct_check` counts before and after, what was merged, what was renamed apart, what was backed out and why. Under 20 KB. Leave `docs/JOURNAL.md`, `docs/HANDOFF.md`, `data/tu_status.csv` alone.
- Merge each PR yourself with `gh pr merge <n> --merge` once `policy`, `compile` and `check` have all finished green on the current head and `lost_matches` in CI reports nothing lost.

## Report

PRs with state; `struct_check` counts before and after; groups left and why.
