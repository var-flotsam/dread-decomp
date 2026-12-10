# (aw)

Detail of one item of the follow-ups to the independent review of 2026-12-01; the index is `../followups.md`.

An item of 2026-12-02 or later.

(aw) **Open, close calls the readers keep recording and nobody has decided (#985, #1011, #1021):**
`StringPoolStorage`'s aligned storage (14 of #1021's functions), `CPointerType`'s `SlotFn` accessors,
`behaviortree::CBehavior::status` (an `s32` with no enum and no values stated) and the placeholder file name
`include/game/UnkTU1730.h` (its tokens are clean). Each is a judgement a stricter reader could count.
**`CBehavior::status`, superseded (#1039):** #1026 kept the integer and the name `status`, with the row's
evidence saying the name was doubtful (each base class's constructor stores its own constant, 7, 2, 3, 4, 6;
no reader was found, so `SStatus::Enum`, which the statuses passed in arguments match, does not describe it).
The fourth read (#1036) failed the name as claiming more than its evidence shows; #1039 renamed the member
`kind`, typed it `behaviortree::BehaviorKind` (inferred; `include/game/behaviortree/BehaviorKind.h`) and
says "no reader is known", not "none exists" (its reader search covered the constructors, the functions in
their vtables and the tree's unit). Left: `include/game/UnkBehaviorTree.h`'s placeholder node struct still
calls the word `field_0x28`. The other three stay open.
