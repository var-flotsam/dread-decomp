# (v)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(v) **For the owner's notice, from #931:** 0x71007a7c40
(`src/game/CCutsceneComponent/CCutsceneComponent_UpdateActorFlags_l7a7c40.cpp`) landed with
`__attribute__((flatten))` so that `CRntVector::GrowAt` inlines. It is the documented precedent
(`include/base/global/CRntVector.h` says Clang 9 will not inline `GrowAt` on its own; 122 sources follow it,
and the function carries the one-line comment); `fakematch.py --list` reports it. Say if it should instead
be reproduced some other way. **Partly answered (#955):** Clang 9 gives the inline hint only to a function
with `inline` written on it (threshold 325 against 250); `CRntVector::GrowAt` now has it, and its cost
separates the original's uses exactly (320, a constant index or a byte or bool array, inlines; 350 and up
stays a call). 10 functions in 7 files, 0x71007a7c40 among them, lost `flatten` and still match. **Open:**
the 32 files that are GrowAt's own out-of-line copies, written as a one-line wrapper named by address
(about 40 functions): dropping `flatten` there needs `symbol_address` in `tools/asmdiff.py` to accept an
explicit instantiation of a real element type (from a table, say), or one element type per copy (several
share `UnkOwnedList`); a tool change plus a sweep. And about 75 other `flatten` files for other helpers
(copy constructors, destructor chains, reflection helpers; `CEmmyAIComponent_DefCopy` is the same kind of
out-of-line copy at cost 405) that nobody has examined: the same cost-window test could be run on them and
on the `always_inline` helpers under `include/base/`. **Still open on 2026-12-05 after #964** (no pull
request since #955 touched it): 108 sources under `src/` and `include/base/global/CRntVector.h` still
write `__attribute__((flatten))` (counted by search); the 32 `GrowAt` wrapper files first need
`tools/asmdiff.py` to map an explicit template instantiation to its address.
