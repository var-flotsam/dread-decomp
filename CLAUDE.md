# dread-decomp

A full, human-readable decompilation of Metroid Dread (Nintendo Switch) and a true source port, modelled on
PrimeDecomp and zeldaret/botw. This file is the rules, briefly. Why each rule exists, with the owner's words and
dates, is in `docs/reference.md`, "Decisions made"; read it when a rule seems to conflict with the work.

Read next: `docs/HANDOFF.md` (current state and next steps; one screen; only the merging session edits it),
`docs/PORT_PLAN.md` (the route to a running PC build), `docs/reference.md` (repository map, rebuilding,
toolchain, decisions, gotchas), `docs/JOURNAL.md` (history and the index of matching findings; search it, don't
read it whole). Forks: `CONTRIBUTING.md`. The maintainer: `docs/maintaining.md`. Outside projects:
`docs/references.md`; add any newly used or referenced project there.

## Purpose and completion

- **Goal.** Anyone builds a native port from their own files (keys, ROM, filesystem); the project hosts none of
  them. A full source port with no translation layer in the product: the semantic lifts the port runs today are
  scaffolding, reported in `docs/HANDOFF.md` as "lifted code still in the port", and must shrink to zero.
- **The port is on hold until 95% of the code matches** (owner, 2026-11-17; since 2026-11-19: matched, verified
  equivalent and functional together at 95%, with matched and verified equivalent alone at 85% or more). No port work (`port/`, the
  lifter, boot runs, graphics, Windows) and no work chosen because the port needs it. What stays: the port
  sweep in the `compile` job, so every source keeps compiling for a second compiler and target, and the
  oracle as the test of drafts.
- **The metric is readable, matching code, whoever or whatever wrote it** (owner, 2026-11-17). A function
  counts when its bytes are proven (tiers below) and its text reads as source; a tool's output counts on the
  same two tests, so a generator is finished by making its output readable, not by retyping it. Readable:
  no `fn_<addr>` or `Unk` name, no offset cast, typed members, no steering form. Two figures: *strict* (no
  placeholder anywhere) and *loose* (the function's own name, class and members are real; placeholder callees
  allowed). A generated family also needs a sampled read: samples of 20 random functions, each with a seed tools/family_read.py draw derives from committed state and records once; a family passes a generator release (the generator and its data) when no counted read of that release failed and the one-sided 95% upper bound on its failure rate, pooled over the release's reads, is at most 10% (two clean reads of 20); after a failed read no re-read counts until the generator or its data changes, or a file the failed row names as its cause changes, and then counts only if the failed functions now pass (owner, 2026-12-12; the re-judge is the coordinator's application); a generator's output may be read as sub-families defined by a mechanical rule
  (`tools/refl_families.py`), each pass or fail on its own. A *documented unknown* (owner, 2026-12-05), a
  member listed in `data/documented_unknowns.csv` (kind `name`) for its class, is not a placeholder in either figure or in
  the read, and is reported as its own figure (Names, below). `tools/progress.py --quality` is the floor today;
  `--origin` reports who wrote what and is no longer the metric. The headline figure (owner, 2026-11-23) is matching and clean in form: no steering
  form, hand-written or from a generated family that passed its read; the named share is reported beside it.
