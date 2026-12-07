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
  (item (s); the coordinator recommends no); the coordinator's calls of 2026-12-06, to confirm (item (al)). For
  notice: what is left of `flatten` (item (v)); 0x7100d54d78 (item (w)); `NoContact()` in four files (item
  (x)); #922's shared-address list (item (p)). **Workers:** no helper scripts under `build/` (a junction to the
  main checkout's; item (ab)). The queue, nearest first: the fifth read of `reflection-declared` (seed
  2026120605, running on the tree after #1042; its pull request records the verdict; item (bn)); briefs K to O
  (#1043, for the Duet credit ending 2026-12-08; item (bp)); then names for the members that hold
  `reflection-open`, since typed `field_0x..` members free nothing (item (bm); the survey's estimates, largest
  first: `CMovementComponent`/`CollisionHit` about 489, the GUI classes under `CDisplayObject` about 468,
  `CCharClassAIComponent` with `CPerceptionRuleSet::field_0x39` about 346, `CLifeComponent` about 219,
  `CUsableComponent` about 192 with subclasses; items (ac), (bb), (bh)); what is left of `reflection-undeclared`
  (item (bl)); the readers' open point left ((aw)); the allocator class batch (item (am)); the old-style invokers (item (an)); the
  ref-counted hub (item (ag)); the views of `CFunction` (item (af)); the 18 untried minors of the 15-to-19 band (item (y); the 5-to-14 bands are triaged and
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
- **What moved since the last round** (#1030 to #1043; journal): the generators declared more classes, and the
  headline fell from 23.44% to **18.62%**: the fourth read of `reflection-declared` (#1036, seed 2026120604)
  **failed, 18 of 20**, on enums declared without their values and on `CBehavior::status`, so the family's
  9,152 functions no longer count until a read passes (the fifth is running). Fixes: #1039 (`kind`,
  `BehaviorKind`) and #1041 (238 enums with registered values, `data/reflection_enum_values.csv`). Classes
  declared by new generator support: deprecated field lines (#1030), nested enums (#1031), `CAttack`'s layout
  from data with 41 subclasses (#1032), nested reflected classes and the `CTunable*` pairs (#1033), 63 member
  spellings (#1035), enums with values (#1041), classes held by value (#1042). `reflection-undeclared` fell from
  11,560 to **5,052** functions; most went to `reflection-open`, now **7,881**, held by placeholder members
  (`followups.md`, (bl), (bm)). Naming `CAttack::field_0x14` (#1034) freed 8 functions; `CCharClassAttack` and
  `CCharClassWeaponMovement` lost their pads (#1038, #1040) and freed none. `UnkNameHash` became
  `PrecomputedHash` (#1037). The pull requests' check summaries read `O 96405, m 567, M 342, W 1`; the progress
  block below counts `data/functions/` and reads 96,389 `O` (not reconciled for this page).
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
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Output counts once its family passes a sampled read; the reflection family has 12 reads in `data/family_reads.csv`; the latest recorded (2026-12-06, `reflection-declared`, #1036, seed 2026120604, generator commit da4425280f4f) **failed, 18 of 20**; a fifth (seed 2026120605) is running on the tree after #1042 and its pull request records the verdict. Until a read passes `reflection-declared` does not count; the generators changed after #1036 (#1041, #1042). Sub-families (`tools/refl_families.py --version 2.1.0`, 26,216 functions): declared 9,152, open 7,881, functions 135, undeclared 5,052, other 3,996. No other sub-family or family has been read. The next placeholders: `followups.md`, items (ac), (bm) |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,103 drafts** (`drafts/INDEX.csv`, counted by script on 2026-12-06 after #1028, unchanged since #1021; `drafts.py build-check` 2,065 of 2,104 build after #1009, item (aq)); 9 graded `match` and held, among them 0x71005c3160 and 0x71005f5c3c (#957; item (ad)). 0x710049a664 stays a held byte match for the owner (its index note still says 16 unchecked relocations; 14 since #940). What still holds the held drafts: #917's "Still held" and `followups.md`, items (b) and (l) |
| Proofs | Renaming walk and symbolic proof, both by default; seven adversarial review rounds, both proofs held in round 7; the one proof/emulator contradiction was the emulator's (#858). V3 (nightly re-judging, digest a2) is merged (#889) and kept off by the owner (2026-12-03). `equiv_test.py` releases each function's runs once its verdict is recorded (#904) and has per-function limits (#912: `--max-memory-mb`, `--max-seconds-per-function`; a limit verdict is never written); its peak per function is not reduced yet. It models the guard runtime and gives each guard both states (#930, rules 12 for the guarded rows only; `data/equivalence_kept.csv` is the fail-closed list of rules-11 rows that stay current). Open: three proved rows (0x710014d9e8, 0x710021f168, 0x7100eeb498) stop on the cross-check's bound; for 0x710014d9e8 the memory growth is not live Python objects and its cause is not found |
| Port: on hold until 95% of the code matches | **On hold** (#565). `docs/PORT_PLAN.md`, `port/README.md` |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310). Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since) |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-12-06 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.86%** (96,389) | 75.47% | 4,077 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **50.92%** (3,274) | 59.23% | 567 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **73.47%**; 240 of the 565 `m` functions are verified (115,844 bytes); 58 more are tested only (the emulator test alone, tier 3, not done; 18,516 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **18.62%** (10,274 functions; byte-matching, hand-written, no steering form 18.62%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 54.23% (generated source not yet read 48.81%, hand-written with a steering form 5.43%); identical behaviour with other bytes 0.62% (240 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.10% (58 functions); functional (same results on every input tried, tier 3) 0.62% (301 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.08%** (80 functions) = own name from a source 0.03% (26) + own name inferred 0.05% (54); a real name in the source only, not counted, 0.00% (2). Of byte-matching, hand-written, no steering form: names loose 0.08% (82 functions; touching a documented unknown 0.00%, 0), names strict 0.06% (59), per function (595 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection-declared, 2026-12-06) 5.53% (9,152); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 248 functions not yet done are at 95% similarity or more (0.18 MB); fuzzy match, each function's bytes weighted by its similarity, 78.30%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The minors' last mile (journal index, "Permuter clues and the minors' last mile"): the bands of 1 to 14 differing instructions are triaged (#935 to #947, #953) and the three #953 recipes gave 0 of 31 more in #957; left, the 18 untried minors of the 15-to-19 band (`followups.md`, (y)). The near misses of the lean waves, by `equiv_test.py --any-kind` and the permuter (0x7100dcc404, 0x7101189e6c, 0x71008be4e0); a rerun of the twin re-harvest; whole-unit files where local statics must line up (#644). The lean line (1 to 4 KB) and the large functions are parked |
| Layouts, a class at a time | Names for the placeholder members that hold `reflection-open`, not more typed `field_0x..` rows (`followups.md`, (bm), (bh)): `CMovementComponent`'s and `CCameraCtrl`'s placeholder members, `DamageRequest`'s fields, `CCharClassAttack`'s 21 (after the AI-component members they are compared with), `CBaseTriggerComponent`, `CAIAttackComponent` ((ac), (au), (bi)); what is left of `reflection-undeclared` ((bl)), the 59 hand-written `CAttack` subclass layouts and the briefs K to O ((bp)); `CCharClassAIComponent`'s 28 placeholder members ((bb)); the classes `gen_fields.py` still holds back ((bd)); the day's local views ((bf)); `UnkDefaultAllocator` and `UnkSubAllocator` on `IAllocator` ((am)); the pool copies still storing the vtable by hand ((af)); the animtree views and slots ((as)); `ActionInsertRequest`'s leftovers ((at)); a header batch naming the id-table slots the wave-5 workers met ((r)); type names with differing texts (`tools/struct_check.py`); the four ref-counted declarations as one class ((ag)); `CBehaviorTree` and `CActor` ((ai), (aj)); one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The seven minors still differing in a value (`followups.md`, (q); #923 fixed six of 13); the permuter's write-back bug on special members ((t); the clue job is done, #934); the owner's word on own-local-static ceilings (0x710049a664, 0x71005c3160) and on the void-return question ((s)); the drafts #917 still holds, by reason; harness reach for the inconclusive rows (coverage and access limits; `followups.md` B5); B and J stay strict; the owner's word on switching V3 on. The drafts that do not build. The unjudged bands are swept and not worth sweeping again (#918) |
| Readability | `reflection-declared` failed its fourth read (#1036, 18 of 20; fixes #1039 and #1041) and the fifth is running (item (bn)); next, the census's next placeholders (`refl_families.py --census`; `followups.md`, (ac)), the readers' open point left ((aw); (ax) to (ba) settled in #1026, `CBehavior`'s word superseded by #1039), and a re-read after each large layout or generator batch ((bg)); a change to `gen_classes.py` or `refl_families.py` makes the pass stale, so batch such changes ((ap)); the old-style invokers ((an)); `flatten` beyond `GrowAt`'s callers ((v)); names through `rename.py` only |
| Tooling | `tu_map.py --function` rewrites `data/tu_map.csv` ((av)); `gen_classes.py` cannot lay out a subclass registering members in its base's bytes ((bc)); the documented-unknown offset assert in `gen_classes.py` ((ap)); the relocations still unchecked: statics at shared addresses (345 addresses named by several symbols, 28 shared with a named global; `followups.md`, (p)), undecoded own-section tables, local statics (item 4); inline special members beyond the two `data/special_copies.csv` rows ((z)); file-local class vtables ((w)); a generated `refl_FindTyped` specialization resolved to its address ((ad)); a flaky Windows tool test ((ae)); the kit problems wave 5 met (`followups.md`, (r)); `check.py`'s `EQUIV-UNJUDGED` warning (8 minors left with no verdict row after #918, all stopped at a limit; per #918, not rerun here); the IR check of the model-output screen and a memory limit for candidate compiles (T2, T6); the lean kit's findings (#848); the journal rollover is by hand |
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
reach into the name figures is the coordinator's reading, not confirmed). The coordinator's, within those, on
2026-12-05: ceilings raised in #925, #926, #928, #937, #941 and #952 (the journal index); the large-function
probe and the lean line below `lined` 0.4871 parked; the minors' last mile stops at 3 attempts a function or 15
tries in a row (#935); 0x710049a664 and 0x71005c3160 held for the owner. On 2026-12-06 (for the owner to confirm,
`followups.md`, (al)): the tenth documented unknown after a whole-binary search (#991); inferred type names
without the `C` prefix; layout growth of a passed sub-family through data only; merges with `check` skipped
by the workflow's cache rule after confirming the earlier passing run (again #1019, #1020, #1023, #1026);
`verify.py`'s new `gen_fields` step (#1017); the eleventh documented unknown removed by naming the member
(#1020); the renames of #1008 (446 files), #1027 (124) and #1028 (299) as ordinary pull requests; a worker
allowed to edit `tools/gen_clones.py`'s type spellings for #1027. On 2026-12-06, later (the coordinator's, not
the owner's; `followups.md`, (al), calls 12 to 20): generator changes for nested enums, nested `CTunable*`
classes, enum values and classes held by value merged as ordinary pull requests (#1031, #1033, #1041, #1042),
workers authorised to edit the five generator files and one line of `tools/refl_attrs.py`, the no-address
design of #1033, `BehaviorKind` (#1039), merges with `check` skipped on identical inputs (#1036, #1040, #1042),
and briefs K to O. Earlier decisions: `docs/reference.md`, "Decisions made".
