# Contributing

Thanks for helping. This page is the procedure for working from a fork. The rules in the first
section are not negotiable: a pull request that breaks one is closed, and its content may have
to be purged from the history.

## Rules

1. **No game data, ever.** Never commit, paste into an issue or PR, or attach: game files or
   assets, executables (`.nso`, `.nro`, `.elf`), containers (`.nca`, `.nsp`, `.xci`, ...), keys,
   firmware, or dumps of any kind. Game data lives only in `orig/` and `build/`, which are
   ignored by git. The one exception is a single observed value on a page of `docs/systems/`,
   within the limits its README sets.
2. **No disassembly or decompiler output in tracked files.** `src/` and `include/` are our own
   C++. Don't paste Ghidra, IDA or other decompiler output into them, and don't commit assembly
   listings, diffs or `tools/ghidra/decompile.py` output. A few instructions quoted in a PR
   discussion to explain a match are fine.
3. **No downloads of protected material.** Use only what you dumped yourself. Don't link to
   game files, keys or Nintendo SDK files anywhere in the project.
4. **Generated directories are outputs.** `src/reflection/`, `src/reflection_types/`,
   `src/reflection_statics/`, `src/clones/`, `src/tables/`, `src/lifted/`, `include/reflected/`,
   `include/base/reflection/UnkClassGetters.h` and the `status` column of
   `data/functions/` are produced by tools (the list is `.gitattributes`). Change the tool, regenerate, and commit both.
   `docs/commands.md` is not tracked since 2026-12-15: `tools/gen_commands.py` writes it in your clone.
5. **No regressions.** `tools/check.py --version 2.1.0 --update` must pass with no
   `REGRESSION`, `DUPLICATE` or (on hand-written files) `RELOC` lines before you open a PR. A
   function is `O` only when its bytes match *and* every callee, global and GOT slot it names is
   the original's.
