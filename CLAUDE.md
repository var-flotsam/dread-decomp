# dread-decomp

A readable decompilation of Metroid Dread 2.1.0 (Switch) and a true source port. This file is the rules; their
reasons, the owner's words, the tree and setup: `docs/reference.md` (read it when a rule seems to conflict with
the work); older decisions: `docs/decisions-history.md`; state: `docs/HANDOFF.md`; port: `docs/PORT_PLAN.md`;
history: search `docs/JOURNAL.md`; forks: `CONTRIBUTING.md`; maintainer: `docs/maintaining.md`; machine paths:
`CLAUDE.local.md`; tool usage: `docs/commands.md` (`tools/gen_commands.py`). Once per clone:
`git config core.hooksPath tools/hooks && git submodule update --init`.

## Purpose and completion

- **Goal.** Anyone builds a native port from their own files (keys, ROM, filesystem); the project hosts none.
  No translation layer in the product: lifts are scaffolding and must shrink to zero. `nn::atk` is decompiled too.
- **Done** = matching or verified equivalent; steer by it. **Complete** = matching and readable.
- **Proof tiers.** 1: a byte match, tried first. 2: a registers-or-order difference `tools/equiv_test.py` proves
  (`proved` in `data/equivalence.csv`); only a proof grants it; its match is the permuter's job, not models'.
  3: anything else (tested, functional, oracle-verified, an unproved `NON_MATCHING`): never done. The proof and
  tier-3 machinery is frozen: no new prover, rule rise or promotion round unless a counted row is shown wrong.
- **Readable:** no `fn_<addr>` or `Unk` name, no offset cast, typed members, no steering form, whoever wrote it;
  a template family once its template reads so; a semantic lift of a large function never. **Headline:**
  matching and clean in form: hand-written with no steering form, or in a generated family whose sampled read
  passed (`tools/family_read.py`).
- **Order: behaviour, then readability, then bytes.** Of texts that behave alike keep the readable one, except
  that a byte match needing a steering form lands marked (Readable source). Never keep a text that reads better
  but behaves otherwise.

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

## Order of work

- **Matching first.** Run a batch whenever the coordinator is free; push each as it lands. Tool work waits,
  except fixes for game data, wrong bytes counted, a lost match, lost data or corrupted shared state, fixes that
  unblock landing, and tool work that could yield matches. Start a new gate on `main` or nightly.
- **The port** resumes once every fix package of the 2026-12-15 audit has landed: one session at a time, within
  10-15% of the weekly allowance; decompilation keeps priority. Until then, no port work and nothing chosen
  because the port needs it.
- **Next:** any `U` function, by similarity to matched code (`prepare.py --all --order nearest`); the `M` last
  mile is open (`--from-src`), the minors parked. Pace by `/usage`. A lean batch in `tools/batch/README.md`'s
  shape that passes every gate needs no go-ahead.
- **The coordinator decides** the checkpoints listed in `docs/reference.md` and reports each in the pull request;
  game data, machine security and new relocation classes stay the owner's.

## Pushing and merging

- Pushing a `claude/*` branch of https://github.com/var-flotsam/dread-decomp, and opening, editing or assigning
  its pull request, needs no asking; any other branch or repository needs the user's OK. Never push to
  var-flotsam/dread-decomp-archive or var-flotsam/MPT-Decomp.
- **The coordinator merges its own work**, one pull request (or a train of up to 15, `tools/train.py`) at a
  time, with `.claude/skills/dread-merge/merge.sh` (it merges `main` in locally): only when `policy`, `compile`
  and `check` are green on the current head (or a skip `tools/merge_ready.py` counts) and GitHub says `CLEAN`,
  with `--match-head-commit`. Never `--admin`; say why and stop. A pull request touching `.claude/settings.json`
  or `tools/hooks/` is not merged until the owner has reviewed it. Fix or revert a red `main` before the next
  merge. A function is `O` only when its bytes match and `check.py` passes.

## Conventions

- **Generated sources** (`.gitattributes` lists them) are regenerated by their `tools/gen_*.py`, as every tool
  output is, never hand-edited; a `RELOC` line in them is a generator bug: fix the generator. Include
  `UnkClassGetters.h` for a class getter. Tools: Python 3, standard library where possible; builds: CMake +
  Ninja; game code: C++17.
- **Names.** Unsure names keep a placeholder (`fn_<addr>`, `UnkStruct_0x40`, `field_0x18`). Real names come from
  RTTI, reflection, strings or mercury-engine-data-structures (for `nn::atk` also its Wii U predecessor and games
  shipped with symbols, read, never copied). Put an inferred name in only through `tools/rename.py` (a rename
  changes no code), a class's functions together, free functions by unit. A member the binary gives no meaning
  for keeps its neutral name, a "Documented unknown" comment and a row in `data/documented_unknowns.csv`, after a
  whole-binary search its pull request records.
- **Matching standard.** Aim for `O`, 30 to 60 minutes a function. A registers-only difference then gets
  `permute.py` and `equiv_test.py`, and stays in `src/` once `proved`, marked `// NON_MATCHING(minor): <reason>`
  directly above the definition; any other new non-match goes to `drafts/` (`tools/drafts.py add`).
  `NON_MATCHING(major)` is only an in-place relabel, made without asking. A minor names what it calls or refers
  to, or lacks, compared with the original, by address or import, and why that is harmless. Reflection
  boilerplate matches through a shared template or macro.
- **Check before committing `src/`:** `python tools/check.py --version <ver>`: no `REGRESSION`, `DUPLICATE` or
  hand-written `RELOC` line; every callee, global and GOT slot is the original's. Only the coordinator raises a
  relocation ceiling, in a class `data/reloc_classes.csv` approves.
- **Readable source.** Undo optimizations (an inlined helper, a `switch` made a table, an unrolled loop, a
  duplicated tail). Use a steering form (an empty barrier, a union around a member, an inlining attribute, a
  `goto` with no comment) only when nothing else gives the bytes; every function needing it then carries
  `// CLEANUP(steering): <form>: <what it reproduces>` above it. Comment a barrier, directly above, with what it
  preserves. A `goto` the original plausibly had stays, with a comment saying so (whether it then counts as
  steering is open for the owner); any other is the steering form, marked. Never inline asm with instructions.
  Padding statics only in `tools/gen_reflection.py`'s form and names.
- **No unset values.** Never read, pass or return an unset local. An argument register the original leaves
  unloaded is an `UnkNoArg` parameter passed `UnkNoArg()`; one the callee lacks leaves its declaration. A
  variable the original leaves unset stays, commented "unset in the original" at its declaration.
- **Faithful first.** When a rule would make the source do something the original does not, keep what the
  original does and say so in a comment.
- **One declaration per shared symbol**, in an `include/` header, with its definition's types; a `.cpp` declares
  only what it alone uses. A new conflicting declaration, or a type newly defined twice differently, fails CI.
- **Files by unit.** New sources go under `src/<subsystem>/`, named for the class or unit (`tools/tu_map.py`); no
  new address-named directories. **A layout batch** is one or more classes, each in a header of its own.
- **Pull requests.** One coherent piece of work, no minimum size; commits say what changed, no phase prefix.
  "What this changes" is the record; the audit's package 15 ends copying it into tracked files, and its "Cost"
  line, once #1282 lands. Leave `docs/HANDOFF.md`, `docs/JOURNAL.md` and `data/tu_status.csv` to the merging
  session.
