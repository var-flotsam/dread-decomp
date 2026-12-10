# (aa)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(aa) **Resolved, #956 (merged 2026-12-05):** "FOR THE OWNER: one string-id class (removes UnkStrId)". One
`CStrId` with two move forms (`operator=` as on main, and `ReleaseAndTake`, which empties the id between
release and take, at the 91 former `UnkStrId` sites and in the generators) reproduces every match on the
whole tree: its check line was main's, with no status change. The owner answered on 2026-12-05 ("Merge
#956, and yes to the documented unknown tier"), which replaces the decision of 2026-12-01 to keep
`UnkStrId` as a placeholder (`docs/reference.md`, "Decisions made", and "Decided" below); #956 was merged
at that direction. No `UnkStrId` class is left under `include/`, `src/` or `tools/`; the only name left is
a local view of that name in `src/game_s7/UnkPropBagS7.h` (a bare pool-entry pointer, the element of the
property bag's name list), which goes with the bag's own layout (item (ah)).
**Corrected history** (the coordinator's account; no pull request body records it): an earlier probe's claim that "190 files still match" without `UnkStrId` was void:
its script, saved under `build/`, took its repository root from its own path, which the junction resolves
to the main checkout, so it measured the main checkout and not the probe's tree (item (ab)). #954's probe
found that retyping `CFunction::name` alone moves no function out of `reflection-open` (item (ac)).
