# drafts/

Hand-written functions that do not match yet. They were written by the agent runs of 2026-11-09 to
2026-11-11 and until now lived only in gitignored `build/` folders of four worktrees. They are kept here so
the work is not lost and so the tools that will judge and finish them have something to run on.

Nothing here is built by `tools/check.py` or the port, and nothing here counts as progress. A draft
moves to `src/` when it matches, or when it is verified equivalent (`CLAUDE.md`, "Purpose and completion"). Since
2026-11-13 (owner) this is also where a new function goes that does neither; since 2026-11-17 the
port is on hold, so "the port needs it" keeps nothing in `src/` either.

## Layout

`drafts/<unit folder>/fn_<address>.cpp`, the folder its function would have under `src/`
(`tools/tu_map.py --function <address>`). One draft per function: where a function had several, the
best-graded one is here. Includes of headers in `src/` are written relative to this folder; moving a draft
rewrites them. `fn_7101077a70_shared.h` is one draft's own header, from its batch's scratch folder.

`tools/drafts.py` is the way in and the way out:

```sh
python tools/drafts.py --version 2.1.0 add FILE.cpp ADDR --from <run> [--note "..."] [--remove]   # file a non-match
python tools/drafts.py --version 2.1.0 grade [FILE.cpp ...] [--write]   # what separates each draft from the original now
python tools/drafts.py --version 2.1.0 promote FILE.cpp ... [--write]   # to src/, when it matches or is verified
python tools/trymatch.py --version 2.1.0 drafts/game/CAttackComponent/fn_7101136bb4.cpp -v   # one draft, side by side
```

`promote` moves a draft only when every function in its file matches or `tools/equiv_test.py` proves it
(`proved`; since 2026-12-01 a pass of the emulator test alone, `tested`, is tier 3 and keeps it here), and
its declarations fit the tree; otherwise the draft stays and its row's note says why.

Every night (and on a manual run), the `regrade` job of `.github/workflows/nightly.yml` grades every draft again on
`main` (`tools/drafts_regrade.py --all`, on the self-hosted runner) and writes the drafts that would land now, with
the command that lands them, to the run's summary. It promotes and commits nothing: landing them is the
coordinator's step.

## The rows

Each draft has a row, a file of its own: `index/<address>.csv`, the header line and the row (address, size, file,
what separates it from the original, similarity, the number of differing instructions, the run it came from, a
note). `tools/drafts.py` writes them; nothing else should. Until 2026-12-15 the rows were one table,
`INDEX.csv`, which every pull request that filed or retired a draft changed, so GitHub reported two of them as
conflicting although they changed different rows (friction audit B59). Now two pull requests conflict only where
both change one draft's row.

```sh
python tools/drafts.py index                    # the rows as one table, in build/drafts/INDEX.csv (never tracked)
python tools/drafts.py index --import OLD.csv --base REF   # a branch cut before the split: carry its rows across
```

A branch cut before the split that still changes `INDEX.csv` resolves its merge of `main` by taking `main`'s
deletion of `INDEX.csv`, after `python tools/drafts.py index --import drafts/INDEX.csv --base <merge base>` has
written its own changes into `index/` (only the rows it added, changed or removed against the merge base). A row
that `main` changed or removed too since the merge base stops the import, which names it and writes nothing, as the
table driver conflicts on a row both sides changed: make that row of the old table `main`'s (its file in `index/`
as it is now, or no row where `main` removed it), run the import again, then make the branch's own change in the
row's file.

## When a draft stops building

A header move or rename in `src/` and `include/` that does not reach `drafts/` breaks drafts silently (#615,
#828). Three things keep that in view:

- `python tools/drafts.py build-check [--base origin/main]` compiles every draft (syntax only, no dump) and
  lists the ones that do not build with their first error; with `--base`, the ones the branch breaks and
  repairs. It is run by hand (friction audit A72: the hosted `compile` job no longer runs it); `--summary FILE`
  writes the report as Markdown. A report, not a gate.
- The rewriting tools take drafts along: `tools/rename.py` and `tools/rename_global.py` rewrite them;
  `tools/hub_migrate.py` and `tools/struct_migrate.py` give a draft the edit `src/` got and keep it where the
  draft compiles to the same code; `tools/gen_class_getters.py` keeps a getter a draft still calls.
- A draft the summary lists is repaired the way #828 did it: the callee by address and the member by offset
  stay the same, only the spelling follows the tree.

## What is here (graded 2026-11-11)

Each row (`index/`) is a record of the day it was graded, not a generated file: `tools/drafts.py grade` says
what is true now.

| What separates the draft from the original | Drafts | Bytes |
|---|---|---|
| Registers or instruction order only (the same instructions, constants and offsets) | 105 | 36.8 KB |
| Other instructions (widths, types, expressions) | 42 | 19.7 KB |
| Control flow | 27 | 27.4 KB |
| Compare or branch form only | 17 | 6.9 KB |
| Number of calls | 4 | 7.8 KB |
| Nothing: it matches, but is held back (see its row's note) | 2 | 0.9 KB |
| Total | 197 | 99.5 KB |

A pilot batch on 2026-11-12 added 42 more (`from` = `pilot50` in their rows; not in the table above): 10 registers
or order only, 20 other instructions, 7 control flow, 5 number of calls; 6 of the 42 at 90% or better.

154 of the 197 are at 90% similarity or better. Two more drafts matched cleanly and went to `src/`
(`fn_7100ad3404`, `fn_7100df81fc`). The two held back then (`fn_7100df31b8`, `fn_7100eeaed0`) went to `src/` on 2026-11-12, once the
declarations they disagreed with were settled; so did four of the five matches the 40-function test
left here. One match is still held: `fn_71008c3dcc` (see its row's note).

The first row is what the "verified equivalent" tier and a permuter are for. A registers-only difference is
a strong sign of equivalence but not proof of it: an inconsistent register swap changes behaviour, so
these still need the machine test before they count (`python tools/equiv_test.py --version 2.1.0 --drafts`;
on 2026-11-12 it passed 17 of the 115 registers-only drafts, failed 1 and could not judge 97). Nine of those 17
are in `src/` since that day; the notes of the rows that are left say what holds each one back. The permuter
spike of the same day made 13 registers-only drafts match where they are (rows marked `match`). Five of the
14 matching drafts have gone to `src/` with `tools/drafts.py promote` since, and one turned out not to be a match
(its note says why); the 8 left each say in their note which declaration holds them. Since the machine test's
systematic inputs (2026-11-13) fourteen registers-only drafts pass it: three went to `src/`, eleven are held. That script is `tools/permute.py` now (`--drafts` tries the registers-only rows).

## Rules

The repository's rules apply here as everywhere: our own code only, no disassembly or decompiler output
in any file, comments included. Don't add a draft that is far from its original (the large-function
drafts under 50% are here because they were all there was): a draft is worth keeping when someone can
finish it.
