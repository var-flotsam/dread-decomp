# (bh)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bh) **Open, the first placeholders in reach after #1028.** The layout batches #1023 to #1025 replaced
padding but freed no function: each moved the first placeholder in reach of its group to a member or type
further on (`CWeaponMovement: pad_0x230` 218, then `CMovementComponent: pad_0x3d` 241, then
`CMovementComponent: UnkXform` 313, then `field_0x100` 313; `CCameraCtrl: pad_0x11` 68, then
`UnkDeferredCallback`, then `field_0x18`). The ten largest groups, as the coordinator reported them from the
pull requests' censuses (the four marked * are stated in a pull request body; the rest were not rerun for
this round): `CMovementComponent: field_0x100` 313* (216 of them through `CWeaponMovement`);
`CCharClassAIComponent: field_0x15c` 101*; `CCameraCtrl: field_0x18` 68*; `CBaseTriggerComponent: pad_0x80`
56*; the `equals` group (`fn_71002b85e4` and five more) 55; `CAIAttackComponent: pad_0x138` 40; `CShape:
pad_0x8` 35; `CDisplayObject: pad_0x10` 35; `CFilePathStrId::CFilePathStrId`, an `always_inline`, 31;
`CBoneControl: pad_0x50` 27. Behind `CMovementComponent`'s and `CCameraCtrl`'s first placeholders stand
their other placeholder members and `DamageRequest`'s fields (item (bi)), so naming one member frees
nothing on its own.
