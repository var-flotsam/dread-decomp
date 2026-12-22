# tools/batch/

The kit behind the parallel agent runs. **`lean/`** was rewritten on 2026-11-12 for the rules made since the
runs of 2026-11-09 to 2026-11-11: the proof tiers (`CLAUDE.md`, "Purpose and completion"), one declaration per shared
symbol, `drafts/`, and who merges. It runs in place from this folder. The kit those runs used (`overnight/`,
one worker per batch of about 30 functions of one unit) was removed on 2026-11-14; it is in git history at
commit `eed157e8`.

## Batches

The hold on bulk runs (owner, 2026-11-11) was lifted on 2026-11-14. A batch needs no go-ahead of its own when
it keeps this shape (the owner's decisions of 2026-12-15 widened it); anything else (another kit, a change by
workers to another unit's header) is the coordinator's call, reported in the pull request:
- any status-`U` functions, ranked by similarity to matched code (`prepare.py --all --order nearest --top N`, or
  a list of your own with `--addrs`), of any unit (functions of 4 KB and more one similarity slice at a time, each with its own stop rule); a function another live run has in its queue is
  left out;
- or the last mile of the majors: functions already in `src/` with status `M`, outside the generated directories,
  each in a file whose other functions all match, no two in one file (`prepare.py --from-src --addrs`;
  `lean/COORDINATOR.md`, step 2). It was parked by the pilot's stop rule (#913) and is unparked since the
  2026-12-15 audit (section 2.11): the pilot's 16 queued jobs that never ran go first. The minors (`m`) are not in
  this shape: a proved one owes its match to the permuter (`tools/permute.py`), and the minors' line, with its own
  recipe and stop rule (`docs/reference.md`, "The minors' last mile"), stays parked (`prepare.py --minors` is the
  owner's call);
- admitted by `prepare.py`: a function with no reference match and a best `lined` score under the line (0.35 by
  default) is kept out (#1184; listed in `build/lean/refused.csv`). The line, `--admit-all`, and topping a short
  queue up from lower in the ranking are the coordinator's call. The default is the record's (26 local run
  folders, 2026-12-10): no-reference functions under 0.30 matched 0 of 113; 0.35 would have lost 3 matches and
  saved 514 graded attempts, 0.50 would have lost 43;
- several functions of one unit to a worker (`coord.py wave --per-worker`, 10 by default from `prepare.py`), and
  one job per unit per wave;
- every step of `lean/COORDINATOR.md` after the workers, and the gates of its step 11 (check.py, lost_matches.py,
  policy_check.py on the tree, and the two declaration and layout gates decision 5 keeps, as CI runs them:
  decl_check.py --conflicts, which fails a conflicting declaration only, and struct_check.py), green before the
  pull request; the body `finish` writes
  reports the matches and what became of the rest, the declarations `hub_migrate.py` left where they are among
  it (a report since decision 5, never a stop). A byte match that needs a steering form lands as `O`, marked for
  cleanup and outside the clean headline (section 2.12; `lean/worker.md`, "Readable first, then the match"). The
  pull request is pushed as soon as the batch is done, without waiting on others;
- workers are the `lean-worker` agent (`.claude/agents/lean-worker.md`), Sonnet or Opus, not Fable (owner,
  2026-12-01). `coord.py wave` prints the run's API-equivalent dollars per matched KB beside a reference line
  ($5.00) as a figure for pacing; it never stops a run (pace by `/usage`);
- the run's worktree is made by `tools/worktree_setup.py` (`lean/COORDINATOR.md`, step 1) and has a real `build/`
  of its own, never a junction to the main checkout's: `drafts.py` resolves paths through `build/`, and a script
  that finds the repository root from its own path under a junctioned `build/` reads and writes the main checkout
  (twice on 2026-12-05: a probe's evidence was void, and a converter changed 164 files there). No helper script of
  a worker or coordinator lives under `build/` either way.

## lean/: the kit

`lean/COORDINATOR.md` is the procedure the coordinating session follows, `lean/worker.md` the brief each
worker gets.

| File | What it does |
|---|---|
| `prepare.py` | builds the queue and each function's context (`context.py`: annotated disassembly and the headers that already declare its symbols; the function's draft from its row, `drafts/index/<address>.csv`, if it has one, as a prior non-matching attempt, at most 6000 characters, unless `--no-prior-drafts`; `similar.py`: the reference matches; game-derived, so under `build/lean/`, never committed); the pool is any status-`U` function in a size band (`--all --min --max`), ranked and cut (`--order nearest --top N`), or an explicit list (`--addrs`: one address per line, or a CSV with an `address` column); orders the queue by size (the default), with `--order nearest` by each function's best `lined` score against a matched hand-written function (the entry's `nearest`), or with `--order given` as the `--addrs` file lists them; leaves out the functions another live run has queued (another worktree's `build/lean/queue.json`); `--ghidra` (off by default) gives each function at most two minutes and goes on without a view it cannot get |
| `similar.py` | the reference matches of a function: the hand-written functions that already match and are closest to it, of two kinds: alike in code (instructions that line up once registers and constants are taken out) and naming the same callees and globals; and, when `tools/vtables.py` has written its table, a matched function in the same virtual slot (another class's override: the same signature); shown to the worker with their source. `Index.search` also returns the best `lined` score of the shortlist before the clean-file filter and the 0.45 floor, which `prepare.py --order nearest` sorts by: in 10,063 recorded attempts it predicted a match with AUC 0.71, against 0.50 for size; among functions of 1 to 4 KB, the top fifth by score matched 49% of the time and the bottom fifth 3% (2026-12-04) |
| `coord.py` | hands out jobs (`wave`: one job per unit at a time; Sonnet first for every function, one Opus retry only for a Sonnet non-match that came close, `retry_at`, 75% by default; a `--model sonnet` run escalates the same way only when prepared with `--escalate-at`/`--escalate-budget`, config.json `escalate`, off unless set; #1184; it prints the spend figure, never a stop), records results (with `--ended`, once every worker has returned, a worker that ended without its result file gets one rebuilt from try.py's count, `RECOVERED`), then `land` (grade the matches again, check their declarations, stage them; refused while a file under `tools/` differs from the commit) and `file` (every non-match becomes a graded draft under `drafts/`, under the worker's unit-named file name; a draft that does not compile is a note, not a failure; a row whose filed grade is not the worker's outcome is printed, and `stats` and `usage.py` report such rows apart from the matched count) |
| `finish.py` | `coord.py finish --all-workers-back`: steps 5 to 11 of `COORDINATOR.md` in one command, each step's full output in a log under `build/lean/finish/` and one line a step on the terminal. Byte matches land first: a draft that does not compile, a proof not reached in ten minutes, an unset read (the file goes back to `drafts/` by itself) or a steering form on an added line (listed in the body) never stops it. It stops where a person must look or where it cannot read a tool's evidence (a non-zero exit, a missing summary line, a failing git command, a step past its one generous time limit), with the log path and the lines to look at, and starts there on the next run; `--from N` runs a step again (no tree fingerprints); no stop can be accepted (`--accept` went on 2026-12-15; any spelling of it exits saying why). What `hub_migrate.py` leaves at step 10 (`LEFT`, `UNDONE`, `SKIP`, `BROKEN`, `ABORT`) is a report in the body, never a stop (the owner's decision 5, 2026-12-15, "split"); step 10 stops on a file other than those `hub_migrate.py` reports writing that changed while it ran. Step 11 runs the gates that keep a byte match honest: `check.py --update`, `lost_matches.py` and `policy_check.py --tree` on the tree step 12 would commit; and the two declaration and layout gates decision 5 keeps, as CI's policy job runs them: `decl_check.py --conflicts` (a symbol newly declared or defined with other types than elsewhere; a copy step 10 left is reported, never failed) and `struct_check.py`; the rest is CI's. A `--write` run of `equiv_test.py` killed at step 8 has `data/equivalence.csv` put back as it was. The last mile's restore touches only a file under `src/` holding the text try.py last graded for its job, once a run; one run at a time (`tools/dread/runlock.py`), never with an edit under `tools/`, uncommitted or committed on the branch since its merge base, or during a merge or rebase; then `build/lean/pr_body.md`, the pull request's description, final as written (`coord.py body` writes it again). The coordinator's own session was about a quarter of a batch's cost, most of it reading those steps' output (#1185). Not a verifier file: it runs `coord.py land` as a command |
| `try.py` | the short-diff grader a worker uses; it counts the graded runs of a running job against the job's attempt budget, shows how many are left and stops grading when they are spent, or sooner when the run sets an early-stop line (`EARLY STOP`: the best after N graded attempts under S%; config.json `early_stop`, off unless set); a text it already graded for that function in the run (comments and whitespace aside) is answered from the earlier result, free |
| `verifiers.py` | the verifier files (try.py, coord.py, `tools/trymatch.py` and every tools/ module they load) and the check on them: `coord.py land` and `finish` refuse while anything under `tools/` differs from the commit checked out, or a commit of the branch changed it since its merge base with `origin/main` (no recorded hashes since 2026-12-15, so a run may merge main: main's changes are then inside the merge base). A pull request may change one together with `src/` or `drafts/`: the split and its `Verifier-Change:` trailer went on 2026-12-15 (A57; #1268 took the check out of CI, #1269 out of the kit) |
| `declfile.py` | a new file's declarations against the tree (`tools/decl_check.py`'s `file_problems`) |
| `outcomes.py` | what the runs' own record (`build/lean/` and set-aside copies of it: `queue.json` and `attempts/`) says about money that buys nothing: matches by `lined` band with and without a reference match, and what each admission line would have kept out; for jobs not matched after 1 or 2 graded attempts, how often they matched later by their best score so far, and what each early-stop line would have saved and lost; Opus retries by the Sonnet best; jobs, matches, match rate and graded attempts per match by model. It is what `prepare.py --admit-lined`, `--early-stop-after/--early-stop-under`, `--retry-at` and `--escalate-at` are set from (#1184) |
| `usage.py` | what the workers spent, from their transcripts, each request counted once, on demand: the start, the four meters, API-equivalent dollars per matched function and per matched KB, the share on jobs that matched nothing, and the matches the figure leaves out (filed as match but not landed, rebuilt but not graded again); `coord.py wave` prints its figure per matched KB. `usage.py session` prices any session's transcript (its subagents' with it) from the branch's start: API-equivalent dollars, the kind of work, and what the tree bought against the base (KB matched, functions read, members and functions named). Nothing is recorded (the cost-line ledger went with the per-PR cost line, 2026-12-15) |
| `select_large.py` | a size-stratified sample of large boot-path functions |

What changed from the kit the runs used, and why:

| The old kit's rule | Now | Because |
|---|---|---|
| A non-match is deleted, or kept in `src/` as `NON_MATCHING(minor)` on the worker's word | A worker reports `match`, `registers` or `differs`; the coordinator files every non-match in `drafts/`, and only a function that `tools/equiv_test.py` proves (`proved`) enters `src/` without matching | Tier 2 needs a proof (owner, 2026-12-01; before, the machine test); the test's first run found four real bugs in functions marked minor by hand |
| A close non-match gets another model attempt | A registers-only result gets none: `tools/permute.py` tries it for free, then the machine test judges it | The tiers: a permuter, not model attempts, turns a registers-only difference into a match |
| Barriers, inlining attributes and unions are tools for matching (`tips.md`) | A worker writes without them first; a function that matches only with a barrier, an inlining attribute or a union around a member lands as `O`, marked `// CLEANUP(steering): ...` and counted outside the clean headline until the form goes; `tools/fakematch.py --cleanup` lists them, padding statics included (2026-12-15, section 2.12; from 2026-11-14 to then the form came out and the function went to `drafts/`) | Readability is the goal, and a byte match that waits a session for a form to come out costs more than a marked one cleaned up later |
| Copy a declaration, and the copy stays | Copy it with the types its definition has; the coordinator moves copies to unit headers (`tools/decl_plan.py`, `tools/hub_migrate.py`) and CI fails what is left | The runs doubled the copies of declarations in two days |
| The coordinator opens the pull request and does not merge | The coordinator merges its own work on green checks, never with `--admin` | Owner, 2026-11-11 |
| Scripts copied into each worktree's `build/lean/`, with a helper module that was never tracked | Runs in place; nothing to copy | The copies diverged between worktrees |
| A worker gets its function's disassembly and the headers that declare its symbols | Also up to three reference matches: similar functions that already match, with their source (2026-11-14) | The pilot matched 8 of 50; other model-assisted decompilations put similar matched functions in the prompt (`docs/references.md`, "Model-assisted decompilation"); not yet measured here |
| The attempt budget is a line of the brief, and the worker reports its own count | `try.py` counts, shows the attempts left after each run and stops at the budget; the recipe's budget is 3, not 6 (2026-11-14) | In the Mizuchi benchmark half the matches came on the first attempt, and after the third the odds of one were about a quarter. `coord.py stats` now reports the attempt each match came on, so the budget is set from our own runs |
| A function's earlier draft reaches its worker only with `prepare.py --drafts` | Every function with a draft row (`drafts/index/<address>.csv`; `drafts/INDEX.csv` until 2026-12-15) gets that draft in its context by default, marked as a non-matching attempt with its difference kind (2026-12-04) | The run of 2026-12-01 queued 98 functions, 94 of which had a draft its worker never saw |
| The grader is whatever the worktree holds | `coord.py land` and `finish` refuse while anything under `tools/` differs from the commit (2026-12-15; from 2026-12-04 the verifier files were hashed at prepare time and every run after a merge of main stopped on it). Until 2026-12-15 a pull request could not change a verifier file together with `src/` or `drafts/` without a `Verifier-Change: <reason>` commit trailer; that went (A57, #1268): the agent that changed a verifier wrote its own trailer | Agents in another project, told to make a check pass, edited the script that ran it |
| Every run of `try.py` builds and counts | The same text (comments and whitespace aside) graded twice for one function in a run is answered from the first result and costs no attempt (2026-12-04) | A resubmitted text spends an attempt and learns nothing |

What has been measured (details in `docs/JOURNAL.md`):

- **How to count** (2026-12-01, from the worker transcripts still on disk: runs on ten days from 2026-11-10
  to 11-29, 1,164 workers). Claude Code writes a transcript line per content block, each repeating its
  request's usage: 1.75 to 2.04 lines a request in the batch runs. `usage.py` summed lines until 2026-12-01, so it counted about
  1.8 times the real figure, cache reads, writes and output alike. Figures in the journal that came from it
  carry that error: a worker of the Sonnet run of 2026-11-12 (90 workers) made a median 13 requests, not 24,
  and read about 1.33 million cached tokens, not 2.48 million. The "tokens per match" of most batch reports is
  a third measure, and the double count does not affect it: the sum of the workers' final contexts as the
  Agent tool reports them, which measures context and not cost. Briefs passed as a file (`groups.jsonl`,
  2026-11-15 to 11-19) are read from the command that printed them.
- **Where the money goes** (API-equivalent dollars at `tools/name_batch.py`'s prices; workers run on the
  subscription, so these compare runs and never go in the API ledger). A worker's start (the context of its
  first request, before it reads anything) had a median of 55,000 to 87,000 tokens by run, about 70,000 in
  every lean run; `CLAUDE.md` is about 5,000 of it, and the rest is the system prompt and the tools a
  general-purpose subagent inherits, every connector and plugin of the account included, which is what
  `lean-worker` drops. Since #832 (2026-12-01) the project's settings also turn off the account's claude.ai
  connectors and three unused plugins for every session, workers included, so the first batch after both
  measures the two together: telling them apart needs a general-purpose agent started beside a wave and its
  first request read from its transcript. The start is written once and then read by every later request:
  - one function a worker, Sonnet (2026-11-12, 11-14): the start was 64 and 81% of the dollars, the last
    context about 100,000 to 116,000 tokens after 13 to 15 requests;
  - four to six functions a worker, mostly Opus (2026-11-15 to 11-19, $3,045 of the $3,289 these
    transcripts record): the start was 24 to 40%; contexts grew to a median 136,000 to 288,000 tokens over 28
    to 72 requests, mostly with what workers read through the shell (`cat`, `sed`, `Get-Content`: about
    42 million characters over 759 workers on 11-16/17), the sources they wrote and the grades. Cache reads
    were 39 to 48% of the dollars, output 27 to 32%, cache writes 22 to 34%.
  - Jobs in which nothing matched took 20 to 44% of a lean run's dollars.
  So a smaller start saves the most on one-function workers; with several functions a worker, the context
  each function adds is the larger cost, which argues for fewer functions a worker once the start is small.
- **The first run after #832 and #834** (2026-12-01; 98 functions of 400 bytes or less from `hubs.py --ready`,
  33 `lean-worker` jobs of three functions, Sonnet, budget 3, reference matches and Ghidra views):
  - The start fell from about 70,000 tokens to a median 8,354 (8,090 to 8,393 over the 33 jobs). A
    general-purpose agent started beside the first wave with the prompt "Reply OK" started at 59,428: the
    project settings of #832 took about 10,000 off, `lean-worker` the other 51,000. The starts were 11% of
    the dollars, against 24 to 40% for four to six functions a worker before.
  - A job made a median 19 requests, its last context a median 53,760 tokens. 633 requests for 271 graded
    attempts: 2.3 a graded attempt (median 2.2 by job), not the 1 `worker.md` aims at, because each function
    also costs the reads of its context and Ghidra view, its result file and `declfile.py`, and
    `declfile.py` ran past the shell's 120-second limit in most jobs with a match.
  - $10.39 in all (cache writes 40%, output 39%, cache reads 21%); 17 matches (5.0 KB): $0.61 a match and
    $2.06 per matched KB, below every earlier lean run ($2.84 to $5.07). The stop line did not fire. Jobs
    in which nothing matched took 59% (20 of 33 jobs): with three functions a job more jobs come up empty,
    so this share is not comparable with the 20 to 44% of larger jobs.
  - 94 of the 98 functions already had a draft from an earlier batch (a row of `drafts/INDEX.csv` then), which
    the workers were not given (`prepare.py` counts only queue history as a prior attempt): the run was a second
    pass on functions earlier runs did not match, and its 17% match rate is on that harder set.
- **The stop line in dollars.** Lean runs came to $1.05 to $4.57 a match and $2.84 to $5.07 per matched KB
  (2026-11-14 to 11-19); old-kit runs $1.47 to $11.44 and $5.01 to $15.89. The 250,000 final-context
  tokens a match the briefs used is about $2.70 per matched KB for Sonnet workers and $5.20 to $5.60 for
  Opus ones, since Opus costs twice as much a token. A line of $5.00 per matched KB makes the same call
  as the token line on seven of the nine runs with matches; the other two sat within 6% of a line
  (2026-11-14 at 265,000 tokens a match and $2.84 per KB, 2026-11-19 at 232,000 tokens and $5.07).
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
stores, unions, inlining attributes, barriers) were taken out on 2026-11-14, so a worker writes without them
first; since 2026-12-15 a match that needs a barrier, an inlining attribute or a union around a member lands
marked for cleanup (section 2.12).

Not here, and never to be tracked: each function's context file and the Ghidra views given to some workers
(game-derived), the objects, the ledgers and per-function results. A run's totals are in its pull request's
description (and, for runs before 2026-12-15, in the frozen `docs/JOURNAL.md`).
