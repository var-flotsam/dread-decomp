# Handoff: dread-decomp

The current state in one screen, for the next developer, human or AI. Rules and conventions are in
`CLAUDE.md`; the route to a running PC build in `docs/PORT_PLAN.md`; stable facts (repository map,
rebuilding from scratch, key facts about the binary, decisions made, gotchas) in `docs/reference.md`;
history and the index of matching findings in `docs/JOURNAL.md` (older entries in
`docs/JOURNAL_through_2026-11-22.md`, `docs/JOURNAL_through_2026-11-24.md`,
`docs/JOURNAL_through_2026-12-02.md`, `docs/JOURNAL_through_2026-12-04.md` and `docs/JOURNAL_through_2026-12-07.md`: a tracked file may not pass 1 MB).

**Who edits this page:** only the session that merges a round of pull requests, after the merge.
Feature branches add a journal entry instead and leave this page alone, so it never conflicts.
Keep it under about 100 lines: anything longer goes to the journal with a link from here.

Target: **Metroid Dread 2.1.0**, `main` build ID `646761F643AFEBB379EDD5E6A5151AF2CEF93DC1`.

## Start here

- **Open work:** `gh pr list` is the source of truth for what is waiting to merge.
- **Second review (2026-12-09), plan in `docs/reviews/2026-12-01/followups.md`:** the proof fixes R2-1 and R2-21
  are merged under rules 13 (#1158), steps 2 and 3 of its plan are merged (#1157, #1159, #1161), and the owner's
  decisions of 2026-12-09 are recorded in `docs/reference.md`, "Decisions made" (#1160). Step 4 is in progress:
  R2-18, R2-17, R2-16's emulator half and R2-4.
- **Next, in order:** `docs/reviews/2026-12-01/followups.md`, the response to the independent review of
  2026-12-01 (#822): decisions, the order of work, and the open items. It holds the detail this page leaves
  out; read it before starting anything on proofs, relocations or drafts. **Needs the owner** (three
  questions, not answered yet): whether the documented-unknown tier reaches the strict and loose name figures,
  the coordinator's reading so far (item (al)); whether `equiv_test.py` may ignore x0 of a void function
  (item (s); the coordinator recommends no); the coordinator's calls of 2026-12-06, to confirm (item (al)).
  Decided 2026-12-08: a function's own local static and its guard, and its own switch value lookup table, are
  standing ceiling classes the coordinator may raise on per-site checks (`docs/reference.md`, "Decisions made"),
  which covers 0x710049a664 (14 unchecked) and 0x71005c3160 (4) (items (p), (ad)). For
  notice: what is left of `flatten` (item (v)); 0x7100d54d78 (item (w)); `NoContact()` in four files (item
  (x)); #922's shared-address list (item (p)). **Workers:** no helper scripts under `build/` (a junction to the
  main checkout's; item (ab)). The queue, nearest first: the generated sources' opening comment and the comment above
  `DREAD_REFL_GETTER_BODY_` (fix in `tools/gen_reflection.py`, in progress as a separate pull request; both the
  fifth and sixth readers flagged it; item (bn), which also holds the `CBehavior::kind` question); a targeted read of the functions #1053's rule change moved,
  which the sixth read's sample did not reach (item (bu)); names for the members that hold `reflection-open`,
  since typed `field_0x..` members free nothing (item (bm); the survey's estimates, which depend on the other
  names in each cluster: `CMovementComponent`/`CollisionHit` about 489, naming `UnkVec3f` freed none (#1058), GUI
  classes under `CDisplayObject` 468, `CCharClassAIComponent` with `CPerceptionRuleSet::field_0x39` 346,
  `CLifeComponent` 219, `CUsableComponent` 192; items (ac), (bb), (bh)); the layout disagreements of #1054, its
  table the worklist (item (bt)); the unreconciled `O` counts (item (bv)); what is left of
  `reflection-undeclared` ((bl)); the readers' open point left ((aw)); the allocator class batch (item (am)); the old-style invokers (item (an)); the
  ref-counted hub (item (ag)); the views of `CFunction` (item (af)); the 18 untried minors of the 15-to-19 band (item (y); the 5-to-14 bands are triaged and
  the lookup-order, not-void and sum-of-squares recipes are spent); `check.py` resolving a generated
  `refl_FindTyped` specialization to its address (0x71005f5f1c, for the held draft 0x71005f5c3c; item (ad)); the GrowAt copies and other
  `flatten` files (item (v)); the follow-ups of #922 (item (p)) and the special members (item (z)); the
  permuter's write-back fix (item (t)); the seven minors failing on a value (item (q)); the id-table slots
  (item (r)); the twin re-harvest's remainder (item (n)). The lean line is parked below `lined` 0.4871 for 1
  to 4 KB functions and large functions are parked as model work (`docs/reference.md`, "Decisions made").
- **Owner decisions pending (this round):** (a) the held byte matches on the string-id table helper with a
  destructor and on template-instance calls (a function's own local statics were approved on 2026-12-08); (b) #1108, the prover's back-edge
  register-permutation rule, which proves no function today (the coordinator recommends not merging it).
  **Candidate jobs:** the `.bss` order of guard statics, per unit; unifying the `CAsset` record layouts deferred in
  #1110; promoting the two unit-210 particle builders that already prove (0x7100171420, 0x71001784c8).
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, inferred names their own tier. The metric itself is readable, matching code, whoever or whatever
  wrote it (#560; `CLAUDE.md`, "Purpose and completion"). `tools/progress.py --quality` prints all of it.
- **Tier 2 is applied** (owner, 2026-12-01; #856, rules 11 since #888): only `equiv_test.py`'s `proved` (walk
  or symbolic proof, cross-checked by the emulator test, which is bounded in memory and time) grants "verified
  equivalent"; an emulator pass alone is `tested`, tier 3. Counted by script over `data/functions/`: 96,701
  `O`, 667 `m`, 342 `M`, 1 `W`, 3,663 `U`; `data/equivalence.csv` holds 997 rows, judged again under rules 13 (#1158): 335 proved, 289
  `behaves`, 55 tested, 37 `inconclusive`, 0 `fail` (the counts of the O/m/M/W/U line above were not redone). `check.py` was not rerun for this page.
- **What moved since the last round** (#1062 to #1113; journal): lean batches F to R landed (never-tried pools
  of functions with their callees done, and near-miss retries); five ceiling rounds of held matches on
  inline-helper statics (#1091, #1095, #1100, #1109, #1112); 27 declaration-held functions (#1113); the unit-210
  particle builders (8 matched, 20 proved); `CUsableComponent` and `CAsset` members. The headline
  matching-and-clean figure went from 24.22% to **26.14%**.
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
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Output counts once its family passes a sampled read; the reflection family has 14 reads in `data/family_reads.csv`; the latest (2026-12-07, `reflection-declared`, #1059, seed 2026120701, generator commit 242fd480a393, the sixth) **passed, 20 of 20** on 9,285 functions, after the fifth (#1044, 20 of 20) and a fail (#1036, 18 of 20). Other readings it gives: 0 of 20 if the generated files' opening comment and the comment above `DREAD_REFL_GETTER_BODY_` count (the fix in `tools/gen_reflection.py` is in progress and makes the pass stale); 19 of 20 if a placeholder anywhere in the source file counts; 2 of 20 if `StringPoolStorage`'s aligned storage counts. None of its 20 functions entered the family through #1053's new lookup (about 121 of 9,285 moved), so a targeted read is open. Sub-families (`tools/refl_families.py --version 2.1.0`, 26,216 functions): declared 9,285, open 7,748, functions 135, undeclared 5,052, other 3,996. No other sub-family or family has been read. The next placeholders: `followups.md`, items (ac), (bm) |
| Hand matching | **In progress.** Declarations and type names: `tools/decl_check.py`, `tools/struct_check.py` |
| Drafts | **2,103 drafts** (`drafts/INDEX.csv`, counted by script on 2026-12-06 after #1028, unchanged since #1021; `drafts.py build-check` 2,065 of 2,104 build after #1009, item (aq)); 9 graded `match` and held, among them 0x71005c3160 and 0x71005f5c3c (#957; item (ad)). 0x710049a664 stays a held byte match for the owner (its index note still says 16 unchecked relocations; 14 since #940). What still holds the held drafts: #917's "Still held" and `followups.md`, items (b) and (l) |
| Proofs | Renaming walk and symbolic proof, both by default; seven adversarial review rounds, both proofs held in round 7; the one proof/emulator contradiction was the emulator's (#858). V3 (nightly re-judging, digest a2) is merged (#889) and kept off by the owner (2026-12-03). `equiv_test.py` releases each function's runs once its verdict is recorded (#904) and has per-function limits (#912: `--max-memory-mb`, `--max-seconds-per-function`; a limit verdict is never written); its peak per function is not reduced yet. It models the guard runtime and gives each guard both states (#930, rules 12 for the guarded rows only; `data/equivalence_kept.csv` is the fail-closed list of rules-11 rows that stay current). Open: 14 proved rows stop on the cross-check's bound (0x710014d9e8 on memory, 13 on time; counted 2026-12-09); for 0x710014d9e8 the memory growth is not live Python objects and its cause is not found |
| Port: on hold until 95% of the code matches | **On hold** (#565). `docs/PORT_PLAN.md`, `port/README.md` |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310). Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since) |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-12-10 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **73.98%** (96,767) | 76.97% | 3,604 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **52.08%** (3,308) | 60.75% | 524 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` proved equivalent): **74.93%**; 335 of the 672 `m` functions are verified (179,276 bytes); 54 more are tested only (the emulator test alone, tier 3, not done; 16,548 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **26.75%** (23,658 functions; byte-matching, hand-written, no steering form 19.73%, plus generated, read and passed 7.02%); byte-matching but not clean in form yet 47.23% (generated source not yet read 41.79%, hand-written with a steering form 5.44%); identical behaviour with other bytes 0.96% (335 functions, proved, a match for later); tested (same instructions, the emulator test alone, tier 3) 0.09% (54 functions); functional (same results on every input tried, tier 3) 0.59% (289 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.08%** (87 functions) = own name from a source 0.03% (26) + own name inferred 0.05% (61); a real name in the source only, not counted, 0.01% (3). Of byte-matching, hand-written, no steering form: names loose 0.09% (90 functions; touching a documented unknown 0.00%, 0), names strict 0.06% (64), per function (596 by file); generated, clean, not yet read 0.00% (0); generated, read and passed 7.02% (13,003). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 323 functions not yet done are at 95% similarity or more (0.23 MB); fuzzy match, each function's bytes weighted by its similarity, 80.70%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Matching pull requests commit the status rows `check.py --update` writes.

| Stream | Next |
|---|---|
| Hand matching | The minors' last mile (journal index, "Permuter clues and the minors' last mile"): the bands of 1 to 14 differing instructions are triaged (#935 to #947, #953) and the three #953 recipes gave 0 of 31 more in #957; left, the 18 untried minors of the 15-to-19 band (`followups.md`, (y)). The near misses of the lean waves, by `equiv_test.py --any-kind` and the permuter (0x7100dcc404, 0x7101189e6c, 0x71008be4e0); a rerun of the twin re-harvest; whole-unit files where local statics must line up (#644). The lean line (1 to 4 KB) and the large functions are parked |
| Layouts, a class at a time | Names for the placeholder members that hold `reflection-open`, not more typed `field_0x..` rows (`followups.md`, (bm), (bh)): `CMovementComponent`'s and `CCameraCtrl`'s placeholder members, `DamageRequest`'s fields, `CCharClassAttack`'s 21 (after the AI-component members they are compared with), `CBaseTriggerComponent`, `CAIAttackComponent` ((ac), (au), (bi)); what is left of `reflection-undeclared` ((bl)), the 59 hand-written `CAttack` subclass layouts ((bp)); the types two files describe differently, #1054's list ((bt)); the placeholder matrix and 2D or 4D vector types about 50 files define for themselves ((br)); `CCharClassAIComponent`'s 28 placeholder members ((bb)); the classes `gen_fields.py` still holds back ((bd)); the day's local views ((bf)); `UnkDefaultAllocator` and `UnkSubAllocator` on `IAllocator` ((am)); the pool copies still storing the vtable by hand ((af)); the animtree views and slots ((as)); `ActionInsertRequest`'s leftovers ((at)); a header batch naming the id-table slots the wave-5 workers met ((r)); type names with differing texts (`tools/struct_check.py`); the four ref-counted declarations as one class ((ag)); `CBehaviorTree` and `CActor` ((ai), (aj)); one shared record type for `UnkIdWords4` (#848). Worked example: `include/game/UnkXParasiteAI.h` |
| Proof and drafts | The seven minors still differing in a value (`followups.md`, (q); #923 fixed six of 13); the permuter's write-back bug on special members ((t); the clue job is done, #934); the owner's word on own-local-static ceilings (0x710049a664, 0x71005c3160) and on the void-return question ((s)); the drafts #917 still holds, by reason; harness reach for the inconclusive rows (coverage and access limits; `followups.md` B5); B and J stay strict; the owner's word on switching V3 on. The drafts that do not build. The unjudged bands are swept and not worth sweeping again (#918) |
| Readability | `reflection-declared` passed its sixth read (#1059, 20 of 20) after the fifth (#1044) and the failed fourth (#1036); next, the census's next placeholders (`refl_families.py --census`; `followups.md`, (ac)), the open points of the fifth and sixth reads ((bn): the generated files' opening comment, in progress; `CBehavior::kind` as a documented unknown), a targeted read of what #1053 moved ((bu)), the readers' open point left ((aw); (ax) to (ba) settled in #1026, `CBehavior`'s word superseded by #1039), and a re-read after each large layout or generator batch ((bg)); a change to `gen_classes.py` or `refl_families.py` makes the pass stale, so batch such changes ((ap)); the old-style invokers ((an)); `flatten` beyond `GrowAt`'s callers ((v)); names through `rename.py` only |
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
`verify.py`'s `gen_fields` step (#1017); the eleventh documented unknown removed by naming the member (#1020);
the renames of #1008, #1027 and #1028 as ordinary pull requests; a worker allowed to edit `tools/gen_clones.py`'s
type spellings (#1027). Later that day (the coordinator's, not the owner's; `followups.md`, (al), calls 12 to
20): generator changes for nested enums, `CTunable*` classes, enum values and classes held by value as ordinary
pull requests (#1031, #1033, #1041, #1042), workers allowed to edit five generator files and one line of
`tools/refl_attrs.py`, #1033's no-address design, `BehaviorKind` (#1039), merges with `check` skipped on identical
inputs (#1036, #1040, #1042), briefs K to O. Of #1046 to #1059 (`followups.md`, (al), calls 21 to 27): #1055 taken
over locally and closed, `UnkVec3f` named `base::math::Vector3` (inferred, #1058), `check` skipped on the final
head of #1046, #1050 and #1053 and for #1059, #1053's rule change as an ordinary pull request followed by a fresh
read, two prose edits under `tools/` (#1058). Earlier decisions: `docs/reference.md`, "Decisions made".
