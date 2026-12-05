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
  out; read it before starting anything on proofs, relocations or drafts. **Needs the owner** (three
  questions, not answered yet): whether the documented-unknown tier reaches the strict and loose name figures,
  the coordinator's reading so far (item (al)); ceilings for a function's own local statics, 0x710049a664 (14
  unchecked) and 0x71005c3160 (4) (items (p), (ad)); whether `equiv_test.py` may ignore x0 of a void function
  (item (s); the coordinator recommends no). For notice: what is left of `flatten` (item (v)); 0x7100d54d78
  (item (w)); `NoContact()` in four files (item (x)); #922's shared-address list (item (p)). **Workers:** no
  helper scripts under `build/` (a junction to the main checkout's; item (ab)). The queue, nearest first: the
  four shared members the second reflection read failed on (`BlockPool::vtable`, `TypeConverter::from`/`to`,
  `CTypedValue::type`, `CFunction::invoker`; in progress), then the census's next placeholders,
  `CActorComponentDef`'s +0x8 first (item (ac)), then a new read; the ref-counted hub (item (ag)); the views
  of `CFunction` (item (af)); the 18 untried minors of the 15-to-19 band (item (y); the 5-to-14 bands are triaged and
  the lookup-order, not-void and sum-of-squares recipes are spent); `check.py` resolving a generated
  `refl_FindTyped` specialization to its address (0x71005f5f1c, for the held draft 0x71005f5c3c; item (ad)); the GrowAt copies and other
  `flatten` files (item (v)); the follow-ups of #922 (item (p)) and the special members (item (z)); the
  permuter's write-back fix (item (t)); the seven minors failing on a value (item (q)); the id-table slots
  (item (r)); the twin re-harvest's remainder (item (n)). The lean line is parked below `lined` 0.4871 for 1
  to 4 KB functions and large functions are parked as model work (`docs/reference.md`, "Decisions made").
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, inferred names their own tier. The metric itself is readable, matching code, whoever or whatever
  wrote it (#560; `CLAUDE.md`, "Purpose and completion"). `tools/progress.py --quality` prints all of it.
- **Tier 2 is applied** (owner, 2026-12-01; #856, rules 11 since #888): only `equiv_test.py`'s `proved` (walk
  or symbolic proof, cross-checked by the emulator test, which is bounded in memory and time) grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. Counted by script over `data/functions/`: 96,389
  `O`, 565 `m`, 342 `M`, 1 `W`, 4,077 `U`; `data/equivalence.csv` holds 895 rows: 240 proved, 59 tested, 301
  `behaves`, 266 `inconclusive`, 29 `fail` (digest a2; rules 11 rows current only through
  `data/equivalence_kept.csv`). `check.py` was not rerun for this page.
- **What moved since the last round** (#956, #959 to #964; journal): no status changed (`O` 96,389, `m` 565,
  `U` 4,077, as before; their check lines say "no status change"). #956 removed `UnkStrId`: one `CStrId` with
  two move forms keeps every match (owner, below). Layouts and names, no byte change: `CActorComponent`'s
  0x10 to 0x2c (#959, and `gen_classes.py` aligns a derived class's leading pad instead of keeping the base's
  tail pad), `CBehavior`'s parent weak handle, tree and entity (#961, #963), `CCharClassComponent`'s
  `ComponentFunction` table and one layout for its message (#962). #960 added the documented-unknown tier
  (`data/documented_unknowns.csv`, three rows, `tools/documented_unknowns.py --check` in the policy job).
  Together they moved `reflection-declared` from 2,060 to 5,832 functions (`refl_families.py --census`).
  The second reflection read of 2026-12-05 failed, 3 of 20 (#964; item (ac)). Earlier rounds: the journal.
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
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Output counts once its family passes a sampled read; the reflection family has seven reads in `data/family_reads.csv`, the latest (2026-12-05, second, `reflection-declared`) failed with 3 of 20 passing; no other family has been read. Its blockers: `followups.md`, item (ac) |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,103 drafts** (`drafts/INDEX.csv`, counted by script on 2026-12-05 after #964, unchanged since the last round); 9 graded `match` and held, among them 0x71005c3160 and 0x71005f5c3c (#957; item (ad)). 0x710049a664 stays a held byte match for the owner (its index note still says 16 unchecked relocations; 14 since #940). What still holds the held drafts: #917's "Still held" and `followups.md`, items (b) and (l) |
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
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.86%** (96,389) | 75.47% | 4,077 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **50.92%** (3,274) | 59.23% | 567 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **73.47%**; 240 of the 565 `m` functions are verified (115,844 bytes); 58 more are tested only (the emulator test alone, tier 3, not done; 18,516 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **18.56%** (10,236 functions; byte-matching, hand-written, no steering form 18.56%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 54.30% (generated source not yet read 48.81%, hand-written with a steering form 5.49%); identical behaviour with other bytes 0.62% (240 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.10% (58 functions); functional (same results on every input tried, tier 3) 0.62% (301 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.07%** (76 functions) = own name from a source 0.03% (25) + own name inferred 0.04% (51); a real name in the source only, not counted, 0.00% (2). Of byte-matching, hand-written, no steering form: names loose 0.07% (78 functions; touching a documented unknown 0.00%, 0), names strict 0.05% (56), per function (595 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection-declared, 2026-12-05) 3.93% (5,832); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 248 functions not yet done are at 95% similarity or more (0.18 MB); fuzzy match, each function's bytes weighted by its similarity, 78.30%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The minors' last mile (journal index, "Permuter clues and the minors' last mile"): the bands of 1 to 14 differing instructions are triaged (#935 to #947, #953) and the three #953 recipes gave 0 of 31 more in #957; left, the 18 untried minors of the 15-to-19 band (`followups.md`, (y)). The near misses of the lean waves, by `equiv_test.py --any-kind` and the permuter (0x7100dcc404, 0x7101189e6c, 0x71008be4e0); a rerun of the twin re-harvest; whole-unit files where local statics must line up (#644). The lean line (1 to 4 KB) and the large functions are parked |
| Layouts, a class at a time | A header batch naming the id-table slots the wave-5 workers met (`followups.md`, (r)); type names with differing texts (`tools/struct_check.py`); the four ref-counted declarations as one class, a hub migration ((ag)); `CActorComponentDef`, `CBehaviorTree` and `CActor` ((ah) to (aj)); copies of the pool layouts and the views of `CFunction` ((af)); one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The seven minors still differing in a value (`followups.md`, (q); #923 fixed six of 13); the permuter's write-back bug on special members ((t); the clue job is done, #934); the owner's word on own-local-static ceilings (0x710049a664, 0x71005c3160) and on the void-return question ((s)); the drafts #917 still holds, by reason; harness reach for the inconclusive rows (coverage and access limits; `followups.md` B5); B and J stay strict; the owner's word on switching V3 on. The drafts that do not build. The unjudged bands are swept and not worth sweeping again (#918) |
| Readability | The four shared members the second read failed on (in progress), then the census's next placeholders (`refl_families.py --census`; `followups.md`, (ac)), then an independent read once those are clean; `flatten` beyond `GrowAt`'s callers ((v)); names through `rename.py` only |
| Tooling | The relocations still unchecked: statics at shared addresses (345 addresses named by several symbols, 28 shared with a named global; `followups.md`, (p)), undecoded own-section tables, local statics (item 4); inline special members beyond the two `data/special_copies.csv` rows ((z)); file-local class vtables ((w)); a generated `refl_FindTyped` specialization resolved to its address ((ad)); a flaky Windows tool test ((ae)); the kit problems wave 5 met (`followups.md`, (r)); `check.py`'s `EQUIV-UNJUDGED` warning (8 minors left with no verdict row after #918, all stopped at a limit; per #918, not rerun here); the IR check of the model-output screen and a memory limit for candidate compiles (T2, T6); the lean kit's findings (#848); the journal rollover is by hand |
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
(2026-12-04); no API batch jobs for the rest of December; on 2026-12-05 "Merge #956, and yes to the
documented unknown tier" (one `CStrId`, replacing the 2026-12-01 decision to keep `UnkStrId`; the tier's
reach into the name figures is the coordinator's reading, not confirmed). The coordinator's, within those, on 2026-12-05:
ceilings raised in #925, #926, #928, #937 (0x7100b23090, 4), #941 (0x7100d55920 and 0x7100d55b80, 4 each;
0x710112a558, 5) and #952 (0x7100f8e1ac, 12); the large-function probe and the lean line below `lined` 0.4871
parked; the minors' last mile triages first and stops at 3 attempts a function or 15 tries in a row without a
match (#935); 0x710049a664 and 0x71005c3160 held for the owner. Earlier decisions: `docs/reference.md`, "Decisions made".
