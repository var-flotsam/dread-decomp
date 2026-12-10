# (f)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(f) Permuter pass over the minors: done in #864, #867, #870 (32 matched, 17 kept). Six functions stay
skipped with a printed reason (five aliases of the vendored sort; one empty body after an initializer
list). Caveat: the alias write-back was not exercised, and for an alias it would leave the note above the
alias declaration.
