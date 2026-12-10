# (bo)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bo) **Process, lessons of the round #1030 to #1043 (from the pull requests' own "Reusable" sections and
descriptions):** (i) after merging main into a generator branch, regenerate and run `gen_classes.py
--check`: two changes together can declare classes neither declares alone (#1033's description records two
more classes declared once #1032 was merged in, 1,397 headers; that it failed `policy` this way is the
coordinator's account, not in a description). (ii) `verify.py --regen` needs `gen_types` in its list or newly declared classes' pointer-type
getters' named forms fall out of `data/functions` and those functions fall to `U` (#1035); and its lock wait
wants `--wait 90`, because the default of 30 minutes timed out several times (the coordinator's account; no
description records it). (iii) On Windows a regenerate can rewrite `src/reflection_types/` with line endings
only: restore it from HEAD (#1038, #1040). (iv) A hand-written source that reads a generated member through
a view of another type reads every use through the same accessor (#1032).
