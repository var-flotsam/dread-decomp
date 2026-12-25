// Adds `child` to the owner's list of children: the child's parent reference is made to refer to the
// owner's weak handle (created on first use), then the child is appended to the array at +0x30.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game_s2/WeakHandle.h"
#include "reflected/behaviortree/CBehavior.h"

struct UnkOwner_396290 : UnkWeakTarget {
    u8 pad_0x8[0x28];
    base::global::CRntVector<behaviortree::CBehavior*> field_0x30;
};

void fn_7100396290(UnkOwner_396290* self, behaviortree::CBehavior* child) {
    WeakHandle* handle = self ? GetWeakHandle(self) : nullptr;
    AssignRef(&child->parent, handle);
    self->field_0x30.PushBack(child);
}
