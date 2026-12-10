# (bn)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bn) **Open, the read of `reflection-declared` (#1036 and after).** The fourth read of 2026-12-06 (seed
2026120604, population 8,813, generator commit da4425280f4f, #1036) **failed, 18 of 20** on the strict
reading (19 of 20 if an opaque enum fails only where `data/` itself records its values; 20 of 20 if a member
counts only where the function's code touches it). The two failures were shared pieces, not placeholder
tokens: (1) the 55 opaque enum rows of #1035 and the nested enums of #1031 were declared without values
although the clone sources register them (`ICharClassFXCreateAndLinkEvent`'s `EFXType` and `ELinkType`);
(2) `behaviortree::CBehavior::status`, a name its own evidence did not support, reaching every behaviour-tree
class. **Fixes:** #1039 (the member is now `kind`, type `behaviortree::BehaviorKind`, inferred; this
replaces #1026's note, item (aw)) and #1041 (all 238 named enums declared with registered values and
descriptor types: `data/reflection_enum_values.csv`; 208 `s32`, 30 `u32`). **The fifth read passed
(#1044): 20 of 20, seed 2026120605, population 9,152, generator commit 2dec55205c06** (an independent
subagent; the tree after #1042). It judged both fixes sound. **Other readings it gives:** 14 of 20 if a
member that only constructors write and nothing reads must be a documented unknown (`CBehavior::kind`,
reached by 6 of the 20, would fail, as `CActorComponentDef::field_0x21` is treated); 0 of 20 if a generated
source's own header comment counts against its functions; 20 of 20 if a member counts only where the
function's code touches it. **Open from it, not counted by the reader:** (a) every `src/reflection/`
file's opening comment says each class's functions sit in a namespace of its name with a getter and
`T::refl_InitClass`, which is untrue for declared classes (their functions are the class's static members and
the descriptor constructor is `CClass::CClass<T::refl_Description>`); the fix belongs in
`tools/gen_reflection.py`, which also makes the pass stale by rule, so batch it with other generator changes.
(b) The stricter reading above: a fix would make `kind` a documented unknown in `data/class_members.csv` and
`data/documented_unknowns.csv` and drop `BehaviorKind.h` until a reader turns up (a call for the owner or the
coordinator; #1044 judged distinct constants per class a meaning that supports the name). Its other notes:
`behaviortree::SStatus` is a namespace holding `enum class Enum`; `StringPoolStorage`'s aligned storage; the
generated headers' line about `pad_` arrays, present where a class has none; comments naming address-form
functions or `Unk` paths in `ComponentFunction.h`, `ComponentMessage.h`, `CRntFile.h`, `StrIdVector.h`.
`reflection-declared` counts toward the headline again while no generator commit follows 2dec55205c06
(`progress.py --quality`). Close calls #1036 did not count: `CFilePathStrId.h` also
declares `fn_710001a270` (not reached), `AnimTime.h`'s comment names `src/game/UnkAnimTime.cpp` and unit 1730,
`StringPoolStorage`'s aligned storage; #1039 looked at the first two and left both (the function is matched
and about 30 sources and 15 drafts call it through that header; the file and unit exist).
**The sixth read passed (#1059): 20 of 20, seed 2026120701, population 9,285, generator commit
242fd480a393**, the first since #1053 changed `tools/refl_families.py` (item (bu)). Its other readings: 0 of 20
if comments that describe the old namespace form count against a function (the file comment of every
`src/reflection/` file and the comment above `DREAD_REFL_GETTER_BODY_` in `include/base/reflection/
ReflectedClass.h`, in reach of every `refl_GetClass` and descriptor constructor; the fifth reader noted the
same without counting it; open point (a) above, **the fix in `tools/gen_reflection.py` is in progress as a
separate pull request**); 19 of 20 if a placeholder anywhere in the source file counts
(`CCharClassMushroomPlatformComponent::refl_MoveAssign` shares its file with `CMushroomPlatformComponent`,
whose header has `pad_0x240`, `pad_0x3f8` and `pad_0x470`; its own text does not reach that class); 2 of 20
if `StringPoolStorage`'s aligned byte storage counts (18 of the 20 reach it through `CStrId`); 20 of 20 if a
member counts only where the function's code touches it. 18 of the 20 reach documented unknowns, each with
its comment and row. None reaches `CountedRef`, `ErasedValueVector`, `CBaseGameLink`, `Matrix44` or `Vector3`
or the eight newly valued enums. The reader judged the inferred names on their headers: `Vector3`'s
word-by-word copies cast `this` to a `may_alias` `u32` array, a form a strict reader would question;
`ErasedValueOps` still has `void* field_0x0[6]` and `ErasedValueVector` has `bool field_0x14`.
