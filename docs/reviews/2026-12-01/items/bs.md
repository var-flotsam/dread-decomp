# (bs)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bs) **Finding: a steering form recorded as needed can be retested cheaply (#1050).** Both one-member unions
(around `CountedRef::ptr` and around `ErasedValue::ops`) had comments saying the original reloads the pointer
after the count increment and reloads the array's fields after storing the table pointer. Made plain
members, `check` on that head diffed all 10,264 objects with no `REGRESSION`, `DUPLICATE` or build failure and
`data/functions/` came out unchanged: CI's `check` is enough proof, so a form's removal can be tried when its
type is next touched. No new steering form was added. `fakematch.py`'s union count moves at its next run.
