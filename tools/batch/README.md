# tools/batch/

The kit behind the parallel agent runs. **`lean/`** was rewritten on 2026-11-12 for the rules made since the
runs of 2026-11-09 to 2026-11-11: the proof tiers (`CLAUDE.md`, "Purpose and completion"), one declaration per shared
symbol, `drafts/`, and who merges. It runs in place from this folder. The kit those runs used (`overnight/`,
one worker per batch of about 30 functions of one unit) was removed on 2026-11-14; it is in git history at
commit `eed157e8`.

## Batches

The hold on bulk runs (owner, 2026-11-11) was lifted on 2026-11-14. A batch needs no go-ahead of its own when
it keeps this shape; anything else (larger functions, another kit, a change to shared headers by workers) is
still the owner's call:
- at most about 100 functions, `U`, 400 bytes or less (the pilot's rate fell above that), drawn from
  `tools/hubs.py --ready` or one class's unit;
- several functions of one unit to a worker (`coord.py wave --per-worker`, 10 by default from `prepare.py`);
- every step of `lean/COORDINATOR.md` after the workers, and every gate of its step 11, green before the pull
  request; the pull request reports matches, API-equivalent dollars per matched KB and the workers' median
  start (`lean/usage.py`) and the declaration counts before and after, which is what the owner reads;
- workers are the `lean-worker` agent (`.claude/agents/lean-worker.md`), Sonnet or Opus, not Fable (owner,
  2026-12-01), and the run stops at its line (`coord.py wave`: 3.00 API-equivalent dollars per matched KB
  once 20 functions have an attempt, unless the owner sets another).

## lean/: the kit

`lean/COORDINATOR.md` is the procedure the coordinating session follows, `lean/worker.md` the brief each
worker gets.

| File | What it does |
|---|---|
| `prepare.py` | builds the queue and each function's context (`context.py`: annotated disassembly and the headers that already declare its symbols; `similar.py`: the reference matches; game-derived, so under `build/lean/`, never committed) |
| `similar.py` | the reference matches of a function: the hand-written functions that already match and are closest to it, of two kinds: alike in code (instructions that line up once registers and constants are taken out) and naming the same callees and globals; and, when `tools/vtables.py` has written its table, a matched function in the same virtual slot (another class's override: the same signature); shown to the worker with their source |
| `coord.py` | hands out jobs (`wave`), records results, then `land` (grade the matches again, check their declarations, stage them) and `file` (every non-match becomes a graded draft under `drafts/`) |
| `try.py` | the short-diff grader a worker uses; it counts the graded runs of a running job against the job's attempt budget, shows how many are left and stops grading when they are spent |
| `declfile.py` | a new file's declarations against the tree (`tools/decl_check.py`'s `file_problems`) |
| `usage.py` | what the workers spent, from their transcripts, each request counted once: the start, the four meters, API-equivalent dollars per matched function and per matched KB, the share on jobs that matched nothing; `coord.py wave` applies the stop line from it |
| `select_large.py` | a size-stratified sample of large boot-path functions |

What changed from the kit the runs used, and why:

| The old kit's rule | Now | Because |
|---|---|---|
| A non-match is deleted, or kept in `src/` as `NON_MATCHING(minor)` on the worker's word | A worker reports `match`, `registers` or `differs`; the coordinator files every non-match in `drafts/`, and only a function that passes `tools/equiv_test.py` enters `src/` without matching | Tier 2 needs the machine test; the test's first run found four real bugs in functions marked minor by hand |
| A close non-match gets another model attempt | A registers-only result gets none: `tools/permute.py` tries it for free, then the machine test judges it | The tiers: a permuter, not model attempts, turns a registers-only difference into a match |
| Barriers, inlining attributes and unions are tools for matching (`tips.md`) | A worker does not add one only to match; `tools/fakematch.py` lists them for the coordinator | Readability outranks a match |
| Copy a declaration, and the copy stays | Copy it with the types its definition has; the coordinator moves copies to unit headers (`tools/decl_plan.py`, `tools/hub_migrate.py`) and CI fails what is left | The runs doubled the copies of declarations in two days |
| The coordinator opens the pull request and does not merge | The coordinator merges its own work on green checks, never with `--admin` | Owner, 2026-11-11 |
| Scripts copied into each worktree's `build/lean/`, with a helper module that was never tracked | Runs in place; nothing to copy | The copies diverged between worktrees |
| A worker gets its function's disassembly and the headers that declare its symbols | Also up to three reference matches: similar functions that already match, with their source (2026-11-14) | The pilot matched 8 of 50; other model-assisted decompilations put similar matched functions in the prompt (`docs/references.md`, "Model-assisted decompilation"); not yet measured here |
| The attempt budget is a line of the brief, and the worker reports its own count | `try.py` counts, shows the attempts left after each run and stops at the budget; the recipe's budget is 3, not 6 (2026-11-14) | In the Mizuchi benchmark half the matches came on the first attempt, and after the third the odds of one were about a quarter. `coord.py stats` now reports the attempt each match came on, so the budget is set from our own runs |

What has been measured (details in `docs/JOURNAL.md`):

- **How to count** (2026-12-01, the transcripts of the runs of 2026-11-10 to 11-14 that are still on disk).
  Claude Code writes a transcript line per content block, each repeating its request's usage; `usage.py`
  summed lines until 2026-12-01, which counted about 1.8 times the real figure (cache reads, writes and
  output alike). Figures below and in the journal that came from it carry that error: a worker of the Sonnet
  run of 2026-11-12 (90 workers) made a median 13 requests, not 24, and read about 1.33 million cached
  tokens, not 2.48 million.
  The "tokens per match" of most batch reports is something else again: the sum of the workers' final
  contexts, as the Agent tool reports them, which measures context and not cost.
- **Where the money goes.** A worker's start (the context of its first request, before it reads anything)
  had a median of 55,000 to 87,000 tokens by run; its last context 99,000 to 116,000. In API-equivalent dollars the
  start, written once and then read by every later request, was 64 to 81% of what the Sonnet runs spent;
  cache writes were 41 to 49% of the dollars, cache reads 31 to 38%, output about 20%. `CLAUDE.md` is about
  5,000 tokens of the start: the rest is the system prompt and the tools a general-purpose subagent inherits,
  every connector and plugin of the account included, which is what `lean-worker` drops.
- **The stop line in dollars.** The Sonnet lean run of 2026-11-14 (19 workers, one function each, 7 matches)
  came to $1.05 a match and $2.84 per matched KB, at 265,000 final-context tokens a match; the 250,000 a
  match the briefs used is therefore about $1 a match, about $3 per matched KB at the sizes this kit takes.
  Old-kit runs: $1.47 a match and $5.01 per KB (Sonnet, 2026-11-12), $4.74 and $8.96 (Fable and Opus,
  2026-11-10). Prices are `tools/name_batch.py`'s; workers run on the subscription, so these are a scale for
  comparing runs and never go in the API ledger.
- Every worker starts at about 100,000 tokens of context, so one-function workers cost two to eight times a
  batch worker per match. Since 2026-11-14 a worker takes several functions of one unit (`--per-worker`):
  about 99,000 to 149,000 tokens per match on the first three batches (2026-11-15), about 100,000 to 250,000
  on the sibling batches (2026-11-17/18), and about 73,000 and 116,000 on the two near-miss batches of
  2026-11-23 (#629, #637).
- 40-function test, 2026-11-12: giving workers the unit headers and the reflected members changed nothing
  (7 of 20 against 8 of 20 matches); about 310,000 Sonnet tokens per match.
- Pilot of 50 ready boot-path functions of 130 to 600 bytes, 2026-11-12: 8 matches, 10 registers-only, about
  736,000 tokens per match. Stay at 400 bytes or less. The step after the workers was not only mechanical:
  of three copied symbols the tools moved one, and three files were edited by hand.
- Permuter spike, 2026-11-12: source reorderings matched 27 of 248 registers-only functions (11%) for an hour
  of CPU and no tokens.
- Functions up to 600 bytes matched at 50 to 70% on the first runs' first pass, larger ones at 10 to 20%; the
  figures behind the larger-function recipes came from 7 to 20 functions each with several things changed at
  once. Treat them as leads, not rates.

The kit's steps after the workers were tried on the pilot's results on 2026-11-12 (the queue, the job prompts,
filing drafts: the same rows the pilot's one-off scripts wrote). The worker brief as rewritten has not been
run by a worker: the first batch that uses it is also its test, and the test of the reference matches and the
attempt cap added on 2026-11-14 (neither has been measured here).

## tips.md

Matching tips the workers collected: source forms that reproduce what Clang 9 does (compare order, store
order, `fmin` against `fminnm`). The tips that steered the compiler with forms the rules rule out (untyped
stores, unions, inlining attributes, barriers) were taken out on 2026-11-14, so a worker no longer spends
attempts on them.

Not here, and never to be tracked: each function's context file and the Ghidra views given to some workers
(game-derived), the objects, the ledgers and per-function results. The journal has the runs' totals.
