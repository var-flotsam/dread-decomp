# (ac)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ac) **Open, the reflection family's read (#943, #945, #948, #950, #951, #954).** The independent read of
`reflection-declared` on 2026-12-05 (seed 2026120501) failed: 5 of 20 passed, all 15 failures on the
untyped descriptor dictionary (row in `data/family_reads.csv`, #945). The census
(`tools/refl_families.py --census`, read-only, run for the docs round after #957): `reflection-declared`
2,060 functions (32,172 bytes), `reflection-open` 8,193, `reflection-functions` 79,
`reflection-undeclared` 11,888, `reflection-other` 3,870. First placeholder in reach, by where it is:
`CFunction: UnkStrId` 2,943, `CActorComponent: pad_0x10` 1,520, `CBehavior: UnkRefCounted` 1,282,
`CCharClassComponent: UnkCharClassEntry_ovb0127` 1,076, `CVariable: field_0xa9` 239, then `CAnimTreeElement:
pad_0x10` 133 and `CParams: pad_0x48, pad_0x8` 128. #954's probe: retyping `CFunction::name` alone moves
none of the 2,943 out; they fall to `CVariable::field_0xa9` next (3,178 functions in all), so that member
is the one to settle with `UnkStrId`. Not done in #954: the destructor view and the move-constructor views
of `CFunction` (item (af)). A new read is due only once those placeholders are clean.
**Since (#956, #959 to #964):** `UnkStrId` is gone (item (aa)), the documented-unknown tier took
`CVariable::field_0xa9`, `CFunction::field_0xb1` and `CFunction::vf_0x20` out of the placeholders (#960),
and `CActorComponent`'s pad (#959), `CBehavior`'s three members (#961, #963) and `CCharClassComponent`'s
table (#962) were described. **The second read of 2026-12-05** (seed 2026120502, generator commit
56176909bf24, row in `data/family_reads.csv`, #964) **failed, 3 of 20**, on four shared members whose types
their headers state but do not give: `base::BlockPool::vtable` (17 of the 20), `base::reflection::
TypeConverter::from`/`to` (17; header still `UnkReflConverter.h`), `base::reflection::CTypedValue::type`
(16) and `base::reflection::CFunction::invoker` (16). Under the reading that counts a member's type only
where the code touches the member, or with those four not counted, all 20 pass. The reader's judgement call,
not counted: `CPointerType`'s `SlotFn` accessor slots, which a stricter reader could count. A worker is on
the four (in progress). Any pass must be read again after a commit that touches `tools/gen_reflection.py`,
`tools/gen_classes.py` or `tools/refl_families.py`. **Census** (`tools/refl_families.py --version 2.1.0
--census`, docs round after #964): `reflection-declared` 5,832 functions (736,904 bytes),
`reflection-open` 4,421 (467,644), `reflection-functions` 79 (187,412), `reflection-undeclared` 11,888
(1,979,464), `reflection-other` 3,870 (1,192,472); 26,090 in all. First placeholder in reach:
`CActorComponentDef: pad_0x8` 688, `CWeaponMovement: pad_0x230` 218, `CAnimTreeElement: pad_0x10` 133,
`CGrapplePointComponent: pad_0x3d` 132, `CParams: pad_0x48, pad_0x8` 128, `CCharClassMovementComponent:
pad_0x59` 106, `CSceneComponent: pad_0x3d` 99, `CCharClassAIComponent: pad_0x58` 94. Documented unknowns in
reach: 3,425 functions (3,260 `reflection-declared`, 165 `reflection-open`). None of the four members the read
failed on is in the census's list (they have real names and an untyped `void*` or `char*` type, which the
census, looking for placeholder names, does not flag), so `reflection-declared` grows while its read fails; `CActorComponentDef`'s +0x8 and +0x10
are the component's name and type (#962, "Reusable").
**Since (#966 to #999): passed.** The four members are typed (#966, #969; `BlockPool` is a `final` class on
`IAllocator`); the third read of 2026-12-05 (#980, seed 2026120503) failed 18 of 20 on one member,
`CEvent::props`, typed `TEventPropsFlags` in #983; **the read of 2026-12-06 (#985, seed 2026120601,
population 6,706, generator commit 0f47c30aa299) passed, 20 of 20**, and the sub-family counts toward the
headline. Its close calls, not counted: `StringPoolStorage`'s aligned byte storage, `CPointerType`'s three
`SlotFn` accessors, the erasures earlier readers accepted (`CType`'s construct slot, `InlineValue`'s `u64`
storage, `CFunction::invoker_data`, `TypedValueRef::value`), and outside the sample the animtree `void*`
pointees (one, `CAnimTreeElement::owner`, typed since in #997); the stale comments it noted were fixed in #986.
The pass holds until a commit touches `tools/gen_reflection.py`, `tools/gen_classes.py` or
`tools/refl_families.py` (none has since 0f47c30aa); rows of `data/class_members.csv` and
`data/class_member_types.csv` are data (#979). **Census** (`tools/refl_families.py --version 2.1.0 --census`,
docs round after #999): `reflection-declared` 7,301 functions (880,728 bytes), `reflection-open` 3,235
(357,004), `reflection-functions` 80 (189,236), `reflection-undeclared` 11,604 (1,944,456),
`reflection-other` 3,870 (1,192,472); 26,090 in all. First placeholder in reach: `CWeaponMovement:
pad_0x230` 218, `CParams: pad_0x48, pad_0x8` 128, `CCharClassAIComponent: pad_0x58` 94, `CCameraCtrl:
pad_0x11` 68, `CBaseTriggerComponent: pad_0x80` 56, `equals: fn_71002b85e4, ...` 55, `CTunable: pad_0x20`
55, `CBaseLightComponent: pad_0x3d` 52, `CMovablePlatformComponent: pad_0x230` 48, `CComposite: pad_0x2c`
46. Documented unknowns in reach: 5,851 functions (5,452 `reflection-declared`, 399 `reflection-open`), ten
rows. The big ones are item (au). After #1000 and #1001 `reflection-declared` is 7,311 (`progress.py
--quality`, docs round after #1001), and `CMovablePlatformComponent` and `CComposite` leave the list (their
descriptions; local views left: `fn_71009518d8.cpp`, and `CComposite`'s two, which wait for `CBehavior`'s
slots 0x10, 0x48 and 0x50 to be declared).
**Since (#1002 to #1021): failed once, passed again.** After about 785 functions joined through layout data
alone, the read of seed 2026120602 failed 19 of 20 on `include/game/AnimTime.h` (members `s32` beside their
own enums; #1011). #1014 typed them, #1015 typed `PropertyBlackboardIds`' dictionary and made the rule follow
type aliases (a change to `refl_families.py`, so the earlier pass was stale by rule), #1016 named
`bone_mask_id` and `GameBBPropDef`; the read of seed 2026120603 (#1021, population 7,562, generator commit
8c656d92c40d) **passed, 20 of 20**. **Census** as #1019 and #1020 report it (not rerun for this round):
`reflection-declared` 7,562 functions, `reflection-open` 3,018, `reflection-functions` 80,
`reflection-undeclared` 11,560, `reflection-other` 3,870; 26,090 in all. After #1016 the first placeholders in
reach were `CWeaponMovement: pad_0x230` (218), `CCharClassAIComponent: pad_0x58` (94, since laid out; its
remaining placeholders gate 84, item (bb)), `CCameraCtrl: pad_0x11` (68) and `CBaseTriggerComponent:
pad_0x80` (56). Documented-unknown rows: 10 (#1020). Open points from the readers: items (aw) to (ba); the
process lesson: item (bg).
**Since (#1046 to #1059):** `tools/refl_families.py --version 2.1.0`: `reflection-declared` 9,285 functions
(1,046,884 bytes), `reflection-open` 7,748 (1,025,820), `reflection-functions` 135 (433,900),
`reflection-undeclared` 5,052 (864,820), `reflection-other` 3,996 (1,194,208); 26,216 in all. #1057
gives these as the change from the previous handoff's 9,152 and 7,881 (declared +133, open -133), after both
#1053's rule change (about 121 moved, by its own count from tracked files) and #1057's eight enums; the split
between the two is not stated in either description. #1058's rename moved none. Items (bu), (bm).
**Since (#1030 to #1043):** `tools/refl_families.py --version 2.1.0` on `main` after #1043:
`reflection-declared` 9,152 functions (1,037,972 bytes), `reflection-open` 7,881 (1,034,732),
`reflection-functions` 135 (433,900), `reflection-undeclared` 5,052 (864,820), `reflection-other` 3,996
(1,194,208); 26,216 in all. The fourth read failed and the fifth passed (item (bn)); headline: see the
handoff's progress block (`progress.py --quality`). Items (bl), (bm).
**Since (#1023 to #1028): no change in the counts.** Three layouts and two renames moved the first
placeholder in reach of the large groups without freeing any function (item (bh)); `reflection-declared`
stays 7,562 and `reflection-open` 3,018 (each pull request's census, before and after). No commit touched
`tools/gen_reflection.py`, `gen_classes.py` or `refl_families.py`, so #1021's pass holds. The readers' points
(ax) to (ba) are settled (#1026). `reflection-undeclared` was surveyed by kind: item (bk).
