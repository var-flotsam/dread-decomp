# (au)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(au) **Open, the census's large layouts and the header blockers (#984 to #998):** not started: `CWeaponMovement`
(`pad_0x230`, 218 functions; the damage-request class of unit 1370), `CCameraCtrl` (`pad_0x11`, 68; its
constructor lays out about 35 members over 0x11 to 0x1d8, six `CRntVector`s of unknown element types, so the
whole class at once), `CAIAttackComponent` (`pad_0x138`, 0x210 bytes), `CBaseTriggerComponent` (`pad_0x80`,
56; about 2.3 KB the constructor leaves unset); in progress: `CSamusMovementState::CParams` (128; **done**,
#1006 to #1008, item (at)). **Since (#1023 to #1025):** `CWeaponMovement` (#1023), `CCameraCtrl` (#1024)
and their base `CMovementComponent` (#1025) are laid out over their padding, with placeholders left (items
(bh), (bi)); `CAIAttackComponent` and `CBaseTriggerComponent` are not started.
`CCharClassAIComponent` (`pad_0x58`, 94): its 142 reflected fields live in a hand-written source the field
tool does not read; a `gen_fields.py` change is parked on branch `claude/genfields-handwritten-20261206b` (no
pull request), and twelve field types need spellings first (four enums, three 0x60-byte rule-set classes,
`SDeathImpactDisplacement`, two collection globals), or the class and its 77 subclasses lose their headers.
**Done (#1010, #1012, #1013, #1017, #1019):** `gen_fields.py` reads hand-written field functions, the
spellings are rows (the rule sets laid out by hand), and the class is laid out to 0x500 with no padding left;
what stays a placeholder there is item (bb).
No header yet: `CCharClassTimelineComponent` until `CTimelineComponent::ENextPolicy` can be spelled;
`CLogicActionTriggerComponent` until `CRntVector<std::unique_ptr<CTriggerLogicAction>>` can. `GameBBPropDef`
(formerly `UnkIdSource`), the other half of `CGameBBPropID`, has an inferred name since #1016 but no sourced
one (#993 lists what would give one). Local views left to
move onto their classes: `CTriggerLogicAction`'s three (#984), the camera shake's and `CCameraFX`'s (#988,
#992), the grapple point's (#995, which wait for a `CEntity` layout).
