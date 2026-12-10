# (aj)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(aj) **Open, from #963:** `behaviortree::CBehaviorTree`'s own members are still one `u8 pad_0x10[0x90]`
(`include/reflected/behaviortree/CBehaviorTree.h`; #963 found the entity at +0x10 and the root at +0x88).
`tools/gen_classes.py`'s `"void*"` spelling is now unused and its comment, which still names
`CBehavior`'s two members, is stale: remove both (a generator change; regenerate and check nothing moves).
**Changed (#979, #981):** the spelling is now a row of `data/class_member_types.csv` and is used again
(`CAnimTreeNode::blend_node`, `CAnimTreeControl::blend_control`); only its note, which still names
`CBehavior`'s two, is stale (a data edit, not a generator change). `CBehaviorTree` is still one
`pad_0x10[0x90]`.
