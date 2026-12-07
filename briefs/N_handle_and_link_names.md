# Brief N: the handle, erased-vector and game-link placeholders

**Budget cap: $60.** Stop and report at the cap, whatever is unfinished. Deadline: 07:30 US Eastern (12:30 UTC) on 2026-12-08; stop then whatever the spend, with everything pushed.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge, no merging at all (the maintainer merges). Generated directories change only through their generators; you cannot run the reflection generators (they need the game files), so list what in `src/reflection/` and `include/reflected/` still names an old type instead of editing it. `tools/` may change only where a generator spells one of these names in a string; change that one spelling and its test, and say so.

You have no game files. You cannot run `tools/check.py` or `tools/trymatch.py`; the CI `check` job is the byte proof. Push early and read CI: a change that alters any function's bytes shows there as a `REGRESSION` or a lost match. Back that change out for the files concerned and list them. One self-hosted runner serves every session, so a `check` run may queue.

## Context

A survey of the reflection sources found about 460 functions held out of the readable count by one clump of placeholder names: `UnkRefHandle` (`include/base/UnkRefHandle.h`, about 160 files), `UnkErasedVector` (`include/base/UnkErasedVector.h`, about 90 files), `UnkGameLinkBase` and the steering forms around `CGameLink` (`include/game/CGameLink.h`). The precedent for this kind of change is PR #1037 (`UnkNameHash` became `base::global::PrecomputedHash`): read its description.

Another session (brief K) is renaming `UnkVec3f` and `UnkMatrix44`, and another (brief M) is merging duplicate type definitions. Do not touch K's names; if M's work and yours meet in a file, merge `origin/main` and keep both.

## Job

1. For each of the three types, write down what the tree itself says it is: its members, who constructs and releases it, the comments at its definition, the reflected or RTTI names near it in `data/` and `src/reflection_types/` (for example the type names reflection registers for vectors and for `CGameLink<T>`).
2. A name with a source (reflection, RTTI, a string) replaces the placeholder everywhere outside generated directories, with the source named in the header comment. A name with no source but a role the tree states plainly gets an inferred name: no `C` prefix, "the name is inferred" in the header comment, and it claims no more than the evidence (a reference-counted handle is a handle, not a guess at Mercury's class). A type whose role the tree does not state keeps its placeholder; say what is missing.
3. Members follow the same rule, one at a time. A member nobody in the tree reads or writes keeps its `field_0x..` name.
4. `CGameLink.h` has two steering forms (a union around a member, or similar) that hold functions out of the count. Read why each is there (the comment, the PR that added it via `git log -S`). If a plain form compiles and CI's `check` stays green, use it; if bytes change, put it back and record what you tried. Do not add any new steering form.
5. Before each PR: `python -m unittest discover -s tools/tests -t .`, `python tools/policy_check.py`, `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python tools/fakematch.py --unset --strict`, `python tools/rename.py --check`, `python tools/documented_unknowns.py --check`. Merge `origin/main` (never rebase) before each PR and whenever CI says the branch is behind.
6. If `check` fails only with stale rows of `data/equivalence.csv`, do not edit that file: back the rename out of the functions named and list them.

## Deliver

One pull request per type (`claude/refhandle-name`, `claude/erased-vector-name`, `claude/gamelink-forms`), each under 10 KB of description, ending with `🤖 Generated with [Claude Code](https://claude.com/claude-code)`. Commits end with `Co-Authored-By: Claude Opus 5.5 <noreply@anthropic.com>`. Each description gives the evidence for every new name in a sentence, what kept its placeholder and why, and what the maintainer must regenerate.

## Report

The PRs, the names chosen with their sources, and what stayed a placeholder.
