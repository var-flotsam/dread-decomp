# (ae)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ae) **CI, two transient failures on 2026-12-05.** The optional "tool tests (Windows)" job on the hosted
runner failed once on #951 with no failing test named and passed on a rerun (the full suite, 2,448 tests,
passed locally on the same commit): a flaky test to find. One `check` run on #954 died when the
self-hosted runner lost its connection (the machine restarted); a rerun fixed it.
