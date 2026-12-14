# Lean run: the coordinator's procedure

You coordinate one batch: worker agents that each take several functions of one unit, then the steps that turn
their results into a pull request. A batch that keeps the shape in `tools/batch/README.md` ("Batches") needs no
go-ahead of its own since 2026-11-14; anything outside that shape is still the owner's call. `CLAUDE.md`'s hard rules apply
throughout. Your own context is a cost too: don't read files you don't need, don't echo outputs back.

The kit runs in place from `tools/batch/lean/`; everything it writes is under `build/lean/` of the run's
worktree. `PY` below stands for `.venv/Scripts/python`; type that path in each command, never a `PY=` variable
(the guard asks about a variable as the command word, and an unattended run stops there: `.claude/skills/
dread-worker-setup/SKILL.md`, "Commands that never wait for approval").

## Setup (once; stop and report if a step fails)

1. A worktree of its own from `origin/main`: in the main checkout,
   `python tools/worktree_setup.py ../dread-decomp-<run> --new claude/<run>-<YYYYMMDD> --oracle` (the venv,
   `orig/`, the function bounds and the Ghidra export, the caches `tools/equiv_test.py` needs; it grades one
   known match as proof). Work only in that worktree from here on.
2. The queue. Pick the functions, then `PY tools/batch/lean/prepare.py --addrs FILE --ghidra` (the tiered recipe
   in `coord.py`'s docstring: Sonnet first for every function, one Opus retry only for a Sonnet non-match whose
   best reached `--retry-at`, 75% by default; `--per-worker K`, 10 by default, puts up to K functions of one unit
   in a worker's job), or `--sample N` / `--all`. `--model X --budget N` gives every function one job on one
   model instead, with no retry unless `--escalate-at` (with `--escalate-budget`) is given. `PY tools/hubs.py --version 2.1.0 --ready` lists functions whose callees are
   done; the pilot's result says to stay at 400 bytes or less. `FILE` is one hex address per line, or a CSV
   with an `address` column (a ranking's output, such as `build/order/top40.csv`). `--order nearest` queues
   the functions most like a matched hand-written one first, by the best `lined` score `similar.py` finds
   (recorded in each queue entry as `nearest`). The default, `--order size`, puts small functions first.
   `--order given` keeps the order of the `--addrs` file (a list you ranked yourself). What
   prepare.py writes, and what holds for the run:
   - **Admission** (#1184). A function with no reference match and a best `lined` score under `--admit-lined`
     (0.35) is not queued; `build/lean/refused.csv` lists each, and the last line prepare.py prints counts them;
     config.json records the line (`admission`). Don't top a smaller queue up from further down your ranking:
     that is the pool's tail the line keeps out. A lower line (prepare.py refuses one) and `--admit-all` are the
     owner's call. The line is the record's: over 26 local run folders (2026-12-10), functions with no
     reference match and a score under 0.30 matched 0 of 113; a line at 0.35 would have lost 3 matches and
     saved 514 graded attempts, one at 0.50 would have lost 43. `PY tools/batch/lean/outcomes.py <run folders>`
     shows what each line would have kept out of the recorded runs.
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
   - **Prior drafts, by default.** A function with a row in `drafts/INDEX.csv` gets that draft's text in its
     context (at most `--prior-draft-chars`, 6000 by default, cut at a line), with its recorded difference
     and similarity, marked as a non-matching attempt to improve on, not a reference; the job prompt says so
     too. `--no-prior-drafts` leaves them out. The last line prepare.py prints says how many got one.
   - **The verifiers are fixed for the run.** prepare.py refuses to start when a verifier file (try.py,
     `tools/trymatch.py` and every tools/ module they load; `verifiers.py` derives the list) differs from the
     commit, and records each one's hash in `config.json`. try.py (exit 4) and `coord.py land` refuse,
     naming the file, when one differs from that hash or from the committed version. A kit fix found during a
     run is its own pull request; restore the file (`git checkout -- <file>`) to go on with the run.
   - **The last mile** (`--from-src`, with `--addrs`): functions already in `src/` that do not match (`M`, or
     `m`), each defined in one file; choose files whose other functions all match, since try.py and `land`
     grade the whole file, and no two in one file. The worker edits the file in place (`worker.md`, "A target
     already in src/"). After the workers: step 5 as written (it stages the matches); then `git checkout --
     <each of the run's target files that did not match>` puts the index's text back in them, which is the
     committed text when nothing of the file is staged (`finish` does this at most once a run, after land and never
     once step 9 has started, and only over a file under `src/` that holds exactly the text try.py last graded for
     the function's last job, whose hash try.py keeps in `build/lean/attempts/<addr>.json`; a target with a staged
     text, a later edit or no such record stops it, named, for you to restore by hand; the once-a-run mark is kept
     in `build/lean/last_mile.json` and in `queue.json`, so deleting either does not repeat it, but it is keyed by
     `config.json`'s `started`: editing that by hand is out of scope and would allow a second restore; prepare.py
     refuses a target with uncommitted changes); step 6
     files none of them; steps 7 and 8 apply only to a `registers` or `order` result
     (`build/lean/drafts/<addr>.cpp`) you choose to put in place of its functional text; at step 11, after
     `check.py --update`, `PY tools/equiv_test.py --version 2.1.0 --prune --write` takes out the matches'
     `behaves` rows, then check again.
3. `PY tools/decl_check.py > build/lean/decl_before.txt`: the declaration counts the batch must not raise.

## Workers

4. `PY tools/batch/lean/coord.py wave 8` (`wave 8 --ended` for every wave after the first: below) prints up to 8 JSON jobs `{addr, addrs, model, prompt}`, each with up to
   `--per-worker` functions of one unit (`prepare.py`'s value unless given here). In ONE message,
   start one Agent per job (subagent_type lean-worker, model = the job's model, prompt = the job's
   prompt verbatim, description "lean <addr>"), all in the foreground so the wave returns together. Don't
   inspect their work. Then the next wave, until it prints QUEUE EMPTY. After an interrupted wave:
   `coord.py reset-running`.
   - `--ended` (on `wave`, `land`, `file` or `record`) says every worker you started has returned. Pass it
     only then: the next `wave` after a wave whose Agent calls all came back (foreground, as above), and `land`
     and `file` once the last wave is back. Never pass it while any worker may still be running (a background
     agent, a wave you did not wait for): a live job would be closed under its worker, lose try.py's budget cap,
     and have its own result dropped. Without it, a running job is left alone, as before. With it, a function
     whose worker ended without its result file (a stall, a worker that stopped early) gets one rebuilt from
     try.py's count, printed as `RECOVERED 0x<addr>` (the grade of the last graded run, best score, graded runs
     and the file last graded); one try.py never counted goes back in the queue once (`REQUEUED`) and is
     finished as failed the second time (`GAVE UP`). Nothing to write by hand. Mention each `RECOVERED`,
     `REQUEUED` and `GAVE UP` line in the pull request's kit notes. A rebuilt match counts as matched (stop line
     included) only once `land` has graded it again.
   - `lean-worker` (`.claude/agents/lean-worker.md`) carries only the tools a worker uses, no connectors
     and no `CLAUDE.md` (`worker.md` and the definition hold the rules a worker needs), so each worker
     starts smaller: the start is paid on every request a worker makes, a quarter to four fifths of a run's
     cost (`tools/batch/README.md`). Agent definitions load when a session starts: if the Agent tool does not
     offer `lean-worker`, start the run in a new session rather than fall back to general-purpose.
   - `wave` stops handing out jobs (exit 3, a `STOP LINE` line) once the run's API-equivalent dollars per
     matched KB pass the line in `config.json`; report it and stop there. Going on (`--past-stop-line`) is
     the owner's call.

A worker ends each of its functions with `match` (its file is in `src/`), `order` or `registers` (the same instructions in
another order, or with other registers; no further model attempt is spent on it, and the queue counts both as registers-only)
or `differs`. Everything but a match is in
`build/lean/drafts/`.

## After the workers

   **Continuing a queue.** A second run may keep `build/lean/queue.json` after the first run's pull request
   merged (a new branch in the same worktree; the verifier hashes unchanged). Give `land` and `file` the run's tag
   (`land --tag <run>`, `file --tag <run>`): each records it in the entry (`landed_by`, `filed_by`) and leaves
   alone an entry another tag recorded. A queue written before the markers is protected by the function list: an
   entry whose function is already `O`, `m` or `M` there (defined in `src/`) is skipped. Each skip prints one
   `SKIP 0x<addr>: ...` line; nothing of the earlier run is moved back to `drafts/`. Merge `origin/main` first, so
   the function list shows what the earlier run landed.

**One command for steps 5 to 11.** Only once every worker you started has returned (step 4, `--ended`): steps
5 and 6 pass `--ended` to `land` and `file`, which closes every job still open, so `finish` refuses to run them
unless you say so with `--all-workers-back`:
`PY tools/batch/lean/coord.py finish --tag <run> --all-workers-back` runs the steps below in order
(`tools/batch/lean/finish.py`). Each step's commands and their full output go to
`build/lean/finish/<NN>_<step>.log`; the terminal gets one line a step. It stops at the first step that needs a
decision, or whose evidence it cannot read (a non-zero exit, a tool summary line it does not find, a failing git
command, a step past its time: 60 minutes, the gates 150), and prints that step's log path and the first error
lines: do what that step below says, then run it again; it starts at the step it stopped at
(`build/lean/finish.json`; a record that lists passes without a tree is ignored, and the run starts at step 5).
Each passed step records the tree by content (the tree id of the working tree as `git add -A` would commit it,
built in a temporary index, with the submodules, `--base` and what it names; finish's git commands run with
`GIT_OPTIONAL_LOCKS=0`, so the real index's entries and staged texts change only by the last mile's `git checkout`
at step 5; a worktree `git diff` may still refresh its stat data, so its bytes and time can change); when the record no longer holds, the run goes again from step 5 when the tag, the
branch, `build/lean/config.json` or `queue.json` as step 6 left it changed (land and file are safe to run again),
from step 9 when anything under `src/`, `include/`, `tools/` or `lib/`, the `--base` name or the merge base
changed, from step 10 when the commit `--base` names moved, and from step 11 on any other change, and says so. A
step that sees the tree change while it runs stops, naming the paths: run it again (step 10 allows the files
`hub_migrate.py` reports writing, step 11 what `check.py --update` and the prune write: `data/functions/`,
`data/inline_statics.csv`, `data/reloc_ceiling.csv`, `data/equivalence.csv`). `--from N` starts at step N only when every step
before it passed on the tree as it is (`--from 5` starts over). A stop that lists findings to judge, from a tool
that ran to its summary (forms `fakematch.py --list` shows at step 9, files `hub_migrate.py` leaves at step 10),
goes on with `--accept 9` or `--accept 10` when you judge every one fine as it is (a form the original needs, a
file left on purpose), on the tree as it was at the stop; the stop offers it only then, and the body lists the
findings for you to say why each stays. No other stop can be accepted: a failed or unread tool, a timeout, an
unset read, a CI gate. Read a step's log only when it stopped there. When step 11 passes, it writes the pull
request's description, `build/lean/pr_body.md`, from `usage.py` and `coord.py stats` (step 13's figures, what
`wave` recorded of the stop line for this run in `build/lean/stop_line.json`, or that it is not known when there
is no record of this run, and whether the run ended past it) and what it recorded of the steps. Run again while
the record still holds, it runs nothing and writes the body again, as `coord.py body --tag <run>` does: so after
the step-12 commit of that same tree it runs no gate again (a commit that adds a file and a later one that takes
it out leave the tree as it was, and are seen only by CI's `policy_check.py --commits`). One `finish` at a time
per `build/lean` (`build/lean/finish.lock`; a dead holder's lock is taken over), and none while anything under
`tools/`, tracked or untracked, differs from HEAD's committed text, or while a merge, rebase, cherry-pick or
revert is in progress. Each step below says what it runs and, where it stops, what to do.

5. **Matches.** `PY tools/batch/lean/coord.py land --tag <run> --ended` (once every worker is back: step 4) grades each again, checks its declarations against the
   tree and stages it (or refuses, staging nothing, when a verifier file changed: step 2). Fix what it lists (include the header, or copy the listed signature); a match you
   cannot fix waits in `drafts/` (the command it prints); `land` records a match it holds back for its
   declarations, or whose file you moved to `drafts/`, as `held` with the reason (`stats` counts it apart from
   `failed`), and grades a held one again on the next `land`. The landed function's old draft and its row of
   `drafts/INDEX.csv` are removed and staged with it (`drafts.py absorb`); a draft it could not retire is named
   (`draft not retired`): when the draft holds this function alone, check that the landed file defines it, then
   `git rm <draft>` and delete its row; when the draft also holds another function, delete only this function's
   row and keep the file. `finish` stops on it with those commands filled in.
   A `MISSING <file>` line is a reported match whose file is gone (recorded as failed): find out why before going
   on. `NOT A MATCH NOW` lines are filed as drafts at step 6.
6. **Everything else becomes a draft.** `PY tools/batch/lean/coord.py file --tag <run> --ended` files each non-match
   under `drafts/` with a graded row of `drafts/INDEX.csv` and lists the registers-only ones in
   `build/lean/registers.txt` (LF line ends). Each draft is graded as the worker graded it, its relative
   includes written for the worker's `src/` folder. A text that does not compile prints `FILING FAILED`, is
   counted in the last line, and makes the command exit 1: look at it before going on (the draft already
   filed, if any, stays). A worker whose budget was spent may have left a last edit try.py never graded, which
   filing grades: each row whose filed grade is not the worker's outcome is printed (`FILED GRADE DIFFERS`), and
   `stats` and `usage.py` report those apart (`filed_grade_differs`, "filed as match, not landed"), never in the
   headline matched count or the stop line; a filed `match` goes into `src/` at step 8. A draft keeps
   the worker's unit-named file name (`<Unit>_<What>_l<addr>.cpp`), so step 8 lands it under that name.
   `drafts.py` refuses a malformed row of `drafts/INDEX.csv` (an unquoted comma) up front, naming its line,
   before anything is copied: quote the field and run `file` again. `coord.py` is a verifier file: a run prepared before this change keeps the old
   hash in its `config.json`, so a run in flight must be finished with the old file (step 2).
7. **The free try.** `PY tools/permute.py --version 2.1.0 $(cat build/lean/registers.txt) --write` reorders
   each registers-only draft's source for about two minutes of CPU; about one in nine becomes a match. Read
   what it changed (`git diff drafts/`; `finish` writes its `--stat` to the step's log and stops on nothing it
   shows). Only a match is written back: a function it brought closer without
   matching has its best text in `build/permute/<addr>.closer.cpp`, not in the draft; grade that file before
   putting it in. Then `PY tools/drafts.py --version 2.1.0 grade --from <run> --write`.
8. **Into `src/`.** `PY tools/drafts.py --version 2.1.0 promote <the run's drafts that match or are
   registers-only> --write` moves a draft when every function in it matches or `tools/equiv_test.py` proves
   it (`proved`: the renaming walk or the symbolic proof; `tested`, the emulator test alone, is tier 3 and
   stays a draft), and its declarations fit the tree; the others stay, each with its reason in its row. It
   keeps the draft's file name, and holds a draft whose name is taken there already.
   Then `PY tools/equiv_test.py --version 2.1.0 <the moved files that do not match> --write`: the `proved`
   verdict in `data/equivalence.csv` is what makes a registers-only function count. A moved file that does not
   match and gets no `proved` verdict goes back: `PY tools/drafts.py --version 2.1.0 add <file> <addr> --from
   <run> --remove` (`tools/drafts.py`'s docstring; `check.py` does not fail such a function, it only does not
   count it). `finish` stops there and lists them; it does not move them back itself. A promote or equiv_test
   that runs past the step's time may leave `data/functions/`, `data/equivalence.csv`, `drafts/INDEX.csv` or a
   moved file half-written: look at `git status` and put back what is (`git checkout -- data/functions`) by hand.
9. **Readability**, on the run's sources: the files under `src/` added or changed since the merge base with
   `origin/main`, staged, unstaged or untracked, generated folders aside (`git diff --name-only --diff-filter=AM
   $(git merge-base origin/main HEAD) -- src/` and `git ls-files --others --exclude-standard -- src/`). Name them
   as files: `fakematch.py --base` reads commits only, and the run commits nothing before step 12, so the
   `--base origin/main` form finds nothing here. `PY tools/fakematch.py --unneeded-barriers --version 2.1.0
   --write <the run's sources>` removes the barriers that change no function's code. Then `PY
   tools/fakematch.py --unset --strict <the run's sources>` (as CI runs it) lists every read of a variable that is
   not set (a text whose match proves nothing: give the callee the parameters it has, or send the file back); CI
   fails these, so `finish` stops on them and they cannot be accepted. Then `PY tools/fakematch.py --list <the
   run's sources>`: a barrier, an inlining attribute or a union a worker added only to match comes out; grade the
   file again (`drafts.py add ... --remove` if it no longer matches and is not verified). `finish` stops on any
   form `--list` shows; `--accept 9` keeps them when each is one the original needs.
10. **Declarations.** `PY tools/decl_plan.py --write --grown origin/main`, then, for every chunk it wrote that
    is not empty, in order (`build/decl_plans/chunk_1.tsv`, `chunk_2.tsv`, ...),
    `PY tools/hub_migrate.py --version 2.1.0 --plan build/decl_plans/chunk_<N>.tsv` moves what the new files
    copied into unit headers. This step is not only mechanical: expect files to edit by hand (`LEFT` lines),
    and send back to `drafts/` a file whose copied symbol cannot be planned, with the reason as its note.
11. **The gates**, all of them, on the finished tree: `PY tools/check.py --version 2.1.0 --update` (no
    `REGRESSION`, `DUPLICATE`, `EQUIV`, `REFS` or hand-written `RELOC` line), then every gate CI's build, policy
    and check-local jobs run that runs here (`finish.py`'s `gates()`; a tool test fails when a workflow gains a
    gate it lacks, unless its list of exclusions says why): `PY tools/policy_check.py --tree <the tree step 12
    would commit> --against origin/main` (what the commit will hold, untracked and modified files included, read
    from the tree), `PY tools/policy_check.py`, with `--base origin/main` (it also fails a branch that changes a verifier
    file together with `src/` or `drafts/`; a run's pull request never needs its `Verifier-Change:` trailer) and
    with `--commits origin/main..HEAD`, `PY tools/decl_check.py --strict --base origin/main` (PASS; compare with
    `decl_before.txt`), `PY tools/struct_check.py --base origin/main` (PASS: no type name gained a second,
    different definition), `PY tools/fakematch.py --ratchet --base origin/main`, `PY tools/fakematch.py --unset
    --strict` (the whole tree), `PY tools/lost_matches.py --base origin/main`, `PY tools/fnlist_check.py --base
    origin/main`, `PY tools/ceiling_check.py --base origin/main`, `PY tools/source_debt.py --base origin/main --enforce` (PASS:
    no new `fn_<addr>` file or address-named directory in `src/` or `include/`, and no placeholder types added
    there without a new match; its WARNING about placeholder types per new match is shown under the step and never
    stops the batch), `PY tools/family_read.py check`, `PY tools/rename.py --check`, `PY tools/rename_global.py --check`,
    `PY tools/documented_unknowns.py --check`, `PY
    tools/gen_commands.py --check`, `PY tools/gen_classes.py --check`, `PY tools/doc_sizes.py --check`, `PY
    tools/name_check.py --version 2.1.0 --strict`, `PY tools/port_sweep.py --version 2.1.0 --jobs 8` (no file
    failed), `PY tools/one_definition.py --jobs 8` (no finding beyond data/one_definition_known.csv) and `--base origin/main`
    (no row added or raised), `PY tools/fnlist_check.py --version 2.1.0`, `PY tools/gen_vtable_classes.py --version 2.1.0
    --check`, `PY tools/gen_vtable_addresses.py --check-form` and `--version 2.1.0 --check`, `PY tools/unflippable.py --version 2.1.0 --check`, `PY tools/abi_facts.py --version 2.1.0 --check-result-used` (about six minutes), the claim rows of
    `data/equivalence.csv` the branch adds or changes (`PY tools/equiv_audit.py changed` against the merge base,
    format-only rows counted) against the cap CI judges in a pull request (`equiv_audit.py`'s `CAP`): over it,
    split the pull request; and the tool tests. A `REFS` line on a registers-only function is a wrong callee or
    global: fix it or send the file back.
    A check.py that runs past the step's time may leave `data/functions/` half-written: `git checkout --
    data/functions` by hand. `finish` cannot tell check.py's own writes (`data/functions/`,
    `data/inline_statics.csv`, `data/reloc_ceiling.csv`, `data/equivalence.csv`) from an outside write to those
    files made while check.py runs: that one is not seen by finish and is caught by CI's `check` (a stale verdict,
    a derived file that does not match); and a change made and undone between two of finish's looks is invisible.
12. **Pull request.** Commit (`<run>: ...`, with your session's own attribution lines), push the branch
    and open the pull request with `build/lean/pr_body.md` (the template's headings, written by `finish`; fill
    its lines marked TO FILL); its "What this changes" is the run's journal
    entry (`docs/JOURNAL.md` is filled from it after the merge, so the branch leaves the journal alone). You are the coordinator of this work, so you merge it
    once the required checks are green and `gh pr view <n> --json mergeStateStatus` says `CLEAN`
    (`gh pr merge <n> --merge --match-head-commit <sha>`, never `--admin`): a plain merge from the admin
    account also merges a branch that is behind `main` (`docs/maintaining.md`, "Bypass").
13. **Report.** `build/lean/pr_body.md` has these figures already; `PY tools/batch/lean/usage.py` and `coord.py stats`
    print them in full: matches, registers-only results and
    what became of them (matched by the permuter, verified, held and why), the attempt each match came on
    (`matched_on_attempt`) and the matches with and without a reference (`references`), API-equivalent
    dollars per matched KB and the median start against the earlier runs (`tools/batch/README.md`); beside the
    stop line's figure (unchanged: your own transcript is in it when it is tied) usage.py prints the workers-only
    figure and your coordinator overhead on lines of their own, the
    share spent on jobs where nothing matched, and one recommendation for the next batch's settings. The
    numbers go in the journal entry; the owner decides whether there is a next batch.
