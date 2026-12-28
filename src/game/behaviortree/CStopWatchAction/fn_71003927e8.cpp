// Constructor of a node: runs its base constructor, sets the vtable, initialises its fields and
// names its string ids, then runs the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkPacked.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_3927e8 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    CStrId field_0x30;
    u8 field_0x38;
    u8 pad_0x39[0x3];
    UnkPacked<u64> field_0x3c;
    u8 pad_0x44[0x4];
    CStrId field_0x48;
    CStrId field_0x50;
    u64 field_0x58;
};

extern void* g_unk_7101a26c00[];

void fn_71003927e8(UnkNode_3927e8* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a26c00[2];
    new (&self->field_0x30) CStrId("", true);
    self->field_0x38 = 1;
    self->field_0x3c.v = 0;
    new (&self->field_0x48) CStrId("", true);
    new (&self->field_0x50) CStrId("", true);
    self->field_0x58 = 2;
    reinterpret_cast<void (*)(UnkNode_3927e8*)>(self->vtable[3])(self);
}
