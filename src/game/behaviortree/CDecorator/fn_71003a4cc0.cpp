// Makes the parent reference of `holder` (the decorated behaviour) refer to the weak handle of `target`
// (created on first use), or to nothing when `target` is null or has no handle slot, then points the
// target's +0x30 back at the holder. Does nothing without a holder.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game_s2/WeakHandle.h"
#include "reflected/behaviortree/CBehavior.h"

struct UnkOwnedTarget : UnkWeakTarget {
    u8 pad_0x8[0x28];
    behaviortree::CBehavior* field_0x30;
};

void fn_71003a4cc0(UnkOwnedTarget* target, behaviortree::CBehavior* holder) {
    if (!holder)
        return;
    WeakHandle* handle = target ? GetWeakHandle(target) : nullptr;
    AssignRef(&holder->parent, handle);
    target->field_0x30 = holder;
}
