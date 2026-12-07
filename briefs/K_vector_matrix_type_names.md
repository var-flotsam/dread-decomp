# Brief K: `UnkVec3f` and `UnkMatrix44` take their real names

**Budget cap: $110.** Stop and report at the cap, whatever is unfinished. Deadline: 07:30 US Eastern (12:30 UTC) on 2026-12-08; stop then whatever the spend, with everything pushed.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge, no merging at all (the maintainer merges). Generated directories change only through their generators; you cannot run the reflection generators (they need the game files), so leave `src/reflection/`, `src/reflection_types/`, `src/clones/` and `include/reflected/` alone and list anything there that still names an old type.

You have no game files. You cannot run `tools/check.py` or `tools/trymatch.py`; the CI `check` job is the byte proof. Push early and read CI: a change that alters any function's bytes shows there as a `REGRESSION` or a lost match. Back that change out for the files concerned and list them; do not argue with it. One self-hosted runner serves every session, so a `check` run may queue; do not push more often than you need a result.

## Context

A function of `src/reflection/` counts as readable only when nothing it names is a placeholder. Two placeholder type names hold several hundred of them back, and they sit in several hundred hand-written files besides:

- `struct UnkVec3f` (`include/game/UnkXformNode.h`, used in about 470 files). The reflected type `base::math::CVector3D` (`include/base/math/CVector.h`, three `f32`) is the same thing.
- `struct UnkMatrix44` and `UnkCopyMatrix` (`include/base/UnkMatrix44.h`, about 330 files). No reflected or RTTI name is known for the matrix.

## Job

Part 1, the vector (its own pull request, `claude/vec3f-cvector3d`):

1. Read both definitions and every member function, operator and helper of `UnkVec3f`. If the two types differ in anything but the name (alignment, a constructor, a base, member names), say so in the PR and decide the smallest honest step: either `CVector3D` gains what `UnkVec3f` has, or `UnkVec3f` stays where the difference matters and those files are listed.
2. Replace `UnkVec3f` by `base::math::CVector3D` everywhere outside generated directories, forward declarations included, and remove the old definition. Member names follow `CVector3D`'s.
3. Where a file defines its own vector of three floats under another placeholder name and `struct_check.py` shows it is the same text, fold it in too; otherwise leave it.

Part 2, the matrix (a second pull request, `claude/matrix44-name`, after part 1 is green):

4. Search the tree for a source for the matrix's name: reflected type names in `src/reflection_types/` and `data/`, RTTI names in `data/`, strings. With a source, use it and name the source in the header comment. Without one, name it `base::math::Matrix44` (an inferred name, so no `C` prefix; say "the name is inferred" in the header comment), move it to `include/base/math/Matrix44.h`, and rename `UnkCopyMatrix` to `CopyMatrix` beside it.
5. Replace the old names everywhere outside generated directories.

For both parts:

6. `asm("...")` labels and `fn_<addr>` names stay as they are: only type names change. A function declared without an asm label gets a new mangled name when a parameter type is renamed; that is fine as long as every declaration and the definition change together.
7. Before each PR: `python -m unittest discover -s tools/tests -t .`, `python tools/policy_check.py`, `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python tools/fakematch.py --unset --strict`, `python tools/rename.py --check`, `python tools/documented_unknowns.py --check`. Merge `origin/main` (never rebase) before each PR and again when CI says the branch is behind.
8. If `check` fails only with stale rows of `data/equivalence.csv` (a verdict's digest changed with the type name), do not edit that file: back the rename out of the functions named, list them in the PR, and say the maintainer re-judges them.

## Deliver

Two pull requests, each under 10 KB of description, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`. Each description says: what was renamed and in how many files, what was backed out and why, what in generated directories still names the old type (the maintainer regenerates), and the state of `policy`, `compile` and `check` on the head.

## Report

The two PRs, the files backed out, and whether a source for the matrix's name was found.
