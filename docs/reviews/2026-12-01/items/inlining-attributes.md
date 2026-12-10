# Inlining attributes

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

From the open items of the 2026-11-28 to 12-01 session.

**Inlining attributes kept for now** (#818 to #821): 12 unneeded attributes stay because removing them
exposes a declaration mismatch (`fn_71000875d0`, `fn_71000e0524`, `fn_71006cae2c`, `fn_710070d188`,
`fn_7100719444`, `fn_7100c7ce14`, `fn_7100dfb050`, `fn_7100eeac18`, `fn_71010396a8`, `fn_710103a414`,
`fn_710112d438`, `fn_71005bdf1c`); fix the declarations, then remove them. 52 stay inside types written out
in several files. `fakematch`'s helper propagation does not pass on a helper's callees' kinds when the
helper has a direct hit of its own (a small #810 defect).
