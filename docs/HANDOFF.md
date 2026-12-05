# Handoff: dread-decomp

The current state in one screen, for the next developer, human or AI. Rules and conventions are in
`CLAUDE.md`; the route to a running PC build in `docs/PORT_PLAN.md`; stable facts (repository map,
rebuilding from scratch, key facts about the binary, decisions made, gotchas) in `docs/reference.md`;
history and the index of matching findings in `docs/JOURNAL.md` (older entries in
`docs/JOURNAL_through_2026-11-22.md`, `docs/JOURNAL_through_2026-11-24.md` and
`docs/JOURNAL_through_2026-12-02.md`: a tracked file may not pass 1 MB).

**Who edits this page:** only the session that merges a round of pull requests, after the merge.
Feature branches add a journal entry instead and leave this page alone, so it never conflicts.
Keep it under about 100 lines: anything longer goes to the journal with a link from here.

Target: **Metroid Dread 2.1.0**, `main` build ID `646761F643AFEBB379EDD5E6A5151AF2CEF93DC1`.

## Start here

- **Open work:** `gh pr list` is the source of truth for what is waiting to merge.
- **Next, in order:** `docs/reviews/2026-12-01/followups.md`, the response to the independent review of
  2026-12-01 (#822): decisions, the order of work, and the open items. It holds the detail this page leaves
  out; read it before starting anything on proofs, relocations or drafts. **Needs the owner:** 0x710049a664
  (byte-matching, held in `drafts/`: after #940 it has 14 unchecked relocations, 9 to its own local statics and
  their guards, outside the standing class, and 5 to an inline helper's guard); whether `equiv_test.py` may
  ignore the return register of a function declared void (item (s)); the `flatten` attribute on 0x71007a7c40
  (item (v)); 0x7100d54d78, a proved minor that matches but names a file-local class's vtable no tool can
  verify (item (w)); the inline `NoContact()` written out in four files (item (x)); #922's shared-address list
  (345 addresses, 28 shared with a named global; item (p)), unchanged. The queue, nearest first: a worker is
  clearing library-type placeholders for the `reflection-declared` family (branch
  `claude/refl-library-types-20261205`, in progress; an independent read follows); the three other minors of
  `src/game/UnkEnvironmentFade.cpp` (0x7100f98370, 0x7100f98410, 0x7100f990e0) by #939's sibling recipe; the
  minors with 5 to 9 differing instructions, untried by the clue recipes (item (y)); the follow-ups of #922's
  verification (item (p)) and the special members `data/special_copies.csv` cannot take yet (item (z)); the
  permuter's write-back fix (item (t)); the near misses wave 5 filed (0x7100dcc404, 0x7101189e6c,
  0x71008be4e0); the seven minors still failing on a value (item (q)); a header batch naming the id-table slots
  workers met (item (r)); the twin re-harvest's remainder (item (n)). The lean line is parked below `lined`
  0.4871 for 1 to 4 KB functions and large functions are parked as model work (`docs/reference.md`,
  "Decisions made").
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, inferred names their own tier. The metric itself is readable, matching code, whoever or whatever
  wrote it (#560; `CLAUDE.md`, "Purpose and completion"). `tools/progress.py --quality` prints all of it.
- **Tier 2 is applied** (owner, 2026-12-01; #856, rules 11 since #888): only `equiv_test.py`'s `proved` (walk
  or symbolic proof, cross-checked by the emulator test, which is bounded in memory and time) grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. `tools/progress.py`: 256 of 588 `m` functions
  proved, 62 tested only (`data/functions/`, counted by script: 96,364 `O`, 588 `m`, 342 `M`, 1 `W`, 4,079
  `U`); `data/equivalence.csv` holds 918 rows (counted by script): 256 proved, 63 tested, 301 `behaves`, 269
  `inconclusive`, 29 `fail`; 859 at rules 11 (current only through `data/equivalence_kept.csv`) and 59 at rules
  12, digest format a2 (one tested and one `inconclusive` row are library functions, status `L`: 0x7101215464,
  0x71001323d0). `check.py` was not rerun for this page.
- **What moved since the last round** (#934 to #942; journal): `O` +28 (96,336 to 96,364; `tools/progress.py
  --slice boot --handoff`), `m` 610 to 588 and `U` 4,085 to 4,079 (counted by script over `data/functions/`);
  proved 274 to 256 because 18 proved minors now match (their rows pruned); clean in form 18.43% to 18.49%
  (`--quality`). The `O` gain by pull request (their bodies): #934 9 (the permuter's 13 unnatural matches read as
  clues, all 13 matched in natural form, 4 held), #935 8 of 24, #938 2 of 52, #939 3 of 52 (3 more held),
  #936 2, #937 1, #941 3. #937 and #941 landed four held matches on ceilings the coordinator raised under the
  standing approval. #940 and #942: `check.py` verifies references to the `CStrId` and `CFilePathStrId`
  destructors through `data/special_copies.csv`; hand-written unchecked ceilings 12,406 to 12,256, generated
  28,089 to 27,372 (summed by script over `data/reloc_ceiling.csv`). The journal rolled over at 2026-12-02/03.
  Decisions: `docs/reference.md`, "Decisions made". Earlier rounds: the journal and earlier versions of this page.
- **What to match next** (owner, 2026-11-17, #565): the cheapest or most unlocking functions, not the boot
  path (`tools/hubs.py --ready`); since 2026-12-03 (owner) the existing drafts, the minors and the generated
  reflection families, on subscription agents (no API batch tools in December). Procedure in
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
| Drafts | **2,105 drafts** (`drafts/INDEX.csv`, counted by script on 2026-12-05, from 2,111 at the last round); 7 graded `match` and held. Out since the last round: the six #934 matched (0x71007af5cc and 0x71009da234 in #934; 0x7100e911c8 and 0x710035d5c4 in #936; 0x7100b23090 in #937; 0x710112a558 in #941); none in. 0x710049a664 stays a held byte match for the owner (its index note still says 16 unchecked relocations; 14 since #940). What still holds the held drafts: #917's "Still held" and `followups.md`, items (b) and (l) |
| Proofs | Renaming walk and symbolic proof, both by default; seven adversarial review rounds, both proofs held in round 7; the one proof/emulator contradiction was the emulator's (#858). V3 (nightly re-judging, digest a2) is merged (#889) and kept off by the owner (2026-12-03). `equiv_test.py` releases each function's runs once its verdict is recorded (#904) and has per-function limits (#912: `--max-memory-mb`, `--max-seconds-per-function`; a limit verdict is never written); its peak per function is not reduced yet. It models the guard runtime and gives each guard both states (#930, rules 12 for the guarded rows only; `data/equivalence_kept.csv` is the fail-closed list of rules-11 rows that stay current). Open: three proved rows (0x710014d9e8, 0x710021f168, 0x7100eeb498) stop on the cross-check's bound; for 0x710014d9e8 the memory growth is not live Python objects and its cause is not found |
| Port: on hold until 95% of the code matches | **On hold** (#565). `docs/PORT_PLAN.md`, `port/README.md` |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310). Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since) |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-12-05 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.80%** (96,364) | 75.46% | 4,079 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **50.62%** (3,260) | 59.23% | 567 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **73.45%**; 256 of the 588 `m` functions are verified (122,376 bytes); 62 more are tested only (the emulator test alone, tier 3, not done; 19,476 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **18.49%** (10,205 functions; byte-matching, hand-written, no steering form 18.49%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 54.31% (generated source not yet read 48.81%, hand-written with a steering form 5.51%); identical behaviour with other bytes 0.65% (256 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.10% (62 functions); functional (same results on every input tried, tier 3) 0.62% (301 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.07%** (73 functions) = own name from a source 0.03% (25) + own name inferred 0.04% (48); a real name in the source only, not counted, 0.00% (0). Of byte-matching, hand-written, no steering form: names loose 0.07% (73 functions), names strict 0.05% (55), per function (598 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection-declared, 2026-11-30) 2.34% (4,368); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 251 functions not yet done are at 95% similarity or more (0.18 MB); fuzzy match, each function's bytes weighted by its similarity, 78.30%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The minors' last mile by the clue recipes (#934, #935; journal index, "Permuter clues and the minors' last mile"): `UnkEnvironmentFade.cpp`'s three other minors first, then the minors with 5 to 9 differing instructions (untried); the 1-to-4 band is done (8 of 24 on the easiest in #935; 8 of the other 104 in #938 and #939, 5 landed there and 2 in #941). The near misses of the lean waves, by `equiv_test.py --any-kind` and the permuter (0x7100dcc404, 0x7101189e6c, 0x71008be4e0); a rerun of the twin re-harvest; whole-unit files where local statics must line up (#644). The lean line (1 to 4 KB) and the large functions are parked |
| Layouts, a class at a time | A header batch naming the id-table slots the wave-5 workers met (`followups.md`, (r)); type names with differing texts (`tools/struct_check.py`); the string-id members held as `UnkStrId`; one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The seven minors still differing in a value (`followups.md`, (q); #923 fixed six of 13); the permuter's write-back bug on special members ((t); the clue job is done, #934); the owner's word on 0x710049a664 and on the void-return question ((s)); the drafts #917 still holds, by reason; harness reach for the inconclusive rows (coverage and access limits; `followups.md` B5); B and J stay strict; the owner's word on switching V3 on. The drafts that do not build. The unjudged bands are swept and not worth sweeping again (#918) |
| Readability | Library-type placeholders in the `reflection-declared` family (branch `claude/refl-library-types-20261205`, in progress), then an independent read; the family's other blockers (`refl_families.py --census`, deterministic since #855); names through `rename.py` only |
| Tooling | The relocations still unchecked: statics at shared addresses (345 addresses named by several symbols, 28 shared with a named global; `followups.md`, (p)), undecoded own-section tables, local statics (item 4); inline special members beyond the two `data/special_copies.csv` rows ((z)); file-local class vtables ((w)); the kit problems wave 5 met (`followups.md`, (r)); `check.py`'s `EQUIV-UNJUDGED` warning (8 minors left with no verdict row after #918, all stopped at a limit; per #918, not rerun here); the IR check of the model-output screen and a memory limit for candidate compiles (T2, T6); the lean kit's findings (#848); the journal rollover is by hand |
| Port layer, lifter | **On hold** with the port (`docs/PORT_PLAN.md`) |

Merging `main` into a branch and the checks before a pull request: `CONTRIBUTING.md`; the fast-forward of the
main checkout after a `.claude/` merge: `docs/maintaining.md`.

## Decisions

The owner's, in force (detail in `followups.md`, "Decided", and `docs/reference.md`, "Decisions made"): only
proofs grant tier 2 (2026-12-01); merges one at a time on `CLEAN`, no merge queue, the admin bypass stays;
fork workflows need approval (S1); the batch tools' default model is `claude-opus-5-5`, "not Fable" (#875);
any-kind passes recorded as functional (#874); emulator classes B and J strict, G strict apart from its narrow
version (#888); P1 on hold with the port; V3 off; a standing, narrow approval to raise relocation ceilings for
inline-helper statics and guards and for a function's own jump tables, run by the coordinator only
(2026-12-04); no API batch jobs for the rest of December. The coordinator's, within those, on 2026-12-05:
ceilings raised in #925, #926, #928, #937 (0x7100b23090, 4) and #941 (0x7100d55920 and 0x7100d55b80, 4 each;
0x710112a558, 5); the large-function probe and the lean line below `lined` 0.4871 parked; the minors' last
mile triages first and stops at 3 attempts a function or 15 tries in a row without a match (#935); 0x710049a664
held for the owner. No new owner decision in #934 to #942. Earlier decisions: `docs/reference.md`, "Decisions made".