- **Proof tiers.** 1, *matching*: a byte match, tried first for every function. 2, *verified equivalent*: the
  difference is registers or instruction order only (`trymatch.py`'s `KIND` says registers or order) and
  `tools/equiv_test.py` proves it, by the register-renaming walk or the symbolic proof (verdict `proved` in
  `data/equivalence.csv`; `check.py` fails a stale one; owner, 2026-12-01: only a proof grants this tier);
  it counts as done and owes its match to a permuter (`tools/permute.py`), not to model attempts.
  3, *unverified*: anything else, including a `NON_MATCHING` function without a current `proved` verdict. It
  does not count. *Tested* (a registers-or-order pair no proof proves that passes `equiv_test.py`'s emulator
  test, verdict `tested`) is tier 3 with its own figure. *Oracle-verified* (a text the port's P-code oracle accepts) is tier 3 with its own figure: a
  test on sampled inputs, not a proof. It decides what the port may run, so a readable draft that passes
  replaces its lift there, and it still owes a match.
  *Functional* (owner, 2026-11-19) is tier 3 too, with its own figure: a draft of any difference that
  `equiv_test.py --any-kind` says `behaves` (same results, full coverage, on every input tried) lands in `src/`
  as `// NON_MATCHING(functional)` (status M) through `drafts.py promote --functional`; `check.py` fails the
  mark without a current verdict. It does not count as done. `progress.py --fuzzy` adds closeness as partial
  credit, never as completion.
- **Order: behaviour, then readability, then bytes.** Among texts that behave as the original does, keep the
  readable one even when it does not match: a function that matches only with a union around a member, an
  empty barrier or an inlining attribute is committed readable, as tier 2. A text that reads better but behaves
  otherwise is never kept ("faithful first", below).
- **Complete** = byte-matching and readable; **done** = matching or verified equivalent (the interim figure).
  `tools/progress.py --quality` reports the two qualities apart. A template family (the reflection boilerplate)
  counts once the template reads as source: no `fn_<addr>` or `Unk` names in its interface, each use names the
  class and its members with no addresses, one line per field. Today's do not yet. A semantic lift of a large
  function is machine code transliterated and does not read as source; renaming its variables does not change
  that.
- `nn::atk` is decompiled too, as its own library (`docs/reference.md`).

## Hard rules (never break these)

- **No game data in git.** Never commit, copy into tracked files, or print in full any game file, asset,
  assembly listing, decompiler output dump, key, or firmware. Game data lives only in `orig/` and `build/`,
  which are both gitignored.
- **Our own code only.** Source under `src/` and `include/` is our own C++ reconstruction. Never paste Ghidra
  or other decompiler output into it. Read any disassembly or decompiler output you need; copy none of it.
- **No downloads of protected material.** Never download game images, keys, firmware, or Nintendo SDK files.
  Use only what the user supplies locally.
- **No distribution.** Never produce or publish release binaries that contain game code.
- **Ask, don't guess.** If a step needs an input the user hasn't provided (paths, versions, tools), stop and ask.
- Short excerpts (a few instructions or one function) may be shown in conversation to discuss a match. Never
  write them into tracked files, commit messages or pull request descriptions, including the output of
  `tools/ghidra/decompile.py`. Describe a difference in words (the `KIND` line, the registers, the callee by
  address).
- The pre-commit hook (`tools/hooks/pre-commit`) rejects files over 1 MB,
  `.nso/.nro/.nca/.nsp/.xci/.nsz/.xcz/.keys/.elf`, and anything under `orig/` or `build/`. Never bypass it with
  `--no-verify`.

## Layout

| Path | Tracked | Contents |
|---|---|---|
| `orig/<version>/exefs/`, `orig/<version>/romfs/`, `orig/<version>/main.elf` | no | the user's dump (`tools/setup.py`) and the decompressed main NSO |
| `build/` | no | Ghidra projects and exports, compiled objects, diff reports |
| `tools/` | yes | Python tooling; `tools/ghidra/` headless Ghidra scripts; `tools/hooks/` git hooks; `tools/dread/` shared helpers |
| `src/`, `include/` | yes | reconstructed C++17 game code; shared declarations and layouts in `include/` (one per symbol) |
| `drafts/` | yes | hand-written functions that neither match nor are verified (`drafts/INDEX.csv`); not built or counted |
| `lib/` | yes | vendored Lua 5.1.4, dlmalloc 2.8.4, one libc++ sort; submodules `lib/nnsdk`, `lib/musl` (headers only) |
| `data/` | yes | metadata only, never code bytes: `functions/main_XX.csv`, `names.csv`, `tu_map.csv`, `tu_status.csv`, `equivalence.csv`, reflection tables, toolchain pins |
| `docs/` | yes | `HANDOFF.md`, `PORT_PLAN.md`, `reference.md`, `commands.md` (generated), `JOURNAL.md`, `recon.md`, `compiler.md`, `maintaining.md`, `references.md` |
| `port/` | yes | PC port layer (Route B): CMake project, the port's own `nn::` runtime; `port/README.md` |

## Commands

Every tool's usage is in `docs/commands.md` (generated by `tools/gen_commands.py`; CI fails when it is stale).
`python -m tools <tool> [args]` runs any of them under the repository's venv. A new clone's full sequence and the
toolchain are in `docs/reference.md`. Machine-specific paths go in `CLAUDE.local.md` (gitignored). Once per clone:
`git config core.hooksPath tools/hooks && git submodule update --init`.

Target version: **2.1.0** (update v327680); `main` NSO build ID `646761F643AFEBB379EDD5E6A5151AF2CEF93DC1`;
title ID `010093801237C000`. Project compiler: upstream Clang 9.0.1 with the flags in `tools/buildcfg.py`
(`docs/compiler.md`).

## Pushing and merging

- Remote: https://github.com/var-flotsam/dread-decomp (public, MIT). Pushing a `claude/*` feature branch and
  opening, editing or assigning its pull request needs no asking; any other branch or repository needs the
  user's OK. Never push to var-flotsam/dread-decomp-archive (rollback only) or var-flotsam/MPT-Decomp (another
  project).
- **The coordinator of a piece of work merges it** once `policy`, `compile` and `check` are green on its
  current head and `gh pr view <n> --json mergeStateStatus` says `CLEAN`, with
  `gh pr merge <n> --merge --match-head-commit <sha>`, one pull request at a time: the ruleset's admin
  bypass otherwise merges a branch that is behind `main` without saying so (`docs/maintaining.md`). Never
  `--admin`: a pull request GitHub will not merge without it is not ready; say
  why and stop. The owner merges major, sweeping revisions of `main`; when unsure whether a change is
  sweeping, ask. A function is `O` only when its bytes match and `check.py` passes. The merging session may land
  up to 15 ready pull requests as one train, with one run of the checks (`tools/train.py`; `docs/maintaining.md`,
  "Landing several at once"; owner, 2026-12-14): the train's pull request is the one merged at a time.
- `.claude/settings.json` allowlists the everyday commands; a user-level or `.claude/settings.local.json` rule
  overrides it.

## Conventions

- Python 3 (standard library where possible) for tools, CMake + Ninja for builds, C++17 for game code. Tool
  outputs are always regenerated, never hand-edited.
- **Names.** Unsure names keep a placeholder: `fn_<addr>`, `UnkStruct_0x40`, `field_0x18`, `unk_<addr>`. Real
  names come from RTTI, reflection, strings or mercury-engine-data-structures (the `name_source` column); for
  `nn::atk` also from its Wii U predecessor and games shipped with symbols, read, never copied, each listed in
  `docs/references.md`. A name inferred from what a function does goes in `data/names.csv` through
  `tools/rename.py` only, never by hand; a rename changes no code (`check.py --update` shows no REGRESSION; CI
  runs `rename.py --check`). Rename a class's functions together, free functions by unit. `refl_` and
  `vf_<slot>` mark inferred roles, not Mercury's names. Inferred names count as named, as their own tier
  (owner, 2026-11-23): reported apart from names with a source, and replaced when a source turns up. A real
  member the binary gives no meaning for is a *documented unknown* (owner, 2026-12-05): it keeps its neutral
  name (`field_0x..`, `unk_0x..`, `vf_0x..`, `vf_<n>`) with a "Documented unknown" comment directly above it
  and a row in `data/documented_unknowns.csv` (`tools/documented_unknowns.py --check` in CI). A row is a data
  member or a virtual slot of a class; never a function's own name in the function list, a type or a `pad_`
  array. A derived class's `override` of a listed slot is covered by the base's row when the class reaches the
  listed class through single bases (`tools/documented_unknowns.py`). The pull request that adds a row records
  a whole-binary search for its readers and writers (the row's `decided_by` names it, `#<number>`), and the row is deleted when a source for a name turns up. A use through a variable counts only in a file the row's
  `uses` column lists, and `--check` fails on any other, so a person checks each new variable's type and adds it.
  A row of kind `pointee` (owner, 2026-12-11) is instead a `void*` data member whose pointee's class neither a
  source nor its use shows, noted "Pointee's class not known yet" directly above it: it names nothing, and only
  keeps the member from counting as untyped (`tools/refl_families.py`).
- **The function list** is `data/functions/main_XX.csv` (one per MiB), generated by `tools/gen_functions_csv.py`:
  `address,size,name,name_source,subsystem,status`. `name_source` is `symbol|library|rtti|reflection|string|
  inferred|unknown`. Status codes are zeldaret/botw's: `O` matching, `m` minor, `M` major, `W` in progress, `U`
  not decompiled, `L` library. `check.py --update` derives `O/m/M/W` from `src/`. A subsystem ending in `?` was
  inferred from neighbours.
- **Non-matching functions.** `// NON_MATCHING(minor): <reason>` (same behaviour only) or
  `// NON_MATCHING(major): <reason>` directly above the definition. A minor one that refers to something the
  original does not, or lacks something it has, names it by address or import with why it is harmless
  (`check.py` fails it otherwise: `REFS` lines).
- **Matching standard.** Aim for `O`; time-box each function to about 30 to 60 minutes. Then a registers-only
  difference gets `permute.py` and `equiv_test.py` and stays in `src/` as minor when it is `proved`; anything else
  new goes to `drafts/` (`tools/drafts.py add`); "the port needs it" keeps nothing in `src/` while the port is
  on hold. Reflection boilerplate (`refl_GetClass`,
  `refl_InitClass`) must reach `O` through a shared template or macro.
- **Check before committing `src/`:** `python tools/check.py --version <ver>`: no `REGRESSION`, `DUPLICATE` or
  hand-written `RELOC` line. Every callee, global and GOT slot a matched function names must be the original's.
- **Readable source.** Code no developer would write is an optimization not undone yet: look for the inlined
  helper (written once for every caller), the `switch` turned into a table or chain, the unrolled loop, the
  duplicated tail. A barrier, offset cast, `volatile` or empty `if` usually stands for a missing helper, a wrong
  field type or two variables merged into one. Empty barriers (`asm("" : "+r"(x))`, `asm volatile("" ::: "memory")`)
  only when nothing else reproduces the ordering, with a one-line comment directly above saying what they
  preserve; inline asm with instructions is never allowed. A `goto` only where the original plausibly had one,
  with a comment (the existing ones stay until their functions are next worked on). `tools/fakematch.py` lists
  these forms; `--unneeded-barriers` finds barriers that change nothing.
- **No unset values.** A local never set is never read, passed or returned. An argument register the original
  leaves unloaded is an `UnkNoArg` parameter (`include/base/UnkNoArg.h`) passed `UnkNoArg()`; a parameter the
  callee lacks comes out of its declaration. A variable the original itself leaves unset on a path stays, with
  "unset in the original" in a comment at its declaration. `fakematch.py --unset --strict` runs in CI.
- **Faithful first.** When a rule here would make the source do something the original does not, keep what the
  original does and say so in a comment (precedent: `src/game_lo/fn_7100219588.cpp`).
- **One declaration per shared symbol**, in a header under `include/`, with the types its definition has; a
  `.cpp` declares only what it alone uses. `decl_check.py --strict --base origin/main` and
  `struct_check.py --base origin/main` (no type name gains a second, different definition) run in CI. Migrating a
  hub: `tools/hub_migrate.py`, then `CONTRIBUTING.md`, "Migrating a hub", verified with `tools/baseline.py`
  (`.claude/skills/dread-hubs`).
- **Files by unit.** New sources go under `src/<subsystem>/`, named for the class or unit
  (`tools/tu_map.py --function <addr>`); no new address-named directories.
- **What to match next:** what unlocks or costs least, over the whole binary: `tools/hubs.py --version <ver>`
  (callees that gate the most), `--ready`, and a slot family's unmatched functions beside their matched
  siblings (`tools/vtables.py --version <ver> --family N`). The boot path has no priority while the port is on
  hold.
- **A layout batch is one class:** its sources, its one layout in a header of its own (unit headers stay
  declarations only), one pull request. Recipe: `include/game/UnkXParasiteAI.h` (journal, 2026-11-13).
- **Bulk agent runs** on the lean kit need no go-ahead of their own when they keep the shape in
  `tools/batch/README.md` ("Batches") and pass every gate; each worker takes several functions of one unit.
- **A pull request's description is its journal entry** ("What this changes": what matched, what did not and
  why, anything reusable), and its "Cost" section is the one line `tools/batch/lean/usage.py session` prints
  (#1186). Feature branches leave `docs/JOURNAL.md`, `docs/HANDOFF.md` and `data/tu_status.csv` alone; the
  merging session runs `tools/journal_sync.py` (adds the merged descriptions to the journal, newest
  first; it keeps the findings index by hand) and regenerates the others (`tools/progress.py --slice boot
  --handoff`, `tools/status_card.py --write`, `tools/tu_status.py --write`).
- **Commits and pull requests.** Commit messages say what changed, with no phase prefix. A pull request is one
  coherent piece of work (a class, a hub cluster, a tool change), with no minimum size.
- **Generated sources** (`src/reflection/`, `src/reflection_types/`, `src/reflection_statics/`, `src/clones/`,
  `src/tables/`, `src/lifted/`, `include/base/reflection/UnkClassGetters.h`, `include/reflected/`,
  `docs/commands.md`; listed in `.gitattributes`) are regenerated by their `tools/gen_*.py`, never hand-edited. A `RELOC` line in generated code
  is a generator regression: fix the generator. Include `UnkClassGetters.h` for a class getter instead of
  declaring one.

## Status

Phases 1 to 3 (dump, recon, compiler) are done. Phase 4, a clean, readable tree that runs on PC by Route B, is in
progress: `docs/HANDOFF.md`. Its port half (`docs/PORT_PLAN.md`) is on hold until 95% of the code matches.
