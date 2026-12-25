// Constructor of a node: runs its base constructor, sets the vtable, initialises its fields and
// names its string ids, then runs the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_379784 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    CStrId field_0x30;
    u8 field_0x38;
};

extern void* g_unk_7101a259b0[];

void fn_7100379784(UnkNode_379784* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a259b0[2];
    new (&self->field_0x30) CStrId("", true);
    self->field_0x38 = 1;
    reinterpret_cast<void (*)(UnkNode_379784*)>(self->vtable[3])(self);
}
