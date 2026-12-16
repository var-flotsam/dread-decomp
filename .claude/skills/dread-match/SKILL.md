---
name: dread-match
description: Hand-match Metroid Dread functions in var-flotsam/dread-decomp one at a time in a compile-and-diff loop, and place each result by the proof tiers (match, verified equivalent, draft), with the checks a pull request must pass.
---

# dread-match

Hand-matching for `var-flotsam/dread-decomp`: one session, one function at a time, a pull request per
cluster. `CLAUDE.md` loads by itself and its hard rules apply; this is the working procedure under them.
(A batch of worker agents is a different thing: `tools/batch/lean/`; its shape is in `tools/batch/README.md`, "Batches".)

Run Python as `.venv/Scripts/python` from the repository root (Git Bash; forward slashes). Long commands
(`tools/verify.py`, `tools/check.py`: 8 to 13 minutes) go in the background; don't edit `src/` or `include/`
while one runs.

## Inputs (ask once if missing)

- What to match: a unit, a class, or a list of addresses. Any status-`U` function may be chosen, best first by
  similarity to matched code (owner, 2026-12-15); `python tools/hubs.py --version 2.1.0 --ready` lists those whose
  callees are done. The boot path has no priority while the port is on hold.
- The branch: `claude/<topic>-<YYYYMMDD>`, from `origin/main`.

## Hard rules (short form)

- No game data in git: nothing from `orig/` or `build/`, no disassembly, no `trymatch -v` or Ghidra output
  in files, commits or pull request text. Scratch work goes in `build/` (gitignored).
- `src/` and `include/` are your own C++. Placeholder names (`fn_<addr>`, `g_unk_<addr>`, `field_0x18`,
  `UnkFoo`) unless RTTI, reflection, strings or mercury-engine-data-structures give the real one.
- Never `--no-verify`. Never edit a generated directory (`src/reflection*/`, `src/clones/`, `src/lifted/`,
  `src/tables/`): change its generator.

## Where the function goes

- `python tools/tu_map.py --function <addr>` prints the unit and the folder for a new source
  (`src/<subsystem>/<Class>/`). Name the file for the class or unit and what the function does. No
  address-named directories.
- **Declarations: one per shared symbol.** Before declaring a callee or global:
  `python tools/decl_check.py --symbol fn_<addr>`. If a header under `include/` declares it, include that
  header. If other sources declare it, it belongs in a unit header: add it there and remove the copies
  (`.claude/skills/dread-hubs`), don't add another copy. Only a symbol this file alone uses is declared in the
  file. Where a source defines the callee, declare it with the definition's types.
- A global reached through a GOT slot is declared as its target (`g_unk_<target address>`), never named
  after the slot.

## Loop

```sh
python tools/trymatch.py --version 2.1.0 <file.cpp>       # score per function, RELOC and KIND lines
python tools/trymatch.py --version 2.1.0 <file.cpp> -v    # side by side; read only
python tools/gen_lift.py --version 2.1.0 --best <addr>    # the closest lifted draft, as a starting point to rewrite
python tools/nearcopy.py --version 2.1.0 <LO> <HI>        # U functions that are near copies of matched ones
python tools/nearcopy.py --version 2.1.0 --land --write   # lands the exact copies (then check.py --update)
python tools/ghidra/decompile.py --version 2.1.0 <addr>   # Ghidra's view; read only, never copied
```

