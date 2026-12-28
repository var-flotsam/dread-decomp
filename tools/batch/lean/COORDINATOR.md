# Lean run: the coordinator's procedure

You coordinate one batch: worker agents that each take several functions of one unit, then the steps that turn
their results into a pull request. A batch that keeps the shape in `tools/batch/README.md` ("Batches") needs no
go-ahead of its own since 2026-11-14; anything outside that shape is the coordinator's call, reported in
the pull request (`docs/maintaining.md`, "The coordinator's practice"). `CLAUDE.md`'s hard rules apply
throughout. Your own context is a cost too: don't read files you don't need, don't echo outputs back.

The kit runs in place from `tools/batch/lean/`; everything it writes is under `build/lean/` of the run's
worktree. `PY` below stands for `.venv/Scripts/python`; type that path in each command, never a `PY=` variable:
the allow rules in `.claude/settings.json` spell the interpreter by that literal path, so a command that starts
with a variable matches none of them and asks for approval, and an unattended run stops there.

## Setup (once; stop and report if a step fails)

1. A worktree of its own from `origin/main`: in the main checkout,
   `python tools/worktree_setup.py ../dread-decomp-<run> --new claude/<run>-<YYYYMMDD> --oracle` (the venv,
   `orig/`, the function bounds and the Ghidra export, the caches `tools/equiv_test.py` needs; it grades one
   known match as proof). Its `build/` is a real folder of its own: never replace it with a junction to the main
   checkout's `build/` (`drafts.py` resolves paths through it, and a run would read and write the main checkout's
   files). Work only in that worktree from here on.
