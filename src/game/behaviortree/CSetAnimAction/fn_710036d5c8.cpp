// Constructor of a node: runs its base constructor, sets the vtable, initialises its fields and
// names its string ids, then runs the post-construction virtual call.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "game/UnkPacked.h"
#include "types.h"

using base::global::CStrId;

struct UnkNode_36d5c8 : UnkBehaviorTreeNodeBase {
    CStrId field_0x30;
    CStrId field_0x38;
    u32 field_0x40;
    UnkPacked<u64> field_0x44;
    u32 field_0x4c;
    CStrId field_0x50;
    CStrId field_0x58;
    u8 field_0x60;
};

extern void* g_unk_7101a24ba8[];

void fn_710036d5c8(UnkNode_36d5c8* self) {
    fn_7100393e68(self);
    self->vtable = &g_unk_7101a24ba8[2];
    new (&self->field_0x30) CStrId("", true);
    new (&self->field_0x38) CStrId("", true);
    self->field_0x40 = 0x1000000;
    self->field_0x44.v = -1;
    self->field_0x4c = -1;
    new (&self->field_0x50) CStrId("", true);
    new (&self->field_0x58) CStrId("", true);
    self->field_0x60 = 0;
    reinterpret_cast<void (*)(UnkNode_36d5c8*)>(self->vtable[3])(self);
}
