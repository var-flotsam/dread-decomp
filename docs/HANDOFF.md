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
  out; read it before starting anything on proofs, relocations or drafts. The queue, nearest first: the
  large-function probe ($50, 4 KB and larger, helpers first; owner, 2026-12-04); `check.py` verifying
  own-jump-table and guard relocations itself (item (p)); the lean kit's fixes, then the next
  similarity-ordered Sonnet wave (item (r)); the three ceiling-held twins 0x7100df63a4, 0x710103693c and
  0x710109f610 under the standing ceiling classes; a small layout job for 0x7100fee9f0; the 13 minors that
  failed on a value, now major, as real bugs (item (q)); the permuter's "move one load" rewrite; a rerun of the
  twin re-harvest (item (n)).
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, inferred names their own tier. The metric itself is readable, matching code, whoever or whatever
  wrote it (#560; `CLAUDE.md`, "Purpose and completion"). `tools/progress.py --quality` prints all of it.
- **Tier 2 is applied** (owner, 2026-12-01; #856, rules 11 since #888): only `equiv_test.py`'s `proved` (walk
  or symbolic proof, cross-checked by the emulator test, which is bounded in memory and time) grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. `tools/progress.py`: 273 of 611 `m` functions
  proved, 67 tested only (`data/functions/`, counted by script: 96,313 `O`, 611 `m`, 351 `M`, 4,098 `U`);
  `data/equivalence.csv` holds 950 rows, all at rules 11 and digest format a2 (counted by script): 273 proved,
  68 tested, 306 `behaves`, 268 `inconclusive`, 35 `fail` (one tested and one `inconclusive` row are library
  functions, status `L`: 0x7101215464, 0x71001323d0). `check.py` was not rerun for this page.
- **What moved since the last round** (#911 to #918; journal): `O` +9 (96,304 to 96,313), proved +9, functional
  +43, `M` 277 to 351 (35 minors relabelled by #918). #911 added `prepare.py --from-src`; its M last-mile pilot
  (#913) matched 2 (one by the permuter) and is parked at $8.22 per matched KB. #912 added per-function limits to
  `equiv_test.py`. Lean wave 1 (#914, similarity-ordered Sonnet) landed 1 match and 3 proved; its 4 byte matches
  held on relocation ceilings landed in #915 and #916 under the owner's new standing approval. #917 landed 48
  held drafts (2 matching, 6 proved, 40 functional) by settling declarations. #918's bounded sweeps: 6 of 304
  unjudged drafts and 4 of 265 unjudged minors `behaves`; 35 minors fail (31 relabelled major there, 4 already
  were), 13 of them on a value. Owner decisions of 2026-12-04 (`docs/reference.md`, "Decisions made"): the
  standing relocation-ceiling classes, no API batch jobs for December, the large-function probe. Earlier
  rounds: the journal and the previous versions of this page.
- **What to match next** (owner, 2026-11-17, #565): the cheapest or most unlocking functions, not the boot
  path: blockers that are the one unmatched callee of many functions, then first drafts for the ready
  functions (`tools/hubs.py --ready`), then one small generator per table for the large table-like set-up
  functions. Since 2026-12-03 (owner) effort goes to the existing drafts and the generated reflection
  families, not small-tier lean batches; for functions of 1 to 4 KB queue by similarity only
  (`prepare.py --order nearest`, #900, #902, #903, #914). Work runs on subscription agents: no API batch tools
  for the rest of December (owner, 2026-12-04). Procedure in `.claude/skills/dread-match` and `tools/batch/lean/`.
- **Port: on hold until 95% of the code matches** (#565, `CLAUDE.md`). The compile sweep in CI stays;
  `port/README.md` keeps the boot run for when it resumes.
- Every number here names the command that produced it; rerun the command rather than trust the page.

## Where things stand

| Area | State |
|---|---|
| Phases 1-3 (dump, recon, compiler) | **Done.** `docs/recon.md`, `docs/compiler.md` |
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Output counts once its family passes a sampled read; the reflection family has failed three (`data/family_reads.csv`), and no other family has been read. Its blockers: `followups.md`, "Reflection blockers" |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,082 drafts** (`drafts/INDEX.csv`, counted by script on 2026-12-04, from 2,136 at the last round; 0x7100079de0, which came back in #886, differs from the original). Since the last round, out: 4 by lean wave 1 (#914: 1 matched, 3 proved; 18 rows refiled closer), its 4 ceiling-held matches (#915, #916), 48 held drafts (#917: 2 matching, 6 proved, 40 functional), 2 functional (#918; 4 more that behave held on `decl_check`). #918 judged the 304 drafts no earlier any-kind sweep had reached (drafts that do not build and registers-or-order drafts skipped, as before); three that need more than 10 GB were left out (`followups.md`, the `equiv_test.py` memory row). What still holds the held drafts: #917's "Still held" and `followups.md`, items (b) and (l) |
| Proofs | Renaming walk and symbolic proof, both by default; seven adversarial review rounds, both proofs held in round 7; the one proof/emulator contradiction was the emulator's (#858). V3 (nightly re-judging, digest a2) is merged (#889) and kept off by the owner (2026-12-03). `equiv_test.py` releases each function's runs once its verdict is recorded (#904) and has per-function limits (#912: `--max-memory-mb`, `--max-seconds-per-function`; a limit verdict is never written); its peak per function is not reduced yet. Open: three proved rows (0x710014d9e8, 0x710021f168, 0x7100eeb498) stop on the cross-check's bound; for 0x710014d9e8 the memory growth is not live Python objects and its cause is not found |
| Port: on hold until 95% of the code matches | **On hold** (#565). `docs/PORT_PLAN.md`, `port/README.md` |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310). Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since) |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-12-04 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.63%** (96,313) | 75.32% | 4,098 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **50.35%** (3,246) | 59.06% | 569 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **73.30%**; 273 of the 611 `m` functions are verified (125,696 bytes); 67 more are tested only (the emulator test alone, tier 3, not done; 20,488 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **18.34%** (10,159 functions; byte-matching, hand-written, no steering form 18.34%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 54.29% (generated source not yet read 48.81%, hand-written with a steering form 5.48%); identical behaviour with other bytes 0.67% (273 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.11% (67 functions); functional (same results on every input tried, tier 3) 0.64% (306 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.07%** (71 functions) = own name from a source 0.03% (25) + own name inferred 0.04% (46); a real name in the source only, not counted, 0.00% (0). Of byte-matching, hand-written, no steering form: names loose 0.07% (71 functions), names strict 0.05% (53), per function (594 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection-declared, 2026-11-30) 2.34% (4,368); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 253 functions not yet done are at 95% similarity or more (0.18 MB); fuzzy match, each function's bytes weighted by its similarity, 78.03%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The large-function probe (4 KB and larger, helpers first, $50); then the next similarity-ordered Sonnet wave once the lean kit's fixes are in (`followups.md`, (r)); the three twins held on the ceiling (0x7100df63a4, 0x710103693c, 0x710109f610) under the standing classes; a rerun of the twin re-harvest; whole-unit files where local statics must line up (#644) |
| Layouts, a class at a time | One layout for `UnkIdMapNode_b0213` and `UnkIdMapValue_b0213`, so 0x7100fee9f0's text without barriers can land (#913); type names with differing texts (`tools/struct_check.py`); the string-id members held as `UnkStrId`; one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The 13 minors #918 found differing in a value, now major: real bugs to fix (`followups.md`, (q)); the permuter's "move one load" rewrite (it matched one of five `order` results in #913); the drafts #917 still holds, by reason; harness reach for the inconclusive rows (coverage and access limits; `followups.md` B5); B and J stay strict; the owner's word on switching V3 on. The drafts that do not build. The unjudged bands are swept and not worth sweeping again (#918) |
| Readability | The reflection family's blockers (`refl_families.py --census`, deterministic since #855) and an independent next read; names through `rename.py` only |
| Tooling | `check.py` verifying own-jump-table and guard relocations itself, so their ceilings become unnecessary (`followups.md`, (p)); the relocations still unchecked (item 4); the lean kit's fixes from #914 (`followups.md`, (r)); `check.py`'s `EQUIV-UNJUDGED` warning (8 minors left with no verdict row after #918, all stopped at a limit; per #918, not rerun here); the IR check of the model-output screen and a memory limit for candidate compiles (T2, T6); the lean kit's findings (#848); the journal rollover is by hand |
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
stay strict, and so does class G apart from its narrow version, approved the same day and done in #888. The
independent review's draft pull request #822 is closed unmerged, its branch kept for reference; review item
P1 stays on hold with the port. The coordinator's call of 2026-12-03, not the owner's: the emulator
cross-check of a proved function is bounded in memory and time, and the row stays `proved` when the bound is
hit (#886); and the nightly re-judge's rule, its second pass at double budget and its cap of 40 rows in a pull request's run (#889; `docs/reference.md`, "Decisions made"), which stays switched off until the owner says. Decided on 2026-12-04 (owner): a standing,
narrow approval to raise relocation ceilings for inline-helper statics and guards and for a function's own jump
tables compared with the original's, run by the coordinator only; no API batch jobs for the rest of December;
the large-function probe; the M last-mile line is parked by its stop rule. Earlier decisions: `docs/reference.md`, "Decisions made".
