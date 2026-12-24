# Handoff: dread-decomp

The current state in one screen, for the next developer, human or AI. Rules: `CLAUDE.md`. Stable facts
(repository map, rebuilding, decisions made, gotchas): `docs/reference.md`. History and the index of matching
findings: `docs/JOURNAL.md` and its rolled-over parts (`docs/JOURNAL_through_*.md`; a tracked file may not pass
1 MB). Open work in detail: the follow-ups index, `docs/reviews/2026-12-01/followups.md` (one line an item).

**Who edits this page:** only the session that merges a round of pull requests, after the merge. A feature
branch's pull request description is its record. Keep it to about 100 lines (the `policy` job fails it past 110 lines or
12 KB, `tools/doc_sizes.py`): detail goes in the journal or a follow-ups item, with a pointer from here.

Target: **Metroid Dread 2.1.0**, `main` build ID `646761F643AFEBB379EDD5E6A5151AF2CEF93DC1`.

## Start here

- **Open work:** `gh pr list` is the source of truth for what is waiting to merge.
- **Second review (2026-12-09):** the proof fixes R2-1 and R2-21 are merged under rules 13 (#1158), steps 2 to 4
  of its plan are merged (#1157, #1159, #1161, #1163, #1164), step 6 too (#1177: command guard, harvest ledger,
  token-based screen); the owner's decisions of 2026-12-09 are in `docs/reference.md`, "Decisions made" (#1160).
- **Headline now:** the "Completeness" line under "Progress", below; it is generated, so give no figure here (the
  status card reads the page's first one). `reflection-declared` has no read that counts: since 2026-12-15 a read
  stands on the family's text and membership, so it needs a new one. Recorded unknown pointees count as readable
  (#1215). The port waits for the owner.
- **Next:** the follow-ups index; read the item before starting anything on proofs, relocations or drafts.
  Nearest first: the generated sources' opening comment ((bn), in progress), a targeted read of what #1053
  moved ((bu)), names for the members that hold `reflection-open` ((bm), (ac), (bb), (bh)), #1054's layout
  disagreements ((bt)), the unreconciled `O` counts ((bv)); the rest of the queue heads the index. Any `U`
  function may enter a lean batch by similarity, over 2,000 bytes one similarity slice at a time (decision 2 of 2026-12-15). The
  #935 minors' last mile stops at 3 attempts a function or 15 tries in a row without a match. Lean admission
  (no reference match and `lined` under 0.50 is not queued) and Sonnet-first plans are merged (#1189);
  `coord.py finish` (#1190) is merged but not yet run on a real batch.
- **Needs the owner:** items (al) and (s) of the follow-ups; the held byte matches on the string-id table
  helper with a destructor and on template-instance calls; #1108, the prover's back-edge register-permutation
  rule, which proves no function today (the coordinator recommends not merging it). **Candidate jobs:** the
  `.bss` order of guard statics, per unit; the `CAsset` record layouts deferred in #1110; promoting the two
  unit-210 particle builders that already prove (0x7100171420, 0x71001784c8).
- **The headline** (owner, 2026-11-23, #641): matched, clean code, hand-written with no steering form or
  from a generated family that passed its sampled read (`data/family_reads.csv`); names a second figure beside
  it, inferred names their own tier. `tools/progress.py --quality` prints all of it.
- **Tier 2** (owner, 2026-12-01; rules 13 since #1158): only `equiv_test.py`'s `proved` grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. `data/equivalence.csv`: 997 rows, 335 proved, 289
  `behaves`, 55 tested, 37 `inconclusive`, 0 `fail` (counted 2026-12-09).
- **What moved since the last round** (#1062 to #1113; journal): lean batches F to R; five ceiling rounds of
  held matches on inline-helper statics; 27 declaration-held functions (#1113); the unit-210 particle builders
  (8 matched, 20 proved); `CUsableComponent` and `CAsset` members. Matching and clean: 24.22% to **26.14%**.
- **What to match next** (owner, 2026-11-17 and 2026-12-03): the cheapest or most unlocking functions
  (`tools/hubs.py --ready`), the existing drafts, the minors and the generated reflection families, on
  subscription agents. Procedure: `.claude/skills/dread-match`, `tools/batch/lean/`.
- **Port: waits until the owner starts it** (`CLAUDE.md`, "Working without the owner"; hold lifted 2026-12-15). The compile sweep in CI stays.
- Every number here names the command that produced it; rerun the command rather than trust the page.

## Where things stand

| Area | State |
|---|---|
| Phases 1-3 (dump, recon, compiler) | **Done.** `docs/recon.md`, `docs/compiler.md` |
| Generators | **In maintenance.** `src/lifted/` 46,443 functions. `reflection-declared` (12,843 functions) reads at the current release (#1215): 1 of 20 failed (#1217), then 20 of 20 three times (#1223 to #1225); `reflection-untyped-pointee` (160, pointees' classes unnamed) is uncounted. Sub-families: `tools/refl_families.py --version 2.1.0` |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,103 drafts** (`drafts/INDEX.csv`, 2026-12-06); 2,065 of 2,104 build ((aq)); 9 graded `match` and held ((ad)); held proved and `behaves` drafts: (b), (l) |
| Proofs | Renaming walk and symbolic proof, both by default; V3 merged (#889), kept off by the owner. Per-function limits in `equiv_test.py` (#912). #1216 re-judged the 166 proved rows with an inconclusive or incomplete cross-check (24 now pass, 128 inconclusive, 14 not completed, none lost its proof). A pull request past the verdict cap accepts a full re-judge of an earlier head when no verdict input changed since (#1228, #1227). `check.py` also verifies template-instance calls (#1213) and statics registered at exit (#1221) |
| Port: waits until the owner starts it | **Waiting** (hold of #565 lifted 2026-12-15). `docs/PORT_PLAN.md`, `port/README.md` |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310). Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since) |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-12-24 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **87.87%** (99,549) | 91.89% | 712 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **74.96%** (3,714) | 85.24% | 110 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **89.92%**; 575 of the 873 `m` functions are verified (384,828 bytes; 17 of them with a cross-check not completed, listed apart); 50 more are tested only (the emulator test alone, tier 3, not done; 15,348 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matched, clean code **32.14%** (13,221 functions; byte-matching, hand-written, no steering form 32.14%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 55.73% (generated source not yet read 48.81%, hand-written with a steering form 6.92%); identical behaviour with other bytes 2.05% (575 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.08% (50 functions); functional (same results on every input tried, tier 3) 0.40% (204 functions). Read and right (names and comments read against the original by someone other than the writer): not counted yet, no record says which functions were. Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.08%** (86 functions) = own name from a source 0.03% (26) + own name inferred 0.05% (60); a real name in the source only, not counted, 0.01% (5). Of byte-matching, hand-written, no steering form: names loose 0.09% (91 functions; touching a documented unknown 0.00%, 0), names strict 0.06% (63), per function (640 by file); generated, clean, not yet read 0.00% (0); generated, read and passed 0.00% (0); read, not counted (reflection-declared: its generated text or membership changed since; a new read counts) 12.04% (19,219); read, not counted (reflection-functions: its generated text or membership changed since; a new read counts) 2.10% (127). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 249 functions not yet done are at 95% similarity or more (0.35 MB); fuzzy match, each function's bytes weighted by its similarity, 94.21%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

A thread edits one class, unit or tool at a time; changes to `include/` say so in the PR title. Each stream's
items are in the follow-ups index, by code.

| Stream | Next |
|---|---|
| Hand matching | The 18 untried minors of the 15-to-19 band ((y)); the lean waves' near misses by `equiv_test.py --any-kind` and the permuter; the twin re-harvest ((n)). Lean batches overlap, large functions by similarity slice |
| Layouts, a class at a time | Names for the placeholder members that hold `reflection-open` ((bm), (bh), (ac), (au), (bi), (bb)); what is left of `reflection-undeclared` ((bl)); #1054's types ((bt)); leftovers ((bp), (bv), (af), (am), (ag), (as), (at), (bd), (bf), (br), (ai), (aj)); the id-table slots ((r)). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The seven minors differing in a value ((q)); the permuter's write-back ((t)); held drafts ((b), (l)); the void-return question ((s)); the harness's reach (B5); the drafts that do not build ((aq)) |
| Readability | The reads' open points ((bn), (bu), (aw)); a re-read after each large layout or generator batch ((bg)); the old-style invokers ((an)); `flatten` ((v)); names through `rename.py` only |
| Tooling | `tu_map.py --function` ((av)); `gen_classes.py` ((bc), (ap)); unchecked relocations (V1, (p), (z), (w)); the model-output screen and compile limits (T2, T6); the kit ((r), lean kit #848); the flaky Windows test ((ae); the s18 cause is fixed, #1229) |
| Port layer, lifter | The port waits for the owner (`docs/PORT_PLAN.md`); readable lifter output (G3) runs beside matching |

Merging `main` into a branch and the checks before a pull request: `CONTRIBUTING.md`; the fast-forward of the
main checkout after a `.claude/` merge: `docs/maintaining.md`.

## Decisions

The owner's, in force: `docs/reference.md`, "Decisions made"; the review's: the follow-ups' `decided.md`; the
coordinator's calls for the owner to confirm: item (al). In brief: only proofs grant tier 2; merges one at a
time on `CLEAN`, no merge queue, the admin bypass stays; the batch tools' default model is `claude-opus-5-5`;
emulator classes B and J strict, G strict but for its narrow version; P1 on hold and the port waiting for the owner; V3 off; standing
ceiling classes for inline-helper statics and guards, a function's own jump tables (2026-12-04) and its own local
statics and guards (2026-12-08), raised by the coordinator only; no API batch jobs in December; one `CStrId` and
the documented-unknown tier (2026-12-05).
