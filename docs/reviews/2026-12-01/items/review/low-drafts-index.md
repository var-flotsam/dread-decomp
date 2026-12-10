# Low: `drafts/` index

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../../followups.md`.

**Finding:** `drafts/base/global/CRntVector/AssetName_pilot.cpp` has no row in `drafts/INDEX.csv` (2,250 files, 2,249 rows)

**State:** partly done: the 16 rows of matched functions and the five matching drafts were settled in #835 and #843; #883 left the pilot unindexed on purpose: it is not one function's draft but a pilot instantiating six `CRntVector<AssetName>` members, five of which match in `src/` now, and the index holds one draft per address, so filing it would replace the draft of the sixth (`InsertMove`, 0x710001ead8), whose note already points at it

**What is left:** Delete the pilot once 0x710001ead8 is settled, or leave it; refresh `drafts/README.md`

**Size:** minutes
