# (u)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(u) **Open, from #924 (large-function probe):** `build/bigprobe/scratch/bp4a0/opdiff.py` (SHAPE, an aligned
opcode diff) could become a tool, since trymatch's percentage misleads at this size; `equiv_test.py --any-kind`
needs reach into guarded-static slow paths (done in part by #930); drafts that still carry old local types
rather than the headers settled there: fn_710080d024, fn_710080ca2c (unit 1271), UnkTU811/fn_7100543148,
UnkTU818/fn_7100573f30, and fn_710098558c and fn_7100984e54 (unit 1454); fn_7100e68844 stays unplaceable
until fn_7100e68f44 and the unit initialiser share a file with the statics struct split.
