# Brief P: placeholder vector and matrix types fold into the named ones

**Budget cap: $90, or what is left of the credit if that is less.** Stop and report at the cap, whatever is unfinished. Deadline: 07:30 US Eastern (12:30 UTC) on 2026-12-08; stop then whatever the spend, with everything pushed.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge, no merging at all (the maintainer merges). Generated directories change only through their generators; you cannot run them (they need the game files), so leave `src/reflection/`, `src/reflection_types/`, `src/reflection_statics/`, `src/clones/`, `src/tables/`, `src/lifted/` and `include/reflected/` alone and list anything there that still names a type you removed.

You have no game files. You cannot run `tools/check.py` or `tools/trymatch.py`; the CI `check` job is the byte proof. Push early and read CI: a change that alters any function's bytes shows there as a `REGRESSION` or a lost match. Back that change out for the files concerned and list them; do not argue with it. One self-hosted runner serves every session, so a `check` run may queue; do not push more often than you need a result.

## Context

The tree now has named types for the common vectors and the matrix:

| Type | Header | What it is |
|---|---|---|
| `base::math::CVector2D`, `base::math::CVector3D` | `include/base/math/CVector.h` | reflected names; plain aggregates, trivially copied |
| `base::math::CVector4D` | `include/base/math/CVector4D.h` | read the header |
| `base::math::Vector3` | `include/base/math/Vector3.h` | inferred name; three floats with a user-provided word-by-word copy, so it is returned through x8 |
| `base::math::Matrix44`, `CopyMatrix` | `include/base/math/Matrix44.h` | inferred name; `f32 m[16]` |

Beside them stand several dozen placeholder types that are two, three, four or sixteen floats under an `Unk` name, each written for one file or one unit: for example `UnkVec3`, `UnkVec2`, `UnkVec4`, `UnkVector3`, `UnkMat4f`, `UnkVec3_b42`, `UnkCamVec3_b0101`, `UnkMatrix44_7100078c9c`, `UnkMatrix4_b0233` under `include/`, and `UnkVec3_197`, `UnkMatrix44_197`, `UnkVec2_208`, `UnkMatrix44_7100004f50`, `UnkVec3fR` in sources under `src/`. Each is a placeholder name in every function that uses it.

The lesson of the last attempt (pull request #1055, closed; its reasons are in the opening comment of `Vector3.h`): **two types of the same floats are not the same type when their copy operations differ.** A trivially copied struct is returned in registers and copied as a block; one with a user-provided copy constructor is returned through x8 and copied the way that constructor says. So a placeholder folds only into a named type whose special members say the same thing, and CI decides every case.

## Job

1. List the candidates: every `struct`, `class` or `union` outside generated directories whose name begins `Unk` and whose whole content is 2, 3, 4 or 16 `f32` (as scalars, an array or a 4x4 array), with or without constructors. Leave out anything with other members, a base, a vtable or non-float fields, and containers that merely have `Vec` or `Vector` in their name (`UnkIdVec`, `UnkRntVector`, `UnkPolyVector` and the like are growable arrays, not math types). Put the list, with each one's file count and special members, in the first pull request's description.
2. Sort each candidate by what it can honestly become:
   - **Same text as a named type** (same members in the same order, no special members where the named type has none, or the same user-provided copy): replace it by the named type everywhere and delete its definition. Member names follow the named type's (`x`, `y`, `z`; `m[i]`), so a `field_0x4` becomes `y` and a `m[r][c]` becomes `m[4 * r + c]` in the uses.
   - **Same floats, different special members** (a member-by-member copy constructor, an `always_inline` one, a constructor from components that the named type lacks): try the named type whose copy semantics are nearest, once, and let CI judge. If any function changes, back the whole candidate out and record it in the description as "differs: <which special member>". Do not add constructors to `CVector2D`, `CVector3D` or `Matrix44` (aggregates must stay aggregates: a constructor changes how every other user initializes and returns them); `Vector3` already has its constructors and gains none.
   - **No named type fits** (for example a two-float vector with a user-provided copy, if several candidates share that text): leave them, and say in the description how many share one text, so the maintainer can decide on a name. Do not invent a name.
3. Work in three pull requests, in this order, each after the previous one's `check` is green: three-float vectors (`claude/fold-vec3`), matrices (`claude/fold-matrix44`), two- and four-float vectors (`claude/fold-vec2-vec4`). Within a pull request, push candidates in groups of about ten, so that a `REGRESSION` points at few of them.
4. `asm("...")` labels and `fn_<addr>` names stay as they are: only type names and member spellings change. A function declared without an asm label gets a new mangled name when a parameter type is renamed; that is fine as long as every declaration and the definition change together (`python tools/decl_check.py --strict --base origin/main` shows a miss).
5. A header that held only a folded type is deleted and its includes point at the named type's header. `tools/batch/tips.md` and comments that name a removed type are reworded.
6. Before each pull request: `python -m unittest discover -s tools/tests -t .`, `python tools/policy_check.py`, `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python tools/fakematch.py --unset --strict`, `python tools/rename.py --check`, `python tools/documented_unknowns.py --check`. Merge `origin/main` (never rebase) before each pull request and again when CI says the branch is behind.
7. If `check` fails only with stale rows of `data/equivalence.csv` (a verdict's digest changed with a type name), do not edit that file: back the change out of the functions named, list them, and say the maintainer re-judges them.
8. Never make a function match by a new barrier, cast, union or attribute. A fold that needs one is backed out.

## Deliver

Up to three pull requests, each under 10 KB of description, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`. Each description says: which types were folded into which named type and in how many files, which were backed out and the special member that differs, which were left because no named type fits (grouped by identical text), what in generated directories still names a removed type, and the state of `policy`, `compile` and `check` on the head.

## Report

The pull requests, the count of placeholder types removed, the groups left without a named type, and the spend.
