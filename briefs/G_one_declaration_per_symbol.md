# Brief G: one declaration per shared function

**Budget cap: $50.** Stop and report at the cap, whatever is unfinished. Deadline: 08:00 US Eastern (13:00 UTC) on 2026-11-30; stop then whatever the spend.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge.

You have no game files. You cannot run `tools/check.py`; the CI `check` job is the byte proof. Push early and read CI. A change that alters any function's bytes shows there as a `REGRESSION`, a `RELOC` mismatch or a lost match: back it out for those files.

## Context

The rule is one declaration per shared symbol, in a header under `include/`, with the types its definition has. `python tools/decl_check.py` reports symbols declared in more than one file: about 266, with 578 extra copies. These are usually a callee declared locally in each caller's `.cpp`. Two things make them costly: a local copy can carry other parameter types than the definition, which hides a real disagreement (PRs #708 and #723 hit this), and every copy is one more place a rename must reach.

`tools/hub_migrate.py` does this mechanically (read `CONTRIBUTING.md`, "Migrating a hub", and `.claude/skills/dread-hubs/`); `tools/tu_map.py --function <addr>` gives the unit, and so the header, a function belongs to.

## Job

1. Take the symbols with the most copies first. For each: put one declaration in the header of the unit that defines it, with the definition's types; remove the local copies; include the header where needed.
2. Where copies disagree with each other or with the definition: the definition's types win if every caller still compiles and matches; if a caller only matches with its own types, the definition's types are probably wrong, and the callers' and the definition's evidence decide. Never add a cast at a call site to make it fit. A disagreement you cannot settle without the binary: leave those copies, list them.
3. Do not touch `include/base/reflection/`, `include/base/global/CStrId.h`, `CFilePathStrId.h`, `include/reflected/` or generated directories (local workers this week). Merge `origin/main` before each PR.

## Rules

- PRs of a few dozen symbols each (`claude/decls-g<n>`). Before each: `python tools/decl_check.py --strict --base origin/main` (it must show fewer copies and nothing new), `python tools/struct_check.py --base origin/main`, `python tools/rename.py --check`, `python tools/fakematch.py --base origin/main`, `python -m unittest discover -s tools/tests -t .`.
- The description is the journal entry: copies before and after, declarations whose types changed and why, what was left. Under 20 KB. Leave `docs/JOURNAL.md`, `docs/HANDOFF.md`, `data/tu_status.csv` alone.
- Merge each PR yourself with `gh pr merge <n> --merge` once `policy`, `compile` and `check` have all finished green on the current head.

## Report

PRs with state; copies before and after; disagreements left, with the symbols.
