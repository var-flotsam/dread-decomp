# (bt)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(bt) **Open: the layout disagreements of #1054.** Its step 3 table lists the types two or more files describe
differently (from `UnkAtkLoaderObject_b0148` to `template UnkContactBuffer`), each with the
offset and the two readings; **#1054 is the worklist, not copied here.** Merging any of them would mean
guessing which file is right, so none was merged. Renaming the generic placeholders (`UnkSelf`, `UnkOwner`,
`UnkNode`, `UnkEffect`, `UnkGraphicsSystem`) broke a compile or `decl_check` every time and was backed out:
each file's copy goes to a function a header declares with the shared name, so they are one type seen
differently. The same-text names left after #1046, #1048 and #1052 (20, each with its reason, in #1052's
description) and the 61 with a function body in one file stay. `nn::mem::StandardAllocator` stays defined in
`src/engine/SystemStartup.cpp` on purpose (the SDK header's `Initialize` takes `size_t` where the file has
`u64`).
