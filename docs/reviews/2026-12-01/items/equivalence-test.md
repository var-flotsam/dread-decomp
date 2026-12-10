# Equivalence test

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

From the open items of the 2026-11-28 to 12-01 session.

**Equivalence test:** under the tier policy a draft moves only on `proved`. Five inconclusive drafts contain
code the original can never run; they need an unreachability proof. #844 judged 15 drafts (sent there by
#838) as behaving, without writing them; their promotion as functional is a separate `drafts.py promote
--functional`. 2 rows in `src/` stayed `inconclusive` on a differing result register (0x7100ed6448,
which matched in #953 once it returned its value, and 0x7101110e18), and `ret_used` over-counts for a caller of unknown result use (#838).
