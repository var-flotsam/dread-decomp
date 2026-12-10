# Lean kit

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

From the open items of the 2026-11-28 to 12-01 session.

**Lean kit (#848):** `declfile.py` runs past the shell's 120-second limit, so workers do not read its
output; `prepare.py` does not read `drafts/INDEX.csv` (it queued 94 functions that already had drafts,
without them); workers sometimes keep their last attempt rather than their best; some globals that should
go through the GOT come out PC-relative (hidden visibility on a shared declaration is the likely cause);
`test_batch_lean.py` reads the live `build/lean/config.json`; `worktree_setup.py`'s proof step runs under
the system Python and the Ghidra project is not linked into a new worktree. Next for the token cost: hand
each worker its function's existing draft and make `declfile.py` fit the shell's limit. **Since:** #899
hands each worker its draft by default and made the test hermetic; #900 added `--order nearest`. Still
open: `declfile.py` and the shell's limit; refreshing pending jobs' reference matches in `coord.py wave`
as a run matches more (#900: it needs the dump, capstone and the similar index on every wave, this run's
matches counted as `O` before `check.py --update`, and every pending context file's reference section
rewritten); workers that edit through the shell (copies, in-place rewrites) against `worker.md`, which asks
for the Edit tool (#902), so `coord.py` or the worker's tool settings should refuse it.