All but `nearcopy.py --land --write` only read or print. That one rewrites `src/` and `drafts/`: a worker runs it
only when the brief names it, and never with `--over-ceiling` (it lands copies past a relocation ceiling, and
raising a ceiling is the coordinator's; `.claude/skills/dread-worker-setup`, section 3).

Fix in the order the `KIND` line gives: calls, control flow, conditions, operations, order, registers. A `RELOC`
line means a callee, global or GOT slot is not the original's: fix that before anything else, whatever the
score. Change one thing per compile. A near copy of a matched function still has its own callees and
globals: declare the copy's, not the original's.

What usually moves a function, all of it ordinary source: the type and signedness of a local or a field
(`u64` loop indices), a parameter by reference or by value, the order of declarations (stack order follows
it) and of statements, a comparison written the other way round, an inline helper the original clearly had.

**Readable first.** Write without the steering forms first: a barrier (`asm("" : "+r"(x))`), `volatile`, an empty
`if`, an inlining attribute, a union around a member, an untyped store or an offset cast used only to change what
the compiler emits. One of these usually stands for a missing helper, a wrong field type or two variables merged
into one: look for that. `python tools/fakematch.py --base origin/main --list` shows what the branch added, and
`--unneeded-barriers` which barriers change nothing when taken out (one in three did, tree-wide).

When nothing else matches, a byte match that needs an empty barrier, an inlining attribute or a union around a
member keeps the form and lands as `O`, counted outside the clean headline until it is cleaned up (owner,
2026-12-15; #1273). Every function that needs the form carries `// CLEANUP(steering): <the form>: <what it
reproduces>` in the comment lines directly above its definition, wherever the form sits (a union may sit in the
layout of the unit's own header, never in another header). `python tools/fakematch.py --cleanup` lists such
functions, marked or not. `volatile`, an empty `if`, an untyped store, an offset cast and an unset local still
never stay. Padding statics only in `tools/gen_reflection.py`'s form and names (`unk_statics_...`), with the mark
on each function of the file.

## When it does not match (about 30 to 60 minutes a function)

What the last `KIND` line says decides where the function goes.

1. **`registers`** or **`order`** (the same instructions with other registers only, or in another order):
   - `python tools/permute.py --version 2.1.0 <file.cpp>:<addr> --write` tries source reorderings for a
     couple of minutes of CPU. About one in nine becomes a match; read what it changed.
   - Still `registers` or `order`: put `// NON_MATCHING(minor): <what differs>` above the definition and run
     `python tools/equiv_test.py --version 2.1.0 <file.cpp> --write`. It tries two proofs, the
     register-renaming walk and the symbolic proof, then runs the emulator test as a cross-check. Only
     `proved` makes it *verified equivalent* (owner, 2026-12-01): it stays in `src/` and counts as done (the
     row in `data/equivalence.csv` names the proof; when the code changes, `check.py --update` writes the row
     `stale`, an `EQUIV-DEMOTE` line, and it no longer counts until proved again). `tested` (the emulator test
     passed, no proof held) is tier 3 and does not count. The prover and tier-3 machinery is frozen (owner,
     2026-12-15): no new provers or rule rises.
2. **Anything else, or no `proved`:** it does not count, and it is a draft, not a source of `src/` (owner,
   2026-11-13). There is no exception for a function the port needs while the port is on hold (owner,
   2026-11-17; `CLAUDE.md`, "Purpose and completion").
   A draft:
   `python tools/drafts.py --version 2.1.0 add <file.cpp> <addr> --from <topic> --note "<what differs>" --remove`
   files it under `drafts/` with a graded row, where nothing builds it and the work is not lost.
3. A `NON_MATCHING(minor)` function that calls or refers to something the original does not (or lacks
   something it has) names it in its note, by address or import name, with why it is harmless.
   `python tools/ref_check.py --version 2.1.0 <file.cpp>` lists what differs; `check.py` warns on an unnamed
   one (a `REFS` line, #1275).

Reflection boilerplate (`refl_GetClass`, `refl_InitClass`) is the exception: it must match, through the
shared template.

## Before the pull request

When the work is ready to review (a class, a hub cluster, or any coherent set):

```sh
git fetch origin main && git merge origin/main
python tools/verify.py --version 2.1.0                    # generators, check --update, progress, policy, decl_check
python tools/decl_check.py --conflicts --base origin/main # no new conflicting declaration (a copy is reported)
python tools/name_check.py --version 2.1.0 --strict
python tools/port_sweep.py --version 2.1.0 --jobs 8       # the sources still compile for x86-64
python -m unittest discover -s tools/tests -t .           # when a tool changed
```

`verify.py` must end in PASS: no `REGRESSION`, `DUPLICATE`, `EQUIV` (a row that says `pass`, or an older digest
format: `equiv_test.py --restamp --write` when the code is unchanged) or hand-written `RELOC` line. `REFS` and
`EQUIV-DEMOTE` are warnings, which `verify.py` prints as `NOTE` lines: name the reference in the note, and commit
the demoted row. On a conflict in `data/functions/`, take `origin/main`'s files and let `check.py --update` derive
the statuses again; never merge them by hand. Then:

- Commit with a message that says what changed. The pull request's "What this changes" is its record (what
  matched, what did not and why, anything reusable); leave `docs/JOURNAL.md` and `docs/HANDOFF.md` alone unless
  you are the session that merges.
- `git push -u origin <branch>`, then open the pull request with the template's headings, with the "Cost" line
  while CLAUDE.md and the template still ask for it (`.claude/skills/dread-worker-setup`, section 5, says until
  when and how); give done before and after from `tools/progress.py` (done, the headline and `U` left;
  `--status` adds the matching line and the table by status).
- **Who merges:** the coordinator of the work, by the `/dread-merge` procedure
  (`bash .claude/skills/dread-merge/merge.sh <n>`: `CLEAN` at the checked head, `--match-head-commit`), never
  `--admin`. The round's refresh is the merging session's (`.claude/skills/dread-merge`, "After a merge").

## Report

Functions matched, verified equivalent, filed as drafts (with the common reasons), progress before and
after, and the pull request links, in one short message.
