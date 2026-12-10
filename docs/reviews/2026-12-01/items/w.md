# (w)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(w) **For the owner's notice, a tool change, from #941:** 0x7100d54d78 (`src/game/UnkCollisionContacts.cpp`)
stays a proved minor although the `MoveBy` edit matches it: it references the vtable of the file-local
class `UnkLocalQuery` through the GOT, and `data/vtable_addresses.csv` records a vtable only when three
source files agree (only this file reaches it). Its matched siblings 0x7100d54a08 and 0x7100d54bc0 hold the
same reference under older ceilings. A verifiable name for a file-local class's vtable would let it land.
