# (al)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(al) **Decided 2026-12-11 (owner, agreeing to the coordinator's recommendation): confirmed, the tier reaches the name
figures and calls (1) to (13) stand** (`docs/reference.md`, "Decisions made"). The text below is kept as it was.
**For the owner to confirm (was):** the documented-unknown tier is applied to the strict and loose name
figures of `--quality` as well as to the generated family's read. That is the coordinator's reading of the
option's words "the way inferred names are", labelled so in `docs/reference.md`, "Decisions made"; the
owner approved the tier ("yes to the documented unknown tier") but has not said whether it reaches the name
figures. Today it moves nothing there (0 functions touch one).
**Also for the owner to confirm, the coordinator's calls of 2026-12-06 (not decisions):**
(1) the tenth documented-unknown row, `CCharClassBaseTriggerComponent,field_0x58` (#991), was added on the
coordinator's direction after a whole-binary search by #968's method found no reader; an eleventh, for
`CTunable::field_0x20`, is open as #1003 on the same standard. (2) Inferred type names chosen without the
engine's `C` prefix, because no source names the type: `PropertyBlackboardIds` (#990), `ActionInsertRequest`
(#999), `animtree::AnimTreeInstance` (#997) (and earlier `PropertyBag`, `ComponentMessage`, `HeapBuffer`).
(3) Layout work after the pass grows `reflection-declared` through `data/class_members.csv` and
`data/class_member_types.csv` only (6,706 at the read, 7,311 in the census after #1001), which by the
staleness rule (#979) does not void the pass; the coordinator intends another independent read after the
current layout batches. (4) #986, #989, #993 to #997 and others were merged with `check` shown as skipped by
the workflow's cache rule after the earlier passing run on the branch was confirmed (`docs/maintaining.md`,
"Merging a pull request").
**And the coordinator's calls of the later 2026-12-06 round (#1002 to #1021; not decisions):** (5)
`tools/verify.py` gained a `gen_fields` step, so `data/reflection_fields.csv` is regenerated through
`verify.py --regen gen_fields` rather than by a standalone generator run (#1017). (6) The eleventh
documented-unknown row, `CTunable::field_0x20` (#1003), was removed again when the member took an inferred
name from its writers, `reset_by_registry` (#1020), leaving 10 rows. (7) The rename of ten preset globals
across 446 files (#1008) was treated as an ordinary pull request, not a sweeping revision for the owner.
(8) #1019 and #1020 were merged with `check` skipped by the workflow's cache rule after an earlier pass on
the same inputs.
**And of the round #1023 to #1028 (not decisions):** (9) the type renames of #1027 (124 files) and #1028
(299 files) went as ordinary pull requests, not as sweeping revisions for the owner; (10) a worker was
allowed to edit the type spellings in `tools/gen_clones.py` for #1027 (the two names and the header path;
`src/clones/` regenerated from it); (11) #1023 and #1026 were merged with `check` skipped by the cache rule
after an earlier passing `check` on the branch (`gh pr checks` shows `check` skipping on both heads).
**And of the round #1030 to #1043 (the coordinator's calls, made without the owner; not decisions):** (12)
generator changes for deprecated field lines, nested enums, nested `CTunable*` classes, enum values and
classes held by value were merged as ordinary pull requests (#1030, #1031, #1033, #1041, #1042), not as
sweeping revisions for the owner. (13) Workers were authorised to edit `tools/gen_classes.py`,
`tools/gen_reflection.py`, `tools/dread/declared_class.py`, `tools/gen_types.py` and `tools/gen_clones.py`
for those changes, and one line of `tools/refl_attrs.py` (with its test) for #1037's rename. (14) The design
call in #1033: no address in a header, and a declared class's statics declared at unit scope with asm labels.
(15) Seven hold-back rows were added to `data/class_scope.csv` in #1035 (the E.M.M.I. AI subclasses) and
removed again in #1042. (16) #1036 was merged with `check` skipped, its only file being
`data/family_reads.csv`; #1040 and #1042 were merged with `check` skipped on the final head because CI
reported that checks with the identical inputs had already passed (#1040: the identical tree; #1042: the
earlier run had checked the merge with the same `main`). (17) The coordinator edited #1033's description to
add an "After merging main" section. (18) `BehaviorKind` was chosen over leaving a placeholder name for
`CBehavior`'s +0x28 (#1039). (19) #1041 added two inputs (`reflection_enum_values` and `gen_clones`) to
`DECOMP_PATHS` in `.github/workflows/check-local.yml`, because a tool test requires it; it widens what
triggers `check`. (20) Briefs K to O (#1043) were written for the Duet credit ending 2026-12-08 08:00 US
Eastern, $340 of $360.
**And of the round #1046 to #1059 (the coordinator's calls, made without the owner; not decisions; no
description records them):** (21) #1055 was taken over locally and closed without merging, and its vector
given a name of its own in a separate pull request (#1058, item (br)). (22) That type was named
`base::math::Vector3` (inferred) rather than left as the placeholder `UnkVec3f`. (23) A merge of `main`
was pushed to a cloud session's branches, as for #1040, for #1050: GitHub reported a conflict where a local
merge was clean, and the result differed from `main` by the pull request's own three files. (24) #1046,
#1050 and #1053 were merged with `check` skipped on the final head, because CI reported that a check with
these exact inputs had already passed. (25) #1059 and #1044 were merged with `check` skipped, their only
file being `data/family_reads.csv`. (26) #1053, a rule change to `tools/refl_families.py`, was merged as an
ordinary pull request, and a fresh read followed (#1059). (27) Two prose edits under `tools/`
(`tools/batch/tips.md` and a docstring in `tools/decl_plan.py`, the old type name's spelling only) were
authorised in #1058.
