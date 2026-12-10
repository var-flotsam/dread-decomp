# (bu)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bu) **Open: the rule change of #1053 is untested by a read.** #1053 made `tools/refl_families.py` look a
name up for what the text means by it; a charge the text does not decide is marked `(by bare name)` in
`--why` (40 open functions had such a first charge by its count from tracked files). About 121 of 9,285
functions moved from `reflection-open` to `reflection-declared`. The sixth read (#1059) found that none of
its 20 sampled functions is in the family only because of the new lookup (it ran the old rule on today's
tree, in memory: all 20 are declared under the old rule too), so those cases are untested by a read and a
random sample of 20 is expected to hold fewer than one. **Open: a targeted read of functions the rule change
moved** (the functions in the old rule's `reflection-open` and the new rule's `reflection-declared`). The sixth reader's other readings are in item (bn).
