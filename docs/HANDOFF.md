# Handoff: dread-decomp

The current state in one screen, for the next developer, human or AI. Rules and conventions are in
`CLAUDE.md`; the route to a running PC build in `docs/PORT_PLAN.md`; stable facts (repository map,
rebuilding from scratch, key facts about the binary, decisions made, gotchas) in `docs/reference.md`;
history and the index of matching findings in `docs/JOURNAL.md` (entries through 2026-11-22 are in
`docs/JOURNAL_through_2026-11-22.md` since 2026-11-28: a tracked file may not pass 1 MB).

**Who edits this page:** only the session that merges a round of pull requests, after the merge.
Feature branches add a journal entry instead and leave this page alone, so it never conflicts.
Keep it under about 100 lines: anything longer goes to the journal with a link from here.

Target: **Metroid Dread 2.1.0**, `main` build ID `646761F643AFEBB379EDD5E6A5151AF2CEF93DC1`.

## Start here

- **Open work:** `gh pr list` is the source of truth for what is waiting to merge.
- **Next, in order:** `docs/reviews/2026-12-01/followups.md`, the response to the independent review of
  2026-12-01 (#822): decisions, order of work (T1 and its revert audit, then V2 before any new tier-2
  verdict), and the open items of the last session.
- **The headline** (owner, 2026-11-23, #641): matching and clean in form, hand-written with no steering form
  or from a generated family that passed its sampled read (`data/family_reads.csv`). Names are a second figure
  beside it, and inferred names are their own tier, reported apart from names with a source. The metric itself
  is unchanged: readable, matching code, whoever or whatever wrote it (#560; `CLAUDE.md`, "Purpose and
  completion"). `tools/progress.py --quality` prints all of it.
- **What moved since 2026-11-23** (journal, #641 to #711): names and form, through the Message Batches API.
  About 1,700 inferred function names (`tools/name_batch.py`, 2 to 7 cents a landed name) and 759 reflected
  member names in view structs (`tools/member_batch.py`); `data/names.csv` holds 2,107 names. Audits took back
  18 (#685, #694, #708), and a further audit of pool 1 has 48 more to take back on the local branch
  `claude/audit-names-pool1`, with no pull request open on 2026-11-28. Matching through the API
  (`tools/match_batch.py`): 67 matching functions lost a steering form and 6 drafts matched (#691, #700, #702).
  1,138 reflected classes are declared (`tools/gen_classes.py`, #648, #706, #711).
- **The names do not show in the name figure yet:** the loose test needs a function's own name, class and
  members all real, so a named function still fails on a placeholder parameter type, member or global; 10,392
  clean hand-written functions fail on their own placeholder name first (`tools/progress.py --quality`,
  "failing loose, by the first reason").
- **What to match next** (owner, 2026-11-17, #565): the cheapest or most unlocking functions, not the boot
  path. Of the 4,557 `U` functions, a survey on 2026-11-24 found 2,317 never attempted (no draft; 2.86 MB) and
  almost no whole-function family left to generate: what repeats is inlined helpers inside functions. 597 of
  them are ready (every direct callee done). Order: the blockers first (0x71006f4b0c, 0x7100ee1f34,
  0x71000127c8 and 0x7100353be8 are each the one unmatched callee of 15 to 38 functions; three have drafts),
  then first drafts for the ready functions, then one small generator per table for the 15 table-like set-up
  functions of 4,000 bytes or more. Procedure in `.claude/skills/dread-match` and `tools/batch/lean/`.
- **Port: on hold until 95% of the code matches** (#565, `CLAUDE.md`). The compile sweep in CI stays;
  `port/README.md` keeps the boot run for when it resumes.
- The whole game builds with `-fno-strict-aliasing` (#571); `data/unit_flags.csv` lists the 2 units built
  with strict aliasing.
- Every number here names the command that produced it; rerun the command rather than trust the page.

## Where things stand

| Area | State |
|---|---|
| Phases 1-3 (dump, recon, compiler) | **Done.** `docs/recon.md`, `docs/compiler.md` |
| Generators | **In maintenance.** `src/lifted/` 46,443 functions; the lifter's byte mode is at its limit. Their output counts once its family passes a sampled read; the reflection family has failed three (12 of 20 failing, then 6 and 14 of 20 passing; `data/family_reads.csv`), and no other family has been read |
| Hand matching (Phase 4.4) | **In progress.** The cheapest or most unlocking functions over the whole binary (slot families, `tools/hubs.py --ready`, near copies with `tools/nearcopy.py`). Declarations (`tools/decl_check.py`, 2026-11-28): 266 symbols declared in more than one file, 578 extra copies, none conflicting, 1 definition called differently than a declaration says, 834 definitions that name a type differently than their declaration (725 beyond a namespace). Type names defined with different texts (`tools/struct_check.py`): 148 |
| Drafts | **`drafts/INDEX.csv`**, regraded on 2026-11-24 (#710): 235 rows no longer build against today's headers and 295 differ in registers or order only; 11 drafts pass `tools/equiv_test.py` and are held on a declaration that differs from the tree's. The permuter matched 0 of 308 registers-only drafts, so the gain there is in declarations, not longer runs |
| Port: on hold until 95% of the code matches | **On hold** (#565). `docs/PORT_PLAN.md`, `port/README.md`; the compile sweep in CI stays. History of M0 to M2 and the boot runs: the journal |
| Lifted code still in the port (scaffolding; must shrink to zero) | **13,643 semantic lifts, 7.39 MB** linked whole-binary (`build/port/lifted_all14/manifest.json`, lifter round 10, #310); 46,443 byte-identical `src/lifted/` functions beside them. Shrinks only by matching |
| Port, Linux executable | **Boots into gameplay** (journal, 2026-11-09; not rerun since). The Linux workflow runs by hand only: its schedule was removed on 2026-11-12 |
| Windows | **Compile only.** All sources compile with llvm-mingw |

## Progress

<!-- progress:begin -->
Generated by `tools/progress.py --slice boot --handoff` on 2026-11-28 from `data/functions/`; rerun it rather than edit.

| Scope | Functions | Bytes | `O` matching (bytes) | `O`+`m` usable | `U` left |
|---|---|---|---|---|---|
| Whole binary (`L` excluded) | 101,374 | 18.77 MB | **72.00%** (96,115) | 74.74% | 4,557 |
| Boot slice (from `nnMain`, direct calls) | 4,091 | 1.71 MB | **49.64%** (3,228) | 60.54% | 618 |

Done, whole binary (`O`, or `m` that `tools/equiv_test.py` verified equivalent): **72.23%**; 161 of the 594 `m` functions are verified (43,768 bytes).

Completeness, whole binary (`tools/progress.py --quality`): matching and clean in form **22.63%** (12,680 functions; byte-matching, hand-written, no steering form 22.63%, plus generated, read and passed 0.00%); byte-matching but not clean in form yet 49.37% (generated source not yet read 48.81%, hand-written with a steering form 0.56%); identical behaviour with other bytes 0.23% (161 functions, a match for later); functional (same results on every input tried, tier 3) 0.18% (94 functions). Names are a second figure, on the next line.

Names, whole binary (`tools/progress.py --quality`), a second figure beside the headline, not a cut to it: named **0.08%** (82 functions) = own name from a source 0.03% (24) + own name inferred 0.06% (58); a real name in the source only, not counted, 0.00% (0). Of byte-matching, hand-written, no steering form: names loose 0.08% (82 functions), names strict 0.07% (65), per function (596 by file); generated, clean, not yet read 0.00% (0); generated, read and failed (reflection, 2026-11-24) 12.45% (18,915); generated, read and passed 0.00% (0). Names are a floor a tool can see, not a reading.

Near misses, whole binary (`tools/progress.py --fuzzy`): 310 functions not yet done are at 95% similarity or more (0.22 MB); fuzzy match, each function's bytes weighted by its similarity, 76.76%. Closeness, not completion: no threshold uses it.
<!-- progress:end -->

## Direction

The rules and their reasons are in `CLAUDE.md` and `docs/reference.md` ("Decisions made"). In short:
- The metric is readable, matching code, whoever or whatever wrote it (owner, 2026-11-17, #560); the headline
  is matching and clean in form, with names beside it and inferred names as their own tier (owner, 2026-11-23).
- The port waits until 95% of the code matches (owner, 2026-11-17, #565; tiers counted since 2026-11-19).
- Match what is cheapest or unlocks most; a non-match goes to `drafts/`, a registers-only one to `permute.py`.
- Bulk agent runs need no go-ahead when they keep the kit's shape (`tools/batch/README.md`) and pass every gate.

## Workstreams and next steps

Work runs as project threads; a thread edits one class, unit or tool at a time, and changes to `include/` say so
in the PR title. Older per-stream lists are in the journal ("Handoff next-steps snapshot").

| Stream | Files | Branches | Next |
|---|---|---|---|
| Hand matching | `src/<subsystem>/`, `include/` | `claude/<topic>` | The untouched code, in the order under "Start here": the four blockers, first drafts for the 597 ready functions (smallest first: 418 are under 512 bytes), per-table generators for the 15 table-like set-up functions. 56 untouched functions have a matched look-alike (`tools/nearcopy.py`, `gen_clones.py` kinds first). Whole-unit files where local statics must line up (#644). Procedure: `.claude/skills/dread-match`, `tools/batch/lean/` |
| Layouts, a class at a time | that class's sources and its own header | `claude/<topic>` | The 148 type names with differing texts (`tools/struct_check.py`); the string-id members views hold as `UnkStrId`, `UnkStringData*` or `u64` (about 170 member names wait on them, #680; 18 done in #697); unit 1115's registry object (#637); the minimap's 0x138-byte record (unblocks the held draft `fn_7100e51078`); the navmesh. Worked example: `include/game/UnkXParasiteAI.h` (journal, 2026-11-13) |
| Proof and drafts | `drafts/`, `data/equivalence.csv`, `tools/equiv_test.py`, `tools/permute.py` | `claude/<topic>` | Reconcile the declarations that hold 11 equivalent drafts and 8 byte-matching ones out of `src/` (each row of `drafts/INDEX.csv` says what holds it); repair the 235 drafts that no longer build; `promote --functional` for drafts that behave; the 342 matched functions that still have a steering form (`tools/match_batch.py`'s clean pool, or by hand with `tools/objsame.py`) |
| Readability | generators, `data/names.csv` | `claude/<topic>`, `claude/gen-<topic>` | The reflection family has failed three sampled reads; since the third, the allocator interface (#695) and the tunable pair (#711) are named, and it still fails on pointer type getters under `UnkRefl_fn_<addr>` tags, on reflected functions registered through `fn_<addr>` invokers, and on classes not yet declared (1,138 of 2,355 are; member types and nested types hold most of the rest, `gen_classes.py --rule`). The next read must be independent. The compatibility headers `include/base/reflection/UnkReflNames.h` and `UnkReflTypeOf.h` await a sweep of the hand-written sources that still spell the old names. Names: land the pool 1 audit's reverts; a class prefix only where `this`, the virtual table or reflection shows the class (#708); pool 3's unsent remainder; members next, since they make function names self-evident (#694) |
| Tooling | `tools/`, `.github/` | `claude/<topic>` | `src/clones/` on `main` is slightly stale against `gen_clones.py`: a rerun on 2026-11-28 adds one candidate, `fn_710000051c`, and reorders seven blocks (#636, #648); `match_batch.py`'s screen does not refuse an empty struct invented as a member's type yet (#702); `docs/JOURNAL.md` is at 0.79 MB after the split and one naming round's name tables add about 0.5 MB, so `journal_sync.py` needs a way to shorten or roll over before the next such round; subsystem inference from `tu_map.csv`; the 531 `src/game_*` files with no known unit and their 15 local headers |
| Port layer, lifter | `port/`, `tools/port_*.py`, `tools/gen_lift*.py` | `claude/port-<topic>` | **On hold** with the port (`docs/PORT_PLAN.md`) |

Merging: merge `main` into the branch, take `main`'s `data/functions/*.csv`, rerun only the generator you
own, then `tools/check.py --update` (`tools/verify.py --regen <generator>` does both). Before the PR:
no `REGRESSION`, `DUPLICATE` or hand-written `RELOC` lines; `decl_check.py --strict --base origin/main` PASS.
The pull request's description is its journal entry.

## Open decisions for the owner

S1 of the 2026-12-01 review is done: fork pull request workflows need approval for all external contributors
(`docs/maintaining.md`); the dedicated runner account is not adopted. No merge queue: GitHub offers none on a
repository owned by a user account, and the owner keeps the repository where it is and keeps the ruleset's
admin bypass, so merges go one at a time and only when a pull request reports `CLEAN` (`CLAUDE.md`, "Pushing
and merging"). Also decided on 2026-12-01: the user name in history stays (S5), a second runner is allowed but
rarely on (F3), `CLAUDE.md` no longer carries the command list (`docs/commands.md` has it), and the project's
settings turn off the claude.ai connectors and three plugins it does not use; see
`docs/reviews/2026-12-01/followups.md`. Past decisions are in `docs/reference.md`, "Decisions made". Decided on 2026-11-23: the headline
is matching and clean in form, hand-written or from a generated family that passed its sampled read, with
names reported beside it as their own figure; inferred names count as named, as their own tier
(`tools/progress.py` reports both so since #641). Since 2026-11-24 names and matching candidates
also come through the Message Batches API (#665; the owner's go-ahead for matching is quoted in #689); model
output there is only ever a candidate, kept on an independent review (names) or a local byte match (code). The rule freeze of 2026-11-14 ran until
2026-11-28 and has ended.
