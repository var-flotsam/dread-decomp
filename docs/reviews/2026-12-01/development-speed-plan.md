# Independent review, 2026-12-01: development-speed plan

How to raise the rate at which the project produces matching, readable code. It comes from the independent
review of commit `1a574c1f` and stands beside `remediation-plan.md` in this folder.

The evidence is of three kinds, and each figure says which: **[history]** computed for this review from all
805 merged pull requests (the function list at every first-parent commit, the files each pull request
changed, `tools/daily.py` run over the whole history); **[journal]** the project's own recorded measurements,
which reach #711 (2026-11-24), so the last week has no entry; **[tree]** counted from the data files at this
commit. The review had no dump, so every step that needs the binary is written as "measure first".

## 1. Where development stands

| Period | Pull requests merged | That gained matches | Matched code gained | What was running |
|---|---|---|---|---|
| 2026-10-15 to 10-22 | 179 | 140 | +10,065 KB | the generators |
| 2026-10-23 to 11-02 | 137 | 65 | +405 KB | first agent fan-outs |
| 2026-11-03 to 11-10 | 53 | 17 | +2,074 KB | the overnight kit |
| 2026-11-11 to 11-17 | 215 | 80 | +852 KB | the lean kit on ready functions |
| 2026-11-18 to 12-01 | 221 | 39 | +181 KB | names, form, declarations |

[history] In the last fourteen days 221 pull requests merged; 39 gained matches, 128 changed sources without
changing what matches, 36 changed only tools. Matched went from 71.37% to 72.33%. Matching and clean in form,
the headline, went from 21.09% to 22.63%.

What the port's gate asks for [tree]: matched plus verified equivalent at 85% is **2.34 MB** away, and all
three tiers at 95% is **4.18 MB** away. At the last fourteen days' pace (13 KB a day) the first is about 180
days off. At the pace of 2026-11-11 to 11-17 (122 KB a day) it is 19.

## 2. Why it slowed

