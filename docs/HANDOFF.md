# Handoff: dread-decomp

The current state in one screen, for the next developer, human or AI. Rules and conventions are in
`CLAUDE.md`; the route to a running PC build in `docs/PORT_PLAN.md`; stable facts (repository map,
rebuilding from scratch, key facts about the binary, decisions made, gotchas) in `docs/reference.md`;
history and the index of matching findings in `docs/JOURNAL.md` (older entries in
`docs/JOURNAL_through_2026-11-22.md` and `docs/JOURNAL_through_2026-11-24.md`: a tracked file may not pass 1 MB).

**Who edits this page:** only the session that merges a round of pull requests, after the merge.
Feature branches add a journal entry instead and leave this page alone, so it never conflicts.
Keep it under about 100 lines: anything longer goes to the journal with a link from here.

Target: **Metroid Dread 2.1.0**, `main` build ID `646761F643AFEBB379EDD5E6A5151AF2CEF93DC1`.

## Start here

- **Open work:** `gh pr list` is the source of truth for what is waiting to merge.
- **Next, in order:** `docs/reviews/2026-12-01/followups.md`, the response to the independent review of
  2026-12-01 (#822): decisions, the order of work, and the open items. It holds the detail this page leaves
  out; read it before starting anything on proofs, relocations or drafts.
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, inferred names their own tier. The metric itself is readable, matching code, whoever or whatever
  wrote it (#560; `CLAUDE.md`, "Purpose and completion"). `tools/progress.py --quality` prints all of it.
- **Tier 2 is applied** (owner, 2026-12-01; #856, rules 10 since #886): only `equiv_test.py`'s `proved` (walk
  or symbolic proof, cross-checked by the emulator test, which is bounded in memory and time) grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. `tools/progress.py`: 234 of 605 `m` functions
  proved, 66 tested only (`data/functions/`, counted by script: 605 `m`, 124 `M`, 4,378 `U`);
  `data/equivalence.csv` holds 461 rows, all at rules 10 (counted by script): 234 proved, 67 tested, 111
  `behaves`, 49 `inconclusive` (one tested and one `behaves` row are library functions, status `L`: 0x7101215464,
  0x71001323d0). `check.py --version 2.1.0` counts 606 `m` and 125 `M` (it includes those two) and 257 minors
  with no verdict row.
- **What moved since the last round** (#878 to #886; journal): #886 made the `behaves` gate fail closed (RULES
  10; review item V6): only a rejected mutant is evidence, and `behaves` needs no survivor and at least 4
  rejected mutants, or a small body with every mutant rejected. Every `behaves` row was judged again: 146 became
  111; 25 marks went back to `NON_MATCHING(minor)` and 10 functions back to `drafts/` (35 statuses: `M` to 25
  `m` and 10 `U`); no proved row changed. One of the 10, 0x7100079de0, was found to differ from the original (a
  float of its result is not the original's), so its draft says so and it is not promoted unchanged. The
  cross-check of a proved function is bounded (the coordinator's call, 2026-12-03; one row, 0x710014d9e8, stays
  `proved` with a note). #884 resolved the names behind 43 not-judged functions (none became `behaves`); #885
  triaged nine minor fails (one real difference fixed in 0x710013b0e0, eight faults of the test). Review items
  closed: T7 and T8 (#879), V5 (#880: `fnlist_check.py`), T2 (but its IR check), T3, T5, T6 (but its memory
  limit) (#881), Q5 and `NOTE-STALE` in `check.py` (#883), and 14 low items (#881 to #883). #877 and #878 were
  docs rounds. Earlier (#872 to #876): harness faults A, C, E, F, I fixed (#872); the 71 rules-8 `behaves`
  passes recorded as functional (#874; 25 of those marks went back in #886); rules D and H, RULES 9 (#876);
  `match_batch.py` defaults to `claude-opus-5-5` (#875). Before: #869 to #871 (`abi_facts.py
  --check-result-used` in the `check` job, `permute.py --out DIR`, 13 minors fixed); `equiv_test.py --minor
  --shard` (#865 to #868); 12 more proved drafts placed (#862); `EQUIV-UNJUDGED` (#863); the tier policy (#856,
  #858); B4 (#860).
- **What to match next** (owner, 2026-11-17, #565): the cheapest or most unlocking functions, not the boot
  path: blockers that are the one unmatched callee of many functions, then first drafts for the ready
  functions (`tools/hubs.py --ready`), then one small generator per table for the large table-like set-up
  functions. A lean batch should hand each worker the function's existing draft (#848). Procedure in
  `.claude/skills/dread-match` and `tools/batch/lean/`.
- **Port: on hold until 95% of the code matches** (#565, `CLAUDE.md`). The compile sweep in CI stays;
  `port/README.md` keeps the boot run for when it resumes.
- Every number here names the command that produced it; rerun the command rather than trust the page.

## Where things stand

| Area | State |
|---|---|
| Phases 1-3 (dump, recon, compiler) | **Done.** `docs/recon.md`, `docs/compiler.md` |
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Output counts once its family passes a sampled read; the reflection family has failed three (`data/family_reads.csv`), and no other family has been read. Its blockers: `followups.md`, "Reflection blockers" |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,259 drafts** (`drafts/INDEX.csv`, 2,260 lines with its header; 10 came back from `src/` in #886, and one of them, 0x7100079de0, differs from the original); 35 did not build at the last `tools/drafts.py build-check` (2026-12-02, before #862; not rerun). B4 (#860) promoted 78 proved drafts and #862 12 more; 59 proved drafts remain: 40 need a layout batch, 3 are not ready, 7 have other declaration problems and the 9 sent back in #860 are untouched (each row's note says why) |
| Proofs | Renaming walk and symbolic proof, both by default; seven adversarial review rounds, both proofs held in round 7; the one proof/emulator contradiction was the emulator's (#858). V3 (nightly re-judging) is next (`followups.md`, item 2) |
| Port: on hold until 95% of the code matches | **On hold** (#565). `docs/PORT_PLAN.md`, `port/README.md` |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310). Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since) |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-12-03 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.48%** (96,266) | 75.40% | 4,378 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **50.14%** (3,242) | 60.91% | 606 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **73.02%**; 234 of the 605 `m` functions are verified (102,624 bytes); 66 more are tested only (the emulator test alone, tier 3, not done; 20,084 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **18.22%** (10,117 functions; byte-matching, hand-written, no steering form 18.22%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 54.26% (generated source not yet read 48.81%, hand-written with a steering form 5.45%); identical behaviour with other bytes 0.55% (234 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.11% (66 functions); functional (same results on every input tried, tier 3) 0.17% (110 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.07%** (71 functions) = own name from a source 0.03% (25) + own name inferred 0.04% (46); a real name in the source only, not counted, 0.00% (0). Of byte-matching, hand-written, no steering form: names loose 0.07% (71 functions), names strict 0.05% (53), per function (594 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection-declared, 2026-11-30) 2.34% (4,368); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 268 functions not yet done are at 95% similarity or more (0.18 MB); fuzzy match, each function's bytes weighted by its similarity, 77.80%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The untouched code, in the order under "Start here"; whole-unit files where local statics must line up (#644); near copies (`tools/nearcopy.py`) |
| Layouts, a class at a time | Type names with differing texts (`tools/struct_check.py`); the string-id members held as `UnkStrId`; one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The `behaves` gate fails closed and every `behaves` row is judged again (#886, RULES 10: 111 `behaves` left of 146); D and H are merged (#876); names are resolved for 43 more not-judged functions (#884) and nine minor fails are triaged (#885: eight faults of the test, class G among them). Next, in order: class G's narrow version, approved by the owner on 2026-12-02 (`strcmp`, `strlen`, `memcmp` write nothing; `memcpy`, `memmove`, `memset` write only their destination; being implemented in another pull request); harness reach for the rest of the 233 not judged (coverage and alias limits; eight names that need an annotation, `followups.md` B5); a layout batch for the 40 held proved drafts, the other 19 by hand; B and J stay strict; V3 (nightly re-judging). The drafts that do not build |
| Readability | The reflection family's blockers (`refl_families.py --census`, deterministic since #855) and an independent next read; names through `rename.py` only |
| Tooling | The relocations still unchecked (`followups.md`, item 4); `check.py`'s `EQUIV-UNJUDGED` warning (257 minors with no verdict row, per `check.py --version 2.1.0` on `main` at #886); the IR check of the model-output screen and a memory limit for candidate compiles (T2, T6); the lean kit's findings (#848); the journal rollover is by hand |
| Port layer, lifter | **On hold** with the port (`docs/PORT_PLAN.md`) |

Merging: merge `main` into the branch, take `main`'s `data/functions/*.csv`, rerun only the generator you
own, then `tools/check.py --update` (`tools/verify.py --regen <generator>` does both). Before the PR:
no `REGRESSION`, `DUPLICATE` or hand-written `RELOC` lines; `decl_check.py --strict --base origin/main` PASS.
The pull request's description is its journal entry. After merging anything under `.claude/`, fast-forward
the main checkout (`docs/maintaining.md`).

## Decisions

Decided on 2026-12-01 (detail in `followups.md`, "Decided"): only proofs grant tier 2; no merge queue and the
admin bypass stays, so merges go one at a time on `CLEAN` (`CLAUDE.md`, "Pushing and merging"); fork
workflows need approval (S1); the user name in history stays (S5); a second runner is allowed (F3). S4's deny
rules (#849) and the effort sweep (#853) are done. Decided on 2026-12-02: the batch tools' default model is
not Fable (owner: "not Fable"); `match_batch.py` defaults to `claude-opus-5-5` (#875). The owner approved
recording any-kind passes as functional (#874) and the emulator test's rules D and H (#876); classes B and J
stay strict, and so does class G apart from its narrow version, approved the same day and not yet done
(`strcmp`, `strlen`, `memcmp` write nothing; `memcpy`, `memmove`, `memset` write only their destination). The
independent review's draft pull request #822 is closed unmerged, its branch kept for reference; review item
P1 stays on hold with the port. The coordinator's call of 2026-12-03, not the owner's: the emulator
cross-check of a proved function is bounded in memory and time, and the row stays `proved` when the bound is
hit (#886). Earlier decisions: `docs/reference.md`, "Decisions made".
