# (ay)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ay) **Done, #1026** (`s64`, `kNoBoneMask` is -1; no reader orders it or does arithmetic on it). **Was
open, from #1016 and #1021:** `ActionBlendTime::bone_mask_id` is a `u64` while the two transformers
take it as an `s64`; make the signedness agree. The search behind the name could not see indirect calls to
the skeleton transformer's slot 0x40.
