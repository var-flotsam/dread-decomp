# (bp)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bp) **Leftovers of #1030 to #1043 (each as the pull request states it):** an unrelated global `struct
UnkNameHash` in `src/game/CAbilityEnergyWave/fn_7100305088.cpp` keeps its name (#1037).
`include/game/UnkBehaviorTree.h` still calls the `CBehavior` word `field_0x28` (#1039). **Enums:** eight
still opaque at namespace scope behind hand-written `: u32` declarations that generated units also include
(`ELOSMode`, `ELOSCheckLevel`, `EInFrustumMode`, `EDamageType`, `EDamageStrength`, `EForcedDamageMode`,
`base::serialization::EPersistence`, `gameeditor::EEditorModeDataFlow`; brief L, #1043, takes the
hand-written declarations; **the eight are declared with their values since #1057**), 51 nested in undeclared classes, and hand-written forward declarations that no
generated unit reaches still say `u32` (`EFXType`, `ELinkType` in `game/UnkTU2526.h`,
`CCharClassToStateTrack::EMaintainFrameMode` in `src/base/reflection/fn_7100b04900.cpp`) (#1041).
**Nested shapes:** #1033 left the nested `S*` and `T*` structs and the one-offs; #1031's table of shapes
(182 classes whose first reason was a nested name, 155 of them only a nested `CTunable*`) is stale after
#1033, #1035, #1041 and #1042, so recount with `gen_classes.py --rule`. **`CAttack`:** #1032's 59 hand-written
subclass layouts, each a layout batch of its own, and `CRodomithonXSuckAttack` (reflected size 0x40 against
its base's 0x190, a size mismatch in the reflection data); each declared subclass has its own `pad_0x28`
(#1034). **Weapon movement:** `CCharClassWeaponMovement::field_0x64` has no reader (#1040).
**Briefs (#1043):** K (`UnkVec3f` to `base::math::CVector3D`; `UnkMatrix44` and `UnkCopyMatrix` named), L
(hand-written enum declarations take their descriptors' base and values), M (type names defined in more than
one file: 234 today, 117 with different texts), N (`UnkRefHandle`, `UnkErasedVector`, `UnkGameLinkBase` and
the two steering forms in `CGameLink.h`), O (`tools/refl_families.py` stops charging a function for a
same-named declaration it does not use); K, M and N edit hand-written files, so each merges `origin/main`
before every pull request and the maintainer regenerates what the sessions do not. **Settled by #1046 to
#1059** (items (bq) to (bv)): the briefs are retired in `briefs/README.md`, and the eight opaque enums are
declared (#1057).
