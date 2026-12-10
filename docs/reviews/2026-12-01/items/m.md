# (m)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(m) **Trap, from #909:** `equiv_test.py --prune --write` reads statuses from `data/functions/`; run before
`check.py --update` it removes the rows of newly promoted functions, which are still U there. Write rows with
`--write-from` after `check.py --update` (or prune only after it). A `behaves` can also flip when judged
again in place (1 of 57 came back inconclusive on coverage).