2. The queue. `PY tools/batch/lean/prepare.py --all --order nearest --top 100` is a batch: the 100 status-`U`
   functions most like a matched hand-written one, of any unit, sized from `--min` (24) to `--max` bytes
   (2000; 0 for no bound; larger functions open one similarity slice at a time, each with its own stop rule), ranked by the best `lined` score `similar.py` finds (recorded in each queue entry as
   `nearest`; the owner's decision of 2026-12-15: any U function, ranked by similarity, no unit or class of its own
   and no 400-byte shape). `--addrs FILE` takes a list instead (one hex address per line, or a CSV with an
   `address` column, such as a ranking's output), and `--sample N` a seeded sample. The tiered recipe
   (`coord.py`'s docstring): Sonnet first for every function, one Opus retry only for a Sonnet non-match whose
   best reached `--retry-at`, 75% by default; `--per-worker K`, 10 by default, puts up to K functions of one unit
   in a worker's job. `--model X --budget N` gives every function one job on one model instead, with no retry
   unless `--escalate-at` (with `--escalate-budget`) is given. The default order, `--order size`, puts small
   functions first; `--order given` keeps the order of the `--addrs` file. `--ghidra` (off by default) saves
   Ghidra's view of each function for its worker, at most two minutes a function; one it cannot get is left out
   with a line, and prepare goes on. A function another live run has in its queue (another worktree's
   `build/lean/queue.json`, while that run has work queued or running, uncommitted changes, or a head not in
   `--base` yet) is left out and counted. What prepare.py writes, and what holds for the run:
   - **Admission** (#1184). A function with no reference match and a best `lined` score under `--admit-lined`
     (0.35 by default) is not queued; `build/lean/refused.csv` lists each, and the last line prepare.py prints
     counts them; config.json records the line (`admission`). The line, `--admit-all` and topping a short queue up
     from further down the ranking are your call. The default is the record's: over 26 local run folders
     (2026-12-10), functions with no reference match and a score under 0.30 matched 0 of 113; a line at 0.35
     would have lost 3 matches and saved 514 graded attempts, one at 0.50 would have lost 43. `PY
     tools/batch/lean/outcomes.py <run folders>` shows what each line would have kept out of the recorded runs.
   - **The early stop.** Off in the code unless set; pass `--early-stop-after 2 --early-stop-under 30` when
     preparing a run: try.py then ends a job whose best after 2 graded attempts is under 30% (`EARLY STOP`).
     Measured over the same 26 folders, that line saves 17% of the graded attempts and loses 18 of 397
     matches; a stop after 1 attempt is not supported (every line there loses far more). Under the tiered
     budgets it binds only where a job's budget is more than 2 (a large function's Sonnet first pass, or a
     `--model X --budget N` run with N over 2). `coord.py stats` counts the jobs it ended (`ended_early`), and
     outcomes.py reports them on rows of their own, so a later measurement is not read off jobs the stop cut
     short.
   - **Escalation in a one-model run** (#1184). The tiered recipe (no `--model`) already runs Sonnet first and
     gives one Opus job only to a Sonnet non-match whose best reached `--retry-at`. A `--model sonnet --budget N`
     run is one job a function and never escalates, unless you pass `--escalate-at S --escalate-budget M` when
     preparing it: a Sonnet job that did not match and whose best graded score (try.py's count, not the
     worker's word) is at least S% then gets one Opus job of M attempts, from its draft. Off unless both are
     given; prepare.py refuses them without `--model sonnet`; config.json records the line (`escalate`). No
     line is chosen yet: set S from outcomes.py's "Retry" table (Sonnet non-matches by best, and how the Opus
     jobs after them did) and its "Models" table (jobs, matches, match rate and graded attempts per match, by
     model; try.py records each job's model in its count). The dollars by model are `usage.py session`'s.
   - **Reference matches** (`--refs N`, default 3). Each function's context ends with the hand-written
     functions that already match and are closest to it (alike in code, or naming the same callees and
     globals), with their source (`similar.py`; `PY
     tools/batch/lean/similar.py <addr>` prints one function's). The last line prepare.py prints says how many
     functions got one.
   - **The attempt budget is a cap.** `try.py` counts a worker's graded runs, shows it how many are left and
     stops grading when they are spent. 3 is the recipe's budget, not the pilot's 6: in the Mizuchi benchmark
     half the matches came on the first attempt, and after the third the odds of one were about a quarter
     (`docs/references.md`, "Model-assisted decompilation").
     `coord.py stats` reports the attempt each match came on: set the next batch's budget from that.
     A text try.py has already graded for a function in this run (comments and whitespace aside) is not
     graded again and costs no attempt (`ALREADY GRADED`, with the earlier result).
   - **Prior drafts, by default.** A function with a draft row (`drafts/index/<address>.csv`) gets that draft's text in its
     context (at most `--prior-draft-chars`, 6000 by default, cut at a line), with its recorded difference
     and similarity, marked as a non-matching attempt to improve on, not a reference; the job prompt says so
     too. `--no-prior-drafts` leaves them out. The last line prepare.py prints says how many got one.
   - **The tools are the commit's.** A run may merge `origin/main` and
     grade with the tools it brings. `coord.py land` and `finish` refuse while anything under `tools/` differs
     from the commit checked out, or a commit of the branch changed it since its merge base with `origin/main`
     (`TOOLS CHANGED`; main's own changes are inside the merge base once merged), so a worker's edit of what grades
     it never lands a match, committed or not. A kit fix found during a run is its own pull request; restore the
     file (`git checkout -- <file>`) to go on.
   - **The last mile** (`--from-src`, with `--addrs`): functions already in `src/` with status `M`, each defined
     in one file outside the generated directories (prepare.py refuses the rest, with a line for each); choose
     files whose other functions all match, since try.py and `land` grade the whole file, and no two in one file.
     The worker edits the file in place (`worker.md`, "A target already in src/"). The M line is an
     ordinary batch in the shape of `tools/batch/README.md`, "Batches", paced by `/usage` like any other, and the
     pilot's jobs that were queued
     and never ran (#913: 16 of its 40) go first. The minors stay parked: `--minors` adds status-`m` functions
     without a `proved` verdict (a proved one is the permuter's, never a model's), and a run with it is the
     owner's call, under the minors' own recipe and stop rule (`docs/reference.md`). After the workers: step 5 as
     written (it stages the matches); then `git checkout -- <each of the run's target files that did not match>` puts the index's text back in them, which is the
     committed text when nothing of the file is staged (`finish` does this at most once a run, after land and never
     once step 9 has started, and only over a file under `src/` that holds exactly the text try.py last graded for
     the function's last job, whose hash try.py keeps in `build/lean/attempts/<addr>.json`; a target with a staged
     text, a later edit or no such record stops it, named, for you to restore by hand; the once-a-run mark is kept
     in `build/lean/last_mile.json` and in `queue.json`, so deleting either does not repeat it, but it is keyed by
     `config.json`'s `started`: editing that by hand is out of scope and would allow a second restore; prepare.py
     refuses a target with uncommitted changes); step 6
     files none of them; steps 7 and 8 apply only to a `registers` or `order` result
     (`build/lean/drafts/<addr>.cpp`) you choose to put in place of its functional text; at step 11, `finish`
     takes the matches' `behaves` rows out of `data/equivalence.csv` (`equiv_test.py --prune --write`).

## Workers

4. `PY tools/batch/lean/coord.py wave 8` prints up to 8 JSON jobs `{addr, addrs, model, prompt}`, each with up to
   `--per-worker` functions of one unit (`prepare.py`'s value unless given here). In one message,
   start one background Agent per job (subagent_type lean-worker, model = the job's model, prompt = the job's
   prompt verbatim, description "lean <addr>"). Don't inspect their work. As workers return, refill the free slots
   with `wave <free slots>`, without `--ended` while any worker of this batch runs; when it has no job for a slot,
   fill the slot from the next batch, in a worktree of its own. When this batch's last worker is back, run
   `wave 8 --ended` and start what it prints; only a `QUEUE EMPTY` from that call is final. Then hand steps 5 to 12,
   except the merge, to a `dread-job`.
   - `--ended` (on `wave`, `land`, `file` or `record`) says every worker of this batch has returned. Pass it
     only then: `wave`, `land` and `file` once the last worker is back, and the first `wave` after a restart, which
     no worker survives. Never pass it while one may still be running (neither compaction nor a
     handover stops one; the old ones fill slots): a live job would be closed under its worker, lose try.py's budget cap,
     and have its own result dropped. Without it, a running job is left alone, as before. With it, a function
     whose worker ended without its result file (a stall, a worker that stopped early) gets one rebuilt from
     try.py's count, printed as `RECOVERED 0x<addr>` (the grade of the last graded run, best score, graded runs
     and the file last graded); one try.py never counted goes back in the queue once (`REQUEUED`) and is
     finished as failed the second time (`GAVE UP`). Nothing to write by hand. Mention each `RECOVERED`,
     `REQUEUED` and `GAVE UP` line in the pull request's kit notes. A rebuilt match counts as matched (the spend
     figure included) only once `land` has graded it again.
   - `lean-worker` (`.claude/agents/lean-worker.md`) carries only the tools a worker uses, no connectors
     and no `CLAUDE.md` (`worker.md` and the definition hold the rules a worker needs), so each worker
     starts smaller: the start is paid on every request a worker makes, a quarter to four fifths of a run's
     cost (`tools/batch/README.md`). Agent definitions load when a session starts: if the Agent tool does not
     offer `lean-worker`, start the run in a new session rather than fall back to general-purpose.
   - One job per unit per wave: `wave` gives a unit to one job at a time, and none while a job of that unit is
     still running (`NO JOB NOW` when every queued function waits on one). The worker may edit its own unit's
     header and the declarations of its own function (`worker.md`); `land` names the headers under `include/`
     that changed when a match no longer matches.
   - The spend figure. `wave` prints the run's API-equivalent dollars per matched KB on standard error beside
     the reference line in `config.json` (`SPEND: ...`), once enough functions have an attempt. It is a figure
     for pacing by `/usage`, never a stop.

A worker ends each of its functions with `match` (its file is in `src/`), `order` or `registers` (the same instructions in
another order, or with other registers; no further model attempt is spent on it, and the queue counts both as registers-only)
or `differs`. Everything but a match is in
`build/lean/drafts/`.

## After the workers

   **Continuing a queue.** A second run may keep `build/lean/queue.json` after the first run's pull request
   merged (a new branch in the same worktree). Give `land` and `file` the run's tag
   (`land --tag <run>`, `file --tag <run>`): each records it in the entry (`landed_by`, `filed_by`) and leaves
   alone an entry another tag recorded. A queue written before the markers is protected by the function list: an
   entry whose function is already `O`, `m` or `M` there (defined in `src/`) is skipped. Each skip prints one
   `SKIP 0x<addr>: ...` line; nothing of the earlier run is moved back to `drafts/`. Merge `origin/main` first, so
   the function list shows what the earlier run landed.

**One command for steps 5 to 11.** Only once every worker of this batch has returned (step 4, `--ended`): steps
5 and 6 pass `--ended` to `land` and `file`, which closes every job still open, so `finish` refuses to run them
unless you say so with `--all-workers-back`:
`PY tools/batch/lean/coord.py finish --tag <run> --all-workers-back` runs the steps below in order
(`tools/batch/lean/finish.py`). Byte matches land first: nothing the batch's own work shows stops it (a draft that
does not compile when filed, a proof not reached, an unset read, a form that steers the compiler); each is a note
in the step's log and the body, or the file goes back to `drafts/` by itself. Each step's commands and their full
output go to `build/lean/finish/<NN>_<step>.log`; the terminal gets one line a step. It stops only where a person
must look (each step below says where), or where it cannot read a tool's evidence (a non-zero exit, a summary line
it does not find, a failing git command, a step past its time: 60 minutes, the gates 150), and prints that step's
log path and the lines to look at: do what that step says, then run it again; it starts at the step it stopped at
(`build/lean/finish.json`, which records the steps that passed). There is no fingerprint of the tree: after an edit
of your own, `--from N` runs step N and the ones after it again (under `src/` or `include/`: `--from 9`; anything
else: `--from 11`); it is refused when a step before N has not passed. No stop can be accepted: what
`hub_migrate.py` leaves at step 10 is a report the body lists (the owner's decision 5, 2026-12-15).
When step 11 passes, `finish` writes the pull request's description, `build/lean/pr_body.md`, final as written:
what matched, what was proved, sent back and held, the attempts, the forms the run added, the progress line. Run
again once every step has passed, it runs nothing and writes the body again, as `coord.py body --tag <run>` does.
One `finish` at a time per `build/lean` (`build/lean/finish.lock`; a dead holder's lock is taken over), and none
while anything under `tools/`, tracked or untracked, differs from HEAD's committed text, or a commit of the branch
changed it since its merge base with `origin/main`, or while a merge, rebase, cherry-pick or revert is in progress.

5. **Matches.** `PY tools/batch/lean/coord.py land --tag <run> --ended` (once every worker is back: step 4) grades each again, checks its declarations against the
   tree and stages it (or refuses, staging nothing, while a file under `tools/` differs or a commit of the branch
   changed one: step 2). Fix what it lists (include the header, or copy the listed signature); a match you
   cannot fix waits in `drafts/` (the command it prints); `land` records a match it holds back for its
   declarations, or whose file you moved to `drafts/`, as `held` with the reason (`stats` counts it apart from
   `failed`), and grades a held one again on the next `land`. The landed function's old draft and its row,
   `drafts/index/<address>.csv`, are removed and staged with it (`drafts.py absorb`); a draft it could not retire
   is named (`draft not retired`): when the draft holds this function alone, check that the landed file defines
   it, then `git rm <draft>` and its row file; when the draft also holds another function, remove only this
   function's row file and keep the draft. `finish` stops on it with those commands filled in.
   A `MISSING <file>` line is a reported match whose file is gone (recorded as failed): find out why before going
   on. `NOT A MATCH NOW` lines are filed as drafts at step 6 (with the headers under `include/` that changed this
   run, when any did: once the header is right, step 8 lands the draft).
6. **Everything else becomes a draft.** `PY tools/batch/lean/coord.py file --tag <run> --ended` files each non-match
   under `drafts/` with a graded row (`drafts/index/<address>.csv`) and lists the registers-only ones in
   `build/lean/registers.txt` (LF line ends). Each draft is graded as the worker graded it, its relative
   includes written for the worker's `src/` folder. A text that does not compile prints `FILING FAILED` and is
   counted in the last line: a note, never a stop (the draft already filed, if any, stays; `finish` lists them
   in the body). A worker whose budget was spent may have left a last edit try.py never graded, which
   filing grades: each row whose filed grade is not the worker's outcome is printed (`FILED GRADE DIFFERS`), and
   `stats` and `usage.py` report those apart (`filed_grade_differs`, "filed as match, not landed"), never in the
   headline matched count; a filed `match` goes into `src/` at step 8. A draft keeps
   the worker's unit-named file name (`<Unit>_<What>_l<addr>.cpp`), so step 8 lands it under that name.
   `drafts.py` refuses a malformed row file under `drafts/index/` up front, naming it, before anything is
   copied: fix the row and run `file` again. A worker's file outside its job's folder,
   or not named for its address, is refused (`REFUSED`) and stops the step.
7. **The free try.** `PY tools/permute.py --version 2.1.0 $(cat build/lean/registers.txt) --write` reorders
   each registers-only draft's source for about two minutes of CPU; about one in nine becomes a match. Read
   what it changed (`git diff drafts/`; `finish` writes its `--stat` to the step's log and stops on nothing it
   shows). Only a match is written back: a function it brought closer without
   matching has its best text in `build/permute/<addr>.closer.cpp`, not in the draft; grade that file before
   putting it in. Then `PY tools/drafts.py --version 2.1.0 grade --from <run> --write`.
8. **Into `src/`.** The byte matches first: `PY tools/drafts.py --version 2.1.0 promote <the run's drafts that
   match> --write --verdicts <an empty list>` moves each whose functions all match and whose declarations fit the
   tree, with no proof run. Then the registers-only ones: one `PY tools/equiv_test.py --version 2.1.0 <them>
   --prove-only --json <file>` run of at most 10 minutes (a verdict already reached for the same text and the same
   `equiv_test.py` and what it imports is reused), `promote --verdicts <file>`, and one `equiv_test.py <the moved
   files> --write` run of at most 10 minutes, which records the `proved` rows in `data/equivalence.csv` (what makes
   a registers-only function count; `tested`, the emulator test alone, is tier 3). A moved file without a `proved`
   verdict, or whose verdict `equiv_test.py` did not record (a `not recorded:` line), goes back to `drafts/` by
   itself (`drafts.py add <file> <addr> --from <run> --replace --remove`); one that runs out of minutes stays a
   draft, and the step says so. Promote keeps the draft's file name, and holds a draft whose name is taken there
   already. A `--write` run killed at its minutes (or the step's) rewrites `data/equivalence.csv` in place, so
   `finish` puts it back as it was before it ran and says so.
9. **Readability**, on the run's sources: the files under `src/` added or changed since the merge base with
   `origin/main`, staged, unstaged or untracked, generated folders aside. `PY tools/fakematch.py --unset --strict
   <the run's sources>` (as CI runs it) lists every read of a variable that is not set; `finish` sends each such
   file back to `drafts/` by itself and marks its queue entry `held`, and stops only for one it cannot send (a
   file the merge base already has, or one whose address the run does not know), or when fakematch counts more
   unmarked reads than `path:line` lines finish could read (then it sends none back): fix it or send it back by
   hand.
   Then `PY tools/fakematch.py --list <the run's sources and its headers under include/>`: the forms on the lines
   the run added (a barrier, an inlining attribute, a union) go into the body under "Forms on added lines", never
   a stop. A byte match that needs a steering form lands as `O` (the 2026-12-15 audit, section 2.12): outside the
   clean headline until the form goes, with `// CLEANUP(steering): <the form>: <what it reproduces>` directly
   above its definition (`worker.md`, "Readable first, then the match"). `tools/progress.py` counts a marked
   function as steered wherever its form sits; the scan finds a form in the function's own file, but does not
   follow a header under `include/` to its users, so for a form there the mark is what keeps them out of the
   headline. `PY tools/fakematch.py --cleanup <the run's sources and headers>` (or, once step 12 has committed
   them, `--cleanup --base origin/main`, which reads commits only) lists the run's functions with a steering form
   or padding statics, `marked` or `UNMARKED`, and the forms in the headers it changed: before step 12, add the
   mark to every function that uses a form a header listed under "Forms on added lines" holds; a missing mark
   on a form in the function's own file may wait for the readability pass that takes the forms out later.
10. **Declarations.** `PY tools/decl_plan.py --write --grown origin/main`, then, for every chunk it wrote that
    is not empty, in order (`build/decl_plans/chunk_1.tsv`, `chunk_2.tsv`, ...),
    `PY tools/hub_migrate.py --version 2.1.0 --plan build/decl_plans/chunk_<N>.tsv` moves what the new files
    copied into unit headers. What it does not move (`LEFT`, `UNDONE`, `SKIP`, `BROKEN`, `ABORT`; it puts back
    every edit it cannot verify) is a report the body lists under "Declarations left where they are", never a
    stop: the owner's decision 5 (2026-12-15, "split") made the one-declaration rule a report, for later cleanup
    batches, and kept conflicting declarations a gate (a copy with other types than the header's fails step 11's
    `decl_check.py --conflicts`). `finish` stops only where it cannot read the tool's evidence, or when a file
    other than those `hub_migrate.py` reports writing changed while the step ran (the trees `git add -A` would
    commit before and after it).
11. **The gates**, on the finished tree: the ones that keep a byte match honest, `PY tools/check.py --version
    2.1.0 --update` (no `REGRESSION`, `DUPLICATE`, `EQUIV` or hand-written `RELOC` line; `REFS`, `EQUIV-STALE` and
    `EQUIV-DEMOTE` lines are warnings since 2026-12-15, and a demoted row, written `stale` into
    `data/equivalence.csv` by `--update`, is committed with the rest; `EQUIV-PRUNE`
    lines are handled by `equiv_test.py --prune --write`, and check.py is not run again), `PY
    tools/lost_matches.py --base origin/main`, and `PY tools/policy_check.py --tree <the tree step 12 would commit>
    --against origin/main` (untracked and modified files included); and the two declaration and layout gates the
    owner's decision 5 keeps, as CI's policy job runs them: `PY tools/decl_check.py --conflicts --base origin/main`
    (PASS: no symbol newly declared or defined with other types than elsewhere; a copy, such as one step 10 left
    where it is, is reported only) and `PY tools/struct_check.py --base origin/main` (PASS: no type name gained a
    second, different definition).
    Every gate runs, so one stop lists them all. The rest is CI's: it judges the pushed commit. The warnings are
    never hidden: the step's line names the demoted rows (`DEMOTED`: functions that no longer count as done until
    judged again) and the functions with `REFS` lines (`REFERENCES TO CHECK`), the lines themselves follow it, and
    the body lists them under "Demoted" and "References to check". A `REFS` line on a registers-only function is
    a wrong callee or global, which no proof will pass: fix it or send the file back. A check.py that runs past
    the step's time may leave `data/functions/` half-written: `git checkout -- data/functions` by hand; `finish`
    puts `data/equivalence.csv` back itself (not `git checkout`: that would drop the rows step 8 recorded).
12. **Pull request.** First read the `blocker` of each `build/lean/results/*.json`, the matches' too: put the class
    members they name into `data/class_members.csv`, run `PY tools/verify.py --version 2.1.0 --regen gen_classes`,
    replace the structs kept for them, and run `finish --from 9`. Then commit (`<run>: ...`, with your session's own
    attribution lines), push the branch and open the pull request with `build/lean/pr_body.md` as `finish` wrote it, as soon as the batch is done:
    it waits on no other pull request. Its description is the run's record (nothing copies it into a tracked
    file; `docs/JOURNAL.md` is frozen history, and the branch leaves it alone). You are the coordinator of this
    work, so you merge it with the merge script (`/dread-merge <n>`, `bash .claude/skills/dread-merge/merge.sh
    <n>`): it merges once `policy`, `compile` and `check` finished green on the head and GitHub says `CLEAN`, with
    `--match-head-commit`, never `--admin`, and merges `main` into the branch itself, locally with the table
    driver, only when GitHub reports it `BEHIND` or `DIRTY` (the branch need not be up to date since 2026-12-15;
    `docs/maintaining.md`, "Merging a pull request").
13. **Report.** `build/lean/pr_body.md` has the run's figures; `PY tools/batch/lean/usage.py` and `coord.py stats`
    print them in full on demand: matches, registers-only results and what became of them, the attempt each match
    came on (`matched_on_attempt`; when matches came on the cap's own attempt, the body says the cap bound and to
    raise it once to measure), the matches with and without a reference (`references`), API-equivalent dollars
    per matched KB, the share spent on jobs where nothing matched, and one recommendation for the next batch's
    settings. The next batch needs no go-ahead.