6. Names you can't prove keep address-based placeholders (`fn_7100123456`, `field_0x18`), and a comment says only what
   the game or the code shows.
   Real names come from RTTI, reflection data, strings or
   [mercury-engine-data-structures](https://github.com/randovania/mercury-engine-data-structures).
   An inferred name or a comment is unchecked, and may be wrong, unless marked `(checked #N)`: a comment at its end,
   a name in its row of `data/`. Names used inside one file (locals, parameters, its own structs) are never marked.
   A member a whole-binary search shows has no meaning anywhere keeps its placeholder as a *documented
   unknown*: a row of kind `name` in `data/documented_unknowns.csv` and a "Documented unknown" comment above it
   (`CLAUDE.md`, "Names"; `tools/documented_unknowns.py --check`). A derived class's `override` of a listed
   slot is covered by the base's row when the class reaches the listed class through single bases
   (`tools/documented_unknowns.py`). A row of kind `pointee` names nothing: it records a `void*` member whose
   pointee's class neither a source nor its use shows.
7. **One declaration per shared symbol.** A function or global that more than one file uses is
   declared once, in a header under `include/`, with one signature. A `.cpp` may declare only
   what it alone uses. `tools/decl_check.py --conflicts --base origin/main` must pass (CI runs it on
   every PR; plain `--base` is the same check, and `--strict` only names every symbol): a symbol you
   declare or define with other types than it has elsewhere fails; one more identical copy of a
   declaration is reported, not failed (owner, 2026-12-15, #1274), and moving it into its header is
   still the aim. `tools/decl_check.py --symbol fn_<addr>` shows where a symbol is
   declared today. A definition counts too: when a hand-written file already defines the function
   you call, declare it with the definition's types (your own struct name for its first parameter
   is a second signature of the same function). The differences already in the tree are listed by
   `tools/decl_check.py --definition-types`; the check fails on a new one.
   Types are held the same way: a struct, class or union name must not gain a second, different
   definition in another file (`tools/struct_check.py --base origin/main`, CI; `--name <Name>` shows
   every definition). Give your file's own type a name of its own, or use the shared one.
   Never read a local you did not set, to leave a register alone: an argument that carries nothing is
   `UnkNoArg()` (`include/base/UnkNoArg.h`); `tools/fakematch.py --unset` lists such reads.
   An empty barrier or a `goto` you keep has its one-line comment directly above it (CLAUDE.md,
   "Readable source"; `tools/fakematch.py --ratchet --base origin/main` counts those without one, by hand:
   CI no longer runs it since 2026-12-15, #1268). `--unneeded-barriers --write` removes the barriers that change
   no function's code. A function whose bytes match only with a steering form (an empty barrier, an
   inlining attribute, a union around a member) lands as matching with a `// CLEANUP(steering): <why>`
   mark directly above it, and every other function that uses the form carries the mark too
   (`tools/fakematch.py --cleanup` lists what still lacks it); it counts as matching, outside the clean
   headline, until the form is gone (owner, 2026-12-15).
   A function you mark `NON_MATCHING(minor)` that calls or refers to something the original does
   not names it in the note with why it is harmless (`tools/ref_check.py` lists what differs).
   It counts as done (tier 2, verified equivalent) only when `tools/equiv_test.py --write` records
   `proved` for it (the register-renaming walk or the symbolic proof); `tested`, a pass of the
   emulator test alone, is tier 3 and does not count (owner, 2026-12-01).
8. **Files live where the code came from.** New hand-written sources go under
   `src/<subsystem>/`, named for the class or translation unit they belong to
   (`tools/tu_map.py --function <addr>` names the unit; `data/tu_map.csv` has them all). No new
   address-named directories (`src/game_<addr>/`, `src/game_s<N>/`). `tools/unit_move.py` moved
   every file whose unit is known into `src/game/<unit>/` (2026-10-28); the ones left there move
   when `data/tu_map.csv` names their unit (rerun it, then prove the move with
   `tools/check.py --compile-only` before and after and `tools/objcompare.py`).
9. **The pull request's description is its record.** Batch notes, findings and session
   summaries go in its "What this changes"; nothing copies it elsewhere. `docs/JOURNAL.md` and the
   `docs/JOURNAL_through_*.md` files are frozen history (to 2026-12-15): search them, never edit them. A
   finding that should change how work is done goes into the skill, brief or tool it applies to, in the
   pull request that finds it. `docs/HANDOFF.md` holds only the current state, fits on one screen, and is
   edited only by the session that merges (its numbers come from `tools/progress.py --slice boot
   --handoff`, then `tools/status_card.py --write` for the README's status card and
   `tools/tu_status.py --write` for `data/tu_status.csv`; `tools/refresh.py` runs the three); feature
   branches leave those files alone. What is next and what needs the owner is in `docs/HANDOFF.md`
   ("Workstreams and next steps"), or in the pinned issue once there is one (`docs/maintaining.md`).

The pre-commit hook and CI enforce part of rules 1, 4 and 7 (paths, file types, sizes,
conflicting declarations). The pre-push hook runs `tools/policy_check.py`'s content rules over every blob a push
adds, and CI over every commit of a pull request, so content added and later taken out is caught too. The
rest is on you and on review.

A change to a verifier, one of the files that decide whether a text matches (`tools/trymatch.py`,
`tools/check.py`, `tools/batch/lean/try.py` and every tools/ module they load; `tools/batch/lean/verifiers.py`
lists them), is best kept in a pull request of its own, apart from `src/` and `drafts/`, so a reviewer reads it
alone; nothing enforces that (the `Verifier-Change:` commit trailer and its CI check went on 2026-12-15, #1268).

## Fork procedure

### 1. Fork and clone

Fork `var-flotsam/dread-decomp` on GitHub, then:

```sh
git clone --recurse-submodules https://github.com/<you>/dread-decomp.git
cd dread-decomp
git remote add upstream https://github.com/var-flotsam/dread-decomp.git
git config core.hooksPath tools/hooks      # the pre-commit and pre-push content checks; never bypass them
git config merge.table.name "keyed table merge"   # optional: merges the data tables row by row
git config merge.table.driver "<python> tools/table_merge.py %O %A %B %P"   # <python>: tools/table_merge.py's docstring
```

### 2. Toolchain

Python 3.12 in a venv at `.venv`, CMake, Ninja, and the project compiler (upstream Clang 9.0.1,
fetched by a script; the Nintendo SDK compiler is not used). Ghidra is optional (only for
reading code). Exact versions and the install commands are in `docs/reference.md`
("Key facts" and "Rebuilding everything from scratch").

```sh
python -m venv .venv
.venv/Scripts/python -m pip install lz4 mercury-engine-data-structures capstone==5.0.7 pyelftools   # Windows path; bin/ elsewhere
.venv/Scripts/python tools/fetch_toolchains.py
.venv/Scripts/python tools/fetch_sources.py
```

On macOS (Apple Silicon) use `.venv/bin/python`. `fetch_toolchains.py` fetches the official
x86_64 macOS build of Clang 9.0.1 (there is no arm64 one), which runs under Rosetta 2
(`softwareupdate --install-rosetta`); downloads go to `~/Library/Caches/dread-decomp`. This
path is untested on hardware: `check.py` must reproduce the Windows O count before you rely on it.

### 3. Your dump

Dump the base game and the 2.1.0 update from your own console. Then import and verify it.
`setup.py` checks the files against `data/hashes.json` and refuses anything else.

```sh
.venv/Scripts/python tools/setup.py --version 2.1.0 --exefs <your exefs dir> --romfs <your romfs dir>
.venv/Scripts/python tools/verify_dump.py --version 2.1.0
.venv/Scripts/python tools/nso2elf.py orig/2.1.0/exefs/main orig/2.1.0/main.elf
.venv/Scripts/python tools/recon/run.py --version 2.1.0     # build/recon/2.1.0: the function bounds check.py diffs against
.venv/Scripts/python tools/check.py --version 2.1.0
```

If `check.py` passes on a fresh clone, your setup matches everyone else's.

### 4. Work on a branch

```sh
git fetch upstream
git switch -c <topic> upstream/main
```

- Pick work with `tools/hubs.py --version 2.1.0` (the unmatched functions with the most
  unmatched callers), `--ready` (functions whose callees are all matched), or any `U` function that
  resembles one already matched (`tools/batch/lean/similar.py`). `docs/HANDOFF.md` ("Workstreams and
  next steps"), or the pinned issue once there is one, says what is next; open an issue first for
  anything large (a new generator, a new subsystem, a change to shared headers) so two people don't
  do the same thing.
- A PR is one coherent piece of work (a class, a hub cluster, a tool change); there is no minimum size.
- Commit messages say what changed; no phase prefix is needed.
- Keep commits focused: a tool change and its regenerated output belong together; unrelated
  changes don't.
- Before each commit: `tools/check.py --version 2.1.0 --update`, no `REGRESSION` lines.

### 5. Stay current

```sh
git fetch upstream
git rebase upstream/main          # or merge, if you've already shared the branch
.venv/Scripts/python tools/check.py --version 2.1.0 --update
```

`data/functions/*.csv` statuses often conflict. Don't resolve them by hand: take either side,
then rerun `check.py --update`, which rederives every status from `src/`. If a generator's
output conflicts, regenerate it (`tools/verify.py --regen`; the order is `GENERATORS` in that file).

When several machines or people work at once (the owner's workstreams are in `docs/HANDOFF.md`,
"Workstreams and next steps", or in the pinned issue once there is one):

- Merge `main` into your branch often and keep PRs small.
- After merging `main`, take `main`'s `data/functions/*.csv`, rerun only the generator you own,
  then `tools/check.py --update` (or `tools/verify.py --regen <generator>`). Never hand-merge the CSVs.
- `gen_clones.py` and `gen_lift.py` skip functions defined elsewhere in `src/`, so a rerun drops
  duplicates.
- Branch prefix is `claude/` (`claude/<topic>`); pushing such a branch and opening its pull request needs
  no asking.
- A machine that changes focus updates its Workstreams row in its next PR, or says so in the pinned
  issue once there is one.

### Migrating a hub to its canonical header

Run the mechanical pass first: `tools/hub_migrate.py --version 2.1.0 fn_<addr>` (or
`--header-redeclared` for every symbol a header under `include/` already declares) removes the local
declarations, adds the include, rebuilds every touched file and the includers of touched headers,
keeps only the files whose `trymatch.py` output is byte-identical, and prints the rest as `LEFT`
lines with their compile error. The recipe below is for those files; verify them with
`tools/baseline.py save|compare|restore --tag <step>` (a snapshot of every file's output, with
copies to restore from) rather than one `trymatch.py` call at a time. The pilot (`fn_710009d50c`,
70 declarations with 12 signatures to one header) set the recipe:

1. Find the definition (`grep -rn 'fn_<addr>(' src/` outside the generated directories) and its
   real-typed signature. Declare it once in the topical header under `include/` (a small new header
   only if none fits), with a two-line comment, and make sure the definition's `.cpp` includes it.
   Class getters (`T::refl_GetClass`) are already declared for every reflected class in the
   generated `include/base/reflection/UnkClassGetters.h`: include that, never declare one.
2. List the redeclaring files with `tools/decl_check.py --symbol fn_<addr>`. For every file in the
   list, and every includer of any `.h` in it, copy the file aside and record its
   `tools/trymatch.py --version 2.1.0 <file>` output as the baseline.
3. In each file delete the local declaration, add the `#include` in the file's include order, and
   make the arguments real-typed with the smallest edit: rename the file's placeholder type
   (`struct UnkReflType;` becomes `using base::reflection::CClass;`), or retype the `void*` getters
   and vtable-slot accessors that feed the call; cast at the call only for an argument that is
   something else. When you retype a getter, run `--symbol` on it and retype its other
   declarations too, or list them as follow-ups. Delete declarations the file no longer uses.
4. If the header chain now declares another symbol the file declared differently, drop the local
   one and use the header's real types for it too.
5. Rebuild each file with `trymatch.py` and compare with the baseline: every line, including
   non-matching percentages, must be identical. Restore a file whose output changes from the copy
   you saved (not with `git checkout`, which also discards other uncommitted edits) and list it
   with the reason: a wrong-typed declaration can be load-bearing for a `NON_MATCHING` function.
6. Finish with `tools/check.py --version 2.1.0` (no `REGRESSION` lines), `tools/policy_check.py`,
   `decl_check.py --symbol fn_<addr>` (one declaration left) and
   `decl_check.py --conflicts --base origin/main`.

### 6. Open a pull request

Push to your fork and open a PR against `var-flotsam/dread-decomp:main`. Fill in the template's one
section, "What this changes": what you matched (functions and bytes; `tools/progress.py` before and
after), what did not match and why, and which tools you changed. Hosted CI runs the content-policy and
declaration checks; it can't run `check.py`, because it has no game data. The maintainer's
self-hosted job does not run a fork's pull request by itself: the maintainer runs it on your branch by
hand, or `check.py` locally, before merging.

### 7. Review and merge

- Every change to `main` goes through a pull request. Direct pushes and force pushes to `main`
  are blocked.
- A maintainer reviews and merges, with a merge commit. The maintainer checks out your branch
  and runs `check.py` locally before merging generator changes.
- Changes to `tools/hooks/`, `.github/`, `.claude/settings.json`, `LICENSE`, `CONTRIBUTING.md` and
  `CLAUDE.md`'s rules need the maintainer's own review. (`.github/CODEOWNERS` was removed on
  2026-12-15: with one maintainer, who opens every pull request, it requested no one.)

## Reporting a problem

If you find game data, keys or listings anywhere in the repository or its history, **don't
copy or quote it**. Open an issue that only says where it is (path and commit), or contact the
maintainer privately. It will be removed from the history.
