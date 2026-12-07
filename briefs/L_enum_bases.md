# Brief L: hand-written enum declarations take their descriptors' types and values

**Budget cap: $50.** Stop and report at the cap, whatever is unfinished. Deadline: 07:30 US Eastern (12:30 UTC) on 2026-12-08; stop then whatever the spend, with everything pushed.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge, no merging at all (the maintainer merges). Generated directories change only through their generators; you cannot run the reflection generators (they need the game files).

You have no game files. You cannot run `tools/check.py` or `tools/trymatch.py`; the CI `check` job is the byte proof. Push early and read CI: a change that alters any function's bytes shows there as a `REGRESSION` or a lost match. Back that change out for the enum concerned and list it; do not argue with it. One self-hosted runner serves every session, so a `check` run may queue.

## Context

Since PR #1041 every named reflected enum has its registered names and values in `data/reflection_enum_values.csv`, and the generators declare each with the underlying type its descriptor states (`s32` for 208, `u32` for 30). Read that PR's description first. Hand-written code still disagrees in three ways:

- Eight enums stay opaque in generated code because a hand-written header that generated units reach declares them `: u32` while the descriptor says `int`. `gen_classes.hand_enum_bases()` finds them: `ELOSMode`, `ELOSCheckLevel`, `EInFrustumMode`, `EDamageType`, `EDamageStrength`, `EForcedDamageMode`, `base::serialization::EPersistence`, `gameeditor::EEditorModeDataFlow`.
- Other hand-written forward declarations that generated code does not reach say `u32` where the descriptor says `int` (for example `EFXType` and `ELinkType` in `include/game/UnkTU2526.h`).
- Hand-written sources compare or assign these enums as bare integers or through casts where an enumerator now exists.

## Job

1. List every hand-written `enum` / `enum class` declaration (in `include/` and `src/`, outside generated directories) of a name that `data/reflection_enum_values.csv` has, with its base, and the descriptor's base (`tools/gen_types.py` computes it; read how `enum_declaration` gets it). Put the table in the PR.
2. For each one whose base differs: change the hand-written declaration to the descriptor's base. A signed base can change a comparison's instruction, so do these a few enums per push and read `check`: where a function's bytes change, the hand-written use was written against the wrong type. Fix the use if the fix is plain (a cast that is no longer needed, an unsigned literal); otherwise back that enum out and list it with the function addresses CI named.
3. For the eight enums above, once their hand-written declarations agree, the generated code can declare them with values, but only the maintainer can regenerate. Do not hand-edit generated files and do not remove their rows from `data/class_member_types.csv`; list what is ready for the maintainer.
4. Where a hand-written declaration lists enumerators, compare names and values with the table and report any disagreement; fix a hand-written one only where the table is plainly right (same values, a placeholder name such as `Unk1` against a registered name).
5. Where a hand-written source compares or stores a reflected enum as a bare number and the enumerator is known, use the enumerator, if and only if the declaration with values is visible there without regenerating (the enum's generated header under `include/reflected/` exists, or the hand-written declaration lists the values). Keep this to files you already touch for steps 2 and 4.
6. Before each PR: `python -m unittest discover -s tools/tests -t .`, `python tools/policy_check.py`, `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python tools/fakematch.py --unset --strict`, `python tools/rename.py --check`. Merge `origin/main` (never rebase) before each PR.

## Deliver

One pull request (`claude/enum-bases-hand-written`), or two if the eight reached enums and the unreached ones separate cleanly. Under 10 KB of description, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`.

## Report

The table of step 1, what changed, what was backed out with the function addresses, and the list for the maintainer's regenerate.
