// Constructor of a node: runs its base constructor, sets the vtable, names two string ids with the
// empty string and finishes in vtable slot 0x18 of the node.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CStrId.h"
#include "game/UnkBehaviorTree.h"
#include "types.h"

using base::global::CStrId;

typedef void** UnkVtable;

struct UnkNode_3739b8 : UnkBehaviorTreeNodeBase {
    u8 pad_0x2c[4];
    CStrId field_0x30;
    CStrId field_0x38;

    void vf_0x18() { reinterpret_cast<void (*)(UnkNode_3739b8*)>(vtable[3])(this); }
};

extern void* g_unk_7101a25170[];

void fn_71003739b8(UnkNode_3739b8* self) {
    fn_7100393e68(self);
    self->vtable = g_unk_7101a25170 + 2;
    new (&self->field_0x30) CStrId("", true);
    new (&self->field_0x38) CStrId("", true);
    self->vf_0x18();
}
