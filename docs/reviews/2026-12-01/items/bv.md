# (bv)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bv) **Leftovers of #1046 to #1059:** `data/names.csv` descriptions still mention the old type names
(`UnkRefHandle`, `UnkErasedVector`, `UnkMatrix44`, `UnkVec3f`; changed only through `tools/rename.py`);
`ErasedValueOps::field_0x0[6]` and `ErasedValueVector::field_0x14` keep their placeholders (nothing reads
the first through this type, and the second sits where `CRntVector` keeps `grow_on_access`); `game_s2/
WeakHandle.h`'s `UnkRefPtr` looks like the same counted reference as `base::CountedRef` (#1047; merging the
two is a separate change); `UnkCallbackIdList` (anonymous namespace) and the `UnkValueHolder` template (a
name shared with a struct) stay (#1046); the type-name conflicts left after brief M, for the reasons #1052
and #1054 give; `drafts/game/UnkTU1376/fn_71008d1e1c.cpp` and `fn_71008d5200.cpp` still declare
`CDoorLifeComponent::SState : u32` (#1051); `EXCellSpawnPositionMode` and `EDynamicSpawnPositionMode` are
empty unscoped enums (filling both would declare `CSpawnPointComponent::Invalid` twice; #1051);
`hand_enum_bases()` reads `EAttributeTarget` as a global enum (#1051). The `O` counts are still not
reconciled: the function list holds 96,389 `O` and `check.py`'s summary reads 96,405 (#1057, #1058).
