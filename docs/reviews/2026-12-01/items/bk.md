# (bk)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bk) **Open, a survey of `reflection-undeclared` (2026-12-06, read-only, the coordinator's; its script and
output are not tracked):** 11,560 functions (1,934,000 bytes) in 1,334 classes; every class has at least
one blocker and 870 have exactly one. By kind, as classes / functions / bytes held, then what fixing only
that kind would free (upper bounds: the rule reports only a class's first layout error):

| Kind | Held | Frees |
|---|---|---|
| a member type with no spelling (326 distinct types) | 675 / 6,188 / 1,012,316 | 322 / 3,035 / 442,760 |
| names a nested type | 449 / 4,046 / 637,352 | 82 / 765 / 100,584 |
| nested in another reflected class | 172 / 1,987 / 451,996 | 149 / 1,767 / 374,244 |
| a hand-written type of its name | 201 / 1,722 / 197,524 | 125 / 1,039 / 90,860 |
| does not convert | 110 / 957 / 226,004 | 36 / 304 / 50,708 |
| of which deprecated field lines at offset 0xffffffff | 84 / 754 / 205,660 | |
| a unit opens a namespace of its name | 19 / 228 / 99,884 | |
| descriptor-only value classes | 163 / 503 / 64,936 | |
| layout past the class data | 11 / 112 | |
| wrong total size | 13 / 104 | |
| overlap or misalignment | 7 / 42 | |
| virtual table not pinned | 3 / 20 | |

Together: the three nested kinds free 250 / 2,760 / 574,712; nested plus every spelling 849 / 8,295 /
1,435,184; plus the hand-written types 1,027 / 9,822 / 1,586,360. For comparison, `tools/gen_classes.py
--rule` (first reason per class, run for this round) leaves 1,177 of 2,355 reflected classes out: 537 for a
member type, 254 naming a nested type, 171 nested, 125 a hand-written type, 42 not converting, 26 layout,
19 a namespace, 3 a virtual table. The survey also said item (bd) is out of date for `CCutsceneComponent`
(no unspelled member type left, held only by naming a nested type); this round could not confirm that from
the data (its field registration names vectors through type objects that `data/class_member_types.csv`
has no row for, and `gen_fields.py` reports its held classes only when it writes), so (bd) is unchanged.
Three batches started from the survey on 2026-12-06: spellings, the `CAttack` hand layout, and generator
support for deprecated field lines and nested types.
**Since (#1030 to #1043), what the survey drove:** #1030, #1031, #1032, #1033, #1035 and #1042 (item (bl)).
The class counts of this survey's rule table are no longer current; the sub-family counts are in item (bl).
