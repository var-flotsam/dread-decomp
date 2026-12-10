# (at)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(at) **Open, from #999 (`ActionInsertRequest`):** 47 draft files still hold copies;
`CParams_EndSlide_l992c0c.cpp` keeps a local view (one unset request filled by two branches);
`include/game/UnkTU1730.h` declares the 16-byte globals 0x710164b958 and 0x710164b968 as `UnkDesc_SpitSend`
where `UnkS16` is meant; `UnkS12` is the same 12 bytes as `UnkTrackBlend`; `UnkRequest_7101176ea8` is the
record without its mask, and `CAnimationComponent_SendActionRequestRecordToTrack` could take
`const ActionInsertRequest*`, dropping a cast in every caller; `include/game/UnkTrackTiming.h` has no user left
under `src/`, `include/` or `drafts/` (search, 2026-12-06). `CSamusMovementState::CParams` can now declare the
record at +0x8.
**Done since (#1006 to #1009):** `CSamusMovementState::CParams` declares the record at +0x8 with
`offset_mode` and `offset` (#1006); the record's parts are `ActionBlendTime`, `AnimTimeRef` and `AnimTime`
(`include/game/AnimTime.h`), `UnkTU1730.h` declares the two default times and the eight start presets with
those types and inferred names, and `UnkS16`, `UnkS12`, `UnkAnimTime_ovb0009.h` and `UnkTrackBlend_ovb0082.h`
are gone (#1007, #1008, #1009). **Still open:** `CParams_EndSlide_l992c0c.cpp` (fn_7100992c0c) keeps
word-level local copies of the time and start (typed, its frame grows and it stops matching, #1009); the
draft-only copies `UnkTrackTime_ovb0021`/`UnkTrackBlend_ovb0021` (eight movement-state drafts),
`UnkBlendDesc_l45332c` and fn_710077b638's local struct; `UnkRequest_7101176ea8` and the unused
`include/game/UnkTrackTiming.h` (both checked by search on 2026-12-06); the derived `CParams` views of #1006
that set a derived vtable by hand.
