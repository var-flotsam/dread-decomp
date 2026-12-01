# Brief E: put the class-prefix check into the naming pipeline

**Budget cap: $60.** Stop and report at the cap, whatever is unfinished. Deadline: 08:00 US Eastern (13:00 UTC) on 2026-11-30; stop then whatever the spend.

Repository: var-flotsam/dread-decomp, start from `origin/main`. Read `CLAUDE.md` first and follow it: no game data in git, never `--no-verify`, never force-push, never `--admin`, no auto-merge. Load the `claude-api` skill before touching API code.

You have no game files and no API key, and need neither: this job is tool code and unit tests on made-up data. The maintainer runs the tools locally.

## Context

`tools/name_batch.py` proposes and reviews inferred function names through the Claude Message Batches API and applies the reviewed ones with `tools/rename.py`. Audits of about 2,100 landed names found one dominant failure: a name `<Class>_<Rest>` on a function that is not that class's method. The model's reviewer passed these, because it sees the same evidence as the proposer. The patterns:

- a template container's instantiation (reserve, shrink, truncate, push-back, clear, a vector or dictionary constructor) named for the class whose unit it landed in;
- another object's method named for a smaller reflected class beside it (a runtime component for its `CCharClass…`, a manager for its tunable, a movement state for its `CParams`);
- a derived class's prefix on a base-class method, or the unit's first reflected class used as the prefix;
- a free helper with no object of the class in its signature.

`tools/name_prefix_check.py` (PR #714) classifies a name by the evidence that the function is the class's method: (a) virtual-table neighbours, (b) first parameter typed as the class or as a recorded view of it, (c) registered under it in reflection, (d) none, with risk flags. Measured on blind readings: (a) to (c) failed 1 time in 107; (d) with a risk flag failed about 70%; (d) without one about 8%. 109 names were reverted after landing (PRs #715, #718), and more are being read now.

## Job

Make the pipeline apply that evidence before a name can land.

1. **Classify proposals.** After `fetch` of a proposal run and before review requests are built, run each proposed name through `name_prefix_check`'s classifier (import it; do not copy it). Build its source index once per run, since it takes about a minute.
2. **Reject before review:** a proposal in class (d) with any of the flags `container-verb`, `container-ctor`, `view-unsized`, `exceeds-class-size`, `table-conflict`, `typed-as`, `more-tables-than-subclasses`, `ambiguous-class`. Record it in the run's results with the reason. Do not silently drop it: offer one automatic second proposal with the instruction to name the function without a class prefix, or as the container's own operation, or to answer that no name is supported; a second proposal goes through the same classifier.
3. **Mandatory review with the evidence shown:** every other class (d) proposal. Put into the review request the class's reflected size, the extent of the first parameter's view, the units of the direct callers, and the classifier's flags, and require the reviewer to state what `this` is before giving a verdict. A verdict of right without that statement counts as vague.
4. **Review as today:** classes (a) to (c).
5. **At `apply`:** refuse a name whose classification at apply time is in the reject set, even if a hand-edited verdicts file says right.
6. **Report:** `cost` and the run summary show, per run, how many proposals fell in each class, how many were rejected before review, and how many second proposals landed.
7. Unit tests in `tools/tests/` on made-up data for each rule (no network, no game data), and `docs/commands.md` regenerated with `tools/gen_commands.py`.

Also, since one naming round's name tables add about 0.5 MB to the journal, which has a 1 MB limit per file:

8. **`tools/journal_sync.py`:** when a merged pull request's description is longer than a limit (flag, default 20 KB), write its first part up to the limit followed by one line saying the rest is in the pull request, with its number. Unit test included. Do not edit `docs/JOURNAL.md` itself.

## Delivery

Two PRs: `claude/name-batch-prefix-gate` (items 1 to 7) and `claude/journal-sync-limit` (item 8). Before each: `python -m unittest discover -s tools/tests -t .`, `python tools/gen_commands.py --check`, `python tools/decl_check.py --strict --base origin/main`, `python tools/rename.py --check`. The description is the journal entry: the rules, what could not be tested without game files, and how the maintainer runs a 50-function trial. Merge yourself with `gh pr merge <n> --merge` once `policy`, `compile` and `check` have all finished green on the current head. Leave `docs/JOURNAL.md`, `docs/HANDOFF.md`, `data/tu_status.csv` alone.

## Report

PRs with state, the trial command line, the untested paths.
