# (bl)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bl) **Done in part, the survey's batches (#1030 to #1042).** `reflection-undeclared` went from 11,560
functions (1,934,000 bytes) to **5,052** (864,820 bytes), by `tools/refl_families.py --version 2.1.0` on
`main` after #1043; `reflection-declared` from 7,562 to **9,152**, `reflection-open` from 3,018 to **7,881**,
`reflection-functions` from 80 to **135**, `reflection-other` 3,870 to 3,996 (26,090 to 26,216 in all; the
sources changed form, so the family grew by 126). Each pull request's own before and after for
`reflection-undeclared`, as its description states it: #1030 (deprecated field lines) 11,560 to 11,460, with
11 classes declared; #1031 (nested enums) 11,460 to 11,196, 31 classes; #1032 (`CAttack`'s layout from data,
41 subclasses) 11,560 to 11,224 on its own base, all 336 freed functions landing in `reflection-open`;
#1033 (nested reflected classes, the `CTunable*` pairs) 11,196 to 9,779, and 9,424 with #1032 merged in (133
headers; 1,104 of its 1,417 freed functions went to `reflection-open`); #1035 (63 member spellings) 11,560 to
9,246 on its own base and 5,564 at its head, merged with main through #1033; #1041 (enum values) 5,564 to
5,492, 7 classes; #1042 (classes held by value) 5,492 to 5,052, 39 classes (`gen_classes.py --rule` 1800
to 1839 of 2,355). #1034, #1038 and #1040 state that they did not move it. Most of what left
`reflection-undeclared` landed in `reflection-open` (item (bm)), not in `reflection-declared`. Still out, as
the PRs state them: 114 of 157 `CTunable*` hosts when #1033 merged (47 by `CCharClassAttack::tPresets`, which
#1035 then spelled, 30 by a hand-written type of the host's name; other counts there are before #1035 and
#1042, so stale); 62 of `CAttack`'s 103 descendants after #1032, 59 of them behind a hand-written subclass
layout (`CChozoCommanderAttack` 19, `CKraidAttack` 10, `CScorpiusAttack` 9, `CHydrogigaAttack` 6); the
nested `S*`/`T*` structs and the one-offs (`CSection`, `FloatingEntitiesInfo`, `CClass`, `CCollectionType`,
`CPointerType`) that #1033 left for later. A fresh `gen_classes.py --rule` is the way to recount them.
