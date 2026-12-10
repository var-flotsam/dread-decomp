# (ah)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ah) **Open, from #962 (`ComponentFunction`):** placeholders left: the property bag's type,
`unk_prop_bag::UnkPropBag` (`src/game_s7/UnkPropBagS7.h`, with its own string-id view, item (aa)); the
message's class name `UnkCommand_b0163` and its `field_0x78` (no reader known;
`include/game/UnkCommand_b0163.h`). Two views not switched to the shared layouts: `UnkValueSet_b0225`
(`src/game/UnkTU2685/UnkTU2685_ValueSet_ovb0225.cpp`, which wraps the two ids in unions to match) and
`UnkEntry_0x98` (`src/game/CCharClassComponent/fn_71011ace00.cpp`, the destructor's view). The functions
the old entry type gated now stop first at `CActorComponentDef: pad_0x8` (688 in the census after #964)
and at each character-class component's own pads (`CCharClassMovementComponent: pad_0x59` 106,
`CCharClassAIComponent: pad_0x58` 94, `CCharClassGrapplePointComponent: pad_0x58` 83); naming
`CActorComponentDef`'s +0x8 and +0x10 (name and type) is the next step.
**Mostly done (#968, #970, #971, #973):** `CActorComponentDef` has no placeholder left; the message is
`ComponentMessage` with `set` at +0x78; the bag is `PropertyBag` (`include/game/PropertyBag.h`) and the local
string-id view went with it. **Left:** the two views above (`UnkValueSet_b0225`, `UnkEntry_0x98`) and the
property handlers' view `unk_prop::UnkProp` (`src/game_s7/UnkPropS7.h`, unions that steer the matches), all
the same object as `ComponentMessage` or the entry; the bag's helpers keep placeholder names (`UnkBagName`,
`UnkBagPair`; `BagKey` is inferred) and five drafts read `records.data` through local record structs
(fn_71011715d0, fn_710116ed2c, fn_71003308b0, fn_7100b90740, fn_7100b8f764); the note for 0x7100dfb758 in
`data/names.csv` still says "UnkPropBag" in prose.
