// Constructor of a node (as in fn_71003771a8, src/game/behaviortree/CStoreStringInBlcAction/fn_71003771a8.cpp) over the base
// fn_71003944e8: sets the vtable, builds a runtime string from the empty string and names a string
// id, then finishes in vtable slot 0x18 of the node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "game/behaviortree/CStringEqualsCondition.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkNode_71003a3e64 : UnkBehaviorTreeNode {
    CRntString sRawValue;
    CStrId field_0x68;

    void vf_0x18() { reinterpret_cast<void (*)(UnkNode_71003a3e64*)>(vtable[3])(this); }
};

void fn_71003a3e64(UnkNode_71003a3e64* self) {
    fn_71003944e8(self);
    self->vtable = g_unk_7101a28ac0 + 2;
    new (&self->sRawValue) CRntString("");
    new (&self->field_0x68) CStrId("", true);
    self->vf_0x18();
}