**The productive pool ran out and nothing replaced it.** [journal] Ready, non-float functions of up to 2 KB
matched at 34 to 50% a batch (#506 to #544), and #544 took "the last of" them. The plain pool that followed
matched 10.7% (#567). The latest batch on record matched 4 of 48 at about 572,000 tokens a match (#664).
[tree] The batch shape that needs no go-ahead stops at 400 bytes: 982 functions, 262 KB, 1.4% of code. The
functions of 401 to 4,096 bytes are 3,400 functions, 3.67 MB, 19.6% of code.

**Effort moved to work that does not match code.** [history] 128 of the last 221 pull requests.
[journal] The naming rounds sent 3,332 requests and landed 1,107 names at about 5 cents each; later audits
took 286 names back.

**Finished and nearly finished work is stuck.** [tree] 2,343 undecompiled functions have a draft: 1.95 MB,
10.4% of code. Of them 323 differ in registers or order only, 252 no longer build, 5 are graded as matching
and 19 are held on a declaration. Another 432 functions sit in `src/` as minor non-matches with no passing
verdict (472 KB, 2.5% of code). [journal] The permuter matched 0 of 308 on its last run; the equivalence test
judged 2,007 drafts in #589 and could not decide most of them; drafts that no longer build went from 43 to 235
in one week of header and name changes (#710).

**Every attempt pays a fixed toll.** [journal] A worker starts at about 100,000 tokens of context before it
reads its function, which is why one-function workers cost two to eight times a batch worker per match. 75 of
204 matching requests to the batch API were cut off by the output cap and lost whole. Two ways of counting
tokens on one run differ about 25 times.

**Waiting and merging.** [history] Branches merged `main` into themselves 253 times in fourteen days; in 145
of those merges the branch and `main` had not changed a single file in common. [journal] One self-hosted
runner is the only byte proof for sessions without game files; a check once took 62 minutes with others
queued behind it, and the runner was down on 2026-11-22 and 11-23. Candidate lists go stale within the hour.

## 3. The plan

Seven parts. A to C are the bulk of the gain; D and E make it cheaper; F removes waiting; G moves the
headline. Parts marked "measure first" start with a one-day measurement that decides whether to go on.

### A. Measure output, and give it a budget

**What.** One weekly table, produced by a tool, of: matched KB, clean-in-form points, pull requests by kind
(gained matches, changed source only, tools only), drafts filed and drafts resolved, merges of `main` into
branches, and dollars per matched KB. Then an owner's rule of thumb for the split of sessions between matching
and everything else, held until matched plus verified reaches 85%.

**Why.** The audit of 2026-11-14 found 52 pull requests for 32 functions and asked for "functions matched per
day" to be measured; no such figure appears in the journal afterwards, and the same shape has returned.
`tools/daily.py` already computes two of the columns from history at no cost to `main`; the rest is the
classification this review ran once by hand. Dollars, read from the API's own usage figures, replace two token
counts that disagree.

**How.** Extend `tools/daily.py` (or add a sibling) with the pull-request classification and print it in the
merging session's refresh. The split itself is the owner's call; the table makes it a choice instead of a
drift. **Measure:** the table exists and is in each week's journal entry.

### B. Cash in the inventory

Work that already has text costs less than a new attempt. In order of cost:

| Step | Pool [tree] | Approach | Why |
|---|---|---|---|
| B1 | 5 drafts graded as matching; 16 rows for functions that already match | Promote and prune | Minutes |
| B2 | 11 equivalent and 8 matching drafts held on a declaration | Treat "held on a declaration" as a queue: each row names the declaration, one session clears it with `decl_plan.py` and `hub_migrate.py` | [journal] 43 held drafts landed at once when their headers moved (#590); the near pool "pays off fully only together with the header work" |
| B3 | 252 drafts that no longer build (281 KB, 1.5%) | Group by first compiler error and fix the top causes mechanically; then make header moves and renames carry drafts with them, and have the hosted compile job report how many drafts a pull request breaks | [journal] 305 of 326 once failed for a single reason and 293 built after one fix (#615). Rot is a leak that grows with every rename |
| B4 | 323 registers-or-order drafts (218 KB) and 432 unverified minor functions (472 KB): 3.7% of code together | The renaming proof of the remediation plan (V2): a function that differs only by a consistent renaming of registers is equivalent by construction, in milliseconds, with no emulator. **Measure first** what share are pure renamings | The permuter is spent and the emulator cannot decide most functions; a proof needs neither, and tier 2 was created for exactly this difference |
| B5 | 2,091 drafts that build (1.66 MB, 8.9%) | **Measure first:** a histogram of why the equivalence test "cannot judge", then fix the top two reasons | Functional counts toward the 95% gate. [journal] 111 of 112 inconclusive rows stayed inconclusive under longer runs, so the limit is what the tool can model, not how long it runs |
| B6 | 114 other drafts at 90% or closer (80 KB) | Retry only with something new: `tools/idiom.py` hits, a corrected declaration, or the whole unit in one file | [journal] Near-miss batches were the cheapest matches measured (73,000 and 116,000 tokens), and plain retries are "close to used up" (#637); 7 of 16 near-miss failures needed a whole-unit file |

**Measure:** drafts resolved per week by step, and how many of B4's 755 functions end as proved, matched or
sent back.

### C. Build the next productive pool

**Why.** [journal] Yield follows the pool, not the model or the brief. Every pool started at 45 to 70% and
fell to 10 to 25% once its alike or ready functions were used. The one change that raised yield inside a pool
was the same-slot sibling as the reference: 26% against 10.7%, at 215,000 tokens a match against 525,000
(#570), then 36%, 25% and 26% in the batches that followed.

**How**, in this order:

1. **The four blocker callees** named in the handoff, each the one unmatched callee of 15 to 38 functions.
   They turn about a hundred functions into ready ones, the kind that matched at 34 to 50%. Give each a
   whole-unit file and the strongest session; they are worth more than a batch.
2. **Sibling pools.** Rank virtual-slot families by unmatched bytes among families with a matched member
   (`tools/vtables.py --family`), and batch by family. **Measure first** how many bytes such families hold.
3. **Finish units.** [tree] 475 partly matched units have one or two functions left: 585 KB, 3.1% of code.
   Everything around those functions already matches, so the layouts, callees and neighbours exist, and the
   unit can be kept in one file where its statics need it. Batch by unit, smallest remainder first.
4. **Class batches for the large classes.** [tree] 74 units hold half of all unmatched bytes. A class batch
   writes the class's one header first (from the reflected members and the views that exist), then gives all
   of the class's functions to one worker with a large budget. The evidence for header-first is thin: a pilot
   matched 7 of 19 against 8 of 50, but "at most 3 matches touched the layout", and sharing existing headers
   changed nothing (7 of 20 against 8 of 20). So run it as a comparison, ten units each way with the same size
   profile, and adopt it on a clear difference in matched KB per dollar. Its other effects hold either way: it
   is where the remediation plan's Q6 and Q9 get fixed (`CEmmyAIComponent` has 27 views over 39 functions),
   and it stops drafts rotting because the class's types stop moving.
5. **Helpers first, for large functions.** The survey of 2026-11-24 found that what repeats in the remaining
   code is inlined helpers inside functions. **Measure first:** apply `tools/idiom.py`'s abstraction to the
   undecompiled functions against each other and rank repeated windows by the bytes they cover. If a few dozen
   helpers cover a useful share, write each once as an inline in its header; the large functions then shrink to
   their own logic.

**Measure:** worker match rate and dollars per matched KB, by pool. Stop a pool when it falls under the
plan's stop line twice running, as the kit already does.

### D. A recipe for 512 bytes to 4 KB

This is where the remaining code is, and the kit's standing shape does not reach it.

| Setting | Proposal | Evidence [journal] |
|---|---|---|
| Model | The stronger worker model above 600 bytes; a 30-function pilot of the strongest tier at 2 KB and over | The cheaper model matched 4 of 48 at 600 bytes to 2 KB; the stronger matched 34 to 50% in a good pool. At 2 to 6 KB: 13 of 51, then 0 of 33 |
| Budget | In tokens, scaled to the function's size, visible to the worker; stop when two graded runs bring no improvement | The cap of 3 came from a benchmark of small functions. In #519 the matches came 54, 22, 20 and 5 by attempt: the third attempt still gave a fifth of them |
| Starting text | The function's own draft or the closest lifted draft, where one exists. **Measure first** on 40 functions against starting from the listing | No controlled comparison is recorded. Hand rewrites of lifted-only functions matched 23 of 25 on the first try at about 6,000 tokens each |
| Functions per worker | Three | Six was too many at this size (#664) |
| Placement | The whole unit in one file from the start, for units known to need it | About 40 drafts had this as their cause (#644) |

Then ask the owner to widen the standing shape to what the pilots show: for example "up to 2 KB, from a
sibling or unit pool, with a stop line in dollars per matched KB". Functions over 4 KB (84 functions, 682 KB)
stay with the handoff's plan: one small generator per table for the set-up functions.

### E. Make each attempt cheaper

| Change | Why |
|---|---|
| Run workers as a thin loop on the API with one tool (grade: compile and diff) and the shared prefix cached | The 100,000-token start is general context no worker needs. A cached prefix is billed at 2.5 to 10% of the normal input price, depending on the model, and each call within five minutes keeps it warm. The loop and its tool run on the owner's PC, so nothing leaves it that `match_batch.py` does not already send |
| Fix the output cap in `match_batch.py`: stream with a large cap, and send a cut-off request again automatically | 75 of 204 requests were paid for and lost. Thinking counts toward the cap, so a cap sized for the answer alone is too small |
| Keep single-shot work on the batch API | Half price, and it is where names, members and clean-form rewrites already run at 0.5 to 85 cents an item |
| One unit of cost everywhere: dollars per matched KB, from the API's usage figures | Per-function token counts hide that a 2 KB match is worth five 400-byte ones, and the two token counts in use disagree |
| Keep reference matches at three | About 2,500 tokens each, and about 70% of worker matches came on the first attempt or on the reference's own shape |

Do the remediation plan's batch items (T2, T3, T5, T6) before the first large API run; they are what makes a
bigger run safe to repeat.

### F. Remove the merge and wait tax

1. **Merge `main` only on a conflict.** The handoff tells every branch to merge `main` and re-run the check.
   `tools/lost_matches.py` and the self-hosted check both judge GitHub's merge of the branch into `main`, so a
   branch without conflicts gains nothing from merging first. 145 of the last 253 such merges had no file in
   common with `main`; each cost a round of checks.
2. **One pull request per naming run.** The project found this once already: eleven naming pull requests "all
   conflict in `data/names.csv`" and landed as one (#679). Names and drafts files split by address range (the
   remediation plan's Q8) let parallel batches touch different files.
3. **A second runner**, as `docs/maintaining.md` already describes, set up together with the dedicated account
   of the remediation plan's S1. One runner is one queue and one outage.
4. **Hand out units, not functions.** A coordinator that assigns whole units to sessions makes the unit the
   lock, so two sessions never hold stale lists of the same functions.
5. **One command for the merging session's refresh** (Q8), so the journal, handoff and card stop falling
   behind; the journal is about a hundred pull requests behind today.

**Measure:** merges of `main` per pull request (1.1 in the last fourteen days), and time from push to a
check result.

### G. Move the headline with generators and reads

[journal] 48.81% of code already matches as generated source that the headline does not count. Per point, this
is the cheapest gain in the project.

1. **Read what can pass today.** The reflection functions whose text has no placeholder (8,017 functions, 2.62%
   of code) as a sub-family defined by that rule, and the table and static-initialiser families, which have
   never been read.
2. **Finish the class declarations.** 1,138 of 2,355 reflected classes are declared; member types hold 523 of
   the rest, and the journal's own estimate is a few days for most of them (#638). They are what the reflection
   family (12.45% of code, read and failed on shared pieces) is waiting for, and the same headers feed part C.
3. **A readable mode for short lifted functions.** [tree] 55% of the lifted functions (21,263 of 38,823) are
   five statements or fewer with no jump. Have the lifter fold their register temporaries into expressions on a
   typed `self`, keep only output that is byte-identical, and read the result as a sub-family. The generator
   comes first, as the project's rule has it (a generator is finished by making its output readable); a model
   rewrite is for what it cannot fold.

**Measure:** headline points gained per week from reads, apart from points gained by matching.

## 4. Sequence

| Week | Do | Depends on |
|---|---|---|
| 1 | A (the table). B1, B2, B3. F1, F2, F5. G1. Start C1 (the blockers). The three "measure first" days: B4's share, B5's histogram, C2's census | Remediation steps 0 and 1 run beside it |
| 2 | B4 with the proof. C2 and C3 batches. D's two pilots. E's cap fix. F3 | Remediation V2 (the proof) and T2 to T6 |
| 3 and 4 | Scale whichever pool measured best. The C4 comparison. G2 and G3. Ask the owner to widen the standing batch shape from D's results | The week-2 measurements |

**Targets**, to be corrected by week 1's measurements:
- a week averaging 100 KB of newly matched or verified code a day (the week of 2026-11-11 averaged 122);
- every one of B4's 755 functions decided one way or the other;
- fewer than 20 drafts that do not build, and none added by a merged pull request;
- under 0.3 merges of `main` per pull request;
- the reads of G1 recorded in `data/family_reads.csv`, pass or fail.

## 5. What not to do

- **Do not buy matches with the forms the rules removed.** The overnight kit matched 70% of what it tried at
  about 10,000 tokens a function, with steering forms and with declaration copies doubling in two days.
- **Do not lengthen permuter or equivalence runs.** Both were tried at many times the budget and found
  nothing more.
- **Do not retry single near-miss drafts without new information**, and do not use the cheaper worker model
  above about 600 bytes.
- **Do not count new tier-2 verdicts until the remediation plan's V2 lands.** Part B4 would otherwise add
  "done" on a test known to pass real differences.
- **Do not let speed grow the unchecked set.** The relocation ratchet (V1) should be in place before batches
  scale, so that more matches cannot mean more unverified references.
