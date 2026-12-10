# (ap)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ap) **Open, the documented-unknown tool's limits (#968, #974):** `tools/dread/documented_unknowns.py`'s
`spans()` ties no name inside `offsetof(C, m)`, so `gen_classes.py` leaves a documented-unknown member's
offset assert out; the fix is one more tie in `spans()` and the assert restored. The override rule's two
documented limits: the preprocessor is not modelled, and `spans()` ties an override without reading its
comment (the `--check` step does). Touching `gen_classes.py` or `refl_families.py` makes the passed read of
`reflection-declared` stale by rule, so batch such changes and plan a re-read with them.
