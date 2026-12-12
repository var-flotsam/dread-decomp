# (s)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(s) **Decided 2026-12-11 (owner, agreeing to the coordinator's recommendation): no.** `equiv_test.py` keeps checking
the return register of a function declared void (`docs/reference.md`, "Decisions made"). The text below is kept as it was.
**Was open, from #930 (a question for the owner):** may `equiv_test.py` ignore the return register of a
function the IR declares void? Today 0x710080d4a0's draft stays inconclusive on "x0 differs at the return" of
a function that returns nothing (#924 asked for the same). The design note (untracked scratch, outside git)
says when ignoring x0 there would be sound and what the evidence costs: it would need whole-binary
evidence that no caller reads the register. No code changed. Also from #930, not fixed: 0x710092f204 (inconclusive
at 95%, behaved once under load; no functional mark to land on); the search is budgeted by wall clock (60 s
by default), so coverage near a budget varies with machine load; `hardened_rounds()` and the oracle check
have no time check of their own; 25 inconclusive and 6 fail rows among the 96 guarded functions stay under
rules 11 and are not held to the rules; the four functions that lost `behaves` need inputs the search does
not make. **Evidence since (#953, #957):** 0x7100ed6448, one of the two `src/` rows inconclusive on x0,
matched once it returned the picked shot: its x0 difference was real (its lifted callers use the value),
so ignoring x0 would have hidden a real difference. #957 tried the "not really void" reading on one
state-machine template behind five minors (0x7100acb14c, 0x7100b2bb00, 0x7100b486dc, 0x7100dd1250,
0x7100dd8f54) and found x0 there is scratch (the callers discard it). The coordinator's recommendation to
the owner is no: the inconclusive-on-x0 rows are a to-do list for the "not really void" check, one function
at a time, against its callers.
