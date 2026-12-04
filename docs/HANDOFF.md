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
  out; read it before starting anything on proofs, relocations or drafts. Pick from "Still open" there; the held
  drafts by group (item (b)), the 1,396 drafts the any-kind sweep did not reach (item (i)) and a per-function
  memory bound for `equiv_test.py` are the nearest.
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, inferred names their own tier. The metric itself is readable, matching code, whoever or whatever
  wrote it (#560; `CLAUDE.md`, "Purpose and completion"). `tools/progress.py --quality` prints all of it.
- **Tier 2 is applied** (owner, 2026-12-01; #856, rules 11 since #888): only `equiv_test.py`'s `proved` (walk
  or symbolic proof, cross-checked by the emulator test, which is bounded in memory and time) grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. `tools/progress.py`: 264 of 636 `m` functions
  proved, 66 tested only (`data/functions/`, counted by script: 96,304 `O`, 636 `m`, 277 `M`, 4,156 `U`);
  `data/equivalence.csv` holds 645 rows, all at rules 11 and digest format a2 (counted by script): 264 proved,
  67 tested, 263 `behaves`, 51 `inconclusive` (one tested and one `inconclusive` row are library functions,
  status `L`: 0x7101215464, 0x71001323d0). `check.py` was not rerun for this page.
- **What moved since the last round** (#907 to #909; journal): #907 landed 18 near-copies of matched functions from
  their twins (8,536 bytes, all from the 0.95-and-over band; machine transplants below 0.95 matched none of 180);
  #908 added `fakematch.py --duplicates`, an advisory ranking of repeated statement blocks; #909 landed 53
  drafts as functional (36,356 bytes) after a second any-kind sweep (1,138 drafts judged, 84 `behaves`) and held
  29 by reason. Owner decisions of 2026-12-04 (`docs/reference.md`, "Decisions made"): the lean line is
  reopened in similarity-ordered Sonnet form, its stop line unchanged; the coordinator session moves to Opus from
  the next thread. A per-function memory bound for `equiv_test.py` is in progress; the 300 largest drafts are not
  yet swept. Earlier (#895 to #905; journal): drafts: #898 matched 6 by the permuter (no new
  proof), #901's any-kind sweep landed 70 as functional (every draft up to 452 bytes judged; 1,396 larger not
  reached), #905 landed 41 held drafts (10 proved, 31 functional) by reconciling declarations. Lean runs: lean7
  (#897, small tier: 7 matched, 3 proved) stopped at its stop line, and the owner stopped that line; the 1-4 KB
  pilot (#902 Opus, #903 Sonnet) matched 7 and 1 registers-only (later matched) of 71, 6 in 36 from the
  similarity sample against 1 in 35 at random. Tools: the barrier and `goto` ratchet (#895, Q7 in part), V7,
  the table lock, `pcode_emu` masking, `tools/refresh.py` and the pre-push hook (#896), lean-kit prior drafts,
  verifier hashes and duplicate submissions (#899), `--order nearest` (#900), `equiv_test.py` releases each
  function's runs (#904). Owner decisions of 2026-12-03 and 12-04 (`docs/reference.md`, "Decisions made"): the
  nightly re-judge (#889) stays off; the fall of "clean in form" on 2026-12-01 is expected; no API batch tools
  for the rest of December. Before (#887 to #893): RULES 11 (#888), digest a2 and `tools/equiv_audit.py`
  (#889), 17 proved drafts promoted (#890 to #893). Before (#878 to #886): the `behaves` gate fails closed (#886,
  RULES 10: 146 `behaves` rows became 111, 25 marks went back to minor and 10 functions to `drafts/`; one of the
  10, 0x7100079de0, differs from the original), names resolved for 43 not-judged functions (#884), nine minor
  fails triaged (#885), review items T7, T8, V5, T2 to T6 (most), Q5, `NOTE-STALE` and 14 low items (#879 to
  #883). Earlier: harness faults A, C, E, F, I (#872), any-kind passes recorded as functional (#874), `match_batch.py` defaults
  to `claude-opus-5-5` (#875), rules D and H (#876), the tier policy (#856, #858), B4 (#860, #862).
- **What to match next** (owner, 2026-11-17, #565): the cheapest or most unlocking functions, not the boot
  path: blockers that are the one unmatched callee of many functions, then first drafts for the ready
  functions (`tools/hubs.py --ready`), then one small generator per table for the large table-like set-up
  functions. Since 2026-12-03 (owner) effort goes to the existing drafts and the generated reflection
  families, not small-tier lean batches; for functions of 1 to 4 KB queue by similarity only
  (`prepare.py --order nearest`, #900, #902, #903). Work runs on subscription agents: no API batch tools for
  the rest of December (owner, 2026-12-04). Procedure in `.claude/skills/dread-match` and `tools/batch/lean/`.
- **Port: on hold until 95% of the code matches** (#565, `CLAUDE.md`). The compile sweep in CI stays;
  `port/README.md` keeps the boot run for when it resumes.
- Every number here names the command that produced it; rerun the command rather than trust the page.

## Where things stand

| Area | State |
|---|---|
| Phases 1-3 (dump, recon, compiler) | **Done.** `docs/recon.md`, `docs/compiler.md` |
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Output counts once its family passes a sampled read; the reflection family has failed three (`data/family_reads.csv`), and no other family has been read. Its blockers: `followups.md`, "Reflection blockers" |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,136 drafts** (`drafts/INDEX.csv`, counted by script on 2026-12-04; 0x7100079de0, which came back in #886, differs from the original). Since the last round: 76 filed by lean runs (#897 12, #902 29, #903 35); out: 6 matched (#898), 70 functional (#901), 41 (#905: 10 proved, 31 functional), 15 absorbed by matching twins (#907), 53 functional (#909; 29 more held, each with its reason in the index). #898's regrade found 43 that do not build (2026-12-03). About 32 proved drafts remain held (#898's 42 minus #905's 10, derived, not re-proved); #905 lists every held draft by what holds it (`followups.md`, item (b)). About 300 of the largest drafts have no any-kind verdict yet (item (i)); a per-function memory bound is in progress |
| Proofs | Renaming walk and symbolic proof, both by default; seven adversarial review rounds, both proofs held in round 7; the one proof/emulator contradiction was the emulator's (#858). V3 (nightly re-judging, digest a2) is merged (#889) and kept off by the owner (2026-12-03). `equiv_test.py` releases each function's runs once its verdict is recorded (#904); one function can still hold several GB while judged (no per-function bound yet). Open: three proved rows (0x710014d9e8, 0x710021f168, 0x7100eeb498) stop on the cross-check's bound; for 0x710014d9e8 the memory growth is not live Python objects and its cause is not found |
| Port: on hold until 95% of the code matches | **On hold** (#565). `docs/PORT_PLAN.md`, `port/README.md` |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310). Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since) |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-12-04 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.59%** (96,304) | 75.60% | 4,156 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **50.25%** (3,245) | 61.28% | 580 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **73.22%**; 264 of the 636 `m` functions are verified (118,444 bytes); 66 more are tested only (the emulator test alone, tier 3, not done; 20,084 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **18.32%** (10,153 functions; byte-matching, hand-written, no steering form 18.32%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 54.27% (generated source not yet read 48.81%, hand-written with a steering form 5.46%); identical behaviour with other bytes 0.63% (264 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.11% (66 functions); functional (same results on every input tried, tier 3) 0.51% (263 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.07%** (71 functions) = own name from a source 0.03% (25) + own name inferred 0.04% (46); a real name in the source only, not counted, 0.00% (0). Of byte-matching, hand-written, no steering form: names loose 0.07% (71 functions), names strict 0.05% (53), per function (594 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection-declared, 2026-11-30) 2.34% (4,368); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 256 functions not yet done are at 95% similarity or more (0.18 MB); fuzzy match, each function's bytes weighted by its similarity, 77.96%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The untouched code, in the order under "Start here"; whole-unit files where local statics must line up (#644); near copies (`tools/nearcopy.py`) |
| Layouts, a class at a time | Type names with differing texts (`tools/struct_check.py`); the string-id members held as `UnkStrId`; one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | #888 (RULES 11) did class G's narrow version and four more faults; no new pass. Next, in order: harness reach for the rest of the 233 not judged (coverage and access limits; eight names that need an annotation, `followups.md` B5); the 42 held proved drafts, one at a time (no class batch frees four); B and J stay strict; the owner's word on switching V3 on. The drafts that do not build |
| Readability | The reflection family's blockers (`refl_families.py --census`, deterministic since #855) and an independent next read; names through `rename.py` only |
| Tooling | The relocations still unchecked (`followups.md`, item 4); `check.py`'s `EQUIV-UNJUDGED` warning (257 minors with no verdict row, per `check.py --version 2.1.0` on `main` at #893); the IR check of the model-output screen and a memory limit for candidate compiles (T2, T6); the lean kit's findings (#848); the journal rollover is by hand |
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
hit (#886); and the nightly re-judge's rule, its second pass at double budget and its cap of 40 rows in a pull request's run (#889; `docs/reference.md`, "Decisions made"), which stays switched off until the owner says. Earlier decisions: `docs/reference.md`, "Decisions made".
