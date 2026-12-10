# (ai)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(ai) **Open, from #959:** `fn_710024f918` (`src/game/CActorComponent/CActorComponent_KeyedMap_ovb0062.cpp`)
stays on its local view `UnkToggle_ovb0062`: its active test reads the owner's +0x1a8, +0x1b0 and +0x1b4,
and `CActor` has no layout to name them (no `CActor.h` under `include/`). Other units' views of a
component's start (`UnkBaseComponent` in `include/game/UnkComponent.h`, `UnkDamageTriggerComponent_dtc`)
are left for a sweep.
