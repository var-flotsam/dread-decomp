// Constructor of a node: runs its base constructor, sets the vtable, initialises its fields and
// names its string ids, then runs the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_374984 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    CStrId field_0x30;
    u32 field_0x38;
};

extern void* g_unk_7101a252d0[];

void fn_7100374984(UnkNode_374984* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a252d0[2];
    new (&self->field_0x30) CStrId("", true);
    self->field_0x38 = 0x3f800000;
    reinterpret_cast<void (*)(UnkNode_374984*)>(self->vtable[3])(self);
}
