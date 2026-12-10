# (ab)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ab) **A rule for workers and coordinators: no helper scripts under `build/`.** In a worktree `build/` is
a junction to the main checkout's `build/`, so a script there that finds the repository root from its own
path (`__file__`) reads and writes the main checkout. Twice on 2026-12-05: the void evidence of (aa), and
the #954 worker's converter script, which changed 164 files in the main checkout before it reversed exactly
its own patch. #918 had met the same trap with a sweep wrapper. Written as a batch rule in
`tools/batch/README.md`, "Batches"; a brief should forbid it, and only a direct `trymatch.py` or `check.py`
run is evidence.
