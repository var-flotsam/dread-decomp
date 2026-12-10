# (as)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(as) **Open, from #978, #981 and #997 (the animtree):** the hand-written views in
`src/game/animtree/CAnimTreeNode/`, `CAnimTreeControl/`, `CLayerNode_Update.cpp` and `fn_71002dfb0c.cpp`
cannot move onto the typed members until `data/class_methods.csv` has virtual rows for the animtree slots
0x50 to 0x90; `AnimTreeInstance`'s local views listed in #997 (the destructor's `UnkTreeOwner_b0249`, which
needs a layout of `CAnimTreeRes`'s count; the slot callers; the walkers of `animated_nodes`, whose keys
`base::UnkPairArrays` spells `u64`; the reader of `CSkeletalAnimTree`'s listener). `blend_node` and
`blend_control` stay `void*`: the engine graph objects behind them (nodes of 0xb0, 0x70, 0x40 and a game-side
0x48 class; controls of 0x68 and 0x28; units 141 to 145) share no evidenced base. `AnimTreeInstance::field_0xf0`
has no known filler; `CAnimTreeControl::time_left` has no writer of a positive value found.
