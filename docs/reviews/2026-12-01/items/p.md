# (p)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(p) **Partly done, from #914 to #916 and #922 (relocation ceilings):** the owner's standing approval of
2026-12-04 covers inline-helper statics and guards, and a function's own jump tables once compared with the
original's (`docs/reference.md`, "Decisions made"); #915 and #916 landed four matches under it, and #925,
#926 and #928 more, and #937 and #941 four held byte matches (0x7100b23090, 0x7100d55920, 0x7100d55b80,
0x710112a558; the ceilings are listed there). **Done 2026-12-05 (#922):** `check.py` verifies own jump
tables and a sound subset of inline statics itself; a branch must record its statics (`data/inline_statics.csv`)
or CI fails with `STATIC`. **Open from #922:** (1) 345 original addresses are named by several distinct guard
or static symbols (25 by hand-written code only, 212 by generated code only, 108 by both); the worst four have
91 symbols each (the id static and guard of the MOVEMENT and AI reflection kinds, named by a hand-written
`Kind_...()` helper and by many `refl_GetStaticStrId<...>` instantiations), two more 49 (the LIFE kind). Most
are one object written as several helpers or instantiations; one helper each would let them verify.
(2) 28 addresses are both a static's and a named global's (string and file-path pool holders, id tables,
action and bit masks, rumble channel guards, `StaticZero` guards, music-layer, camera and subarea masks).
(3) About 7 of the 16 remaining `section` references are own-section tables whose address is hoisted out of a
loop; following a register across branches is not attempted. (4) A function's own local statics (local
binding) have no class: see 0x710049a664 in "Decisions made", held for the owner (14 unchecked since #940:
9 to its own statics and their guards, 5 to an inline helper's guard; its `drafts/INDEX.csv` note still
says 16; not re-verified in the docs round of #945 to #957, which found no check result for the draft).
**Since (#952, #957):** 0x7100f8e1ac landed on a ceiling of 12 that the coordinator raised (all 12 are
guards or statics of the inline pool helpers `EnsureStringPool()` and `EnsureFilePathPool()`); two more
byte matches are held, item (ad). The first version of #922
counted a shared or named address as verified; an independent review caught it and the counts above are the
revised ones.
