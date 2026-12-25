// Constructor of a node: runs its base constructor, sets the vtable, initialises its fields and
// names its string ids, then runs the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_372124 : UnkBehaviorTreeNodeBase {
    u32 field_0x2c;
    CStrId field_0x30;
};

extern void* g_unk_7101a24f60[];

void fn_7100372124(UnkNode_372124* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a24f60[2];
    self->field_0x2c = 6;
    new (&self->field_0x30) CStrId("", true);
    reinterpret_cast<void (*)(UnkNode_372124*)>(self->vtable[3])(self);
}
