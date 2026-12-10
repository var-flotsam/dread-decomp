# (bj)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bj) **Process, lessons of 2026-12-06 (the coordinator's account; no pull request body records them):**
run nothing else in a worktree while `tools/verify.py` runs there (a concurrent drafts build-check and
`fakematch.py` broke a `gen_reflection` write with `OSError`); check a helper's bulk rename with a word-level
diff (one dropped spaces in about 150 places and changed an include; #1028 records such a diff); run
`git merge-tree` against a freshly fetched `main` before calling two open pull requests conflict-free
(#1027 went `DIRTY` on adjacent `data/class_member_types.csv` rows); re-read a worker's stated facts first
hand (#1024 was held, and two facts and one name were corrected before it merged).
