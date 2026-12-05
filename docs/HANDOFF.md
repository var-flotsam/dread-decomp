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
  out; read it before starting anything on proofs, relocations or drafts. **Needs the owner:** 0x710049a664
  (byte-matching, held in `drafts/`: its ceiling would cover its own local statics and a destructor, outside the
  standing class); whether `equiv_test.py` may ignore the return register of a function declared void (item
  (s)); the `flatten` attribute on 0x71007a7c40 (item (v)). The queue, nearest first: the follow-ups of #922's
  verification (shared-address statics written as one helper each; item (p)); the permuter's clue job
  (branch `claude/permuter-clues-20261205`, in progress) and its write-back fix (item (t)); the near misses
  wave 5 filed (0x7100dcc404, 0x7101189e6c, 0x71008be4e0) to `equiv_test.py --any-kind` and the permuter; the
  seven minors still failing on a value (item (q)); a header batch naming the id-table slots workers met (item
  (r)); the twin re-harvest's remainder (item (n)). The lean line is parked below `lined` 0.4871 for 1 to 4 KB
  functions and large functions are parked as model work (`docs/reference.md`, "Decisions made").
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, inferred names their own tier. The metric itself is readable, matching code, whoever or whatever
  wrote it (#560; `CLAUDE.md`, "Purpose and completion"). `tools/progress.py --quality` prints all of it.
- **Tier 2 is applied** (owner, 2026-12-01; #856, rules 11 since #888): only `equiv_test.py`'s `proved` (walk
  or symbolic proof, cross-checked by the emulator test, which is bounded in memory and time) grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. `tools/progress.py`: 273 of 611 `m` functions
  proved, 65 tested only (`data/functions/`, counted by script: 96,336 `O`, 610 `m`, 342 `M`, 4,085 `U`);
  `data/equivalence.csv` holds 940 rows (counted by script): 274 proved, 66 tested, 301 `behaves`, 270
  `inconclusive`, 29 `fail`; 879 at rules 11 (current only through `data/equivalence_kept.csv`) and 61 at rules
  12, digest format a2 (one tested and one `inconclusive` row are library functions, status `L`: 0x7101215464,
  0x71001323d0). `check.py` was not rerun for this page.
- **What moved since the last round** (#920 to #932; journal): `O` +23 (96,313 to 96,336), proved 273 to 274,
  functional 306 to 301 (four went back to drafts in #930), `M` 351 to 342, `U` 4,098 to 4,085. #922: `check.py`
  verifies a function's own jump tables and a sound subset of inline-helper statics (`data/inline_statics.csv`;
  a branch naming a local static must record it). Lean waves 2 to 5 (#925, #927, #928, #931): 13 byte matches
  in 140 jobs, and ordering by prior-draft similarity matched nothing in 20; wave 5 ended over the $5.00 stop
  line. #920 and #929 fixed the kit. #924's large-function probe matched nothing, so large functions are parked.
  #930: `equiv_test.py` models the guard runtime (rules 12 for the guarded rows). #932's permuter sweep landed 4
  of 554 tried. #921, #923 and #926 landed seven of the `O` gain (the id maps, two value bugs, the twins).
  Decisions: `docs/reference.md`, "Decisions made". Earlier rounds: the journal and earlier versions of this page.
- **What to match next** (owner, 2026-11-17, #565): the cheapest or most unlocking functions, not the boot
  path: blockers that are the one unmatched callee of many functions, then first drafts for the ready
  functions (`tools/hubs.py --ready`), then one small generator per table for the large table-like set-up
  functions. Since 2026-12-03 (owner) effort goes to the existing drafts and the generated reflection
  families, not small-tier lean batches; for functions of 1 to 4 KB queue by similarity only
  (`prepare.py --order nearest`, #900, #902, #903, #914). Work runs on subscription agents: no API batch tools
  for the rest of December (owner, 2026-12-04). The lean line is parked again below `lined` 0.4871 for 1 to 4 KB
  functions (wave 5, #931). Procedure in `.claude/skills/dread-match` and `tools/batch/lean/`.
- **Port: on hold until 95% of the code matches** (#565, `CLAUDE.md`). The compile sweep in CI stays;
  `port/README.md` keeps the boot run for when it resumes.
- Every number here names the command that produced it; rerun the command rather than trust the page.

## Where things stand

| Area | State |
|---|---|
| Phases 1-3 (dump, recon, compiler) | **Done.** `docs/recon.md`, `docs/compiler.md` |
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Output counts once its family passes a sampled read; the reflection family has failed three (`data/family_reads.csv`), and no other family has been read. Its blockers: `followups.md`, "Reflection blockers" |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,111 drafts** (`drafts/INDEX.csv`, counted by script on 2026-12-05, from 2,082 at the last round). In since the last round: the lean waves' new and closer drafts (#925: 23, #927: 7, #928: 20, #931: 26), the four large-function probe drafts and three helpers (#924), the four functions that lost `behaves` (#930); out: the matches the waves and #926 landed, #932's four. 0x710049a664 is in `drafts/` as a byte match, held for the owner. What still holds the held drafts: #917's "Still held" and `followups.md`, items (b) and (l) |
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
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.74%** (96,336) | 75.43% | 4,085 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **50.40%** (3,249) | 59.22% | 568 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **73.43%**; 274 of the 610 `m` functions are verified (128,104 bytes); 65 more are tested only (the emulator test alone, tier 3, not done; 19,868 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **18.43%** (10,179 functions; byte-matching, hand-written, no steering form 18.43%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 54.31% (generated source not yet read 48.81%, hand-written with a steering form 5.50%); identical behaviour with other bytes 0.68% (274 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.11% (65 functions); functional (same results on every input tried, tier 3) 0.62% (301 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.07%** (71 functions) = own name from a source 0.03% (25) + own name inferred 0.04% (46); a real name in the source only, not counted, 0.00% (0). Of byte-matching, hand-written, no steering form: names loose 0.07% (71 functions), names strict 0.05% (53), per function (594 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection-declared, 2026-11-30) 2.34% (4,368); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 258 functions not yet done are at 95% similarity or more (0.18 MB); fuzzy match, each function's bytes weighted by its similarity, 78.29%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The near misses of the lean waves, by `equiv_test.py --any-kind` and the permuter, not model attempts (0x7100dcc404, 0x7101189e6c, 0x71008be4e0); a rerun of the twin re-harvest; whole-unit files where local statics must line up (#644; four of wave 3's top eight differ only there). The lean line (1 to 4 KB) and the large functions are parked |
| Layouts, a class at a time | A header batch naming the id-table slots the wave-5 workers met (`followups.md`, (r)); type names with differing texts (`tools/struct_check.py`); the string-id members held as `UnkStrId`; one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The seven minors still differing in a value (`followups.md`, (q); #923 fixed six of 13); the permuter's clue job on the 13 unnatural matches of #932 (branch `claude/permuter-clues-20261205`, in progress) and its write-back bug on special members ((t)); the owner's word on 0x710049a664 and on the void-return question ((s)); the drafts #917 still holds, by reason; harness reach for the inconclusive rows (coverage and access limits; `followups.md` B5); B and J stay strict; the owner's word on switching V3 on. The drafts that do not build. The unjudged bands are swept and not worth sweeping again (#918) |
| Readability | The reflection family's blockers (`refl_families.py --census`, deterministic since #855) and an independent next read; names through `rename.py` only |
| Tooling | The relocations still unchecked: statics at shared addresses (345 addresses named by several symbols, 28 shared with a named global; `followups.md`, (p)), undecoded own-section tables, local statics (item 4); the kit problems wave 5 met (`followups.md`, (r)); `check.py`'s `EQUIV-UNJUDGED` warning (8 minors left with no verdict row after #918, all stopped at a limit; per #918, not rerun here); the IR check of the model-output screen and a memory limit for candidate compiles (T2, T6); the lean kit's findings (#848); the journal rollover is by hand |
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
the large-function probe; the M last-mile line is parked by its stop rule. Recorded on 2026-12-05 (the
coordinator's, within those): ceilings raised in #925, #926 and #928; the large-function probe's verdict (parked);
the lean line parked below `lined` 0.4871, with its stop line unchanged; 0x710049a664 held for the owner.
Earlier decisions: `docs/reference.md`, "Decisions made".
