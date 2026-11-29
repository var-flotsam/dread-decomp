# Brief A2: retire the reflection compatibility headers

**Budget cap: $90.** Stop and report at the cap, whatever is unfinished.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never paste decompiler output, never `--no-verify`, never force-push, never `--admin`, no auto-merge. Generated directories change only through their generators.

You have no game files. You cannot run `tools/check.py` or `tools/trymatch.py`; the CI `check` job is the byte proof. Push early and read CI. A change that alters any function's bytes shows there as a `REGRESSION` or a lost match: back that change out for the files concerned, do not argue with it.

## Context

PR #688 gave the reflection base types real names: `ReflectedObject`, `ReflectedObjectDestructorFirst`, the virtual `refl_GetDynamicClass()`, `AttributeKey`, `Attributes`, `TypedValueRef`, and `PrimitiveType<T>::Get` / `PointerType<T>::Get` for the type getters. About 840 hand-written files still use the old spellings, so two headers keep those compiling:

- `include/base/reflection/UnkReflNames.h`: `UnkReflObject` and `UnkReflObjectB` as derived structs with non-virtual forwarding `vf_0x0()` / `vf_0x18()`, plus `using` aliases for the three attribute types.
- `include/base/reflection/UnkReflTypeOf.h`: twelve `fn_<addr>` getter declarations returning `const CType*` (the same functions `ReflectedAttributes.h` declares as `PrimitiveType<T>::Get()` returning `const CType&`, so each has two declarations), and `UnkReflTypeOf`, used in 17 files.

Because `UnkReflObject` is a distinct derived type, `ReflectedObject*` does not convert to it, and a function signature that names it mangles differently from one that names `ReflectedObject`. That is the main risk of this job: a function whose symbol name changes shows in CI as a relocation mismatch in its callers.

## Job

Write a script (kept under `tools/` only if it is reusable; otherwise leave it out of the PR) and do the sweep mechanically, not by hand:

1. **Hand-written files** (`src/`, `include/`, `drafts/`, excluding the generated directories listed in `.gitattributes`): replace `UnkReflObject` with `ReflectedObject`, `UnkReflObjectB` with `ReflectedObjectDestructorFirst`, the forwarding `vf_0x0()` / `vf_0x18()` calls on those types with the real virtuals, and the three aliased attribute names with the real ones. Only where the object really is one of those types: a file-local struct that merely has a method called `vf_0x0` is not part of this.
2. **Declarations of `fn_<addr>` functions whose signature names the old types.** Many of our functions are declared with an explicit symbol (`asm("...")`) or are `extern "C"`-like, so their symbol does not depend on parameter types; others are mangled. Change both the declaration and every definition and caller together, and let CI say whether any symbol moved. Where CI shows a relocation mismatch that comes only from the mangled name, the original's symbol is the truth: find which spelling the matched callers already resolve to and keep the declaration that produces it, saying so in a comment in the header.
3. **`UnkReflTypeOf` and the twelve getters:** move the 17 users to `ValueType<T>()` / `PrimitiveType<T>::Get()` as `ReflectedAttributes.h` spells them, and delete the second declarations. A getter returning a reference instead of a pointer changes the calling text (`&PrimitiveType<T>::Get()`), not the bytes.
4. **The two generators that still emit the old object name:** `tools/gen_statics.py` (around lines 213-293) and `tools/gen_clones.py` (around lines 771, 773, 2840) instantiate templates in `include/base/reflection/UnkReflStatics.h` and `UnkReflCast.h` (`refl_FindTyped`, `refl_CastTo`, `refl_CallAndCastArg`, `refl_SetDynamicValue`). Do this part **last and in its own PR**, and only after checking `gh pr list` for open PRs from branches named `claude/refl-pass-*`: a local worker is changing `gen_clones.py` and `gen_reflection.py` this week. If one is open, leave step 4 and report.
5. When nothing uses them, delete `UnkReflNames.h` and `UnkReflTypeOf.h`.

## Order and size

- Several PRs, each a coherent slice that CI can prove on its own: for example by top-level source directory (`src/base`, `src/game/<A-M>`, `src/game/<N-Z>`, `include`, `drafts`), then the type getters, then the generators, then the deletion. Branches `claude/refl-sweep-<n>`.
- The compatibility headers keep both spellings working, so slices can land in any order; only the deletion must be last.
- Before each PR: `python tools/decl_check.py --strict --base origin/main`, `python tools/struct_check.py --base origin/main`, `python tools/rename.py --check`, `python tools/fakematch.py --base origin/main` (no casts added to make a type fit), `python -m unittest discover -s tools/tests -t .`.
- The PR description is the journal entry: what was replaced, how many files, anything backed out and why, any header comment added for a symbol's spelling. Leave `docs/JOURNAL.md`, `docs/HANDOFF.md`, `data/tu_status.csv` alone.
- Merge each PR yourself with `gh pr merge <n> --merge` when `policy`, `compile` and `check` are green and `tools/lost_matches.py` in CI reports nothing lost. A PR over about 300 files: leave it open and say so; the maintainer merges those.

## Report

PRs with state; files swept and files left, with the reason for each group left; whether the two headers are gone; any declaration whose spelling had to stay for the symbol's sake.
